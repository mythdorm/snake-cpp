#include "Game.hpp"
#include <SDL2/SDL_timer.h>
#include <iostream>
#include <string>

Game::Game() 
  : m_window(nullptr), 
  m_renderer(nullptr), 
  m_running(true) 
{
  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    std::cerr << SDL_GetError() << "\n";
    m_running = false;
    return;
  }

  m_window = SDL_CreateWindow(
    "Snake",
    100, 100,
    800, 600,
    SDL_WINDOW_SHOWN
  );

  if (!m_window) {
    std::cerr << SDL_GetError() << "\n";
    m_running = false;
    return;
  }

  m_renderer = new Renderer(m_window);
}

Game::~Game() {
  delete m_renderer;
  SDL_DestroyWindow(m_window);
  SDL_Quit();
}

void Game::run() {
  Uint32 lastTicks = SDL_GetTicks();

  while (m_running) {
    Uint32 currentTicks = SDL_GetTicks();
    float deltaTime = (currentTicks - lastTicks) / 1000.0f;
    lastTicks = currentTicks;

    processInput();
    update(deltaTime);
    render();
  }
}

void Game::processInput() {
  SDL_Event event;
  while (SDL_PollEvent(&event)) {
    if (event.type == SDL_QUIT) m_running = false;

    if (event.type == SDL_KEYDOWN) m_snake.handleInput(event.key.keysym.sym);
  }
}

void Game::update(float deltaTime) {
  if (!m_snake.m_dead) {
    m_snake.update(deltaTime);
    m_apple.update(deltaTime);

    Vec2 head = m_snake.getHead();
    Vec2 apple = m_apple.getApple();

    if (head.x == apple.x && head.y == apple.y) {
      m_apple.eat();
      m_snake.grow(1);
    }
  }
}

void Game::render() {
  m_renderer->setDrawColor(20, 20, 20, 255);
  m_renderer->clear();

  m_snake.render(*m_renderer);
  m_apple.render(*m_renderer);

  m_renderer->present();
}