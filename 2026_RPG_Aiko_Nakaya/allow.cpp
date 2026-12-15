#include"allow.h"
#include"function.h"



CAllow::CAllow(Point p, int _dir, CMap* _map,bool _bIsUse)
{
	sprite.img = Resource::bow_img;
	sprite.cutX = 0;
	sprite.cutY = 8;
	sprite.width =ImgWidth= 32;
	sprite.height =ImgHeight= 16;

	pos = p;
	Dir = _dir;
	//マップ情報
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
		// 移動ベクトルを初期化
		vec.x = 0.0f;
		vec.y = 0.0f;

		// 上下左右の4方向
		switch (Dir)
		{
		case (int)DIR::UP:
			vec.y = -5.0f;
			angle = 270;
			break;

		case (int)DIR::DOWN:
			vec.y = 5.0f;
			angle = 90;
			break;

		case (int)DIR::LEFT:
			vec.x = -5.0f;
			sprite.LR_reverse_flag = true;
			break;

		case (int)DIR::RIGHT:
			vec.x = 5.0f;
			sprite.LR_reverse_flag = false;
			break;
		}
	}

	pri = 2;
	ID = (int)ObjID::ITEM;

	sprite.angle = RADIAN(angle);

	//取得時の効果量(経験値)
	value = 5;
	//アイテムの種類設定
	itemNo = ItemNo::ALLOW;
	
}

int CAllow::Action(const ObjList& base, ObjList& add_base)
{

	// 移動
	pos.x += vec.x;
	pos.y += vec.y;

	if (!bIsUse)
	{
		//移動速度を徐々に減速
		vec.x *= 0.9f;
		vec.y *= 0.9f;
		//一定速度以下になったら停止
		if (abs(vec.x) < 0.1f)vec.x = 0;
		if (abs(vec.y) < 0.1f)vec.y = 0;
	}
	
	

	// プレイヤーの位置を取得
	Point playerPos{};

	for (int i = 0; i < base.size(); i++)
	{
		BaseVector* obj = base[i].get();

		if (obj->ID == (int)ObjID::PLAYER)
		{
			playerPos = obj->pos;
			break;
		}
	}

	// プレイヤーを基準に画面外判定
	if (pos.x > playerPos.x + WINDOW_WIDTH / 2 ||
		pos.x < playerPos.x - WINDOW_WIDTH / 2 ||
		pos.y > playerPos.y + WINDOW_HEIGHT / 2 ||
		pos.y < playerPos.y - WINDOW_HEIGHT / 2)
	{
		FLAG = false;
	}

	return 0;
}

void CAllow::Draw()
{
	Point draw_pos = CameraToScreen(pos, map->camera);

	sprite.Draw(draw_pos.x + vec.x, draw_pos.y + vec.y);
}