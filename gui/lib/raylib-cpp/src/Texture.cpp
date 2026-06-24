/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Texture
*/

#include "internal/TextureImpl.hpp"

namespace rlcpp {

    Texture::Texture(const std::string &path) : _id(0), _size({0, 0})
    {
        ::Texture2D tex = LoadTexture(path.c_str());

        if (!IsTextureValid(tex)) {
            throw TextureRLCPPException("Invalid texture at path '" + path +
                                        "'.");
        }
        _impl = std::make_unique<Impl>(tex);
        _id = tex.id;
        _size = Vec2I{tex.width, tex.height};
    }

    Texture::~Texture()
    {
        release();
    }

    Texture::Texture(Texture &&other) noexcept
        : _id(other._id), _size(other._size), _impl(std::move(other._impl))
    {
        other._id = 0;
        other._impl = nullptr;
    }

    Texture &Texture::operator=(Texture &&other) noexcept
    {
        if (this != &other) {
            release();
            _id = other._id;
            _size = other._size;
            _impl = std::move(other._impl);
            other._id = 0;
            other._impl = nullptr;
        }
        return *this;
    }

    void Texture::release()
    {
        if (_impl) {
            UnloadTexture(_impl->texture);
            _id = 0;
            _impl = nullptr;
        }
    }
} // namespace rlcpp
