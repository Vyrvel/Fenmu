#include "mainwindow.hpp"

#include <QApplication>
#include <QDebug>
#include <QLocale>
#include <QTranslator>
#include <polkit-qt6-1/PolkitQt1/Authority>

int main(int argc, char *argv[]) {
	QApplication a(argc, argv);

	auto result = PolkitQt1::Authority::instance()->checkAuthorizationSync(
		"dev.vyrvel.fenmu",
		PolkitQt1::UnixProcessSubject(QCoreApplication::applicationPid()),
		PolkitQt1::Authority::AllowUserInteraction
		);

	if (result != PolkitQt1::Authority::Yes) {
		qWarning() << "Permission denied:"
				   << PolkitQt1::Authority::instance()->lastError()
				   << PolkitQt1::Authority::instance()->errorDetails();
		return 1;
	}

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
	return a.exec();
}