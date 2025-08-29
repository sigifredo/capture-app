

// Own
#include <ParticlesView.hpp>

// Qt
#include <QOpenGLFunctions>

ParticlesView::ParticlesView(QWidget *parent)
    : QOpenGLWidget(parent)
{
    system_ = nullptr;
    lastNs_ = 0;

    clock_.start();
    lastNs_ = clock_.nsecsElapsed();

    setAutoFillBackground(false);
    setUpdateBehavior(QOpenGLWidget::NoPartialUpdate);
}

void ParticlesView::setMask(const QImage &mask)
{
    mask_ = mask;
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

    if (!system_)
        return;

    qint64 now = clock_.nsecsElapsed();
    float dt = float(now - lastNs_) / 1e9f;
    lastNs_ = now;

    if (dt > 0.05f)
        dt = 0.05f; // evita saltos

    system_->update(dt, mask_, rect());

    glLoadIdentity();
    glBegin(GL_POINTS);
    for (const auto &p : system_->particles())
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
