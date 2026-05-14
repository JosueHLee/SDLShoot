#include "SceneMain.h"
#include <SDL_image.h>
#include <format>
#include <iostream>
#include <sstream>
#include <iomanip>
#include "Game.h"

SceneMain::SceneMain(): game(Game::getInsatnce())
{

}
SceneMain::~SceneMain()
{

}
void SceneMain::init()
{
  //初始化玩家速度
  player.speed = 100;
  //不能在这里game = Game::getInstance(),因为引用必须在初始化时就赋值，这也是为什么构造函数参数列表能被赋值的原因
  player.texture = IMG_LoadTexture(game.getRenderer(), "assets/image/SpaceShip.png");
  if(player.texture == nullptr)
  {
    std::cerr << "Load player_image failed" << std::endl;
  }
  //从文件中获取宽和高
  SDL_QueryTexture(player.texture, NULL, NULL, &player.width, &player.height);
  player.width /= 4;
  player.height /= 4;
  player.position = {(float)game.getWindowWidth() / 2 - (float)player.width / 2,
                      (float)game.getWindowHeight()- (float)player.height};
  SDL_SetTextureColorMod(player.texture, 255, 0, 0);

  //加载背景图片
  background.texture = IMG_LoadTexture(game.getRenderer(), "assets/image/bg.png");
  if(background.texture == nullptr)
  {
    std::cerr << "Load backgound_image failed" << std::endl;
  }
  background.width = game.getWindowWidth();
  background.height = game.getWindowHeight();
  background.position.x = 0;
  background.position.y = 0;

  //显示游戏帧率
  // SDL_Rect dstrect = {200, 200, 200, 200};
  frameRate.font = TTF_OpenFont("assets/font/VonwaonBitmap-16px.ttf", 16);
  if(frameRate.font == nullptr)
  {
    std::cerr << "Open ttf_file failed" << std::endl;
  }
  frameRate.color = {255, 0, 0, 255};
  frameRate.position.x = 0;
  frameRate.position.y = 0;
}
void SceneMain::handleEvent(SDL_Event *event)
{
  switch(event->type)
  {

  }
}
void SceneMain::update(float deltaTime)
{
  frameRateCompute(deltaTime);
  keyboardControl(deltaTime);
}
void SceneMain::render()
{
  //用这个强转不会报错
  SDL_Rect playerRect = {
    static_cast<int>(player.position.x), 
    static_cast<int>(player.position.y), 
    player.width, 
    player.height};
  
  SDL_Rect backgroundRect = {
    static_cast<int>(background.position.x), 
    static_cast<int>(background.position.y),
    background.width,
    background.height
  };
  SDL_Rect frameRateRect = {
    static_cast<int>(frameRate.position.x), 
    static_cast<int>(frameRate.position.y),
    frameRate.width,
    frameRate.height
  };
  SDL_RenderCopy(game.getRenderer(), background.texture, NULL, &backgroundRect);
  SDL_RenderCopy(game.getRenderer(), player.texture, NULL, &playerRect);
  SDL_RenderCopy(game.getRenderer(), frameRate.textTexture, NULL, &frameRateRect);
}
void SceneMain::clean()
{
  if(player.texture != nullptr)
  {
    SDL_DestroyTexture(player.texture);
  }
  SDL_FreeSurface(frameRate.surface);
  SDL_DestroyTexture(frameRate.textTexture);
  TTF_CloseFont(frameRate.font);
  TTF_Quit();
}

void SceneMain::keyboardControl(float deltaTime)
{
  auto keyboardState = SDL_GetKeyboardState(NULL);
  if(keyboardState[SDL_SCANCODE_LSHIFT])
  {
    player.speed = 200;
  }
  else
  {
    player.speed = 100;
  }
  if(keyboardState[SDL_SCANCODE_A])
  {
    player.position.x -= player.speed * deltaTime;
  }
  if(keyboardState[SDL_SCANCODE_D])
  {
    player.position.x += player.speed * deltaTime;
  }
  if(keyboardState[SDL_SCANCODE_W])
  {
    player.position.y -= player.speed * deltaTime;
  }
  if(keyboardState[SDL_SCANCODE_S])
  {
    player.position.y += player.speed * deltaTime;
  }

  if(player.position.x < 0)
  {
    player.position.x = 0;
  }
  else if(player.position.x > game.getWindowWidth() - player.width)
  {
    player.position.x = game.getWindowWidth() - player.width;
  }
  if(player.position.y < 0)
  {
    player.position.y = 0;
  }
  else if(player.position.y > game.getWindowHeight() - player.height)
  {
    player.position.y = game.getWindowHeight() - player.height;
  }
}
void SceneMain::frameRateCompute(float deltaTime)
{
  std::ostringstream oss;
  oss<< std::fixed << std::setprecision(1) << 1 / deltaTime;
  std::string FPSstr = oss.str();

  // 清空
    oss.str("");
    oss.clear();

  oss << std::fixed << std::setprecision(4) << deltaTime;
  std::string deltaTimeStr = oss.str();
  const char* fpsInfo = ("FPS: " +  FPSstr + 
    " delta: " + deltaTimeStr).c_str();
  frameRate.surface = TTF_RenderUTF8_Blended(frameRate.font, fpsInfo, frameRate.color);
  frameRate.textTexture = SDL_CreateTextureFromSurface(game.getRenderer(), frameRate.surface);
  frameRate.height = 16;
  frameRate.width = 23 * frameRate.height;
}