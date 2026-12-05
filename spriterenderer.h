#ifndef SPRITERENDERER_H
#define SPRITERENDERER_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <QOpenGLShaderProgram>
#include <QOpenGLTexture>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLBuffer>
#include <QOpenGLFunctions>
#include <QObject>

class SpriteRenderer : public QObject
{
    Q_OBJECT
public:
    // Constructor (inits shaders/shapes)
    SpriteRenderer(QObject* parent, QOpenGLShaderProgram* shader);
    // Destructor
    ~SpriteRenderer();
    // Renders a defined quad textured with given sprite
    void DrawSprite(GLuint textureId, glm::vec2 position, glm::vec2 size = glm::vec2(10.0f, 10.0f), float rotate = 0.0f, glm::vec3 color = glm::vec3(1.0f));
private:
    // Render state
    QOpenGLShaderProgram* shader;
    unsigned int quadVAO;
    QOpenGLVertexArrayObject* vertexArrayObject;
    QOpenGLBuffer* bufferObject;
    // Initializes and configures the quad's buffer and vertex attributes
    void initRenderData();
};

#endif // SPRITERENDERER_H
