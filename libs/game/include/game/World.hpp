/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Map
*/

#ifndef ZAPPY_MAP_HPP
#define ZAPPY_MAP_HPP

#define INCANTATION_TIME 300.0
#define RESOURCE_SPAWN_INTERVAL 20.0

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
    std::size_t x;
    std::size_t y;
};

struct Tile {
    std::map<ResourceType, std::size_t> resources;
    std::vector<std::shared_ptr<Trantorian>> trantorian;
    std::vector<std::shared_ptr<Egg>> eggs;
};

struct Ritual {
    std::chrono::system_clock::time_point start;
    std::vector<std::shared_ptr<Trantorian>> trantorians;
    std::size_t x;
    std::size_t y;
};

class World {
public:
    World(std::size_t width, std::size_t height,
          const std::vector<std::string> &teams, std::size_t initSlot);
    ~World() = default;

    void generateResources();
    void clearResource();
    Tile &getTile(std::size_t x, std::size_t y);

    void addTrantorianToTile(std::shared_ptr<Trantorian> &trantorian,
                             std::size_t x, std::size_t y);
    void spawnEggs(const std::string &team);
    void moveTrantorian(std::shared_ptr<Trantorian> trantorian,
                        std::optional<DIRECTION> direction);
    std::shared_ptr<Egg> chooseEgg(const std::string &team);
    std::shared_ptr<Trantorian> hatchEgg(const std::string &team);

    void checkTime(int f);

    std::size_t getWidth() const;
    std::size_t getHeight() const;

    const std::vector<Tile> &getTiles() const;
    std::size_t getTileSize(std::size_t x, std::size_t y) const;

    void broadcast(std::shared_ptr<Trantorian> &emitter);

    void ritual(std::shared_ptr<Trantorian> &trantorian);
    void checkRituals(int f);
    void finishRituals(const Ritual &ritual);

    bool
    isEnoughTrantorian(const std::shared_ptr<Trantorian> &trantorianEmitter);
    bool
    isEnoughResources(const std::shared_ptr<Trantorian> &trantorianEmitter);

    void checkLives(int f);

    void fork(const std::shared_ptr<Trantorian> &trantorian);
    std::size_t connectNbr(const std::string &team);

    bool victoryCondition(const std::string &team);

private:
    std::size_t _width;
    std::size_t _height;
    std::vector<Tile> _map;
    std::chrono::system_clock::time_point _lastSpawn;
    std::vector<Ritual> _rituals;
    std::map<std::string, std::size_t> _teams;
};

#endif // ZAPPY_MAP_HPP
