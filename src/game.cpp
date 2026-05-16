#include "game.h"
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
  
  currentScene = new SceneMain();
  currentScene->init();

  // SDL_Texture *texture = IMG_LoadTexture(renderer, "assets/image/bg.png");
  // Mix_Music *music = Mix_LoadMUS("assets/music/03_Racing_Through_Asteroids_Loop.ogg");
  // if(music == nullptr)
  // {
  //   std::cerr << "Open music_file failed" << std::endl;
  // }
  // Mix_PlayMusic(music, -1);

  // Mix_FreeMusic(music);
  // Mix_CloseAudio();
  // Mix_Quit();

  // SDL_FreeSurface(surface);
  // SDL_DestroyTexture(textTexture);
  // TTF_CloseFont(font);
  // TTF_Quit();
}
void Game::run()
{
  while(isRunning)
  {
    if(status == OVER)
    {
      SceneMain *new_scene = new SceneMain();
      changeScene(new_scene);
      std::cerr << "game over" << std::endl;
      status = EXEC;
    }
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