

// Own
#include <ICamera.hpp>

QString ICamera::toString(const CameraType &t)
{
    switch (t)
    {
    case CameraType::RGB:
        return "RGB";
    case CameraType::Depth:
        return "Depth";
    case CameraType::RGBD:
        return "RGBD";
    default:
        return "Unknown";
    }
}

QString ICamera::toString(const CameraBackend &b)
{
    switch (b)
    {
    case CameraBackend::QtMultimedia:
        return "QtMultimedia";
    case CameraBackend::RealSense:
        return "RealSense";
    case CameraBackend::OpenNI:
        return "OpenNI";
    default:
        return "Unknown";
    }
}