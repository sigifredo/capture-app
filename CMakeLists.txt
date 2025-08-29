cmake_minimum_required(VERSION 3.30)

project(captureapp VERSION 0.1.1 LANGUAGES CXX)

include(config/build.cmake)

find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia)
find_package(OpenCV REQUIRED)

include_directories(include ${PROJECT_BINARY_DIR}/include/)

set(PROJECT_SOURCES
    include/CaptureController.hpp
    include/MainWindow.hpp
    src/CaptureController.cpp
    src/main.cpp
    src/MainWindow.cpp
)

qt_add_executable(captureapp
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}
)

target_link_libraries(captureapp PRIVATE Qt6::Widgets Qt6::Multimedia ${OpenCV_LIBS})
qt_finalize_executable(captureapp)
