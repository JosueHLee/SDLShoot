#ifndef GAME_H
#define GAME_H

#include "scene.h"
#include <iostream>
// #define SDL_MAIN_HANDLED
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_mixer.h>
#include <SDL_ttf.h>

class Game
{
  public:
    Game();
    ~Game();
    void init();
    void run();
    void clean();
    void changeScene(Scene*);
  private:
    bool isRunning;
    Scene *currentScene = nullptr;
};
#endif