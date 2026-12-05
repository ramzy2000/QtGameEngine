#include "engine.h"
#include "system/System.h"
#include "scene/TestScene.h"
#include "assetmanager.h"
#include <QDebug>
#include <QString>

Engine::Engine(QObject* object, Logger* logger) : QObject(object)
{
    assetManager = new AssetManager(this, logger);
    this->logger = logger;
}

Engine::~Engine()
{
    if(spriteRenderer)
    {
        delete spriteRenderer;
    }
}

// update the engine
void Engine::Update(entt::registry& registry, QOpenGLContext* context, float dt)
{
    InputSystem(registry, dt);
    if(spriteRenderer)
    {
        RenderSystem(spriteRenderer, registry, context, dt);
    }
    qDebug() << "Update "+QString::number(dt);
}

void Engine::Init(entt::registry& registry, QOpenGLContext* context)
{
    Q_UNUSED(context);

    QOpenGLShaderProgram* shaderProgram = assetManager->LoadShader(":/shaders/defaultVertexShader.vert", ":/shaders/defaultFragmentShader.frag", "default");
    if(!shaderProgram)
    {
        emit logger->LogMessage("Engine init aborted: default shader failed to load.");
        return;
    }

    spriteRenderer = new SpriteRenderer(shaderProgram);
    TestScene testScene;
    testScene.Enter(registry, assetManager);
}

// fixed update the engine
void Engine::FixedUpdate(entt::registry& registry, float dt)
{
    emit logger->LogMessage("Fixed update ");
}