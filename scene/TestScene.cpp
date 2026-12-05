#include "TestScene.h"
#include "AssetManager.h"
#include "entity/PlayerSpawner.h"

TestScene::TestScene() {}

void TestScene::Enter(entt::registry& registry, AssetManager* assetManager)
{
    QOpenGLTexture* texture = assetManager->LoadTexture(":/texture/texture/Characters(100x100 split)/Soldier/Soldier/Soldier_Idle.png", "Soldier_Idle");

    PlayerSpawner playerSpawner(registry);

    playerSpawner.SpawnEntity(glm::vec2(1.0f, 1.0f));
}