cmake_minimum_required(VERSION 3.30)

project(captureapp VERSION 0.1.1 LANGUAGES CXX)

include(config/build.cmake)

find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets Multimedia OpenGL OpenGLWidgets Concurrent)
find_package(OpenCV REQUIRED)

include_directories(include ${PROJECT_BINARY_DIR}/include/)

set(PROJECT_SOURCES
    include/CameraFactory.hpp
    include/CaptureController.hpp
    include/ICamera.hpp
    include/MainWindow.hpp
    include/ParticlesView.hpp
    include/ParticleSystem.hpp
    include/RtspCamera.hpp
    include/RtspOptions.hpp
    include/Silhouette.hpp
    src/CameraFactory.cpp
    src/CaptureController.cpp
    src/cv_qt_utils.cpp
    src/main.cpp
    src/MainWindow.cpp
    src/ParticlesView.cpp
    src/ParticleSystem.cpp
    src/RtspCamera.cpp
    src/Silhouette.cpp
    src/Utils.cpp
)

qt_add_executable(captureapp
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}
)

qt_add_executable(rtsp-widget
    MANUAL_FINALIZATION

    include/CaptureController.hpp
    include/RTSPWidget.hpp
    include/RTSPWorker.hpp
    src/RTSPWorker.cpp
    src/CaptureController.cpp
    src/RTSPWidget.cpp
    src/rtsp-widget.cpp
)

target_link_libraries(captureapp PRIVATE Qt6::Widgets Qt6::Multimedia Qt6::OpenGL Qt6::OpenGLWidgets ${OpenCV_LIBS})
target_link_libraries(rtsp-widget PRIVATE Qt6::Widgets Qt6::Multimedia Qt6::OpenGL Qt6::OpenGLWidgets Qt6::Concurrent ${OpenCV_LIBS})
qt_finalize_executable(captureapp)
qt_finalize_executable(rtsp-widget)
