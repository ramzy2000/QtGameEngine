#include "GameWindow.h"
#include "Logger.h"
#include "EntityManager.h"
#include <QDebug>
#include <QTimer>

GameWindow::GameWindow(QWidget *parent, Logger* logger)
    : QOpenGLWidget(parent)
    , logger(logger)
{
    engine = new Engine(this, this->logger);
}

void GameWindow::initializeGL()
{
    // Set up the rendering context, load shaders and other resources, etc.:
    QOpenGLFunctions *f = QOpenGLContext::currentContext()->functions();
    f->glClearColor(0.392f, 0.584f, 0.929f, 1.0f);

    //...
    emit logger->LogMessage("Game Started");

    engine->Init(EntityManager::instance()->registry(), context());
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

    auto now = timer.elapsed(); // ms since start
    auto dt = now - lastFrameTime;
    lastFrameTime = now;


    entt::registry& registry = EntityManager::instance()->registry();

    if(accumulator >= 1.0 / 60.0)
    {
        engine->FixedUpdate(registry, dt);
        accumulator = 0.0f;
    }
    else
    {
        accumulator += dt;
    }

    engine->Update(registry, this->context(), dt);
    timer.restart();
}