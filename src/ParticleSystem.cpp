

// Own
#include <ParticleSystem.hpp>

// Qt
#include <QRandomGenerator>
#include <QtMath>

static inline quint32 hash3(int x, int y, quint32 s)
{
    quint32 h = 2166136261u;

    h = (h ^ quint32(x)) * 16777619u;
    h = (h ^ quint32(y)) * 16777619u;
    h = (h ^ s) * 16777619u;

    return h;
}

void ParticleSystem::initFromMask(const QImage &mask, const int &targetCount)
{
    particles_.clear();
    lastMaskSize_ = mask.size();

    QVector<QPoint> seeds;
    seeds.reserve(targetCount * 2);

    for (int y = 0; y < mask.height(); ++y)
    {
        const uchar *row = mask.constScanLine(y);

        for (int x = 0; x < mask.width(); ++x)
        {
            if (row[x] > 200)
                seeds.push_back(QPoint(x, y));
        }
    }

    if (seeds.isEmpty())
        return;

    // Muestreo aleatorio de semillas
    QRandomGenerator *rng = QRandomGenerator::global();

    for (int i = 0; i < targetCount; ++i)
    {
        const QPoint sp = seeds.at(rng->bounded(seeds.size()));
        Particle p;

        p.id = hash3(sp.x(), sp.y(), quint32(i));
        p.pos = QVector3D(sp.x(), sp.y(), stableZ(sp.x(), sp.y(), p.id));
        p.vel = QVector3D(0, 0, 0);
        p.brightness = 0.8f + 0.2f * rng->generateDouble();

        particles_.push_back(p);
    }
}

void ParticleSystem::update(const float &dt, const QImage &mask, const QRect &bounds)
{
    if (mask.size() != lastMaskSize_ && !particles_.isEmpty())
    {
        // Si cambia resolución, re-inicializa
        initFromMask(mask, particles_.size());
    }

    time_ += dt;

    auto inMask = [&](int x, int y) -> bool
    {
        if (x < 0 || y < 0 || x >= mask.width() || y >= mask.height())
            return false;

        return mask.constScanLine(y)[x] > 200;
    };

    for (auto &p : particles_)
    {
        // Campo de flujo (escala a gusto)
        QVector2D f = curl2D(p.pos.x() * 0.02f + time_ * 0.1f, p.pos.y() * 0.02f) * 30.f;

        // Suave atracción a la silueta si sale
        if (!inMask(int(p.pos.x()), int(p.pos.y())))
        {
            // empuja hacia el centro
            QVector2D toCenter(mask.width() * 0.5f - p.pos.x(), mask.height() * 0.5f - p.pos.y());
            f += toCenter.normalized() * 50.f;
        }

        // Integración
        QVector2D v2 = QVector2D(p.vel.x(), p.vel.y()) * 0.90f + f * dt;
        p.vel.setX(v2.x());
        p.vel.setY(v2.y());
        p.pos += p.vel * dt;

        // Respiración Z
        p.pos.setZ(p.pos.z() + 5.f * qSin((p.id % 4096) * 0.0005f + time_ * 0.5f) * dt);

        // Clamping a bounds
        if (!bounds.contains(int(p.pos.x()), int(p.pos.y())))
        {
            p.pos.setX(qBound<float>(bounds.left(), p.pos.x(), bounds.right() - 1));
            p.pos.setY(qBound<float>(bounds.top(), p.pos.y(), bounds.bottom() - 1));
        }

        // Twinkle
        p.brightness = 0.7f + 0.3f * noise2D(p.pos.x() * 0.01f + 10.f, p.pos.y() * 0.01f + time_ * 0.2f);
    }
}

QVector2D ParticleSystem::curl2D(const float &x, const float &y) const
{
    const float e = 1.0f;
    float n1 = noise2D(x, y + e);
    float n2 = noise2D(x, y - e);
    float n3 = noise2D(x + e, y);
    float n4 = noise2D(x - e, y);
    float dx = n1 - n2;
    float dy = n3 - n4;
    // rotación 90° para “curl”
    return QVector2D(dy, -dx);
}

float ParticleSystem::noise2D(const float &x, const float &y) const
{
    // “value noise” barato
    int xi = int(qFloor(x));
    int yi = int(qFloor(y));

    auto rnd = [](int X, int Y)
    {
        return (hash3(X, Y, 12345u) & 0xFFFF) / 65535.f;
    };

    float xf = x - xi, yf = y - yi;
    float v00 = rnd(xi, yi), v10 = rnd(xi + 1, yi);
    float v01 = rnd(xi, yi + 1), v11 = rnd(xi + 1, yi + 1);
    float i1 = v00 + (v10 - v00) * xf;
    float i2 = v01 + (v11 - v01) * xf;

    return i1 + (i2 - i1) * yf;
}

float ParticleSystem::stableZ(const int &x, const int &y, const quint32 &id) const
{
    quint32 h = hash3(x, y, id);
    // map to [-1,1] * 50 px aprox (ajusta escala Z)
    return (float((h & 0xFFFF) / 32768.0f) - 1.0f) * 50.f;
}
