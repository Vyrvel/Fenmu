cmake_minimum_required(VERSION 3.19)
project(Fenmu LANGUAGES CXX)

if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "/usr" CACHE PATH "Install prefix" FORCE)
endif()

include(GNUInstallDirs)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools)
find_package(PolkitQt6-1 REQUIRED COMPONENTS Core)
find_package(PkgConfig REQUIRED)

pkg_check_modules(LIBALPM REQUIRED IMPORTED_TARGET libalpm)

qt_standard_project_setup()

qt_add_executable(Fenmu
    main.cpp
    mainwindow.cpp
    mainwindow.hpp
    mainwindow.ui
    packagemanager.hpp
    packagemanager.cpp
    errorPopup.ui
)

set_target_properties(Fenmu PROPERTIES OUTPUT_NAME "fenmu")

qt_add_translations(Fenmu
    TS_FILES Fenmu_en_US.ts
)

target_link_libraries(Fenmu
    PRIVATE
        PolkitQt6-1::Core
        Qt6::Core
        Qt6::Widgets
        PkgConfig::LIBALPM
)

install(TARGETS Fenmu
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES dev.vyrvel.polkit.fenmu.policy
    DESTINATION ${CMAKE_INSTALL_DATADIR}/polkit-1/actions/
)
