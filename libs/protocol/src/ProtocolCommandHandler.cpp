/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** ProtocolCommandHandler
*/

#include <algorithm>

#include "protocol/ProtocolCommandHandler.hpp"

namespace protocol {
    ProtocolCommandHandler::ProtocolCommandHandler()
    {
        _loadAllCommands();
    }

    void ProtocolCommandHandler::_loadAllCommands()
    {
        _commands["forward"] = {
            .timeCost = defaultTimeCost,
            .handler = [](const std::string &, Trantorian &t, World &d) {
                return std::string("ok\n");
            }};
        _commands["right"] = {
            .timeCost = defaultTimeCost,
            .handler = [](const std::string &, Trantorian &t, World &d) {
                return std::string("ok\n");
            }};
        _commands["left"] = {
            .timeCost = defaultTimeCost,
            .handler = [](const std::string &, Trantorian &t, World &d) {
                return std::string("ok\n");
            }};
        _commands["look"] = {
            .timeCost = defaultTimeCost,
            .handler = [](const std::string &, Trantorian &t, World &d) {
                return std::string("ok\n");
            }};
        _commands["inventory"] = {
            .timeCost = inventoryTimeCost,
            .handler = [](const std::string &, Trantorian &t, World &d) {
                return std::string("ok\n");
            }};
        _commands["broadcast"] = {
            .timeCost = defaultTimeCost,
            .handler = [](const std::string &, Trantorian &t, World &d) {
                return std::string("ok\n");
            }};
        _commands["connect_nbr"] = {
            .timeCost = nullTimeCost,
            .handler = [](const std::string &, Trantorian &t, World &d) {
                return std::string("ok\n");
            }};
        _commands["fork"] = {
            .timeCost = forkTimeCost,
            .handler = [](const std::string &, Trantorian &t, World &d) {
                return std::string("ok\n");
            }};
        _commands["eject"] = {
            .timeCost = defaultTimeCost,
            .handler = [](const std::string &, Trantorian &t, World &d) {
                return std::string("ok\n");
            }};
        _commands["take"] = {
            .timeCost = defaultTimeCost,
            .handler = [](const std::string &, Trantorian &t, World &d) {
                return std::string("ok\n");
            }};
        _commands["set"] = {
            .timeCost = defaultTimeCost,
            .handler = [](const std::string &, Trantorian &t, World &d) {
                return std::string("ok\n");
            }};
        _commands["incantation"] = {
            .timeCost = incantationTimeCost,
            .handler = [](const std::string &, Trantorian &t, World &d) {
                return std::string("ok\n");
            }};
    }

    std::string ProtocolCommandHandler::_getCmdName(const std::string &raw)
    {
        const auto space = raw.find(' ');
        std::string name =
            space == std::string::npos ? raw : raw.substr(0, space);
        std::ranges::transform(name, name.begin(), tolower);
        return name;
    }

    std::string ProtocolCommandHandler::_getCmdArgs(const std::string &raw)
    {
        const auto space = raw.find(' ');
        return space == std::string::npos ? "" : raw.substr(space + 1);
    }

    double ProtocolCommandHandler::getDuration(const std::string &raw,
                                               const int freq) const
    {
        const auto it = _commands.find(_getCmdName(raw));
        if (it == _commands.end()) {
            return 0.0;
        }
        return static_cast<double>(it->second.timeCost) / freq;
    }

    std::string ProtocolCommandHandler::execute(const std::string &raw,
                                                Trantorian &t, World &d) const
    {
        const auto it = _commands.find(_getCmdName(raw));
        if (it == _commands.end()) {
            return "ko\n";
        }
        return it->second.handler(_getCmdArgs(raw), t, d);
    }
} // namespace protocol
