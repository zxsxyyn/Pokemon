#pragma once

#include <string>
#include <optional>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_pixels.h>
#include <glm/vec2.hpp>

struct SDL_Renderer;
struct SDL_FRect;

class Sprite;
class Camera;
class ResourceManager;

class Renderer
{
public:
    Renderer(SDL_Renderer *renderer, ResourceManager *resource_manager);
    Renderer(Renderer &&) = delete;

    /*
     *  绘制精灵 不计算是否在屏幕内 由调用者保证
     *  world_position: 精灵中心点在世界坐标系中的位置
     *  scale: 精灵缩放比例
     *  angle: 精灵旋转角度（单位：度）
     */
    void drawSpirit(
        const Sprite    &Sprite,
        const glm::vec2 &world_position,
        const glm::vec2 &scale = { 1.0f, 1.0f },
        double           angle = 0.0);

    /*
     *  绘制精灵 计算是否在屏幕内
     *  world_position: 精灵中心点在世界坐标系中的位置
     *  scale: 精灵缩放比例
     *  angle: 精灵旋转角度（单位：度）
     *  注意：调用此函数会进行坐标转换和视口裁剪，性能较drawSpirit略低，建议只用于动态对象
     *      静态背景等不频繁调用的对象建议使用drawSpirit并自行进行坐标转换和裁剪
     *
     */
    void drawSpiritInView(
        const Sprite    &Sprite,
        const Camera    &camera,
        const glm::vec2 &world_position,
        const glm::vec2 &scale = { 1.0f, 1.0f },
        double           angle = 0.0);

    void drawUISprite(
        const Sprite &Sprite, const glm::vec2 &screen_position, const std::optional<glm::vec2> &size = std::nullopt);

    void drawText(const std::string &_Text, std::string const &_Font, int _FontSize, SDL_Color _Color, glm::vec2 _Pos);

    void          present();
    void          clearScreen();
    void          setDrawColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a = 255);
    SDL_Renderer *getSDLRenderer();

    SDL_Renderer *getSDLRenderer() const { return renderer__; }

private:
    bool      isSpiritInView(const Camera &camera, const SDL_FRect &sprite_rect);
    SDL_FRect getSpiritSourceRect(const Sprite &Sprite);

    SDL_Renderer    *renderer__        = nullptr;
    ResourceManager *m_resourceManager = nullptr;
};