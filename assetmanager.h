#ifndef ASSETMANAGER_H
#define ASSETMANAGER_H

#include <QString>
#include <QMap>
#include <QOpenGLShaderProgram>
#include <QOpenGLTexture>
#include <QObject>
#include "Logger.h"

class AssetManager : public QObject
{
    Q_OBJECT
private:
    QMap<QString, QOpenGLShaderProgram*> _shaders;
    QMap<QString, QOpenGLTexture*> _textures;
    Logger* logger;
public:
    AssetManager(QObject* parent, Logger* logger);
    // load a shader
    QOpenGLShaderProgram* LoadShader(QString vertexShaderPath, QString fragmentShaderPath, QString name);

    // get a shader
    QOpenGLShaderProgram* GetShader(QString name);

    QOpenGLTexture* GetTexture(QString name);

    // unload shader
    bool UnloadShader(QString name);

    // load a texture
    QOpenGLTexture* LoadTexture(QString filePath, QString name);
};

#endif // ASSETMANAGER_H
