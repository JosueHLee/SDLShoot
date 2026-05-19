#include "game.h"
#include "SceneMain.h"
#include "SceneTitle.h"
#include <fstream>
Game::Game()
{

}
Game::~Game()
{
  saveData();
  clean();
}
void Game::init()
{
  isRunning = true;
  std::cout << title << " is booting..." << std::endl;
  loadData();

  if(!SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO))
  {
    std::cerr << "SDL_Init_Error: " << SDL_GetError() << std::endl;
    isRunning = false;
  }
  // if(Mix_Init(MIX_INIT_MP3 | MIX_INIT_OGG) != (MIX_INIT_MP3 | MIX_INIT_OGG))
  // {
  //   std::cerr << "MIX_Init_Error: " << IMG_GetError() << std::endl;
  //   isRunning = false;
  // }
  if(!MIX_Init())
  {
    std::cerr << "MIX_Init_Error: " << SDL_GetError() << std::endl;
  }
  if((mixer =  MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL)) == NULL)
  {
    std::cerr << "MIX_Openaudio_Error" << SDL_GetError() << std::endl;
    isRunning = false;
  }
  // //设置音效数量
  // Mix_AllocateChannels(32);

  // //设置音乐和音效音量
  // Mix_VolumeMusic(MIX_MAX_VOLUME / 4);
  // Mix_Volume(-1, MIX_MAX_VOLUME / 8);

  if(!TTF_Init())
  {
    std::cerr << "TTF_Init_Error: " << SDL_GetError() << std::endl;
    isRunning = false;
  }
  window = SDL_CreateWindow(title, 1600, 1200, 0);
  renderer = SDL_CreateRenderer(window, NULL);
  SDL_SetRenderLogicalPresentation(renderer, windowWidth, windowHeight, SDL_LOGICAL_PRESENTATION_LETTERBOX);
  
  currentScene = new SceneTitle();
  currentScene->init();
}
void Game::run()
{
  while(isRunning)
  {
    auto frameStart = SDL_GetTicks();
    SDL_Event event;
    handleEvent(&event);
    update(deltaTime);
    render();
    auto frameEnd = SDL_GetTicks();
    auto diff = frameEnd - frameStart;
    if(diff < (unsigned int)frameTime)
    {
      SDL_Delay(frameTime - diff);
      deltaTime = frameTime / 1000.0f;
    }
    else
    {
      deltaTime = diff / 1000.0f;
    }
  }
}

void Game::update(float deltaTime)
{
  currentScene->update(deltaTime);
}

void Game::render()
{
  SDL_RenderClear(renderer);
  currentScene->render();
  SDL_RenderPresent(renderer);
}

void Game::handleEvent(SDL_Event *event)
{
  while (SDL_PollEvent(event))
  {
    if (event->type == SDL_EVENT_QUIT)
    {
        isRunning = false;
    }
    currentScene->handleEvent(event);
  }
}

void Game::clean()
{
  // SDL_DestroyTexture(texture);
  // IMG_Quit();
  TTF_Quit();
  MIX_DestroyMixer(mixer);
  MIX_Quit();
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}

void Game::changeScene(Scene *scene)
{
  if(currentScene != nullptr)
  {
    currentScene->clean();
    delete currentScene;
  }
  currentScene = scene;
  currentScene->init();
}
void Game::insertRank(std::string name, int score)
{
  rank.insert({score, name});
  if(rank.size() > 8)
  {
    //end不是最后一个元素，是最后一个元素的下一个空隙
    rank.erase(--rank.end());
  }
}
void Game::saveData()
{
  std::ofstream file;
  file.open("data.txt", std::ios::out);
  if(!file)
  {
    std::cerr << "open data.txt failed" << std::endl;
  }
  for(auto it = rank.begin(); it != rank.end(); it++)
  {
    file << (*it).first << " " << (*it).second << std::endl;
  }
  file.close();
}
void Game::loadData()
{
  std::ifstream file;
  file.open("data.txt", std::ios::in);
  if(!file)
  {
    std::cerr << "open data.txt failed" << std::endl;
  }
  int score;
  std::string name;
  while(file >> score >> name)
  {
    rank.insert({score, name});
  }
  file.close();
}