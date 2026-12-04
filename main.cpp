#include "mainwindow.hpp"

#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <polkit-qt6-1/PolkitQt1/Authority>

int main(int argc, char *argv[]) {
	PolkitQt1::Authority::Result result;

<<<<<<< HEAD
	result = PolkitQt1::Authority::instance()->checkAuthorizationSync("2", PolkitQt1::UnixProcessSubject(getpid()), PolkitQt1::Authority::AllowUserInteraction);

	if (result == PolkitQt1::Authority::Yes) {
		qDebug() << "Now, we can do anything!";

		qDebug() << "Done, good job!";
		exit(0);
	} else {
		qWarning() << "So sad, permission denied!";
		exit(-1);
	}

	QApplication a(argc, argv);

	QTranslator translator;
	const QStringList uiLanguages = QLocale::system().uiLanguages();
	for (const QString &locale : uiLanguages) {
		const QString baseName = "Fenmu_" + QLocale(locale).name();
		if (translator.load(":/i18n/" + baseName)) {
			a.installTranslator(&translator);
			break;
		}
	}
	MainWindow w;
	w.show();
	return QApplication::exec();
=======
    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "Fenmu_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }
    MainWindow w;
	w.show();
    return QApplication::exec();
>>>>>>> 1b0e11b7f36d0ddd0af2cd2e819ead90055db15e
}
