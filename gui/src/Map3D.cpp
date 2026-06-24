/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Map3D
*/

#include <algorithm>
#include <cmath>

#include "Map3D.hpp"

namespace {

    float easeInOut(const float t)
    {
        return t * t * (3.0f - 2.0f * t);
    }

} // namespace

namespace zappy {

    Map3D::Map3D(unsigned int width, unsigned int height, float cellSize,
                 float majorRadius, float minorRadius)
        : _width(width), _height(height), _currentMode(MapMode::Plane),
          _targetMode(MapMode::Plane), _transitionT(0.0f),
          _transitionDuration(0.0f), _transitioning(false),
          _surface(std::make_shared<rlcpp::QuadGridSurface3D>(
              rlcpp::Vec3F{0, 0, 0}, width, height, cellSize, majorRadius,
              minorRadius))
    {
        _surface->setBlend(0.0f);
    }

    void Map3D::setTileMaterial(const unsigned int x, const unsigned int y,
                                const rlcpp::Material &material)
    {
        _surface->setCellMaterial(x, y, material);
    }

    void Map3D::setMode(const MapMode mode, const float transitionDuration)
    {
        if (mode == _targetMode && !_transitioning) {
            return;
        }
        _targetMode = mode;
        _transitionDuration = std::max(transitionDuration, 0.0001f);
        _transitionT = 0.0f;
        _transitioning = true;
    }

    void Map3D::update(float dt)
    {
        if (!_transitioning) {
            return;
        }

        _transitionT += dt / _transitionDuration;

        if (_transitionT >= 1.0f) {
            _transitionT = 1.0f;
            _transitioning = false;
            _currentMode = _targetMode;
        }

        const float fromBlend = (_currentMode == MapMode::Torus) ? 1.0f : 0.0f;
        const float toBlend = (_targetMode == MapMode::Torus) ? 1.0f : 0.0f;
        const float eased = easeInOut(_transitionT);

        _surface->setBlend(fromBlend + (toBlend - fromBlend) * eased);
    }

    rlcpp::Vec3F Map3D::tileToWorld(const float x, const float y) const
    {
        return _surface->vertexAt(x, y);
    }

} // namespace zappy