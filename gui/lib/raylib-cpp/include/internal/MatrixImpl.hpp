/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** MatrixImpl
*/

#ifndef ZAPPY_MATRIXIMPL_HPP
#define ZAPPY_MATRIXIMPL_HPP

#include "raymath.h"
#include "rlcpp/Matrix.hpp"

namespace rlcpp {

    struct Matrix::Impl {
        ::Matrix image;
    };

} // namespace rlcpp

#endif // ZAPPY_MATRIXIMPL_HPP
