/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Trantorian
*/

#include "../include/Trantorian.hpp"


Trantorian::Trantorian(std::string team, int width, int height) : _team(team), _lvl(1), _life(10) {
    _lastLifeUpdate = std::chrono::system_clock::now();
    std::random_device pos;
    std::mt19937 rng(pos());
    std::uniform_int_distribution<std::mt19937::result_type> dist(0, 3);
    _direction = static_cast<DIRECTION>(dist(rng));

    std::uniform_int_distribution<std::mt19937::result_type> distX(0, width - 1);
    std::uniform_int_distribution<std::mt19937::result_type> distY(0, height - 1);
    _x = distX(rng);
    _y = distY(rng);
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

void Trantorian::move(const int width, const int height, DIRECTION direction) {
    _direction = direction;
    if (_direction == UP) {
        _y += 1;
        if (_y >= height)
            _y = 0;
    }
    if (_direction == DOWN) {
        _y -= 1;
        if (_y < 0)
            _y = height - 1;
    }
    if (_direction == LEFT) {
        _x -= 1;
        if (_x < 0)
            _x = width - 1;
    }
    if (_direction == RIGHT) {
        _x += 1;
        if (_x >= width)
            _x = width;
    }
}

int Trantorian::getX() const {
    return _x;
}

int Trantorian::getY() const {
    return _y;
}
