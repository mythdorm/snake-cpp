#include "Snake.hpp"
#include "Vec2.hpp"
#include <SDL2/SDL_keycode.h>
#include <iostream>

Snake::Snake() 
  : m_direction{1,0}, 
  m_moveTimer(0.0f) 
{
  m_body.push_back({10,10});
  m_dead = false;
  grow(2);
}

void Snake::handleInput(SDL_Keycode key) {
  if (key == SDLK_UP && m_direction.y == 0) {
    m_direction = {0,-1};
  } else if (key == SDLK_DOWN && m_direction.y == 0) {
    m_direction = {0,1};
  } else if (key == SDLK_LEFT && m_direction.x == 0) {
    m_direction = {-1,0};
  } else if (key == SDLK_RIGHT && m_direction.x == 0) {
    m_direction = {1,0};
  }
}

void Snake::update(float deltaTime) {
  m_moveTimer += deltaTime;

  if (m_moveTimer >= MOVE_INTERVAL) {
    m_moveTimer = 0.0f;

    Vec2 newHead = m_body.front();
    newHead.x += m_direction.x;
    newHead.y += m_direction.y;

    m_body.insert(m_body.begin(), newHead);
    m_last_tail = m_body.back();
    m_body.pop_back();

    if (newHead.x <= 0 || newHead.x >= 800/20 || newHead.y <= 0 || newHead.y >= 600/2) {
      m_dead = true;
      std::cout << "Score: " + std::to_string((m_size + 1) * 100) + "\n";
    } else {
      m_dead = false;
    }
  }
}

void Snake::render(Renderer& renderer) {
  renderer.setDrawColor(0, 200, 0, 255);

  for(const auto& segment : m_body) {
    renderer.drawRect(
      segment.x * CELL_SIZE,
      segment.y * CELL_SIZE,
      CELL_SIZE,
      CELL_SIZE
    );
  }
}

void Snake::grow(int times) {
  for (int i = 0; i < times; i++) {
    m_body.push_back({(m_last_tail.x), (m_last_tail.y)});
    m_size += 1;
  }
}

Vec2 Snake::getHead() {
  return m_body.front(); 
}