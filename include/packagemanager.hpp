#ifndef PACKAGEMANAGER_HPP
#define PACKAGEMANAGER_HPP

class PackageManager {
	public:
		PackageManager();
		static int UpdateSyncedDatabases();
		static int FetchAllPackageMetadata();
		static int FetchPackageMetadata();

	private:
};

#endif
