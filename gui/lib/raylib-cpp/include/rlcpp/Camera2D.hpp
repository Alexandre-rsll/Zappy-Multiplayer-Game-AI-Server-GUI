/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Camera2D
*/

#ifndef RAYLIB_CPP_CAMERA2D_HPP
#define RAYLIB_CPP_CAMERA2D_HPP

#include "Vec2X.hpp"

namespace rlcpp {
    typedef struct Camera2D {
        Vec2F offset;
        Vec2F target;
        float rotation;
        float zoom;
    } Camera2D;
} // namespace rlcpp

#endif // RAYLIB_CPP_CAMERA2D_HPP
