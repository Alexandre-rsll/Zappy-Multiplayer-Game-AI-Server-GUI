/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Map
*/

#include "game/World.hpp"
#include "game/GameException.hpp"

World::World(const std::size_t width, const std::size_t height,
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
    _lastSpawn = std::chrono::steady_clock::now();
}

void World::generateResources()
{
    std::random_device pos;
    std::mt19937 rng(pos());
    std::uniform_int_distribution<std::mt19937::result_type> dist(
        0, (_width * _height) - 1);
    std::array<std::size_t, RESOURCE_COUNT> current{};

    for (const auto &tile : _map) {
        for (const auto &[type, count] : tile.resources) {
            current.at(static_cast<std::size_t>(type)) += count;
        }
    }
    for (std::size_t i = 0; i < RESOURCE_COUNT; ++i) {
        const auto target = static_cast<std::size_t>(
            static_cast<float>(_width) * static_cast<float>(_height) *
            DENSITIES.at(i));
        for (std::size_t j = current.at(i); j < target; ++j) {
            _map[dist(rng)].resources[static_cast<ResourceType>(i)]++;
        }
    }
}

Tile &World::getTile(const std::size_t x, const std::size_t y)
{
    if (x >= _width || y >= _height) {
        throw GameException("coordinates out of bounds");
    }
    return _map[y * _width + x];
}

void World::addTrantorianToTile(const std::shared_ptr<Trantorian> &trantorian,
                                const std::size_t x, const std::size_t y)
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
    if (!_teams.contains(team)) {
        throw GameException("team name not found");
    }
    std::random_device pos;
    std::mt19937 rng(pos());
    std::uniform_int_distribution<std::mt19937::result_type> distX(0,
                                                                   _width - 1);
    std::uniform_int_distribution<std::mt19937::result_type> distY(0,
                                                                   _height - 1);

    for (std::size_t i = 0; i < _teams.at(team); i++) {
        std::shared_ptr<Egg> egg = std::make_shared<Egg>(Egg{.id = _nextEggId++,
                                                             .team = team,
                                                             .x = distX(rng),
                                                             .y = distY(rng)});

        _map[egg->y * _width + egg->x].eggs.push_back(egg);
    }
}

void World::moveTrantorian(const std::shared_ptr<Trantorian> &trantorian,
                           const std::optional<DIRECTION> direction)
{
    std::size_t prevX = trantorian->getX();
    std::size_t prevY = trantorian->getY();
    trantorian->move(_width, _height, direction);
    auto &oldTile = _map[prevY * _width + prevX].trantorian;
    std::erase(oldTile, trantorian);
    _map[trantorian->getY() * _width + trantorian->getX()].trantorian.push_back(
        trantorian);
}

std::shared_ptr<Egg> World::chooseEgg(const std::string &team) const
{
    if (team.empty()) {
        throw GameException("team name cannot be empty");
    }
    if (!_teams.contains(team)) {
        throw GameException("team name not found");
    }
    if (_teams.at(team) == 0) {
        throw GameException("team has no more available slot");
    }

    std::vector<std::shared_ptr<Egg>> teamEggs;

    for (const auto &tile : _map) {
        for (const auto &egg : tile.eggs) {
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
    _lastHatchedEggId = eggToHatch->id;

    std::size_t x = eggToHatch->x;
    std::size_t y = eggToHatch->y;
    Tile &tile = _map[y * _width + x];

    std::shared_ptr<Trantorian> trantorian =
        std::make_shared<Trantorian>(team, _width, _height, x, y);
    tile.trantorian.push_back(trantorian);

    std::erase(tile.eggs, eggToHatch);
    _teams.at(team)--;
    return trantorian;
}

std::size_t World::lastHatchedEggId() const
{
    return _lastHatchedEggId;
}

bool World::checkTime(int f)
{
    auto now = std::chrono::steady_clock::now();

    if (std::chrono::duration_cast<std::chrono::duration<double>>(now -
                                                                  _lastSpawn)
            .count() >= RESOURCE_SPAWN_INTERVAL / static_cast<double>(f)) {
        generateResources();
        _lastSpawn = std::chrono::steady_clock::now();
        return true;
    }
    return false;
}

int World::nextSpawnDelayMs(const int f) const
{
    const auto now = std::chrono::steady_clock::now();
    const auto interval =
        std::chrono::duration_cast<std::chrono::steady_clock::duration>(
            std::chrono::duration<double>(RESOURCE_SPAWN_INTERVAL /
                                          static_cast<double>(f)));
    const auto due = _lastSpawn + interval;

    if (due <= now) {
        return 0;
    }
    return static_cast<int>(
        std::chrono::duration_cast<std::chrono::milliseconds>(due - now)
            .count());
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

std::size_t World::getTileSize(const std::size_t x, const std::size_t y) const
{
    return _map[y * _width + x].resources.size() +
           _map[y * _width + x].trantorian.size();
}

void World::broadcast(const std::shared_ptr<Trantorian> &emitter) const
{
    for (const auto &tile : _map) {
        for (const auto &trantorian : tile.trantorian) {
            const int direction = trantorian->calculAfectedTile(
                emitter->getX(), emitter->getY(), _width, _height);
            std::cout << direction << std::endl;
        }
    }
}

void World::ritual(const std::shared_ptr<Trantorian> &trantorianEmitter)
{
    if (!trantorianEmitter) {
        throw GameException("trantorian emitter is null");
    }
    const Tile &tile =
        _map[trantorianEmitter->getY() * _width + trantorianEmitter->getX()];

    if (isEnoughTrantorian(trantorianEmitter) &&
        isEnoughResources(trantorianEmitter)) {
        Ritual ritual{};

        ritual.start = std::chrono::steady_clock::now();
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

void World::checkRituals(const int f)
{
    const auto &now = std::chrono::steady_clock::now();

    for (const auto &ritual : _rituals) {
        if (std::chrono::duration_cast<std::chrono::duration<double>>(
                now - ritual.start)
                .count() >= INCANTATION_TIME / static_cast<double>(f)) {
            finishRituals(ritual);
        }
    }
    std::erase_if(_rituals, [&](const Ritual &r) {
        return std::chrono::duration_cast<std::chrono::duration<double>>(
                   now - r.start)
                   .count() >= INCANTATION_TIME / static_cast<double>(f);
    });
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
    const std::shared_ptr<Trantorian> &trantorianEmitter) const
{
    int nbPlayers = 0;
    const Tile &tile =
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
        const std::size_t required =
            ELEVATION_TABLE.at(trantorianEmitter->getLvl() - 1).resources.at(i);
        std::size_t nbOnTile = tile.resources[static_cast<ResourceType>(i)];

        if (nbOnTile < required) {
            return false;
        }
    }
    return true;
}

void World::checkLives(const int f)
{
    for (auto &tile : _map) {
        for (const auto &trantorian : tile.trantorian) {
            trantorian->checkLife(f);
        }
    }
    for (auto &tile : _map) {
        std::erase_if(tile.trantorian,
                      [](const std::shared_ptr<Trantorian> &t) {
                          return t->getLife() == 0;
                      });
    }
}

void World::fork(const std::shared_ptr<Trantorian> &trantorian)
{
    Tile &tile = _map[trantorian->getY() * _width + trantorian->getX()];

    _teams.at(trantorian->getTeam())++;
    std::shared_ptr<Egg> egg =
        std::make_shared<Egg>(Egg{.id = _nextEggId++,
                                  .team = trantorian->getTeam(),
                                  .x = trantorian->getX(),
                                  .y = trantorian->getY()});
    tile.eggs.push_back(egg);
}

std::size_t World::connectNbr(const std::string &team) const
{
    if (team.empty()) {
        throw GameException("team name cannot be empty");
    }
    if (!_teams.contains(team)) {
        throw GameException("team name not found");
    }
    return _teams.at(team);
}

bool World::victoryCondition(const std::string &team) const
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
