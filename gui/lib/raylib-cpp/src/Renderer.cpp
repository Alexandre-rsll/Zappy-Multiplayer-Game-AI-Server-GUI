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
#include "rlgl.h"
#include "internal/FontImpl.hpp"
#include "internal/ModelImpl.hpp"
#include "internal/RaylibMappingUtil.hpp"
#include "internal/TextureImpl.hpp"
#include "rlcpp/shapes/Text.hpp"

namespace rlcpp {
    void Renderer::drawPixel(const Pixel &pixel)
    {
        DrawPixel(pixel.getPosition().x, pixel.getPosition().y,
                  RaylibMappingUtil::mapToRaylib(pixel.getColor()));
    }

    void Renderer::drawLine(const Line &line)
    {
        DrawLineEx(RaylibMappingUtil::mapToRaylib(line.getP1()),
                   RaylibMappingUtil::mapToRaylib(line.getP2()),
                   line.getThickness(),
                   RaylibMappingUtil::mapToRaylib(line.getColor()));
    }

    void Renderer::drawLineStrip(const LineStrip &lineStrip)
    {
        DrawLineStrip((lineStrip.getPoints() |
                       std::ranges::views::transform([](auto x) {
                           return RaylibMappingUtil::mapToRaylib(x);
                       }) |
                       std::ranges::to<std::vector>())
                          .data(),
                      static_cast<int>(lineStrip.getPoints().size()),
                      RaylibMappingUtil::mapToRaylib(lineStrip.getColor()));
    }

    void Renderer::drawText(const Text &text)
    {
        if (!text.hasFont()) {
            DrawText(text.getText().c_str(),
                     static_cast<int>(text.getPosition().x),
                     static_cast<int>(text.getPosition().y),
                     static_cast<int>(text.getFontSize()),
                     RaylibMappingUtil::mapToRaylib(text.getTint()));
        } else {
            DrawTextPro(text.getFont().getImpl()._font, text.getText().c_str(),
                        RaylibMappingUtil::mapToRaylib(text.getPosition()),
                        RaylibMappingUtil::mapToRaylib(text.getOrigin()),
                        text.getRotation(), text.getFontSize(),
                        text.getSpacing(),
                        RaylibMappingUtil::mapToRaylib(text.getTint()));
        }
    }

    void Renderer::drawLine3D(const Line3D &line3D)
    {
        DrawLine3D(RaylibMappingUtil::mapToRaylib(line3D.getStartPos()),
                   RaylibMappingUtil::mapToRaylib(line3D.getEndPos()),
                   RaylibMappingUtil::mapToRaylib(line3D.getColor()));
    }

    void Renderer::drawPoint3D(const Point3D &point3D)
    {
        DrawPoint3D(RaylibMappingUtil::mapToRaylib(point3D.getPosition()),
                    RaylibMappingUtil::mapToRaylib(point3D.getColor()));
    }

    void Renderer::drawCube3D(const Cube3D &cube3D)
    {
        (cube3D.isWireMode() ? DrawCubeWiresV : DrawCubeV)(
            RaylibMappingUtil::mapToRaylib(cube3D.getPosition()),
            RaylibMappingUtil::mapToRaylib(cube3D.getSize()),
            RaylibMappingUtil::mapToRaylib(cube3D.getColor()));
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
            RaylibMappingUtil::mapToRaylib(modelInstance3D.getTint()));
    }

    void drawQuadGridRun(const QuadGridSurface3D &surface,
                         const unsigned int row, const unsigned int columnStart,
                         const unsigned int columnEnd, const Material &material)
    {
        const ::Color tint =
            RaylibMappingUtil::mapToRaylib(material.getColor());
        const bool textured = material.hasTexture() &&
                              material.getTexture() != nullptr &&
                              material.getTexture()->getImpl().texture.id != 0;

        if (textured) {
            rlSetTexture(material.getTexture()->getImpl().texture.id);
        }

        const bool wire = surface.isWireMode();
        rlBegin(wire ? RL_LINES : RL_TRIANGLES);
        rlColor4ub(tint.r, tint.g, tint.b, tint.a);

        for (unsigned int column = columnStart; column < columnEnd; ++column) {
            const Vec3F p00 = surface.vertexAt(static_cast<float>(column),
                                               static_cast<float>(row));
            const Vec3F p10 = surface.vertexAt(static_cast<float>(column) + 1,
                                               static_cast<float>(row));
            const Vec3F p11 = surface.vertexAt(static_cast<float>(column) + 1,
                                               static_cast<float>(row) + 1);
            const Vec3F p01 = surface.vertexAt(static_cast<float>(column),
                                               static_cast<float>(row) + 1);

            if (wire) {
                rlVertex3f(p00.x, p00.y, p00.z);
                rlVertex3f(p10.x, p10.y, p10.z);
                rlVertex3f(p10.x, p10.y, p10.z);
                rlVertex3f(p11.x, p11.y, p11.z);
                rlVertex3f(p11.x, p11.y, p11.z);
                rlVertex3f(p01.x, p01.y, p01.z);
                rlVertex3f(p01.x, p01.y, p01.z);
                rlVertex3f(p00.x, p00.y, p00.z);
            } else {
                if (textured) {
                    rlTexCoord2f(0.0f, 0.0f);
                    rlVertex3f(p00.x, p00.y, p00.z);
                    rlTexCoord2f(1.0f, 0.0f);
                    rlVertex3f(p10.x, p10.y, p10.z);
                    rlTexCoord2f(1.0f, 1.0f);
                    rlVertex3f(p11.x, p11.y, p11.z);

                    rlTexCoord2f(0.0f, 0.0f);
                    rlVertex3f(p00.x, p00.y, p00.z);
                    rlTexCoord2f(1.0f, 1.0f);
                    rlVertex3f(p11.x, p11.y, p11.z);
                    rlTexCoord2f(0.0f, 1.0f);
                    rlVertex3f(p01.x, p01.y, p01.z);
                } else {
                    rlVertex3f(p00.x, p00.y, p00.z);
                    rlVertex3f(p10.x, p10.y, p10.z);
                    rlVertex3f(p11.x, p11.y, p11.z);
                    rlVertex3f(p00.x, p00.y, p00.z);
                    rlVertex3f(p11.x, p11.y, p11.z);
                    rlVertex3f(p01.x, p01.y, p01.z);
                }
            }
        }

        rlEnd();

        if (textured) {
            rlSetTexture(0);
        }
    }

    void Renderer::drawQuadGridSurface3D(const QuadGridSurface3D &surface)
    {
        const unsigned int columns = surface.getColumns();
        const unsigned int rows = surface.getRows();

        rlDisableBackfaceCulling();
        for (unsigned int row = 0; row < rows; ++row) {
            unsigned int column = 0;

            while (column < columns) {
                const Material &material = surface.getCellMaterial(column, row);
                unsigned int runEnd = column;

                while (runEnd < columns) {
                    const Material &candidate =
                        surface.getCellMaterial(runEnd, row);

                    if (candidate.hasTexture() != material.hasTexture()) {
                        break;
                    }
                    if (material.hasTexture() &&
                        candidate.getTexture() != material.getTexture()) {
                        break;
                    }
                    if (!material.hasTexture()) {
                        const Color a = candidate.getColor();
                        const Color b = material.getColor();

                        if (a.r != b.r || a.g != b.g || a.b != b.b ||
                            a.a != b.a) {
                            break;
                        }
                    }
                    ++runEnd;
                }

                drawQuadGridRun(surface, row, column, runEnd, material);
                column = runEnd;
            }
        }
        rlSetTexture(0);
    }
} // namespace rlcpp
