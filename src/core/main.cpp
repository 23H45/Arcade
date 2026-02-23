/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Entry point
*/

#include <iostream>
#include <filesystem>
#include "arcade/core/Core.hpp"
#include "arcade/core/DLLoader.hpp"

static std::string findFirstGraphical(const std::string &libDir)
{
    if (!std::filesystem::exists(libDir))
        return "";
    std::vector<std::string> graphicals;
    for (const auto &entry : std::filesystem::directory_iterator(libDir)) {
        const std::string path = entry.path().string();
        const auto ext = entry.path().extension();
        if (ext != ".so" && ext != ".dylib") continue;
        try {
            arcade::DLLoader loader(path);
            if (loader.getType() == "graphical")
                graphicals.push_back(path);
        } catch (...) { continue; }
    }
    // Préférer ncurses (toujours disponible), sinon prendre la première trouvée
    for (const auto &p : graphicals)
        if (p.find("ncurses") != std::string::npos)
            return p;
    return graphicals.empty() ? "" : graphicals[0];
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        std::cerr << "Usage: ./arcade ./lib/arcade_<lib>.so" << std::endl;
        return 84;
    }

    std::string libPath = argv[1];
    std::string graphicalLib;

    try {
        arcade::DLLoader loader(libPath);
        std::string type = loader.getType();
        if (type == "graphical") {
            graphicalLib = libPath;
        } else {
            // argument is a game/menu lib → auto-find first graphical lib
            graphicalLib = findFirstGraphical("./lib");
            if (graphicalLib.empty()) {
                std::cerr << "Error: no graphical library found in ./lib" << std::endl;
                return 84;
            }
        }
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }

    try {
        arcade::Core core(graphicalLib);
        core.run();
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }

    return 0;
}
