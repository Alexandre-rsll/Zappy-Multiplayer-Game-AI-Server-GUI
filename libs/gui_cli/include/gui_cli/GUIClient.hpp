#include <poll.h>

#include <string>
#include <vector>

#include "gui_cli/GUIConfig.hpp"

namespace gui {

    class GUIClient {
    public:
        explicit GUIClient(const GUIConfig &config);
        ~GUIClient();

        void run();

    private:
        int _socketFd = -1;
        bool _running = true;
        std::vector<pollfd> _pollFds;
        std::string _buffer;

        void connectToServer(const GUIConfig &config);
        void setupPollFds();

        void authenticate();
        void sendLine(const std::string &line) const;

        void handleServerData();
        static void handleLine(const std::string &line);
    };

} // namespace gui
