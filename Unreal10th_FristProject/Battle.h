#pragma once

#include "Player.h"
#include "Monster.h"
#include "Map.h"

class Battle
{
public:
    //Map Map;

    bool IsEscape = false;

    bool NotUseItem = false;

    void Start(Player& player, Monster& monster, Map& Map);

private:
    void PrintBattle( const Player& player, const Monster& monster);

    void PlayerTurn( Player& player, Monster& monster);

    void MonsterTurn( Player& player, Monster& monster);

    bool TryEscape();

    int CalculateDamage(int Attack, int Defense);

    void BattleInvenAction(Player& player, Monster& monster);

    void UseBattleItem(Player& player, Monster& monster, EItem Item);
};

