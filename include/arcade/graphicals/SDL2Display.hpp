/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** SDL2 graphical library
*/

#ifndef ARCADE_SDL2_DISPLAY_HPP
#define ARCADE_SDL2_DISPLAY_HPP

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "arcade/IGraphical.hpp"

namespace arcade
{
    class SDL2Display : public IGraphical {
    public:
        SDL2Display();
        ~SDL2Display();

        void init() override;
        void close() override;
        std::vector<Event> pollEvents() override;
        void clear() override;
        void render(const GameState &state) override;
        void display() override;
        std::string getName() const override;

    private:
        void renderMenu(const GameState &state);
        void renderGame(const GameState &state);
        void renderGameOver(const GameState &state);
        void drawText(const std::string &text, int x, int y,
                      SDL_Color color, int size = 18);
        void drawRect(int x, int y, int w, int h, SDL_Color color);
        void drawBorder(int x, int y, int w, int h, SDL_Color color, int thick = 2);

        SDL_Window *_window;
        SDL_Renderer *_renderer;
        TTF_Font *_fontLarge;
        TTF_Font *_fontMed;
        TTF_Font *_fontSmall;

        int _winW;
        int _winH;

        static constexpr int TILE = 28;
    };
}

#endif // ARCADE_SDL2_DISPLAY_HPP
