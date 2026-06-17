/*
** EPITECH PROJECT, 2026
** Zappy
** File description:
** Server
*/

#ifndef ZAPPY_SERVER_HPP
    #define ZAPPY_SERVER_HPP

    #include <memory>
    #include <string>
    #include <unordered_map>
    #include <vector>
    #include <poll.h>

    #include "Client.hpp"
    #include "logger/Logger.hpp"

    #define UNUSED __attribute__((unused))

namespace server
{
    struct ServerConfig {
        int port = 8080;
        int width = 1920;
        int height = 1080;
        std::vector<std::string> teamNames;
        int clientsNb = 0;
        int freq = 100;
    };

    class Server {
    public:
        explicit Server(ServerConfig config);
        ~Server();

        void run();

    private:
        void _setupServer();
        void _setupPoll();

        void _processClients();
        void _processClient(const pollfd &pfd, Client &client);

        void _acceptNewClient();
        void _disconnectClient(int fd);

        void _readClient(Client &client);
        void _writeToClient(Client &client);

        void _assignClientToTeam(Client &client, const std::string &teamName);
        void _assignClientToTeamGUI(Client &client);

        ServerConfig _cfg;
        int _serverFd = -1;

        std::vector<struct pollfd> _pollFds;
        std::unordered_map<int, std::unique_ptr<Client>> _clients;
        bool _pollChanges = false;

        logger::Logger _logger;
    };
} // server

#endif //ZAPPY_SERVER_HPP
