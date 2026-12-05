#ifndef TRANSFORM_H
#define TRANSFORM_H
#include <glm/vec2.hpp>

struct Transform
{
    glm::vec2 prev;
    glm::vec2 curr;
};

#endif // TRANSFORM_H
