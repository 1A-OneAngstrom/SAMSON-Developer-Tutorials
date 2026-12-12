#include "SEBarycenterApp.hpp"
#include "SEBarycenterAppGUI.hpp"
#include "SAMSON.hpp"
#include <QLocale>
#include <QProcess>
#include <QTemporaryFile>
#include <QTextStream>

SEBarycenterApp::SEBarycenterApp() {

	setGUI(new SEBarycenterAppGUI(this));
	getGUI()->loadDefaultSettings();

}

SEBarycenterApp::~SEBarycenterApp() {

	getGUI()->saveDefaultSettings();
	delete getGUI();

}

SEBarycenterAppGUI* SEBarycenterApp::getGUI() const { return static_cast<SEBarycenterAppGUI*>(SBDApp::getGUI()); }

std::string SEBarycenterApp::compute() {

    SBPointer<SBDocument> document = SAMSON::getActiveDocument();
    if (!document.isValid()) return "Open a document first.";

    SBNodeIndexer atoms;
    document->getNodes(atoms, SBNode::IsType(SBNode::Atom) && SBNode::IsSelected());
    if (atoms.size() == 0) return "Select one or more atoms.";

    QTemporaryFile input;
    if (!input.open()) return "Could not create the input file.";
    {
        QTextStream stream(&input);
        stream.setLocale(QLocale::c());
        stream.setRealNumberPrecision(17);
        stream << atoms.size() << '\n';
        SB_FOR(SBNode* node, atoms) {
            const SBPosition3 position = static_cast<SBAtom*>(node)->getPosition();
            stream << SBQuantity::angstrom(position.v[0]).getValue() << ' '
                   << SBQuantity::angstrom(position.v[1]).getValue() << ' '
                   << SBQuantity::angstrom(position.v[2]).getValue() << '\n';
        }
        stream.flush();
        if (stream.status() != QTextStream::Ok || !input.flush())
            return "Could not write the coordinates.";
    }
    input.close();

    QString program = QString::fromStdString(SB_ELEMENT_PATH + "/Resource/barycenter/barycenter");
#if SB_WINDOWS
    program += ".exe";
#endif
    QProcess process;
    process.setStandardInputFile(input.fileName());
    process.start(program, QStringList{});
    if (!process.waitForStarted()) return "Could not start the barycenter helper.";
    if (!process.waitForFinished(5000)) {
        process.kill();
        process.waitForFinished();
        return "The barycenter helper did not finish.";
    }
    if (process.exitStatus() != QProcess::NormalExit || process.exitCode() != 0)
        return "The barycenter helper could not process the coordinates.";

    return process.readAllStandardOutput().trimmed().toStdString();

}
