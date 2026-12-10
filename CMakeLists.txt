cmake_minimum_required(VERSION 3.19)
project(Fenmu LANGUAGES CXX)

if(NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
	set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS
								Release Debug RelWithDebInfo MinSizeRel)
endif()

set(CMAKE_CXX_FLAGS_RELEASE "-O2")
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
	set(CMAKE_INSTALL_PREFIX "/usr" CACHE PATH "Install prefix" FORCE)
endif()

include(GNUInstallDirs)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)
find_package(PolkitQt6-1 REQUIRED COMPONENTS Core)
find_package(PkgConfig REQUIRED)

pkg_check_modules(LIBALPM REQUIRED IMPORTED_TARGET libalpm)

qt_standard_project_setup()

qt_add_executable(Fenmu
	src/main.cpp
	src/mainwindow.cpp
	include/mainwindow.hpp
	include/mainwindow.ui
	include/packagemanager.hpp
	src/packagemanager.cpp
)

set_target_properties(Fenmu PROPERTIES
				AUTOUIC_SEARCH_PATHS ${CMAKE_CURRENT_SOURCE_DIR}/include
)
set_target_properties(Fenmu PROPERTIES OUTPUT_NAME "fenmu")

target_link_libraries(Fenmu
	PRIVATE
		PolkitQt6-1::Core
		Qt6::Core
		Qt6::Widgets
		PkgConfig::LIBALPM
)

target_include_directories(Fenmu
	PRIVATE
		${CMAKE_CURRENT_SOURCE_DIR}/include
)

install(TARGETS Fenmu
	BUNDLE  DESTINATION .
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES include/dev.vyrvel.polkit.fenmu.policy
	DESTINATION ${CMAKE_INSTALL_DATADIR}/polkit-1/actions/
)


target_compile_definitions(Fenmu
				PRIVATE $<$<CONFIG:Debug>:FENMU_DEBUG>)
