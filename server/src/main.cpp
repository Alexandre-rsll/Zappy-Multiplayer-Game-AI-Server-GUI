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
    manager.registerConfigOption(cli::CLIOptionBuilder()
                                    .setKey("p")
                                    .setDescription("port")
                                    .setIsOptional(true)
                                    .setHasValue(true)
                                    .setHasMultipleValues(false)
                                    .setDefaultValue(std::to_string(server::defaultPort))
                                    .build());

    manager.registerConfigOption(cli::CLIOptionBuilder()
                                    .setKey("x")
                                    .setDescription("width")
                                    .setIsOptional(true)
                                    .setHasValue(true)
                                    .setHasMultipleValues(false)
                                    .setDefaultValue(std::to_string(server::defaultWidth))
                                    .build());

    manager.registerConfigOption(cli::CLIOptionBuilder()
                                    .setKey("y")
                                    .setDescription("height")
                                    .setIsOptional(true)
                                    .setHasValue(true)
                                    .setHasMultipleValues(false)
                                    .setDefaultValue(std::to_string(server::defaultHeight))
                                    .build());

    manager.registerConfigOption(cli::CLIOptionBuilder()
                                    .setKey("n")
                                    .setDescription("name1 name2 ...")
                                    .setIsOptional(true)
                                    .setHasValue(true)
                                    .setHasMultipleValues(true)
                                    .setDefaultValue(server::defaultTeamNames.at(0))
                                    .setDefaultValue(server::defaultTeamNames.at(1))
                                    .build());

    manager.registerConfigOption(cli::CLIOptionBuilder()
                                    .setKey("c")
                                    .setDescription("clientsNb")
                                    .setIsOptional(true)
                                    .setHasValue(true)
                                    .setHasMultipleValues(false)
                                    .setDefaultValue(std::to_string(server::defaultMaxTeamClient))
                                    .build());

    manager.registerConfigOption(cli::CLIOptionBuilder()
                                    .setKey("f")
                                    .setDescription("freq")
                                    .setIsOptional(true)
                                    .setHasValue(true)
                                    .setHasMultipleValues(false)
                                    .setDefaultValue(std::to_string(server::defaultFreq))
                                    .build());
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
        const server::ServerConfig cfg {
            .port = strtoul(manager.getConfig("p").value.value().c_str(), nullptr, 10),
            .width = strtoul(manager.getConfig("x").value.value().c_str(), nullptr, 10),
            .height = strtoul(manager.getConfig("y").value.value().c_str(), nullptr, 10),
            .teamNames = manager.getConfig("n").values,
            .clientsNb = strtoul(manager.getConfig("c").value.value().c_str(), nullptr, 10),
            .freq = strtoul(manager.getConfig("f").value.value().c_str(), nullptr, 10),
        };
        server::Server server(cfg);
        server.run();
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return server::endpointFailure;
    }
    return 0;
}
