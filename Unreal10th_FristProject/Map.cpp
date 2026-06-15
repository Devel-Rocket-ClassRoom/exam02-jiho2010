#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <windows.h>

#include "Map.h"
#include "Player.h"
#include "Random.h"

using namespace std;

void Map::LoadMap(EMapType mapType)
{
    string FileName;

    switch (mapType)
    {
    case EMapType::Village:
        FileName = ".\\Map\\Village.txt";
        break;

    case EMapType::Forest:
        FileName = ".\\Map\\Forest.txt";
        break;

    case EMapType::Cave:
        FileName = ".\\Map\\Cave.txt";
        break;

    case EMapType::Dungeon:
        FileName = ".\\Map\\Dungeon.txt";
        break;

    case EMapType::BossDungeon:
        FileName = ".\\Map\\BossDungeon.txt";
        break;
    }

    ifstream InputFile(FileName);

    if (!InputFile.is_open())
    {
        printf("파일을 열 수 없습니다.\n");
        Sleep(500);
        return;
    }

    string Line((istreambuf_iterator<char>(InputFile)), istreambuf_iterator<char>());

    stringstream SS(Line);

    for (int y = 0; y < 10; y++)
    {
        for (int x = 0; x < 20; x++)
        {
            SS >> MapData[y][x];
        }
    }

    InputFile.close();
}

void Map::PrintMap(const Player& player)
{
    system("cls");
    for (int y = 0; y < 10; y++)
    {
        for (int x = 0; x < 20; x++)
        {
            if (x == player.X && y == player.Y)
            {
                printf("♀ ");
                continue;
            }
            switch ((ETile)MapData[y][x])
            {
            case ETile::Road:
            case ETile::EasyMonster:
            case ETile::MidMonster:
            case ETile::HardMonster:
            case ETile::AllMonster:
                printf("  ");
                break;
            case ETile::Wall:
                printf("■ ");
                break;
            case ETile::House:
                printf("⌂ ");
                break;
            case ETile::Store:
                printf("$ ");
                break;
            case ETile::ForestGate:
            case ETile::ForestExit:
            case ETile::DungeonGate:
            case ETile::DungeonExit:
            case ETile::CaveGate:
            case ETile::CaveExit:
            case ETile::BossDungeonGate:
            case ETile::BossDungeonExit:
            case ETile::BossRoomGate:
                printf("◎ ");
                break;
            case ETile::Tree:
                printf("♣ ");
                break;
            case ETile::ItemBox:
                printf("◈ ");
                break;
            case ETile::LevelUp:
                printf("@ ");
                break;
            case ETile::PowerUp:
                printf("# ");
                break;
            default:
                printf("? ");
                break;
            }
        }
        printf("\n");
    }
}

void Map::MovableDirection(const Player& player) const
{
    int X = player.X;
    int Y = player.Y;
    printf("가방 : I  상태창 : P  게임 종료 : K\n");
    printf("이동 가능 : ");
    if (IsMovable(X, Y - 1))
    { printf("W(↑) "); }
    if (IsMovable(X, Y + 1))
    { printf("S(↓) "); }
    if (IsMovable(X - 1, Y))
    { printf("A(←) "); }
    if (IsMovable(X + 1, Y))
    { printf("D(→) "); }
    printf("\n");
}

bool Map::IsMovable(int x, int y) const
{
    if (x < 0 || x >= 20 || y < 0 || y >= 10)
    { return false; }
    return MapData[y][x] != 1;
}

ETile Map::GetTile(int x, int y) const
{
    return static_cast<ETile>(MapData[y][x]);
}

void Map::GetBerry(Player& player)
{
    int Random = GetRandomRange(0, 9);

    switch (Random)
    {
    case 0:
        player.AddItem(EItem::LuminaBerry, 1);
        printf("루미나 열매를 발견했다!\n");
        Sleep(1000);
        break;

    case 1:
        player.AddItem(EItem::NervaBerry, 1);
        printf("네르바 열매를 발견했다!\n");
        Sleep(1000);
        break;

    case 2:
        player.AddItem(EItem::VenusBerry, 1);
        printf("베누스 열매를 발견했다!\n");
        Sleep(1000);
        break;

    case 3:
        player.AddItem(EItem::PrioBerry, 1);
        printf("프리오 열매를 발견했다!\n");
        Sleep(1000);
        break;

    default:
        printf("아무것도 발견하지 못했다.\n");
        Sleep(1000);
        break;
    }
}

void Map::GetItem(Player& player)
{
    int Random = GetRandomRange(0, 5);

    switch (Random)
    {
    case 0:
        player.AddItem(EItem::PoisonPotion, 1);
        printf("독포션를 발견했다!\n");
        Sleep(1000);
        break;

    case 1:
        player.AddItem(EItem::FireBottle, 1);
        printf("화염병를 발견했다!\n");
        Sleep(1000);
        break;

    case 2:
        player.AddItem(EItem::ThunderOrb, 1);
        printf("번개구슬를 발견했다!\n");
        Sleep(1000);
        break;

    case 3:
        player.AddItem(EItem::CriticalRune, 1);
        printf("크리티컬룬를 발견했다!\n");
        Sleep(1000);
        break;

    case 4:
        player.AddItem(EItem::StatRune, 1);
        printf("스탯업룬를 발견했다!\n");
        Sleep(1000);
        break;

    case 5:
        player.AddItem(EItem::Resurrectionplant, 1);
        printf("부활초를 발견했다!\n");
        Sleep(1000);
        break; 

    default:
        printf("??? 오류를 발견했다!\n");
        Sleep(1000);
        break;
    }
}
