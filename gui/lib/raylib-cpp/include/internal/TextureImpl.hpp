/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** TextureImpl
*/

#ifndef ZAPPY_TEXTUREIMPL_HPP
#define ZAPPY_TEXTUREIMPL_HPP

#include "raylib.h"
#include "rlcpp/Texture.hpp"

namespace rlcpp {

    struct Texture::Impl {
        ::Texture2D texture;
    };
} // namespace rlcpp

#endif // ZAPPY_TEXTUREIMPL_HPP
