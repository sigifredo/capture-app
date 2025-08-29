#include "WebcamCamera.h"
#include <QMediaDevices>
#include <QCamera>
#include <QMediaCaptureSession>
#include <QVideoSink>
#include <QVideoFrame>

static QImage toRGB888_(const QVideoFrame &vf)
{
    QVideoFrame f(vf);
    if (!f.isValid())
        return {};
    if (!f.map(QVideoFrame::ReadOnly))
        return {};
    QImage img = f.toImage();
    f.unmap();
    if (img.format() != QImage::Format_RGB888)
        img = img.convertToFormat(QImage::Format_RGB888);
    return img;
}

WebcamCamera::WebcamCamera(QObject *parent) : ICamera(parent)
{
    devices_ = QMediaDevices::videoInputs();
    session_ = new QMediaCaptureSession(this);
    sink_ = new QVideoSink(this);
    connect(sink_, &QVideoSink::videoFrameChanged, this, &WebcamCamera::onVideoFrameChanged);
    session_->setVideoSink(sink_);
}

WebcamCamera::~WebcamCamera() { stop(); }

bool WebcamCamera::start(int deviceIndex)
{
    stop();
    if (devices_.isEmpty())
        return false;
    int idx = qBound(0, deviceIndex, devices_.size() - 1);
    camera_ = new QCamera(devices_.at(idx));
    session_->setCamera(camera_);
    camera_->start();
    return true;
}

void WebcamCamera::stop()
{
    if (camera_)
    {
        camera_->stop();
        delete camera_;
        camera_ = nullptr;
    }
}

CameraCaps WebcamCamera::capabilities() const
{
    return CameraCaps{.rgb = true, .depth = false, .name = "Webcam Qt", .backend = "QtMultimedia"};
}

QString WebcamCamera::deviceName(int deviceIndex) const
{
    if (devices_.isEmpty())
        return "(sin cámara)";
    int idx = qBound(0, deviceIndex, devices_.size() - 1);
    return devices_.at(idx).description();
}

int WebcamCamera::deviceCount() const { return devices_.size(); }

void WebcamCamera::onVideoFrameChanged(const QVideoFrame &vf)
{
    QImage rgb = toRGB888_(vf);
    if (!rgb.isNull())
        emit frameRGB(rgb);
}