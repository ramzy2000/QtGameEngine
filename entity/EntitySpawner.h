#ifndef ENTITYSPAWNER_H
#define ENTITYSPAWNER_H

#include <entt/entt.hpp>
#include <glm/vec2.hpp>

class EntitySpawner
{
protected:
    entt::registry& registry;
public:
    EntitySpawner(entt::registry& registry);

    // spawn a entity
    virtual entt::entity SpawnEntity(glm::vec2 worldLocation);
};

#endif // ENTITYSPAWNER_H
