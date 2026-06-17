/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Renderer
*/

#include <ranges>

#include "rlcpp/shapes/Shapes.hpp"
#include "rlcpp/Renderer.hpp"

#include "raylib.h"
#include "internal/RaylibMappingUtil.hpp"

namespace rlcpp {
    void Renderer::drawPixel(const Pixel &pixel)
    {
        DrawPixel(
            pixel.getPosition().x,
            pixel.getPosition().y,
            RaylibMappingUtil::mapToRaylib(pixel.getColor())
        );
    }

    void Renderer::drawLine(const Line &line)
    {
        DrawLineEx(
            RaylibMappingUtil::mapToRaylib(line.getP1()),
            RaylibMappingUtil::mapToRaylib(line.getP2()),
            line.getThickness(),
            RaylibMappingUtil::mapToRaylib(line.getColor())
        );
    }

    void Renderer::drawLineStrip(const LineStrip &lineStrip)
    {
        DrawLineStrip(
            (lineStrip.getPoints()
                | std::ranges::views::transform( [] (auto x) { return RaylibMappingUtil::mapToRaylib(x);})
                | std::ranges::to<std::vector>()).data(),
            static_cast<int>(lineStrip.getPoints().size()),
            RaylibMappingUtil::mapToRaylib(lineStrip.getColor())
        );
    }
}
