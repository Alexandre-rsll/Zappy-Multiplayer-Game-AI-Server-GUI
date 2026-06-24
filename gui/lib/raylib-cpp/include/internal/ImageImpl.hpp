/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** ImageImpl
*/

#ifndef ZAPPY_IMAGEIMPL_HPP
#define ZAPPY_IMAGEIMPL_HPP

#include "raylib.h"
#include "rlcpp/Image.hpp"

namespace rlcpp {

    struct Image::Impl {
        ::Image image;
    };

} // namespace rlcpp

#endif // ZAPPY_IMAGEIMPL_HPP
