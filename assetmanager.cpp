#include "assetmanager.h"
#include <QOpenGLShader>
#include "logger.h"

AssetManager::AssetManager(QObject* parent, Logger* logger) : QObject(parent)
{
    this->logger = logger;
}

// load a shader
QOpenGLShaderProgram* AssetManager::LoadShader(QString vertexShaderPath, QString fragmentShaderPath, QString name)
{
    // check if shader is alredy named
    if(_shaders.contains(name))
    {
        return _shaders[name];
    }

    QOpenGLShaderProgram* program = new QOpenGLShaderProgram();

    if(!program->addShaderFromSourceFile(QOpenGLShader::Vertex, vertexShaderPath))
    {
        emit logger->LogMessage("Failed to compile vertex shader.");
        emit logger->LogMessage(program->log());
        delete program;
        return nullptr;
    }

    if(!program->addShaderFromSourceFile(QOpenGLShader::Fragment, fragmentShaderPath))
    {
        emit logger->LogMessage("Failed to compile fragment shader.");
        emit logger->LogMessage(program->log());
        delete program;
        return nullptr;
    }

    if(!program->link())
    {
        emit logger->LogMessage("Failed to link shader program.");
        emit logger->LogMessage(program->log());
        delete program;
        return nullptr;
    }

    _shaders[name] = program;
    return program;
}

bool AssetManager::UnloadShader(QString name)
{
    // check if shader is loaded
    if(!_shaders.contains(name))
    {
        return false;
    }

    // unload shader
    QOpenGLShaderProgram* shaderProgram = _shaders[name];
    delete shaderProgram;

    // remove pointer from map
    _shaders.remove(name);
    return true;
}

QOpenGLTexture* AssetManager::LoadTexture(QString filePath, QString name)
{
    // check if already loaded
    if(_textures.contains(name))
    {
        return nullptr;
    }

    // Prepare texture
    QOpenGLTexture *texture = new QOpenGLTexture(QImage(filePath).flipped());
    texture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
    texture->setMagnificationFilter(QOpenGLTexture::Linear);

    _textures[name] = texture;

    return texture;
}

QOpenGLTexture* AssetManager::GetTexture(QString name)
{
    // check if already loaded
    if(_textures.contains(name))
    {
        return _textures[name];
    }
    return nullptr;
}
