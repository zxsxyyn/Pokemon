#pragma once

#include <memory>
#include "Cmd.h"

class GameObject;
class CmdRegistry;
class DialogBox;

class InteractionContext
{
public:
    // data
    GameObject *player = nullptr;  // 玩家对象
    GameObject *target = nullptr;  // 交互目标对象

    DialogBox *dialogBox = nullptr;  // 对话框

    // state
    bool waitDialog{ false };  // 是否正在等待对话框
    int  pc{ 0 };              // 程序计数器
    bool shoudExit{ false };   // 是否应该退出
};

class InteractionEngine
{
    std::unique_ptr<CmdRegistry> cmdRegistry__;  // 命令注册表
    InteractionContext           ctx__;
    CmdList                      program__;           // 当前交互程序
    bool                         running__{ false };  // 是否正在运行交互程序

public:
    InteractionEngine();
    ~InteractionEngine();
    InteractionEngine(InteractionEngine &&) = delete;

    void start(CmdList _Program, InteractionContext _Ctx);  // 启动交互引擎
    void update(float _Dt);                                 // 更新交互引擎
    bool isRunning() const { return running__; }
};