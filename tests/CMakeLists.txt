find_package(Qt6 REQUIRED COMPONENTS Test)
add_executable(editor-checks checks.cpp ../src/editorwindow.cpp)
target_include_directories(editor-checks PRIVATE ../src)
target_compile_features(editor-checks PRIVATE cxx_std_17)
target_link_libraries(editor-checks PRIVATE Qt6::Widgets Qt6::Test)

add_test(NAME editor-checks COMMAND editor-checks)
set_tests_properties(editor-checks PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
