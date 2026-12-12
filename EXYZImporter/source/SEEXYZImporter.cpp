#include "SEEXYZImporter.hpp"
#include "SEEXYZImporterGUI.hpp"
#include "SAMSON.hpp"
#include "SBDDocumentOperationGuard.hpp"
#include "SBNodeConstructionGuard.hpp"
#include "SBUndoHoldingSuppressionGuard.hpp"
#include <cmath>
#include <filesystem>
#include <fstream>
#include <locale>
#include <sstream>

SEEXYZImporter::SEEXYZImporter() {

	propertyDialog = new SEEXYZImporterGUI(this);
	propertyDialog->loadDefaultSettings();

}

SEEXYZImporter::~SEEXYZImporter() {

	if (propertyDialog) {

		propertyDialog->saveDefaultSettings();
		delete propertyDialog;

	}

}

std::string SEEXYZImporter::getFilter() const {

	// SAMSON Extension generator pro tip: modify this function to return the filter of the importer

	return std::string("EXYZ format (*.exyz)");

}

std::string SEEXYZImporter::getExtension() const {

	// SAMSON Extension generator pro tip: modify this function to return the extension of the importer

	return std::string("exyz");

}

/// Parse parameters
void SEEXYZImporter::parseParameters(const SBValueMap& parameters) {

	// initialize with default values
	createCovalentBonds = true;

	if (parameters.contains("createCovalentBonds")) {

		const SBValue& v = parameters.at("createCovalentBonds");
		if (SB_CAN_CAST<bool>(v)) createCovalentBonds = SB_CAST<bool>(v);

	}

}

/// This function initializes variables for the parser
void SEEXYZImporter::initializeParameters(const SBValueMap& parameters) {

	// no parameters or only one parameter "default" => take from form
	if (parameters.size() == 0 || (parameters.size() == 1 && parameters.contains("default"))) {

		// get parameters of the parser from the window
		createCovalentBonds = true;
		if (propertyDialog)
			static_cast<SEEXYZImporterGUI*>(propertyDialog)->getParameters(createCovalentBonds);

	}
	// analyze parameters
	else {

		parseParameters(parameters);

	}

}

static bool readAtom(std::istream& input, int serial, SBStructuralModel* model,
    SBNodeConstructionGuard& construction) {
    std::string line, extra;
    if (!std::getline(input, line)) return false;
    std::istringstream row(line);
    row.imbue(std::locale::classic());
    std::string symbol;
    double x, y, z;
    if (!(row >> symbol >> x >> y >> z) || (row >> extra)) return false;
    if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z)) return false;
    const SBElement::Type element = SAMSON::getElementTypeBySymbol(symbol);
    if (element == SBElement::Unknown) return false;

    SBPointer<SBAtom> atom = new SBAtom(element, SBQuantity::angstrom(x),
        SBQuantity::angstrom(y), SBQuantity::angstrom(z));
    construction.adoptNode(atom());
    atom->setSerialNumber(serial);
    return model->getStructuralRoot()->addChild(atom());
}

static bool attachModel(SBDDocumentFolder* folder, SBStructuralModel* model,
    SBNodeConstructionGuard& construction) {
    if (folder->isCreated()) model->create();
    if (folder->addChild(model)) {
        if (!model->isCreated()) construction.release();
        return true;
    }
    if (model->isCreated()) model->erase();
    return false;
}

static bool publishModel(SBDDocumentFolder* folder, SBStructuralModel* model,
    SBNodeConstructionGuard& construction) {
    SBPointer<SBDocument> document = folder->getDocument();
    if (!document.isValid()) {
        SBUndoHoldingSuppressionGuard detachedFolder(nullptr);
        return attachModel(folder, model, construction);
    }
    SBDDocumentOperationGuard operation(document(), "Import EXYZ model");
    if (!operation.isActive()) return false;
    if (operation.isRecordingHistory() && !SAMSON::hold(model)) return false;
    if (!attachModel(folder, model, construction)) {
        (void)operation.cancel();
        return false;
    }
    if (!operation.isRecordingHistory()) document->setModified();
    return operation.finish();

}

bool SEEXYZImporter::parseEXYZ(const std::string& fileName, SBDDocumentFolder* preferredFolder) {

    SBPointer<SBDDocumentFolder> destination = preferredFolder ? preferredFolder : SAMSON::getActiveDocument();
    if (!destination.isValid()) return false;

    std::ifstream input(std::filesystem::u8path(fileName));
    std::string line, modelName, extra;
    if (!std::getline(input, line) || !std::getline(input, modelName)) return false;
    if (!modelName.empty() && modelName.back() == '\r') modelName.pop_back();

    std::istringstream header(line);
    header.imbue(std::locale::classic());
    int count;
    if (!(header >> count) || count < 0 || (header >> extra)) return false;

    SBPointer<SBStructuralModel> model;
    SBNodeConstructionGuard construction;
    {
        SBUndoHoldingSuppressionGuard suppressHistory;
        model = new SBStructuralModel();
        construction.adoptNode(model());
        model->setName(modelName);
        for (int i = 0; i < count; ++i) {
            if (!readAtom(input, i, model(), construction)) return false;
        }
        // Only whitespace may follow the declared rows.
        input >> std::ws;
        if (!input.eof() || input.bad()) return false;
        if (createCovalentBonds) model->createCovalentBonds();
    }

    return publishModel(destination(), model(), construction);
}

bool SEEXYZImporter::importFromFile(const std::string& fileName, const SBValueMap& parameters, SBDDocumentFolder* preferredFolder) {

	// SAMSON Extension generator pro tip: modify this function to parse the contents of a file and add new nodes to SAMSON's data graph.
	// Please refer to tutorials for examples.

	initializeParameters(parameters);

	bool ret = parseEXYZ(fileName, preferredFolder);

	std::string msg = "EXYZImporter: ";
	if (ret)
		msg += "Successfully read " + fileName;
	else
		msg += "Could not parse " + fileName;
	std::cerr << msg << ".\n";

	SAMSON::setStatusMessage(QString::fromStdString(msg));

	return ret;

}
