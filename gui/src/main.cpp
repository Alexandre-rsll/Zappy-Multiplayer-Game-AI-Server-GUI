/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** main
*/

#include <iostream>
#include <memory>

#include "Map3D.hpp"
#include "raylib.h"
#include "internal/ModelImpl.hpp"
#include "rlcpp/Color.hpp"
#include "rlcpp/Model.hpp"
#include "rlcpp/Vec2X.hpp"
#include "rlcpp/Window.hpp"
#include "rlcpp/shapes/ModelInstance3D.hpp"

int main()
{
    rlcpp::Window window(rlcpp::Vec2I{1080, 720}, "Zappy GUI");

    window.setTargetFPS(60);
    window.setExitKey(rlcpp::Key::Escape);

    rlcpp::Vec3F position = {10, 2, 0};
    rlcpp::Vec3F target = {0, 0, 0};
    rlcpp::Vec3F up = {0, 1, 0};

    rlcpp::Camera3D camera3D(position, target, up, 45.0f,
                             rlcpp::CameraProjection::Perspective);

    zappy::Map3D map(128, 32, 1.0f, 5.0f, 1.5f);

    std::shared_ptr<rlcpp::Texture> grassTexture =
        std::make_shared<rlcpp::Texture>(
            "./gui/assets/textures/map/grass2.png");

    for (int x = 0; x < 128; x++) {
        for (int y = 0; y < 32; y++) {
            map.setTileMaterial(
                x, y, rlcpp::Material({255, 255, 255, 255}, grassTexture));
        }
    }

    map.setMode(zappy::MapMode::Torus, 1.5f);

    zappy::MapMode mode = zappy::MapMode::Torus;
    while (!window.shouldClose()) {
        if (window.isKeyPressed(rlcpp::Key::T)) {
            mode = mode == zappy::MapMode::Torus ? zappy::MapMode::Plane
                                                 : zappy::MapMode::Torus;
            map.setMode(mode, 1.5f);
        }
        const float dt = window.getFrameTime();
        map.update(dt);
        camera3D.updateMode(rlcpp::CameraMode::Free);
        {
            rlcpp::WindowDrawingContext ctx(window);
            window.clearBackground({0, 0, 0, 255});
            {
                rlcpp::WindowMode3DContext ctx3D(window, camera3D);
                window.draw(map.getRenderable());
            }
        }
    }

    return 0;
}
