#include"bombitem.h"
#include"function.h"
#include"map.h"

CItemBomb::CItemBomb(Point p, int _dir,CMap* _map,bool _bIsUse)
{
	//アイテム画像の設定
	sprite.img = Resource::item_img;
	sprite.cutX = 64;
	sprite.cutY = 0;
	sprite.width = ImgWidth = 32;
	sprite.height = ImgHeight = 32;

	pos = p;
	map = _map;

	bIsUse=_bIsUse;

	if (!bIsUse)
	{
		//生成時にランダムな方向へ飛び出すように移動ベクトルを設定
		vec.x = Range_Random_NumberF(-8, 8);
		vec.y = Range_Random_NumberF(-8, 8);
	}
	else
	{
		switch (_dir)
		{
		case (int)DIR::UP:
			vec.y = -15.0f;
			angle = 270;
			break;

		case (int)DIR::DOWN:
			vec.y = 15.0f;
			angle = 90;
			break;

		case (int)DIR::LEFT:
			vec.x = -15.0f;
			sprite.LR_reverse_flag = true;
			break;

		case (int)DIR::RIGHT:
			vec.x = 15.0f;
			sprite.LR_reverse_flag = false;
			break;
		}
	}

	
	//取得時の効果量(経験値)
	value = 1;
	//アイテムの種類設定
	itemNo = ItemNo::BOMB;
	//描写順を設定
	pri = 2;

}

int CItemBomb::Action(const ObjList& base, ObjList& add_base)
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
	
	if (abs(vec.x) <=0.0f&& abs(vec.y) <=0.0f&&bIsUse)
	{
		Explosion();
	}


	return 0;


}

void CItemBomb::Draw()
{
	Point draw_pos = CameraToScreen(pos, map->camera);
	sprite.Draw(draw_pos.x, draw_pos.y);
	DrawFormatString(draw_pos.x, draw_pos.y, 0xffffff, "Value:%d", bIsNowUse);
}

void CItemBomb::Explosion()
{
	if (!bIsNowUse)
	{
		bIsNowUse = true;
		sprite.img = Resource::effect_img;
		ImgWidth = 64;
		ImgHeight = 64;
	}
	
	if (explosion_time<max_explosion_time)
	{
		explosion_time++;

		if (explosion_time<max_explosion_time/4)
		{
			sprite.cutX = 0;
		}
		else if (explosion_time < max_explosion_time / 3)
		{
			sprite.cutX = 32;
		}
		else if (explosion_time < max_explosion_time / 2)
		{
			sprite.cutX = 64;
		}
		else if (explosion_time > max_explosion_time / 2)
		{
			sprite.cutX = 96;
		}

	}
	else
	{
		FLAG = false;
	}


}