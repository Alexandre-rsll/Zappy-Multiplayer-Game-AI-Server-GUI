/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Line
*/

#ifndef ZAPPY_LINE_HPP
#define ZAPPY_LINE_HPP

#include "rlcpp/Vec2X.hpp"
#include "rlcpp/shapes/ShapeModifiers.hpp"
#include "rlcpp/Renderer.hpp"
#include "rlcpp/shapes/IShape.hpp"

namespace rlcpp {

    class Line : public IShape, public ColorShape, public ThicknessShape {
    public:
        explicit Line(const Vec2F &p1, const Vec2F &p2, const Color &color)
            : ColorShape(color), ThicknessShape(1.0f), _p1(p1), _p2(p2)
        {}
        explicit Line(const Vec2F &p1, const Vec2F &p2)
            : ColorShape(), ThicknessShape(1.0f), _p1(p1), _p2(p2)
        {}

        void drawWith(Renderer &renderer) const override
        {
            renderer.drawLine(*this);
        }

        [[nodiscard]]
        Vec2F getP1() const
        {
            return _p1;
        };
        void setP1(const Vec2F &p1)
        {
            _p1 = p1;
        }

        [[nodiscard]]
        Vec2F getP2() const
        {
            return _p2;
        };
        void setP2(const Vec2F &p2)
        {
            _p2 = p2;
        }

    private:
        Vec2F _p1;
        Vec2F _p2;
    };

} // namespace rlcpp

#endif // ZAPPY_LINE_HPP
