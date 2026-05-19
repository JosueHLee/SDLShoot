#ifndef GAME_H
#define GAME_H

#include "Scene.h"
#include "System.h"
#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <map>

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
    void insertRank(std::string name, int score);
    //返回成员引用相当于返回一个公开的成员，返回变量仍存在本类中，而不会在调用者栈上创建一个新的值
    //game被存放在全局数据区，容器被放在栈上，那么是否需要手动清除？
    std::multimap<int, std::string, std::greater<int>>& getRank() {return rank;}
    void saveData();
    void loadData();
    void setScore(int new_score){score = new_score;}
    MIX_Mixer* getMixer(){return mixer;}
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

    int windowWidth = 1600;
    int windowHeight = 1200;
    //屏幕边缘
    int margin = 32;
    int windowX = 100;
    int windowY = 100;
    int FPS = 120;
    int frameTime = 1000 / FPS;//每一帧持续的时间
    float deltaTime;//实际经过的时间
    Status status = Status::EXEC;
    int score = 0;
    //声明即定义，但未初始化，可以使用extern将其分开（只声明）
    std::multimap<int, std::string, std::greater<int>> rank;
    MIX_Mixer *mixer;

    const char* title = "Shoot!Shoot!!Shoot!!!";
};
#endif