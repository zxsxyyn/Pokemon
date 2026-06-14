#pragma once
#include <optional>
#include <string>
#include "engine/utils/math.h"

class Camera
{
public:
    Camera() = default;
    void update();
    void setFocus(const glm::vec2 *focus_target, const glm::vec2 &foucus_relative);
    void unFocus();

    void      move(const glm::vec2 &offset);
    void      setViewPort(const Rect &view_port);
    Rect      getViewPort() const;
    glm::vec2 getPosition() const { return m_view_port.position; }

    void                setLimitBounds(const Rect &limit_bounds);
    void                unsetLimitBounds() { m_limit_bounds = std::nullopt; }
    std::optional<Rect> getLimitBounds() const;

    glm::vec2 wordToScreen(const glm::vec2 &world_pos) const;
    glm::vec2 screenToWorld(const glm::vec2 &screen_pos) const;

    std::string desc() const;  // for debug

private:
    void                clampInLimitBounds();
    Rect                m_view_port;
    std::optional<Rect> m_limit_bounds;
    const glm::vec2    *m_focus = nullptr;
    glm::vec2           m_foucus_relative;
};