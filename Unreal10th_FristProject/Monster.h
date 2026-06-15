#pragma once

#include "Player.h"
#include "State.h"

enum class EMonsterType
{
    // 초급
    Slime,
    Wolf,

    // 중급
    Goblin,
    GiantSpider,
    Undead,

    // 상급
    Golem,
    Orc,
    DarkMage,

    Boss,

    Count
};

class Monster
{
public:
    EMonsterType Type;
    State mStateInfo;

    int Level = 1;
    int HP = 0;
    int MaxHP = 0;
    int ATK = 0;
    int DEF = 0;
    int EVA = 0;
    int CRI = 0;
    int Exp = 0;
    int MaxEVA = 40;
    int Gold = 0;

    bool CanAction = true;

    bool IsRockThrowCharge = false;
    bool IsEnrage = false;
    int EnrageTurn = 0;
    bool CurseAttack = false;
    bool IsMeteoriteCharge = false;

public:
    Monster() = default;

    void Create(EMonsterType Type, int PlayerLevel);    // 몬스터 생성
    
    const char* GetMonsterName() const;                 // 몬스터 이름 출력

    void ApplyLevelScaling(int Tier);                   // 몬스터 레벨에 따른 스탯 증가

    void mAddState(EState StateType, int Turn);	        // 상태이상 추가

    void mUpdateState();							    // 상태이상 효과 적용

    void mPrintStateEffect() const;				        // 상태이상 출력

    void mStateClean();                                 // 상태이상 초기화

    void UseSkill(Player& player);                      // 몬스터 공격

    void SlimeAction(Player& player);
    void WolfAction(Player& player);
    void GoblinAction(Player& player);
    void GiantSpiderAction(Player& player);
    void UndeadAction(Player& player);
    void GolemAction(Player& player);
    void OrcAction(Player& player);
    void DarkMageAction(Player& player);
    void BossAction(Player& player);
};