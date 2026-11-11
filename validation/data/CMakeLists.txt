cmake_minimum_required(VERSION 3.20)
project(EUIDataCheck LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
if(MSVC)
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    set(CMAKE_CL_SHOWINCLUDES_PREFIX "Note: including file:")
    set(CMAKE_CXX_COMPILER_LAUNCHER "${Python3_EXECUTABLE};${CMAKE_CURRENT_SOURCE_DIR}/../spinbox/compile.py")
endif()
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network PrintSupport WebEngineWidgets WebChannel MultimediaWidgets Quick Test)
add_executable(card_parity card.cpp)
target_include_directories(card_parity PRIVATE ../../source)
target_compile_options(card_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(card_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)


add_executable(empty_result_parity empty-result.cpp)
target_include_directories(empty_result_parity PRIVATE ../../source)
target_compile_options(empty_result_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(empty_result_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)


add_executable(empty_image_parity empty-image.cpp)
target_include_directories(empty_image_parity PRIVATE ../../source)
target_compile_options(empty_image_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(empty_image_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)



add_executable(avatar_parity avatar.cpp)
target_include_directories(avatar_parity PRIVATE ../../source)
target_compile_options(avatar_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(avatar_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)



add_executable(avatar_group_parity avatar-group.cpp)
target_include_directories(avatar_group_parity PRIVATE ../../source)
target_compile_options(avatar_group_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(avatar_group_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)



add_executable(image_parity image.cpp)
target_include_directories(image_parity PRIVATE ../../source)
target_compile_options(image_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(image_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(image_viewer_parity image-viewer.cpp)
target_include_directories(image_viewer_parity PRIVATE ../../source)
target_compile_options(image_viewer_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(image_viewer_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(image_native_regression image-native.cpp)
target_include_directories(image_native_regression PRIVATE ../../source)
target_compile_options(image_native_regression PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(image_native_regression PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(tag_parity tag.cpp)
target_include_directories(tag_parity PRIVATE ../../source)
target_compile_options(tag_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(tag_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(badge_parity badge.cpp)
target_include_directories(badge_parity PRIVATE ../../source)
target_compile_options(badge_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(badge_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(statistic_parity statistic.cpp)
target_include_directories(statistic_parity PRIVATE ../../source)
target_compile_options(statistic_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(statistic_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(skeleton_parity skeleton.cpp)
target_include_directories(skeleton_parity PRIVATE ../../source)
target_compile_options(skeleton_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(skeleton_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(descriptions_parity descriptions.cpp)
target_include_directories(descriptions_parity PRIVATE ../../source)
target_compile_options(descriptions_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(descriptions_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(segmented_parity segmented.cpp)
target_include_directories(segmented_parity PRIVATE ../../source)
target_compile_options(segmented_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(segmented_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(collapse_parity collapse.cpp)
target_include_directories(collapse_parity PRIVATE ../../source)
target_compile_options(collapse_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(collapse_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(timeline_parity timeline.cpp)
target_include_directories(timeline_parity PRIVATE ../../source)
target_compile_options(timeline_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(timeline_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(status_view_parity status-view.cpp)
target_include_directories(status_view_parity PRIVATE ../../source)
target_compile_options(status_view_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(status_view_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(compare_parity compare.cpp)
target_include_directories(compare_parity PRIVATE ../../source)
target_compile_options(compare_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(compare_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(inplace_parity inplace.cpp)
target_include_directories(inplace_parity PRIVATE ../../source)
target_compile_options(inplace_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(inplace_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(deferred_parity deferred.cpp)
target_include_directories(deferred_parity PRIVATE ../../source)
target_compile_options(deferred_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(deferred_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)


add_executable(infinite_scroll_parity infinite-scroll.cpp)
target_include_directories(infinite_scroll_parity PRIVATE ../../source)
target_compile_options(infinite_scroll_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(infinite_scroll_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)


add_executable(terminal_parity terminal.cpp)
target_include_directories(terminal_parity PRIVATE ../../source)
target_compile_options(terminal_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(terminal_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)


add_executable(listbox_parity listbox.cpp)
target_include_directories(listbox_parity PRIVATE ../../source)
target_compile_options(listbox_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(listbox_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)


add_executable(meter_parity meter.cpp)
target_include_directories(meter_parity PRIVATE ../../source)
target_compile_options(meter_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(meter_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)


add_executable(listitem_parity listitem.cpp)
target_include_directories(listitem_parity PRIVATE ../../source)
target_compile_options(listitem_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(listitem_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)


add_executable(watermark_parity watermark.cpp)
target_include_directories(watermark_parity PRIVATE ../../source)
target_compile_options(watermark_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(watermark_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)



add_executable(qrcode_parity qrcode.cpp)
target_include_directories(qrcode_parity PRIVATE ../../source)
target_compile_options(qrcode_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(qrcode_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)



add_executable(text_fallback text-fallback.cpp)
target_include_directories(text_fallback PRIVATE ../../source)
target_compile_options(text_fallback PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(text_fallback PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(code_view_parity code-view.cpp)
target_include_directories(code_view_parity PRIVATE ../../source)
target_compile_options(code_view_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(code_view_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)



add_executable(list_parity list.cpp)
target_include_directories(list_parity PRIVATE ../../source)
target_compile_options(list_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(list_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)



add_executable(pagination_default pagination-default.cpp)
target_include_directories(pagination_default PRIVATE ../../source)
target_compile_options(pagination_default PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(pagination_default PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)




add_executable(calendar_parity calendar.cpp)
target_include_directories(calendar_parity PRIVATE ../../source)
target_compile_options(calendar_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(calendar_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)


add_executable(text_color text-color.cpp)
target_include_directories(text_color PRIVATE ../../source)
target_compile_options(text_color PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(text_color PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(icon_parity icon.cpp)
target_include_directories(icon_parity PRIVATE ../../source)
target_compile_options(icon_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(icon_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(icon_safety icon-safety.cpp)
target_include_directories(icon_safety PRIVATE ../../source)
target_compile_options(icon_safety PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(icon_safety PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(link_parity link.cpp)
target_include_directories(link_parity PRIVATE ../../source)
target_compile_options(link_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(link_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)
set_target_properties(link_parity PROPERTIES AUTOMOC ON)

add_executable(link_appearance link-appearance.cpp)
target_include_directories(link_appearance PRIVATE ../../source)
target_compile_options(link_appearance PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(link_appearance PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(rotating_icon_parity rotating-icon.cpp)
target_include_directories(rotating_icon_parity PRIVATE ../../source)
target_compile_options(rotating_icon_parity PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(rotating_icon_parity PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)
target_link_libraries(rotating_icon_parity PRIVATE Qt${QT_VERSION_MAJOR}::QuickPrivate)

add_executable(rotating_icon_images rotating-icon-images.cpp)
target_include_directories(rotating_icon_images PRIVATE ../../source)
target_compile_options(rotating_icon_images PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(rotating_icon_images PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test Qt${QT_VERSION_MAJOR}::QuickPrivate)

add_executable(rotating_icon_safety rotating-icon-safety.cpp)
target_include_directories(rotating_icon_safety PRIVATE ../../source)
target_compile_options(rotating_icon_safety PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(rotating_icon_safety PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)

add_executable(rotating_icon_input rotating-icon-input.cpp)
target_include_directories(rotating_icon_input PRIVATE ../../source)
target_compile_options(rotating_icon_input PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(rotating_icon_input PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test Qt${QT_VERSION_MAJOR}::QuickPrivate)

add_executable(text_order text-order.cpp)
target_include_directories(text_order PRIVATE ../../source)
target_compile_options(text_order PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(text_order PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test Qt${QT_VERSION_MAJOR}::QuickPrivate)
