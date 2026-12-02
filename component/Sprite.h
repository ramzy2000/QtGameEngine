#ifndef SPRITE_H
#define SPRITE_H
#include <QOpenGLVertexArrayObject>
#include <QOpenGLBuffer>

struct Sprite
{
    unsigned int quadVAO;
    QOpenGLVertexArrayObject *m_vao;
    QOpenGLBuffer *m_vbo;
};

#endif // SPRITE_H
