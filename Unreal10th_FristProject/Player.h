#pragma once

#include "Item.h"
#include "State.h"

class Player
{
public:
	// 스탯
	int HP = 120;
	int MaxHP = 120;
	int ATK = 12;
	int DEF = 6;
	int EVA = 5;
	int MaxEVA = 40;
	int CRI = 5;
	
	// 돈
	int Gold = 0;

	// 레벨, 경험치
	int Level = 1; 
	int MaxLevel = 100;
	int Exp = 0;

	// 추가 스탯
	int StatPoint = 0;
	int HPPoint = 0;
	int ATKPoint = 0;
	int DEFPoint = 0;
	int EVAPoint = 0;

	// 인벤토리
	int Inventory[(int)EItem::Count] = {};

	// 상태이상
	State StateInfo;

	// 상태이상 효과 적용에 필요한 변수
	int CheckEVA = 5;
	bool CanAction = true;
	int CurseStack = 1;

	//Battle Battle;

	// 위치
	int X = 0;
	int Y = 0;

	Player() = default;
	~Player() = default;

	int GetNeedExp() const;						// 각 레벨에 필요한 경험치량
	void AddExp(int exp);						// 경험치 추가, 경험치max시 레벨업

	void PrintStat() const;						// 상태창 확인
	void StatAction();							// 추가스탯을 사용할건지, 맵으로 돌아갈건지
	void IncreaseStat();						// 추가 스탯 스탯에 반영

	int PrintInventory(int* array);				// 인벤토리 확인
	bool IsInventoryEmpty() const;				// 아이템을 가지고 있는지 
	void InvenAction();							// 아이템을 사용할건지, 맵으로 돌아갈건지
	void AddItem(EItem Item, int Count);		// 인벤토리 아이템 추가
	void UseItem(EItem Item);					// 인벤토리 아이템 사용

	void AddState(EState StateType, int Turn);	// 상태이상 추가
	void UpdateState();							// 상태이상 효과 적용
	void PrintStateEffect() const;				// 상태이상 출력
	void RemoveState(EState StateType);			// 상태이상 회복
};

