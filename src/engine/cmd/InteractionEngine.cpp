#include "InteractionEngine.h"
#include "CmdRegistry.h"

InteractionEngine::InteractionEngine()
{
    cmdRegistry__ = std::make_unique<CmdRegistry>();
    cmdRegistry__->init();
}

InteractionEngine::~InteractionEngine() = default;

void InteractionEngine::start(CmdList _Program, InteractionContext _Ctx)
{
    ctx__     = _Ctx;
    program__ = std::move(_Program);
    running__ = true;
}

void InteractionEngine::update(float _Dt)
{
    if (!running__ || ctx__.waitDialog) return;

    auto &pc = ctx__.pc;
    // 执行当前指令
    if (!ctx__.shoudExit && pc < program__.size()) {
        const Cmd &cmd     = program__[pc];
        auto       handler = cmdRegistry__->getHandler(cmd.type);
        if (handler) { handler(ctx__, cmd.params); }
        pc++;
    }
    else {
        running__ = false;
    }
}