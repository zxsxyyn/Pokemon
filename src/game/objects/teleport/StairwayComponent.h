#pragma once

#include "engine/utils/Sequence.h"
#include "TeleportComponent.h"

class StairwayComponent : public TeleportComponent
{
    Sequence seq__;

public:
    using TeleportComponent::TeleportComponent;

    void update(float _Dt) override;

private:
    void _goIn(GameObject *_Obj) override;
    void _goOut(GameObject *_Obj) override;
};