

#ifndef PARTICLESYSTEM_HPP
#define PARTICLESYSTEM_HPP

#include <QObject>
#include <QImage>
#include <QVector>
#include <QVector3D>
#include <QRect>

struct Particle
{
    QVector3D pos;
    QVector3D vel;
    float brightness = 1.0f;
    quint32 id = 0;
};

/**
 * @class ParticleSystem
 * @brief Sistema de partículas que modela la presencia 3D simulada del espectador.
 *
 * Esta instancia administra la lógica de nacimiento, movimiento y
 * render de cada partícula que compone la “nube viva”.
 *
 * - Inicializa partículas sobre la silueta detectada del usuario.
 * - Asigna valores de profundidad Z simulada de manera estable
 *   cuadro a cuadro.
 * - Actualiza el estado dinámico (posición, velocidad, brillo)
 *   de miles de partículas en coherencia con el gesto corporal.
 * - Proporciona los datos al @c ParticlesView para su visualización
 *   en tiempo real.
 *
 * Forma parte del prototipo descrito en el cronograma de la propuesta,
 * correspondiente a la fase de “prototipo 3D (Z simulada)”.
 *
 * @see ParticlesView
 * @see Silhouette
 */
class ParticleSystem : public QObject
{
    Q_OBJECT

public:
    ParticleSystem(QObject *parent = nullptr) : QObject(parent) {}

    void initFromMask(const QImage &mask, int targetCount); // inicialización
    void update(float dt, const QImage &mask, const QRect &bounds);
    const QVector<Particle> &particles() const { return m_particles; }

private:
    QVector<Particle> m_particles;
    QSize m_lastMaskSize;
    float m_time = 0.f;

    float noise2D(float x, float y) const;    // ruido periódico básico
    QVector2D curl2D(float x, float y) const; // derivado del ruido
    float stableZ(int x, int y, quint32 id) const;
};

#endif