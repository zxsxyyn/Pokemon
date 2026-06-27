#pragma once

#include "Component.h"

class TriggerComponent : public Component
{
    bool        isTriggered__   = false;
    GameObject *triggerObject__ = nullptr;

public:
    bool isTriggered() const { return isTriggered__; }

    /**
     * @brief 获取触发对象
     * @return 触发对象
     */
    GameObject *getTriggerObject() const { return triggerObject__; }

    /**
     * @brief 设置触发状态
     * @param _Value 是否触发
     * @param _Obj 触发对象(可选)
     */
    void setTriggered(bool _Value, GameObject *_Obj = nullptr)
    {
        isTriggered__   = _Value;
        triggerObject__ = _Obj;
    }
    void update(float) override {}
};