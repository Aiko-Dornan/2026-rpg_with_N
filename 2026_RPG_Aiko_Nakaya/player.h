#pragma once
#include"objBase.h"
#include"map.h"
#include"damageObj.h"

class CPlayer :public CDamageObj
{
public:
	CPlayer(CMap*);

	int Action(const ObjList&, ObjList&);
	void Draw();

	//リスポーン処理
	void Respawn();

	//攻撃中フレーム
	int att_flame{ 0 };

	//アイテム取得フレーム
	int getitem_frame{ 0 };

	//経験値
	int exp{ 0 };
	//次のレベルアップに必要な経験値
	int next_level_exp{ 1 };
	//プレイヤーのレベル
	int player_level{ 1 };

	//HP
	int player_hp{5};
	int player_get_heart{ 10 };
	//矢所持数
	int allow_count{ 500 };
	//爆弾所持数
	int bomb_count{ 0 };
	//爆弾最大数
	int max_bomb{ 5 };
	//妖精所持数
	int nymph_count{ 0 };
	//妖精最大数
	int max_nymph{ 3 };
	//敵消去
	void DeleteAllEnemy(const ObjList&);

	void LevelUp();


private:
	Point stratPos{ 208,308 };

	Sprite playerHP;
};