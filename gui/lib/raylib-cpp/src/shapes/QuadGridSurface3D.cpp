/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** QuadGridSurface3D
*/

#include <cmath>

#include "rlcpp/shapes/QuadGridSurface3D.hpp"

namespace {

    rlcpp::Vec3F planeVertex(const float column, const float row,
                             const unsigned int columns,
                             const unsigned int rows, const float cellSize)
    {
        const float halfWidth = (static_cast<float>(columns) * cellSize) * 0.5f;
        const float halfDepth = (static_cast<float>(rows) * cellSize) * 0.5f;

        return rlcpp::Vec3F{column * cellSize - halfWidth, 0.0f,
                            row * cellSize - halfDepth};
    }

    rlcpp::Vec3F torusVertex(const float column, const float row,
                             const unsigned int columns,
                             const unsigned int rows, const float majorRadius,
                             const float minorRadius)
    {
        const float u = (2.0f * static_cast<float>(M_PI) * column) /
                        static_cast<float>(columns);
        const float v =
            (2.0f * static_cast<float>(M_PI) * row) / static_cast<float>(rows);
        const float ringRadius = majorRadius + minorRadius * std::cos(v);

        return rlcpp::Vec3F{ringRadius * std::cos(u), minorRadius * std::sin(v),
                            ringRadius * std::sin(u)};
    }

} // namespace

namespace rlcpp {

    Vec3F QuadGridSurface3D::vertexAt(const float column, const float row) const
    {
        const Vec3F flat = planeVertex(column, row, _columns, _rows, _cellSize);
        const Vec3F donut = torusVertex(column, row, _columns, _rows,
                                        _majorRadius, _minorRadius);
        const float t = _blend;

        return Vec3F{_position.x + flat.x + (donut.x - flat.x) * t,
                     _position.y + flat.y + (donut.y - flat.y) * t,
                     _position.z + flat.z + (donut.z - flat.z) * t};
    }

} // namespace rlcpp
