#ifndef SYSTEM_H
#define SYSTEM_H

#include <entt/entt.hpp>
#include <QOpenGLContext>
#include "spriterenderer.h"

void InputSystem(entt::registry& registry, float dt);

void RenderSystem(SpriteRenderer* spriteRenderer, entt::registry& registry, QOpenGLContext* context, float dt);

#endif // SYSTEM_H
