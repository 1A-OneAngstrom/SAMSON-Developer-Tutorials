#ifdef CREATE_PYTHON_BINDINGS

#include "PythonBindings.hpp"

#include "SEPyBindTutorialApp.hpp"

void exposeSEPyBindTutorialApp(py::module& m) {

    m.def("addCustomStructuralModel", &SEPyBindTutorialApp::addCustomStructuralModel,
        "Add a custom structural model with a custom group");

    py::class_<SEPyBindTutorialApp> app(m, "SEPyBindTutorialApp");
    app.def(py::init<>(), "Construct the tutorial app");
    app.def_static("addCustomStructuralModel", &SEPyBindTutorialApp::addCustomStructuralModel,
        "Add a custom structural model with a custom group");
}

#endif // CREATE_PYTHON_BINDINGS
