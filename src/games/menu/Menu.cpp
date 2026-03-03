/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Menu game implementation
*/

#include <filesystem>
#include <dlfcn.h>
#include "arcade/games/Menu.hpp"

namespace arcade
{
    static std::string libBasename(const std::string &path)
    {
        auto pos = path.find_last_of("/\\");
        std::string name = (pos == std::string::npos) ? path : path.substr(pos + 1);
        if (name.rfind("arcade_", 0) == 0)
            name = name.substr(7);
        auto dot = name.rfind('.');
        if (dot != std::string::npos)
            name = name.substr(0, dot);
        return name;
    }

    Menu::Menu()
        : _selectedGame(0), _selectedGraphical(0), _selectedSwitch(0), _focusedPanel(0)
    {}

    void Menu::init()
    {
        _selectedGame = 0;
        _selectedGraphical = 0;
        _selectedSwitch = 0;
        _focusedPanel = 0;
        _state = GameState{};

        _gameLibs.clear();
        _graphicalLibs.clear();

        const std::string libDir = "./lib";
        if (!std::filesystem::exists(libDir))
            return buildDrawables();

        for (const auto &entry : std::filesystem::directory_iterator(libDir)) {
            const std::string path = entry.path().string();
            const auto ext = entry.path().extension();
            if (ext != ".so" && ext != ".dylib")
                continue;
            if (path.find("arcade_menu") != std::string::npos)
                continue;

            void *h = dlopen(path.c_str(), RTLD_LAZY);
            if (!h) continue;

            using gettype_t = const char *(*)();
            void *sym = dlsym(h, "getType");
            if (!sym) { dlclose(h); continue; }

            std::string type = reinterpret_cast<gettype_t>(sym)();
            if (type == "game")
                _gameLibs.push_back(path);
            else if (type == "graphical")
                _graphicalLibs.push_back(path);

            dlclose(h);
        }
        buildDrawables();
    }

    void Menu::setLibLists(
        const std::vector<std::string> &games,
        const std::vector<std::string> &graphics
    )
    {
        _gameLibs = games;
        _graphicalLibs = graphics;
        buildDrawables();
    }

    void Menu::handleEvent(const Event &event)
    {
        _state.requestedGame.clear();
        _state.requestedGraphical.clear();

        const int n = (int)_graphicalLibs.size();
        if (event.key == Key::Up) {
            if (_focusedPanel == 0 && !_gameLibs.empty())
                _selectedGame = (_selectedGame - 1 + (int)_gameLibs.size()) % (int)_gameLibs.size();
            else if (_focusedPanel == 1 && n > 0)
                _selectedGraphical = (_selectedGraphical - 1 + n) % n;
            else if (_focusedPanel == 2 && n > 0)
                _selectedSwitch = (_selectedSwitch - 1 + n) % n;
        } else if (event.key == Key::Down) {
            if (_focusedPanel == 0 && !_gameLibs.empty())
                _selectedGame = (_selectedGame + 1) % (int)_gameLibs.size();
            else if (_focusedPanel == 1 && n > 0)
                _selectedGraphical = (_selectedGraphical + 1) % n;
            else if (_focusedPanel == 2 && n > 0)
                _selectedSwitch = (_selectedSwitch + 1) % n;
        } else if (event.key == Key::Left || event.key == Key::Right) {
            _focusedPanel = (_focusedPanel + 1) % 3;
        } else if (event.key == Key::Enter) {
            if (_focusedPanel == 2) {
                if (n > 0)
                    _state.requestedGraphical = _graphicalLibs[_selectedSwitch];
            } else {
                if (!_gameLibs.empty())
                    _state.requestedGame = _gameLibs[_selectedGame];
                if (n > 0)
                    _state.requestedGraphical = _graphicalLibs[_selectedGraphical];
            }
        }
        buildDrawables();
    }

    void Menu::update(float /*deltaTime*/)
    {}

    GameState Menu::getState() const
    {
        return _state;
    }

    std::string Menu::getName() const
    {
        return "menu";
    }

    void Menu::buildDrawables()
    {
        _state.drawables.clear();
        _state.gameTitle  = "ARCADE";
        _state.isMenu     = true;

        _state.menuGameNames.clear();
        for (const auto &g : _gameLibs)
            _state.menuGameNames.push_back(libBasename(g));

        _state.menuGraphicalNames.clear();
        for (const auto &g : _graphicalLibs)
            _state.menuGraphicalNames.push_back(libBasename(g));

        _state.menuSelectedGame = _selectedGame;
        _state.menuSelectedGraphical = _selectedGraphical;
        _state.menuSelectedSwitch = _selectedSwitch;
        _state.menuFocusedPanel = _focusedPanel;
    }
}
