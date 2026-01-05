#include	"..\Header\StdAfx.h"

#include	"..\Header\Check.h"
#include	"..\Header\InitialSetting.h"
//====================================================================
//			Sphere クラスの実装
//====================================================================

Sphere::Sphere(
	)
{
	ats = NULL;
	wes = NULL;
	size = 0;
	gapx = 0;
	gapy = 0;
	gapz = 0;
	x = 0;
	y = 0;
	z = 0;
	width = 0;
	depth = 0;
	height = 0;
}

Sphere::~Sphere()
{
	if (ats) delete ats;
	if (wes) delete wes;
}

//====================================================================
//			HitSphere クラスの実装
//====================================================================

HitSphere::HitSphere(
		Status *status
	)
{
/*		string strss;
		strss = "HitSphereStart";
		fo.open("Datas/logstg.txt");
		fo.write(strss.c_str(), strss.size());
		fo.close();
*/	this->status = status;
	attackType = status->attackType;
	direc = status->direc;
	if (attackType == 167) count = 64;
	damagePoint = 0.0;
	ats = new AttackStatus(status, status->attackType, status->hitType, status->weaponType);
	wes = new WeaponStatus(status->weaponType, status->takeWeaponType);
	if (status->hitType == 28 || status->hitType == 70 || status->hitType == 72 || status->attackType == 155 || status->attackType == 158){
		wes->gapx = 0.0;
		wes->gapy = 0.0;
		wes->gapz = 0.0;
		wes->width = 0.0;
		wes->depth = 0.0;
		wes->height = 0.0;
	}

	gapx = ats->gapx + wes->gapx + wes->width;
	gapy = ats->gapy + wes->gapy;
	gapz = ats->gapz + wes->gapz;
	widthord = ats->widthord + wes->width;
	widthopp = ats->widthopp;
	depth = ats->depth + wes->depth;
	height = ats->height + wes->height;

	//左向きの場合
	if (status->direc == 0){
		xord = status->x - gapx * 2.0;
		xopp = status->x + (- gapx + widthord) * 2.0;
	//右向きの場合
	}else{
		xord = status->x + (status->widthdefault + gapx - widthord) * 2.0;
		xopp = status->x + (status->widthdefault + gapx - widthord - widthopp) * 2.0;
	}
	if (status->attackType == 123){	//ビッグバング
		//左向きの場合
		if (status->direc == 0){
			xord = 0.0;
			xopp = status->x + 16.0;
			widthord = (status->x + 16.0) / 2.0;
			widthopp = (-16.0 + status->topographyWidth * 16.0 - status->x) / 2.0;
		//右向きの場合
		}else{
			xord = status->x + 16.0;
			xopp = 0.0;
			widthord = (-16.0 + status->topographyWidth * 16.0 - status->x) / 2.0;
			widthopp = (status->x + 16.0) / 2.0;
		}
		gapz = -256.0;
		depth = status->topographyDepth * 4.0;
		height = 512.0;
	}else if (status->attackType == 139 || status->attackType == -139){	//オーラパンチ
		//左向きの場合
		if (status->direc == 0){
			xord = -status->outsideLeft * 16.0;
			xopp = status->x + 16.0;
			widthord = (status->x + status->outsideLeft * 16.0 + 16.0) / 2.0;
			widthopp = 8.0;
		//右向きの場合
		}else{
			xord = status->x + 16.0;
			xopp = status->x;
			widthord = (-16.0 + status->topographyWidth * 16.0 - status->x) / 2.0;
			widthopp = 8.0;
		}
		gapz = 4.0;
		depth = 12.0;
		height = 30.0;
	}
	y = status->y + gapy * 2.0;
	if (attackType == 167) z = status->topographyZ + gapz * 2.0 + 8.0;
	else z = status->z + gapz * 2.0;
	// 高さが 15 ﾄﾞｯﾄ のフォントを作成
//	m_Text.InitFont(g_pD3DDevice, 15);
//	test = 0;
/*		strss = "HitSphereEnd";
		fo.open("Datas/logstg.txt");
		fo.write(strss.c_str(), strss.size());
		fo.close();
*/}

//当たり判定処理
bool HitSphere::Check(
		Status *status		//相手の情報
	)
{
	if (
	(!this->ats->particularOn && 		//不特定多数との当たり判定の場合
	this->status != status && 				//自分自身との当たり判定は除去
	!status->objectOn && 				//オブジェクトとの当たり判定は除去
	this->status->takeStatus != status && 	//自分が持ち上げている相手自身との当たり判定除去、馬乗り除く
	(this->status->holdStatus != status || 	//自分を持ち上げていた相手自身との当たり判定除去
	(this->status->hitType == 62 && this->status->holdStatus == status && this->status->count <= 172)) && 			//よろめき飛ばし投げ相手に当たる
	(status->weaponType > 1 || (status->weaponType == 1 && status->hitType != 25 && status->hitType != 26 && 			//やられ点滅状態の相手には当たり判定なし
	status->hitType != 28 && status->hitType != 29 && status->hitType != 30 && status->hitType != 31)) && 			//起き上がり回転中は判定なし
	!(this->status->attackType == 20 && ((status->hitType != 11 && status->hitType != 32) || status->weaponType != 1)) && 			//大八車引き持ち暴走
	!status->battleOff && 			//非戦闘状態では当たり判定無し
	!status->coinOn && 			//コイン状態では当たり判定無し
	!status->loseOn && 			//やられ状態では当たり判定無し
	(this->status->hitType != 41 || (this->status->hitType == 41 && status->hitType != 41)) && 			//やられ状態では当たり判定無し
	!(this->status->hitType == 68 && status->hitType == 68) && 			//山田のシュート同士は当たり判定無し
	!status->explosionOn && 			//爆発状態では当たり判定無し
	!(status->attackType == 114 && this->status->hitType == 44) && !(this->status->attackType == 114 && status->hitType == 44) && 			//ダブル魚雷化
	status->attackType != 155 && 			//燕返し状態では当たり判定無し
	status->attackType != 176 && 			//テレポート状態では当たり判定無し
	status->attackType != 201 && 			//忍打状態では当たり判定無し
	status->hitType != 85 && status->hitType != 86 && 	//斬鉄斬られ時判定無し
	(this->status->weaponType > 11 || this->status->weaponType == 0 || this->status->weaponType == 1 || (this->status->weaponType <= 11 && status->weaponType <= 11)) && 
	((!duelOn && 
	(partyHit || 
	(!partyHit && (status->party <= 0 || this->status->party <= 0 || this->status->hitType != 0))) && 		//味方同士の当たり判定
	(enemyHit || 
	(!enemyHit && (status->party >= 0 || this->status->party >= 0 || this->status->hitType != 0)))) || 		//敵同士の当たり判定
	(duelOn && (duelPartyHit || status->party != this->status->party || this->status->hitType != 0))) &&
	(status->weaponType == 1 || status->hitType != 12) && 		//持ち上げられている武器に判定は発生しない
	status->hitType != 17 && status->hitType != 18 && 	//落下中の武器に判定は発生しない
	(((status->x - status->gapX * 2.0 < xord + widthord * 2.0) && (status->x + (status->width - status->gapX) * 2.0 > xord) && widthord > 0)		//順ヒット、基点は左端
	 || ((status->x - status->gapX * 2.0 < xopp + widthopp * 2.0) && (status->x + (status->width - status->gapX) * 2.0 > xopp) && widthopp > 0)) &&	//逆ヒット、基点は左端
	(status->y - status->depth < y + depth) && (status->y + status->depth > y - depth) &&							//基点は中心
	(status->z < z + height * 2.0) && (status->z + status->height * 2.0 > z)) || 				//基点は底辺
	(this->status->explosionOn && this->status != status && !status->objectOn && !status->battleOff && !status->coinOn && !status->loseOn && !status->explosionOn && 
	(((status->x - status->gapX * 2.0 < xord + widthord * 2.0) && (status->x + (status->width - status->gapX) * 2.0 > xord) && widthord > 0)		//順ヒット、基点は左端
	 || ((status->x - status->gapX * 2.0 < xopp + widthopp * 2.0) && (status->x + (status->width - status->gapX) * 2.0 > xopp) && widthopp > 0)) &&	//逆ヒット、基点は左端
	(status->y - status->depth < y + depth) && (status->y + status->depth > y - depth) &&							//基点は中心
	(status->z < z + height * 2.0) && (status->z + status->height * 2.0 > z)				//基点は底辺
	) || 			//爆発は全てに当たり判定
	(this->ats->particularOn && 			//特定相手のみとの当たり判定
	this->status->takeStatus == status))	//所持相手と一致
	{
		//同じ判定領域からの連続ヒットを防ぐ
		vector<Status*>::iterator it = hitToStatus.begin();  // イテレータのインスタンス化
		while(it != hitToStatus.end())  // 末尾要素まで
		{
			if (*it == status) return false;
			++it;                 // イテレータを１つ進める
		}
		if (status->hitType != 64 && status->hitType != 65){		//電気吹っ飛びは完全スーパーアーマー
			//順ヒット、基点は左端
			if ((status->x - status->gapX * 2.0 < xord + widthord * 2.0) && (status->x + (status->width - status->gapX) * 2.0 > xord) && widthord > 0){
				if (attackType == 167){	//真空斬り
					if (direc == 0) status->hitDirec = 1;
					else status->hitDirec = 0;
	//			}else if (attackType == 152){	//ダブルラリアット
	//				if (this->status->direc == 1) status->hitDirec = 1;
	//				else status->hitDirec = 0;
				}else{
					if (this->status->direc == 0) status->hitDirec = 1;
					else status->hitDirec = 0;
				}
			//逆ヒット、基点は左端
			}else if ((status->x - status->gapX * 2.0 < xopp + widthopp * 2.0) && (status->x + (status->width - status->gapX) * 2.0 > xopp) && widthopp > 0){
				if (attackType == 167){	//真空斬り
					if (direc == 0) status->hitDirec = 0;
					else status->hitDirec = 1;
	//			}else if (attackType == 152){	//ダブルラリアット
	//				if (this->status->direc == 1) status->hitDirec = 0;
	//				else status->hitDirec = 1;
				}else{
					if (this->status->direc == 0) status->hitDirec = 0;
					else status->hitDirec = 1;
				}
			}
		}
		if ((this->status->attackType == 171 || this->status->attackType == -171) && !this->status->attackHit){	//すーぱーげんこつ
			this->status->count = 76;
		}
		this->status->attackSucceed = true;
		this->status->attackHit = true;
		this->status->attackSucceedOn = true;
		//気合球習得
		if (!duelOn && this->status->party > 0){
			if (this->status->weaponType == 1 && this->status->specialdefault[150] == 0 && status->party < 0){
				if (this->status->attackType == 127) this->status->specialPoint[6]++;
				if (this->status->specialPoint[6] >= 10){
					this->status->special[150] = 2;
					this->status->specialdefault[150] = 2;
					this->status->learnedNum = 150;
					sound[38]->play(this->status->screenX + this->status->width, this->status->y, this->status->z, this->status->moveX, this->status->moveY, this->status->moveZ, false);
				}
			}
		}
		if (this->status->hitCall && status->weaponType == 1){
			this->status->targetX = status->x;
			this->status->targetY = status->y;
			this->status->targetZ = status->z;
			this->status->targetTopographyZ = status->topographyZ;
		}
		if (this->status->weaponType >= 1) status->hitStatus = this->status;
		hitToStatus.push_back(status);
		Damage(status);		//ダメージ計算
		if (status->attackType != 123) HitInit(status);	//当たり状態初期化
		if (this->status->weaponType > 1){
			if (this->status->hitType == 66 && !this->status->attackHit) this->status->yamadaShootLaunchCall = true;
			//順ヒット、基点は左端
			if ((status->x - status->gapX * 2.0 < xord + widthord * 2.0) && (status->x + (status->width - status->gapX) * 2.0 > xord) && widthord > 0){
				if (this->status->explosionOn){
				}else if (status->weaponType > 1 && this->status->hitType > 22){	//必殺シュートは減衰するが必殺状態は維持
					this->status->pStatusGet *= 0.8;
					this->status->kStatusGet *= 0.8;
					this->status->wStatusGet *= 0.8;
					this->status->tStatusGet *= 0.8;
					this->status->aStatusGet *= 0.8;
					this->status->jStatusGet *= 0.8;
					this->status->gStatusGet *= 0.8;
					this->status->hStatusGet *= 0.8;
					this->status->eMStatusGet *= 0.8;
					this->status->sMStatusGet *= 0.8;
					this->status->moveX *= 0.8;
					this->status->moveY *= 0.8;
				}else if (status->attackType == 151 || status->attackType == -151){
					if (status->medusaOn){	//メドゥサ効果
						this->status->hitType = 87;
						this->status->jumpCount = 49;
					}else{
						this->status->hitType = 18;	//武器は当たり判定解除
					}
					this->status->count = 5;
				}else if ((status->attackType == 10 || status->attackType == 11 || status->attackType == 108 || status->attackType == -108 || status->attackType == 144 || status->attackType == -144 || status->attackType == -153) && status->hitDirec == status->direc){
					if (status->medusaOn){	//メドゥサ効果
						this->status->hitType = 87;
						this->status->jumpCount = 49;
					}else{
						this->status->hitType = 18;	//武器は当たり判定解除
					}
					this->status->count = 5;
				}else if (this->status->hitType != 26 && this->status->hitType != 53 && this->status->hitType != 56 && this->status->hitType != 78){	//貫通系は除く
					this->status->hitType = 18;	//武器は当たり判定解除
					this->status->count = 5;
				}
			//逆ヒット、基点は左端
			}else if ((status->x - status->gapX * 2.0 < xopp + widthopp * 2.0) && (status->x + (status->width - status->gapX) * 2.0 > xopp) && widthopp > 0){
				if (this->status->explosionOn){
				}else if (status->weaponType > 1 && this->status->hitType > 22){	//必殺シュートは減衰するが必殺状態は維持
					this->status->pStatusGet *= 0.8;
					this->status->kStatusGet *= 0.8;
					this->status->wStatusGet *= 0.8;
					this->status->tStatusGet *= 0.8;
					this->status->aStatusGet *= 0.8;
					this->status->jStatusGet *= 0.8;
					this->status->gStatusGet *= 0.8;
					this->status->hStatusGet *= 0.8;
					this->status->eMStatusGet *= 0.8;
					this->status->sMStatusGet *= 0.8;
					this->status->moveX *= 0.8;
					this->status->moveY *= 0.8;
				}else if (status->attackType == 151 || status->attackType == -151){
					if (status->medusaOn){	//メドゥサ効果
						this->status->hitType = 87;
						this->status->jumpCount = 49;
					}else{
						this->status->hitType = 17;	//武器は当たり判定解除
					}
					this->status->count = 5;
				}else if ((status->attackType == 10 || status->attackType == 11 || status->attackType == 108 || status->attackType == -108 || status->attackType == 144 || status->attackType == -144 || status->attackType == -153) && status->hitDirec == status->direc){
					if (status->medusaOn){	//メドゥサ効果
						this->status->hitType = 87;
						this->status->jumpCount = 49;
					}else{
						this->status->hitType = 17;	//武器は当たり判定解除
					}
					this->status->count = 5;
				}else if (this->status->hitType != 26 && this->status->hitType != 53 && this->status->hitType != 56 && this->status->hitType != 78){
					this->status->hitType = 17;	//武器は当たり判定解除
					this->status->count = 5;
				}
			}
		}else if (this->status->weaponType == 1 && this->status->hitType == 62){
			this->status->hitType = 22;
			this->status->jumpStart = true;
			//順ヒット、基点は左端
			if ((status->x - status->gapX * 2.0 < xord + widthord * 2.0) && (status->x + (status->width - status->gapX) * 2.0 > xord) && widthord > 0){
				if (this->status->direc == 0) this->status->hitDirec = 0;
				else this->status->hitDirec = 1;
			//逆ヒット、基点は左端
			}else if ((status->x - status->gapX * 2.0 < xopp + widthopp * 2.0) && (status->x + (status->width - status->gapX) * 2.0 > xopp) && widthopp > 0){
				if (this->status->direc == 0) this->status->hitDirec = 1;
				else this->status->hitDirec = 0;
			}
			//投げ飛ばされダメージ計算
			this->status->damagePoint = (double)(this->status->aStatus + this->status->tStatusGet) * 0.5;
			this->status->damagePoint += 1;
			this->status->damagePoint = pow(this->status->damagePoint, 0.6 + (double)(attackBalance - 2) * 0.1) * 2.0 / pow(this->status->hStatus + 1, 0.3 + (double)(hardnessBalance - 2) * 0.05);
			if (this->status->damagePoint < 1.0) this->status->damagePoint = 1.0;
			//体力が０を下回ると気力を消費して復活
			if (!this->status->talkOn && (this->status->sStatus > 0 || this->status->eStatus > 0)){
				this->status->sStatus -= (int)(this->status->damagePoint);		//ダメージ
			}
			if (this->status->sStatus <= 0){
				int staminaMinus;
				int drainStamina;
				staminaMinus = -this->status->sStatus;
				if (staminaMinus == 0) staminaMinus = 1;
				if (this->status->eStatus - staminaMinus * 4 <= 0 && this->status->eStatus - staminaMinus * 2 > 0){
					this->status->sStatus = (this->status->eStatus / 2 - staminaMinus) / 2;
					drainStamina = (this->status->eStatus / 2 - staminaMinus) / 2;
					this->status->eStatus = 0;
				}else if (this->status->eStatus - staminaMinus * 4 > 0){
					this->status->sStatus = staminaMinus;
					this->status->eStatus -= staminaMinus * 4;
					drainStamina = staminaMinus;
				}else{
					this->status->sStatus = 0;
					this->status->eStatus = 0;
					drainStamina = this->status->eStatus / 4;
				}
				if (this->status->holdStatus && this->status->holdStatus->drainOn){
					this->status->holdStatus->eStatus += drainStamina;
					if (this->status->holdStatus->eStatus > this->status->holdStatus->eMStatus) this->status->holdStatus->eStatus = this->status->holdStatus->eMStatus;
				}
				if (this->status->holdStatus && this->status->sStatus == 0 && this->status->eStatus == 0){
					if (!duelOn){
						int exp;
						exp = this->status->pBaseStatus;
						exp += this->status->kBaseStatus;
						exp += this->status->wBaseStatus;
						exp += this->status->tBaseStatus;
						exp += this->status->aBaseStatus;
						exp += this->status->jBaseStatus;
						exp += this->status->gBaseStatus;
						exp += this->status->hBaseStatus;
						exp += this->status->eBaseStatus;
						exp += this->status->sBaseStatus;
						exp += 4;
						exp /= 10;
						if (this->status->party < 0 && this->status->holdStatus->party > 0){		//経験値上昇
							this->status->holdStatus->experience += exp;
							if (consistentDifficulty > difficulty) consistentDifficulty = difficulty;
							//ナッツシュート習得
							this->status->holdStatus->specialPoint[0] = 0;
							//ゼットシュート習得
							this->status->holdStatus->specialPoint[4] = 0;
						}
					}else{
						this->status->holdStatus->duelPoint += 10;
						this->status->holdStatus->duelGetPoint = 10;
						this->status->holdStatus->duelPointCount = 32;
					}
					if (this->status->holdStatus->specialMasterOn){		//必殺習得
						for (int i = 0;i < 144;i++){
							if (this->status->specialdefault[i] > 0 && this->status->holdStatus->specialdefault[i] == 0){
								if (!duelOn){
									this->status->holdStatus->special[i] = 1;
									this->status->holdStatus->specialdefault[i] = 1;
								}else{
									this->status->holdStatus->special[i] = 2;
									this->status->holdStatus->specialdefault[i] = 2;
								}
							}
						}
					}
				}
			}
		}
		return true;
	}else if (		//爆風処理
	(this->status->attackType == 198 || this->status->hitType == 58) && 
	this->status != status && 				//自分自身との当たり判定は除去
	!status->objectOn && 				//オブジェクトとの当たり判定は除去
	this->status->takeStatus != status && 	//自分が持ち上げている相手自身との当たり判定除去、馬乗り除く
	this->status->holdStatus != status && 	//自分を持ち上げていた相手自身との当たり判定除去
	(status->weaponType > 1 || (status->weaponType == 1 && status->hitType != 25 && status->hitType != 26 && 			//やられ点滅状態の相手には当たり判定なし
	status->hitType != 28 && status->hitType != 29 && status->hitType != 30 && status->hitType != 31)) && 			//起き上がり回転中は判定なし
	!status->battleOff && 			//非戦闘状態では当たり判定無し
	!status->coinOn && 			//コイン状態では当たり判定無し
	!status->loseOn && 			//やられ状態では当たり判定無し
	(this->status->hitType != 41 || (this->status->hitType == 41 && status->hitType != 41)) && 			//やられ状態では当たり判定無し
	!status->explosionOn && 			//爆発状態では当たり判定無し
	(this->status->weaponType > 11 || this->status->weaponType == 1 || (this->status->weaponType <= 11 && status->weaponType <= 11)) && 
	(status->weaponType == 1 || status->hitType != 12) && 		//持ち上げられている武器に判定は発生しない
	status->hitType != 17 && status->hitType != 18 && 	//落下中の武器に判定は発生しない
	(((status->x - status->gapX * 2.0 < xord + widthord * 2.0) && (status->x + (status->width - status->gapX) * 2.0 > xord) && widthord > 0)		//順ヒット、基点は左端
	 || ((status->x - status->gapX * 2.0 < xopp + widthopp * 2.0) && (status->x + (status->width - status->gapX) * 2.0 > xopp) && widthopp > 0))//逆ヒット、基点は左端
	)
	{
		//同じ判定領域からの連続ヒットを防ぐ
		vector<Status*>::iterator it = hitToStatus.begin();  // イテレータのインスタンス化
		while(it != hitToStatus.end())  // 末尾要素まで
		{
			if (*it == status) return false;
			++it;                 // イテレータを１つ進める
		}
		//順ヒット、基点は左端
		if ((status->x - status->gapX * 2.0 < xord + widthord * 2.0) && (status->x + (status->width - status->gapX) * 2.0 > xord) && widthord > 0){
			if (this->status->direc == 0) status->hitDirec = 1;
			else status->hitDirec = 0;
		//逆ヒット、基点は左端
		}else if ((status->x - status->gapX * 2.0 < xopp + widthopp * 2.0) && (status->x + (status->width - status->gapX) * 2.0 > xopp) && widthopp > 0){
			if (this->status->direc == 0) status->hitDirec = 0;
			else status->hitDirec = 1;
		}
		hitToStatus.push_back(status);
		BlastInit(status);	//爆風状態初期化
		return true;
	}else{
		return false;
	}
}

//当たり判定領域移動　キャラの動きに合わせる
bool HitSphere::Move(
	)
{
	if (this->status->attackType == 7 || this->status->attackType == 8 || this->status->attackType == 104 || this->status->attackType == -104){			//ジャイアントスイング判定
		if (status->count == 44 || status->count == 40 || status->count == 32 || status->count == 28 || status->count == 20 || status->count == 16 || status->count == 8 || status->count == 4){
			gapx += -1.0;
		}else if (status->count == 36 || status->count == 24 || status->count == 12){
			gapx += 1.0;
		}
		//左向きの場合
		if (status->direc == 0){
			xord = status->x - gapx * 2.0;
			xopp = status->x + (- gapx + widthord) * 2.0;
		//右向きの場合
		}else{
			xord = status->x + (16.0 + gapx - widthord) * 2.0;
			xopp = status->x + (16.0 + gapx - widthord - widthopp) * 2.0;
		}
		y = status->y + gapy * 2.0;
		z = status->z + gapz * 2.0;
	}else if (attackType == 167){			//真空斬り判定
		ats->State();
		gapx = ats->gapx + wes->gapx + wes->width;
		gapy = ats->gapy + wes->gapy;
		gapz = ats->gapz + wes->gapz;
		widthord = ats->widthord + wes->width;
		widthopp = ats->widthopp;
		depth = ats->depth + wes->depth;
		height = ats->height + wes->height;
		//左向きの場合
		if (direc == 0){
			xord -= (status->wStatus * 3.0 + status->eMStatus) / 20.0;
			xopp -= (status->wStatus * 3.0 + status->eMStatus) / 20.0;
		//右向きの場合
		}else{
			xord += (status->wStatus * 3.0 + status->eMStatus) / 20.0;
			xopp += (status->wStatus * 3.0 + status->eMStatus) / 20.0;
		}
	}else if (attackType == 188 && status->count > 0){			//回転突き判定
		ats->State();
		gapx = ats->gapx;
		gapy = ats->gapy;
		gapz = ats->gapz;
		widthord = ats->widthord;
		widthopp = ats->widthopp;
		depth = ats->depth;
		height = ats->height;
		//左向きの場合
		if (status->direc == 0){
			xord = status->x - gapx * 2.0;
			xopp = status->x + (- gapx + widthord) * 2.0;
		//右向きの場合
		}else if (status->weaponType > 1){
			xord = status->x + (status->width + gapx - widthord) * 2.0;
			xopp = status->x + (status->width + gapx - widthord - widthopp) * 2.0;
		}else {
			xord = status->x + (status->widthdefault + gapx - widthord) * 2.0;
			xopp = status->x + (status->widthdefault + gapx - widthord - widthopp) * 2.0;
		}
		y = status->y + gapy * 2.0;
		z = status->z + gapz * 2.0;
	}else{				//その他
		ats->State();
		gapx = ats->gapx + wes->gapx + wes->width;
		gapy = ats->gapy + wes->gapy;
		gapz = ats->gapz + wes->gapz;
		widthord = ats->widthord + wes->width;
		widthopp = ats->widthopp;
		depth = ats->depth + wes->depth;
		height = ats->height + wes->height;
		//左向きの場合
		if (status->direc == 0){
			xord = status->x - gapx * 2.0;
			xopp = status->x + (- gapx + widthord) * 2.0;
		//右向きの場合
		}else if (status->weaponType > 1){
			xord = status->x + (status->width - status->gapX + gapx - widthord) * 2.0;
			xopp = status->x + (status->width - status->gapX + gapx - widthord - widthopp) * 2.0;
		}else {
			xord = status->x + (status->widthdefault + gapx - widthord) * 2.0;
			xopp = status->x + (status->widthdefault + gapx - widthord - widthopp) * 2.0;
		}
		if (status->attackType == 123){	//ビッグバング
			//左向きの場合
			if (status->direc == 0){
				xord = 0.0;
				xopp = status->x + 16.0;
				widthord = (status->x + 16.0) / 2.0;
				widthopp = (-16.0 + status->topographyWidth * 16.0 - status->x) / 2.0;
			//右向きの場合
			}else{
				xord = status->x + 16.0;
				xopp = 0.0;
				widthord = (-16.0 + status->topographyWidth * 16.0 - status->x) / 2.0;
				widthopp = (status->x + 16.0) / 2.0;
			}
			gapz = -256.0;
			depth = status->topographyDepth * 4.0;
			height = 512.0;
		}else if (status->attackType == 139 || status->attackType == -139){	//オーラパンチ
			//左向きの場合
			if (status->direc == 0){
				xord = -status->outsideLeft * 16.0;
				xopp = status->x + 16.0;
				widthord = (status->x + status->outsideLeft * 16.0 + 16.0) / 2.0;
				widthopp = 8.0;
			//右向きの場合
			}else{
				xord = status->x + 16.0;
				xopp = status->x;
				widthord = (-16.0 + status->topographyWidth * 16.0 - status->x) / 2.0;
				widthopp = 8.0;
			}
			gapz = 4.0;
			depth = 12.0;
			height = 30.0;
		}
		y = status->y + gapy * 2.0;
		z = status->z + gapz * 2.0;
	}
	if (count > 0) count--;
//	test++;
}

//ダメージ計算
void HitSphere::Damage(
		Status *status		//相手の情報
	)
{
	if (this->status->attackType == 1){			//パンチ判定
		damagePoint = (double)(this->status->pStatus);
	}else if (this->status->attackType == 2 || this->status->attackType == 27){			//キック判定
		damagePoint = (double)(this->status->kStatus);
	}else if (this->status->attackType == 3){			//アッパー判定
		damagePoint = (double)(this->status->pStatus) * 1.5;
	}else if (this->status->attackType == 4){			//ハイキック判定
		damagePoint = (double)(this->status->kStatus) * 1.5;
	}else if (this->status->attackType == 5){			//持ち上げ叩き判定
		damagePoint = (double)(this->status->wStatus) * wes->weaponwPower;
	}else if (this->status->hitType == 13 || this->status->hitType == 10 || this->status->hitType == 20){			//持ち上げ投げ判定
		damagePoint = (double)(this->status->tStatusGet) * wes->weapontPower * 1.5;
	}else if (this->status->attackType == 7 || this->status->attackType == 8){			//ジャイアントスイング判定
		damagePoint = (double)(this->status->wStatus) * wes->weaponwPower * 0.7;
	}else if (this->status->hitType == 14){			//ジャイアントスイング投げ判定
		damagePoint = (double)(this->status->tStatusGet) * wes->weapontPower * 1.2;
	}else if (this->status->hitType == 15){			//持ち上げ投げ上げ判定
		damagePoint = (double)(this->status->tStatusGet) * wes->weapontPower * 1.5;
	}else if (this->status->hitType == 16){			//持ち上げ叩き付け判定
		damagePoint = (double)(this->status->wStatusGet) * wes->weapontPower * 1.5;
	}else if (this->status->attackType == 14){			//馬乗りパンチ判定
		damagePoint = (double)(this->status->pStatus) * 0.9;
	}else if (this->status->attackType == 15){			//きうきう判定
		damagePoint = (double)(this->status->wStatus) * 0.9;
	}else if (this->status->attackType == 16){			//馬乗りフィニッシュパンチ判定
		damagePoint = (double)(this->status->pStatus) * 1.2;
	}else if (this->status->attackType == 17){			//ストンピング判定
		damagePoint = (double)(this->status->kStatus) * 0.5 + (double)(this->status->jStatus) * 0.5;
	}else if (this->status->hitType == 19){			//攻撃され飛ばされ判定
		damagePoint = (double)(this->status->damagePoint) * wes->weapontPower * 1.5;
	}else if (this->status->attackType == 18){			//フィニッシュ突き刺し判定
		damagePoint = (double)(this->status->wStatus) * wes->weaponwPower * 1.5;
	}else if (this->status->attackType == 19 || this->status->attackType == 20){			//大八車暴走判定
		damagePoint = this->status->carryWeightGet;
	}else if (this->status->attackType == 24){			//メリケンパンチ判定
		damagePoint = ((double)(this->status->pStatus) * 0.8 + (double)(this->status->wStatus) * 0.2) * wes->weaponwPower;
	}else if (this->status->attackType == 25){			//メリケンアッパー判定
		damagePoint = ((double)(this->status->pStatus) * 0.8 + (double)(this->status->wStatus) * 0.2) * wes->weaponwPower * 1.5;
	}else if (this->status->attackType == 28){			//背負い投げ判定
		damagePoint = (double)(this->status->wStatus * 0.2 + this->status->tStatus * 0.8) * wes->weapontPower;
	}else if (this->status->attackType == -28){			//背負い投げ判定
		damagePoint = (double)(this->status->wStatus * 0.2 + this->status->tStatus * 0.8) * 1.5;
	}else if (this->status->attackType == 31){			//魔神パンチ判定
		damagePoint = (double)(this->status->pStatus) * 1.5;
	}else if (this->status->attackType == -31){			//メリケン魔神パンチ判定
		damagePoint = ((double)(this->status->pStatus) * 1.2 + (double)(this->status->wStatus) * 0.3) * wes->weaponwPower;
	}else if (this->status->attackType == 32 || this->status->attackType == 33 || this->status->attackType == 34){			//スライディングエルボー判定
		damagePoint = (double)(this->status->pStatus) * 0.5 + (double)(this->status->aStatus) * 0.5;
	}else if (this->status->hitType == 62){			//よろめき飛ばし判定
		damagePoint = (double)(this->status->aStatus * 0.5 + this->status->tStatusGet * 0.5) * wes->weapontPower;
	}else if (this->status->hitType == 70 || this->status->hitType == 72){			//砲台山形飛ばされ判定
		damagePoint = 70.0 + (int)(rand() * 40 / (1.0 + RAND_MAX));
	}else if (this->status->explosionOn){			//爆発判定
		damagePoint = (double)(this->status->tStatusGet) * 1.0 + 64.0;
		if (this->status->bomberOnGet) damagePoint *= 1.5;
	}else if (this->status->attackType == 100){			//マッハパンチ判定
		damagePoint = (double)(this->status->pStatus) * 0.6;
	}else if (this->status->attackType == -100){			//メリケンマッハパンチ判定
		damagePoint = ((double)(this->status->pStatus) * 0.8 + (double)(this->status->wStatus) * 0.2) * wes->weaponwPower * 0.6;
	}else if (this->status->attackType == 101){			//マッハキック判定
		damagePoint = (double)(this->status->kStatus) * 0.6;
	}else if (this->status->attackType == 102){			//マッハ叩き判定
		damagePoint = (double)(this->status->wStatus) * wes->weaponwPower * 0.5;
	}else if (this->status->attackType == 103){			//マッハきうきう判定
		damagePoint = (double)(this->status->wStatus) * 0.9 * 0.6;
	}else if (this->status->attackType == 104 || this->status->attackType == -104){			//マッハスイング判定
		damagePoint = (double)(this->status->wStatus) * wes->weaponwPower * 0.7 * 0.6;
	}else if (this->status->attackType == 105){			//マッハふみふみ判定
		damagePoint = ((double)(this->status->kStatus) * 0.5 + (double)(this->status->jStatus) * 0.5) * 0.8;
	}else if (this->status->attackType == 106){			//すくりゅう判定
		damagePoint = (double)(this->status->hStatus) * 1.0 + (double)(this->status->jStatus) * 0.5;
	}else if (this->status->attackType == 107){			//ニトロアタック判定
		damagePoint = (double)(this->status->aStatus) * 1.2 + (double)(this->status->gStatus) * 0.5;
	}else if ((this->status->attackType == 108 || this->status->attackType == -108) && this->status->count > 18){			//ハイパーガード判定
		damagePoint = (double)(this->status->gStatus) * 0.6;
	}else if ((this->status->attackType == 108 || this->status->attackType == -108) && this->status->count <= 18){			//ハイパーガード判定
		damagePoint = 0.0;
	}else if (this->status->attackType == 109){			//旋風脚判定
		damagePoint = (double)(this->status->kStatus) * 1.2 + (double)(this->status->jStatus) * 0.6;
	}else if (this->status->hitType == 24 && this->status->weaponType > 1){			//ワープシュート判定
		damagePoint = (double)(this->status->tStatusGet) * wes->weapontPower * 2.4;
//	}else if (this->status->attackType == 111 && this->status->count > 12 && this->status->count <= 24){			//人間ドリル判定
//		damagePoint = (double)(this->status->pStatus) * 0.6 + (double)(this->status->kStatus) * 0.6 + (double)(this->status->gStatus) * 0.7;
	}else if (this->status->attackType == 111){			//人間ドリル判定
		damagePoint = (double)(this->status->pStatus) * 0.2 + (double)(this->status->kStatus) * 0.2 + (double)(this->status->gStatus) * 0.2;
	}else if (this->status->attackType == 112){			//人間ヘリ判定
		damagePoint = (double)(this->status->pStatus) * 0.8 + (double)(this->status->gStatus) * 0.8;
	}else if (this->status->hitType == 44){			//人間魚雷判定
		damagePoint = (double)(this->status->tStatusGet) * wes->weapontPower * 2.4;
	}else if (this->status->attackType == 114){			//自分魚雷判定
		damagePoint = (double)(this->status->pStatus) * 0.8 + (double)(this->status->hStatus) * 0.8;
	}else if (this->status->attackType == -114){			//ダブル魚雷判定
		damagePoint = (double)(this->status->pStatus) * 0.8 + (double)(this->status->tStatus) * 0.8 + (double)(this->status->hStatus) * 0.8;
		if (this->status->takeStatus) damagePoint += (double)(this->status->takeStatus->hStatus) * 0.8;
	}else if (this->status->attackType == 115){			//マッハパンチⅡ判定
		if (this->status->count > 8) damagePoint = (double)(this->status->pStatus) * 0.6;
		else damagePoint = (double)(this->status->pStatus);
	}else if (this->status->attackType == -115){			//メリケンマッハパンチⅡ判定
		if (this->status->count > 8) damagePoint = ((double)(this->status->pStatus) * 0.8 + (double)(this->status->wStatus) * 0.2) * wes->weaponwPower * 0.6;
		else damagePoint = ((double)(this->status->pStatus) * 0.8 + (double)(this->status->wStatus) * 0.2) * wes->weaponwPower;
	}else if (this->status->attackType == 116){			//マッハキックⅡ判定
		if (this->status->count > 8) damagePoint = (double)(this->status->kStatus) * 0.6;
		else damagePoint = (double)(this->status->kStatus);
	}else if (this->status->attackType == 117){			//すくりゅうⅡ判定
		damagePoint = (double)(this->status->hStatus) * 0.8 + (double)(this->status->jStatus) * 0.2;
	}else if (this->status->attackType == 118){			//張り手スペシャル判定
		damagePoint = (double)(this->status->pStatus) * 0.3 + (double)(this->status->sStatus) * 0.1;
	}else if (this->status->attackType == 119){			//ドススペシャル判定
		damagePoint = (double)(this->status->wStatus) * wes->weaponwPower * 0.6;
	}else if (this->status->attackType == 120){			//頭突きスペシャル判定
		damagePoint = (double)(this->status->hStatus) * 1.4 + (double)(this->status->gStatus) * 0.7;
	}else if (this->status->attackType == 121){			//あんまスペシャル判定
		damagePoint = (double)(this->status->kStatus) * 0.3;
	}else if (this->status->attackType == 123){			//ビッグバング判定
		damagePoint = (double)(this->status->eMStatus) * 3.6 - (double)(this->status->eStatus) * 2.4;
		if (damagePoint <= 0.0) damagePoint = 1.0;
	}else if (this->status->hitType == 41){			//山田の術判定
		damagePoint = ((double)(this->status->wStatusGet) * 0.3 + (double)(this->status->tStatusGet) * 0.3 + (double)(this->status->eMStatus) * 0.2) * wes->weapontPower * 1.8;
	}else if (this->status->attackType == 125){			//スピンアタック判定
		damagePoint = (double)(this->status->pStatus) * 0.7 + (double)(this->status->hStatus) * 0.5;
	}else if (this->status->attackType == 126){			//爆裂キック判定
		damagePoint = (double)(this->status->kStatus) * 1.4 + (double)(this->status->jStatus) * 0.5;
	}else if (this->status->attackType == 127){			//爆弾パンチ判定
		damagePoint = (double)(this->status->pStatus) * 1.4 + (double)(this->status->jStatus) * 0.5;
	}else if (this->status->attackType == -127){			//メリケン爆弾パンチ判定
		damagePoint = ((double)(this->status->pStatus) * 1.1 + (double)(this->status->wStatus) * 0.3 + (double)(this->status->jStatus) * 0.5) * wes->weapontPower * 0.8;
	}else if (this->status->attackType == 128){			//ダブルチョップ判定
		damagePoint = (double)(this->status->pStatus) * 1.0 + (double)(this->status->wStatus) * 0.7;
	}else if (this->status->attackType == 129){			//爆魔脚判定
		damagePoint = (double)(this->status->kStatus) * 1.2 + (double)(this->status->jStatus) * 0.7;
	}else if (this->status->attackType == 130){			//天殺拳判定
		damagePoint = (double)(this->status->pStatus) * 1.2 + (double)(this->status->jStatus) * 0.7;
	}else if (this->status->attackType == -130){			//メリケン天殺拳判定
		damagePoint = ((double)(this->status->pStatus) * 0.9 + (double)(this->status->wStatus) * 0.2 + (double)(this->status->jStatus) * 0.6) * wes->weapontPower * 0.8;
	}else if (this->status->hitType == 26 && this->status->weaponType > 1){			//デビルチェーン判定
		damagePoint = (double)(this->status->tStatusGet) * wes->weapontPower * 2.0;
	}else if (this->status->attackType == 131){			//五代スペシャル判定
		damagePoint = ((double)(this->status->wStatus) * 1.2 + (double)(this->status->aStatus) * 0.3) * wes->weaponwPower;
	}else if (this->status->attackType == 132){			//ヘッドボム判定
		damagePoint = (double)(this->status->hStatus) * 1.4 + (double)(this->status->gStatus) * 0.8;
	}else if (this->status->attackType == 133){			//大車輪投げ判定
		damagePoint = (double)(this->status->wStatus) * wes->weaponwPower * 0.8;
	}else if (this->status->attackType == -133){			//大車輪投げ判定
		damagePoint = (double)(this->status->wStatus) * 1.0 + (double)(this->status->tStatus) * 1.2;
	}else if (this->status->attackType == 134){			//マッハチョップ判定
		damagePoint = (double)(this->status->pStatus) * 0.4 + (double)(this->status->wStatus) * 0.2;
	}else if (this->status->attackType == 136){			//ためパンチ判定
		damagePoint = (double)(this->status->specialPower);
	}else if (this->status->attackType == -136){			//メリケンためパンチ判定
		damagePoint = (double)(this->status->specialPower * 0.9) * wes->weapontPower * 0.8;
	}else if (this->status->hitType == 23 && this->status->weaponType > 1){			//ブーメラン投げ判定
		damagePoint = (double)(this->status->tStatusGet) * wes->weapontPower * 2.2;
	}else if (this->status->attackType == 138){			//自分手裏剣判定
		damagePoint = (double)(this->status->pStatus) * 0.7 + (double)(this->status->kStatus) * 0.7;
	}else if (this->status->attackType == 139){			//オーラパンチ判定
		damagePoint = (double)(this->status->specialPower);
	}else if (this->status->attackType == -139){			//メリケンオーラパンチ判定
		damagePoint = (double)(this->status->specialPower * 0.9) * wes->weapontPower * 0.8;
	}else if (this->status->attackType == 140){			//前田の飛び蹴り判定
		damagePoint = (double)(this->status->kStatus) * 1.3 + (double)(this->status->jStatus) * 0.6;
	}else if (this->status->attackType == 141){			//ドスクラッシュ判定
		damagePoint = (double)(this->status->wStatus) * wes->weaponwPower * 0.7;
	}else if (this->status->attackType == 142){			//気合打判定
		damagePoint = ((double)(this->status->wStatus) + (double)(this->status->eMStatus) / 2.0) * wes->weaponwPower * 1.2;
	}else if (this->status->hitType == 34){			//窒息飛ばし判定
		damagePoint = (double)(this->status->tStatusGet) * wes->weapontPower * 1.5;
	}else if (this->status->attackType == 145){			//加速落とし判定
		damagePoint = ((double)(this->status->wStatus) * 2.0) * this->status->moveZMax / 7.0;
	}else if (this->status->attackType == 146){			//のーてんチョップ判定
		damagePoint = (double)(this->status->pStatus) * 0.9 + (double)(this->status->wStatus) * 0.6;
	}else if (this->status->attackType == 147){			//ジャンプエルボー判定
		damagePoint = (double)(this->status->pStatus) * 1.2 + (double)(this->status->sMStatus / 2) * 0.5;
	}else if (this->status->attackType == 148){			//ジャンプギロチン判定
		damagePoint = (double)(this->status->kStatus) * 1.2 + (double)(this->status->sMStatus / 2) * 0.5;
	}else if (this->status->attackType == 149){			//トルネドアタック判定
		damagePoint = (double)(this->status->kStatus) * 0.5 + (double)(this->status->hStatus) * 1.2;
	}else if (this->status->attackType == 150){			//ハイスピンキック判定
		damagePoint = (double)(this->status->kStatus) * 1.2 + (double)(this->status->hStatus) * 0.5;
	}else if (this->status->attackType == 152){			//ダブルラリアット判定
		damagePoint = (double)(this->status->pStatus) * 1.8;
	}else if (this->status->attackType == 153){			//スクリューパイル判定
		damagePoint = (double)(this->status->wStatus) * 1.2 + (double)(this->status->jStatus) * 1.0;
	}else if (this->status->attackType == 154){			//ジャンプアッパー判定
		damagePoint = (double)(this->status->pStatus) * 1.5;
	}else if (this->status->attackType == -154){			//メリケンジャンプアッパー判定
		damagePoint = ((double)(this->status->pStatus) * 0.8 + (double)(this->status->wStatus) * 0.2) * wes->weaponwPower * 1.4 * 0.8;
	}else if (this->status->attackType == 155){			//燕返し判定
		damagePoint = (double)(this->status->kStatus) * 1.0;
	}else if (this->status->attackType == 156){			//トルネードキック判定
		damagePoint = (double)(this->status->kStatus) * 1.2 + (double)(this->status->aStatus) * 0.5;
	}else if (this->status->attackType == 157){			//ドリルアタック判定
		damagePoint = (double)(this->status->hStatus) * 1.2 + (double)(this->status->gStatus) * 0.5;
	}else if (this->status->attackType == 158){			//必殺ドリブル判定
		damagePoint = ((double)(this->status->wStatus) * 0.5 + (double)(this->status->gStatus) * 0.5) * wes->weaponwPower * 0.4;
	}else if (this->status->attackType == 159){			//トリプルアクセル判定
		damagePoint = (double)(this->status->pStatus) * 0.5 + (double)(this->status->kStatus) * 0.5 + (double)(this->status->eMStatus) * 0.25;
	}else if (this->status->attackType == 160){			//トルネードパンチ判定
		damagePoint = (double)(this->status->pStatus) * 0.9 + (double)(this->status->gStatus) * 0.6;
	}else if (this->status->attackType == -160){			//メリケントルネードパンチ判定
		damagePoint = ((double)(this->status->pStatus) * 0.7 + (double)(this->status->wStatus) * 0.1 + (double)(this->status->gStatus) * 0.5) * wes->weapontPower * 0.8;
	}else if (this->status->hitType == 51){			//メガドライブ判定
		damagePoint = ((double)(this->status->kStatusGet) * 1.0 + (double)(this->status->tStatusGet) * 0.5 + (double)(this->status->sMStatusGet) * 0.4) * wes->weapontPower;
	}else if (this->status->hitType == 27 && this->status->weaponType > 1){			//土佐がつを判定
		damagePoint = ((double)(this->status->kStatusGet) * 1.2 + (double)(this->status->tStatusGet) * 1.4) * wes->weapontPower;
	}else if (this->status->hitType == 29 && this->status->weaponType > 1){			//忍者シュート判定
		damagePoint = ((double)(this->status->kStatusGet) * 1.2 + (double)(this->status->tStatusGet) * 1.2) * wes->weapontPower;
	}else if (this->status->hitType == 39 && this->status->weaponType > 1){			//バナナワニ判定
		damagePoint = ((double)(this->status->kStatusGet) * 1.0 + (double)(this->status->tStatusGet) * 1.6) * wes->weapontPower;
	}else if (this->status->attackType == 165){			//飛翔斬り判定
		damagePoint = (double)(this->status->wStatus * 1.2 + this->status->eStatus * 0.3) * wes->weaponwPower;
	}else if (this->status->hitType == 50){			//ブレードシュート判定
		damagePoint = (double)(this->status->tStatusGet * 0.8 + this->status->wStatusGet * 0.2) * wes->weapontPower * 2.3;
	}else if (attackType == 167){			//真空斬り判定
		damagePoint = ((double)(this->status->wStatus) * 0.7 + (double)(this->status->eMStatus) * 0.5) * wes->weaponwPower * 0.4;
	}else if (this->status->attackType == 168){			//Ｊ・スルー判定
		damagePoint = (double)(this->status->aStatus) * 0.6 + (double)(this->status->tStatus) * 1.1;
	}else if (this->status->hitType == 43){			//Ｊ・スルー判定
		damagePoint = ((double)(this->status->aStatusGet) * 0.5 + (double)(this->status->tStatusGet) * 1.0) * wes->weapontPower;
	}else if (this->status->attackType == 169){			//地獄車判定
		damagePoint = (double)(this->status->aStatus) * 0.6 + (double)(this->status->gStatus) * 0.6;
	}else if (this->status->hitType == 45){			//地獄車判定
		damagePoint = ((double)(this->status->tStatusGet) * 0.5 + (double)(this->status->aStatusGet) * 0.5 + (double)(this->status->gStatusGet) * 0.5) * wes->weapontPower;
	}else if (this->status->attackType == 170){			//回転アタック判定
		damagePoint = (double)(this->status->eStatus) * 0.3 + (double)(this->status->sStatus) * 0.3 + (double)(this->status->eMStatus) * 0.3 + (double)(this->status->sMStatus) * 0.3;
	}else if (this->status->attackType == 171){			//すーぱーげんこつ判定
		if (this->status->count > 26 || this->status->count <= 16) damagePoint = (double)(this->status->pStatus) * 0.4;
		else damagePoint = (double)(this->status->pStatus);
	}else if (this->status->attackType == -171){			//メリケンすーぱーげんこつ判定
		if (this->status->count > 66 || (this->status->count <= 56 && this->status->count > 46) || this->status->count <= 16) damagePoint = ((double)(this->status->pStatus) * 0.7 + (double)(this->status->wStatus) * 0.2) * wes->weaponwPower * 0.4 * 0.8;
		else if ((this->status->count <= 66 && this->status->count > 56) || (this->status->count <= 46 && this->status->count > 26)) damagePoint = (double)(this->status->pStatus) * 0.4;
		else damagePoint = ((double)(this->status->pStatus) * 0.7 + (double)(this->status->wStatus) * 0.2) * wes->weaponwPower * 0.8;
	}else if (this->status->attackType == 172){			//分銅ＳＰ判定
		damagePoint = (double)(this->status->wStatus) * wes->weaponwPower * 0.6;
	}else if (this->status->attackType == 173){			//大車輪判定
		damagePoint = (double)(this->status->pStatus) * 0.6 + (double)(this->status->hStatus) * 0.6;
	}else if (this->status->attackType == 174){			//ＮＹキック判定
		damagePoint = (double)(this->status->pStatus) * 0.9 + (double)(this->status->kStatus) * 0.7;
	}else if (this->status->attackType == 175){			//とびうおＳＰ判定
		damagePoint = (double)(this->status->pStatus) * 1.2 + (double)(this->status->jStatus) * 0.3;
	}else if (this->status->attackType == 177){			//気功波判定
		damagePoint = (double)(this->status->eStatus) * 0.6 + (double)(this->status->eMStatus) * 0.5;
	}else if (this->status->attackType == 178){			//ラリアット判定
		damagePoint = (double)(this->status->pStatus) * 1.6;
	}else if (this->status->attackType == 179){			//Ｆ・シュタイナー判定
		damagePoint = (double)(this->status->kStatus) * 0.8 + (double)(this->status->tStatus) * 0.9;
	}else if (this->status->hitType == 36){			//Ｆ・シュタイナー判定
		damagePoint = ((double)(this->status->kStatusGet) * 0.7 + (double)(this->status->tStatusGet) * 0.8) * wes->weapontPower;
	}else if (this->status->attackType == 180){			//鎖スクリュー判定
		damagePoint = ((double)(this->status->wStatus) * 1.0 + (double)(this->status->hStatus) * 0.6) * wes->weaponwPower;
	}else if (this->status->attackType == 181){			//眉間突き判定
		damagePoint = (double)(this->status->pStatus) * 0.5 + (double)(this->status->wStatus) * 0.2;
	}else if (this->status->attackType == 182){			//ヒートタックル判定
		damagePoint = (double)(this->status->pStatus) * 1.0 + (double)(this->status->eStatus) * 0.2 + (double)(this->status->eMStatus) * 0.3;
	}else if (this->status->hitType == 28 && this->status->weaponType > 1){			//ジャイアント判定
		damagePoint = ((double)(this->status->tStatusGet) * 1.8 + (double)(this->status->eMStatusGet) * 0.4) * wes->weapontPower;
	}else if (this->status->attackType == 184){			//メテオアッパー判定
		damagePoint = (double)(this->status->hStatus) * 1.0 + (double)(this->status->eStatus) * 0.2 + (double)(this->status->eMStatus) * 0.3;
	}else if (this->status->attackType == 185){			//ちゃぶ台返し判定
		damagePoint = (double)(this->status->pStatus) * 0.3 + (double)(this->status->tStatus) * 1.5;
	}else if (this->status->hitType == 38){			//ちゃぶ台返し判定
		damagePoint = ((double)(this->status->pStatusGet) * 0.2 + (double)(this->status->tStatusGet) * 1.3) * wes->weapontPower;
	}else if (this->status->attackType == 186){			//ハワイＳＰ判定
		damagePoint = (double)(this->status->kStatus) * 1.0 + (double)(this->status->gStatus) * 0.7;
	}else if (this->status->attackType == 187){			//竹槍突き判定
		damagePoint = (double)(this->status->wStatus) * wes->weaponwPower * 1.4;
	}else if (this->status->attackType == 188){			//回転突き判定
		damagePoint = ((double)(this->status->wStatus) * 0.7 + (double)(this->status->hStatus) * 0.3) * wes->weaponwPower * 1.6;
	}else if (this->status->hitType == 46){			//ぶよぶよシュート判定
		damagePoint = ((double)(this->status->tStatusGet) * 0.8 + (double)(this->status->sMStatusGet) * 0.1) * wes->weapontPower * 2.4;
	}else if (this->status->hitType == 47){			//かっくんシュート判定
		damagePoint = ((double)(this->status->tStatusGet) * 0.8 + (double)(this->status->gStatusGet) * 0.1) * wes->weapontPower * 2.2;
	}else if (this->status->hitType == 42){			//圧縮投げ判定
		damagePoint = (double)(this->status->tStatusGet) * wes->weapontPower * 2.6;
	}else if (this->status->hitType == 49){			//百舌落とし判定
		damagePoint = ((double)(this->status->tStatusGet) * 1.2 + (double)(this->status->eMStatusGet) * 0.5) * wes->weapontPower;
	}else if (this->status->attackType == 193){			//アトミック落とし判定
//	char chaa[200];
//	char chaaa[200];
//	sprintf(chaaa, "枠　%d", 46);
//	sprintf(chaa, "手前　%fd", this->status->moveZMax);
//	MessageBox(NULL,chaa,chaaa,MB_OK);
		damagePoint = ((double)(this->status->kStatus) * 0.7 + (double)(this->status->gStatus) * 1.0) * this->status->moveZMax / 8.0;
	}else if (this->status->attackType == 194){			//人間スタンプ判定
		damagePoint = ((double)(this->status->wStatus) * 0.7 + (double)(this->status->sMStatus) * 0.5) * this->status->moveZMax / 8.0;
	}else if (this->status->attackType == 195){			//スライディング判定
		damagePoint = (double)(this->status->kStatus) * 1.5;
	}else if (this->status->hitType == 53){			//貫通シュート判定
		damagePoint = (double)(this->status->tStatusGet) * wes->weapontPower * 2.0;
	}else if (this->status->hitType == 52){			//ほえほえシュート判定
		damagePoint = ((double)(this->status->tStatusGet) * 0.8 + (double)(this->status->wStatusGet) * 0.2) * wes->weapontPower * 2.8;
	}else if (this->status->attackType == 198){			//ハリケーン判定
		damagePoint = (double)(this->status->gStatus) * 0.8 + (double)(this->status->eMStatus) * 0.4;
	}else if (this->status->hitType == 54){			//雷撃カーブ判定
		damagePoint = ((double)(this->status->tStatusGet) * 0.8 + (double)(this->status->pStatusGet) * 0.2) * wes->weapontPower * 2.1;
	}else if (this->status->attackType == 200){			//ファンキーキック判定
		if (this->status->count > 50) damagePoint = (double)(this->status->kStatus) * 1.2;
		else damagePoint = (double)(this->status->kStatus) * 1.6 + (double)(this->status->eMStatus) * 0.3;
	}else if (this->status->attackType == 201){			//忍打判定
		damagePoint = ((double)(this->status->wStatus) * 1.0 + (double)(this->status->aStatus) * 0.7) * wes->weaponwPower;
	}else if (this->status->hitType == 79){			//モンゴルシュート判定
		damagePoint = ((double)(this->status->kStatusGet) * 1.3 + (double)(this->status->tStatusGet) * 1.3) * wes->weapontPower;
	}else if (this->status->hitType == 80){			//カナリアシュート判定
		damagePoint = ((double)(this->status->kStatusGet) * 1.0 + (double)(this->status->tStatusGet) * 0.7 + (double)(this->status->hStatusGet) * 0.8) * wes->weapontPower;
	}else if (this->status->hitType == 81){			//ピラニアシュート判定
		damagePoint = ((double)(this->status->kStatusGet) * 0.9 + (double)(this->status->tStatusGet) * 0.9 + (double)(this->status->wStatusGet) * 0.8) * wes->weapontPower;
	}else if (this->status->hitType == 82){			//オーソレシュート判定
		damagePoint = ((double)(this->status->kStatusGet) * 0.8 + (double)(this->status->tStatusGet) * 0.8 + (double)(this->status->jStatusGet) * 0.9) * wes->weapontPower;
	}else if (this->status->attackType == 206){			//巧打判定
		damagePoint = (double)(this->status->wStatus) * 1.5 * wes->weaponwPower;
	}else if (this->status->hitType == 84){			//ホップ判定
		damagePoint = (double)(this->status->tStatusGet) * wes->weapontPower * 2.2;
	}else if (this->status->hitType == 55){			//ナッツシュート判定
		damagePoint = ((double)(this->status->tStatusGet) * 0.8 + (double)(this->status->jStatusGet) * 0.2) * wes->weapontPower * 2.4;
	}else if (this->status->hitType == 56){			//アッパーシュート判定
		damagePoint = ((double)(this->status->tStatusGet) * 0.8 + (double)(this->status->aStatusGet) * 0.2) * wes->weapontPower * 2.2;
	}else if (this->status->hitType == 58){			//爆風シュート判定
		damagePoint = ((double)(this->status->tStatusGet) * 0.8 + (double)(this->status->eMStatusGet) * 0.1) * wes->weapontPower * 2.4;
	}else if (this->status->hitType == 59){			//真空シュート判定
		damagePoint = ((double)(this->status->tStatusGet) * 0.8 + (double)(this->status->pStatusGet) * 0.2) * wes->weapontPower * 2.2;
	}else if (this->status->hitType == 60){			//ゼットシュート判定
		damagePoint = ((double)(this->status->tStatusGet) * 0.8 + (double)(this->status->hStatusGet) * 0.2) * wes->weapontPower * 2.4;
	}else if (this->status->hitType == 66){			//山田のシュート判定
		damagePoint = ((double)(this->status->tStatusGet) * 0.2 + (double)(this->status->eMStatusGet) * 0.4) * wes->weapontPower * 2.2;
	}else if (this->status->hitType == 68){			//山田のシュート飛ばされ判定
		damagePoint = (double)(this->status->eMStatusGet) * wes->weapontPower * 0.2;
	}else if (this->status->hitType == 73){			//気合球判定
		damagePoint = ((double)(this->status->tStatusGet) * 0.6 + (double)(this->status->eMStatusGet) * 0.2) * wes->weapontPower * 2.6;
	}else if (this->status->hitType == 74){			//ばく転首投げ判定
		damagePoint = ((double)(this->status->tStatusGet) * 0.5 + (double)(this->status->kStatusGet) * 0.5) * wes->weapontPower * 1.5;
	}else if (this->status->attackType == 252){			//首掴み落とし判定
		damagePoint = (double)(this->status->wStatus) * 1.0 + (double)(this->status->aStatus) * 0.8;
	}else if (this->status->hitType == 77){			//超速球判定
		damagePoint = (double)(this->status->tStatusGet) * wes->weapontPower * 1.8;
	}else if (this->status->hitType == 78){			//串刺しシュート判定
		damagePoint = ((double)(this->status->tStatusGet) * 0.8 + (double)(this->status->gStatusGet) * 0.2) * wes->weapontPower * 2.0;
	}else if (this->status->attackType == 255){			//強打判定
		damagePoint = ((double)(this->status->wStatus) + (double)(this->status->tStatus)) * wes->weaponwPower;
	}else if (this->status->attackType == 256){			//グライドチョップ判定
		damagePoint = (double)(this->status->pStatus) * 1.1 + (double)(this->status->wStatus) * 0.8;
	}else if (this->status->attackType == -257){			//背負いスペシャル判定
		damagePoint = (double)(this->status->wStatus * 0.1 + this->status->tStatus * 0.4) * 1.0;
	}else if (this->status->hitType == 83){			//背負いスペシャル投げられ判定
		damagePoint = ((double)(this->status->wStatusGet) * 0.2 + (double)(this->status->tStatusGet) * 0.8) * wes->weapontPower * 1.5;
	}else if (this->status->attackType == 208){			//音速投げ判定
		damagePoint = (double)(this->status->tStatus) * 0.8 + (double)(this->status->gStatus) * 0.6;
	}else if (this->status->attackType == 209){			//ボディプレス判定
		damagePoint = (double)(this->status->hStatus) * 1.7;
	}else{
		damagePoint = 0.0;
	}
	damagePoint += 1;
	if ((this->status->firepowerOn && this->status->eStatus <= this->status->eMStatus / 2 && this->status->sStatus <= this->status->sMStatus / 4) || (this->status->holdStatus && this->status->holdStatus->firepowerOn && this->status->holdStatus->eStatus <= this->status->holdStatus->eMStatus / 2 && this->status->holdStatus->sStatus <= this->status->holdStatus->sMStatus / 4)) damagePoint *= 2.0;	//火事場攻撃上昇
	if (this->status->counterOn) damagePoint /= 2;
	//ダッシュ状態
	if (this->status->movestate == 2){
		damagePoint = damagePoint * (1.5 + (double)(this->status->aStatus / 100.0));
	//ジャンプ状態
	}else if (this->status->movestate == 3 || this->status->movestate == 5){
		damagePoint = damagePoint * (1.3 + (double)(this->status->jStatus / 100.0));
	//ダッシュジャンプ状態
	}else if (this->status->movestate == 4 || this->status->movestate == 6){
		damagePoint = damagePoint * (1.8 + (double)(this->status->jStatus / 100.0) + (double)(this->status->aStatus / 100.0));
	//ダッシュ投げられ状態
	}else if (this->status->movestateGet == 2){
		damagePoint = damagePoint * (1.5 + (double)(this->status->aStatusGet / 100.0));
	//ジャンプ投げられ状態
	}else if (this->status->movestateGet == 3 || this->status->movestateGet == 5){
		damagePoint = damagePoint * (1.3 + (double)(this->status->jStatusGet / 100.0));
	//ダッシュ投げられジャンプ状態
	}else if (this->status->movestateGet == 4 || this->status->movestateGet == 6){
		damagePoint = damagePoint * (1.8 + (double)(this->status->jStatusGet / 100.0) + (double)(this->status->aStatusGet / 100.0));
	}
	if (status->firepowerOn && status->eStatus <= status->eMStatus / 2 && status->sStatus <= status->sMStatus / 4) damagePoint *= 0.5;	//火事場防御上昇
	if (this->status->criticalHit) damagePoint *= 1.5;
	if ((status->hitType == 11 || status->hitType == 10) && this->status->attackType != 14 && this->status->attackType != 15 && this->status->attackType != 16 && this->status->attackType != 17 && this->status->attackType != 103 && this->status->attackType != 105 && this->status->attackType != 121) damagePoint /= 2.0 + (double)(status->gStatus) * 0.02;
	if (status->takeType == 33 || status->takeType == 35) damagePoint /= 2.0;
	if (this->status->attackType == 31 || this->status->attackType == 123) damagePoint = pow(damagePoint, 0.7 + (double)(attackBalance - 2) * 0.1) * 2.0 / pow(status->hStatus + 1, 0.4 + (double)(hardnessBalance - 2) * 0.05);	//投げ以外の貫通ダメージ
	else if (this->status->attackType == -28 || this->status->attackType == 112 || this->status->attackType == -133 || this->status->attackType == 145 || this->status->attackType == 153 || this->status->attackType == 193 || this->status->attackType == 194 || this->status->attackType == 208 || this->status->attackType == 252 || this->status->attackType == -257) damagePoint = pow(damagePoint, 0.7 + (double)(attackBalance - 2) * 0.1) * 2.0 / pow(status->gStatus + 1, 0.4 + (double)(hardnessBalance - 2) * 0.05);	//投げダメージ
	else if (this->status->attackType == 181) damagePoint = pow(damagePoint, 0.6 + (double)(attackBalance - 2) * 0.1) * 2.0 / pow(status->hStatus + 1, 0.3 + (double)(hardnessBalance - 2) * 0.05);
	else if (this->status->explosionOn) damagePoint = pow(damagePoint, 0.6 + (double)(attackBalance - 2) * 0.1) * 2.0 / pow(status->hStatus + 1, 0.2 + (double)(hardnessBalance - 2) * 0.05);
	else if (this->status->moveObject == 2) damagePoint = 12.0 + (int)(rand() * 8 / (1.0 + RAND_MAX));
//	else damagePoint = pow(damagePoint, 0.6) / pow(status->hStatus + 1, 0.3);
	else damagePoint = pow(damagePoint, 0.6 + (double)(attackBalance - 2) * 0.1) * 2.0 / pow(status->hStatus + 1, 0.45 + (double)(hardnessBalance - 2) * 0.05);
	if (this->status->hitType == 64 || this->status->hitType == 65){			//電気吹っ飛び判定
		damagePoint = 1.0 + (int)(rand() * 4 / (1.0 + RAND_MAX));
	}
	if (damagePoint < 1.0) damagePoint = 1.0;
	bool goddess = false;
	if (status->goddessOn){	//女神効果
		int rnd = (int)(rand() * 8 / (1.0 + RAND_MAX));
		if (status->mysteriousOn[8]) rnd = 0;
		if (rnd == 0) goddess = true;
	}
	if (this->status->reduceOn && (status->attackType == 10 || status->attackType == 11 || status->attackType == 108 || status->attackType == -108 || status->attackType == 144 || status->attackType == -144) && status->hitDirec == status->direc && status->sStatus > 0) status->sStatus--;	//削り効果
	if (goddess){
		status->effectCount = 30;
	}else if (status->attackType == 151 || status->attackType == -151){
	}else if (this->status->attackType == 257){	//背負いスペシャル開始
	}else if (this->status->moveObject == 3 || this->status->moveObject == 4 || this->status->moveObject == 5){		//ダメージなし地形
	}else if ((status->attackType != 10 && status->attackType != 11 && status->attackType != 108 && status->attackType != -108 && status->attackType != 144 && status->attackType != -144 && status->attackType != -153 && status->attackType != -208) || status->hitDirec != status->direc){
		status->damagePoint = damagePoint;		//相手にダメージポイントを渡す
		if (status->weaponType == 1 && !status->talkOn && (status->sStatus > 0 || status->eStatus > 0)){
			if (this->status->venomOn || this->status->venomOnGet){	//猛毒効果
				int rnd = (int)(rand() * 8 / (1.0 + RAND_MAX));
				if (status->mysteriousOn[8]) rnd = 0;
				if (rnd == 0){
					status->envenomed = true;
					status->eStatus *= 0.9;
				}
			}
			status->sStatus -= (int)(status->damagePoint);		//ダメージ
			if (!duelOn){
				//首掴み落とし習得
				if (status->party < 0 && this->status->attackType == 128 && this->status->party > 0){
					status->specialPoint[8]++;
					if (status->specialPoint[8] >= 5 && this->status->specialdefault[152] == 0){
						this->status->special[152] = 2;
						this->status->specialdefault[152] = 2;
						this->status->learnedNum = 152;
						sound[38]->play(this->status->screenX + this->status->width, this->status->y, this->status->z, this->status->moveX, this->status->moveY, this->status->moveZ, false);
					}
				}
				//強打習得
				if (this->status->party > 0 && this->status->specialdefault[155] == 0 && systemTime > 0){
					if (this->status->attackType == 111) this->status->specialPoint[11] += (int)(status->damagePoint);
					if (this->status->specialPoint[11] >= 500){
						this->status->special[155] = 2;
						this->status->specialdefault[155] = 2;
						this->status->learnedNum = 155;
						sound[38]->play(this->status->screenX + this->status->width, this->status->y, this->status->z, this->status->moveX, this->status->moveY, this->status->moveZ, false);
					}
				}
			}
			//体力が０を下回ると気力を消費して復活
			if (status->sStatus <= 0){
				int staminaMinus = 0;
				int drainStamina;
				staminaMinus = -status->sStatus;
				if (staminaMinus == 0) staminaMinus = 1;
				if (status->eStatus - staminaMinus * 4 <= 0 && status->eStatus - staminaMinus * 2 > 0){
					status->sStatus = (status->eStatus / 2 - staminaMinus) / 2;
					drainStamina = (status->eStatus / 2 - staminaMinus) / 2;
					status->eStatus = 0;
				}else if (status->eStatus - staminaMinus * 4 > 0){
					status->sStatus = staminaMinus;
					status->eStatus -= staminaMinus * 4;
					drainStamina = staminaMinus;
				}else{
					status->sStatus = 0;
					status->eStatus = 0;
					drainStamina = status->eStatus / 4;
				}
				if (this->status->drainOn && !this->status->holdStatus){
					this->status->eStatus += drainStamina;
					if (this->status->mysteriousOn[8]) this->status->eStatus += drainStamina;
					if (this->status->eStatus > this->status->eMStatus) this->status->eStatus = this->status->eMStatus;
				}else if (this->status->weaponType >= 1 && this->status->holdStatus && this->status->holdStatus->drainOn){
					this->status->holdStatus->eStatus += drainStamina;
					if (this->status->holdStatus->mysteriousOn[8]) this->status->holdStatus->eStatus += drainStamina;
					if (this->status->holdStatus->eStatus > this->status->holdStatus->eMStatus) this->status->holdStatus->eStatus = this->status->holdStatus->eMStatus;
				}
				if (status->sStatus == 0 && status->eStatus == 0){
					if (!duelOn && status->party < 0){		//経験値上昇
						int exp;
						exp = status->pBaseStatus;
						exp += status->kBaseStatus;
						exp += status->wBaseStatus;
						exp += status->tBaseStatus;
						exp += status->aBaseStatus;
						exp += status->jBaseStatus;
						exp += status->gBaseStatus;
						exp += status->hBaseStatus;
						exp += status->eBaseStatus;
						exp += status->sBaseStatus;
						exp += 4;
						exp /= 10;
						if (this->status->party > 0 && !this->status->holdStatus){
							this->status->experience += exp;
							if (consistentDifficulty > difficulty) consistentDifficulty = difficulty;
						}else if (this->status->weaponType >= 1 && this->status->holdStatus && this->status->holdStatus->party > 0){
							this->status->holdStatus->experience += exp;
							if (consistentDifficulty > difficulty) consistentDifficulty = difficulty;
						}
						//ナッツシュート習得
						if (this->status->party > 0 && this->status->specialdefault[144] == 0){
							if (this->status->attackType == 101) this->status->specialPoint[0]++;
							else this->status->specialPoint[0] = 0;
							if (this->status->specialPoint[0] >= 30){
								this->status->special[144] = 2;
								this->status->specialdefault[144] = 2;
								this->status->learnedNum = 144;
								sound[38]->play(this->status->screenX + this->status->width, this->status->y, this->status->z, this->status->moveX, this->status->moveY, this->status->moveZ, false);
							}
						}
						//アッパーシュート習得
						if (this->status->party > 0 && this->status->specialdefault[145] == 0 && systemTime > 0){
							if (this->status->attackType == 100) this->status->specialPoint[1]++;
							if (this->status->specialPoint[1] >= 10){
								this->status->special[145] = 2;
								this->status->specialdefault[145] = 2;
								this->status->learnedNum = 145;
								sound[38]->play(this->status->screenX + this->status->width, this->status->y, this->status->z, this->status->moveX, this->status->moveY, this->status->moveZ, false);
							}
						}
						//真空シュート習得
						if (this->status->party > 0 && this->status->specialdefault[147] == 0){
							if (this->status->attackType == 119) this->status->specialPoint[3]++;
							if (this->status->specialPoint[3] >= 50){
								this->status->special[147] = 2;
								this->status->specialdefault[147] = 2;
								this->status->learnedNum = 147;
								sound[38]->play(this->status->screenX + this->status->width, this->status->y, this->status->z, this->status->moveX, this->status->moveY, this->status->moveZ, false);
							}
						}
						//超速球習得
						if (this->status->party > 0 && this->status->specialdefault[153] == 0){
							if (this->status->attackType == 102){
								short weaponNum = 0;
								short thisSpecialPoint = this->status->specialPoint[9];
								if (this->status->takeWeaponType == 1) weaponNum = 1;
								else if (this->status->takeWeaponType == 2) weaponNum = 2;
								else if (this->status->takeWeaponType == 3) weaponNum = 4;
								else if (this->status->takeWeaponType == 4) weaponNum = 8;
								else if (this->status->takeWeaponType == 5) weaponNum = 16;
								else if (this->status->takeWeaponType == 6) weaponNum = 32;
								else if (this->status->takeWeaponType == 11) weaponNum = 64;
								else if (this->status->takeWeaponType == 12) weaponNum = 128;
								else if (this->status->takeWeaponType == 13) weaponNum = 256;
								else if (this->status->takeWeaponType == 14) weaponNum = 512;
								else if (this->status->takeWeaponType == 15) weaponNum = 1024;
								else if (this->status->takeWeaponType == 16) weaponNum = 2048;
								else if (this->status->takeWeaponType == 17) weaponNum = 4096;
								for (int i = 12;i >= 0;i--){
									int thisNum = pow(2, i);
									if (weaponNum == thisNum){
										if (thisSpecialPoint / thisNum == 0) this->status->specialPoint[9] += weaponNum;
										break;
									}
									thisSpecialPoint = thisSpecialPoint % thisNum;
								}
							}
							if (this->status->specialPoint[9] >= 8191){
								this->status->special[153] = 2;
								this->status->specialdefault[153] = 2;
								this->status->learnedNum = 153;
								sound[38]->play(this->status->screenX + this->status->width, this->status->y, this->status->z, this->status->moveX, this->status->moveY, this->status->moveZ, false);
							}
						}
						//串刺しシュート習得
						if (this->status->party > 0 && this->status->specialdefault[154] == 0){
							if (this->status->attackType == 123) this->status->specialPoint[10] += (int)(status->damagePoint);
							if (this->status->specialPoint[10] >= 3000){
								this->status->special[154] = 2;
								this->status->specialdefault[154] = 2;
								this->status->learnedNum = 154;
								sound[38]->play(this->status->screenX + this->status->width, this->status->y, this->status->z, this->status->moveX, this->status->moveY, this->status->moveZ, false);
							}
						}
					}else if (duelOn){
						if (this->status->weaponType == 1 && !this->status->holdStatus){
							this->status->duelPoint += 10;
							this->status->duelGetPoint = 10;
							this->status->duelPointCount = 32;
						}else if (this->status->weaponType >= 1 && this->status->holdStatus && this->status->holdStatus->weaponType == 1){
							this->status->holdStatus->duelPoint += 10;
							this->status->holdStatus->duelGetPoint = 10;
							this->status->holdStatus->duelPointCount = 32;
						}
					}
					if (this->status->specialMasterOn){		//必殺習得
						for (int i = 0;i < 144;i++){
							if (status->specialdefault[i] > 0 && this->status->specialdefault[i] == 0){
								if (!duelOn){
									this->status->special[i] = 1;
									this->status->specialdefault[i] = 1;
								}else{
									this->status->special[i] = 2;
									this->status->specialdefault[i] = 2;
								}
							}
						}
					}
					if (this->status->weaponType >= 1 && this->status->holdStatus && this->status->holdStatus->specialMasterOn){		//必殺習得
						for (int i = 0;i < 144;i++){
							if (status->specialdefault[i] > 0 && this->status->holdStatus->specialdefault[i] == 0){
								if (!duelOn){
									this->status->holdStatus->special[i] = 1;
									this->status->holdStatus->specialdefault[i] = 1;
								}else{
									this->status->holdStatus->special[i] = 2;
									this->status->holdStatus->specialdefault[i] = 2;
								}
							}
						}
					}
				}
			}
		}
		//棘棘効果
		if (status->thornOn){
			this->status->damagePoint = 1.0;
			if (!this->status->talkOn && this->status->sStatus > 0){
				this->status->sStatus -= (int)(this->status->damagePoint);		//ダメージ
			}
		}
	}
}


//当たり状態初期化
void HitSphere::HitInit(
		Status *status		//相手の情報
	)
{
	status->breathOn = false;
	status->highDamageOn = false;
	//ゼットシュート習得
	if (this->status->weaponType == 1 && this->status->specialdefault[148] == 0){
		if (this->status->attackType == 120) this->status->specialPoint[4]++;
		else this->status->specialPoint[4] = 0;
	}
	//電気吹っ飛び状態
	if (this->status->hitType == 64 || this->status->hitType == 65){		//必殺技
		if (status->hitType != 64 && status->hitType != 65) status->jumpStart = true;
		if (status->hitType != 10 && status->hitType != 11 && status->hitType != 32 && status->hitType != 64) status->hitType = 65;
		status->takeStatus = NULL;
		status->takeType = 0;
		status->holdType = 0;
		status->takeWeaponType = 0;
		status->attackType = 0;
		status->attackWait = 0;
		status->attackWaitCount = 0;
		status->count = 0;
		status->movestate = 0;
		status->holdStatus = this->status;
		sound[67]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
	}else if (this->status->moveObject == 5){
		//張り手吹っ飛び状態
		if (status->weaponType == 1){
			status->jumpStart = true;
			status->takeStatus = NULL;
			status->takeType = 0;
			status->takeWeaponType = 0;
			status->hitType = 75;
			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 0;
			status->movestate = 0;
			sound[70]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}
	}else if (this->status->moveObject == 2){
		if (status->weaponType == 1){
			//地雷吹っ飛び状態
			status->jumpStart = true;
			this->status->deleteCall = true;
			this->status->mineOn = true;
			status->takeStatus = NULL;
			status->takeType = 0;
			status->takeWeaponType = 0;
			status->hitType = 69;
			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 0;
			status->movestate = 0;
			sound[21]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}
	}else if (this->status->moveObject == 3 || this->status->moveObject == 4){
		//砲台吹っ飛び状態
		status->jumpStart = true;
		if (status->takeType > 0) status->takeType = 2;
		else status->takeType = 0;
		status->holdType = 0;
		status->holdStatus = NULL;
		status->screenX = 304.0;
		bool launchPoint = (int)(rand() * 2 / (1.0 + RAND_MAX));
		if (this->status->moveObject == 3){		//山形
			status->hitType = 70;
			status->hitDirec = this->status->attribute[0];
			status->x = (double)(this->status->attribute[1] - status->outsideLeft) * 16.0;
			status->y = 406.0 - (double)(status->topographyDepth - this->status->attribute[2] - 1) * 4.0;
			status->z = (double)(this->status->attribute[3]) * 2.0;
		}else if (this->status->moveObject == 4){		//水平
			status->hitType = 72;
			if (launchPoint){
				status->hitDirec = this->status->attribute[0];
				status->x = (double)(this->status->attribute[1] - status->outsideLeft) * 16.0;
				status->y = 406.0 - (double)(status->topographyDepth - this->status->attribute[2] - 1) * 4.0;
				status->z = (double)(this->status->attribute[3]) * 2.0;
			}else{
				status->hitDirec = this->status->attribute[4];
				status->x = (double)(this->status->attribute[5] - status->outsideLeft) * 16.0;
				status->y = 406.0 - (double)(status->topographyDepth - this->status->attribute[6] - 1) * 4.0;
				status->z = (double)(this->status->attribute[7]) * 2.0;
			}
		}
		status->attackType = 0;
		status->attackWait = 0;
		status->attackWaitCount = 0;
		if (status->weaponType == 1){
			if (this->status->moveObject == 3) status->count = 32;
			else if (this->status->moveObject == 4) status->count = 60;
		}else if (status->weaponType == 17){
			if (!status->merikenOn) status->magicCount = 224;
			status->merikenOn = true;
		}
		status->movestate = 0;
		sound[68]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
	//スーパーアーマー
	}else if (status->hitType == 70 || status->hitType == 72){
		if (this->status->weaponType == 1) status->sufferStatus = this->status;
		else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
		if (this->status->attackType == 118) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 128) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 134) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 146) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->hitType == 64 || this->status->hitType == 65) sound[67]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);			//電気吹っ飛び判定
		else sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
	//防御状態
	}else if ((status->attackType == 10 || status->attackType == 11) && status->hitDirec == status->direc){
		if (this->status->movestate == 2 || this->status->movestate == 4 || this->status->movestateGet == 2 || this->status->movestateGet == 4){
			status->attackType = 11;	//ダッシュ攻撃等を防御すると後退
		}else{
			status->attackType = 10;
		}
		status->count = 10;
		if (this->status->attackType == 257 && this->status->takeStatus){}	//背負いスペシャル成功時は除く
		else this->status->attackHit = false;
		if (this->status->weaponType == 1 && this->status->specialdefault[148] == 0) this->status->specialPoint[4] = 0;
		if (this->status->attackType == 171 || this->status->attackType == -171){
			this->status->attackHit = true;
			this->status->count = 0;
		}
	//音速投げ返し状態
	}else if (status->attackType == -208 && status->hitDirec == status->direc && this->status->weaponType == 1){
		this->status->attackHit = false;
		this->status->holdCall = true;
		status->takeStatus = this->status;
		this->status->holdStatus = status;
		if (this->status->takeStatus){
			this->status->takeType = 0;
			this->status->takeStatus->holdType = 0;
			this->status->takeStatus->holdStatus = NULL;
			this->status->takeStatus = NULL;
		}
		this->status->hitType = 12;
		this->status->downCount = 320 - (this->status->eStatus + this->status->sStatus / 4 + this->status->eMStatus / 4);	//気力高いと抜けられる
		status->takeWeaponType = this->status->weaponType;	//武器性能情報受け渡し
		status->attackType = 208;
		status->counterOn = true;
		status->count = 20;
		status->jumpStart = true;
		status->takeType = 184;
		this->status->holdType = 184;
		this->status->attackType = 0;
		sound[0]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		if (this->status->weaponType == 1 && this->status->specialdefault[148] == 0) this->status->specialPoint[4] = 0;
		if (this->status->attackType == 171 || this->status->attackType == -171){
			this->status->attackHit = true;
			this->status->count = 0;
		}
	//ハイパーガード状態
	}else if ((status->attackType == 108 || status->attackType == -108) && status->hitDirec == status->direc){
		if (this->status->movestate == 2 || this->status->movestate == 4 || this->status->movestateGet == 2 || this->status->movestateGet == 4){
			status->attackType = -108;	//ダッシュ攻撃等を防御すると後退
		}else{
			status->attackType = 108;
		}
		if (this->status->attackType == 257 && this->status->takeStatus){}	//背負いスペシャル成功時は除く
		else this->status->attackHit = false;
		if (this->status->weaponType == 1 && this->status->specialdefault[148] == 0) this->status->specialPoint[4] = 0;
		if (this->status->attackType == 171 || this->status->attackType == -171){
			this->status->attackHit = true;
			this->status->count = 0;
		}
	//うまいバント状態
	}else if ((status->attackType == 144 || status->attackType == -144) && status->hitDirec == status->direc){
		if (this->status->movestate == 2 || this->status->movestate == 4 || this->status->movestateGet == 2 || this->status->movestateGet == 4){
			status->attackType = -144;	//ダッシュ攻撃等を防御すると後退
		}else{
			status->attackType = 144;
		}
		status->count = 10;
		if (this->status->attackType == 257 && this->status->takeStatus){}	//背負いスペシャル成功時は除く
		else this->status->attackHit = false;
		if (this->status->weaponType == 1 && this->status->specialdefault[148] == 0) this->status->specialPoint[4] = 0;
		if (this->status->attackType == 171 || this->status->attackType == -171){
			this->status->attackHit = true;
			this->status->count = 0;
		}
	//ストーンガード状態
	}else if (status->attackType == 151 || status->attackType == -151){
		if (this->status->movestate == 2 || this->status->movestate == 4 || this->status->movestateGet == 2 || this->status->movestateGet == 4){
			status->attackType = -151;	//ダッシュ攻撃等を防御すると後退
		}else{
			status->attackType = 151;
		}
		status->count = 28;
		if (this->status->attackType == 257 && this->status->takeStatus){}	//背負いスペシャル成功時は除く
		else this->status->attackHit = false;
		if (this->status->weaponType == 1 && this->status->specialdefault[148] == 0) this->status->specialPoint[4] = 0;
		if (this->status->attackType == 171 || this->status->attackType == -171){
			this->status->attackHit = true;
			this->status->count = 0;
		}
	//スクリューパイル返し状態
	}else if (status->attackType == -153 && status->hitDirec == status->direc && this->status->weaponType == 1){
		this->status->attackHit = false;
		this->status->holdCall = true;
		status->takeStatus = this->status;
		this->status->holdStatus = status;
		if (this->status->takeStatus){
			this->status->takeType = 0;
			this->status->takeStatus->holdType = 0;
			this->status->takeStatus->holdStatus = NULL;
			this->status->takeStatus = NULL;
		}
		this->status->hitType = 12;
		this->status->downCount = 320 - (this->status->eStatus + this->status->sStatus / 4 + this->status->eMStatus / 4);	//気力高いと抜けられる
		status->takeWeaponType = this->status->weaponType;	//武器性能情報受け渡し
		status->attackType = 153;
		status->counterOn = true;
		status->count = 16;
		status->jumpStart = true;
		status->movestate = 3;
		status->takeType = 6;
		this->status->holdType = 6;
		this->status->attackType = 0;
		sound[61]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		if (this->status->weaponType == 1 && this->status->specialdefault[148] == 0) this->status->specialPoint[4] = 0;
		if (this->status->attackType == 171 || this->status->attackType == -171){
			this->status->attackHit = true;
			this->status->count = 0;
		}
	}else if (status->weaponType >= 2){		//武器を攻撃した状態
		this->status->attackHit = false;
		if (this->status->explosionOn || this->status->attackType == 123){		//爆発状態
			if (status->weaponType == 2){		//戸板
				status->hitType = 31;
				status->moveX = 3.0 + damagePoint / 4;
				if (status->hitDirec == 1) status->moveX = -status->moveX;
				status->jumpStart = true;
			}else if (status->weaponType == 3){		//桶
				status->hitType = 31;
				status->moveX = 2.0 + damagePoint / 4;
				if (status->hitDirec == 1) status->moveX = -status->moveX;
				status->jumpStart = true;
			}else if (status->weaponType == 4){		//切り株
				status->hitType = 31;
				status->moveX = 2.0 + damagePoint / 4;
				if (status->hitDirec == 1) status->moveX = -status->moveX;
				status->rollOn = false;	//転がり解除
				status->turn = 0;	//転がり時の回転を戻す
				status->jumpStart = true;
			}else if (status->weaponType == 5){		//岩
				status->hitType = 31;
				status->moveX = 1.0 + damagePoint / 4;
				if (status->hitDirec == 1) status->moveX = -status->moveX;
				status->jumpStart = true;
			}else if (status->weaponType == 6){		//大八車
				status->hitType = 31;
				status->moveX = 1.0 + damagePoint / 4;
				if (status->hitDirec == 1) status->moveX = -status->moveX;
				status->jumpStart = true;
			}else if (status->weaponType == 11){		//石ころ
				status->hitType = 31;
				status->moveX = 6.0 + damagePoint / 4;
				if (status->hitDirec == 1) status->moveX = -status->moveX;
				status->jumpStart = true;
			}else if (status->weaponType == 12){		//長ドス
				status->hitType = 31;
				status->moveX = 4.0 + damagePoint / 4;
				if (status->hitDirec == 1) status->moveX = -status->moveX;
				status->jumpStart = true;
			}else if (status->weaponType == 13){		//竹やり
				status->hitType = 31;
				status->moveX = 1.0 + damagePoint / 4;
				if (status->hitDirec == 1) status->moveX = -status->moveX;
				status->jumpStart = true;
			}else if (status->weaponType == 14){		//寸鉄
				status->hitType = 31;
				status->moveX = 5.0 + damagePoint / 4;
				if (status->hitDirec == 1) status->moveX = -status->moveX;
				status->jumpStart = true;
			}else if (status->weaponType == 15){		//分銅鎖
				status->hitType = 31;
				status->moveX = 3.0 + damagePoint / 4;
				if (status->hitDirec == 1) status->moveX = -status->moveX;
				status->jumpStart = true;
			}else if (status->weaponType == 16){		//焙烙玉
				status->hitType = 31;
				status->moveX = 1.0 + damagePoint / 4;
				if (status->hitDirec == 1) status->moveX = -status->moveX;
				status->jumpStart = true;
			}else if (status->weaponType == 17){		//花火
				//誘爆する
				if (!status->explosionOn){
					status->merikenOn = true;
					status->magicCount = 0;
					status->tStatusGet = abs((int)pow(this->status->tStatusGet + 1, 1.5));
					if (status->tStatusGet < 0) status->tStatusGet *= -1;
					status->holdStatus = this->status;	//攻撃した相手のキャラ取得
				}
			}
		}else{
			if (this->status->zantetsuOn && this->status->takeWeaponType == 12){		//斬鉄効果
				rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
				if (rnd == 0) status->hitType = 85;
				else status->hitType = 86;
				status->jumpCount = 65;
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 2){		//戸板
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->moveY = 0.0;
				if ((this->status->attackType == 142 || this->status->attackType == 206 || this->status->attackType == 255) && status->z - status->topographyZ > 0.0){
					status->moveY = (rand() * 2 / (1.0 + RAND_MAX) - 1.0) * fabs(status->moveX) / 2.0;
					status->moveZ = fabs(status->moveX) / 3.0;
				}
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 3){		//桶
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->moveY = 0.0;
				if ((this->status->attackType == 142 || this->status->attackType == 206 || this->status->attackType == 255) && status->z - status->topographyZ > 0.0){
					status->moveY = (rand() * 2 / (1.0 + RAND_MAX) - 1.0) * fabs(status->moveX) / 2.0;
					status->moveZ = fabs(status->moveX) / 3.0;
				}
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 4){		//切り株
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->rollOn = false;	//転がり解除
				status->turn = 0;	//転がり時の回転を戻す
				status->moveY = 0.0;
				if ((this->status->attackType == 142 || this->status->attackType == 206 || this->status->attackType == 255) && status->z - status->topographyZ > 0.0){
					status->moveY = (rand() * 2 / (1.0 + RAND_MAX) - 1.0) * fabs(status->moveX) / 2.0;
					status->moveZ = fabs(status->moveX) / 3.0;
				}
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 5){		//岩
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(4.0 + damagePoint / 8);
				else status->moveX = 4.0 + damagePoint / 8;
				status->moveY = 0.0;
				if ((this->status->attackType == 142 || this->status->attackType == 206 || this->status->attackType == 255) && status->z - status->topographyZ > 0.0){
					status->moveY = (rand() * 2 / (1.0 + RAND_MAX) - 1.0) * fabs(status->moveX) / 2.0;
					status->moveZ = fabs(status->moveX) / 3.0;
				}
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
				status->count = 6;
			}else if (status->weaponType == 6){		//大八車
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->moveY = 0.0;
				if ((this->status->attackType == 142 || this->status->attackType == 206 || this->status->attackType == 255) && status->z - status->topographyZ > 0.0){
					status->moveY = (rand() * 2 / (1.0 + RAND_MAX) - 1.0) * fabs(status->moveX) / 2.0;
					status->moveZ = fabs(status->moveX) / 3.0;
				}
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 11){		//石ころ
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->moveY = 0.0;
				if ((this->status->attackType == 142 || this->status->attackType == 206 || this->status->attackType == 255) && status->z - status->topographyZ > 0.0){
					status->moveY = (rand() * 2 / (1.0 + RAND_MAX) - 1.0) * fabs(status->moveX) / 2.0;
					status->moveZ = fabs(status->moveX) / 3.0;
				}
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 12){		//長ドス
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->moveY = 0.0;
				if ((this->status->attackType == 142 || this->status->attackType == 206 || this->status->attackType == 255) && status->z - status->topographyZ > 0.0){
					status->moveY = (rand() * 2 / (1.0 + RAND_MAX) - 1.0) * fabs(status->moveX) / 2.0;
					status->moveZ = fabs(status->moveX) / 3.0;
				}
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 13){		//竹やり
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->moveY = 0.0;
				if ((this->status->attackType == 142 || this->status->attackType == 206 || this->status->attackType == 255) && status->z - status->topographyZ > 0.0){
					status->moveY = (rand() * 2 / (1.0 + RAND_MAX) - 1.0) * fabs(status->moveX) / 2.0;
					status->moveZ = fabs(status->moveX) / 3.0;
				}
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 14){		//寸鉄
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->moveY = 0.0;
				if ((this->status->attackType == 142 || this->status->attackType == 206 || this->status->attackType == 255) && status->z - status->topographyZ > 0.0){
					status->moveY = (rand() * 2 / (1.0 + RAND_MAX) - 1.0) * fabs(status->moveX) / 2.0;
					status->moveZ = fabs(status->moveX) / 3.0;
				}
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 15){		//分銅鎖
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->moveY = 0.0;
				if ((this->status->attackType == 142 || this->status->attackType == 206 || this->status->attackType == 255) && status->z - status->topographyZ > 0.0){
					status->moveY = (rand() * 2 / (1.0 + RAND_MAX) - 1.0) * fabs(status->moveX) / 2.0;
					status->moveZ = fabs(status->moveX) / 3.0;
				}
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 16){		//焙烙玉
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(4.0 + damagePoint / 8);
				else status->moveX = 4.0 + damagePoint / 8;
				status->moveY = 0.0;
				if ((this->status->attackType == 142 || this->status->attackType == 206 || this->status->attackType == 255) && status->z - status->topographyZ > 0.0){
					status->moveY = (rand() * 2 / (1.0 + RAND_MAX) - 1.0) * fabs(status->moveX) / 2.0;
					status->moveZ = fabs(status->moveX) / 3.0;
				}
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
				status->rollOn = true;
			}else if (status->weaponType == 17){		//花火
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->moveY = 0.0;
				if ((this->status->attackType == 142 || this->status->attackType == 206 || this->status->attackType == 255) && status->z - status->topographyZ > 0.0){
					status->moveY = (rand() * 2 / (1.0 + RAND_MAX) - 1.0) * fabs(status->moveX) / 2.0;
					status->moveZ = fabs(status->moveX) / 3.0;
				}
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
				status->rollOn = true;
			}
			if (this->status->zantetsuOn && this->status->takeWeaponType == 12){		//斬鉄効果
				sound[74]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}else if ((this->status->attackType == 142 || this->status->attackType == 206 || this->status->attackType == 255) && status->z - status->topographyZ > 0.0){	//必殺打法
				sound[77]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}else if (this->status->takeWeaponType == 12 && (status->movestateGet == 2 || status->movestateGet == 3 || status->movestateGet == 4 || status->movestateGet == 5 || status->movestateGet == 6 || this->status->movestate == 2 || this->status->movestate == 3 || this->status->movestate == 4)){		//長ドス持ち
				sound[74]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}else if (status->weaponType == 12 && (status->movestateGet == 2 || status->movestateGet == 3 || status->movestateGet == 4 || status->movestateGet == 5 || status->movestateGet == 6 || this->status->movestate == 2 || this->status->movestate == 3 || this->status->movestate == 4)){		//長ドス打ち
				sound[74]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}else if (status->weaponType == 11 && (status->movestateGet == 2 || status->movestateGet == 3 || status->movestateGet == 4 || status->movestateGet == 5 || status->movestateGet == 6)){		//石ころ打ち
				sound[75]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}else if (status->weaponType == 14 && (status->movestateGet == 2 || status->movestateGet == 3 || status->movestateGet == 4 || status->movestateGet == 5 || status->movestateGet == 6)){		//寸鉄打ち
				sound[75]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}else if (status->weaponType == 15 && (status->movestateGet == 2 || status->movestateGet == 3 || status->movestateGet == 4 || status->movestateGet == 5 || status->movestateGet == 6)){		//分銅鎖打ち
				sound[75]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}else if (this->status->weaponType == 2){		//戸板
				sound[17]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}else if (this->status->weaponType == 3){		//桶
				sound[11]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}else if (this->status->weaponType == 11){		//石ころ
				sound[14]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}else if (this->status->weaponType == 12){		//長ドス
				sound[16]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}else if (this->status->weaponType == 13){		//竹やり
				sound[18]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}else if (this->status->weaponType == 14){		//寸鉄
				sound[14]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}else if (this->status->weaponType == 15){		//分銅鎖
				sound[14]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}else{
				sound[8]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}
		}
	//背負いスペシャル状態
	}else if (this->status->attackType == 257){
		if (status->hitType == 10 || status->hitType == 11 || status->hitType == 12 || status->hitType == 32 || status->hitType == 64 || status->hitType == 65){		//ダウン状態
			if (!this->status->takeStatus) this->status->attackHit = false;	//すでに別の相手に技を決めていたときはキャンセルしない
		}else{
			status->holdCall = true;
			this->status->takeStatus = status;
			status->holdStatus = this->status;
			if (this->status->weaponType == 1) status->sufferStatus = this->status;
			else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
			if (status->takeStatus){
				status->takeType = 0;
				status->takeStatus->holdType = 0;
				status->takeStatus->holdStatus = NULL;
				status->takeStatus = NULL;
			}
			status->hitType = 12;
			status->downCount = 60;	//ダウン状態延長
			this->status->takeWeaponType = status->weaponType;	//武器性能情報受け渡し
			this->status->takeType = 143;
			status->holdType = 143;
			status->attackType = 0;
			status->angryCount++;
			status->depressiveCount++;
			if (this->status->wrathOn || this->status->wrathOnGet) status->wrathy = true;
		}
	}else if (status->hitType == 10 || status->hitType == 64 || status->hitType == 65){		//転がり状態
		if (this->status->takeWeaponType == 2) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//戸板
		else if (this->status->takeWeaponType == 3) sound[11]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//桶
		else if (this->status->takeWeaponType == 4) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//切り株
		else if (this->status->takeWeaponType == 5) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//岩
		else if (this->status->takeWeaponType == 6) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//大八車
		else if (this->status->takeWeaponType == 11) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//石ころ
		else if (this->status->takeWeaponType == 12) sound[16]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//長ドス
		else if (this->status->takeWeaponType == 13) sound[18]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//竹やり
		else if (this->status->takeWeaponType == 14) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//寸鉄
		else if (this->status->takeWeaponType == 15) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//分銅鎖
		else if (this->status->takeWeaponType == 16) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//焙烙玉
		else if (this->status->attackType == 118) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 128) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 134) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 146) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->hitType == 64 || this->status->hitType == 65) sound[67]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);			//電気吹っ飛び判定
		else sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
//		status->angryCount++;
//		status->depressiveCount++;
		if (this->status->wrathOn || this->status->wrathOnGet) status->wrathy = true;
	}else if (status->hitType == 11 || status->hitType == 32){		//ダウン状態
		status->count = 8;
		if (this->status->attackType == 17) status->downCount += 16;	//ダウン状態延長
		else if (this->status->attackType == 105) status->downCount += 8;	//ダウン状態延長
		if (this->status->takeWeaponType == 2) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//戸板
		else if (this->status->takeWeaponType == 3) sound[11]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//桶
		else if (this->status->takeWeaponType == 4) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//切り株
		else if (this->status->takeWeaponType == 5) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//岩
		else if (this->status->takeWeaponType == 6){		//大八車
			if ((this->status->attackType == 19 || this->status->attackType == 20) && status->z - status->topographyZ == 0.0){
				if (status->hitType != 32){
					status->hitType = 32;
					status->downCount += 32;
					if (this->status->direc != status->direc) status->count = 64;
					else status->count = -64;
				}else{
					if (this->status->direc != status->direc) status->count = 48;
					else status->count = -48;
				}
				sound[40]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}else sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}else if (this->status->takeWeaponType == 11) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//石ころ
		else if (this->status->takeWeaponType == 12) sound[16]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//長ドス
		else if (this->status->takeWeaponType == 13) sound[18]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//竹やり
		else if (this->status->takeWeaponType == 14) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//寸鉄
		else if (this->status->takeWeaponType == 15) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//分銅鎖
		else if (this->status->takeWeaponType == 16) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//焙烙玉
		else if (this->status->attackType == 15) sound[64]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 103) sound[64]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 118) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 128) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 134) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 146) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->hitType == 64 || this->status->hitType == 65) sound[67]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);			//電気吹っ飛び判定
		else sound[3]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		if (this->status->wrathOn || this->status->wrathOnGet) status->wrathy = true;
	//アッパーシュート状態
	}else if (this->status->hitType == 56 || this->status->hitType == 78){
		status->holdCall = true;
		this->status->takeStatus = status;
		status->holdStatus = this->status;
		if (this->status->weaponType == 1) status->sufferStatus = this->status;
		else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
		if (status->takeStatus){
			status->takeType = 0;
			status->takeStatus->holdType = 0;
			status->takeStatus->holdStatus = NULL;
			status->takeStatus = NULL;
		}
		status->jumpStart = true;
		status->downfreezeOn = true;
		this->status->takeWeaponType = status->weaponType;	//武器性能情報受け渡し
		if (this->status->hitType == 56){
			status->hitType = 57;
			this->status->takeType = 151;
			status->holdType = 151;
		}else if (this->status->hitType == 78){
			status->hitType = 78;
			this->status->takeType = 176;
			status->holdType = 176;
		}
		status->z += 2.0;
//		status->attackType = 0;
		sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		status->angryCount++;
		status->depressiveCount++;
		if (this->status->wrathOn || this->status->wrathOnGet) status->wrathy = true;
	}else if (status->hitType == 12){		//持ち上げられ状態
		if (this->status->takeWeaponType == 2) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//戸板
		else if (this->status->takeWeaponType == 3) sound[11]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//桶
		else if (this->status->takeWeaponType == 4) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//切り株
		else if (this->status->takeWeaponType == 5) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//岩
		else if (this->status->takeWeaponType == 6) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//大八車
		else if (this->status->takeWeaponType == 11) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//石ころ
		else if (this->status->takeWeaponType == 12) sound[16]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//長ドス
		else if (this->status->takeWeaponType == 13) sound[18]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//竹やり
		else if (this->status->takeWeaponType == 14) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//寸鉄
		else if (this->status->takeWeaponType == 15) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//分銅鎖
		else if (this->status->takeWeaponType == 16) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//焙烙玉
		else if (this->status->attackType == -28) sound[44]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//背負い投げ投げられ
		else if (this->status->attackType == 118) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 128) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 134) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 146) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 194) sound[8]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 208) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->hitType == 64 || this->status->hitType == 65) sound[67]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);			//電気吹っ飛び判定
		else sound[3]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		if (this->status->wrathOn || this->status->wrathOnGet) status->wrathy = true;
	}else if (status->hitType == 44){		//人間魚雷状態
		if (this->status->takeWeaponType == 2) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//戸板
		else if (this->status->takeWeaponType == 3) sound[11]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//桶
		else if (this->status->takeWeaponType == 4) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//切り株
		else if (this->status->takeWeaponType == 5) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//岩
		else if (this->status->takeWeaponType == 6) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//大八車
		else if (this->status->takeWeaponType == 11) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//石ころ
		else if (this->status->takeWeaponType == 12) sound[16]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//長ドス
		else if (this->status->takeWeaponType == 13) sound[18]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//竹やり
		else if (this->status->takeWeaponType == 14) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//寸鉄
		else if (this->status->takeWeaponType == 15) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//分銅鎖
		else if (this->status->takeWeaponType == 16) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//焙烙玉
		else if (this->status->attackType == 118) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 128) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 134) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->attackType == 146) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		else if (this->status->hitType == 64 || this->status->hitType == 65) sound[67]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);			//電気吹っ飛び判定
		else sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		status->hitType = 11;
		status->count = 8;
		status->downfreezeOn = false;
		if (this->status->wrathOn || this->status->wrathOnGet) status->wrathy = true;
	//ヒット状態
	}else{
		//爆風シュート習得
		if (!duelOn && this->status->weaponType == 1 && this->status->specialdefault[146] == 0 && systemTime > 0){
			if (this->status->attackType == 109) this->status->specialPoint[2]++;
			if (this->status->specialPoint[2] >= 20){
				this->status->special[146] = 2;
				this->status->specialdefault[146] = 2;
				this->status->learnedNum = 146;
				sound[38]->play(this->status->screenX + this->status->width, this->status->y, this->status->z, this->status->moveX, this->status->moveY, this->status->moveZ, false);
			}
		}
		status->angryCount++;
		status->depressiveCount++;
		if (this->status->wrathOn || this->status->wrathOnGet) status->wrathy = true;
		status->paralyzed = this->status->paralyzeOnGet;
		int stoop = 0;
		//かがみ値取得
		if (this->status->attackType == 1){
			stoop = this->status->pStatus * 100;
		}else if (this->status->attackType == 2 || this->status->attackType == 27){
			stoop = this->status->kStatus * 100;
		}else if (this->status->attackType == 3){
			stoop = this->status->kStatus * 150;
		}else if (this->status->attackType == 4){
			stoop = this->status->kStatus * 150;
		}else if (this->status->attackType == 5){
			stoop = this->status->wStatus * wes->weaponwPower * 100;
		}else if (this->status->hitType == 13 || this->status->hitType == 10 || this->status->hitType == 20){
			stoop = this->status->tStatusGet * wes->weapontPower * 1.5 * 100;
		}else if (this->status->attackType == 7 || this->status->attackType == 8){
			stoop = this->status->wStatus * wes->weaponwPower * 70;
		}else if (this->status->hitType == 14){
			stoop = this->status->tStatusGet * wes->weapontPower * 1.2 * 100;
		}else if (this->status->hitType == 15){
			stoop = this->status->tStatusGet * wes->weapontPower * 1.5 * 100;
		}else if (this->status->hitType == 16){
			stoop = this->status->wStatusGet * wes->weapontPower * 1.5 * 100;
		}else if (this->status->attackType == 14){
			stoop = this->status->pStatus * 100;
		}else if (this->status->attackType == 15){
			stoop = this->status->wStatus * 100;
		}else if (this->status->attackType == 16){
			stoop = this->status->pStatus * 100;
		}else if (this->status->attackType == 17){
			stoop = this->status->kStatus * 50 + this->status->jStatus * 50;
		}else if (this->status->hitType == 19){
			stoop = this->status->damagePoint * wes->weapontPower * 1.5 * 100;
		}else if (this->status->attackType == 18){
			stoop = this->status->wStatus * wes->weaponwPower * 150;
//		}else if (this->status->attackType == 19){
//			stoop = 0;
		}else if (this->status->attackType == 24){
			stoop = this->status->pStatus * wes->weaponwPower * 80 + this->status->wStatus * wes->weaponwPower * 20;
		}else if (this->status->attackType == 25){
			stoop = this->status->pStatus * wes->weaponwPower * 120 + this->status->wStatus * wes->weaponwPower * 30;
		}else if (this->status->attackType == 28){
			stoop = this->status->wStatus * wes->weaponwPower * 20 + this->status->tStatus * wes->weaponwPower * 80;
		}else if (this->status->attackType == 32 || this->status->attackType == 33 ||this->status->attackType == 34){
			stoop = this->status->pStatus * 100 + this->status->aStatus * 100;
//		}else if (this->status->attackType == 100){
//			stoop = 0;
		}else if (this->status->attackType == -100){
			stoop = this->status->pStatus * wes->weaponwPower * 48 + this->status->wStatus * wes->weaponwPower * 12;
//		}else if (this->status->attackType == 101){
//			stoop = 0;
//		}else if (this->status->attackType == 102){
//			stoop = 0;
		}else if (this->status->attackType == 104 || this->status->attackType == -104){
			stoop = this->status->wStatus * wes->weaponwPower * 70 * 0.6;
		}else if (this->status->attackType == 105){
			stoop = (this->status->kStatus * 50 + this->status->jStatus * 50) * 0.6;
		}else if (this->status->attackType == 106){
			stoop = this->status->hStatus * 200 + this->status->jStatus * 100;
/*		}else if (this->status->attackType == 107){
			stoop = 0;
*/		}else if (this->status->attackType == 108 || this->status->attackType == -108){
			stoop = this->status->gStatus * 40;
/*		}else if (this->status->attackType == 109){
			stoop = 0;
		}else if (this->status->hitType == 24){
			stoop = 0;
*/		}else if (this->status->attackType == 111){
//			stoop = this->status->pStatus * 50 + this->status->kStatus * 50 + this->status->gStatus * 50;
		}else if (this->status->attackType == -115){
			if (this->status->count > 8) stoop = this->status->pStatus * wes->weaponwPower * 48 + this->status->wStatus * wes->weaponwPower * 12;
			else stoop = this->status->pStatus * wes->weaponwPower * 72 + this->status->wStatus * wes->weaponwPower * 18;
		}else if (this->status->attackType == 117){
			stoop = this->status->hStatus * 200 + this->status->jStatus * 50;
/*		}else if (this->status->attackType == 118){
			stoop = 0;
		}else if (this->status->attackType == 120){
			stoop = 0;
*/		}else if (this->status->hitType == 41){
			stoop = (this->status->wStatusGet + this->status->tStatusGet) * wes->weapontPower * 1.8 * 50;
/*		}else if (this->status->attackType == 126){
			stoop = 0;
		}else if (this->status->attackType == 127){
			stoop = 0;
		}else if (this->status->attackType == 128){
			stoop = 0;
		}else if (this->status->attackType == 136){
			stoop = 0;
		}else if (this->status->hitType == 23){
			stoop = 0;
*/		}else if (this->status->attackType == 133){
			stoop = this->status->wStatus * wes->weaponwPower * 80;
		}else if (this->status->attackType == 138){
			stoop = (this->status->pStatus * 50 + this->status->kStatus * 50) * 1.5;
		}else if (this->status->attackType == 139){
			stoop = this->status->pStatus * 50 + this->status->eStatus * 25 + this->status->eMStatus * 25;
		}else if (this->status->attackType == -139){
			stoop = (this->status->pStatus * 40 + this->status->wStatus * 10 + this->status->eStatus * 25 + this->status->eMStatus * 25) * wes->weapontPower * 1.5;
		}else if (this->status->hitType == 34){
			stoop = this->status->tStatusGet * wes->weapontPower * 1.5 * 100;
		}else if (this->status->attackType == 154){
			stoop = this->status->pStatus * 250;
		}else if (this->status->attackType == -154){
			stoop = this->status->pStatus * wes->weaponwPower * 200 + this->status->wStatus * wes->weaponwPower * 50;
		}else if (this->status->attackType == 155){
			stoop = this->status->kStatus * 100;
		}else if (this->status->hitType == 43){
			stoop = (this->status->pStatusGet * 50 + this->status->tStatusGet * 100) * wes->weapontPower;
		}else if (this->status->hitType == 45){
			stoop = (this->status->tStatusGet * 50 + this->status->aStatusGet * 50 + this->status->gStatusGet * 50) * wes->weapontPower;
		}else if (this->status->attackType == 172){
			stoop = this->status->wStatus * wes->weaponwPower * 120;
		}else if (this->status->attackType == 173){
			stoop = this->status->pStatus * 75 + this->status->hStatus * 75;
		}else if (this->status->attackType == 174){
			stoop = this->status->pStatus * 85 + this->status->kStatus * 65;
		}else if (this->status->attackType == 175){
			stoop = this->status->pStatus * 100 + this->status->jStatus * 50;
		}else if (this->status->hitType == 36){
			stoop = (this->status->kStatusGet * 75 + this->status->tStatusGet * 75) * wes->weapontPower;
		}else if (this->status->attackType == 181){
			stoop = (this->status->pStatus * 120 + this->status->wStatus * 30);
		}else if (this->status->hitType == 38){
			stoop = (this->status->pStatusGet * 30 + this->status->tStatusGet * 120) * wes->weapontPower;
		}else if (this->status->attackType == 187){
			stoop = this->status->wStatus * 140 * wes->weapontPower;
		}else if (this->status->attackType == 188){
			stoop = (this->status->wStatus * 120 + this->status->hStatus * 40) * wes->weapontPower;
		}else if (this->status->attackType == 195){
			stoop = this->status->kStatus * 150;
		}else if (this->status->hitType == 54){
			stoop = (this->status->tStatusGet * 168 + this->status->pStatusGet * 42) * wes->weapontPower;
		}else if (this->status->attackType == 200){
			stoop = this->status->kStatus * 120;
		}else if (this->status->attackType == 206){
			stoop = this->status->wStatus * wes->weaponwPower * 150;
		}else if (this->status->hitType == 84){
			stoop = this->status->tStatusGet * wes->weapontPower * 220;
//		}else if (this->status->hitType == 73){
//			stoop = (this->status->tStatusGet * 156 + this->status->eMStatusGet * 52) * wes->weapontPower;
//		}else if (this->status->hitType == 77){
//			stoop = this->status->tStatusGet * 180 * wes->weapontPower;
		}
		stoop += 100;
		if (this->status->criticalHit) stoop *= 1.5;
		if ((this->status->patienceOn || this->status->patienceOnGet) && status->hitType != 3){	//我慢効果かがみ状態
			if (this->status->weaponType == 1) status->sufferStatus = this->status;
			else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
			if (status->hitType != 0 && status->hitType != 1 && status->hitType != 3 && status->hitType != 4 && status->hitType != 33 && status->hitType != 62) status->hitType = 22;
			else if (status->tumbleOn || status->stoopPoint == 0){
				status->hitType = 22;
				status->jumpStart = true;
			}else status->hitType = 3;
			if (status->hitType == 22 || !status->stickOn){
				status->takeStatus = NULL;
				status->takeType = 0;
				status->takeWeaponType = 0;
			}
			status->stoopPoint = 0;		//相手のかがみポイントを減らす
//					status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			short endurance = (320 - (status->eStatus + status->eMStatus / 4)) / 5;
			if (endurance < 0) endurance = 0;
			status->count = 40 + endurance;
			status->stoopCount = 40 + endurance;
			status->dashStopCount = 4;
			if (status->hitType == 22) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else if (this->status->takeWeaponType == 2) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//戸板
			else if (this->status->takeWeaponType == 3) sound[11]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//桶
			else if (this->status->takeWeaponType == 4) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//切り株
			else if (this->status->takeWeaponType == 5) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//岩
			else if (this->status->takeWeaponType == 6) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//大八車
			else if (this->status->takeWeaponType == 11) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//石ころ
			else if (this->status->takeWeaponType == 12) sound[16]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//長ドス
			else if (this->status->takeWeaponType == 13) sound[18]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//竹やり
			else if (this->status->takeWeaponType == 14) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//寸鉄
			else if (this->status->takeWeaponType == 15) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//分銅鎖
			else if (this->status->takeWeaponType == 16) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//焙烙玉
			else if (this->status->attackType == 118) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else if (this->status->attackType == 134) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else if (this->status->attackType == 146) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else if (this->status->weaponType == 16) sound[56]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else if (this->status->weaponType == 17) sound[56]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else sound[3]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			if (this->status->attackType == 146) status->stoopPoint = 0;
		}else if (this->status->hitType == 62 || ((this->status->attackType == 100 || this->status->attackType == 101 || this->status->attackType == 102 || this->status->attackType == 134) && this->status->count <= 2) || ((this->status->attackType == 115 || this->status->attackType == 116) && this->status->count <= 8) || this->status->attackType == 132 || this->status->attackType == 141 || this->status->hitType == 77 || this->status->attackType == 256){	//必殺技吹っ飛び
			//吹っ飛び状態小
			if (status->hitType == 0 || status->hitType == 1 || status->hitType == 3 || status->hitType == 4 || status->hitType == 33 || status->hitType == 62) status->jumpStart = true;
			if (this->status->weaponType == 1) status->sufferStatus = this->status;
			else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
			status->takeStatus = NULL;
			status->takeType = 0;
			status->takeWeaponType = 0;
			if (status->hitType != 15 && status->hitType != 16) status->hitType = 22;
//			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 0;
//			status->movestate = 0;
			if (this->status->attackType == 134 || this->status->attackType == 256) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}else if ((this->status->explosionOn && !this->status->bomberOnGet) || this->status->blowOnGet || this->status->attackType == 31 || this->status->attackType == -31 || this->status->attackType == 126 || this->status->attackType == 127 || this->status->attackType == -127 || this->status->attackType == 136 || this->status->attackType == -136 || (this->status->attackType == 139 && this->status->specialPower >= (double)(this->status->pStatus) * 1.1 + (double)(this->status->eStatus / 2) * 0.4 + (double)(this->status->eMStatus / 2) * 0.2 + 0.1) || (this->status->attackType == -139 && this->status->specialPower >= (double)(this->status->pStatus) * 0.9 + (double)(this->status->wStatus) * 0.2 + (double)(this->status->eStatus / 2) * 0.4 + (double)(this->status->eMStatus / 2) * 0.2 + 0.1) || 
		this->status->attackType == 142 || this->status->attackType == 177 || this->status->attackType == 178 || this->status->attackType == 180 || this->status->attackType == 182 || this->status->hitType == 53 || this->status->attackType == 198 || this->status->hitType == 58){		//必殺技
			//吹っ飛び状態横
			if (status->hitType == 0 || status->hitType == 1 || status->hitType == 3 || status->hitType == 4 || status->hitType == 33 || status->hitType == 62) status->jumpStart = true;
			if (this->status->weaponType == 1) status->sufferStatus = this->status;
			else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
			status->takeStatus = NULL;
			status->takeType = 0;
			status->takeWeaponType = 0;
			status->hitType = 23;
//			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 0;
//			status->movestate = 0;
			if (this->status->blowOnGet) sound[56]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else if (this->status->explosionOn) sound[56]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else if (this->status->attackType == 139 || this->status->attackType == -139) sound[44]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//オーラパンチ
			else sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			//ばく転首投げ習得
			if (!duelOn && this->status->party > 0){
				if (this->status->weaponType == 1 && this->status->specialdefault[151] == 0 && status->party < 0){
					if (this->status->attackType == 139) this->status->specialPoint[7]++;
					if (this->status->specialPoint[7] >= 4){
						this->status->special[151] = 2;
						this->status->specialdefault[151] = 2;
						this->status->learnedNum = 151;
						sound[38]->play(this->status->screenX + this->status->width, this->status->y, this->status->z, this->status->moveX, this->status->moveY, this->status->moveZ, false);
					}
				}
			}
		}else if (this->status->attackType == 130 || this->status->attackType == -130 || this->status->attackType == 165 || this->status->attackType == 186 || (this->status->attackType == 200 && this->status->count <= 30)){		//必殺技
			//吹っ飛び状態縦
			if (status->hitType != 35) status->jumpStart = true;
			if (this->status->weaponType == 1) status->sufferStatus = this->status;
			else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
			status->takeStatus = NULL;
			status->takeType = 0;
			status->takeWeaponType = 0;
			status->hitType = 35;
//			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 0;
//			status->movestate = 0;
			sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}else if (this->status->attackType == 179){		//必殺技
			//吹っ飛び状態Ｆ・シュタイナー投げられ
			if (status->hitType != 36) status->jumpStart = true;
			if (this->status->weaponType == 1) status->sufferStatus = this->status;
			else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
			if (this->status->attackType == 179){
				if (this->status->direc == 0) status->direc = 1;
				else status->direc = 0;
			}else{
				if (this->status->direc == 0) status->direc = 0;
				else status->direc = 1;
			}
			status->hitDirec = status->direc;
			status->takeStatus = NULL;
			status->takeType = 0;
			status->takeWeaponType = 0;
			status->hitType = 36;
//			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 0;
//			status->movestate = 0;
			status->movestateGet = this->status->movestate;
			status->tStatusGet = this->status->tStatus;
			status->aStatusGet = this->status->aStatus;
			status->jStatusGet = this->status->jStatus;
			status->holdStatus = this->status;
			sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}else if (this->status->attackType == 185){		//必殺技
			//吹っ飛び状態ちゃぶ台返し投げられ
			if (status->hitType != 38) status->jumpStart = true;
			if (this->status->weaponType == 1) status->sufferStatus = this->status;
			else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
			if (this->status->direc == 0) status->direc = 0;
			else status->direc = 1;
			status->hitDirec = status->direc;
			status->takeStatus = NULL;
			status->takeType = 0;
			status->takeWeaponType = 0;
			status->hitType = 38;
//			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 0;
//			status->movestate = 0;
			status->movestateGet = this->status->movestate;
			status->pStatusGet = this->status->pStatus;
			status->tStatusGet = this->status->tStatus;
			status->aStatusGet = this->status->aStatus;
			status->jStatusGet = this->status->jStatus;
			status->holdStatus = this->status;
			sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}else if (this->status->attackType == 168){		//必殺技
			//吹っ飛び状態Ｊ・スルー投げられ
			if (status->hitType != 43) status->jumpStart = true;
			if (this->status->weaponType == 1) status->sufferStatus = this->status;
			else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
			if (this->status->direc == 0) status->direc = 0;
			else status->direc = 1;
			status->hitDirec = status->direc;
			status->takeStatus = NULL;
			status->takeType = 0;
			status->takeWeaponType = 0;
			status->hitType = 43;
//			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 0;
//			status->movestate = 0;
			status->movestateGet = this->status->movestate;
			status->pStatusGet = this->status->pStatus;
			status->tStatusGet = this->status->tStatus;
			status->aStatusGet = this->status->aStatus;
			status->jStatusGet = this->status->jStatus;
			status->holdStatus = this->status;
			sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}else if ((this->status->explosionOn && this->status->bomberOnGet) || this->status->attackType == 129 || this->status->hitType == 55){		//必殺技
			//吹っ飛び状態横大
			if (status->hitType == 0 || status->hitType == 1 || status->hitType == 3 || status->hitType == 4 || status->hitType == 33 || status->hitType == 62) status->jumpStart = true;
			if (this->status->weaponType == 1) status->sufferStatus = this->status;
			else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
			status->takeStatus = NULL;
			status->takeType = 0;
			status->takeWeaponType = 0;
			status->hitType = 37;
//			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 0;
//			status->movestate = 0;
			if (this->status->explosionOn) sound[56]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}else if (this->status->attackType == 140 || this->status->hitType == 42 || this->status->hitType == 52){		//必殺技
			//吹っ飛び状態一周
			if (status->hitType == 0 || status->hitType == 1 || status->hitType == 3 || status->hitType == 4 || status->hitType == 33 || status->hitType == 62) status->jumpStart = true;
			if (this->status->weaponType == 1) status->sufferStatus = this->status;
			else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
			status->takeStatus = NULL;
			status->takeType = 0;
			status->takeWeaponType = 0;
			status->hitType = 48;
//			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 0;
//			status->movestate = 0;
			sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}else if (this->status->attackType == 19 || this->status->attackType == 107 || (this->status->attackType == 111 && this->status->count <= 24) || this->status->hitType == 44 || (this->status->attackType == 118 && this->status->count <= 16) || this->status->attackType == 119 || this->status->attackType == 123 || this->status->attackType == 128 || (this->status->hitType == 23 && this->status->weaponType > 1) || 
		this->status->attackType == 131 || this->status->attackType == 147 || this->status->attackType == 148 || this->status->attackType == 150 || this->status->attackType == 156 || this->status->attackType == 157 || this->status->attackType == 158 || this->status->attackType == 159 || this->status->attackType == 160 || this->status->attackType == -160 || this->status->attackType == 169 || this->status->attackType == 170 || this->status->hitType == 49 || this->status->attackType == 201 || this->status->attackType == 209 || this->status->hitType == 74 || this->status->hitType == 83){		//必殺技
			//吹っ飛び状態
			if (status->hitType == 0 || status->hitType == 1 || status->hitType == 3 || status->hitType == 4 || status->hitType == 33 || status->hitType == 62) status->jumpStart = true;
			if (this->status->weaponType == 1) status->sufferStatus = this->status;
			else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
			status->takeStatus = NULL;
			status->takeType = 0;
			status->takeWeaponType = 0;
			if (status->hitType != 15 && status->hitType != 16) status->hitType = 2;
//			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 0;
//			status->movestate = 0;
			if (this->status->attackType == 128) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else if (this->status->attackType == 118) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else if (this->status->attackType != 123) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}else if (this->status->hitType == 70 || this->status->hitType == 72 || this->status->attackType == 109 || (this->status->hitType == 24 && this->status->weaponType > 1) || this->status->attackType == 114 || this->status->attackType == -114 || this->status->attackType == 120 || this->status->attackType == 125 || this->status->attackType == 149 || this->status->hitType == 51 || (this->status->hitType == 27 && this->status->weaponType > 1) || this->status->hitType == 50 || attackType == 167 || this->status->attackType == 184 || 
		(this->status->hitType == 28 && this->status->weaponType > 1) || (this->status->hitType == 29 && this->status->weaponType > 1) || this->status->hitType == 39 || this->status->hitType == 46 || this->status->hitType == 47 || this->status->hitType == 59 || this->status->hitType == 60 || this->status->hitType == 66 || this->status->hitType == 73 || this->status->hitType == 79 || this->status->hitType == 80 || this->status->hitType == 81 || this->status->hitType == 82 || this->status->attackType == 255){		//必殺技
			//吹っ飛び状態大
			if (status->hitType == 0 || status->hitType == 1 || status->hitType == 3 || status->hitType == 4 || status->hitType == 33 || status->hitType == 62) status->jumpStart = true;
			if (this->status->weaponType == 1) status->sufferStatus = this->status;
			else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
			status->takeStatus = NULL;
			status->takeType = 0;
			status->takeWeaponType = 0;
			status->hitType = 24;
//			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 0;
//			status->movestate = 0;
			if (this->status->attackType == 128) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}else if (this->status->attackType == 152){		//必殺技
			//ダブルラリアット吹っ飛び状態
			if (status->hitType == 0 || status->hitType == 1 || status->hitType == 3 || status->hitType == 4 || status->hitType == 33 || status->hitType == 62) status->jumpStart = true;
			if (this->status->weaponType == 1) status->sufferStatus = this->status;
			else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
			status->takeStatus = NULL;
			status->takeType = 0;
			status->takeWeaponType = 0;
			status->hitType = 63;
//			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 0;
//			status->movestate = 0;
			sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}else if (this->status->hitType == 26 && this->status->weaponType > 1){		//必殺技
			//当たり状態
			if (this->status->weaponType == 1) status->sufferStatus = this->status;
			else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
			if (status->hitType != 15 && status->hitType != 16) status->hitType = 1;
			if (status->carelessOn){
				status->takeStatus = NULL;
				status->takeType = 0;
				status->takeWeaponType = 0;
			}
//			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 8;
//			status->movestate = 0;
			sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}else if ((this->status->attackType == 171 || this->status->attackType == -171) && (this->status->count > 26 || this->status->count <= 16)){		//必殺技
			//当たり状態
			if (status->hitType != 15 && status->hitType != 16) status->hitType = 77;
			if (status->carelessOn){
				status->takeStatus = NULL;
				status->takeType = 0;
				status->takeWeaponType = 0;
			}
//			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 40;
//			status->movestate = 0;
			status->moveX = 0.0;
			status->moveY = 0.0;
			status->moveZ = 0.0;
			sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}else if (this->status->attackType == 171 || this->status->attackType == -171){		//必殺技
			//叩き付け吹っ飛び状態
			if (this->status->weaponType == 1) status->sufferStatus = this->status;
			else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
			status->takeStatus = NULL;
			status->takeType = 0;
			status->takeWeaponType = 0;
			if (status->hitType != 15 && status->hitType != 16) status->hitType = 39;
			status->count = 8;
//			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
//			status->movestate = 0;
			sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}else if ((this->status->hitType == 13 || this->status->hitType == 10 || this->status->hitType == 20 || this->status->hitType == 34 || this->status->hitType == 45 || this->status->hitType == 68) && this->status->weaponType == 1){		//強制吹っ飛び処理
			if (status->hitType == 0 || status->hitType == 1 || status->hitType == 3 || status->hitType == 4 || status->hitType == 33 || status->hitType == 62) status->jumpStart = true;
			if (this->status->weaponType == 1) status->sufferStatus = this->status;
			else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
			status->takeStatus = NULL;
			status->takeType = 0;
			status->takeWeaponType = 0;
			if (status->hitType != 15 && status->hitType != 16){
				if (this->status->criticalHit) status->hitType = 24;
				else status->hitType = 2;
			}
//			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 0;
//			status->movestate = 0;
			if (this->status->attackType == 118) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else if (this->status->attackType == 134) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else if (this->status->attackType == 139 || this->status->attackType == -139) sound[44]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//オーラパンチ
			else if (this->status->weaponType == 16) sound[56]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else if (this->status->weaponType == 17) sound[56]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			else sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}else if (this->status->movestate == 2 || this->status->movestate == 4 || this->status->movestateGet == 4 || this->status->hitType == 14 || this->status->hitType == 15 || this->status->hitType == 16 || ((this->status->hitType == 13 || this->status->hitType == 10 || this->status->hitType == 20 || this->status->hitType > 41) && this->status->weaponType != 1) || (this->status->movestate == 4 && this->status->attackType == 146) || this->status->attackType == 106 || this->status->attackType == 117 || this->status->attackType == 154){		//ダッシュヒット等のけぞり処理
			if (this->status->movestateGet == 2) stoop = stoop * (2.0 + (double)(this->status->aStatusGet / 100.0));
			else if (this->status->movestateGet == 3 || this->status->movestateGet == 5) stoop = stoop * (1.3 + (double)(this->status->jStatusGet / 100.0));
			else if (this->status->movestateGet == 4 || this->status->movestateGet == 6) stoop = stoop * (3.0 + (double)(this->status->aStatusGet / 100.0) + (double)(this->status->jStatusGet / 100.0));
			else if (this->status->movestate == 2) stoop = stoop * (2.0 + (double)(this->status->aStatus / 100.0));
			else if (this->status->movestate == 3 || this->status->movestate == 5) stoop = stoop * (1.3 + (double)(this->status->jStatus / 100.0));
			else if (this->status->movestate == 4 || this->status->movestate == 6) stoop = stoop * (3.0 + (double)(this->status->aStatus / 100.0) + (double)(this->status->jStatus / 100.0));
			stoop = (pow(stoop, 0.6) / pow(status->hStatus + 1, 0.2)) / 2;	//実かがみ値計算
			if (this->status->attackType == 139 && this->status->specialPower >= (double)(this->status->pStatus) * 1.1 + (double)(this->status->eStatus / 2) * 0.4 + (double)(this->status->eMStatus / 2) * 0.2 - 0.1) status->stoopPoint = 0;	//オーラパンチ
			else if (this->status->attackType == -139 && this->status->specialPower >= (double)(this->status->pStatus) * 0.9 + (double)(this->status->wStatus) * 0.2 + (double)(this->status->eStatus / 2) * 0.4 + (double)(this->status->eMStatus / 2) * 0.2 - 0.1) status->stoopPoint = 0;	//オーラパンチ
			else status->stoopPoint -= stoop;		//相手のかがみポイントを減らす
			status->stoop = stoop;
			status->stoopCount = 720;			//かがみ状態からの回復までのカウントを設定
			//のけぞり後退状態
			if (status->stoopPoint > 0){
				if (this->status->weaponType == 1) status->sufferStatus = this->status;
				else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
				if (status->attackType != 111 && status->attackType != 123 && status->attackType != 132 && !(status->takeType >= 142 && status->takeType <= 148)){
					if (status->hitType != 15 && status->hitType != 16){
						if (status->hitType != 0 && status->hitType != 1 && status->hitType != 3 && status->hitType != 4 && status->hitType != 33 && status->hitType != 62) status->hitType = 22;
						else status->hitType = 4;
					}
//					status->attackType = 0;
					status->attackWait = 0;
					status->attackWaitCount = 0;
					status->count = 10;
//					status->movestate = 0;
					if (status->carelessOn){
						status->takeStatus = NULL;
						status->takeType = 0;
						status->takeWeaponType = 0;
					}
				}
				if (this->status->takeWeaponType == 2) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//戸板
				else if (this->status->takeWeaponType == 3) sound[11]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//桶
				else if (this->status->takeWeaponType == 4) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//切り株
				else if (this->status->takeWeaponType == 5) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//岩
				else if (this->status->takeWeaponType == 6) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//大八車
				else if (this->status->takeWeaponType == 11) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//石ころ
				else if (this->status->takeWeaponType == 12) sound[16]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//長ドス
				else if (this->status->takeWeaponType == 13) sound[18]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//竹やり
				else if (this->status->takeWeaponType == 14) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//寸鉄
				else if (this->status->takeWeaponType == 15) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//分銅鎖
				else if (this->status->takeWeaponType == 16) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//焙烙玉
				else if (this->status->attackType == 118) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else if (this->status->attackType == 134) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else if (this->status->attackType == 146) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				if (this->status->attackType == 146) status->stoopPoint = 0;
			//吹っ飛び状態
			}else{
				if (status->hitType == 0 || status->hitType == 1 || status->hitType == 3 || status->hitType == 4 || status->hitType == 33 || status->hitType == 62) status->jumpStart = true;
				if (this->status->weaponType == 1) status->sufferStatus = this->status;
				else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
				status->takeStatus = NULL;
				status->takeType = 0;
				status->takeWeaponType = 0;
				if (status->hitType != 15 && status->hitType != 16){
					if (this->status->criticalHit) status->hitType = 24;
					else status->hitType = 2;
				}
				if (stoop >= 150) status->highDamageOn = true;
//				status->attackType = 0;
				status->attackWait = 0;
				status->attackWaitCount = 0;
				status->count = 0;
//				status->movestate = 0;
				if (this->status->attackType == 118) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else if (this->status->attackType == 134) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else if (this->status->attackType == 139 || this->status->attackType == -139) sound[44]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//オーラパンチ
				else if (this->status->attackType == 146) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else if (this->status->weaponType == 16) sound[56]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else if (this->status->weaponType == 17) sound[56]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}
		}else{		//通常ヒットかがみ処理
			//吹っ飛び状態中等はキャンセル
			if (status->hitType == 2 || status->hitType == 15 || status->hitType == 16 || status->hitType == 22 || status->hitType == 23 || status->hitType == 24 || status->hitType == 28 || status->hitType == 29 || status->hitType == 30 || status->hitType == 31){
				if (this->status->takeWeaponType == 2) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//戸板
				else if (this->status->takeWeaponType == 3) sound[11]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//桶
				else if (this->status->takeWeaponType == 4) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//切り株
				else if (this->status->takeWeaponType == 5) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//岩
				else if (this->status->takeWeaponType == 6) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//大八車
				else if (this->status->takeWeaponType == 11) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//石ころ
				else if (this->status->takeWeaponType == 12) sound[16]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//長ドス
				else if (this->status->takeWeaponType == 13) sound[18]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//竹やり
				else if (this->status->takeWeaponType == 14) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//寸鉄
				else if (this->status->takeWeaponType == 15) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//分銅鎖
				else if (this->status->takeWeaponType == 16) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//焙烙玉
				else if (this->status->attackType == 118) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else if (this->status->attackType == 128) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else if (this->status->attackType == 134) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else if (this->status->weaponType == 16) sound[56]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else if (this->status->weaponType == 17) sound[56]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else sound[3]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}else if (status->stoopPoint > 0 && (this->status->attackType != 139 || (this->status->attackType == 139 && this->status->specialPower < (double)(this->status->pStatus) * 1.1 + (double)(this->status->eStatus / 2) * 0.4 + (double)(this->status->eMStatus / 2) * 0.2 - 0.1)) && (this->status->attackType != -139 || (this->status->attackType == -139 && this->status->specialPower < (double)(this->status->pStatus) * 0.9 + (double)(this->status->wStatus) * 0.2 + (double)(this->status->eStatus / 2) * 0.4 + (double)(this->status->eMStatus / 2) * 0.2 - 0.1))){
				//ジャンプ状態
				if (this->status->movestate == 3 || this->status->movestate == 5) stoop = stoop * (1.3 + (double)(this->status->jStatus / 100.0));
				stoop = (pow(stoop, 0.6) / pow(status->hStatus + 1, 0.2)) / 2;	//実かがみ値計算
				status->stoopPoint -= stoop;		//相手のかがみポイントを減らす
				status->stoop = stoop;
				status->stoopCount = 720;			//かがみ状態からの回復までのカウントを設定
				//当たり状態
				if (status->stoopPoint > 0 && this->status->attackType != 146){
					if (status->attackType != 111 && status->attackType != 123 && status->attackType != 132 && !(status->takeType >= 142 && status->takeType <= 148)){
						if (status->hitType != 0 && status->hitType != 1 && status->hitType != 3 && status->hitType != 4 && status->hitType != 33 && status->hitType != 62) status->hitType = 22;
						else status->hitType = 1;
//						status->attackType = 0;
						status->attackWait = 0;
						status->attackWaitCount = 0;
						status->count = 8;
//						status->movestate = 0;
						if (status->carelessOn){
							status->takeStatus = NULL;
							status->takeType = 0;
							status->takeWeaponType = 0;
						}
					}
					if (this->status->takeWeaponType == 2) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//戸板
					else if (this->status->takeWeaponType == 3) sound[11]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//桶
					else if (this->status->takeWeaponType == 4) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//切り株
					else if (this->status->takeWeaponType == 5) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//岩
					else if (this->status->takeWeaponType == 6) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//大八車
					else if (this->status->takeWeaponType == 11) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//石ころ
					else if (this->status->takeWeaponType == 12) sound[16]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//長ドス
					else if (this->status->takeWeaponType == 13) sound[18]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//竹やり
					else if (this->status->takeWeaponType == 14) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//寸鉄
					else if (this->status->takeWeaponType == 15) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//分銅鎖
					else if (this->status->takeWeaponType == 16) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//焙烙玉
					else if (this->status->attackType == 118) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
					else if (this->status->attackType == 134) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
					else sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				//かがみ状態
				}else{
					if (this->status->weaponType == 1) status->sufferStatus = this->status;
					else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
					if (status->hitType != 0 && status->hitType != 1 && status->hitType != 3 && status->hitType != 4 && status->hitType != 33 && status->hitType != 62) status->hitType = 22;
					else status->hitType = 3;
					if (status->hitType == 22 || !status->stickOn){
						status->takeStatus = NULL;
						status->takeType = 0;
						status->takeWeaponType = 0;
					}
//					status->attackType = 0;
					status->attackWait = 0;
					status->attackWaitCount = 0;
					status->count = 40;
					status->stoopCount = 40;
					status->dashStopCount = 4;
					if (this->status->takeWeaponType == 2) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//戸板
					else if (this->status->takeWeaponType == 3) sound[11]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//桶
					else if (this->status->takeWeaponType == 4) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//切り株
					else if (this->status->takeWeaponType == 5) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//岩
					else if (this->status->takeWeaponType == 6) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//大八車
					else if (this->status->takeWeaponType == 11) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//石ころ
					else if (this->status->takeWeaponType == 12) sound[16]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//長ドス
					else if (this->status->takeWeaponType == 13) sound[18]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//竹やり
					else if (this->status->takeWeaponType == 14) sound[2]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//寸鉄
					else if (this->status->takeWeaponType == 15) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//分銅鎖
					else if (this->status->takeWeaponType == 16) sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);		//焙烙玉
					else if (this->status->attackType == 118) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
					else if (this->status->attackType == 134) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
					else if (this->status->attackType == 146) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
					else if (this->status->weaponType == 16) sound[56]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
					else if (this->status->weaponType == 17) sound[56]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
					else sound[3]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
					if (this->status->attackType == 146) status->stoopPoint = 0;
				}
			}else{
				//吹っ飛び状態
				if (this->status->movestate == 3 || this->status->movestate == 5) stoop = stoop * (1.3 + (double)(this->status->jStatus / 100.0));
				stoop = (pow(stoop, 0.6) / pow(status->hStatus + 1, 0.2)) / 2;	//実かがみ値計算
				if (status->hitType == 0 || status->hitType == 1 || status->hitType == 3 || status->hitType == 4 || status->hitType == 33 || status->hitType == 62) status->jumpStart = true;
				if (this->status->weaponType == 1) status->sufferStatus = this->status;
				else if (this->status->weaponType >= 2) status->sufferStatus = this->status->holdStatus;
				status->takeStatus = NULL;
				status->takeType = 0;
				status->takeWeaponType = 0;
				if (status->hitType != 15 && status->hitType != 16){
					if (this->status->criticalHit) status->hitType = 24;
					else status->hitType = 22;
				}
				if (stoop >= 80) status->highDamageOn = true;
//				status->attackType = 0;
				status->attackWait = 0;
				status->attackWaitCount = 0;
				status->count = 0;
//				status->movestate = 0;
				if (this->status->attackType == 118) sound[7]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else if (this->status->attackType == 134) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else if (this->status->attackType == 139 || this->status->attackType == -139) sound[44]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);	//オーラパンチ
				else if (this->status->attackType == 146) sound[27]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else if (this->status->weaponType == 16) sound[56]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else if (this->status->weaponType == 17) sound[56]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				else sound[4]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			}
		}
		//多段ヒット系の感情遷移の調整
		if (((this->status->attackType == 100 || this->status->attackType == -100 || this->status->attackType == 101 || this->status->attackType == 102 || this->status->attackType == 103 || this->status->attackType == 104 || this->status->attackType == -104 || this->status->attackType == 134) && this->status->count > 2) || 
		((this->status->attackType == 108 || this->status->attackType == -108 || this->status->attackType == 116) && this->status->count > 6) || 
		((this->status->attackType == 115 || this->status->attackType == -115) && this->status->count > 8) || 
		(this->status->attackType == 141 && this->status->count > 12) || 
		((this->status->attackType == 171 || this->status->attackType == -171) && this->status->count > 26) || 
		((this->status->attackType == 160 || this->status->attackType == -160) && this->status->count > 30) || 
		(this->status->attackType == 131 && this->status->count <= 8) || 
		(this->status->attackType == 118 && this->status->count <= 16) || 
		(this->status->attackType == 119 && this->status->count <= 18) || 
		(this->status->attackType == 172 && this->status->count <= 24) || 
		(this->status->attackType == 111 && this->status->count <= 30) || 
		((this->status->attackType == 158 || this->status->attackType == 173) && this->status->count <= 44)){
			status->angryCount--;
			status->depressiveCount--;
		}
	}
	//ゼットシュート習得
	if (!duelOn && this->status->weaponType == 1 && this->status->specialdefault[148] == 0){
		if (this->status->specialPoint[4] >= 30){
			this->status->special[148] = 2;
			this->status->specialdefault[148] = 2;
			this->status->learnedNum = 148;
			sound[38]->play(this->status->screenX + this->status->width, this->status->y, this->status->z, this->status->moveX, this->status->moveY, this->status->moveZ, false);
		}
	}
	
	
	return;
}




//爆風状態初期化
void HitSphere::BlastInit(
		Status *status		//相手の情報
	)
{
	status->breathOn = false;
	if (status->weaponType >= 2){		//武器を攻撃した状態
		this->status->attackHit = false;
			if (status->weaponType == 2){		//戸板
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 3){		//桶
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 4){		//切り株
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->rollOn = false;	//転がり解除
				status->turn = 0;	//転がり時の回転を戻す
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 5){		//岩
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(4.0 + damagePoint / 8);
				else status->moveX = 4.0 + damagePoint / 8;
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
				status->count = 6;
			}else if (status->weaponType == 6){		//大八車
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 11){		//石ころ
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 12){		//長ドス
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 13){		//竹やり
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 14){		//寸鉄
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 15){		//分銅鎖
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 16){		//焙烙玉
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(4.0 + damagePoint / 8);
				else status->moveX = 4.0 + damagePoint / 8;
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
			}else if (status->weaponType == 17){		//花火
				status->hitType = 19;
				if (status->hitDirec == 1) status->moveX = -(8.0 + damagePoint / 4);
				else status->moveX = 8.0 + damagePoint / 4;
				status->holdStatus = this->status;	//攻撃した相手のキャラ取得
				status->rollOn = true;
			}
	}else if (status->hitType == 11 || status->hitType == 32){		//ダウン状態
		status->count = 8;
	}else if (status->hitType == 12){		//持ち上げられ状態
	}else if (status->hitType == 44){		//人間魚雷状態
		status->hitType = 11;
		status->count = 8;
		status->downfreezeOn = false;
	//ヒット状態
	}else{
		if (this->status->attackType == 198 || this->status->hitType == 58){		//必殺技
			//吹っ飛び状態横
			if (status->hitType == 0 || status->hitType == 1 || status->hitType == 3 || status->hitType == 4 || status->hitType == 33) status->jumpStart = true;
			status->takeStatus = NULL;
			status->takeType = 0;
			status->takeWeaponType = 0;
			status->hitType = 23;
			status->attackType = 0;
			status->attackWait = 0;
			status->attackWaitCount = 0;
			status->count = 0;
			status->movestate = 0;
		}
	}
	
	
	return;
}


//当たり判定領域描画
bool HitSphere::Draw(
		HDC hdcSurface
	)
{
	//順当たり判定領域
	hpen = CreatePen(PS_SOLID, 2, RGB(255, 0, 0));
	SelectObject(hdcSurface, GetStockObject(NULL_BRUSH));
	SelectObject(hdcSurface, hpen);
	if (status->screenX + xord + widthord * 2.0 - status->x >= 0.0 && y - z >= 0.0){
		Rectangle(hdcSurface, status->screenX + xord - status->x + 1, y - z - height * 2.0 + 1, status->screenX + xord + widthord * 2.0 - status->x, y - z);
	}
	DeleteObject(hpen);
	//逆当たり判定領域
	hpen = CreatePen(PS_SOLID, 2, RGB(255, 255, 0));
	SelectObject(hdcSurface, GetStockObject(NULL_BRUSH));
	SelectObject(hdcSurface, hpen);
	if (status->screenX + xord + widthord * 2.0 - status->x >= 0.0 && y - z >= 0.0){
		Rectangle(hdcSurface, status->screenX + xopp - status->x + 1, y - z - height * 2.0 + 1, status->screenX + xopp + widthopp * 2.0 - status->x, y - z);
	}
	DeleteObject(hpen);
	//奥行き当たり判定領域
	hpen = CreatePen(PS_SOLID, 2, RGB(0, 0, 255));
	SelectObject(hdcSurface, GetStockObject(NULL_BRUSH));
	SelectObject(hdcSurface, hpen);
	if (status->screenX + (xord + xopp) / 2 + widthord + widthopp - status->x >= 0.0 && y + depth >= 0.0){
		Rectangle(hdcSurface, status->screenX + (xord + xopp) / 2 - status->x + 1, y - depth + 1, status->screenX + (xord + xopp) / 2 + widthord + widthopp - status->x, y + depth);
	}
	DeleteObject(hpen);
/*	for (int i = 0;i < sph.size();i++){
		hbrush = CreateSolidBrush(RGB(0, 255, 0));
		SelectObject(hdcSurface, hbrush);
		SelectObject(hdcSurface, GetStockObject(NULL_PEN));
		Rectangle(hdcSurface, screenX + sph[0]->x - status->x, sph[0]->y - sph[0]->z - sph[0]->height * 2, screenX + sph[0]->x + sph[0]->width * 2.0 - status->x + 1, sph[0]->y - sph[0]->z + 1);
		sph[i]->Check(status);
		DeleteObject(hbrush);
	}
*/
}

//当たり判定領域描画
bool HitSphere::TransDraw(
		HDC hdcSurface
	)
{
	Draw(hdcSurface);
}

void HitSphere::Text(
		CText2D &m_Text			//テキスト
	)
{
	m_Text.Begin();
//	m_Text.Draw(300, 0, 0xffffffff, "wes->width = %d", wes->width);
//	m_Text.Draw(300, 15, 0xffffffff, "takeWeaponType = %d", status->takeWeaponType);
//	m_Text.Draw(300, 30, 0xffffffff, "gapx = %f", gapx);
	m_Text.End();
}

HitSphere::~HitSphere()
{
	if (this->status) this->status->paralyzeOnGet = false;
	if (this->status) this->status->wrathOnGet = false;
}


//====================================================================
//			DamageChara クラスの実装
//====================================================================
DamageChara::DamageChara(
		Status *status,
		HDC &hdcDamage,				//画像のデバイス
		HDC &hdcDamageMask,				//マスク画像のデバイス
		BITMAP &damagebmp			//画像データ構造体
	)
{
	damagePoint = (int)(status->damagePoint);
	this->status = status;
	this->hdcDamage = hdcDamage;				//画像のデバイス
	this->hdcDamageMask = hdcDamageMask;				//画像のデバイス
	this->damagebmp = damagebmp;			//画像データ構造体
	rize = 0;
	deleteCall = false;
}

bool DamageChara::Check(
		Status *status		//相手の情報
	)
{
}

bool DamageChara::Move(			//領域移動
	)
{
	rize += 1;								//徐々に上昇する
	if (rize > 32) deleteCall = true;		//削除要求
}


//ダメージ描画
bool DamageChara::Draw(
		HDC hdcSurface
	)
{
	if (!deleteCall){
		int dp = damagePoint;
		for (int i = 0;1;i++){
			if (status->screenX + (- i * 8 + 9) * 2 + 8 * 2 >= 0.0 && status->y - status->z - rize - 40 * 2 + 8 * 2 >= 0.0){
				BitBlt(hdcSurface, status->screenX + (- i * 8 + 9) * 2, status->y - status->z - rize - 40 * 2, 8 * 2, 8 * 2, hdcDamageMask, (dp % 10) * 8 * 2, 0, SRCPAINT);
				BitBlt(hdcSurface, status->screenX + (- i * 8 + 9) * 2, status->y - status->z - rize - 40 * 2, 8 * 2, 8 * 2, hdcDamage, (dp % 10) * 8 * 2, 0, SRCAND);
			}
			dp = dp / 10;
			if (dp == 0) break;
		}
	}
}


//ダメージトランス描画
bool DamageChara::TransDraw(
		HDC hdcSurface
	)
{
	if (!deleteCall){
		int dp = damagePoint;
		for (int i = 0;1;i++){
			if (status->screenX + (- i * 8 + 9) * 2 + 8 * 2 >= 0.0 && status->y - status->z - rize - 40 * 2 + 8 * 2 >= 0.0){
				TransparentBlt(
					hdcSurface, status->screenX + (- i * 8 + 9) * 2, status->y - status->z - rize - 40 * 2, 8 * 2, 8 * 2,
					hdcDamage, (dp % 10) * 8 * 2, 0, 8 * 2, 8 * 2,
					RGB(0, 200, 200)
				);
			}
			dp = dp / 10;
			if (dp == 0) break;
		}
	}
}

void DamageChara::Text(
		CText2D &m_Text			//テキスト
	)
{
}
DamageChara::~DamageChara()
{
}

//====================================================================
//			FinishSphere クラスの実装
//====================================================================
FinishSphere::FinishSphere(
		Status *status
	)
{
	this->status = status;
	gapx = 15.0;
	gapy = 0.0;
	gapz = -8.0;
	width = 47.0;
	depth = 8.0;
	height = 48.0;
	x = status->x - gapx * 2.0;
	y = status->y + gapy * 2.0;
	z = status->z + gapz * 2.0;
}

bool FinishSphere::Check(
		Status *status		//相手の情報
	)
{
	if ((this->status != status) && 			//自分自身との当たり判定は除去
	(status->x < x + width * 2.0) && (status->x + status->width * 2.0 > x) &&		//基点は左端
	(status->y - status->depth < y + depth) && (status->y + status->depth > y - depth) &&		//基点は中心
	(status->z < z + height * 2.0) && (status->z + status->height * 2.0 > z)){				//基点は底辺
		status->finishOn = true;
	}
}

bool FinishSphere::Move(
	)
{
	x = status->x - gapx * 2.0;
	y = status->y + gapy * 2.0;
	z = status->z + gapz * 2.0;
}

bool FinishSphere::Draw(
		HDC hdcSurface
	)
{
	//フィニッシュ攻撃出現判定領域
	hpen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
	SelectObject(hdcSurface, GetStockObject(NULL_BRUSH));
	SelectObject(hdcSurface, hpen);
	if (status->screenX + x + width * 2.0 - status->x >= 0.0 && y - z >= 0.0){
		Rectangle(hdcSurface, status->screenX + x - status->x + 1, y - z - height * 2.0 + 1, status->screenX + x + width * 2.0 - status->x, y - z);
	}
	DeleteObject(hpen);
}

bool FinishSphere::TransDraw(
		HDC hdcSurface
	)
{
	Draw(hdcSurface);
}

//====================================================================
//			GuardSphere クラスの実装
//====================================================================
GuardSphere::GuardSphere(
		Status *status,
		int guardCount
	)
{
/*		string strss;
		strss = "GuardSphereStart";
		fo.open("Datas/logstg.txt");
		fo.write(strss.c_str(), strss.size());
		fo.close();
*/	this->status = status;
	xord = 0.0, xopp = 0.0;
	widthord = 0.0, widthopp = 0.0;
	guardDecrease = 0.0;
	guardPoint = 0.0;
	guard = 0.0;
	attackType = status->attackType;
	direc = status->direc;
	if (attackType == 167) count = 64;
	ats = new AttackStatus(status, status->attackType, status->hitType, status->weaponType);
	wes = new WeaponStatus(status->weaponType, status->takeWeaponType);
	if (status->hitType == 28 || status->attackType == 155 || status->attackType == 158){
		wes->gapx = 0.0;
		wes->gapy = 0.0;
		wes->gapz = 0.0;
		wes->width = 0.0;
		wes->depth = 0.0;
		wes->height = 0.0;
	}
	if (status->attackType == 6){		//持ち上げ投げ判定
		wes->weaponwPower = 1.0;
		wes->weapontPower = 1.0;
		wes->gapx = 0.0;
		wes->gapy = 0.0;
		wes->gapz = 0.0;
		wes->width = 0;
		wes->depth = 0;
		wes->height = 0;
	}

	gapx = ats->gapx + wes->gapx + wes->width + 1.0;
	gapy = ats->gapy + wes->gapy + fabs(status->moveY) * 3.0;
	gapz = ats->gapz + wes->gapz - 1.0;
	//ジャイアントスイング等時（Moveでの設定も忘れずに）
	if (status->attackType == 7 || status->attackType == 8 || status->attackType == 104 || status->attackType == -104 || status->attackType == 109 || status->attackType == 118 || status->attackType == 119 || status->attackType == 141){
		widthord = ats->widthord + ats->widthopp + wes->width + 1.0;
		widthopp = widthord;
	}else if (attackType == 167){			//真空斬り判定
		gapx = ats->gapx + wes->gapx + wes->width + 1.0 + (status->wStatus * 3.0 + status->eMStatus) * 32.0 / 20.0;
		widthord = ats->widthord + wes->width + 1.0 + (status->wStatus * 3.0 + status->eMStatus) * 32.0 / 20.0;
		widthopp = ats->widthopp + 1.0;
	}else{
		widthord = ats->widthord + wes->width + 1.0;
		widthopp = ats->widthopp + 1.0;
	}
	depth = ats->depth + wes->depth + 1.0;
	height = ats->height + wes->height + 2.0 + fabs(status->moveZ) * 3.0;
	//左向きの場合
	if (status->direc == 0){
		xord = status->x - gapx * 2.0;
		xopp = status->x + (- gapx + widthord) * 2.0;
		if (status->moveX < 0){		//左移動時
			xord += status->moveX * 6.0;
			widthord += fabs(status->moveX) * 3.0;
		}else{						//右移動時
			widthopp += fabs(status->moveX) * 3.0;
		}
	//右向きの場合
	}else{
		xord = status->x + (status->widthdefault + gapx - widthord) * 2.0;
		xopp = status->x + (status->widthdefault + gapx - widthord - widthopp) * 2.0;
		if (status->moveX > 0){		//右移動時
			widthord += fabs(status->moveX) * 3.0;
		}else{						//左移動時
			xopp += status->moveX * 6.0;
			widthopp += fabs(status->moveX) * 3.0;
		}
	}
	if (status->attackType == 123){	//ビッグバング
		//左向きの場合
		if (status->direc == 0){
			xord = 0.0;
			xopp = status->x + 16.0;
			widthord = (status->x + 16.0) / 2.0;
			widthopp = (-16.0 + status->topographyWidth * 16.0 - status->x) / 2.0;
		//右向きの場合
		}else{
			xord = status->x + 16.0;
			xopp = 0.0;
			widthord = (-16.0 + status->topographyWidth * 16.0 - status->x) / 2.0;
			widthopp = (status->x + 16.0) / 2.0;
		}
		gapz = -256.0;
		depth = status->topographyDepth * 4.0;
		height = 512.0;
	}else if (status->attackType == 139 || status->attackType == -139){	//オーラパンチ
		//左向きの場合
		if (status->direc == 0){
			xord = -status->outsideLeft * 16.0;
			xopp = status->x + 16.0;
			widthord = (status->x + status->outsideLeft * 16.0 + 16.0) / 2.0;
			widthopp = 8.0;
		//右向きの場合
		}else{
			xord = status->x + 16.0;
			xopp = status->x - 2.0;
			widthord = (-16.0 + status->topographyWidth * 16.0 - status->x) / 2.0;
			widthopp = 8.0;
		}
		gapz = 4.0;
		depth = 12.0;
		height = 30.0;
		gapx += 1.0;
		gapy += fabs(status->moveY) * 3.0;
		gapz += -1.0;
		widthopp += 1.0;
		depth += 1.0;
		height += 2.0 + fabs(status->moveZ) * 3.0;
	}
	y = status->y + gapy * 2.0;
	if (attackType == 167) z = status->topographyZ + gapz * 2.0 + 8.0;
	else z = status->z + gapz * 2.0;
	if (status->moveZ <= 0 && attackType != 167) z += status->moveZ * 6.0;
	//ガードポイント初期化
	if (status->attackType == 1 || status->attackType == 3 || status->attackType == 30){			//パンチ判定
		guardPoint = (double)(status->pStatus);
	}else if (status->attackType == 2 || status->attackType == 4 || status->attackType == 27){			//キック判定
		guardPoint = (double)(status->kStatus);
	}else if (status->attackType == 5 || status->attackType == 18){			//持ち上げ叩き判定
		guardPoint = (double)(status->wStatus);
	}else if (status->attackType == 6){			//持ち上げ投げ判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 13 || status->hitType == 10 || status->hitType == 20){			//持ち上げ投げられ判定
		guardPoint = (double)(status->tStatusGet);
	}else if (status->attackType == 7 || status->attackType == 8){			//ジャイアントスイング判定
		guardPoint = (double)(status->wStatus);
	}else if (status->attackType == 12){			//持ち上げ投げ上げ判定
		guardPoint = (double)(status->tStatus);
	}else if (status->attackType == 13){			//持ち上げ叩き付け判定
		guardPoint = (double)(status->wStatus);
	}else if (status->attackType == 17){			//ストンピング判定
		guardPoint = (double)(this->status->kStatus) * 0.5 + (double)(this->status->jStatus) * 0.5;
	}else if (status->hitType == 14){			//ジャイアントスイング投げられ判定
		guardPoint = (double)(status->tStatusGet);
	}else if (status->hitType == 15){			//持ち上げ投げ上げられ判定
		guardPoint = (double)(status->tStatusGet);
	}else if (status->hitType == 16){			//持ち上げ叩き付けられ判定
		guardPoint = (double)(status->wStatusGet);
	}else if (status->hitType == 17){			//持ち上げ叩き付けられ判定
		guardPoint = (double)(status->kStatus) / 2.0 + (double)(status->jStatus) / 2.0;
	}else if (status->hitType == 19){			//攻撃され飛ばされ判定
		guardPoint = (double)(status->damagePoint);
	}else if (status->attackType == 19){			//大八車暴走判定
		guardPoint = 63.0;
	}else if (status->attackType == 24 || status->attackType == 25 || status->attackType == -30){			//メリケン判定
		guardPoint = ((double)(status->pStatus) * 0.8 + (double)(status->wStatus) * 0.2);
	}else if (status->attackType == 28){			//背負い投げ判定
		guardPoint = ((double)(status->wStatus) * 0.2 + (double)(status->tStatus) * 0.8);
	}else if (status->hitType == 62){			//よろめき飛ばし判定
		guardPoint = ((double)(status->aStatus) * 0.5 + (double)(status->tStatusGet) * 0.5);
	}else if (status->hitType == 30){			//爆発判定
		guardPoint = ((double)(status->tStatusGet) + 64.0) * 2.0;
	}else if (status->attackType == 32 || status->attackType == 33 || status->attackType == 34){			//スライディングエルボー判定
		guardPoint = ((double)(status->pStatus) * 0.5 + (double)(status->aStatus) * 0.5);
	}else if (status->attackType == 100){			//マッハパンチ判定
		guardPoint = (double)(status->pStatus);
	}else if (status->attackType == -100){			//メリケンマッハパンチ判定
		guardPoint = ((double)(status->pStatus) * 0.8 + (double)(status->wStatus) * 0.2);
	}else if (status->attackType == 101){			//マッハキック判定
		guardPoint = (double)(status->kStatus);
	}else if (status->attackType == 102){			//マッハたたき判定
		guardPoint = (double)(status->wStatus);
	}else if (status->attackType == 104 || status->attackType == -104){			//マッハスイング判定
		guardPoint = (double)(status->wStatus);
	}else if (status->attackType == 105){			//マッハふみふみ判定
		guardPoint = (double)(this->status->kStatus) * 0.5 + (double)(this->status->jStatus) * 0.5;
	}else if (status->attackType == 106){			//すくりゅう判定
		guardPoint = (double)(status->hStatus) * 0.7 + (double)(status->jStatus) * 0.3;
	}else if (status->attackType == 107){			//ニトロアタック判定
		guardPoint = (double)(status->aStatus) * 1.0 + (double)(status->gStatus) * 0.2;
	}else if (status->attackType == 109){			//旋風脚判定
		guardPoint = (double)(status->kStatus) * 0.7 + (double)(status->jStatus) * 0.5;
	}else if (status->attackType == 110){			//ワープシュート判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 24 && status->weaponType > 1){			//ワープシュート判定
		guardPoint = (double)(status->tStatusGet) * 1.2;
	}else if (status->attackType == 111){			//人間ドリル判定
		guardPoint = (double)(status->pStatus) * 0.5 + (double)(status->kStatus) * 0.5 + (double)(status->gStatus) * 0.5;
	}else if (status->attackType == 113){			//人間魚雷判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 44){			//人間魚雷判定
		guardPoint = (double)(status->tStatusGet) * 1.2;
	}else if (status->attackType == 114){			//自分魚雷判定
		guardPoint = (double)(status->pStatus) * 0.6 + (double)(status->hStatus) * 0.6;
	}else if (status->attackType == -114){			//ダブル魚雷判定
		guardPoint = (double)(status->pStatus) * 0.7 + (double)(status->hStatus) * 0.7;
	}else if (status->attackType == 115){			//マッハパンチⅡ判定
		guardPoint = (double)(status->pStatus);
	}else if (status->attackType == -115){			//メリケンマッハパンチⅡ判定
		guardPoint = ((double)(status->pStatus) * 0.8 + (double)(status->wStatus) * 0.2);
	}else if (status->attackType == 116){			//マッハキックⅡ判定
		guardPoint = (double)(status->kStatus);
	}else if (status->attackType == 117){			//すくりゅうⅡ判定
		guardPoint = (double)(status->hStatus) * 0.7 + (double)(status->jStatus) * 0.3;
	}else if (status->attackType == 118){			//張り手スペシャル判定
		guardPoint = (double)(status->pStatus) * 0.7 + (double)(status->sStatus) * 0.3;
	}else if (status->attackType == 119){			//ドススペシャル判定
		guardPoint = (double)(status->wStatus) * 1.2;
	}else if (status->attackType == 120){			//頭突きスペシャル判定
		guardPoint = (double)(status->hStatus) * 0.8 + (double)(status->gStatus) * 0.4;
	}else if (status->attackType == 123){			//ビッグバング判定
		guardPoint = (double)(status->eMStatus) * 0.6;
	}else if (status->hitType == 41){			//山田の術判定
		guardPoint = (double)(status->wStatusGet * 0.3 + status->tStatusGet * 0.3 + status->eMStatusGet * 0.2);
	}else if (status->attackType == 125){			//スピンアタック判定
		guardPoint = (double)(status->pStatus) * 0.7 + (double)(status->hStatus) * 0.5;
	}else if (status->attackType == 126){			//爆裂キック判定
		guardPoint = (double)(status->kStatus) * 0.8 + (double)(status->jStatus) * 0.4;
	}else if (status->attackType == 127){			//爆弾パンチ判定
		guardPoint = (double)(status->pStatus) * 0.8 + (double)(status->jStatus) * 0.4;
	}else if (status->attackType == 127){			//メリケン爆弾パンチ判定
		guardPoint = (double)(status->pStatus) * 0.6 + (double)(status->wStatus) * 0.2 + (double)(status->jStatus) * 0.4;
	}else if (status->attackType == 128){			//ダブルチョップ判定
		guardPoint = (double)(status->pStatus) * 0.8 + (double)(status->wStatus) * 0.4;
	}else if (status->attackType == 129){			//爆魔脚判定
		guardPoint = (double)(status->kStatus) * 0.7 + (double)(status->jStatus) * 0.5;
	}else if (status->attackType == 130){			//天殺拳判定
		guardPoint = (double)(status->pStatus) * 0.7 + (double)(status->jStatus) * 0.5;
	}else if (status->attackType == -130){			//メリケン天殺拳判定
		guardPoint = (double)(status->pStatus) * 0.5 + (double)(status->wStatus) * 0.2 + (double)(status->jStatus) * 0.5;
	}else if (status->attackType == 131){			//五代スペシャル判定
		guardPoint = (double)(status->wStatus) * 0.9 + (double)(status->aStatus) * 0.3;
	}else if (status->attackType == 132){			//ヘッドボム判定
		guardPoint = (double)(status->hStatus) * 0.8 + (double)(status->gStatus) * 0.4;
	}else if (status->attackType == 133){			//大車輪投げ判定
		guardPoint = (double)(status->wStatus);
	}else if (status->attackType == 134){			//マッハチョップ判定
		guardPoint = (double)(status->pStatus) * 0.7 + (double)(status->wStatus) * 0.3;
	}else if (status->attackType == 135){			//デビルチェーン判定
		guardPoint = (double)(status->tStatus) * 1.2;
	}else if (status->hitType == 26 && status->weaponType > 1){			//デビルチェーン判定
		guardPoint = (double)(status->tStatusGet) * 1.2;
	}else if (status->attackType == 136){			//ためパンチ判定
		guardPoint = (double)(status->specialPower) * 1.2;
	}else if (status->attackType == -136){			//メリケンためパンチ判定
		guardPoint = (double)(status->specialPower) * 1.2;
	}else if (status->attackType == 137){			//ブーメラン投げ判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 23 && status->weaponType > 1){			//ブーメラン投げ判定
		guardPoint = (double)(status->tStatusGet) * 1.2;
	}else if (status->attackType == 138){			//自分手裏剣判定
		guardPoint = (double)(status->pStatus) * 0.5 + (double)(status->kStatus) * 0.5;
	}else if (status->attackType == 139){			//オーラパンチ判定
		guardPoint = (double)(status->pStatus) * 0.8 + (double)(status->eMStatus) * 0.2;
	}else if (status->attackType == -139){			//メリケンオーラパンチ判定
		guardPoint = (double)(status->pStatus) * 0.6 + (double)(status->wStatus) * 0.2 + (double)(status->eMStatus) * 0.2;
	}else if (status->attackType == 140){			//前田の飛び蹴り判定
		guardPoint = (double)(status->kStatus) * 0.7 + (double)(status->jStatus) * 0.5;
	}else if (status->attackType == 141){			//ドスクラッシュ判定
		guardPoint = (double)(status->wStatus);
	}else if (status->attackType == 142){			//気合打判定
		guardPoint = ((double)(status->wStatus) + (double)(status->eMStatus) / 2.0) * 0.6;
	}else if (status->attackType == 143){			//窒息飛ばし判定
		guardPoint = (double)(status->tStatus) * 1.2;
	}else if (status->attackType == 146){			//のーてんチョップ判定
		guardPoint = (double)(status->pStatus) * 0.8 + (double)(status->wStatus) * 0.4;
	}else if (status->attackType == 147){			//ジャンプエルボー判定
		guardPoint = (double)(status->pStatus) * 0.8 + (double)(status->sMStatus / 2) * 0.4;
	}else if (status->attackType == 148){			//ジャンプギロチン判定
		guardPoint = (double)(status->kStatus) * 0.8 + (double)(status->sMStatus / 2) * 0.4;
	}else if (status->attackType == 149){			//トルネドアタック判定
		guardPoint = (double)(status->kStatus) * 0.4 + (double)(status->hStatus) * 0.8;
	}else if (status->attackType == 150){			//ハイスピンキック判定
		guardPoint = (double)(status->kStatus) * 0.8 + (double)(status->hStatus) * 0.4;
	}else if (status->attackType == 152){			//ダブルラリアット判定
		guardPoint = (double)(status->pStatus) * 1.2;
	}else if (status->attackType == 154){			//ジャンプアッパー判定
		guardPoint = (double)(status->pStatus);
	}else if (status->attackType == -154){			//メリケンジャンプアッパー判定
		guardPoint = ((double)(status->pStatus) * 0.8 + (double)(status->wStatus) * 0.2);
	}else if (status->attackType == 155){			//燕返し判定
		guardPoint = (double)(status->kStatus);
	}else if (status->attackType == 156){			//トルネードキック判定
		guardPoint = (double)(status->kStatus) * 0.7 + (double)(status->aStatus) * 0.3;
	}else if (status->attackType == 157){			//ドリルアタック判定
		guardPoint = (double)(status->hStatus) * 0.7 + (double)(status->gStatus) * 0.3;
	}else if (status->attackType == 158){			//必殺ドリブル判定
		guardPoint = (double)(status->wStatus) * 0.5 + (double)(status->gStatus) * 0.5;
	}else if (status->attackType == 159){			//トリプルアクセル判定
		guardPoint = (double)(status->pStatus) * 0.3 + (double)(status->kStatus) * 0.3 + (double)(status->eMStatus) * 0.2;
	}else if (status->attackType == 160){			//トルネードパンチ判定
		guardPoint = (double)(status->pStatus) * 0.7 + (double)(status->gStatus) * 0.3;
	}else if (status->attackType == -160){			//メリケントルネードパンチ判定
		guardPoint = (double)(status->pStatus) * 0.6 + (double)(status->wStatus) * 0.2 + (double)(status->gStatus) * 0.4;
	}else if (status->attackType == 161){			//メガドライブ判定
		guardPoint = (double)(status->kStatus) * 0.4 + (double)(status->tStatus) * 0.2 + (double)(status->sMStatus) * 0.2;
	}else if (status->hitType == 51){			//メガドライブ判定
		guardPoint = (double)(status->kStatusGet) * 0.5 + (double)(status->tStatusGet) * 0.3 + (double)(status->sMStatusGet) * 0.2;
	}else if (status->attackType == 162){			//土佐がつを判定
		guardPoint = (double)(status->kStatus) * 0.5 + (double)(status->tStatus) * 0.5;
	}else if (status->hitType == 27 && status->weaponType > 1){			//土佐がつを判定
		guardPoint = (double)(status->kStatusGet) * 0.7 + (double)(status->tStatusGet) * 0.7;
	}else if (status->attackType == 163){			//忍者シュート判定
		guardPoint = (double)(status->kStatus) * 0.5 + (double)(status->tStatus) * 0.5;
	}else if (status->hitType == 29 && status->weaponType > 1){			//忍者シュート判定
		guardPoint = (double)(status->kStatusGet) * 0.6 + (double)(status->tStatusGet) * 0.6;
	}else if (status->attackType == 164){			//バナナワニ判定
		guardPoint = (double)(status->kStatus) * 0.5 + (double)(status->tStatus) * 0.5;
	}else if (status->hitType == 39 && status->weaponType > 1){			//バナナワニ判定
		guardPoint = (double)(status->kStatusGet) * 0.6 + (double)(status->tStatusGet) * 0.6;
	}else if (status->attackType == 165){			//飛翔斬り判定
		guardPoint = (double)(status->wStatus) * 0.8 + (double)(status->eMStatus) * 0.2;
	}else if (status->attackType == 166){			//ブレードシュート判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 50){			//ブレードシュート判定
		guardPoint = (double)(status->tStatusGet) * 1.0 + (double)(status->wStatusGet) * 0.2;
	}else if (attackType == 167){			//真空斬り判定
		guardPoint = (double)(status->wStatus) * 0.6 + (double)(status->eMStatus) * 0.3;
	}else if (status->attackType == 168){			//Ｊ・スルー判定
		guardPoint = (double)(status->aStatus) * 0.5 + (double)(status->tStatus) * 0.7;
	}else if (status->hitType == 43){			//Ｊ・スルー判定
		guardPoint = (double)(status->aStatusGet) * 0.4 + (double)(status->tStatusGet) * 0.6;
	}else if (status->attackType == 169){			//地獄車判定
		guardPoint = (double)(status->aStatus) * 0.6 + (double)(status->gStatus) * 0.6;
	}else if (status->hitType == 45){			//地獄車判定
		guardPoint = (double)(status->tStatusGet) * 0.4 + (double)(status->aStatusGet) * 0.3 + (double)(status->gStatusGet) * 0.3;
	}else if (status->attackType == 170){			//回転アタック判定
		guardPoint = (double)(status->eMStatus) * 0.3 + (double)(status->sMStatus) * 0.3;
	}else if (status->attackType == 171){			//すーぱーげんこつ判定
		guardPoint = (double)(status->pStatus) * 1.2;
	}else if (status->attackType == -171){			//メリケンすーぱーげんこつ判定
		guardPoint = ((double)(status->pStatus) * 0.8 + (double)(status->wStatus) * 0.2) * 1.2;
	}else if (status->attackType == 172){			//分銅ＳＰ判定
		guardPoint = (double)(status->wStatus) * 1.2;
	}else if (status->attackType == 173){			//大車輪判定
		guardPoint = (double)(status->pStatus) * 0.5 + (double)(status->hStatus) * 0.6;
	}else if (status->attackType == 174){			//ＮＹキック判定
		guardPoint = (double)(status->pStatus) * 0.8 + (double)(status->kStatus) * 0.5;
	}else if (status->attackType == 175){			//とびうおＳＰ判定
		guardPoint = (double)(status->pStatus) * 0.8 + (double)(status->jStatus) * 0.2;
	}else if (status->attackType == 177){			//気功波判定
		guardPoint = (double)(status->eMStatus) * 0.6;
	}else if (status->attackType == 178){			//ラリアット判定
		guardPoint = (double)(status->pStatus);
	}else if (status->attackType == 179){			//Ｆ・シュタイナー判定
		guardPoint = (double)(status->kStatus) * 0.6 + (double)(status->tStatus) * 0.6;
	}else if (status->attackType == 180){			//鎖スクリュー判定
		guardPoint = (double)(status->wStatus) * 0.8 + (double)(status->hStatus) * 0.4;
	}else if (status->hitType == 36){			//Ｆ・シュタイナー判定
		guardPoint = (double)(status->kStatusGet) * 0.5 + (double)(status->tStatusGet) * 0.5;
	}else if (status->attackType == 181){			//眉間突き判定
		guardPoint = (double)(status->pStatus) * 0.8 + (double)(status->wStatus) * 0.2;
	}else if (status->attackType == 182){			//ヒートタックル判定
		guardPoint = (double)(status->pStatus) * 0.6 + (double)(status->eMStatus) * 0.3;
	}else if (status->attackType == 183){			//ジャイアント判定
		guardPoint = (double)(status->tStatus) * 0.8 + (double)(status->eMStatus) * 0.1;
	}else if (status->hitType == 28 && status->weaponType > 1){			//ジャイアント判定
		guardPoint = (double)(status->tStatusGet) * 0.8 + (double)(status->eMStatusGet) * 0.2;
	}else if (status->attackType == 184){			//メテオアッパー判定
		guardPoint = (double)(status->hStatus) * 0.6 + (double)(status->eMStatus) * 0.3;
	}else if (status->attackType == 185){			//ちゃぶ台返し判定
		guardPoint = (double)(status->pStatus) * 0.3 + (double)(status->tStatus) * 0.7;
	}else if (status->hitType == 38){			//ちゃぶ台返し判定
		guardPoint = (double)(status->pStatusGet) * 0.3 + (double)(status->tStatusGet) * 0.7;
	}else if (status->attackType == 186){			//ハワイＳＰ判定
		guardPoint = (double)(status->kStatus) * 0.7 + (double)(status->gStatus) * 0.5;
	}else if (status->attackType == 187){			//竹槍突き判定
		guardPoint = (double)(status->wStatus) * 1.0;
	}else if (status->attackType == 188){			//回転突き判定
		guardPoint = (double)(status->wStatus) * 0.9 + (double)(status->hStatus) * 0.3;
	}else if (status->attackType == 189){			//ぶよぶよシュート判定
		guardPoint = (double)(status->tStatus) * 0.8 + (double)(status->sMStatus) * 0.1;
	}else if (status->hitType == 46){			//ぶよぶよシュート判定
		guardPoint = (double)(status->tStatusGet) * 1.0 + (double)(status->sMStatusGet) * 0.1;
	}else if (status->attackType == 190){			//かっくんシュート判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 47){			//かっくんシュート判定
		guardPoint = (double)(status->tStatusGet) * 1.0 + (double)(status->gStatusGet) * 0.2;
	}else if (status->attackType == 191){			//圧縮投げ判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 42){			//圧縮投げ判定
		guardPoint = (double)(status->tStatusGet) * 1.2;
	}else if (status->attackType == 192){			//百舌落とし判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 49){			//百舌落とし判定
		guardPoint = (double)(status->tStatusGet) * 0.8 + (double)(status->eMStatus) * 0.2;
	}else if (status->attackType == 195){			//スライディング判定
		guardPoint = (double)(status->kStatus) * 1.5;
	}else if (status->attackType == 196){			//貫通シュート判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 53){			//貫通シュート判定
		guardPoint = (double)(status->tStatusGet) * 1.2;
	}else if (status->attackType == 197){			//ほえほえシュート判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 52){			//ほえほえシュート判定
		guardPoint = (double)(status->tStatusGet) * 1.0 + (double)(status->wStatusGet) * 0.2;
	}else if (status->attackType == 198){			//ハリケーン判定
		guardPoint = (double)(status->gStatus) * 0.6 + (double)(status->eMStatus) * 0.3;
	}else if (status->attackType == 199){			//雷撃カーブ判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 54){			//雷撃カーブ判定
		guardPoint = (double)(status->tStatusGet) * 1.0 + (double)(status->pStatusGet) * 0.2;
	}else if (status->attackType == 200){			//ファンキーキック判定
		guardPoint = (double)(status->kStatus) * 0.8 + (double)(status->eMStatus) * 0.2;
	}else if (status->attackType == 201){			//忍打判定
		guardPoint = (double)(status->wStatus) * 0.8 + (double)(status->aStatus) * 0.4;
	}else if (status->attackType == 202){			//モンゴルシュート判定
		guardPoint = (double)(status->kStatus) * 0.5 + (double)(status->tStatus) * 0.5;
	}else if (status->hitType == 79){			//モンゴルシュート判定
		guardPoint = (double)(status->kStatusGet) * 0.7 + (double)(status->tStatusGet) * 0.7;
	}else if (status->attackType == 203){			//カナリアシュート判定
		guardPoint = (double)(status->kStatus) * 0.5 + (double)(status->tStatus) * 0.5;
	}else if (status->hitType == 80){			//カナリアシュート判定
		guardPoint = (double)(status->kStatusGet) * 0.6 + (double)(status->tStatusGet) * 0.3 + (double)(status->hStatusGet) * 0.3;
	}else if (status->attackType == 204){			//ピラニアシュート判定
		guardPoint = (double)(status->kStatus) * 0.5 + (double)(status->tStatus) * 0.5;
	}else if (status->hitType == 81){			//ピラニアシュート判定
		guardPoint = (double)(status->kStatusGet) * 0.4 + (double)(status->tStatusGet) * 0.4 + (double)(status->wStatusGet) * 0.4;
	}else if (status->attackType == 205){			//オーソレシュート判定
		guardPoint = (double)(status->kStatus) * 0.5 + (double)(status->tStatus) * 0.5;
	}else if (status->hitType == 82){			//オーソレシュート判定
		guardPoint = (double)(status->kStatusGet) * 0.4 + (double)(status->tStatusGet) * 0.4 + (double)(status->jStatusGet) * 0.4;
	}else if (status->attackType == 206){			//巧打判定
		guardPoint = (double)(status->wStatus) * 1.5;
	}else if (status->attackType == 207){			//ホップ判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 84){			//ホップ判定
		guardPoint = (double)(status->tStatusGet) * 1.2;
	}else if (status->attackType == 209){			//ボディプレス判定
		guardPoint = (double)(status->hStatus) * 1.2;
	}else if (status->attackType == 244){			//ナッツシュート判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 55){			//ナッツシュート判定
		guardPoint = (double)(status->tStatusGet) * 1.0 + (double)(status->jStatusGet) * 0.2;
	}else if (status->attackType == 245){			//アッパーシュート判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 56){			//アッパーシュート判定
		guardPoint = (double)(status->tStatusGet) * 1.0 + (double)(status->aStatusGet) * 0.2;
	}else if (status->attackType == 246){			//爆風シュート判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 58){			//爆風シュート判定
		guardPoint = (double)(status->tStatusGet) * 1.0 + (double)(status->eMStatusGet) * 0.1;
	}else if (status->attackType == 247){			//真空シュート判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 59){			//真空シュート判定
		guardPoint = (double)(status->tStatusGet) * 1.0 + (double)(status->pStatusGet) * 0.2;
	}else if (status->attackType == 248){			//ゼットシュート判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 60){			//ゼットシュート判定
		guardPoint = (double)(status->tStatusGet) * 1.0 + (double)(status->hStatusGet) * 0.2;
	}else if (status->attackType == 249){			//山田のシュート判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 66){			//山田のシュート判定
		guardPoint = (double)(status->tStatusGet) * 0.2 + (double)(status->eMStatusGet) * 1.0;
	}else if (status->hitType == 68){			//山田のシュート飛ばされ判定
		guardPoint = (double)(status->eMStatusGet) * 1.0;
	}else if (status->attackType == 250){			//気合球判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 73){			//気合球判定
		guardPoint = (double)(status->tStatusGet) * 0.8 + (double)(status->eMStatusGet) * 0.2;
	}else if (status->attackType == 251){			//ばく転首投げ判定
		guardPoint = (double)(status->tStatus) * 0.5 + (double)(status->kStatus) * 0.5;
	}else if (status->hitType == 74){			//ばく転首投げ判定
		guardPoint = (double)(status->tStatusGet) * 0.6 + (double)(status->kStatusGet) * 0.6;
	}else if (status->attackType == 253){			//超速球判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 77){			//超速球判定
		guardPoint = (double)(status->tStatusGet) * 1.0;
	}else if (status->attackType == 254){			//串刺しシュート判定
		guardPoint = (double)(status->tStatus);
	}else if (status->hitType == 78){			//串刺しシュート判定
		guardPoint = (double)(status->tStatusGet) * 1.0 + (double)(status->gStatusGet) * 0.2;
	}else if (status->attackType == 255){			//強打判定
		guardPoint = ((double)(status->wStatus) + (double)(status->tStatus)) * 0.6;
	}else if (status->attackType == 256){			//グライドチョップ判定
		guardPoint = (double)(status->pStatus) * 0.8 + (double)(status->wStatus) * 0.4;
	}else if (status->attackType == 257){			//背負いスペシャル判定
		guardPoint = ((double)(status->wStatus) * 0.3 + (double)(status->tStatus) * 0.9);
	}else if (status->hitType == 83){			//背負いスペシャル投げられ判定
		guardPoint = (double)(status->wStatusGet) * 0.3 + (double)(status->tStatusGet) * 0.9;
	}else{
		guardPoint = 0.0;
	}
	guardPoint += 1;
	if (status->weaponType >= 1 && status->holdStatus) guardPoint = (guardPoint * 2 + (double)(status->gStatusGet)) / 3.0;
	else guardPoint = (guardPoint * 2 + (double)(status->gStatus)) / 3.0;
	//ダッシュ状態
	if (status->movestate == 2){
		guardPoint = guardPoint + (double)(status->aStatus) / 4;
	//ジャンプ状態
	}else if (status->movestate == 3 || status->movestate == 5){
		guardPoint = guardPoint + (double)(status->jStatus) / 4;
	//ダッシュジャンプ状態
	}else if (status->movestate == 4 || status->movestate == 6){
		guardPoint = guardPoint + ((double)(status->jStatus) + (double)(status->aStatus)) / 4;
	//ダッシュ投げられ状態
	}else if (status->movestateGet == 2){
		guardPoint = guardPoint + (double)(status->aStatusGet) / 4;
	//ジャンプ投げられ状態
	}else if (status->movestateGet == 3 || status->movestateGet == 5){
		guardPoint = guardPoint + (double)(status->jStatusGet) / 4;
	//ダッシュジャンプ投げられ状態
	}else if (status->movestateGet == 4 || status->movestateGet == 6){
		guardPoint = guardPoint + ((double)(status->jStatusGet) + (double)(status->aStatusGet)) / 4;
	}
	if ((status->firepowerOn && status->eStatus <= status->eMStatus / 2 && status->sStatus <= status->sMStatus / 4) || (status->holdStatus && status->holdStatus->firepowerOn && status->holdStatus->eStatus <= status->holdStatus->eMStatus / 2 && status->holdStatus->sStatus <= status->holdStatus->sMStatus / 4)) guardPoint *= 2.0;	//火事場攻撃上昇
	if (status->criticalHit) guardPoint *= 1.5;
	guardPoint = pow(guardPoint, 0.5);
	guardPoint = guardPoint * (guardCount + 12.0) / 20.0;
	guardDecrease = guardPoint / (guardCount + 1);
	guardMax = guardPoint - guardDecrease;
	// 高さが 15 ﾄﾞｯﾄ のフォントを作成
//	m_Text.InitFont(g_pD3DDevice, 15);
/*		strss = "GuardSphereEnd";
		fo.open("Datas/logstg.txt");
		fo.write(strss.c_str(), strss.size());
		fo.close();
*/}

bool GuardSphere::Check(
		Status *status		//相手の情報
	)
{
	if (this->status != status && 			//自分自身との当たり判定は除去
	(this->status->takeStatus != status || this->status->takeType == 12) && 	//自分が持ち上げている相手自身との当たり判定除去、馬乗り除く
	this->status->holdStatus != status && 	//自分を持ち上げていた相手自身との当たり判定除去
	status->y - status->depth < y + depth && status->y + status->depth > y - depth &&							//基点は中心
	status->z < z + height * 2.0 && status->z + status->height * 2.0 > z){				//基点は底辺
		if ((status->x - status->gapX * 2.0 < xord + widthord * 2.0 && status->x + (status->width - status->gapX) * 2.0 > xord)		//順ヒット、基点は左端
		 || (status->x - status->gapX * 2.0 < xopp + widthopp * 2.0 && status->x + (status->width - status->gapX) * 2.0 > xopp)){	//逆ヒット、基点は左端
			if (!status->special.empty() && status->special[51] == 2) StoneGuard(status);
			status->guardRangeOn = 2;
		}
		if ((this->status->direc != status->direc && status->x - status->gapX * 2.0 < xord + widthord * 2.0 && status->x + (status->width - status->gapX) * 2.0 > xord)		//順ヒット、基点は左端
		 || (this->status->direc == status->direc && status->x - status->gapX * 2.0 < xopp + widthopp * 2.0 && status->x + (status->width - status->gapX) * 2.0 > xopp)){	//逆ヒット、基点は左端
			Guard(status);
			status->guardRangeOn = 1;
		}
	}
}

void GuardSphere::Guard(			//ガード可能かどうかの計算
		Status *status		//相手の情報
	)
{
	guard = pow(status->gStatus + 1, 0.65 + (double)(guardBalance - 2) * 0.05) / 3.2;
	if (status->firepowerOn && status->eStatus <= status->eMStatus / 2 && status->sStatus <= status->sMStatus / 4) guard *= 1.2;	//火事場防御上昇
	if (guard >= guardPoint){
		status->guardOn = true;
		if (this->status->attackType != 139 && this->status->attackType != -139){
			if (this->status->movestate == 2) status->revengeOn = true;
			if (this->status->movestate == 2 || this->status->movestate == 4) status->revengeDJOn = true;	//音速投げ
		}
	}
	if (guardMax == guardPoint){
		if (guard >= guardMax + guardDecrease){
			rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
			if (rnd > 0) status->compulsoryGuard = true;
		}else if (guard >= guardMax){
			rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
			if (rnd == 0) status->compulsoryGuard = true;
		}else if (guard >= guardMax * 7.0 / 8.0){
			rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
			if (rnd == 0){
				status->guardOn = true;
				status->compulsoryGuard = true;
			}
		}
	}
}

void GuardSphere::StoneGuard(			//ストーンガード可能かどうかの計算
		Status *status		//相手の情報
	)
{
	guard = pow(status->gStatus + 1, 0.6 + (double)(guardBalance - 2) * 0.05) * 0.4;
	if (status->firepowerOn && status->eStatus <= status->eMStatus / 2 && status->sStatus <= status->sMStatus / 4) guard *= 1.2;	//火事場防御上昇
	if (guard >= guardPoint){
		status->stoneGuardOn = true;
	}
	if (guardMax == guardPoint){
		if (guard >= guardMax + guardDecrease){
			rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
			if (rnd > 0) status->compulsoryGuard = true;
		}else if (guard >= guardMax){
			rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
			if (rnd == 0) status->compulsoryGuard = true;
		}else if (guard >= guardMax * 7.0 / 8.0){
			rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
			if (rnd == 0){
				status->guardOn = true;
				status->compulsoryGuard = true;
			}
		}
	}
}

bool GuardSphere::Move(
	)
{
	if (attackType == 167 || attackType == 201){			//真空斬り判定
		gapy = ats->gapy + wes->gapy;
		gapz = ats->gapz + wes->gapz - 1.0;
		depth = ats->depth + wes->depth + 1.0;
		height = ats->height + wes->height + 2.0;
	}else{
		gapx = ats->gapx + wes->gapx + wes->width + 1.0;
		gapy = ats->gapy + wes->gapy;
		gapz = ats->gapz + wes->gapz - 1.0;
		//ジャイアントスイング等時
		if (status->attackType == 7 || status->attackType == 8 || status->attackType == 104 || status->attackType == -104 || status->attackType == 109 || status->attackType == 118 || status->attackType == 119 || status->attackType == 141){
			widthord = ats->widthord + ats->widthopp + wes->width + 1.0;
			widthopp = widthord;
		}else{
			widthord = ats->widthord + wes->width + 1.0;
			widthopp = ats->widthopp + 1.0;
		}
		depth = ats->depth + wes->depth + fabs(status->moveY) * 3.0 + 1.0;
		height = ats->height + wes->height + 2.0 + fabs(status->moveZ) * 3.0;
		//左向きの場合
		if (status->direc == 0){
			xord = status->x - gapx * 2.0;
			xopp = status->x + (- gapx + widthord) * 2.0;
			if (status->moveX < 0){		//左移動時
				xord += status->moveX * 6.0;
				widthord += fabs(status->moveX) * 3.0;
			}else{						//右移動時
				widthopp += fabs(status->moveX) * 3.0;
			}
		//右向きの場合
		}else{
			xord = status->x + (status->widthdefault + gapx - widthord) * 2.0;
			xopp = status->x + (status->widthdefault + gapx - widthord - widthopp) * 2.0;
			if (status->moveX > 0){		//右移動時
				widthord += fabs(status->moveX) * 3.0;
			}else{						//左移動時
				xopp += status->moveX * 6.0;
				widthopp += fabs(status->moveX) * 3.0;
			}
		}
		if (status->attackType == 123){	//ビッグバング
			//左向きの場合
			if (status->direc == 0){
				xord = 0.0;
				xopp = status->x + 16.0;
				widthord = (status->x + 16.0) / 2.0;
				widthopp = (-16.0 + status->topographyWidth * 16.0 - status->x) / 2.0;
			//右向きの場合
			}else{
				xord = status->x + 16.0;
				xopp = 0.0;
				widthord = (-16.0 + status->topographyWidth * 16.0 - status->x) / 2.0;
				widthopp = (status->x + 16.0) / 2.0;
			}
			gapz = -256.0;
			depth = status->topographyDepth * 4.0;
			height = 512.0;
		}else if (status->attackType == 139 || status->attackType == -139){	//オーラパンチ
			//左向きの場合
			if (status->direc == 0){
				xord = -status->outsideLeft * 16.0;
				xopp = status->x + 16.0;
				widthord = (status->x + status->outsideLeft * 16.0 + 16.0) / 2.0;
				widthopp = 8.0;
			//右向きの場合
			}else{
				xord = status->x + 16.0;
				xopp = status->x - 2;
				widthord = (-16.0 + status->topographyWidth * 16.0 - status->x) / 2.0;
				widthopp = 8.0;
			}
			gapz = 4.0;
			depth = 12.0;
			height = 30.0;
			gapx += 1.0;
			gapy += fabs(status->moveY) * 3.0;
			gapz += -1.0;
			widthopp += 1.0;
			depth += 1.0;
			height += 2.0 + fabs(status->moveZ) * 3.0;
		}
		y = status->y + gapy * 2.0 + status->moveY * 3.0;
		z = status->z + gapz * 2.0;
		if (status->moveZ < 0) z += status->moveZ * 6.0;
	}
	guardPoint -= guardDecrease;
	if (count > 0) count--;
}

bool GuardSphere::Draw(
		HDC hdcSurface
	)
{
	//ガード出現判定領域
/*	hpen = CreatePen(PS_SOLID, 2, RGB(0, 255, 255));
	SelectObject(hdcSurface, GetStockObject(NULL_BRUSH));
	SelectObject(hdcSurface, hpen);
	if (screenX + x + width * 2.0 - status->x >= 0.0 && y - z >= 0.0){
		Rectangle(hdcSurface, screenX + x - status->x + 1, y - z - height * 2.0 + 1, screenX + x + width * 2.0 - status->x, y - z);
	}
	DeleteObject(hbrush);
	DeleteObject(hpen);
*/	//順当たり判定領域
	hpen = CreatePen(PS_SOLID, 2, RGB(0, 255, 255));
	SelectObject(hdcSurface, GetStockObject(NULL_BRUSH));
	SelectObject(hdcSurface, hpen);
	if (status->screenX + xord + widthord * 2.0 - status->x >= 0.0 && y - z >= 0.0){
		Rectangle(hdcSurface, status->screenX + xord - status->x + 1, y - z - height * 2.0 + 1, status->screenX + xord + widthord * 2.0 - status->x, y - z);
	}
	DeleteObject(hpen);
	//逆当たり判定領域
	hpen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
	SelectObject(hdcSurface, GetStockObject(NULL_BRUSH));
	SelectObject(hdcSurface, hpen);
	if (status->screenX + xopp + widthopp * 2.0 - status->x >= 0.0 && y - z >= 0.0){
		Rectangle(hdcSurface, status->screenX + xopp - status->x + 1, y - z - height * 2.0 + 1, status->screenX + xopp + widthopp * 2.0 - status->x, y - z);
	}
	DeleteObject(hpen);
	//奥行き当たり判定領域
	hpen = CreatePen(PS_SOLID, 2, RGB(127, 0, 127));
	SelectObject(hdcSurface, GetStockObject(NULL_BRUSH));
	SelectObject(hdcSurface, hpen);
	if (status->screenX + (xord + xopp) / 2 + widthord + widthopp - status->x >= 0.0 && y + depth >= 0.0){
		Rectangle(hdcSurface, status->screenX + (xord + xopp) / 2 - status->x + 1, y - depth + 1, status->screenX + (xord + xopp) / 2 + widthord + widthopp - status->x, y + depth);
	}
	DeleteObject(hpen);
}

bool GuardSphere::TransDraw(
		HDC hdcSurface
	)
{
	Draw(hdcSurface);
}

void GuardSphere::Text(
		CText2D &m_Text			//テキスト
	)
{
	m_Text.Begin();
	m_Text.Draw(0, 400, 0xffffff00, "guardPoint = %f", guardPoint);
	m_Text.Draw(200, 400, 0xffffff00, "guard = %f", guard);
//	m_Text.Draw(0, 420, 0xffffff00, "height = %f", height);
	m_Text.Draw(0, 420, 0xffffff00, "guardDecrease = %f", guardDecrease);
	m_Text.Draw(200, 420, 0xffffff00, "fabs(status->moveZ) * 3.0 = %f", fabs(status->moveZ) * 3.0);
	m_Text.Draw(200, 440, 0xffffff00, "status->moveZ = %f", status->moveZ);
	m_Text.End();
}

//====================================================================
//			HoldSphere クラスの実装
//====================================================================
HoldSphere::HoldSphere(
		Status *status
	)
{
	this->status = status;
	holdStatus = NULL;
//	holdBsp = NULL;
	gapy = 0.0;
	gapzTop = -24.0;
	gapzMiddle = -14.0;
	gapzBottom = -10.0;
	gapzCup = -34.0;
	if (status->weaponType == 1){			//人
		gapx = 0.0;
		width = 18;
		depth = 10;
	}else if (status->weaponType == 2){		//戸板
		gapx = 0.0;
		width = 12;
		depth = 6;
	}else if (status->weaponType == 3){		//桶
		gapx = 0.0;
		width = 16;
		depth = 6;
	}else if (status->weaponType == 4){		//切り株
		gapx = 0.0;
		width = 16;
		depth = 6;
	}else if (status->weaponType == 5){		//岩
		gapx = 0.0;
		width = 16;
		depth = 6;
	}else if (status->weaponType == 6){		//大八車
		gapx = 0.0;
		width = 24;
		depth = 6;
	}else if (status->weaponType == 11){		//石ころ
		gapx = 2.0;
		width = 12;
		depth = 6;
	}else if (status->weaponType == 12){		//長ドス
		gapx = 2.0;
		width = 16;
		depth = 6;
	}else if (status->weaponType == 13){		//竹やり
		gapx = 0.0;
		width = 16;
		depth = 6;
	}else if (status->weaponType == 14){		//寸鉄
		gapx = 2.0;
		width = 12;
		depth = 6;
	}else if (status->weaponType == 15){		//分銅鎖
		gapx = 0.0;
		width = 16;
		depth = 6;
	}else if (status->weaponType == 16){		//焙烙玉
		gapx = 2.0;
		width = 12;
		depth = 6;
	}else if (status->weaponType == 17){		//花火
		gapx = 2.0;
		width = 12;
		depth = 6;
	}
	heightTop = 32;
	heightMiddle = 22;
	heightBottom = 18;
	heightCup = 4;
	//左向きの場合
	if (status->direc == 0){
		x = status->x - gapx * 2.0;
	//右向きの場合
	}else{
		x = status->x + (16.0 + gapx - width) * 2.0;
	}
	y = status->y + gapy * 2.0;
	zTop = status->z + gapzTop * 2.0;
	zMiddle = status->z + gapzMiddle * 2.0;
	zBottom = status->z + gapzBottom * 2.0;
	zCup = status->z + gapzCup * 2.0;
	gapHoldx = 0.0;
	gapHoldy = 0.0;
	gapHoldz = 0.0;
	initOn = true;		//状態変化時は必ずやらないと画面上の位置がずれる
}

bool HoldSphere::Check(
		Status *status
	)
{
}

bool HoldSphere::Check(
		Status *status,		//相手の情報
		HoldSphere *dsp,			//持ち上げられ判定
		vector<HitSphere*> sph,
		BaseSphere *bsp
	)
{
	if (!this->status->holdStatus && status->takeStatus == this->status){
		status->takeStatus = NULL;
	}
	bspOn = false;
	if (bsp){
		for (int i = 0;i < bsp->holdStatus.size();i++){
			if (bsp->holdStatus[i] == status) bspOn = true;
		}
	}
	if (this->status != status && 			//自分自身との当たり判定は除去
	!holdStatus && (!status->takeStatus || this->status->hitType == 26) && 				//まだ持ち上げられていない
	this->status->hitType != 85 && this->status->hitType != 86 && 	//斬鉄斬られ時判定無し
	this->status->hitType != 87 && 	//メドゥサ時判定無し
	!bspOn && 				//相手の上に乗っていない
	(this->status->weaponType == 1 || !this->status->merikenOn || this->status->magicCount > 0)){				//爆発状態は持てない
		if (status->x + status->widthdefault <= x + width * 2.0 && status->x + status->widthdefault >= x && 		//基点は中心
		status->y <= y + depth * 2 && status->y >= y - depth * 2){		//基点は中心
			bool takeOn = false;
			if (this->status->weaponType == 1 && this->status->hitType == 11){			//人
				//持ち上げ
				if (status->z < zTop + heightTop * 2.0 && status->z > zTop){		//基点は底辺
					status->takeTopType = 1;		//持ち上げ可能状態
					//持ち上げ処理
					if (status->takeType == 2 && status->takeStatus == NULL && status->hitType == 0){	//複数を持ち上げてしまわないよう処理
						this->status->downCount += 30;	//ダウン状態延長
						holdStatus = status;			//持ち上げ相手取得
						status->takeStatus = this->status;
						this->status->holdStatus = status;
						status->attackWait = -1000;
						status->attackWaitCount = 2;
	//					holdBsp = bsp;
						status->takeWeaponType = this->status->weaponType;	//武器性能情報受け渡し
		//				status->holdChara = this->status->chara;			//キャラ情報受け渡し
		//				this->status->takeChara = status->chara;			//キャラ情報受け渡し
						this->status->hitType = 12;							//持ち上げられ状態
						status->carryWeightGet = this->status->carryWeight;
						if (duelOn){
							status->duelPoint++;
							status->duelGetPoint = 1;
							status->duelPointCount = 32;
						}
					}
				}
				//足つかみ
				if (status->z < zMiddle + heightMiddle * 2.0 && status->z > zMiddle){		//基点は底辺
					status->takeMiddleType = 2;		//持ち上げ可能状態
					//足つかみ処理
					if (status->takeType == 6 && status->takeStatus == NULL && status->hitType == 0){	//複数を持ち上げてしまわないよう処理
						this->status->downCount += 30;	//ダウン状態延長
						holdStatus = status;			//持ち上げ相手取得
						status->takeStatus = this->status;
						this->status->holdStatus = status;
						status->attackWait = -1000;
						status->attackWaitCount = 2;
	//					holdBsp = bsp;
						status->takeWeaponType = this->status->weaponType;	//武器性能情報受け渡し
		//				status->holdChara = this->status->chara;			//キャラ情報受け渡し
		//				this->status->takeChara = status->chara;			//キャラ情報受け渡し
						this->status->hitType = 12;							//持ち上げられ状態
						if (duelOn){
							status->duelPoint++;
							status->duelGetPoint = 1;
							status->duelPointCount = 32;
						}
					}
				}
				//馬乗り
				if (status->z < zBottom + heightBottom * 2.0 && status->z > zBottom){		//基点は底辺
					status->takeBottomType = 3;		//持ち上げ可能状態
					if (status->y < y) status->groundDirec = 2;
					else status->groundDirec = 1;
					//馬乗り処理
					if (status->groundDirec > 0 && status->groundBeforeDirec > 0 && status->groundDirec != status->groundBeforeDirec && status->takeStatus == NULL && 
					status->z - status->topographyZ - status->floatZ == 0.0 && status->weaponType == 1 && status->takeType == 0 && status->hitType == 0 && status->attackType == 0 && !status->loseOn && !status->freezeOn){	//複数を持ち上げてしまわないよう処理
						this->status->downCount += 45;	//ダウン状態延長
						holdStatus = status;			//持ち上げ相手取得
						status->takeStatus = this->status;
						this->status->holdStatus = status;
						status->takeType = 12;
	//					holdBsp = bsp;
		//				status->holdChara = this->status->chara;			//キャラ情報受け渡し
		//				this->status->takeChara = status->chara;			//キャラ情報受け渡し
						if (duelOn){
							status->duelPoint++;
							status->duelGetPoint = 1;
							status->duelPointCount = 32;
						}
					}
					status->groundBeforeDirec = status->groundDirec;
				}
			}else if (this->status->weaponType == 1 && this->status->hitType == 44){			//人
				//ダブル魚雷
				if (status->z < zBottom + heightBottom * 2.0 && status->z > zBottom){		//基点は底辺
					if (status->attackType == 114 && status->takeStatus == NULL){	//複数を持ち上げてしまわないよう処理
						this->status->downCount += 30;	//ダウン状態延長
						holdStatus = status;			//持ち上げ相手取得
						status->takeStatus = this->status;
						this->status->holdStatus = status;
						status->takeWeaponType = this->status->weaponType;	//武器性能情報受け渡し
						status->takeType = 94;
						status->attackType = -114;
						status->count = 0;
						this->status->count = 0;
						this->status->hitType = 12;							//持ち上げられ状態
						//投げ飛ばされダメージ計算
						this->status->damagePoint = (double)(status->pStatus) * 1.6 + (double)(status->hStatus) * 1.6;
						this->status->damagePoint += 1;
						//ダッシュ状態
						if (this->status->movestateGet == 2){
							this->status->damagePoint = this->status->damagePoint * (2.0 + (double)(this->status->aStatusGet / 100.0));
						//ジャンプ状態
						}else if (this->status->movestateGet == 3){
							this->status->damagePoint = this->status->damagePoint * (1.3 + (double)(this->status->jStatusGet / 100.0));
						//ダッシュジャンプ状態
						}else if (this->status->movestateGet == 4){
							this->status->damagePoint = this->status->damagePoint * (3.0 + (double)(this->status->jStatusGet / 100.0) + (double)(this->status->aStatusGet / 100.0));
						}
						this->status->damagePoint = pow(this->status->damagePoint, 0.6 + (double)(attackBalance - 2) * 0.1) * 2.0 / pow(this->status->hStatus + 1, 0.3 + (double)(hardnessBalance - 2) * 0.05);
						if (this->status->damagePoint < 1.0) this->status->damagePoint = 1.0;
						//体力が０を下回ると気力を消費して復活
						if (!this->status->talkOn && (this->status->sStatus > 0 || this->status->eStatus > 0)){
							this->status->sStatus -= (int)(this->status->damagePoint);		//ダメージ
						}
						if (this->status->sStatus <= 0){
							int staminaMinus;
							int drainStamina;
							staminaMinus = -this->status->sStatus;
							if (staminaMinus == 0) staminaMinus = 1;
							if (this->status->eStatus - staminaMinus * 4 <= 0 && this->status->eStatus - staminaMinus * 2 > 0){
								this->status->sStatus = (this->status->eStatus / 2 - staminaMinus) / 2;
								drainStamina = (this->status->eStatus / 2 - staminaMinus) / 2;
								this->status->eStatus = 0;
							}else if (this->status->eStatus - staminaMinus * 4 > 0){
								this->status->sStatus = staminaMinus;
								this->status->eStatus -= staminaMinus * 4;
								drainStamina = staminaMinus;
							}else{
								this->status->sStatus = 0;
								this->status->eStatus = 0;
								drainStamina = this->status->eStatus / 4;
							}
							if (status && status->drainOn){
								status->eStatus += drainStamina;
								if (status->eStatus > status->eMStatus) status->eStatus = status->eMStatus;
							}
							if (status && this->status->sStatus == 0 && this->status->eStatus == 0){
								if (!duelOn && this->status->party < 0){		//経験値上昇
									int exp;
									exp = this->status->pBaseStatus;
									exp += this->status->kBaseStatus;
									exp += this->status->wBaseStatus;
									exp += this->status->tBaseStatus;
									exp += this->status->aBaseStatus;
									exp += this->status->jBaseStatus;
									exp += this->status->gBaseStatus;
									exp += this->status->hBaseStatus;
									exp += this->status->eBaseStatus;
									exp += this->status->sBaseStatus;
									exp += 4;
									exp /= 10;
									if (this->status->party < 0 && status->party > 0){		//経験値上昇
										status->experience += exp;
									}
									if (status->specialMasterOn){		//必殺習得
										for (int i = 0;i < this->status->specialdefault.size();i++){
											if (this->status->specialdefault[i] > 0 && status->specialdefault[i] == 0){
												status->special[i] = 1;
												status->specialdefault[i] = 1;
											}
										}
									}
								}else if (duelOn){
									status->duelPoint += 10;
									status->duelGetPoint = 10;
									status->duelPointCount = 32;
								}
							}
						}else{
							//背負いスペシャル習得
							if (!duelOn && status->party > 0 && status->specialdefault[157] == 0 && this->status->party < 0 && systemTime > 0){
								if (status->z - status->topographyZ <= 0.001) status->specialPoint[13]++;
								if (status->specialPoint[13] >= 5){
									status->special[157] = 2;
									status->specialdefault[157] = 2;
									status->learnedNum = 157;
									sound[38]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
								}
							}
						}
						sound[10]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
					}
				}
			}else{		//武器
				//落ちている場合
				if (status->z < zBottom + heightBottom * 2.0 && status->z > zBottom && this->status->weaponType > 1){		//基点は底辺
					//武器持ち上げ可能状態
					if (sph.empty() || (status->direc == 0 && this->status->moveX >= 0.0) || (status->direc == 1 && this->status->moveX <= 0.0)){ 
						if (this->status->weaponType == 6) status->takeBottomType = 5;	//大八車
						else if (this->status->weaponType == 3 && this->status->turn == 0) status->takeBottomType = 6;	//桶
						else if (this->status->weaponType > 1) status->takeBottomType = 4;
					}
					//拾い処理
					if ((status->takeType == 2 || (status->takeType == 31 && this->status->weaponType == 6) || (status->takeType == 33 && this->status->weaponType == 3)) && status->takeStatus == NULL && status->hitType == 0){	//複数を持ち上げてしまわないよう処理
						holdStatus = status;			//持ち上げ相手取得
						if (status->takeType == 31 && this->status->weaponType != 6) status->takeType = 2;
	/*					if (status->takeType == 33){
							status->count = 10;
							if (status->movestate == 3) status->movestate = 5;
							else if (status->movestate == 4) status->movestate = 6;
						}
	*/					status->takeStatus = this->status;
						this->status->holdStatus = status;
	//					holdBsp = bsp;
						status->takeWeaponType = this->status->weaponType;	//武器性能情報受け渡し
						status->attackWait = -1000;
						status->attackWaitCount = 2;
		//				status->holdChara = this->status->chara;			//キャラ情報受け渡し
		//				this->status->takeChara = status->chara;			//キャラ情報受け渡し
						if (this->status->hitType == 66) this->status->yamadaShootLaunchCall = true;
						this->status->rollOn = false;
						status->carryWeightGet = this->status->carryWeight;
						status->attackWait = 0;
						if (this->status->hitType != 11){
							if (this->status->movestateGet == 2 || this->status->movestateGet == 4 || (this->status->hitType >= 23 && this->status->hitType != 31 && this->status->hitType != 48)){
								status->attackType = 23;
								if (this->status->hitType >= 23 && this->status->hitType != 31 && this->status->hitType != 48) status->count = 23;
								else status->count = 17;
							}else{
								status->count = 11;
							}
						}
						this->status->hitType = 12;							//持ち上げられ状態
						if (duelOn){
							status->duelPoint++;
							status->duelGetPoint = 1;
							status->duelPointCount = 32;
						}
					}
				//持ち上げ
				}else if (status->z < zTop + heightTop * 2.0 && status->z > zTop && this->status->weaponType > 1){		//基点は底辺
					//武器持ち上げ可能状態
					if (sph.empty() || (status->direc == 0 && this->status->moveX >= 0.0) || (status->direc == 1 && this->status->moveX <= 0.0)){ 
						if (this->status->weaponType == 6) status->takeTopType = 5;	//大八車
						else if (this->status->weaponType > 1) status->takeTopType = 4;
					}
					//デビルチェーン処理
					if (this->status->hitType == 26 && this->status->holdStatus != status && status->weaponType == 1 && 
					!status->objectOn && 				//オブジェクトとの当たり判定は除去
					this->status->takeStatus != status && 	//自分が持ち上げている相手自身との当たり判定除去、馬乗り除く
					this->status->holdStatus != status && 	//自分を持ち上げていた相手自身との当たり判定除去
					status->hitType != 11 && status->hitType != 12 && 			//ダウン中は当たり判定なし
					status->hitType != 25 && status->hitType != 26 && 			//やられ点滅状態の相手には当たり判定なし
					status->hitType != 28 && status->hitType != 29 && status->hitType != 30 && status->hitType != 31 && 			//起き上がり回転中は判定なし
					!status->battleOff && 			//非戦闘状態では当たり判定無し
					!status->coinOn && 			//コイン状態では当たり判定無し
					!status->loseOn && 			//やられ状態では当たり判定無し
					!status->freezeOn){
						holdStatus = status;			//持ち上げ相手取得
						//持っている武器は落とさせる
						if (status->takeStatus){
							if (status->takeStatus->weaponType == 1 && (status->takeStatus->hitType == 25 || status->takeStatus->hitType == 26 || status->takeStatus->loseOn)){
							}else if (status->takeStatus->weaponType > 1){
								status->takeStatus->hitType = 17;
								status->takeStatus->jumpStart = true;
							}else{
								status->takeStatus->hitType = 22;
								status->takeStatus->jumpStart = true;
							}
							if (status->takeStatus->weaponType == 2){		//戸板
							}else if (status->takeStatus->weaponType == 3){		//桶
								status->takeStatus->turn = (int)(status->takeStatus->rnd * 4.0 / (1.0 + RAND_MAX));
							}else if (status->takeStatus->weaponType == 4){		//切り株
								status->takeStatus->rollOn = true;
								status->takeStatus->turn = (int)(status->takeStatus->rnd * 4.0 / (1.0 + RAND_MAX));
							}else if (status->takeStatus->weaponType == 5){		//岩
								status->takeStatus->turn = (int)(status->takeStatus->rnd * 4.0 / (1.0 + RAND_MAX));
							}else if (status->takeStatus->weaponType == 12){		//長ドス
								status->takeStatus->turn = (int)(status->takeStatus->rnd * 8.0 / (1.0 + RAND_MAX));
							}else if (status->takeStatus->weaponType == 13){		//竹やり
								status->takeStatus->turn = (int)(status->takeStatus->rnd * 8.0 / (1.0 + RAND_MAX));
							}else if (status->takeStatus->weaponType == 14){		//寸鉄
								status->takeStatus->turn = 0;
							}else if (status->takeStatus->weaponType == 15){		//分銅鎖
								status->takeStatus->turn = (int)(status->takeStatus->rnd * 5.0 / (1.0 + RAND_MAX));
							}else if (status->takeStatus->weaponType == 16){		//焙烙玉
								status->takeStatus->rollOn = true;
								status->takeStatus->turn = (int)(status->takeStatus->rnd * 4.0 / (1.0 + RAND_MAX));
							}
							status->takeStatus->downCount -= 30;	//ダウン状態短縮
							status->gravAcc = 0.5;
							status->takeStatus->holdStatus = NULL;
							status->takeStatus->areachangeHide = false;
							status->takeStatus->holdType = 0;
							status->takeStatus = NULL;
							if (dsp){
								dsp->holdStatus->gravAcc = 0.5;
								dsp->holdStatus->takeStatus = NULL;
								dsp->holdStatus = NULL;
							}
						}
						status->takeType = 72;
						status->takeStatus = this->status;
						this->status->holdStatus = status;
	//					holdBsp = bsp;
						status->takeWeaponType = this->status->weaponType;	//武器性能情報受け渡し
		//				status->holdChara = this->status->chara;			//キャラ情報受け渡し
		//				this->status->takeChara = status->chara;			//キャラ情報受け渡し
						this->status->hitType = 12;							//持ち上げられ状態
						this->status->rollOn = false;
						status->carryWeightGet = this->status->carryWeight;
					//持ち上げ処理
					}else if ((status->takeType == 2 || (status->takeType == 31 && this->status->weaponType == 6)) && status->takeStatus == NULL && status->hitType == 0){	//複数を持ち上げてしまわないよう処理
						holdStatus = status;			//持ち上げ相手取得
						if (status->takeType == 31 && this->status->weaponType != 6) status->takeType = 2;
						status->takeStatus = this->status;
						this->status->holdStatus = status;
	//					holdBsp = bsp;
						status->takeWeaponType = this->status->weaponType;	//武器性能情報受け渡し
						status->attackWait = -1000;
						status->attackWaitCount = 2;
		//				status->holdChara = this->status->chara;			//キャラ情報受け渡し
		//				this->status->takeChara = status->chara;			//キャラ情報受け渡し
						if (this->status->hitType == 66) this->status->yamadaShootLaunchCall = true;
						this->status->rollOn = false;
						status->carryWeightGet = this->status->carryWeight;
						status->attackWait = 0;
						if (this->status->hitType != 11){
							if (this->status->movestateGet == 2 || this->status->movestateGet == 4 || (this->status->hitType >= 23 && this->status->hitType != 31 && this->status->hitType != 48)){
								status->attackType = 23;
								if (this->status->hitType >= 23 && this->status->hitType != 31 && this->status->hitType != 48) status->count = 23;
								else status->count = 17;
							}else{
								status->count = 11;
							}
						}
						this->status->hitType = 12;							//持ち上げられ状態
						if (duelOn){
							status->duelPoint++;
							status->duelGetPoint = 1;
							status->duelPointCount = 32;
						}
					}
				//桶被り等
				}else if (status->z < zCup + heightCup * 2.0 && status->z > zCup){		//基点は底辺
					//被り処理
	//				if (this->status->weaponType == 3 && this->status->turn == 2 && this->status->z - this->status->topographyZ - this->status->floatZ > 0.0 && status->weaponType == 1 && status->takeType == 0 && status->hitType == 0 && status->attackType == 0){	//複数を持ち上げてしまわないよう処理
					if (this->status->weaponType == 3 && this->status->z - this->status->topographyZ - this->status->floatZ > 0.0 && status->weaponType == 1 && status->takeType == 0 && status->hitType == 0 && status->attackType == 0){	//複数を持ち上げてしまわないよう処理
						status->takeType = 35;
						holdStatus = status;			//持ち上げ相手取得
						status->takeStatus = this->status;
						this->status->holdStatus = status;
						status->takeWeaponType = this->status->weaponType;	//武器性能情報受け渡し
						if (this->status->hitType == 66) this->status->yamadaShootLaunchCall = true;
						this->status->hitType = 12;							//持ち上げられ状態
						this->status->rollOn = false;
						status->carryWeightGet = this->status->carryWeight;
						sound[12]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
					//人乗り処理
					}else if (this->status->weaponType == 1 && this->status->hitType == 0 && this->status->attackType == 0 && this->status->z - this->status->topographyZ - this->status->floatZ > 0.0 && this->status->moveZ < 0.0 && !this->status->loseOn && !this->status->freezeOn && 
					status->weaponType == 1 && status->takeType == 0 && status->hitType == 0 && status->attackType == 0 && !status->loseOn && !status->freezeOn){	//複数を持ち上げてしまわないよう処理
						status->takeType = 36;
						this->status->holdType = 36;
						status->attackWait = 0;
						holdStatus = status;			//持ち上げ相手取得
						status->takeStatus = this->status;
						this->status->holdStatus = status;
						status->takeWeaponType = this->status->weaponType;	//武器性能情報受け渡し
						this->status->movestate = 5;							//持ち上げられ状態
						this->status->count = 12;							//持ち上げられ状態
						status->carryWeightGet = this->status->carryWeight;
					}
				}
			}
		}
		if (this->status->weaponType == 1 && this->status->hitType == 3 && 
		((this->status->direc == 0 && status->x + 16.0 < x - 16.0 + width * 2.0 && status->x + 16.0 > x - 16.0 && status->inputX == 1) ||  		//基点は中心
		(this->status->direc == 1 && status->x + 16.0 < x + width * 2.0 + 16.0 && status->x + 16.0 > x + 16.0 && status->inputX > 127)) &&  		//基点は中心
		status->y < y + depth * 2 && status->y > y - depth * 2		//基点は中心
		){			//人
			//襟つかみ
			if (status->z < zMiddle + heightMiddle * 2.0 && status->z > zMiddle){		//基点は底辺
				if (status->movestate != 3 && status->movestate != 4 && status->hitType == 0 && status->takeStatus == NULL && status->yawaraOn && 
				status->direc != this->status->direc){
					holdStatus = status;			//持ち上げ相手取得
					status->takeStatus = this->status;
					this->status->holdStatus = status;
	//				holdBsp = bsp;
					status->takeWeaponType = this->status->weaponType;	//武器性能情報受け渡し
		//			status->holdChara = this->status->chara;			//キャラ情報受け渡し
		//			this->status->takeChara = status->chara;			//キャラ情報受け渡し
					status->takeType = 142;
					status->count = 0;
					this->status->count = 0;
					this->status->hitType = 12;							//持ち上げられ状態
					this->status->downCount = 89;
					this->status->downfreezeOn = true;
					this->status->takeType = 0;
					this->status->takeStatus = NULL;
					this->status->takeWeaponType = 0;
					sound[66]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
					status->movestate = 0;
					status->moveX = 0.0;
					status->moveY = 0.0;
					status->attackType = 0;
					status->attackWait = 0;
					this->status->attackType = 0;
					this->status->attackWait = 0;
				}
			}
		}
	}
}


void HoldSphere::State(
	)
{
	if (holdStatus){	//持ち上げられ状態時の処理
		//キャラ向き合わせ、両方やるのを忘れずに！
/*		if (holdStatus->direc == status->direc){
			status->direc = abs(status->direc - 1);
			initOn = true;		//状態変化時は必ずやらないと画面上の位置がずれる
		}
*/		if ((status->holdType == 31 && holdStatus->movestate != 3 && holdStatus->movestate != 4) || status->holdType == 91 || status->holdType == 105 || status->holdType == 107 || (status->holdType >= 143 && status->holdType <= 148) || status->holdType == 172 || (status->holdType == 2 && status->weaponType > 1 && status->weaponType <= 11 && (holdStatus->attackType == 22 || holdStatus->attackType == 23))){		//向きが同じ
			if (holdStatus->direc != status->direc){
				status->direc = abs(status->direc - 1);
				initOn = true;		//状態変化時は必ずやらないと画面上の位置がずれる
			}
		}else if (status->holdType != 36 && status->holdType != 38 && status->holdType != 151 && status->holdType != 176){
			if (holdStatus->direc == status->direc){
				status->direc = abs(status->direc - 1);
				initOn = true;		//状態変化時は必ずやらないと画面上の位置がずれる
			}
		}
		
		//持ち上げ相手がやられていたら手放す
		if (status->weaponType == 1 && status->eStatus == 0 && status->sStatus == 0 && !(holdStatus->takeType >= 36 && holdStatus->takeType <= 38) && holdStatus->takeType != 92 && holdStatus->takeType != 98 && holdStatus->takeType != 137 && !(holdStatus->takeType >= 142 && holdStatus->takeType <= 148) && !(holdStatus->takeType >= 151)) status->holdType = 55;
//		if (status->weaponType == 1 && status->eStatus == 0 && status->sStatus == 0 && holdStatus->takeType < 36) status->holdType = 55;

		holdStatus->carryWeightGet = status->carryWeight;
		//持ち上げ相手の動きに連動させる
		if (status->holdType != holdStatus->takeType){
			if (status->holdType == 55) holdStatus->takeType = status->holdType;
			else status->holdType = holdStatus->takeType;
			if (status->weaponType == 1){		//人
				if (status->holdType == 53 || status->holdType == 54){	//加速落とし状態
					status->turn = 1;
				}else{
					status->turn = 0;
				}
			}else if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				if (status->holdType == 35){	//被り状態
					status->turn = 2;
				}else{
					status->turn = 0;
				}
			}else if (status->weaponType == 4){		//切り株
				if (status->holdType == 3){	//持ち上げ叩き開始
					status->turn = 4;
				}else if (status->holdType == 20){	//持ち上げ叩き中間
					status->turn = 4;
				}else if (status->holdType == 4){	//持ち上げ叩き出し切り
					status->turn = 4;
				}else if (status->holdType == 57){	//気合打開始
					status->turn = 0;
				}else if (status->holdType == 58){	//気合打出し切り
					status->turn = 0;
				}else if (status->holdType == 157){	//忍打飛び込み
					status->turn = 0;
				}else if (status->holdType == 158){	//忍打切り込み
					status->turn = 0;
				}else if (status->holdType == 159){	//忍打切り終わり
					status->turn = 0;
				}
			}else if (status->weaponType == 6){		//大八車
				status->turn = 0;
/*				if (status->holdType == 31 || status->holdType == 32){	//引き持ち押し持ち状態
					if (holdStatus->movestate == 1 || holdStatus->movestate == 2 || holdStatus->movestate == 7){	//移動状態
						if (status->count <= 0){
							status->count = 6;
						}else if (status->count == 1){
							status->turn += 1;
							if (status->turn > 3) status->turn = 0;
						}
					}
				}
*/			}else if (status->weaponType == 12){		//長ドス
				if (status->holdType == 2){
					status->turn = 13;	//持ち上げられ状態時は回転状態を0に固定
				}else if (status->holdType == 3 && holdStatus->attackType == 254){	//串刺しシュート開始
					status->turn = 21;
				}else if (status->holdType == 20 && holdStatus->attackType == 254){	//串刺しシュート中間
					status->turn = 21;
				}else if (status->holdType == 3){	//持ち上げ叩き開始
					status->turn = 14;
				}else if (status->holdType == 20){	//持ち上げ叩き中間
					status->turn = 13;
				}else if (status->holdType == 4){	//持ち上げ叩き出し切り
					status->turn = 19;
				}else if (status->holdType == 21){	//フィニッシュ突き刺し開始
					status->turn = 21;
				}else if (status->holdType == 22){	//フィニッシュ突き刺し中間
					status->turn = 21;
				}else if (status->holdType == 23){	//フィニッシュ突き刺し出し切り
					status->turn = 21;
				}else if (status->holdType == 24){	//ドススペシャル１段階
					status->turn = 9;
				}else if (status->holdType == 25){	//ドススペシャル２段階
					status->turn = 10;
				}else if (status->holdType == 26){	//ドススペシャル３段階
					status->turn = 19;
				}else if (status->holdType == 27){	//ドススペシャル４段階
					status->turn = 11;
				}else if (status->holdType == 28){	//ドススペシャル５段階
					status->turn = 12;
				}else if (status->holdType == 46){	//ドスクラッシュ１段階
					status->turn = 14;
				}else if (status->holdType == 47){	//ドスクラッシュ２段階
					status->turn = 13;
				}else if (status->holdType == 48){	//ドスクラッシュ３段階
					status->turn = 20;
				}else if (status->holdType == 49){	//ドスクラッシュ４段階
					status->turn = 19;
				}else if (status->holdType == 50){	//ドスクラッシュ５段階
					status->turn = 23;
				}else if (status->holdType == 51){	//ドスクラッシュ６段階
					status->turn = 15;
				}else if (status->holdType == 56){	//気合打開始
					status->turn = 14;
				}else if (status->holdType == 57){	//気合打開始
					status->turn = 13;
				}else if (status->holdType == 58){	//気合打出し切り
					status->turn = 19;
				}else if (status->holdType == 63){	//うまいバント
					status->turn = 18;
				}else if (status->holdType == 77){	//五代スペシャル１段階
					status->turn = 13;
				}else if (status->holdType == 78){	//五代スペシャル２段階
					status->turn = 19;
				}else if (status->holdType == 79){	//五代スペシャル３段階
					status->turn = 15;
				}else if (status->holdType == 111){	//回転左向き
					status->turn = 19;
				}else if (status->holdType == 112){	//回転下向き
					status->turn = 18;
				}else if (status->holdType == 113){	//回転右向き
					status->turn = 15;
				}else if (status->holdType == 114){	//回転上向き
					status->turn = 14;
				}else if (status->holdType == 115){	//回転突き
					status->turn = 21;
				}else if (status->holdType == 133){	//飛翔斬り武器隠れ
					status->turn = 22;
				}else if (status->holdType == 158){	//忍打切り込み
					status->turn = 19;
				}else if (status->holdType == 159){	//忍打切り終わり
					status->turn = 23;
				}else if (status->holdType == 187){	//必殺ドリブル
					status->turn = 19;
				}else if (status->holdType == 188){	//燕返し１
					status->turn = 20;
				}else if (status->holdType == 189){	//燕返し２
					status->turn = 1;
				}else if (status->holdType == 190){	//燕返し３
					status->turn = 13;
				}else if (status->holdType == 191){	//燕返し４
					status->turn = 19;
				}
			}else if (status->weaponType == 13){		//竹やり
				if (status->holdType == 2){
				}else if (status->holdType == 3 && holdStatus->attackType == 254){	//串刺しシュート開始
					status->turn = 21;
				}else if (status->holdType == 20 && holdStatus->attackType == 254){	//串刺しシュート中間
					status->turn = 21;
				}else if (status->holdType == 3){	//持ち上げ叩き開始
					status->turn = 14;
				}else if (status->holdType == 20){	//持ち上げ叩き中間
					status->turn = 13;
				}else if (status->holdType == 4){	//持ち上げ叩き出し切り
					status->turn = 19;
				}else if (status->holdType == 21){	//フィニッシュ突き刺し開始
					status->turn = 21;
				}else if (status->holdType == 22){	//フィニッシュ突き刺し中間
					status->turn = 21;
				}else if (status->holdType == 23){	//フィニッシュ突き刺し出し切り
					status->turn = 21;
				}else if (status->holdType == 56){	//気合打開始
					status->turn = 14;
				}else if (status->holdType == 57){	//気合打開始
					status->turn = 13;
				}else if (status->holdType == 58){	//気合打出し切り
					status->turn = 19;
				}else if (status->holdType == 63){	//うまいバント
					status->turn = 18;
				}else if (status->holdType == 111){	//回転左向き
					status->turn = 19;
				}else if (status->holdType == 112){	//回転下向き
					status->turn = 18;
				}else if (status->holdType == 113){	//回転右向き
					status->turn = 15;
				}else if (status->holdType == 114){	//回転上向き
					status->turn = 14;
				}else if (status->holdType == 115){	//回転突き
					status->turn = 21;
				}else if (status->holdType == 158){	//忍打切り込み
					status->turn = 19;
				}else if (status->holdType == 159){	//忍打切り終わり
					status->turn = 18;
				}else if (status->holdType == 187){	//必殺ドリブル
					status->turn = 19;
				}else if (status->holdType == 188){	//燕返し１
					status->turn = 20;
				}else if (status->holdType == 189){	//燕返し２
					status->turn = 1;
				}else if (status->holdType == 190){	//燕返し３
					status->turn = 13;
				}else if (status->holdType == 191){	//燕返し４
					status->turn = 19;
				}
			}else if (status->weaponType == 14){		//寸鉄
				if (status->holdType == 42){
					status->turn = 1;		//メリケンアッパー開始
				}else{
					status->turn = 0;
				}
			}else if (status->weaponType == 15){		//分銅鎖
				if (status->holdType == 2){
				}else if (status->holdType == 3){	//持ち上げ叩き開始
					status->turn = 5;
				}else if (status->holdType == 20){	//持ち上げ叩き中間
					status->turn = 6;
				}else if (status->holdType == 4){	//持ち上げ叩き出し切り
					status->turn = 7;
				}else if (status->holdType == 21){	//フィニッシュ突き刺し開始
					status->turn = 8;
				}else if (status->holdType == 22){	//フィニッシュ突き刺し中間
					status->turn = 6;
				}else if (status->holdType == 23){	//フィニッシュ突き刺し出し切り
					status->turn = 7;
				}else if (status->holdType == 56){	//気合打開始
					status->turn = 5;
				}else if (status->holdType == 57){	//気合打開始
					status->turn = 6;
				}else if (status->holdType == 58){	//気合打出し切り
					status->turn = 7;
				}else if (status->holdType == 63){	//うまいバント
					status->turn = 6;
				}else if (status->holdType == 64){	//デビルチェーン第１段階
					status->turn = 12;
				}else if (status->holdType == 65){	//デビルチェーン第２段階
					status->turn = 13;
				}else if (status->holdType == 66){	//デビルチェーン第３段階
					status->turn = 15;
				}else if (status->holdType == 67){	//デビルチェーン第４段階
					status->turn = 15;
				}else if (status->holdType == 68){	//デビルチェーン第５段階
					status->turn = 15;
				}else if (status->holdType == 69){	//デビルチェーン第６段階
					status->turn = 16;
				}else if (status->holdType == 70){	//デビルチェーン第７段階
					status->turn = 17;
				}else if (status->holdType == 72){	//デビルチェーン状態
					status->turn = 14;
				}else if (status->holdType == 84){	//分銅ＳＰしゃがみ状態
					status->turn = 9;
				}else if (status->holdType == 85){	//分銅ＳＰ前方状態
					status->turn = 17;
				}else if (status->holdType == 86){	//分銅ＳＰ後方状態
					status->turn = 6;
				}else if (status->holdType == 111){	//回転左向き
					status->turn = 20;
				}else if (status->holdType == 112){	//回転下向き
					status->turn = 19;
				}else if (status->holdType == 113){	//回転右向き
					status->turn = 18;
				}else if (status->holdType == 114){	//回転上向き
					status->turn = 5;
				}else if (status->holdType == 115){	//回転突き
					status->turn = 13;
				}else if (status->holdType == 158){	//忍打切り込み
					status->turn = 7;
				}else if (status->holdType == 159){	//忍打切り終わり
					status->turn = 23;
				}else if (status->holdType == 187){	//必殺ドリブル
					status->turn = 6;
				}else if (status->holdType == 188){	//燕返し１
					status->turn = 18;
				}else if (status->holdType == 189){	//燕返し２
					status->turn = 6;
				}else if (status->holdType == 190){	//燕返し３
					status->turn = 20;
				}else if (status->holdType == 191){	//燕返し４
					status->turn = 7;
				}
			}else if (status->weaponType == 16){		//焙烙玉
				if (status->holdType == 2){
					status->turn = 0;	//持ち上げられ状態時は回転状態を0に固定
					status->rollOn = false;	//持ち上げられ状態時は回転状態を解除
				}
			}else if (status->weaponType == 17){		//花火
				if (status->holdType == 2){
					status->turn = 0;	//持ち上げられ状態時は回転状態を0に固定
					status->rollOn = false;	//持ち上げられ状態時は回転状態を解除
				}else if (status->holdType == 3){	//持ち上げ叩き開始
					status->turn = 4;
				}else if (status->holdType == 20){	//持ち上げ叩き中間
					status->turn = 5;
				}else if (status->holdType == 4){	//持ち上げ叩き出し切り
					status->turn = 6;
				}
			}else{
				status->turn = 0;	//持ち上げられ状態時は回転状態を0に固定
			}
			initOn = true;		//状態変化時は必ずやらないと画面上の位置がずれる
		}else{
			if (status->weaponType == 6){		//大八車
				if (status->holdType == 31 || status->holdType == 32){	//引き持ち押し持ち状態
					if (holdStatus->movestate == 1 || holdStatus->movestate == 2 || holdStatus->movestate == 7){	//移動状態
						if (status->count <= 0){
							status->count = 6;
						}else if (status->count == 1){
							status->turn += 1;
							if (status->turn > 3) status->turn = 0;
						}
					}
				}
			}
//			initOn = true;		//状態変化時は必ずやらないと画面上の位置がずれる
		}
		
		//相手の攻撃状態時はリバース禁止
		if (holdStatus->attackType) status->downfreezeOn = true;
		else status->downfreezeOn = false;
		
		//攻撃され手放した処理
		if (holdStatus->takeType == 0){
			if (status->weaponType == 1 && (status->hitType == 25 || status->hitType == 26 || status->loseOn)){
			}else if (status->explosionOn){
			}else if (status->weaponType > 1){
				status->hitType = 17;
				status->jumpStart = true;
			}else{
				status->hitType = 22;
				status->jumpStart = true;
			}
			status->downfreezeOn = false;
			if (status->weaponType == 2){		//戸板
				status->turn = 0;	//持ち上げられ状態時は回転状態を0に固定
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 14){		//寸鉄
				status->turn = 0;
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}
			status->downCount -= 30;	//ダウン状態短縮
			status->movestateGet = 0;
			status->tStatusGet = 0;
			status->aStatusGet = 0;
			status->jStatusGet = 0;
			status->gStatusGet = 0;
			if (holdStatus->direc == 0) status->x = holdStatus->x;
			else status->x = holdStatus->x + holdStatus->widthdefault * 2.0 - status->widthdefault * 2.0;
	//		holdStatus->holdChara = -1;
			holdStatus->gravAcc = 0.5;
			holdStatus->takeStatus = NULL;
			status->holdStatus = NULL;
			holdStatus = NULL;
//			holdBsp = NULL;
			status->areachangeHide = false;
		//持ち上げられ処理
		}else if (holdStatus->takeType == 2){
			holdStatus->takeWeaponType = status->weaponType;	//武器性能情報受け渡し
			if (status->weaponType == 2){		//戸板
				status->turn = 0;	//持ち上げられ状態時は回転状態を0に固定
			}else if (status->weaponType == 4){		//切り株
				status->turn = 4;
			}else if (status->weaponType == 12){		//長ドス
				if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc != holdStatus->hitDirec){
						status->turn = 20;
					}else{
						status->turn = 13;	//持ち上げられ状態時は回転状態を0に固定
					}
				}else if (holdStatus->hitType == 3 || holdStatus->attackType == 123){
					status->turn = 18;
				}else if ((holdStatus->movestate == 5 || holdStatus->movestate == 6) && holdStatus->attackType == 0){
					status->turn = 20;
				}else if (holdStatus->attackType == 22 || holdStatus->attackType == 23){
					status->turn = 19;	//武器投げキャッチ
				}else{
					status->turn = 13;	//持ち上げられ状態時は回転状態を0に固定
				}
			}else if (status->weaponType == 13){		//竹やり
				if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc != holdStatus->hitDirec){
						status->turn = 20;
					}else{
						status->turn = 13;	//持ち上げられ状態時は回転状態を0に固定
					}
				}else if (holdStatus->hitType == 3 || holdStatus->attackType == 123){
					status->turn = 18;
				}else if ((holdStatus->movestate == 5 || holdStatus->movestate == 6) && holdStatus->attackType == 0){
					status->turn = 20;
				}else if (holdStatus->attackType == 22 || holdStatus->attackType == 23){
					status->turn = 19;	//武器投げキャッチ
				}else{
					status->turn = 13;	//持ち上げられ状態時は回転状態を0に固定
				}
			}else if (status->weaponType == 15){		//分銅鎖
				if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc != holdStatus->hitDirec){
						status->turn = 10;
					}else{
						status->turn = 11;	//持ち上げられ状態時は回転状態を0に固定
					}
				}else if (holdStatus->hitType == 3 || holdStatus->attackType == 123){
					status->turn = 10;
				}else if ((holdStatus->movestate == 5 || holdStatus->movestate == 6) && holdStatus->attackType == 0){
					status->turn = 9;
				}else if (holdStatus->attackType == 22 || holdStatus->attackType == 23){
					status->turn = 22;
				}else{
					status->turn = 8;	//持ち上げられ状態時は回転状態を8に固定
				}
			}else{
				status->turn = 0;	//持ち上げられ状態時は回転状態を0に固定
			}
			if (status->hitType != 12 && !status->explosionOn) status->hitType = 12;
		//投げられ中間処理
		}else if (holdStatus->takeType == 3){
			holdStatus->takeWeaponType = status->weaponType;	//武器性能情報受け渡し
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 4){		//切り株
				status->turn = 4;
			}
		//投げられ処理
		}else if (holdStatus->takeType == 5){
			status->hitType = 13;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->jumpStart = true;
			if (status->weaponType == 2){		//戸板
				status->turn = 0;	//持ち上げられ状態時は回転状態を0に固定
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//持ち上げ相手を素手状態に
		//	holdStatus->takeType = 0;
		//	holdStatus->takeWeaponType = 0;
//			holdStatus->holdChara = -1;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->blowOnGet = holdStatus->blowOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			holdStatus->takeStatus = NULL;
	//		status->holdStatus = NULL;
			holdStatus = NULL;
//			holdBsp = NULL;
			status->areachangeHide = false;
		//ジャイアントスイング投げられ処理
		}else if (holdStatus->takeType == 9){
			status->gravAcc = 0.05;
			status->hitType = 14;
			status->holdType = 0;
			holdStatus->takeType = 0;
			holdStatus->attackType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			holdStatus->takeStatus = NULL;
	//		status->holdStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//投げ上げられ処理
		}else if (holdStatus->takeType == 10){
			status->gravAcc = 0.7;
			status->hitType = 15;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->jumpStart = true;
	//		holdStatus->holdChara = -1;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			holdStatus->takeStatus = NULL;
	//		status->holdStatus = NULL;
			holdStatus = NULL;
//			holdBsp = NULL;
			status->areachangeHide = false;
		//叩き付けられ処理
		}else if (holdStatus->takeType == 11){
			status->gravAcc = 0.7;
			status->hitType = 16;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
	//		holdStatus->holdChara = -1;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->wStatusGet = holdStatus->wStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			holdStatus->takeStatus = NULL;
	//		status->holdStatus = NULL;
			holdStatus = NULL;
//			holdBsp = NULL;
			status->areachangeHide = false;
		//ブーメラン投げ処理
		}else if (holdStatus->takeType == 29){
			status->hitType = 23;
			status->boomerangCount = 48;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->jumpStart = true;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//ワープシュート処理
		}else if (holdStatus->takeType == 30){
			status->hitType = 24;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->jumpStart = true;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//桶飛び出し処理
		}else if (holdStatus->takeType == 34){
			holdStatus->takeType = 0;
			status->holdType = 0;
			if (status->weaponType > 1){
				status->hitType = 25;
				status->jumpStart = true;
			}else{
				status->hitType = 22;
				status->jumpStart = true;
			}
			if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}
			status->downCount -= 30;	//ダウン状態短縮
			holdStatus->gravAcc = 0.5;
			holdStatus->takeStatus = NULL;
			status->holdStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//人乗り処理
		}else if (holdStatus->takeType == 36){
			if (status->movestate == 3 || status->movestate == 4 || status->hitType != 0){
				holdStatus->takeType = 0;
				status->holdType = 0;
				holdStatus->gravAcc = 0.5;
				holdStatus->takeStatus = NULL;
				status->holdStatus = NULL;
				holdStatus = NULL;
				status->areachangeHide = false;
				status->downCount = 0;
			}else{
				status->movestate = 0;
				status->downCount = 30;
			}
		//人乗り投げられ処理
		}else if (holdStatus->takeType == 37){
			status->holdType = 0;
	//		status->jumpStart = true;
			//投げ相手の各状態を受け渡す
			if (holdStatus->direc == 0) status->moveX = -5.0 - holdStatus->tStatus / 20.0;
			else status->moveX = 5.0 + holdStatus->tStatus / 20.0;
			status->moveZ = 8.0 + status->jStatus / 60.0;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
			status->movestate = 3;
			status->downCount = 0;
			status->downfreezeOn = false;
			sound[15]->play(this->status->screenX + this->status->width, this->status->y, this->status->z, this->status->moveX, this->status->moveY, this->status->moveZ, false);
		//人乗り投げられ中間処理
		}else if (holdStatus->takeType == 38){
			holdStatus->takeWeaponType = status->weaponType;	//武器性能情報受け渡し
			status->downfreezeOn = false;
		//手放し加速落とし終了処理
		}else if (holdStatus->takeType == 55){
			status->holdType = 0;
			if (!status->explosionOn) status->hitType = 11;
			status->downCount -= 120;	//ダウン状態短縮
			status->moveX = 0.0;
			status->moveY = 0.0;
			status->moveZ = 0.0;
			holdStatus->gravAcc = 0.5;
			status->areachangeHide = false;
			holdStatus->takeStatus = NULL;
			status->holdStatus = NULL;
			holdStatus = NULL;
		//窒息飛ばし投げられ処理
		}else if (holdStatus->takeType == 62){
			status->hitType = 34;
			status->holdType = 0;
//			status->downCount -= 30;	//ダウン状態短縮
			status->jumpStart = true;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
	//		status->holdStatus = NULL;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//デビルチェーン処理
		}else if (holdStatus->takeType == 71){
			status->hitType = 26;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			status->jumpStart = true;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//土佐がつを投げられ処理
		}else if (holdStatus->takeType == 82){
			status->hitType = 27;
			status->holdType = 0;
			status->attackCount = 0;
			status->jumpStart = true;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
			}else if (status->weaponType == 5){		//岩
			}else if (status->weaponType == 12){		//長ドス
			}else if (status->weaponType == 13){		//竹やり
			}else if (status->weaponType == 15){		//分銅鎖
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
			}else if (status->weaponType == 17){		//花火
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			status->turn = 0;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->kStatusGet = holdStatus->kStatus;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//ジャイアント投げられ処理
		}else if (holdStatus->takeType == 87){
			status->hitType = 28;
			status->holdType = 0;
			status->count = 0;
			status->jumpStart = true;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
			}else if (status->weaponType == 5){		//岩
			}else if (status->weaponType == 12){		//長ドス
			}else if (status->weaponType == 13){		//竹やり
			}else if (status->weaponType == 15){		//分銅鎖
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
			}else if (status->weaponType == 17){		//花火
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			status->turn = 0;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->kStatusGet = holdStatus->kStatus;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->eMStatusGet = holdStatus->eMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//忍者シュート投げられ処理
		}else if (holdStatus->takeType == 88){
			status->hitType = 29;
			status->holdType = 0;
			status->attackCount = 0;
			status->jumpCount = 0;
			status->count = 140;
			status->holdType = 0;
			status->jumpStart = true;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
			}else if (status->weaponType == 5){		//岩
			}else if (status->weaponType == 12){		//長ドス
			}else if (status->weaponType == 13){		//竹やり
			}else if (status->weaponType == 15){		//分銅鎖
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
			}else if (status->weaponType == 17){		//花火
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			status->turn = 0;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->kStatusGet = holdStatus->kStatus;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//バナナワニ投げられ処理
		}else if (holdStatus->takeType == 89){
			status->hitType = 39;
			status->holdType = 0;
			status->attackCount = 0;
			status->jumpCount = 0;
			status->holdType = 0;
			status->jumpStart = true;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
			}else if (status->weaponType == 5){		//岩
			}else if (status->weaponType == 12){		//長ドス
			}else if (status->weaponType == 13){		//竹やり
			}else if (status->weaponType == 15){		//分銅鎖
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
			}else if (status->weaponType == 17){		//花火
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			status->turn = 0;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->kStatusGet = holdStatus->kStatus;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//圧縮投げ処理
		}else if (holdStatus->takeType == 90){
			status->hitType = 42;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->jumpCount = 1;
			status->jumpStart = true;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//アトミック落とし手放した処理
		}else if (holdStatus->takeType == 92){
			if (status->weaponType == 1 && (status->hitType == 25 || status->hitType == 26 || status->loseOn)){
			}else if (status->weaponType > 1){
				status->hitType = 17;
				status->jumpStart = true;
			}else{
				status->hitDirec = abs(status->direc - 1);
				status->hitType = 2;
				status->holdType = 0;
				status->jumpStart = true;
			}
			if (status->weaponType == 2){		//戸板
				status->turn = 0;	//持ち上げられ状態時は回転状態を0に固定
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 14){		//寸鉄
				status->turn = 0;
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}
			status->downCount -= 120;	//ダウン状態短縮
	//		holdStatus->holdChara = -1;
			holdStatus->gravAcc = 0.5;
			holdStatus->takeStatus = NULL;
			status->holdStatus = NULL;
			holdStatus = NULL;
//			holdBsp = NULL;
			status->areachangeHide = false;
		//人間魚雷投げられ処理
		}else if (holdStatus->takeType == 93){
			status->hitType = 44;
			status->holdType = 0;
			status->downCount += 30;	//ダウン状態延長
			status->count = 34;
			status->jumpStart = true;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->torpedoGet = holdStatus->torpedo;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
	//		status->holdStatus = NULL;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//スクリューパイル手放した処理
		}else if (holdStatus->takeType == 98){
			if (status->weaponType == 1 && (status->hitType == 25 || status->hitType == 26 || status->loseOn)){
			}else if (status->weaponType > 1){
				status->hitType = 17;
				status->jumpStart = true;
			}else{
				status->hitDirec = status->direc;
				status->direc = abs(status->direc - 1);
				status->hitType = 40;
				status->holdType = 0;
				status->jumpStart = true;
			}
			if (status->weaponType == 2){		//戸板
				status->turn = 0;	//持ち上げられ状態時は回転状態を0に固定
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 14){		//寸鉄
				status->turn = 0;
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}
			status->downCount += 30;	//ダウン状態延期
	//		holdStatus->holdChara = -1;
			holdStatus->gravAcc = 0.5;
			holdStatus->takeStatus = NULL;
			status->holdStatus = NULL;
			holdStatus = NULL;
//			holdBsp = NULL;
			status->areachangeHide = false;
		//地獄車投げられ処理
		}else if (holdStatus->takeType == 103){
			status->hitType = 45;
			status->holdType = 0;
//			status->downCount -= 30;	//ダウン状態短縮
			status->jumpStart = true;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->eMStatusGet = holdStatus->eMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
	//		status->holdStatus = NULL;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//ぶよぶよシュート処理
		}else if (holdStatus->takeType == 109){
			status->hitType = 46;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->jumpCount = 1;
			status->jumpStart = true;
			status->count = 0;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->sMStatusGet = holdStatus->sMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//かっくんシュート処理
		}else if (holdStatus->takeType == 110){
			status->hitType = 47;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->jumpStart = true;
			status->count = 0;
			status->jumpCount = 81;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->sMStatusGet = holdStatus->sMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//百舌落とし処理
		}else if (holdStatus->takeType == 132){
			status->hitType = 49;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->jumpCount = 1;
			status->jumpStart = true;
			status->count = 0;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->eMStatusGet = holdStatus->eMStatus;
			status->sMStatusGet = holdStatus->sMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//ブレードシュート処理
		}else if (holdStatus->takeType == 134){
			status->hitType = 50;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->jumpStart = true;
			status->count = 0;
			status->jumpCount = 43;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->wStatusGet = holdStatus->wStatus;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->sMStatusGet = holdStatus->sMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//メガドライブ処理
		}else if (holdStatus->takeType == 135){
			status->hitType = 51;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->jumpStart = true;
			status->count = 0;
			status->jumpCount = 95;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
			}else if (status->weaponType == 5){		//岩
			}else if (status->weaponType == 12){		//長ドス
			}else if (status->weaponType == 13){		//竹やり
			}else if (status->weaponType == 15){		//分銅鎖
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
			}else if (status->weaponType == 17){		//花火
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->kStatusGet = holdStatus->kStatus;
			status->wStatusGet = holdStatus->wStatus;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->sMStatusGet = holdStatus->sMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//人間スタンプ手放した処理
		}else if (holdStatus->takeType == 138){
			if (status->weaponType == 1 && (status->hitType == 25 || status->hitType == 26 || status->loseOn)){
			}else if (status->weaponType > 1){
				status->hitType = 17;
				status->jumpStart = true;
			}else{
				status->hitType = 11;
				status->holdType = 0;
				status->downfreezeOn = false;
			}
			if (status->weaponType == 2){		//戸板
				status->turn = 0;	//持ち上げられ状態時は回転状態を0に固定
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 14){		//寸鉄
				status->turn = 0;
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}
			status->downCount -= 120;	//ダウン状態短縮
	//		holdStatus->holdChara = -1;
			holdStatus->gravAcc = 0.5;
			holdStatus->takeStatus = NULL;
			status->holdStatus = NULL;
			holdStatus = NULL;
//			holdBsp = NULL;
			status->areachangeHide = false;
		//ほえほえシュート処理
		}else if (holdStatus->takeType == 139){
			status->hitType = 52;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->count = 0;
			status->jumpCount = 1;
			status->jumpStart = true;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->wStatusGet = holdStatus->wStatus;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//貫通シュート処理
		}else if (holdStatus->takeType == 140){
			status->hitType = 53;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->count = 0;
			status->jumpCount = 1;
			status->jumpStart = true;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//雷撃カーブ処理
		}else if (holdStatus->takeType == 141){
			status->hitType = 54;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->jumpStart = true;
			status->count = 0;
			status->jumpCount = 35;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->pStatusGet = holdStatus->pStatus;
			status->kStatusGet = holdStatus->kStatus;
			status->wStatusGet = holdStatus->wStatus;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->sMStatusGet = holdStatus->sMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//襟つかみ状態
		}else if (holdStatus->takeType == 142){
			if (status->downCount == 1){
				status->hitType = 33;
				status->count = 72;
				holdStatus->takeType = 0;
				status->holdType = 0;
		//		holdStatus->holdChara = -1;
				holdStatus->gravAcc = 0.5;
				holdStatus->takeStatus = NULL;
				status->holdStatus = NULL;
				holdStatus = NULL;
	//			holdBsp = NULL;
				status->areachangeHide = false;
				status->downfreezeOn = false;
				status->downCount = 0;
			}
		//背負い投げ状態
		}else if (holdStatus->takeType == 148){
			status->downCount = (432 - (status->eStatus + status->sStatus / 4 + status->eMStatus / 4)) / 3;
			if (status->downCount > 432) status->downCount = 0;
		//ナッツシュート処理
		}else if (holdStatus->takeType == 149){
			status->hitType = 55;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->jumpCount = 1;
			status->jumpStart = true;
			status->count = 8;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//アッパーシュート処理
		}else if (holdStatus->takeType == 150){
			status->hitType = 56;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->count = 0;
			status->jumpCount = 64;
			status->jumpStart = true;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//手放しそのまま落とし終了処理
		}else if (holdStatus->takeType == 152){
			status->holdType = 0;
			status->moveX = 0.0;
			status->moveY = 0.0;
			status->moveZ = holdStatus->moveZ;
			holdStatus->gravAcc = 0.5;
			holdStatus->takeWeaponType = 0;
			status->areachangeHide = false;
			holdStatus->takeStatus = NULL;
			status->holdStatus = NULL;
			holdStatus = NULL;
		//爆風シュート処理
		}else if (holdStatus->takeType == 153){
			status->hitType = 58;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->count = 0;
			status->jumpCount = 1;
			status->jumpStart = true;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->eMStatusGet = holdStatus->eMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//真空シュート処理
		}else if (holdStatus->takeType == 154){
			status->hitType = 59;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->jumpCount = 105;
			status->jumpStart = true;
			status->count = 0;
			status->boomerangCount = 6;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->pStatusGet = holdStatus->pStatus;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//ゼットシュート処理
		}else if (holdStatus->takeType == 155){
			status->hitType = 60;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->count = 0;
			status->jumpCount = 33;
			status->jumpStart = true;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->hStatusGet = holdStatus->hStatus;
			status->eMStatusGet = holdStatus->eMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//よろめき飛ばし処理
		}else if (holdStatus->takeType == 164){
			status->gravAcc = 0.5;
			status->hitType = 62;
			status->holdType = 0;
			status->count = 197;	//ダウン状態短縮
			status->hitDirec = abs(status->direc - 1);
	//		holdStatus->holdChara = -1;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			holdStatus->takeStatus = NULL;
	//		status->holdStatus = NULL;
			holdStatus = NULL;
//			holdBsp = NULL;
			status->areachangeHide = false;
		//山田のシュート処理
		}else if (holdStatus->takeType == 165){
			status->hitType = 66;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->count = 0;
			status->jumpCount = 130;
			status->jumpStart = true;
			status->yamadaShootCall = false;
			status->yamadaShootLaunchCall = false;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->hStatusGet = holdStatus->hStatus;
			status->eMStatusGet = holdStatus->eMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//気合球処理
		}else if (holdStatus->takeType == 166){
			status->hitType = 73;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->count = 16;
			status->jumpStart = true;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->eMStatusGet = holdStatus->eMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//ばく転首投げ処理
		}else if (holdStatus->takeType == 167){
			status->hitType = 11;
		}else if (holdStatus->takeType == 169){
			status->hitType = 74;
			status->holdType = 0;
//			status->downCount -= 30;	//ダウン状態短縮
			status->count = 17;
			status->jumpStart = true;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->kStatusGet = holdStatus->kStatus;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->eMStatusGet = holdStatus->eMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//首掴み落とし手放した処理
		}else if (holdStatus->takeType == 173){
			if (status->weaponType == 1 && (status->hitType == 25 || status->hitType == 26 || status->loseOn)){
			}else if (status->weaponType > 1){
				status->hitType = 17;
				status->jumpStart = true;
			}else{
				status->direc = abs(status->direc - 1);
				status->hitDirec = status->direc;
				status->hitType = 76;
				status->holdType = 0;
				status->jumpStart = true;
			}
//			status->downCount -= 120;	//ダウン状態短縮
	//		holdStatus->holdChara = -1;
			holdStatus->gravAcc = 0.5;
			holdStatus->takeStatus = NULL;
			status->holdStatus = NULL;
			holdStatus = NULL;
//			holdBsp = NULL;
			status->areachangeHide = false;
		//超速球処理
		}else if (holdStatus->takeType == 174){
			status->hitType = 77;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->count = 0;
			status->jumpCount = 0;
			status->jumpStart = true;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->hStatusGet = holdStatus->hStatus;
			status->eMStatusGet = holdStatus->eMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//串刺しシュート処理
		}else if (holdStatus->takeType == 175){
			status->hitType = 78;
			status->holdType = 0;
			status->downCount -= 30;	//ダウン状態短縮
			status->count = 0;
			status->jumpCount = 17;
			status->jumpStart = true;
			if (status->weaponType == 17){		//花火
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->hStatusGet = holdStatus->hStatus;
			status->eMStatusGet = holdStatus->eMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//手放し吹っ飛び落とし終了処理
		}else if (holdStatus->takeType == 177){
			status->holdType = 0;
			status->moveZ = holdStatus->moveZ;
			holdStatus->gravAcc = 0.5;
			holdStatus->takeWeaponType = 0;
			status->areachangeHide = false;
			holdStatus->takeStatus = NULL;
			status->holdStatus = NULL;
			holdStatus = NULL;
		//モンゴルシュート処理
		}else if (holdStatus->takeType == 178){
			status->hitType = 79;
			status->holdType = 0;
			status->jumpCount = 324;
			status->jumpStart = true;
			status->count = 41;
			if (status->weaponType == 4){		//切り株
				status->rollOn = true;
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
			}else if (status->weaponType == 17){		//花火
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->kStatusGet = holdStatus->kStatus;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//カナリアシュート処理
		}else if (holdStatus->takeType == 179){
			status->hitType = 80;
			status->holdType = 0;
			status->jumpCount = 300;
			status->jumpStart = true;
			status->count = 0;
			if (status->weaponType == 4){		//切り株
				status->rollOn = true;
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
			}else if (status->weaponType == 17){		//花火
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->kStatusGet = holdStatus->kStatus;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->hStatusGet = holdStatus->hStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//ピラニアシュート投げられ処理
		}else if (holdStatus->takeType == 180){
			status->hitType = 81;
			status->holdType = 0;
			status->attackCount = 0;
			status->jumpCount = 17;
			status->jumpStart = true;
			status->count = 8;
			if (status->weaponType == 4){		//切り株
				status->rollOn = true;
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
			}else if (status->weaponType == 17){		//花火
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			status->turn = 0;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->kStatusGet = holdStatus->kStatus;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->eMStatusGet = holdStatus->eMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//オーソレシュート投げられ処理
		}else if (holdStatus->takeType == 181){
			status->hitType = 82;
			status->holdType = 0;
			status->attackCount = 0;
			status->jumpCount = 0;
			status->jumpStart = true;
			status->count = 8;
			if (status->weaponType == 4){		//切り株
				status->rollOn = true;
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
			}else if (status->weaponType == 17){		//花火
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			status->turn = 0;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->kStatusGet = holdStatus->kStatus;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->eMStatusGet = holdStatus->eMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//背負いスペシャル処理
		}else if (holdStatus->takeType == 182){
			status->hitType = 83;
			status->holdType = 0;
//			status->downCount -= 30;	//ダウン状態短縮
			status->count = 17;
			status->jumpStart = true;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->kStatusGet = holdStatus->kStatus;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->eMStatusGet = holdStatus->eMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//ホップ処理
		}else if (holdStatus->takeType == 183){
			status->hitType = 84;
			status->holdType = 0;
			status->count = 0;
			status->jumpCount = 25;
			status->jumpStart = true;
			if (status->weaponType == 2){		//戸板
			}else if (status->weaponType == 3){		//桶
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 4){		//切り株
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 5){		//岩
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 12){		//長ドス
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 13){		//竹やり
				status->turn = (int)(status->rnd * 8.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 15){		//分銅鎖
				status->turn = (int)(status->rnd * 5.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 16){		//焙烙玉
				status->rollOn = true;
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
			}else if (status->weaponType == 17){		//花火
				status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				if (!holdStatus->firefightOn){	//火消し効果
					if (!status->merikenOn) status->magicCount = 224;
					status->merikenOn = true;
				}
			}
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->hStatusGet = holdStatus->hStatus;
			status->eMStatusGet = holdStatus->eMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->bomberOnGet = holdStatus->bomberOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		//音速投げ処理
		}else if (holdStatus->takeType == 186){
			status->hitType = 89;
			status->holdType = 0;
//			status->downCount -= 30;	//ダウン状態短縮
			status->count = 0;
			status->jumpStart = true;
			//投げ相手の各状態を受け渡す
			status->movestateGet = holdStatus->movestate;
			status->kStatusGet = holdStatus->kStatus;
			status->tStatusGet = holdStatus->tStatus;
			status->aStatusGet = holdStatus->aStatus;
			status->jStatusGet = holdStatus->jStatus;
			status->gStatusGet = holdStatus->gStatus;
			status->eMStatusGet = holdStatus->eMStatus;
			status->paralyzeOnGet = holdStatus->paralyzeOn;
			status->wrathOnGet = holdStatus->wrathOn;
			status->venomOnGet = holdStatus->venomOn;
			status->patienceOnGet = holdStatus->patienceOn;
			status->targetX = holdStatus->targetX;
			status->targetY = holdStatus->targetY;
			status->targetZ = holdStatus->targetZ;
			status->targetTopographyZ = holdStatus->targetTopographyZ;
			holdStatus->takeStatus = NULL;
			holdStatus = NULL;
			status->areachangeHide = false;
		}
	}
}


bool HoldSphere::Move(
	)
{
	if (holdStatus){	//持ち上げられ状態時の処理
			
		//キャラ向き合わせ、両方やるのを忘れずに！
		if ((status->holdType == 31 && holdStatus->movestate != 3 && holdStatus->movestate != 4) || status->holdType == 91 || status->holdType == 105 || status->holdType == 107 || (status->holdType >= 143 && status->holdType <= 148) || status->holdType == 172 || (status->holdType == 2 && status->weaponType > 1 && status->weaponType <= 11 && (holdStatus->attackType == 22 || holdStatus->attackType == 23))){		//向きが同じ
			if (holdStatus->direc != status->direc){
				status->direc = abs(status->direc - 1);
				initOn = true;		//状態変化時は必ずやらないと画面上の位置がずれる
			}
		}else if (status->holdType != 36 && status->holdType != 38 && status->holdType != 151 && status->holdType != 176){
			if (holdStatus->direc == status->direc){
				status->direc = abs(status->direc - 1);
				initOn = true;		//状態変化時は必ずやらないと画面上の位置がずれる
			}
		}

		if (status->holdType == 1){		//まだ持ち上がってない状態
			gapHoldx = 0.0;
			gapHoldy = 0.0;
			gapHoldz = 0.0;
		}else if (status->holdType == 2){		//持ち上げられ状態
			if (this->status->weaponType == 1){			//人
				if (holdStatus->count <= 4 && holdStatus->movestate == 2 && holdStatus->dashStopCount == 0) gapHoldx = 2.0;
				else gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = holdStatus->height * 2;
				if ((holdStatus->movestate == 5 || holdStatus->movestate == 6) && holdStatus->attackType == 0){
				}else if (holdStatus->hitType == 3 || holdStatus->attackType == 123){
					gapHoldx = -16.0;
					gapHoldy = 0.0;
					gapHoldz = 2.0 * 2.0;
				}
			}else if (this->status->weaponType == 2){	//戸板
				if ((holdStatus->movestate == 5 || holdStatus->movestate == 6) && holdStatus->attackType == 0){
					gapHoldx = -10.0;
					gapHoldy = 0.0;
					gapHoldz = 0.0 * 2.0;
				}else if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc == holdStatus->hitDirec){
						gapHoldx = -8.0;
						gapHoldy = 0.0;
						gapHoldz = 19.0 * 2.0;
					}else{
						gapHoldx = -28.0;
						gapHoldy = 0.0;
						gapHoldz = 13.0 * 2.0;
					}
				}else if (holdStatus->hitType == 3 || holdStatus->attackType == 123){
					gapHoldx = -12.0;
					gapHoldy = 0.0;
					gapHoldz = 6.0 * 2.0;
				}else if (holdStatus->attackType == 22 || holdStatus->attackType == 23){
					gapHoldx = -26.0;
					gapHoldy = 0.0;
					gapHoldz = 12.0 * 2.0;
				}else{
					if (holdStatus->count <= 4 && holdStatus->movestate == 2 && holdStatus->dashStopCount == 0) gapHoldx = 2.0;
					else gapHoldx = 0.0;
					gapHoldy = 0.0;
					gapHoldz = holdStatus->height * 2;
				}
			}else if (this->status->weaponType == 3){	//桶
				if ((holdStatus->movestate == 5 || holdStatus->movestate == 6) && holdStatus->attackType == 0){
					gapHoldx = -10.0;
					gapHoldy = 0.0;
					gapHoldz = 0.0 * 2.0;
				}else if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc == holdStatus->hitDirec){
						gapHoldx = -16.0;
						gapHoldy = 0.0;
						gapHoldz = 14.0 * 2.0;
					}else{
						gapHoldx = -32.0;
						gapHoldy = 0.0;
						gapHoldz = 4.0 * 2.0;
					}
				}else if (holdStatus->hitType == 3 || holdStatus->attackType == 123){
					gapHoldx = -16.0;
					gapHoldy = 0.0;
					gapHoldz = 2.0 * 2.0;
				}else if (holdStatus->attackType == 22 || holdStatus->attackType == 23){
					gapHoldx = -22.0;
					gapHoldy = 0.0;
					gapHoldz = 4.0 * 2.0;
				}else{
					if (holdStatus->count <= 4 && holdStatus->movestate == 2 && holdStatus->dashStopCount == 0) gapHoldx = 2.0;
					else gapHoldx = 0.0;
					gapHoldy = 0.0;
					gapHoldz = holdStatus->height * 2;
				}
			}else if (this->status->weaponType == 4){	//切り株
				if ((holdStatus->movestate == 5 || holdStatus->movestate == 6) && holdStatus->attackType == 0){
					gapHoldx = -10.0;
					gapHoldy = 0.0;
					gapHoldz = 0.0 * 2.0;
				}else if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc == holdStatus->hitDirec){
						gapHoldx = -16.0;
						gapHoldy = 0.0;
						gapHoldz = 14.0 * 2.0;
					}else{
						gapHoldx = -32.0;
						gapHoldy = 0.0;
						gapHoldz = 4.0 * 2.0;
					}
				}else if (holdStatus->hitType == 3 || holdStatus->attackType == 123){
					gapHoldx = -16.0;
					gapHoldy = 0.0;
					gapHoldz = 2.0 * 2.0;
				}else if (holdStatus->attackType == 22 || holdStatus->attackType == 23){
					gapHoldx = -22.0;
					gapHoldy = 0.0;
					gapHoldz = 4.0 * 2.0;
				}else{
					if (holdStatus->count <= 4 && holdStatus->movestate == 2 && holdStatus->dashStopCount == 0) gapHoldx = 2.0;
					else gapHoldx = 0.0;
					gapHoldy = 0.0;
					gapHoldz = holdStatus->height * 2;
				}
			}else if (this->status->weaponType == 5){	//岩
				if ((holdStatus->movestate == 5 || holdStatus->movestate == 6) && holdStatus->attackType == 0){
					gapHoldx = -10.0;
					gapHoldy = 0.0;
					gapHoldz = 0.0 * 2.0;
				}else if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc == holdStatus->hitDirec){
						gapHoldx = -16.0;
						gapHoldy = 0.0;
						gapHoldz = 14.0 * 2.0;
					}else{
						gapHoldx = -32.0;
						gapHoldy = 0.0;
						gapHoldz = 4.0 * 2.0;
					}
				}else if (holdStatus->hitType == 3 || holdStatus->attackType == 123){
					gapHoldx = -16.0;
					gapHoldy = 0.0;
					gapHoldz = 2.0 * 2.0;
				}else if (holdStatus->attackType == 22 || holdStatus->attackType == 23){
					gapHoldx = -22.0;
					gapHoldy = 0.0;
					gapHoldz = 4.0 * 2.0;
				}else{
					if (holdStatus->count <= 4 && holdStatus->movestate == 2 && holdStatus->dashStopCount == 0) gapHoldx = 2.0;
					else gapHoldx = 0.0;
					gapHoldy = 0.0;
					gapHoldz = holdStatus->height * 2;
				}
			}else if (this->status->weaponType == 6){	//大八車
				if ((holdStatus->movestate == 5 || holdStatus->movestate == 6) && holdStatus->attackType == 0){
					gapHoldx = -8.0;
					gapHoldy = 0.0;
					gapHoldz = 0.0 * 2.0;
				}else if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc == holdStatus->hitDirec){
						gapHoldx = -6.0;
						gapHoldy = 0.0;
						gapHoldz = 10.0 * 2.0;
					}else{
						gapHoldx = -24.0;
						gapHoldy = 0.0;
						gapHoldz = 4.0 * 2.0;
					}
				}else if (holdStatus->hitType == 3 || holdStatus->attackType == 123){
					gapHoldx = -16.0;
					gapHoldy = 0.0;
					gapHoldz = 2.0 * 2.0;
				}else if (holdStatus->attackType == 22 || holdStatus->attackType == 23){
					gapHoldx = -30.0;
					gapHoldy = 0.0;
					gapHoldz = 4.0 * 2.0;
				}else{
					if (holdStatus->count <= 4 && holdStatus->movestate == 2 && holdStatus->dashStopCount == 0) gapHoldx = 10.0;
					else gapHoldx = 8.0;
					gapHoldy = 0.0;
					gapHoldz = (holdStatus->height - 3.0) * 2;
				}
			}else if (this->status->weaponType == 11){	//石ころ
				if ((holdStatus->movestate == 5 || holdStatus->movestate == 6) && holdStatus->attackType == 0){
					gapHoldx = -6.0;
					gapHoldy = 0.0;
					gapHoldz = 4.0 * 2.0;
				}else if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc == holdStatus->hitDirec){
						gapHoldx = 10.0;
						gapHoldy = 0.0;
						gapHoldz = 17.0 * 2.0;
					}else{
						gapHoldx = -28.0;
						gapHoldy = 0.0;
						gapHoldz = 15.0 * 2.0;
					}
				}else if (holdStatus->hitType == 3 || holdStatus->attackType == 123){
					gapHoldx = -8.0;
					gapHoldy = 0.0;
					gapHoldz = 8.0 * 2.0;
				}else if (holdStatus->attackType == 22 || holdStatus->attackType == 23){
					gapHoldx = -16.0;
					gapHoldy = 0.0;
					gapHoldz = 13.0 * 2.0;
				}else{
					gapHoldx = 0.0;
					gapHoldy = 0.0;
					gapHoldz = (holdStatus->height - 15.0) * 2;
				}
			}else if (this->status->weaponType == 12){	//長ドス
				if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc == holdStatus->hitDirec){
						gapHoldx = 22.0;
						gapHoldy = 0.0;
						gapHoldz = 17.0 * 2.0;
					}else{
						gapHoldx = -24.0;
						gapHoldy = 0.0;
						gapHoldz = 9.0 * 2.0;
					}
				}else if (holdStatus->hitType == 3 || holdStatus->attackType == 123){
					gapHoldx = -18.0;
					gapHoldy = 0.0;
					gapHoldz = 0.0 * 2.0;
				}else if (holdStatus->attackType == 22 || holdStatus->attackType == 23){
					gapHoldx = -24.0;
					gapHoldy = 0.0;
					gapHoldz = 10.0 * 2.0;
				}else if (holdStatus->movestate == 3 || holdStatus->movestate == 4){
					gapHoldx = 18.0;
					gapHoldy = 0.0;
					gapHoldz = 11.0 * 2;
				}else if ((holdStatus->movestate == 5 || holdStatus->movestate == 6) && holdStatus->attackType == 0){
					gapHoldx = -4.0;
					gapHoldy = 0.0;
					gapHoldz = 4.0 * 2.0;
				}else{
					gapHoldx = 14.0;
					gapHoldy = 0.0;
					gapHoldz = (holdStatus->height - 16.0) * 2;
				}
			}else if (this->status->weaponType == 13){	//竹やり
				if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc == holdStatus->hitDirec){
						gapHoldx = 26.0;
						gapHoldy = 0.0;
						gapHoldz = 17.0 * 2.0;
					}else{
						gapHoldx = -24.0;
						gapHoldy = 0.0;
						gapHoldz = 9.0 * 2.0;
					}
				}else if (holdStatus->hitType == 3 || holdStatus->attackType == 123){
					gapHoldx = -12.0;
					gapHoldy = 0.0;
					gapHoldz = 0.0 * 2.0;
				}else if (holdStatus->attackType == 22 || holdStatus->attackType == 23){
					gapHoldx = -32.0;
					gapHoldy = 0.0;
					gapHoldz = 10.0 * 2.0;
				}else if (holdStatus->movestate == 3 || holdStatus->movestate == 4){
					gapHoldx = 16.0;
					gapHoldy = 0.0;
					gapHoldz = (holdStatus->height - 17.0) * 2;
				}else if ((holdStatus->movestate == 5 || holdStatus->movestate == 6) && holdStatus->attackType == 0){
					gapHoldx = -6.0;
					gapHoldy = 0.0;
					gapHoldz = 3.0 * 2.0;
				}else{
					gapHoldx = 18.0;
					gapHoldy = 0.0;
					gapHoldz = (holdStatus->height - 15.0) * 2;
				}
			}else if (this->status->weaponType == 14){	//寸鉄
				if ((holdStatus->movestate == 5 || holdStatus->movestate == 6) && holdStatus->attackType == 0){
					gapHoldx = -6.0;
					gapHoldy = 0.0;
					gapHoldz = 4.0 * 2.0;
				}else if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc == holdStatus->hitDirec){
						gapHoldx = 10.0;
						gapHoldy = 0.0;
						gapHoldz = 17.0 * 2.0;
					}else{
						gapHoldx = -28.0;
						gapHoldy = 0.0;
						gapHoldz = 15.0 * 2.0;
					}
				}else if (holdStatus->hitType == 3 || holdStatus->attackType == 123){
					gapHoldx = -8.0;
					gapHoldy = 0.0;
					gapHoldz = 8.0 * 2.0;
				}else if (holdStatus->attackType == 22 || holdStatus->attackType == 23){
					gapHoldx = -16.0;
					gapHoldy = 0.0;
					gapHoldz = 13.0 * 2.0;
				}else{
					gapHoldx = 0.0;
					gapHoldy = 0.0;
					gapHoldz = (holdStatus->height - 15.0) * 2;
				}
			}else if (this->status->weaponType == 15){	//分銅鎖
				if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc == holdStatus->hitDirec){
						gapHoldx = 22.0;
						gapHoldy = 0.0;
						gapHoldz = 7.0 * 2.0;
					}else{
						gapHoldx = -8.0;
						gapHoldy = 0.0;
						gapHoldz = 7.0 * 2.0;
					}
				}else if (holdStatus->hitType == 3 || holdStatus->attackType == 123){
					gapHoldx = 2.0;
					gapHoldy = 0.0;
					gapHoldz = 5.0 * 2.0;
				}else if (holdStatus->attackType == 22 || holdStatus->attackType == 23){
					gapHoldx = 0.0;
					gapHoldy = 0.0;
					gapHoldz = 7.0 * 2.0;
				}else if (holdStatus->movestate == 3 || holdStatus->movestate == 4){
					gapHoldx = 18.0;
					gapHoldy = 0.0;
					gapHoldz = (holdStatus->height - 31.0) * 2;
				}else if ((holdStatus->movestate == 5 || holdStatus->movestate == 6) && holdStatus->attackType == 0){
					gapHoldx = 14.0;
					gapHoldy = 0.0;
					gapHoldz = 1.0 * 2.0;
				}else{
					gapHoldx = 18.0;
					gapHoldy = 0.0;
					gapHoldz = (holdStatus->height - 29.0) * 2;
				}
			}else if (this->status->weaponType == 16){	//焙烙玉
				if ((holdStatus->movestate == 5 || holdStatus->movestate == 6) && holdStatus->attackType == 0){
					gapHoldx = -6.0;
					gapHoldy = 0.0;
					gapHoldz = 4.0 * 2.0;
				}else if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc == holdStatus->hitDirec){
						gapHoldx = 10.0;
						gapHoldy = 0.0;
						gapHoldz = 17.0 * 2.0;
					}else{
						gapHoldx = -28.0;
						gapHoldy = 0.0;
						gapHoldz = 15.0 * 2.0;
					}
				}else if (holdStatus->hitType == 3 || holdStatus->attackType == 123){
					gapHoldx = -8.0;
					gapHoldy = 0.0;
					gapHoldz = 8.0 * 2.0;
				}else if (holdStatus->attackType == 22 || holdStatus->attackType == 23){
					gapHoldx = -16.0;
					gapHoldy = 0.0;
					gapHoldz = 13.0 * 2.0;
				}else{
					gapHoldx = 0.0;
					gapHoldy = 0.0;
					gapHoldz = (holdStatus->height - 15.0) * 2;
				}
			}else if (this->status->weaponType == 17){	//花火
				if ((holdStatus->movestate == 5 || holdStatus->movestate == 6) && holdStatus->attackType == 0){
					gapHoldx = -6.0;
					gapHoldy = 0.0;
					gapHoldz = 4.0 * 2.0;
				}else if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc == holdStatus->hitDirec){
						gapHoldx = 10.0;
						gapHoldy = 0.0;
						gapHoldz = 17.0 * 2.0;
					}else{
						gapHoldx = -28.0;
						gapHoldy = 0.0;
						gapHoldz = 15.0 * 2.0;
					}
				}else if (holdStatus->hitType == 3 || holdStatus->attackType == 123){
					gapHoldx = -8.0;
					gapHoldy = 0.0;
					gapHoldz = 8.0 * 2.0;
				}else if (holdStatus->attackType == 22 || holdStatus->attackType == 23){
					gapHoldx = -16.0;
					gapHoldy = 0.0;
					gapHoldz = 13.0 * 2.0;
				}else{
					gapHoldx = 0.0;
					gapHoldy = 0.0;
					gapHoldz = (holdStatus->height - 15.0) * 2;
				}
			}
		}else if (status->holdType == 3){		//持ち上げられ叩き開始状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = 4.0;
				gapHoldy = 0.0;
				gapHoldz = 32.0 * 2;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = 8.0;
				gapHoldy = 0.0;
				gapHoldz = 31.0 * 2;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = 8.0;
				gapHoldy = 0.0;
				gapHoldz = 32.0 * 2;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = 8.0;
				gapHoldy = 0.0;
				gapHoldz = 31.0 * 2;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = 8.0;
				gapHoldy = 0.0;
				gapHoldz = 32.0 * 2;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = 16.0;
				gapHoldy = 0.0;
				gapHoldz = 30 * 2;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = 24.0;
				gapHoldy = 0.0;
				gapHoldz = 31 * 2;
			}else if (this->status->weaponType == 12){	//長ドス
				if (holdStatus->attackType == 254){	//串刺しシュート
					gapHoldx = 8.0;
					gapHoldy = 0.0;
					gapHoldz = 30 * 2;
				}else{
					gapHoldx = 32.0;
					gapHoldy = 0.0;
					gapHoldz = 29 * 2;
				}
			}else if (this->status->weaponType == 13){	//竹やり
				if (holdStatus->attackType == 254){	//串刺しシュート
					gapHoldx = 14.0;
					gapHoldy = 0.0;
					gapHoldz = 30 * 2;
				}else{
					gapHoldx = 36.0;
					gapHoldy = 0.0;
					gapHoldz = 28 * 2;
				}
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = 24.0;
				gapHoldy = 0.0;
				gapHoldz = 31 * 2;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = 32.0;
				gapHoldy = 0.0;
				gapHoldz = 33 * 2;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = 24.0;
				gapHoldy = 0.0;
				gapHoldz = 31 * 2;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = 24.0;
				gapHoldy = 0.0;
				gapHoldz = 31 * 2;
			}
		}else if (status->holdType == 4){		//持ち上げられ叩き出し切り状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = -48.0;
				gapHoldy = 0.0;
				gapHoldz = 10.0 * 2.0;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = -40.0;
				gapHoldy = 0.0;
				gapHoldz = 20.0 * 2.0;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = -34.0;
				gapHoldy = 0.0;
				gapHoldz = 13.0 * 2.0;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = -34.0;
				gapHoldy = 0.0;
				gapHoldz = 13.0 * 2.0;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = -34.0;
				gapHoldy = 0.0;
				gapHoldz = 13.0 * 2.0;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = -52.0;
				gapHoldy = 0.0;
				gapHoldz = 7.0 * 2.0;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = -26.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -44.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -52.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -26.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = -50.0;
				gapHoldy = 0.0;
				gapHoldz = 14.0 * 2.0;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -32.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -32.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}
		}else if (status->holdType == 6){		//足つかまれ状態
			if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
				if (holdStatus->direc == holdStatus->hitDirec){
					gapHoldx = -24.0;
					gapHoldy = 0.0;
					gapHoldz = 7.0 * 2.0;
				}else{
					gapHoldx = -40.0;
					gapHoldy = 0.0;
					gapHoldz = 7.0 * 2.0;
				}
			}else{
				gapHoldx = -32.0;
				gapHoldy = 0.0;
				gapHoldz = 7.0 * 2.0;
			}
		}else if (status->holdType == 7){		//ジャイアントスイング状態奥
			gapHoldx = -30.0;
			gapHoldy = 0.0;
			gapHoldz = 7.0 * 2.0;
		}else if (status->holdType == 8){		//ジャイアントスイング状態手前
			gapHoldx = -30.0;
			gapHoldy = 0.0;
			gapHoldz = 7.0 * 2.0;
		}else if (status->holdType == 12){		//馬乗り状態
			gapHoldx = 0.0;
			gapHoldy = 0.0;
			gapHoldz = 0.0;
		}else if (status->holdType == 20){		//持ち上げられ叩き中間状態
			if (this->status->weaponType == 11){	//石ころ
				gapHoldx = 18.0;
				gapHoldy = 0.0;
				gapHoldz = 31.0 * 2;
			}else if (this->status->weaponType == 12){	//長ドス
				if (holdStatus->attackType == 254){	//串刺しシュート
					gapHoldx = 0.0;
					gapHoldy = 0.0;
					gapHoldz = 31 * 2;
				}else{
					gapHoldx = 20.0;
					gapHoldy = 0.0;
					gapHoldz = 29 * 2;
				}
			}else if (this->status->weaponType == 13){	//竹やり
				if (holdStatus->attackType == 254){	//串刺しシュート
					gapHoldx = 4.0;
					gapHoldy = 0.0;
					gapHoldz = 31.0 * 2;
				}else{
					gapHoldx = 26.0;
					gapHoldy = 0.0;
					gapHoldz = 30.0 * 2;
				}
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = 18.0;
				gapHoldy = 0.0;
				gapHoldz = 31.0 * 2;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = 24.0;
				gapHoldy = 0.0;
				gapHoldz = 37.0 * 2;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = 18.0;
				gapHoldy = 0.0;
				gapHoldz = 31.0 * 2;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = 18.0;
				gapHoldy = 0.0;
				gapHoldz = 31.0 * 2;
			}
		}else if (status->holdType == 21){		//フィニッシュ突き刺し開始状態
			if (this->status->weaponType == 11){	//石ころ
				gapHoldx = 4.0;
				gapHoldy = 0.0;
				gapHoldz = 15.0 * 2;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -12.0;
				gapHoldy = 0.0;
				gapHoldz = 13.0 * 2;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -22.0;
				gapHoldy = 0.0;
				gapHoldz = 13.0 * 2;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = 4.0;
				gapHoldy = 0.0;
				gapHoldz = 15.0 * 2;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = 24.0;
				gapHoldy = 0.0;
				gapHoldz = 1.0 * 2;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -2.0;
				gapHoldy = 0.0;
				gapHoldz = 15.0 * 2;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -2.0;
				gapHoldy = 0.0;
				gapHoldz = 15.0 * 2;
			}
		}else if (status->holdType == 22){		//フィニッシュ突き刺し中間状態
			if (this->status->weaponType == 11){	//石ころ
				gapHoldx = -2.0;
				gapHoldy = 0.0;
				gapHoldz = 19.0 * 2;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -20.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -30.0;
				gapHoldy = 0.0;
				gapHoldz = 19.0 * 2;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -2.0;
				gapHoldy = 0.0;
				gapHoldz = 19.0 * 2;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = 16.0;
				gapHoldy = 0.0;
				gapHoldz = 27.0 * 2;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -8.0;
				gapHoldy = 0.0;
				gapHoldz = 19.0 * 2;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -8.0;
				gapHoldy = 0.0;
				gapHoldz = 19.0 * 2;
			}
		}else if (status->holdType == 23){		//フィニッシュ突き刺し出し切り状態
			if (this->status->weaponType == 11){	//石ころ
				gapHoldx = -30.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -48.0;
				gapHoldy = 0.0;
				gapHoldz = 17.0 * 2.0;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -58.0;
				gapHoldy = 0.0;
				gapHoldz = 17.0 * 2.0;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -30.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = -50.0;
				gapHoldy = 0.0;
				gapHoldz = 14.0 * 2.0;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -36.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -36.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}
		}else if (status->holdType == 24){		//ドススペシャル１段階
			if (this->status->weaponType == 12){	//長ドス
				gapHoldx = 14.0;
				gapHoldy = 0.0;
				gapHoldz = 16.0 * 2;
			}
		}else if (status->holdType == 25){		//ドススペシャル２段階
			if (this->status->weaponType == 12){	//長ドス
				gapHoldx = 16.0;
				gapHoldy = 0.0;
				gapHoldz = 17.0 * 2;
			}
		}else if (status->holdType == 26){		//ドススペシャル３段階
			if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -44.0;
				gapHoldy = 0.0;
				gapHoldz = 16.0 * 2.0;
			}
		}else if (status->holdType == 27){		//ドススペシャル４段階
			if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 20.0 * 2;
			}
		}else if (status->holdType == 28){		//ドススペシャル５段階
			if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -30.0;
				gapHoldy = 0.0;
				gapHoldz = 16.0 * 2.0;
			}
		}else if (status->holdType == 31){		//大八車引き持ち状態
			if (this->status->weaponType == 6){	//大八車
				if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc == holdStatus->hitDirec){
						gapHoldx = 30.0;
						gapHoldy = 0.0;
						gapHoldz = 0.0 * 2.0;
					}else{
						gapHoldx = 14.0;
						gapHoldy = 0.0;
						gapHoldz = 0.0 * 2.0;
					}
				}else if (holdStatus->movestate == 3 || holdStatus->movestate == 4){
					gapHoldx = -6.0;
					gapHoldy = 0.0;
					gapHoldz = 9.0 * 2.0;
				}else if (holdStatus->movestate == 5 || holdStatus->movestate == 6){
					gapHoldx = 24.0;
					gapHoldy = 0.0;
					gapHoldz = 0.0 * 2.0;
				}else{
					gapHoldx = 22.0;
					gapHoldy = 0.0;
					gapHoldz = 0.0 * 2.0;
				}
			}
		}else if (status->holdType == 32){		//大八車押し持ち状態
			if (this->status->weaponType == 6){	//大八車
				if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
					if (holdStatus->direc == holdStatus->hitDirec){
						gapHoldx = -30.0;
						gapHoldy = 0.0;
						gapHoldz = 0.0 * 2.0;
					}else{
						gapHoldx = -44.0;
						gapHoldy = 0.0;
						gapHoldz = 0.0 * 2.0;
					}
				}else if (holdStatus->hitType == 3){
					gapHoldx = -30.0;
					gapHoldy = 0.0;
					gapHoldz = 0.0 * 2.0;
				}else if (holdStatus->movestate == 3 || holdStatus->movestate == 4){
					gapHoldx = 2.0;
					gapHoldy = 0.0;
					gapHoldz = 3.0 * 2.0;
				}else if (holdStatus->movestate == 5 || holdStatus->movestate == 6){
					gapHoldx = -20.0;
					gapHoldy = 0.0;
					gapHoldz = 0.0 * 2.0;
				}else{
					gapHoldx = -50.0;
					gapHoldy = 0.0;
					gapHoldz = 0.0 * 2.0;
				}
			}
		}else if (status->holdType == 33){		//桶入り状態
			if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
				if (holdStatus->direc == holdStatus->hitDirec){
					gapHoldx = 4.0;
					gapHoldy = 0.0;
					gapHoldz = 0.0 * 2.0;
				}else{
					gapHoldx = -8.0;
					gapHoldy = 0.0;
					gapHoldz = 0.0 * 2.0;
				}
			}else if (holdStatus->movestate == 3 || holdStatus->movestate == 4){
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}else{
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}
		}else if (status->holdType == 35){		//桶被り状態
			if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
				if (holdStatus->direc == holdStatus->hitDirec){
					gapHoldx = 8.0;
					gapHoldy = 0.0;
					gapHoldz = 19.0 * 2.0;
				}else{
					gapHoldx = -18.0;
					gapHoldy = 0.0;
					gapHoldz = 19.0 * 2.0;
				}
			}else if (holdStatus->movestate == 3 || holdStatus->movestate == 4){
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 17.0 * 2.0;
			}else if (holdStatus->movestate == 5 || holdStatus->movestate == 6){
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 10.0 * 2.0;
			}else{
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 19.0 * 2.0;
			}
		}else if (status->holdType == 36){		//人乗り状態
			if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
				if (holdStatus->direc == holdStatus->hitDirec){
					gapHoldx = 6.0;
					gapHoldy = 0.0;
					gapHoldz = 32.0 * 2.0;
				}else{
					gapHoldx = -8.0;
					gapHoldy = 0.0;
					gapHoldz = 31.0 * 2.0;
				}
			}else if (holdStatus->movestate == 5 || holdStatus->movestate == 6){
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 24.0 * 2.0;
			}else{
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 32.0 * 2.0;
			}
		}else if (status->holdType == 39){		//メリケンパンチ開始
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = 2.0;
				gapHoldy = 0.0;
				gapHoldz = 20.0 * 2.0;
			}
		}else if (status->holdType == 40){		//メリケンパンチ中間
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 20.0 * 2.0;
			}
		}else if (status->holdType == 41){		//メリケンパンチ出し切り
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -32.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}
		}else if (status->holdType == 42){		//メリケンアッパー開始
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = 2.0;
				gapHoldy = 0.0;
				gapHoldz = 14.0 * 2.0;
			}
		}else if (status->holdType == 43){		//メリケンアッパー中間
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -38.0;
				gapHoldy = 0.0;
				gapHoldz = 23.0 * 2.0;
			}
		}else if (status->holdType == 44){		//メリケンアッパー出し切り
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -42.0;
				gapHoldy = 0.0;
				gapHoldz = 31.0 * 2.0;
			}
		}else if (status->holdType == 45){		//メリケンジャンプアッパー出し切り
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -28.0;
				gapHoldy = 0.0;
				gapHoldz = 31.0 * 2.0;
			}
		}else if (status->holdType == 46){		//ドスクラッシュ１段階
			if (this->status->weaponType == 12){	//長ドス
				gapHoldx = 30.0;
				gapHoldy = 0.0;
				gapHoldz = 29 * 2;
			}
		}else if (status->holdType == 47){		//ドスクラッシュ２段階
			if (this->status->weaponType == 12){	//長ドス
				gapHoldx = 20.0;
				gapHoldy = 0.0;
				gapHoldz = 29 * 2;
			}
		}else if (status->holdType == 48){		//ドスクラッシュ３段階
			if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -12.0;
				gapHoldy = 0.0;
				gapHoldz = 22.0 * 2.0;
			}
		}else if (status->holdType == 49){		//ドスクラッシュ４段階
			if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -44.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}
		}else if (status->holdType == 50){		//ドスクラッシュ５段階
			if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -44.0;
				gapHoldy = 0.0;
				gapHoldz = 4.0 * 2.0;
			}
		}else if (status->holdType == 51){		//ドスクラッシュ６段階
			if (this->status->weaponType == 12){	//長ドス
				gapHoldx = 16.0;
				gapHoldy = 0.0;
				gapHoldz = 7 * 2;
			}
		}else if (status->holdType == 52){		//加速落とし上昇状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 24 * 2;
			}
		}else if (status->holdType == 53){		//加速落とし下降状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2;
			}
		}else if (status->holdType == 54){		//加速落とし着地状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2;
			}
		}else if (status->holdType == 56){		//気合打ため状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = 4.0;
				gapHoldy = 0.0;
				gapHoldz = 32.0 * 2;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = 8.0;
				gapHoldy = 0.0;
				gapHoldz = 31.0 * 2;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = 8.0;
				gapHoldy = 0.0;
				gapHoldz = 32.0 * 2;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = 8.0;
				gapHoldy = 0.0;
				gapHoldz = 31.0 * 2;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = 8.0;
				gapHoldy = 0.0;
				gapHoldz = 32.0 * 2;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = 16.0;
				gapHoldy = 0.0;
				gapHoldz = 30 * 2;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = 4.0;
				gapHoldy = 0.0;
				gapHoldz = 31 * 2;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = 22.0;
				gapHoldy = 0.0;
				gapHoldz = 29 * 2;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = 26.0;
				gapHoldy = 0.0;
				gapHoldz = 28 * 2;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = 4.0;
				gapHoldy = 0.0;
				gapHoldz = 31 * 2;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = 26.0;
				gapHoldy = 0.0;
				gapHoldz = 32 * 2;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = 4.0;
				gapHoldy = 0.0;
				gapHoldz = 31 * 2;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = 4.0;
				gapHoldy = 0.0;
				gapHoldz = 31 * 2;
			}
		}else if (status->holdType == 57){		//気合打開始状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = -4.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 10.0 * 2.0;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = -10.0;
				gapHoldy = 0.0;
				gapHoldz = 20.0 * 2.0;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 13.0 * 2.0;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 13.0 * 2.0;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 13.0 * 2.0;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = -10.0;
				gapHoldy = 0.0;
				gapHoldz = 7.0 * 2.0;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = 16.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = 18.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = 18.0;
				gapHoldy = 0.0;
				gapHoldz = 24.0 * 2.0;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}
		}else if (status->holdType == 58){		//気合打出し切り状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = -24.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 8.0 * 2.0;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = -40.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = -34.0;
				gapHoldy = 0.0;
				gapHoldz = 11.0 * 2.0;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = -34.0;
				gapHoldy = 0.0;
				gapHoldz = 13.0 * 2.0;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = -34.0;
				gapHoldy = 0.0;
				gapHoldz = 11.0 * 2.0;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = -52.0;
				gapHoldy = 0.0;
				gapHoldz = 5.0 * 2.0;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = -26.0;
				gapHoldy = 0.0;
				gapHoldz = 16.0 * 2.0;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -44.0;
				gapHoldy = 0.0;
				gapHoldz = 16.0 * 2.0;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -52.0;
				gapHoldy = 0.0;
				gapHoldz = 16.0 * 2.0;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -26.0;
				gapHoldy = 0.0;
				gapHoldz = 16.0 * 2.0;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = -50.0;
				gapHoldy = 0.0;
				gapHoldz = 12.0 * 2.0;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -26.0;
				gapHoldy = 0.0;
				gapHoldz = 16.0 * 2.0;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -26.0;
				gapHoldy = 0.0;
				gapHoldz = 16.0 * 2.0;
			}
		}else if (status->holdType == 59){		//窒息飛ばし横向き持ち
			gapHoldx = 2.0;
			gapHoldy = 0.0;
			gapHoldz = 7.0 * 2.0;
		}else if (status->holdType == 60){		//窒息飛ばし奥向き持ち
			gapHoldx = 20.0;
			gapHoldy = 0.0;
			gapHoldz = 7.0 * 2.0;
		}else if (status->holdType == 61){		//窒息飛ばし手前向き持ち
			gapHoldx = 14.0;
			gapHoldy = 0.0;
			gapHoldz = 7.0 * 2.0;
		}else if (status->holdType == 63){		//うまいバント
			if (this->status->weaponType == 1){			//人
				gapHoldx = -4.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 8.0 * 2.0;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = -10.0;
				gapHoldy = 0.0;
				gapHoldz = 16.0 * 2.0;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 9.0 * 2.0;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 9.0 * 2.0;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 9.0 * 2.0;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = -10.0;
				gapHoldy = 0.0;
				gapHoldz = 7.0 * 2.0;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -12.0;
				gapHoldy = 0.0;
				gapHoldz = 12.0 * 2.0;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 11.0 * 2.0;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = 4.0;
				gapHoldy = 0.0;
				gapHoldz = 20.0 * 2.0;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}
		}else if (status->holdType == 64){		//デビルチェーン第１段階
			gapHoldx = 10.0;
			gapHoldy = 0.0;
			gapHoldz = 14.0 * 2.0;
		}else if (status->holdType == 65){		//デビルチェーン第２段階
			gapHoldx = -4.0;
			gapHoldy = 0.0;
			gapHoldz = 12.0 * 2.0;
		}else if (status->holdType == 66){		//デビルチェーン第３段階
			gapHoldx = 2.0;
			gapHoldy = 0.0;
			gapHoldz = 7.0 * 2.0;
		}else if (status->holdType == 67){		//デビルチェーン第４段階
			gapHoldx = 2.0;
			gapHoldy = 0.0;
			gapHoldz = 7.0 * 2.0;
		}else if (status->holdType == 68){		//デビルチェーン第５段階
			gapHoldx = 2.0;
			gapHoldy = 0.0;
			gapHoldz = 7.0 * 2.0;
		}else if (status->holdType == 69){		//デビルチェーン第６段階
			gapHoldx = 20.0;
			gapHoldy = 0.0;
			gapHoldz = 25.0 * 2.0;
		}else if (status->holdType == 70){		//デビルチェーン第７段階
			gapHoldx = -46.0;
			gapHoldy = 0.0;
			gapHoldz = 14.0 * 2.0;
		}else if (status->holdType == 72){		//デビルチェーン状態
			if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
				if (holdStatus->direc == holdStatus->hitDirec){
					gapHoldx = 8.0;
					gapHoldy = 0.0;
					gapHoldz = 15.0 * 2.0;
				}else{
					gapHoldx = -18.0;
					gapHoldy = 0.0;
					gapHoldz = 15.0 * 2.0;
				}
			}else if (holdStatus->movestate == 3 || holdStatus->movestate == 4){
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 13.0 * 2.0;
			}else if (holdStatus->movestate == 5 || holdStatus->movestate == 6){
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 6.0 * 2.0;
			}else{
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 15.0 * 2.0;
			}
		}else if (status->holdType == 73){		//大車輪投げ第１段階
			gapHoldx = 0.0;
			gapHoldy = 0.0;
			gapHoldz = 27.0 * 2.0;
		}else if (status->holdType == 74){		//大車輪投げ第２段階
			gapHoldx = -38.0;
			gapHoldy = 0.0;
			gapHoldz = 0.0 * 2.0;
		}else if (status->holdType == 75){		//大車輪投げ第３段階
			gapHoldx = 0.0;
			gapHoldy = 0.0;
			gapHoldz = -10.0 * 2.0;
		}else if (status->holdType == 76){		//大車輪投げ第４段階
			gapHoldx = 36.0;
			gapHoldy = 0.0;
			gapHoldz = 0.0 * 2.0;
		}else if (status->holdType == 77){		//五代スペシャル第１段階
			gapHoldx = -24.0;
			gapHoldy = 0.0;
			gapHoldz = 23.0 * 2.0;
		}else if (status->holdType == 78){		//五代スペシャル第２段階
			gapHoldx = -54.0;
			gapHoldy = 0.0;
			gapHoldz = 20.0 * 2.0;
		}else if (status->holdType == 79){		//五代スペシャル第３段階
			gapHoldx = -24.0;
			gapHoldy = 0.0;
			gapHoldz = 12.0 * 2.0;
		}else if (status->holdType == 80){		//土佐がつを開始状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = 4.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}
		}else if (status->holdType == 81){		//土佐がつを中間状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = -4.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 10.0 * 2.0;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = -18.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -18.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -18.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -18.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = -18.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -18.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -18.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}
		}else if (status->holdType == 83){		//あんまスペシャル状態
			if (holdStatus->hitType == 1 || holdStatus->hitType == 4 || holdStatus->hitType == 77){
				if (holdStatus->direc == holdStatus->hitDirec){
					gapHoldx = -24.0;
					gapHoldy = 0.0;
					gapHoldz = 6.0 * 2.0;
				}else{
					gapHoldx = -40.0;
					gapHoldy = 0.0;
					gapHoldz = 6.0 * 2.0;
				}
			}else{
				gapHoldx = -32.0;
				gapHoldy = 0.0;
				gapHoldz = 6.0 * 2.0;
			}
		}else if (status->holdType == 84){		//分銅ＳＰしゃがみ状態
			gapHoldx = 14.0;
			gapHoldy = 0.0;
			gapHoldz = 1.0 * 2.0;
		}else if (status->holdType == 85){		//分銅ＳＰ前方状態
			gapHoldx = -38.0;
			gapHoldy = 0.0;
			gapHoldz = 14.0 * 2.0;
		}else if (status->holdType == 86){		//分銅ＳＰ後方状態
			gapHoldx = -10.0;
			gapHoldy = 0.0;
			gapHoldz = 29.0 * 2.0;
		}else if (status->holdType == 91){		//アトミック落とし状態
			gapHoldx = -50.0;
			gapHoldy = 0.0;
			gapHoldz = 8.0 * 2.0;
		}else if (status->holdType == 94){		//ダブル魚雷状態
			gapHoldx = 0.0;
			gapHoldy = 0.0;
			gapHoldz = 11.0 * 2.0;
		}else if (status->holdType == 95){		//ダブル魚雷状態
			gapHoldx = 0.0;
			gapHoldy = 0.0;
			gapHoldz = 11.0 * 2.0;
		}else if (status->holdType == 96){		//スクリューパイル状態
			gapHoldx = 0.0;
			gapHoldy = 0.0;
			gapHoldz = 0.0 * 2.0;
		}else if (status->holdType == 97){		//スクリューパイル隠れ状態
			gapHoldx = 0.0;
			gapHoldy = 0.0;
			gapHoldz = 0.0 * 2.0;
		}else if (status->holdType == 99){		//地獄車左向き状態
			gapHoldx = 2.0;
			gapHoldy = 0.0;
			gapHoldz = 6.0 * 2.0;
		}else if (status->holdType == 100){		//地獄車下向き状態
			gapHoldx = 14.0;
			gapHoldy = 0.0;
			gapHoldz = 7.0 * 2.0;
		}else if (status->holdType == 101){		//地獄車右向き状態
			gapHoldx = 16.0;
			gapHoldy = 0.0;
			gapHoldz = 0.0 * 2.0;
		}else if (status->holdType == 102){		//地獄車上向き状態
			gapHoldx = 2.0;
			gapHoldy = 0.0;
			gapHoldz = 0.0 * 2.0;
		}else if (status->holdType == 104){		//人間ヘリ横状態
			gapHoldx = 0.0;
			gapHoldy = 0.0;
			gapHoldz = 24.0 * 2.0;
		}else if (status->holdType == 105){		//人間ヘリ手前状態
			gapHoldx = 0.0;
			gapHoldy = 0.0;
			gapHoldz = 24.0 * 2.0;
		}else if (status->holdType == 106){		//人間ヘリ手前状態
			gapHoldx = 0.0;
			gapHoldy = 0.0;
			gapHoldz = 24.0 * 2.0;
		}else if (status->holdType == 107){		//人間ヘリ奥状態
			gapHoldx = 0.0;
			gapHoldy = 0.0;
			gapHoldz = 23.0 * 2.0;
		}else if (status->holdType == 108){		//人間ヘリ奥状態
			gapHoldx = 0.0;
			gapHoldy = 0.0;
			gapHoldz = 23.0 * 2.0;
		}else if (status->holdType == 111){		//回転左向き状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = -4.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 10.0 * 2.0;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 8 * 2;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 8 * 2;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 8 * 2;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 8 * 2;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 8 * 2;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 10 * 2;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -36.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -46.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 10 * 2;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = -18.0;
				gapHoldy = 0.0;
				gapHoldz = 16 * 2;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 10 * 2;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 10 * 2;
			}
		}else if (status->holdType == 112){		//回転下向き状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = -4.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 10.0 * 2.0;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = -4 * 2;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = -4 * 2;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = -4 * 2;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = -4 * 2;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = -4 * 2;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = -2 * 2;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -20.0;
				gapHoldy = 0.0;
				gapHoldz = -10 * 2;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -22.0;
				gapHoldy = 0.0;
				gapHoldz = -12 * 2;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = -2 * 2;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = -18.0;
				gapHoldy = 0.0;
				gapHoldz = 2 * 2;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = -2 * 2;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = -2 * 2;
			}
		}else if (status->holdType == 113){		//回転右向き状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = -4.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 10.0 * 2.0;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = 18.0;
				gapHoldy = 0.0;
				gapHoldz = 8 * 2;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = 18.0;
				gapHoldy = 0.0;
				gapHoldz = 8 * 2;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = 18.0;
				gapHoldy = 0.0;
				gapHoldz = 8 * 2;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = 18.0;
				gapHoldy = 0.0;
				gapHoldz = 8 * 2;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = 18.0;
				gapHoldy = 0.0;
				gapHoldz = 8 * 2;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = 18.0;
				gapHoldy = 0.0;
				gapHoldz = 10 * 2;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = 34.0;
				gapHoldy = 0.0;
				gapHoldz = 2 * 2;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = 34.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = 18.0;
				gapHoldy = 0.0;
				gapHoldz = 10 * 2;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = 36.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = 18.0;
				gapHoldy = 0.0;
				gapHoldz = 10 * 2;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = 18.0;
				gapHoldy = 0.0;
				gapHoldz = 10 * 2;
			}
		}else if (status->holdType == 114){		//回転上向き状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = -4.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 10.0 * 2.0;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 23.0 * 2;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 23.0 * 2;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 23.0 * 2;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 23.0 * 2;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 23.0 * 2;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 25.0 * 2;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = 16.0;
				gapHoldy = 0.0;
				gapHoldz = 21.0 * 2;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = 16.0;
				gapHoldy = 0.0;
				gapHoldz = 21.0 * 2;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 25.0 * 2;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = 18.0;
				gapHoldy = 0.0;
				gapHoldz = 23.0 * 2;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 25.0 * 2;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = 0.0;
				gapHoldy = 0.0;
				gapHoldz = 25.0 * 2;
			}
		}else if (status->holdType == 115){		//回転突き状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = -4.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 10.0 * 2.0;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = -40.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = -34.0;
				gapHoldy = 0.0;
				gapHoldz = 6 * 2;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = -34.0;
				gapHoldy = 0.0;
				gapHoldz = 6 * 2;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = -34.0;
				gapHoldy = 0.0;
				gapHoldz = 6 * 2;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = -40.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = -26.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -36.0;
				gapHoldy = 0.0;
				gapHoldz = 9 * 2;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -44.0;
				gapHoldy = 0.0;
				gapHoldz = 9 * 2;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -26.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = -34.0;
				gapHoldy = 0.0;
				gapHoldz = 10 * 2;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -26.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -26.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}
		}else if (status->holdType == 116){		//メリケンためパンチため
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = 6.0;
				gapHoldy = 0.0;
				gapHoldz = 20.0 * 2.0;
			}
		}else if (status->holdType == 117){		//メリケンためパンチ発射２段階
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -8.0;
				gapHoldy = 0.0;
				gapHoldz = 20.0 * 2.0;
			}
		}else if (status->holdType == 118){		//メリケンためパンチ発射３段階
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -24.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}
		}else if (status->holdType == 119){		//メリケンためパンチため保持
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -22.0;
				gapHoldy = 0.0;
				gapHoldz = 24.0 * 2.0;
			}
		}else if (status->holdType == 120){		//メリケン天殺拳中間
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -38.0;
				gapHoldy = 0.0;
				gapHoldz = 25.0 * 2.0;
			}
		}else if (status->holdType == 121){		//メリケン天殺拳出し切り
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -38.0;
				gapHoldy = 0.0;
				gapHoldz = 27.0 * 2.0;
			}
		}else if (status->holdType == 122){		//メリケン爆弾パンチ中間
			gapHoldx = -8.0;
			gapHoldy = 0.0;
			gapHoldz = 13.0 * 2.0;
		}else if (status->holdType == 123){		//メリケン爆弾パンチ出し切り
			gapHoldx = -28.0;
			gapHoldy = 0.0;
			gapHoldz = 15.0 * 2.0;
		}else if (status->holdType == 124){		//メリケンオーラパンチ第１段階
			gapHoldx = -6.0;
			gapHoldy = 0.0;
			gapHoldz = 20.0 * 2.0;
		}else if (status->holdType == 125){		//メリケンオーラパンチ第２段階
			gapHoldx = -10.0;
			gapHoldy = 0.0;
			gapHoldz = 20.0 * 2.0;
		}else if (status->holdType == 126){		//メリケンオーラパンチ第３段階
			gapHoldx = -14.0;
			gapHoldy = 0.0;
			gapHoldz = 20.0 * 2.0;
		}else if (status->holdType == 127){		//メリケンオーラパンチ第４段階
			gapHoldx = -46.0;
			gapHoldy = 0.0;
			gapHoldz = 20.0 * 2.0;
		}else if (status->holdType == 128){		//メリケントルネードパンチ逆向き
			gapHoldx = 6.0;
			gapHoldy = 0.0;
			gapHoldz = (holdStatus->height - 15.0) * 2;
		}else if (status->holdType == 129){		//メリケントルネードパンチ腕上げ
			gapHoldx = 12.0;
			gapHoldy = 0.0;
			gapHoldz = 31.0 * 2.0;
		}else if (status->holdType == 130){		//メリケントルネードパンチタックル
			gapHoldx = -4.0;
			gapHoldy = 0.0;
			gapHoldz = 16.0 * 2.0;
		}else if (status->holdType == 131){		//メリケントルネードパンチ出し切り
			gapHoldx = -10.0;
			gapHoldy = 0.0;
			gapHoldz = 36.0 * 2.0;
		}else if (status->holdType == 133){		//飛翔斬り武器隠れ
		}else if (status->holdType == 136){		//人間スタンプ状態
			gapHoldx = -18.0;
			gapHoldy = 0.0;
			gapHoldz = 0.0 * 2.0;
		}else if (status->holdType == 137){		//人間スタンプ叩きつけ状態
			gapHoldx = -18.0;
			gapHoldy = 0.0;
			gapHoldz = 0.0 * 2.0;
		}else if (status->holdType == 142){		//襟つかみ状態
			gapHoldx = -34.0;
			gapHoldy = 0.0;
			gapHoldz = 0.0 * 2.0;
		}else if (status->holdType == 143){		//背負い投げ第１段階
			gapHoldx = 34.0;
			gapHoldy = 0.0;
			gapHoldz = 1.0 * 2.0;
		}else if (status->holdType == 144){		//背負い投げ第２段階
			gapHoldx = -24.0;
			gapHoldy = 0.0;
			gapHoldz = 24.0 * 2.0;
		}else if (status->holdType == 145){		//背負い投げ第２段階
			gapHoldx = -30.0;
			gapHoldy = 0.0;
			gapHoldz = 24.0 * 2.0;
		}else if (status->holdType == 146){		//背負い投げ第３段階
			gapHoldx = -34.0;
			gapHoldy = 0.0;
			gapHoldz = 7.0 * 2.0;
		}else if (status->holdType == 147){		//背負い投げ第３段階
			gapHoldx = -34.0;
			gapHoldy = 0.0;
			gapHoldz = 0.0 * 2.0;
		}else if (status->holdType == 148){		//背負い投げ第４段階
			gapHoldx = -34.0;
			gapHoldy = 0.0;
			gapHoldz = 0.0 * 2.0;
		}else if (status->holdType == 151){		//アッパーシュート食らい状態
			initOn = false;
		}else if (status->holdType == 156){		//忍打開始状態
			if (this->status->weaponType == 2){	//戸板
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 18 * 2;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 16 * 2;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 16 * 2;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 16 * 2;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 16 * 2;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 16 * 2;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = 4.0;
				gapHoldy = 0.0;
				gapHoldz = 16 * 2;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = 8.0;
				gapHoldy = 0.0;
				gapHoldz = 16 * 2;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 16 * 2;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = 4.0;
				gapHoldy = 0.0;
				gapHoldz = 6 * 2;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 16 * 2;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -4.0;
				gapHoldy = 0.0;
				gapHoldz = 16 * 2;
			}
		}else if (status->holdType == 157){		//忍打飛び込み状態
			if (this->status->weaponType == 2){	//戸板
				gapHoldx = -42.0;
				gapHoldy = 0.0;
				gapHoldz = 16 * 2;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = -42.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = -42.0;
				gapHoldy = 0.0;
				gapHoldz = 14 * 2;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = -42.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = -42.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = -32.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -32.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -32.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -32.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = -16.0;
				gapHoldy = 0.0;
				gapHoldz = 2 * 2;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -32.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -32.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}
		}else if (status->holdType == 158){		//忍打切り込み状態
			if (this->status->weaponType == 2){	//戸板
				gapHoldx = -72.0;
				gapHoldy = 0.0;
				gapHoldz = 14 * 2;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = -66.0;
				gapHoldy = 0.0;
				gapHoldz = 6 * 2;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = -62.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = -62.0;
				gapHoldy = 0.0;
				gapHoldz = 6 * 2;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = -76.0;
				gapHoldy = 0.0;
				gapHoldz = 2 * 2;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = -62.0;
				gapHoldy = 0.0;
				gapHoldz = 18 * 2;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -76.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -82.0;
				gapHoldy = 0.0;
				gapHoldz = 12 * 2;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -62.0;
				gapHoldy = 0.0;
				gapHoldz = 18 * 2;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = -80.0;
				gapHoldy = 0.0;
				gapHoldz = 10 * 2;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -66.0;
				gapHoldy = 0.0;
				gapHoldz = 18 * 2;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -66.0;
				gapHoldy = 0.0;
				gapHoldz = 18 * 2;
			}
		}else if (status->holdType == 159){		//忍打切り終わり状態
			if (this->status->weaponType == 2){	//戸板
				gapHoldx = -22.0;
				gapHoldy = 0.0;
				gapHoldz = 10 * 2;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = -26.0;
				gapHoldy = 0.0;
				gapHoldz = 2 * 2;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = -22.0;
				gapHoldy = 0.0;
				gapHoldz = 8 * 2;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = -22.0;
				gapHoldy = 0.0;
				gapHoldz = 2 * 2;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = -36.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = -22.0;
				gapHoldy = 0.0;
				gapHoldz = 14 * 2;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -42.0;
				gapHoldy = 0.0;
				gapHoldz = 3 * 2;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -46.0;
				gapHoldy = 0.0;
				gapHoldz = 0 * 2;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -22.0;
				gapHoldy = 0.0;
				gapHoldz = 14 * 2;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = -14.0;
				gapHoldy = 0.0;
				gapHoldz = 7 * 2;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -26.0;
				gapHoldy = 0.0;
				gapHoldz = 14 * 2;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -26.0;
				gapHoldy = 0.0;
				gapHoldz = 14 * 2;
			}
		}else if (status->holdType == 160){		//メリケンすーぱーげんこつ構え
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -16.0;
				gapHoldy = 0.0;
				gapHoldz = 12.0 * 2.0;
			}
		}else if (status->holdType == 161){		//メリケンすーぱーげんこつ打ち込み
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = 2.0;
				gapHoldy = 0.0;
				gapHoldz = 2.0 * 2.0;
			}
		}else if (status->holdType == 162){		//メリケンすーぱーげんこつ逆打ち込み
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = 16.0;
				gapHoldy = 0.0;
				gapHoldz = 12.0 * 2.0;
			}
		}else if (status->holdType == 163){		//メリケンすーぱーげんこつ終了
			if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -22.0;
				gapHoldy = 0.0;
				gapHoldz = 10.0 * 2.0;
			}
		}else if (status->holdType == 167){		//ばく転首投げ開始状態
			gapHoldx = -20.0;
			gapHoldy = 0.0;
			gapHoldz = 0.0;
		}else if (status->holdType == 168){		//ばく転首投げ状態
			gapHoldx = -30.0;
			gapHoldy = 0.0;
			gapHoldz = 5.0 * 2.0;
		}else if (status->holdType == 170){		//首掴み落とし状態移動第１
			gapHoldx = 4.0;
			gapHoldy = 0.0;
			gapHoldz = 9.0 * 2.0;
		}else if (status->holdType == 171){		//首掴み落とし状態移動第２
			gapHoldx = 2.0;
			gapHoldy = 0.0;
			gapHoldz = 8.0 * 2.0;
		}else if (status->holdType == 172){		//首掴み落とし状態落下
			gapHoldx = -24.0;
			gapHoldy = 0.0;
			gapHoldz = 2.0 * 2.0;
		}else if (status->holdType == 176){		//串刺しシュート食らい状態
			gapHoldz = 2.0 * 2.0;
			initOn = false;
		}else if (status->holdType == 184){		//音速投げられ
			gapHoldx = -4.0 * 2.0;
			gapHoldy = 0.0;
			gapHoldz = 8.0 * 2.0;
		}else if (status->holdType == 185){		//音速投げられ投げ切り
			gapHoldx = -24.0;
			gapHoldy = 0.0;
			gapHoldz = 0.0 * 2.0;
		}else if (status->holdType == 187){		//必殺ドリブル
			if (this->status->weaponType == 1){			//人
				gapHoldx = -4.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 8.0 * 2.0;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = -10.0;
				gapHoldy = 0.0;
				gapHoldz = 16.0 * 2.0;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 9.0 * 2.0;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 9.0 * 2.0;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 9.0 * 2.0;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = -10.0;
				gapHoldy = 0.0;
				gapHoldz = 7.0 * 2.0;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -26.0;
				gapHoldy = 0.0;
				gapHoldz = 14.0 * 2.0;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -30.0;
				gapHoldy = 0.0;
				gapHoldz = 14.0 * 2.0;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = 4.0;
				gapHoldy = 0.0;
				gapHoldz = 20.0 * 2.0;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -6.0;
				gapHoldy = 0.0;
				gapHoldz = 18.0 * 2.0;
			}
		}else if (status->holdType == 188){		//燕返し１状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = 18.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 2.0 * 2.0;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = 15.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 6.0 * 2.0;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = 15.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = 15.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = 15.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = 15.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = 15.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 9.0 * 2.0;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -2.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = -4.0 * 2.0;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -2.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = -4.0 * 2.0;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = 15.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 9.0 * 2.0;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = 15.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = -2.0 * 2.0;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = 15.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 9.0 * 2.0;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = 15.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 9.0 * 2.0;
			}
		}else if (status->holdType == 189){		//燕返し２状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = 4.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 20.0 * 2.0;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = -3.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 26.0 * 2.0;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = -3.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 20.0 * 2.0;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = -3.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 20.0 * 2.0;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = -3.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 20.0 * 2.0;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = 0.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 20.0 * 2.0;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = 2.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 24.0 * 2.0;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = 4.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 12.0 * 2.0;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = 1.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 7.0 * 2.0;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = 2.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 24.0 * 2.0;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = 9.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 26.0 * 2.0;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = 2.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 24.0 * 2.0;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = 2.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 24.0 * 2.0;
			}
		}else if (status->holdType == 190){		//燕返し３状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = -11.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 10.0 * 2.0;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = -12.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 14.0 * 2.0;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = -12.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 10.0 * 2.0;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = -12.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 10.0 * 2.0;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = -12.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 10.0 * 2.0;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = -12.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 10.0 * 2.0;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = -16.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 6.0 * 2.0;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = 8.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 12.0 * 2.0;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = 7.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 4.0 * 2.0;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -16.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 6.0 * 2.0;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = -13.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 8.0 * 2.0;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -16.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 6.0 * 2.0;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -16.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 6.0 * 2.0;
			}
		}else if (status->holdType == 191){		//燕返し４状態
			if (this->status->weaponType == 1){			//人
				gapHoldx = -8.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}else if (this->status->weaponType == 2){	//戸板
				gapHoldx = -8.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}else if (this->status->weaponType == 3){	//桶
				gapHoldx = -8.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}else if (this->status->weaponType == 4){	//切り株
				gapHoldx = -8.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}else if (this->status->weaponType == 5){	//岩
				gapHoldx = -8.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}else if (this->status->weaponType == 6){	//大八車
				gapHoldx = -8.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}else if (this->status->weaponType == 11){	//石ころ
				gapHoldx = -2.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}else if (this->status->weaponType == 12){	//長ドス
				gapHoldx = -2.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 14.0 * 2.0;
			}else if (this->status->weaponType == 13){	//竹やり
				gapHoldx = -2.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 8.0 * 2.0;
			}else if (this->status->weaponType == 14){	//寸鉄
				gapHoldx = -2.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}else if (this->status->weaponType == 15){	//分銅鎖
				gapHoldx = -9.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}else if (this->status->weaponType == 16){	//焙烙玉
				gapHoldx = -2.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}else if (this->status->weaponType == 17){	//花火
				gapHoldx = -2.0 * 2.0;
				gapHoldy = 0.0;
				gapHoldz = 0.0 * 2.0;
			}
		}else{
			return 0;
		}
		//地面より低く潜り込む処理は要注意
		
		if (holdStatus->direc == 1) gapHoldx = - gapHoldx;
		gapHoldx += 16.0 - status->widthdefault;
		
		//初期化
		if (initOn){
			status->moveX = holdStatus->x - status->x + gapHoldx;
			status->moveY = holdStatus->y - status->y + gapHoldy;
			status->moveZ = holdStatus->z - status->z + gapHoldz;
			status->gapHoldx = holdStatus->x - status->x + gapHoldx;
			status->gapHoldy = holdStatus->y - status->y + gapHoldy;
			status->gapHoldz = holdStatus->z - status->z + gapHoldz;
			initOn = false;
		}else{
			status->moveX = holdStatus->moveX;
			status->moveY = holdStatus->moveY;
			status->moveZ = holdStatus->moveZ;
			status->gapHoldx = 0.0;
			status->gapHoldy = 0.0;
			status->gapHoldz = 0.0;
		}
/*		status->x += status->moveX;
		status->y += status->moveY;
		status->z += status->moveZ;
*/		if (status->holdType == 151){		//アッパーシュート食らい状態
			status->x += status->moveX;
			status->y += status->moveY;
			status->z += status->moveZ;
		}else{
			status->x = holdStatus->x + gapHoldx;
			status->y = holdStatus->y + gapHoldy;
			status->z = holdStatus->z + gapHoldz;
			status->topographyZ = holdStatus->topographyZ;
			status->floatZ = holdStatus->floatZ;
			status->topographyZW = holdStatus->topographyZW;
		}
/*		for (int i = 0;i < holdBsp->holdStatus.size();i++){
			if (status->z + status->moveZ - status->topographyZ > 0.0) *holdBsp->holdStatus[i]->topographyZ = status->z + status->height * 2.0;
			else *holdBsp->holdStatus[i]->topographyZ = status->topographyZ + status->height * 2.0;
			holdBsp->holdStatus[i]->topographyZW = status->topographyZW + status->topographyZ - *holdBsp->holdStatus[i]->topographyZ;
			holdBsp->holdStatus[i]->x += status->moveX;
			holdBsp->holdStatus[i]->moveX += status->moveX;
			holdBsp->holdStatus[i]->y = status->y;
			holdBsp->holdStatus[i]->moveY = status->moveY;
			holdBsp->holdStatus[i]->z = status->z + status->height * 2.0;
			holdBsp->holdStatus[i]->moveZ = status->moveZ;
		}
*/	}

	if (status->weaponType == 1){			//人
		gapx = 0.0;
		width = 18;
		depth = 10;
	}else if (status->weaponType == 2){		//戸板
		gapx = 0.0;
		width = 24;
		depth = 6;
	}else if (status->weaponType == 3){		//桶
		gapx = 0.0;
		width = 16;
		depth = 6;
	}else if (status->weaponType == 4){		//切り株
		gapx = 0.0;
		width = 16;
		depth = 6;
	}else if (status->weaponType == 5){		//岩
		gapx = 0.0;
		width = 16;
		depth = 6;
	}else if (status->weaponType == 6){		//大八車
		gapx = 0.0;
		width = 24;
		depth = 6;
	}else if (status->weaponType == 11){		//石ころ
		gapx = 4.0;
		width = 16;
		depth = 6;
	}else if (status->weaponType == 12){		//長ドス
		gapx = 2.0;
		width = 16;
		depth = 6;
	}else if (status->weaponType == 13){		//竹やり
		gapx = 0.0;
		width = 16;
		depth = 6;
	}else if (status->weaponType == 14){		//寸鉄
		gapx = 4.0;
		width = 16;
		depth = 6;
	}else if (status->weaponType == 15){		//分銅鎖
		gapx = 0.0;
		width = 16;
		depth = 6;
	}else if (status->weaponType == 16){		//焙烙玉
		gapx = 4.0;
		width = 16;
		depth = 6;
	}else if (status->weaponType == 17){		//花火
		gapx = 4.0;
		width = 16;
		depth = 6;
	}
	heightTop = 32;
	heightMiddle = 22;
	heightBottom = 18;
	heightCup = 4;
	//左向きの場合
	if (status->direc == 0){
		x = status->x - gapx * 2.0;
	//右向きの場合
	}else{
		x = status->x + (status->widthdefault + gapx - width) * 2.0;
	}
//	if (status->hitType == 13 || status->hitType == 19){
	y = status->y + gapy * 2.0;
	zTop = status->z + gapzTop * 2.0;
	zMiddle = status->z + gapzMiddle * 2.0;
	zBottom = status->z + gapzBottom * 2.0;
	zCup = status->z + gapzCup * 2.0;
	if (status->weaponType >= 2 && status->hitType != 26){
		if (status->moveX < 0) x += status->moveX * 6.0;
		width += fabs(status->moveX) * 3.0;
		y += status->moveY * 3.0;
		depth += fabs(status->moveY) * 3.0;
		heightTop += fabs(status->moveZ) * 3.0;
		heightMiddle += fabs(status->moveZ) * 3.0;
		heightBottom += fabs(status->moveZ) * 3.0;
		heightCup += fabs(status->moveZ) * 3.0;
		if (status->moveZ < 0){
			zTop += status->moveZ * 6.0;
			zMiddle += status->moveZ * 6.0;
			zBottom += status->moveZ * 6.0;
			zCup += status->moveZ * 6.0;
		}
	}
	if (holdStatus){
		if (status->holdType == 33 && holdStatus->hitType != 1 && holdStatus->hitType != 4){
			status->fgapY += holdStatus->bgapY + 16.0;		//ずれを合わせる
			status->bgapY += holdStatus->bgapY + 16.0;		//ずれを合わせる
		}else if (status->holdType != 12 && status->holdType != 31 && status->holdType != 32 && status->holdType != 53 && status->holdType != 54 && status->holdType != 101 && status->holdType != 102){
			status->fgapY += holdStatus->bgapY;		//ずれを合わせる
			status->bgapY += holdStatus->bgapY;		//ずれを合わせる
		}
	}
}

bool HoldSphere::Draw(
		HDC hdcSurface
	)
{
	//持ち上げ判定領域
	hpen = CreatePen(PS_SOLID, 2, RGB(255, 0, 255));	//紫色
	SelectObject(hdcSurface, GetStockObject(NULL_BRUSH));
	SelectObject(hdcSurface, hpen);
	if (status->screenX + x + width * 2.0 - status->x >= 0.0 && y - zTop >= 0.0){
		Rectangle(hdcSurface, status->screenX + x - status->x + 1, y - zTop - heightTop * 2.0 + 1, status->screenX + x + width * 2.0 - status->x, y - zTop);
	}
	DeleteObject(hpen);
	//足つかみ判定領域
	hpen = CreatePen(PS_SOLID, 2, RGB(0, 255, 255));	//水色
	SelectObject(hdcSurface, GetStockObject(NULL_BRUSH));
	SelectObject(hdcSurface, hpen);
	if (status->screenX + x + width * 2.0 - status->x >= 0.0 && y - zMiddle >= 0.0){
		Rectangle(hdcSurface, status->screenX + x - status->x + 1, y - zMiddle - heightMiddle * 2.0 + 1, status->screenX + x + width * 2.0 - status->x, y - zMiddle);
	}
	DeleteObject(hpen);
	//馬乗り判定領域
	hpen = CreatePen(PS_SOLID, 2, RGB(255, 255, 0));	//黄色
	SelectObject(hdcSurface, GetStockObject(NULL_BRUSH));
	SelectObject(hdcSurface, hpen);
	if (status->screenX + x + width * 2.0 - status->x >= 0.0 && y - zBottom >= 0.0){
		Rectangle(hdcSurface, status->screenX + x - status->x + 1, y - zBottom - heightBottom * 2.0 + 1, status->screenX + x + width * 2.0 - status->x, y - zBottom);
	}
	DeleteObject(hpen);
	//桶被り判定領域
	hpen = CreatePen(PS_SOLID, 2, RGB(0, 0, 255));
	SelectObject(hdcSurface, GetStockObject(NULL_BRUSH));
	SelectObject(hdcSurface, hpen);
	if (status->screenX + x + width * 2.0 - status->x >= 0.0 && y - zCup >= 0.0){
		Rectangle(hdcSurface, status->screenX + x - status->x + 1, y - zCup - heightCup * 2.0 + 1, status->screenX + x + width * 2.0 - status->x, y - zCup);
	}
	DeleteObject(hpen);
	//奥行き当たり判定領域
	hpen = CreatePen(PS_SOLID, 2, RGB(0, 255, 0));
	SelectObject(hdcSurface, GetStockObject(NULL_BRUSH));
	SelectObject(hdcSurface, hpen);
	if (status->screenX + x + width * 2.0 - status->x >= 0.0 && y + depth * 2 >= 0.0){
		Rectangle(hdcSurface, status->screenX + x - status->x + 1, y - depth * 2 + 1, status->screenX + x + width * 2.0 - status->x, y + depth * 2);
	}
	DeleteObject(hpen);
}


bool HoldSphere::TransDraw(
		HDC hdcSurface
	)
{
	Draw(hdcSurface);
}

HoldSphere::~HoldSphere(
	)
{
	if (holdStatus){
		holdStatus->takeType = 0;
		holdStatus->takeWeaponType = 0;
		holdStatus->takeStatus = NULL;
	}
	if (status) status->areachangeHide = false;
}


//====================================================================
//			BaseSphere クラスの実装
//====================================================================

BaseSphere::BaseSphere(
		Status *status
	)
{
	this->status = status;
	gapHoldx = 0.0;
	gapHoldy = 0.0;
	gapHoldz = 0.0;
	// 高さが 15 ﾄﾞｯﾄ のフォントを作成
//	m_Text.InitFont(g_pD3DDevice, 15);
}

bool BaseSphere::Check(
		Status *status		//相手の情報
	)
{
	//土台からの離脱判定
	if (status->holdStatus){	//すでに相手が持ち上げられている場合
		vector<Status*>::iterator it = holdStatus.begin();
		while (it != holdStatus.end()){
			if (*it == status) holdStatus.erase(it--);
			it++;
		}
	}else if (((this->status->weaponType == 1 || 
	this->status->movestate == 3 || this->status->movestate == 4 || 
	this->status->weaponType == 2 || this->status->weaponType == 3 || this->status->weaponType == 4 || this->status->weaponType == 5 || this->status->weaponType == 6) && 
	status != this->status && 				//自分自身との土台判定は除去
	(status->jumpStart || 
	status->x + status->moveX > this->status->x + this->status->moveX + this->status->width * 2.0 || status->x + status->moveX + status->width * 2.0 < this->status->x + this->status->moveX || 
	status->y + status->moveY - status->depth > this->status->y + this->status->moveY + this->status->depth || status->y + status->moveY + status->depth < this->status->y + this->status->moveY - this->status->depth)) || 
	status->loseOn){
		vector<Status*>::iterator it = holdStatus.begin();
		while (it != holdStatus.end()){
			if (*it == status) holdStatus.erase(it--);
			it++;
		}
	}else if (this->status->weaponType == 1 && this->status->hitType != 0){
		vector<Status*>::iterator it = holdStatus.begin();
		while (it != holdStatus.end()){
			if (*it == status) holdStatus.erase(it--);
			it++;
		}
	}else if (this->status->weaponType == 1 && this->status->attackType != 0){
		vector<Status*>::iterator it = holdStatus.begin();
		while (it != holdStatus.end()){
			if (*it == status) holdStatus.erase(it--);
			it++;
		}
	}
	//土台乗り判定
	if (status->holdStatus){	//すでに相手が持ち上げられている場合
	}else if ((this->status->weaponType == 2 || this->status->weaponType == 3 || this->status->weaponType == 4 || this->status->weaponType == 5 || this->status->weaponType == 6) && 
	status != this->status && 				//自分自身との土台判定は除去
	!status->objectOn && 				//オブジェクトは除去
	!status->baseOn && 		//すでに乗っている場合は除去
	!status->loseOn && 		//やられ状態は除去
	status->z >= this->status->z + this->status->moveZ + this->status->height * 2.0 && status->z + status->moveZ <= this->status->z + this->status->moveZ + this->status->height * 2.0 && 
	status->x + status->moveX < this->status->x + this->status->moveX + this->status->width * 2.0 && status->x + status->moveX + status->width * 2.0 > this->status->x + this->status->moveX && 
	status->y + status->moveY - status->depth < this->status->y + this->status->moveY + this->status->depth && status->y + status->moveY + status->depth > this->status->y + this->status->moveY - this->status->depth){
		if (this->status->weaponType == 1 && this->status->hitType != 0){
		}else if (this->status->weaponType == 1 && this->status->attackType != 0){
		}else if (this->status->weaponType == 1 && status->weaponType == 1 && status->hitType != 0){
		}else if (this->status->weaponType == 3 && this->status->turn == 0 && this->status->holdStatus == NULL && status->takeStatus == NULL && (this->status->holdType == 0 || this->status->holdType >= 33)){		//桶入り処理
		}else{
			holdStatus.push_back(status);
			for (int i = 0;i < holdStatus.size() - 1;i++){
				if (holdStatus[i] == status) holdStatus.pop_back();
			}
			status->baseOn = true;
		}
	}
	for (int i = 0;i < holdStatus.size();i++){
		if (holdStatus[i] == status) status->baseOn = true;
	}
}

bool BaseSphere::Move(
	)
{
	status->carryWeight = 0;
	for (int i = 0;i < holdStatus.size();i++){
		if (holdStatus[i]->weaponType == 1) status->carryWeight += 24;		//人
		else if (holdStatus[i]->weaponType == 2) status->carryWeight += 12;		//戸板
		else if (holdStatus[i]->weaponType == 3) status->carryWeight += 12;		//桶
		else if (holdStatus[i]->weaponType == 4) status->carryWeight += 12;		//切り株
		else if (holdStatus[i]->weaponType == 5) status->carryWeight += 20;		//岩
		else if (holdStatus[i]->weaponType == 6) status->carryWeight += 20;		//大八車
		else if (holdStatus[i]->weaponType == 11) status->carryWeight += 4;		//石ころ
		else if (holdStatus[i]->weaponType == 12) status->carryWeight += 8;		//長ドス
		else if (holdStatus[i]->weaponType == 13) status->carryWeight += 8;		//竹やり
		else if (holdStatus[i]->weaponType == 14) status->carryWeight += 4;		//寸鉄
		else if (holdStatus[i]->weaponType == 15) status->carryWeight += 8;		//分銅鎖
		else if (holdStatus[i]->weaponType == 16) status->carryWeight += 20;		//焙烙玉
		else if (holdStatus[i]->weaponType == 17) status->carryWeight += 8;		//花火
		if (status->weaponType == 4 && holdStatus[i]->weaponType == 1){
			if (status->rollOn){
				if (holdStatus[i]->movestate != 2) holdStatus[i]->movestate = 8;		//切り株転がり時足踏み
			}else{
				if (holdStatus[i]->movestate == 8) holdStatus[i]->movestate = 0;		//切り株転がり時足踏み解除
			}
		}
	}

	gapHoldx = status->gapHoldx;
	gapHoldy = status->gapHoldy;
	gapHoldz = status->gapHoldz;
	for (int i = 0;i < holdStatus.size();i++){
		if (holdStatus[i]->holdStatus){
			if (holdStatus[i]->holdStatus->baseOn){
				if (status->z + status->moveZ - status->topographyZ > 0.0) holdStatus[i]->topographyZ = status->z + status->height * 2.0;
				else holdStatus[i]->topographyZ = status->topographyZ + status->height * 2.0;
				holdStatus[i]->topographyZW = status->topographyZW + status->topographyZ - holdStatus[i]->topographyZ;
				holdStatus[i]->x += status->moveX;
				holdStatus[i]->moveX += status->moveX;
				holdStatus[i]->y += status->moveY;
				holdStatus[i]->moveY += status->moveY;
				holdStatus[i]->z += status->moveZ;
				holdStatus[i]->moveZ += status->moveZ;
			}else{
				if (status->z + status->moveZ - status->topographyZ > 0.0) holdStatus[i]->topographyZ = status->z + status->height * 2.0;
				else holdStatus[i]->topographyZ = status->topographyZ + status->height * 2.0;
				holdStatus[i]->topographyZW = status->topographyZW + status->topographyZ - holdStatus[i]->topographyZ;
				holdStatus[i]->x += status->moveX;
				holdStatus[i]->moveX += status->moveX;
				holdStatus[i]->y = status->y;
				holdStatus[i]->moveY = status->moveY;
				holdStatus[i]->z = status->z + status->height * 2.0;
				holdStatus[i]->moveZ = status->moveZ;
			}
		}else{
			if (status->z + status->moveZ - status->topographyZ > 0.0) holdStatus[i]->topographyZ = status->z + status->height * 2.0;
			else holdStatus[i]->topographyZ = status->topographyZ + status->height * 2.0;
			holdStatus[i]->topographyZW = status->topographyZW + status->topographyZ - holdStatus[i]->topographyZ;
			holdStatus[i]->x += status->moveX;
			holdStatus[i]->moveX += status->moveX;
			holdStatus[i]->y = status->y;
			holdStatus[i]->moveY = status->moveY;
			holdStatus[i]->z = status->z + status->height * 2.0;
			holdStatus[i]->moveZ = status->moveZ;
		}
	}
}

bool BaseSphere::Draw(
		HDC hdcSurface
	)
{
}

bool BaseSphere::TransDraw(
		HDC hdcSurface
	)
{
	Draw(hdcSurface);
}

void BaseSphere::Text(
		CText2D &m_Text			//テキスト
	)
{
	m_Text.Begin();
	m_Text.Draw(200, 200 + status->chara * 15, 0xff00ff00, "carryWeight = %d", status->carryWeight);
/*	for (int i = 0;i < holdStatus.size();i++){
		m_Text.Draw(400, 220 + i * 10, 0xff00ff00, "holdStatus[%d] = %d",i , holdStatus[i]->chara);
	}
*/	m_Text.End();
}


BaseSphere::~BaseSphere(
	)
{
}




