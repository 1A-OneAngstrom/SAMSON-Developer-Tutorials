#include "SEAtomShakerApp.hpp"
#include "SEAtomShakerAppGUI.hpp"
#include "SAMSON.hpp"
#include "SBRandom.hpp"
#include "SBDDocumentOperationGuard.hpp"

SEAtomShakerApp::SEAtomShakerApp() {

	setGUI(new SEAtomShakerAppGUI(this));
	getGUI()->loadDefaultSettings();

}

SEAtomShakerApp::~SEAtomShakerApp() {

	getGUI()->saveDefaultSettings();
	delete getGUI();

}

SEAtomShakerAppGUI* SEAtomShakerApp::getGUI() const { return static_cast<SEAtomShakerAppGUI*>(SBDApp::getGUI()); }

void SEAtomShakerApp::shakeAtoms(const SBQuantity::length& distance) {

    SBPointer<SBDocument> document = SAMSON::getActiveDocument();
    if (!document.isValid()) return;

    SBNodeIndexer atoms;
    document->getNodes(atoms, SBNode::IsType(SBNode::Atom) && SBNode::IsSelected());
    if (atoms.size() == 0) {
        SAMSON::setStatusMessage("Select one or more atoms to shake.");
        return;
    }

    SBDDocumentOperationGuard operation(document(), "Shake atoms");
    if (!operation.isActive()) return;

    static SBRandom randomGenerator(SAMSON::getTime());
    SB_FOR(SBNode* node, atoms) {
        SBAtom* atom = static_cast<SBAtom*>(node);
        SBPosition3 position = atom->getPosition();
        for (unsigned int axis = 0; axis < 3; ++axis)
            position.v[axis] += distance * (randomGenerator.randDouble1() - 0.5);
        atom->setPosition(position);
    }

}
