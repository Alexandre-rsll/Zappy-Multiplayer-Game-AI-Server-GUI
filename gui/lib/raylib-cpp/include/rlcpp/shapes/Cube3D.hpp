/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Cube3D
*/

#ifndef ZAPPY_CUBE3D_HPP
#define ZAPPY_CUBE3D_HPP

#include "IShape.hpp"
#include "rlcpp/Color.hpp"
#include "rlcpp/Vec3X.hpp"

namespace rlcpp {

    class Cube3D : public IShape {
    public:
        explicit Cube3D(const Vec3F position, const Vec3F size,
                        const Color color, bool wireMode = false)
            : _position(position), _size(size), _color(color),
              _wireMode(wireMode)
        {}

        ~Cube3D() override = default;

        [[nodiscard]]
        Vec3F getPosition() const
        {
            return _position;
        }
        void setgetPosition(Vec3F position)
        {
            _position = position;
        }
        [[nodiscard]]
        Vec3F getSize() const
        {
            return _size;
        }
        void setSize(const Vec3F size)
        {
            _size = size;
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

        [[nodiscard]]
        bool isWireMode() const
        {
            return _wireMode;
        }
        void setWireMode(bool state)
        {
            _wireMode = state;
        }

        void drawWith(Renderer &renderer) const override
        {
            renderer.drawCube3D(*this);
        }

    private:
        Vec3F _position;
        Vec3F _size;
        Color _color;
        bool _wireMode;
    };

} // namespace rlcpp

#endif // ZAPPY_CUBE3D_HPP
