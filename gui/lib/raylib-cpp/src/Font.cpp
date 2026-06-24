/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Font
*/

#include <vector>

#include "internal/FontImpl.hpp"

namespace rlcpp {
    Font::Font() : _impl(std::make_unique<Impl>(GetFontDefault()))
    {}

    Font::Font(const std::string &fileName)
        : _impl(std::make_unique<Impl>(LoadFont(fileName.c_str())))
    {
        _assertValid();
    }

    Font::Font(const std::string &fileName, int fontSize,
               const std::vector<int> &codepoints)
        : _impl(std::make_unique<Impl>(LoadFontEx(fileName.c_str(), fontSize,
                                                  codepoints.data(),
                                                  codepoints.size())))
    {
        _assertValid();
    }

    Font::~Font()
    {
        if (_impl) {
            UnloadFont(_impl->_font);
        }
    }

    void Font::_assertValid() const
    {
        if (_impl && !IsFontValid(_impl->_font)) {
            throw FontRLCPPException("The loaded font is invalid.");
        }
    }
} // namespace rlcpp
