cmake_minimum_required(VERSION 3.19)
project(DDNSNow-Qt LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network SvgWidgets)

qt_standard_project_setup()

qt_add_executable(DDNSNow-Qt
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    ddnsconfig.cpp
    ddnsconfig.h
    systrayicon.h systrayicon.cpp

)

qt_add_resources(DDNSNow-Qt
    PREFIX "/"
    FILES
        assets/check.svg
        assets/x.svg
        assets/icon-512.png
)

target_link_libraries(DDNSNow-Qt
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Network
        Qt::SvgWidgets
)

include(GNUInstallDirs)

install(TARGETS DDNSNow-Qt
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET DDNSNow-Qt
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
