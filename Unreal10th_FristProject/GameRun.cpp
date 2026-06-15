#include <iostream>
#include <windows.h>

#include "GameRun.h"
#include "Map.h"
#include "Player.h"
#include "Item.h"
#include "Monster.h"
#include "Random.h"
#include "Battle.h"
#include "Otherfunctions.h"

using namespace std;

void Game::Run()
{
    // 시작 맵, 위치 불러오기
    Map.LoadMap(EMapType::Village);
    Player.X = 14;
    Player.Y = 7;

    while (true)
    {
        // 맵 출력
        Map.PrintMap(Player);
        // 가능한 행동 출력
        Map.MovableDirection(Player);
        // 행동하기
        ProcessInput();
    }
}

void Game::ProcessInput()
{
    char Action;
    cin >> Action;
    switch(Action)
    {
    case 'w':
    case 'W':
        Player.Y--;
        if (!Map.IsMovable(Player.X, Player.Y))
        {
            printf("그곳은 벽입니다.\n");
            Player.Y++;
            Sleep(500);
        }
        else
        { 
            Map.PrintMap(Player);
            CheckTile(); 
        }
        break;

    case 'a':
    case 'A':
        Player.X--;
        if (!Map.IsMovable(Player.X, Player.Y))
        {
            printf("그곳은 벽입니다.\n");
            Player.X++;
            Sleep(500);
        }
        else 
        {
            Map.PrintMap(Player);
            CheckTile();
        }
        break;

    case 's':
    case 'S':
        Player.Y++;
        if (!Map.IsMovable(Player.X, Player.Y))
        {
            printf("그곳은 벽입니다.\n");
            Player.Y--;
            Sleep(500);
        }
        else
        {
            Map.PrintMap(Player);
            CheckTile();
        }
        break;

    case 'd':
    case 'D':
        Player.X++;
        if (!Map.IsMovable(Player.X, Player.Y))
        {
            printf("그곳은 벽입니다.\n");
            Player.X--;
            Sleep(500);
        }
        else
        {
            Map.PrintMap(Player);
            CheckTile();
        }
        break;

    case 'i':
    case 'I':
        Player.InvenAction();
        break;

    case 'p':
    case 'P':
        Player.StatAction();
        break;

    case 'K':
    case 'k':
        exit(1);
        break;

    default:
        printf("올바른 입력(행동)이 아닙니다.\n");
        Sleep(500);
        break;
    }
}

void Game::CheckTile()
{
    ETile Tile = Map.GetTile(Player.X, Player.Y);

    switch (Tile)
    {
    case ETile::House:
        printf("집에서 휴식을 취합니다.\nHP와 상태이상이 회복됩니다.\n ");
        Player.HP = Player.MaxHP;
        Player.RemoveState(EState::Poison);
        Player.RemoveState(EState::Burn);
        Player.RemoveState(EState::Paralysis);
        Player.RemoveState(EState::Slow);
        Player.RemoveState(EState::Bleeding);
        Sleep(1000);
        break;

    case ETile::Store:
        printf("상점으로 이동합니다.\n");
        Sleep(1000);
        Store.Open(Player);
        break;

    case ETile::ForestGate:
        printf("숲으로 이동합니다.\n");
        Map.LoadMap(EMapType::Forest);
        Map.CurrentMap = EMapType::Forest;
        Player.X = 18;
        Player.Y = 8;
        Sleep(1000);
        break;

    case ETile::ForestExit:
        printf("마을로 이동합니다.\n");
        Map.LoadMap(EMapType::Village);
        Map.CurrentMap = EMapType::Village;
        Player.X = 1;
        Player.Y = 1;
        Sleep(1000);
        break;

    case ETile::EasyMonster:
        if (GetRandomPercent(15))
        {
            Monster.Create((EMonsterType)GetRandomRange(0, 1), Player.Level);
            Battle.Start(Player, Monster, Map);
        }
        break;

    case ETile::Tree:
        Map.GetBerry(Player);
        break;

    case ETile::CaveGate:
        printf("지하동굴로 이동합니다.\n");
        Map.LoadMap(EMapType::Cave);
        Map.CurrentMap = EMapType::Cave;
        Player.X = 18;
        Player.Y = 3;
        Sleep(1000);
        break;

    case ETile::DungeonGate:
        printf("던전으로 이동합니다.\n");
        Map.LoadMap(EMapType::Dungeon);
        Map.CurrentMap = EMapType::Dungeon;
        Player.X = 1;
        Player.Y = 1;
        Sleep(1000);
        break;

    case ETile::DungeonExit:
        printf("숲으로 이동합니다.\n");
        Map.LoadMap(EMapType::Forest);
        Map.CurrentMap = EMapType::Forest;
        Player.X = 5;
        Player.Y = 1;
        Sleep(1000);
        break;

    case ETile::AllMonster:
        if (GetRandomPercent(20))
        {
            int Random = GetRandomRange(0, 99);

            if (Random < 30)
            {
                Monster.Create(EMonsterType::Slime, Player.Level);
            }

            else if (Random < 60)
            {
                Monster.Create(EMonsterType::Wolf, Player.Level);
            }

            else if (Random < 75)
            {
                Monster.Create(EMonsterType::Goblin, Player.Level);
            }

            else if (Random < 85)
            {
                Monster.Create(EMonsterType::GiantSpider, Player.Level);
            }

            else if (Random < 92)
            {
                Monster.Create(EMonsterType::Undead, Player.Level);
            }

            else if (Random < 96)
            {
                Monster.Create(EMonsterType::Golem, Player.Level);
            }

            else if (Random < 99)
            {
                Monster.Create(EMonsterType::Orc, Player.Level);
            }

            else
            {
                Monster.Create(EMonsterType::DarkMage, Player.Level);
            }

            Battle.Start(Player, Monster, Map);
        }
        break;

    case ETile::ItemBox:
        Map.MapData[Player.Y][Player.X] = 0;
        Map.GetItem(Player);
        break;

    case ETile::CaveExit:
        printf("숲으로 이동합니다.\n");
        Map.LoadMap(EMapType::Forest);
        Player.X = 6;
        Player.Y = 7;
        Sleep(1000);
        break;

    case ETile::MidMonster:
        if (GetRandomPercent(20))
        {
            Monster.Create((EMonsterType)GetRandomRange(2, 4), Player.Level);
            Battle.Start(Player, Monster, Map);
        }
        break;

    case ETile::BossDungeonGate:
        printf("보스던전 입구로 이동합니다.\n");
        Map.LoadMap(EMapType::BossDungeon);
        Map.CurrentMap = EMapType::BossDungeon;
        Player.X = 18;
        Player.Y = 8;
        Sleep(1000);
        break;

    case ETile::BossDungeonExit:
        printf("지하동굴로 이동합니다.\n");
        Map.LoadMap(EMapType::Cave);
        Map.CurrentMap = EMapType::Cave;
        Player.X = 1;
        Player.Y = 6;
        Sleep(1000);
        break;

    case ETile::HardMonster:
        if (GetRandomPercent(20))
        {
            Monster.Create((EMonsterType)GetRandomRange(5, 7), Player.Level);
            Battle.Start(Player, Monster, Map);
        }
        break;

    case ETile::BossRoomGate:
        printf("이곳은 보스가 있는곳 입니다.\n도전하시겠습니까?\n");
        printf("1. 도전한다.  2. 다음에 도전한다.\n");
        Choice = InputInt();
        switch (Choice)
        {
        case 1:
            Monster.Create((EMonsterType)8, Player.Level);
            Map.CurrentMap = EMapType::BossRoom;
            Battle.Start(Player, Monster, Map);
            break;

        case 2:
            break;

        default:
            printf("입력이 이상하다 다음에 도전해라!\n");
            break;
        }
        break;

    case ETile::LevelUp:
        printf("레벨 5업\n");
        Player.AddExp(Player.GetNeedExp());
        Player.AddExp(Player.GetNeedExp());
        Player.AddExp(Player.GetNeedExp());
        Player.AddExp(Player.GetNeedExp());
        Player.AddExp(Player.GetNeedExp());
        Sleep(1000);
        break;

    case ETile::PowerUp:
        printf("공격 100000, 방어 100, 골드 100000\n");
        Player.ATK = 100000;
        Player.DEF = 100;
        Player.Gold = 100000;
        Sleep(1000);
        break;
    }
}

