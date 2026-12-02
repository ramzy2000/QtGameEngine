#include "System.h"
#include <QOpenGLFunctions>
#include "component/Position.h"
#include "component/Sprite.h"
#include "component/Rotation.h"
#include "component/Size.h"
#include "component/Color.h"

void InputSystem(entt::registry& registry, float dt)
{

}

void RenderSystem(SpriteRenderer* spriteRenderer, entt::registry& registry, QOpenGLContext* context, float dt)
{
    QOpenGLFunctions* f = context->functions();

    f->glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    auto view = registry.view<Position, Sprite, Rotation, Size, Color>();

    for(auto entity: view) {
        auto &sprite = view.get<Sprite>(entity);
        auto &position = view.get<Position>(entity);
        auto &size = view.get<Size>(entity);
        auto &rotation = view.get<Rotation>(entity);
        auto &color = view.get<Color>(entity);
        // ...

        spriteRenderer->DrawSprite(sprite.textureId, position.location, size.value, rotation.value, color.value);
    }
}