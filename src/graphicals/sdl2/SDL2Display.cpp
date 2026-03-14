/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** SDL2 graphical library implementation
*/

#include <string>
#include <algorithm>
#include "arcade/graphicals/SDL2Display.hpp"

// ── Colour helpers ──────────────────────────────────────────────────────────
static SDL_Color sdlCol(Uint8 r, Uint8 g, Uint8 b, Uint8 a = 255)
{
    return {r, g, b, a};
}
static SDL_Color BLACK   = {0, 0, 0, 255};
static SDL_Color WHITE   = {255, 255, 255, 255};
static SDL_Color YELLOW  = {255, 220, 50, 255};
static SDL_Color CYAN    = {50, 220, 220, 255};
static SDL_Color GREEN   = {50, 220, 80, 255};
static SDL_Color RED     = {220, 50, 50, 255};
static SDL_Color MAGENTA = {200, 50, 200, 255};
static SDL_Color GRAY    = {60, 60, 60, 255};
static SDL_Color DGRAY   = {25, 25, 30, 255};

static SDL_Color arcadeColor(const arcade::Color &c)
{
    return sdlCol(c.r, c.g, c.b, c.a);
}

namespace arcade
{
    SDL2Display::SDL2Display()
        : _window(nullptr), _renderer(nullptr),
          _fontLarge(nullptr), _fontMed(nullptr), _fontSmall(nullptr),
          _winW(1280), _winH(720)
    {}

    SDL2Display::~SDL2Display()
    {
        close();
    }

    void SDL2Display::init()
    {
        SDL_Init(SDL_INIT_VIDEO);
        TTF_Init();

        _window = SDL_CreateWindow(
            "Arcade",
            SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
            _winW, _winH,
            SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
        );
        SDL_RaiseWindow(_window);
        _renderer = SDL_CreateRenderer(
            _window, -1,
            SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
        );

        // Chercher une fonte système disponible
        const char *fonts[] = {
            "/System/Library/Fonts/Supplemental/Courier New.ttf",
            "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
            "/usr/share/fonts/truetype/liberation/LiberationMono-Regular.ttf",
            "/usr/share/fonts/TTF/DejaVuSansMono.ttf",
            nullptr
        };
        std::string chosen;
        for (int i = 0; fonts[i]; ++i) {
            if (SDL_RWFromFile(fonts[i], "r")) { chosen = fonts[i]; break; }
        }
        if (chosen.empty())
            chosen = "/System/Library/Fonts/Helvetica.ttc";

        _fontLarge = TTF_OpenFont(chosen.c_str(), 48);
        _fontMed   = TTF_OpenFont(chosen.c_str(), 22);
        _fontSmall = TTF_OpenFont(chosen.c_str(), 16);
    }

    void SDL2Display::close()
    {
        if (_fontLarge) { TTF_CloseFont(_fontLarge); _fontLarge = nullptr; }
        if (_fontMed)   { TTF_CloseFont(_fontMed);   _fontMed   = nullptr; }
        if (_fontSmall) { TTF_CloseFont(_fontSmall);  _fontSmall = nullptr; }
        if (_renderer)  { SDL_DestroyRenderer(_renderer); _renderer = nullptr; }
        if (_window)    { SDL_DestroyWindow(_window);   _window   = nullptr; }
        TTF_Quit();
        SDL_Quit();
    }

    // ── Events ────────────────────────────────────────────────────────────
    std::vector<Event> SDL2Display::pollEvents()
    {
        std::vector<Event> events;
        SDL_Event sdlEv;
        while (SDL_PollEvent(&sdlEv)) {
            if (sdlEv.type == SDL_QUIT) {
                Event e; e.key = Key::Quit; events.push_back(e); continue;
            }
            if (sdlEv.type == SDL_WINDOWEVENT &&
                sdlEv.window.event == SDL_WINDOWEVENT_RESIZED) {
                _winW = sdlEv.window.data1;
                _winH = sdlEv.window.data2;
                continue;
            }
            if (sdlEv.type != SDL_KEYDOWN) continue;

            Event e;
            switch (sdlEv.key.keysym.sym) {
                case SDLK_UP: e.key = Key::Up; break;
                case SDLK_DOWN: e.key = Key::Down; break;
                case SDLK_LEFT: e.key = Key::Left; break;
                case SDLK_RIGHT: e.key = Key::Right; break;
                case SDLK_RETURN: e.key = Key::Enter; break;
                case SDLK_ESCAPE: e.key = Key::Escape; break;
                case SDLK_SPACE: e.key = Key::Space; break;
                case SDLK_TAB: e.key = Key::NextGraphics; break;
                case SDLK_BACKSPACE: e.key = Key::Backspace; break;
                case SDLK_1: case SDLK_4: e.key = Key::NextGraphics; break;
                case SDLK_2: e.key = Key::NextGame; break;
                case SDLK_3: e.key = Key::RestartGame; break;
                case SDLK_5: e.key = Key::GoToMenu; break;
                default:
                    if (sdlEv.key.keysym.sym >= SDLK_a &&
                        sdlEv.key.keysym.sym <= SDLK_z) {
                        e.key = static_cast<Key>(
                            static_cast<int>(Key::A) +
                            (sdlEv.key.keysym.sym - SDLK_a));
                    } else {
                        e.key = Key::Unknown;
                    }
                    break;
            }
            events.push_back(e);
        }
        return events;
    }

    // ── Draw helpers ──────────────────────────────────────────────────────
    void SDL2Display::drawRect(int x, int y, int w, int h, SDL_Color c)
    {
        SDL_SetRenderDrawColor(_renderer, c.r, c.g, c.b, c.a);
        SDL_Rect r{x, y, w, h};
        SDL_RenderFillRect(_renderer, &r);
    }

    void SDL2Display::drawBorder(int x, int y, int w, int h,
                                  SDL_Color c, int thick)
    {
        SDL_SetRenderDrawColor(_renderer, c.r, c.g, c.b, c.a);
        for (int t = 0; t < thick; ++t) {
            SDL_Rect r{x + t, y + t, w - 2 * t, h - 2 * t};
            SDL_RenderDrawRect(_renderer, &r);
        }
    }

    void SDL2Display::drawText(const std::string &text, int x, int y,
                                SDL_Color color, int size)
    {
        TTF_Font *font = (size >= 40) ? _fontLarge :
                         (size >= 20) ? _fontMed : _fontSmall;
        if (!font || text.empty()) return;

        SDL_Surface *surf = TTF_RenderUTF8_Blended(font, text.c_str(), color);
        if (!surf) return;
        SDL_Texture *tex = SDL_CreateTextureFromSurface(_renderer, surf);
        if (tex) {
            SDL_Rect dst{x, y, surf->w, surf->h};
            SDL_RenderCopy(_renderer, tex, nullptr, &dst);
            SDL_DestroyTexture(tex);
        }
        SDL_FreeSurface(surf);
    }

    // ── Clear / Display ───────────────────────────────────────────────────
    void SDL2Display::clear()
    {
        SDL_GetWindowSize(_window, &_winW, &_winH);
        SDL_SetRenderDrawColor(_renderer, DGRAY.r, DGRAY.g, DGRAY.b, 255);
        SDL_RenderClear(_renderer);
    }

    void SDL2Display::display()
    {
        SDL_RenderPresent(_renderer);
    }

    // ── Render dispatcher ─────────────────────────────────────────────────
    void SDL2Display::render(const GameState &state)
    {
        if (state.isMenu) { renderMenu(state); return; }
        if (state.isGameOver){ renderGameOver(state); return; }
        renderGame(state);

        if (state.isPauseMenu) {
            drawRect(0, 0, _winW, _winH, sdlCol(5, 8, 16, 185));

            int bw = std::max(520, _winW / 2);
            int bh = 300;
            int bx = (_winW - bw) / 2;
            int by = (_winH - bh) / 2;

            drawRect(bx, by, bw, bh, sdlCol(20, 16, 30, 240));
            drawBorder(bx, by, bw, bh, sdlCol(255, 170, 95), 3);
            drawText("PAUSE", bx + bw / 2 - 65, by + 18, YELLOW, 40);
            drawText("Lib actuelle: " + state.pauseCurrentGraphical, bx + 24, by + 78, CYAN, 20);

            if (!state.pauseSelectingGraphical) {
                const std::string opts[] = {"RESUME", "CHANGER LIB", "MENU", "QUITTER"};
                for (int i = 0; i < 4; ++i) {
                    bool sel = (state.pauseOption == i);
                    int oy = by + 118 + i * 40;
                    drawRect(bx + 32, oy, bw - 64, 34, sel ? sdlCol(50, 140, 100, 120) : sdlCol(40, 55, 85, 60));
                    drawBorder(bx + 32, oy, bw - 64, 34, sel ? sdlCol(100, 255, 170) : sdlCol(110, 140, 180), 2);
                    drawText(opts[i], bx + bw / 2 - 90, oy + 5, sel ? sdlCol(110, 255, 170) : WHITE, 20);
                }
                drawText("UP/DOWN + ENTER | ESC pour reprendre", bx + 24, by + bh - 34, sdlCol(180, 205, 235), 16);
            } else {
                drawText("CHOISIS TA LIB", bx + bw / 2 - 120, by + 118, YELLOW, 22);
                const int count = (int)state.pauseGraphicalNames.size();
                const int visible = std::min(count, 4);
                for (int i = 0; i < visible; ++i) {
                    bool sel = (i == state.pauseSelectedGraphical);
                    int oy = by + 150 + i * 34;
                    drawRect(bx + 46, oy, bw - 92, 30, sel ? sdlCol(50, 140, 100, 120) : sdlCol(40, 55, 85, 60));
                    drawBorder(bx + 46, oy, bw - 92, 30, sel ? sdlCol(100, 255, 170) : sdlCol(110, 140, 180), 2);
                    drawText(state.pauseGraphicalNames[i], bx + bw / 2 - 120, oy + 4, sel ? sdlCol(110, 255, 170) : WHITE, 18);
                }
                drawText("UP/DOWN + ENTER applique | ESC retour", bx + 24, by + bh - 34, sdlCol(180, 205, 235), 16);
            }
        }
    }

    // ── Menu ──────────────────────────────────────────────────────────────
    void SDL2Display::renderMenu(const GameState &state)
    {
        // fond
        SDL_SetRenderDrawColor(_renderer, 10, 10, 18, 255);
        SDL_RenderClear(_renderer);

        int cx = _winW / 2;

        // ── Titre ARCADE ──────────────────────────────────────────────────
        if (_fontLarge) {
            std::string title = "ARCADE";
            SDL_Surface *s = TTF_RenderUTF8_Blended(_fontLarge, title.c_str(), YELLOW);
            if (s) {
                SDL_Texture *t = SDL_CreateTextureFromSurface(_renderer, s);
                SDL_Rect dst{cx - s->w / 2, 20, s->w, s->h};
                SDL_RenderCopy(_renderer, t, nullptr, &dst);
                SDL_DestroyTexture(t);
                SDL_FreeSurface(s);
            }
        }
        drawText("~ La plateforme de jeux retro ~", cx - 180, 80, CYAN, 18);

        // Ligne séparatrice
        SDL_SetRenderDrawColor(_renderer, CYAN.r, CYAN.g, CYAN.b, 255);
        SDL_RenderDrawLine(_renderer, 80, 115, _winW - 80, 115);

        // ── 3 Panneaux ────────────────────────────────────────────────────
        int panelY = 130;
        int panelH = 280;
        int gap    = 20;
        int panelW = (_winW - 160 - 2 * gap) / 3;
        int p0X    = 80;
        int p1X    = p0X + panelW + gap;
        int p2X    = p1X + panelW + gap;

        auto panelColor = [&](int idx) -> SDL_Color {
            if (state.menuFocusedPanel == idx) return YELLOW;
            return GRAY;
        };

        // Fonds
        drawRect(p0X, panelY, panelW, panelH, sdlCol(18, 18, 28));
        drawRect(p1X, panelY, panelW, panelH, sdlCol(18, 18, 28));
        drawRect(p2X, panelY, panelW, panelH, sdlCol(18, 22, 30));

        // Bordures
        drawBorder(p0X, panelY, panelW, panelH, panelColor(0), 2);
        drawBorder(p1X, panelY, panelW, panelH, panelColor(1), 2);
        drawBorder(p2X, panelY, panelW, panelH, panelColor(2), 2);

        // Titres
        drawText("[ JEUX ]",       p0X + 12, panelY + 10, panelColor(0), 18);
        drawText("[ GRAPHIQUES ]", p1X + 12, panelY + 10, panelColor(1), 18);
        drawText("[ MENU ]",  p2X + 12, panelY + 10, panelColor(2), 18);

        SDL_SetRenderDrawColor(_renderer, GRAY.r, GRAY.g, GRAY.b, 120);
        SDL_RenderDrawLine(_renderer, p0X + 8, panelY + 36, p0X + panelW - 8, panelY + 36);
        SDL_RenderDrawLine(_renderer, p1X + 8, panelY + 36, p1X + panelW - 8, panelY + 36);
        SDL_RenderDrawLine(_renderer, p2X + 8, panelY + 36, p2X + panelW - 8, panelY + 36);

        // Items jeux
        for (int i = 0; i < (int)state.menuGameNames.size(); ++i) {
            bool sel = (i == state.menuSelectedGame);
            if (sel) drawRect(p0X + 6, panelY + 44 + i * 30, panelW - 12, 28, sdlCol(20, 60, 20));
            drawText((sel ? "> " : "  ") + state.menuGameNames[i],
                p0X + 16, panelY + 46 + i * 30, sel ? GREEN : WHITE, 18);
        }

        // Items graphiques (pour lancer)
        for (int i = 0; i < (int)state.menuGraphicalNames.size(); ++i) {
            bool sel = (i == state.menuSelectedGraphical);
            if (sel) drawRect(p1X + 6, panelY + 44 + i * 30, panelW - 12, 28, sdlCol(10, 40, 60));
            drawText((sel ? "> " : "  ") + state.menuGraphicalNames[i],
                p1X + 16, panelY + 46 + i * 30, sel ? CYAN : WHITE, 18);
        }

        // Items affichage (switch display)
        for (int i = 0; i < (int)state.menuGraphicalNames.size(); ++i) {
            bool sel = (i == state.menuSelectedSwitch);
            if (sel) drawRect(p2X + 6, panelY + 44 + i * 30, panelW - 12, 28, sdlCol(50, 20, 60));
            SDL_Color c = sel ? sdlCol(220, 160, 255) : WHITE;
            drawText((sel ? "> " : "  ") + state.menuGraphicalNames[i],
                p2X + 16, panelY + 46 + i * 30, c, 18);
        }
        drawText("ENTER = changer maintenant", p2X + 12, panelY + panelH - 30,
            sdlCol(150, 100, 200), 14);

        // Items affichage (switch display)
        for (int i = 0; i < (int)state.menuGraphicalNames.size(); ++i) {
            bool sel = (i == state.menuSelectedSwitch);
            if (sel) drawRect(p2X + 6, panelY + 44 + i * 30, panelW - 12, 28, sdlCol(50, 20, 60));
            SDL_Color c = sel ? sdlCol(220, 160, 255) : WHITE;
            drawText((sel ? "> " : "  ") + state.menuGraphicalNames[i],
                p2X + 16, panelY + 46 + i * 30, c, 18);
        }
        drawText("ENTER = changer maintenant", p2X + 12, panelY + panelH - 30,
            sdlCol(150, 100, 200), 14);

        // ── Nom joueur ────────────────────────────────────────────────────
        int nameY = panelY + panelH + 18;
        drawRect(80, nameY, _winW - 160, 40, sdlCol(18, 18, 28));
        SDL_Color nameBorder = state.menuWarning.empty() ? GRAY : sdlCol(220, 60, 60);
        drawBorder(80, nameY, _winW - 160, 40, nameBorder, 1);
        drawText("Joueur :  " + state.menuPlayerName + "_", 100, nameY + 8, WHITE, 18);

        if (!state.menuWarning.empty())
            drawText(state.menuWarning, cx - 180, nameY + 8, sdlCol(255, 80, 80), 16);

        // ── Scores ────────────────────────────────────────────────────────
        int scY = nameY + 52;
        int halfW = (_winW - 160) / 2;
        drawRect(80,          scY, halfW - 8, 120, sdlCol(12, 18, 28));
        drawRect(80 + halfW,  scY, halfW - 8, 120, sdlCol(12, 18, 28));
        drawBorder(80,         scY, halfW - 8, 120, sdlCol(60, 80, 120), 1);
        drawBorder(80 + halfW, scY, halfW - 8, 120, sdlCol(60, 80, 120), 1);

        drawText("-- SNAKE --",  96,           scY + 6,  YELLOW, 16);
        drawText("-- PACMAN --", 96 + halfW,   scY + 6,  YELLOW, 16);

        for (int i = 0; i < (int)state.menuSnakeScores.size(); ++i) {
            std::string line = std::to_string(i+1) + ". " + state.menuSnakeScores[i].name
                + "  " + std::to_string(state.menuSnakeScores[i].score);
            drawText(line, 96, scY + 26 + i * 18, GREEN, 15);
        }
        for (int i = 0; i < (int)state.menuPacmanScores.size(); ++i) {
            std::string line = std::to_string(i+1) + ". " + state.menuPacmanScores[i].name
                + "  " + std::to_string(state.menuPacmanScores[i].score);
            drawText(line, 96 + halfW, scY + 26 + i * 18, CYAN, 15);
        }

        // ── Contrôles ─────────────────────────────────────────────────────
        int ctrlY = scY + 132;
        drawText("[haut/bas] naviguer", cx - 380, ctrlY, MAGENTA, 14);
        drawText("[gauche/droite] panneau", cx - 130, ctrlY, MAGENTA, 14);
        drawText("ENTER lancer/changer", cx + 140, ctrlY, MAGENTA, 14);
        drawText("ESC quitter", cx + 380, ctrlY, sdlCol(180,50,50), 14);
    }

    // ── Game ──────────────────────────────────────────────────────────────
    void SDL2Display::renderGame(const GameState &state)
    {
        int mapPxW = state.mapWidth  * TILE;
        int mapPxH = state.mapHeight * TILE;
        int offX = (_winW - mapPxW) / 2;
        int offY = (_winH - mapPxH) / 2;

        // Fond map
        drawRect(offX, offY, mapPxW, mapPxH, sdlCol(8, 8, 12));
        drawBorder(offX - 2, offY - 2, mapPxW + 4, mapPxH + 4, CYAN, 2);

        // Score / titre
        drawText("Score: " + std::to_string(state.score), offX, offY - 30, YELLOW, 18);
        drawText(state.gameTitle, offX + mapPxW - 80, offY - 30, CYAN, 18);

        // Drawables
        for (const auto &d : state.drawables) {
            int px = offX + d.x * TILE;
            int py = offY + d.y * TILE;

            if (d.type == DrawableType::Text) {
                drawText(d.text, px, py, arcadeColor(d.color), 16);
                continue;
            }

            SDL_Color c = arcadeColor(d.color);
            char ch = d.asciiChar;

            // Snake
            if (ch == '>' || ch == '<' || ch == '^' || ch == 'v')
                c = GREEN;
            else if (ch == 'O')
                c = sdlCol(100, 220, 100);
            else if (ch == '*')
                c = RED;
            // Pacman
            else if (ch == '#')
                c = CYAN;
            else if (ch == 'C')
                c = YELLOW;
            else if (ch == 'G')
                c = RED;
            else if (ch == 'F')
                c = sdlCol(100, 150, 255);
            else if (ch == 'o')
                c = YELLOW;
            else if (ch == 'D')
                c = MAGENTA;

            int pw = d.width  * TILE;
            int ph = d.height * TILE;

            if (ch == '#') {
                drawRect(px, py, pw, ph, c);
            } else if (ch == '.') {
                int r = TILE / 6;
                SDL_SetRenderDrawColor(_renderer, c.r, c.g, c.b, 180);
                SDL_Rect dot{px + TILE/2 - r, py + TILE/2 - r, r*2, r*2};
                SDL_RenderFillRect(_renderer, &dot);
            } else {
                drawRect(px + 2, py + 2, pw - 4, ph - 4, c);
                // Lettre au centre
                std::string s(1, ch);
                drawText(s, px + TILE/4, py + 2, BLACK, 16);
            }
        }
    }

    // ── Game Over ─────────────────────────────────────────────────────────
    void SDL2Display::renderGameOver(const GameState &state)
    {
        renderGame(state);

        // Overlay semi-transparent
        SDL_SetRenderDrawBlendMode(_renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(_renderer, 0, 0, 0, 160);
        SDL_Rect overlay{0, 0, _winW, _winH};
        SDL_RenderFillRect(_renderer, &overlay);
        SDL_SetRenderDrawBlendMode(_renderer, SDL_BLENDMODE_NONE);

        // Panel central
        int bw = 400, bh = 220;
        int bx = (_winW - bw) / 2;
        int by = (_winH - bh) / 2;
        drawRect(bx, by, bw, bh, sdlCol(20, 10, 10));
        drawBorder(bx, by, bw, bh, RED, 3);

        std::string title = state.hasWon ? "** YOU WIN! **" : "** GAME OVER **";
        SDL_Color tc = state.hasWon ? GREEN : RED;
        drawText(title, bx + (bw - (int)title.size() * 12) / 2, by + 24, tc, 22);

        drawText("Score : " + std::to_string(state.score),
                 bx + bw / 2 - 60, by + 70, YELLOW, 18);

        SDL_Color c0 = (state.gameOverOption == 0) ? GREEN : WHITE;
        SDL_Color c1 = (state.gameOverOption == 1) ? GREEN : WHITE;
        if (state.gameOverOption == 0)
            drawRect(bx + 60, by + 118, bw - 120, 32, sdlCol(20, 50, 20));
        if (state.gameOverOption == 1)
            drawRect(bx + 60, by + 158, bw - 120, 32, sdlCol(20, 50, 20));

        drawText("[ Rejouer ]", bx + bw/2 - 55, by + 122, c0, 18);
        drawText("[ Menu    ]", bx + bw/2 - 55, by + 162, c1, 18);
    }

    std::string SDL2Display::getName() const { return "sdl2"; }
}
