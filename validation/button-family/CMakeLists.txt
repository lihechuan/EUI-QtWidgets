cmake_minimum_required(VERSION 3.20)
project(EUIButtonFamilyCheck LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set_source_files_properties(../../source/controls/basic/EBasic.h PROPERTIES SKIP_AUTOMOC ON)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(CMAKE_CL_SHOWINCLUDES_PREFIX "Note: including file:")
set(CMAKE_CXX_COMPILER_LAUNCHER "${Python3_EXECUTABLE};${CMAKE_CURRENT_SOURCE_DIR}/../spinbox/compile.py")
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network PrintSupport WebEngineWidgets WebChannel MultimediaWidgets Quick Test)
include(../WidgetLibrary.cmake)
add_executable(button_family_behavior behavior.cpp)
target_include_directories(button_family_behavior PRIVATE ../../source)
target_compile_options(button_family_behavior PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(button_family_behavior PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(button_family_images images.cpp)
target_include_directories(button_family_images PRIVATE ../../source)
target_compile_options(button_family_images PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(button_family_images PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test Qt${QT_VERSION_MAJOR}::QuickPrivate)

add_executable(button_family_input input.cpp)
target_include_directories(button_family_input PRIVATE ../../source)
target_compile_options(button_family_input PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(button_family_input PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(button_family_safety safety.cpp)
target_include_directories(button_family_safety PRIVATE ../../source)
target_compile_options(button_family_safety PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(button_family_safety PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Test)

add_library(button_family_candidate OBJECT ../../source/controls/basic/EBasic.cpp)
target_include_directories(button_family_candidate PRIVATE ../../source)
target_compile_options(button_family_candidate PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(button_family_candidate PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick)

add_executable(button_family_notifications notifications.cpp)
target_include_directories(button_family_notifications PRIVATE ../../source)
target_compile_options(button_family_notifications PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(button_family_notifications PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(button_family_qt_boundary qt-boundary.cpp)
target_compile_options(button_family_qt_boundary PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(button_family_qt_boundary PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Test)

foreach(mode IN ITEMS behavior images input safety notifications)
    add_executable(button_family_${mode}_candidate ${mode}.cpp ../../source/controls/basic/EBasic.cpp)
    target_include_directories(button_family_${mode}_candidate PRIVATE ../../source)
    target_compile_options(button_family_${mode}_candidate PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
    target_link_libraries(button_family_${mode}_candidate PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)
endforeach()
target_link_libraries(button_family_images_candidate PRIVATE Qt${QT_VERSION_MAJOR}::QuickPrivate)

add_executable(button_family_images_shadow_candidate images.cpp ../../source/controls/basic/EBasic.cpp ../../build/button-shadow-candidate.cpp)
target_include_directories(button_family_images_shadow_candidate PRIVATE ../../source ../../source/controls/effects)
target_compile_options(button_family_images_shadow_candidate PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(button_family_images_shadow_candidate PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test Qt${QT_VERSION_MAJOR}::QuickPrivate)

add_executable(button_family_loader_probe loader-probe.cpp)
target_compile_options(button_family_loader_probe PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(button_family_loader_probe PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(button_family_standard standard.cpp)
target_include_directories(button_family_standard PRIVATE ../../source)
target_compile_options(button_family_standard PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(button_family_standard PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(button_family_checkable_prototype checkable-prototype.cpp)
target_include_directories(button_family_checkable_prototype PRIVATE ../../source)
target_compile_options(button_family_checkable_prototype PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(button_family_checkable_prototype PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../build/main6-frozen-before-main7/EUIWidgets-qt${QT_VERSION_MAJOR}.lib" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_library(button_standard_moc_failure OBJECT EXCLUDE_FROM_ALL ../../build/button-standard-moc-failure.cpp)
target_link_libraries(button_standard_moc_failure PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

add_library(button_main7_objects OBJECT ../../build/button-main7-candidate/source/controls/basic/EBasic.cpp ../../build/button-main7-candidate/source/controls/basic/EBasic.h)
target_include_directories(button_main7_objects PRIVATE ../../build/button-main7-candidate/source)
target_compile_options(button_main7_objects PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(button_main7_objects PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick)

add_executable(button_family_accessibility_probe accessibility-probe.cpp)
target_compile_options(button_family_accessibility_probe PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(button_family_accessibility_probe PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

target_link_libraries(button_family_accessibility_probe PRIVATE Qt${QT_VERSION_MAJOR}::GuiPrivate)

target_link_libraries(button_family_checkable_prototype PRIVATE Qt${QT_VERSION_MAJOR}::GuiPrivate)

target_include_directories(button_family_checkable_prototype BEFORE PRIVATE ../../build/main6-frozen-before-main7/source)

foreach(target IN ITEMS button_family_accessibility button_family_accessibility_candidate)
    add_executable(${target} accessibility.cpp)
    target_include_directories(${target} PRIVATE ../../source)
    target_compile_options(${target} PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
    target_link_libraries(${target} PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test Qt${QT_VERSION_MAJOR}::GuiPrivate)
endforeach()
target_sources(button_family_accessibility_candidate PRIVATE ../../build/button-main7-candidate/source/controls/basic/EBasic.cpp)

set_source_files_properties(../../build/button-main7-candidate/source/controls/basic/EBasic.h PROPERTIES SKIP_AUTOMOC ON)
