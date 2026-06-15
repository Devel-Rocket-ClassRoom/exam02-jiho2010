#pragma once

enum class EItem
{
    // store
    SmallPotion,    // HP40회복
    MediumPotion,   // HP80회복
    LargePotion,    // HP140회복
    FullPotion,     // HP풀회복

    Antidote,       // 해독제 (마비, 중독, 화상 회복)
    Panacea,        // 만병통치약 (상태 이상 회복 단 저주는 제외)
    RecoveryPotion, // 만능 회복 포션 (상태 이상, 체력(3/2) 회복)
    SmokeBomb,      // 연막탄 (도망 100%)

    // Forest
    LuminaBerry,    // HP20회복
    NervaBerry,     // 마비회복
    VenusBerry,     // 중독회복
    PrioBerry,      // 화상회복

    // dungeon
    // 7번 SmokeBomb,
    PoisonPotion,   // 독포션 (중독 부여)
    FireBottle,     // 화염병 (화상 부여)
    ThunderOrb,     // 번개구슬 (마비 부여)
    CriticalRune,   // 크르티컬 업 룬
    // 6번 RecoveryPotion,
    StatRune,       // 스탯업룬
    Resurrectionplant, // 부활초

    Count
};

const char* GetItemName(EItem Item);

