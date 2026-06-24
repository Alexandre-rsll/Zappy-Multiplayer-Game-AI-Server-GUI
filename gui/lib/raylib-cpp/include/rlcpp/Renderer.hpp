/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Renderer
*/

#ifndef ZAPPY_RENDERER_HPP
#define ZAPPY_RENDERER_HPP

namespace rlcpp {

    class Pixel;
    class Line;
    class Line3D;
    class Point3D;
    class Cube3D;
    class Grid3D;
    class LineStrip;
    class Text;
    class ModelInstance3D;
    class QuadGridSurface3D;

    class Renderer {
    public:
        explicit Renderer() = default;
        ~Renderer() = default;

        static void drawPixel(const Pixel &pixel);
        static void drawLine(const Line &line);
        static void drawLineStrip(const LineStrip &lineStrip);
        static void drawText(const Text &text);
        static void drawLine3D(const Line3D &line3D);
        static void drawPoint3D(const Point3D &point3D);
        static void drawCube3D(const Cube3D &cube3D);
        static void drawGrid3D(const Grid3D &grid3D);
        static void drawModelInstance3D(const ModelInstance3D &modelInstance3D);
        static void
        drawQuadGridSurface3D(const QuadGridSurface3D &quadGridSurface3D);
    };
} // namespace rlcpp

#endif // ZAPPY_RENDERER_HPP
