/*
** EPITECH PROJECT, 2026
** liblogger
** File description:
** Color
*/

#include "logger/Color.hpp"

namespace logger {
    const Color Color::Red = Color(0xD10000);
    const Color Color::Green = Color(0x1CE31C);
    const Color Color::Blue = Color(0x1C58E3);
    const Color Color::Black = Color(0x000000);
    const Color Color::White = Color(0xFFFFFF);
    const Color Color::Yellow = Color(0xFCFF2E);
    const Color Color::Orange = Color(0xF56A00);
    const Color Color::Cyan = Color(0x00FFFF);
    const Color Color::Magenta = Color(0xFF00FF);
    const Color Color::Grey = Color(0x9C9C9C);
    const Color Color::Reset = Color();

    std::ostream& operator<<(std::ostream& os, const Color& color)
    {
        if (color.isReset()) {
            return os << "\033[0m";
        }
        return os << "\033[38;2;" << static_cast<int>(color.getR()) << ';'
                  << static_cast<int>(color.getG()) << ';'
                  << static_cast<int>(color.getB()) << "m";
    }
} // namespace logger
