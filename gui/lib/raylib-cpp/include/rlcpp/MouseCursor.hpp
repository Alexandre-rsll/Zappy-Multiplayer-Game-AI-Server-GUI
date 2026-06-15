/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** MouseCursor
*/

#ifndef ZAPPYHPP
    #define ZAPPYHPP

namespace rlcpp {
    enum class MouseCursor {
        Default       = 0,     // Default pointer shape
        Arrow         = 1,     // Arrow shape
        IBeam         = 2,     // Text writing cursor shape
        Crosshair     = 3,     // Cross shape
        PointingHand  = 4,     // Pointing hand cursor
        ResideEW      = 5,     // Horizontal resize/move arrow shape
        ResizeNS      = 6,     // Vertical resize/move arrow shape
        ResizeNWSE    = 7,     // Top-left to bottom-right diagonal resize/move arrow shape
        ResizeNESW    = 8,     // The top-right to bottom-left diagonal resize/move arrow shape
        ResizeAll     = 9,     // The omnidirectional resize/move cursor shape
        NotAllowed    = 10     // The operation-not-allowed shape
    };
}

#endif //ZAPPYHPP
