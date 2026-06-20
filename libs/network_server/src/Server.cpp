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
#include <algorithm>
#include <sstream>

#include "network_server/Server.hpp"
#include "network_server/Protocol.hpp"

namespace server {
    static volatile bool running = false;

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

    int Server::_computePollTimeout() const
    {
        auto soonest = std::chrono::steady_clock::time_point::max();
        bool found = false;

        for (const auto &client : _clients | std::views::values) {
            if (client->state() != ClientState::AI || !client->hasCommand()) {
                continue;
            }
            const auto &cmd = client->frontCommand();
            if (cmd.executing && cmd.readyAt < soonest) {
                soonest = cmd.readyAt;
                found = true;
            }
        }
        if (!found) {
            return -1;
        }
        const auto now = std::chrono::steady_clock::now();
        if (soonest <= now) {
            return 0;
        }
        return static_cast<int>(
            std::chrono::duration_cast<std::chrono::milliseconds>(soonest - now)
                .count());
    }

    void Server::run()
    {
        signal(SIGINT, stop);
        while (running) {
            if (_pollChanges) {
                _setupPoll();
            }
            // TODO: also cap the timeout with the world tick once wired
            if (poll(_pollFds.data(), _pollFds.size(), _computePollTimeout()) <
                0) {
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

        const int fd = client.fd();
        std::string line;
        while (client.readLine(line)) {
            switch (client.state()) {
            case ClientState::PENDING:
                _assignClientToTeam(client, line);
                break;
            case ClientState::GUI:
                _handleGUICommand(client, line);
                break;
            case ClientState::AI:
                _pushAICommand(client, line);
                break;
            }
            if (!_clients.contains(fd)) {
                return;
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
        if (std::ranges::find(_cfg.teamNames, teamName) ==
            _cfg.teamNames.end()) {
            _disconnectClient(client.fd());
            return;
        }
        client.setState(ClientState::AI);
        client.setTeamName(teamName);
        // TODO: hatch a team egg and bind the spawned Trantorian to this client
        // TODO: send world.connectNbr(teamName) instead of _cfg.clientsNb
        client.pushResponse(std::to_string(_cfg.clientsNb) + "\n");
        client.pushResponse(std::to_string(_cfg.width) + " " +
                            std::to_string(_cfg.height) + "\n");
        _pollChanges = true;
    }

    void Server::_assignClientToTeamGUI(Client &client)
    {
        client.setState(ClientState::GUI);
        _logger.info() << "fd=" << client.fd() << " is a GUI client"
                       << std::endl;

        client.pushResponse(Protocol::msz(static_cast<int>(_cfg.width),
                                          static_cast<int>(_cfg.height)));
        client.pushResponse(Protocol::sgt(static_cast<int>(_cfg.freq)));
        for (const auto &team : _cfg.teamNames) {
            client.pushResponse(Protocol::tna(team));
        }
        // TODO: dump mct, one pnw per player and one enw per egg once wired
        _pollChanges = true;
    }

    void Server::_handleGUICommand(Client &client, const std::string &line)
    {
        const auto [verb, arg] = Protocol::splitVerbArg(line);

        if (verb == "msz") {
            client.pushResponse(Protocol::msz(static_cast<int>(_cfg.width),
                                              static_cast<int>(_cfg.height)));
        } else if (verb == "sgt") {
            client.pushResponse(Protocol::sgt(static_cast<int>(_cfg.freq)));
        } else if (verb == "tna") {
            for (const auto &team : _cfg.teamNames) {
                client.pushResponse(Protocol::tna(team));
            }
        } else if (verb == "sst") {
            std::size_t freq = 0;
            if (std::istringstream(arg) >> freq) {
                _cfg.freq = freq;
            }
            client.pushResponse(Protocol::sst(static_cast<int>(_cfg.freq)));
        } else if (verb == "bct") {
            int x = 0;
            int y = 0;
            std::istringstream(arg) >> x >> y;
            // TODO: fill the quantities from world.getTile(x, y).resources
            client.pushResponse(Protocol::bct(x, y, {}));
        } else if (verb == "mct" || verb == "ppo" || verb == "plv" ||
                   verb == "pin") {
            // TODO: reply mct/ppo/plv/pin from the world once wired
        } else {
            client.pushResponse(Protocol::suc());
        }
        _pollChanges = true;
    }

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

    std::string Server::_dispatchAICommand(UNUSED Client &client,
                                           const std::string &raw)
    {
        const std::string verb = Protocol::splitVerbArg(raw).first;

        if (verb == "Forward" || verb == "Right" || verb == "Left" ||
            verb == "Broadcast" || verb == "Fork") {
            // TODO: apply the move/turn/broadcast/fork effect on the world
            return "ok\n";
        }
        if (verb == "Take" || verb == "Set" || verb == "Eject") {
            // TODO: return the trantorian action result, "ok\n" or "ko\n"
            return "ok\n";
        }
        if (verb == "Look") {
            // TODO: return trantorian.look(world) followed by "\n"
            return "[]\n";
        }
        if (verb == "Inventory") {
            // TODO: return the trantorian inventory formatted as a list
            return "[]\n";
        }
        if (verb == "Connect_nbr") {
            // TODO: return world.connectNbr(team) followed by "\n"
            return "0\n";
        }
        if (verb == "Incantation") {
            // TODO: world.ritual(trantorian) then reply the elevation result
            return "ko\n";
        }
        return "ko\n";
    }

    void Server::_executeReadyCommands()
    {
        const auto now = std::chrono::steady_clock::now();
        for (const auto &client : _clients | std::views::values) {
            if (client->state() != ClientState::AI || !client->hasCommand()) {
                continue;
            }
            auto &cmd = client->frontCommand();
            if (!cmd.executing) {
                const std::string verb = Protocol::splitVerbArg(cmd.raw).first;
                const int cost = Protocol::aiCommandCost(verb);
                if (cost < 0) {
                    client->pushResponse("ko\n");
                    client->popCommand();
                    _pollChanges = true;
                    continue;
                }
                client->startCommand(static_cast<double>(cost) /
                                     static_cast<double>(_cfg.freq));
                continue;
            }
            if (now >= cmd.readyAt) {
                client->pushResponse(_dispatchAICommand(*client, cmd.raw));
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
