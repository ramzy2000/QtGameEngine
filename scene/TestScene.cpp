#include "TestScene.h"
#include "assetmanager.h"
#include "entity/PlayerSpawner.h"
TestScene::TestScene() {}

void TestScene::Enter(entt::registry& registry)
{
    // spawn entites in the scene
    QOpenGLShaderProgram* shaderProgram = AssetManager::instance()->LoadShader("://shaders/defaultVertexShader.vert", "://shaders/defaultFragmentShader.frag", "default");

    QOpenGLTexture* texture = AssetManager::instance()->LoadTexture(":/texture/texture/Characters(100x100 split)/Soldier/Soldier/Soldier_Idle.png", "Soldier_Idle");

    PlayerSpawner playerSpawner(registry);

    playerSpawner.SpawnEntity(glm::vec2(1.0f, 1.0f));
}