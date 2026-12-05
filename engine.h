#ifndef ENGINE_H
#define ENGINE_H

#include <entt/entt.hpp>
#include <QOpenGLContext>
#include "SpriteRenderer.h"
#include <QObject>
#include "AssetManager.h"

class Engine : public QObject
{
    Q_OBJECT
public:
    Engine(QObject* object, Logger* logger);
    ~Engine();

    AssetManager* assetManager = nullptr;

    SpriteRenderer* spriteRenderer = nullptr;

    Logger* logger;

    void Init(entt::registry& registry, QOpenGLContext* context);

    // update the engine
    void Update(entt::registry& registry, QOpenGLContext* context, float dt);

    // fixed update the engine
    void FixedUpdate(entt::registry& registry, float dt);
};

#endif // ENGINE_H
