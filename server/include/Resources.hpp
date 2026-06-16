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

#endif //ZAPPY_RESOURCES_HPP
