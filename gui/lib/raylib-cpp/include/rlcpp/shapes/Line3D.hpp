/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** 3DLine
*/

#ifndef ZAPPY_LINE3D_HPP
#define ZAPPY_LINE3D_HPP

#include "IShape.hpp"
#include "rlcpp/Color.hpp"
#include "rlcpp/Vec3X.hpp"

namespace rlcpp {

    class Line3D : public IShape {
    public:
        explicit Line3D(const Vec3F startPos, const Vec3F endPos,
                        const Color color)
            : _startPos(startPos), _endPos(endPos), _color(color)
        {}

        ~Line3D() override = default;

        [[nodiscard]]
        Vec3F getStartPos() const
        {
            return _startPos;
        }
        void setStartPos(Vec3F startPos)
        {
            _startPos = startPos;
        }
        [[nodiscard]]
        Vec3F getEndPos() const
        {
            return _endPos;
        }
        void setEndPos(const Vec3F endPos)
        {
            _endPos = endPos;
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
            renderer.drawLine3D(*this);
        }

    private:
        Vec3F _startPos;
        Vec3F _endPos;
        Color _color;
    };

} // namespace rlcpp

#endif // ZAPPY_LINE3D_HPP
