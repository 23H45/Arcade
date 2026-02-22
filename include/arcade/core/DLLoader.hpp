/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Generic dynamic library loader
*/

#ifndef ARCADE_DLLOADER_HPP
#define ARCADE_DLLOADER_HPP

#include <string>
#include "arcade/ArcadeException.hpp"
#include "arcade/IGame.hpp"
#include "arcade/IGraphical.hpp"

namespace arcade
{
    class DLLoader
    {
    public:
        explicit DLLoader(const std::string &path);
        ~DLLoader();

        DLLoader(const DLLoader &) = delete;
        DLLoader &operator=(const DLLoader &) = delete;

        std::string getType() const;
        IGame *getGameInstance() const;
        IGraphical *getGraphicalInstance() const;

    private:
        void *getSymbol(const char *name) const;
        void *_handle;
        std::string _path;
    };
}

#endif // ARCADE_DLLOADER_HPP
