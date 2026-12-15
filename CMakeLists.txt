cmake_minimum_required(VERSION 3.16)

project(rendercutest VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Multimedia GuiPrivate)

qt_standard_project_setup(REQUIRES 6.10)

# Content of downloaded design from Figma to Qt or similar
if (EXISTS "${CMAKE_CURRENT_LIST_DIR}/importedcontent/CMakeLists.txt")
    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/importedcontent)
endif()

qt_add_executable(apprendercutest
    main.cpp
)

# qt_add_qml_module(cuterenderer
#     URI cuterenderer
#     SOURCES qtquickrenderer.h qtquickrenderer.cpp
#     renderworker.h renderworker.cpp
#     renderthread.h renderthread.cpp
#     SOURCES renderedframeimageprovider.h renderedframeimageprovider.cpp
# )

qt_add_qml_module(apprendercutest
    URI rendercutest
    QML_FILES Main.qml
    SOURCES qtquickrenderer.h qtquickrenderer.cpp
    renderworker.h renderworker.cpp
    renderthread.h renderthread.cpp
    QML_FILES Sandbox.qml
    SOURCES renderedframeimageprovider.h renderedframeimageprovider.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(apprendercutest PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.apprendercutest
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(apprendercutest
    PRIVATE Qt6::Quick Qt6::GuiPrivate Qt6::Multimedia
)

install(TARGETS apprendercutest
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
