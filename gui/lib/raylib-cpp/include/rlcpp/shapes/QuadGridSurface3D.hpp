/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** QuadGridSurface3D
*/

#ifndef ZAPPY_QUADGRIDSURFACE3D_HPP
#define ZAPPY_QUADGRIDSURFACE3D_HPP

#include <vector>

#include "IShape.hpp"
#include "rlcpp/Material.hpp"
#include "rlcpp/Renderer.hpp"
#include "rlcpp/Vec3X.hpp"

namespace rlcpp {

    class QuadGridSurface3D : public IShape {
    public:
        explicit QuadGridSurface3D(const Vec3F position,
                                   const unsigned int columns,
                                   const unsigned int rows,
                                   const float cellSize,
                                   const float majorRadius,
                                   const float minorRadius,
                                   const bool wireMode = false)
            : _position(position), _columns(columns), _rows(rows),
              _cellSize(cellSize), _majorRadius(majorRadius),
              _minorRadius(minorRadius), _blend(0.0f), _wireMode(wireMode),
              _materials(static_cast<size_t>(columns) *
                         static_cast<size_t>(rows))
        {}

        ~QuadGridSurface3D() override = default;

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
        unsigned int getColumns() const
        {
            return _columns;
        }

        [[nodiscard]]
        unsigned int getRows() const
        {
            return _rows;
        }

        [[nodiscard]]
        float getCellSize() const
        {
            return _cellSize;
        }
        void setCellSize(const float cellSize)
        {
            _cellSize = cellSize;
        }

        [[nodiscard]]
        float getMajorRadius() const
        {
            return _majorRadius;
        }
        void setMajorRadius(const float majorRadius)
        {
            _majorRadius = majorRadius;
        }

        [[nodiscard]]
        float getMinorRadius() const
        {
            return _minorRadius;
        }
        void setMinorRadius(const float minorRadius)
        {
            _minorRadius = minorRadius;
        }

        [[nodiscard]]
        float getBlend() const
        {
            return _blend;
        }
        void setBlend(const float blend)
        {
            _blend = blend;
        }

        [[nodiscard]]
        bool isWireMode() const
        {
            return _wireMode;
        }
        void setWireMode(const bool state)
        {
            _wireMode = state;
        }

        [[nodiscard]]
        const Material &getCellMaterial(unsigned int column,
                                        unsigned int row) const
        {
            return _materials[static_cast<size_t>(row) * _columns + column];
        }

        void setCellMaterial(unsigned int column, unsigned int row,
                             const Material &material)
        {
            _materials[static_cast<size_t>(row) * _columns + column] = material;
        }

        [[nodiscard]]
        Vec3F vertexAt(float column, float row) const;

        void drawWith(Renderer &renderer) const override
        {
            renderer.drawQuadGridSurface3D(*this);
        }

    private:
        Vec3F _position;
        unsigned int _columns;
        unsigned int _rows;
        float _cellSize;
        float _majorRadius;
        float _minorRadius;
        float _blend;
        bool _wireMode;
        std::vector<Material> _materials;
    };

} // namespace rlcpp

#endif // ZAPPY_QUADGRIDSURFACE3D_HPP
