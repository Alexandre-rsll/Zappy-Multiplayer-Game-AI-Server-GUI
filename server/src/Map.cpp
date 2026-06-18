/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Map
*/

#include "../include/Map.hpp"

#include "../include/GameError.hpp"


Map::Map(int width, int height) : _width(width),
                                  _height(height),
                                  _map(width * height)
{
    if (width <= 0 || height <= 0)
        throw GameError("width and height must be positive");
    _lastSpawn = std::chrono::system_clock::now();
}

void Map::generateResources()
{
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

Tile &Map::getTile(int x, int y)
{
    if (x >= _width || y >= _height)
        throw GameError("coordinates out of bounds");
    return _map[y * _width + x];
}

void Map::addTrantorianToTile(std::shared_ptr<Trantorian> trantorian, int x, int y)
{
    _map[y * _width + x].trantorian.push_back(trantorian);
}

void Map::clearResource()
{
    for (auto &tile: _map) {
        tile.resources.clear();
    }
}

std::shared_ptr<Trantorian> Map::spawnTrantorian(const std::string &team)
{
    if (team.empty())
        throw GameError("team name cannot be empty");

    std::shared_ptr<Trantorian> trantorian = std::make_shared<Trantorian>(team, _width, _height);

    _map[trantorian->getY() * _width + trantorian->getX()].trantorian.push_back(trantorian);
    return trantorian;
}

void Map::moveTrantorian(std::shared_ptr<Trantorian> trantorian, DIRECTION direction)
{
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

void Map::checkTime(int f)
{
    auto now = std::chrono::high_resolution_clock::now();

    if (std::chrono::duration_cast<std::chrono::duration<double> >(now - _lastSpawn).count() >= 20 / static_cast<double>
        (f)) {
        generateResources();
        _lastSpawn = std::chrono::high_resolution_clock::now();
    }
}

int Map::getWidth() const
{
    return _width;
}

int Map::getHeight() const
{
    return _height;
}

std::vector<Tile> &Map::getTiles() const
{
    return const_cast<std::vector<Tile> &>(_map);
}

std::size_t Map::getTileSize(int x, int y) const
{
    return _map[y * _width + x].resources.size() + _map[y * _width + x].trantorian.size();
}

void Map::broadcast(std::shared_ptr<Trantorian> emitter)
{
    for (const auto &tile: _map) {
        for (const auto &trantorian: tile.trantorian) {
            int direction = trantorian->calculAfectedTile(emitter->getX(), emitter->getY(), _width, _height);
            std::cout << direction << std::endl;
        }
    }
}

void Map::ritual(std::shared_ptr<Trantorian> trantorianEmitter)
{
    if (!trantorianEmitter)
        throw GameError("trantorian emitter is null");

    Tile &tile = _map[trantorianEmitter->getY() * _width + trantorianEmitter->getX()];

    if (isEnoughTrantorian(trantorianEmitter) && isEnoughResources(trantorianEmitter)) {
        Ritual ritual{};

        ritual.start = std::chrono::high_resolution_clock::now();
        ritual.x = trantorianEmitter->getX();
        ritual.y = trantorianEmitter->getY();
        for (const auto &trantorian: tile.trantorian) {
            if (trantorian->getLvl() == trantorianEmitter->getLvl()) {
                ritual.trantorians.push_back(trantorian);
                trantorian->setIsFrozen(true);
            }
        }
        _rituals.push_back(ritual);
    }
}

void Map::checkRituals(int f)
{
    const auto &now = std::chrono::high_resolution_clock::now();

    for (const auto &ritual : _rituals) {
        if (std::chrono::duration_cast<std::chrono::duration<double>>(now - ritual.start).count() >=
            300.0 / static_cast<double> (f)) {
            finishRituals(ritual);
        }
    }
    _rituals.erase(std::remove_if(_rituals.begin(), _rituals.end(), [&](Ritual &r) {
                return std::chrono::duration_cast<std::chrono::duration<double> >(now - r.start).count() >=
                    300.0 / static_cast<double> (f);
            }), _rituals.end());
}

void Map::finishRituals(const Ritual &ritual)
{
    if (isEnoughTrantorian(ritual.trantorians[0]) && isEnoughResources(ritual.trantorians[0])) {
        for (const auto &trantorian : ritual.trantorians) {
            trantorian->setLvl(trantorian->getLvl() + 1);
            trantorian->setIsFrozen(false);
        }
        Tile &tile = _map[ritual.y * _width + ritual.x];
        for (std::size_t i = 0; i < RESOURCE_COUNT; i++) {
            tile.resources[static_cast<ResourceType>(i)] -= ELEVATION_TABLE[ritual.trantorians[0]->getLvl() - 2].resources[i];
        }
    } else {
        for (const auto &trantorian : ritual.trantorians) {
            trantorian->setIsFrozen(false);
        }
    }
}

bool Map::isEnoughTrantorian(std::shared_ptr<Trantorian> trantorianEmitter)
{
    int nbPlayers = 0;
    Tile &tile = _map[trantorianEmitter->getY() * _width + trantorianEmitter->getX()];

    for (const auto &trantorian: tile.trantorian) {
        if (trantorian->getLvl() == trantorianEmitter->getLvl()) {
            nbPlayers++;
        }
    }
    if (nbPlayers >= ELEVATION_TABLE[trantorianEmitter->getLvl() - 1].players) {
        return true;
    }
    return false;
}

bool Map::isEnoughResources(std::shared_ptr<Trantorian> trantorianEmitter)
{
    Tile &tile = _map[trantorianEmitter->getY() * _width + trantorianEmitter->getX()];

    for (std::size_t i = 0; i < RESOURCE_COUNT; i++) {
        int required = ELEVATION_TABLE[trantorianEmitter->getLvl() - 1].resources[i];
        int nbOnTile = tile.resources[static_cast<ResourceType>(i)];

        if (nbOnTile < required) {
            return false;
        }
    }
    return true;
}

void Map::checkLives(int f)
{
    for (auto &tile: _map) {
        for (auto &trantorian: tile.trantorian) {
            trantorian->checkLife(f);
            tile.trantorian.erase(std::remove_if(tile.trantorian.begin(), tile.trantorian.end(),
                [](const std::shared_ptr<Trantorian> &t) {
                    return t->getLife() == 0;
            }), tile.trantorian.end());
        }
    }
}
