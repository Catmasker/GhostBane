#include "Game.h"

//--------------Game----------------------
Game* Game::Game_Singleton = nullptr;
Game* Game::getInstance()
{
    if (Game_Singleton == nullptr) Game_Singleton = new Game();
    return Game_Singleton;
}

Game::Game()
{
    _SoundManager_Singleton = SoundManager::getInstance();
    _Window_Singleton = Window::getInstance();
    _IndividualManager_Singleton = IndividualManager::getInstance();
    _IndividualManager_Singleton->setWindow(_Window_Singleton);
    _IndividualManager_Singleton->setSoundManager(SoundManager::getInstance());
}

void Game::game_update()
{
    _Window_Singleton->Window_update();
}


