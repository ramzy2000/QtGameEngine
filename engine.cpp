#include "engine.h"
#include "system/System.h"
#include "scene/TestScene.h"
#include "assetmanager.h"

Engine::Engine()
{
    QOpenGLShaderProgram* shaderProgram = AssetManager::instance()->LoadShader("://shaders/defaultVertexShader.vert", "://shaders/defaultFragmentShader.frag", "default");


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
    RenderSystem(spriteRenderer, registry, context, dt);
}

void Engine::Init(entt::registry& registry, QOpenGLContext* context)
{
    QOpenGLShaderProgram* shaderProgram = AssetManager::instance()->LoadShader("://shaders/defaultVertexShader.vert", "://shaders/defaultFragmentShader.frag", "default");

    spriteRenderer = new SpriteRenderer(shaderProgram);
    TestScene testScene;
    testScene.Enter(registry);
}

// fixed update the engine
void Engine::FixedUpdate(entt::registry& registry, float dt)
{

}