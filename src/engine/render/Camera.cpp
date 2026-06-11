#include "Camera.h"

#include <sstream>
#include "glm/detail/func_common.hpp"
#include "glm/detail/type_vec.hpp"

void Camera::update()
{
    if (m_focus) {
        m_view_port.position = *m_focus + m_foucus_relative;
        clampInLimitBounds();
    }
}

void Camera::setFocus(const glm::vec2 *focus_target, const glm::vec2 &foucus_relative)
{
    m_focus              = focus_target;
    m_foucus_relative    = foucus_relative;
    m_view_port.position = *m_focus + m_foucus_relative;
    clampInLimitBounds();
}

void Camera::unFocus() { m_focus = nullptr; }

void Camera::move(const glm::vec2 &offset)
{
    m_view_port.position += offset;
    clampInLimitBounds();
}

void Camera::setViewPort(const Rect &view_port)
{
    m_view_port = view_port;
    clampInLimitBounds();
}

Rect Camera::getViewPort() const { return m_view_port; }

void Camera::setLimitBounds(const Rect &limit_bounds)
{
    m_limit_bounds = limit_bounds;
    clampInLimitBounds();
}

std::optional<Rect> Camera::getLimitBounds() const { return m_limit_bounds; }

glm::vec2 Camera::wordToScreen(const glm::vec2 &world_pos) const { return world_pos - m_view_port.position; }

glm::vec2 Camera::screenToWorld(const glm::vec2 &screen_pos) const { return screen_pos + m_view_port.position; }

void Camera::clampInLimitBounds()
{
    if (m_limit_bounds.has_value()) {
        auto min_pos = m_limit_bounds->position;
        auto max_pos = m_limit_bounds->position + m_limit_bounds->size - m_view_port.size;

        max_pos.x = std::max(min_pos.x, max_pos.x);
        max_pos.y = std::max(min_pos.y, max_pos.y);

        m_view_port.position = glm::clamp(m_view_port.position, min_pos, max_pos);
    }
}

std::string Camera::desc() const
{
    std::stringstream ss;
    ss << "Camera: " << m_view_port.position.x << ", " << m_view_port.position.y << ", " << m_view_port.size.x << ", "
       << m_view_port.size.y;
    return ss.str();
}