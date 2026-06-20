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
    class LineStrip;
    class Text;

    class Renderer {
    public:
        explicit Renderer() = default;
        ~Renderer() = default;

        void drawPixel(const Pixel &pixel);
        void drawLine(const Line &line);
        void drawLineStrip(const LineStrip &lineStrip);
        void drawText(const Text &text);
    };
}

#endif //ZAPPY_RENDERER_HPP
