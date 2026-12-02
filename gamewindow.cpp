#include "gamewindow.h"
#include "logger.h"
#include "entitymanager.h"

GameWindow::GameWindow(QWidget *parent) : QOpenGLWidget(parent)
{}

void GameWindow::initializeGL()
{
    // Set up the rendering context, load shaders and other resources, etc.:
    QOpenGLFunctions *f = QOpenGLContext::currentContext()->functions();
    f->glClearColor(0.392f, 0.584f, 0.929f, 1.0f);

    //...
    Logger::instance()->LogMessage("Game Started");

    engine.Init(EntityManager::instance()->registry(), context());
}

void GameWindow::resizeGL(int w, int h)
{
    QOpenGLFunctions *f = QOpenGLContext::currentContext()->functions();
    f->glViewport(0, 0, w, h);
}

void GameWindow::paintGL()
{
    // Draw the scene:
    QOpenGLFunctions *f = QOpenGLContext::currentContext()->functions();

    // Calculate delta time in seconds
    qint64 now = timer.elapsed();
    float dt = (now - lastFrameTime) / 1000.0f; // ms → seconds
    lastFrameTime = now;

    entt::registry& registry = EntityManager::instance()->registry();

    if(accumulator >= 1 / 60)
    {
        engine.FixedUpdate(registry, dt);
        accumulator = 0.0f;
    }
    else
    {
        accumulator += dt;
    }

    engine.Update(registry, this->context(), dt);
}