#include "mainwindow.hpp"

#include <QApplication>
#include <QDebug>
#include <QLocale>
#include <polkit-qt6-1/PolkitQt1/Authority>

int main(int argc, char *argv[]) {
	QApplication application(argc, argv);

	auto result = PolkitQt1::Authority::instance()->checkAuthorizationSync("dev.vyrvel.fenmu", PolkitQt1::UnixProcessSubject(QCoreApplication::applicationPid()), PolkitQt1::Authority::AllowUserInteraction);

	if (result != PolkitQt1::Authority::Yes) {
		qWarning() << "Permission denied:" << PolkitQt1::Authority::instance()->lastError() << PolkitQt1::Authority::instance()->errorDetails();
		return 1;
	}

	MainWindow window;
	window.show();
	return application.exec();
}
