#pragma once

#include "TeleportComponent.h"

class ExitComponent : public TeleportComponent
{
public:
    using TeleportComponent::TeleportComponent;

private:
    void _onEnter(GameObject *_Obj) override;
    void _onExit(GameObject *_Obj) override {}  // Do nothing
};