#pragma once
#include"item.h"

class CMap;

class CItemHeart :public CItem
{
public:
	CItemHeart(Point, CMap*);

	int Action(const ObjList&, ObjList&);
	void Draw();
};
