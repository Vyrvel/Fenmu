cmake_minimum_required(VERSION 3.19)
project(Fenmu LANGUAGES CXX)

if(NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
	set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS
								Release Debug RelWithDebInfo MinSizeRel)
endif()

get_property(IS_MULTI_CONFIG GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)

set(CMAKE_CXX_FLAGS_RELEASE "-O2")
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
	set(CMAKE_INSTALL_PREFIX "/usr" CACHE PATH "Install prefix" FORCE)
endif()

include(GNUInstallDirs)

find_package(Qt6 6.7 REQUIRED COMPONENTS Core Widgets)
find_package(PkgConfig REQUIRED)

pkg_check_modules(LIBALPM REQUIRED IMPORTED_TARGET libalpm)

find_package(Git QUIET)

if(GIT_FOUND)
	execute_process(
		COMMAND ${GIT_EXECUTABLE} rev-parse --short=8 HEAD
		WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
		OUTPUT_VARIABLE GIT_COMMIT
		OUTPUT_STRIP_TRAILING_WHITESPACE
		ERROR_QUIET
	)
	execute_process(
		COMMAND ${GIT_EXECUTABLE} branch --show-current
		WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
		OUTPUT_VARIABLE GIT_BRANCH
		OUTPUT_STRIP_TRAILING_WHITESPACE
		ERROR_QUIET
	)
endif()

if("${GIT_COMMIT}" STREQUAL "")
	set(GIT_COMMIT "unknown")
endif()
if("${GIT_BRANCH}" STREQUAL "")
	set(GIT_BRANCH "detached")
endif()

message(STATUS "Fenmu version embedding: commit=${GIT_COMMIT} branch=${GIT_BRANCH}")

qt_standard_project_setup()

qt_add_executable(fenmu
	src/main.cpp
	src/mainwindow.cpp
	include/mainwindow.hpp
	include/mainwindow.ui
	include/packagemanager.hpp
	src/packagemanager.cpp
	include/protocol.hpp
)

set_target_properties(fenmu PROPERTIES
				AUTOUIC_SEARCH_PATHS ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(fenmu
	PRIVATE
		Qt6::Core
		Qt6::Widgets
)

target_include_directories(fenmu
	PRIVATE
		${CMAKE_CURRENT_SOURCE_DIR}/include
)

install(TARGETS fenmu
	BUNDLE  DESTINATION .
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

# Root helper binary; no Qt event loop, links libalpm and QtCore (JSON only).
add_executable(fenmu-helper
	src/helper/main.cpp
	include/protocol.hpp
)

target_include_directories(fenmu-helper
	PRIVATE
		${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(fenmu-helper
	PRIVATE
		Qt6::Core
		PkgConfig::LIBALPM
)

install(TARGETS fenmu-helper
	RUNTIME DESTINATION ${CMAKE_INSTALL_LIBEXECDIR}
)

install(FILES include/dev.vyrvel.fenmu.policy
	DESTINATION ${CMAKE_INSTALL_DATADIR}/polkit-1/actions/
)


target_compile_definitions(fenmu
				PRIVATE
				$<$<CONFIG:Debug>:FENMU_DEBUG>
				GIT_COMMIT="${GIT_COMMIT}"
				GIT_BRANCH="${GIT_BRANCH}"
				BUILD_TYPE="$<CONFIG>"
)
