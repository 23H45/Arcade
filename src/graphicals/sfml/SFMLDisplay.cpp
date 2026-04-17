/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** SFML graphical library
*/

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>
#include <SFML/Config.hpp>
#include "arcade/graphicals/SFMLDisplay.hpp"

namespace arcade
{
    namespace
    {
        constexpr int TILE = 30;
        constexpr float HEAD_ROT_OFFSET = 90.0f;
        constexpr float TAIL_ROT_OFFSET = 90.0f;

        const char *FONT_CANDIDATES[] = {
            "./src/asset/pacman/prstartk.ttf",
            "src/asset/pacman/prstartk.ttf",
            "./src/asset/snake/scoreboard.ttf",
            "src/asset/snake/scoreboard.ttf",
            "./src/asset/scoreboard.ttf",
            "src/asset/scoreboard.ttf",
            "/System/Library/Fonts/Supplemental/Courier New Bold.ttf",
            "/System/Library/Fonts/Supplemental/Courier New.ttf",
            "/System/Library/Fonts/Helvetica.ttc",
            "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
            "/usr/share/fonts/truetype/liberation/LiberationMono-Regular.ttf",
            "/usr/share/fonts/TTF/DejaVuSansMono.ttf",
            nullptr
        };

#if SFML_VERSION_MAJOR >= 3
        using SfKey = sf::Keyboard::Key;
# define SFK(k) sf::Keyboard::Key::k
        static sf::IntRect makeRect(int x, int y, int w, int h)
        {
            return sf::IntRect(sf::Vector2i(x, y), sf::Vector2i(w, h));
        }
#else
        using SfKey = sf::Keyboard::Key;
# define SFK(k) sf::Keyboard::k
        static sf::IntRect makeRect(int x, int y, int w, int h)
        {
            return sf::IntRect(x, y, w, h);
        }
#endif
    }

    SFMLDisplay::SFMLDisplay()
        : _fontLoaded(false), _winW(1360), _winH(820),
          _animTime(0.0f), _snakeAssetsLoaded(false),
          _pacmanAssetsLoaded(false), _pacmanSoundsLoaded(false),
          _snakeSoundsLoaded(false),
          _lastScore(0), _wasGameOver(false), _wasPacmanGame(false),
          _useChompAlt(false), _lastPacPos(0, 0), _hasLastPacPos(false),
          _lastPacDir("right"), _lastSnakeScore(0), _wasSnakeGameOver(false),
          _hasGameOverButtons(false),
          _replayBtnX(0.0f), _replayBtnY(0.0f), _replayBtnW(0.0f), _replayBtnH(0.0f),
          _menuBtnX(0.0f), _menuBtnY(0.0f), _menuBtnW(0.0f), _menuBtnH(0.0f),
          _hasPauseButtons(false),
          _pauseResumeX(0.0f), _pauseResumeY(0.0f), _pauseResumeW(0.0f), _pauseResumeH(0.0f),
          _pauseChangeX(0.0f), _pauseChangeY(0.0f), _pauseChangeW(0.0f), _pauseChangeH(0.0f),
          _pauseMenuX(0.0f), _pauseMenuY(0.0f), _pauseMenuW(0.0f), _pauseMenuH(0.0f),
          _pauseQuitX(0.0f), _pauseQuitY(0.0f), _pauseQuitW(0.0f), _pauseQuitH(0.0f)
    {
    }

    SFMLDisplay::~SFMLDisplay()
    {
        close();
    }

    void SFMLDisplay::init()
    {
#if SFML_VERSION_MAJOR >= 3
        _window.create(
            sf::VideoMode(sf::Vector2u(_winW, _winH)),
            "Arcade SFML",
            sf::Style::Titlebar | sf::Style::Close | sf::Style::Resize
        );
#else
        _window.create(
            sf::VideoMode(_winW, _winH),
            "Arcade SFML",
            sf::Style::Titlebar | sf::Style::Close | sf::Style::Resize
        );
#endif
        _window.setFramerateLimit(60);
        _window.requestFocus();

        _fontLoaded = false;
        for (int i = 0; FONT_CANDIDATES[i] != nullptr; ++i) {
#if SFML_VERSION_MAJOR >= 3
            if (_font.openFromFile(FONT_CANDIDATES[i])) {
#else
            if (_font.loadFromFile(FONT_CANDIDATES[i])) {
#endif
                _fontLoaded = true;
                break;
            }
        }

        _stars.clear();
        _stars.reserve(120);
        for (int i = 0; i < 120; ++i) {
            float x = std::fmod((i * 97.0f) + 23.0f, (float)_winW);
            float y = std::fmod((i * 57.0f) + 11.0f, (float)_winH);
            _stars.push_back(sf::Vector2f(x, y));
        }

        auto loadTexture = [](sf::Texture &tex, const char *path) {
            bool ok = tex.loadFromFile(path);
            if (ok)
                tex.setSmooth(true);
            return ok;
        };

        bool okHead      = loadTexture(_texSnakeHead, "./src/asset/snake/snake_head.png") ||
                           loadTexture(_texSnakeHead, "src/asset/snake/snake_head.png");
        bool okHeadTong  = loadTexture(_texSnakeHeadTongue, "./src/asset/snake/snake_head_tongue.png") ||
                           loadTexture(_texSnakeHeadTongue, "src/asset/snake/snake_head_tongue.png");
        bool okHeadOpen  = loadTexture(_texSnakeHeadMouthOpen, "./src/asset/snake/snake_head_mouth_open.png") ||
                           loadTexture(_texSnakeHeadMouthOpen, "src/asset/snake/snake_head_mouth_open.png");
        bool okBody      = loadTexture(_texSnakeBody, "./src/asset/snake/snake_body.png") ||
                           loadTexture(_texSnakeBody, "src/asset/snake/snake_body.png");
        bool okTail      = loadTexture(_texSnakeTail, "./src/asset/snake/snake_tail.png") ||
                           loadTexture(_texSnakeTail, "src/asset/snake/snake_tail.png");
        bool okApple     = loadTexture(_texApple, "./src/asset/snake/apple.png") ||
                           loadTexture(_texApple, "src/asset/snake/apple.png");
        bool okGrass     = loadTexture(_texGrass, "./src/asset/snake/grass.jpg") ||
                           loadTexture(_texGrass, "src/asset/snake/grass.jpg");

        _snakeAssetsLoaded = okHead && okBody && okTail && okApple && okGrass;
        if (!okHeadTong)
            _texSnakeHeadTongue = _texSnakeHead;
        if (!okHeadOpen)
            _texSnakeHeadMouthOpen = _texSnakeHead;

        bool okPacman = loadTexture(_texPacman, "./src/asset/pacman/pacman.png") ||
                        loadTexture(_texPacman, "src/asset/pacman/pacman.png");
        bool okGhosts = loadTexture(_texGhosts, "./src/asset/pacman/ghosts.png") ||
                        loadTexture(_texGhosts, "src/asset/pacman/ghosts.png");
        bool okTiles  = loadTexture(_texPacTileset, "./src/asset/pacman/tileset.png") ||
                        loadTexture(_texPacTileset, "src/asset/pacman/tileset.png");
        loadTexture(_texPacLogo, "./src/asset/pacman/pacman-logo.png") ||
            loadTexture(_texPacLogo, "src/asset/pacman/pacman-logo.png");
        _pacmanAssetsLoaded = okPacman && okGhosts && okTiles;

#if ARCADE_HAS_SFML_AUDIO
        auto loadSound = [](sf::SoundBuffer &buf, const char *p1, const char *p2) {
            return buf.loadFromFile(p1) || buf.loadFromFile(p2);
        };
        bool sStart = loadSound(_bufPacStart, "./src/asset/pacman/start-game.wav", "src/asset/pacman/start-game.wav");
        bool sC1    = loadSound(_bufPacChomp1, "./src/asset/pacman/chomp1.wav", "src/asset/pacman/chomp1.wav");
        bool sC2    = loadSound(_bufPacChomp2, "./src/asset/pacman/chomp2.wav", "src/asset/pacman/chomp2.wav");
        bool sLose  = loadSound(_bufPacLose, "./src/asset/pacman/pacman-lose.wav", "src/asset/pacman/pacman-lose.wav");
        bool sSiren = loadSound(_bufPacSiren, "./src/asset/pacman/siren.wav", "src/asset/pacman/siren.wav");
        bool sSnakePower = loadSound(_bufSnakePower, "./src/asset/snake/power.wav", "src/asset/snake/power.wav");
        bool sSnakeOver  = loadSound(_bufSnakeGameOver, "./src/asset/snake/gameover.wav", "src/asset/snake/gameover.wav");
        _pacmanSoundsLoaded = sStart && sC1 && sC2 && sLose && sSiren;
        _snakeSoundsLoaded = sSnakePower && sSnakeOver;
        if (_pacmanSoundsLoaded) {
            _sndPacStart = std::make_unique<sf::Sound>(_bufPacStart);
            _sndPacChomp = std::make_unique<sf::Sound>(_bufPacChomp1);
            _sndPacLose = std::make_unique<sf::Sound>(_bufPacLose);
            _sndPacSiren = std::make_unique<sf::Sound>(_bufPacSiren);
#if SFML_VERSION_MAJOR >= 3
            _sndPacSiren->setLooping(true);
#else
            _sndPacSiren->setLoop(true);
#endif
            _sndPacSiren->setVolume(25.f);
            _sndPacChomp->setVolume(50.f);
            _sndPacStart->setVolume(60.f);
            _sndPacLose->setVolume(65.f);
        }
        if (_snakeSoundsLoaded) {
            _sndSnakePower = std::make_unique<sf::Sound>(_bufSnakePower);
            _sndSnakeGameOver = std::make_unique<sf::Sound>(_bufSnakeGameOver);
            _sndSnakePower->setVolume(60.f);
            _sndSnakeGameOver->setVolume(70.f);
        }
#else
        _pacmanSoundsLoaded = false;
        _snakeSoundsLoaded = false;
#endif
    }

    void SFMLDisplay::close()
    {
#if ARCADE_HAS_SFML_AUDIO
        if (_sndPacSiren &&
            _sndPacSiren->getStatus() == sf::SoundSource::Status::Playing)
            _sndPacSiren->stop();
        if (_sndSnakePower &&
            _sndSnakePower->getStatus() == sf::SoundSource::Status::Playing)
            _sndSnakePower->stop();
        if (_sndSnakeGameOver &&
            _sndSnakeGameOver->getStatus() == sf::SoundSource::Status::Playing)
            _sndSnakeGameOver->stop();
#endif
        if (_window.isOpen())
            _window.close();
    }

    std::vector<Event> SFMLDisplay::pollEvents()
    {
        std::vector<Event> events;

#if SFML_VERSION_MAJOR >= 3
        while (const std::optional<sf::Event> evOpt = _window.pollEvent()) {
            const sf::Event &ev = *evOpt;

            if (ev.is<sf::Event::Closed>()) {
                events.push_back({Key::Quit});
                continue;
            }
            if (const auto *resized = ev.getIf<sf::Event::Resized>()) {
                _winW = resized->size.x;
                _winH = resized->size.y;
                _window.setView(sf::View(sf::FloatRect(
                    sf::Vector2f(0.0f, 0.0f),
                    sf::Vector2f((float)_winW, (float)_winH))));
                continue;
            }
            if (const auto *mouse = ev.getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left && _hasGameOverButtons) {
                    const sf::Vector2f world = _window.mapPixelToCoords(mouse->position);
                    const float mx = world.x;
                    const float my = world.y;
                    const bool inReplay = mx >= _replayBtnX && mx <= (_replayBtnX + _replayBtnW) &&
                                          my >= _replayBtnY && my <= (_replayBtnY + _replayBtnH);
                    const bool inMenu = mx >= _menuBtnX && mx <= (_menuBtnX + _menuBtnW) &&
                                        my >= _menuBtnY && my <= (_menuBtnY + _menuBtnH);
                    if (inReplay) {
                        events.push_back({Key::RestartGame});
                        continue;
                    }
                    if (inMenu) {
                        events.push_back({Key::GoToMenu});
                        continue;
                    }
                }
                if (mouse->button == sf::Mouse::Button::Left && _hasPauseButtons) {
                    const sf::Vector2f world = _window.mapPixelToCoords(mouse->position);
                    const float mx = world.x;
                    const float my = world.y;
                    const bool inResume = mx >= _pauseResumeX && mx <= (_pauseResumeX + _pauseResumeW) &&
                                          my >= _pauseResumeY && my <= (_pauseResumeY + _pauseResumeH);
                    const bool inChange = mx >= _pauseChangeX && mx <= (_pauseChangeX + _pauseChangeW) &&
                                          my >= _pauseChangeY && my <= (_pauseChangeY + _pauseChangeH);
                    const bool inMenu = mx >= _pauseMenuX && mx <= (_pauseMenuX + _pauseMenuW) &&
                                        my >= _pauseMenuY && my <= (_pauseMenuY + _pauseMenuH);
                    const bool inQuit = mx >= _pauseQuitX && mx <= (_pauseQuitX + _pauseQuitW) &&
                                        my >= _pauseQuitY && my <= (_pauseQuitY + _pauseQuitH);
                    if (inResume) {
                        events.push_back({Key::Escape});
                        continue;
                    }
                    if (inChange) {
                        events.push_back({Key::NextGraphics});
                        continue;
                    }
                    if (inMenu) {
                        events.push_back({Key::GoToMenu});
                        continue;
                    }
                    if (inQuit) {
                        events.push_back({Key::Quit});
                        continue;
                    }
                }
            }
            const auto *keyEv = ev.getIf<sf::Event::KeyPressed>();
            if (!keyEv)
                continue;
            SfKey k = keyEv->code;
#else
        sf::Event ev;
        while (_window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) {
                events.push_back({Key::Quit});
                continue;
            }
            if (ev.type == sf::Event::Resized) {
                _winW = ev.size.width;
                _winH = ev.size.height;
                _window.setView(sf::View(sf::FloatRect(
                    sf::Vector2f(0.0f, 0.0f),
                    sf::Vector2f((float)_winW, (float)_winH))));
                continue;
            }
            if (ev.type == sf::Event::MouseButtonPressed) {
                if (ev.mouseButton.button == sf::Mouse::Left && _hasGameOverButtons) {
                    const sf::Vector2f world = _window.mapPixelToCoords(
                        sf::Vector2i(ev.mouseButton.x, ev.mouseButton.y));
                    const float mx = world.x;
                    const float my = world.y;
                    const bool inReplay = mx >= _replayBtnX && mx <= (_replayBtnX + _replayBtnW) &&
                                          my >= _replayBtnY && my <= (_replayBtnY + _replayBtnH);
                    const bool inMenu = mx >= _menuBtnX && mx <= (_menuBtnX + _menuBtnW) &&
                                        my >= _menuBtnY && my <= (_menuBtnY + _menuBtnH);
                    if (inReplay) {
                        events.push_back({Key::RestartGame});
                        continue;
                    }
                    if (inMenu) {
                        events.push_back({Key::GoToMenu});
                        continue;
                    }
                }
                if (ev.mouseButton.button == sf::Mouse::Left && _hasPauseButtons) {
                    const sf::Vector2f world = _window.mapPixelToCoords(
                        sf::Vector2i(ev.mouseButton.x, ev.mouseButton.y));
                    const float mx = world.x;
                    const float my = world.y;
                    const bool inResume = mx >= _pauseResumeX && mx <= (_pauseResumeX + _pauseResumeW) &&
                                          my >= _pauseResumeY && my <= (_pauseResumeY + _pauseResumeH);
                    const bool inChange = mx >= _pauseChangeX && mx <= (_pauseChangeX + _pauseChangeW) &&
                                          my >= _pauseChangeY && my <= (_pauseChangeY + _pauseChangeH);
                    const bool inMenu = mx >= _pauseMenuX && mx <= (_pauseMenuX + _pauseMenuW) &&
                                        my >= _pauseMenuY && my <= (_pauseMenuY + _pauseMenuH);
                    const bool inQuit = mx >= _pauseQuitX && mx <= (_pauseQuitX + _pauseQuitW) &&
                                        my >= _pauseQuitY && my <= (_pauseQuitY + _pauseQuitH);
                    if (inResume) {
                        events.push_back({Key::Escape});
                        continue;
                    }
                    if (inChange) {
                        events.push_back({Key::NextGraphics});
                        continue;
                    }
                    if (inMenu) {
                        events.push_back({Key::GoToMenu});
                        continue;
                    }
                    if (inQuit) {
                        events.push_back({Key::Quit});
                        continue;
                    }
                }
            }
            if (ev.type != sf::Event::KeyPressed)
                continue;
            SfKey k = ev.key.code;
#endif
            Event e;
            switch (k) {
                case SFK(Up): e.key = Key::Up; break;
                case SFK(Down): e.key = Key::Down; break;
                case SFK(Left): e.key = Key::Left; break;
                case SFK(Right): e.key = Key::Right; break;
#if SFML_VERSION_MAJOR >= 3
                case SFK(Enter): e.key = Key::Enter; break;
                case SFK(Backspace): e.key = Key::Backspace; break;
#else
                case SFK(Return): e.key = Key::Enter; break;
                case SFK(BackSpace): e.key = Key::Backspace; break;
#endif
                case SFK(Escape): e.key = Key::Escape; break;
                case SFK(Space): e.key = Key::Space; break;
                case SFK(Tab): e.key = Key::NextGraphics; break;
                case SFK(Num1): case SFK(Num4): e.key = Key::NextGraphics; break;
                case SFK(Num2): e.key = Key::NextGame; break;
                case SFK(Num3): e.key = Key::RestartGame; break;
                case SFK(Num5): e.key = Key::GoToMenu; break;
                case SFK(A): e.key = Key::A; break; case SFK(B): e.key = Key::B; break;
                case SFK(C): e.key = Key::C; break; case SFK(D): e.key = Key::D; break;
                case SFK(E): e.key = Key::E; break; case SFK(F): e.key = Key::F; break;
                case SFK(H): e.key = Key::H; break;
                case SFK(I): e.key = Key::I; break; case SFK(J): e.key = Key::J; break;
                case SFK(K): e.key = Key::K; break; case SFK(L): e.key = Key::L; break;
                case SFK(M): e.key = Key::M; break; case SFK(N): e.key = Key::N; break;
                case SFK(O): e.key = Key::O; break; case SFK(P): e.key = Key::P; break;
                case SFK(Q): e.key = Key::Q; break; case SFK(R): e.key = Key::R; break;
                case SFK(S): e.key = Key::S; break; case SFK(T): e.key = Key::T; break;
                case SFK(U): e.key = Key::U; break; case SFK(V): e.key = Key::V; break;
                case SFK(W): e.key = Key::W; break; case SFK(X): e.key = Key::X; break;
                case SFK(Y): e.key = Key::Y; break; case SFK(Z): e.key = Key::Z; break;
                default: e.key = Key::Unknown; break;
            }
            events.push_back(e);
        }
        return events;
    }

    void SFMLDisplay::clear()
    {
        _animTime += 0.016f;
        _window.clear(sf::Color(8, 10, 20));
    }

    sf::Color SFMLDisplay::arcadeColor(const Color &c) const
    {
        return sf::Color(c.r, c.g, c.b, c.a);
    }

    void SFMLDisplay::drawText(const std::string &text, float x, float y,
        const sf::Color &color, unsigned int size)
    {
        if (!_fontLoaded || text.empty())
            return;

#if SFML_VERSION_MAJOR >= 3
        sf::Text sfText(_font, text, size);
#else
        sf::Text sfText;
        sfText.setFont(_font);
        sfText.setString(text);
        sfText.setCharacterSize(size);
#endif
        sfText.setFillColor(color);
        sfText.setPosition(sf::Vector2f(x, y));
        _window.draw(sfText);
    }

    void SFMLDisplay::drawTextCentered(const std::string &text, float centerX, float y,
        const sf::Color &color, unsigned int size)
    {
        if (!_fontLoaded || text.empty())
            return;
#if SFML_VERSION_MAJOR >= 3
        sf::Text sfText(_font, text, size);
#else
        sf::Text sfText;
        sfText.setFont(_font);
        sfText.setString(text);
        sfText.setCharacterSize(size);
#endif
        sfText.setFillColor(color);
        sf::FloatRect b = sfText.getLocalBounds();
        sfText.setPosition(sf::Vector2f(centerX - (b.size.x / 2.0f), y));
        _window.draw(sfText);
    }

    void SFMLDisplay::renderBackdrop()
    {
        sf::VertexArray grad(sf::PrimitiveType::Triangles, 6);
        grad[0].position = sf::Vector2f(0.0f, 0.0f);
        grad[1].position = sf::Vector2f((float)_winW, 0.0f);
        grad[2].position = sf::Vector2f((float)_winW, (float)_winH);
        grad[3].position = sf::Vector2f(0.0f, 0.0f);
        grad[4].position = sf::Vector2f((float)_winW, (float)_winH);
        grad[5].position = sf::Vector2f(0.0f, (float)_winH);

        sf::Color top(15, 20, 45);
        sf::Color bot(4, 6, 14);
        grad[0].color = top;
        grad[1].color = top;
        grad[2].color = bot;
        grad[3].color = top;
        grad[4].color = bot;
        grad[5].color = bot;
        _window.draw(grad);

        for (std::size_t i = 0; i < _stars.size(); ++i) {
            float twinkle = 0.35f + 0.65f * std::sin(_animTime * 1.6f + (float)i * 0.4f);
            sf::CircleShape s(1.0f + (i % 3 == 0 ? 1.0f : 0.0f));
            s.setPosition(sf::Vector2f(
                std::fmod(_stars[i].x + _animTime * (8.0f + (i % 7)), (float)_winW),
                _stars[i].y));
            s.setFillColor(sf::Color(
                220, 230, 255, static_cast<std::uint8_t>(80 + twinkle * 150)));
            _window.draw(s);
        }

        for (int i = 0; i < 18; ++i) {
            float y = (float)i * ((float)_winH / 18.0f);
            sf::RectangleShape line(sf::Vector2f((float)_winW, 1.0f));
            line.setPosition(sf::Vector2f(0.0f, y));
            line.setFillColor(sf::Color(120, 140, 200, 12));
            _window.draw(line);
        }
    }

    void SFMLDisplay::render(const GameState &state)
    {
        _hasGameOverButtons = false;
        _hasPauseButtons = false;
        renderBackdrop();

        if (state.isMenu) {
            renderMenu(state);
            return;
        }
        if (state.isGameOver) {
            renderGameOver(state);
            return;
        }
        renderGame(state);

        if (state.isPauseMenu) {
            sf::RectangleShape overlay(sf::Vector2f((float)_winW, (float)_winH));
            overlay.setFillColor(sf::Color(5, 8, 16, 195));
            _window.draw(overlay);

            float bw = std::max(620.0f, _winW * 0.45f);
            float bh = 360.0f;
            float bx = (_winW - bw) / 2.0f;
            float by = (_winH - bh) / 2.0f;

            sf::RectangleShape panel(sf::Vector2f(bw, bh));
            panel.setPosition(sf::Vector2f(bx, by));
            panel.setFillColor(sf::Color(20, 12, 28, 245));
            panel.setOutlineThickness(4.0f);
            panel.setOutlineColor(sf::Color(255, 145, 95));
            _window.draw(panel);

            drawTextCentered("PAUSE", bx + bw / 2.0f, by + 20.0f, sf::Color(255, 210, 95), 46);
            drawText("Lib actuelle: " + state.pauseCurrentGraphical, bx + 34.0f, by + 92.0f,
                sf::Color(120, 220, 255), 24);

            if (!state.pauseSelectingGraphical) {
                const char *opts[] = {"REPRENDRE", "CHANGER LIB", "MENU", "QUITTER"};
                for (int i = 0; i < 4; ++i) {
                    bool selected = (state.pauseOption == i);
                    float oy = by + 132.0f + i * 46.0f;
                    sf::RectangleShape b(sf::Vector2f(bw - 80.0f, 40.0f));
                    b.setPosition(sf::Vector2f(bx + 40.0f, oy));
                    b.setFillColor(selected ? sf::Color(75, 230, 140, 75) : sf::Color(80, 100, 130, 45));
                    b.setOutlineThickness(2.0f);
                    b.setOutlineColor(selected ? sf::Color(130, 255, 170) : sf::Color(110, 140, 180));
                    _window.draw(b);
                    drawTextCentered(opts[i], bx + bw / 2.0f, oy + 5.0f,
                        selected ? sf::Color(130, 255, 170) : sf::Color(205, 220, 255), 30);
                }
                drawTextCentered("UP/DOWN + ENTER | ESC pour reprendre", bx + bw / 2.0f, by + bh - 32.0f,
                    sf::Color(170, 200, 240), 18);

                _hasPauseButtons = true;
                _pauseResumeX = bx + 40.0f; _pauseResumeY = by + 132.0f; _pauseResumeW = bw - 80.0f; _pauseResumeH = 40.0f;
                _pauseChangeX = bx + 40.0f; _pauseChangeY = by + 178.0f; _pauseChangeW = bw - 80.0f; _pauseChangeH = 40.0f;
                _pauseMenuX = bx + 40.0f; _pauseMenuY = by + 224.0f; _pauseMenuW = bw - 80.0f; _pauseMenuH = 40.0f;
                _pauseQuitX = bx + 40.0f; _pauseQuitY = by + 270.0f; _pauseQuitW = bw - 80.0f; _pauseQuitH = 40.0f;
            } else {
                drawTextCentered("CHOISIS TA LIB", bx + bw / 2.0f, by + 130.0f, sf::Color(255, 200, 120), 28);
                const int count = (int)state.pauseGraphicalNames.size();
                const int visible = std::min(count, 4);
                for (int i = 0; i < visible; ++i) {
                    const bool selected = (i == state.pauseSelectedGraphical);
                    const float oy = by + 168.0f + i * 42.0f;
                    sf::RectangleShape b(sf::Vector2f(bw - 120.0f, 36.0f));
                    b.setPosition(sf::Vector2f(bx + 60.0f, oy));
                    b.setFillColor(selected ? sf::Color(75, 230, 140, 75) : sf::Color(80, 100, 130, 45));
                    b.setOutlineThickness(2.0f);
                    b.setOutlineColor(selected ? sf::Color(130, 255, 170) : sf::Color(110, 140, 180));
                    _window.draw(b);
                    drawTextCentered(state.pauseGraphicalNames[i], bx + bw / 2.0f, oy + 4.0f,
                        selected ? sf::Color(130, 255, 170) : sf::Color(205, 220, 255), 24);
                }
                drawTextCentered("UP/DOWN + ENTER pour appliquer | ESC retour pause",
                    bx + bw / 2.0f, by + bh - 32.0f, sf::Color(170, 200, 240), 18);
            }
        }
    }

    void SFMLDisplay::renderMenu(const GameState &state)
    {
        float pulse = 0.55f + 0.45f * std::sin(_animTime * 2.0f);
        drawTextCentered("ARCADE NEO", _winW / 2.0f, 26.0f, sf::Color(255, 120, 70), 68);
        drawTextCentered("SFML VISUAL MODE", _winW / 2.0f, 102.0f,
            sf::Color(120, 220, 255, static_cast<std::uint8_t>(170 + pulse * 70)), 24);

        float panelY = 160.0f;
        float panelH = 400.0f;
        float gap    = 18.0f;
        float margin = 72.0f;
        float panelW = (_winW - 2.0f * margin - 2.0f * gap) / 3.0f;
        float p0X    = margin;
        float p1X    = p0X + panelW + gap;
        float p2X    = p1X + panelW + gap;

        auto drawPanel = [&](float x, int idx, const std::string &title) {
            bool focused = (state.menuFocusedPanel == idx);
            sf::RectangleShape p(sf::Vector2f(panelW, panelH));
            p.setPosition(sf::Vector2f(x, panelY));
            p.setFillColor(sf::Color(12, 22, 40, 220));
            p.setOutlineThickness(3.0f);
            p.setOutlineColor(focused ? sf::Color(255, 150, 90) : sf::Color(70, 120, 170));
            _window.draw(p);
            drawText(title, x + 14.0f, panelY + 10.0f,
                focused ? sf::Color(255, 190, 120) : sf::Color(170, 210, 255), 22);
        };

        drawPanel(p0X, 0, "JEUX");
        drawPanel(p1X, 1, "GRAPHIQUES");
        drawPanel(p2X, 2, "MENU");

        // Items jeux
        for (int i = 0; i < (int)state.menuGameNames.size(); ++i) {
            bool sel = (i == state.menuSelectedGame);
            if (sel) {
                sf::RectangleShape bg(sf::Vector2f(panelW - 20.0f, 34.0f));
                bg.setPosition(sf::Vector2f(p0X + 10.0f, panelY + 50.0f + i * 36.0f));
                bg.setFillColor(sf::Color(255, 120, 70, 70));
                _window.draw(bg);
            }
            drawText((sel ? "> " : "  ") + state.menuGameNames[i], p0X + 18.0f,
                panelY + 54.0f + i * 36.0f,
                sel ? sf::Color(255, 185, 120) : sf::Color(220, 230, 255), 20);
        }

        // Items graphiques (pour lancer)
        for (int i = 0; i < (int)state.menuGraphicalNames.size(); ++i) {
            bool sel = (i == state.menuSelectedGraphical);
            if (sel) {
                sf::RectangleShape bg(sf::Vector2f(panelW - 20.0f, 34.0f));
                bg.setPosition(sf::Vector2f(p1X + 10.0f, panelY + 50.0f + i * 36.0f));
                bg.setFillColor(sf::Color(90, 220, 255, 70));
                _window.draw(bg);
            }
            drawText((sel ? "> " : "  ") + state.menuGraphicalNames[i], p1X + 18.0f,
                panelY + 54.0f + i * 36.0f,
                sel ? sf::Color(145, 235, 255) : sf::Color(220, 230, 255), 20);
        }

        // Items affichage (switch display)
        for (int i = 0; i < (int)state.menuGraphicalNames.size(); ++i) {
            bool sel = (i == state.menuSelectedSwitch);
            if (sel) {
                sf::RectangleShape bg(sf::Vector2f(panelW - 20.0f, 34.0f));
                bg.setPosition(sf::Vector2f(p2X + 10.0f, panelY + 50.0f + i * 36.0f));
                bg.setFillColor(sf::Color(180, 80, 255, 70));
                _window.draw(bg);
            }
            drawText((sel ? "> " : "  ") + state.menuGraphicalNames[i], p2X + 18.0f,
                panelY + 54.0f + i * 36.0f,
                sel ? sf::Color(220, 160, 255) : sf::Color(220, 230, 255), 20);
        }
        drawText("ENTER = changer maintenant", p2X + 12.0f, panelY + panelH - 30.0f,
            sf::Color(160, 100, 220, 180), 16);

        // Nom joueur
        float nameY = panelY + panelH + 14.0f;
        sf::RectangleShape nameBox(sf::Vector2f((float)_winW - 144.0f, 50.0f));
        nameBox.setPosition(sf::Vector2f(margin, nameY));
        nameBox.setFillColor(sf::Color(10, 18, 32, 220));
        nameBox.setOutlineThickness(2.0f);
        nameBox.setOutlineColor(state.menuWarning.empty()
            ? sf::Color(100, 170, 220) : sf::Color(220, 60, 60));
        _window.draw(nameBox);
        drawText("Pilote : " + state.menuPlayerName + "_", margin + 20.0f,
            nameY + 10.0f, sf::Color(210, 230, 255), 22);

        if (!state.menuWarning.empty())
            drawTextCentered(state.menuWarning, _winW / 2.0f, nameY + 10.0f,
                sf::Color(255, 80, 80), 18);

        // ── Scores ────────────────────────────────────────────────────────
        float scY    = nameY + 62.0f;
        float halfW  = (_winW - 144.0f) / 2.0f - 8.0f;

        sf::RectangleShape sb0(sf::Vector2f(halfW, 110.0f));
        sb0.setPosition(sf::Vector2f(margin, scY));
        sb0.setFillColor(sf::Color(10, 18, 32, 200));
        sb0.setOutlineThickness(1.5f);
        sb0.setOutlineColor(sf::Color(60, 100, 160));
        _window.draw(sb0);

        sf::RectangleShape sb1(sf::Vector2f(halfW, 110.0f));
        sb1.setPosition(sf::Vector2f(margin + halfW + 16.0f, scY));
        sb1.setFillColor(sf::Color(10, 18, 32, 200));
        sb1.setOutlineThickness(1.5f);
        sb1.setOutlineColor(sf::Color(60, 100, 160));
        _window.draw(sb1);

        drawText("-- SNAKE --",  margin + 12.0f,             scY + 6.0f,  sf::Color(255, 220, 80), 17);
        drawText("-- PACMAN --", margin + halfW + 28.0f,     scY + 6.0f,  sf::Color(255, 220, 80), 17);

        for (int i = 0; i < (int)state.menuSnakeScores.size(); ++i) {
            std::string line = std::to_string(i+1) + ". " + state.menuSnakeScores[i].name
                + "  " + std::to_string(state.menuSnakeScores[i].score);
            drawText(line, margin + 12.0f, scY + 26.0f + i * 18.0f,
                sf::Color(120, 230, 140), 15);
        }
        for (int i = 0; i < (int)state.menuPacmanScores.size(); ++i) {
            std::string line = std::to_string(i+1) + ". " + state.menuPacmanScores[i].name
                + "  " + std::to_string(state.menuPacmanScores[i].score);
            drawText(line, margin + halfW + 28.0f, scY + 26.0f + i * 18.0f,
                sf::Color(120, 210, 255), 15);
        }

        drawTextCentered("[UP/DOWN] naviguer  [LEFT/RIGHT] panneau  [ENTER] lancer/changer  [ESC] quitter",
            _winW / 2.0f, scY + 122.0f, sf::Color(170, 200, 240), 16);
    }

    void SFMLDisplay::renderGame(const GameState &state)
    {
        int mapPxW = state.mapWidth * TILE;
        int mapPxH = state.mapHeight * TILE;
        float offX = (_winW - mapPxW) / 2.0f;
        float offY = (_winH - mapPxH) / 2.0f;
        const bool isSnakeGame =
            state.gameTitle.find("Snake") != std::string::npos ||
            state.gameTitle.find("snake") != std::string::npos;
        const bool isPacmanGame =
            state.gameTitle.find("Pacman") != std::string::npos ||
            state.gameTitle.find("pacman") != std::string::npos;

#if ARCADE_HAS_SFML_AUDIO
        if (_pacmanSoundsLoaded) {
            if (isPacmanGame && !_wasPacmanGame)
                _sndPacStart->play();

            if (isPacmanGame && !state.isGameOver && _sndPacSiren->getStatus() != sf::SoundSource::Status::Playing)
                _sndPacSiren->play();
            if ((!isPacmanGame || state.isGameOver) && _sndPacSiren->getStatus() == sf::SoundSource::Status::Playing)
                _sndPacSiren->stop();

            if (isPacmanGame && state.score > _lastScore && !state.isGameOver) {
                _sndPacChomp->stop();
                if (_useChompAlt)
                    _sndPacChomp->setBuffer(_bufPacChomp2);
                else
                    _sndPacChomp->setBuffer(_bufPacChomp1);
                _useChompAlt = !_useChompAlt;
                _sndPacChomp->play();
            }

            if (isPacmanGame && state.isGameOver && !_wasGameOver)
                _sndPacLose->play();
        }
#endif
        _wasPacmanGame = isPacmanGame;
        _wasGameOver = state.isGameOver;
        _lastScore = state.score;

#if ARCADE_HAS_SFML_AUDIO
        if (_snakeSoundsLoaded) {
            if (isSnakeGame && !state.isGameOver && state.score > _lastSnakeScore) {
                _sndSnakePower->stop();
                _sndSnakePower->play();
            }
            if (isSnakeGame && state.isGameOver && !_wasSnakeGameOver) {
                _sndSnakeGameOver->stop();
                _sndSnakeGameOver->play();
            }
        }
#endif
        if (isSnakeGame) {
            _lastSnakeScore = state.score;
            _wasSnakeGameOver = state.isGameOver;
        } else {
            _lastSnakeScore = 0;
            _wasSnakeGameOver = false;
        }

        sf::RectangleShape shadow(sf::Vector2f((float)mapPxW + 18.0f, (float)mapPxH + 18.0f));
        shadow.setPosition(sf::Vector2f(offX - 6.0f, offY + 12.0f));
        shadow.setFillColor(isPacmanGame ? sf::Color(0, 0, 0, 55) : sf::Color(0, 0, 0, 80));
        _window.draw(shadow);

        sf::RectangleShape map(sf::Vector2f((float)mapPxW, (float)mapPxH));
        map.setPosition(sf::Vector2f(offX, offY));
        map.setFillColor(isPacmanGame ? sf::Color(14, 24, 46, 235) : sf::Color(7, 14, 30, 230));
        map.setOutlineThickness(3.0f);
        map.setOutlineColor(isPacmanGame ? sf::Color(115, 208, 255) : sf::Color(95, 185, 255));
        _window.draw(map);

        for (int x = 0; x <= state.mapWidth; ++x) {
            sf::RectangleShape g(sf::Vector2f(1.0f, (float)mapPxH));
            g.setPosition(sf::Vector2f(offX + x * TILE, offY));
            g.setFillColor(isPacmanGame ? sf::Color(140, 180, 240, 28) : sf::Color(110, 150, 210, 20));
            _window.draw(g);
        }
        for (int y = 0; y <= state.mapHeight; ++y) {
            sf::RectangleShape g(sf::Vector2f((float)mapPxW, 1.0f));
            g.setPosition(sf::Vector2f(offX, offY + y * TILE));
            g.setFillColor(isPacmanGame ? sf::Color(140, 180, 240, 28) : sf::Color(110, 150, 210, 20));
            _window.draw(g);
        }

        drawText("SCORE " + std::to_string(state.score), offX, offY - 44.0f,
            sf::Color(255, 170, 90), 28);
        drawTextCentered(state.gameTitle, offX + mapPxW - 130.0f, offY - 40.0f,
            sf::Color(120, 220, 255), 24);
        if (isSnakeGame && _snakeAssetsLoaded) {
            renderSnakeStyled(state, offX, offY);
            return;
        }
        if (isPacmanGame && _pacmanAssetsLoaded) {
            renderPacmanStyled(state, offX, offY);
            return;
        }

        for (const auto &d : state.drawables) {
            float px = offX + d.x * TILE;
            float py = offY + d.y * TILE;
            char ch = d.asciiChar;

            if (ch == '.') {
                sf::CircleShape pellet(2.5f);
                pellet.setFillColor(sf::Color(225, 235, 255, 220));
                pellet.setPosition(sf::Vector2f(px + 14.0f, py + 14.0f));
                _window.draw(pellet);
                continue;
            }

            sf::Color c = arcadeColor(d.color);
            if (ch == '#') c = sf::Color(95, 185, 255);
            if (ch == '*') c = sf::Color(255, 90, 90);
            if (ch == 'C') c = sf::Color(255, 210, 70);
            if (ch == 'G') c = sf::Color(255, 95, 120);
            if (ch == 'F') c = sf::Color(120, 220, 255);
            if (ch == 'o') c = sf::Color(255, 220, 110);

            if (ch == '#') {
                sf::RectangleShape wall(sf::Vector2f((float)TILE - 2.0f, (float)TILE - 2.0f));
                wall.setPosition(sf::Vector2f(px + 1.0f, py + 1.0f));
                wall.setFillColor(c);
                _window.draw(wall);
                continue;
            }

            if (ch == 'C') {
                sf::CircleShape pac(13.0f);
                pac.setPosition(sf::Vector2f(px + 2.0f, py + 2.0f));
                pac.setFillColor(c);
                _window.draw(pac);
                continue;
            }

            if (ch == 'G' || ch == 'F') {
                sf::CircleShape head(11.0f);
                head.setPosition(sf::Vector2f(px + 4.0f, py + 4.0f));
                head.setFillColor(c);
                _window.draw(head);
                sf::RectangleShape body(sf::Vector2f(22.0f, 11.0f));
                body.setPosition(sf::Vector2f(px + 4.0f, py + 15.0f));
                body.setFillColor(c);
                _window.draw(body);
                continue;
            }

            if (ch == 'O' || ch == '>' || ch == '<' || ch == '^' || ch == 'v') {
                sf::CircleShape seg(ch == 'O' ? 10.0f : 12.0f);
                seg.setPosition(sf::Vector2f(px + (ch == 'O' ? 5.0f : 3.0f), py + (ch == 'O' ? 5.0f : 3.0f)));
                seg.setFillColor(ch == 'O' ? sf::Color(95, 210, 130) : sf::Color(65, 255, 120));
                _window.draw(seg);
                if (ch != 'O')
                    drawText(std::string(1, ch), px + 9.0f, py + 2.0f, sf::Color(10, 35, 20), 18);
                continue;
            }

            sf::RectangleShape rect(sf::Vector2f((float)TILE - 4.0f, (float)TILE - 4.0f));
            rect.setPosition(sf::Vector2f(px + 2.0f, py + 2.0f));
            rect.setFillColor(c);
            _window.draw(rect);
        }
    }

    void SFMLDisplay::renderSnakeStyled(const GameState &state, float offX, float offY)
    {
        // Backdrop tiles (grass)
        for (int y = 0; y < state.mapHeight; ++y) {
            for (int x = 0; x < state.mapWidth; ++x) {
                sf::Sprite tile(_texGrass);
                tile.setPosition(sf::Vector2f(offX + x * TILE, offY + y * TILE));
                const sf::Vector2u ts = _texGrass.getSize();
                if (ts.x > 0 && ts.y > 0) {
                    tile.setScale(sf::Vector2f(
                        (float)TILE / (float)ts.x,
                        (float)TILE / (float)ts.y
                    ));
                }
                tile.setColor(sf::Color(255, 255, 255, (std::uint8_t)(140 + ((x + y) % 2) * 20)));
                _window.draw(tile);
            }
        }

        std::vector<const Drawable *> snakeParts;
        const Drawable *food = nullptr;
        for (const auto &d : state.drawables) {
            if (d.asciiChar == '*' && !food)
                food = &d;
            if (d.asciiChar == '>' || d.asciiChar == '<' ||
                d.asciiChar == '^' || d.asciiChar == 'v' ||
                d.asciiChar == 'O' || d.asciiChar == '.') {
                snakeParts.push_back(&d);
            }
        }

        auto drawSpriteCell = [&](const sf::Texture &tex, int cx, int cy, float rotationDeg, float scaleFactor) {
            sf::Sprite sp(tex);
            const sf::Vector2u sz = tex.getSize();
            if (sz.x == 0 || sz.y == 0)
                return;

            sp.setOrigin(sf::Vector2f(sz.x / 2.0f, sz.y / 2.0f));
            sp.setPosition(sf::Vector2f(
                offX + cx * TILE + TILE / 2.0f,
                offY + cy * TILE + TILE / 2.0f
            ));
            float s = ((float)TILE / (float)std::max(sz.x, sz.y)) * scaleFactor;
            sp.setScale(sf::Vector2f(s, s));
#if SFML_VERSION_MAJOR >= 3
            sp.setRotation(sf::degrees(rotationDeg));
#else
            sp.setRotation(rotationDeg);
#endif
            _window.draw(sp);
        };

        // Body + tail first (head over it)
        for (std::size_t i = 0; i < snakeParts.size(); ++i) {
            const Drawable *part = snakeParts[i];
            if (part->asciiChar == 'O')
                drawSpriteCell(_texSnakeBody, part->x, part->y, 0.0f, 1.10f);
            if (part->asciiChar == '.') {
                float rot = 0.0f;
                if (i > 0) {
                    int dx = part->x - snakeParts[i - 1]->x;
                    int dy = part->y - snakeParts[i - 1]->y;
                    if (dx > 0) rot = 0.0f;
                    else if (dx < 0) rot = 180.0f;
                    else if (dy > 0) rot = 90.0f;
                    else if (dy < 0) rot = 270.0f;
                }
                drawSpriteCell(_texSnakeTail, part->x, part->y, rot + TAIL_ROT_OFFSET, 1.00f);
            }
        }

        // Head animation
        if (!snakeParts.empty()) {
            const Drawable *head = snakeParts.front();
            const sf::Texture *headTex = &_texSnakeHead;
            float phase = std::fmod(_animTime * 6.0f, 3.0f);
            if (phase > 2.0f)
                headTex = &_texSnakeHeadTongue;
            else if (phase > 1.0f)
                headTex = &_texSnakeHeadMouthOpen;

            float rot = 0.0f;
            if (head->asciiChar == '>') rot = 0.0f;
            if (head->asciiChar == '<') rot = 180.0f;
            if (head->asciiChar == '^') rot = 270.0f;
            if (head->asciiChar == 'v') rot = 90.0f;
            drawSpriteCell(*headTex, head->x, head->y, rot + HEAD_ROT_OFFSET, 1.18f);
        }

        // Apple (slight bobbing)
        if (food) {
            sf::Sprite apple(_texApple);
            const sf::Vector2u as = _texApple.getSize();
            if (as.x > 0 && as.y > 0) {
                apple.setOrigin(sf::Vector2f(as.x / 2.0f, as.y / 2.0f));
                float bob = std::sin(_animTime * 4.0f) * 1.5f;
                apple.setPosition(sf::Vector2f(
                    offX + food->x * TILE + TILE / 2.0f,
                    offY + food->y * TILE + TILE / 2.0f + bob
                ));
                float s = ((float)TILE / (float)std::max(as.x, as.y)) * 1.10f;
                apple.setScale(sf::Vector2f(s, s));
                _window.draw(apple);
            }
        }
    }

    void SFMLDisplay::renderPacmanStyled(const GameState &state, float offX, float offY)
    {
        const float mapPxW = (float)(state.mapWidth * TILE);
        const float mapPxH = (float)(state.mapHeight * TILE);

        // Slight blue haze to lift overall brightness for Pacman.
        sf::RectangleShape haze(sf::Vector2f(mapPxW, mapPxH));
        haze.setPosition(sf::Vector2f(offX, offY));
        haze.setFillColor(sf::Color(30, 70, 130, 28));
        _window.draw(haze);

        // Optional logo accent
        if (_texPacLogo.getSize().x > 0 && _texPacLogo.getSize().y > 0) {
            sf::Sprite logo(_texPacLogo);
            logo.setPosition(sf::Vector2f(offX + 8.0f, offY + 6.0f));
            logo.setScale(sf::Vector2f(0.7f, 0.7f));
            logo.setColor(sf::Color(255, 255, 255, 160));
            _window.draw(logo);
        }

        sf::Vector2i pacPos(0, 0);
        bool hasPac = false;
        for (const auto &d : state.drawables) {
            if (d.asciiChar == 'C') {
                pacPos = sf::Vector2i(d.x, d.y);
                hasPac = true;
                break;
            }
        }

        std::string dir = _lastPacDir;
        if (hasPac) {
            if (_hasLastPacPos) {
                int dx = pacPos.x - _lastPacPos.x;
                int dy = pacPos.y - _lastPacPos.y;
                // Handle tunnel wrap-around: a large delta means crossing map border.
                if (std::abs(dx) > 1) {
                    if (dx > 0)
                        dir = "left";
                    else
                        dir = "right";
                } else if (std::abs(dy) > 1) {
                    if (dy > 0)
                        dir = "up";
                    else
                        dir = "down";
                } else if (dx > 0) {
                    dir = "right";
                } else if (dx < 0) {
                    dir = "left";
                } else if (dy > 0) {
                    dir = "down";
                } else if (dy < 0) {
                    dir = "up";
                }
            }
            _lastPacPos = pacPos;
            _hasLastPacPos = true;
        } else {
            _hasLastPacPos = false;
        }
        _lastPacDir = dir;

        int pacFrame = ((int)(_animTime * 10.0f)) % 3;
        sf::IntRect pacRect = makeRect(28, 0, 14, 14);
        if (dir == "down") {
            const sf::IntRect frames[] = {makeRect(0, 0, 14, 14), makeRect(14, 0, 14, 14), makeRect(28, 0, 14, 14)};
            pacRect = frames[pacFrame];
        } else if (dir == "left") {
            const sf::IntRect frames[] = {makeRect(0, 14, 14, 14), makeRect(14, 14, 14, 14), makeRect(28, 0, 14, 14)};
            pacRect = frames[pacFrame];
        } else if (dir == "right") {
            const sf::IntRect frames[] = {makeRect(28, 14, 14, 14), makeRect(0, 28, 14, 14), makeRect(28, 0, 14, 14)};
            pacRect = frames[pacFrame];
        } else if (dir == "up") {
            const sf::IntRect frames[] = {makeRect(14, 28, 14, 14), makeRect(28, 28, 14, 14), makeRect(28, 0, 14, 14)};
            pacRect = frames[pacFrame];
        }

        int ghostFrame = ((int)(_animTime * 8.0f)) % 2;

        for (const auto &d : state.drawables) {
            float px = offX + d.x * TILE;
            float py = offY + d.y * TILE;
            char ch = d.asciiChar;

            if (ch == '#') {
                sf::Sprite wall(_texPacTileset);
                wall.setTextureRect(makeRect(0, 0, 8, 8));
                wall.setPosition(sf::Vector2f(px, py));
                wall.setScale(sf::Vector2f((float)TILE / 8.0f, (float)TILE / 8.0f));
                wall.setColor(sf::Color(150, 210, 255, 255));
                _window.draw(wall);
                continue;
            }

            if (ch == '.' || ch == 'o') {
                sf::CircleShape p(ch == 'o' ? 4.3f : 2.6f);
                p.setFillColor(ch == 'o' ? sf::Color(255, 230, 130) : sf::Color(250, 250, 255));
                p.setPosition(sf::Vector2f(px + TILE / 2.0f - p.getRadius(), py + TILE / 2.0f - p.getRadius()));
                _window.draw(p);
                continue;
            }

            if (ch == 'D') {
                sf::RectangleShape door(sf::Vector2f((float)TILE - 4.0f, 5.0f));
                door.setPosition(sf::Vector2f(px + 2.0f, py + TILE / 2.0f));
                door.setFillColor(sf::Color(255, 130, 255, 230));
                _window.draw(door);
                continue;
            }

            if (ch == 'C') {
                sf::Sprite pac(_texPacman);
                pac.setTextureRect(pacRect);
                pac.setPosition(sf::Vector2f(px, py));
                pac.setScale(sf::Vector2f((float)TILE / 14.0f, (float)TILE / 14.0f));
                _window.draw(pac);
                continue;
            }

            if (ch == 'G') {
                sf::Sprite g(_texGhosts);
                sf::IntRect r = (ghostFrame == 0) ? makeRect(0, 28, 14, 14) : makeRect(14, 28, 14, 14);
                g.setTextureRect(r);
                g.setPosition(sf::Vector2f(px, py));
                g.setScale(sf::Vector2f((float)TILE / 14.0f, (float)TILE / 14.0f));
                _window.draw(g);
                continue;
            }

            if (ch == 'F') {
                sf::Sprite g(_texGhosts);
                sf::IntRect r = (ghostFrame == 0) ? makeRect(0, 252, 14, 14) : makeRect(14, 252, 14, 14);
                g.setTextureRect(r);
                g.setPosition(sf::Vector2f(px, py));
                g.setScale(sf::Vector2f((float)TILE / 14.0f, (float)TILE / 14.0f));
                _window.draw(g);
                continue;
            }
        }
    }

    void SFMLDisplay::renderGameOver(const GameState &state)
    {
        renderGame(state);

        sf::RectangleShape overlay(sf::Vector2f((float)_winW, (float)_winH));
        overlay.setFillColor(sf::Color(5, 8, 16, 185));
        _window.draw(overlay);

        float pulse = 0.95f + 0.05f * std::sin(_animTime * 4.0f);
        float bw = std::max(620.0f, 620.0f * pulse);
        float bh = 300.0f;
        float bx = (_winW - bw) / 2.0f;
        float by = (_winH - bh) / 2.0f;

        sf::RectangleShape panel(sf::Vector2f(bw, bh));
        panel.setPosition(sf::Vector2f(bx, by));
        panel.setFillColor(sf::Color(20, 12, 28, 240));
        panel.setOutlineThickness(4.0f);
        panel.setOutlineColor(
            state.hasWon
                ? sf::Color(90, 255, 140)
                : sf::Color(255, 120, 90)
        );
        _window.draw(panel);

        const std::string gameOverTitle = state.hasWon ? "MISSION COMPLETE" : "SYSTEM FAILURE";
        unsigned int titleSize = 44;
        if (_fontLoaded) {
            const float maxTitleWidth = bw - 60.0f;
            while (titleSize > 26) {
#if SFML_VERSION_MAJOR >= 3
                sf::Text probe(_font, gameOverTitle, titleSize);
#else
                sf::Text probe;
                probe.setFont(_font);
                probe.setString(gameOverTitle);
                probe.setCharacterSize(titleSize);
#endif
                const float w = probe.getLocalBounds().size.x;
                if (w <= maxTitleWidth)
                    break;
                --titleSize;
            }
        }

        drawTextCentered(gameOverTitle,
            bx + bw / 2.0f, by + 30.0f,
            state.hasWon
                ? sf::Color(120, 255, 165)
                : sf::Color(255, 140, 100),
            titleSize);
        drawTextCentered("Score : " + std::to_string(state.score),
            bx + bw / 2.0f, by + 102.0f,
            sf::Color(255, 220, 130), 34);

        auto drawBtn = [&](float y, const std::string &txt, bool selected) {
            sf::RectangleShape b(sf::Vector2f(bw - 150.0f, 46.0f));
            b.setPosition(sf::Vector2f(bx + 75.0f, y));
            b.setFillColor(selected ? sf::Color(90, 230, 130, 70) : sf::Color(80, 100, 130, 40));
            b.setOutlineThickness(2.0f);
            b.setOutlineColor(selected ? sf::Color(130, 255, 170) : sf::Color(110, 140, 180));
            _window.draw(b);
            drawTextCentered(txt, bx + bw / 2.0f, y + 8.0f,
                selected ? sf::Color(130, 255, 170) : sf::Color(205, 220, 255),
                30);
        };

        drawBtn(by + 165.0f, "REJOUER", state.gameOverOption == 0);
        drawBtn(by + 220.0f, "MENU", state.gameOverOption == 1);

        _hasGameOverButtons = true;
        _replayBtnX = bx + 75.0f;
        _replayBtnY = by + 165.0f;
        _replayBtnW = bw - 150.0f;
        _replayBtnH = 46.0f;
        _menuBtnX = bx + 75.0f;
        _menuBtnY = by + 220.0f;
        _menuBtnW = bw - 150.0f;
        _menuBtnH = 46.0f;
    }

    void SFMLDisplay::display()
    {
        _window.display();
    }

    std::string SFMLDisplay::getName() const
    {
        return "sfml";
    }
}
