/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Window
*/

#ifndef RAYLIB_CPP_WINDOW_HPP
    #define RAYLIB_CPP_WINDOW_HPP

    #include "rlcpp/Shader.hpp"
    #include "raylib.h"
    #include "rlcpp/Camera2D.hpp"
    #include "rlcpp/Camera3D.hpp"
    #include "rlcpp/Color.hpp"
    #include "rlcpp/Context.hpp"
    #include "rlcpp/Key.hpp"
    #include "rlcpp/RLCPPException.hpp"
    #include "rlcpp/MouseButton.hpp"
    #include "rlcpp/MouseCursor.hpp"
    #include "rlcpp/Vec2X.hpp"
    #include "rlcpp/shapes/Shapes.hpp"

namespace rlcpp {

    class WindowRLCPPException : public RLCPPException {
    public:
        explicit WindowRLCPPException(const std::string &msg) : RLCPPException(msg) {}
        explicit WindowRLCPPException(const std::string &msg, const std::exception &reason) : RLCPPException(msg, reason) {}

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

        //bool isWindowState(int flags);
        //void setWindowState(int flags);
        //void clearWindowState();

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

        //void SetWindowIcon(Image image);
        //void SetWindowIcons(Image *images, int count);

        void setTitle(const std::string &newTitle);

        [[nodiscard]]
        Vec2F getPosition() const;
        void setPosition(Vec2I newPos);
        [[nodiscard]]
        Vec2F getScaleDPI() const;

        //void SetWindowMonitor(int monitor);
        //int GetMonitorCount(void);
        //int GetCurrentMonitor(void);
        //Vector2 GetMonitorPosition(int monitor);
        //int GetMonitorWidth(int monitor);
        //int GetMonitorHeight(int monitor);
        //int GetMonitorPhysicalWidth(int monitor);
        //int GetMonitorPhysicalHeight(int monitor);
        //int GetMonitorRefreshRate(int monitor);
        //const char *GetMonitorName(int monitor);

        void setMinSize(Vec2I minSize);
        void setMaxSize(Vec2I maxSize);
        void setSize(Vec2I size);

        void setOpacity(float opacity);

        void makeFocused();

        //void *GetWindowHandle(void);
        //void SetClipboardText(const char *text);
        // const char *GetClipboardText(void);
        //Image GetClipboardImage(void);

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
        void beginTextureMode(const RenderTexture2D &texture);
        void endTextureMode();
        void beginShaderMode(const Shader &shader);
        void endShaderMode();

        //void BeginBlendMode(int mode);
        //void EndBlendMode();
        //void BeginScissorMode(int x, int y, int width, int height);
        //void EndScissorMode(void);
        //void BeginVrStereoMode(VrStereoConfig config);
        //void EndVrStereoMode(void);
        //VrStereoConfig LoadVrStereoConfig(VrDeviceInfo device);
        //void UnloadVrStereoConfig(VrStereoConfig config);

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

        //bool IsGamepadAvailable(int gamepad);
        //const char *GetGamepadName(int gamepad);
        //bool IsGamepadButtonPressed(int gamepad, int button);
        //bool IsGamepadButtonDown(int gamepad, int button);
        //bool IsGamepadButtonReleased(int gamepad, int button);
        //bool IsGamepadButtonUp(int gamepad, int button);
        //int GetGamepadButtonPressed(void);
        //int GetGamepadAxisCount(int gamepad);
        //float GetGamepadAxisMovement(int gamepad, int axis);
        //int SetGamepadMappings(const char *mappings);
        //void SetGamepadVibration(int gamepad, float leftMotor, float rightMotor, float duration);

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

        //int GetTouchX(void);
        //int GetTouchY(void);
        //Vector2 GetTouchPosition(int index);
        //int GetTouchPointId(int index);
        //int GetTouchPointCount(void);

        //void SetGesturesEnabled(unsigned int flags);
        //bool IsGestureDetected(unsigned int gesture);
        //int GetGestureDetected(void);
        //float GetGestureHoldDuration(void);
        //Vector2 GetGestureDragVector(void);
        //float GetGestureDragAngle(void);
        //Vector2 GetGesturePinchVector(void);
        //float GetGesturePinchAngle(void);

        //void UpdateCamera(Camera *camera, int mode);
        //void UpdateCameraPro(Camera *camera, Vector3 movement, Vector3 rotation, float zoom);

        void drawPixel(const Pixel &pixel);
        void drawLine(const Line &line);

        Window(const Window &) = delete;
        Window &operator=(const Window &) = delete;
        Window(Window &&other) = delete;
        Window &operator=(Window &&other) = delete;

    private:
        static inline bool initialized = false;
    };

    template<method<Window> S, method<Window> E>
    using WindowContext = Context<Window, S, E>;

    using WindowDrawingContext = WindowContext<
        [](Window &win) { win.beginDrawing(); },
        [](Window &win) { win.endDrawing(); }
    >;

    template<Camera2D &camera>
    using WindowMode2DContext = WindowContext<
        [](Window &win) { win.beginMode2D(camera); },
        [](Window &win) { win.endDrawing(); }
    >;

    template<Camera3D &camera>
    using WindowMode3DContext = WindowContext<
        [](Window &win) { win.beginMode3D(camera); },
        [](Window &win) { win.endDrawing(); }
    >;
}

#endif //RAYLIB_CPP_WINDOW_HPP
