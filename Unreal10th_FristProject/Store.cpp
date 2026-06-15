#include <iostream>
#include <windows.h>

#include "Store.h"
#include "Otherfunctions.h"

void Store::Open(Player& player)
{
    while (1)
    {

        system("cls");

        printf("=========== 상점 ===========\n\n");
        printf("1. 초급 체력 포션     25G\n");
        printf("2. 중급 체력 포션     60G\n");
        printf("3. 상급 체력 포션    140G\n");
        printf("4. 최상급 체력 포션  350G\n");
        printf("5. 해독제             80G\n");
        printf("6. 만병통치약        180G\n");
        printf("7. 만능 회복 포션    300G\n");
        printf("8. 연막탄            120G\n\n");
        printf("Gold : %dG\n\n", player.Gold);
        printf("============================\n\n");

        printf("1. 구매  2. 나가기\n\n");

        int Choice = InputInt();

        switch (Choice)
        {
        case 1:
            BuyItem(player);
            break;

        case 2:
            return;

        default:
            printf("올바른 입력(행동{상점})이 아닙니다.\n");
            Sleep(500);
        }
    }
}

int Store::GetItemPrice(EItem Item)
{
    switch (Item)
    {
    case EItem::SmallPotion:      return 25;
    case EItem::MediumPotion:     return 60;
    case EItem::LargePotion:      return 140;
    case EItem::FullPotion:       return 350;

    case EItem::Antidote:         return 80;
    case EItem::Panacea:          return 180;
    case EItem::RecoveryPotion:   return 300;
    case EItem::SmokeBomb:        return 120;

    default:                      return 0;
    }
}

void Store::BuyItem(Player& player)
{
    printf("어떤 아이템을 구매하시겠습니까? (번호입력)\n  * 돌아가려면 9\n");
    int Choice = InputInt();
    
    if (Choice == 9)
    {
        return;
    }
    
    if (Choice < 1 || Choice > 9)
    {
        printf("해당 번호 아이템이 없습니다.\n");
        Sleep(1000);
        return;
    }
    
    EItem Item = (EItem)(Choice - 1);
    
    int Price = GetItemPrice(Item);
    
    if (player.Gold < Price)
    {
        printf("골드가 부족합니다.\n");
        Sleep(1000);
        return;
    }
    
    player.Gold -= Price;
    player.AddItem(Item, 1);
    
    printf("%s 구매!\n", GetItemName(Item));
    Sleep(1000);
}
