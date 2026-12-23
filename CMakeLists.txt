cmake_minimum_required(VERSION 3.19)
project(FoundAndLost LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools)

qt_standard_project_setup()

qt_add_executable(FoundAndLost
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    item.h
    validation.h
    validation.cpp
    itemform.h
    itemform.cpp
    storage.h
    storage.cpp
    search.h
    search.cpp
    browsepage.h
    browsepage.cpp
    editdialog.h
    editdialog.cpp
    dashboardpage.h
    dashboardpage.cpp
)

qt_add_translations(
    TARGETS FoundAndLost
    TS_FILES FoundAndLost_en_IO.ts
)

target_link_libraries(FoundAndLost
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS FoundAndLost
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET FoundAndLost
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
