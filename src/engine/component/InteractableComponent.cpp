#include "InteractableComponent.h"
#include "engine/object/GameObject.h"
#include "engine/core/Context.h"
#include "engine/cmd/InteractionEngine.h"

void InteractableComponent::onInteract(GameObject *_Player)
{
    auto              &engine = g_ctx->getInteractionEngine();
    InteractionContext ctx;
    ctx.player    = _Player;
    ctx.target    = getOwner();
    ctx.dialogBox = &g_ctx->getDialogBox();
    engine.start(onInteractCmds__, ctx);
}