
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <array>
#include <iostream>
#include <stdexcept>

#include "gui_cli/GUIClient.hpp"

namespace gui {

    static constexpr std::size_t readBufferSize = 4096;

    GUIClient::GUIClient(const GUIConfig &config)
    {
        connectToServer(config);
        setupPollFds();
        authenticate();
    }

    GUIClient::~GUIClient()
    {
        if (_socketFd >= 0) {
            close(_socketFd);
        }
    }

    void GUIClient::connectToServer(const GUIConfig &config)
    {
        addrinfo hints{};
        addrinfo *result = nullptr;

        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_STREAM;

        const std::string port = std::to_string(config.port);

        if (getaddrinfo(config.machine.c_str(), port.c_str(), &hints,
                        &result) != 0) {
            throw std::runtime_error("Failed to resolve host");
        }

        for (addrinfo *rp = result; rp != nullptr; rp = rp->ai_next) {
            _socketFd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
            if (_socketFd == -1) {
                continue;
            }

            if (connect(_socketFd, rp->ai_addr, rp->ai_addrlen) == 0) {
                break;
            }

            close(_socketFd);
            _socketFd = -1;
        }

        freeaddrinfo(result);

        if (_socketFd == -1) {
            throw std::runtime_error("Connection failed");
        }
    }

    void GUIClient::setupPollFds()
    {
        pollfd socketFd{};

        socketFd.fd = _socketFd;
        socketFd.events = POLLIN;

        _pollFds.push_back(socketFd);
    }

    void GUIClient::authenticate()
    {
        while (_running) {
            if (poll(_pollFds.data(), _pollFds.size(), -1) < 0) {
                throw std::runtime_error("Poll failed");
            }

            if ((_pollFds[0].revents & POLLIN) != 0) {
                handleServerData();

                const std::string expected = "WELCOME\n";
                if (_buffer.find(expected) != std::string::npos) {
                    _buffer.erase(0, _buffer.find(expected) + expected.size());
                    sendLine("GRAPHIC");
                    return;
                }
            }

            if ((_pollFds[0].revents & (POLLHUP | POLLERR)) != 0) {
                throw std::runtime_error("Server disconnected");
            }
        }
    }

    void GUIClient::sendLine(const std::string &line) const
    {
        const std::string message = line + "\n";

        if (send(_socketFd, message.c_str(), message.size(), 0) < 0) {
            throw std::runtime_error("Failed to send data");
        }
    }

    void GUIClient::run()
    {
        while (_running) {
            if (poll(_pollFds.data(), _pollFds.size(), -1) < 0) {
                break;
            }
            if ((_pollFds[0].revents & POLLIN) != 0) {
                handleServerData();
            }
            if ((_pollFds[0].revents & (POLLHUP | POLLERR)) != 0) {
                _running = false;
            }
        }
    }

    void GUIClient::handleServerData()
    {
        std::array<char, gui::readBufferSize> buffer{};
        const int received =
            static_cast<int>(recv(_socketFd, buffer.data(), buffer.size(), 0));

        if (received <= 0) {
            _running = false;
            return;
        }

        _buffer.append(buffer.data(), static_cast<std::size_t>(received));

        std::size_t pos = 0;
        while ((pos = _buffer.find('\n')) != std::string::npos) {
            std::string line = _buffer.substr(0, pos);
            _buffer.erase(0, pos + 1);

            if (!line.empty()) {
                handleLine(line);
            }
        }
    }

    void GUIClient::handleLine(const std::string &line)
    {
        std::cout << "Server: " << line << std::endl;
    }
} // namespace gui
