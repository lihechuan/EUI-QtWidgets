file(GLOB_RECURSE EUI_SOURCES CONFIGURE_DEPENDS *.cpp *.h)
add_library(EUIWidgets STATIC ${EUI_SOURCES} eui.qrc)
add_library(EUI::Widgets ALIAS EUIWidgets)
set_target_properties(EUIWidgets PROPERTIES EXPORT_NAME Widgets)

target_include_directories(EUIWidgets PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
    "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/EUI>"
)
target_link_libraries(EUIWidgets PUBLIC
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Network
    Qt${QT_VERSION_MAJOR}::PrintSupport
)

if(EUI_HAS_PDF)
    target_link_libraries(EUIWidgets PRIVATE Qt${QT_VERSION_MAJOR}::Pdf)
    target_compile_definitions(EUIWidgets PRIVATE EUI_HAS_PDF)
endif()
if(TARGET Qt${QT_VERSION_MAJOR}::GuiPrivate)
    target_link_libraries(EUIWidgets PRIVATE "$<BUILD_INTERFACE:Qt${QT_VERSION_MAJOR}::GuiPrivate>")
endif()

if(EUI_WITH_WEBENGINE)
    target_link_libraries(EUIWidgets PUBLIC
        Qt${QT_VERSION_MAJOR}::WebEngineWidgets
        Qt${QT_VERSION_MAJOR}::WebChannel
    )
    target_compile_definitions(EUIWidgets PUBLIC EUI_WITH_WEBENGINE)
endif()
if(EUI_WITH_MULTIMEDIA)
    target_link_libraries(EUIWidgets PUBLIC Qt${QT_VERSION_MAJOR}::MultimediaWidgets)
    target_compile_definitions(EUIWidgets PUBLIC EUI_WITH_MULTIMEDIA)
endif()
