#pragma once
#include <functional>
#include "Cmd.h"

class InteractionContext;
using CmdHandler = std::function<void(InteractionContext &, Json::Value)>;

class CmdRegistry
{
    std::unordered_map<CmdType, CmdHandler> handlers__;

public:
    CmdRegistry()               = default;
    CmdRegistry(CmdRegistry &&) = delete;

    void init();  // 初始化命令注册表

    void       registerCmd(CmdType _Type, CmdHandler _Handler);  // 注册命令
    CmdHandler getHandler(CmdType _Type) const;                  // 获取命令执行器
};