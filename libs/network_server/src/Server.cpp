/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Server
*/

#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <poll.h>
#include <iostream>
#include <stdexcept>
#include <csignal>
#include <ranges>

#include "network_server/Server.hpp"

namespace server {
    static bool running = false;

    void stop(UNUSED int sig)
    {
        running = false;
    }

    Server::Server(ServerConfig config) : _cfg(std::move(config))
    {
        _logger.info() << "Creating server" << std::endl;
        _setupServer();
        _setupPoll();
        running = true;
    }

    Server::~Server()
    {
        if (_serverFd >= 0) {
            close(_serverFd);
            std::cout << std::endl;
            _logger.info() << "Closing server" << std::endl;
        }
    }

    void Server::_setupServer()
    {
        _serverFd = socket(AF_INET, SOCK_STREAM, 0);
        if (_serverFd <= 0) {
            throw std::runtime_error("Unable to create socket");
        }

        int opt = 1;
        setsockopt(_serverFd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt,
                   sizeof(int));

        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(_cfg.port);
        addr.sin_addr.s_addr = htonl(INADDR_ANY);

        if (bind(_serverFd, reinterpret_cast<sockaddr *>(&addr),
                 sizeof(addr)) == -1) {
            std::cerr << _cfg.port << std::endl;
            throw std::runtime_error("Unable to bind fd");
        }
        if (listen(_serverFd, maxClients) < 0) {
            throw std::runtime_error("Unable to listen on fd");
        }

        _logger.info() << "Listening on port " << _cfg.port << std::endl;
    }

    void Server::_setupPoll()
    {
        _pollFds.clear();
        _pollFds.push_back({.fd = _serverFd, .events = POLLIN, .revents = 0});

        for (auto &[fd, client] : _clients) {
            short events = POLLIN;
            if (client->hasDataToWrite()) {
                events |= POLLOUT;
            }
            _pollFds.push_back({.fd = fd, .events = events, .revents = 0});
        }
        _pollChanges = false;
    }

    void Server::run()
    {
        signal(SIGINT, stop);
        while (running) {
            if (_pollChanges) {
                _setupPoll();
            }
            // TODO block poll until world timeout in ms
            if (poll(_pollFds.data(), _pollFds.size(), -1) < 0) {
                continue;
            }
            _processClients();
            _executeReadyCommands();
        }
    }

    void Server::_processClients()
    {
        const std::size_t nbPfds = _pollFds.size();
        for (std::size_t i = 0; i < nbPfds; ++i) {
            auto &pfd = _pollFds.at(i);
            if (pfd.revents == 0) {
                continue;
            }
            if (pfd.fd == _serverFd) {
                _acceptNewClient();
                continue;
            }

            if ((pfd.revents & (POLLERR | POLLHUP)) != 0) {
                _disconnectClient(pfd.fd);
                continue;
            }

            auto it = _clients.find(pfd.fd);
            if (it == _clients.end()) {
                continue;
            }
            Client &client = *it->second;
            _processClient(pfd, client);
        }
    }

    void Server::_processClient(const pollfd &pfd, Client &client)
    {
        if ((pfd.revents & POLLIN) != 0) {
            _readClient(client);
            if (!_clients.contains(pfd.fd)) {
                return;
            }
        }

        if ((pfd.revents & POLLOUT) != 0) {
            _writeToClient(client);
        }
    }

    void Server::_acceptNewClient()
    {
        sockaddr_in addr{};
        socklen_t len = sizeof(addr);
        int newFd =
            accept(_serverFd, reinterpret_cast<sockaddr *>(&addr), &len);
        if (newFd < 0) {
            return;
        }

        auto client = std::make_unique<Client>(newFd);
        client->pushResponse("WELCOME\n");
        _logger.info() << "New connection fd=" << newFd << std::endl;
        _clients.emplace(newFd, std::move(client));
        _pollChanges = true;
    }

    void Server::_disconnectClient(const int fd)
    {
        const auto it = _clients.find(fd);
        if (it == _clients.end()) {
            return;
        }

        _logger.info() << "Disconnected fd=" << fd << std::endl;
        _clients.erase(it);
        _pollChanges = true;
    }

    void Server::_readClient(Client &client)
    {
        if (!client.readSocket()) {
            _disconnectClient(client.fd());
            return;
        }

        std::string line;
        while (client.readLine(line)) {
            switch (client.state()) {
            case ClientState::PENDING:
                _assignClientToTeam(client, line);
                break;
            case ClientState::GUI:
                _handleGUICommand(client);
                break;
            case ClientState::AI:
                _pushAICommand(client, line);
                break;
            }
        }
    }

    void Server::_writeToClient(Client &client)
    {
        if (!client.sendWriteBuffer()) {
            _disconnectClient(client.fd());
            return;
        }
        if (!client.hasDataToWrite()) {
            _pollChanges = true;
        }
    }

    void Server::_assignClientToTeam(Client &client,
                                     const std::string &teamName)
    {
        if (teamName == "GRAPHIC") {
            _assignClientToTeamGUI(client);
            return;
        }
        // TODO assign the client to a team
    }

    void Server::_assignClientToTeamGUI(Client &client)
    {
        client.setState(ClientState::GUI);
        _logger.info() << "fd=" << client.fd() << " is a GUI client"
                       << std::endl;

        // TODO send all the data to the GUI client with
        // client.pushResponse(msg);

        _pollChanges = true;
    }

    void Server::_handleGUICommand(UNUSED Client &client)
    {}

    void Server::_pushAICommand(Client &client, const std::string &line)
    {
        if (line.empty()) {
            return;
        }
        if (!client.pushCommand(line)) {
            _logger.info() << "queue full for fd=" << client.fd()
                           << ", dropping: " << line << std::endl;
        }
    }

    void Server::_executeReadyCommands()
    {
        const auto now = std::chrono::steady_clock::now();
        for (const auto &client : _clients | std::views::values) {
            if (client->state() != ClientState::AI) {
                continue;
            }
            if (!client->hasCommand()) {
                continue;
            }
            auto &cmd = client->frontCommand();
            if (!cmd.executing) {
                // TODO compute the cmd duration in double with the _cfg.freq
                // TODO client->startCommand(duration);
                continue;
            }
            if (now >= cmd.readyAt) {
                // TODO execute the cmd and get the response to it
                // client->pushResponse();
                client->popCommand();
                _pollChanges = true;
            }
        }
    }

    void Server::_broadcastGUI(const std::string &msg)
    {
        for (const auto &client : _clients | std::views::values) {
            if (client->state() == ClientState::GUI) {
                client->pushResponse(msg);
                _pollChanges = true;
            }
        }
    }
} // namespace server
