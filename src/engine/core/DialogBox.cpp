#include "DialogBox.h"
#include <cstddef>
#include "engine/core/Context.h"
#include "engine/core/InputManager.h"
#include "engine/render/RenderManager.h"
#include "engine/render/Renderer.h"
#include "engine/resource/ResourceManager.h"
#include "engine/core/Config.h"

DialogBox::DialogBox(Config const &_Config, ResourceManager &_resMgr, RenderManager &_RenderMgr)
{
    _resMgr.loadTexture(_Config.dialogTexture);
    _resMgr.loadFont(_Config.fontPath, fontSize__);

    fontName__              = _Config.fontPath;
    background__.texture_id = _Config.dialogTexture;

    _RenderMgr.registerComponent(this, 100);  // 对话框渲染层级为100，确保在最上层
}

void DialogBox::show(std::vector<std::string> _Lines)
{
    if (active__) return;

    __reset();
    active__ = true;
    lines__  = std::move(_Lines);
}

void DialogBox::handleInput()
{
    if (!active__) return;
    if (pageComplete__) {
        hide();
        return;
    }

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
    if (!active__ || pageComplete__) return;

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