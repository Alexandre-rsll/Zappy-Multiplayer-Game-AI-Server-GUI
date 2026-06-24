/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** GUIProtocolHandler
*/

#include <algorithm>
#include <stdexcept>

#include "gui_cli/GUIProtocolHandler.hpp"

namespace gui {
    GUIProtocolHandler::GUIProtocolHandler(GameState &state)
        : _state(state),
          _handlers{
              {"msz", [this](std::istringstream &stream) {
                   handleMsz(stream);
               }},
              {"bct", [this](std::istringstream &stream) {
                   handleBct(stream);
               }},
              {"tna", [this](std::istringstream &stream) {
                   handleTna(stream);
               }},
              {"pnw", [this](std::istringstream &stream) {
                   handlePnw(stream);
               }},
              {"ppo", [this](std::istringstream &stream) {
                   handlePpo(stream);
               }},
              {"plv", [this](std::istringstream &stream) {
                   handlePlv(stream);
               }},
              {"pin", [this](std::istringstream &stream) {
                   handlePin(stream);
               }},
              {"pex", [this](std::istringstream &stream) {
                   handlePex(stream);
               }},
              {"pbc", [this](std::istringstream &stream) {
                   handlePbc(stream);
               }},
              {"pic", [this](std::istringstream &stream) {
                   handlePic(stream);
               }},
              {"pie", [this](std::istringstream &stream) {
                   handlePie(stream);
               }},
              {"pfk", [this](std::istringstream &stream) {
                   handlePfk(stream);
               }},
              {"pdr", [this](std::istringstream &stream) {
                   handlePdr(stream);
               }},
              {"pgt", [this](std::istringstream &stream) {
                   handlePgt(stream);
               }},
              {"pdi", [this](std::istringstream &stream) {
                   handlePdi(stream);
               }},
              {"enw", [this](std::istringstream &stream) {
                   handleEnw(stream);
               }},
              {"ebo", [this](std::istringstream &stream) {
                   handleEbo(stream);
               }},
              {"edi", [this](std::istringstream &stream) {
                   handleEdi(stream);
               }},
              {"sgt", [this](std::istringstream &stream) {
                   handleSgt(stream);
               }},
              {"sst", [this](std::istringstream &stream) {
                   handleSst(stream);
               }},
              {"seg", [this](std::istringstream &stream) {
                   handleSeg(stream);
               }},
              {"smg", [this](std::istringstream &stream) {
                   handleSmg(stream);
               }},
              {"suc", [this](std::istringstream &stream) {
                   handleSuc(stream);
               }},
              {"sbp", [this](std::istringstream &stream) {
                   handleSbp(stream);
               }},
          }
    {
    }

    int GUIProtocolHandler::parseId(const std::string &raw)
    {
        if (raw.empty()) {
            throw std::runtime_error("Invalid protocol id");
        }

        if (raw.front() == gui::idPrefix) {
            return std::stoi(raw.substr(1));
        }
        return std::stoi(raw);
    }

    std::string GUIProtocolHandler::readRemainingMessage(
        std::istringstream &stream)
    {
        std::string message;

        std::getline(stream >> std::ws, message);
        return message;
    }

    void GUIProtocolHandler::handleLine(const std::string &line)
    {
        std::istringstream stream(line);
        std::string command;

        stream >> command;

        const auto handler = _handlers.find(command);

        if (handler == _handlers.end()) {
            _state.lastServerMessage =
                "Unknown GUI protocol command: " + command;
            return;
        }

        handler->second(stream);
    }

    void GUIProtocolHandler::handleMsz(std::istringstream &stream)
    {
        stream >> _state.width >> _state.height;

        if (_state.width <= 0 || _state.height <= 0) {
            throw std::runtime_error("Invalid map size");
        }

        const std::size_t tileCount =
            static_cast<std::size_t>(_state.width) *
            static_cast<std::size_t>(_state.height);

        _state.tiles.clear();
        _state.tiles.resize(tileCount);
    }

    void GUIProtocolHandler::handleBct(std::istringstream &stream)
    {
        int x = 0;
        int y = 0;

        stream >> x >> y;

        if (x < 0 || y < 0 || x >= _state.width || y >= _state.height) {
            return;
        }

        Tile tile{};

        for (std::size_t i = 0; i < resourceCount; ++i) {
            stream >> tile.resources.at(i);
        }

        const std::size_t index =
            static_cast<std::size_t>(y) *
                static_cast<std::size_t>(_state.width) +
            static_cast<std::size_t>(x);

        if (index < _state.tiles.size()) {
            _state.tiles.at(index) = tile;
        }
    }

    void GUIProtocolHandler::handleTna(std::istringstream &stream)
    {
        std::string teamName;

        stream >> teamName;

        if (teamName.empty()) {
            return;
        }

        if (std::find(_state.teams.begin(), _state.teams.end(), teamName) ==
            _state.teams.end()) {
            _state.teams.push_back(teamName);
        }
    }

    void GUIProtocolHandler::handlePnw(std::istringstream &stream)
    {
        std::string rawId;
        Player player{};

        stream >> rawId >> player.x >> player.y >> player.orientation >>
            player.level >> player.teamName;

        player.id = parseId(rawId);
        _state.players[player.id] = player;
    }

    void GUIProtocolHandler::handlePpo(std::istringstream &stream)
    {
        std::string rawId;
        int x = 0;
        int y = 0;
        int orientation = 0;

        stream >> rawId >> x >> y >> orientation;

        const int id = parseId(rawId);

        if (!_state.players.contains(id)) {
            return;
        }

        _state.players.at(id).x = x;
        _state.players.at(id).y = y;
        _state.players.at(id).orientation = orientation;
    }

    void GUIProtocolHandler::handlePlv(std::istringstream &stream)
    {
        std::string rawId;
        int level = 0;

        stream >> rawId >> level;

        const int id = parseId(rawId);

        if (_state.players.contains(id)) {
            _state.players.at(id).level = level;
        }
    }

    void GUIProtocolHandler::handlePin(std::istringstream &stream)
    {
        std::string rawId;
        int x = 0;
        int y = 0;

        stream >> rawId >> x >> y;

        const int id = parseId(rawId);

        if (!_state.players.contains(id)) {
            return;
        }

        Player &player = _state.players.at(id);

        player.x = x;
        player.y = y;

        for (std::size_t i = 0; i < resourceCount; ++i) {
            stream >> player.inventory.at(i);
        }
    }

    void GUIProtocolHandler::handlePex(std::istringstream &stream)
    {
        std::string rawId;

        stream >> rawId;
        _state.lastAction = "Player " + std::to_string(parseId(rawId)) +
                            " expelled other players";
    }

    void GUIProtocolHandler::handlePbc(std::istringstream &stream)
    {
        std::string rawId;

        stream >> rawId;

        const int id = parseId(rawId);
        const std::string message = readRemainingMessage(stream);

        if (_state.players.contains(id)) {
            _state.players.at(id).lastBroadcast = message;
        }

        _state.lastServerMessage = message;
    }

    void GUIProtocolHandler::handlePic(std::istringstream &stream)
    {
        Incantation incantation{};
        std::string rawId;

        stream >> incantation.x >> incantation.y >> incantation.level;

        while (stream >> rawId) {
            incantation.playerIds.push_back(parseId(rawId));
        }

        _state.incantations.push_back(incantation);
    }

    void GUIProtocolHandler::handlePie(std::istringstream &stream)
    {
        int x = 0;
        int y = 0;
        int result = 0;

        stream >> x >> y >> result;

        _state.incantations.erase(
            std::remove_if(_state.incantations.begin(),
                           _state.incantations.end(),
                           [x, y](const Incantation &incantation) {
                               return incantation.x == x &&
                                      incantation.y == y;
                           }),
            _state.incantations.end());

        _state.lastAction = "Incantation result: " + std::to_string(result);
    }

    void GUIProtocolHandler::handlePfk(std::istringstream &stream)
    {
        std::string rawId;

        stream >> rawId;
        _state.lastAction = "Player " + std::to_string(parseId(rawId)) +
                            " started laying an egg";
    }

    void GUIProtocolHandler::handlePdr(std::istringstream &stream)
    {
        std::string rawId;
        int resource = 0;

        stream >> rawId >> resource;
        _state.lastAction = "Player " + std::to_string(parseId(rawId)) +
                            " dropped resource " + std::to_string(resource);
    }

    void GUIProtocolHandler::handlePgt(std::istringstream &stream)
    {
        std::string rawId;
        int resource = 0;

        stream >> rawId >> resource;
        _state.lastAction = "Player " + std::to_string(parseId(rawId)) +
                            " collected resource " + std::to_string(resource);
    }

    void GUIProtocolHandler::handlePdi(std::istringstream &stream)
    {
        std::string rawId;

        stream >> rawId;
        _state.players.erase(parseId(rawId));
    }

    void GUIProtocolHandler::handleEnw(std::istringstream &stream)
    {
        std::string rawEggId;
        std::string rawPlayerId;
        Egg egg{};

        stream >> rawEggId >> rawPlayerId >> egg.x >> egg.y;

        egg.id = parseId(rawEggId);
        egg.playerId = parseId(rawPlayerId);

        _state.eggs[egg.id] = egg;
    }

    void GUIProtocolHandler::handleEbo(std::istringstream &stream)
    {
        std::string rawEggId;

        stream >> rawEggId;
        _state.eggs.erase(parseId(rawEggId));
    }

    void GUIProtocolHandler::handleEdi(std::istringstream &stream)
    {
        std::string rawEggId;

        stream >> rawEggId;
        _state.eggs.erase(parseId(rawEggId));
    }

    void GUIProtocolHandler::handleSgt(std::istringstream &stream)
    {
        stream >> _state.timeUnit;
    }

    void GUIProtocolHandler::handleSst(std::istringstream &stream)
    {
        stream >> _state.timeUnit;
    }

    void GUIProtocolHandler::handleSeg(std::istringstream &stream)
    {
        stream >> _state.winningTeam;
    }

    void GUIProtocolHandler::handleSmg(std::istringstream &stream)
    {
        _state.lastServerMessage = readRemainingMessage(stream);
    }

    void GUIProtocolHandler::handleSuc(std::istringstream &)
    {
        _state.lastServerMessage = "Unknown command";
    }

    void GUIProtocolHandler::handleSbp(std::istringstream &)
    {
        _state.lastServerMessage = "Bad command parameter";
    }
} // namespace gui