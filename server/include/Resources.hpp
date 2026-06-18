/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** resources
*/

#ifndef ZAPPY_RESOURCES_HPP
#define ZAPPY_RESOURCES_HPP

#include <iostream>

enum ResourceType {
    FOOD = 0,
    LINEMATE,
    DERAUMERE,
    SIBUR,
    MENDIANE,
    PHIRAS,
    THYSTAME,
    RESOURCE_COUNT,
};

inline float DENSITIES[RESOURCE_COUNT] = {0.5, 0.3, 0.15, 0.1, 0.1, 0.08, 0.05};

const std::string RESOURCE_NAME[RESOURCE_COUNT] = {
    "food",
    "linemate",
    "deraumere",
    "sibur",
    "mendiane",
    "phiras",
    "thystame",
};

struct ElevationRequirement {
    int players;
    int resources[RESOURCE_COUNT];
};

constexpr ElevationRequirement ELEVATION_TABLE[7] = {
    {1, {0, 1, 0, 0, 0, 0, 0}},
    {2, {0, 1, 1, 1, 0, 0, 0}},
    {2, {0, 2, 0, 1, 0, 2, 0}},
    {4, {0, 1, 1, 2, 0, 1, 0}},
    {4, {0, 1, 2, 1, 3, 0, 0}},
    {6, {0, 1, 2, 3, 0, 1, 0}},
    {6, {0, 2, 2, 2, 2, 2, 1}}
};

#endif //ZAPPY_RESOURCES_HPP
