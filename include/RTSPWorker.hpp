

#ifndef RtspWorker_hpp
#define RtspWorker_hpp

#include <QThread>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp> // cv::VideoCapture
#include <QDebug>

class RtspWorker : public QThread
{
    Q_OBJECT
public:
    explicit RtspWorker(QString pipeline, QObject *parent = nullptr)
        : QThread(parent), pipeline_(std::move(pipeline)), stop_(false) {}

    void stop() { stop_ = true; }

signals:
    void frame(const QImage &img);

protected:
    void run() override
    {
        cv::VideoCapture cap(pipeline_.toStdString(), cv::CAP_GSTREAMER);

        if (!cap.isOpened())
        {
            qWarning() << "No se pudo abrir el pipeline GStreamer";
            return;
        }

        cv::Mat bgr;

        while (!stop_ && cap.read(bgr))
        {
            if (bgr.empty())
                continue;
            QImage img(bgr.data, bgr.cols, bgr.rows, bgr.step, QImage::Format_BGR888);
            emit frame(img.copy()); // copy() evita usar memoria liberada
        }
    }

private:
    QString pipeline_;
    std::atomic<bool> stop_;
};

#endif