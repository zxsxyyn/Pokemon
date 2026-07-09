#pragma once

class Renderer;
class RenderManager;
class ResourceManager;
class Camera;
class InputManager;
class PhysicalEngine;
class SceneManager;
class TileOccupancyGrid;
class DialogBox;
class InteractionEngine;

class Context
{
public:
    Context(
        Renderer          *renderer,
        RenderManager     *render_manager,
        ResourceManager   *resource_manager,
        InputManager      *_Input,
        Camera            *camera,
        SceneManager      *_sceneManager,
        TileOccupancyGrid *tile_occupancy_grid,
        DialogBox         *dialog_box,
        InteractionEngine *interaction_engine)
        : renderer__(renderer)
        , renderManager__(render_manager)
        , resourceManager__(resource_manager)
        , inputManger__(_Input)
        , camera__(camera)
        , sceneManager__(_sceneManager)
        , tileOccupancyGrid__(tile_occupancy_grid)
        , dialogBox__(dialog_box)
        , interactionEngine__(interaction_engine)
    {}

    RenderManager     &getRenderManager() const { return *renderManager__; }
    ResourceManager   &getResourceManager() const { return *resourceManager__; }
    Camera            &getCamera() const { return *camera__; }
    Renderer          &getRenderer() const { return *renderer__; }
    InputManager      &getInput() const { return *inputManger__; }
    SceneManager      &getSceneManager() const { return *sceneManager__; }
    TileOccupancyGrid &getTileOccupancyGrid() const { return *tileOccupancyGrid__; }
    DialogBox         &getDialogBox() const { return *dialogBox__; }
    InteractionEngine &getInteractionEngine() const { return *interactionEngine__; }

private:
    Renderer          *renderer__;
    RenderManager     *renderManager__;
    ResourceManager   *resourceManager__;
    InputManager      *inputManger__;
    Camera            *camera__;
    SceneManager      *sceneManager__;
    TileOccupancyGrid *tileOccupancyGrid__;
    DialogBox         *dialogBox__;
    InteractionEngine *interactionEngine__;
};

extern Context *g_ctx;  // 全局上下文指针，供组件访问全局资源和服务