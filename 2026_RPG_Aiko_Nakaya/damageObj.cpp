#include"damageObj.h"
#include"map.h"

#include"expitem.h"
#include"healitem.h"
#include"heartitem.h"
#include"bombitem.h"
#include"nymphitem.h"
#include"allow.h"

//ノックバック処理開始
void CDamageObj::KnockBack(Vector v)
{
	//ノックバックする方向と距離

	knockVec = v;
	knockFrame = 10;

}

//ノックバック中の移動処理
bool CDamageObj::UpdateKnockBack()
{
	if (knockFrame<=0)
	{
		return false;
	}

	knockFrame--;

	//サブステップ判定
	//処理回数を計算
	int step = (int)max(abs(knockVec.x), abs(knockVec.y));
	step = max(step, 1);
	//1ステップの移動量を計算
	float moveX = knockVec.x / step;
	float moveY = knockVec.y / step;
	//ステップ判定
	for (int i = 0; i < step; i++)
	{
		//マップの判定
		Point nextPos = pos;
		nextPos.x += moveX;
		if (map->CanMove(nextPos, sprite.width, sprite.height))pos.x = nextPos.x;
		nextPos = pos;
		nextPos.y += moveY;
		if (map->CanMove(nextPos, sprite.width, sprite.height))pos.y = nextPos.y;

	}
	//ノックバックの勢いを徐々に減少
	knockVec.x *= 0.8f;
	knockVec.y *= 0.8f;

	return true;
}

//体力初期化
void CDamageObj::HP(int _hp)
{
	hp = maxhp = _hp;

}

//移動速度初期化
void CDamageObj::MoveSpeed(float _movespeed)
{
	move_speed = _movespeed;

}

//ダメージ処理
void CDamageObj::Damage(int dm, Vector v)
{
	if (damageCoolTime>0)
	{
		return;
	}
	hp -= dm;
	KnockBack(v);
	damageCoolTime = 20;//20フレームはダメージ受けても無敵

}

void CDamageObj::ItemSpawn(Point _pos, CMap* _map, ObjList& add_base,int patern)
{
	switch (patern)
	{
	case 0:
		switch (GetRand(4))//雑魚敵
		{
		case 0:
			add_base.push_back(make_unique<CItemExp>(_pos, _map));
			break;
		case 1:
			add_base.push_back(make_unique<CItemHeal>(_pos, _map));
			break;
		case 2:
			add_base.push_back(make_unique<CItemHeart>(_pos, _map));
			break;
		case 3:
			add_base.push_back(make_unique<CItemBomb>(_pos,0, _map,false));
			break;
		case 4:
			add_base.push_back(make_unique<CItemNymph>(_pos, _map, false));
			break;
		default:
			break;
		}
		break;
	case 1:
		switch (GetRand(0))
		{
		case 0:
			add_base.push_back(make_unique<CAllow>(_pos, 0, _map, false));
			break;

		default:
			break;
		}
		break;
	case 2:

		break;

	default:
		break;
	}


}