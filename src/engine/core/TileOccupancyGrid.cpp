#include "TileOccupancyGrid.h"
#include "engine/component/TransformComponent.h"
#include "engine/object/GameObject.h"

TileOccupancyGrid::TileOccupancyGrid(int _W, int _H)
    : w__(_W)
    , h__(_H)
{
    grid__.resize(_W * _H);
}

void TileOccupancyGrid::reset(int _W, int _H)
{
    w__ = _W;
    h__ = _H;
    for (auto &t : grid__) { t.reset(); }
    grid__.resize(_W * _H);
}

void TileOccupancyGrid::registerObject(GameObject *_Obj)
{
    auto t = at(getTilePos(_Obj));
    if (t && t->object == nullptr) {  // 如果该位置没有物体，则注册
        t->object = _Obj;
        if (t->object->hasTag(Tag::TRIGGER)) { t->isTrigger = true; }
    }
}

void TileOccupancyGrid::removeObject(GameObject *_Obj)
{
    auto t = at(getTilePos(_Obj));
    if (t) { t->object = nullptr; }
}

void TileOccupancyGrid::reserveTile(GameObject *_Obj, glm::vec2 const &_Pos)
{
    auto t = at(_Pos);
    if (t) { t->isReserved = true; }
}

void TileOccupancyGrid::commitMove(GameObject *_Obj, glm::vec2 const &_Old, glm::vec2 const &_New)
{
    auto t = at(_Old);
    if (t) { t->object = nullptr; }
    t = at(_New);
    if (t) {
        t->object     = _Obj;
        t->isReserved = false;
    }
}

const TileCell *TileOccupancyGrid::at(glm::vec2 const &_Pos) const { return at(pixelToTile(_Pos)); }

const TileCell *TileOccupancyGrid::at(glm::ivec2 const &_Pos) const
{
    if (_Pos.x < 0 || _Pos.y < 0 || _Pos.x >= w__ || _Pos.y >= h__) return nullptr;
    return &grid__[_Pos.y * w__ + _Pos.x];
}

TileCell *TileOccupancyGrid::at(glm::vec2 const &_Pos) { return at(pixelToTile(_Pos)); }

TileCell *TileOccupancyGrid::at(glm::ivec2 const &_Pos)
{
    if (_Pos.x < 0 || _Pos.y < 0 || _Pos.x >= w__ || _Pos.y >= h__) return nullptr;
    return &grid__[_Pos.y * w__ + _Pos.x];
}

void TileOccupancyGrid::setSolid(glm::ivec2 const &_Pos, bool _Solid)
{
    auto t = at(_Pos);
    if (t) { t->isSolid = _Solid; }
}

bool TileOccupancyGrid::isSolid(glm::vec2 const &_Pos) const
{
    auto t = at(_Pos);
    return t ? t->isSolid : true;  // 超出边界默认为Solid
}

bool TileOccupancyGrid::isReserved(glm::vec2 const &_Pos) const
{
    auto t = at(_Pos);
    return t ? t->isReserved : false;
}

bool TileOccupancyGrid::isTrigger(glm::vec2 const &_Pos) const
{
    auto t = at(_Pos);
    return t ? t->isTrigger : false;
}

bool TileOccupancyGrid::isOccupied(glm::vec2 const &_Pos) const
{
    auto t = at(_Pos);
    return t ? t->object != nullptr || t->isReserved || t->isSolid : true;
}

glm::ivec2 TileOccupancyGrid::getTilePos(GameObject *_Obj) const
{
    auto transform = _Obj->getComponent<TransformComponent>();
    if (!transform) return glm::ivec2(-1, -1);
    auto pos = transform->position();
    return glm::ivec2(pos.x / TILE_SIZE, pos.y / TILE_SIZE);
}