/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Map
*/

#ifndef ZAPPY_MAP_HPP
#define ZAPPY_MAP_HPP

#include <chrono>

#include "Resources.hpp"

#include <map>
#include <vector>
#include <random>

struct Tile;

struct Tile {
    std::map<ResourceType, std::size_t> resources;
    //std::vector<Terran> terrans;
};

class Map {
public:
    Map(int width, int height);
    ~Map() = default;

    void generateResources();
    Tile getTile(std::size_t x, std::size_t y);
    void clearResource();
    void checkTime(int f);

private:
    int _width;
    int _height;
    std::vector<Tile> _map;
    std::chrono::system_clock::time_point _lastSpawn;

};

#endif //ZAPPY_MAP_HPP
