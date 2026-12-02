#include "EntitySpawner.h"
#include "component/Position.h"

EntitySpawner::EntitySpawner(entt::registry& registry) : registry(registry)
{

}

entt::entity EntitySpawner::SpawnEntity(glm::vec2 worldLocation)
{
    // create the entity
    entt::entity entity = registry.create();

    // create Position component
    Position position{worldLocation};

    // atttach component
    registry.emplace<Position>(entity, position);

    // return entity
    return entity;
}
