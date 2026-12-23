#include "mainwindow.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QDir>
#include <QCoreApplication>
#include "storage.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Keep the data files next to the program, whatever folder it was started from
    QDir::setCurrent(QCoreApplication::applicationDirPath());
    createDataFilesIfMissing();

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "FoundAndLost_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }
    MainWindow w;
    w.show();
    return QApplication::exec();
}
