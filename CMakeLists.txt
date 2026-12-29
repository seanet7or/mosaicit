cmake_minimum_required(VERSION 3.25)
project(MosaicIt LANGUAGES CXX RC)

if(NOT WIN32 OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC"
   OR NOT MSVC_TOOLSET_VERSION STREQUAL "143"
   OR NOT MSVC_CXX_ARCHITECTURE_ID STREQUAL "x64"
   OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "Use the native Windows x64 toolchain of MSVC 2022 (v143).")
endif()

find_package(Qt6 6.12 REQUIRED COMPONENTS Widgets LinguistTools ToolsTools)
if(NOT Qt6_VERSION VERSION_LESS "6.13")
    message(FATAL_ERROR "This build targets Qt 6.12.x, found ${Qt6_VERSION}.")
endif()
message(STATUS "MosaicIt: Qt ${Qt6_VERSION}, MSVC ${MSVC_VERSION} v${MSVC_TOOLSET_VERSION}, ${MSVC_CXX_ARCHITECTURE_ID}")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/$<CONFIG>")

add_library(mosaicit_ui OBJECT
    aboutdlg.cpp aboutdlg.h aboutdlg.ui
    appsettings.cpp appsettings.h
    builddatabasedlg.cpp builddatabasedlg.h builddatabasedlg.ui
    createmosaicdlg.cpp createmosaicdlg.h createmosaicdlg.ui
    editdatabasedlg.cpp editdatabasedlg.h editdatabasedlg.ui
    indexdirdlg.cpp indexdirdlg.h indexdirdlg.ui
    indexfilesthread.cpp indexfilesthread.h
    mainwindow.cpp mainwindow.h mainwindow.ui
    mosaicdetailsdlg.cpp mosaicdetailsdlg.h mosaicdetailsdlg.ui
    newdatabasedlg.cpp newdatabasedlg.h newdatabasedlg.ui
    picturedatabase.cpp picturedatabase.h
    pictureinfo.cpp pictureinfo.h
    processimagesthread.cpp processimagesthread.h
    rendermosaicdlg.cpp rendermosaicdlg.h rendermosaicdlg.ui
    rendermosaicthread.cpp rendermosaicthread.h
    updatedatabasedlg.cpp updatedatabasedlg.h updatedatabasedlg.ui
    window.cpp window.h
    res.qrc res/resources.qrc
)
set_target_properties(mosaicit_ui PROPERTIES AUTOMOC ON AUTOUIC ON AUTORCC ON)
target_include_directories(mosaicit_ui PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mosaicit_ui PUBLIC Qt6::Widgets)

add_executable(MosaicIt WIN32 main.cpp appicon.rc)
target_link_libraries(MosaicIt PRIVATE mosaicit_ui)
# Allow launching the development build from Explorer without a global Qt PATH.
file(GENERATE OUTPUT "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/MosaicIt.cmd" CONTENT
"@echo off
setlocal
set \"PATH=$<SHELL_PATH:$<TARGET_FILE_DIR:Qt6::Core>>;%PATH%\"
start \"\" \"%~dp0MosaicIt.exe\"
" NEWLINE_STYLE WIN32)

add_executable(starthelp WIN32 starthelp/main.cpp starthelp/appicon.rc)
target_include_directories(starthelp PRIVATE starthelp)
target_link_libraries(starthelp PRIVATE Qt6::Core)

include(cmake/Manuals.cmake)
add_custom_command(
    OUTPUT "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/mosaicit_de.qm"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
    COMMAND Qt6::lrelease "${CMAKE_CURRENT_SOURCE_DIR}/mosaicit_de.ts"
            -qm "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/mosaicit_de.qm"
    DEPENDS mosaicit_de.ts
    VERBATIM
)
add_custom_target(mosaicit_translations DEPENDS "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/mosaicit_de.qm")
add_dependencies(MosaicIt starthelp mosaicit_manuals mosaicit_translations)

include(CTest)
if(BUILD_TESTING)
    find_package(Qt6 6.12 REQUIRED COMPONENTS Test Help)
    add_executable(mosaicit_startup_test tests/startup.cpp)
    set_target_properties(mosaicit_startup_test PROPERTIES AUTOMOC ON)
    target_link_libraries(mosaicit_startup_test PRIVATE mosaicit_ui Qt6::Test Qt6::Help)
    add_dependencies(mosaicit_startup_test MosaicIt)
    set(test_dir "${CMAKE_CURRENT_BINARY_DIR}/Working directory with spaces")
    file(MAKE_DIRECTORY "${test_dir}")
    add_test(NAME mosaicit_startup COMMAND mosaicit_startup_test -platform windows
             -o -,txt -o "startup-$<CONFIG>.txt,txt"
             WORKING_DIRECTORY "${test_dir}")
    set_tests_properties(mosaicit_startup PROPERTIES
        ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>"
        TIMEOUT 30
    )
endif()
