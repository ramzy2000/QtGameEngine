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
void AssetManager::LoadShader(QString vertexShaderPath, QString fragmentShaderPath, QString name)
{
    // check if shader is alredy named
    if(_shaders.contains(name))
    {
        return;
    }

    // compile vertex shader
    QOpenGLShader vertexShader(QOpenGLShader::Vertex);
    if(!vertexShader.compileSourceFile(vertexShaderPath))
    {
        Logger::instance()->LogMessage("Failed to compile vertex shader.");
        Logger::instance()->LogMessage(vertexShader.log());
        return;
    }

    // compile fragment shader
    QOpenGLShader fragmentShader(QOpenGLShader::Fragment);
    fragmentShader.compileSourceFile(fragmentShaderPath);
    if(!fragmentShader.compileSourceFile(vertexShaderPath))
    {
        Logger::instance()->LogMessage("Failed to compile frament shader.");
        Logger::instance()->LogMessage(vertexShader.log());
        return;
    }


    // load shader
    QOpenGLShaderProgram* program = new QOpenGLShaderProgram();
    program->addShader(&vertexShader);
    program->addShader(&fragmentShader);

    // add new shader to storeage map
    _shaders[name] = program;
}

// get a shader
QOpenGLShaderProgram* AssetManager::GetShader(QString name)
{
    if(_shaders.contains(name))
    {
        Logger::instance()->LogMessage("Error shader "+name+" already loaded in asset manager.");
        return nullptr;
    }
    return _shaders[name];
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

AssetManager* AssetManager::_instance = nullptr;