#pragma once

#include "TeleportComponent.h"

class ExitComponent : public TeleportComponent
{
public:
    using TeleportComponent::TeleportComponent;

private:
    void _goIn(GameObject *_Obj) override;
    void _goOut(GameObject *_Obj) override {}  // Do nothing
};