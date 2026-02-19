/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Custom exception hierarchy
*/

#ifndef ARCADE_EXCEPTION_HPP
#define ARCADE_EXCEPTION_HPP

#include <exception>
#include <string>

namespace arcade
{
    class ArcadeException : public std::exception
    {
    public:
        explicit ArcadeException(const std::string &msg) : _msg(msg) {}
        const char *what() const noexcept override { return _msg.c_str(); }
    private:
        std::string _msg;
    };

    class DLException : public ArcadeException
    {
    public:
        explicit DLException(const std::string &msg)
            : ArcadeException("DL Error: " + msg) {}
    };

    class CoreException : public ArcadeException
    {
    public:
        explicit CoreException(const std::string &msg)
            : ArcadeException("Core Error: " + msg) {}
    };
}

#endif // ARCADE_EXCEPTION_HPP
