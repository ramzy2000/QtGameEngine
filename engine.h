#ifndef ENGINE_H
#define ENGINE_H

#include <entt/entt.hpp>
#include <QOpenGLContext>
#include "spriterenderer.h"

class Engine
{
public:
    Engine();
    ~Engine();

    SpriteRenderer* spriteRenderer = nullptr;

    void Init(entt::registry& registry, QOpenGLContext* context);

    // update the engine
    void Update(entt::registry& registry, QOpenGLContext* context, float dt);

    // fixed update the engine
    void FixedUpdate(entt::registry& registry, float dt);
};

#endif // ENGINE_H
