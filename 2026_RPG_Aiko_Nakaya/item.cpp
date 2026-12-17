#include"item.h"
#include"player.h"

void CItem::GetItem(BaseVector* b)
{
	//取得した時の処理
	CPlayer* p = dynamic_cast<CPlayer*>(b);

	if (p->getitem_frame<=0)
	{
		switch (itemNo)
		{
		case ItemNo::EXP://経験値
			p->exp += value;
			p->LevelUp();
			break;
		case ItemNo::HEART://最大HP
			if (p->maxhp < p->player_get_heart)
			{
				p->maxhp += value;
			}
			else 
			{
				p->exp += value * 10;
				p->LevelUp();
				
			}
			break;
		case ItemNo::HEAL://回復
			if (p->hp < p->maxhp) {
				p->hp += value;
			}
			else {
				p->exp += value;
				p->LevelUp();
			}
			break;
		case ItemNo::BOMB:
			if (p->bomb_count < p->max_bomb)
			{
				p->bomb_count += value;
			}
			else {
				p->exp += value;
				p->LevelUp();
			}
			break;
		case ItemNo::NYMPH:
			if (p->nymph_count < p->max_nymph)
			{
				p->nymph_count += value;
			}
			else
			{
				p->exp += value;
				p->LevelUp();
			}
			break;
		case ItemNo::ALLOW:
			
				p->allow_count += value;
			
			break;
		default:
			break;
		}

		FLAG = false;
		p->getitem_frame = 2;

	}

	

	
}