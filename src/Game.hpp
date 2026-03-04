#pragma once
#include <SDL2/SDL.h>
#include "Renderer.hpp"
#include "Snake.hpp"
#include "Apple.hpp"

class Game {
  public:
    Game();
    ~Game();

    void run();
  private:
    void processInput();
    void update(float deltaTime);
    void render();

    SDL_Window* m_window;
    Renderer* m_renderer;
    Snake m_snake;
    Apple m_apple;

    bool m_running;
};