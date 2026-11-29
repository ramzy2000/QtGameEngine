#include "TestScene.h"
#include "assetmanager.h"

TestScene::TestScene() {}

void TestScene::Enter(entt::registry& registry)
{
    // spawn entites in the scene
    QOpenGLShaderProgram* shaderProgram = AssetManager::instance()->LoadShader("://shaders/defaultVertexShader.vert", "://shaders/defaultFragmentShader.frag", "default");
}