cmake_minimum_required(VERSION 3.21)
project(LocalTextEditor LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_add_executable(local-text-editor WIN32 src/main.cpp src/document.cpp src/editorwindow.cpp)
target_compile_features(local-text-editor PRIVATE cxx_std_17)
target_link_libraries(local-text-editor PRIVATE Qt6::Widgets)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
