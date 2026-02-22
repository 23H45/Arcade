/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Dynamic library loader implementation
*/

#include "arcade/core/DLLoader.hpp"
#include <dlfcn.h>

namespace arcade
{
    DLLoader::DLLoader(const std::string &path)
        : _handle(nullptr), _path(path)
    {
        dlerror();
        _handle = dlopen(path.c_str(), RTLD_LAZY);
        if (!_handle)
            throw DLException(dlerror());
    }

    DLLoader::~DLLoader()
    {
        if (_handle)
            dlclose(_handle);
    }

    std::string DLLoader::getType() const
    {
        using gettype_t = const char *(*)();
        void *sym = getSymbol("getType");
        return std::string(reinterpret_cast<gettype_t>(sym)());
    }

    IGame *DLLoader::getGameInstance() const
    {
        using game_factory_t = IGame *(*)();
        void *sym = getSymbol("create");
        return reinterpret_cast<game_factory_t>(sym)();
    }

    IGraphical *DLLoader::getGraphicalInstance() const
    {
        using graphical_factory_t = IGraphical *(*)();
        void *sym = getSymbol("create");
        return reinterpret_cast<graphical_factory_t>(sym)();
    }

    void *DLLoader::getSymbol(const char *name) const
    {
        dlerror();
        void *sym = dlsym(_handle, name);
        const char *err = dlerror();
        if (err)
            throw DLException(err);
        return sym;
    }
}
