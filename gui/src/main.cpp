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
    while (!window.shouldClose()) {
        rlcpp::WindowDrawingContext ctx(window);

        window.clearBackground(rlcpp::Color{255, 255, 200, 255});
        window.draw(strip);
        window.draw(text);
    }

    return 0;
}
