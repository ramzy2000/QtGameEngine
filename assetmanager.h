#ifndef ASSETMANAGER_H
#define ASSETMANAGER_H

#include <QString>
#include <QMap>
#include <QOpenGLShaderProgram>
#include <QOpenGLTexture>

class AssetManager
{
private:
    AssetManager();
    static AssetManager* _instance;
    QMap<QString, QOpenGLShaderProgram*> _shaders;
    QMap<QString, QOpenGLTexture*> _textures;

public:
    static AssetManager* instance();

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
