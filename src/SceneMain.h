#ifndef SCENE_MAIN_H
#define SCENE_MAIN_H

#include "Scene.h"
#include "Object.h"
#include "System.h"
#include <list>
#include <random>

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
    void updateExplosion();
    void renderExplosion();
    //物品生成
    void generateItem(Enemy *enemy);
    void updateItem(float deltaTime);
    void getItem(Item *item);
    void renderItem();

  private:
    Game &game;
    Background background;
    FrameRate frameRate;

    //随机数
    std::mt19937 gen;
    std::uniform_real_distribution<float> dis;
    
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

};
#endif