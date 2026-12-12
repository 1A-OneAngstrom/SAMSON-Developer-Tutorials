#include "SEEXYZExporter.hpp"
#include "SEEXYZExporterGUI.hpp"
#include <QSaveFile>
#include <QLocale>
#include <QTextStream>
#include "SAMSON.hpp"
#include "SBStructuralModel.hpp"
#include "SBAtom.hpp"

SEEXYZExporter::SEEXYZExporter() {

	// remove the options window

	propertyDialog = nullptr;

	//propertyDialog = new SEEXYZExporterGUI(this);
	//propertyDialog->loadDefaultSettings();

}

SEEXYZExporter::~SEEXYZExporter() {

	// remove the options window

	if (propertyDialog) {

		propertyDialog->saveDefaultSettings();
		delete propertyDialog;

	}

}

std::string SEEXYZExporter::getFilter() const {

	// SAMSON Extension generator pro tip: modify this function to return the filter of the exporter

	return std::string("EXYZ format (*.exyz)");

}

std::string SEEXYZExporter::getExtension() const {

	// SAMSON Extension generator pro tip: modify this function to return the extension of the exporter

	return std::string("exyz");

}

bool SEEXYZExporter::exportToFile(const SBNodeIndexer& nodeIndexer, const std::string& fileName, const SBValueMap&) {

    SBNodeIndexer atoms;
    SB_FOR(SBNode* node, nodeIndexer) {
        node->getNodes(atoms, SBNode::Atom);
    }

    QSaveFile file(QString::fromStdString(fileName));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
    QTextStream stream(&file);
    stream.setLocale(QLocale::c());
    stream.setRealNumberPrecision(17);
    stream << atoms.size() << "\nSAMSON Export\n";
    SB_FOR(SBNode* node, atoms) {
        const SBAtom* atom = static_cast<SBAtom*>(node);
        const SBPosition3 position = atom->getPosition();
        stream << QString::fromStdString(SAMSON::getElementSymbol(atom->getElementType()))
               << ' ' << SBQuantity::angstrom(position.v[0]).getValue()
               << ' ' << SBQuantity::angstrom(position.v[1]).getValue()
               << ' ' << SBQuantity::angstrom(position.v[2]).getValue() << '\n';
    }
    stream.flush();
    return stream.status() == QTextStream::Ok && file.commit();

}
