#include "State.h"

void State::Add(EState Type, int TurnCount)
{
    Active[(int)Type] = true;
    Turn[(int)Type] = TurnCount;
}

void State::Remove(EState Type)
{
    Active[(int)Type] = false;
    Turn[(int)Type] = 0;
}

bool State::Has(EState Type) const
{
    return Active[(int)Type];
}

int State::GetTurn(EState Type) const
{
    return Turn[(int)Type];
}

void State::DecreaseTurn(EState Type)
{
    Turn[(int)Type]--;
}