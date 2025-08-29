

// Own
#include <RtspCamera.hpp>
#include <cv_qt_utils.hpp>

// #include "cv_qt_utils.h"
#include <QMetaObject>
#include <QElapsedTimer>
#include <QDebug>
#include <thread>
#include <chrono>

using namespace std::chrono_literals;

RtspCamera::RtspCamera(QObject *parent) : ICamera(parent)
{
    // mover el objeto a su propio hilo de trabajo
    this->moveToThread(&m_thread);
    connect(&m_thread, &QThread::started, this, [this]
            { captureLoop(); });
}

RtspCamera::~RtspCamera()
{
    stop();
}

bool RtspCamera::open(const QString &uri)
{
    if (m_open.load())
        return true;
    m_uri = uri;
    bool ok = tryOpen();
    if (ok)
        emit statusChanged("Abierta");
    return ok;
}

bool RtspCamera::tryOpen()
{
    // Configuraciones FFmpeg/GStreamer vía propiedades de OpenCV
    // Nota: soporte depende de la build local de OpenCV.
    m_cap = std::make_unique<cv::VideoCapture>();

// Sugerir a FFmpeg/LibAV opciones de timeout si están disponibles
#ifdef CV_VERSION
// OpenCV >= 4.x normalmente respeta estas opts vía FFmpeg
#endif

    // Apertura bloqueante con timeout propio
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < m_opt.openTimeoutMs)
    {
        if (m_cap->open(m_uri.toStdString()))
        {
            m_open.store(true);
            return true;
        }
        std::this_thread::sleep_for(200ms);
    }
    emit errorOccurred("Timeout al abrir RTSP: " + m_uri);
    return false;
}

void RtspCamera::start()
{
    if (!m_open.load())
    {
        emit errorOccurred("No se puede iniciar: cámara no abierta");
        return;
    }
    if (m_running.exchange(true))
        return;
    emit statusChanged("Capturando");
    if (!m_thread.isRunning())
        m_thread.start();
}

void RtspCamera::stop()
{
    if (!m_running.exchange(false) && !m_open.load())
        return;

    // detener hilo
    if (m_thread.isRunning())
    {
        m_thread.requestInterruption();
        m_thread.quit();
        m_thread.wait();
    }

    // cerrar captura
    if (m_cap)
    {
        m_cap->release();
        m_cap.reset();
    }
    m_open.store(false);
    emit statusChanged("Cerrada");
}

void RtspCamera::captureLoop()
{
    int attempts = 0;
    const bool infinite = (m_opt.maxReconnectAttempts < 0);

    while (m_running.load() && !QThread::currentThread()->isInterruptionRequested())
    {
        if (!m_cap || !m_cap->isOpened())
        {
            if (!m_opt.reconnect && attempts > 0)
                break;
            if (!tryOpen())
            {
                attempts++;
                if (!infinite && attempts > m_opt.maxReconnectAttempts)
                    break;
                QThread::msleep(static_cast<unsigned long>(m_opt.reconnectBackoffMs * std::min(attempts, 10)));
                continue;
            }
        }

        cv::Mat frame;
        if (!m_cap->read(frame) || frame.empty())
        {
            emit errorOccurred("Fallo de lectura de frame (posible timeout)");
            if (m_opt.reconnect)
            {
                m_cap->release();
                QThread::msleep(static_cast<unsigned long>(m_opt.reconnectBackoffMs));
                continue;
            }
            else
            {
                break;
            }
        }

        // Convertir y emitir
        QImage qimg = matToQImage(frame);
        if (!qimg.isNull())
        {
            // Opción para bajar presión de UI
            if (m_opt.dropLateFrames && QMetaObject::hasQueuedConnections(this))
            {
                emit frameReady(std::move(qimg));
            }
            else
            {
                emit frameReady(std::move(qimg));
            }
        }

        // Control de ritmo de lectura si es necesario (opcional)
        // QThread::msleep(1);
    }
}