/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Point3D
*/

#ifndef ZAPPY_POINT3D_HPP
#define ZAPPY_POINT3D_HPP

#include "IShape.hpp"
#include "rlcpp/Color.hpp"
#include "rlcpp/Vec3X.hpp"

namespace rlcpp {

    class Point3D : public IShape {
    public:
        explicit Point3D(const Vec3F position, const Color color)
            : _position(position), _color(color)
        {}

        ~Point3D() override = default;

        [[nodiscard]]
        Vec3F getPosition() const
        {
            return _position;
        }
        void setPosition(const Vec3F position)
        {
            _position = position;
        }
        [[nodiscard]]
        Color getColor() const
        {
            return _color;
        }
        void setColor(const Color color)
        {
            _color = color;
        }

        void drawWith(Renderer &renderer) const override
        {
            renderer.drawPoint3D(*this);
        }

    private:
        Vec3F _position;
        Color _color;
    };

} // namespace rlcpp

#endif // ZAPPY_POINT3D_HPP
