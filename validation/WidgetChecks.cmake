find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS
    Widgets Network PrintSupport WebEngineWidgets WebChannel MultimediaWidgets Quick Test
)

include("${CMAKE_CURRENT_LIST_DIR}/WidgetLibrary.cmake")
set(eui_check_libraries
    "${EUI_WIDGETS_LIBRARY}"
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Network
    Qt${QT_VERSION_MAJOR}::PrintSupport
    Qt${QT_VERSION_MAJOR}::WebEngineWidgets
    Qt${QT_VERSION_MAJOR}::WebChannel
    Qt${QT_VERSION_MAJOR}::MultimediaWidgets
)

function(add_widget_check target)
    add_executable(${target} ${ARGN})
    target_include_directories(${target} PRIVATE ../../source)
    target_compile_options(${target} PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
    target_link_libraries(${target} PRIVATE ${eui_check_libraries})
endfunction()

function(add_quick_check target)
    add_widget_check(${target} ${ARGN})
    target_link_libraries(${target} PRIVATE Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)
endfunction()
