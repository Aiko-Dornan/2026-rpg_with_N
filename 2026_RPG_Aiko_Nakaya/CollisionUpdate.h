//当たり判定用関数
#pragma once
#include "objBase.h"
#include"function.h"

//当たり判定メイン関数
void CollisionUpDate(ObjList&);

//プレイヤーと敵
void Player_Enemy_Collision(BaseVector*, BaseVector*);

//当たり屋
void Player_KAMIKAZE_Collision(BaseVector*, BaseVector*);

//プレイヤーと敵の弾
void Player_EnemyBullet_Collision(BaseVector*, BaseVector*);

//敵と剣
void Enemy_Sword_Collision(BaseVector*, BaseVector*);

//敵と弓
void Enemy_Allow_Collision(BaseVector*, BaseVector*);

//当たり屋と剣
void Kamikaze_Sword_Collision(BaseVector*, BaseVector*);


//プレイヤーとアイテム
void Player_Item_Collision(BaseVector*, BaseVector*);

//敵と爆弾と弓
void Enemy_Bomb_Allow_Collision(BaseVector*, BaseVector*);




