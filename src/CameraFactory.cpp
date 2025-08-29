

// Own
#include <CameraFactory.hpp>
#include <RtspCamera.hpp>

std::unique_ptr<ICamera> CameraFactory::create(const QString &uri, QObject *parent)
{
    const QString lower = uri.left(8).toLower();
    if (lower.startsWith("rtsp://"))
    {
        return std::make_unique<RtspCamera>(parent);
    }

    // Extender: file://, rtsps://, v4l2://, etc.
    return nullptr;
}
