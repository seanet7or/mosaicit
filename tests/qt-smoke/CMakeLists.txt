cmake_minimum_required(VERSION 3.25)
project(MosaicItPhase31Smoke LANGUAGES CXX)

if(NOT WIN32 OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC"
   OR NOT MSVC_TOOLSET_VERSION STREQUAL "143" OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "Use the MSVC v143 x64 toolchain on Windows.")
endif()

find_package(Qt6 6.12 REQUIRED COMPONENTS Core Gui Widgets Test LinguistTools)
if(NOT Qt6_VERSION VERSION_LESS "6.13")
    message(FATAL_ERROR "This probe targets Qt 6.12.x, found ${Qt6_VERSION}.")
endif()

# Console subsystem so that the calling shell receives the test evidence.
add_executable(phase31_smoke main.cpp smoke_window.ui smoke.qrc)
set_target_properties(phase31_smoke PROPERTIES AUTOMOC ON AUTOUIC ON AUTORCC ON)
target_compile_features(phase31_smoke PRIVATE cxx_std_17)
target_compile_definitions(phase31_smoke PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
target_link_libraries(phase31_smoke PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets user32)

message(STATUS "Qt ${Qt6_VERSION}, MSVC ${MSVC_VERSION}, toolset v${MSVC_TOOLSET_VERSION}")

enable_testing()
add_test(NAME qt_windows_x64 COMMAND phase31_smoke -platform windows)
set_tests_properties(qt_windows_x64 PROPERTIES
    ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>"
    TIMEOUT 20
)
