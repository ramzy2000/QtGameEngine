#ifndef SCENEMANAGER_H
#define SCENEMANAGER_H
#include "scene/Scene.h"
#include <QObject>
#include "assetmanager.h"

class SceneManager : public QObject
{
    Q_OBJECT
private:
    SceneManager(QObject* parent, AssetManager* assetManager);
    Scene* _currentScene = nullptr;
    AssetManager* assetManager;
public:
    void LoadScene(Scene* scene);
};

#endif // SCENEMANAGER_H
