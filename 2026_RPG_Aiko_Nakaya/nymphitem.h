#pragma once
#include"item.h"

class CMap;

class CItemNymph :public CItem
{
public:
	CItemNymph(Point, CMap*,bool);

	int Action(const ObjList&, ObjList&);
	void Draw();

	void Resuscitation();
	
	float revive_time{ 0.0f };
	float max_revive_time{ 30.0f };

};
