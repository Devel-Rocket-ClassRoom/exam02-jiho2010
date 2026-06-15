#include <iostream>

#include "Otherfunctions.h"

using namespace std;

int InputInt()
{
    int Value;

    while (1)
    {
        cin >> Value;               // 입력 받기

        if (!cin.fail())            // 입력이 정수면 정수 반환 (정수가 아니면 false상태가 된다고 함)
        {
            return Value;
        }

        cin.clear();                // 실패 상태 해제
        cin.ignore(10000, '\n');    // 잘못 입력한 내용 삭제

        printf("숫자를 입력해주세요.\n");
    }
}

void IncreaseReward(int& Value, int Percent)
{
    int Increase = Value * Percent / 100;   // 퍼센트 계산

    if (Increase < 1)                       // 계산 결과 0일때
    {
        Increase = 1;                       // 1 더하기
    }

    Value += Increase;
}

