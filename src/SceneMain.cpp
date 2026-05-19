#include "SceneMain.h"
#include <SDL3_image/SDL_image.h>
#include <format>
#include <iostream>
#include <sstream>
#include <iomanip>
#include "Game.h"
#include <random>
#include <string>
#include "SceneEnd.h"

SceneMain::SceneMain()
{
  
}

SceneMain::~SceneMain()
{

}

void SceneMain::init()
{
  isDead = false;
  //初始化随机数生成器
  std::random_device rd;
  gen = std::mt19937(rd());
  dis = std::uniform_real_distribution<float>(0.0f, 1.0f); //[0, 1]均匀分布

  //加载背景图片
  nearStars.texture = IMG_LoadTexture(game.getRenderer(), "assets/image/Stars-A.png");
  if(nearStars.texture == nullptr)
  {
    std::cerr << "Load backgound_image failed" << std::endl;
  }
  SDL_GetTextureSize(nearStars.texture, &nearStars.width, &nearStars.height);
  nearStars.width /= 2;
  nearStars.height /=2;
  nearStars.offset = -nearStars.height;

  farStars.texture = IMG_LoadTexture(game.getRenderer(), "assets/image/Stars-B.png");
  if(farStars.texture == nullptr)
  {
    std::cerr << "Load backgound_image failed" << std::endl;
  }
  SDL_GetTextureSize(farStars.texture,&farStars.width, &farStars.height);
  farStars.width /= 2;
  farStars.height /=2;
  farStars.speed = 15;
  farStars.offset = -farStars.height;

  font1 = TTF_OpenFont("assets/font/VonwaonBitmap-12px.ttf", 24);
  if(font1 == nullptr)
  {
    std::cerr << "Open ttf_file failed" << std::endl;
  }
  //显示游戏帧率
  frameRate.font = font1;
  frameRate.color = {0, 255, 0, 255};
  //显示分数牌
  scoreCard.font = font1;
  scoreCard.color = {255, 255, 255, 255};

  //加载爆炸效果
  explosionTemplate.texture = IMG_LoadTexture(game.getRenderer(), "assets/effect/explosion.png");
  if(explosionTemplate.texture == nullptr)
  {
    std::cerr << "Load explosion_image failed" << std::endl;
  }
  SDL_GetTextureSize(explosionTemplate.texture,&explosionTemplate.width, &explosionTemplate.height);
  explosionTemplate.totalFrame = explosionTemplate.width / explosionTemplate.height;
  explosionTemplate.width = explosionTemplate.height;

  //不能在这里game = Game::getInstance(),因为引用必须在初始化时就赋值，这也是为什么构造函数参数列表能被赋值的原因
  player.texture = IMG_LoadTexture(game.getRenderer(), "assets/image/SpaceShip.png");
  if(player.texture == nullptr)
  {
    std::cerr << "Load player_image failed" << std::endl;
  }
  //从文件中获取宽和高
  SDL_GetTextureSize(player.texture,&player.width, &player.height);
  player.width /= 4;
  player.height /= 4;
  player.position = {
    (float)game.getWindowWidth() / 2 - (float)player.width / 2,
    (float)game.getWindowHeight()- (float)player.height};
  // SDL_SetTextureColorMod(player.texture, 255, 0, 0);

  //加载子弹模板
  projectilePlayerTemplate.texture = IMG_LoadTexture(game.getRenderer(), "assets/image/laser-1.png");
  if(projectilePlayerTemplate.texture == nullptr)
  {
    std::cerr << "Load bullet_image failed" << std::endl;
  }
  SDL_GetTextureSize(projectilePlayerTemplate.texture,&projectilePlayerTemplate.width, &projectilePlayerTemplate.height);
  projectilePlayerTemplate.width /= 4;
  projectilePlayerTemplate.height /= 4;

  //加载敌机模板
  enemyTemplate.texture = IMG_LoadTexture(game.getRenderer(), "assets/image/insect-2.png");
  if(enemyTemplate.texture == nullptr)
  {
    std::cerr << "Load enemy_image failed" << std::endl;
  }
  SDL_GetTextureSize(enemyTemplate.texture, &enemyTemplate.width, &enemyTemplate.height);
  enemyTemplate.width /= 4;
  enemyTemplate.height /= 4;

  //加载敌机子弹模板
  projectileEnemyTemplate.texture = IMG_LoadTexture(game.getRenderer(), "assets/image/laser-2.png");
  if(projectileEnemyTemplate.texture == nullptr)
  {
    std::cerr << "Load enemy_bullet_image failed" << std::endl;
  }
  SDL_GetTextureSize(projectileEnemyTemplate.texture,&projectileEnemyTemplate.width, &projectileEnemyTemplate.height);
  projectileEnemyTemplate.width /= 4;
  projectileEnemyTemplate.height /= 4;

  //加载物品模板
  itemTemplate.texture = IMG_LoadTexture(game.getRenderer(), "assets/image/bonus_life.png");
  if(itemTemplate.texture == nullptr)
  {
    std::cerr << "Load item_image failed" << std::endl;
  }
  SDL_GetTextureSize(itemTemplate.texture, &itemTemplate.width, &itemTemplate.height);
  itemTemplate.width /= 4;
  itemTemplate.height /= 4;

  //初始化音乐
  bgm = MIX_LoadAudio(game.getMixer(), "assets/music/06_Battle_in_Space_Intro.ogg", true);
  bgm_track = MIX_CreateTrack(game.getMixer());
  MIX_SetTrackAudio(bgm_track, bgm);
  MIX_PlayTrack(bgm_track, 0);
  //这里用枚举类避免硬编码？
  sounds["player_shoot"] = MIX_LoadAudio(game.getMixer(),"assets/sound/laser_shoot4.wav", true);
  sounds["enemy_shoot"] = MIX_LoadAudio(game.getMixer(),"assets/sound/xs_laser.wav", true);
  sounds["get_item"] = MIX_LoadAudio(game.getMixer(), "assets/sound/eff5.wav", true);
  sounds["explode"] = MIX_LoadAudio(game.getMixer(), "assets/sound/explosion1.wav", true);
  sounds["hit_player"] = MIX_LoadAudio(game.getMixer(), "assets/sound/eff11.wav", true);

  //初始化生命值UI
  uiHealth.texture = IMG_LoadTexture(game.getRenderer(), "assets/image/Health UI Black.png");
  if(uiHealth.texture == nullptr)
  {
    std::cerr << "Load uihealth_image failed" << std::endl;
  }
  SDL_GetTextureSize(uiHealth.texture, &uiHealth.width, &uiHealth.height);
}
void SceneMain::handleEvent(SDL_Event *event)
{
  switch(event->type)
  {
  }
}
void SceneMain::update(float deltaTime)
{
  generateEnemy();
  frameRateCompute(deltaTime);
  computeScoreCard();
  updateProjectilePlayer(deltaTime);
  updateEnemy(deltaTime);
  updateProjectileEnemy(deltaTime);

  updateExplosion();
  updateItem(deltaTime);
  updateBackground(deltaTime);

  if(isDead)
  {
    if(currentDelayTime < delayTime)
    {
      currentDelayTime += deltaTime;
    }
    else
    {
      Scene *new_scene = new SceneEnd();
      game.changeScene(new_scene);
      
    }
  }
  else
  {
    //玩家死亡后不应该能继续操作、敌人再锁定、玩家状态不再更新
    keyboardControl(deltaTime);
    shootProjectileEnemy();
    updatePlayer();
  }
}
void SceneMain::render()
{
  renderBackground();
  renderProjectilePlayer();
  if(!isDead)
  {
    //用这个强转不会报错
    SDL_FRect playerRect = {
      player.position.x, 
      player.position.y, 
      player.width, 
      player.height};
    SDL_RenderTexture(game.getRenderer(), player.texture, NULL, &playerRect);
  }
  renderEnemy();
  renderProjectileEnemy();
  renderExplosion();
  renderItem();
  renderUI();
}
void SceneMain::clean()
{
  //是否需要根据各个部分是否为空来清除？
  if(frameRate.font != nullptr)
  {
    TTF_CloseFont(frameRate.font);
  }
  if(nearStars.texture != nullptr)
  {
    SDL_DestroyTexture(frameRate.textTexture);
  }
  if(farStars.texture != nullptr)
  {
    SDL_DestroyTexture(frameRate.textTexture);
  }
  if(player.texture != nullptr)
  {
    SDL_DestroyTexture(player.texture);
  }
  if(projectilePlayerTemplate.texture != nullptr)
  {
    SDL_DestroyTexture(projectilePlayerTemplate.texture);
  }
  if(enemyTemplate.texture != nullptr)
  {
    SDL_DestroyTexture(enemyTemplate.texture);
  }
  if(projectileEnemyTemplate.texture != nullptr)
  {
    SDL_DestroyTexture(projectileEnemyTemplate.texture);
  }
  if(explosionTemplate.texture != nullptr)
  {
    SDL_DestroyTexture(explosionTemplate.texture);
  }
  if(itemTemplate.texture != nullptr)
  {
    SDL_DestroyTexture(itemTemplate.texture);
  }
  if(bgm != nullptr)
  {
    MIX_StopTrack(bgm_track, 0);
    MIX_DestroyTrack(bgm_track);
    MIX_DestroyAudio(bgm);
  }
  if(uiHealth.texture != nullptr)
  {
    SDL_DestroyTexture(uiHealth.texture);
  }
  //为什么这里是引用
  for(auto &p : projectilesPlayer)
  {
    if(p != nullptr)
    {
      delete p;
    }
  }
  projectilesPlayer.clear();

  for(auto &e : enemies)
  {
    if(e != nullptr)
    {
      delete e;
    }
  }
  enemies.clear();

  for(auto &p : projectilesEnemy)
  {
    if(p != nullptr)
    {
      delete p;
    }
  }
  projectilesEnemy.clear();

  for(auto &e : explosions)
  {
    if(e != nullptr)
    {
      delete e;
    }
  }
  explosions.clear();

  for(auto &i : items)
  {
    if(i != nullptr)
    {
      delete i;
    }
  }
  items.clear();

  for(auto &s : sounds)
  {
    if(s.second != nullptr)
    {
      MIX_DestroyAudio(s.second);
    }
  }
  sounds.clear();

}

void SceneMain::keyboardControl(float deltaTime)
{
  auto keyboardState = SDL_GetKeyboardState(NULL);
  //移动判定
  if(keyboardState[SDL_SCANCODE_LSHIFT])
  {
    player.speed = 400;
  }
  else
  {
    player.speed = 200;
  }
  if(keyboardState[SDL_SCANCODE_A])
  {
    player.position.x -= player.speed * deltaTime;
  }
  if(keyboardState[SDL_SCANCODE_D])
  {
    player.position.x += player.speed * deltaTime;
  }
  if(keyboardState[SDL_SCANCODE_W])
  {
    player.position.y -= player.speed * deltaTime;
  }
  if(keyboardState[SDL_SCANCODE_S])
  {
    player.position.y += player.speed * deltaTime;
  }
  

  if(player.position.x < 0)
  {
    player.position.x = 0;
  }
  else if(player.position.x > game.getWindowWidth() - player.width)
  {
    player.position.x = game.getWindowWidth() - player.width;
  }
  if(player.position.y < 0)
  {
    player.position.y = 0;
  }
  else if(player.position.y > game.getWindowHeight() - player.height)
  {
    player.position.y = game.getWindowHeight() - player.height;
  }
  //发射判定
  if(keyboardState[SDL_SCANCODE_J])
  {
    shootProjectilePlayer();
  }
}
void SceneMain::frameRateCompute(float deltaTime)
{
  std::ostringstream oss;
  oss<< std::fixed << std::setprecision(1) << 1 / deltaTime;
  std::string FPSstr = oss.str();

  // 清空
    oss.str("");
    oss.clear();

  oss << std::fixed << std::setprecision(4) << deltaTime;
  std::string deltaTimeStr = oss.str();
  std::string fpsInfo = "FPS: " +  FPSstr;
  //第三方库返回指针，必须自己清除
  frameRate.surface = TTF_RenderText_Blended(frameRate.font, fpsInfo.c_str(), 0, frameRate.color);
  frameRate.textTexture = SDL_CreateTextureFromSurface(game.getRenderer(), frameRate.surface);
  frameRate.height = frameRate.surface->h;
  frameRate.width = frameRate.surface->w;
  frameRate.position.x = game.getWindowWidth() - frameRate.width;
  frameRate.position.y = game.getWindowHeight() - frameRate.height;
}

void SceneMain::shootProjectilePlayer()
{
    Uint32 currentShootTime = SDL_GetTicks();
    if(currentShootTime - player.lastShootTime > player.coolDown)
    {
      player.lastShootTime = currentShootTime;
      //新创建一个子弹加入列表
      ProjectilePlayer* p = new ProjectilePlayer(projectilePlayerTemplate);
      p->position = {
        player.position.x + (float)player.width / 2 - (float)p->width / 2,
        player.position.y};
      projectilesPlayer.push_back(p);
      MIX_PlayAudio(game.getMixer(), sounds["player_shoot"]);
    }
}
void SceneMain::updateProjectilePlayer(float deltaTime)
{
  for(auto it = projectilesPlayer.begin(); it != projectilesPlayer.end();)
  {
    (*it)->position.y -= (*it)->speed * deltaTime;
    if((*it)->position.y  + game.getMargin() < 0)
    {
      delete (*it);
      it = projectilesPlayer.erase(it);
    }
    else
    {
      bool isHit = false;
      SDL_FRect projectilePlayerRect = {
        (*it)->position.x,
        (*it)->position.y,
        (*it)->width,
        (*it)->height
      };
      SDL_FRect enemyRect = {0, 0, 0, 0};
      /* 
       * 判断该子弹是否击中敌机，如果击中，则由迭代器删除自动进一
       * 若未击中，则在外部自行迭代
       */
      for(auto eit = enemies.begin(); eit != enemies.end();)
      {
        enemyRect.x = (*eit)->position.x;
        enemyRect.y = (*eit)->position.y;
        enemyRect.w = (*eit)->width;
        enemyRect.h = (*eit)->height;
        //子弹击中敌机,敌机生命值减一，子弹消失
        if(SDL_HasRectIntersectionFloat(&projectilePlayerRect, &enemyRect))
        {
          isHit = true;
          (*eit)->currentHealth -= (*it)->damage;
          delete (*it);
          it = projectilesPlayer.erase(it);
          break;
        }
        else
        {
          eit++;
        }
      }
      if(!isHit)
      {
        it++;
      }
    }
  }
}
void SceneMain::renderProjectilePlayer()
{
  SDL_FRect projectilePlayerRect = {0, 0, 0, 0};
  for(auto &p : projectilesPlayer)
  {
      projectilePlayerRect.x = p->position.x;
      projectilePlayerRect.y = p->position.y;
      projectilePlayerRect.w = p->width;
      projectilePlayerRect.h = p->height;
    SDL_RenderTexture(game.getRenderer(), p->texture, NULL, &projectilePlayerRect);
  }
}

void SceneMain::renderEnemy()
{
  SDL_FRect enemyRect = {0, 0, 0, 0};
  for(auto &e : enemies)
  {
    enemyRect.x = e->position.x;
    enemyRect.y = e->position.y;
    enemyRect.w = e->width; 
    enemyRect.h = e->height;
    SDL_RenderTexture(game.getRenderer(), e->texture, NULL, &enemyRect);
  }
}
void SceneMain::generateEnemy()
{
  if(dis(gen) > 1 / (float)(game.getFPS() * 2))
  {
    return;
  }
  //直接用这个方法初始化
  Enemy *enemy = new Enemy(enemyTemplate);
  enemy->position.x = dis(gen) * (game.getWindowWidth() - enemy->width);
  enemy->position.y = - enemy->height;
  enemy->speed = dis(gen) * enemy->fluctuation + enemy->speed;

  enemies.push_back(enemy);
}
void SceneMain::updateEnemy(float deltaTime)
{
  for(auto it = enemies.begin(); it != enemies.end();)
  {
    (*it)->position.y += (*it)->speed * deltaTime;
    if((*it)->position.y > game.getWindowHeight() + game.getMargin())
    {
      delete (*it);
      it = enemies.erase(it);
    }
    else if((*it)->currentHealth <= 0)
    {
      destroyEnemy((*it));
      it = enemies.erase(it);
    }
    else
    {
      it++;
    }
  }
}
void SceneMain::destroyEnemy(Enemy *enemy)
{
  game.addScore(10);
  generateExplosion(enemy);
  generateItem(enemy);
  delete enemy;
}

void SceneMain::computeProjectileDirection(SDL_FPoint &direction, Enemy *&e)
{
  int x = (player.position.x + player.width / 2) - (e->position.x + e->width / 2);;
  int y = (player.position.y + player.height / 2) - (e->position.y + e->height / 2);
  float length = sqrt(x * x + y * y);
  direction.x = x / length;
  direction.y = y / length;
}
void SceneMain::shootProjectileEnemy()
{
  auto currentTime = SDL_GetTicks();
  for(auto &e : enemies)
  {
    if(currentTime - e->lastShootTime > e->coolDown && e->position.y < player.position.y)
    {
      e->lastShootTime = currentTime;
      ProjectileEnemy * pe = new ProjectileEnemy(projectileEnemyTemplate);
      pe->position.x = e->position.x + (float)e->width / 2 - (float)pe->width / 2;
      pe->position.y = e->position.y + e->height - pe->height / 2; //本来不应该减去子弹的高度，但子弹的素材有太多冗余空白
      computeProjectileDirection(pe->direction, e);
      projectilesEnemy.push_back(pe);
      MIX_PlayAudio(game.getMixer(), sounds["enemy_shoot"]);
    }
  }
}
void SceneMain::updateProjectileEnemy(float deltaTime)
{
  for(auto it = projectilesEnemy.begin(); it != projectilesEnemy.end();)
  {
    (*it) -> position.x += (*it)->speed * deltaTime * (*it)->direction.x;
    (*it) -> position.y += (*it)->speed * deltaTime * (*it)->direction.y;
    if(
      (*it)->position.x > game.getWindowWidth() + game.getMargin() ||
      (*it)->position.x < -game.getMargin() ||
      (*it)->position.y > game.getWindowHeight() ||
      (*it)->position.y < - game.getMargin()
    )
    //不用margin,用自己的width和height会不会更好？
    {
      delete (*it);
      it = projectilesEnemy.erase(it);
    }
    else
    {
      SDL_FRect projectileEnemyRect = {
        (*it)->position.x,
        (*it)->position.y,
        (*it)->width,
         (*it)->height
      };
      SDL_FRect playerRect = {
        player.position.x,
        player.position.y,
        player.width,
        player.height
      };
      if(!isDead && SDL_HasRectIntersectionFloat(&playerRect, &projectileEnemyRect))
      {
        MIX_PlayAudio(game.getMixer(), sounds["hit_player"]);
        player.currentHealth -= (*it)->damage;
        delete (*it);
        it = projectilesEnemy.erase(it);
      }
      else
      {
        it++;
      }
    }
  }
}
void SceneMain::renderProjectileEnemy()
{
  SDL_FRect pr = {0, 0, 0, 0};
  for(auto &p : projectilesEnemy)
  {
    pr.x = p->position.x;
    pr.y = p->position.y;
    pr.w = p->width;
    pr.h =  p->height;
    float angle = atan2(p->direction.x, p->direction.y) * (180 / M_PI);
    SDL_RenderTextureRotated(game.getRenderer(), p->texture, NULL, &pr, -angle, NULL, SDL_FLIP_NONE);
  }
}

void SceneMain::updatePlayer()
{
  SDL_FRect playerRect = {
    player.position.x,
    player.position.y,
    player.width,
    player.height
  };
  SDL_FRect enemyRect = {0, 0, 0, 0};
  //敌机与玩家碰撞检测
  //为什么it不能用引用
  for(auto it = enemies.begin(); it != enemies.end();)
  {
    enemyRect.x = (*it)->position.x;
    enemyRect.y = (*it)->position.y;
    enemyRect.w = (*it)->width;
    enemyRect.h = (*it)->height;
    if(SDL_HasRectIntersectionFloat(&enemyRect, &playerRect))
    {
      //碰到了敌机直接爆炸，玩家扣除相应血量
      player.currentHealth -= 1;
      generateExplosion(*it);
      delete *it;
      it = enemies.erase(it);
    }
    else
    {
      it++;
    }
  }
  //物品与玩家碰撞检测
  SDL_FRect itemRect = {0, 0, 0, 0};
  for(auto it = items.begin(); it != items.end();)
  {
    itemRect.x = (*it)->position.x;
    itemRect.y = (*it)->position.y;
    itemRect.w = (*it)->width;
    itemRect.h = (*it)->height;
    if(SDL_HasRectIntersectionFloat(&itemRect, &playerRect))
    {
      MIX_PlayAudio(game.getMixer(), sounds["get_item"]);
      getItem(*it);
      delete *it;
      it = items.erase(it);
    }
    else
    {
      it++;
    }
  }
  if(player.currentHealth <= 0)
  {
    isDead = true;
    generatePlayerExplosion(&player);

    //避免爆炸后还能进行碰撞检测
    // player.position.x = -game.getMargin();
    // player.position.y = -game.getMargin();
    // player.width = 0;
    // player.height = 0;
  }
}

void SceneMain::generateExplosion(Enemy *enemy)
{
  MIX_PlayAudio(game.getMixer(), sounds["explode"]);
  Explosion *explosion = new Explosion(explosionTemplate);
  //从中心爆炸
  explosion->position.x = enemy->position.x + enemy->width / 2 - explosion->width / 2;
  explosion->position.y = enemy->position.y + enemy->height / 2 - explosion->height / 2;
  explosion->startTime = SDL_GetTicks();
  explosions.push_back(explosion);
}
void SceneMain::updateExplosion()
{
  //更新当前帧索引
  auto currentTime = SDL_GetTicks();
  for(auto it = explosions.begin(); it != explosions.end();)
  {
    //为什么在玩家死了以后才出现段错误？
    (*it)->currentFrame = (int)((currentTime - (*it)->startTime) / (1000 / (*it)->FPS));
    if((*it)->currentFrame >= (*it)->totalFrame)
    {
      delete (*it);
      it = explosions.erase(it);
    }
    else
    {
      it++;
    }
  }
}
void SceneMain::renderExplosion()
{
  SDL_FRect sRect = {0, 0, explosionTemplate.width, explosionTemplate.height};
  SDL_FRect dRect = {0, 0, 0, 0};
  for(auto &e : explosions)
  {
    sRect.x = e->currentFrame * e->width;
    dRect.x = e->position.x;
    dRect.y = e->position.y;
    dRect.w = e->width;
    dRect.h = e->height;
    SDL_RenderTexture(game.getRenderer(), e->texture, &sRect, &dRect);
  }
}

void SceneMain::generateItem(Enemy *enemy)
{
  // 十分之一的概率掉落物品
  if(dis(gen) > 1 / 2.0f)
  {
    return;
  }
  Item *item = new Item(itemTemplate);
  item->position.x = enemy->position.x + enemy->width / 2 - item->width / 2;
  item->position.y = enemy->position.y + enemy->height / 2 - item->height / 2;
  //随机生成一个方向
  item->direction.x = dis(gen);
  item->direction.y = 1 - item->direction.x;
  items.push_back(item);
}
void SceneMain::updateItem(float deltaTime)
{
  for(auto it = items.begin(); it != items.end();)
  {
    (*it)->position.x += (*it)->speed * (*it)->direction.x * deltaTime;
    (*it)->position.y += (*it)->speed * (*it)->direction.y * deltaTime;
    //反弹检测
    if((*it)->bounceCount > 0)
    {
      if((*it)->position.x < 0)
      {
        //如果还有反弹次数，就反弹，否则继续走，直至超出屏幕被删除
        (*it)->bounceCount--;
        (*it)->direction.x *= -1;
        (*it)->position.x *= -1;
      }
      else if((*it)->position.x > game.getWindowWidth() - (*it)->width)
      {
        (*it)->bounceCount--;
        (*it)->direction.x *= -1;
        (*it)->position.x = game.getWindowWidth() - ((*it)->position.x + (*it)->width - game.getWindowWidth()) - (*it)->width;
      }
      else if((*it)->position.y < 0)
      {
        (*it)->bounceCount--;
        (*it)->direction.y *= -1;
        (*it)->position.y *= -1;
      }
      else if((*it)->position.y > game.getWindowHeight() - (*it)->height)
      {
        (*it)->bounceCount--;
        (*it)->direction.y *= -1;
        (*it)->position.y = game.getWindowHeight() - ((*it)->position.y + (*it)->height - game.getWindowHeight()) - (*it)->height;
      }
    }
    //边界检测
    if(
      (*it)->position.x < -(*it)->width ||
      (*it)->position.x > game.getWindowWidth() + game.getMargin() ||
      (*it)->position.y < -(*it)->height ||
      (*it)->position.y > game.getWindowHeight() + game.getMargin()
    )
    {
      delete *it;
      it = items.erase(it);
    }
    else
    {
      it++;
    }
  }
}
void SceneMain::renderItem()
{
  SDL_FRect itemRect = {0, 0, 0, 0};
  for(auto &i : items)
  {
    itemRect.x = i->position.x;
    itemRect.y = i->position.y;
    itemRect.w = i->width;
    itemRect.h = i->height;
    SDL_RenderTexture(game.getRenderer(), i->texture, NULL, &itemRect);
  }
}
void SceneMain::getItem(Item *item)
{
  game.addScore(5);
  switch(item->type)
  {
    case ItemType::LIFE:
      if(player.currentHealth < player.maxHealth)
      {
        player.currentHealth++;
      }
      break;
    default:
      break;
  }
}

void SceneMain::renderBackground()
{
  SDL_FRect backgroundRect = {0, 0, 0, 0};
  for(float posY = farStars.offset; posY < game.getWindowHeight(); posY += farStars.height)
  {
    for(float posX = 0; posX < game.getWindowWidth(); posX += farStars.width)
    {
      backgroundRect = {posX, posY, (float)farStars.height,  (float)farStars.width};
      SDL_RenderTexture(game.getRenderer(), farStars.texture, NULL, &backgroundRect);
    }
  }
  for(float posY = nearStars.offset; posY < game.getWindowHeight(); posY += nearStars.height)
  {
    for(float posX = 0; posX < game.getWindowWidth(); posX += nearStars.width)
    {
      backgroundRect = {posX, posY, (float)nearStars.height,  (float)nearStars.width};
      SDL_RenderTexture(game.getRenderer(), nearStars.texture, NULL, &backgroundRect);
    }
  }
}
void SceneMain::updateBackground(float deltaTime)
{
  farStars.offset += farStars.speed * deltaTime;
  if(farStars.offset >= 0)
  {
    farStars.offset -= farStars.height;
  }
  nearStars.offset += nearStars.speed * deltaTime;
  if(nearStars.offset >= 0)
  {
    nearStars.offset -= nearStars.height;
  }
}
void SceneMain::renderUiHealth()
{
  SDL_FRect uiHealthRect = {0, 0, 0, 0};
  SDL_SetTextureColorMod(uiHealth.texture, 100, 100, 100);
  for(int i = 0; i < player.maxHealth; i++)
  {
    uiHealthRect = {i * uiHealth.width, 0, uiHealth.width, uiHealth.height};
    SDL_RenderTexture(game.getRenderer(), uiHealth.texture, NULL, &uiHealthRect);
  }
  SDL_SetTextureColorMod(uiHealth.texture, 255, 255, 255);
  for(int i = 0; i < player.currentHealth; i++)
  {
    uiHealthRect = {i * uiHealth.width, 0, uiHealth.width, uiHealth.height};
    SDL_RenderTexture(game.getRenderer(), uiHealth.texture, NULL, &uiHealthRect);
  }
}
void SceneMain::renderUI()
{
  renderUiHealth();
  renderFrameRate();
  renderScoreCard();
}
void SceneMain::renderFrameRate()
{
  SDL_FRect frameRateRect = {
    frameRate.position.x, 
    frameRate.position.y,
    frameRate.width,
    frameRate.height
  };
  SDL_RenderTexture(game.getRenderer(), frameRate.textTexture, NULL, &frameRateRect);
  SDL_DestroySurface(frameRate.surface);
  SDL_DestroyTexture(frameRate.textTexture);
}
void SceneMain::renderScoreCard()
{
  SDL_FRect scoreCardRect = {
    scoreCard.position.x, 
    scoreCard.position.y,
    scoreCard.width,
    scoreCard.height
  };
  SDL_RenderTexture(game.getRenderer(), scoreCard.textTexture, NULL, &scoreCardRect);
  SDL_DestroySurface(scoreCard.surface);
  SDL_DestroyTexture(scoreCard.textTexture);
}
void SceneMain::computeScoreCard()
{
  std::string scoreInfo = "Score: " +  std::to_string(game.getScore());
  //第三方库返回指针，必须自己清除
  scoreCard.surface = TTF_RenderText_Solid(scoreCard.font, scoreInfo.c_str(), 0, scoreCard.color);
  scoreCard.textTexture = SDL_CreateTextureFromSurface(game.getRenderer(), scoreCard.surface);
  scoreCard.height = scoreCard.surface->h;
  scoreCard.width = scoreCard.surface->w;
  scoreCard.position.x = game.getWindowWidth() - scoreCard.width;
  scoreCard.position.y = 0;
}
void SceneMain::generatePlayerExplosion(Player *player)
{
  MIX_PlayAudio(game.getMixer(), sounds["explode"]);
  Explosion *explosion = new Explosion(explosionTemplate);
  //从中心爆炸
  explosion->position.x = player->position.x + player->width / 2 - explosion->width / 2;
  explosion->position.y = player->position.y + player->height / 2 - explosion->height / 2;
  explosion->startTime = SDL_GetTicks();
  explosions.push_back(explosion);
}