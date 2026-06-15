/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** test
*/

#include "rlcpp/Window.hpp"

#include <ranges>
#include <iterator>

#include "raylib.h"
#include "internal/RaylibMappingUtil.hpp"
#include "internal/ShaderImpl.hpp"

namespace rlcpp {

    bool Window::initialized = false;

    Window::Window(const Vec2I size, const std::string &name)
    {
        if (initialized) {
            throw WindowRLCPPException("Window is already initialized");
        }
        initialized = true;
        InitWindow(size.x, size.y, name.c_str());
    }

    Window::~Window()
    {
        CloseWindow();
        initialized = false;
    }

    [[nodiscard]]
    bool Window::shouldClose() const
    {
        return WindowShouldClose();
    }

    [[nodiscard]]
    bool Window::isFocused() const
    {
        return IsWindowFocused();
    }

    [[nodiscard]]
    bool Window::isFullscreen() const
    {
        return IsWindowFullscreen();
    }

    [[nodiscard]]
    bool Window::isHidden() const
    {
        return IsWindowHidden();
    }

    [[nodiscard]]
    bool Window::isMaximized() const
    {
        return IsWindowMaximized();
    }

    [[nodiscard]]
    bool Window::isMinimized() const
    {
        return IsWindowMinimized();
    }

    [[nodiscard]]
    bool Window::isReady() const
    {
        return IsWindowReady();
    }

    [[nodiscard]]
    bool Window::isResized() const
    {
        return IsWindowResized();
    }

    [[nodiscard]]
    Vec2I Window::getScreenSize() const
    {
        return {
            .x = GetScreenWidth(),
            .y = GetScreenHeight()
        };
    }

    [[nodiscard]]
    Vec2I Window::getRenderSize() const
    {
        return {
            .x = GetRenderWidth(),
            .y = GetRenderHeight()
        };
    }

    void Window::setEventWaitingState(bool enabled)
    {
        if (enabled) {
            EnableEventWaiting();
        } else {
            DisableEventWaiting();
        }
    }

    void Window::setFullscreen(const bool on)
    {
        if (isFullscreen() != on) {
            ToggleFullscreen();
        }
    }

    void Window::toggleBorderless()
    {
        ToggleBorderlessWindowed();
    }

    void Window::maximize()
    {
        MaximizeWindow();
    }

    void Window::minimize()
    {
        MinimizeWindow();
    }

    void Window::restore()
    {
        RestoreWindow();
    }

    void Window::setTitle(const std::string &newTitle)
    {
        SetWindowTitle(newTitle.c_str());
    }

    void Window::setPosition(Vec2I newPos)
    {
        SetWindowPosition(newPos.x, newPos.y);
    }

    void Window::setMaxSize(Vec2I maxSize)
    {
        SetWindowMaxSize(maxSize.x, maxSize.y);
    }

    void Window::setMinSize(Vec2I minSize)
    {
        SetWindowMinSize(minSize.x, minSize.y);
    }

    void Window::setOpacity(float opacity)
    {
        SetWindowOpacity(opacity);
    }

    void Window::setSize(Vec2I size)
    {
        SetWindowSize(size.x, size.y);
    }

    void Window::makeFocused()
    {
        SetWindowFocused();
    }


    Vec2F Window::getPosition() const
    {
        Vector2 pos = GetWindowPosition();
        return Vec2F {
            .x = pos.x,
            .y = pos.y
        };
    }

    Vec2F Window::getScaleDPI() const
    {
        Vector2 scale = GetWindowScaleDPI();
        return Vec2F {
            .x = scale.x,
            .y = scale.y
        };
    }

    void Window::setCursorVisibility(bool visible)
    {
        if (visible) {
            ShowCursor();
        } else {
            HideCursor();
        }
    }

    bool Window::getCursorVisibility() const
    {
        return !IsCursorHidden();
    }

    void Window::enableCursor()
    {
        EnableCursor();
    }

    void Window::disableCursor()
    {
        DisableCursor();
    }

    bool Window::isCursorOnScreen()
    {
        return IsCursorOnScreen();
    }

    void Window::beginDrawing()
    {
        BeginDrawing();
    }

    void Window::beginMode2D(const Camera2D &camera)
    {
        BeginMode2D(RaylibMappingUtil::mapToRaylib(camera));
    }

    void Window::beginMode3D(const Camera3D &camera)
    {
        BeginMode3D(RaylibMappingUtil::mapToRaylib(camera));
    }

    void Window::clearBackground(Color color)
    {
        ClearBackground(RaylibMappingUtil::mapToRaylib(color));
    }

    void Window::endDrawing()
    {
        EndDrawing();
    }

    void Window::endMode2D()
    {
        EndMode2D();
    }

    void Window::endMode3D()
    {
        EndMode3D();
    }

    int Window::getFPS() const
    {
        return GetFPS();
    }

    double Window::getTime() const
    {
        return GetTime();
    }

    float Window::getFrameTime() const
    {
        return GetFrameTime();
    }

    void Window::setTargetFPS(int fps)
    {
        SetTargetFPS(fps);
    }

    void Window::beginShaderMode(const Shader &shader)
    {
        BeginShaderMode(shader.getImpl().shader);
    }

    void Window::endShaderMode()
    {
        EndShaderMode();
    }

    char Window::getPressedChar()
    {
        return GetCharPressed();
    }

    bool Window::isKeyDown(Key key) const
    {
        return IsKeyDown(RaylibMappingUtil::mapToRaylib(key));
    }

    bool Window::isKeyPressed(Key key) const
    {
        return IsKeyPressed(RaylibMappingUtil::mapToRaylib(key));
    }

    bool Window::isKeyPressedRepeat(Key key) const
    {
        return IsKeyPressedRepeat(RaylibMappingUtil::mapToRaylib(key));
    }

    bool Window::isKeyReleased(Key key) const
    {
        return IsKeyReleased(RaylibMappingUtil::mapToRaylib(key));
    }

    bool Window::isKeyUp(Key key) const
    {
        return IsKeyUp(RaylibMappingUtil::mapToRaylib(key));
    }

    void Window::setExitKey(Key key)
    {
        SetExitKey(RaylibMappingUtil::mapToRaylib(key));
    }

    Key Window::getPressedKey()
    {
        return RaylibMappingUtil::mapFromRaylib(static_cast<KeyboardKey>(GetKeyPressed()));
    }

    Vec2F Window::getMouseDelta()
    {
        return RaylibMappingUtil::mapFromRaylib(GetMouseDelta());
    }

    int Window::getMouseY()
    {
        return GetMouseY();
    }

    int Window::getMouseX()
    {
        return GetMouseX();
    }

    Vec2F Window::getMousePosition()
    {
        return RaylibMappingUtil::mapFromRaylib(GetMousePosition());
    }

    float Window::getMouseWheelMove()
    {
        return GetMouseWheelMove();
    }

    Vec2F Window::getMouseWheelMoveV()
    {
        return RaylibMappingUtil::mapFromRaylib(GetMouseWheelMoveV());
    }

    bool Window::isMouseButtonDown(MouseButton button)
    {
        return IsMouseButtonDown(RaylibMappingUtil::mapToRaylib(button));
    }

    bool Window::isMouseButtonPressed(MouseButton button)
    {
        return IsMouseButtonPressed(RaylibMappingUtil::mapToRaylib(button));
    }

    bool Window::isMouseButtonReleased(MouseButton button)
    {
        return IsMouseButtonReleased(RaylibMappingUtil::mapToRaylib(button));
    }

    bool Window::isMouseButtonUp(MouseButton button)
    {
        return IsMouseButtonUp(RaylibMappingUtil::mapToRaylib(button));
    }

    void Window::setMouseOffset(const Vec2I &offset)
    {
        SetMouseOffset(offset.x, offset.y);
    }

    void Window::setMouseCursor(MouseCursor cursor)
    {
        SetMouseCursor(RaylibMappingUtil::mapToRaylib(cursor));
    }

    void Window::setMousePosition(const Vec2I &pos)
    {
        SetMousePosition(pos.x, pos.y);
    }

    void Window::setMouseScale(const Vec2F &scale)
    {
        SetMouseScale(scale.x, scale.y);
    }

    void Window::drawPixel(const Pixel &pixel)
    {
        DrawPixel(
            pixel.getPosition().x,
            pixel.getPosition().y,
            RaylibMappingUtil::mapToRaylib(pixel.getColor())
        );
    }

    void Window::drawLine(const Line &line)
    {
        DrawLineEx(
            RaylibMappingUtil::mapToRaylib(line.getP1()),
            RaylibMappingUtil::mapToRaylib(line.getP2()),
            line.getThickness(),
            RaylibMappingUtil::mapToRaylib(line.getColor())
        );
    }

    void Window::drawLineStrip(const LineStrip &lineStrip)
    {
        DrawLineStrip(
            (lineStrip.getPoints()
                | std::ranges::views::transform( [] (auto x) { return RaylibMappingUtil::mapToRaylib(x);})
                | std::ranges::to<std::vector>()).data(),
            static_cast<int>(lineStrip.getPoints().size()),
            RaylibMappingUtil::mapToRaylib(lineStrip.getColor())
        );
    }

    void Window::endTextureMode()
    {
        //TODO
    }

    void Window::beginTextureMode(const RenderTexture2D &texture)
    {
        //TODO
    }

}
