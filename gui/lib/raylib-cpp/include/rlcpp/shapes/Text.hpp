/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Text
*/

#ifndef ZAPPY_TEXT_HPP
    #define ZAPPY_TEXT_HPP

    #include <string>
    #include <optional>
    #include <functional>

    #include "rlcpp/Font.hpp"
    #include "rlcpp/shapes/IShape.hpp"


namespace rlcpp {
    class Text : public IShape {
    public:
        explicit Text();
        explicit Text(std::string text);
        explicit Text(std::string text, Font &font);

        ~Text();

        void setText(std::string text);
        [[nodiscard]]
        const std::string &getText() const;

        void removeFont();
        void setFont(Font &font);
        [[nodiscard]]
        const Font &getFont() const;
        [[nodiscard]]
        bool hasFont() const;

        [[nodiscard]]
        Vec2F getPosition() const;
        void setPosition(const Vec2F &position);

        [[nodiscard]]
        Vec2F getOrigin() const;
        void setOrigin(const Vec2F &origin);

        [[nodiscard]]
        float getRotation() const;
        void setRotation(float rotation);

        [[nodiscard]]
        float getFontSize() const;
        void setFontSize(float fontSize);

        [[nodiscard]]
        float getSpacing() const;
        void setSpacing(float spacing);

        [[nodiscard]]
        Color getTint() const;
        void setTint(Color tint);

        void drawWith(Renderer &renderer) const override;

    private:
        struct FontRef {
            Font &ref;
        };

        std::string _text;
        Vec2F _position = {0, 0};
        Vec2F _origin = {0, 0};
        float _rotation = 0.0f;
        float _fontSize = 0.0f;
        float _spacing = 0.0f;
        Color _tint = {255, 255, 255, 255};
        std::optional<std::reference_wrapper<Font>> _font = std::nullopt;
    };

}

#endif //ZAPPY_TEXT_HPP
