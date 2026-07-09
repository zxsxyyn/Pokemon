#include "DialogBox.h"
#include <cstddef>
#include <functional>
#include <vector>
#include "engine/core/Context.h"
#include "engine/core/InputManager.h"
#include "engine/render/RenderManager.h"
#include "engine/render/Renderer.h"
#include "engine/render/Sprite.h"
#include "engine/resource/ResourceManager.h"
#include "engine/core/Config.h"
#include "glm/detail/type_vec.hpp"

/**
 * @note 选项弹窗
 */
class OptionDialog
{
    std::vector<std::string> options__;
    int                      selected__ = 0;
    glm::vec2                size__;
    glm::vec2                position__ = { 0, 0 };
    bool                     active__   = false;
    std::string              fontName__;       // 字体名称
    int                      fontSize__ = 24;  // 字体大小

    std::function<void(int)> onSelectChanged__;

    std::string texture__;
    SDL_FRect   LT__         = { 0.f, 0.f, 28.f, 18.f };
    SDL_FRect   RT__         = { 50.f + 28.f, 0.f, 28.f, 18.f };
    SDL_FRect   LB__         = { 0.f, 50.f + 18.f, 28.f, 18.f };
    SDL_FRect   RB__         = { 50.f + 28.f, 50.f + 18.f, 28.f, 18.f };
    SDL_FRect   Left__       = { 0.f, 18.f, 28.f, 50.f };
    SDL_FRect   Right__      = { 50.f + 28.f, 18.f, 28.f, 50.f };
    SDL_FRect   Top__        = { 28.f, 0.f, 50.f, 18.f };
    SDL_FRect   Bottom__     = { 28.f, 50.f + 18.f, 50.f, 18.f };
    SDL_FRect   Center__     = { 28.f, 18.f, 50.f, 50.f };
    float       lineSpacing  = 9.0f;
    float       marginLeft   = 8.0f;
    float       marginRight  = 8.0f;
    float       marginTop    = 8.0f;
    float       marginBottom = 0.0f;
    float       marginArrow  = 0.0f;

    Sprite arrow__;

    // 计算选项弹窗大小
    glm::vec2 calculateSize() const
    {
        // todo
        glm::vec2 size = { 0, 0 };
        return size;
    }

public:
    OptionDialog(Config const &_Config)
        : fontName__(_Config.fontPath)
        , fontSize__(_Config.fontSize)
        , texture__(_Config.dialogTexture)
    {}
    void
    show(std::vector<std::string> _Options, glm::vec2 const &_P, std::function<void(int)> _OnSelectChanged = nullptr)
    {
        position__        = _P;
        options__         = std::move(_Options);
        onSelectChanged__ = std::move(_OnSelectChanged);
        size__            = calculateSize();
        active__          = true;
    }

    /**
     * @brief 处理输入, 按下W/S选择选项, 按下J确认选择
     * @return 返回选择的选项索引， -1表示正在选择
     */
    int handleInput()
    {
        auto &input = g_ctx->getInput();
        if (input.isActionPressed("J")) return selected__;
        if (input.isActionPressed("W")) {
            selected__--;
            if (selected__ < 0) { selected__ = options__.size() - 1; }
            if (onSelectChanged__) { onSelectChanged__(selected__); }
        }
        else if (input.isActionPressed("S")) {
            selected__++;
            if (selected__ >= options__.size()) { selected__ = 0; }
            if (onSelectChanged__) { onSelectChanged__(selected__); }
        }
        return -1;
    }

    void render()
    {
        // render background
        auto &render = g_ctx->getRenderer();
        render.drawUISprite(Sprite(texture__, LT__), position__);
        render.drawUISprite(Sprite(texture__, RT__), position__ + glm::vec2(size__.x + LT__.w, 0));
        render.drawUISprite(Sprite(texture__, LB__), position__ + glm::vec2(0, size__.y + LT__.h));
        render.drawUISprite(Sprite(texture__, RB__), position__ + glm::vec2(size__.x + LT__.w, size__.y + LT__.h));
        render.drawUISprite(
            Sprite(texture__, Left__),
            position__ + glm::vec2(0, LT__.h),
            glm::vec2(Left__.w, size__.y));
        render.drawUISprite(
            Sprite(texture__, Right__),
            position__ + glm::vec2(size__.x + LT__.w, LT__.h),
            glm::vec2(Right__.w, size__.y));
        render.drawUISprite(Sprite(texture__, Top__), position__ + glm::vec2(LT__.w, 0), glm::vec2(size__.x, Top__.h));
        render.drawUISprite(
            Sprite(texture__, Bottom__),
            position__ + glm::vec2(LT__.w, size__.y + LT__.h),
            glm::vec2(size__.x, Bottom__.h));
        render.drawUISprite(Sprite(texture__, Center__), position__ + glm::vec2(LT__.w, LT__.h), size__);

        // render options
        for (int i = 0; i < options__.size(); i++) {
            render.drawText(
                options__[i],
                fontName__,
                fontSize__,
                { 0, 0, 0, 255 },
                position__ + glm::vec2(LT__.w + marginLeft, LT__.h + marginTop + i * (fontSize__ + lineSpacing)));
        }

        // render arrow
        render.drawUISprite(
            arrow__,
            position__ + glm::vec2(marginArrow, LT__.h + marginTop + selected__ * (fontSize__ + lineSpacing)));
    }

    bool isActive() const { return active__; }
};

DialogBox::DialogBox(Config const &_Config, ResourceManager &_resMgr, RenderManager &_RenderMgr)
{
    fontSize__              = _Config.fontSize;
    charDelay__             = _Config.charDelay;
    fontName__              = _Config.fontPath;
    background__.texture_id = _Config.dialogTexture;

    _resMgr.loadTexture(_Config.dialogTexture);
    // _resMgr.loadTexture(_Config.arrrowTexture);
    _resMgr.loadFont(_Config.fontPath, fontSize__);
    optionDialog__ = std::make_unique<OptionDialog>(_Config);

    _RenderMgr.registerComponent(this, 100);  // 对话框渲染层级为100，确保在最上层
}

void DialogBox::showMain(std::vector<std::string> _Lines)
{
    __reset();
    active__ = true;
    lines__  = std::move(_Lines);
}

void DialogBox::showOptions(
    std::vector<std::string> _Options, OnOptionSelected _OnSelected, OnSelecteChanged _OnSelectChanged)
{
    if (!active__ || !pageComplete__ || optionDialog__) return;  // 对话框必须已经激活

    onOptionSelected__ = _OnSelected;
    optionDialog__->show(std::move(_Options), { 0., 0. }, _OnSelectChanged);
}

void DialogBox::handleInput()
{
    if (!active__) return;

    // 如果选项弹窗存在，则处理选项弹窗的输入
    if (optionDialog__->isActive()) {
        auto option = optionDialog__->handleInput();
        if (option != -1) {
            onOptionSelected__(option);
            optionDialog__.reset();
        }
    }

    // 处理对话输入
    auto &input = g_ctx->getInput();
    if (input.isActionPressed("J") || input.isActionPressed("K")) {
        if (lineComplete__) {
            currentLine__++;
            lineComplete__ = false;
            charIndex__    = 0;
            if (currentLine__ >= lines__.size()) { pageComplete__ = true; }
        }
        else {
            lineComplete__ = true;
            charIndex__    = lines__[currentLine__].size();
        }
    }
}

void DialogBox::update(float _Dt)
{
    if (!active__) return;
    if (pageComplete__) {
        active__ = false;
        if (onComplete__) onComplete__();
        return;
    }

    timer__ += _Dt;
    if (!lineComplete__) {
        charIndex__ = std::min(static_cast<size_t>(timer__ / charDelay__), lines__[currentLine__].size());
        if (charIndex__ >= lines__[currentLine__].size()) { lineComplete__ = true; }
    }
    else {
        timer__ = 0.f;  // reset timer
    }
}

void DialogBox::render()
{
    if (!active__ || pageComplete__) return;

    auto  str      = lines__[currentLine__].substr(0, charIndex__);
    auto &renderer = g_ctx->getRenderer();
    renderer.drawUISprite(background__, boxPosition__);

    renderer.drawText(str, fontName__, fontSize__, { 0, 0, 0, 255 }, line1Position__);
}

void DialogBox::__reset()
{
    currentLine__  = 0;
    charIndex__    = 0;
    timer__        = 0.f;
    lineComplete__ = false;
    pageComplete__ = false;
}