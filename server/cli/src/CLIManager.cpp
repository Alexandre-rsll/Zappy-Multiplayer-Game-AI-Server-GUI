/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** CLIManager file
*/

#include "CLIManager.hpp"

namespace cli {
    CLIManager::CLIManager() : _logger(logger::classicOut)
    {

    }

    const CLIOptionConfig &CLIManager::getConfig(const std::string &key) const
    {
        return _results.at(key);
    }

    bool CLIManager::hasConfig(const std::string &key) const
    {
        return _results.contains(key);
    }

    bool CLIManager::parse(const std::vector<std::string> &params)
    {
        std::unordered_map<std::string, const CLIOption *> optionByKey;

        _results.clear();

        for (const auto &option : _options) {
            optionByKey["-" + option.key] = &option;
        }

        for (std::size_t i = 0; i < params.size(); ++i) {
            const std::string &param = params[i];

            if (param == "--help" || param == "-h") {
                printHelp(std::cout);
                return false;
            }
            if (!optionByKey.contains(param))
                throw CLIManagerException("Unknown CLI option: " + param);

            const CLIOption *option = optionByKey.at(param);
            std::optional<std::string> value = std::nullopt;
            if (option->hasMultipleValues) {
                std::vector<std::string> values;
                std::size_t j = i + 1;

                while (j < params.size() && !optionByKey.contains(params[j])) {
                    values.push_back(params[j]);
                    ++j;
                }

                if (values.empty())
                    throw CLIManagerException("Missing value for option: " + param);

                _results[option->key] = CLIOptionConfig(option->key, true, values);
                i = j - 1;
                continue;
            }
            if (option->hasValue) {
                if (i + 1 >= params.size())
                    throw CLIManagerException("Missing value for option: " + param);

                const std::string &next = params[i + 1];

                if (optionByKey.contains(next))
                    throw CLIManagerException("Missing value for option: " + param);

                value = next;
                ++i;
            }

            _results[option->key] = CLIOptionConfig(option->key, true, value);
        }

        for (const auto &option : _options) {
            if (_results.contains(option.key))
                continue;

            if (!option.isOptional)
                throw CLIManagerException("Missing required option: -" + option.key);

            _results[option.key] = CLIOptionConfig(
                option.key,
                false,
                option.defaultValue
            );
        }
        return true;
    }

    void CLIManager::printHelp(std::ostream &stream) const noexcept
    {
        stream << "USAGE: ./zappy_server" << std::endl;
        for (auto &option : _options) {
            stream << " -" << option.key << " " << option.description;
        }
    }

    void CLIManager::registerConfigOption(const CLIOption &configOption)
    {
        _options.push_back(configOption);
        _logger.info() << "config option '" << configOption.key << "' registered." << std::endl;
    }
}