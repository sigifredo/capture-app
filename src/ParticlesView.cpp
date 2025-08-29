

// Own
#include <ParticlesView.hpp>

// Qt
#include <QOpenGLFunctions>

ParticlesView::ParticlesView(QWidget *parent)
    : QOpenGLWidget(parent)
{
    m_system = nullptr;
    m_lastNs = 0;

    m_clock.start();
    m_lastNs = m_clock.nsecsElapsed();

    setAutoFillBackground(false);
    setUpdateBehavior(QOpenGLWidget::NoPartialUpdate);
}

void ParticlesView::setMask(const QImage &mask)
{
    m_mask = mask;
}

void ParticlesView::initializeGL()
{
    initializeOpenGLFunctions();
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
}

void ParticlesView::paintGL()
{
    glClearColor(0.f, 0.f, 0.f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT);

    if (!m_system)
        return;

    qint64 now = m_clock.nsecsElapsed();
    float dt = float(now - m_lastNs) / 1e9f;
    m_lastNs = now;

    if (dt > 0.05f)
        dt = 0.05f; // evita saltos

    m_system->update(dt, m_mask, rect());

    glLoadIdentity();
    glBegin(GL_POINTS);
    for (const auto &p : m_system->particles())
    {
        float a = p.brightness;
        glColor4f(a, a, a, 1.0f);
        glVertex3f(p.pos.x(), p.pos.y(), p.pos.z());
    }
    glEnd();

    // pide el siguiente repintado
    update();
}

void ParticlesView::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, w, h, 0, -1000, 1000);
    glMatrixMode(GL_MODELVIEW);
}
