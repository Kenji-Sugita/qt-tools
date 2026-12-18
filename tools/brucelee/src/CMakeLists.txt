qt_add_executable(BruceLeeQuotes
    main.cpp
    quotewindow.cpp
    ../include/quotewindow.h
)
target_include_directories(BruceLeeQuotes PRIVATE ../include)
target_link_libraries(BruceLeeQuotes PRIVATE Qt6::Widgets)
set_target_properties(BruceLeeQuotes PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
    MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
    MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
)
