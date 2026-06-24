/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Vec2X
*/

#ifndef RAYLIB_CPP_Vec2X_HPP
#define RAYLIB_CPP_Vec2X_HPP

namespace rlcpp {

    template <typename X> struct Vec2X {
        X x;
        X y;
    };

    using Vec2I = Vec2X<int>;
    using Vec2F = Vec2X<float>;
} // namespace rlcpp

#endif // RAYLIB_CPP_VEC2X_HPP
