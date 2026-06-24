/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** FontImpl
*/

#ifndef ZAPPY_FONTIMPL_HPP
#define ZAPPY_FONTIMPL_HPP

#include "raylib.h"
#include "rlcpp/Font.hpp"

namespace rlcpp {

    struct Font::Impl {
        ::Font _font;
    };
} // namespace rlcpp

#endif // ZAPPY_FONTIMPL_HPP
