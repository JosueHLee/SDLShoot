#ifndef SYSTEM_H
#define SYSTEM_H

#include <SDL_image.h>
#include <SDL_ttf.h>
//定义背景图片
struct Background
{
  SDL_Texture *texture;
  int width;
  int height;
  SDL_FPoint position;
};
struct FrameRate
{
  TTF_Font *font;
  SDL_Surface *surface;
  SDL_Texture *textTexture;
  SDL_Color color;
  int width;
  int height;
  SDL_FPoint position;
};
enum Status
{
  EXEC,
  PAUSE,
  OVER
};
#endif