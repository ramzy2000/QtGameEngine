#include "engine.h"
#include "system/System.h"
#include "scene/TestScene.h"

Engine::Engine() {}

// update the engine
void Engine::Update(entt::registry& registry, QOpenGLContext* context, float dt)
{
    InputSystem(registry, dt);
    RenderSystem(registry, context, dt);
}

void Engine::Init(entt::registry& registry, QOpenGLContext* context)
{
    TestScene testScene;
    testScene.Enter(registry);
}

// fixed update the engine
void Engine::FixedUpdate(entt::registry& registry, float dt)
{

}