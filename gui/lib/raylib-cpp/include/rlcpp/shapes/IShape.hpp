/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** IShape
*/

#ifndef ZAPPY_ISHAPE_HPP
#define ZAPPY_ISHAPE_HPP

namespace rlcpp {

    class Renderer;

    class IShape {
    public:
        virtual ~IShape() = default;

        virtual void drawWith(Renderer &renderer) const = 0;
    };
} // namespace rlcpp

#endif // ZAPPY_ISHAPE_HPP
