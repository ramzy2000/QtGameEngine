#ifndef SYSTEM_H
#define SYSTEM_H

#include <entt/entt.hpp>
#include <QOpenGLContext>
#include "SpriteRenderer.h"

void InputSystem(entt::registry& registry);

void RenderSystem(double alpha, SpriteRenderer* spriteRenderer, entt::registry& registry, QOpenGLContext* context);

#endif // SYSTEM_H
