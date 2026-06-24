/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Image
*/

#include <string>

#include "internal/ImageImpl.hpp"
#include "internal/RaylibMappingUtil.hpp"

namespace rlcpp {
    Image::Image(const std::string &path)
    {
        const ::Image raw = LoadImage(path.c_str());

        if (!IsImageValid(raw)) {
            throw ImageRLCPPException("Invalid image at path '" + path + "'.");
        }

        _impl = std::make_unique<Impl>(raw);
    }

    Image::Image(const int width, const int height, const Color color)
    {
        const ::Image raw =
            GenImageColor(width, height, RaylibMappingUtil::mapToRaylib(color));

        if (!IsImageValid(raw)) {
            throw ImageRLCPPException("Impossible to generate image.");
        }

        _impl = std::make_unique<Impl>(raw);
    }

    Image::~Image()
    {
        UnloadImage(_impl->image);
    }

    void Image::exportTo(const std::string &path) const
    {
        if (!ExportImage(_impl->image, path.c_str())) {
            throw ImageRLCPPException("Impossible to export image at path '" +
                                      path + "'.");
        }
    }

    void Image::flipVertical()
    {
        ImageFlipVertical(&_impl->image);
    }

    void Image::flipHorizontal()
    {
        ImageFlipHorizontal(&_impl->image);
    }

    void Image::resize(const Vec2I size)
    {
        ImageResize(&_impl->image, size.x, size.y);
    }
} // namespace rlcpp
