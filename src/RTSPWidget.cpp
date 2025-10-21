

// Own
#include <RTSPWidget.hpp>
#include <CaptureController.hpp>

// Qt
#include <QBoxLayout>
#include <QLabel>
#include <QPushButton>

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
    controller_->startRtsp(QUrl("rtsp://admin:uPJchK3yMke9kYAhed3@192.168.1.18:554/onvif1"));
}

void RTSPWidget::stopCamera()
{
    controller_->stop();
}

void RTSPWidget::onFrameArrived(const QImage &img, const double &)
{
    preview_->setPixmap(QPixmap::fromImage(img).scaled(preview_->size(),
                                                       Qt::KeepAspectRatio,
                                                       Qt::SmoothTransformation));
}