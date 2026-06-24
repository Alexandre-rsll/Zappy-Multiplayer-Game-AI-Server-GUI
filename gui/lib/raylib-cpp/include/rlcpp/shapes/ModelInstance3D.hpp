/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** ModelInstance3D
*/

#ifndef ZAPPY_MODELINSTANCE3D_HPP
#define ZAPPY_MODELINSTANCE3D_HPP

#include <utility>

#include "rlcpp/shapes/IShape.hpp"
#include "rlcpp/Model.hpp"

namespace rlcpp {
    class ModelInstance3D : public IShape {
    public:
        explicit ModelInstance3D(std::shared_ptr<Model> model,
                                 const Vec3F position = {0, 0, 0},
                                 const float scale = 1.0,
                                 const Color tint = {255, 255, 255, 255},
                                 const bool wireMode = false)
            : _model(std::move(model)), _position(position), _scale(scale),
              _tint(tint), _wireMode(wireMode)
        {}

        [[nodiscard]]
        const Model &getModel() const
        {
            return *_model;
        }
        void setModel(std::shared_ptr<Model> model)
        {
            _model = std::move(model);
        }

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
        float getScale() const
        {
            return _scale;
        }
        void setScale(const float scale)
        {
            _scale = scale;
        }

        [[nodiscard]]
        Color getTint() const
        {
            return _tint;
        }
        void setTint(const Color tint)
        {
            _tint = tint;
        }

        [[nodiscard]]
        bool isWireMode() const
        {
            return _wireMode;
        }
        void setWireMode(const bool wireMode)
        {
            _wireMode = wireMode;
        }

        void drawWith(Renderer &renderer) const override
        {
            renderer.drawModelInstance3D(*this);
        }

    private:
        std::shared_ptr<Model> _model;
        Vec3F _position;
        float _scale;
        Color _tint;
        bool _wireMode;
    };
} // namespace rlcpp

#endif // ZAPPY_MODELINSTANCE3D_HPP
