#pragma once

#include <vector>
#include <glm/vec2.hpp>
#include "engine/object/GameObject.h"
#include "glm/detail/type_vec.hpp"

const float TILE_SIZE = 32.f;  // 瓦片大小,单位为像素

struct TileCell
{
    GameObject *object     = nullptr;  // 当前瓦片上的游戏对象,如果为空则表示没有对象
    bool        isSolid    = false;    // 瓦片是否为可碰撞的
    bool        isReserved = false;    // 当前是否有对象正在走向该瓦片
    bool        isTrigger  = false;    // 当前瓦片是否为触发器

    void reset()
    {
        object     = nullptr;
        isSolid    = false;
        isReserved = false;
        isTrigger  = false;
    }
};

class TileOccupancyGrid
{
    std::vector<std::vector<TileCell>> grid__;    // 瓦片网格
    int                                w__, h__;  // 瓦片网格的宽度和高度,单位为瓦片

public:
    /**
     * @brief 构造函数
     * @param _W 瓦片网格的宽度,单位为瓦片
     * @param _H 瓦片网格的高度,单位为瓦片
     */
    TileOccupancyGrid(int _W, int _H);

    /**
     * @brief 重置瓦片网格的大小,并清空所有瓦片的信息
     * @param _W 瓦片网格的宽度,单位为瓦片
     * @param _H 瓦片网格的高度,单位为瓦片
     */
    void reset(int _W, int _H);

    /**
     * @brief 注册一个对象在瓦片网格中的位置,自动获取对象的位置,仅在场景加载时调用
     * @param _Obj 需要注册的对象
     */
    void registerObject(GameObject *_Obj);

    /**
     * @brief 预留一个瓦片,表示有对象正在走向该瓦片,防止其他对象同时进入，此时该对象会占据2个瓦片
     * @param _Obj 需要预留的对象
     * @param _Pos 需要预留的瓦片位置,单位为瓦片
     */
    void reserveTile(GameObject *_Obj, glm::ivec2 const &_Pos);

    /**
     * @brief 提交一个对象的移动,表示对象已经成功移动到新的瓦片上,并释放之前的瓦片
     * @param _Obj 需要提交的对象
     * @param _Old 旧的位置,单位为瓦片
     * @param _New 新的位置,单位为瓦片
     */
    void commitMove(GameObject *_Obj, glm::ivec2 const &_Old, glm::ivec2 const &_New);

    /**
     * @brief 获取指定瓦片的信息
     * @param _Pos 瓦片位置,单位为瓦片
     * @return TileCell 瓦片的信息
     */
    const TileCell &at(glm::ivec2 const &_Pos) const;

    /**
     * @brief 判断指定瓦片是否为可碰撞的
     * @param _Pos 瓦片位置,单位为瓦片
     */
    bool isSolid(glm::ivec2 const &_Pos) const;

    /**
     * @brief 判断指定瓦片是否被预留
     * @param _Pos 瓦片位置,单位为瓦片
     */
    bool isReserved(glm::ivec2 const &_Pos) const;

    /**
     * @brief 判断指定瓦片是否为触发器
     * @param _Pos 瓦片位置,单位为瓦片
     */
    bool isTrigger(glm::ivec2 const &_Pos) const;

    /**
     * @brief 判断指定瓦片是否被占用(object!=nullptr || isReserved || isSolid)
     * @param _Pos 瓦片位置,单位为瓦片
     */
    bool isOccupied(glm::ivec2 const &_Pos) const;

    static glm::ivec2 pixelToTile(glm::ivec2 const &_Pixel)
    {
        return glm::ivec2(_Pixel.x / TILE_SIZE, _Pixel.y / TILE_SIZE);
    }

private:
    glm::ivec2 getTilePos(GameObject *_Obj) const;  // 获取对象在瓦片网格中的位置
};