#include "SpriteRenderer.h"
#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <glm/glm.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <QVector>
#include <QVector2D>

SpriteRenderer::SpriteRenderer(QObject* parent, QOpenGLShaderProgram* shader) : QObject(parent)
{
    this->shader = shader;

    vertexArrayObject = new QOpenGLVertexArrayObject();
    bufferObject = new QOpenGLBuffer();
    this->initRenderData();
}

SpriteRenderer::~SpriteRenderer()
{
    bufferObject->destroy();
    delete vertexArrayObject;
    delete bufferObject;
}

void SpriteRenderer::DrawSprite(GLuint textureId, glm::vec2 position, glm::vec2 size, float rotate, glm::vec3 color)
{
    QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();

    f->glUseProgram(shader->programId());

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(position, 0.0f));  // first translate (transformations are: scale happens first, then rotation, and then final translation happens; reversed order)

    model = glm::translate(model, glm::vec3(0.5f * size.x, 0.5f * size.y, 0.0f)); // move origin of rotation to center of quad
    model = glm::rotate(model, glm::radians(rotate), glm::vec3(0.0f, 0.0f, 1.0f)); // then rotate
    model = glm::translate(model, glm::vec3(-0.5f * size.x, -0.5f * size.y, 0.0f)); // move origin back

    model = glm::scale(model, glm::vec3(size, 1.0f)); // last scale

    int modelLoc = this->shader->uniformLocation("model");

    f->glUniformMatrix4fv(modelLoc,1, GL_FALSE, glm::value_ptr(model));

    int spriteColorLoc = this->shader->uniformLocation("spriteColor");
    f->glUniform3fv(spriteColorLoc, 1, glm::value_ptr(color));
    // render textured quad

    f->glActiveTexture(GL_TEXTURE0);

    f->glBindTexture(GL_TEXTURE0, textureId);

    vertexArrayObject->bind();
    f->glDrawArrays(GL_TRIANGLES, 0, 6);
    vertexArrayObject->release();
}

void SpriteRenderer::initRenderData()
{
    QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();

    f->glUseProgram(shader->programId());
    float vertices[] = {
        // pos      // tex
        0.0f, 1.0f, 0.0f, 1.0f,
        1.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.0f,

        0.0f, 1.0f, 0.0f, 1.0f,
        1.0f, 1.0f, 1.0f, 1.0f,
        1.0f, 0.0f, 1.0f, 0.0f
    };

    vertexArrayObject->create();
    vertexArrayObject->bind();
    bufferObject->create();

    bufferObject->setUsagePattern(QOpenGLBuffer::StaticDraw);
    bufferObject->bind();
    bufferObject->allocate(vertices, sizeof(vertices));
    shader->bind();

    f->glEnableVertexAttribArray(0);
    f->glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    f->glBindBuffer(GL_ARRAY_BUFFER, 0);

    bufferObject->release();
    vertexArrayObject->release();
    shader->release();
}