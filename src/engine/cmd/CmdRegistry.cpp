#include "CmdRegistry.h"
#include <json/value.h>
#include <string>
#include <vector>
#include "Cmd.h"
#include "InteractionEngine.h"
#include "engine/core/DialogBox.h"

static std::vector<std::string> ParseLines(Json::Value const &_Val)
{
    std::vector<std::string> res;
    for (auto &l : _Val) { res.emplace_back(l.asString()); }
    return res;
}

void CmdRegistry::registerCmd(CmdType _Type, CmdHandler _Handler) { handlers__[_Type] = std::move(_Handler); }

CmdHandler CmdRegistry::getHandler(CmdType _Type) const
{
    if (handlers__.find(_Type) != handlers__.end()) { return handlers__.at(_Type); }
    return nullptr;
}

void CmdRegistry::init()
{
    // TEXT 命令, 启动对话框
    registerCmd(CmdType::TEXT, [](InteractionContext &_Ctx, Json::Value _Params) {
        auto &d = _Ctx.dialogBox;
        d->showMain(ParseLines(_Params["lines"]));
        _Ctx.waitDialog = true;
        d->setOnComplete([&_Ctx]() { _Ctx.waitDialog = false; });
    });

    // OPTION 命令, 启动选项对话框
    registerCmd(CmdType::OPTIONS, [](InteractionContext &_Ctx, Json::Value _Params) {
        auto &d = _Ctx.dialogBox;
        if (_Params.isMember("info")) {
            auto info = ParseLines(_Params["info"]);
            d->showOptions(
                ParseLines(_Params["options"]),
                [&_Ctx, &_Params](int _Case) { _Ctx.pc = _Params["cases"][_Case].asInt(); },
                [&d, info](int _Case) { d->showMain({ info[_Case] }); });
        }
        else {
            d->showOptions(ParseLines(_Params["options"]), [&_Ctx, &_Params](int _Case) {
                _Ctx.pc = _Params["cases"][_Case].asInt();
            });
        }
        _Ctx.waitDialog = true;
    });

    // EXIT 命令, 退出交互
    registerCmd(CmdType::EXIT, [](InteractionContext &_Ctx, Json::Value _Params) { _Ctx.shoudExit = true; });
}