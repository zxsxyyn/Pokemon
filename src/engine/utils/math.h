#pragma once
#include <glm/glm.hpp>

struct Rect
{
    glm::vec2 position;
    glm::vec2 size;

    glm::vec2 leftTop() const { return position; }
    glm::vec2 rightBottom() const { return position + size; }
    glm::vec2 rightTop() const { return position + glm::vec2(size.x, 0); }
    glm::vec2 leftBottom() const { return position + glm::vec2(0, size.y); }
};