/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Pixel
*/

#ifndef ZAPPY_PIXEL_HPP
#define ZAPPY_PIXEL_HPP

#include "rlcpp/Renderer.hpp"
#include "rlcpp/Vec2X.hpp"
#include "rlcpp/shapes/IShape.hpp"
#include "rlcpp/shapes/ShapeModifiers.hpp"

namespace rlcpp {

    class Pixel : public IShape, public ColorShape {
    public:
        explicit Pixel(const Vec2I &position, const Color &color)
            : ColorShape(color), _position(position)
        {}
        explicit Pixel(const Vec2I &position)
            : ColorShape(), _position(position)
        {}

        void drawWith(Renderer &renderer) const override
        {
            renderer.drawPixel(*this);
        };

        [[nodiscard]]
        Vec2I getPosition() const
        {
            return _position;
        };
        void setPosition(const Vec2I &position)
        {
            _position = position;
        };

    private:
        Vec2I _position;
    };
} // namespace rlcpp

#endif // ZAPPY_PIXEL_HPP
