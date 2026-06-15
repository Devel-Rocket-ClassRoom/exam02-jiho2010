#pragma once

enum class EState
{
    Poison,
    Burn,
    Paralysis,
    Slow,
    Bleeding,
    Curse,

    Count
};

class State
{
public:
    bool Active[(int)EState::Count] = {};
    int Turn[(int)EState::Count] = {};

    void Add(EState Type, int TurnCount);
    void Remove(EState Type);
    bool Has(EState Type) const;

    int GetTurn(EState Type) const;
    void DecreaseTurn(EState Type);
};
