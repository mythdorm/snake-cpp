#include "Apple.hpp"
#include "Vec2.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

Apple::Apple()
{
  std::cout << "Hello World";
  cultivate();
}

void Apple::cultivate() {
  srand(time(0));

  int min_x = 0;
  int min_y = 0;

  int max_x = 800/20;
  int max_y = 600/20;

  m_pos = {
    (rand() % (max_x - min_x + 1)) + min_x,
    (rand() % (max_y - min_y + 1)) + min_y,
  };

  std::cout << std::to_string(m_pos.x) +", "+ std::to_string(m_pos.y) + "\n";
}

void Apple::update(float deltaTime) {
  if (true) {
    m_pos.x = m_pos.x;
    m_pos.y = m_pos.y;
  }
}

void Apple::render(Renderer& renderer) {
  renderer.setDrawColor(200, 0, 0, 255);

  // std::cout << std::to_string(m_pos.x) +", "+ std::to_string(m_pos.y);

  renderer.drawRect(
    m_pos.x * SIZE,
    m_pos.y * SIZE,
    SIZE,
    SIZE
  );
}

Vec2 Apple::getApple() {
  return m_pos;
}

void Apple::eat() {
  cultivate();
}