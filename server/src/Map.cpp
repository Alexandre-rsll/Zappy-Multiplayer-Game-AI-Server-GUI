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

Tile &Map::getTile(std::size_t x, std::size_t y) {
    return _map[y * _width + x];
}

void Map::addTrantorianToTile(std::shared_ptr<Trantorian> trantorian, int x, int y) {
    _map[y * _width + x].trantorian.push_back(trantorian);
}

void Map::clearResource() {
    for (auto& tile : _map) {
        tile.resources.clear();
    }
}

std::shared_ptr<Trantorian> Map::spawnTrantorian(const std::string &team) {
    std::shared_ptr<Trantorian> trantorian = std::make_shared<Trantorian>(team, _width, _height);

    _map[trantorian->getY() * _width + trantorian->getX()].trantorian.push_back(trantorian);
    return trantorian;
}

void Map::moveTrantorian(std::shared_ptr<Trantorian> trantorian, DIRECTION direction) {
    int prevX = trantorian->getX();
    int prevY = trantorian->getY();
    trantorian->move(_width, _height, direction);
    auto &oldTile = _map[prevY * _width + prevX].trantorian;
    oldTile.erase(std::remove_if(oldTile.begin(), oldTile.end(),
        [&trantorian](const std::shared_ptr<Trantorian> &t) {
            return t == trantorian;
        }), oldTile.end());
    _map[trantorian->getY() * _width + trantorian->getX()].trantorian.push_back(trantorian);
}

void Map::checkTime(int f) {
    auto now = std::chrono::high_resolution_clock::now();

    if (std::chrono::duration_cast<std::chrono::duration<double>>(now - _lastSpawn).count() >= 20 / static_cast<double> (f)) {
        generateResources();
        _lastSpawn = std::chrono::high_resolution_clock::now();
    }
}

int Map::getWidth() const {
    return _width;
}

int Map::getHeight() const {
    return _height;
}

std::vector<Tile> &Map::getTiles() const {
    return const_cast<std::vector<Tile> &>(_map);
}

std::size_t Map::getTileSize(int x, int y) const {
    return _map[y * _width + x].resources.size() + _map[y * _width + x].trantorian.size();
}

void Map::broadcast(std::shared_ptr<Trantorian> emitter) {
    for (const auto &tile: _map) {
        for (const auto &trantorian : tile.trantorian) {
            int direction = trantorian->calculAfectedTile(emitter->getX(), emitter->getY(), _width, _height);
            std::cout << direction << std::endl;
        }
    }
}
