#include "Engine.h"
#include "system/System.h"
#include "scene/TestScene.h"
#include "AssetManager.h"
#include <QDebug>
#include <QString>
#include <QTime>
#include <QTimer>

Engine::Engine(QObject* object, Logger* logger) : QObject(object)
{
    assetManager = new AssetManager(this, logger);
    this->logger = logger;

    QOpenGLShaderProgram* shaderProgram = assetManager->LoadShader(":/shaders/defaultVertexShader.vert", ":/shaders/defaultFragmentShader.frag", "default");
    if(!shaderProgram)
    {
        emit logger->LogMessage("Engine init aborted: default shader failed to load.");
        return;
    }

    spriteRenderer = new SpriteRenderer(this, shaderProgram);

    timer.start();
}

Engine::~Engine()
{

}

// update the engine
void Engine::Update(entt::registry& registry, QOpenGLContext* context)
{
    // restart() returns milliseconds since the last restart. Reading elapsed()
    // after restart is the time since that call, which is 0 at millisecond resolution.
    elapsed = static_cast<double>(timer.restart());
    lag += elapsed;

    InputSystem(registry);

    // Bail after a few steps so a hitch cannot lock the frame.
    // Leftover lag stays, and later frames pay it back in slow motion.
    const int maxUpdates = 5;
    int updates = 0;
    while (lag >= MS_PER_UPDATE && updates < maxUpdates)
    {
        // update all AI

        qDebug() << "Fixed Update";

        // update physiscs
        lag -= MS_PER_UPDATE;
        ++updates;
    }

    double alpha = lag / MS_PER_UPDATE;
    RenderSystem(alpha, spriteRenderer, registry, context);
}

void Engine::Init(entt::registry& registry, QOpenGLContext* context)
{
    Q_UNUSED(context);
    TestScene testScene;
    testScene.Enter(registry, assetManager);

    // First frame should measure paint-to-paint time, not time since construction.
    timer.restart();
}