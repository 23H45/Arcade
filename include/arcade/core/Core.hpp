/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Core orchestrator
*/

#ifndef ARCADE_CORE_HPP
#define ARCADE_CORE_HPP

#include <string>
#include <vector>
#include <memory>
#include "arcade/IGame.hpp"
#include "arcade/IGraphical.hpp"
#include "arcade/core/DLLoader.hpp"

namespace arcade
{
    class Core {
    public:
        explicit Core(const std::string &initialLib);
        ~Core();

        void run();

    private:
        void loadLibs();
        void switchGraphical(const std::string &path);
        void switchGame(const std::string &path);
        void goToMenu();
        void handleCoreEvents(const std::vector<Event> &events);

        IGraphical *_graphical;
        IGame *_game;
        std::unique_ptr<DLLoader> _graphicalLoader;
        std::unique_ptr<DLLoader> _gameLoader;
        std::string _menuLib;
        std::vector<std::string>  _graphicalLibs;
        std::vector<std::string>  _gameLibs;
        bool _running;
        bool _inMenu;
        std::string _currentGraphicalPath;
        std::string _playerName;
        bool _scoreSaved;
    };
}

#endif // ARCADE_CORE_HPP
