cmake_minimum_required(VERSION 3.20)

project(SACoopLinuxLauncher VERSION 0.8.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets LinguistTools)

add_executable(sa-coop-launcher main.cpp NativeServerPanel.h Theme.h)

target_link_libraries(sa-coop-launcher PRIVATE Qt6::Widgets)

include(GNUInstallDirs)

file(
    RELATIVE_PATH SA_COOP_TOOLS_RELATIVE
    "${CMAKE_INSTALL_FULL_BINDIR}"
    "${CMAKE_INSTALL_FULL_DATADIR}/sa-coop-linux"
)

target_compile_definitions(
    sa-coop-launcher PRIVATE
    SA_COOP_TOOLS_RELATIVE="${SA_COOP_TOOLS_RELATIVE}"
)

install(
    TARGETS sa-coop-launcher
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
)

install(
    PROGRAMS
        ../run.sh
        ../game_language.py
        ../cli_i18n.py
        ../install.py
        ../verify.py
        ../update.py
        ../uninstall.py
        ../doctor.py
    DESTINATION "${CMAKE_INSTALL_DATADIR}/sa-coop-linux"
)

install(
    FILES sa-coop-launcher.desktop
    DESTINATION "${CMAKE_INSTALL_DATADIR}/applications"
)


qt_add_translations(sa-coop-launcher
    TS_FILES translations/launcher_pt_BR.ts
        translations/launcher_ru_RU.ts
    RESOURCE_PREFIX "/i18n"
)


qt_add_resources(
    sa-coop-launcher "sa_coop_brand"
    PREFIX "/brand"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}/fonts"
    FILES fonts/UnifrakturCook-Bold.ttf
)

install(
    FILES fonts/OFL.txt
    DESTINATION "${CMAKE_INSTALL_DATADIR}/licenses/sa-coop"
    RENAME UnifrakturCook-OFL.txt
)
