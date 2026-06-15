/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Trantorian
*/

#ifndef ZAPPY_TRANTORIAN_HPP
#define ZAPPY_TRANTORIAN_HPP

#include <chrono>
#include <cstddef>
#include <iostream>
#include <map>
#include <random>

#include "Map.hpp"
#include "Resources.hpp"

enum DIRECTION {
    UP,
    DOWN,
    LEFT,
    RIGHT,
};

class Trantorian {
public:
    Trantorian(std::string team, int width, int height);
    ~Trantorian() = default;

    std::size_t getLife() const;
    std::string getTeam() const;

    void checkLife(int f);
    void move(int width, int height, DIRECTION direction);
    std::string look(const Map &map);

    int getX() const;
    int getY() const;

private:
    std::string _team;
    int _x;
    int _y;
    std::size_t _lvl;
    std::size_t _life;
    std::chrono::system_clock::time_point _lastLifeUpdate;
    DIRECTION _direction;
    std::map<ResourceType, std::size_t> _inventory;

};

#endif //ZAPPY_TRANTORIAN_HPP
