#pragma once
#include <SDL2/SDL_keycode.h>
#include <vector>
#include <SDL2/SDL.h>
#include "Renderer.hpp"
#include "Vec2.hpp"

// struct Vec2 {
//   int x;
//   int y;
// };

class Snake {
  public:
    Snake();

    void handleInput(SDL_Keycode key);
    void update(float deltaTime);
    void render(Renderer& renderer);
    Vec2 getHead();
    void grow(int times);
    bool m_dead;
    int m_size;
  private:
    std::vector<Vec2> m_body;
    Vec2 m_direction;
    Vec2 m_last_tail;

    float m_moveTimer;
    const float MOVE_INTERVAL = 0.15f;

    const int CELL_SIZE = 20;
};