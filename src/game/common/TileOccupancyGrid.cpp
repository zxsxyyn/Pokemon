#include "TileOccupancyGrid.h"
#include "engine/component/TransformComponent.h"
#include "engine/object/GameObject.h"

TileOccupancyGrid::TileOccupancyGrid(int _W, int _H)
    : w__(_W)
    , h__(_H)
{
    grid__.resize(_W);
    for (auto &row : grid__) { row.resize(_H); }
}

void TileOccupancyGrid::reset(int _W, int _H)
{
    w__ = _W;
    h__ = _H;
    for (auto &row : grid__) {
        for (auto &tile : row) { tile.reset(); }
    }
    grid__.resize(_W);
    for (auto &row : grid__) { row.resize(_H); }
}

void TileOccupancyGrid::registerObject(GameObject *_Obj)
{
    auto pos = getTilePos(_Obj);
    if (pos.x < 0 || pos.y < 0 || pos.x >= w__ || pos.y >= h__) return;
    grid__[pos.x][pos.y].object = _Obj;
}

void TileOccupancyGrid::reserveTile(GameObject *_Obj, glm::ivec2 const &_Pos)
{
    if (_Pos.x < 0 || _Pos.y < 0 || _Pos.x >= w__ || _Pos.y >= h__) return;
    grid__[_Pos.x][_Pos.y].isReserved = true;
}

void TileOccupancyGrid::commitMove(GameObject *_Obj, glm::ivec2 const &_Old, glm::ivec2 const &_New)
{
    if (_Old.x < 0 || _Old.y < 0 || _Old.x >= w__ || _Old.y >= h__) return;
    grid__[_Old.x][_Old.y].object = nullptr;
    if (_New.x < 0 || _New.y < 0 || _New.x >= w__ || _New.y >= h__) return;
    grid__[_New.x][_New.y].object = _Obj;
}

const TileCell &TileOccupancyGrid::at(glm::ivec2 const &_Pos) const { return grid__[_Pos.x][_Pos.y]; }

bool TileOccupancyGrid::isSolid(glm::ivec2 const &_Pos) const
{
    if (_Pos.x < 0 || _Pos.y < 0 || _Pos.x >= w__ || _Pos.y >= h__) return true;
    return grid__[_Pos.x][_Pos.y].isSolid;
}

bool TileOccupancyGrid::isReserved(glm::ivec2 const &_Pos) const
{
    if (_Pos.x < 0 || _Pos.y < 0 || _Pos.x >= w__ || _Pos.y >= h__) return true;
    return grid__[_Pos.x][_Pos.y].isReserved;
}

bool TileOccupancyGrid::isTrigger(glm::ivec2 const &_Pos) const
{
    if (_Pos.x < 0 || _Pos.y < 0 || _Pos.x >= w__ || _Pos.y >= h__) return false;
    return grid__[_Pos.x][_Pos.y].isTrigger;
}

bool TileOccupancyGrid::isOccupied(glm::ivec2 const &_Pos) const
{
    if (_Pos.x < 0 || _Pos.y < 0 || _Pos.x >= w__ || _Pos.y >= h__) return true;
    return grid__[_Pos.x][_Pos.y].object != nullptr || grid__[_Pos.x][_Pos.y].isReserved
           || grid__[_Pos.x][_Pos.y].isSolid;
}

glm::ivec2 TileOccupancyGrid::getTilePos(GameObject *_Obj) const
{
    auto transform = _Obj->getComponent<TransformComponent>();
    if (!transform) return glm::ivec2(-1, -1);
    auto pos = transform->position();
    return glm::ivec2(pos.x / TILE_SIZE, pos.y / TILE_SIZE);
}