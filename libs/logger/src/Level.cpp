/*
** EPITECH PROJECT, 2026
** liblogger
** File description:
** Level
*/

#include "logger/Level.hpp"

namespace logger {

    const Level Level::debug = Level("DEBUG", 0, Color::Green);
    const Level Level::info = Level("INFO", 10, Color::Grey);
    const Level Level::warning = Level("WARN", 20, Color::Orange);
    const Level Level::error = Level("ERROR", 30, Color::Red);

    const Level &Level::defaultLevel =
        #ifdef DEBUG
            Level::debug;
        #else //DEBUG
            Level::info;
        #endif //DEBUG



}