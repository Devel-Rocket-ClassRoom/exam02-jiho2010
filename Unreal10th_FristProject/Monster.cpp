#include <iostream>
#include <windows.h>

#include "Monster.h"
#include "Otherfunctions.h"
#include "Random.h"

void Monster::Create(EMonsterType type, int PlayerLevel)
{
    Type = type;

    int Tier = PlayerLevel / 5;
    Level = 1 + Tier * 5;

    switch (type)
    {
    case EMonsterType::Slime:
        MaxHP = 60;
        HP = 60;
        ATK = 8;
        DEF = 2;
        EVA = 3;
        Exp = 14;
        Gold = 8;
        break;

    case EMonsterType::Wolf:
        MaxHP = 50;
        HP = 50;
        ATK = 12;
        DEF = 3;
        EVA = 10;
        Exp = 14;
        Gold = 8;
        break;

    case EMonsterType::Goblin:
        MaxHP = 130;
        HP = 130;
        ATK = 18;
        DEF = 6;
        EVA = 10;
        Exp = 35;
        Gold = 25;
        break;

    case EMonsterType::GiantSpider:
        MaxHP = 150;
        HP = 150;
        ATK = 16;
        DEF = 8;
        EVA = 15;
        Exp = 35;
        Gold = 25;
        break;

    case EMonsterType::Undead:
        MaxHP = 170;
        HP = 170;
        ATK = 17;
        DEF = 10;
        EVA = 5;
        Exp = 35;
        Gold = 25;
        break;

    case EMonsterType::Golem:
        MaxHP = 600;
        HP = 600;
        ATK = 25;
        DEF = 30;
        EVA = 0;
        Exp = 90;
        Gold = 85;
        break;

    case EMonsterType::Orc:
        MaxHP = 400;
        HP = 400;
        ATK = 45;
        DEF = 20;
        EVA = 5;
        Exp = 90;
        Gold = 85;
        break;

    case EMonsterType::DarkMage:
        MaxHP = 250;
        HP = 250;
        ATK = 60;
        DEF = 12;
        EVA = 10;
        Exp = 90;
        Gold = 85;
        break;

    case EMonsterType::Boss:
        MaxHP = 5000;
        HP = 5000;
        ATK = 80;
        DEF = 40;
        EVA = 10;
        break;
    }

    ApplyLevelScaling(Tier);
}

const char* Monster::GetMonsterName() const
{
    switch (Type)
    {
    case EMonsterType::Slime:
        return "슬라임";

    case EMonsterType::Wolf:
        return "늑대";

    case EMonsterType::Goblin:
        return "고블린";

    case EMonsterType::GiantSpider:
        return "거대 거미";

    case EMonsterType::Undead:
        return "언데드";

    case EMonsterType::Golem:
        return "골렘";

    case EMonsterType::Orc:
        return "오크";

    case EMonsterType::DarkMage:
        return "암흑 마법사";

    case EMonsterType::Boss:
        return "보스 드래곤";

    default:
        return "알 수 없는 몬스터";
    }
}

void Monster::ApplyLevelScaling(int Tier)
{
    for (int i = 0; i < Tier; i++)
    {
        switch (Type)
        {
        case EMonsterType::Slime:
            MaxHP += MaxHP * 11 / 100;
            ATK += ATK * 4 / 100;
            IncreaseReward(ATK, 4);
            DEF += DEF * 6 / 100;
            IncreaseReward(DEF, 6);
            EVA += 1;
            break;

        case EMonsterType::Wolf:
            MaxHP += MaxHP * 6 / 100;
            IncreaseReward(MaxHP, 6);
            ATK += ATK * 8 / 100;
            IncreaseReward(ATK, 8);
            DEF += DEF * 4 / 100;
            IncreaseReward(DEF, 4);
            EVA += 2;
            break;

        case EMonsterType::Goblin:
            MaxHP += MaxHP * 7 / 100;
            IncreaseReward(MaxHP, 7);
            ATK += ATK * 7 / 100;
            IncreaseReward(ATK, 7);
            DEF += DEF * 5 / 100;
            IncreaseReward(DEF, 5);
            EVA += 2;
            break;

        case EMonsterType::GiantSpider:
            MaxHP += MaxHP * 8 / 100;
            IncreaseReward(MaxHP, 8);
            ATK += ATK * 6 / 100;
            IncreaseReward(ATK, 6);
            DEF += DEF * 5 / 100;
            IncreaseReward(DEF, 5);
            EVA += 3;
            break;

        case EMonsterType::Undead:
            MaxHP += MaxHP * 10 / 100;
            ATK += ATK * 6 / 100;
            IncreaseReward(ATK, 6);
            DEF += DEF * 7 / 100;
            IncreaseReward(DEF, 7);
            EVA += 1;
            break;

        case EMonsterType::Golem:
            MaxHP += MaxHP * 12 / 100;
            ATK += ATK * 4 / 100;
            IncreaseReward(ATK, 4);
            DEF += DEF * 10 / 100;
            break;

        case EMonsterType::Orc:
            MaxHP += MaxHP * 10 / 100;
            ATK += ATK * 10 / 100;
            DEF += DEF * 6 / 100;
            IncreaseReward(DEF, 6);
            EVA += 1;
            break;

        case EMonsterType::DarkMage:
            MaxHP += MaxHP * 6 / 100;
            IncreaseReward(MaxHP, 6);
            ATK += ATK * 11 / 100;
            DEF += DEF * 4 / 100;
            IncreaseReward(DEF, 4);
            EVA += 2;
            break;

        case EMonsterType::Boss:
            MaxHP += MaxHP * 2 / 100;
            IncreaseReward(MaxHP, 2);
            ATK += ATK * 1 / 100;
            IncreaseReward(ATK, 1);
            DEF += DEF * 1 / 100;
            IncreaseReward(DEF, 1);
            break;
        }
    }

    if (EVA > 40)
    {
        EVA = 40;
    }

    HP = MaxHP;

    switch (Type)
    {
    case EMonsterType::Slime:
    case EMonsterType::Wolf:

        for (int i = 0; i < Tier; i++)
        {
            Exp += Exp * 8 / 100;
            IncreaseReward(Exp, 8);
            Gold += Gold * 8 / 100;
            IncreaseReward(Gold, 8);
        }
        break;

    case EMonsterType::Goblin:
    case EMonsterType::GiantSpider:
    case EMonsterType::Undead:

        for (int i = 0; i < Tier; i++)
        {
            Exp += Exp * 10 / 100;
            Gold += Gold * 10 / 100;
        }
        break;

    case EMonsterType::Golem:
    case EMonsterType::Orc:
    case EMonsterType::DarkMage:

        for (int i = 0; i < Tier; i++)
        {
            Exp += Exp * 12 / 100;
            Gold += Gold * 12 / 100;
        }
        break;
    }
}

void Monster::mAddState(EState StateType, int Turn)
{
    mStateInfo.Add(StateType, Turn);
}

void Monster::mUpdateState()
{
    if (mStateInfo.Has(EState::Poison))
    {
        HP -= MaxHP * 3 / 100;

        printf("몬스터가 중독으로 데미지를 받습니다.\n");
        Sleep(1000);

        mStateInfo.DecreaseTurn(EState::Poison);

        if (mStateInfo.GetTurn(EState::Poison) <= 0)
        {
            mStateInfo.Remove(EState::Poison);
        }
    }

    if (mStateInfo.Has(EState::Burn))
    {
        HP -= MaxHP * 5 / 100;

        printf("몬스터가 화상으로 데미지를 받습니다.\n");
        Sleep(1000);

        mStateInfo.DecreaseTurn(EState::Burn);

        if (mStateInfo.GetTurn(EState::Burn) <= 0)
        {
            mStateInfo.Remove(EState::Burn);
        }
    }

    if (mStateInfo.Has(EState::Paralysis))
    {
        mStateInfo.DecreaseTurn(EState::Paralysis);

        if (mStateInfo.GetTurn(EState::Paralysis) <= 0)
        {
            mStateInfo.Remove(EState::Paralysis);
        }
    }
}

void Monster::mPrintStateEffect() const
{
    int count = 0;

    if (mStateInfo.Has(EState::Poison))
    {
        printf("[중독] ");
        count++;
    }

    if (mStateInfo.Has(EState::Burn))
    {
        printf("[화상] ");
        count++;
    }

    if (mStateInfo.Has(EState::Paralysis))
    {
        printf("[마비] ");
        count++;
    }

    if (count < 1)
    {
        printf("없음 ");
    }
}

void Monster::mStateClean()
{
    mStateInfo.Remove(EState::Poison);
    mStateInfo.Remove(EState::Burn);
    mStateInfo.Remove(EState::Paralysis);
}

void Monster::UseSkill(Player& player)
{
    switch (Type)
    {
    case EMonsterType::Slime:
        SlimeAction(player);
        break;

    case EMonsterType::Wolf:
        WolfAction(player);
        break;

    case EMonsterType::Goblin:
        GoblinAction(player);
        break;

    case EMonsterType::GiantSpider:
        GiantSpiderAction(player);
        break;

    case EMonsterType::Undead:
        UndeadAction(player);
        break;

    case EMonsterType::Golem:
        GolemAction(player);
        break;

    case EMonsterType::Orc:
        OrcAction(player);
        break;

    case EMonsterType::DarkMage:
        DarkMageAction(player);
        break;

    case EMonsterType::Boss:
        BossAction(player);
        break;
    }
}

void Monster::SlimeAction(Player& player)
{
    int Random = GetRandomRange(1, 100);
    float ReductionRate = (float)player.DEF / (player.DEF + 100);
    int Damage = (int)(ATK * (1.0f - ReductionRate));
    if (Damage < 1)
    {
        Damage = 1;
    }
    if (Random <= 75)
    {
        player.HP -= Damage;

        printf("슬라임의 돌진!\n\n");
        printf("%d 피해!\n\n", Damage);
        Sleep(1000);
    }
    else
    {
        int FinalDamage = Damage * 8 / 10;
        player.HP -= FinalDamage;

        printf("슬라임의 점액 공격!\n\n");
        printf("%d 피해!\n\n", FinalDamage);
        Sleep(1000);

        player.AddState(EState::Slow, 3);
        printf("둔화 상태가 되었다!\n\n");
        Sleep(1000);
    }
}

void Monster::WolfAction(Player& player)
{
    int Random = GetRandomRange(1, 100);
    float ReductionRate = (float)player.DEF / (player.DEF + 100);
    int Damage = (int)(ATK * (1.0f - ReductionRate));
    if (Damage < 1)
    {
        Damage = 1;
    }

    if (Random <= 70)
    {   
        player.HP -= Damage;

        printf("늑대의 할퀴기!\n\n");
        printf("%d 피해!\n\n", Damage);
        Sleep(1000);
    }
    else
    {
        int FinalDamage = Damage * 12 / 10;

        player.HP -= FinalDamage;

        printf("늑대의 물어뜯기!\n\n");
        printf("%d 피해!\n\n", FinalDamage);
        Sleep(1000);

        if (GetRandomPercent(60) && (ATK / 2 < player.DEF))
        {
            player.AddState(EState::Bleeding, 3);
            printf("출혈 상태가 되었다!\n\n");
            Sleep(1000);
        }
    }
}

void Monster::GoblinAction(Player& player)
{
    int Random = GetRandomRange(1, 100);
    float ReductionRate = (float)player.DEF / (player.DEF + 100);
    int Damage = (int)(ATK * (1.0f - ReductionRate));
    if (Damage < 1)
    {
        Damage = 1;
    }
    if (Random <= 55)
    {
        player.HP -= Damage;

        printf("고블린의 둔기 휘두르기!\n\n");
        printf("%d 피해!\n\n", Damage);
        Sleep(1000);
    }
    else if (Random <= 75)
    {
        int FinalDamage = Damage * 8 / 10;
        player.HP -= FinalDamage;

        int StealGold = player.Gold * 5 / 100;

        if (StealGold < 1 && player.Gold > 0)
        {
            StealGold = 1;
        }

        if (StealGold > player.Gold)
        {
            StealGold = player.Gold;
        }

        player.Gold -= StealGold;
        if (player.Gold < 0)
        {
            player.Gold = 0;
        }

        printf("고블린의 약탈!\n\n");
        printf("%d 피해!\n\n", FinalDamage);
        Sleep(1000);
        if(StealGold != 0)
        {
            printf("%d Gold를 빼앗겼다!\n\n", StealGold);
            Sleep(1000);
        }
    }
    else
    {
        int FinalDamage = Damage * 11 / 10;
        player.HP -= FinalDamage;

        printf("고블린의 마비 독 화살!\n\n");
        printf("%d 피해!\n\n", FinalDamage);
        Sleep(1000);

        if (GetRandomPercent(60))
        {
            player.AddState(EState::Paralysis, 3);
            printf("마비 상태가 되었다!\n\n");
            Sleep(1000);
        }
    }
}

void Monster::GiantSpiderAction(Player& player)
{
    int Random = GetRandomRange(1, 100);
    float ReductionRate = (float)player.DEF / (player.DEF + 100);
    int Damage =(int)(ATK * (1.0f - ReductionRate));
    if (Damage < 1)
    {
        Damage = 1;
    }

    if (Random <= 50)
    {
        player.HP -= Damage;

        printf("거대 거미의 물기!\n\n");
        printf("%d 피해!\n\n", Damage);
        Sleep(1000);
    }
    else if (Random <= 70)
    {
        int FinalDamage = Damage * 7 / 10;

        player.HP -= FinalDamage;

        printf("거대 거미의 거미줄 공격!\n\n");
        printf("%d 피해!\n\n", FinalDamage);
        Sleep(1000);

        player.AddState(EState::Slow, 3);
        printf("둔화 상태가 되었다!\n\n");
        Sleep(1000);
    }
    else
    {
        int FinalDamage = Damage * 12 / 10;
        player.HP -= FinalDamage;

        printf("거대 거미의 독 어금니!\n\n");
        printf("%d 피해!\n\n", FinalDamage);
        Sleep(1000);

        if (GetRandomPercent(50))
        {
            player.AddState(EState::Poison, 5);
            printf("중독 상태가 되었다!\n\n");
            Sleep(1000);
        }
    }
}

void Monster::UndeadAction(Player& player)
{
    int Random = GetRandomRange(1, 100);
    float ReductionRate = (float)player.DEF / (player.DEF + 100);
    int Damage = (int)(ATK * (1.0f - ReductionRate));
    if (Damage < 1)
    {
        Damage = 1;
    }

    if (Random <= 65)
    {
        player.HP -= Damage;

        printf("언데드의 부패한 손아귀!\n\n");
        printf("%d 피해!\n\n", Damage);
        Sleep(1000);
    }
    else
    {
        int FinalDamage = Damage * 13 / 10;

        player.HP -= FinalDamage;

        printf("언데드의 물어뜯기!\n\n");
        printf("%d 피해!\n\n", FinalDamage);
        Sleep(1000);

        if (GetRandomPercent(60) && (ATK / 2 < player.DEF))
        {
            player.AddState(EState::Bleeding, 3);
            printf("출혈 상태가 되었다!\n\n");
        }
        if (GetRandomPercent(60))
        {
            player.AddState(EState::Paralysis, 3);
            printf("마비 상태가 되었다!\n\n");
        }
        Sleep(1000);

        int Heal = MaxHP * 5 / 100;
        HP += Heal;

        if (HP > MaxHP)
        {
            HP = MaxHP;
        }
        printf("언데드가 %d HP 회복했다!\n\n", Heal);
        Sleep(1000);
    }
}

void Monster::GolemAction(Player& player)
{
    int Random = GetRandomRange(1, 100);
    float ReductionRate = (float)player.DEF / (player.DEF + 100);
    int Damage = (int)(ATK * (1.0f - ReductionRate));
    if (Damage < 1)
    {
        Damage = 1;
    }

    if (IsRockThrowCharge)
    {
        int FinalDamage = Damage * 2;
        player.HP -= FinalDamage;

        printf("골렘의 바위 투척!\n\n");
        printf("%d 피해!\n\n", FinalDamage);
        Sleep(1000);

        IsRockThrowCharge = false;
        return;
    }

    if (Random <= 55)
    {
        player.HP -= Damage;

        printf("골렘의 암석 강타!\n\n");
        printf("%d 피해!\n\n", Damage);
        Sleep(1000);
    }
    else if (Random <= 85)
    {
        player.HP -= Damage;

        printf("골렘의 지면 강타!\n\n");
        printf("%d 피해!\n\n", Damage);
        Sleep(1000);

        player.AddState(EState::Slow, 3);
        printf("둔화 상태가 되었다!\n\n");
        Sleep(1000);
    }
    else
    {
        printf("골렘이 거대한 바위를 들어올린다!\n\n");
        Sleep(1000);
        IsRockThrowCharge = true;
    }
}

void Monster::OrcAction(Player& player)
{
    int Random = GetRandomRange(1, 100);
    float ReductionRate = (float)player.DEF / (player.DEF + 100);
    int Damage = (int)(ATK * (1.0f - ReductionRate));
    if (Damage < 1)
    {
        Damage = 1;
    }

    if (IsEnrage)
    {
        player.HP -= Damage;

        printf("광폭화한 오크의 강타!\n");
        printf("%d 피해!\n", Damage);
        Sleep(1000);

        EnrageTurn--;

        if (EnrageTurn <= 0)
        {
            IsEnrage = false;

            ATK = ATK * 100 / 130;
            DEF = DEF * 100 / 80;

            printf("오크가 원래대로 돌아온다!\n");
            Sleep(1000);
        }

        return;
    }

    if (Random <= 85)
    {
        player.HP -= Damage;

        printf("오크의 강타!\n");
        printf("%d 피해!\n", Damage);
        Sleep(1000);
    }
    else
    {
        printf("오크가 광폭화했다!\n");
        Sleep(1000);
        IsEnrage = true;
        EnrageTurn = 3;

        ATK = ATK * 130 / 100;
        DEF = DEF * 80 / 100;

        printf("공격력 증가!\n");
        printf("방어력 감소!\n");
        Sleep(1000);
    }
}

void Monster::DarkMageAction(Player& player)
{
    int Random = GetRandomRange(1, 100);
    float ReductionRate = (float)player.DEF / (player.DEF + 100);
    int Damage = (int)(ATK * (1.0f - ReductionRate));

    if (Damage < 1)
    {
        Damage = 1;
    }

    if (CurseAttack)
    {
        if (Random <= 60)
        {
            player.HP -= Damage;

            printf("암흑 마법사의 어둠의 화살!\n\n");
            printf("%d 피해!\n\n", Damage);
            Sleep(1000);
        }
        else
        {
            int FinalDamage = Damage * 15 / 10;
            player.HP -= FinalDamage;

            printf("암흑 폭발!\n\n");
            printf("%d 피해!\n\n", FinalDamage);
            Sleep(1000);

            if (GetRandomPercent(70))
            {
                player.AddState(EState::Burn, 3);
                printf("화상 상태가 되었다!\n\n");
                Sleep(1000);
            }
        }
    }
    else
    {
        if (Random <= 50)
        {
            player.HP -= Damage;

            printf("암흑 마법사의 어둠의 화살!\n\n");
            printf("%d 피해!\n\n", Damage);
            Sleep(1000);
        }
        else if (Random <= 80)
        {
            int FinalDamage = Damage * 15 / 10;
            player.HP -= FinalDamage;

            printf("암흑 폭발!\n\n");
            printf("%d 피해!\n\n", FinalDamage);
            Sleep(1000);

            if (GetRandomPercent(70))
            {
                player.AddState(EState::Burn, 3);
                printf("화상 상태가 되었다!\n\n");
                Sleep(1000);
            }
        }
        else
        {
            player.AddState(EState::Curse, 999);
            CurseAttack = true;
            printf("고통의 저주!\n\n");
            printf("저주에 걸렸다!\n\n");
            Sleep(1000);
        }
    }
}

void Monster::BossAction(Player& player)
{
    int Random = GetRandomRange(1, 100);

    float ReductionRate = (float)player.DEF / (player.DEF + 100);
    int Damage = (int)(ATK * (1.0f - ReductionRate));

    if (Damage < 1)
    {
        Damage = 1;
    }

    if (IsMeteoriteCharge)
    {
        int FinalDamage = Damage * 3;
        player.HP -= FinalDamage;

        printf("종말의 운석!\n\n");
        printf("%d 피해!\n\n", FinalDamage);
        Sleep(1000);

        if (GetRandomPercent(70))
        {
            player.AddState(EState::Burn, 3);
            printf("화상 상태가 되었다!\n\n");
            Sleep(1000);
        }

        IsMeteoriteCharge = false;
        return;
    }

    if (Random <= 45)
    {
        player.HP -= Damage;

        printf("용의 발톱!\n\n");
        printf("%d 피해!\n\n", Damage);
        Sleep(1000);
    }
    else if (Random <= 70)
    {
        int FinalDamage = Damage * 13 / 10;
        player.HP -= FinalDamage;

        printf("화염 브레스!\n\n");
        printf("%d 피해!\n\n", FinalDamage);
        Sleep(1000);

        if (GetRandomPercent(70))
        {
            player.AddState(EState::Burn, 3);
            printf("화상 상태가 되었다!\n\n");
            Sleep(1000);
        }
    }
    else if (Random <= 90)
    {
        int FinalDamage = Damage * 8 / 10;
        player.HP -= FinalDamage;

        printf("공포의 포효!\n\n");
        printf("%d 피해!\n\n", FinalDamage);
        Sleep(1000);

        player.AddState(EState::Slow, 3);
        printf("둔화 상태가 되었다!\n\n");
        Sleep(1000);
    }
    else
    {
        printf("드래곤이 거대한 공격을 준비한다!\n\n");
        Sleep(1000);
        IsMeteoriteCharge = true;
    }
}
