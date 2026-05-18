#ifndef SCENE_MAIN_H
#define SCENE_MAIN_H

#include "Scene.h"
#include "Object.h"
#include "System.h"
#include <list>
#include <random>
#include <map>
#include <SDL_mixer.h>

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
    
    //发射子弹应该是玩家的方法？考虑到只有一个场景，用该场景来调用也可以
    void shootProjectilePlayer();
    void updateProjectilePlayer(float deltaTime);
    void renderProjectilePlayer();
    //生成敌机
    void generateEnemy();
    void updateEnemy(float deltaTime);
    void renderEnemy();
    //敌机发射子弹
    void shootProjectileEnemy();
    void computeProjectileDirection(SDL_FPoint &direction, Enemy *&e);
    void updateProjectileEnemy(float deltaTime);
    void renderProjectileEnemy();
    void destroyEnemy(Enemy *enemy);
    //玩家状态检测
    void updatePlayer();
    //爆炸效果
    void generateExplosion(Enemy *enemy);
    void generatePlayerExplosion(Player *player);
    void updateExplosion();
    void renderExplosion();
    //物品生成
    void generateItem(Enemy *enemy);
    void updateItem(float deltaTime);
    void getItem(Item *item);
    void renderItem();
    //渲染背景
    void updateBackground(float deltaTime);
    void renderBackground();
    //处理UI
    void renderUI();
    void renderUiHealth();
    //处理帧率
    void renderFrameRate();
    void frameRateCompute(float deltaTime);
    //处理分数
    void computeScoreCard();
    void renderScoreCard();

  private:
    Background nearStars;
    Background farStars;
    TTF_Font *font1;
    TextCard frameRate;
    TextCard scoreCard;
    int score = 0;
    

    //随机数
    std::mt19937 gen;
    std::uniform_real_distribution<float> dis;

    //背景音乐和音效
    //Mix_Music *bgm;
    std::map<std::string, Mix_Chunk*> sounds;
    
    Player player;
    ProjectilePlayer projectilePlayerTemplate;
    std::list<ProjectilePlayer*> projectilesPlayer;

    Enemy enemyTemplate;
    std::list<Enemy*> enemies;

    ProjectileEnemy projectileEnemyTemplate;
    std::list<ProjectileEnemy*>  projectilesEnemy;

    Explosion explosionTemplate;
    std::list<Explosion*> explosions;

    Item itemTemplate;
    std::list<Item*> items;

    UiHealth uiHealth;
    bool isDead; //场景结束标志

    float delayTime = 3.0f;
    float currentDelayTime = 0.0f;

};
#endif