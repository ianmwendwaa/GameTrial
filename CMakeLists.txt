cmake_minimum_required(VERSION 3.19)
project(GameTrial LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)
find_package(Qt6 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_executable(GameTrial
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    highscoremanager.h highscoremanager.cpp
    player.h player.cpp
    collectables.h collectables.cpp
    gamescene.h gamescene.cpp
    x
)

target_link_libraries(GameTrial
    PRIVATE
        Qt::Core
        Qt::Widgets
)
target_link_libraries(GameTrial PRIVATE Qt6::Core)

include(GNUInstallDirs)

install(TARGETS GameTrial
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET GameTrial
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
