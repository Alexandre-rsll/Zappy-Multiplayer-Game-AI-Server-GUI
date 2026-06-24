/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Key
*/

#include "rlcpp/Key.hpp"

#include "raylib.h"
#include "internal/RaylibMappingUtil.hpp"

namespace rlcpp {
    std::string KeyUtil::getKeyName(Key key)
    {
        return GetKeyName(RaylibMappingUtil::mapToRaylib(key));
    }
} // namespace rlcpp
