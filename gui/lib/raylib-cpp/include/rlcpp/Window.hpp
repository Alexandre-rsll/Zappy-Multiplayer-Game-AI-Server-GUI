/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Window
*/

#ifndef RAYLIB_CPP_WINDOW_HPP
#define RAYLIB_CPP_WINDOW_HPP

#include "rlcpp/Shader.hpp"
#include "rlcpp/Camera2D.hpp"
#include "rlcpp/Camera3D.hpp"
#include "rlcpp/RenderTexture2D.hpp"
#include "rlcpp/Color.hpp"
#include "rlcpp/Context.hpp"
#include "rlcpp/Renderer.hpp"
#include "rlcpp/Key.hpp"
#include "rlcpp/RLCPPException.hpp"
#include "rlcpp/MouseButton.hpp"
#include "rlcpp/MouseCursor.hpp"
#include "rlcpp/Vec2X.hpp"

namespace rlcpp {
    class IShape;

    class WindowRLCPPException : public RLCPPException {
    public:
        explicit WindowRLCPPException(const std::string &msg)
            : RLCPPException(msg)
        {}
        explicit WindowRLCPPException(const std::string &msg,
                                      const std::exception &reason)
            : RLCPPException(msg, reason)
        {}
    };

    class Window {
    public:
        explicit Window(Vec2I size, const std::string &name);
        ~Window();

        [[nodiscard]]
        bool shouldClose() const;
        [[nodiscard]]
        bool isReady() const;
        [[nodiscard]]
        bool isFullscreen() const;
        [[nodiscard]]
        bool isHidden() const;
        [[nodiscard]]
        bool isMinimized() const;
        [[nodiscard]]
        bool isMaximized() const;
        [[nodiscard]]
        bool isFocused() const;
        [[nodiscard]]
        bool isResized() const;

        // bool isWindowState(int flags);
        // void setWindowState(int flags);
        // void clearWindowState();

        [[nodiscard]]
        Vec2I getScreenSize() const;
        [[nodiscard]]
        Vec2I getRenderSize() const;

        void setEventWaitingState(bool enabled);
        void setFullscreen(bool on);
        void toggleBorderless();
        void maximize();
        void minimize();
        void restore();

        // void SetWindowIcon(Image image);
        // void SetWindowIcons(Image *images, int count);

        void setTitle(const std::string &newTitle);

        [[nodiscard]]
        Vec2F getPosition() const;
        void setPosition(Vec2I newPos);
        [[nodiscard]]
        Vec2F getScaleDPI() const;

        // void SetWindowMonitor(int monitor);
        // int GetMonitorCount(void);
        // int GetCurrentMonitor(void);
        // Vector2 GetMonitorPosition(int monitor);
        // int GetMonitorWidth(int monitor);
        // int GetMonitorHeight(int monitor);
        // int GetMonitorPhysicalWidth(int monitor);
        // int GetMonitorPhysicalHeight(int monitor);
        // int GetMonitorRefreshRate(int monitor);
        // const char *GetMonitorName(int monitor);

        void setMinSize(Vec2I minSize);
        void setMaxSize(Vec2I maxSize);
        void setSize(Vec2I size);

        void setOpacity(float opacity);

        void makeFocused();

        // void *GetWindowHandle(void);
        // void SetClipboardText(const char *text);
        //  const char *GetClipboardText(void);
        // Image GetClipboardImage(void);

        void setCursorVisibility(bool visible);
        [[nodiscard]]
        bool getCursorVisibility() const;
        void enableCursor();
        void disableCursor();
        bool isCursorOnScreen();

        void clearBackground(Color color);
        void beginDrawing();
        void endDrawing();

        void beginMode2D(const Camera2D &camera);
        void endMode2D();
        void beginMode3D(const Camera3D &camera);
        void endMode3D();
        // void beginTextureMode(const RenderTexture2D &texture); //TODO Move in
        // texture void endTextureMode(); // TODO Move in texture
        void beginShaderMode(const Shader &shader);
        void endShaderMode();

        // void BeginBlendMode(int mode);
        // void EndBlendMode();
        // void BeginScissorMode(int x, int y, int width, int height);
        // void EndScissorMode(void);
        // void BeginVrStereoMode(VrStereoConfig config);
        // void EndVrStereoMode(void);
        // VrStereoConfig LoadVrStereoConfig(VrDeviceInfo device);
        // void UnloadVrStereoConfig(VrStereoConfig config);

        void setTargetFPS(int fps);
        [[nodiscard]]
        float getFrameTime() const;
        [[nodiscard]]
        double getTime() const;
        [[nodiscard]]
        int getFPS() const;

        [[nodiscard]]
        bool isKeyPressed(Key key) const;
        [[nodiscard]]
        bool isKeyPressedRepeat(Key key) const;
        [[nodiscard]]
        bool isKeyDown(Key key) const;
        [[nodiscard]]
        bool isKeyReleased(Key key) const;
        [[nodiscard]]
        bool isKeyUp(Key key) const;
        [[nodiscard]]
        Key getPressedKey();
        [[nodiscard]]
        char getPressedChar();
        void setExitKey(Key key);

        // bool IsGamepadAvailable(int gamepad);
        // const char *GetGamepadName(int gamepad);
        // bool IsGamepadButtonPressed(int gamepad, int button);
        // bool IsGamepadButtonDown(int gamepad, int button);
        // bool IsGamepadButtonReleased(int gamepad, int button);
        // bool IsGamepadButtonUp(int gamepad, int button);
        // int GetGamepadButtonPressed(void);
        // int GetGamepadAxisCount(int gamepad);
        // float GetGamepadAxisMovement(int gamepad, int axis);
        // int SetGamepadMappings(const char *mappings);
        // void SetGamepadVibration(int gamepad, float leftMotor, float
        // rightMotor, float duration);

        bool isMouseButtonPressed(MouseButton button);
        bool isMouseButtonDown(MouseButton button);
        bool isMouseButtonReleased(MouseButton button);
        bool isMouseButtonUp(MouseButton button);
        int getMouseX();
        int getMouseY();
        Vec2F getMousePosition();
        Vec2F getMouseDelta();
        void setMousePosition(const Vec2I &pos);
        void setMouseOffset(const Vec2I &offset);
        void setMouseScale(const Vec2F &scale);
        float getMouseWheelMove();
        Vec2F getMouseWheelMoveV();
        void setMouseCursor(MouseCursor cursor);

        // int GetTouchX(void);
        // int GetTouchY(void);
        // Vector2 GetTouchPosition(int index);
        // int GetTouchPointId(int index);
        // int GetTouchPointCount(void);

        // void SetGesturesEnabled(unsigned int flags);
        // bool IsGestureDetected(unsigned int gesture);
        // int GetGestureDetected(void);
        // float GetGestureHoldDuration(void);
        // Vector2 GetGestureDragVector(void);
        // float GetGestureDragAngle(void);
        // Vector2 GetGesturePinchVector(void);
        // float GetGesturePinchAngle(void);

        // void UpdateCamera(Camera *camera, int mode);
        // void UpdateCameraPro(Camera *camera, Vector3 movement, Vector3
        // rotation, float zoom);

        void draw(const IShape &shape);

        Window(const Window &) = delete;
        Window &operator=(const Window &) = delete;
        Window(Window &&other) = delete;
        Window &operator=(Window &&other) = delete;

    private:
        static bool _initialized;
        std::unique_ptr<Renderer> _renderer;
    };

    struct WindowOps {
        static void beginDrawing(Window &w)
        {
            w.beginDrawing();
        }

        static void endDrawing(Window &w)
        {
            w.endDrawing();
        }

        static void beginMode2D(Window &w, Camera2D &cam)
        {
            w.beginMode2D(cam);
        }

        static void endMode2D(Window &w)
        {
            w.endMode2D();
        }

        static void beginMode3D(Window &w, Camera3D &cam)
        {
            w.beginMode3D(cam);
        }

        static void endMode3D(Window &w)
        {
            w.endMode3D();
        }
    };

    class WindowDrawingContext {
    public:
        explicit WindowDrawingContext(Window &w) : _w(w)
        {
            WindowOps::beginDrawing(_w);
        }

        ~WindowDrawingContext()
        {
            WindowOps::endDrawing(_w);
        }

        WindowDrawingContext(const WindowDrawingContext &) = delete;
        WindowDrawingContext &operator=(const WindowDrawingContext &) = delete;

    private:
        Window &_w;
    };

    class WindowMode2DContext {
    public:
        WindowMode2DContext(Window &w, Camera2D &cam) : _w(w), _cam(cam)
        {
            WindowOps::beginMode2D(_w, _cam);
        }

        ~WindowMode2DContext()
        {
            WindowOps::endMode2D(_w);
        }

        WindowMode2DContext(const WindowMode2DContext &) = delete;
        WindowMode2DContext &operator=(const WindowMode2DContext &) = delete;

    private:
        Window &_w;
        Camera2D &_cam;
    };

    class WindowMode3DContext {
    public:
        WindowMode3DContext(Window &w, Camera3D &cam) : _w(w), _cam(cam)
        {
            WindowOps::beginMode3D(_w, _cam);
        }

        ~WindowMode3DContext()
        {
            WindowOps::endMode3D(_w);
        }

        WindowMode3DContext(const WindowMode3DContext &) = delete;
        WindowMode3DContext &operator=(const WindowMode3DContext &) = delete;

    private:
        Window &_w;
        Camera3D &_cam;
    };

} // namespace rlcpp

#endif // RAYLIB_CPP_WINDOW_HPP
