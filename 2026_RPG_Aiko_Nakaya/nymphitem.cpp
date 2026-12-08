#include"nymphitem.h"
#include"function.h"
#include"map.h"
#include"damageObj.h"

CItemNymph::CItemNymph(Point p, CMap* _map, bool _bIsUse)
{
	//アイテム画像の設定
	sprite.img = Resource::item_img;
	sprite.cutX = 96;
	sprite.cutY = 0;
	sprite.width = ImgWidth = 32;
	sprite.height = ImgHeight = 32;

	pos = p;
	pos.x -= ImgWidth*2;
	map = _map;

	bIsUse = _bIsUse;

	if (!bIsUse)
	{
		//生成時にランダムな方向へ飛び出すように移動ベクトルを設定
		vec.x = Range_Random_NumberF(-8, 8);
		vec.y = Range_Random_NumberF(-8, 8);
	}
	else
	{
		
	}
	
	//取得時の効果量(経験値)
	value = 1;
	//アイテムの種類設定
	itemNo = ItemNo::NYMPH;
	//描写順を設定
	pri = 2;

}

int CItemNymph::Action(const ObjList& base, ObjList& add_base)
{
	

	

	if (bIsUse)
	{
		Resuscitation( );
	}
	else
	{
		//座標更新
		pos.x += vec.x;
		pos.y += vec.y;
		//移動速度を徐々に減速
		vec.x *= 0.9f;
		vec.y *= 0.9f;
		//一定速度以下になったら停止
		if (abs(vec.x) < 0.1f)vec.x = 0;
		if (abs(vec.y) < 0.1f)vec.y = 0;
	}

	return 0;


}

void CItemNymph::Draw()
{
	Point draw_pos = CameraToScreen(pos, map->camera);
	sprite.Draw(draw_pos.x + vec.x, draw_pos.y + vec.y);
	
}

void CItemNymph::Resuscitation()
{
	if (!bIsNowUse)
	{
		//CDamageObj* user = dynamic_cast<CDamageObj*>(add_base);
		//user->hp = user->maxhp;
		bIsNowUse = true;
	}
	
	if (revive_time<max_revive_time)
	{
		revive_time++;
		angle += 45;
		vec.x = cos(RADIAN(angle)) * sprite.width*2;
		vec.y = sin(RADIAN(angle)) * sprite.height*2;
		
	}
	else
	{
		FLAG = false;
	}

	//FLAG = false;

}