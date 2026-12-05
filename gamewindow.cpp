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
    entt::registry& registry = EntityManager::instance()->registry();

    engine->Update(registry, this->context());

    // paintGL runs only when Qt is asked to redraw. Request the next frame
    // so the fixed step keeps accumulating.
    update();
}