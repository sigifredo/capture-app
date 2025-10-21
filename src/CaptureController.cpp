

// Own
#include <CaptureController.hpp>

// cv2
#include <opencv2/imgproc.hpp>

// Qt
#include <QCamera>
#include <QMediaCaptureSession>
#include <QMediaDevices>
#include <QMediaPlayer>
#include <QMutexLocker>
#include <QVideoSink>
#include <QtConcurrent/QtConcurrentRun>

static QImage toImageFast(const QVideoFrame &vf)
{
    QVideoFrame frame(vf);

    if (!frame.isValid() || !frame.map(QVideoFrame::ReadOnly))
        return {};

    QImage img = frame.toImage();
    frame.unmap();

    if (img.format() != QImage::Format_ARGB32 && img.format() != QImage::Format_RGB32)
        img = img.convertToFormat(QImage::Format_ARGB32);

    return img;
}

static QImage toRGB888(const QVideoFrame &vf)
{
    QVideoFrame frame(vf);

    if (!frame.isValid() || !frame.map(QVideoFrame::ReadOnly))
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

void CaptureController::startRtspPipeline(const QString &pipeline)
{
    stop(); // detén lo anterior

    worker_ = new RtspWorker(pipeline, this); // el QThread que te propuse
    connect(worker_, &RtspWorker::frame, this, [this](const QImage &rgb)
            {
        double focus = 0.0; /* o calcula cada N frames */
        emit frameReady(rgb, focus); });
    worker_->start();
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
    {
        QMutexLocker lock(&lastFrameMutex_);
        lastFrame_ = vf;
    }
    if (!processing_.testAndSetOrdered(0, 1))
        return;

    [[maybe_unused]] QFuture<void> fut = QtConcurrent::run([this]
                                                           {
        QVideoFrame vfCopy;
        { QMutexLocker l(&lastFrameMutex_); vfCopy = lastFrame_; }

        QImage rgb = toImageFast(vfCopy);
        if (rgb.isNull()) { processing_ = 0; return; }

        double focus = 0.0;
        if ((++frameCount_ % 5) == 0) {
            QImage gray = rgb.convertToFormat(QImage::Format_Grayscale8);
            focus = computeFocusScore(gray);
        }

        emit frameReady(rgb, focus);
        processing_ = 0; });
}
