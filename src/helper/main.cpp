#include "protocol.hpp"

#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QString>
#include <QStringList>
#include <QStringLiteral>

#include <alpm.h>
#include <alpm_list.h>

#include <cstdio>

namespace {

	void emitJson(const QJsonObject &obj) {
		QJsonDocument doc(obj);
		QByteArray line = doc.toJson(QJsonDocument::Compact);
		line.append('\n');
		fwrite(line.constData(), 1, line.size(), stdout);
		fflush(stdout);
	}

	void emitStatus(const QString &message) {
		QJsonObject obj;
		obj.insert(fenmu::proto::FieldType, fenmu::proto::TypeStatus);
		obj.insert(fenmu::proto::FieldMessage, message);
		emitJson(obj);
	}

	void emitError(const QString &message) {
		QJsonObject obj;
		obj.insert(fenmu::proto::FieldType, fenmu::proto::TypeError);
		obj.insert(fenmu::proto::FieldMessage, message);
		emitJson(obj);
	}

	void emitDone(const QString &verb) {
		QJsonObject obj;
		obj.insert(fenmu::proto::FieldType, fenmu::proto::TypeDone);
		obj.insert(fenmu::proto::FieldVerb, verb);
		emitJson(obj);
	}

} // namespace

static QStringList queryPacmanConf(const QStringList &args) {
	QProcess proc;
	proc.start(QStringLiteral("pacman-conf"), args);
	if (!proc.waitForStarted(5000)) {
		emitError(QStringLiteral("Failed to start pacman-conf"));
		return {};
	}
	if (!proc.waitForFinished(10000)) {
		proc.kill();
		emitError(QStringLiteral("pacman-conf did not finish"));
		return {};
	}
	if (proc.exitStatus() != QProcess::NormalExit || proc.exitCode() != 0) {
		emitError(QStringLiteral("pacman-conf failed: ") + QString::fromUtf8(proc.readAllStandardError()));
		return {};
	}
	QStringList lines;
	const QByteArray out = proc.readAllStandardOutput();
	for (const QByteArray &raw : out.split('\n')) {
		QString line = QString::fromUtf8(raw).trimmed();
		if (!line.isEmpty()) {
			lines.append(line);
		}
	}
	return lines;
}

struct Repo {
		QString name;
		QStringList servers;
		QStringList usage;
};

static bool queryRepos(QList<Repo> &repos) {
	const QStringList repoNames = queryPacmanConf({QStringLiteral("--repo-list")});
	if (repoNames.isEmpty()) {
		emitError(QStringLiteral("No repositories configured (pacman-conf --repo-list)"));
		return false;
	}

	for (const QString &name : repoNames) {
		Repo repo;
		repo.name = name;
		repo.servers = queryPacmanConf({QStringLiteral("--repo"), name, QStringLiteral("Server")});
		if (repo.servers.isEmpty()) {
			emitError(QStringLiteral("No servers configured for repo '") + name + QStringLiteral("'"));
			return false;
		}
		repo.usage = queryPacmanConf({QStringLiteral("--repo"), name, QStringLiteral("Usage")});
		repos.append(repo);
	}
	return true;
}

static int dbUsageToFlag(const QString &usage) {
	if (usage == QLatin1String("Search")) {
		return ALPM_DB_USAGE_SEARCH;
	}
	if (usage == QLatin1String("Install")) {
		return ALPM_DB_USAGE_INSTALL;
	}
	if (usage == QLatin1String("Sync")) {
		return ALPM_DB_USAGE_SYNC;
	}
	if (usage == QLatin1String("All")) {
		return ALPM_DB_USAGE_ALL;
	}
	return -1;
}

static int refreshSyncDbs() {
	emitStatus(QStringLiteral("Refreshing sync databases"));

	alpm_errno_t err;
	alpm_handle_t *handle = alpm_initialize("/", "/var/lib/pacman/", &err);
	if (!handle) {
		emitError(QStringLiteral("Failed to initialize libalpm: ") + QString::fromUtf8(alpm_strerror(err)));
		return 1;
	}

	QList<Repo> repos;
	if (!queryRepos(repos)) {
		alpm_release(handle);
		return 1;
	}

	for (const Repo &repo : repos) {
		emitStatus(QStringLiteral("Registering repo: ") + repo.name);

		alpm_db_t *db = alpm_register_syncdb(handle, repo.name.toUtf8().constData(), ALPM_DB_USAGE_ALL);
		if (!db) {
			emitError(QStringLiteral("Failed to register sync db '") + repo.name + QStringLiteral("': ") + QString::fromUtf8(alpm_strerror(alpm_errno(handle))));
			alpm_release(handle);
			return 1;
		}
		for (const QString &server : repo.servers) {
			if (alpm_db_add_server(db, server.toUtf8().constData()) != 0) {
				emitError(QStringLiteral("Failed to add server for repo '") + repo.name + QStringLiteral("': ") + QString::fromUtf8(alpm_strerror(alpm_errno(handle))));
				alpm_release(handle);
				return 1;
			}
		}
		for (const QString &usage : repo.usage) {
			const int flag = dbUsageToFlag(usage);
			if (flag >= 0) {
				alpm_db_set_usage(db, static_cast<alpm_db_usage_t>(flag));
			} else {
				emitError(QStringLiteral("Unknown Usage value for repo '") + repo.name + QStringLiteral("': ") + usage);
				alpm_release(handle);
				return 1;
			}
		}
	}

	alpm_list_t *syncdb = alpm_get_syncdbs(handle);
	if (!syncdb) {
		emitError(QStringLiteral("No sync databases registered!"));
		alpm_release(handle);
		return 1;
	}

	if (alpm_db_update(handle, syncdb, 0) < 0) {
		emitError(QStringLiteral("Failed to update sync databases: ") + QString::fromUtf8(alpm_strerror(alpm_errno(handle))));
		alpm_release(handle);
		return 1;
	}

	alpm_release(handle);
	return 0;
}

int main(int argc, char **argv) {
	emitStatus(QStringLiteral("Fenmu helper started"));

	if (argc != 2) {
		emitError(QStringLiteral("Expected exactly one verb argument"));
		return 2;
	}
	const QString verb = QString::fromUtf8(argv[1]);
	if (verb != QStringLiteral("refresh-syncdbs")) {
		emitError(QStringLiteral("Unknown verb: ") + verb);
		return 2;
	}

	int rc = refreshSyncDbs();
	emitDone(verb);
	return rc;
}
