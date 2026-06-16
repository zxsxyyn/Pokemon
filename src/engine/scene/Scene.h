#pragma once

#include <vector>
#include <memory>
#include <string>

class GameObject;
class Context;

class Scene
{
protected:
    std::string                              name_;
    std::vector<std::unique_ptr<GameObject>> objects_;
    bool                                     enableInput_ = true;

public:
    Scene(std::string const &name);
    virtual ~Scene();

    // 添加游戏对象到场景中
    void addGameObject(std::unique_ptr<GameObject> _Obj);

    // 移除游戏对象
    void removeGameObject(GameObject *_Obj);

    // 延迟移除游戏对象（标记为需要移除，在下一次更新时实际移除）
    void safeRemoveGameObject(GameObject *_Obj);

    // 获取场景中的所有游戏对象
    const std::vector<std::unique_ptr<GameObject>> &getGameObjects() const;

    // 取走场景中的游戏对象
    std::unique_ptr<GameObject> takeGameObject(std::string const &_Name);

    // 查找特定名称的游戏对象
    GameObject *findGameObjectByName(const std::string &_Name) const;

    // 设置是否启用输入处理
    void setEnableInput(bool _Enable) { enableInput_ = _Enable; }

    bool isEnableInput() const { return enableInput_; }

    virtual void update(float _Dt);
    virtual void handleInput();
    virtual void cleanup();

    virtual std::string desc() const;  // 返回场景的描述信息
};