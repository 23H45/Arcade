/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** SFML graphical library
*/

#ifndef ARCADE_SFML_DISPLAY_HPP
#define ARCADE_SFML_DISPLAY_HPP

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include "arcade/IGraphical.hpp"

#ifndef ARCADE_HAS_SFML_AUDIO
#define ARCADE_HAS_SFML_AUDIO 0
#endif

#if ARCADE_HAS_SFML_AUDIO
#include <SFML/Audio.hpp>
#endif

namespace arcade
{
    class SFMLDisplay : public IGraphical {
    public:
        SFMLDisplay();
        ~SFMLDisplay();

        void init() override;
        void close() override;
        std::vector<Event> pollEvents() override;
        void clear() override;
        void render(const GameState &state) override;
        void display() override;
        std::string getName() const override;

    private:
        void renderMenu(const GameState &state);
        void renderGame(const GameState &state);
        void renderGameOver(const GameState &state);
        void renderBackdrop();
        void renderSnakeStyled(const GameState &state, float offX, float offY);
        void renderPacmanStyled(const GameState &state, float offX, float offY);
        void drawText(const std::string &text, float x, float y,
        const sf::Color &color, unsigned int size = 18);
        void drawTextCentered(const std::string &text, float centerX, float y,
        const sf::Color &color, unsigned int size = 18);
        sf::Color arcadeColor(const Color &c) const;

        sf::RenderWindow _window;
        sf::Font _font;
        bool _fontLoaded;
        unsigned int _winW;
        unsigned int _winH;
        float _animTime;
        std::vector<sf::Vector2f> _stars;

        sf::Texture _texSnakeHead;
        sf::Texture _texSnakeHeadTongue;
        sf::Texture _texSnakeHeadMouthOpen;
        sf::Texture _texSnakeBody;
        sf::Texture _texSnakeTail;
        sf::Texture _texApple;
        sf::Texture _texGrass;
        bool _snakeAssetsLoaded;

        sf::Texture _texPacman;
        sf::Texture _texGhosts;
        sf::Texture _texPacTileset;
        sf::Texture _texPacLogo;
        bool _pacmanAssetsLoaded;

#if ARCADE_HAS_SFML_AUDIO
        sf::SoundBuffer _bufPacStart;
        sf::SoundBuffer _bufPacChomp1;
        sf::SoundBuffer _bufPacChomp2;
        sf::SoundBuffer _bufPacLose;
        sf::SoundBuffer _bufPacSiren;
        sf::SoundBuffer _bufSnakePower;
        sf::SoundBuffer _bufSnakeGameOver;
        std::unique_ptr<sf::Sound> _sndPacStart;
        std::unique_ptr<sf::Sound> _sndPacChomp;
        std::unique_ptr<sf::Sound> _sndPacLose;
        std::unique_ptr<sf::Sound> _sndPacSiren;
        std::unique_ptr<sf::Sound> _sndSnakePower;
        std::unique_ptr<sf::Sound> _sndSnakeGameOver;
#endif
        bool _pacmanSoundsLoaded;
        bool _snakeSoundsLoaded;

        int _lastScore;
        bool _wasGameOver;
        bool _wasPacmanGame;
        bool _useChompAlt;
        sf::Vector2i _lastPacPos;
        bool _hasLastPacPos;
        std::string _lastPacDir;
        int _lastSnakeScore;
        bool _wasSnakeGameOver;

        bool _hasGameOverButtons;
        float _replayBtnX;
        float _replayBtnY;
        float _replayBtnW;
        float _replayBtnH;
        float _menuBtnX;
        float _menuBtnY;
        float _menuBtnW;
        float _menuBtnH;

        bool _hasPauseButtons;
        float _pauseResumeX;
        float _pauseResumeY;
        float _pauseResumeW;
        float _pauseResumeH;
        float _pauseChangeX;
        float _pauseChangeY;
        float _pauseChangeW;
        float _pauseChangeH;
        float _pauseMenuX;
        float _pauseMenuY;
        float _pauseMenuW;
        float _pauseMenuH;
        float _pauseQuitX;
        float _pauseQuitY;
        float _pauseQuitW;
        float _pauseQuitH;
    };
}

#endif // ARCADE_SFML_DISPLAY_HPP
