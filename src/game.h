#ifndef GAME_H
#define GAME_H

#include "Scene.h"
#include "System.h"
#include <iostream>
// #define SDL_MAIN_HANDLED
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_mixer.h>
#include <SDL_ttf.h>

/* 将游戏类单例化，使全局能共享其资源，且不会重复创建：
 * 1. 私有化构造器
 * 2. 创建一个公共的指向唯一实例的指针
 * 3. 创建一个公共的获取实例的方法 
 */
class Game
{
  public:
  //在java中的单例是自己包含一个自己的引用
    static Game& getInstance()
    {
      //函数内的static会让变量分配在全局数据区，从而每次访问时都不会重新创建。
      static Game instance;
      return instance;
    }
    
    void init();
    void run();
    void clean();
    void changeScene(Scene*);
    void handleEvent(SDL_Event *event);
    void update(float deltaTime);
    void render();

    SDL_Window *getWindow(){return window;}
    SDL_Renderer *getRenderer(){return renderer;}
    int getWindowWidth(){return windowWidth;}
    int getWindowHeight(){return windowHeight;}
    int getFPS(){return FPS;}
    int getMargin(){return margin;}
    Status getStatus(){return status;}
    void setStatus(Status s_status){status = s_status;}
    const char* getTitle(){return title;}
    int getScore(){return score;}
    void addScore(int point){score += point;}

  private:
    Game();
    ~Game();

    // 删除拷贝与赋值构造函数
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    
    bool isRunning;
    Scene *currentScene = nullptr;

    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;

    int windowWidth = 800;
    int windowHeight = 600;
    //屏幕边缘
    int margin = 32;
    int windowX = 100;
    int windowY = 100;
    int FPS = 120;
    int frameTime = 1000 / FPS;//每一帧持续的时间
    float deltaTime;//实际经过的时间
    Status status = Status::EXEC;
    int score = 0;

    const char* title = "Shoot!Shoot!!Shoot!!!";
};
#endif