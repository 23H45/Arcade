/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Menu game implementation
*/

#include <filesystem>
#include <fstream>
#include <sstream>
#include <algorithm>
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
        _playerName.clear();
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
                if (_playerName.empty()) {
                    _state.menuWarning = "  Entrez votre pseudo avant de lancer !";
                } else {
                    _state.menuWarning.clear();
                    if (!_gameLibs.empty())
                        _state.requestedGame = _gameLibs[_selectedGame];
                    if (n > 0)
                        _state.requestedGraphical = _graphicalLibs[_selectedGraphical];
                    _state.playerName = _playerName;
                }
            }
        } else if (event.key == Key::Backspace) {
            if (!_playerName.empty())
                _playerName.pop_back();
            _state.menuWarning.clear();
        } else {
            int k = static_cast<int>(event.key);
            int a = static_cast<int>(Key::A);
            int z = static_cast<int>(Key::Z);
            if (k >= a && k <= z) {
                if ((int)_playerName.size() < 12)
                    _playerName += static_cast<char>('a' + (k - a));
                _state.menuWarning.clear();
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

    static std::vector<GameState::ScoreEntry> loadTopScores(const std::string &game, int n)
    {
        std::vector<GameState::ScoreEntry> result;
        std::ifstream f("./scores.dat");
        if (!f.is_open()) return result;

        struct Raw { std::string name; int score; };
        std::vector<Raw> all;

        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::istringstream ss(line);
            std::string g, nm, sc;
            if (!std::getline(ss, g, ':')) continue;
            if (!std::getline(ss, nm, ':')) continue;
            if (!std::getline(ss, sc))     continue;
            if (g != game) continue;
            try { all.push_back({nm, std::stoi(sc)}); } catch (...) {}
        }
        std::sort(all.begin(), all.end(),
            [](const Raw &a, const Raw &b){ return a.score > b.score; });
        for (int i = 0; i < n && i < (int)all.size(); ++i)
            result.push_back({all[i].name, all[i].score});
        return result;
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
        _state.menuPlayerName = _playerName;

        _state.menuSnakeScores  = loadTopScores("Snake",  5);
        _state.menuPacmanScores = loadTopScores("Pacman", 5);
    }
}
