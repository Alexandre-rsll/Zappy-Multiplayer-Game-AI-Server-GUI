/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Trantorian
*/

#ifndef ZAPPY_TRANTORIAN_HPP
#define ZAPPY_TRANTORIAN_HPP

#define INIT_LIFES_STACK 10
#define SAME_TILE 0
#define FRONT_TILE 1
#define FRONT_RIGHT_TILE 2
#define RIGHT_TILE 3
#define BACK_RIGHT_TILE 4
#define BACK_TILE 5
#define BACK_LEFT_TILE 6
#define LEFT_TILE 7
#define FRONT_LEFT_TILE 8

#include <chrono>
#include <cstddef>
#include <iostream>
#include <map>
#include <memory>
#include <optional>
#include <random>
#include <sstream>

#include "Resources.hpp"

enum DIRECTION {
    UP,
    DOWN,
    LEFT,
    RIGHT,
};

struct Vec2d {
    int x;
    int y;
};

class World;

class Trantorian {
public:
    Trantorian(const std::string &team, int width, int height, int x, int y);
    ~Trantorian() = default;

    std::size_t getLife() const;
    std::string &getTeam() const;

    void checkLife(int f);
    bool eatFood();

    void move(int width, int height, std::optional<DIRECTION> direction);
    void turnLeft();
    void turnRight();

    std::string &look(const World &world);

    int getX() const;
    int getY() const;
    std::size_t getLvl() const;

    static std::string &contentToString(const World &world, int x, int y);

    Vec2d getForward() const;
    Vec2d getSide() const;

    int calculAfectedTile(int emitterX, int emitterY, int mapWidth,
                          int mapHeight) const;
    static int getAffectedTile(int projForward, int projSide);

    void setIsFrozen(bool isFrozen);
    void setLvl(int lvl);

    bool take(World &world, ResourceType object);
    bool set(World &world, ResourceType object);

    static bool eject(World &world);

private:
    const std::string &_team;
    int _x;
    int _y;
    std::size_t _lvl;
    std::size_t _life;
    std::chrono::system_clock::time_point _lastLifeUpdate;
    DIRECTION _direction;
    bool _isFrozen;
    std::map<ResourceType, std::size_t> _resources;
};

#endif // ZAPPY_TRANTORIAN_HPP
