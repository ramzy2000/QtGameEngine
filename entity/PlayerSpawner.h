#ifndef PLAYERSPAWNER_H
#define PLAYERSPAWNER_H

#include "EntitySpawner.h"

class PlayerSpawner : public EntitySpawner
{
public:
    PlayerSpawner(entt::registry& registry);

    // spawn a entity
    entt::entity SpawnEntity(glm::vec2 worldLocation) override;
};

#endif // PLAYERSPAWNER_H
