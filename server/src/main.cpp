/*
** EPITECH PROJECT, 2026
** Zappy
** File description:
** main
*/

#include <iostream>
#include <ostream>
#include <cstdlib>

#include "network_server/Server.hpp"
#include "cli/CLIManager.hpp"

static void registerCLIOptions(cli::CLIManager &manager)
{
    manager.registerConfigOption(
        cli::CLIOptionBuilder()
            .setKey("p")
            .setDescription("port")
            .setIsOptional(true)
            .setHasValue(true)
            .setHasMultipleValues(false)
            .setDefaultValue(std::to_string(server::defaultPort))
            .build());

    manager.registerConfigOption(
        cli::CLIOptionBuilder()
            .setKey("x")
            .setDescription("width")
            .setIsOptional(true)
            .setHasValue(true)
            .setHasMultipleValues(false)
            .setDefaultValue(std::to_string(server::defaultWidth))
            .build());

    manager.registerConfigOption(
        cli::CLIOptionBuilder()
            .setKey("y")
            .setDescription("height")
            .setIsOptional(true)
            .setHasValue(true)
            .setHasMultipleValues(false)
            .setDefaultValue(std::to_string(server::defaultHeight))
            .build());

    manager.registerConfigOption(
        cli::CLIOptionBuilder()
            .setKey("n")
            .setDescription("name1 name2 ...")
            .setIsOptional(true)
            .setHasValue(true)
            .setHasMultipleValues(true)
            .setDefaultValue(server::defaultTeamNames.at(0))
            .setDefaultValue(server::defaultTeamNames.at(1))
            .build());

    manager.registerConfigOption(
        cli::CLIOptionBuilder()
            .setKey("c")
            .setDescription("clientsNb")
            .setIsOptional(true)
            .setHasValue(true)
            .setHasMultipleValues(false)
            .setDefaultValue(std::to_string(server::defaultMaxTeamClient))
            .build());

    manager.registerConfigOption(
        cli::CLIOptionBuilder()
            .setKey("f")
            .setDescription("freq")
            .setIsOptional(true)
            .setHasValue(true)
            .setHasMultipleValues(false)
            .setDefaultValue(std::to_string(server::defaultFreq))
            .build());
}

static std::string getRequiredValue(const cli::CLIManager &manager,
                                    const std::string &key)
{
    const auto &config = manager.getConfig(key);

    if (!config.value.has_value()) {
        throw std::runtime_error("Missing value for option: -" + key);
    }
    return *config.value;
}

static std::size_t getRequiredSizeT(const cli::CLIManager &manager,
                                    const std::string &key)
{
    return std::stoul(getRequiredValue(manager, key));
}

int main(int ac, char **av)
{
    try {
        std::vector<std::string> params(av + 1, av + ac);
        cli::CLIManager manager;
        registerCLIOptions(manager);
        if (!manager.parse(params)) {
            return server::endpointFailure;
        }
        const server::ServerConfig cfg
        {
            .port = getRequiredSizeT(manager, "p");
            .width = getRequiredSizeT(manager, "x");
            .height = getRequiredSizeT(manager, "y");
            .teamNames = manager.getConfig("n").values,
            .clientsNb = getRequiredSizeT(manager, "c");
            .freq = getRequiredSizeT(manager, "f");
        };
        server::Server server(cfg);
        server.run();
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return server::endpointFailure;
    }
    return 0;
}
