#ifndef SCENE_H
#define SCENE_H

#include <SDL.h>
#include <SDL_mixer.h>
//此处解决循环依赖问题，详见前向声明
class Game;

class Scene
{
  public:
    Scene();
    virtual ~Scene() = default;
    //virtual 声明是虚函数，可以被重载; =0声明是纯虚函数，没有方法体，必须被重载
    virtual void init() = 0;
    virtual void handleEvent(SDL_Event *event) = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void clean() = 0;

  protected:
    Game &game;
    Mix_Music *bgm;
    
};

#endif //Scene.h