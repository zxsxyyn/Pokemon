#include "InteractState.h"
#include "engine/core/Context.h"
#include "engine/core/DialogBox.h"

#include "IdleState.h"

void InteractState::enter()
{
    auto &dialogBox = g_ctx->getDialogBox();

    // test
    dialogBox.show({ "Hi! I'm Professor Oak!", "How's your Pokedex coming along?" });
}

std::unique_ptr<State> InteractState::update(float _Dt)
{
    if (!g_ctx->getDialogBox().isActive()) { return std::make_unique<IdleState>(player__); }
    return nullptr;
}