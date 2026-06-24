/*
** EPITECH PROJECT, 3036
** zappy
** File description:
** Vec3X
*/

#ifndef RAYLIB_CPP_VEC3X_HPP
#define RAYLIB_CPP_VEC3X_HPP

namespace rlcpp {

    template <typename X> struct Vec3X {
        X x;
        X y;
        X z;
    };

    using Vec3I = Vec3X<int>;
    using Vec3F = Vec3X<float>;
} // namespace rlcpp

#endif // RAYLIB_CPP_VEC3X_HPP
