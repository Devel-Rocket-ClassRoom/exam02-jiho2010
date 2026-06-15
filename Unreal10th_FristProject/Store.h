#pragma once

#include "Player.h"

class Store
{
public:
    void Open(Player& player);

    int GetItemPrice(EItem Item);

private:
    void BuyItem(Player& player);
};

