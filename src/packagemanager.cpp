#include "packagemanager.hpp"

#include "protocol.hpp"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QProcess>
#include <QString>
#include <QStringLiteral>

#include <iostream>

PackageManager::PackageManager() {}

int PackageManager::UpdateSyncedDatabases() {
	QProcess helperProcess;
	helperProcess.setProgram(QStringLiteral("pkexec"));
	helperProcess.setArguments({QStringLiteral("/usr/libexec/fenmu-helper"), QStringLiteral("refresh-syncdbs")});
	helperProcess.start();

	if (!helperProcess.waitForStarted()) {
		std::cerr << "Failed to start pkexec: " << helperProcess.errorString().toStdString() << '\n';
		return 1;
	}

	if (!helperProcess.waitForFinished(-1)) {
		std::cerr << "Failed to run helper: " << helperProcess.errorString().toStdString() << '\n';
		return 1;
	}

	const int exitCode = helperProcess.exitCode();
	const QString output = QString::fromUtf8(helperProcess.readAllStandardOutput());

	QString lastError;

	for (const QString &line : output.split('\n', Qt::SkipEmptyParts)) {
		QJsonParseError parseError;
		const QJsonDocument doc = QJsonDocument::fromJson(line.toUtf8(), &parseError);
		if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
			continue;
		}

		const QJsonObject obj = doc.object();
		const QString type = obj.value(fenmu::proto::FieldType).toString();

		if (type == fenmu::proto::TypeStatus) {
			std::cout << "[helper] " << obj.value(fenmu::proto::FieldMessage).toString().toStdString() << '\n';
		} else if (type == fenmu::proto::TypeError) {
			lastError = obj.value(fenmu::proto::FieldMessage).toString();
			std::cerr << "[helper error] " << lastError.toStdString() << '\n';
		} else if (type == fenmu::proto::TypeDone) {
			std::cout << "[helper done] " << obj.value(fenmu::proto::FieldVerb).toString().toStdString() << '\n';
		}
	}

	if (exitCode != 0) {
		std::cerr << "Helper exited with code " << exitCode << '\n';
		if (!lastError.isEmpty())
			std::cerr << "Last helper error: " << lastError.toStdString() << '\n';
		return 1;
	}
	return 0;
}
