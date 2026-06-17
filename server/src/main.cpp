/*
** EPITECH PROJECT, 2026
** Zappy
** File description:
** main
*/

#include <iostream>
#include <ostream>

#include "network_server/Server.hpp"

static void registerCLIOptions(cli::CLIManager &manager)
{
    manager.registerConfigOption(cli::CLIOptionBuilder()
        .setKey("p")
        .setDescription("port")
        .setIsOptional(false)
        .setHasValue(true)
        .setHasMultipleValues(false)
        .build()
    );

    manager.registerConfigOption(cli::CLIOptionBuilder()
        .setKey("x")
        .setDescription("width")
        .setIsOptional(false)
        .setHasValue(true)
        .setHasMultipleValues(false)
        .build()
    );

    manager.registerConfigOption(cli::CLIOptionBuilder()
        .setKey("y")
        .setDescription("height")
        .setIsOptional(false)
        .setHasValue(true)
        .setHasMultipleValues(false)
        .build()
    );

    manager.registerConfigOption(cli::CLIOptionBuilder()
        .setKey("n")
        .setDescription("name1 name2 ...")
        .setIsOptional(false)
        .setHasValue(true)
        .setHasMultipleValues(true)
        .build()
    );

    manager.registerConfigOption(cli::CLIOptionBuilder()
        .setKey("c")
        .setDescription("clientsNb")
        .setIsOptional(false)
        .setHasValue(true)
        .setHasMultipleValues(false)
        .build()
    );

    manager.registerConfigOption(cli::CLIOptionBuilder()
        .setKey("f")
        .setDescription("freq")
        .setIsOptional(false)
        .setHasValue(true)
        .setHasMultipleValues(false)
        .build()
    );
}

int main()
{
    try {
        const server::ServerConfig cfg{}; // TODO CLIManager return ServerConfig
        server::Server server(cfg);
        server.run();
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return server::endpointFailure;
    }
    return 0;
}
