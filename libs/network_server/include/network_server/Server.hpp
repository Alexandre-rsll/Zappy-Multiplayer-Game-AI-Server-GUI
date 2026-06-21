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
#include "protocol/ProtocolCommandHandler.hpp"
#include "game/World.hpp"

#define UNUSED __attribute__((unused))

namespace server {
    static constexpr std::size_t endpointFailure = 84;

    static constexpr std::size_t maxClients = 100;
    static constexpr std::size_t defaultPort = 8080;
    static constexpr std::size_t defaultWidth = 1920;
    static constexpr std::size_t defaultHeight = 1080;
    static constexpr std::size_t defaultMaxTeamClient = 5;
    static const std::vector<std::string> defaultTeamNames = {"PULSE", "POC"};
    static constexpr std::size_t defaultFreq = 100;

    struct ServerConfig {
        std::size_t port = defaultPort;
        std::size_t width = defaultWidth;
        std::size_t height = defaultHeight;
        std::vector<std::string> teamNames = defaultTeamNames;
        std::size_t clientsNb = 0;
        std::size_t freq = defaultFreq;
    };

    class Server {
    public:
        explicit Server(ServerConfig config);
        ~Server();

        void run();

    private:
        void _setupServer();
        void _setupPoll();
        [[nodiscard]] int _computePollTimeout() const;

        void _processClients();
        void _processClient(const pollfd &pfd, Client &client);

        void _acceptNewClient();
        void _disconnectClient(int fd);

        void _readClient(Client &client);
        void _writeToClient(Client &client);

        void _assignClientToTeam(Client &client, const std::string &teamName);
        void _assignClientToTeamGUI(Client &client);

        void _handleGUICommand(Client &client, const std::string &line);

        void _pushAICommand(Client &client, const std::string &line);

        void _executeReadyCommands();

        void _broadcastGUI(const std::string &msg);

        ServerConfig _cfg;
        int _serverFd = -1;

        std::vector<struct pollfd> _pollFds;
        std::unordered_map<int, std::unique_ptr<Client>> _clients;
        bool _pollChanges = false;

        protocol::ProtocolCommandHandler _commandHandler;
        World _world;

        logger::Logger _logger;
    };
} // namespace server

#endif // ZAPPY_SERVER_HPP
