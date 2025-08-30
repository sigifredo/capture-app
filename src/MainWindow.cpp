

// Own
#include <MainWindow.hpp>
#include <CaptureController.hpp>
#include <ParticleSystem.hpp>
#include <ParticlesView.hpp>
#include <Silhouette.hpp>

// Qt
#include <QBoxLayout>
#include <QComboBox>
#include <QFileDialog>
#include <QGridLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QProgressBar>
#include <QPushButton>

/**
 * @brief Genera un identificador de sesión único basado en timestamp.
 * @return Cadena alfanumérica única.
 */
static QString sessionId()
{
    static QString s = QString::number(QDateTime::currentMSecsSinceEpoch(), 36);
    return s;
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    particleSystem_ = new ParticleSystem(this);
    controller_ = new CaptureController(this);

    QWidget *central = new QWidget(this);
    {
        QBoxLayout *layout = new QBoxLayout(QBoxLayout::TopToBottom, central);

        QWidget *cameraWidgets = new QWidget(central);
        {
            QGridLayout *layout = new QGridLayout(cameraWidgets);

            maskPreview_ = new QLabel(cameraWidgets);
            particlesView_ = new ParticlesView(cameraWidgets);
            preview_ = new QLabel(cameraWidgets);

            particlesView_->setSystem(particleSystem_);

            layout->addWidget(maskPreview_, 0, 0);
            layout->addWidget(particlesView_, 0, 1);
            layout->addWidget(preview_, 1, 0);
        }

        QWidget *tools = new QWidget(central);
        {
            QBoxLayout *layout = new QBoxLayout(QBoxLayout::LeftToRight, tools);

            deviceCombo_ = new QComboBox(tools);
            focusLabel_ = new QLabel("Focus: —", tools);
            focusBar_ = new QProgressBar(tools);
            QPushButton *captureBtn = new QPushButton("Capturar (PNG)", tools);

            deviceCombo_->addItems(controller_->availableDeviceNames());
            focusBar_->setRange(0, 100);
            focusBar_->setValue(0);
            // controller_->startCamera(deviceCombo_->currentIndex());
            controller_->startRtsp(QUrl("rtsp://admin:uPJchK3yMke9kYAhed3@192.168.1.11:554/onvif1"));

            connect(captureBtn, &QPushButton::clicked, this, &MainWindow::onCaptureClicked);
            connect(deviceCombo_, &QComboBox::currentIndexChanged, this, &MainWindow::onDeviceChanged);

            layout->addWidget(new QLabel("Cámara:", tools));
            layout->addWidget(deviceCombo_, 1);
            layout->addSpacing(12);
            layout->addWidget(focusLabel_);
            layout->addWidget(focusBar_, 1);
            layout->addSpacing(12);
            layout->addWidget(captureBtn);
        }

        layout->addWidget(cameraWidgets, 1);
        layout->addWidget(tools);
    }

    connect(controller_, &CaptureController::frameReady, this, &MainWindow::onFrameArrived);

    setCentralWidget(central);
}

void MainWindow::onCaptureClicked()
{
    if (lastFrame_.isNull())
        return;

    const auto now = QDateTime::currentDateTimeUtc();
    const QString stamp = now.toString("yyyyMMdd_HHmmss_zzz");

    QString defaultDir = QDir::homePath();
    QDir().mkpath(defaultDir);

    const QString baseName = QString("%1_%2_cam%3")
                                 .arg(stamp)
                                 .arg(sessionId())
                                 .arg(deviceCombo_->currentIndex());

    const QString imgPath = defaultDir + "/" + baseName + ".png";
    lastFrame_.save(imgPath, "PNG");

    // Metadatos en sidecar JSON
    QJsonObject meta{
        {"timestamp_utc", now.toString(Qt::ISODateWithMs)},
        {"session", sessionId()},
        {"device_index", deviceCombo_->currentIndex()},
        {"filename", QFileInfo(imgPath).fileName()},
        {"width", lastFrame_.width()},
        {"height", lastFrame_.height()}};

    QFile f(defaultDir + "/" + baseName + ".json");
    if (f.open(QIODevice::WriteOnly))
    {
        f.write(QJsonDocument(meta).toJson(QJsonDocument::Indented));
        f.close();
    }
}

void MainWindow::onDeviceChanged(const int &index)
{
    controller_->startCamera(index);
}

void MainWindow::onFrameArrived(const QImage &img, const double &focusScore)
{
    lastFrame_ = img;
    // Renderizado escalado
    preview_->setPixmap(QPixmap::fromImage(img).scaled(preview_->size(),
                                                       Qt::KeepAspectRatio,
                                                       Qt::SmoothTransformation));

    // Actualizar UI de enfoque (normalizado aprox.)
    double score = std::min(std::max(focusScore, 0.0), 5000.0); // clamp
    int pct = static_cast<int>(100.0 * (score / 5000.0));
    focusBar_->setValue(pct);
    focusLabel_->setText(QString("Focus: %1").arg(focusScore, 0, 'f', 1));

    QImage mask = Silhouette::extractMask(lastFrame_);

    if (particleSystem_->particles().isEmpty() && !mask.isNull())
    {
        particleSystem_->initFromMask(mask, /*targetCount=*/20000); // ajusta densidad
    }

    particlesView_->setMask(mask);
    maskPreview_->setPixmap(QPixmap::fromImage(mask).scaled(maskPreview_->size(),
                                                            Qt::KeepAspectRatio,
                                                            Qt::SmoothTransformation));
}
