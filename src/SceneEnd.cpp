#include "SceneEnd.h"
#include <iostream>
#include "Game.h"

SceneEnd::SceneEnd()
{

}
SceneEnd::~SceneEnd()
{

}

void SceneEnd::init()
{
  textFont = TTF_OpenFont("assets/font/VonwaonBitmap-16px.ttf", 64);
  if(textFont == nullptr)
  {
    std::cout << "open font failed!" << std::endl;
  }
  titleCard.font = textFont;
  titleCard.color = {255,  255, 255, 255};
}
void SceneEnd::clean()
{
  if(textFont != nullptr)
  {
    TTF_CloseFont(textFont);
  }
}
void SceneEnd::handleEvent(SDL_Event *event)
{

}
void SceneEnd::update(float deltaTime)
{

}
void SceneEnd::render()
{
  renderTitleCard();
}
void SceneEnd::renderTitleCard()
{
  std::string title = "GAME OVER";
  titleCard.surface = TTF_RenderUTF8_Blended(titleCard.font, title.c_str(), titleCard.color);
  titleCard.textTexture = SDL_CreateTextureFromSurface(game.getRenderer(), titleCard.surface);
  titleCard.width = titleCard.surface->w;
  titleCard.height = titleCard.surface->h;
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