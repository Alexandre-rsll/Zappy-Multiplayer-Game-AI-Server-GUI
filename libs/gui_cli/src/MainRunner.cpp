
#include <iostream>
#include <string>
#include <vector>

#include "cli/CLIManager.hpp"
#include "gui_cli/GUIClient.hpp"
#include "gui_cli/GUIConfig.hpp"
#include "gui_cli/MainRunner.hpp"

namespace gui {
    static void registerOptions(cli::CLIManager &manager)
    {
        manager.registerConfigOption(cli::CLIOptionBuilder()
                                         .setKey("p")
                                         .setDescription("port")
                                         .setIsOptional(false)
                                         .setHasValue(true)
                                         .build());

        manager.registerConfigOption(cli::CLIOptionBuilder()
                                         .setKey("h")
                                         .setDescription("machine")
                                         .setIsOptional(false)
                                         .setHasValue(true)
                                         .build());
    }

    static std::string getRequiredValue(const cli::CLIManager &manager,
                                        const std::string &key)
    {
        const auto &config = manager.getConfig(key);

        if (!config.value.has_value()) {
            throw std::runtime_error("Missing value for option: -" + key);
        }
        return *config.value;
    }

    static std::size_t getRequiredSizeT(const cli::CLIManager &manager,
                                        const std::string &key)
    {
        return getRequiredValue(manager, key);
    }

    static GUIConfig buildConfig(const cli::CLIManager &manager)
    {
        GUIConfig config{};

        config.port = std::stoi(getRequiredSizeT(manager, "p"));
        config.machine = getRequiredValue(manager, "h");
        if (config.port <= 0) {
            throw std::runtime_error("Port must be positive");
        }
        return config;
    }

    int MainRunner::run(int ac, char **av)
    {
        try {
            cli::CLIManager manager;
            std::vector<std::string> params(av + 1, av + ac);

            registerOptions(manager);
            if (!manager.parse(params)) {
                return 0;
            }
            GUIConfig config = buildConfig(manager);
            GUIClient client(config);
            client.run();
        } catch (const std::exception &exception) {
            std::cerr << exception.what() << std::endl;
            return gui::endpointFailure;
        }
        return 0;
    }
} // namespace gui
