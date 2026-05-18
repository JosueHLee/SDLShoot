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
  name = "";
  isTyping = true;
  if(!SDL_IsTextInputActive())
  {
    SDL_StartTextInput();
  }
  if(!SDL_IsTextInputActive())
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
  if(SDL_IsTextInputActive())
  {
    SDL_StopTextInput();
  }
}
void SceneEnd::handleEvent(SDL_Event *event)
{
  if(event->type == SDL_TEXTINPUT)
  {
    name += event->text.text;
  }
  if(event->type == SDL_KEYDOWN)
  {
    if(event->key.keysym.scancode == SDL_SCANCODE_RETURN)
    {
      isTyping = false;
    }
    if(event->key.keysym.scancode == SDL_SCANCODE_BACKSPACE)
    {
      removeLastUTF8Char();
    }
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
  renderTextCardCenter("YOUR SCORE: " + std::to_string(game.getScore()), game.getWindowHeight() / 4, 
    {0, 255, 0, 255});
  renderTextCardCenter("GAME OVER", game.getWindowHeight() / 2, {255, 255, 255, 255});
  renderTextCardCenter("print your name, press 'enter' to comfirm:", game.getWindowHeight() / 8 * 5, 
    {255, 255, 255, 255});
  if(name != "")
  {
    SDL_FPoint position =  renderTextCardCenter(name, game.getWindowHeight() / 4 * 3, 
    {0, 204, 204, 255});
    if(currentBlinkTime < 0.5f)
      renderTextCard("_", position, {0, 204, 204, 255});
  }
  else if(currentBlinkTime < 0.5f)
      renderTextCardCenter("_", game.getWindowHeight() / 4 * 3, 
        {0, 204, 204, 255});
}
SDL_FPoint SceneEnd::renderTextCardCenter(std::string text, float y, SDL_Color color)
{
  SDL_Surface *surface = TTF_RenderUTF8_Blended(textFont, text.c_str(), color);
  SDL_Texture *textTexture = SDL_CreateTextureFromSurface(game.getRenderer(), surface);
  int width = surface->w;
  int height = surface->h;
  float x = game.getWindowWidth() / 2 - width / 2;
  SDL_Rect textCardRect = {
    static_cast<int>(x),
    static_cast<int>(y),
    width,
    height
  };
  SDL_RenderCopy(game.getRenderer(), textTexture, NULL, &textCardRect);
  SDL_FreeSurface(surface);
  SDL_DestroyTexture(textTexture);
  return {x + width, y};
}
void SceneEnd::renderTextCard(std::string text, SDL_FPoint position, SDL_Color color)
{
  SDL_Surface *surface = TTF_RenderUTF8_Blended(textFont, text.c_str(), color);
  SDL_Texture *textTexture = SDL_CreateTextureFromSurface(game.getRenderer(), surface);
  int width = surface->w;
  int height = surface->h;
  SDL_Rect textCardRect = {
    static_cast<int>(position.x),
    static_cast<int>(position.y),
    width,
    height
  };
  SDL_RenderCopy(game.getRenderer(), textTexture, NULL, &textCardRect);
  SDL_FreeSurface(surface);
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