#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include <QObject>
#include <QOpenGLWidget>
#include <QWidget>
#include <QOpenGLFunctions>
#include <entt/entt.hpp>
#include <QElapsedTimer>
#include "engine.h"
#include "logger.h"

class GameWindow : public QOpenGLWidget
{
    Q_OBJECT
public:
    GameWindow(QWidget *parent = nullptr, Logger* logger = nullptr);

    QElapsedTimer timer;
    qint64 lastFrameTime = 0.0f;

    Engine* engine;

    Logger* logger;

    void initializeGL() override;

    void resizeGL(int w, int h) override;

    void paintGL() override;

private:
    float accumulator = 0.0f;
};

#endif // GAMEWINDOW_H
