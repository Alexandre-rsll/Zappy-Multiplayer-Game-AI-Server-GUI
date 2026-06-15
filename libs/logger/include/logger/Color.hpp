/*
** EPITECH PROJECT, 2026
** liblogger
** File description:
** Color
*/

#ifndef LIBLOGGER_COLOR_HPP
#define LIBLOGGER_COLOR_HPP

#include <cstdint>
#include <ostream>

namespace logger {
    class Color {
    public:
        explicit Color(const std::uint8_t r, const std::uint8_t g,
                       const std::uint8_t b)
            : _r(r), _g(g), _b(b), _isReset(false)
        {}

        explicit Color() : _r(0), _g(0), _b(0), _isReset(true)
        {}

        explicit Color(const std::uint32_t hex) : _isReset(false)
        {
            _r = (hex >> 16) & 0xFF;
            _g = (hex >> 8) & 0xFF;
            _b = (hex >> 0) & 0xFF;
        }

        [[nodiscard]] std::uint8_t getR() const
        {
            return _r;
        }
        [[nodiscard]] std::uint8_t getG() const
        {
            return _g;
        }
        [[nodiscard]] std::uint8_t getB() const
        {
            return _b;
        }
        [[nodiscard]] bool isReset() const
        {
            return _isReset;
        }

        void setR(const std::uint8_t r)
        {
            _r = r;
        }
        void setG(const std::uint8_t g)
        {
            _g = g;
        }
        void setB(const std::uint8_t b)
        {
            _b = b;
        }
        void setIsReset(const bool isReset)
        {
            _isReset = isReset;
        }

        static const Color Red;
        static const Color Green;
        static const Color Blue;
        static const Color Black;
        static const Color White;
        static const Color Yellow;
        static const Color Orange;
        static const Color Cyan;
        static const Color Magenta;
        static const Color Grey;
        static const Color Reset;

    private:
        std::uint8_t _r;
        std::uint8_t _g;
        std::uint8_t _b;
        bool _isReset;
    };

    std::ostream& operator<<(std::ostream& os, const Color& color);
} // namespace logger

#endif // LIBLOGGER_COLOR_HPP
