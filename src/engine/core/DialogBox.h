#pragma once
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include "engine/render/Sprite.h"
#include "engine/render/Renderable.h"

class ResourceManager;
class RenderManager;
class Config;
class OptionDialog;

/**
 * @brief 对话框类
 * @note input: 要显示的对话行
 * @note 1. 打字机效果
 *       2. 翻页提示箭头
 *       3. 按A键完整显示当前行/翻页
 */
class DialogBox : public Renderable
{
public:
    using OnOptionSelected = std::function<void(int _Index)>;  // 选项选择回调
    using OnSelecteChanged = OnOptionSelected;                 // 选项改变回调
    using OnComplete       = std::function<void()>;            // 对话框显示完回调

    DialogBox(Config const &_Config, ResourceManager &_ResMgr, RenderManager &_RenderMgr);

    void showMain(std::vector<std::string> _Lines);  // 显示对话框
    void showOptions(
        std::vector<std::string> _Options,
        OnOptionSelected         _OnSelected,
        OnSelecteChanged         _OnChange = nullptr);  // 显示选项

    void hide() { active__ = false; }           // 隐藏对话框
    bool isActive() const { return active__; }  // 是否显示

    void handleInput();      // A键：打字中→补全，打完→翻页
    void update(float _Dt);  // 打字机计时
    void render() override;  // 绘制背景框 + 文字 + 箭头

    // 所有行翻完，可以关闭了
    bool isPageComplete() const { return pageComplete__; }

    // 显示完回调
    void setOnComplete(OnComplete _Func) { onComplete__ = _Func; }

private:
    std::vector<std::string> lines__;  // 待显示的对话行

    int   currentLine__  = 0;      // 当前显示的行
    int   charIndex__    = 0;      // 当前打字位置
    float timer__        = 0.f;    // 打字计时器
    float charDelay__    = 150.f;  // 每字间隔(毫秒)
    bool  active__       = false;  // 是否显示
    bool  lineComplete__ = false;  // 当前行打完字了?
    bool  pageComplete__ = false;  // 用户翻完所有行了?
    bool  instantMode__  = false;  // 是否跳过打字机效果

    SDL_FRect   boxRect__;        // 文字框区域
    Sprite      arrowIcon__;      // 翻页提示箭头
    Sprite      background__;     // 背景框
    std::string fontName__;       // 字体名称
    int         fontSize__ = 24;  // 字体大小

    OnComplete                    onComplete__;
    OnOptionSelected              onOptionSelected__;
    std::unique_ptr<OptionDialog> optionDialog__;

    inline static const glm::vec2 boxPosition__   = { 0.f, 236.f };
    inline static const glm::vec2 line1Position__ = { 12.f, 246.f };
    inline static const glm::vec2 line2Position__ = { 12.f, 256.f };

    void __reset();  // 重置对话框状态
};