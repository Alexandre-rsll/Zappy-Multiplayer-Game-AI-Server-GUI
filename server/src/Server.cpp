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

#include "Server.hpp"

namespace server
{
    static bool running = false;

    void stop(UNUSED int sig)
    {
        running = false;
    }

    Server::Server(ServerConfig config) : _cfg(std::move(config))
    {
        _setupServer();
        _setupPoll();
        running = true;
    }

    Server::~Server()
    {
        if (_serverFd >= 0)
            close(_serverFd);
    }

    void Server::_setupServer()
    {
        _serverFd = socket(AF_INET, SOCK_STREAM, 0);
        if (_serverFd <= 0)
            throw std::runtime_error("Unable to create socket");

        int opt = 1;
        setsockopt(_serverFd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(int));

        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(_cfg.port);
        addr.sin_addr.s_addr = htonl(INADDR_ANY);

        if (bind(_serverFd, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) == -1) {
            std::cerr << _cfg.port << std::endl;
            throw std::runtime_error("Unable to bind fd");
        }
        if (listen(_serverFd, 100) < 0)
            throw std::runtime_error("Unable to listen on fd");

        std::cout << "[server]: Listening on port " << _cfg.port << std::endl;
    }

    void Server::_setupPoll()
    {
        _pollFds.clear();
        _pollFds.push_back({_serverFd, POLLIN, 0});

        for (auto &[fd, client] : _clients) {
            short events = POLLIN;
            if (client->hasDataToWrite())
                events |= POLLOUT;
            _pollFds.push_back({fd, events, 0});
        }
        _pollChanges = false;
    }

    void Server::run()
    {
        signal(SIGINT, stop);
        while (running) {
            if (_pollChanges)
                _setupPoll();
            // TODO block poll until world timeout in ms
            if (poll(_pollFds.data(), _pollFds.size(), -1) < 0)
                continue;
            _processClients();
        }
    }

    void Server::_processClients()
    {
        const std::size_t nbPfds = _pollFds.size();
        for (std::size_t i = 0; i < nbPfds; ++i) {
            auto &pfd = _pollFds.at(i);
            if (pfd.revents == 0)
                continue;
            if (pfd.fd == _serverFd) {
                _acceptNewClient();
                continue;
            }

            if (pfd.revents & (POLLERR | POLLHUP)) {
                _disconnectClient(pfd.fd);
                continue;
            }

            auto it = _clients.find(pfd.fd);
            if (it == _clients.end())
                continue;
            Client &client = *it->second;
            _processClient(pfd, client);
        }
    }

    void Server::_processClient(const pollfd &pfd, Client &client)
    {
        if (pfd.revents & POLLIN) {
            _readClient(client);
            if (_clients.find(pfd.fd) == _clients.end())
                return;
        }

        if (pfd.revents & POLLOUT) {
            _writeToClient(client);
        }
    }

    void Server::_acceptNewClient()
    {
        sockaddr_in addr{};
        socklen_t len = sizeof(addr);
        int newFd = accept(_serverFd, reinterpret_cast<sockaddr *>(&addr), &len);
        if (newFd < 0)
            return;

        auto client = std::make_unique<Client>(newFd);
        client->pushResponse("WELCOME\n");
        std::cout << "[server]: New connection fd=" << newFd << std::endl;
        _clients.emplace(newFd, std::move(client));
        _pollChanges = true;
    }

    void Server::_disconnectClient(const int fd)
    {
        const auto it = _clients.find(fd);
        if (it == _clients.end())
            return;

        std::cout << "[server]: Disconnected fd=" << fd << std::endl;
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
                    // TODO handle gui command
                    break;
                case ClientState::AI:
                    // TODO handl ai command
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
        if (!client.hasDataToWrite())
            _pollChanges = true;
    }

    void Server::_assignClientToTeam(Client &client, const std::string &teamName)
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
        std::cout << "[server]: fd=" << client.fd() << " is a GUI client" << std::endl;

        // TODO send all the data to the GUI client with client.pushResponse(msg);

        _pollChanges = true;
    }
} // server
