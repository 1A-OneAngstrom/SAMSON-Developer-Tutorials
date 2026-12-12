#include "SEPyBindTutorialApp.hpp"
#include "SBDDocumentOperationGuard.hpp"
#include "SBNodeConstructionGuard.hpp"
#include "SBUndoHoldingSuppressionGuard.hpp"
#include "SEPyBindTutorialAppGUI.hpp"
#include "SAMSON.hpp"

SEPyBindTutorialApp::SEPyBindTutorialApp() {

	setGUI(new SEPyBindTutorialAppGUI(this));
	getGUI()->loadDefaultSettings();

}

SEPyBindTutorialApp::~SEPyBindTutorialApp() {

	getGUI()->saveDefaultSettings();
	delete getGUI();

}

SEPyBindTutorialAppGUI* SEPyBindTutorialApp::getGUI() const { return static_cast<SEPyBindTutorialAppGUI*>(SBDApp::getGUI()); }

void SEPyBindTutorialApp::addCustomStructuralModel() {
    SBPointer<SBDocument> document = SAMSON::getActiveDocument();
    if (!document.isValid()) return;

    SBPointer<CustomStructuralModel> model;
    SBNodeConstructionGuard construction;
    {
        SBUndoHoldingSuppressionGuard prepare;
        model = new CustomStructuralModel();
        construction.adoptNode(model());
        model->setName("Custom structural model");
        SBPointer<CustomStructuralGroup> group = new CustomStructuralGroup("Custom group");
        construction.adoptNode(group());
        if (!model->addChild(group())) return;
    }

    SBDDocumentOperationGuard operation(document(), "Add a custom structural model");
    if (!operation.isActive() || !operation.isRecordingHistory() || !SAMSON::hold(model())) return;
    model->create();
    if (!document->addChild(model())) {
        model->erase();
        (void)operation.cancel();
    }
}
