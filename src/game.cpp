#include "game.h"
#include "SceneMain.h"
#include "SceneTitle.h"
#include <fstream>
Game::Game()
{

}
Game::~Game()
{

}
void Game::init()
{
  isRunning = true;
  std::cout << title << " is booting..." << std::endl;
  loadData();

  if(SDL_Init(SDL_INIT_EVERYTHING) != 0)
  {
    std::cerr << "SDL_Init_Error: " << SDL_GetError() << std::endl;
    isRunning = false;
  }
  if(IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG) != (IMG_INIT_PNG | IMG_INIT_JPG))
  {
    std::cerr << "IMG_Init_Error: " << IMG_GetError() << std::endl;
    isRunning = false;
  }
  if(Mix_Init(MIX_INIT_MP3 | MIX_INIT_OGG) != (MIX_INIT_MP3 | MIX_INIT_OGG))
  {
    std::cerr << "MIX_Init_Error: " << IMG_GetError() << std::endl;
    isRunning = false;
  }
  if(Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
  {
    std::cerr << "MIX_Openaudio" << Mix_GetError() << std::endl;
    isRunning = false;
  }
  //设置音效数量
  Mix_AllocateChannels(32);

  //设置音乐和音效音量
  Mix_VolumeMusic(MIX_MAX_VOLUME / 4);
  Mix_Volume(-1, MIX_MAX_VOLUME / 8);

  if(TTF_Init() != 0)
  {
    std::cerr << "TTF_Init_Error: " << TTF_GetError() << std::endl;
    isRunning = false;
  }
  window = SDL_CreateWindow(title, windowX, windowY, windowWidth, windowHeight, SDL_WINDOW_SHOWN);
  renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
  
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
    if (event->type == SDL_QUIT)
    {
        saveData();
        isRunning = false;
    }
    currentScene->handleEvent(event);
  }
}

void Game::clean()
{
  // SDL_DestroyTexture(texture);
  IMG_Quit();
  TTF_Quit();
  Mix_CloseAudio();
  Mix_Quit();
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  rank.clear();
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
    rank.erase(rank.end());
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
  std::string line;
  while(std::getline(file, line))
  {
    int i = line.find(' ');
    int score = std::stoi(line.substr(0, i));
    std::string name = line.substr(i + 1);
    rank.insert({score, name});
  }
  file.close();
}