#pragma once

#include "engine/utils/Sequence.h"
#include "TeleportComponent.h"

class DoorComponent : public TeleportComponent
{
public:
    using TeleportComponent::TeleportComponent;

    void update(float _Dt) override;

private:
    void _goIn(GameObject *_Obj) override;
    void _goOut(GameObject *_Obj) override;

    Sequence seq__;  // 进门/出门的整个过程
};