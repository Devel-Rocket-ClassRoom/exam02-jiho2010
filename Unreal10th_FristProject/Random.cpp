#include <stdlib.h>

#include "Random.h"

int GetRandomRange(int Min, int Max)
{
    return Min + rand() % (Max - Min + 1);
}

bool GetRandomPercent(int Percent)
{
    return GetRandomRange(1, 100) <= Percent;
}