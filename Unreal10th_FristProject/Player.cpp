#include <iostream>
#include <windows.h>

#include "Player.h"
#include "Item.h"
#include "Random.h"
#include "Otherfunctions.h"

using namespace std;

int Player::GetNeedExp() const
{ return static_cast<int>(50 * (Level * 1.6)); }

void Player::AddExp(int exp)
{
    if (Level == MaxLevel)
    { printf("Exp +0\n"); }
    else
    {
        printf("Exp +%d\n", exp);
        Exp += exp;
        while (Exp >= GetNeedExp())
        {
            if (Level >= MaxLevel)
            {
                Level = MaxLevel;
                Exp = 0;
                break;
            }
            Exp -= GetNeedExp();
            printf("***********\n");
            printf("  레벨업!\n");
            printf("***********\n");
            Level++;
            StatPoint += 2;
        }
    }
}

void Player::PrintStat() const
{
    printf("============= 상태창 =============\n\n");
    printf("Lv.%d\n", Level);
    printf("EXP : %d / %d\n\n", Exp, GetNeedExp());
    printf("상태이상 : ");
    PrintStateEffect();
    printf("\n");
    printf("HP  : %d / %d\n", HP, MaxHP);
    printf("ATK  : %d\n", ATK);
    printf("DEF  : %d\n", DEF);
    printf("EVA  : %d%%\n", EVA);
    printf("CRI  : %d%%\n\n", CRI);
    printf("Stat Point : %d\n", StatPoint);
    printf("HP(%d)  ATK(%d)  DEF(%d)  EVA(%d)\n", HPPoint, ATKPoint, DEFPoint, EVAPoint);
    printf("==================================\n");
}

void Player::StatAction()
{
    int ChoseAt = 0;
    while(1)
    {
        system("cls");
        PrintStat();
        printf("1. 스탯 포인트 사용하기  2. 나가기\n");
        ChoseAt = InputInt();
        if (ChoseAt == 1)
        { IncreaseStat(); }
        else if(ChoseAt == 2)
        { break; }
        else
        { 
            printf("올바른 입력(행동{스탯})이 아닙니다.\n");
            Sleep(1000);
        }
    }
}

void Player::IncreaseStat()
{
    if (StatPoint < 1)
    {
        printf("사용 가능한 스탯 포인터가 없습니다.\n");
        Sleep(1000);
        return;
    }
    int ChoseSt = 0;
    printf("어떤 스탯에 사용하시겠습니까?\n");
    printf("1. HP  2. ATK  3. DEF  4. EVA  5. 취소\n");
    ChoseSt = InputInt();
    switch (ChoseSt)
    {
    case 1:
        HPPoint++;
        HP += 10;
        MaxHP += 10;
        StatPoint--;
        break;
    case 2:
        ATKPoint++;
        ATK += 2;
        StatPoint--;
        break;
    case 3:
        DEFPoint++;
        DEF += 2;
        StatPoint--;
        break;
    case 4:
        if (EVA >= MaxEVA)
        {
            printf("회피가 최대치 입니다.\n");
            Sleep(1000);
        }
        else
        {
            EVA++;
            CheckEVA++;
            EVAPoint++;
            StatPoint--;
        }
        break;
    case 5:
        break;
    default:
        printf("올바른 입력(스탯)이 아닙니다.\n");
        Sleep(1000);
        break;
    }
}

int Player::PrintInventory(int* array)
{
    printf("============= 가방 =============\n\n");
    printf("Gold : %dG\n\n", Gold);
    int j = 0;
    for (int i = 0; i < (int)EItem::Count; i++)
    {
        if (Inventory[i] != 0)
        {
            array[j] = i;
            printf("%d. %s x%d\n", j + 1, GetItemName((EItem)i), Inventory[i]);
            j++;
        }
    }
    if (IsInventoryEmpty())
    {
        printf("비어 있습니다.\n");
    }
    printf("\n==============================\n");
    return j;
}

bool Player::IsInventoryEmpty() const
{
    for (int i = 0; i < (int)EItem::Count; i++)
    {
        if (Inventory[i] > 0)
        {
            return false;
        }
    }
    return true;
}

void Player::InvenAction()
{
    int ChoseAt = 0;
    int ChoseIt = 0;
    int TemporaryInventory[(int)EItem::Count] = {};
    int ItemCount = 0;
    while (1)
    {
        system("cls");
        ItemCount = PrintInventory(TemporaryInventory);
        if (IsInventoryEmpty())
        {
            printf("1. 나가기\n");
            ChoseAt = InputInt();
            if (ChoseAt == 1)
            {
                break;
            }
            else
            {
                printf("올바른 입력(행동{가방1})이 아닙니다.\n");
                Sleep(1000);
            }
        }
        else
        {
            printf("1. 아이템 사용하기  2. 나가기\n");
            ChoseAt = InputInt();
            if (ChoseAt == 1)
            {

                printf("어떤 아이템을 사용하시겠습니까? (번호입력)\n");
                ChoseIt = InputInt();

                if (ChoseIt < 1 || ChoseIt > ItemCount)
                {
                    printf("해당 아이템이 없습니다.\n");
                    Sleep(1000);
                    continue;
                }
                else
                {
                    UseItem((EItem)TemporaryInventory[ChoseIt - 1]);
                }

            }
            else if (ChoseAt == 2)
            {
                break;
            }
            else
            {
                printf("올바른 입력(행동{가방2})이 아닙니다.\n");
                Sleep(1000);
            }
        }
    }
}

void Player::AddItem(EItem Item, int Count)
{
    Inventory[(int)Item] += Count;
}

void Player::UseItem(EItem Item)
{
    switch (Item)
    {
    case EItem::SmallPotion:
        HP += 40;
        if (HP > MaxHP) { HP = MaxHP; }
        printf("HP가 40이 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::MediumPotion:
        HP += 80;
        if (HP > MaxHP) { HP = MaxHP; }
        printf("HP가 80이 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::LargePotion:
        HP += 140;
        if (HP > MaxHP) { HP = MaxHP; }
        printf("HP가 140이 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::FullPotion:
        HP = MaxHP;
        printf("HP가 전체 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::Antidote:
        RemoveState(EState::Poison);
        RemoveState(EState::Paralysis);
        RemoveState(EState::Burn);
        printf("상태이상 마비, 화상, 독이 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::Panacea:
        RemoveState(EState::Poison);
        RemoveState(EState::Paralysis);
        RemoveState(EState::Burn);
        RemoveState(EState::Slow);
        RemoveState(EState::Bleeding);
        printf("상태이상이 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::RecoveryPotion:
        RemoveState(EState::Poison);
        RemoveState(EState::Paralysis);
        RemoveState(EState::Burn);
        RemoveState(EState::Slow);
        RemoveState(EState::Bleeding);
        HP += MaxHP * 2 / 3;
        if (HP > MaxHP) { HP = MaxHP; }
        printf("상태이상과, 체력2/3가 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::LuminaBerry:
        HP += 20;
        if (HP > MaxHP) { HP = MaxHP; }
        printf("HP가 20이 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::NervaBerry:
        RemoveState(EState::Paralysis);
        printf("상태이상 마비가 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::VenusBerry:
        RemoveState(EState::Poison);
        printf("상태이상 독이 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::PrioBerry:
        RemoveState(EState::Burn);
        printf("상태이상 화상이 회복 됩니다.\n");
        Sleep(1000);
        break;

    case EItem::SmokeBomb:
    case EItem::PoisonPotion:
    case EItem::FireBottle:
    case EItem::ThunderOrb:
        printf("여기서 사용하는 아이템이 아닙니다.\n");
        Sleep(1000);
        return;
        break;

    case EItem::CriticalRune:
        printf("크리티컬 확률이 1 증가합니다.\n");
        CRI++;
        Sleep(1000);
        break;

    case EItem::StatRune:
        printf("스탯포인터 1 추가합니다.\n");
         StatPoint++;
        Sleep(1000);
        break;

    case EItem::Resurrectionplant:
        printf("부활초는 여기서 사용하는게 아닙니다.\n");
        Sleep(1000);
        return;
        break;

    }
    Inventory[(int)Item]--;
}

void Player::AddState(EState StateType, int Turn)
{
    StateInfo.Add(StateType, Turn);
}

void Player::UpdateState()
{
    if (StateInfo.Has(EState::Poison))
    {
        HP -= MaxHP * 3 / 100;

        printf("중독으로 데미지를 받습니다.\n");
        Sleep(1000);

        StateInfo.DecreaseTurn(EState::Poison);

        if (StateInfo.GetTurn(EState::Poison) <= 0)
        {
            RemoveState(EState::Poison);
        }
    }

    if (StateInfo.Has(EState::Burn))
    {
        HP -= MaxHP * 5 / 100;

        printf("화상으로 데미지를 받습니다.\n");
        Sleep(1000);

        StateInfo.DecreaseTurn(EState::Burn);

        if (StateInfo.GetTurn(EState::Burn) <= 0)
        {
            RemoveState(EState::Burn);
        }
    }

    CanAction = true;
    if (StateInfo.Has(EState::Paralysis))
    {
        StateInfo.DecreaseTurn(EState::Paralysis);

        if (StateInfo.GetTurn(EState::Paralysis) <= 0)
        {
            RemoveState(EState::Paralysis);
        }
    }

    if (StateInfo.Has(EState::Slow))
    {
        if (StateInfo.GetTurn(EState::Slow) == 3)
        {
            if (EVA == CheckEVA)
            {
                EVA -= 10;
            }
            if (EVA < 0)
            {
                EVA = 0;
            }
        }

        StateInfo.DecreaseTurn(EState::Slow);

        if (StateInfo.GetTurn(EState::Slow) <= 0)
        {
            RemoveState(EState::Slow);
        }
    }

    if (StateInfo.Has(EState::Bleeding))
    {
        HP -= MaxHP * 4 / 100;

        StateInfo.DecreaseTurn(EState::Bleeding);

        if (StateInfo.GetTurn(EState::Bleeding) <= 0)
        {
            RemoveState(EState::Bleeding);
        }
    }

    if (StateInfo.Has(EState::Curse))
    {
        HP -= MaxHP * (CurseStack * 2) / 100;
        CurseStack++;
        RemoveState(EState::Curse);
    }

    if (HP < 0)
    {
        HP = 0;
    }
}

void Player::PrintStateEffect() const
{
    int count = 0;

    if (StateInfo.Has(EState::Poison))
    { 
        printf("[중독] ");
        count++;
    }

    if (StateInfo.Has(EState::Burn))
    { 
        printf("[화상] ");
        count++;
    }

    if (StateInfo.Has(EState::Paralysis))
    { 
        printf("[마비] ");
        count++;
    }

    if (StateInfo.Has(EState::Slow))
    { 
        printf("[둔화] ");
        count++;
    }

    if (StateInfo.Has(EState::Bleeding))
    { 
        printf("[출혈] ");
        count++;
    }

    if (StateInfo.Has(EState::Curse))
    { 
        printf("[저주] ");
        count++;
    }

    if (count < 1)
    {
        printf("없음 ");
    }
}

void Player::RemoveState(EState StateType)
{
    StateInfo.Remove(StateType);

    if (StateType == EState::Curse)
    {
        CurseStack = 1;
    }

    if (StateType == EState::Slow)
    {
        EVA = CheckEVA;
    }
}