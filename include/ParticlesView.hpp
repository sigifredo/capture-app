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
 * @brief Vista OpenGL donde se renderiza la nube de partículas.
 *
 * Este puntero administra el widget encargado de mostrar en pantalla
 * la visualización interactiva del espejo digital.
 *
 * - Recibe el sistema de partículas (ParticleSystem) y la máscara
 *   de silueta procesada en cada frame de la cámara.
 * - Se encarga de dibujar en tiempo real las partículas con
 *   efectos visuales como brillo, parpadeo (“twinkle”) y profundidad
 *   simulada (Z pseudoaleatoria).
 * - Opera a 30–60 fps para mantener la latencia baja,
 *   requisito central del prototipo descrito en la propuesta.
 *
 * @see ParticleSystem
 */
class ParticlesView : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    explicit ParticlesView(QWidget *parent = nullptr);

    void setMask(const QImage &mask);
    void setSystem(ParticleSystem *ps);

protected:
    void initializeGL() override;
    void paintGL() override;
    void resizeGL(int w, int h) override;

private:
    ParticleSystem *m_system;
    QElapsedTimer m_clock;
    qint64 m_lastNs;
    QImage m_mask;
};

inline void ParticlesView::setSystem(ParticleSystem *ps) { m_system = ps; }

#endif