cmake_minimum_required(VERSION 3.19)
project(PainProject LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS
    Core
    Widgets
    PrintSupport
)

qt_standard_project_setup()

qt_add_executable(PainProject
    WIN32
    MACOSX_BUNDLE

    main.cpp
    mainwindow.cpp
    mainwindow.h
    paintcanvas.cpp
    paintcanvas.h
)

target_link_libraries(PainProject
    PRIVATE
        Qt6::Core
        Qt6::Widgets
        Qt6::PrintSupport
)

install(TARGETS PainProject
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET PainProject
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)

install(SCRIPT ${deploy_script})