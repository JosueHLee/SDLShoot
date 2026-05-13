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
  std::cout << "Hello world is booting..." << std::endl;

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
  if(Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
  {
    std::cerr << "MIX_Openaudio" << Mix_GetError() << std::endl;
    isRunning = false;
  }
  if(TTF_Init() != 0)
  {
    std::cerr << "TTF_Init_Error: " << TTF_GetError() << std::endl;
    isRunning = false;
  }
  SDL_Window *window = SDL_CreateWindow("Hello world!", 100, 100, 800, 600, SDL_WINDOW_SHOWN);
  SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  SDL_Texture *texture = IMG_LoadTexture(renderer, "assets/image/bg.png");
  Mix_Music *music = Mix_LoadMUS("assets/music/03_Racing_Through_Asteroids_Loop.ogg");
  if(music == nullptr)
  {
    std::cerr << "Open music_file failed" << std::endl;
  }
  Mix_PlayMusic(music, -1);
  TTF_Font *font = TTF_OpenFont("assets/font/VonwaonBitmap-16px.ttf", 24);
  if(font == nullptr)
  {
    std::cerr << "Open ttf_file failed" << std::endl;
  }
  SDL_Color color = {255, 0, 0, 255};
  SDL_Surface *surface = TTF_RenderUTF8_Blended(font, "Hello, SDL! 中文也可以", color);
  SDL_Texture *textTexture = SDL_CreateTextureFromSurface(renderer, surface);
  SDL_Rect dstrect = {200, 200, 200, 200};
  while(isRunning)
  {
    SDL_Event event;
    if(SDL_PollEvent(&event))
    {
      if(event.type == SDL_QUIT)
      {
        break;
      }
    }

    SDL_RenderClear(renderer);

    // SDL_Rect rect = {100, 100, 200, 200};
    // SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    // SDL_RenderFillRect(renderer, &rect);
    
    
    dstrect.x = (dstrect.x + 1) % 800;
    SDL_RenderCopy(renderer, texture, NULL, &dstrect);

    SDL_Rect textRect = {300, 300, surface->w, surface->h};
    SDL_RenderCopy(renderer, textTexture, NULL, &textRect);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderPresent(renderer);
  }

  SDL_DestroyTexture(texture);
  IMG_Quit();

  Mix_FreeMusic(music);
  Mix_CloseAudio();
  Mix_Quit();

  SDL_FreeSurface(surface);
  SDL_DestroyTexture(textTexture);
  TTF_CloseFont(font);
  TTF_Quit();

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}
void Game::run()
{
  while(isRunning)
  {
    SDL_Event event;
    currentScene->handleEvent(&event);
  }
}
void Game::clean()
{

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