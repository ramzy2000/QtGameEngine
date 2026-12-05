#include "System.h"
#include <QOpenGLFunctions>
#include "component/Transform.h"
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

    auto view = registry.view<Transform, Sprite, Rotation, Size, Color>();

    for(auto entity: view) {
        auto &sprite = view.get<Sprite>(entity);
        auto &transform = view.get<Transform>(entity);
        auto &size = view.get<Size>(entity);
        auto &rotation = view.get<Rotation>(entity);
        auto &color = view.get<Color>(entity);
        // ...
        glm::vec2 pos = (transform.curr - transform.prev);
        pos.x = pos.x * alpha;
        pos.y = pos.y * alpha;

        pos = transform.prev + pos;

        spriteRenderer->DrawSprite(sprite.textureId, pos, size.value, rotation.value, color.value);
    }
}