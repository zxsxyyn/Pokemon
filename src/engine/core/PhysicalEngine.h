#pragma once

#include <vector>

class PhysicalComponent;
class TransformComponent;
class TileMapComponent;
class GameObject;

class PhysicalEngine
{
    std::vector<PhysicalComponent *>       physicalComponents__;
    TileMapComponent                      *tileMapComponent__;
    std::vector<std::vector<GameObject *>> tileMapObjects__;  // 每个瓦片上的物体列表,如果超过两个，则说明有物体重叠

public:
    PhysicalEngine() = default;

    void registerComponent(PhysicalComponent *_Component);
    void registerTileMap(TileMapComponent *_TileMapComponent);
    void unregisterComponent(PhysicalComponent *_Component);

    std::vector<GameObject *> getCollidingObjects(PhysicalComponent *_Component);

    void update(float _Dt);

private:
    void __checkCollisionWithTileMap(float _Dt, PhysicalComponent *_Component);
    void __checkCollisionWithComponents();

    void __attachToTile(TransformComponent *_Component);
    void __calcObjectsPostion();
};