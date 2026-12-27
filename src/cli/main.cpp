#include <QCoreApplication>
#include <QLibraryInfo>
#include <QLocale>
#include <QTranslator>

#include "core/app_init.h"
#include "core/cmd.h"
#include "cli/controller.h"

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    app.setProperty("cliMode", true);
    app.setProperty("cliQuietTerminal", true); // don't mirror logs to terminal; still write to file
    QCoreApplication::setApplicationName("mx-boot-repair");
    QCoreApplication::setOrganizationName("MX-Linux");

    AppInit::setupRootEnv();
    AppInit::installTranslations();
    AppInit::setupLogging();

    CliController controller;
    const int code = controller.run();
    if (!controller.isDryRun() && AppInit::shouldPersistLog()) {
        Cmd().copyLogAsRoot(QuietMode::Yes);
    }
    return code;
}
