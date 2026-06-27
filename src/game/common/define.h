
#include <glm/vec2.hpp>

#pragma once
enum class Direction
{
    UP,
    DOWN,
    LEFT,
    RIGHT
};

inline glm::vec2 directionToVec2(Direction _Dir)
{
    switch (_Dir) {
    case Direction::UP: return glm::vec2(0, -1);
    case Direction::DOWN: return glm::vec2(0, 1);
    case Direction::LEFT: return glm::vec2(-1, 0);
    case Direction::RIGHT: return glm::vec2(1, 0);
    default: return glm::vec2(0, 0);
    }
    return glm::vec2(0, 0);
}