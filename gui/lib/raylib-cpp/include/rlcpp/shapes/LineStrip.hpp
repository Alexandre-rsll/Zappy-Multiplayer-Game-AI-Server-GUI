/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** LineStrip
*/

#ifndef ZAPPY_LINESTRIP_HPP
#define ZAPPY_LINESTRIP_HPP

#include <vector>

#include "rlcpp/Renderer.hpp"
#include "rlcpp/Vec2X.hpp"
#include "rlcpp/shapes/IShape.hpp"
#include "rlcpp/shapes/ShapeModifiers.hpp"

namespace rlcpp {

    class LineStrip : public IShape, public ColorShape {
    public:
        explicit LineStrip() : ColorShape()
        {}
        explicit LineStrip(std::vector<Vec2F> points)
            : ColorShape(), _points(std::move(points))
        {}
        explicit LineStrip(std::vector<Vec2F> points, const Color color)
            : ColorShape(color), _points(std::move(points))
        {}
        explicit LineStrip(const Color color) : ColorShape(color)
        {}

        void drawWith(Renderer &renderer) const override
        {
            renderer.drawLineStrip(*this);
        }

        void addPoint(const Vec2F &point)
        {
            _points.push_back(point);
        }
        void clear()
        {
            _points.clear();
        }
        [[nodiscard]]
        const std::vector<Vec2F> &getPoints() const
        {
            return _points;
        }

    private:
        std::vector<Vec2F> _points;
    };

} // namespace rlcpp

#endif // ZAPPY_LINESTRIP_HPP
