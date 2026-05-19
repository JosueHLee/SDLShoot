#include "SceneEnd.h"
#include <iostream>
#include "Game.h"
#include "SceneMain.h"

SceneEnd::SceneEnd()
{

}
SceneEnd::~SceneEnd()
{

}

void SceneEnd::init()
{
  name = "";
  isTyping = true;
  if(!SDL_TextInputActive(game.getWindow()))
  {
    SDL_StartTextInput(game.getWindow());
  }
  if(!SDL_TextInputActive(game.getWindow()))
  {
    std::cout << "start text_input failed!" << std::endl;
  }
  textFont = TTF_OpenFont("assets/font/VonwaonBitmap-16px.ttf", 32);
  if(textFont == nullptr)
  {
    std::cout << "open font failed!" << std::endl;
  }
}
void SceneEnd::clean()
{
  if(textFont != nullptr)
  {
    TTF_CloseFont(textFont);
  }
  if(SDL_TextInputActive(game.getWindow()))
  {
    SDL_StopTextInput(game.getWindow());
  }
}
void SceneEnd::handleEvent(SDL_Event *event)
{
  if(isTyping)
  { 
    if(event->type == SDL_EVENT_TEXT_INPUT)
    {
      name += event->text.text;
    }
    if(event->type == SDL_EVENT_KEY_DOWN)
    {
      if(event->key.scancode == SDL_SCANCODE_RETURN)
      {
        if(name == "")
        {
          name = "无名氏";
        }
        game.insertRank(name, game.getScore());
        isTyping = false;
      }
      if(event->key.scancode == SDL_SCANCODE_BACKSPACE)
      {
        removeLastUTF8Char();
      }
    } 
  }
  else if(event->key.scancode == SDL_SCANCODE_R)
  {
    Scene *new_scene = new SceneMain();
    game.changeScene(new_scene);
    game.setScore(0);
    
  }
}
void SceneEnd::update(float deltaTime)
{
  currentBlinkTime += deltaTime;
  if(currentBlinkTime >= blinkTime)
  {
    currentBlinkTime -= blinkTime;
  }
}

void SceneEnd::render()
{
  if(isTyping)
  {
    render1();
  }
  else
  {
    render2();
  }
}
void SceneEnd::render2()
{
  TextCard textCard;
  renderTextCardCenter("得分榜",20, {255, 255, 255, 255}, &textCard);
  int i = 1;
  float posY = game.getWindowHeight() * 0.1;
  for(auto it = game.getRank().begin(); it != game.getRank().end();)
  {
    renderTextCard(std::to_string(i) + "." + (*it).second, {100, i * posY}, {255,255,255,255});
    renderTextCard(std::to_string((*it).first), {100, i * posY}, {255,255,255,255}, true);
    i++;
    it++;
  }
  if(currentBlinkTime < 0.5f)
    renderTextCardCenter("按R重新开始游戏", game.getWindowHeight() / 8 * 7, {255, 255, 255, 255}, &textCard);
}
void SceneEnd::render1()
{
  TextCard textCard;
  renderTextCardCenter("YOUR SCORE: " + std::to_string(game.getScore()), game.getWindowHeight() / 4, 
    {0, 255, 0, 255}, &textCard);
  renderTextCardCenter("GAME OVER", game.getWindowHeight() / 2, {255, 255, 255, 255}, &textCard);
  renderTextCardCenter("print your name, press 'enter' to comfirm:", game.getWindowHeight() / 8 * 5, 
    {255, 255, 255, 255}, &textCard);
  if(name != "")
  {
    renderTextCardCenter(name, game.getWindowHeight() / 4 * 3, 
    {0, 204, 204, 255}, &textCard);
    if(currentBlinkTime < 0.5f)
      renderTextCard("_", {textCard.position.x + textCard.width, textCard.position.y}, {0, 204, 204, 255});
  }
  else if(currentBlinkTime < 0.5f)
      renderTextCardCenter("_", game.getWindowHeight() / 4 * 3, 
        {0, 204, 204, 255}, &textCard);
}
void SceneEnd::renderTextCardCenter(std::string text, float y, SDL_Color color, TextCard *textcard)
{
  SDL_Surface *surface = TTF_RenderText_Blended(textFont, text.c_str(), 0, color);
  SDL_Texture *textTexture = SDL_CreateTextureFromSurface(game.getRenderer(), surface);
  int width = surface->w;
  int height = surface->h;
  float x = game.getWindowWidth() / 2 - width / 2;
  SDL_FRect textCardRect = {
    x,
    y,
    width,
    height
  };
  SDL_RenderTexture(game.getRenderer(), textTexture, NULL, &textCardRect);
  SDL_DestroySurface(surface);
  SDL_DestroyTexture(textTexture);
  textcard->position.x = x;
  textcard->position.y = y;
  textcard->width = width;
  textcard->height = height;
}
void SceneEnd::renderTextCard(std::string text, SDL_FPoint position, SDL_Color color)
{
  SDL_Surface *surface = TTF_RenderText_Blended(textFont, text.c_str(), 0, color);
  SDL_Texture *textTexture = SDL_CreateTextureFromSurface(game.getRenderer(), surface);
  int width = surface->w;
  int height = surface->h;
  SDL_FRect textCardRect = {
    position.x,
    position.y,
    width,
    height
  };
  SDL_RenderTexture(game.getRenderer(), textTexture, NULL, &textCardRect);
  SDL_DestroySurface(surface);
  SDL_DestroyTexture(textTexture);
}
void SceneEnd::renderTextCard(std::string text, SDL_FPoint position, SDL_Color color, bool isFromRight)
{
  SDL_Surface *surface = TTF_RenderText_Blended(textFont, text.c_str(), 0, color);
  SDL_Texture *textTexture = SDL_CreateTextureFromSurface(game.getRenderer(), surface);
  int width = surface->w;
  int height = surface->h;
  SDL_FRect textCardRect = {
    isFromRight? game.getWindowWidth() -  position.x : position.x,
    position.y,
    width,
    height
  };
  SDL_RenderTexture(game.getRenderer(), textTexture, NULL, &textCardRect);
  SDL_DestroySurface(surface);
  SDL_DestroyTexture(textTexture);
}
void SceneEnd::removeLastUTF8Char()
{
  if(name == "")
  {
    return;
  }
  //& 优先级比 == 还低...
  while((name.back() & 0x80) == 0x80 && (name.back() & 0x40) == 0x00)
  {

    name.pop_back();
  }
  name.pop_back();
}