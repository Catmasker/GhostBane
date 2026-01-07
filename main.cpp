#include "Game.h"
#include <random>

int main()
{
    Game* Game_instance = Game::getInstance();
    Game_instance -> game_update();

    return 0;
}


//全局可用的int随机函数
static std::mt19937 rng(std::random_device{}());
int RandInt(int min, int max) {
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}