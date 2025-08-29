
// =====================
// src/camera/CameraFactory.cpp
// =====================
#include "CameraFactory.h"
#include "WebcamCamera.h"
#include "DepthCamera.h"
#include <QMediaDevices>

std::unique_ptr<ICamera> CameraFactory::create(PreferredType pref, QObject *parent)
{
    // 1) Si el usuario pide explícitamente un tipo, intentar ese primero
    auto makeWebcam = [&]()
    { return std::unique_ptr<ICamera>(new WebcamCamera(parent)); };
    auto makeDepth = [&]()
    { return std::unique_ptr<ICamera>(new DepthCamera(parent)); };

    if (pref == PreferredType::Webcam)
    {
        if (!QMediaDevices::videoInputs().isEmpty())
            return makeWebcam();
    }
    else if (pref == PreferredType::Depth)
    {
        auto d = DepthCamera(parent);
        if (d.deviceCount() > 0)
            return std::unique_ptr<ICamera>(new DepthCamera(parent));
    }

    // 2) Auto-detección: preferir profundidad si hay
    {
        DepthCamera probe(parent);
        if (probe.deviceCount() > 0)
            return makeDepth();
    }
    if (!QMediaDevices::videoInputs().isEmpty())
        return makeWebcam();

    // 3) Fallback: devolver webcam aunque sin dispositivos, o nullptr
    return makeWebcam();
}