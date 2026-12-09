#include "packagemanager.hpp"

#include <iostream>
#include <utility>

#include <alpm.h>
#include <alpm_list.h>

#include <QProcess>
#include <QStringList>

PackageManager::PackageManager() {

}

int PackageManager::UpdateSyncedDatabases() {
	alpm_errno_t err;
	alpm_handle_t* handle = alpm_initialize("/", "/var/lib/pacman/", &err);
	if (!handle) {
		std::cerr << "Failed to initialize libalpm: "
				  << alpm_strerror(err) << '\n';
		return 1;
	}

	QProcess repoListProcess;
	repoListProcess.setProgram(QStringLiteral("pacman-conf"));
	repoListProcess.setArguments({QStringLiteral("--repo-list")});
	repoListProcess.start();

	if (!repoListProcess.waitForFinished() ||
		repoListProcess.exitStatus() != QProcess::NormalExit ||
		repoListProcess.exitCode() != 0) {
		std::cerr << "Failed to run pacman-conf --repo-list: "
				  << repoListProcess.errorString().toStdString() << '\n';
		alpm_release(handle);
		return 1;
	}

	const QString output = QString::fromUtf8(repoListProcess.readAllStandardOutput());
	const QStringList repoList = output.split('\n', Qt::SkipEmptyParts);

	for (const QString& repo : std::as_const(repoList)) {
		QProcess usageProccess;
		usageProccess.setProgram(QStringLiteral("pacman-conf"));
		usageProccess.setArguments({QStringLiteral("--repo"), repo, QStringLiteral("Usage")});
		usageProccess.start();

		if (!usageProccess.waitForFinished() ||
			usageProccess.exitStatus() != QProcess::NormalExit ||
			usageProccess.exitCode() != 0) {
			std::cerr << "Failed to get usage for repo '" << repo.toStdString() << "'\n";
			continue;
		}

		const QString usageOutput = QString::fromUtf8(usageProccess.readAllStandardOutput());

		alpm_db_usage_t dbUsage;

		alpm_db_t* db = alpm_register_syncdb(handle, repo.toUtf8().constData(), ALPM_DB_USAGE_ALL);
		if (!db) {
			std::cerr << "Failed to register sync db '" << repo.toStdString() << "': "
					  << alpm_strerror(alpm_errno(handle)) << '\n';
			continue;
		}

		QProcess serverProcess;
		serverProcess.setProgram(QStringLiteral("pacman-conf"));
		serverProcess.setArguments({QStringLiteral("--repo"), repo, QStringLiteral("Server")});
		serverProcess.start();

		if (!serverProcess.waitForFinished() ||
			serverProcess.exitStatus() != QProcess::NormalExit ||
			serverProcess.exitCode() != 0) {
			std::cerr << "Failed to get servers for repo '" << repo.toStdString() << "'\n";
			continue;
		}

		const QString serverOutput = QString::fromUtf8(serverProcess.readAllStandardOutput());
		const QStringList servers = serverOutput.split('\n', Qt::SkipEmptyParts);

		for (const QString& server : std::as_const(servers)) {
			alpm_db_add_server(db, server.toUtf8().constData());
		}
	}

	alpm_list_t* syncdb = alpm_get_syncdbs(handle);
	if (!syncdb) {
		std::cerr << "No sync databases registered!\n";
		alpm_release(handle);
		return 1;
	}

	if (alpm_db_update(handle, syncdb, 0) < 0) {
		std::cerr << "Failed to update sync databases: "
				  << alpm_strerror(alpm_errno(handle)) << '\n';
		alpm_release(handle);
		return 1;
	}

	alpm_release(handle);
	return 0;
}