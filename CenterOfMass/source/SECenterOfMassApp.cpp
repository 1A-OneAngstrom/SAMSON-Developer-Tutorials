#include "SECenterOfMassApp.hpp"
#include "SECenterOfMassAppGUI.hpp"
#include <cmath>

SECenterOfMassApp::SECenterOfMassApp() {

	setGUI(new SECenterOfMassAppGUI(this));
	getGUI()->loadDefaultSettings();


}

SECenterOfMassApp::~SECenterOfMassApp() {

	clearTracking();

	getGUI()->saveDefaultSettings();
	delete getGUI();

}

SECenterOfMassAppGUI* SECenterOfMassApp::getGUI() const { return static_cast<SECenterOfMassAppGUI*>(SBDApp::getGUI()); }

void SECenterOfMassApp::clearTracking() {
    for (const auto& entry : tracked) {
        const auto& atom = entry.second.atom;
        if (atom.isValid())
            atom->disconnectStructuralSignalFromSlot(this, SB_SLOT(&SECenterOfMassApp::onStructuralEvent));
    }
    tracked.clear();
    totalMass = 0.0;
    centerOfMass.setZero();
}

void SECenterOfMassApp::computeCenterOfMass() {
    clearTracking();
    getGUI()->clearCenterOfMass();
    SBPointer<SBDocument> document = SAMSON::getActiveDocument();
    if (!document.isValid()) return;

    SBNodeIndexer atoms;
    const auto* selection = document->getSelectedNodes();
    if (selection->size() == 0) {
        document->getNodes(atoms, SBNode::Atom);
    } else {
        SB_FOR(SBNode* node, *selection)
            node->getNodes(atoms, SBNode::Atom);
    }

    SB_FOR(SBNode* node, atoms) {
        SBAtom* atom = static_cast<SBAtom*>(node);
        const double mass = atom->getAtomicWeight().getValue();
        if (!std::isfinite(mass) || mass <= 0.0) {
            clearTracking();
            return;
        }
        tracked.emplace(atom, TrackedAtom{atom, atom->getPosition(), mass});
        totalMass += mass;
    }
    if (tracked.empty()) return;

    for (const auto& entry : tracked) {
        const TrackedAtom& sample = entry.second;
        centerOfMass += sample.position * (sample.mass / totalMass);
        sample.atom->connectStructuralSignalToSlot(this, SB_SLOT(&SECenterOfMassApp::onStructuralEvent));
    }
    getGUI()->updateCenterOfMass(centerOfMass);
}

void SECenterOfMassApp::onStructuralEvent(SBStructuralEvent* event) {
    if (event->getType() != SBStructuralEvent::AtomPositionChanged) return;
    auto it = tracked.find(static_cast<SBAtom*>(event->getSender()));
    if (it == tracked.end() || !it->second.atom.isValid()) return;

    TrackedAtom& sample = it->second;
    const SBPosition3 position = sample.atom->getPosition();
    centerOfMass += (position - sample.position) * (sample.mass / totalMass);
    sample.position = position;
    getGUI()->updateCenterOfMass(centerOfMass);
}
