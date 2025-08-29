/**
 * CaptureApp - Herramienta de captura de imagen y metadatos.
 * Copyright (C) 2025 Sigifredo Escobar Gómez
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef ICAMERA_HPP
#define ICAMERA_HPP

// Qt
#include <QObject>
#include <QImage>
#include <QString>
#include <optional>
#include <vector>

/**
 * @enum CameraType
 * @brief Clasifica el tipo funcional de la cámara.
 *
 * Úsalo para saber si la fuente produce solo color (RGB),
 * solo profundidad (Depth) o ambos (RGBD).
 */
enum class CameraType
{
    Depth, /**< Solo mapa de profundidad. */
    RGB,   /**< Solo imagen de color. */
    RGBD   /**< Entrega color y profundidad sincronizados o correlacionables. */
};

/**
 * @enum CameraBackend
 * @brief Indica la tecnología/librería usada para acceder al dispositivo.
 *
 * Esto permite tomar decisiones en tiempo de ejecución (logs, rutas de código
 * específicas, manejo de capacidades) sin depender de cadenas de texto.
 */
enum class CameraBackend
{
    OpenNI,       /**< OpenNI/NiTE u otros backends equivalentes. */
    QtMultimedia, /**< Backend provisto por Qt Multimedia (webcams/UVC). */
    RealSense,    /**< Intel RealSense SDK (RGB-D). */
    Unknown       /**< Reservado para backends no reconocidos. */
};

/**
 * @struct DepthIntrinsics
 * @brief Parámetros intrínsecos para proyectar/deproyectar profundidad.
 *
 * Permiten convertir un píxel (x,y) y su valor de profundidad a coordenadas 3D
 * en el espacio de cámara, o proyectar puntos 3D a la imagen.
 */
struct DepthIntrinsics
{
    int width{0};   /**< Ancho de la imagen de profundidad (en píxeles). */
    int height{0};  /**< Alto de la imagen de profundidad (en píxeles).  */
    float fx{0.f};  /**< Distancia focal horizontal en píxeles.         */
    float fy{0.f};  /**< Distancia focal vertical en píxeles.           */
    float ppx{0.f}; /**< Punto principal X (centro óptico) en píxeles.  */
    float ppy{0.f}; /**< Punto principal Y (centro óptico) en píxeles.  */
};

/**
 * @struct DepthFrame
 * @brief Un cuadro de profundidad completo con metadatos opcionales.
 *
 * El búfer @ref data almacena depth en milímetros, con tamaño width*height.
 * Si @ref intr está presente, se pueden realizar operaciones métricas 3D.
 */
struct DepthFrame
{
    int width{0};  /**< Ancho del mapa de profundidad (px). */
    int height{0}; /**< Alto del mapa de profundidad (px).  */

    /**
     * @brief Profundidad por píxel en milímetros.
     *
     * Indexación lineal: data[y * width + x].
     * El valor 0 (o un valor especial del backend) puede indicar “sin dato”.
     */
    std::vector<uint16_t> data;

    /**
     * @brief Intrínsecos asociados al frame.
     *
     * Puede venir vacío si el backend no proporciona calibración o si
     * la calibración es global y no por frame.
     */
    std::optional<DepthIntrinsics> intr;
};

/**
 * @struct CameraCaps
 * @brief Capacidades/identidad declarativa de una cámara.
 *
 * Sirve para que la aplicación entienda qué puede esperar del dispositivo
 * y a través de qué backend está siendo accedido.
 */
struct CameraCaps
{
    CameraBackend backend{CameraBackend::Unknown}; /**< Backend usado. */
    QString name;                                  /**< Descripción amigable para UI/logs (p.ej. modelo). */
    CameraType type{CameraType::RGB};              /**< Tipo de cámara. */
};

/**
 * @class ICamera
 * @brief Interfaz polimórfica de cámaras RGB/Depth/RGBD basada en Qt.
 *
 * Implementaciones concretas (p.ej. WebcamCamera, DepthCamera) deben
 * heredar de esta clase y emitir las señales correspondientes al recibir
 * nuevos frames. Se espera que @ref start inicialice el dispositivo y
 * comience a producir señales; @ref stop detiene y libera recursos.
 */
class ICamera : public QObject
{
    Q_OBJECT
public:
    using QObject::QObject;

    /**
     * @brief Destructor virtual por defecto.
     */
    virtual ~ICamera() = default;

    /**
     * @brief Devuelve las capacidades declaradas por la implementación.
     * @return Un @ref CameraCaps con tipo, backend y nombre descriptivo.
     *
     * @note Puede consultarse antes o después de @ref start.
     */
    virtual CameraCaps capabilities() const = 0;

    /**
     * @brief Número de dispositivos detectados por esta implementación.
     * @return Conteo de dispositivos disponibles (>= 0).
     */
    virtual int deviceCount() const = 0;

    /**
     * @brief Obtiene un nombre legible de un dispositivo por índice.
     * @param deviceIndex Índice del dispositivo consultado.
     * @return Nombre/descripcion amigable; puede ser vacío si no hay dispositivos.
     */
    virtual QString deviceName(const int &deviceIndex) const = 0;

    /**
     * @brief Inicia la captura en el dispositivo indicado.
     * @param deviceIndex Índice del dispositivo a abrir (0 por defecto).
     * @return `true` si la apertura fue exitosa y la cámara comenzará a emitir frames; `false` en caso contrario.
     *
     * @note Las implementaciones deben ser robustas ante índices fuera de rango
     *       y escoger un dispositivo válido o fallar limpiamente.
     */
    virtual bool start(const int &deviceIndex = 0) = 0;

    /**
     * @brief Detiene la captura y libera recursos asociados.
     *
     * Seguro llamar múltiples veces; las implementaciones deben ser idempotentes.
     */
    virtual void stop() = 0;

    /**
     * @brief Convierte un CameraBackend a QString (útil para UI/logs).
     * @param b Backend de cámara.
     * @return Cadena legible correspondiente.
     */
    static QString toString(const CameraBackend &b);

    /**
     * @brief Convierte un CameraType a QString (útil para UI/logs).
     * @param t Tipo de cámara.
     * @return Cadena legible correspondiente.
     */
    static QString toString(const CameraType &t);

signals:
    /**
     * @brief Emite un frame de profundidad (en milímetros) con intrínsecos opcionales.
     * @param depth Estructura @ref DepthFrame con datos y metadatos.
     *
     * @note Para cámaras RGBD se pueden emitir ambas señales; la sincronía exacta depende del backend.
     */
    void frameDepth(const DepthFrame &depth);

    /**
     * @brief Emite un frame RGB listo para mostrar/procesar.
     * @param rgb Imagen en formato QImage (habitualmente RGB888).
     *
     * @note El hilo de emisión será el de la implementación; conectar con Qt::QueuedConnection
     *       si procesas en otro hilo/GUI.
     */
    void frameRGB(const QImage &rgb);
};

#endif