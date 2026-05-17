#ifndef SCENEEND_H
#define SCENEEND_H

#include "Scene.h"
#include <SDL_ttf.h>
#include "System.h"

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

    void renderTitleCard();

  private:
    TTF_Font *textFont;
    TextCard titleCard;
};

#endif