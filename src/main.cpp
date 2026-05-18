#include "game.h"
int main(int argc, char *argv[])
{
  //不用new会将对象存在栈上，不用delete
  Game& game = Game::getInstance();
  game.init();
  game.run();
  game.clean();
  return 0;
}