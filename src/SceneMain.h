#ifndef SCENE_MAIN_H
#define SCENE_MAIN_H

#include "Scene.h"
#include "Object.h"
#include "System.h"
// #include "game.h"
//此处解决循环依赖问题，详见前向声明
class Game;

class SceneMain : public Scene
{
  public:
    SceneMain();
    ~SceneMain();
    void init() override;
    void handleEvent(SDL_Event *event) override;
    void update(float deltaTime) override;
    void render() override;
    void clean() override;
    
    void keyboardControl(float deltaTime);
    void frameRateCompute(float deltaTime);

  private:
    Game &game;
    Player player;
    Background background;
    FrameRate frameRate;
};
#endif