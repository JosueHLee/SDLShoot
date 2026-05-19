#include "SceneTitle.h"
#include <iostream>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>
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
  bgm = MIX_LoadAudio(game.getMixer(), "assets/music/03_Racing_Through_Asteroids_Loop.ogg", true);
  if(bgm == nullptr)
  {
    std::cerr << "Load bgm failed" << std::endl;
  }
  bgm_track = MIX_CreateTrack(game.getMixer());
  MIX_SetTrackAudio(bgm_track, bgm);
  MIX_PlayTrack(bgm_track, 0);
  titleFont = TTF_OpenFont("assets/font/VonwaonBitmap-16px.ttf", 64);
  textFont = TTF_OpenFont("assets/font/VonwaonBitmap-16px.ttf", 32);
  titleCard.font = titleFont;
  titleCard.color = {255, 255, 255, 255};
  hintCard.font = textFont;
  hintCard.color = {255, 255, 255, 255};
}
void SceneTitle::handleEvent(SDL_Event* event)
{
  if(event->key.scancode == SDL_SCANCODE_SPACE)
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
    MIX_StopTrack(bgm_track, 0);
    MIX_DestroyTrack(bgm_track);
    MIX_DestroyAudio(bgm);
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
  titleCard.surface = TTF_RenderText_Solid(titleCard.font, game.getTitle(),0, titleCard.color);
  titleCard.textTexture =  SDL_CreateTextureFromSurface(game.getRenderer(), titleCard.surface);
  titleCard.height = titleCard.surface->h;
  titleCard.width = titleCard.surface->w;
  titleCard.position.x = game.getWindowWidth() / 2 - titleCard.width / 2;
  titleCard.position.y = game.getWindowHeight() / 2 - titleCard.height / 2;
  SDL_FRect titleCardRect = {
    titleCard.position.x,
    titleCard.position.y,
    titleCard.width,
    titleCard.height
  };
  SDL_RenderTexture(game.getRenderer(), titleCard.textTexture, NULL, &titleCardRect);
  SDL_DestroySurface(titleCard.surface);
  SDL_DestroyTexture(titleCard.textTexture);
}
void SceneTitle::renderHint()
{
  std::string hintInfo = "press SPACE to start game";
  hintCard.surface = TTF_RenderText_Solid(hintCard.font, hintInfo.c_str(), 0, hintCard.color);
  hintCard.textTexture =  SDL_CreateTextureFromSurface(game.getRenderer(), hintCard.surface);
  //surface就是图片，可以直接获取宽和高
  hintCard.height = hintCard.surface->h;
  hintCard.width = hintCard.surface->w;
  hintCard.position.x = game.getWindowWidth() / 2 - hintCard.width / 2;
  hintCard.position.y = game.getWindowHeight() / 4 * 3 - hintCard.height / 2;
  SDL_FRect hintCardRect = {
    hintCard.position.x,
    hintCard.position.y,
    hintCard.width,
    hintCard.height
  };
  SDL_RenderTexture(game.getRenderer(), hintCard.textTexture, NULL, &hintCardRect);
  SDL_DestroySurface(hintCard.surface);
  SDL_DestroyTexture(hintCard.textTexture);
}
