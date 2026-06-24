/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Material
*/

#ifndef ZAPPY_MATERIAL_HPP
#define ZAPPY_MATERIAL_HPP

#include <memory>

#include "rlcpp/Color.hpp"
#include "rlcpp/Texture.hpp"

namespace rlcpp {

    class Material {
    public:
        explicit Material(const Color color = {255, 255, 255, 255},
                          std::shared_ptr<Texture> texture = nullptr)
            : _color(color), _texture(std::move(texture))
        {}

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
        std::shared_ptr<Texture> getTexture() const
        {
            return _texture;
        }
        void setTexture(std::shared_ptr<Texture> texture)
        {
            _texture = std::move(texture);
        }

        [[nodiscard]]
        bool hasTexture() const
        {
            return _texture != nullptr && _texture->isValid();
        }

    private:
        Color _color;
        std::shared_ptr<Texture> _texture;
    };

} // namespace rlcpp

#endif // ZAPPY_MATERIAL_HPP
