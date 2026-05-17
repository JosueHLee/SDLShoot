#include "SceneTitle.h"
#include <iostream>
#include <SDL_image.h>
#include <SDL_mixer.h>
#include "Game.h"
#include "SceneMain.h"

SceneTitle::SceneTitle()
{

}
SceneTitle::~SceneTitle()
{

}
void SceneTitle::init()
{
  bgm = Mix_LoadMUS("assets/music/03_Racing_Through_Asteroids_Loop.ogg");
  if(bgm == nullptr)
  {
    std::cerr << "Load bgm failed" << std::endl;
  }
  Mix_PlayMusic(bgm, -1);
  titleFont = TTF_OpenFont("assets/font/VonwaonBitmap-16px.ttf", 64);
  textFont = TTF_OpenFont("assets/font/VonwaonBitmap-16px.ttf", 32);
  titleCard.font = titleFont;
  titleCard.color = {255, 255, 255, 255};
  hintCard.font = textFont;
  hintCard.color = {255, 255, 255, 255};
}
void SceneTitle::handleEvent(SDL_Event* event)
{
  if(event->key.keysym.scancode == SDL_SCANCODE_SPACE)
  {
    Scene *new_scene = new SceneMain();
    game.changeScene(new_scene);
  }
}
void SceneTitle::update(float deltaTime)
{
  timer += deltaTime;
  if(timer > 1.0f)
  {
    timer -= 1.0f;
  }
}
void SceneTitle::render()
{
  renderTitle();
  if(timer < 0.5f)
    renderHint();
}
void SceneTitle::clean()
{
  if(bgm != nullptr)
  {
    Mix_HaltMusic();
    Mix_FreeMusic(bgm);
  }
  if(titleFont != nullptr)
  {
    TTF_CloseFont(titleFont);
  }
  if(textFont != nullptr)
  {
    TTF_CloseFont(textFont);
  }
}
void SceneTitle::renderTitle()
{
  titleCard.surface = TTF_RenderUTF8_Solid(titleCard.font, game.getTitle(), titleCard.color);
  titleCard.textTexture =  SDL_CreateTextureFromSurface(game.getRenderer(), titleCard.surface);
  titleCard.height = titleCard.surface->h;
  titleCard.width = titleCard.surface->w;
  titleCard.position.x = game.getWindowWidth() / 2 - titleCard.width / 2;
  titleCard.position.y = game.getWindowHeight() / 2 - titleCard.height / 2;
  SDL_Rect titleCardRect = {
    static_cast<int>(titleCard.position.x),
    static_cast<int>(titleCard.position.y),
    titleCard.width,
    titleCard.height
  };
  SDL_RenderCopy(game.getRenderer(), titleCard.textTexture, NULL, &titleCardRect);
  SDL_FreeSurface(titleCard.surface);
  SDL_DestroyTexture(titleCard.textTexture);
}
void SceneTitle::renderHint()
{
  std::string hintInfo = "press SPACE to start game";
  hintCard.surface = TTF_RenderUTF8_Solid(hintCard.font, hintInfo.c_str(), hintCard.color);
  hintCard.textTexture =  SDL_CreateTextureFromSurface(game.getRenderer(), hintCard.surface);
  //surface就是图片，可以直接获取宽和高
  hintCard.height = hintCard.surface->h;
  hintCard.width = hintCard.surface->w;
  hintCard.position.x = game.getWindowWidth() / 2 - hintCard.width / 2;
  hintCard.position.y = game.getWindowHeight() / 4 * 3 - hintCard.height / 2;
  SDL_Rect hintCardRect = {
    static_cast<int>(hintCard.position.x),
    static_cast<int>(hintCard.position.y),
    hintCard.width,
    hintCard.height
  };
  SDL_RenderCopy(game.getRenderer(), hintCard.textTexture, NULL, &hintCardRect);
  SDL_FreeSurface(hintCard.surface);
  SDL_DestroyTexture(hintCard.textTexture);
}
