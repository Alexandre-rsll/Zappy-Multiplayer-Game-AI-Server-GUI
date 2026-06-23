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
#include "internal/FontImpl.hpp"
#include "internal/ModelImpl.hpp"
#include "internal/RaylibMappingUtil.hpp"
#include "rlcpp/shapes/Text.hpp"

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

    void Renderer::drawText(const Text &text)
    {
        if (!text.hasFont()) {
            DrawText(
                text.getText().c_str(),
                static_cast<int>(text.getPosition().x),
                static_cast<int>(text.getPosition().y),
                static_cast<int>(text.getFontSize()),
                RaylibMappingUtil::mapToRaylib(text.getTint()));
        } else {
            DrawTextPro(
                text.getFont().getImpl()._font,
                text.getText().c_str(),
                RaylibMappingUtil::mapToRaylib(text.getPosition()),
                RaylibMappingUtil::mapToRaylib(text.getOrigin()),
                text.getRotation(),
                text.getFontSize(),
                text.getSpacing(),
                RaylibMappingUtil::mapToRaylib(text.getTint())
                );
        }
    }

    void Renderer::drawLine3D(const Line3D &line3D)
    {
        DrawLine3D(
            RaylibMappingUtil::mapToRaylib(line3D.getStartPos()),
            RaylibMappingUtil::mapToRaylib(line3D.getEndPos()),
            RaylibMappingUtil::mapToRaylib(line3D.getColor()));
    }

    void Renderer::drawPoint3D(const Point3D &point3D)
    {
        DrawPoint3D(
            RaylibMappingUtil::mapToRaylib(point3D.getPosition()),
            RaylibMappingUtil::mapToRaylib(point3D.getColor()));
    }


    void Renderer::drawCube3D(const Cube3D &cube3D)
    {
        (cube3D.isWireMode() ? DrawCubeWiresV : DrawCubeV)(
            RaylibMappingUtil::mapToRaylib(cube3D.getPosition()),
            RaylibMappingUtil::mapToRaylib(cube3D.getSize()),
            RaylibMappingUtil::mapToRaylib(cube3D.getColor())
        );
    }

    void Renderer::drawGrid3D(const Grid3D &grid3D)
    {
        DrawGrid(grid3D.getSlices(), grid3D.getSpacing());
    }

    void Renderer::drawModelInstance3D(const ModelInstance3D &modelInstance3D)
    {
        (modelInstance3D.isWireMode() ? DrawModelWires : DrawModel)(
            modelInstance3D.getModel().getImpl().model,
            RaylibMappingUtil::mapToRaylib(modelInstance3D.getPosition()),
            modelInstance3D.getScale(),
            RaylibMappingUtil::mapToRaylib(modelInstance3D.getTint())
            );
    }
}
