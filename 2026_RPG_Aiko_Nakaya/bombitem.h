#pragma once
#include"item.h"

class CMap;

class CItemBomb :public CItem
{
public:
	CItemBomb(Point,int , CMap*,bool);

	int Action(const ObjList&, ObjList&);
	void Draw();

	void Explosion();

	float explosion_time{ 0.0f };
	float max_explosion_time{ 20.0f };
};
