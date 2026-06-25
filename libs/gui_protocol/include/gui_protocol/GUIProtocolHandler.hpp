/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** GUIProtocolHandler
*/

#ifndef GUIPROTOCOLHANDLER_HPP
#define GUIPROTOCOLHANDLER_HPP

#include <functional>
#include <sstream>
#include <string>
#include <unordered_map>

#include "gui_protocol/GameState.hpp"

#define UNUSED __attribute__((unused))
namespace gui {

    constexpr char idPrefix = '#';

    class GUIProtocolHandler {
    public:
        explicit GUIProtocolHandler(GameState &state);
        ~GUIProtocolHandler() = default;

        void handleLine(const std::string &line);

    private:
        GameState &_state;

        std::unordered_map<std::string,
                           std::function<void(std::istringstream &)>>
            _handlers;

        void handleMsz(std::istringstream &stream);
        void handleBct(std::istringstream &stream);
        void handleTna(std::istringstream &stream);
        void handlePnw(std::istringstream &stream);
        void handlePpo(std::istringstream &stream);
        void handlePlv(std::istringstream &stream);
        void handlePin(std::istringstream &stream);
        void handlePex(std::istringstream &stream);
        void handlePbc(std::istringstream &stream);
        void handlePic(std::istringstream &stream);
        void handlePie(std::istringstream &stream);
        void handlePfk(std::istringstream &stream);
        void handlePdr(std::istringstream &stream);
        void handlePgt(std::istringstream &stream);
        void handlePdi(std::istringstream &stream);
        void handleEnw(std::istringstream &stream);
        void handleEbo(std::istringstream &stream);
        void handleEdi(std::istringstream &stream);
        void handleSgt(std::istringstream &stream);
        void handleSst(std::istringstream &stream);
        void handleSeg(std::istringstream &stream);
        void handleSmg(std::istringstream &stream);
        void handleSuc(std::istringstream &stream);
        void handleSbp(std::istringstream &stream);

        static int parseId(const std::string &raw);
        static std::string readRemainingMessage(std::istringstream &stream);
    };
} // namespace gui

#endif // GUIPROTOCOLHANDLER_HPP