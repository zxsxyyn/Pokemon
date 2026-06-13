#pragma once

#include <vector>

class PhysicalComponent;
class TransformComponent;
class TileMapComponent;

class PhysicalEngine
{
    std::vector<PhysicalComponent *> physicalComponents__;
    TileMapComponent                *tileMapComponent__;

public:
    PhysicalEngine() = default;

    void registerComponent(PhysicalComponent *_Component);
    void registerTileMap(TileMapComponent *_TileMapComponent) { tileMapComponent__ = _TileMapComponent; }
    void unregisterComponent(PhysicalComponent *_Component);

    void update(float _Dt);

private:
    void checkCollisionWithTileMap(float _Dt, PhysicalComponent *_Component);
    void checkCollisionWithComponents(PhysicalComponent *_Component);

    void attachToTile(TransformComponent *_Component);
};