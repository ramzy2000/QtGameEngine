#include "spriterenderer.h"
#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <glm/glm.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <QVector>
#include <QVector2D>

SpriteRenderer::SpriteRenderer(QOpenGLShaderProgram* shader)
{
    this->shader = shader;
    this->initRenderData();
}

SpriteRenderer::~SpriteRenderer()
{
    QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
    f->glDeleteBuffers(1, &this->quadVAO);
}

void SpriteRenderer::DrawSprite(QOpenGLVertexArrayObject* vertexArrayObject, QOpenGLBuffer bufferObject, QOpenGLTexture* texture, glm::vec2 position, glm::vec2 size, float rotate, glm::vec3 color)
{
    glUseProgram(shader->programId());

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(position, 0.0f));  // first translate (transformations are: scale happens first, then rotation, and then final translation happens; reversed order)

    model = glm::translate(model, glm::vec3(0.5f * size.x, 0.5f * size.y, 0.0f)); // move origin of rotation to center of quad
    model = glm::rotate(model, glm::radians(rotate), glm::vec3(0.0f, 0.0f, 1.0f)); // then rotate
    model = glm::translate(model, glm::vec3(-0.5f * size.x, -0.5f * size.y, 0.0f)); // move origin back

    model = glm::scale(model, glm::vec3(size, 1.0f)); // last scale

    int modelLoc = this->shader->uniformLocation("model");

    glUniformMatrix4fv(modelLoc,1, GL_FALSE, glm::value_ptr(model));

    int spriteColorLoc = this->shader->uniformLocation("spriteColor");
    glUniform3fv(spriteColorLoc, 1, glm::value_ptr(color));
    // render textured quad

    glActiveTexture(GL_TEXTURE0);

    glBindTexture(GL_TEXTURE0, texture->textureId());

    vertexArrayObject->bind();
    glDrawArrays(GL_TRIANGLES, 0, 6);
    vertexArrayObject->release();
}

void SpriteRenderer::initRenderData()
{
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

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    bufferObject->release();
    vertexArrayObject->release();
    shader->release();
}