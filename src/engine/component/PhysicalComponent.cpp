#include "PhysicalComponent.h"
#include "engine/core/Context.h"
#include "engine/core/PhysicalEngine.h"
#include "engine/object/GameObject.h"
#include "engine/component/TransformComponent.h"

void PhysicalComponent::init() { g_ctx->getPhysicalEngine().registerComponent(this); }

void PhysicalComponent::cleanup() { g_ctx->getPhysicalEngine().unregisterComponent(this); }

bool PhysicalComponent::stepOver() const { return stepOver__; }