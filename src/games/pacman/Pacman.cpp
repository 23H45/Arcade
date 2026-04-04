/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Pacman game implementation
*/

#include <cstdlib>
#include <ctime>
#include <climits>
#include <algorithm>
#include <string>
#include "arcade/games/Pacman.hpp"


static const float FRIGHTEN_DUR = 10.0f; // PDF : 10 secondes
static const int   MAP_W = 28;
static const int   MAP_H = 20;
static const float PLAYER_SPEED = 0.15f;
static const float GHOST_SPEED = 0.22f;
static const int   DOOR_COL = 13;    // colonne de sortie de la ghost house

static const int   EXIT_ROW = 6;     // rangée où le fantôme est considéré sorti

// Légende :
//   #  = mur
//   .  = pellet
//   o  = power pellet (x4, coins de la map)
//   ' '= sol vide
//   @  = intérieur ghost house (sol pour fantômes, mur pour Pacman)
//   D  = porte ghost house (même règle que @)
//
// Chaque ligne fait exactement 28 caractères.
// Ligne 9 = tunnel : espace (col 0 et col 27) → wrapping horizontal
static const std::vector<std::string> BASE_MAP = {
    "############################",  // 0
    "#............##............#",  // 1
    "#.####.#####.##.#####.####.#",  // 2
    "#o####.#####.##.#####.####o#",  // 3
    "#.####.#####.##.#####.####.#",  // 4
    "#..........................#",  // 5
    "#.####.##.###..###.##.####.#",  // 6  cols 13-14 ouverts (chemin sortie fantômes)
    "#......##...#DD#...##......#",  // 7  D = porte ghost house
    "######.#####@@@@#####.######",  // 8  @ = intérieur ghost house
    " ......#####@@@@#####...... ",  // 9  tunnel (espace col 0 et 27)
    "######.#####@@@@#####.######",  // 10 @ = intérieur ghost house
    "#......##...####...##......#",  // 11
    "#.####.##.########.##.####.#",  // 12
    "#..........................#",  // 13 Pacman démarre ici (col 13)
    "#.####.#####.##.#####.####.#",  // 14
    "#o####.#####.##.#####.####o#",  // 15
    "#.####.#####.##.#####.####.#",  // 16
    "#............##............#",  // 17
    "#............##............#",  // 18
    "############################",  // 19
};

namespace arcade
{
    Pacman::Pacman()
        : _totalPellets(0), _pelletsEaten(0),
          _playerPos({DOOR_COL, 13}), _playerDir({0, 0}), _nextDir({1, 0}),
          _playerTimer(0.0f), _lives(3), _gameOverOption(0)
    {
        std::srand(static_cast<unsigned>(std::time(nullptr)));
        _state.mapWidth  = MAP_W;
        _state.mapHeight = MAP_H;
        _state.gameTitle = "Pacman  Vies: 3";
    }

    // ── Helpers ────────────────────────────────────────────────────

    bool Pacman::isWall(int x, int y, bool forGhost) const
    {
        if (y < 0 || y >= MAP_H) return true;
        // Wrapping horizontal (tunnel sur la ligne 9)
        x = ((x % MAP_W) + MAP_W) % MAP_W;
        char c = _map[y][x];
        if (forGhost)
            return c == '#'; // fantômes: seul '#' bloque
        return c == '#' || c == '@' || c == 'D'; // Pacman: ghost house = mur
    }

    // ── Init ───────────────────────────────────────────────────────

    void Pacman::init()
    {
        _map = BASE_MAP;

        _totalPellets = 0;
        _pelletsEaten = 0;
        for (auto &row : _map)
            for (char c : row)
                if (c == '.' || c == 'o')
                    _totalPellets++;

        _playerPos = {DOOR_COL, 13};
        _playerDir = {0, 0};
        _nextDir = {1, 0};
        _playerTimer = 0.0f;
        _lives = 3;
        _gameOverOption = 0;

        // Fantômes dans la ghost house (rows 8-10, cols 12-15)
        // Sortie échelonnée : 0s, 3s, 6s, 9s
        _ghostStarts = {{12, 9}, {13, 9}, {14, 9}, {15, 9}};
        float releaseTimes[4] = {0.0f, 3.0f, 6.0f, 9.0f};
        PacPos startDirs[4]   = {{1,0}, {-1,0}, {1,0}, {-1,0}};

        _ghosts.clear();
        for (int i = 0; i < 4; i++) {
            Ghost g;
            g.pos = _ghostStarts[i];
            g.dir = startDirs[i];
            g.mode = GhostMode::Chase;
            g.frightenTimer = 0.0f;
            g.moveTimer = 0.0f;
            g.inHouse = true;
            g.releaseTimer = releaseTimes[i];
            _ghosts.push_back(g);
        }

        _state.score = 0;
        _state.isGameOver = false;
        _state.hasWon = false;
        _state.goToMenu = false;
        _state.gameOverOption = 0;
        _state.gameTitle = "Pacman  Vies: 3";

        buildState();
    }

    // ── Input ──────────────────────────────────────────────────────

    void Pacman::handleEvent(const Event &event)
    {
        if (_state.isGameOver) {
            if (event.key == Key::Up || event.key == Key::Down) {
                _gameOverOption       = 1 - _gameOverOption;
                _state.gameOverOption = _gameOverOption;
                buildState();
            } else if (event.key == Key::Enter) {
                if (_gameOverOption == 0) init();
                else 
                    _state.goToMenu = true;
            }
            return;
        }

        switch (event.key) {
            case Key::Up: _nextDir = {0, -1}; break;
            case Key::Down: _nextDir = {0,  1}; break;
            case Key::Left: _nextDir = {-1, 0}; break;
            case Key::Right: _nextDir = {1,  0}; break;
            default: break;
        }
    }

    // ── Update ─────────────────────────────────────────────────────

    void Pacman::update(float dt)
    {
        if (_state.isGameOver || _state.hasWon)
            return;

        // Décompte des timers fantômes
        for (auto &g : _ghosts) {
            if (g.inHouse && g.releaseTimer > 0.0f)
                g.releaseTimer -= dt;

            if (g.mode == GhostMode::Frightened) {
                g.frightenTimer -= dt;
                if (g.frightenTimer <= 0.0f)
                    g.mode = GhostMode::Chase;
            }
        }

        // Mouvement Pacman
        _playerTimer += dt;
        if (_playerTimer >= PLAYER_SPEED) {
            _playerTimer = 0.0f;
            movePlayer();
        }

        // Mouvement fantômes (timers indépendants)
        for (auto &g : _ghosts) {
            float speed = (g.mode == GhostMode::Frightened) ? GHOST_SPEED * 1.5f : GHOST_SPEED;
            g.moveTimer += dt;
            if (g.moveTimer >= speed) {
                g.moveTimer = 0.0f;
                moveGhost(g);
            }
        }
        checkCollisions();
        buildState();
    }

    // ── Mouvement Pacman ───────────────────────────────────────────

    void Pacman::movePlayer()
    {
        // Essayer de tourner dans la direction demandée
        int tnx = ((_playerPos.x + _nextDir.x) % MAP_W + MAP_W) % MAP_W;
        int tny = _playerPos.y + _nextDir.y;

        if (!isWall(tnx, tny))
            _playerDir = _nextDir;

        if (_playerDir.x == 0 && _playerDir.y == 0)
            return;

        int nx = _playerPos.x + _playerDir.x;
        int ny = _playerPos.y + _playerDir.y;

        // Wrapping horizontal (tunnel)
        int wnx = ((nx % MAP_W) + MAP_W) % MAP_W;

        if (isWall(wnx, ny))
            return;
        _playerPos = {wnx, ny};

        char &cell = _map[ny][wnx];
        if (cell == '.') {
            cell = ' ';
            _state.score += 10;
            _pelletsEaten++;
        } else if (cell == 'o') {
            cell = ' ';
            _state.score += 50;
            _pelletsEaten++;
            for (auto &g : _ghosts) {
                if (!g.inHouse) {
                    g.mode = GhostMode::Frightened;
                    g.frightenTimer = FRIGHTEN_DUR;
                }
            }
        }

        if (_pelletsEaten >= _totalPellets) {
            _state.hasWon = true;
            _state.isGameOver = true;
        }
        _state.gameTitle = "Pacman  Vies: " + std::to_string(_lives);
    }

    // ── Mouvement fantôme ──────────────────────────────────────────

    void Pacman::moveGhost(Ghost &ghost)
    {
        // ── Fantôme dans la ghost house ──────────────────────────
        if (ghost.inHouse) {
            if (ghost.releaseTimer > 0.0f)
                return; // encore verrouillé, ne bouge pas

            // Sortie : aligner sur la colonne de la porte puis monter
            if (ghost.pos.x != DOOR_COL) {
                int dx = (DOOR_COL - ghost.pos.x > 0) ? 1 : -1;
                char next = _map[ghost.pos.y][ghost.pos.x + dx];
                if (next != '#')
                    ghost.pos.x += dx;
            } else {
                // Monter vers la sortie
                if (ghost.pos.y > 0) {
                    char next = _map[ghost.pos.y - 1][ghost.pos.x];
                    if (next != '#') {
                        ghost.pos.y--;
                        if (ghost.pos.y <= EXIT_ROW)
                            ghost.inHouse = false;
                    }
                }
            }
            ghost.dir = {0, -1};
            return;
        }

        // ── Fantôme hors de la ghost house ───────────────────────
        static const PacPos DIRS[4] = {{1,0},{-1,0},{0,1},{0,-1}};
        PacPos reverse = {-ghost.dir.x, -ghost.dir.y};

        std::vector<PacPos> valid;
        for (auto &d : DIRS) {
            if (d == reverse) continue;
            int nx = ghost.pos.x + d.x;
            int ny = ghost.pos.y + d.y;
            if (!isWall(nx, ny, true))
                valid.push_back(d);
        }

        // Seule option : faire demi-tour
        if (valid.empty()) {
            if (!isWall(ghost.pos.x + reverse.x, ghost.pos.y + reverse.y, true)) {
                ghost.dir    = reverse;
                ghost.pos.x  = ((ghost.pos.x + ghost.dir.x) % MAP_W + MAP_W) % MAP_W;
                ghost.pos.y += ghost.dir.y;
            }
            return;
        }

        if (ghost.mode == GhostMode::Frightened) {
            ghost.dir = valid[std::rand() % valid.size()];
        } else {
            // Chase : minimise la distance au carré vers Pacman
            PacPos best  = valid[0];
            int bestDist = INT_MAX;
            for (auto &d : valid) {
                int nx = ghost.pos.x + d.x;
                int ny = ghost.pos.y + d.y;
                int dx = nx - _playerPos.x;
                int dy = ny - _playerPos.y;
                int dist = dx * dx + dy * dy;
                if (dist < bestDist) { bestDist = dist; best = d; }
            }
            ghost.dir = best;
        }
        // Wrapping horizontal sur la ligne tunnel
        ghost.pos.x = ((ghost.pos.x + ghost.dir.x) % MAP_W + MAP_W) % MAP_W;
        ghost.pos.y += ghost.dir.y;
    }

    // ── Collisions ─────────────────────────────────────────────────

    void Pacman::checkCollisions()
    {
        for (int i = 0; i < (int)_ghosts.size(); i++) {
            if (_ghosts[i].inHouse)             continue;
            if (!(_ghosts[i].pos == _playerPos)) continue;

            if (_ghosts[i].mode == GhostMode::Frightened) {
                // Manger le fantôme → retour dans la house
                _state.score += 200;
                _ghosts[i].pos = _ghostStarts[i];
                _ghosts[i].mode = GhostMode::Chase;
                _ghosts[i].dir = {1, 0};
                _ghosts[i].inHouse = true;
                _ghosts[i].releaseTimer = 3.0f;
            } else {
                _lives--;
                _state.gameTitle = "Pacman  Vies: " + std::to_string(_lives);
                if (_lives <= 0) {
                    _state.isGameOver = true;
                    _state.hasWon = false;
                } else {
                    // Reset Pacman + fantômes
                    _playerPos = {DOOR_COL, 13};
                    _playerDir = {0, 0};
                    _nextDir = {1, 0};
                    _playerTimer = 0.0f;
                    float releaseTimes[4] = {0.0f, 3.0f, 6.0f, 9.0f};
                    PacPos startDirs[4]   = {{1,0},{-1,0},{1,0},{-1,0}};
                    for (int j = 0; j < (int)_ghosts.size(); j++) {
                        _ghosts[j].pos = _ghostStarts[j];
                        _ghosts[j].dir = startDirs[j];
                        _ghosts[j].mode = GhostMode::Chase;
                        _ghosts[j].frightenTimer = 0.0f;
                        _ghosts[j].inHouse = true;
                        _ghosts[j].releaseTimer = releaseTimes[j];
                    }
                }
            }
        }
    }

    // ── Drawables ──────────────────────────────────────────────────

    void Pacman::buildState()
    {
        _state.drawables.clear();

        if (_state.isGameOver)
            return;

        // Murs, pellets, power pellets (@ et D non rendus → ghost house invisible)
        for (int y = 0; y < MAP_H; y++) {
            for (int x = 0; x < MAP_W; x++) {
                char c = _map[y][x];
                if (c == ' ' || c == '@') continue; // sol vide ou ghost house intérieur
                Drawable d;
                d.type = DrawableType::Rectangle;
                d.x = x;
                d.y = y;
                d.asciiChar = c;
                if (c == '#') d.color = Color::cyan();
                else if (c == '.')  d.color = Color::white();
                else if (c == 'o')  d.color = Color::yellow();
                else if (c == 'D')  d.color = Color::magenta(); // porte visible
                _state.drawables.push_back(d);
            }
        }
        // Fantômes
        for (auto &g : _ghosts) {
            Drawable d;
            d.type = DrawableType::Rectangle;
            d.x = g.pos.x;
            d.y = g.pos.y;
            d.asciiChar = (g.mode == GhostMode::Frightened) ? 'F' : 'G';
            d.color = (g.mode == GhostMode::Frightened) ? Color::cyan() : Color::red();
            _state.drawables.push_back(d);
        }

        // Pacman
        {
            Drawable d;
            d.type = DrawableType::Rectangle;
            d.x = _playerPos.x;
            d.y = _playerPos.y;
            d.asciiChar = 'C';
            d.color = Color::yellow();
            _state.drawables.push_back(d);
        }
    }

    // ── Accessors ──────────────────────────────────────────────────

    GameState Pacman::getState() const { return _state; }

    std::string Pacman::getName() const { return "pacman"; }
}
