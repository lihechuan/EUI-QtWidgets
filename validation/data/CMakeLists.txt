cmake_minimum_required(VERSION 3.20)
project(EUIDataCheck LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
if(MSVC)
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    set(CMAKE_CL_SHOWINCLUDES_PREFIX "Note: including file:")
    set(CMAKE_CXX_COMPILER_LAUNCHER "${Python3_EXECUTABLE};${CMAKE_CURRENT_SOURCE_DIR}/../spinbox/compile.py")
endif()

include(../WidgetChecks.cmake)

add_widget_check(table_rows table-rows.cpp)
add_widget_check(table_export table-export.cpp)

add_quick_check(planning_interaction planning.cpp)
add_quick_check(calendar_parity calendar.cpp)
add_quick_check(timeline_parity timeline.cpp)

add_quick_check(card_parity card.cpp)
add_quick_check(empty_result_parity empty-result.cpp)
add_quick_check(empty_image_parity empty-image.cpp)
add_quick_check(status_view_parity status-view.cpp)
add_quick_check(skeleton_parity skeleton.cpp)

add_quick_check(avatar_parity avatar.cpp)
add_quick_check(avatar_group_parity avatar-group.cpp)
add_quick_check(image_parity image.cpp)
add_quick_check(image_viewer_parity image-viewer.cpp)
add_quick_check(image_native_regression image-native.cpp)

add_quick_check(tag_parity tag.cpp)
add_quick_check(badge_parity badge.cpp)
add_quick_check(statistic_parity statistic.cpp)
add_quick_check(descriptions_parity descriptions.cpp)
add_quick_check(segmented_parity segmented.cpp)
add_quick_check(collapse_parity collapse.cpp)

add_quick_check(compare_parity compare.cpp)
add_quick_check(inplace_parity inplace.cpp)
add_quick_check(deferred_parity deferred.cpp)
add_quick_check(infinite_scroll_parity infinite-scroll.cpp)

add_quick_check(list_parity list.cpp)
add_quick_check(listbox_parity listbox.cpp)
add_quick_check(listitem_parity listitem.cpp)
add_quick_check(pagination_default pagination-default.cpp)
add_quick_check(meter_parity meter.cpp)

add_quick_check(terminal_parity terminal.cpp)
add_quick_check(code_view_parity code-view.cpp)
add_quick_check(watermark_parity watermark.cpp)
add_quick_check(qrcode_parity qrcode.cpp)

add_quick_check(text_fallback text-fallback.cpp)
add_quick_check(text_color text-color.cpp)
add_quick_check(text_order text-order.cpp)
add_quick_check(link_parity link.cpp)
add_quick_check(link_appearance link-appearance.cpp)

add_quick_check(icon_parity icon.cpp)
add_quick_check(icon_safety icon-safety.cpp)
add_quick_check(rotating_icon_parity rotating-icon.cpp)
add_quick_check(rotating_icon_images rotating-icon-images.cpp)
add_quick_check(rotating_icon_safety rotating-icon-safety.cpp)
add_quick_check(rotating_icon_input rotating-icon-input.cpp)

set_target_properties(link_parity PROPERTIES AUTOMOC ON)

foreach(target IN ITEMS rotating_icon_parity rotating_icon_images rotating_icon_input text_order)
    target_link_libraries(${target} PRIVATE Qt${QT_VERSION_MAJOR}::QuickPrivate)
endforeach()
