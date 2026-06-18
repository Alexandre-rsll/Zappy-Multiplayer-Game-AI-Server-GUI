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

#include "Resources.hpp"
#include "Trantorian.hpp"

struct Tile {
    std::map<ResourceType, std::size_t> resources;
    std::vector<std::shared_ptr<Trantorian>> trantorian;
};

struct Ritual {
    std::chrono::system_clock::time_point start;
    std::vector<std::shared_ptr<Trantorian>> trantorians;
    int x;
    int y;
};

class Map {
public:
    Map(int width, int height);
    ~Map() = default;

    void generateResources();
    void clearResource();
    Tile &getTile(std::size_t x, std::size_t y);

    void addTrantorianToTile(std::shared_ptr<Trantorian> trantorian, int x, int y);
    std::shared_ptr<Trantorian> spawnTrantorian(const std::string &team);
    void moveTrantorian(std::shared_ptr<Trantorian> trantorian, DIRECTION direction);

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

private:
    int _width;
    int _height;
    std::vector<Tile> _map;
    std::chrono::system_clock::time_point _lastSpawn;
    std::vector<Ritual> _rituals;

};

#endif //ZAPPY_MAP_HPP
