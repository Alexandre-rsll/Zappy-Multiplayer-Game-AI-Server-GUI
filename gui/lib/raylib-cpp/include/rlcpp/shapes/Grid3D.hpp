/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Grid3D
*/

#ifndef ZAPPY_GRID3D_HPP
#define ZAPPY_GRID3D_HPP

#include "IShape.hpp"

namespace rlcpp {

    class Grid3D : public IShape {
    public:
        explicit Grid3D(const int slices, const float spacing)
            : _slices(slices), _spacing(spacing)
        {}

        ~Grid3D() override = default;

        [[nodiscard]]
        int getSlices() const
        {
            return _slices;
        }
        void setSlices(int slices)
        {
            _slices = slices;
        }
        [[nodiscard]]
        float getSpacing() const
        {
            return _spacing;
        }
        void setSpacing(const float spacing)
        {
            _spacing = spacing;
        }

        void drawWith(Renderer &renderer) const override
        {
            renderer.drawGrid3D(*this);
        }

    private:
        int _slices;
        float _spacing;
    };

} // namespace rlcpp

#endif // ZAPPY_GRID3D_HPP
