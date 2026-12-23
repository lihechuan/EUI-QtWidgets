# Validation executables consume a static archive and do not inherit its CMake link interface.
include("${CMAKE_CURRENT_LIST_DIR}/../cmake/FindEuiPdf.cmake")
eui_find_pdf(${QT_VERSION_MAJOR})
if(TARGET Qt${QT_VERSION_MAJOR}::Pdf)
    list(APPEND EUI_WIDGETS_LIBRARY Qt${QT_VERSION_MAJOR}::Pdf)
endif()
