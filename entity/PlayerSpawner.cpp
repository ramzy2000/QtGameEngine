#include "PlayerSpawner.h"
#include "component/tag/PlayerTag.h"

PlayerSpawner::PlayerSpawner(entt::registry& registry) : EntitySpawner(registry)
{

}

entt::entity PlayerSpawner::SpawnEntity(glm::vec2 worldLocation)
{
    entt::entity entity = EntitySpawner::SpawnEntity(worldLocation);
    registry.emplace<PlayerSpawner>(entity);
    return entity;
}
