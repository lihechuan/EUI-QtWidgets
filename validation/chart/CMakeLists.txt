cmake_minimum_required(VERSION 3.20)
project(ChartParity LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

include(../WidgetChecks.cmake)

add_quick_check(chart_parity main.cpp)

add_executable(echarts_clear echarts-clear.cpp)
set_target_properties(echarts_clear PROPERTIES AUTOMOC ON)
target_include_directories(echarts_clear PRIVATE ../../source)
target_link_libraries(echarts_clear PRIVATE ${eui_check_libraries} Qt${QT_VERSION_MAJOR}::Test)

add_quick_check(chart_candidate main.cpp ../../source/controls/data/EChart.cpp)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../../build/chart-before/EChart.cpp")
    add_quick_check(chart_baseline main.cpp ../../build/chart-before/EChart.cpp)
    target_include_directories(chart_baseline PRIVATE ../../source/controls/data)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../../build/chart-examples.cpp")
    add_library(chart_examples OBJECT ../../build/chart-examples.cpp)
    target_include_directories(chart_examples PRIVATE ../../source)
    target_compile_options(chart_examples PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
    target_link_libraries(chart_examples PRIVATE
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Network
        Qt${QT_VERSION_MAJOR}::PrintSupport
    )
endif()
