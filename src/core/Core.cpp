/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Core orchestrator implementation
*/

#include <filesystem>
#include <chrono>
#include <algorithm>
#include <cstdlib>
#include "arcade/core/Core.hpp"
#include "arcade/ArcadeException.hpp"
#include "arcade/Scoreboard.hpp"

namespace arcade
{
    namespace
    {
        constexpr const char *LIB_DIR = "./lib";

        void focusTerminalForNcurses()
        {
#if defined(__APPLE__)
            const char *termProgram = std::getenv("TERM_PROGRAM");
            if (!termProgram)
                return;

            std::string cmd;
            std::string p(termProgram);
            if (p == "Apple_Terminal") {
                cmd = "osascript -e 'tell application \"Terminal\" to activate' >/dev/null 2>&1";
            } else if (p == "iTerm.app") {
                cmd = "osascript -e 'tell application \"iTerm\" to activate' >/dev/null 2>&1";
            } else if (p == "vscode") {
                cmd = "osascript -e 'tell application \"Visual Studio Code\" to activate' >/dev/null 2>&1";
            }

            if (!cmd.empty())
                std::system(cmd.c_str());
#endif
        }
    }

    Core::Core(const std::string &initialLib)
        : _graphical(nullptr), _game(nullptr),
          _running(false), _inMenu(true),
          _isPaused(false), _pauseOption(0),
          _pauseSelectingGraphical(false), _pauseSelectedGraphical(0),
          _scoreSaved(false)
    {
        loadLibs();

        if (_graphicalLibs.empty())
            throw CoreException("No graphical library found in ./lib");

        std::string startLib = _graphicalLibs[0];
        for (const auto &lib : _graphicalLibs)
            if (lib == initialLib) { startLib = lib; break; }

        switchGraphical(startLib);
        goToMenu();
    }

    Core::~Core()
    {
        if (_game) delete _game;
        if (_graphical) {
            _graphical->close();
            delete _graphical;
        }
    }

    void Core::loadLibs()
    {
        if (!std::filesystem::exists(LIB_DIR))
            return;

        for (const auto &entry : std::filesystem::directory_iterator(LIB_DIR)) {
            const std::string path = entry.path().string();

            if (entry.path().extension() != ".so" &&
                entry.path().extension() != ".dylib")
                continue;

            if (path.find("arcade_menu") != std::string::npos) {
                _menuLib = path;
                continue;
            }

            try {
                DLLoader loader(path);
                std::string type = loader.getType();
                if (type == "graphical")
                    _graphicalLibs.push_back(path);
                else if (type == "game")
                    _gameLibs.push_back(path);
            } catch (const ArcadeException &) {
                continue;
            }
        }
    }

    void Core::run()
    {
        if (!_graphical)
            throw CoreException("No graphical backend loaded");

        _running = true;
        auto prev = std::chrono::steady_clock::now();

        while (_running) {
            auto now = std::chrono::steady_clock::now();
            float dt = std::chrono::duration<float>(now - prev).count();
            prev = now;

            auto events = _graphical->pollEvents();
            const bool pausedAtFrameStart = _isPaused;
            handleCoreEvents(events);
            if (_game && !_isPaused && !pausedAtFrameStart)
                for (const auto &e : events)
                    if (!isCoreOnlyEvent(e))
                        _game->handleEvent(e);

            if (_game) {
                if (!_isPaused)
                    _game->update(dt);
                GameState state = _game->getState();

                if (!state.requestedGame.empty()) {
                    _playerName = state.playerName;
                    if (!state.requestedGraphical.empty())
                        switchGraphical(state.requestedGraphical);
                    switchGame(state.requestedGame);
                    continue;
                }
                if (!state.requestedGraphical.empty() && state.requestedGame.empty()) {
                    switchGraphical(state.requestedGraphical);
                    goToMenu();
                    continue;
                }
                if (state.goToMenu)
                    goToMenu();

                if (_isPaused && !_inMenu) {
                    state.isPauseMenu = true;
                    state.pauseOption = _pauseOption;
                    state.pauseCurrentGraphical = libDisplayName(_currentGraphicalPath);
                    state.pauseGraphicalNames.clear();
                    for (const auto &lib : _graphicalLibs)
                        state.pauseGraphicalNames.push_back(libDisplayName(lib));
                    state.pauseSelectingGraphical = _pauseSelectingGraphical;
                    state.pauseSelectedGraphical = _pauseSelectedGraphical;
                }

                if (!_inMenu && state.isGameOver && !_scoreSaved
                        && !_playerName.empty() && state.score > 0) {
                    std::string gameName = state.gameTitle;
                    auto sp = gameName.find(' ');
                    if (sp != std::string::npos)
                        gameName = gameName.substr(0, sp);
                    Scoreboard::save(_playerName, gameName, state.score);
                    _scoreSaved = true;
                }

                _graphical->clear();
                _graphical->render(state);
                _graphical->display();
            }
        }
    }

    void Core::goToMenu()
    {
        if (_game) { delete _game; _game = nullptr; }
        _gameLoader.reset();
        if (_menuLib.empty())
            return;
        _gameLoader = std::make_unique<DLLoader>(_menuLib);
        _game = _gameLoader->getGameInstance();
        _game->init();
        _inMenu = true;
        _isPaused = false;
        _pauseSelectingGraphical = false;
    }

    void Core::switchGraphical(const std::string &path)
    {
        if (_graphical) {
            _graphical->close();
            delete _graphical;
            _graphical = nullptr;
        }
        _graphicalLoader.reset();
        _graphicalLoader = std::make_unique<DLLoader>(path);
        _graphical = _graphicalLoader->getGraphicalInstance();
        _graphical->init();
        _currentGraphicalPath = path;

        if (path.find("arcade_ncurses") != std::string::npos)
            focusTerminalForNcurses();
    }

    void Core::switchGame(const std::string &path)
    {
        _scoreSaved = false;
        if (_game) { delete _game; _game = nullptr; }
        _gameLoader.reset();
        _gameLoader = std::make_unique<DLLoader>(path);
        _game = _gameLoader->getGameInstance();
        _game->init();
        _inMenu = false;
        _isPaused = false;
        _pauseSelectingGraphical = false;
    }

    void Core::handleCoreEvents(const std::vector<Event> &events)
    {
        static int curGraph = 0;
        static int curGame  = 0;

        for (const auto &e : events) {
            if (e.key == Key::Quit) {
                _running = false;
                continue;
            }

            if (_isPaused && !_inMenu) {
                if (e.key == Key::GoToMenu) {
                    _isPaused = false;
                    _pauseSelectingGraphical = false;
                    goToMenu();
                    continue;
                }
                if (e.key == Key::NextGraphics) {
                    _pauseSelectingGraphical = true;
                    _pauseSelectedGraphical = currentGraphicalIndex();
                    continue;
                }
                if (e.key == Key::Escape) {
                    if (_pauseSelectingGraphical) {
                        _pauseSelectingGraphical = false;
                    } else {
                        _isPaused = false;
                    }
                    continue;
                }
                handlePauseMenuEvent(e);
                continue;
            }

            if (e.key == Key::Escape) {
                if (_inMenu) {
                    _running = false;
                } else {
                    _isPaused = true;
                    _pauseOption = 0;
                    _pauseSelectingGraphical = false;
                    _pauseSelectedGraphical = currentGraphicalIndex();
                }
                continue;
            }

            if (e.key == Key::GoToMenu) {
                goToMenu();
            } else if (e.key == Key::NextGraphics && !_graphicalLibs.empty()) {
                curGraph = (curGraph + 1) % (int)_graphicalLibs.size();
                switchGraphical(_graphicalLibs[curGraph]);
            } else if (e.key == Key::NextGame && !_gameLibs.empty()) {
                curGame = (curGame + 1) % (int)_gameLibs.size();
                switchGame(_gameLibs[curGame]);
            } else if (e.key == Key::RestartGame && _game && !_inMenu) {
                _game->init();
            }
        }
    }

    bool Core::isCoreOnlyEvent(const Event &event) const
    {
        return event.key == Key::NextGraphics ||
               event.key == Key::NextGame     ||
               event.key == Key::RestartGame  ||
               event.key == Key::GoToMenu     ||
               event.key == Key::Quit         ||
               event.key == Key::Escape;
    }

    std::string Core::libDisplayName(const std::string &path) const
    {
        std::filesystem::path p(path);
        return p.filename().string();
    }

    int Core::currentGraphicalIndex() const
    {
        if (_graphicalLibs.empty())
            return 0;

        auto it = std::find(_graphicalLibs.begin(), _graphicalLibs.end(), _currentGraphicalPath);
        if (it == _graphicalLibs.end())
            return 0;
        return (int)(it - _graphicalLibs.begin());
    }

    void Core::handlePauseMenuEvent(const Event &e)
    {
        if (_pauseSelectingGraphical) {
            if (_graphicalLibs.empty())
                return;
            const int n = (int)_graphicalLibs.size();
            if (e.key == Key::Up || e.key == Key::Left) {
                _pauseSelectedGraphical = (_pauseSelectedGraphical - 1 + n) % n;
                return;
            }
            if (e.key == Key::Down || e.key == Key::Right) {
                _pauseSelectedGraphical = (_pauseSelectedGraphical + 1) % n;
                return;
            }
            if (e.key == Key::Enter) {
                const int idx = std::max(0, std::min(_pauseSelectedGraphical, n - 1));
                switchGraphical(_graphicalLibs[idx]);
                _pauseSelectedGraphical = idx;
                _pauseSelectingGraphical = false;
            }
            return;
        }

        if (e.key == Key::Up) {
            _pauseOption = (_pauseOption + 3) % 4;
            return;
        }
        if (e.key == Key::Down) {
            _pauseOption = (_pauseOption + 1) % 4;
            return;
        }
        if (e.key != Key::Enter)
            return;

        if (_pauseOption == 0) {
            _isPaused = false;
        } else if (_pauseOption == 1) {
            _pauseSelectingGraphical = true;
            _pauseSelectedGraphical = currentGraphicalIndex();
        } else if (_pauseOption == 2) {
            _isPaused = false;
            goToMenu();
        } else if (_pauseOption == 3) {
            _running = false;
        }
    }
}
