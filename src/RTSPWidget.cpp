

// Own
#include <RTSPWidget.hpp>
#include <CaptureController.hpp>

// Qt
#include <QBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QtConcurrent/QtConcurrentRun>

RTSPWidget::RTSPWidget(QWidget *parent)
    : QWidget(parent)
{
    controller_ = new CaptureController(this);
    QBoxLayout *layout = new QBoxLayout(QBoxLayout::TopToBottom, this);

    preview_ = new QLabel(this);
    QWidget *controls = new QWidget(this);
    {
        QBoxLayout *layout = new QBoxLayout(QBoxLayout::LeftToRight, controls);

        QPushButton *startPushButtom = new QPushButton("&Start", controls);
        QPushButton *stopPushButtom = new QPushButton("S&top", controls);

        connect(startPushButtom, &QPushButton::clicked, this, &RTSPWidget::startCamera);
        connect(stopPushButtom, &QPushButton::clicked, this, &RTSPWidget::stopCamera);

        layout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));
        layout->addWidget(startPushButtom);
        layout->addWidget(stopPushButtom);
    }

    layout->addWidget(preview_, 1);
    layout->addWidget(controls);

    connect(controller_, &CaptureController::frameReady, this, &RTSPWidget::onFrameArrived);
}

void RTSPWidget::startCamera()
{
    // controller_->startRtsp(QUrl("rtsp://admin:uPJchK3yMke9kYAhed3@192.168.1.18:554/onvif1"));
    controller_->startRtspPipeline(
        "rtspsrc location=rtsp://admin:uPJchK3yMke9kYAhed3@192.168.1.18:554/onvif1 "
        "protocols=tcp latency=300 ! "
        "rtph265depay ! h265parse ! avdec_h265 ! videoconvert ! "
        "appsink drop=true max-buffers=1 sync=false");
}

void RTSPWidget::stopCamera()
{
    controller_->stop();
}

void RTSPWidget::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    targetSize_ = preview_->size();
}

void RTSPWidget::onFrameArrived(const QImage &img, const double &)
{
    if (!targetSize_.isValid())
        targetSize_ = preview_->size();

    QPixmap pm = QPixmap::fromImage(img).scaled(
        targetSize_,
        Qt::KeepAspectRatio,
        Qt::FastTransformation);

    preview_->setPixmap(pm);
}