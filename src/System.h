#ifndef SYSTEM_H
#define SYSTEM_H

#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>
//定义背景图片
struct Background
{
  SDL_Texture *texture = nullptr;
  float width = 0;
  float height = 0;
  SDL_FPoint position = {0, 0};
  int speed = 30;
  float offset = 0;
};
struct TextCard
{
  TTF_Font *font;
  SDL_Surface *surface;
  SDL_Texture *textTexture;
  SDL_Color color;
  float width;
  float height;
  SDL_FPoint position;
};
enum class Status
{
  EXEC,
  PAUSE,
  OVER
};
#endif