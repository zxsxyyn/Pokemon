#pragma once

#include <vector>
#include <map>

class Context;
class Renderable;

class RenderManager
{
    struct RenderLayer
    {
        bool                      needsSorting = false;  // 是否需要排序
        std::vector<Renderable *> components;            // 该批次的组件列表
    };

private:
    std::map<int, RenderLayer> m_renderLayers;      // 渲染层级映射，key为层级，value为该层级的组件列表
    int                        m_currentBatch = 0;  // 当前渲染批次

public:
    // 注册组件到指定渲染批次
    void registerComponent(Renderable *_R, int _Batch, bool _NeedsSorting = false);

    // 注销组件
    void unregisterComponent(Renderable *_R, int _Batch);

    // 获取当前的渲染批次
    int getCurrentBatch() const { return m_currentBatch; }

    // 渲染所有组件，按照层级顺序渲染
    void render();
};