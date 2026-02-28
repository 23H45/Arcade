/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** NCurses graphical library
*/

#include <ncurses.h>
#include <algorithm>
#include "arcade/graphicals/NcursesDisplay.hpp"

namespace arcade
{
    NcursesDisplay::NcursesDisplay()
        : _width(0), _height(0), _name("ncurses")
    {
    }

    NcursesDisplay::~NcursesDisplay()
    {
        if (stdscr)
            endwin();
    }

    void NcursesDisplay::init()
    {
        initscr();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        nodelay(stdscr, TRUE);
        curs_set(0);
        getmaxyx(stdscr, _height, _width);

        if (has_colors()) {
            start_color();
            use_default_colors();
            init_pair(1, COLOR_WHITE,  -1); // normal (fond terminal)
            init_pair(2, COLOR_CYAN,   -1); // titre/bordure
            init_pair(3, COLOR_YELLOW, -1); // score/sélection
            init_pair(4, COLOR_RED,    -1); // danger/food
            init_pair(5, COLOR_GREEN,  -1); // snake/succès
            init_pair(6, COLOR_WHITE,  COLOR_RED); // fond game over (rouge explicite)
            init_pair(7, COLOR_RED,    -1); // texte game over
            init_pair(8, COLOR_MAGENTA,-1); // magenta (menu hints)
        }
        bkgdset(COLOR_PAIR(1));
    }

    void NcursesDisplay::close()
    {
        if (stdscr)
            endwin();
    }

    std::vector<Event> NcursesDisplay::pollEvents()
    {
        std::vector<Event> events;
        int ch = getch();

        if (ch == ERR)
            return events;

        Event e;

        // Lettres a-z → Key::A à Key::Z (pour saisie du nom)
        if (ch >= 'a' && ch <= 'z') {
            e.key = static_cast<Key>(static_cast<int>(Key::A) + (ch - 'a'));
            events.push_back(e);
            return events;
        }
        if (ch >= 'A' && ch <= 'Z') {
            e.key = static_cast<Key>(static_cast<int>(Key::A) + (ch - 'A'));
            events.push_back(e);
            return events;
        }

        switch (ch) {
            case KEY_UP: e.key = Key::Up; break;
            case KEY_DOWN: e.key = Key::Down; break;
            case KEY_LEFT: e.key = Key::Left; break;
            case KEY_RIGHT: e.key = Key::Right; break;
            case 27: e.key = Key::Escape; break; // ESC
            case '\n': e.key = Key::Enter; break;
            case ' ': e.key = Key::Space; break;
            case '\t': e.key = Key::NextGraphics; break;
            case KEY_BACKSPACE:
            case 127: e.key = Key::Backspace; break;
            case '1': case '4': e.key = Key::NextGraphics; break;
            case '2': e.key = Key::NextGame; break;
            case '3': e.key = Key::RestartGame; break;
            case '5': e.key = Key::GoToMenu; break;
            default: e.key = Key::Unknown; break;
        }
        events.push_back(e);
        return events;
    }

    void NcursesDisplay::clear()
    {
        bkgdset(COLOR_PAIR(1));
        ::erase();
    }

    void NcursesDisplay::renderGameOver(const GameState &state)
    {
        // Fond rempli avec des points pour l'effet "mort"
        attron(COLOR_PAIR(7) | A_DIM);
        for (int y = 0; y < _height; y++)
            mvhline(y, 0, '.', _width);
        attroff(COLOR_PAIR(7) | A_DIM);

        // Panel central
        int bw = 36;
        int bh = 12;
        int bx = (_width  - bw) / 2;
        int by = (_height - bh) / 2;

        // Fond du panel en rouge
        attron(COLOR_PAIR(6) | A_BOLD);
        for (int y = by; y < by + bh; y++)
            mvhline(y, bx, ' ', bw);
        attroff(COLOR_PAIR(6) | A_BOLD);

        // Bordure du panel
        attron(COLOR_PAIR(6) | A_BOLD);
        mvhline(by, bx, ACS_HLINE, bw);
        mvhline(by + bh - 1, bx, ACS_HLINE, bw);
        mvvline(by, bx, ACS_VLINE, bh);
        mvvline(by, bx + bw - 1, ACS_VLINE, bh);
        mvaddch(by, bx, ACS_ULCORNER);
        mvaddch(by, bx + bw - 1, ACS_URCORNER);
        mvaddch(by + bh - 1, bx, ACS_LLCORNER);
        mvaddch(by + bh - 1, bx + bw - 1, ACS_LRCORNER);
        attroff(COLOR_PAIR(6) | A_BOLD);

        // GAME OVER / WIN title
        attron(COLOR_PAIR(6) | A_BOLD);
        std::string title = state.hasWon ? "** YOU WIN! **" : "** GAME OVER **";
        mvprintw(by + 2, bx + (bw - (int)title.size()) / 2, "%s", title.c_str());
        attroff(COLOR_PAIR(6) | A_BOLD);

        // Score
        attron(COLOR_PAIR(3) | A_BOLD);
        std::string sc = "Score : " + std::to_string(state.score);
        mvprintw(by + 4, bx + (bw - (int)sc.size()) / 2, "%s", sc.c_str());
        attroff(COLOR_PAIR(3) | A_BOLD);

        // Options
        std::string opt0 = (state.gameOverOption == 0) ? "[ > Rejouer ]" : "[   Rejouer  ]";
        std::string opt1 = (state.gameOverOption == 1) ? "[ > Menu    ]" : "[   Menu     ]";

        if (state.gameOverOption == 0) attron(COLOR_PAIR(5) | A_BOLD);
        else attron(COLOR_PAIR(1));
        mvprintw(by + 7, bx + (bw - 14) / 2, "%s", opt0.c_str());
        attroff(COLOR_PAIR(5) | A_BOLD | COLOR_PAIR(1));

        if (state.gameOverOption == 1) attron(COLOR_PAIR(5) | A_BOLD);
        else attron(COLOR_PAIR(1));
        mvprintw(by + 8, bx + (bw - 14) / 2, "%s", opt1.c_str());
        attroff(COLOR_PAIR(5) | A_BOLD | COLOR_PAIR(1));

        // Hint
        attron(COLOR_PAIR(6));
        mvprintw(by + 10, bx + 4, "haut/bas : naviguer   ENTER : valider");
        attroff(COLOR_PAIR(6));
    }

    void NcursesDisplay::render(const GameState &state)
    {
        getmaxyx(stdscr, _height, _width);

        if (state.isMenu) {
            renderMenu(state);
            return;
        }

        if (state.isGameOver) {
            renderGameOver(state);
            return;
        }

        // ── Écran de jeu ──────────────────────────────────
        int offX = (_width  - state.mapWidth)  / 2;
        int offY = (_height - state.mapHeight) / 2;

        // Score et titre
        attron(COLOR_PAIR(3) | A_BOLD);
        mvprintw(offY - 2, offX, "Score: %d", state.score);
        attroff(COLOR_PAIR(3) | A_BOLD);

        attron(COLOR_PAIR(2) | A_BOLD);
        mvprintw(offY - 2, offX + state.mapWidth - (int)state.gameTitle.size(),
            "%s", state.gameTitle.c_str());
        attroff(COLOR_PAIR(2) | A_BOLD);

        // Bordure de la grille
        attron(COLOR_PAIR(2));
        mvhline(offY - 1, offX - 1, ACS_HLINE, state.mapWidth + 2);
        mvhline(offY + state.mapHeight,  offX - 1, ACS_HLINE, state.mapWidth + 2);
        mvvline(offY, offX - 1, ACS_VLINE, state.mapHeight);
        mvvline(offY, offX + state.mapWidth, ACS_VLINE, state.mapHeight);
        mvaddch(offY - 1, offX - 1, ACS_ULCORNER);
        mvaddch(offY - 1, offX + state.mapWidth, ACS_URCORNER);
        mvaddch(offY + state.mapHeight,  offX - 1, ACS_LLCORNER);
        mvaddch(offY + state.mapHeight,  offX + state.mapWidth, ACS_LRCORNER);
        attroff(COLOR_PAIR(2));

        // Drawables
        for (const auto &d : state.drawables) {
            int sx = offX + d.x;
            int sy = offY + d.y;
            if (sy < 0 || sy >= _height || sx < 0 || sx >= _width)
                continue;

            char c = d.asciiChar;
            if (c == '>' || c == '<' || c == '^' || c == 'v') {
                attron(COLOR_PAIR(5) | A_BOLD);
                mvaddch(sy, sx, c);
                attroff(COLOR_PAIR(5) | A_BOLD);
            } else if (c == 'O') {
                attron(COLOR_PAIR(5));
                mvaddch(sy, sx, c);
                attroff(COLOR_PAIR(5));
            } else if (c == '*') {
                attron(COLOR_PAIR(4) | A_BOLD);
                mvaddch(sy, sx, c);
                attroff(COLOR_PAIR(4) | A_BOLD);
            } else if (c == '#') {
                attron(COLOR_PAIR(2));
                mvaddch(sy, sx, ACS_BLOCK);
                attroff(COLOR_PAIR(2));
            } else if (c == 'C') {
                attron(COLOR_PAIR(3) | A_BOLD);
                mvaddch(sy, sx, c);
                attroff(COLOR_PAIR(3) | A_BOLD);
            } else if (c == 'G') {
                attron(COLOR_PAIR(4) | A_BOLD);
                mvaddch(sy, sx, c);
                attroff(COLOR_PAIR(4) | A_BOLD);
            } else if (c == 'F') {
                attron(COLOR_PAIR(2) | A_BOLD);
                mvaddch(sy, sx, c);
                attroff(COLOR_PAIR(2) | A_BOLD);
            } else if (c == 'o') {
                attron(COLOR_PAIR(3) | A_BOLD);
                mvaddch(sy, sx, c);
                attroff(COLOR_PAIR(3) | A_BOLD);
            } else if (c == 'D') {
                attron(COLOR_PAIR(7));
                mvaddch(sy, sx, '-');
                attroff(COLOR_PAIR(7));
            } else if (c == '.') {
                attron(COLOR_PAIR(1) | A_DIM);
                mvaddch(sy, sx, c);
                attroff(COLOR_PAIR(1) | A_DIM);
            } else {
                mvaddch(sy, sx, c);
            }
        }

        if (state.isPauseMenu) {
            int bw = 44;
            int bh = 13;
            int bx = (_width - bw) / 2;
            int by = (_height - bh) / 2;

            attron(COLOR_PAIR(2) | A_BOLD);
            for (int y = 0; y < _height; ++y)
                mvhline(y, 0, ' ', _width);
            attroff(COLOR_PAIR(2) | A_BOLD);

            attron(COLOR_PAIR(4) | A_BOLD);
            mvhline(by, bx, ACS_HLINE, bw);
            mvhline(by + bh - 1, bx, ACS_HLINE, bw);
            mvvline(by, bx, ACS_VLINE, bh);
            mvvline(by, bx + bw - 1, ACS_VLINE, bh);
            mvaddch(by, bx, ACS_ULCORNER);
            mvaddch(by, bx + bw - 1, ACS_URCORNER);
            mvaddch(by + bh - 1, bx, ACS_LLCORNER);
            mvaddch(by + bh - 1, bx + bw - 1, ACS_LRCORNER);
            attroff(COLOR_PAIR(4) | A_BOLD);
            attron(COLOR_PAIR(3) | A_BOLD);
            mvprintw(by + 1, bx + (bw - 5) / 2, "PAUSE");
            attroff(COLOR_PAIR(3) | A_BOLD);

            attron(COLOR_PAIR(2));
            mvprintw(by + 3, bx + 2, "Lib: %s", state.pauseCurrentGraphical.c_str());
            attroff(COLOR_PAIR(2));

            if (!state.pauseSelectingGraphical) {
                const char *opts[4] = {"Reprendre", "Changer lib", "Menu", "Quitter"};
                for (int i = 0; i < 4; ++i) {
                    if (state.pauseOption == i)
                        attron(COLOR_PAIR(5) | A_BOLD);
                    else
                        attron(COLOR_PAIR(1));
                    mvprintw(by + 5 + i, bx + 4, "%c %s", state.pauseOption == i ? '>' : ' ', opts[i]);
                    attroff(COLOR_PAIR(5) | A_BOLD | COLOR_PAIR(1));
                }
                attron(COLOR_PAIR(8));
                mvprintw(by + bh - 2, bx + 2, "UP/DOWN + ENTER | ESC: reprendre");
                attroff(COLOR_PAIR(8));
            } else {
                attron(COLOR_PAIR(3) | A_BOLD);
                mvprintw(by + 5, bx + 4, "Choisis la lib :");
                attroff(COLOR_PAIR(3) | A_BOLD);
                int shown = std::min((int)state.pauseGraphicalNames.size(), 4);
                for (int i = 0; i < shown; ++i) {
                    if (state.pauseSelectedGraphical == i)
                        attron(COLOR_PAIR(5) | A_BOLD);
                    else
                        attron(COLOR_PAIR(1));
                    mvprintw(by + 6 + i, bx + 6, "%c %s",
                        state.pauseSelectedGraphical == i ? '>' : ' ',
                        state.pauseGraphicalNames[i].c_str());
                    attroff(COLOR_PAIR(5) | A_BOLD | COLOR_PAIR(1));
                }
                attron(COLOR_PAIR(8));
                mvprintw(by + bh - 2, bx + 2, "UP/DOWN + ENTER applique | ESC retour");
                attroff(COLOR_PAIR(8));
            }
        }
    }

    // ── helpers menu ────────────────────────────────────────────────────────
    static void drawBox(int y, int x, int h, int w, int pair)
    {
        attron(COLOR_PAIR(pair) | A_BOLD);
        mvaddch(y, x, ACS_ULCORNER);
        mvaddch(y, x + w - 1, ACS_URCORNER);
        mvaddch(y + h - 1, x, ACS_LLCORNER);
        mvaddch(y + h - 1, x + w - 1, ACS_LRCORNER);
        mvhline(y, x + 1, ACS_HLINE, w - 2);
        mvhline(y + h - 1, x + 1, ACS_HLINE, w - 2);
        mvvline(y + 1, x, ACS_VLINE, h - 2);
        mvvline(y + 1, x + w - 1, ACS_VLINE, h - 2);
        attroff(COLOR_PAIR(pair) | A_BOLD);
    }

    static void drawHSep(int y, int x, int w, int pair)
    {
        attron(COLOR_PAIR(pair) | A_BOLD);
        mvaddch(y, x, ACS_LTEE);
        mvhline(y, x + 1, ACS_HLINE, w - 2);
        mvaddch(y, x + w - 1, ACS_RTEE);
        attroff(COLOR_PAIR(pair) | A_BOLD);
    }

    void NcursesDisplay::renderMenu(const GameState &state)
    {
        int W = std::min(_width, 82);
        int ox = (_width - W) / 2;  // offset left

        // ── Bannière ASCII pure ────────────────────────────────────────────
        static const char *BANNER[] = {
            "    _    ____   ____    _    ____  _____",
            "   / \\  |  _ \\ / ___|  / \\  |  _ \\| ____|",
            "  / _ \\ | |_) | |     / _ \\ | | | |  _|",
            " / ___ \\|  _ <| |___ / ___ \\| |_| | |___",
            "/_/   \\_\\_| \\_\\\\____/_/   \\_\\____/|_____|",
        };
        int bannerW = 42;
        int bannerX = ox + (W - bannerW) / 2;
        attron(COLOR_PAIR(3) | A_BOLD);
        for (int i = 0; i < 5; ++i)
            mvprintw(1 + i, bannerX, "%s", BANNER[i]);
        attroff(COLOR_PAIR(3) | A_BOLD);
        attron(COLOR_PAIR(2));
        std::string sub = "~ La plateforme de jeux retro ~";
        mvprintw(7, ox + (W - (int)sub.size()) / 2, "%s", sub.c_str());
        attroff(COLOR_PAIR(2));

        // ── Bordure extérieure ─────────────────────────────────────────────
        drawBox(0, ox, _height, W, 2);

        // ── Séparateur après bannière ──────────────────────────────────────
        drawHSep(8, ox, W, 2);

        // ── 3 Panneaux ─────────────────────────────────────────────────────
        int panelY = 9;
        int maxItems = (int)std::max({
            state.menuGameNames.size(),
            state.menuGraphicalNames.size(),
            state.menuGraphicalNames.size()  // switch uses same list
        });
        int panelH = std::max(6, maxItems + 4);
        int panelW = (W - 4) / 3;  // 4 = 2 outer walls + 2 inner gaps
        int p0X    = ox + 1;
        int p1X    = p0X + panelW + 1;
        int p2X    = p1X + panelW + 1;

        int c0 = (state.menuFocusedPanel == 0) ? 3 : 1;
        int c1 = (state.menuFocusedPanel == 1) ? 3 : 1;
        int c2 = (state.menuFocusedPanel == 2) ? 3 : 1;

        drawBox(panelY, p0X, panelH, panelW, c0);
        drawBox(panelY, p1X, panelH, panelW, c1);
        drawBox(panelY, p2X, panelH, panelW, c2);

        // Titres
        attron(COLOR_PAIR(c0) | A_BOLD);
        mvprintw(panelY, p0X + 2, "[ JEUX ]");
        attroff(COLOR_PAIR(c0) | A_BOLD);

        attron(COLOR_PAIR(c1) | A_BOLD);
        mvprintw(panelY, p1X + 2, "[ GRAPHIQUES ]");
        attroff(COLOR_PAIR(c1) | A_BOLD);

        attron(COLOR_PAIR(c2) | A_BOLD);
        mvprintw(panelY, p2X + 2, "[ MENU ]");

        // Items jeux
        for (int i = 0; i < (int)state.menuGameNames.size(); ++i) {
            bool sel = (i == state.menuSelectedGame);
            attron(COLOR_PAIR(sel ? 5 : 1) | (sel ? A_BOLD : A_NORMAL));
            std::string line = (sel ? " > " : "   ") + state.menuGameNames[i];
            mvprintw(panelY + 2 + i, p0X + 1, "%-*s", panelW - 2, line.c_str());
            attroff(COLOR_PAIR(sel ? 5 : 1) | A_BOLD);
        }

        // Items graphiques (pour lancer)
        for (int i = 0; i < (int)state.menuGraphicalNames.size(); ++i) {
            bool sel = (i == state.menuSelectedGraphical);
            attron(COLOR_PAIR(sel ? 5 : 1) | (sel ? A_BOLD : A_NORMAL));
            std::string line = (sel ? " > " : "   ") + state.menuGraphicalNames[i];
            mvprintw(panelY + 2 + i, p1X + 1, "%-*s", panelW - 2, line.c_str());
            attroff(COLOR_PAIR(sel ? 5 : 1) | A_BOLD);
        }

        // Items graphiques (affichage actif)
        for (int i = 0; i < (int)state.menuGraphicalNames.size(); ++i) {
            bool sel = (i == state.menuSelectedSwitch);
            attron(COLOR_PAIR(sel ? 5 : 1) | (sel ? A_BOLD : A_NORMAL));
            std::string line = (sel ? " > " : "   ") + state.menuGraphicalNames[i];

            mvprintw(panelY + 2 + i, p2X + 1, "%-*s", panelW - 2, line.c_str());
            attroff(COLOR_PAIR(sel ? 5 : 1) | A_BOLD);
        }

        // ── Séparateur avant nom ───────────────────────────────────────────
        int nameY = panelY + panelH + 1;
        drawHSep(nameY, ox, W, 2);

        // Nom du joueur
        attron(COLOR_PAIR(1) | A_BOLD);
        std::string prompt = "  Joueur :  " + state.menuPlayerName + "_";
        mvprintw(nameY + 1, ox + 2, "%s", prompt.c_str());
        attroff(COLOR_PAIR(1) | A_BOLD);

        // Warning pseudo manquant
        if (!state.menuWarning.empty()) {
            attron(COLOR_PAIR(4) | A_BOLD);
            mvprintw(nameY + 1, ox + (W - (int)state.menuWarning.size()) / 2,
                "%s", state.menuWarning.c_str());
            attroff(COLOR_PAIR(4) | A_BOLD);
        }

        // ── Scores ─────────────────────────────────────────────────────────
        int scY = nameY + 3;
        if (scY < _height - 5) {
            drawHSep(scY, ox, W, 2);

            attron(COLOR_PAIR(3) | A_BOLD);
            mvprintw(scY + 1, ox + 2, "-- SNAKE --");
            mvprintw(scY + 1, ox + W / 2 + 2, "-- PACMAN --");
            attroff(COLOR_PAIR(3) | A_BOLD);

            for (int i = 0; i < (int)state.menuSnakeScores.size() && scY + 2 + i < _height - 3; ++i) {
                attron(COLOR_PAIR(5));
                mvprintw(scY + 2 + i, ox + 2, "%d. %-8s %d",
                    i + 1, state.menuSnakeScores[i].name.c_str(), state.menuSnakeScores[i].score);
                attroff(COLOR_PAIR(5));
            }
            for (int i = 0; i < (int)state.menuPacmanScores.size() && scY + 2 + i < _height - 3; ++i) {
                attron(COLOR_PAIR(5));
                mvprintw(scY + 2 + i, ox + W / 2 + 2, "%d. %-8s %d",
                    i + 1, state.menuPacmanScores[i].name.c_str(), state.menuPacmanScores[i].score);
                attroff(COLOR_PAIR(5));
            }
        }

        // ── Contrôles ──────────────────────────────────────────────────────
        int ctrlY = _height - 3;
        if (ctrlY > nameY + 2)
            drawHSep(ctrlY, ox, W, 2);

        attron(COLOR_PAIR(8));
        const char *l1 = "[haut][bas] naviguer   [gauche][droite] panneau";
        const char *l2 = "ENTER lancer/changer   ESC quitter";
        if (ctrlY + 1 < _height - 1)
            mvprintw(ctrlY + 1, ox + (W - (int)strlen(l1)) / 2, "%s", l1);
        if (ctrlY + 2 < _height - 1)
            mvprintw(ctrlY + 2, ox + (W - (int)strlen(l2)) / 2, "%s", l2);
        attroff(COLOR_PAIR(8));
    }

    void NcursesDisplay::display()
    {
        refresh();
    }

    std::string NcursesDisplay::getName() const
    {
        return _name;
    }
}
