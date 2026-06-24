/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** MainRunner file
*/

#ifndef MAINRUNNER_HPP
#define MAINRUNNER_HPP

namespace gui {

    constexpr int endpointFailure = 84;
    constexpr int guiLoopSleepMs = 100;
    class MainRunner {
    public:
        static int run(int ac, char **av);
    };

} // namespace gui

#endif /* MAINRUNNER_HPP */
