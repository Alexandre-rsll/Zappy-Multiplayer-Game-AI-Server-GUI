/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Map3D
*/

#ifndef ZAPPY_MAP3D_HPP
#define ZAPPY_MAP3D_HPP

#include <memory>
#include <vector>

#include "rlcpp/Material.hpp"
#include "rlcpp/Vec3X.hpp"
#include "rlcpp/shapes/QuadGridSurface3D.hpp"

namespace zappy {

    enum class MapMode { Plane, Torus };

    class Map3D {
    public:
        Map3D(unsigned int width, unsigned int height, float cellSize,
              float majorRadius, float minorRadius);

        void setTileMaterial(unsigned int x, unsigned int y,
                             const rlcpp::Material &material);

        void setMode(MapMode mode, float transitionDuration);
        void update(float dt);

        [[nodiscard]]
        rlcpp::Vec3F tileToWorld(float x, float y) const;

        [[nodiscard]]
        unsigned int getWidth() const
        {
            return _width;
        }

        [[nodiscard]]
        unsigned int getHeight() const
        {
            return _height;
        }

        [[nodiscard]]
        const rlcpp::QuadGridSurface3D &getRenderable() const
        {
            return *_surface;
        }

    private:
        unsigned int _width;
        unsigned int _height;

        MapMode _currentMode;
        MapMode _targetMode;
        float _transitionT; // 0..1
        float _transitionDuration;
        bool _transitioning;

        std::shared_ptr<rlcpp::QuadGridSurface3D> _surface;
    };

} // namespace zappy

#endif // ZAPPY_MAP3D_HPP
