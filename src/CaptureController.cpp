

// Own
#include <CaptureController.hpp>

// Qt
#include <QCamera>
#include <QMediaDevices>
#include <QMediaCaptureSession>
#include <QVideoSink>
#include <QImage>
#include <QDebug>
#include <QtGlobal>
#include <opencv2/imgproc.hpp>
#include <opencv2/core.hpp>

CaptureController::CaptureController(QObject *parent)
    : QObject(parent)
{
    devices_ = QMediaDevices::videoInputs();
    session_ = new QMediaCaptureSession(this);
    sink_ = new QVideoSink(this);
    connect(sink_, &QVideoSink::videoFrameChanged, this, &CaptureController::handleVideoFrameChanged);
    session_->setVideoSink(sink_);
}

CaptureController::~CaptureController()
{
    if (camera_)
    {
        camera_->stop();
        delete camera_;
        camera_ = nullptr;
    }
}

QStringList CaptureController::availableDeviceNames() const
{
    QStringList names;
    for (const auto &d : devices_)
        names << d.description();
    if (names.isEmpty())
        names << "(sin cámara)";
    return names;
}

void CaptureController::startCamera(int deviceIndex)
{
    if (camera_)
    {
        camera_->stop();
        delete camera_;
        camera_ = nullptr;
    }
    if (devices_.isEmpty())
        return;

    int idx = qBound(0, deviceIndex, devices_.size() - 1);
    camera_ = new QCamera(devices_.at(idx));
    session_->setCamera(camera_);
    camera_->start();
}

static QImage toRGB888(const QVideoFrame &vf)
{
    QVideoFrame frame(vf);
    if (!frame.isValid())
        return {};
    if (!frame.map(QVideoFrame::ReadOnly))
        return {};
    QImage img = frame.toImage();
    frame.unmap();
    if (img.format() != QImage::Format_RGB888)
        img = img.convertToFormat(QImage::Format_RGB888);
    return img;
}

void CaptureController::handleVideoFrameChanged(const QVideoFrame &vf)
{
    QImage rgb = toRGB888(vf);

    if (rgb.isNull())
        return;

    QImage gray = rgb.convertToFormat(QImage::Format_Grayscale8);
    const double focus = computeFocusScore(gray);

    emit frameReady(rgb, focus);
}

double CaptureController::computeFocusScore(const QImage &grayscale) const
{
    // Versión con OpenCV (más rápida/precisa)
    cv::Mat m(grayscale.height(), grayscale.width(), CV_8UC1, const_cast<uchar *>(grayscale.bits()), grayscale.bytesPerLine());
    cv::Mat lap;
    cv::Laplacian(m, lap, CV_64F);
    cv::Scalar mu, sigma;
    cv::meanStdDev(lap, mu, sigma);
    const double var = sigma[0] * sigma[0];

    return var;
}