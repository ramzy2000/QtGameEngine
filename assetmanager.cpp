#include "assetmanager.h"
#include <QOpenGLShader>
#include "logger.h"

AssetManager::AssetManager() {}

AssetManager* AssetManager::instance()
{
    if(!_instance)
    {
        _instance = new AssetManager();
    }
    return _instance;
}

// load a shader
QOpenGLShaderProgram* AssetManager::LoadShader(QString vertexShaderPath, QString fragmentShaderPath, QString name)
{
    // check if shader is alredy named
    if(_shaders.contains(name))
    {
        return _shaders[name];
    }

    // compile vertex shader
    QOpenGLShader vertexShader(QOpenGLShader::Vertex);
    if(!vertexShader.compileSourceFile(vertexShaderPath))
    {
        Logger::instance()->LogMessage("Failed to compile vertex shader.");
        Logger::instance()->LogMessage(vertexShader.log());
        return nullptr;
    }

    // compile fragment shader
    QOpenGLShader fragmentShader(QOpenGLShader::Fragment);
    if(!fragmentShader.compileSourceFile(fragmentShaderPath))
    {
        Logger::instance()->LogMessage("Failed to compile frament shader.");
        Logger::instance()->LogMessage(vertexShader.log());
        return nullptr;
    }


    // load shader
    QOpenGLShaderProgram* program = new QOpenGLShaderProgram();
    program->addShader(&vertexShader);
    program->addShader(&fragmentShader);

    // add new shader to storeage map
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

AssetManager* AssetManager::_instance = nullptr;