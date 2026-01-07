#ifndef GAME_H
#define GAME_H
//-----------------------include---------------------
#include "Individual.h"
#include "Window.h"

//-----------------------Game-----------------------------
//*游戏类<singleton>
//*游戏整体控制，逻辑更新
class Game
{
    private:
        Game();
        ~Game(){};
        Game& operator=(const Game&) = delete;
        Game(const Game&) = delete;
        static Game* Game_Singleton;

        Window* _Window_Singleton = nullptr;
        IndividualManager* _IndividualManager_Singleton = nullptr;
        SoundManager* _SoundManager_Singleton = nullptr;


    public:
        static Game* getInstance();
        void game_update();

};


#endif //GAME_H