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

int main()
{
    rlcpp::Window window(rlcpp::Vec2I{1080, 720}, "fallus");

    window.setTargetFPS(60);
    window.setExitKey(rlcpp::Key::Escape);

    while (!window.shouldClose()) {
        rlcpp::WindowDrawingContext ctx(window);

        window.clearBackground(rlcpp::Color{255, 255, 200, 255});
    }

    std::cout << "Hello World" << std::endl;
    return 0;
}
