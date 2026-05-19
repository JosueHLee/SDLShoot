#ifndef SCENEEND_H
#define SCENEEND_H

#include "Scene.h"
#include <SDL3_ttf/SDL_ttf.h>
#include "System.h"
#include <string>

class SceneEnd: public Scene
{
  public:
    SceneEnd();
    ~SceneEnd();
    void init() override;
    void update(float deltaTime) override;
    void handleEvent(SDL_Event *event);
    void render() override;
    void clean() override;

    //返回文字末尾的坐标，似乎是专门为光标准备的一样，用一个结构体指针存取x，y，w，h应该好点
    void renderTextCardCenter(std::string text, float height, SDL_Color color, TextCard *textcard);
    void removeLastUTF8Char();
    void renderTextCard(std::string text, SDL_FPoint position, SDL_Color color);
    void renderTextCard(std::string text, SDL_FPoint position, SDL_Color color, bool isFromRight);
    void render1();
    void render2();

  private:
    TTF_Font *textFont;
    std::string name;
    bool isTyping;

    float blinkTime = 1.0f;
    float currentBlinkTime = 0.0f;
};

#endif