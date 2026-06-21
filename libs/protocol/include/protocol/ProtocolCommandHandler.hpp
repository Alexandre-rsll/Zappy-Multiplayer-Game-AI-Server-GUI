/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** ProtocolCommandHandler
*/

#ifndef ZAPPY_PROTOCOLCOMMANDHANDLER_HPP
#define ZAPPY_PROTOCOLCOMMANDHANDLER_HPP

#include <functional>
#include <string>

#include "game/World.hpp"

namespace protocol {
    static constexpr std::size_t defaultTimeCost = 7;
    static constexpr std::size_t inventoryTimeCost = 1;
    static constexpr std::size_t nullTimeCost = 0;
    static constexpr std::size_t forkTimeCost = 42;
    static constexpr std::size_t incantationTimeCost = 300;

    using CommandHandler = std::function<std::string(const std::string &args,
                                                     Trantorian &t, World &d)>;

    struct Command {
        int timeCost;
        CommandHandler handler;
    };

    class ProtocolCommandHandler {
    public:
        ProtocolCommandHandler();
        ~ProtocolCommandHandler() = default;

        [[nodiscard]] double getDuration(const std::string &raw,
                                         int freq) const;
        [[nodiscard]] std::string execute(const std::string &raw, Trantorian &t,
                                          World &d) const;

    private:
        void _loadAllCommands();

        static std::string _getCmdName(const std::string &raw);
        static std::string _getCmdArgs(const std::string &raw);

        std::unordered_map<std::string, Command> _commands;
    };
} // namespace protocol
#endif // ZAPPY_PROTOCOLCOMMANDHANDLER_HPP
