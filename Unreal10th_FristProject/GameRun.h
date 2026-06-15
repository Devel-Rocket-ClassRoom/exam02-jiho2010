#pragma once

#include "Map.h"
#include "Player.h"
#include "Item.h"
#include "Monster.h"
#include "Battle.h"
#include "Store.h"

class Game
{
public:
    int Choice = 0;

    void Run();                 // 게임시작 

private:
    Map Map;
    Player Player;
    Monster Monster;
    Battle Battle;
    Store Store;


    void ProcessInput();        //  이동 입력

    void CheckTile();           //  현위치 이벤트 체크
};