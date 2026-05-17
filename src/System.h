#ifndef SYSTEM_H
#define SYSTEM_H

#include <SDL_image.h>
#include <SDL_ttf.h>
#include <string>
//定义背景图片
struct Background
{
  SDL_Texture *texture = nullptr;
  int width = 0;
  int height = 0;
  SDL_FPoint position = {0, 0};
  int speed = 30;
  float offset = 0;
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
enum class Status
{
  EXEC,
  PAUSE,
  OVER
};
#endif