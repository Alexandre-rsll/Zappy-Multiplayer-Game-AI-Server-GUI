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
    Trantorian(std::string team, int width, int height, int x, int y);
    ~Trantorian() = default;

    std::size_t getLife() const;
    std::string getTeam() const;

    void checkLife(int f);
    bool eatFood();

    void move(int width, int height, std::optional<DIRECTION> direction);
    void turnLeft();
    void turnRight();

    std::string look(const World &map);

    int getX() const;
    int getY() const;
    int getLvl() const;

    std::string contentToString(const World &map, int x, int y);

    Vec2d getForward() const;
    Vec2d getSide() const;

    int calculAfectedTile(int emitterX, int emitterY, int mapWidth, int mapHeight);
    int getAffectedTile(int projForward, int projSide) const;

    void setIsFrozen(bool isFrozen);
    void setLvl(int lvl);

    bool take(World &map, ResourceType object);
    bool set(World &map, ResourceType object);

    bool eject(World &map);

    class GameException : public std::exception {
    public:
        explicit GameException(const std::string &msg) : _message(msg)
        {}
        explicit GameException(const std::string &msg,
                                     const std::exception &reason)
            : _message(msg)
        {
            std::stringstream buf;

            buf << msg << std::endl << "Because:" << std::endl << reason.what();
            _message = buf.str();
        }

        [[nodiscard]] const char *what() const noexcept override
        {
            return _message.c_str();
        }

    private:
        std::string _message;
    };


private:
    std::string _team;
    int _x;
    int _y;
    std::size_t _lvl;
    std::size_t _life;
    std::chrono::system_clock::time_point _lastLifeUpdate;
    DIRECTION _direction;
    bool _isFrozen;
    std::map<ResourceType, std::size_t> _resources;

};

#endif //ZAPPY_TRANTORIAN_HPP
