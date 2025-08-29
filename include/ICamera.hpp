

#ifndef ICAMERA_HPP
#define ICAMERA_HPP

// Qt
#include <QImage>
#include <QObject>
#include <QString>

/**
 * @brief Interfaz abstracta para fuentes de cámara.
 *
 * Define el contrato común para cámaras (RTSP, USB, archivo, etc.).
 */
class ICamera : public QObject
{
    Q_OBJECT
public:
    using QObject::QObject;
    virtual ~ICamera() = default;

    /** @brief Abre la cámara con un URI (p. ej., rtsp://user:pass@host/...) */
    virtual bool open(const QString &uri) = 0;

    /** @brief Inicia la captura en un hilo propio. Requiere open() exitoso. */
    virtual void start() = 0;

    /** @brief Detiene la captura y libera recursos. Bloqueante. */
    virtual void stop() = 0;

    /** @brief ¿La cámara está abierta? */
    virtual bool isOpen() const = 0;

signals:
    /** @brief Emite cada cuadro listo para consumir en la UI. */
    void frameReady(const QImage &frame);

    /** @brief Eventos de error humanos (reconexión, timeouts, etc.). */
    void errorOccurred(const QString &message);

    /** @brief Cambios de estado (Conectando, Abierta, Cerrada). */
    void statusChanged(const QString &status);
};

#endif