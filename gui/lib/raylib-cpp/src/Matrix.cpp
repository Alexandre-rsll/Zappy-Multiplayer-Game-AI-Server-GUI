/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Matrix
*/

#include "raymath.h"
#include "internal/MatrixImpl.hpp"

namespace rlcpp {
    Matrix::Matrix() : _impl(std::make_unique<Impl>(MatrixIdentity()))
    {}
    Matrix::~Matrix() = default;
} // namespace rlcpp
