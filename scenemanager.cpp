#include "scenemanager.h"
#include "entitymanager.h"

SceneManager::SceneManager(QObject* parent, AssetManager* assetManager) : QObject(parent)
{
    this->assetManager = assetManager;
}

void SceneManager::LoadScene(Scene* scene)
{
    entt::registry& registry = EntityManager::instance()->registry();

    if(!_currentScene)
    {
        _currentScene = scene;
        _currentScene->Enter(registry, assetManager);
        return;
    }

    // start load screen

    // unload current scene
    _currentScene->Exit(registry, assetManager);
    // load new scene
    _currentScene->Enter(registry, assetManager);

    // end load screen and display new scene
}
