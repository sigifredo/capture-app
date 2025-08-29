

#ifndef RTSPCAMERA_HPP
#define RTSPCAMERA_HPP

// Own
#include <ICamera.hpp>
#include <RtspOptions.hpp>

// Qt
#include <QThread>

// std
#include <atomic>
#include <memory>

// cv2
#include <opencv2/videoio.hpp>

/**
 * @brief Implementación de ICamera para fuentes RTSP usando OpenCV (FFmpeg/GStreamer).
 *
 */
class RtspCamera final : public ICamera
{
    Q_OBJECT

public:
    explicit RtspCamera(QObject *parent = nullptr);
    ~RtspCamera() override;

    bool isOpen() const override;
    bool open(const QString &uri) override;
    void start() override;
    void stop() override;

    void setOptions(const RtspOptions &opt);
    RtspOptions options() const;

private:
    void captureLoop();
    bool tryOpen();

    QString m_uri;
    RtspOptions m_opt{};
    std::unique_ptr<cv::VideoCapture> m_cap;
    std::atomic<bool> m_open{false};
    std::atomic<bool> m_running{false};
    QThread m_thread; // hilo donde corre captureLoop
};

inline bool RtspCamera::isOpen() const { return m_open; }
inline void RtspCamera::setOptions(const RtspOptions &opt) { m_opt = opt; }
inline RtspOptions RtspCamera::options() const { return m_opt; }

#endif