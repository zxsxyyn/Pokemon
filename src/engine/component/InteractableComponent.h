#pragma once

#include "engine/component/Component.h"
#include "engine/cmd/Cmd.h"

class InteractableComponent : public Component
{
    CmdList onInteractCmds__;       // 交互命令表
    bool    interacted__{ false };  // 是否已经交互过

public:
    InteractableComponent(CmdList &&_Cmds)
        : onInteractCmds__(std::move(_Cmds))
    {}

    // 触发交互
    void onInteract(GameObject *_Player);

    // 获取交互命令表
    CmdList &scripts() { return onInteractCmds__; }
};