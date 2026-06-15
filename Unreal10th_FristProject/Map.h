#pragma once

#include "Player.h"

enum class EMapType
{
    Village,            // 마을
    Forest,             // 숲
    Cave,               // 지하동굴
    Dungeon,            // 던전
    BossDungeon,        // 보스던전
    BossRoom            // 보스방
};

enum class ETile
{
    Road = 0,               // 길
    Wall = 1,               // 벽

    // 마을
    House = 3,              // 집
    Store = 4,              // 상점
    ForestGate = 5,         // 숲 입구

    // 숲
    ForestExit = 6,         // 숲 출구
    EasyMonster = 7,        // 초급 몬스터 출현
    Tree = 8,               // 나무
    CaveGate = 9,           // 지하동굴
    DungeonGate = 10,       // 던전 입구

    // 던전
    DungeonExit = 11,       // 던전 출구
    AllMonster = 12,        // 모든 몬스터 출현
    ItemBox = 13,           // 숨겨진 아이템 상자


    // 지하 동굴
    CaveExit = 14,          // 지하동굴 출구
    MidMonster = 15,        // 중급 몬스터 출현
    BossDungeonGate = 16,   // 보스 던전 입구

    // 보스던전
    BossDungeonExit = 17,   // 보스 던전 출구
    HardMonster = 18,       // 상급 몬스터 출현
    BossRoomGate = 19,      // 보스룸 입구

    // Test
    LevelUp = 21,   // 테스트를 위한 경험치 획득
    PowerUp = 22    // 테스트를 위한 공격력 업
};

class Map
{
public:
    int MapData[10][20];

    EMapType CurrentMap = EMapType::Village;    // 현재 맵 위치를 알려주는 변수

    void LoadMap(EMapType mapType);                     // 맵 텍스트에서 불러오기
      
    void PrintMap(const Player& player);                // 맵 출력

    void MovableDirection(const Player& player) const;  // 가능한 행동 표시

    bool IsMovable(int x, int y) const;                 // 이동 가능 체크

    ETile GetTile(int x, int y) const;                  // 해당 위치 이벤트 적용

    void GetBerry(Player& player);                      // 나무에서 일정 확률로 열매 얻음

    void GetItem(Player& player);                       // 던전 아이템 상자에서 아이템 획득
};

