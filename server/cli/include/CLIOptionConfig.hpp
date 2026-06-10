/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** CLIOptionConfig
*/

#ifndef CLIOPTIONCONFIG_HPP
    #define CLIOPTIONCONFIG_HPP

    #include <optional>
    #include <string>

namespace cli {

    struct CLIOptionConfig {
        explicit CLIOptionConfig() = default;
        explicit CLIOptionConfig(const std::string &key, const bool isDefined, const std::optional<std::string> &value) : key(key), isDefined(isDefined), value(value) {};
        ~CLIOptionConfig() = default;

        std::string key;
        bool isDefined;
        std::optional<std::string> value;
    };

}

#endif //CLIOPTIONCONFIG_HPP
