/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Text
*/

#include "rlcpp/shapes/Text.hpp"

#include "rlcpp/Renderer.hpp"

namespace rlcpp {
    const Font &Text::getFont() const
    {
        return _font.value();
    }

    const std::string &Text::getText() const
    {
        return _text;
    }

    bool Text::hasFont() const
    {
        return _font.has_value();
    }

    void Text::removeFont()
    {
        _font = std::nullopt;
    }

    void Text::setFont(Font &font)
    {
        _font = std::ref(font);
    }

    void Text::setText(std::string text)
    {
        _text = std::move(text);
    }

    Text::Text() = default;

    Text::Text(std::string text) : _text(std::move(text))
    {}

    Text::Text(std::string text, Font &font)
        : _text(std::move(text)), _font(std::ref(font))
    {}

    Text::~Text() = default;

    float Text::getFontSize() const
    {
        return _fontSize;
    }

    Vec2F Text::getOrigin() const
    {
        return _origin;
    }

    Vec2F Text::getPosition() const
    {
        return _position;
    }

    float Text::getRotation() const
    {
        return _rotation;
    }

    float Text::getSpacing() const
    {
        return _spacing;
    }

    Color Text::getTint() const
    {
        return _tint;
    }

    void Text::setFontSize(const float fontSize)
    {
        _fontSize = fontSize;
    }

    void Text::setOrigin(const Vec2F &origin)
    {
        _origin = origin;
    }

    void Text::setPosition(const Vec2F &position)
    {
        _position = position;
    }

    void Text::setRotation(const float rotation)
    {
        _rotation = rotation;
    }

    void Text::setSpacing(const float spacing)
    {
        _spacing = spacing;
    }

    void Text::setTint(const Color tint)
    {
        _tint = tint;
    }

    void Text::drawWith(Renderer &renderer) const
    {
        renderer.drawText(*this);
    }
} // namespace rlcpp
