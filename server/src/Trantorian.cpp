/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Trantorian
*/

#include "../include/Trantorian.hpp"

#include "../include/GameError.hpp"
#include "../include/Map.hpp"

Trantorian::Trantorian(std::string team, int width, int height) : _team(team), _lvl(1), _life(10), _isFrozen(false)
{
    _lastLifeUpdate = std::chrono::system_clock::now();
    std::random_device pos;
    std::mt19937 rng(pos());
    std::uniform_int_distribution<std::mt19937::result_type> dist(0, 3);
    _direction = static_cast<DIRECTION>(dist(rng));

    std::uniform_int_distribution<std::mt19937::result_type> distX(0, width - 1);
    std::uniform_int_distribution<std::mt19937::result_type> distY(0, height - 1);
    _x = distX(rng);
    _y = distY(rng);
}

std::size_t Trantorian::getLife() const
{
    return _life;
}

std::string Trantorian::getTeam() const
{
    return _team;
}

void Trantorian::checkLife(int f)
{
    auto now = std::chrono::high_resolution_clock::now();

    if (std::chrono::duration_cast<std::chrono::duration<double>>(now - _lastLifeUpdate).count() >= 126.0/f ) {
        if (_life > 0) {
            --_life;
            _lastLifeUpdate = std::chrono::high_resolution_clock::now();
        }
    }
}

bool Trantorian::eatFood()
{
    if (_resources[ResourceType::FOOD] > 0) {
        _resources[ResourceType::FOOD]--;
        ++_life;
        return true;
    }
    return false;
}

void Trantorian::move(const int width, const int height, DIRECTION direction)
{
    if (width <= 0 || height <= 0)
        throw GameError("width and height must be positive");
    _direction = direction;
    if (_direction == UP) {
        _y += 1;
        if (_y >= height)
            _y = 0;
    }
    if (_direction == DOWN) {
        _y -= 1;
        if (_y < 0)
            _y = height - 1;
    }
    if (_direction == LEFT) {
        _x -= 1;
        if (_x < 0)
            _x = width - 1;
    }
    if (_direction == RIGHT) {
        _x += 1;
        if (_x >= width)
            _x = width;
    }
}

int Trantorian::getX() const
{
    return _x;
}

int Trantorian::getY() const
{
    return _y;
}

int Trantorian::getLvl() const
{
    return _lvl;
}

std::string Trantorian::look(const Map &map)
{
    Vec2d forward = getForward();
    Vec2d side = getSide();
    std::string result = "[";
    std::vector<std::string> tiles;

    for (std::size_t i = 0; i <= _lvl; ++i) {
        for (int j = -i; j <= static_cast<int>(i); ++j) {
            int tileX = (_x + forward.x * i + side.x * j + map.getWidth()) % map.getWidth();
            int tileY = (_y + forward.y * i + side.y * j + map.getHeight()) % map.getHeight();
            tiles.push_back(contentToString(map, tileX, tileY));
        }
    }
    for (std::size_t i = 0; i < tiles.size(); ++i) {
        result += tiles[i];
        if (i < tiles.size() - 1)
            result += ", ";
    }
    result += "]";
    return result;
}

std::string Trantorian::contentToString(const Map &map, int tileX, int tileY)
{
    std::string content = "";

    if (map.getTileSize(tileX, tileY) > 0) {
        for (std::size_t x = 0; x < map.getTiles()[tileY * map.getWidth() + tileX].trantorian.size(); ++x) {
            content += "player";
            content += " ";
        }
        for (const auto &resource : map.getTiles()[tileY * map.getWidth() + tileX].resources) {
            content += RESOURCE_NAME[resource.first];
            content += " ";
        }
    }

    return content;
}

Vec2d Trantorian::getForward() const
{
    Vec2d forward{};

    if (_direction == UP) {
        forward = {0, -1};
    }
    if (_direction == DOWN) {
        forward = {0, 1};
    }
    if (_direction == LEFT) {
        forward = {-1, 0};
    }
    if (_direction == RIGHT) {
        forward = {1, 0};
    }
    return forward;
}

Vec2d Trantorian::getSide() const
{
    Vec2d side{};

    if (_direction == UP) {
        side = {1, 0};
    }
    if (_direction == DOWN) {
        side = {-1, 0};
    }
    if (_direction == LEFT) {
        side = {0, -1};
    }
    if (_direction == RIGHT) {
        side = {0, 1};
    }
    return side;
}

int Trantorian::calculAfectedTile(int emitterX, int emitterY, int mapWidth, int mapHeight)
{
    int dx = emitterX - _x;
    int dy = emitterY - _y;
    Vec2d forward = getForward();
    Vec2d side = getSide();

    if (dx > mapWidth / 2) {
        dx -= mapWidth;
    }
    if (dx < -mapWidth / 2) {
        dx += mapWidth;
    }
    if (dy > mapHeight / 2) {
        dy -= mapHeight;
    }
    if (dy < -mapHeight / 2) {
        dy += mapHeight;
    }

    int projForward = dx * forward.x + dy * forward.y;
    int projSide    = dx * side.x    + dy * side.y;

    return getAffectedTile(projForward, projSide);
}

int Trantorian::getAffectedTile(int projForward, int projSide) const
{
    int affectedTile = 0;

    if (projForward == 0 && projSide == 0) {
        affectedTile = 0;
    }
    if (projForward > 0 && projSide == 0) {
        affectedTile = 1;
    }
    if (projForward > 0 && projSide < 0 ) {
        affectedTile = 2;
    }
    if (projForward == 0 && projSide < 0 ) {
        affectedTile = 3;
    }
    if (projForward < 0 && projSide < 0 ) {
        affectedTile = 4;
    }
    if (projForward < 0 && projSide == 0 ) {
        affectedTile = 5;
    }
    if (projForward < 0 && projSide > 0 ) {
        affectedTile = 6;
    }
    if (projForward == 0 && projSide > 0 ) {
        affectedTile = 7;
    }
    if (projForward > 0 && projSide > 0 ) {
        affectedTile = 8;
    }
    return affectedTile;
}

void Trantorian::setIsFrozen(bool isFrozen)
{
    _isFrozen = isFrozen;
}

void Trantorian::setLvl(int lvl)
{
    if (lvl < _lvl || _lvl > 8)
        throw GameError("lvl must be between 1 and 8 and superior to the actual lvl");
    _lvl = lvl;
}

bool Trantorian::take(Map &map, ResourceType object)
{
    Tile &tile = map.getTile(_x, _y);

    if (tile.resources[object] > 0) {
        _resources[object]++;
        tile.resources.at(object)--;
        return true;
    }
    return false;
}

bool Trantorian::set(Map &map, ResourceType object)
{
    Tile &tile = map.getTile(_x, _y);

    if (_resources[object] > 0) {
        _resources[object]--;
        tile.resources.at(object)++;
        return true;
    }
    return false;
}
