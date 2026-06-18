/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Error
*/

#include "../include/GameError.hpp"

GameError::GameError(std::string msg) : _message(std::move(msg)) {}

const char *GameError::what() const noexcept
{
    return _message.c_str();
}