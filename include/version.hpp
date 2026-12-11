#ifndef VERSION_HPP
#define VERSION_HPP

#define VERSION_MAJOR 0
#define VERSION_MINOR 2
#define VERSION_PATCH 0
#define VERSION_STAGE "sync-fix.1"

#define VERSION_STRINGIFY_IMPL(x) #x
#define VERSION_STRINGIFY(x) VERSION_STRINGIFY_IMPL(x)

#define VERSION_BASE VERSION_STRINGIFY(VERSION_MAJOR) "." VERSION_STRINGIFY(VERSION_MINOR) "." VERSION_STRINGIFY(VERSION_PATCH)
#define VERSION_STRING "v" VERSION_BASE "-" VERSION_STAGE

#define VERSION_NUMBER (VERSION_MAJOR * 10000ul + VERSION_MINOR * 100ul + VERSION_PATCH)

#define VERSION_IS_PRERELEASE (sizeof(VERSION_STAGE) > 1)

#define APPLICATION_NAME "Fenmu"
#define QT_REQUIRED_VERSION "6.7"
#define APPLICATION_DISPLAY_NAME APPLICATION_NAME " " VERSION_STRING

#define BUILD_DATE __DATE__
#define BUILD_TIME __TIME__

#ifndef GIT_COMMIT
#define GIT_COMMIT "unknown"
#endif

#ifndef BUILD_TYPE
#define BUILD_TYPE "unknown"
#endif

namespace Version {

	inline const char *buildSummary() { return APPLICATION_NAME " " VERSION_STRING " (" GIT_COMMIT ") built " BUILD_DATE ", " BUILD_TIME " [" BUILD_TYPE "]"; }
	inline constexpr const char *semanticVersion() { return VERSION_BASE "-" VERSION_STAGE; }
	inline constexpr bool isPrerelease() { return VERSION_IS_PRERELEASE; }

} // namespace Version

#endif
