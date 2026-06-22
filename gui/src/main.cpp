/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** main
*/

#include <iostream>

#include "rlcpp/Color.hpp"
#include "rlcpp/Vec2X.hpp"
#include "rlcpp/Window.hpp"
#include "../lib/raylib-cpp/include/rlcpp/shapes/Text.hpp"
#include "rlcpp/shapes/Line3D.hpp"
#include "rlcpp/shapes/LineStrip.hpp"

int main()
{
    rlcpp::Window window(rlcpp::Vec2I{1080, 720}, "Zappy GUI");

    window.setTargetFPS(60);
    window.setExitKey(rlcpp::Key::Escape);

    rlcpp::LineStrip strip({
        {0, 0},
        {100, 100},
        {200, 150}
    });

    strip.setColor({255, 120, 0, 255});

    rlcpp::Text text("here some text");
    text.setTint({0, 0, 0, 255});
    rlcpp::Vec3F position = {5, 0, 0};
    rlcpp::Vec3F target = {0, 0, 0};
    rlcpp::Vec3F up = {0, 1, 0};

    rlcpp::Camera3D camera3D(
        position,
        target,
        up,
        45.0f,
        rlcpp::CameraProjection::Perspective
    );

    rlcpp::Line3D line3D({0, 0, 0}, {1, 1, 0}, {255, 0, 0, 255});
    camera3D.updateMode(rlcpp::CameraMode::Custom);


    while (!window.shouldClose()) {
        {
            rlcpp::WindowDrawingContext ctx(window);
            window.clearBackground(rlcpp::Color{255, 255, 200, 25});
            window.draw(text);

            {
                rlcpp::WindowMode3DContext ctx3D(window, camera3D);
                window.draw(line3D);
            }
        }
    }

    return 0;
}
