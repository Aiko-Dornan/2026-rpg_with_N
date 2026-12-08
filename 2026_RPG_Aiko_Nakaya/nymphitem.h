#pragma once
#include"item.h"

class CMap;

class CItemNymph :public CItem
{
public:
	CItemNymph(Point, CMap*,bool);

	int Action(const ObjList&, ObjList&);
	void Draw();

	void Resuscitation(BaseVector*);
	

};
