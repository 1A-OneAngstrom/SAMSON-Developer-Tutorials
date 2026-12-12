# SAMSON Developer Tutorials

These C++ projects accompany the [SAMSON SDK Developer Guide](https://documentation.samson-connect.net/developers/latest/). The `develop` branch targets SDK 12. For a first project, start with Atom Shaker. It adds a button, changes selected atoms and groups the edit for Undo.

## Build a sample

1. Install the SDK and matching Qt kit. Launch SAMSON Debug once to check the installation.
2. Open the root `CMakeLists.txt` in your IDE. Set `SAMSON_SDK_PATH` to the SDK root and `QT6_DIR` to the matching Qt kit directory.
3. Build the install target for your configuration. Start the matching SAMSON executable and follow the walkthrough for the sample you chose.

See the [platform-specific build instructions](https://documentation.samson-connect.net/developers/latest/building/) for the IDE and command-line steps. To include PyBindTutorial, set `BUILD_PYBIND_TUTORIAL=ON` and `Python3_ROOT_DIR` to a matching Python development installation. Use Release to run its bindings.

## Sample projects

| Project | What you will implement | Walkthrough |
| --- | --- | --- |
| [AtomShaker](AtomShaker/) | Move selected atoms with a button and undo the edit. | [Guide](https://documentation.samson-connect.net/developers/latest/tutorials/atom-shaker/) |
| [EnergyConverter](EnergyConverter/) | Convert between energy units in an app. | [Guide](https://documentation.samson-connect.net/developers/latest/tutorials/units-converter/) |
| [CenterOfMass](CenterOfMass/) | Update a center of mass when atoms change. | [Guide](https://documentation.samson-connect.net/developers/latest/tutorials/center-of-mass/) |
| [Barycenter](Barycenter/) | Run an installed helper to compute a selection’s geometric center. | [Guide](https://documentation.samson-connect.net/developers/latest/tutorials/integrating-external-programs/) |
| [AtomPusher](AtomPusher/) | Respond to viewport events and push nearby atoms. | [Guide](https://documentation.samson-connect.net/developers/latest/tutorials/atom-pusher/) |
| [PathGenerator](PathGenerator/) | Create and edit a path with a viewport editor. | [Guide](https://documentation.samson-connect.net/developers/latest/tutorials/path-generator/) |
| [EXYZImporter](EXYZImporter/) | Parse a single XYZ frame and attach it to the requested folder. | [Guide](https://documentation.samson-connect.net/developers/latest/tutorials/importing/) |
| [EXYZExporter](EXYZExporter/) | Write atoms from the caller’s node set to an XYZ file. | [Guide](https://documentation.samson-connect.net/developers/latest/tutorials/exporting/) |
| [VanDerWaals](VanDerWaals/) | Render atoms as spheres in a custom visual model. | [Guide](https://documentation.samson-connect.net/developers/latest/tutorials/vdw-visual-model/) |
| [Springs](Springs/) | Compute energy and forces with bond springs. | [Guide](https://documentation.samson-connect.net/developers/latest/tutorials/spring-interaction-model/) |
| [SteepestDescent](SteepestDescent/) | Update particle positions using interaction-model forces. | [Guide](https://documentation.samson-connect.net/developers/latest/tutorials/steepest-descent/) |
| [MonteCarlo](MonteCarlo/) | Propose particle displacements and accept or reject a trial. | [Guide](https://documentation.samson-connect.net/developers/latest/tutorials/monte-carlo/) |
| [PyBindTutorial](PyBindTutorial/) | Expose extension classes and quantities to Python. | [Guide](https://documentation.samson-connect.net/developers/latest/tutorials/python-bindings-for-extensions/) |
