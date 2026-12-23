cmake_minimum_required(VERSION 3.20)
project(EUI-QtWidgets VERSION 1.5.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(EUI_EXAMPLES_DEFAULT OFF)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(EUI_EXAMPLES_DEFAULT ON)
    if(NOT DEFINED CMAKE_RUNTIME_OUTPUT_DIRECTORY)
        set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin/${CMAKE_BUILD_TYPE}")
    endif()
endif()
option(EUI_BUILD_EXAMPLES "Build the Widgets Gallery" ${EUI_EXAMPLES_DEFAULT})
option(EUI_WITH_WEBENGINE "Build the Apache ECharts widget" ON)
option(EUI_WITH_MULTIMEDIA "Build the media player widget" ON)

if(MSVC)
    add_compile_options(/utf-8 /W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Network PrintSupport)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network PrintSupport)
if(EUI_WITH_WEBENGINE)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS WebEngineWidgets WebChannel)
endif()
if(EUI_WITH_MULTIMEDIA)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS MultimediaWidgets)
endif()

include(cmake/FindEuiPdf.cmake)
eui_find_pdf(${QT_VERSION_MAJOR})
if(TARGET Qt${QT_VERSION_MAJOR}::Pdf)
    set(EUI_HAS_PDF ON)
else()
    set(EUI_HAS_PDF OFF)
endif()

include(GNUInstallDirs)
add_subdirectory(source)
if(EUI_BUILD_EXAMPLES)
    add_subdirectory(example)
endif()

include(CMakePackageConfigHelpers)
set(eui_archive_destination "${CMAKE_INSTALL_LIBDIR}$<$<NOT:$<CONFIG:Release>>:/$<CONFIG>>")
install(TARGETS EUIWidgets EXPORT EUIQtWidgetsTargets ARCHIVE DESTINATION "${eui_archive_destination}")
if(MSVC)
    set(eui_symbols_dir "${CMAKE_CURRENT_BINARY_DIR}/symbols/$<CONFIG>")
    set_target_properties(EUIWidgets PROPERTIES
        COMPILE_PDB_NAME EUIWidgets
        COMPILE_PDB_OUTPUT_DIRECTORY "${eui_symbols_dir}"
    )
    install(FILES "${eui_symbols_dir}/EUIWidgets.pdb" DESTINATION "${eui_archive_destination}" OPTIONAL)
endif()
install(DIRECTORY source/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/EUI FILES_MATCHING PATTERN "*.h")
install(EXPORT EUIQtWidgetsTargets NAMESPACE EUI:: DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/EUIQtWidgets)

configure_package_config_file(cmake/EUIQtWidgetsConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/EUIQtWidgetsConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/EUIQtWidgets
)
write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/EUIQtWidgetsConfigVersion.cmake"
    COMPATIBILITY SameMajorVersion
)
install(FILES
    cmake/FindEuiPdf.cmake
    "${CMAKE_CURRENT_BINARY_DIR}/EUIQtWidgetsConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/EUIQtWidgetsConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/EUIQtWidgets
)
