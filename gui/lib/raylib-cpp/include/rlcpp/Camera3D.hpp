/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Camera3D
*/

#ifndef RAYLIB_CPP_CAMERA3D_HPP
    #define RAYLIB_CPP_CAMERA3D_HPP

    #include "rlcpp/Vec3X.hpp"

namespace rlcpp {
    typedef struct Camera3D {
        Vec3F position;
        Vec3F target;
        Vec3F up;
        float fovy;
        int projection;
    } Camera3D;
}

#endif //RAYLIB_CPP_CAMERA3D_HPP
