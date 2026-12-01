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
		case ItemNo::EXP:
			p->exp += value;
			break;
		case ItemNo::HEAL:
			if (p->hp < p->maxhp)
			{
				p->hp += value;
				break;
			}
			else
			{
				p->exp += value;
				break;
			}

			break;
		default:
			break;
		}

		FLAG = false;
		p->getitem_frame = 2;

	}

	

	
}