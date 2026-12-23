add_executable(example src/main.cpp src/ExampleWindow.cpp src/ExampleUpdater.cpp src/ExampleUpdater.h src/ExampleCatalog.cpp src/ExampleData.cpp src/ExampleDataViews.cpp src/ExampleAvatarTable.cpp src/ExampleText.cpp src/ExampleButton.cpp src/ExampleIcon.cpp src/ExampleCore.cpp src/ExampleChoice.cpp src/ExampleForm.cpp src/ExamplePicker.cpp src/ExampleTreeChoice.cpp src/ExampleFormExtra.cpp src/ExampleFormField.cpp src/ExampleNavigationScroll.cpp src/ExampleNavigationFlow.cpp src/ExampleNavigationPalette.cpp src/ExampleNavigationMenu.cpp src/ExampleNavigationPanel.cpp src/ExampleSlider.cpp src/ExampleNumber.cpp src/ExampleChoiceGroup.cpp src/ExampleUpload.cpp src/ExampleFile.cpp src/ExampleColor.cpp src/ExampleList.cpp src/ExampleBasic.cpp src/ExampleLayout.cpp src/ExampleApi.cpp src/ExampleOverview.cpp src/ExampleFeedback.cpp src/ExampleEffects.cpp src/ExampleWorkbench.cpp example.qrc)
target_link_libraries(example PRIVATE EUI::Widgets)
target_compile_definitions(example PRIVATE EUI_VERSION="${PROJECT_VERSION}")
if(WIN32)
    configure_file(gallery.rc.in gallery.rc @ONLY)
    target_sources(example PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/gallery.rc")
    set_target_properties(example PROPERTIES WIN32_EXECUTABLE TRUE)
elseif(APPLE)
    set(icon "${PROJECT_SOURCE_DIR}/assets/eui-icon.icns")
    set_source_files_properties("${icon}" PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
    target_sources(example PRIVATE "${icon}")
    set_target_properties(example PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_ICON_FILE eui-icon.icns
        MACOSX_BUNDLE_BUNDLE_NAME "EUI Qt Widgets Gallery"
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
        MACOSX_BUNDLE_GUI_IDENTIFIER "cn.easy-ui.qtwidgets.gallery"
    )
endif()
