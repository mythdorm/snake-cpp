#include "Renderer.hpp"
#include <SDL2/SDL_render.h>
#include <iostream>

Renderer::Renderer(SDL_Window* window) {
  m_renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  if (!m_renderer) {
    std::cerr << "Renderer creation failed: " << SDL_GetError() << "\n";
  }
}

Renderer::~Renderer() {
  SDL_DestroyRenderer(m_renderer);
}

void Renderer::clear() {
  SDL_RenderClear(m_renderer);
}

void Renderer::present() {
  SDL_RenderPresent(m_renderer);
}

void Renderer::setDrawColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
  SDL_SetRenderDrawColor(m_renderer, r, g, b, a);
}

void Renderer::drawRect(int x, int y, int w, int h) {
  SDL_Rect rect{x, y, w, h};
  SDL_RenderFillRect(m_renderer, &rect);
}