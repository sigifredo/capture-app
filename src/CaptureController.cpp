

// Own
#include <CaptureController.hpp>

// cv2
#include <opencv2/imgproc.hpp>

// Qt
#include <QCamera>
#include <QMediaCaptureSession>
#include <QMediaDevices>
#include <QMediaPlayer>
#include <QVideoSink>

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

CaptureController::CaptureController(QObject *parent)
    : QObject(parent)
{
    camera_ = nullptr;
    session_ = new QMediaCaptureSession(this);
    player_ = new QMediaPlayer(this);
    sink_ = new QVideoSink(this);
    devices_ = QMediaDevices::videoInputs();

    // Un solo sink para ambas rutas (cámara o RTSP)
    connect(sink_, &QVideoSink::videoFrameChanged, this, &CaptureController::handleVideoFrameChanged);

    // Conectar el sink al session (para cámaras locales)
    // session_->setVideoSink(sink_);

    // Conectar el sink al player (para RTSP)
    player_->setVideoSink(sink_);
}

CaptureController::~CaptureController()
{
    stop();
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

void CaptureController::startCamera(const int &deviceIndex)
{
    stop();

    if (devices_.isEmpty())
        return;

    const int idx = qBound(0, deviceIndex, devices_.size() - 1);
    camera_ = new QCamera(devices_.at(idx));

    session_->setCamera(camera_);
    camera_->start();
}

void CaptureController::startRtsp(const QUrl &url)
{
    stop();

    player_->setSource(url);
    player_->play();
}

void CaptureController::stop()
{
    if (camera_)
    {
        camera_->stop();
        session_->setCamera(nullptr);
        camera_->deleteLater();
        camera_ = nullptr;
    }

    player_->stop();
    player_->setSource(QUrl());
}

double CaptureController::computeFocusScore(const QImage &grayscale) const
{
    cv::Mat m(grayscale.height(), grayscale.width(), CV_8UC1, const_cast<uchar *>(grayscale.bits()), grayscale.bytesPerLine());
    cv::Mat lap;
    cv::Laplacian(m, lap, CV_64F);
    cv::Scalar mu, sigma;
    cv::meanStdDev(lap, mu, sigma);
    const double var = sigma[0] * sigma[0];

    return var;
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
