/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Trantorian
*/

#include "../include/Trantorian.hpp"


Trantorian::Trantorian(std::string team, int x, int y) : _team(team), _x(x), _y(y), _lvl(1), _life(10) {
    _lastLifeUpdate = std::chrono::system_clock::now();
    std::random_device pos;
    std::mt19937 rng(pos());
    std::uniform_int_distribution<std::mt19937::result_type> dist(0, 3);
    _direction = static_cast<DIRECTION>(dist(rng));
}

std::size_t Trantorian::getLife() const {
    return _life;
}

std::string Trantorian::getTeam() const {
    return _team;
}

void Trantorian::checkLife(int f) {
    auto now = std::chrono::high_resolution_clock::now();

    if (std::chrono::duration_cast<std::chrono::duration<double>>(now - _lastLifeUpdate).count() >= 1/f ) {
        --_life;
        _lastLifeUpdate = std::chrono::high_resolution_clock::now();
    }
}
