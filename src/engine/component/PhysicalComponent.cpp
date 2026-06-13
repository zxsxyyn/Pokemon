#include "PhysicalComponent.h"
#include "engine/core/Context.h"
#include "engine/core/PhysicalEngine.h"

void PhysicalComponent::init() { g_ctx->getPhysicalEngine().registerComponent(this); }