#ifndef OBJECT_H
#define OBJECT_H

#include <SDL.h>
#include <SDL_ttf.h>

struct Player
{
  SDL_Texture *texture = nullptr;
  SDL_FPoint position = {0, 0};
  int width = 0;
  int height = 0;
  float speed = 200;//每秒移动的像素值
  int currentHealth = 10;
  int maxHealth = 10;

  Uint32 coolDown = 500; //500ms
  Uint32 lastShootTime = 0;
};

struct ProjectilePlayer
{
  SDL_Texture *texture = nullptr;
  SDL_FPoint position = {0, 0};
  int width = 0;
  int height = 0;
  float speed = 400;
  int damage = 1; //伤害
};

struct Enemy
{
  SDL_Texture *texture = nullptr;
  SDL_FPoint position = {0, 0};
  int width = 0;
  int height = 0;
  float speed = 150; //每秒移动的像素值
  float fluctuation = 50; //速度波动
  int currentHealth = 2;

  Uint32 coolDown = 2000; //1000ms
  Uint32 lastShootTime = 0;
};

struct ProjectileEnemy
{
  SDL_Texture *texture = nullptr;
  SDL_FPoint position = {0, 0};
  SDL_FPoint direction = {0, 0}; //归一化的方向向量 [cost, sint]
  int damage = 1;

  int width = 0;
  int height = 0;
  float speed = 300;
};

struct Explosion
{
  SDL_Texture *texture = nullptr;
  SDL_FPoint position = {0, 0};
  int width = 0;
  int height = 0;
  int currentFrame = 0;
  int totalFrame = 0;
  Uint32 startTime = 0;
  int FPS = 16; //一秒播放几帧
};

enum class ItemType
{
  LIFE,
  SHIELD,
  TIME
};
struct Item
{
  SDL_Texture *texture = nullptr;
  SDL_FPoint position = {0, 0};
  SDL_FPoint direction = {0, 0}; // 归一化方向
  int width = 0;
  int height = 0;
  int bounceCount = 3;
  int speed = 100;
  ItemType type = ItemType::LIFE;
};
struct UiHealth
{
  SDL_Texture *texture = nullptr;
  SDL_FPoint position = {0, 0};
  int width = 0;
  int height = 0;
};
struct ScoreCard
{
  TTF_Font *font = nullptr;
  SDL_Surface *surface = nullptr;
  SDL_Texture *textTexture = nullptr;
  SDL_Color color;
  SDL_FPoint position = {0, 0};
  int width = 0;
  int height = 0;
};
struct TitleCard
{
  TTF_Font *font = nullptr;
  SDL_Surface *surface = nullptr;
  SDL_Texture *textTexture = nullptr;
  SDL_Color color;
  SDL_FPoint position = {0, 0};
  int width = 0;
  int height = 0;
};
struct HintCard
{
  TTF_Font *font = nullptr;
  SDL_Surface *surface = nullptr;
  SDL_Texture *textTexture = nullptr;
  SDL_Color color;
  SDL_FPoint position = {0, 0};
  int width = 0;
  int height = 0;
};
#endif