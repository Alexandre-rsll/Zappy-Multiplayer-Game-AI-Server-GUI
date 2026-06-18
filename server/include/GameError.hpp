/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Error
*/

#ifndef ZAPPY_ERROR_HPP
#define ZAPPY_ERROR_HPP

#include <exception>
#include <iostream>

class GameError : public std::exception {
public:
    GameError(std::string msg);
    [[nodiscard]] const char *what() const noexcept override;

private:
    std::string _message;
};


#endif //ZAPPY_ERROR_HPP
