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

#ifndef PARTICLESYSTEM_HPP
#define PARTICLESYSTEM_HPP

#include <QObject>
#include <QImage>
#include <QVector>
#include <QVector3D>
#include <QRect>

/**
 * @struct Particle
 * @brief Representa una partícula de la nube simulada.
 *
 * Contiene posición (incluyendo Z simulada), velocidad,
 * brillo y un identificador estable.
 *
 */
struct Particle
{
    quint32 id = 0;          /**< Identificador único y persistente. */
    float brightness = 1.0f; /**< Intensidad de brillo (0–1). */
    QVector3D pos;           /**< Posición 3D de la partícula. */
    QVector3D vel;           /**< Velocidad actual. */
};

/**
 * @class ParticleSystem
 * @brief Gestiona la nube de partículas 3D simuladas.
 *
 * Encargado de inicializar, actualizar y proveer
 * el conjunto de partículas para su visualización.
 *
 * - Emite partículas sobre la silueta del usuario.
 * - Mantiene coherencia temporal (posiciones e IDs estables).
 * - Calcula movimiento usando ruido y campos de flujo.
 *
 */
class ParticleSystem : public QObject
{
    Q_OBJECT

public:
    ParticleSystem(QObject *parent = nullptr) : QObject(parent), time_(0.0f) {}

    /**
     * @brief Inicializa partículas a partir de una máscara de silueta.
     *
     * @param mask Imagen binaria con la silueta.
     * @param targetCount Número de partículas a generar.
     *
     */
    void initFromMask(const QImage &mask, const int &targetCount);

    /**
     * @brief Acceso de solo lectura a las partículas.
     *
     */
    const QVector<Particle> &particles() const;

    /**
     * @brief Actualiza el estado dinámico de las partículas.
     *
     * @param dt Delta de tiempo en segundos.
     * @param mask Máscara de silueta actual.
     * @param bounds Área de confinamiento.
     *
     */
    void update(const float &dt, const QImage &mask, const QRect &bounds);

private:
    QVector<Particle> particles_; /**< Contenedor de partículas activas. */
    QSize lastMaskSize_;          /**< Resolución de la última máscara. */
    float time_;                  /**< Tiempo acumulado para animaciones. */

    QVector2D curl2D(const float &x, const float &y) const;             /**< Campo vectorial derivado del ruido. */
    float noise2D(const float &x, const float &y) const;                /**< Ruido básico 2D. */
    float stableZ(const int &x, const int &y, const quint32 &id) const; /**< Profundidad simulada estable. */
};

inline const QVector<Particle> &ParticleSystem::particles() const { return particles_; }

#endif