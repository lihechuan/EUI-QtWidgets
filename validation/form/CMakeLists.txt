cmake_minimum_required(VERSION 3.20)
project(EUIFormCheck LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
if(MSVC)
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    set(CMAKE_CL_SHOWINCLUDES_PREFIX "Note: including file:")
    set(CMAKE_CXX_COMPILER_LAUNCHER "${Python3_EXECUTABLE};${CMAKE_CURRENT_SOURCE_DIR}/../spinbox/compile.py")
endif()

include(../WidgetChecks.cmake)

add_quick_check(upload_queue upload-queue.cpp)
add_quick_check(switch_guard switch-guard.cpp)
add_quick_check(switch_parity switch.cpp)

add_quick_check(select_layout select-layout.cpp)
add_quick_check(select_behavior select-behavior.cpp)
add_quick_check(select_popup select-popup.cpp)
add_quick_check(surface_parity surface.cpp)

add_quick_check(input_parity input.cpp)
add_quick_check(input_safety input-safety.cpp)
add_quick_check(input_pointer input-pointer.cpp)
add_quick_check(input_clear input-clear.cpp)
add_quick_check(input_hint input-hint.cpp)
add_quick_check(input_otp input-otp.cpp)
add_quick_check(input_tag input-tag.cpp)
add_quick_check(input_tag_layout input-tag-layout.cpp)
add_quick_check(input_tag_safety input-tag-safety.cpp)

add_quick_check(knob_safety knob-safety.cpp)
add_quick_check(knob_parity knob.cpp)
add_quick_check(knob_appearance knob-appearance.cpp)
add_quick_check(slider_clip slider-clip.cpp)

add_quick_check(form_field_events form-events.cpp)
add_quick_check(form_callback_safety form-safety.cpp)
add_quick_check(form_rule_parity form-rules.cpp)
add_quick_check(form_appearance form-appearance.cpp)

add_quick_check(file_picker file-picker.cpp)
add_quick_check(file_picker_safety file-picker-safety.cpp)
add_quick_check(file_picker_images file-picker-images.cpp)

set_target_properties(form_rule_parity PROPERTIES AUTOMOC ON)

if(QT_VERSION_MAJOR EQUAL 5)
    target_link_libraries(input_parity PRIVATE Qt5::QuickPrivate)
    target_link_libraries(form_appearance PRIVATE Qt5::QuickPrivate)
    target_link_libraries(file_picker_images PRIVATE Qt5::QuickPrivate)
endif()
