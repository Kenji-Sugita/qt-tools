qt_add_executable(ChatInstructor main.cpp)
qt_add_qml_module(ChatInstructor
    URI ChatInstructor
    QML_FILES Main.qml
    SOURCES ../include/instructionstore.h instructionstore.cpp
)
target_include_directories(ChatInstructor PRIVATE ../include)
target_link_libraries(ChatInstructor PRIVATE Qt6::Quick Qt6::QuickControls2)
set_target_properties(ChatInstructor PROPERTIES WIN32_EXECUTABLE ON MACOSX_BUNDLE ON)
