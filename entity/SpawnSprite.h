#ifndef SPAWNSPRITE_H
#define SPAWNSPRITE_H

#include <entt/entt.hpp>
#include <glm/vec2.hpp>
#include <QOpenGLTexture>


entt::entity SpawnSprite(entt::registry& r, glm::vec2 pos, float rotation, glm::vec2 size, GLuint textureId);

#endif // SPAWNSPRITE_H
