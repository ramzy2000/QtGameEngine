#ifndef TESTSCENE_H
#define TESTSCENE_H
#include "Scene.h"
#include "AssetManager.h"

class TestScene : public Scene
{
public:
    TestScene();

    virtual void Enter(entt::registry& registry, AssetManager* assetManager) override;
};

#endif // TESTSCENE_H
