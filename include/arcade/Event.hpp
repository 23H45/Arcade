/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Abstract event types for input handling
*/

#ifndef ARCADE_EVENT_HPP
#define ARCADE_EVENT_HPP

namespace arcade
{

    enum class Key
    {
        Up,
        Down,
        Left,
        Right,
        Enter,
        Escape,
        Space,
        Backspace,
        Tab,
        // Letters for name input
        A, B, C, D, E, F, G, H, I, J, K, L, M,
        N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
        // System controls (intercepted by core, never sent to games)
        NextGraphics,
        NextGame,
        RestartGame,
        GoToMenu,
        Quit,
        // Mouse
        MouseLeft,
        MouseRight,
        Unknown
    };

    struct Event
    {
        Key key = Key::Unknown;

        int mouseX = 0;
        int mouseY = 0;
    };
}

#endif // ARCADE_EVENT_HPP