/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Map
*/

#ifndef ZAPPY_MAP_HPP
#define ZAPPY_MAP_HPP

#include <chrono>
#include <map>
#include <memory>
#include <vector>
#include <random>
#include <algorithm>
#include <sstream>

#include "Resources.hpp"
#include "Trantorian.hpp"

struct Egg {
    std::string team;
    int x;
    int y;
};

struct Tile {
    std::map<ResourceType, std::size_t> resources;
    std::vector<std::shared_ptr<Trantorian>> trantorian;
    std::vector<std::shared_ptr<Egg>> eggs;
};

struct Ritual {
    std::chrono::system_clock::time_point start;
    std::vector<std::shared_ptr<Trantorian>> trantorians;
    int x;
    int y;
};

class World {
public:
    World(int width, int height, std::vector<std::string> teams, int initSlot);
    ~World() = default;

    void generateResources();
    void clearResource();
    Tile &getTile(int x, int y);

    void addTrantorianToTile(std::shared_ptr<Trantorian> trantorian, int x, int y);
    void spawnEggs(const std::string &team);
    void moveTrantorian(std::shared_ptr<Trantorian> trantorian, std::optional<DIRECTION> direction);
    std::shared_ptr<Egg> chooseEgg(const std::string &team);
    std::shared_ptr<Trantorian> hatchEgg(const std::string &team);

    void checkTime(int f);

    int getWidth() const;
    int getHeight() const;

    std::vector<Tile> &getTiles() const;
    std::size_t getTileSize(int x, int y) const;

    void broadcast(std::shared_ptr<Trantorian> emitter);

    void ritual(std::shared_ptr<Trantorian> trantorian);
    void checkRituals(int f);
    void finishRituals(const Ritual &ritual);

    bool isEnoughTrantorian(std::shared_ptr<Trantorian> trantorianEmitter);
    bool isEnoughResources(std::shared_ptr<Trantorian> trantorianEmitter);

    void checkLives(int f);

    void fork(const std::shared_ptr<Trantorian> &trantorian);
    int connectNbr(const std::string &team);

    bool victoryCondition(const std::string &team);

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
    int _width;
    int _height;
    std::vector<Tile> _map;
    std::chrono::system_clock::time_point _lastSpawn;
    std::vector<Ritual> _rituals;
    std::map<std::string, std::size_t> _teams;

};

#endif //ZAPPY_MAP_HPP
