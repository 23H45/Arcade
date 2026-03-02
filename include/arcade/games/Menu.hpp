/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Menu game - standalone IGame library
*/

#ifndef ARCADE_MENU_HPP
#define ARCADE_MENU_HPP

#include <string>
#include <vector>
#include "arcade/IGame.hpp"

namespace arcade
{
    class Menu : public IGame
    {
    public:
        Menu();
        ~Menu() override = default;

        void init() override;
        void handleEvent(const Event &event) override;
        void update(float deltaTime) override;
        GameState getState() const override;
        std::string getName() const override;

        void setLibLists(
            const std::vector<std::string> &games,
            const std::vector<std::string> &graphics
        );

    private:
        void buildDrawables();

        std::vector<std::string> _gameLibs;
        std::vector<std::string> _graphicalLibs;

        int _selectedGame;
        int _selectedGraphical;
        int _selectedSwitch;   // 3rd panel
        int _focusedPanel;     // 0 = jeux, 1 = graphiques, 2 = affichage
        std::string _playerName;

        GameState _state;
    };
}

#endif // ARCADE_MENU_HPP
