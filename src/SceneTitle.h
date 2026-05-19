#ifndef SCENETITLE_H
#define SCENETITLE_H
#include "Scene.h"
#include <SDL3_ttf/SDL_ttf.h>
#include "object.h"
#include "System.h"

class SceneTitle: public Scene
{
  public:
    SceneTitle();
    ~SceneTitle();
    void init() override;
    void handleEvent(SDL_Event *event) override;
    void update(float deltaTime) override;
    void render() override;
    void clean() override;

    void renderTitle();
    void renderHint();

  private:
    TTF_Font *titleFont;
    TTF_Font *textFont;
    float timer = 1.0f;
    TextCard titleCard;
    TextCard hintCard;
};
#endif