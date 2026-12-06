#include "SpawnSprite.h"
#include "component/Position.h"
#include "component/Rotation.h"
#include "component/Size.h"
#include "component/Sprite.h"
#include "glm/vec2.hpp"

entt::entity SpawnSprite(entt::registry& r, glm::vec2 pos, float rotation, glm::vec2 size, GLuint textureId)
{
    entt::entity e = r.create();
    r.emplace<Position>(e, Position{pos, pos});
    r.emplace<Rotation>(e, Rotation{rotation, rotation});
    r.emplace<Size>(e, Size{size, size});
    r.emplace<Sprite>(e, Sprite{textureId});
    return e;
}