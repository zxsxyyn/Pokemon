#include "SpriteComponent.h"
#include <optional>
#include "TransformComponent.h"
#include "engine/core/Context.h"
#include "engine/render/Sprite.h"
#include "engine/render/RenderManager.h"
#include "engine/render/Renderer.h"
#include "engine/object/GameObject.h"

SpriteComponent::SpriteComponent(std::string const &_Texture, std::optional<SDL_FRect> _SrcRect, glm::vec2 _Offset)
    : sprite__(_Texture, _SrcRect)
    , offset__(_Offset)
{}

SpriteComponent::~SpriteComponent() { cleanup(); }

void SpriteComponent::init()
{
    // 向渲染管理器注册自己的渲染批次，游戏对象精灵图默认在0号批次
    auto &renderMgr = g_ctx->getRenderManager();
    renderMgr.registerComponent(this, 0, true);

    // 获取精灵位置组件
    trans__ = owner_->getComponent<TransformComponent>();
}

void SpriteComponent::render()
{
    if (!trans__) { trans__ = owner_->getComponent<TransformComponent>(); }
    if (trans__ && isVisible__) {
        g_ctx->getRenderer().drawSpiritInView(sprite__, g_ctx->getCamera(), trans__->position() + offset__);
    }
}

void SpriteComponent::cleanup() { g_ctx->getRenderManager().unregisterComponent(this, 0); }

glm::vec2 SpriteComponent::position() const { return trans__ ? trans__->position() : glm::vec2(0, 0); }

bool SpriteComponent::operator<(const Renderable &other) const
{
    const SpriteComponent *otherSprite = dynamic_cast<const SpriteComponent *>(&other);
    if (otherSprite) { return this->position().y < otherSprite->position().y; }
    return false;
}