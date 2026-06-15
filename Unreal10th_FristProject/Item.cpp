#include <iostream>
#include <windows.h>

#include "Item.h"

const char* GetItemName(EItem Item)
{
    switch (Item)
    {
    case EItem::SmallPotion:        return "초급 체력 포션(HP40회복)";
    case EItem::MediumPotion:       return "중급 체력 포션(HP80회복)";
    case EItem::LargePotion:        return "상급 체력 포션(HP140회복)";
    case EItem::FullPotion:         return "최상급 체력 포션(HP풀회복)";

    case EItem::Antidote:           return "해독제(마비, 중독, 화상 회복)";
    case EItem::Panacea:            return "만병통치약(상태 이상 회복 단, 저주는 제외)";
    case EItem::RecoveryPotion:     return "만능 회복 포션(상태 이상, 체력(3 / 2) 회복)";
    case EItem::SmokeBomb:          return "연막탄(도망 100 %)";

    case EItem::LuminaBerry:        return "루미나 열매(HP20회복)";
    case EItem::NervaBerry:         return "네르바 열매(마비회복)";
    case EItem::VenusBerry:         return "베누스 열매(중독회복)";
    case EItem::PrioBerry:          return "프리오 열매(화상회복)";
        
    case EItem::PoisonPotion:       return "독포션(중독 부여)";
    case EItem::FireBottle:         return "화염병(화상 부여)";
    case EItem::ThunderOrb:         return "번개구슬(마비 부여)";
        
    case EItem::CriticalRune:       return "크리티컬 룬(CRI+1)";           
            
    case EItem::StatRune:           return "스탯포인트 룬(Stat Point+1)";
    case EItem::Resurrectionplant:  return "부활초(전투 중 사망시 자동으로 부활)";

    default:                        return "알 수 없음";
    }
}
