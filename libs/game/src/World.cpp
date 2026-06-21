/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Map
*/

#include "game/World.hpp"
#include "game/GameException.hpp"

World::World(std::size_t width, std::size_t height,
             const std::vector<std::string> &teams, std::size_t initSlot)
    : _width(width), _height(height), _map(width * height)
{
    if (width <= 0 || height <= 0) {
        throw GameException("width and height must be positive");
    }
    for (const auto &team : teams) {
        _teams.insert({team, initSlot});
        spawnEggs(team);
    }
    _lastSpawn = std::chrono::system_clock::now();
}

void World::generateResources()
{
    clearResource();
    std::random_device pos;
    std::mt19937 rng(pos());
    std::uniform_int_distribution<std::mt19937::result_type> dist(
        0, (_width * _height) - 1);

    for (std::size_t i = 0; i < RESOURCE_COUNT; ++i) {
        for (std::size_t j = 0;
             j < static_cast<std::size_t>(static_cast<float>(_width) *
                                          static_cast<float>(_height) *
                                          DENSITIES.at(i));
             j++) {
            _map[dist(rng)].resources[static_cast<ResourceType>(i)]++;
        }
    }
}

Tile &World::getTile(std::size_t x, std::size_t y)
{
    if (x >= _width || y >= _height) {
        throw GameException("coordinates out of bounds");
    }
    return _map[y * _width + x];
}

void World::addTrantorianToTile(std::shared_ptr<Trantorian> &trantorian,
                                std::size_t x, std::size_t y)
{
    _map[y * _width + x].trantorian.push_back(trantorian);
}

void World::clearResource()
{
    for (auto &tile : _map) {
        tile.resources.clear();
    }
}

void World::spawnEggs(const std::string &team)
{
    if (team.empty()) {
        throw GameException("team name cannot be empty");
    }
    if (_teams.find(team) == _teams.end()) {
        throw GameException("team name not found");
    }
    std::random_device pos;
    std::mt19937 rng(pos());
    std::uniform_int_distribution<std::mt19937::result_type> distX(0,
                                                                   _width - 1);
    std::uniform_int_distribution<std::mt19937::result_type> distY(0,
                                                                   _height - 1);

    for (std::size_t i = 0; i < _teams.at(team); i++) {
        std::shared_ptr<Egg> egg =
            std::make_shared<Egg>(Egg{team, (distX(rng)), (distY(rng))});

        _map[egg->y * _width + egg->x].eggs.push_back(egg);
    }
}

void World::moveTrantorian(std::shared_ptr<Trantorian> trantorian,
                           std::optional<DIRECTION> direction)
{
    std::size_t prevX = trantorian->getX();
    std::size_t prevY = trantorian->getY();
    trantorian->move(_width, _height, direction);
    auto &oldTile = _map[prevY * _width + prevX].trantorian;
    oldTile.erase(
        std::remove_if(oldTile.begin(), oldTile.end(),
                       [&trantorian](const std::shared_ptr<Trantorian> &t) {
                           return t == trantorian;
                       }),
        oldTile.end());
    _map[trantorian->getY() * _width + trantorian->getX()].trantorian.push_back(
        trantorian);
}

std::shared_ptr<Egg> World::chooseEgg(const std::string &team)
{
    if (team.empty()) {
        throw GameException("team name cannot be empty");
    }
    if (_teams.find(team) == _teams.end()) {
        throw GameException("team name not found");
    }
    if (_teams.at(team) == 0) {
        throw GameException("team has no more available slot");
    }

    std::vector<std::shared_ptr<Egg>> teamEggs;

    for (auto &tile : _map) {
        for (auto &egg : tile.eggs) {
            if (egg->team == team) {
                teamEggs.push_back(egg);
            }
        }
    }
    if (teamEggs.empty()) {
        throw GameException("team has no eggs");
    }
    std::random_device pos;
    std::mt19937 rng(pos());
    std::uniform_int_distribution<std::mt19937::result_type> dist(
        0, teamEggs.size() - 1);

    int ranEgg = static_cast<int>(dist(rng));

    std::shared_ptr<Egg> eggToHatch = teamEggs[ranEgg];
    return eggToHatch;
}

std::shared_ptr<Trantorian> World::hatchEgg(const std::string &team)
{
    std::shared_ptr<Egg> eggToHatch = chooseEgg(team);

    std::size_t x = eggToHatch->x;
    std::size_t y = eggToHatch->y;
    Tile &tile = _map[y * _width + x];

    std::shared_ptr<Trantorian> trantorian =
        std::make_shared<Trantorian>(team, _width, _height, x, y);
    tile.trantorian.push_back(trantorian);

    tile.eggs.erase(std::remove_if(tile.eggs.begin(), tile.eggs.end(),
                                   [&](const std::shared_ptr<Egg> &e) {
                                       return e == eggToHatch;
                                   }),
                    tile.eggs.end());
    _teams.at(team)--;
    return trantorian;
}

void World::checkTime(int f)
{
    auto now = std::chrono::high_resolution_clock::now();

    if (std::chrono::duration_cast<std::chrono::duration<double>>(now -
                                                                  _lastSpawn)
            .count() >= RESOURCE_SPAWN_INTERVAL / static_cast<double>(f)) {
        generateResources();
        _lastSpawn = std::chrono::high_resolution_clock::now();
    }
}

std::size_t World::getWidth() const
{
    return _width;
}

std::size_t World::getHeight() const
{
    return _height;
}

const std::vector<Tile> &World::getTiles() const
{
    return _map;
}

std::size_t World::getTileSize(std::size_t x, std::size_t y) const
{
    return _map[y * _width + x].resources.size() +
           _map[y * _width + x].trantorian.size();
}

void World::broadcast(std::shared_ptr<Trantorian> &emitter)
{
    for (const auto &tile : _map) {
        for (const auto &trantorian : tile.trantorian) {
            int direction = trantorian->calculAfectedTile(
                emitter->getX(), emitter->getY(), _width, _height);
            std::cout << direction << std::endl;
        }
    }
}

void World::ritual(std::shared_ptr<Trantorian> &trantorianEmitter)
{
    if (!trantorianEmitter) {
        throw GameException("trantorian emitter is null");
    }
    Tile &tile =
        _map[trantorianEmitter->getY() * _width + trantorianEmitter->getX()];

    if (isEnoughTrantorian(trantorianEmitter) &&
        isEnoughResources(trantorianEmitter)) {
        Ritual ritual{};

        ritual.start = std::chrono::high_resolution_clock::now();
        ritual.x = trantorianEmitter->getX();
        ritual.y = trantorianEmitter->getY();
        for (const auto &trantorian : tile.trantorian) {
            if (trantorian->getLvl() == trantorianEmitter->getLvl()) {
                ritual.trantorians.push_back(trantorian);
                trantorian->setIsFrozen(true);
            }
        }
        _rituals.push_back(ritual);
    }
}

void World::checkRituals(int f)
{
    const auto &now = std::chrono::high_resolution_clock::now();

    for (const auto &ritual : _rituals) {
        if (std::chrono::duration_cast<std::chrono::duration<double>>(
                now - ritual.start)
                .count() >= INCANTATION_TIME / static_cast<double>(f)) {
            finishRituals(ritual);
        }
    }
    _rituals.erase(std::remove_if(_rituals.begin(), _rituals.end(),
                                  [&](Ritual &r) {
                                      return std::chrono::duration_cast<
                                                 std::chrono::duration<double>>(
                                                 now - r.start)
                                                 .count() >=
                                             INCANTATION_TIME /
                                                 static_cast<double>(f);
                                  }),
                   _rituals.end());
}

void World::finishRituals(const Ritual &ritual)
{
    if (isEnoughTrantorian(ritual.trantorians[0]) &&
        isEnoughResources(ritual.trantorians[0])) {
        for (const auto &trantorian : ritual.trantorians) {
            trantorian->setLvl(trantorian->getLvl() + 1);
            trantorian->setIsFrozen(false);
        }
        Tile &tile = _map[ritual.y * _width + ritual.x];
        for (std::size_t i = 0; i < RESOURCE_COUNT; i++) {
            tile.resources[static_cast<ResourceType>(i)] -=
                ELEVATION_TABLE.at(ritual.trantorians[0]->getLvl() - 2)
                    .resources.at(i);
        }
    } else {
        for (const auto &trantorian : ritual.trantorians) {
            trantorian->setIsFrozen(false);
        }
    }
}

bool World::isEnoughTrantorian(
    const std::shared_ptr<Trantorian> &trantorianEmitter)
{
    int nbPlayers = 0;
    Tile &tile =
        _map[trantorianEmitter->getY() * _width + trantorianEmitter->getX()];

    for (const auto &trantorian : tile.trantorian) {
        if (trantorian->getLvl() == trantorianEmitter->getLvl()) {
            nbPlayers++;
        }
    }
    return nbPlayers >=
           ELEVATION_TABLE.at(trantorianEmitter->getLvl() - 1).players;
}

bool World::isEnoughResources(
    const std::shared_ptr<Trantorian> &trantorianEmitter)
{
    Tile &tile =
        _map[trantorianEmitter->getY() * _width + trantorianEmitter->getX()];

    for (std::size_t i = 0; i < RESOURCE_COUNT; i++) {
        std::size_t required =
            ELEVATION_TABLE.at(trantorianEmitter->getLvl() - 1).resources.at(i);
        std::size_t nbOnTile = tile.resources[static_cast<ResourceType>(i)];

        if (nbOnTile < required) {
            return false;
        }
    }
    return true;
}

void World::checkLives(int f)
{
    for (auto &tile : _map) {
        for (const auto &trantorian : tile.trantorian) {
            trantorian->checkLife(f);
        }
    }
    for (auto &tile : _map) {
        tile.trantorian.erase(
            std::remove_if(tile.trantorian.begin(), tile.trantorian.end(),
                           [](const std::shared_ptr<Trantorian> &t) {
                               return t->getLife() == 0;
                           }),
            tile.trantorian.end());
    }
}

void World::fork(const std::shared_ptr<Trantorian> &trantorian)
{
    Tile &tile = _map[trantorian->getY() * _width + trantorian->getX()];

    _teams.at(trantorian->getTeam())++;
    std::shared_ptr<Egg> egg = std::make_shared<Egg>(Egg{
        trantorian->getTeam(),
        trantorian->getX(),
        trantorian->getY(),
    });
    tile.eggs.push_back(egg);
}

std::size_t World::connectNbr(const std::string &team)
{
    if (team.empty()) {
        throw GameException("team name cannot be empty");
    }
    if (_teams.find(team) == _teams.end()) {
        throw GameException("team name not found");
    }
    return _teams.at(team);
}

bool World::victoryCondition(const std::string &team)
{
    int nbTrantorianMaxLvl = 0;

    for (const auto &tile : _map) {
        for (const auto &trantorian : tile.trantorian) {
            if (trantorian->getTeam() == team &&
                trantorian->getLvl() == MAX_LEVEL) {
                nbTrantorianMaxLvl++;
            }
        }
    }
    return nbTrantorianMaxLvl >= NB_PLAYER_MAX_LVL;
}
