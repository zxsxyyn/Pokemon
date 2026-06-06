#pragma once

#include <vector>
#include <map>

class Context;
class Component;

class RenderManager
{
private:
    std::map<int, std::vector<Component *>> m_renderLayers;      // 渲染层级映射，key为层级，value为该层级的组件列表
    int                                     m_currentBatch = 0;  // 当前渲染批次

public:
    // 注册组件到指定渲染批次
    void registerComponent(Component *component, int batch);

    // 注销组件
    void unregisterComponent(Component *component, int batch);

    // 获取当前的渲染批次
    int getCurrentBatch() const { return m_currentBatch; }

    // 渲染所有组件，按照层级顺序渲染
    void render();
};