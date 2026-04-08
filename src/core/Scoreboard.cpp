/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Scoreboard implementation
*/

#include <fstream>
#include <sstream>
#include <algorithm>
#include "arcade/Scoreboard.hpp"

namespace arcade
{
    void Scoreboard::save(const std::string &name, const std::string &game, int score)
    {
        // On ne sauvegarde que si le score améliore le record du joueur
        auto existing = load();
        for (auto &e : existing) {
            if (e.name == name && e.game == game && e.score >= score)
                return; // pas une amélioration
            if (e.name == name && e.game == game && e.score < score) {
                // met à jour en réécrivant tout le fichier
                e.score = score;
                std::ofstream f(FILE_PATH, std::ios::trunc);
                for (const auto &s : existing)
                    f << s.game << ":" << s.name << ":" << s.score << "\n";
                return;
            }
        }
        // nouveau joueur ou nouveau jeu
        std::ofstream f(FILE_PATH, std::ios::app);
        f << game << ":" << name << ":" << score << "\n";
    }

    std::vector<ScoreEntry> Scoreboard::load()
    {
        std::vector<ScoreEntry> entries;
        std::ifstream f(FILE_PATH);
        if (!f.is_open())
            return entries;

        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::istringstream ss(line);
            std::string game, name, scoreStr;
            if (!std::getline(ss, game, ':'))  continue;
            if (!std::getline(ss, name, ':'))  continue;
            if (!std::getline(ss, scoreStr))   continue;
            try {
                entries.push_back({name, game, std::stoi(scoreStr)});
            } catch (...) {}
        }
        return entries;
    }

    std::vector<ScoreEntry> Scoreboard::getTop(const std::string &game, int n)
    {
        auto all = load();
        std::vector<ScoreEntry> filtered;
        for (const auto &e : all)
            if (e.game == game)
                filtered.push_back(e);
        std::sort(filtered.begin(), filtered.end(),
            [](const ScoreEntry &a, const ScoreEntry &b){ return a.score > b.score; });
        if ((int)filtered.size() > n)
            filtered.resize(n);
        return filtered;
    }
}
