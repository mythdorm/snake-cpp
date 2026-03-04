#pragma once
#include <SDL2/SDL.h>

class Renderer {
public:
  Renderer(SDL_Window* window);
  ~Renderer();

  void clear();
  void present();

  void setDrawColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a);
  void drawRect(int x, int y, int w, int h);

private:
  SDL_Renderer* m_renderer;
};