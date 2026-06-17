/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Client
*/

#include <unistd.h>
#include <sys/socket.h>
#include <array>

#include "network_server/Client.hpp"

namespace server {
    int Client::_nextId = 1;

    Client::Client(const int fd) : _fd(fd), _id(_nextId++)
    {}

    Client::~Client()
    {
        if (_fd <= 0) {
            close(_fd);
        }
    }

    int Client::fd() const
    {
        return _fd;
    }

    int Client::id() const
    {
        return _id;
    }

    ClientState Client::state() const
    {
        return _state;
    }

    const std::string &Client::teamName() const
    {
        return _teamName;
    }

    std::size_t Client::commandCount() const
    {
        return _commandQueue.size();
    }

    void Client::setState(const ClientState state)
    {
        _state = state;
    }

    void Client::setTeamName(const std::string &teamName)
    {
        _teamName = teamName;
    }

    bool Client::readSocket()
    {
        std::array<char, maxClientInput> buffer{};
        const ssize_t bytesRead = read(_fd, buffer.data(), buffer.size());
        if (bytesRead <= 0) {
            return false;
        }
        _readBuffer.append(buffer.data(), bytesRead);
        return true;
    }

    bool Client::readLine(std::string &out)
    {
        const auto pos = _readBuffer.find('\n');
        if (pos == std::string::npos) {
            return false;
        }

        out = _readBuffer.substr(0, pos);
        out.pop_back();
        _readBuffer.erase(0, pos + 1);
        return true;
    }

    void Client::pushResponse(const std::string &msg)
    {
        _writeBuffer += msg;
    }

    bool Client::sendWriteBuffer()
    {
        if (_writeBuffer.empty()) {
            return true;
        }

        const ssize_t bytesSent =
            send(_fd, _writeBuffer.c_str(), _writeBuffer.size(), MSG_NOSIGNAL);
        if (bytesSent < 0) {
            return false;
        }

        _writeBuffer.erase(0, bytesSent);
        return true;
    }

    bool Client::hasDataToWrite() const
    {
        return !_writeBuffer.empty();
    }
} // namespace server
