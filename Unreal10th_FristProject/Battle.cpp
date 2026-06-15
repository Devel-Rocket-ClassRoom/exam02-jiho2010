#include <iostream>
#include <windows.h>

#include "Battle.h"
#include "Random.h"
#include "Otherfunctions.h"

using namespace std;

void Battle::Start(Player& player, Monster& monster, Map& Map)
{
    while (player.HP > 0 && monster.HP > 0)
    {
        system("cls");
        IsEscape = false;
        NotUseItem = false;
        PrintBattle(player, monster);
        PlayerTurn(player, monster);
        if (NotUseItem)
        {
            continue;
        }

        if (IsEscape)
        {
            if (Map.CurrentMap == EMapType::BossRoom)
            {
                printf("보스전투중에는 도망칠수 없습니다!\n");
                Sleep(1000);
                continue;
            }
            return;
        }

        if (monster.HP <= 0)
        {
            printf("%s 처치!\n\n", monster.GetMonsterName());
            player.RemoveState(EState::Curse);
            Sleep(1000);
            if (Map.CurrentMap == EMapType::BossRoom)
            {
                system("cls");
                printf("%s 처치!\n\n", monster.GetMonsterName());
                Sleep(1000);

                printf("축하합니다! 최종 보스를 클리어 하셨습니다!\n");
                Sleep(1000);
                printf("지금까지 플레이 해주셔서 감사합니다.\n");
                Sleep(1000);
                exit(1);
            }
            printf("Gold +%d\n", monster.Gold);
            player.Gold += monster.Gold;
            player.AddExp(monster.Exp);
            Sleep(1000);
            break;
        }

        MonsterTurn(player, monster);

        if (player.HP <= 0 && player.Inventory[(int)EItem::Resurrectionplant] != 0)
        {
            printf("부활초가 사용됩니다.\n");
            player.Inventory[(int)EItem::Resurrectionplant]--;
            player.HP = player.MaxHP / 2;
            Sleep(1000);
        }

        if (player.HP <= 0)
        {
            printf("플레이어가 사망했습니다.\n");
            Sleep(1000);
            if (Map.CurrentMap == EMapType::Dungeon)
            {
                printf("던전에서 사망하여 마을로 이동합니다.\n");
                printf("돈 절반과 경험치를 잃습니다.\n");
                player.Gold /= 2;
                player.Exp = 0;
                Map.LoadMap(EMapType::Village);
                Map.CurrentMap = EMapType::Village;
                player.X = 14;
                player.Y = 7;
                Sleep(1000);
            }
            else
            {
                system("cls");
                printf("플레이어가 사망했습니다.\n\n");
                Sleep(1000);
                printf("플레이어가 사망하여 게임이 종료됩니다.\n");
                printf("지금까지 플레이 해주셔서 감사합니다.\n\n");
                Sleep(1000);
                printf("게임을 다시 시작 하시겠습니까?\n\n");
                Sleep(1000);
                printf("게임을 다시 키세요.\n\n");
                Sleep(1000);
                exit(1);
            }
            break;
        }
        player.UpdateState();
        monster.mUpdateState();
    }
    monster.mStateClean();
}

void Battle::PrintBattle( const Player& player, const Monster& monster)
{
    printf("======== 전투 ========\n\n");
    printf("%s\n", monster.GetMonsterName());
    printf("상태이상 : ");
    monster.mPrintStateEffect();
    printf("\n");
    printf("HP : %d / %d\n\n", monster.HP, monster.MaxHP);
    printf("----------------------\n\n");
    printf("플레이어\n");
    printf("상태이상 : ");
    player.PrintStateEffect();
    printf("\n");
    printf("HP : %d / %d\n\n", player.HP, player.MaxHP);
    printf("======================\n\n");
    printf("1. 공격\n");
    printf("2. 아이템\n");
    printf("3. 도망\n\n");
}

void Battle::PlayerTurn( Player& player, Monster& monster)
{
    int Choice;
    printf("무엇을 하시겠습니까?\n");
    Choice = InputInt();
    Sleep(500);
    switch (Choice)
    {
    case 1:
    {
        int Damage = CalculateDamage( player.ATK, monster.DEF);
        if (GetRandomPercent(monster.EVA))
        {
            printf("%s 이(가) 공격을 회피했다!\n\n", monster.GetMonsterName());
        }
        else 
        {
            if (GetRandomPercent(player.CRI)) 
            { 
                Damage *= 2; 
                printf("크리티컬!\n");
            }
            if (player.StateInfo.Has(EState::Paralysis))
            {
                if (GetRandomPercent(50))
                {
                    printf("몸이 마비되어 움직일 수 없습니다.\n");
                    Sleep(1000);
                    return;
                }
            }
            monster.HP -= Damage;
            printf("%s 에게 %d 피해!\n\n", monster.GetMonsterName(), Damage);
        }
        Sleep(1000);
        break;
    }

    case 2:
        BattleInvenAction(player, monster);
        break;

    case 3:
        if (TryEscape())
        {
            printf("도망 성공!\n");
            IsEscape = true;
        }
        else
        {
            printf("도망 실패!\n");
        }
        Sleep(1000);
        break;
    }
}

void Battle::MonsterTurn( Player& player, Monster& monster)
{
    int Damage = CalculateDamage( monster.ATK, player.DEF);
    if (GetRandomPercent(player.EVA))
    {
        printf("공격을 회피했다!\n\n");
    }
    else
    {
        if (monster.mStateInfo.Has(EState::Paralysis))
        {
            if (GetRandomPercent(50))
            {
                printf("몬스터가 마비되어 움직일 수 없습니다.\n");
                Sleep(1000);
                return;
            }
        }
        monster.UseSkill(player);
    }
    Sleep(1000);
}

bool Battle::TryEscape()
{
    return GetRandomPercent(60);
}

int Battle::CalculateDamage( int Attack, int Defense)
{
    float ReductionRate = (float)Defense / (Defense + 100);
    int Damage = (int)(Attack * (1.0f - ReductionRate));
    if (Damage < 1) { Damage = 1; }
    return Damage;
}

void Battle::BattleInvenAction(Player& player, Monster& monster)
{
    int Temp[(int)EItem::Count] = {};

    int Count = player.PrintInventory(Temp);

    if (Count == 0)
    {
        printf("아이템이 없습니다.\n");
        NotUseItem = true;
        Sleep(1000);
        return;
    }

    int Choice = 0;
    while (1)
    {
        printf("1. 아이템 사용하기  2. 나가기\n");
        Choice = InputInt();
        if (Choice == 1)
        {
            printf("어떤 아이템을 사용하시겠습니까? (번호입력)\n");
            Choice = InputInt();
            if (Choice > 0 && Choice <= Count)
            {
                UseBattleItem(player, monster, (EItem)Temp[Choice - 1]);
                NotUseItem = false;
                return;
            }
            else
            {
                printf("잘못된 입력입니다.\n");
                Sleep(1000);
            }
        }
        else if (Choice == 2)
        {
            NotUseItem = true;
            break;
        }
        else
        {
            printf("올바른 입력(배틀{가방})이 아닙니다.\n");
            Sleep(1000);
        }
    }
}

void Battle::UseBattleItem(Player& player, Monster& monster, EItem Item)
{
    switch (Item)
    {
    case EItem::SmallPotion:
        player.HP += 40;
        if (player.HP > player.MaxHP) { player.HP = player.MaxHP; }
        printf("HP가 40이 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::MediumPotion:
        player.HP += 80;
        if (player.HP > player.MaxHP) { player.HP = player.MaxHP; }
        printf("HP가 80이 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::LargePotion:
        player.HP += 140;
        if (player.HP > player.MaxHP) { player.HP = player.MaxHP; }
        printf("HP가 140이 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::FullPotion:
        player.HP = player.MaxHP;
        printf("HP가 전체 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::Antidote:
        player.RemoveState(EState::Poison);
        player.RemoveState(EState::Paralysis);
        player.RemoveState(EState::Burn);
        printf("상태이상 마비, 화상, 독이 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::Panacea:
        player.RemoveState(EState::Poison);
        player.RemoveState(EState::Paralysis);
        player.RemoveState(EState::Burn);
        player.RemoveState(EState::Slow);
        player.RemoveState(EState::Bleeding);
        printf("(저주 제외)상태이상이 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::RecoveryPotion:
        player.RemoveState(EState::Poison);
        player.RemoveState(EState::Paralysis);
        player.RemoveState(EState::Burn);
        player.RemoveState(EState::Slow);
        player.RemoveState(EState::Bleeding);
        player.HP += player.MaxHP * 2 / 3;
        if (player.HP > player.MaxHP) { player.HP = player.MaxHP; }
        printf("(저주 제외)상태이상과, 체력2/3가 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::SmokeBomb:
        printf("연막탄을 이용해 도망을 갑니다.\n");
        IsEscape = true;
        Sleep(1000);
        break;

    case EItem::LuminaBerry:
        player.HP += 20;
        if (player.HP > player.MaxHP) { player.HP = player.MaxHP; }
        printf("HP가 20이 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::NervaBerry:
        player.RemoveState(EState::Paralysis);
        printf("상태이상 마비가 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::VenusBerry:
        player.RemoveState(EState::Poison);
        printf("상태이상 독이 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::PrioBerry:
        player.RemoveState(EState::Burn);
        printf("상태이상 화상이 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::PoisonPotion:
        printf("독포션을 사용합니다.\n몬스터는 중독 상태가 됩니다.\n");
        monster.mStateInfo.Add(EState::Poison, 5);
        Sleep(1000);
        break;

    case EItem::FireBottle:
        printf("화염병을 사용합니다.\n몬스터는 화상 상태가 됩니다.\n");
        monster.mStateInfo.Add(EState::Burn, 3);
        Sleep(1000);
        break;

    case EItem::ThunderOrb:
        printf("번개구슬을 사용합니다.\n몬스터는 마비 상태가 됩니다.\n");
        monster.mStateInfo.Add(EState::Paralysis, 3);
        Sleep(1000);
        break;

    case EItem::CriticalRune:
    case EItem::StatRune:
        printf("여기서 사용하는 아이템이 아닙니다.\n");
        Sleep(1000);
        NotUseItem = true;
        return;
        break;

    case EItem::Resurrectionplant:
        printf("부활초는 여기서 사용하는게 아닙니다.\n");
        Sleep(1000);
        NotUseItem = true;
        return;
        break;

    }
    player.Inventory[(int)Item]--;
}