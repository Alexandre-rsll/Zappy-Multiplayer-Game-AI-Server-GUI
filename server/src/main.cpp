/*
** EPITECH PROJECT, 2026
** Zappy
** File description:
** main
*/

#include <iostream>
#include <ostream>

#include "network_server/Server.hpp"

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
