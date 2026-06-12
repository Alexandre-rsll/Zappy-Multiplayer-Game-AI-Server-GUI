/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Map
*/

#include "../include/Map.hpp"



Map::Map(int width, int height) :
    _width(width),
    _height(height),
    _map(width * height)
{
    _lastSpawn = std::chrono::system_clock::now();
}

void Map::generateResources() {
    clearResource();
    std::random_device pos;
    std::mt19937 rng(pos());
    std::uniform_int_distribution<std::mt19937::result_type> dist(0, (_width * _height) - 1);

    for (size_t i = 0; i < RESOURCE_COUNT; ++i) {
        for (size_t j = 0; j < (_width * _height * DENSITIES[i]); j++) {
            _map[dist(rng)].resources[static_cast<ResourceType>(i)]++;
        }
    }
}


Tile Map::getTile(std::size_t x, std::size_t y) {
    return _map[y * _width + x];
}

void Map::clearResource() {
    for (auto& tile : _map) {
        tile.resources.clear();
    }
}

void Map::checkTime(int f) {
    auto now = std::chrono::high_resolution_clock::now();

    if (std::chrono::duration_cast<std::chrono::duration<double>>(now - _lastSpawn).count() >= 20/f) {
        generateResources();
        _lastSpawn = std::chrono::high_resolution_clock::now();
    }
}
