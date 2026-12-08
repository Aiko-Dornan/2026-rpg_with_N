//リロース
#include "Resource.h"

//int Resource::img;
int Resource::map_img;
int Resource::player_img;
int Resource::bow_img;
int Resource::octrock_img;
int Resource::Slime_img;
int Resource::kamikaze_img;
int Resource::item_img;
int Resource::effect_img;

//画像読み込み
void Resource::Load()
{
	//img = LoadGraph("");
	map_img = LoadGraph("image\\map.png");
	player_img = LoadGraph("image\\player32.png");
	bow_img = LoadGraph("image\\bow.png");

	//敵
	octrock_img = LoadGraph("image\\octrock.png");
	Slime_img = LoadGraph("image\\Slime.png");
	kamikaze_img = LoadGraph("image\\kamikaze.png");

	item_img = LoadGraph("image\\item.png");

	effect_img= LoadGraph("image\\effect.png");
}

//画像削除
void Resource::Release() {
	//DeleteGraph(img);
	DeleteGraph(map_img);
	DeleteGraph(player_img);
	DeleteGraph(bow_img);

	DeleteGraph(octrock_img);
	DeleteGraph(Slime_img);
	DeleteGraph(kamikaze_img);

	DeleteGraph(item_img);
}

