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

#ifndef PARTICLESVIEW_HPP
#define PARTICLESVIEW_HPP

// Own
#include <ParticleSystem.hpp>

// Qt
#include <QElapsedTimer>
#include <QOpenGLFunctions>
#include <QOpenGLWidget>

/**
 * @class ParticlesView
 * @brief Widget OpenGL para renderizar la nube de partículas en tiempo real.
 *
 * Esta clase se encarga de mostrar visualmente el sistema de partículas
 * asociado al espejo digital. Utiliza OpenGL para dibujar la nube con
 * efectos de brillo, parpadeo (“twinkle”) y profundidad simulada (Z
 * pseudoaleatoria).
 *
 * - Recibe una máscara de silueta (QImage) y un sistema de partículas.
 * - Actualiza y dibuja el conjunto de partículas a 30–60 fps,
 *   manteniendo una latencia baja.
 * - Calcula el delta de tiempo (`dt`) entre frames para garantizar
 *   animaciones consistentes independientemente del framerate.
 *
 * @see ParticleSystem
 *
 */
class ParticlesView : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    /**
     * @brief Constructor de la vista de partículas.
     *
     * @param parent Widget padre opcional.
     *
     */
    explicit ParticlesView(QWidget *parent = nullptr);

    /**
     * @brief Asigna la máscara de silueta usada para inicializar/actualizar partículas.
     *
     * @param mask Imagen binaria de silueta (QImage).
     *
     */
    void setMask(const QImage &mask);

    /**
     * @brief Asocia un sistema de partículas a la vista para su renderizado.
     *
     * @param ps Puntero al sistema de partículas.
     *
     */
    void setSystem(ParticleSystem *ps);

protected:
    /**
     * @brief Inicializa contexto OpenGL y parámetros de render.
     *
     */
    void initializeGL() override;

    /**
     * @brief Renderiza la escena en cada frame.
     *
     * Calcula el tiempo transcurrido desde el último frame (`dt`)
     * y actualiza el sistema de partículas antes de dibujarlo.
     *
     */
    void paintGL() override;

    /**
     * @brief Ajusta el viewport y la proyección al cambiar el tamaño del widget.
     *
     * @param w Nuevo ancho.
     * @param h Nuevo alto.
     *
     */
    void resizeGL(int w, int h) override;

private:
    QElapsedTimer clock_;    /**< Reloj para calcular delta de tiempo entre frames. */
    qint64 lastNs_;          /**< Marca temporal del último frame en nanosegundos. */
    QImage mask_;            /**< Máscara de silueta más reciente. */
    ParticleSystem *system_; /**< Sistema de partículas a renderizar. */
};

inline void ParticlesView::setSystem(ParticleSystem *ps) { system_ = ps; }

#endif