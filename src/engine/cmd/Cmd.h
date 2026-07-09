#pragma once
#include <vector>
#include <json/json.h>

enum class CmdType
{
    NONE,       // 无效命令
    TEXT,       // 显示对话文字  params: { "lines": ["...", "..."] }
    OPTIONS,    // 显示选项      params: { "options": ["...", "..."], "cases": [pc1, pc2], "info": ["...", "..."] },
                // info为可选参数，用于显示选项的详细信息
    GIVE_ITEM,  // 给玩家道具    params: { "item": "POTION", "count": 1 }
    EXIT,       // 退出交互      params: {}
};

struct Cmd
{
    CmdType     type;
    Json::Value params;
};

using CmdList = std::vector<Cmd>;
