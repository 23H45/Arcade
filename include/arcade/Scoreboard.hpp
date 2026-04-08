/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Scoreboard - persistent score storage
*/

#ifndef ARCADE_SCOREBOARD_HPP
#define ARCADE_SCOREBOARD_HPP

#include <string>
#include <vector>

namespace arcade
{
    struct ScoreEntry {
        std::string name;
        std::string game;
        int score;
    };

    class Scoreboard {
    public:
        static void save(const std::string &name,
            const std::string &game,
            int score);
        static std::vector<ScoreEntry> load();
        static std::vector<ScoreEntry> getTop(const std::string &game, int n = 5);

        static constexpr const char *FILE_PATH = "./scores.dat";
    };
}

#endif // ARCADE_SCOREBOARD_HPP
