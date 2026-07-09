#include "InteractState.h"
#include "../PlayerComponent.h"
#include "engine/core/Context.h"
#include "engine/cmd/InteractionEngine.h"

#include "IdleState.h"
#include "engine/component/InteractableComponent.h"

void InteractState::enter() { interactable__->onInteract(player__->getOwner()); }

std::unique_ptr<State> InteractState::update(float _Dt)
{
    if (!g_ctx->getInteractionEngine().isRunning()) { return std::make_unique<IdleState>(player__); }
    return nullptr;
}