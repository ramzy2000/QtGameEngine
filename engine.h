#ifndef ENGINE_H
#define ENGINE_H

#include <entt/entt.hpp>
#include <QOpenGLContext>
#include "SpriteRenderer.h"
#include <QObject>
#include <QElapsedTimer>
#include "AssetManager.h"

class Engine : public QObject
{
    Q_OBJECT
public:
    QElapsedTimer timer;
    double previous;
    double elapsed;
    double lag = 0.0;

    double MS_PER_UPDATE = 16.7;

    Engine(QObject* object, Logger* logger);
    ~Engine();

    AssetManager* assetManager = nullptr;

    SpriteRenderer* spriteRenderer = nullptr;

    Logger* logger;

    void Init(entt::registry& registry, QOpenGLContext* context);

    // update the engine
    void Update(entt::registry& registry, QOpenGLContext* context);
};

#endif // ENGINE_H
