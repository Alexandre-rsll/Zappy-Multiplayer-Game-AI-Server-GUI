/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** ShapeModifier
*/

#ifndef ZAPPY_SHAPEMODIFIER_HPP
#define ZAPPY_SHAPEMODIFIER_HPP

#include "rlcpp/Color.hpp"

namespace rlcpp {

    class ColorShape {
    public:
        explicit ColorShape() = default;
        explicit ColorShape(const Color &color) : _color(color)
        {}

        [[nodiscard]]
        Color getColor() const
        {
            return _color;
        };
        void setColor(const Color &color)
        {
            _color = color;
        }

    private:
        Color _color;
    };

    class ThicknessShape {
    public:
        explicit ThicknessShape() : _thickness(1.0f)
        {}
        explicit ThicknessShape(const float thickness) : _thickness(thickness)
        {}

        [[nodiscard]]
        float getThickness() const
        {
            return _thickness;
        };
        void setThickness(const float thickness)
        {
            _thickness = thickness;
        }

    private:
        float _thickness;
    };

} // namespace rlcpp

#endif // ZAPPY_SHAPEMODIFIER_HPP
