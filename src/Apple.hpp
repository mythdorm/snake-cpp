#pragma once
#include "Renderer.hpp"
#include "Vec2.hpp"

// struct Vec2 {
//   int x;
//   int y;
// };

class Apple {
  public:
    Apple();

    void render(Renderer& renderer);
    void cultivate();
    void update(float deltaTime);
    Vec2 getApple();
    void eat();
  private:
    Vec2 m_pos;
    const int SIZE = 20;
};