#include "System.h"
#include <QOpenGLFunctions>
#include "component/Position.h"
#include "component/Sprite.h"
#include "component/Rotation.h"
#include "component/Size.h"
#include "component/Color.h"

void InputSystem(entt::registry& registry)
{

}

void RenderSystem(double alpha, SpriteRenderer* spriteRenderer, entt::registry& registry, QOpenGLContext* context)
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

        glm::vec2 pos = position.prev + ((position.curr - position.prev) * (float)alpha);

        float rot = rotation.prev + ((rotation.curr - rotation.prev) * (float)alpha);

        glm::vec2 s = size.prev + ((size.curr - size.prev) * (float)alpha);

        spriteRenderer->DrawSprite(sprite.textureId, pos, s, rot, color.value);
    }
}