#pragma once

class Renderable
{
public:
    Renderable()          = default;
    virtual ~Renderable() = default;

    virtual void render() = 0;

    // 渲染排序比较函数，默认不排序
    virtual bool operator<(const Renderable &other) const { return false; }  // 默认不排序
};