#ifndef SCENE_H
#define SCENE_H

#include <entt/entt.hpp>
#include "AssetManager.h"

class Scene
{
public:
    virtual void Enter(entt::registry& registry, AssetManager* assetManager)
    {

    }

    virtual void Exit(entt::registry& registry, AssetManager* assetManager)
    {

    }
};

#endif // SCENE_H
