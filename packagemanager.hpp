#ifndef PACKAGEMANAGER_H
#define PACKAGEMANAGER_H

class PackageManager {
	public:
		PackageManager();
		static int UpdateSyncedDatabases();
		static int FetchAllPackageMetadata();
		static int FetchPackageMetadata();
	private:

};

#endif
