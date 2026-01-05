#include	"..\Header\StdAfx.h"
#include	"..\Header\Status.h"
#include	"..\Header\InitialSetting.h"
//====================================================================
//			Inputconvert クラスの実装
//====================================================================
Inputconvert::Inputconvert(
	)
{
	x = 0;									// 左右の位置情報を取得
	xPush = 0;								// 左右の位置情報を取得
	xPull = 0;								// 左右の位置情報を取得
	y = 0;									// 左右の位置情報を取得
	yPush = 0;								// 左右の位置情報を取得
	yPull = 0;								// 左右の位置情報を取得
	xBack = 0;									// 左右の位置情報を取得
	xBackPush = 0;								// 左右の位置情報を取得
	xBackPull = 0;								// 左右の位置情報を取得
	yBack = 0;									// 左右の位置情報を取得
	yBackPush = 0;								// 左右の位置情報を取得
	yBackPull = 0;								// 左右の位置情報を取得
	punch = 0;								// パンチ情報を取得
	punchPush = 0;							// パンチ情報を取得
	punchPull = 0;							// パンチ情報を取得
	kick = 0;								// キック情報を取得
	kickPush = 0;							// キック情報を取得
	kickPull = 0;							// キック情報を取得
	start = 0;								// スタート情報を取得
	startPush = 0;							// スタート情報を取得
	startPull = 0;							// スタート情報を取得
	select = 0;								// セレクト情報を取得
	selectPush = 0;							// セレクト情報を取得
	selectPull = 0;							// セレクト情報を取得
	special.resize(180);
	for (int i = 0;i < special.size();i++){
		special[i] = 0;
	}
	specialPush.resize(180);
	for (int i = 0;i < specialPush.size();i++){
		specialPush[i] = 0;
	}
	specialPull.resize(180);
	for (int i = 0;i < specialPull.size();i++){
		specialPull[i] = 0;
	}
}
Inputconvert::~Inputconvert()
{
	x = 0;									// 左右の位置情報を取得
	xPush = 0;								// 左右の位置情報を取得
	xPull = 0;								// 左右の位置情報を取得
	y = 0;									// 左右の位置情報を取得
	yPush = 0;								// 左右の位置情報を取得
	yPull = 0;								// 左右の位置情報を取得
	xBack = 0;									// 左右の位置情報を取得
	xBackPush = 0;								// 左右の位置情報を取得
	xBackPull = 0;								// 左右の位置情報を取得
	yBack = 0;									// 左右の位置情報を取得
	yBackPush = 0;								// 左右の位置情報を取得
	yBackPull = 0;								// 左右の位置情報を取得
	punch = 0;								// パンチ情報を取得
	punchPush = 0;							// パンチ情報を取得
	punchPull = 0;							// パンチ情報を取得
	kick = 0;								// キック情報を取得
	kickPush = 0;							// キック情報を取得
	kickPull = 0;							// キック情報を取得
	start = 0;								// スタート情報を取得
	startPush = 0;							// スタート情報を取得
	startPull = 0;							// スタート情報を取得
	select = 0;								// セレクト情報を取得
	selectPush = 0;							// セレクト情報を取得
	selectPull = 0;							// セレクト情報を取得
	for (int i = 0;i < special.size();i++){
		special[i] = 0;
	}
	for (int i = 0;i < specialPush.size();i++){
		specialPush[i] = 0;
	}
	for (int i = 0;i < specialPull.size();i++){
		specialPull[i] = 0;
	}
}


//====================================================================
//			CalculateStatus クラスの実装
//====================================================================
CalculateStatus::CalculateStatus(
	)
{
	averaget = 18;			//ステータス平均値
	personalTypet = 1;			//ステータスタイプ
	familyTypet = 0;			//一家タイプ
	//ファイル入出力
//	sprintf(chars, "  3  ");
//	iii = atoi(chars);
//	iii += 3;

	for (int i = 0;i < 10;i++){
		status[i] = CalculateEssentialStatus(averaget, CalculatePersonalT(i, personalTypet), CalculateFamilyT(i, familyTypet));
	}
	//個別データ傾向読み込み
	fi.open("Datas/personalstatus.txt");
	if (fi){
		while(fi.getline(chars, 255)){
			strvec.push_back(new string(chars));
		}
		fi.close();
		for (int g = 1;g < strvec.size();g++){
			int i = 0;int j = 0;
			for (int h = 0;h < 10;h++){
				i = strvec[g]->find(",",i) + 1;
				j = strvec[g]->find(",",i);
				for (int k = i;k < j;k++){
					str = str + strvec[g]->at(k);
				}
				personalType[g - 1][h] = atoi(str.c_str());
				str = "";
			}
		}
		strvec.clear();
	}else{
		int personalTypes[20][10] = {
		{9,7,3,6,4,0,2,5,1,8},		//パンチ
		{3,9,0,2,8,6,7,1,5,4},		//キック
		{1,5,9,4,7,3,0,6,8,2},		//武器
		{6,1,4,9,0,5,8,3,2,7},		//武器投げ
		{2,3,5,7,9,1,4,8,6,0},		//素早さ
		{5,8,2,0,6,9,1,4,7,3},		//ばね
		{8,4,1,3,5,2,9,7,0,6},		//防御
		{0,6,8,5,2,7,3,9,4,1},		//打たれ強さ
		{4,0,7,1,3,8,6,2,9,5},		//気力
		{7,2,6,8,1,4,5,0,3,9},		//体力
		
		{9,8,3,7,5,1,4,0,6,2},		//パンチ
		{5,9,4,3,7,8,0,6,2,1},		//キック
		{6,1,9,8,4,2,7,3,5,0},		//武器
		{8,4,7,9,6,5,1,2,0,3},		//武器投げ
		{4,2,8,0,9,6,3,5,1,7},		//素早さ
		{0,7,6,5,8,9,2,1,3,4},		//ばね
		{7,6,0,1,2,3,9,4,8,5},		//防御
		{3,0,2,6,1,7,5,9,4,8},		//打たれ強さ
		{1,3,5,2,0,4,8,7,9,6},		//気力
		{2,5,1,4,3,0,6,8,7,9}		//体力
		};
		memcpy(personalType,personalTypes,sizeof(personalTypes)); 
	}
	
	//一家データ傾向読み込み
	fi.open("Datas/familystatus.txt");
	if (fi){
		while(fi.getline(chars, 255)){
			strvec.push_back(new string(chars));
		}
		fi.close();
		for (int g = 1;g < strvec.size();g++){
			int i = 0;int j = 0;int l[10];int h = 0;
			bool nameOn = false;
			while (j != string::npos){
				i = strvec[g]->find(",",i) + 1;
				j = strvec[g]->find(",",i);
				for (int k = i;k < j;k++){
					str = str + strvec[g]->at(k);
				}
				if (!nameOn){
					familyTypeName.push_back(str);
					nameOn = true;
				}else{
					l[h] = atoi(str.c_str());
					h++;
				}
				str = "";
			}
			familyType.push_back(new int[10]);
			memcpy(familyType[g - 1],l,sizeof(l)); 
		}
		strvec.clear();
	}
}

int CalculateStatus::CalculatePersonalT(
		int status,
		int personalType
	)
{
	int type[20][10] = {
	{9,5,7,2,3,0,4,6,1,8},		//0.パンチ
	{3,9,0,1,8,6,7,4,2,5},		//1.キック
	{4,1,9,6,7,5,0,2,8,3},		//2.武器
	{6,0,5,9,1,4,2,8,3,7},		//3.武器投げ
	{1,4,6,7,9,2,8,3,5,0},		//4.素早さ
	{2,8,3,0,6,9,1,5,7,4},		//5.ばね
	{8,3,2,4,5,1,9,7,0,6},		//6.防御
	{0,6,8,5,2,7,3,9,4,1},		//7.打たれ強さ
	{5,7,1,3,4,8,6,0,9,2},		//8.気力
	{7,2,4,8,0,3,5,1,6,9},		//9.体力
	
	{9,8,5,7,6,1,4,0,2,3},		//10.パンチ
	{6,9,3,5,7,8,0,2,4,1},		//11.キック
	{5,1,9,8,4,7,2,3,6,0},		//12.武器
	{8,2,7,9,3,4,1,6,0,5},		//13.武器投げ
	{7,5,8,0,9,6,3,4,1,2},		//14.素早さ
	{0,7,6,2,8,9,5,1,3,4},		//15.ばね
	{4,6,0,1,2,3,9,5,8,7},		//16.防御
	{3,4,2,6,1,0,7,9,5,8},		//17.打たれ強さ
	{2,3,1,4,0,5,8,7,9,6},		//18.気力
	{1,0,4,3,5,2,6,8,7,9}		//19.体力
	};
	return type[personalType][status];
}

int CalculateStatus::CalculateFamilyT(
		int status,
		int familyType
	)
{
	int type[20][10] = {
	{3,3,3,3,3,3,3,3,3,3},		//0.ぶんぞう
	{2,4,3,1,3,5,0,3,6,3},		//1.ぎんぱち
	{3,3,3,5,1,2,4,0,3,6},		//2.ごんさく
	{1,3,4,2,5,3,3,6,3,0},		//3.いちべえ、ろくべえ
	{4,3,1,6,0,2,3,3,3,5},		//4.へいるまん
	{3,6,5,3,0,3,4,2,1,3},		//5.ためきち
	{5,3,0,3,6,1,3,4,3,2},		//6.きんすけ
	{2,3,6,0,3,5,3,1,4,3},		//7.へいしち
	{5,2,0,1,3,3,6,3,3,4},		//8.じんろく
	{3,6,5,3,4,3,1,3,0,2},		//9.はんしろう
	{3,3,6,1,2,0,3,3,5,4},		//10.やごろう
	{6,3,4,3,3,2,3,0,5,1},		//11.にざえもん
	{2,5,1,0,4,6,3,3,3,3},		//12.たついち、たつじ
	{3,3,4,3,2,1,3,5,6,0},		//13.つるまつ
	{3,5,0,1,2,3,6,3,4,3},		//14.あさじろう
	{4,2,3,5,1,0,3,6,3,3}		//15.とらぞう
	};
	return type[familyType][status];
}

double CalculateStatus::CalculateEssentialStatus(
		int average,
		int personalType,
		int familyType
	)
{
	int statusI;
	int type[7][10] = {
	{-13,-10, -8, -6, -5, -4, -3, -1,  1,  9},
	{-11, -8, -6, -4, -3, -2, -1,  1,  3, 11},
	{-10, -7, -5, -3, -2, -1,  0,  2,  4, 12},
	{ -9, -6, -4, -2, -1,  0,  1,  3,  5, 13},
	{ -8, -5, -3, -1,  0,  1,  2,  4,  6, 14},
	{ -7, -4, -2,  0,  1,  2,  3,  5,  7, 15},
	{ -5, -2,  0,  2,  3,  4,  5,  7,  9, 17}
	};
	double statusD = average * (1 + 0.0625 * type[familyType][personalType]);
	if (statusD - (int)(statusD) >= 0.5) statusI = (int)(statusD) + 1;
	else statusI = (int)(statusD);
//	statusI = (int)(statusD);
	return statusI;
}

double CalculateStatus::CalculateEssentialStatus2(
		int average,
		int personalType,
		int familyType
	)
{
	int statusI;
	int type[7][10] = {
	{-13,-11, -9, -8, -7, -6, -5, -4, -2,  5},
	{-11, -9, -7, -6, -5, -4, -3, -2,  0,  7},
	{ -9, -7, -5, -4, -3, -2, -1,  0,  2,  9},
	{ -7, -5, -3, -2, -1,  0,  1,  2,  4, 11},
	{ -5, -3, -1,  0,  1,  2,  3,  4,  6, 13},
	{ -3, -1,  1,  2,  3,  4,  5,  6,  8, 15},
	{ -1,  1,  3,  4,  5,  6,  7,  8, 10, 17}
	};
	double statusD = average * (1 + 0.0625 * type[familyType][personalType]);
	if (statusD - (int)(statusD) >= 0.5) statusI = (int)(statusD) + 1;
	else statusI = (int)(statusD);
//	statusI = (int)(statusD);
	return statusI;
}

int CalculateStatus::StatusVal(
		int average,
		int personaltype,
		int familytype,
		int status
	)
{
	int val;
	if (essential) val = CalculateEssentialStatus2(average, personalType[personaltype][status], familyType[familytype][status]);
	else val = CalculateEssentialStatus(average, personalType[personaltype][status], familyType[familytype][status]);
	return val;
}


CalculateStatus::~CalculateStatus()
{
}

//====================================================================
//			AttackStatus クラスの実装
//====================================================================
AttackStatus::AttackStatus(
		Status *status,
		int attackType,
		int hitType,
		int weaponType			//投げられ
	)
{
	this->status = status;
	this->attackType = attackType;
	this->hitType = hitType;
	this->weaponType = weaponType;			//投げられ
	attackNum = 0;
	if (attackType == 1 || attackType == 30 || attackType == 31){			//パンチ判定
		gapx = 12.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 10;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 2){		//キック判定
		gapx = 13.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 11;
		widthopp = 10;
		depth = 8.0;
		height = 21.0;
		particularOn = false;
	}else if (attackType == 3){		//フィニッシュアッパー判定
		gapx = 15.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 15;
		widthopp = 10;
		depth = 8.0;
		height = 27.0;
		particularOn = false;
	}else if (attackType == 4){		//フィニッシュハイキック判定
		gapx = 16.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 14;
		widthopp = 10;
		depth = 8.0;
		height = 25.0;
		particularOn = false;
	}else if (attackType == 5){		//持ち上げ叩き判定
		if (status->zantetsuOn && status->takeWeaponType == 12){		//斬鉄状態
			gapx = 6.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 4;
			widthopp = 6;
			depth = 8.0;
			height = 30.0;
			particularOn = false;
		}else{
			gapx = 6.0;
			gapy = 0.0;
			gapz = 8.0;
			widthord = 4;
			widthopp = 6;
			depth = 8.0;
			height = 22.0;
			particularOn = false;
		}
	}else if (attackType == 6){		//持ち上げ投げ判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (hitType == 13 || hitType == 23 || hitType == 24 || hitType == 26 || hitType == 27 || hitType == 29 || hitType == 31 || hitType == 34 || hitType == 36 || hitType == 38 || hitType == 39 || hitType == 41 || hitType == 43 || hitType == 45 || hitType == 46 || hitType == 47 || hitType == 49 || hitType == 50 || hitType == 51 || hitType == 52 || hitType == 53 || hitType == 54 || 
	hitType == 55 || hitType == 56 || hitType == 58 || hitType == 59 || hitType == 60 || hitType == 64 || hitType == 65 || hitType == 66 || hitType == 68 || hitType == 77 || hitType == 78 || hitType == 79 || hitType == 80 || hitType == 81 || hitType == 84 || hitType == 88){		//持ち上げ投げられ判定
		if (weaponType == 1){		//人
			gapx = 0.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 0;
			widthopp = 17;
			depth = 8.0;
			height = 32.0;
		}else if (weaponType == 2){	//戸板
			gapx = 0.0;
			gapy = 0.0;
			gapz = -8.0;
			widthord = 0;
			widthopp = 24;
			depth = 8.0;
			height = 15.0;
		}else if (weaponType == 3){	//桶
			gapx = 0.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 0;
			widthopp = 16;
			depth = 8.0;
			height = 19.0;
		}else if (weaponType == 4){	//切り株
			gapx = 0.0;
			gapy = 0.0;
			gapz = -4.0;
			widthord = 0;
			widthopp = 16;
			depth = 8.0;
			height = 15.0;
		}else if (weaponType == 5){	//岩
			gapx = 0.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 0;
			widthopp = 16;
			depth = 8.0;
			height = 19.0;
		}else if (weaponType == 6){	//大八車
			gapx = 0.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 0;
			widthopp = 24;
			depth = 8.0;
			height = 15.0;
		}else if (weaponType == 11){	//石ころ
			gapx = 0.0;
			gapy = 0.0;
			gapz = -4.0;
			widthord = 0;
			widthopp = 8;
			depth = 8.0;
			height = 12.0;
		}else if (weaponType == 12){	//長ドス
			gapx = 0.0;
			gapy = 0.0;
			gapz = -8.0;
			widthord = 0;
			widthopp = 12;
			depth = 8.0;
			height = 20.0;
		}else if (weaponType == 13){	//竹やり
			gapx = 0.0;
			gapy = 0.0;
			gapz = -10.0;
			widthord = 0;
			widthopp = 16;
			depth = 8.0;
			height = 28.0;
		}else if (weaponType == 14){	//寸鉄
			gapx = 0.0;
			gapy = 0.0;
			gapz = -4.0;
			widthord = 0;
			widthopp = 8;
			depth = 8.0;
			height = 12.0;
		}else if (weaponType == 15){	//分銅鎖
			gapx = 0.0;
			gapy = 0.0;
			gapz = -10.0;
			widthord = 0;
			widthopp = 16;
			depth = 8.0;
			height = 24.0;
		}else if (weaponType == 16){	//焙烙玉
			gapx = 0.0;
			gapy = 0.0;
			gapz = -4.0;
			widthord = 0;
			widthopp = 8;
			depth = 8.0;
			height = 12.0;
		}else if (weaponType == 17){	//花火
			gapx = 0.0;
			gapy = 0.0;
			gapz = -4.0;
			widthord = 0;
			widthopp = 8;
			depth = 8.0;
			height = 12.0;
		}
		particularOn = false;
	}else if (hitType == 19){		//持ち上げ投げられ判定
		if (weaponType == 1){		//人
			gapx = 0.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 5;
			widthopp = 12;
			depth = 8.0;
			height = 32.0;
		}else if (weaponType == 2){	//戸板
			gapx = 0.0;
			gapy = 0.0;
			gapz = -8.0;
			widthord = 8;
			widthopp = 16;
			depth = 8.0;
			height = 15.0;
		}else if (weaponType == 3){	//桶
			gapx = 0.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 4;
			widthopp = 12;
			depth = 8.0;
			height = 19.0;
		}else if (weaponType == 4){	//切り株
			gapx = 0.0;
			gapy = 0.0;
			gapz = -4.0;
			widthord = 4;
			widthopp = 12;
			depth = 8.0;
			height = 15.0;
		}else if (weaponType == 5){	//岩
			gapx = 0.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 4;
			widthopp = 12;
			depth = 8.0;
			height = 17.0;
		}else if (weaponType == 6){	//大八車
			gapx = 0.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 8;
			widthopp = 16;
			depth = 8.0;
			height = 15.0;
		}else if (weaponType == 11){	//石ころ
			gapx = 0.0;
			gapy = 0.0;
			gapz = -4.0;
			widthord = 2;
			widthopp = 6;
			depth = 8.0;
			height = 12.0;
		}else if (weaponType == 12){	//長ドス
			gapx = 0.0;
			gapy = 0.0;
			gapz = -8.0;
			widthord = 3;
			widthopp = 9;
			depth = 8.0;
			height = 20.0;
		}else if (weaponType == 13){	//竹やり
			gapx = 0.0;
			gapy = 0.0;
			gapz = -10.0;
			widthord = 4;
			widthopp = 12;
			depth = 8.0;
			height = 28.0;
		}else if (weaponType == 14){	//寸鉄
			gapx = 0.0;
			gapy = 0.0;
			gapz = -4.0;
			widthord = 2;
			widthopp = 6;
			depth = 8.0;
			height = 12.0;
		}else if (weaponType == 15){	//分銅鎖
			gapx = 0.0;
			gapy = 0.0;
			gapz = -10.0;
			widthord = 4;
			widthopp = 12;
			depth = 8.0;
			height = 24.0;
		}else if (weaponType == 16){	//焙烙玉
			gapx = 0.0;
			gapy = 0.0;
			gapz = -4.0;
			widthord = 2;
			widthopp = 6;
			depth = 8.0;
			height = 12.0;
		}else if (weaponType == 17){	//花火
			gapx = 0.0;
			gapy = 0.0;
			gapz = -4.0;
			widthord = 2;
			widthopp = 6;
			depth = 8.0;
			height = 12.0;
		}
		particularOn = false;
	}else if (hitType == 28){		//ジャイアント投げられ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = -4.0;
		widthord = 8;
		widthopp = 16;
		depth = 15.0;
		height = 28.0;
		particularOn = false;
	}else if (hitType == 42){		//圧縮投げられ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 12;
		depth = 8.0;
		height = 12.0;
		particularOn = false;
	}else if (hitType == 44){		//人間魚雷判定
		gapx = 9.0;
		gapy = 0.0;
		gapz = -1.0;
		widthord = 25;
		widthopp = 9;
		depth = 8.0;
		height = 18.0;
		particularOn = false;
	}else if (hitType == 62){		//よろめき飛ばし判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 8;
		widthopp = 8;
		depth = 8.0;
		height = 32.0;
		particularOn = false;
	}else if (hitType == 70 || hitType == 72){		//砲台飛ばされ判定
		gapx = 3.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 8;
		widthopp = 16;
		depth = 8.0;
		height = 24.0;
		particularOn = false;
	}else if (hitType == 73){		//気合球投げられ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 15;
		depth = 8.0;
		height = 13.0;
		particularOn = false;
	}else if (hitType == 74){		//ばく転首投げ投げられ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 17;
		depth = 8.0;
		height = 32.0;
	}else if (hitType == 83){		//背負いスペシャル投げられ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 17;
		depth = 8.0;
		height = 32.0;
		particularOn = false;
	}else if (hitType == 82){		//オーソレシュート投げられ判定
		gapx = 1.0;
		gapy = 0.0;
		gapz = -1.0;
		widthord = 8;
		widthopp = 16;
		depth = 15.0;
		height = 28.0;
		particularOn = false;
	}else if (attackType == 7 || attackType == 8){		//ジャイアントスイング判定
		gapx = -2.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 4;
		widthopp = 2;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 12){		//持ち上げ投げ上げ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 13){		//持ち上げ叩き付け判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (hitType == 14){		//ジャイアントスイング投げられ判定
		gapx = 7.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 8;
		widthopp = 24;
		depth = 8.0;
		height = 16.0;
		particularOn = false;
	}else if (hitType == 15){		//持ち上げ投げ上げられ判定
		gapx = 7.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 16;
		widthopp = 16;
		depth = 8.0;
		height = 16.0;
		particularOn = false;
	}else if (hitType == 16){		//持ち上げ叩き付けられ判定
		gapx = 7.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 16;
		widthopp = 16;
		depth = 8.0;
		height = 16.0;
		particularOn = false;
	}else if (attackType == 14){		//馬乗りパンチ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = true;
	}else if (attackType == 15){		//きうきう判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = true;
	}else if (attackType == 16){		//馬乗りフィニッシュパンチ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = true;
	}else if (attackType == 17){		//ストンピング判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 9;
		widthopp = 8;
		depth = 8.0;
		height = 16.0;
		particularOn = false;
	}else if (attackType == 18){		//フィニッシュ突き刺し判定
		gapx = 8.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 6;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 19){		//大八車押し持ち暴走判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 2;
		widthopp = 1;
		depth = 8.0;
		height = 20.0;
		particularOn = false;
	}else if (attackType == 20){		//大八車引き持ち暴走判定
		gapx = -36.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 2;
		widthopp = 1;
		depth = 8.0;
		height = 20.0;
		particularOn = false;
	}else if (attackType == 24 || attackType == -30 || attackType == -31){			//メリケンパンチ判定
		gapx = 7.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 5;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 25){		//メリケンアッパー判定
		gapx = 10.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 10;
		widthopp = 10;
		depth = 8.0;
		height = 27.0;
		particularOn = false;
	}else if (attackType == 27){		//カンフーキック判定
		gapx = 11.0;
		gapy = 0.0;
		gapz = -4.0;
		widthord = 13;
		widthopp = 12;
		depth = 8.0;
		height = 21.0;
		particularOn = false;
	}else if (attackType == 28){		//背負い投げ判定
		gapx = -8.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 4;
		widthopp = 6;
		depth = 8.0;
		height = 32.0;
		particularOn = false;
	}else if (attackType == -28){		//背負い投げ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = true;
	}else if (attackType == 29){		//よろめき飛ばし判定
		gapx = -20.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = -18;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 32 || attackType == 33 || attackType == 34){			//スライディングエルボー判定
		gapx = 8.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 12;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	//必殺技
	}else if (abs(attackType) >= 100 && abs(attackType) < 200){
	if (attackType == 100){			//マッハパンチ判定
		gapx = 12.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 10;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == -100){			//メリケンマッハパンチ判定
		gapx = 7.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 5;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 101){			//マッハキック判定
		gapx = 13.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 11;
		widthopp = 10;
		depth = 8.0;
		height = 21.0;
		particularOn = false;
	}else if (attackType == 102){		//マッハたたき判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 4;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 103){		//マッハきうきう判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = true;
	}else if (attackType == 104 || attackType == -104){		//マッハスイング判定
		gapx = -2.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 4;
		widthopp = 2;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 105){		//マッハふみふみ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 9;
		widthopp = 8;
		depth = 8.0;
		height = 16.0;
		particularOn = false;
	}else if (attackType == 106){		//すくりゅう判定
		gapx = 3.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 12;
		widthopp = 12;
		depth = 8.0;
		height = 24.0;
		particularOn = false;
	}else if (attackType == 107){		//ニトロアタック判定
		gapx = 7.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 9;
		widthopp = 8;
		depth = 8.0;
		height = 32.0;
		particularOn = false;
	}else if (attackType == 108 || attackType == -108){			//ハイパーガード判定
		gapx = 10.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 18;
		widthopp = 18;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 109){			//旋風脚判定
		gapx = 12.0;
		gapy = 0.0;
		gapz = -6.0;
		widthord = 10;
		widthopp = 10;
		depth = 15.0;
		height = 23.0;
		particularOn = false;
	}else if (attackType == 110){		//ワープシュート判定
		gapx = fabs(status->targetX - status->x) / 2.0 - 44.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 16.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 111){			//人間ドリル判定
		gapx = 12.0;
		gapy = 0.0;
		gapz = 4.0;
		widthord = 18;
		widthopp = 18;
		depth = 15.0;
		height = 24.0;
		particularOn = false;
	}else if (attackType == 112){		//人間ヘリ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = true;
	}else if (attackType == 113){		//人間魚雷判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 114){		//自分魚雷判定
		gapx = 9.0;
		gapy = 0.0;
		gapz = -1.0;
		widthord = 25;
		widthopp = 9;
		depth = 8.0;
		height = 18.0;
		particularOn = false;
	}else if (attackType == -114){		//ダブル魚雷判定
		gapx = -17.0;
		gapy = 0.0;
		gapz = -1.0;
		widthord = -1;
		widthopp = 9;
		depth = 8.0;
		height = 29.0;
		particularOn = false;
	}else if (attackType == 115){			//マッハパンチⅡ判定
		gapx = 15.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 15;
		widthopp = 10;
		depth = 8.0;
		height = 27.0;
		particularOn = false;
	}else if (attackType == -115){			//メリケンマッハパンチⅡ判定
		gapx = 10.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 10;
		widthopp = 10;
		depth = 8.0;
		height = 27.0;
		particularOn = false;
	}else if (attackType == 116){			//マッハキックⅡ判定
		gapx = 16.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 14;
		widthopp = 10;
		depth = 8.0;
		height = 25.0;
		particularOn = false;
	}else if (attackType == 117){		//すくりゅうⅡ判定
		gapx = 3.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 12;
		widthopp = 12;
		depth = 8.0;
		height = 24.0;
		particularOn = false;
	}else if (attackType == 118){			//張り手スペシャル判定
		gapx = 12.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 10;
		widthopp = 10;
		depth = 15.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 119){			//ドススペシャル判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 15.0;
		height = 20.0;
		particularOn = false;
	}else if (attackType == 120){			//頭突きスペシャル判定
		gapx = 17.0;
		gapy = 0.0;
		gapz = 4.0;
		widthord = 19;
		widthopp = 8;
		depth = 8.0;
		height = 26.0;
		particularOn = false;
	}else if (attackType == 121){		//あんまスペシャル判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = true;
	}else if (attackType == 123){			//ビッグバング判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = false;
	}else if (attackType == 125){		//スピンアタック判定
		gapx = 1.0;
		gapy = 0.0;
		gapz = 2.0;
		widthord = 10;
		widthopp = 10;
		depth = 8.0;
		height = 20.0;
		particularOn = false;
	}else if (attackType == 126){			//爆裂キック判定
		gapx = 7.0;
		gapy = 0.0;
		gapz = -4.0;
		widthord = 14;
		widthopp = 4;
		depth = 8.0;
		height = 26.0;
		particularOn = false;
	}else if (attackType == 127){			//爆弾パンチ判定
		gapx = 9.0;
		gapy = 0.0;
		gapz = 6.0;
		widthord = 13;
		widthopp = 4;
		depth = 8.0;
		height = 15.0;
		particularOn = false;
	}else if (attackType == -127){			//メリケン爆弾パンチ判定
		gapx = 4.0;
		gapy = 0.0;
		gapz = 6.0;
		widthord = 10;
		widthopp = 2;
		depth = 8.0;
		height = 15.0;
		particularOn = false;
	}else if (attackType == 128){			//ダブルチョップ判定
		gapx = 13.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 13;
		widthopp = 8;
		depth = 8.0;
		height = 21.0;
		particularOn = false;
	}else if (attackType == 129){			//爆魔脚判定
		gapx = 8.0;
		gapy = 0.0;
		gapz = 6.0;
		widthord = 12;
		widthopp = 4;
		depth = 8.0;
		height = 16.0;
		particularOn = false;
	}else if (attackType == 130){			//天殺拳判定
		gapx = 14.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 12;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == -130){			//メリケン天殺拳判定
		gapx = 9.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 7;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 131){			//五代スペシャル判定
		gapx = 11.0;
		gapy = 0.0;
		gapz = 13.0;
		widthord = 8;
		widthopp = 7;
		depth = 8.0;
		height = 18.0;
		particularOn = false;
	}else if (attackType == 132){			//ヘッドボム判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 8;
		widthopp = 8;
		depth = 8.0;
		height = 24.0;
		particularOn = false;
	}else if (attackType == 133){		//大車輪投げ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = -10.0;
		widthord = 8;
		widthopp = 33;
		depth = 8.0;
		height = 68.0;
		particularOn = false;
	}else if (attackType == -133){		//大車輪投げ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = true;
	}else if (attackType == 134){			//マッハチョップ判定
		gapx = 12.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 13;
		widthopp = 7;
		depth = 8.0;
		height = 27.0;
		particularOn = false;
	}else if (attackType == 135){		//デビルチェーン判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 4;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 136){			//ためパンチ判定
		gapx = 12.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 10;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == -136){			//メリケンためパンチ判定
		gapx = 7.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 5;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 137){		//ブーメラン投げ判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 138){		//自分手裏剣判定
		gapx = 15.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 20;
		widthopp = 20;
		depth = 8.0;
		height = 16.0;
		particularOn = false;
	}else if (attackType == 139){			//オーラパンチ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = false;
	}else if (attackType == -139){			//メリケンオーラパンチ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = false;
	}else if (attackType == 140){			//前田の飛び蹴り判定
		gapx = 9.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 9;
		widthopp = 8;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 141){		//ドスクラッシュ判定
		gapx = 2.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 6;
		widthopp = 4;
		depth = 8.0;
		height = 44.0;
		particularOn = false;
	}else if (attackType == 142){		//気合打判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 4;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 143){		//窒息飛ばし判定
		gapx = -6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 145){		//加速落とし判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = true;
	}else if (attackType == 146){			//のーてんチョップ判定
		gapx = 12.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 13;
		widthopp = 8;
		depth = 8.0;
		height = 21.0;
		particularOn = false;
	}else if (attackType == 147){			//ジャンプエルボー判定
		gapx = 8.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 12;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 148){			//ジャンプギロチン判定
		gapx = 8.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 12;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 149){		//トルネドアタック判定
		gapx = 3.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 12;
		widthopp = 12;
		depth = 8.0;
		height = 24.0;
		particularOn = false;
	}else if (attackType == 150){			//ハイスピンキック判定
		if (status->kungfuOn){		//カンフーキック判定
			gapx = 11.0;
			gapy = 0.0;
			gapz = -4.0;
			widthord = 13;
			widthopp = 12;
			depth = 8.0;
			height = 21.0;
		}else{
			gapx = 13.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 11;
			widthopp = 10;
			depth = 8.0;
			height = 21.0;
		}
		particularOn = false;
	}else if (attackType == 152){			//ダブルラリアット判定
		gapx = 12.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 20;
		widthopp = 20;
		depth = 15.0;
		height = 24.0;
		particularOn = false;
	}else if (attackType == 153){		//スクリューパイル判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = true;
	}else if (attackType == 154){		//ジャンプアッパー判定
		gapx = 14.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 12;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == -154){		//メリケンジャンプアッパー判定
		gapx = 9.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 7;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 155){			//燕返し判定
		gapx = 8.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 16;
		widthopp = 16;
		depth = 8.0;
		height = 21.0;
		particularOn = false;
	}else if (attackType == 156){		//トルネードキック判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 14;
		widthopp = 14;
		depth = 8.0;
		height = 24.0;
		particularOn = false;
	}else if (attackType == 157){		//ドリルアタック判定
		gapx = 9.0;
		gapy = 0.0;
		gapz = -1.0;
		widthord = 25;
		widthopp = 9;
		depth = 8.0;
		height = 18.0;
		particularOn = false;
	}else if (attackType == 158){			//必殺ドリブル判定
		gapx = 12.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 20;
		widthopp = 20;
		depth = 8.0;
		height = 32.0;
		particularOn = false;
	}else if (attackType == 159){		//トリプルアクセル判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 8;
		widthopp = 8;
		depth = 8.0;
		height = 32.0;
		particularOn = false;
	}else if (attackType == 160){		//トルネードパンチ判定
		gapx = 12.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 20;
		widthopp = 8;
		depth = 8.0;
		height = 40.0;
		particularOn = false;
	}else if (attackType == -160){		//メリケントルネードパンチ判定
		gapx = 7.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 15;
		widthopp = 8;
		depth = 8.0;
		height = 40.0;
		particularOn = false;
	}else if (attackType == 161){		//メガドライブ判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 162){		//土佐がつを判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 163){		//忍者シュート判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 164){		//バナナワニ判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 165){		//飛翔斬り判定
		gapx = 8.0;
		gapy = 0.0;
		gapz = 6.0;
		widthord = 6;
		widthopp = 6;
		depth = 8.0;
		height = 26.0;
		particularOn = false;
	}else if (attackType == 166){		//ブレードシュート判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 167){			//真空斬り判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = -3;
		widthopp = 2;
		depth = 15.0;
		height = 24.0;
		particularOn = false;
	}else if (attackType == 168){			//Ｊ・スルー判定
		gapx = 9.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 10;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 169){		//地獄車判定
		gapx = -19.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = -11;
		widthopp = 15;
		depth = 8.0;
		height = 30.0;
		particularOn = false;
	}else if (attackType == 170){		//回転アタック判定
		gapx = 14.0;
		gapy = 0.0;
		gapz = -8.0;
		widthord = 22;
		widthopp = 22;
		depth = 8.0;
		height = 48.0;
		particularOn = false;
	}else if (attackType == 171){			//すーぱーげんこつ判定
		gapx = 5.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 3;
		widthopp = 14;
		depth = 8.0;
		height = 24.0;
		particularOn = false;
	}else if (attackType == -171){			//メリケンすーぱーげんこつ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = -2;
		widthopp = 14;
		depth = 8.0;
		height = 24.0;
		particularOn = false;
	}else if (attackType == 172){		//分銅ＳＰ判定
		gapx = 1.0;
		gapy = 0.0;
		gapz = 22.0;
		widthord = 4;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 173){		//大車輪判定
		gapx = 3.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 12;
		widthopp = 12;
		depth = 8.0;
		height = 24.0;
		particularOn = false;
	}else if (attackType == 174){		//ＮＹキック判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 5.0;
		widthord = 8;
		widthopp = 8;
		depth = 8.0;
		height = 32.0;
		particularOn = false;
	}else if (attackType == 175){		//とびうおＳＰ判定
		gapx = 7.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 15;
		widthopp = 15;
		depth = 8.0;
		height = 16.0;
		particularOn = false;
	}else if (attackType == 177){			//気功波判定
		gapx = 28.0;
		gapy = 0.0;
		gapz = 2.0;
		widthord = 20;
		widthopp = 4;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 178){			//ラリアット判定
		gapx = 10.0;
		gapy = 0.0;
		gapz = 10.0;
		widthord = 14;
		widthopp = 4;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 179){			//Ｆ・シュタイナー判定
		gapx = 4.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 10;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 180){		//鎖スクリュー判定
		gapx = -14.0;
		gapy = 0.0;
		gapz = 5.0;
		widthord = -3;
		widthopp = 13;
		depth = 8.0;
		height = 27.0;
		particularOn = false;
	}else if (attackType == 181){			//眉間突き判定
		gapx = 13.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 11;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 182){			//ヒートタックル判定
		gapx = 12.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 10;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 183){		//ジャイアント判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 184){			//メテオアッパー判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 12;
		widthopp = 4;
		depth = 8.0;
		height = 32.0;
		particularOn = false;
	}else if (attackType == 185){			//ちゃぶ台返し判定
		gapx = 17.0;
		gapy = 0.0;
		gapz = 4.0;
		widthord = 19;
		widthopp = 8;
		depth = 8.0;
		height = 23.0;
		particularOn = false;
	}else if (attackType == 186){		//ハワイＳＰ判定
		gapx = 8.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 14;
		widthopp = 7;
		depth = 8.0;
		height = 28.0;
		particularOn = false;
	}else if (attackType == 187){			//竹槍突き判定
		gapx = 4.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 4;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 188){			//回転突き判定
		gapx = 2.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 189){		//ぶよぶよシュート判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 190){		//かっくんシュート判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 191){		//圧縮投げ判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 192){		//百舌落とし判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 193){		//アトミック落とし判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = true;
	}else if (attackType == 194){		//人間スタンプ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = true;
	}else if (attackType == 195){		//スライディング判定
		gapx = 8.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 10;
		widthopp = 9;
		depth = 8.0;
		height = 21.0;
		particularOn = false;
	}else if (attackType == 196){		//貫通シュート判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 197){		//ほえほえシュート判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 198){			//ハリケーン判定
		gapx = 10.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 18;
		widthopp = 16;
		depth = 15.0;
		height = 24.0;
		particularOn = false;
	}else if (attackType == 199){		//雷撃カーブ判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}
	}else if (abs(attackType) >= 200 && abs(attackType) < 300){
	if (attackType == 200){			//ファンキーキック判定
		if (status->count > 50){
			gapx = -5.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 8;
			widthopp = 13;
			depth = 8.0;
			height = 24.0;
			particularOn = false;
		}else{
			gapx = 13.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 11;
			widthopp = 10;
			depth = 8.0;
			height = 33.0;
			particularOn = false;
		}
	}else if (attackType == 201){		//忍打判定
		gapx = 90.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 76;
		widthopp = 2;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 202){		//モンゴルシュート判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 203){		//カナリアシュート判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 204){		//ピラニアシュート判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 206){		//巧打判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 4;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 207){		//ホップ判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 208){		//音速投げ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = true;
	}else if (attackType == 209){			//ボディプレス判定
		gapx = 8.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 11;
		widthopp = 10;
		depth = 8.0;
		height = 21.0;
		particularOn = false;
	}else if (attackType == 244){		//ナッツシュート判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 245){		//アッパーシュート判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 246){		//爆風シュート判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 247){		//真空シュート判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 248){		//ゼットシュート判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 249){		//山田のシュート判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 250){		//気合球判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 251){		//バク転首投げ判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = true;
	}else if (attackType == 252){		//首掴み落とし判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = true;
	}else if (attackType == 253){		//超速球判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 254){		//串刺しシュート判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 8;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 255){		//強打判定
		gapx = 6.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 4;
		widthopp = 6;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == 256){		//グライドチョップ判定
		gapx = 12.0;
		gapy = 0.0;
		gapz = -1.0;
		widthord = 13;
		widthopp = 5;
		depth = 8.0;
		height = 18.0;
		particularOn = false;
	}else if (attackType == 257){			//背負いスペシャル判定
		gapx = 9.0;
		gapy = 0.0;
		gapz = 8.0;
		widthord = 10;
		widthopp = 10;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (attackType == -257){			//背負いスペシャル中判定
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 0;
		widthopp = 0;
		depth = 0.0;
		height = 0.0;
		particularOn = true;
	}
	}else if (hitType == 30){			//爆発判定
		if (!status->bomberOnGet){
			gapx = 28.0;
			gapy = 0.0;
			gapz = -28.0;
			widthord = 32;
			widthopp = 32;
			depth = 30.0;
			height = 64.0;
		}else{
			gapx = 44.0;
			gapy = 0.0;
			gapz = -44.0;
			widthord = 48;
			widthopp = 48;
			depth = 45.0;
			height = 96.0;
		}
		particularOn = false;
	}else if (status->moveObject == 2 || status->moveObject == 3 || status->moveObject == 4){		//地雷等判定
		gapx = 0.0;
		gapy = -status->depth / 2.0;
		gapz = 0.0;
		widthord = status->width / 2.0;
		widthopp = status->width / 2.0;
		depth = status->depth / 2.0;
		height = 1.0;
		particularOn = false;
	}else if (status->moveObject == 5){		//張り手判定
		gapx = 0.0;
		gapy = 8.0;
		gapz = 0.0;
		widthord = status->width / 2;
		widthopp = status->width / 2;
		depth = 8.0;
		height = status->height;
		particularOn = false;
	}
}

//当たり判定状態変化
AttackStatus::State(
	)
{
	if (status->zantetsuOn && status->takeWeaponType == 12 && attackType == 5){		//斬鉄状態
		if (status->count > 6){
			gapx = 6.0;
			gapy = 0.0;
			gapz = 8.0;
			widthord = 4;
			widthopp = 6;
			depth = 8.0;
			height = 22.0;
			particularOn = false;
		}else{
			gapx = 6.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 4;
			widthopp = 6;
			depth = 8.0;
			height = 22.0;
			particularOn = false;
		}
	}else if (attackType == 109){			//旋風脚判定
		if ((status->count <= 24 && status->count > 20) || (status->count <= 8 && status->count > 4)){	//第３段階
			gapx = 12.0;
			gapy = 0.0;
			gapz = -6.0;
			widthord = 16;
			widthopp = 12;
			depth = 15.0;
			height = 23.0;
			particularOn = false;
		}else if ((status->count <= 20 && status->count > 16) || (status->count <= 4 && status->count > 0)){	//第４段階
			gapx = -1.0;
			gapy = 0.0;
			gapz = -6.0;
			widthord = 11;
			widthopp = 13;
			depth = 15.0;
			height = 23.0;
			particularOn = false;
		}else if (status->count <= 16 && status->count > 12){	//第１段階
			gapx = -1.0;
			gapy = 0.0;
			gapz = -6.0;
			widthord = 11;
			widthopp = 10;
			depth = 15.0;
			height = 23.0;
			particularOn = false;
		}else if ((status->count <= 28 && status->count > 24) || (status->count <= 12 && status->count > 8)){	//第２段階
			gapx = 5.0;
			gapy = 0.0;
			gapz = -6.0;
			widthord = 10;
			widthopp = 11;
			depth = 15.0;
			height = 23.0;
			particularOn = false;
		}
	}else if (attackType == 111){			//人間ドリル判定
		if ((status->count <= 32 && status->count > 30) || (status->count <= 20 && status->count > 18) || (status->count <= 8 && status->count > 6)){
			gapx = 6.0;
			gapy = 0.0;
			gapz = 4.0;
			widthord = 12;
			widthopp = 10;
			depth = 15.0;
			height = 24.0;
			particularOn = false;
		}else if ((status->count <= 30 && status->count > 28) || (status->count <= 18 && status->count > 16) || (status->count <= 6 && status->count > 4)){
			gapx = 0.0;
			gapy = 0.0;
			gapz = 4.0;
			widthord = 10;
			widthopp = 12;
			depth = 15.0;
			height = 24.0;
			particularOn = false;
		}else if ((status->count <= 28 && status->count > 26) || (status->count <= 16 && status->count > 14) || (status->count <= 4 && status->count > 2)){
			gapx = -6.0;
			gapy = 0.0;
			gapz = 4.0;
			widthord = 10;
			widthopp = 12;
			depth = 15.0;
			height = 24.0;
			particularOn = false;
		}else if ((status->count <= 26 && status->count > 24) || (status->count <= 14 && status->count > 12) || (status->count <= 2 && status->count > 0)){
			gapx = 0.0;
			gapy = 0.0;
			gapz = 4.0;
			widthord = 8;
			widthopp = 10;
			depth = 15.0;
			height = 24.0;
			particularOn = false;
		}else if ((status->count <= 36 && status->count > 34) || (status->count <= 24 && status->count > 22) || (status->count <= 12 && status->count > 10)){
			gapx = 2.0;
			gapy = 0.0;
			gapz = 4.0;
			widthord = 10;
			widthopp = 8;
			depth = 15.0;
			height = 24.0;
			particularOn = false;
		}else if ((status->count <= 34 && status->count > 32) || (status->count <= 22 && status->count > 20) || (status->count <= 10 && status->count > 8)){
			gapx = 12.0;
			gapy = 0.0;
			gapz = 4.0;
			widthord = 12;
			widthopp = 10;
			depth = 15.0;
			height = 24.0;
			particularOn = false;
		}
	}else if (attackType == 115){			//マッハパンチⅡ判定
		if (status->count > 8){
			gapx = 12.0;
			gapy = 0.0;
			gapz = 8.0;
			widthord = 10;
			widthopp = 10;
			depth = 8.0;
			height = 22.0;
			particularOn = false;
		}else{
			gapx = 15.0;
			gapy = 0.0;
			gapz = 8.0;
			widthord = 15;
			widthopp = 10;
			depth = 8.0;
			height = 27.0;
			particularOn = false;
		}
	}else if (attackType == -115){			//メリケンマッハパンチⅡ判定
		if (status->count > 8){
			gapx = 7.0;
			gapy = 0.0;
			gapz = 8.0;
			widthord = 5;
			widthopp = 10;
			depth = 8.0;
			height = 22.0;
			particularOn = false;
		}else{
			gapx = 10.0;
			gapy = 0.0;
			gapz = 8.0;
			widthord = 10;
			widthopp = 10;
			depth = 8.0;
			height = 27.0;
			particularOn = false;
		}
	}else if (attackType == 116){			//マッハキックⅡ判定
		if (status->count > 8){
			gapx = 13.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 11;
			widthopp = 10;
			depth = 8.0;
			height = 21.0;
			particularOn = false;
		}else{
			gapx = 16.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 14;
			widthopp = 10;
			depth = 8.0;
			height = 25.0;
			particularOn = false;
		}
	}else if (attackType == 119){			//ドススペシャル判定
		if (status->takeType == 25){	//第２段階
			gapx = -12.0;
			gapy = 0.0;
			gapz = 8.0;
			widthord = 0;
			widthopp = 8;
			depth = 15.0;
			height = 20.0;
			particularOn = false;
		}else if (status->takeType == 26){	//第３段階
			gapx = 6.0;
			gapy = 0.0;
			gapz = 8.0;
			widthord = 8;
			widthopp = 6;
			depth = 15.0;
			height = 20.0;
			particularOn = false;
		}else if (status->takeType == 27){	//第４段階
			gapx = -8.0;
			gapy = 0.0;
			gapz = 8.0;
			widthord = 0;
			widthopp = 8;
			depth = 15.0;
			height = 20.0;
			particularOn = false;
		}else if (status->takeType == 28){	//第５段階
			gapx = -1.0;
			gapy = 0.0;
			gapz = 8.0;
			widthord = 2;
			widthopp = 8;
			depth = 15.0;
			height = 20.0;
			particularOn = false;
		}else if (status->takeType == 24){	//第１段階
			gapx = -14.0;
			gapy = 0.0;
			gapz = 8.0;
			widthord = -4;
			widthopp = 12;
			depth = 15.0;
			height = 20.0;
			particularOn = false;
		}
	}else if (attackType == 133){		//大車輪投げ判定
		if ((status->count <= 8 && status->count > 6) || (status->count <= 16 && status->count > 14)){
			gapx = -26.0;
			gapy = 0.0;
			gapz = 16.0;
			widthord = -17;
			widthopp = 7;
			depth = 8.0;
			height = 42.0;
			particularOn = false;
		}else if ((status->count <= 6 && status->count > 4) || (status->count <= 14 && status->count > 12)){
			gapx = 0.0;
			gapy = 0.0;
			gapz = 16.0;
			widthord = -9;
			widthopp = 15;
			depth = 8.0;
			height = 16.0;
			particularOn = false;
		}else if ((status->count <= 4 && status->count > 2) || (status->count <= 12 && status->count > 10)){
			gapx = -26.0;
			gapy = 0.0;
			gapz = -9.0;
			widthord = -19;
			widthopp = 9;
			depth = 8.0;
			height = 42.0;
			particularOn = false;
		}else{
			gapx = -35.0;
			gapy = 0.0;
			gapz = 16.0;
			widthord = -9;
			widthopp = 15;
			depth = 8.0;
			height = 16.0;
			particularOn = false;
		}
	}else if (attackType == 140){			//前田の飛び蹴り判定
		if (status->count <= 20 && status->count > 16){	//第２段階
			gapx = 5.0;
			gapy = 0.0;
			gapz = 2.0;
			widthord = 8;
			widthopp = 8;
			depth = 8.0;
			height = 22.0;
			particularOn = false;
		}else if (status->count <= 16 && status->count > 12){	//第３段階
			gapx = 2.0;
			gapy = 0.0;
			gapz = 10.0;
			widthord = 8;
			widthopp = 8;
			depth = 8.0;
			height = 22.0;
			particularOn = false;
		}else if (status->count <= 12 && status->count > 8){	//第４段階
			gapx = -9.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 8;
			widthopp = 8;
			depth = 8.0;
			height = 22.0;
			particularOn = false;
		}else if (status->count <= 8 && status->count > 4){	//第５段階
			gapx = 5.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 8;
			widthopp = 8;
			depth = 8.0;
			height = 22.0;
			particularOn = false;
		}else if (status->count <= 4 && status->count > 0){	//第６段階
			gapx = 9.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 9;
			widthopp = 8;
			depth = 8.0;
			height = 22.0;
			particularOn = false;
		}
	}else if (attackType == 141){			//ドスクラッシュ判定
		if (status->takeType == 50){	//第５段階
			gapx = 2.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 6;
			widthopp = 4;
			depth = 8.0;
			height = 22.0;
			particularOn = false;
		}else if (status->takeType == 51){	//第６段階
			gapx = -14.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = -6;
			widthopp = 16;
			depth = 8.0;
			height = 22.0;
			particularOn = false;
		}else if (status->takeType == 46){	//第１段階
			gapx = -20.0;
			gapy = 0.0;
			gapz = 18.0;
			widthord = -6;
			widthopp = 16;
			depth = 8.0;
			height = 22.0;
			particularOn = false;
		}else if (status->takeType == 47){	//第２段階
			gapx = -16.0;
			gapy = 0.0;
			gapz = 24.0;
			widthord = -2;
			widthopp = 10;
			depth = 8.0;
			height = 20.0;
			particularOn = false;
		}else if (status->takeType == 48){	//第３段階
			gapx = -12.0;
			gapy = 0.0;
			gapz = 18.0;
			widthord = -4;
			widthopp = 10;
			depth = 8.0;
			height = 20.0;
			particularOn = false;
		}else if (status->takeType == 49){	//第４段階
			gapx = 2.0;
			gapy = 0.0;
			gapz = 8.0;
			widthord = 6;
			widthopp = 4;
			depth = 8.0;
			height = 26.0;
			particularOn = false;
		}
	}else if (attackType == 152){			//ダブルラリアット判定
		if ((status->count <= 36 && status->count > 28) || (status->count <= 12 && status->count > 4)){	//背面
			gapx = 6.0;
			gapy = 0.0;
			gapz = 8.0;
			widthord = 14;
			widthopp = 20;
			depth = 8.0;
			height = 24.0;
			particularOn = false;
		}else if ((status->count <= 28 && status->count > 24) || (status->count <= 16 && status->count > 12) || status->count <= 4){	//横向き
			gapx = 8.0;
			gapy = 0.0;
			gapz = 8.0;
			widthord = 16;
			widthopp = 10;
			depth = 15.0;
			height = 24.0;
			particularOn = false;
		}else if (status->count <= 24 && status->count > 16){	//正面
			gapx = 12.0;
			gapy = 0.0;
			gapz = 8.0;
			widthord = 20;
			widthopp = 13;
			depth = 8.0;
			height = 24.0;
			particularOn = false;
		}
	}else if (attackType == 158){			//必殺ドリブル判定
		gapx = 12.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 14;
		widthopp = 10;
		depth = 8.0;
		height = 32.0;
		particularOn = false;
	}else if (attackType == 160){		//トルネードパンチ判定
		if (status->count > 30){
			gapx = 0.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 8;
			widthopp = 8;
			depth = 8.0;
			height = 32.0;
			particularOn = false;
		}else{
			gapx = 12.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 20;
			widthopp = 8;
			depth = 8.0;
			height = 40.0;
			particularOn = false;
		}
	}else if (attackType == -160){		//メリケントルネードパンチ判定
		if (status->count > 30){
			gapx = -5.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 3;
			widthopp = 8;
			depth = 8.0;
			height = 40.0;
			particularOn = false;
		}else{
			gapx = 7.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 15;
			widthopp = 8;
			depth = 8.0;
			height = 32.0;
			particularOn = false;
		}
	}else if (attackType == 170){			//回転アタック判定
		if (status->preserveCount % 16 == 0 || status->preserveCount % 16 == 15 || status->preserveCount % 16 == 14 || status->preserveCount % 16 == 13){
			if (attackNum == 0){
				gapx = 14.0;
				gapy = 0.0;
				gapz = 5.0;
				widthord = 10;
				widthopp = 0;
				depth = 8.0;
				height = 18.0;
				particularOn = false;
			}else if (attackNum == 1){
				gapx = -20.0;
				gapy = 0.0;
				gapz = 5.0;
				widthord = 0;
				widthopp = 10;
				depth = 8.0;
				height = 18.0;
				particularOn = false;
			}
		}else if (status->preserveCount % 16 == 12 || status->preserveCount % 16 == 11 || status->preserveCount % 16 == 10 || status->preserveCount % 16 == 9){
			if (attackNum == 0){
				gapx = 13.0;
				gapy = 0.0;
				gapz = 12.0;
				widthord = 12;
				widthopp = 0;
				depth = 8.0;
				height = 18.0;
				particularOn = false;
			}else if (attackNum == 1){
				gapx = -18.0;
				gapy = 0.0;
				gapz = -2.0;
				widthord = 0;
				widthopp = 12;
				depth = 8.0;
				height = 18.0;
				particularOn = false;
			}
		}else if (status->preserveCount % 16 == 8 || status->preserveCount % 16 == 7 || status->preserveCount % 16 == 6 || status->preserveCount % 16 == 5){
			if (attackNum == 0){
				gapx = 9.0;
				gapy = 0.0;
				gapz = 30.0;
				widthord = 0;
				widthopp = 18;
				depth = 8.0;
				height = 10.0;
				particularOn = false;
			}else if (attackNum == 1){
				gapx = -7.0;
				gapy = 0.0;
				gapz = -8.0;
				widthord = 18;
				widthopp = 0;
				depth = 8.0;
				height = 10.0;
				particularOn = false;
			}
		}else if (status->preserveCount % 16 == 4 || status->preserveCount % 16 == 3 || status->preserveCount % 16 == 2 || status->preserveCount % 16 == 1){
			if (attackNum == 0){
				gapx = -6.0;
				gapy = 0.0;
				gapz = 28.0;
				widthord = 0;
				widthopp = 18;
				depth = 8.0;
				height = 11.0;
				particularOn = false;
			}else if (attackNum == 1){
				gapx = 7.0;
				gapy = 0.0;
				gapz = -7.0;
				widthord = 18;
				widthopp = 0;
				depth = 8.0;
				height = 11.0;
				particularOn = false;
			}
		}
	}else if (hitType == 46){		//ぶよぶよシュート投げられ判定
		if (status->count > 4){
			if (weaponType == 1){		//人
				gapx = 0.0;
				gapy = 0.0;
				gapz = 0.0;
				widthord = 9;
				widthopp = 8;
				depth = 8.0;
				height = 32.0;
			}else if (weaponType == 2){	//戸板
				gapx = 0.0;
				gapy = 0.0;
				gapz = -8.0;
				widthord = 12;
				widthopp = 12;
				depth = 8.0;
				height = 16.0;
			}else if (weaponType == 3){	//桶
				gapx = 0.0;
				gapy = 0.0;
				gapz = 0.0;
				widthord = 8;
				widthopp = 8;
				depth = 8.0;
				height = 20.0;
			}else if (weaponType == 4){	//切り株
				gapx = 0.0;
				gapy = 0.0;
				gapz = -4.0;
				widthord = 8;
				widthopp = 8;
				depth = 8.0;
				height = 16.0;
			}else if (weaponType == 5){	//岩
				gapx = 0.0;
				gapy = 0.0;
				gapz = 0.0;
				widthord = 8;
				widthopp = 8;
				depth = 8.0;
				height = 20.0;
			}else if (weaponType == 6){	//大八車
				gapx = 0.0;
				gapy = 0.0;
				gapz = 0.0;
				widthord = 12;
				widthopp = 12;
				depth = 8.0;
				height = 18.0;
			}else if (weaponType == 11){	//石ころ
				gapx = 0.0;
				gapy = 0.0;
				gapz = -4.0;
				widthord = 0;
				widthopp = 8;
				depth = 8.0;
				height = 12.0;
			}else if (weaponType == 12){	//長ドス
				gapx = 0.0;
				gapy = 0.0;
				gapz = -8.0;
				widthord = 0;
				widthopp = 12;
				depth = 8.0;
				height = 20.0;
			}else if (weaponType == 13){	//竹やり
				gapx = 0.0;
				gapy = 0.0;
				gapz = -10.0;
				widthord = 0;
				widthopp = 16;
				depth = 8.0;
				height = 28.0;
			}else if (weaponType == 14){	//寸鉄
				gapx = 0.0;
				gapy = 0.0;
				gapz = -4.0;
				widthord = 0;
				widthopp = 8;
				depth = 8.0;
				height = 12.0;
			}else if (weaponType == 15){	//分銅鎖
				gapx = 0.0;
				gapy = 0.0;
				gapz = -10.0;
				widthord = 0;
				widthopp = 16;
				depth = 8.0;
				height = 24.0;
			}else if (weaponType == 16){	//焙烙玉
				gapx = 0.0;
				gapy = 0.0;
				gapz = -4.0;
				widthord = 0;
				widthopp = 8;
				depth = 8.0;
				height = 12.0;
			}else if (weaponType == 17){	//花火
				gapx = 0.0;
				gapy = 0.0;
				gapz = -4.0;
				widthord = 0;
				widthopp = 8;
				depth = 8.0;
				height = 12.0;
			}
			particularOn = false;
		}else{		//小型化
			gapx = 0.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 0;
			widthopp = 12;
			depth = 15.0;
			height = 12.0;
			particularOn = false;
		}
	}else if (attackType == 188){			//回転突き判定
		if (status->count > 0){
			gapx = 3.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 12;
			widthopp = 12;
			depth = 8.0;
			height = 24.0;
			particularOn = false;
		}else{
			gapx = 2.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 8;
			widthopp = 6;
			depth = 8.0;
			height = 22.0;
			particularOn = false;
		}
	}else if (hitType == 30){			//爆発判定
		if (status->count > 10){
			gapx = 12.0;
			gapy = 0.0;
			gapz = -12.0;
			widthord = 16;
			widthopp = 16;
			depth = 15.0;
			height = 32.0;
			particularOn = false;
		}else if (status->count > 8){
			gapx = 20.0;
			gapy = 0.0;
			gapz = -20.0;
			widthord = 24;
			widthopp = 24;
			depth = 23.0;
			height = 48.0;
			particularOn = false;
		}else{
			if (!status->bomberOnGet){
				gapx = 28.0;
				gapy = 0.0;
				gapz = -28.0;
				widthord = 32;
				widthopp = 32;
				depth = 30.0;
				height = 64.0;
			}else{
				gapx = 44.0;
				gapy = 0.0;
				gapz = -44.0;
				widthord = 48;
				widthopp = 48;
				depth = 45.0;
				height = 96.0;
			}
			particularOn = false;
		}
	}else if (attackType == 201){		//忍打判定
		gapx = 22.0;
		gapy = 0.0;
		gapz = 0.0;
		widthord = 76;
		widthopp = 2;
		depth = 8.0;
		height = 22.0;
		particularOn = false;
	}else if (hitType == 74 || hitType == 83){		//ばく転首投げ投げられ判定
		if (status->count > 0){
			gapx = 0.0;
			gapy = 0.0;
			gapz = 0.0;
			widthord = 17;
			widthopp = 0;
			depth = 8.0;
			height = 32.0;
		}else{
			gapx = 9.0;
			gapy = 0.0;
			gapz = -1.0;
			widthord = 25;
			widthopp = 9;
			depth = 8.0;
			height = 18.0;
			particularOn = false;
		}
	}
}


//====================================================================
//			WeaponStatus クラスの実装
//====================================================================
WeaponStatus::WeaponStatus(
		int weaponType,			//投げられ
		int takeWeaponType		//叩き
	)
{
	if (takeWeaponType == 1){			//人叩き
		weaponwPower = 1.5;
		weapontPower = 1.5;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 26;
		depth = 0;
		height = 0;
	}else if (takeWeaponType == 2){			//戸板
		weaponwPower = 1.2;
		weapontPower = 1.2;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 2.0;
		width = 19.0;
		depth = 0;
		height = -8;
	}else if (weaponType == 2){			//戸板
		weaponwPower = 1.2;
		weapontPower = 1.2;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 0;
		depth = 0;
		height = -4;
	}else if (takeWeaponType == 3){			//桶
		weaponwPower = 1.2;
		weapontPower = 1.2;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 5.0;
		width = 11.0;
		depth = 0;
		height = -6;
	}else if (weaponType == 3){			//桶
		weaponwPower = 1.2;
		weapontPower = 1.2;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 0;
		depth = 0;
		height = -4;
	}else if (takeWeaponType == 4){			//切り株
		weaponwPower = 1.5;
		weapontPower = 1.5;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 5.0;
		width = 11.0;
		depth = 0;
		height = -6;
	}else if (weaponType == 4){			//切り株
		weaponwPower = 1.5;
		weapontPower = 1.5;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 0;
		depth = 0;
		height = -4;
	}else if (takeWeaponType == 5){			//岩
		weaponwPower = 1.8;
		weapontPower = 1.8;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 5.0;
		width = 11.0;
		depth = 0;
		height = -6;
	}else if (weaponType == 5){			//岩
		weaponwPower = 1.8;
		weapontPower = 1.8;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 0;
		depth = 0;
		height = -4;
	}else if (takeWeaponType == 6){			//大八車
		weaponwPower = 1.5;
		weapontPower = 1.5;
		gapx = 6.0;
		gapy = 0.0;
		gapz = -1.0;
		width = 16.0;
		depth = 0;
		height = -10;
	}else if (weaponType == 6){			//大八車
		weaponwPower = 1.5;
		weapontPower = 1.5;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 0;
		depth = 0;
		height = -4;
	}else if (takeWeaponType == 11){		//石ころ
		weaponwPower = 1.1;
		weapontPower = 1.1;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 5;
		depth = 0;
		height = 0;
	}else if (weaponType == 11){			//石ころ
		weaponwPower = 1.1;
		weapontPower = 1.1;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 0;
		depth = 0;
		height = -4;
	}else if (takeWeaponType == 12){		//長ドス
		weaponwPower = 1.4;
		weapontPower = 1.4;
		gapx = 2.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 12;
		depth = 0;
		height = 0;
	}else if (weaponType == 12){			//長ドス
		weaponwPower = 1.4;
		weapontPower = 1.4;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 0;
		depth = 0;
		height = -4;
	}else if (takeWeaponType == 13){		//竹やり
		weaponwPower = 1.3;
		weapontPower = 1.3;
		gapx = 2.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 17;
		depth = 0;
		height = 0;
	}else if (weaponType == 13){			//竹やり
		weaponwPower = 1.3;
		weapontPower = 1.3;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 0;
		depth = 0;
		height = -4;
	}else if (takeWeaponType == 14){		//寸鉄
		weaponwPower = 1.7;
		weapontPower = 1.7;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 5;
		depth = 0;
		height = 0;
	}else if (weaponType == 14){			//寸鉄
		weaponwPower = 1.6;
		weapontPower = 1.6;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 0;
		depth = 0;
		height = -4;
	}else if (takeWeaponType == 15){		//分銅鎖
		weaponwPower = 1.4;
		weapontPower = 1.4;
		gapx = 2.0;
		gapy = 0.0;
		gapz = -7.0;
		width = 17;
		depth = 0;
		height = 0;
	}else if (weaponType == 15){			//分銅鎖
		weaponwPower = 1.3;
		weapontPower = 1.3;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 0;
		depth = 0;
		height = -4;
	}else if (takeWeaponType == 16){		//焙烙玉
		weaponwPower = 1.8;
		weapontPower = 1.8;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 7;
		depth = 0;
		height = 0;
	}else if (weaponType == 16){			//焙烙玉
		weaponwPower = 1.8;
		weapontPower = 1.8;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 0;
		depth = 0;
		height = -4;
	}else if (takeWeaponType == 17){		//花火
		weaponwPower = 1.4;
		weapontPower = 1.4;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 7;
		depth = 0;
		height = 0;
	}else if (weaponType == 17){			//花火
		weaponwPower = 1.6;
		weapontPower = 1.6;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 0;
		depth = 0;
		height = -4;
	}else if (weaponType == 1){			//人投げ
		weaponwPower = 1.5;
		weapontPower = 1.5;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 0;
		depth = 0;
		height = 0;
	}else{
		weaponwPower = 1.0;
		weapontPower = 1.0;
		gapx = 0.0;
		gapy = 0.0;
		gapz = 0.0;
		width = 0;
		depth = 0;
		height = 0;
	}
}

//====================================================================
//			ItemList クラスの実装
//====================================================================
ItemList::ItemList(		//アイテム性質
	)
{
	string str;
	itemName.resize(500);
	itemEfficacy.resize(500);
	itemPrice.resize(500);
	itemProperty.resize(500);
	itemNarration.resize(500);
	//0
	itemName[0] = "うどん";
	itemEfficacy[0] = 11;
	itemPrice[0] = 10;
	itemProperty[0] = 0;
	str = itemName[0];
	str.append("を　たべた");
	itemNarration[0] = str;

	//1
	itemName[1] = "そば";
	itemEfficacy[1] = 11;
	itemPrice[1] = 10;
	itemProperty[1] = 0;
	str = itemName[1];
	str.append("を　たべた");
	itemNarration[1] = str;

	//2
	itemName[2] = "いも";
	itemEfficacy[2] = 11;
	itemPrice[2] = 20;
	itemProperty[2] = 0;
	str = itemName[2];
	str.append("を　たべた");
	itemNarration[2] = str;

	//3
	itemName[3] = "てんぷら";
	itemEfficacy[3] = 11;
	itemPrice[3] = 100;
	itemProperty[3] = 0;
	str = itemName[3];
	str.append("を　たべた");
	itemNarration[3] = str;

	//4
	itemName[4] = "めし";
	itemEfficacy[4] = 11;
	itemPrice[4] = 8;
	itemProperty[4] = 0;
	str = itemName[4];
	str.append("を　たべた");
	itemNarration[4] = str;

	//5
	itemName[5] = "しる";
	itemEfficacy[5] = 11;
	itemPrice[5] = 12;
	itemProperty[5] = 0;
	str = itemName[5];
	str.append("を　のんだ");
	itemNarration[5] = str;

	//6
	itemName[6] = "つけもの";
	itemEfficacy[6] = 11;
	itemPrice[6] = 3;
	itemProperty[6] = 0;
	str = itemName[6];
	str.append("を　たべた");
	itemNarration[6] = str;

	//7
	itemName[7] = "さかな";
	itemEfficacy[7] = 11;
	itemPrice[7] = 50;
	itemProperty[7] = 0;
	str = itemName[7];
	str.append("を　たべた");
	itemNarration[7] = str;

	//8
	itemName[8] = "すし";
	itemEfficacy[8] = 11;
	itemPrice[8] = 250;
	itemProperty[8] = 1;
	str = itemName[8];
	str.append("を　たべた");
	itemNarration[8] = str;

	//9
	itemName[9] = "だんご";
	itemEfficacy[9] = 11;
	itemPrice[9] = 15;
	itemProperty[9] = 1;
	str = itemName[9];
	str.append("を　たべた");
	itemNarration[9] = str;

	//10
	itemName[10] = "にぎりめし";
	itemEfficacy[10] = 11;
	itemPrice[10] = 30;
	itemProperty[10] = 1;
	str = itemName[10];
	str.append("を　たべた");
	itemNarration[10] = str;

	//11
	itemName[11] = "まんじゅう";
	itemEfficacy[11] = 11;
	itemPrice[11] = 80;
	itemProperty[11] = 1;
	str = itemName[11];
	str.append("を　たべた");
	itemNarration[11] = str;

	//12
	itemName[12] = "とまる";
	itemEfficacy[12] = 12;
	itemPrice[12] = 0;
	itemProperty[12] = 0;
	str = "は　ねたっ！";
	itemNarration[12] = str;

	//13
	itemName[13] = "ぬりぐすり";
	itemEfficacy[13] = 10;
	itemPrice[13] = 5;
	itemProperty[13] = 1;
	str = itemName[13];
	str.append("を　つかった");
	itemNarration[13] = str;

	//14
	itemName[14] = "はりぐすり";
	itemEfficacy[14] = 10;
	itemPrice[14] = 15;
	itemProperty[14] = 1;
	str = itemName[14];
	str.append("を　つかった");
	itemNarration[14] = str;

	//15
	itemName[15] = "のみぐすり";
	itemEfficacy[15] = 10;
	itemPrice[15] = 30;
	itemProperty[15] = 1;
	str = itemName[15];
	str.append("を　のんだ");
	itemNarration[15] = str;

	//16
	itemName[16] = "とやまのくすり";
	itemEfficacy[16] = 10;
	itemPrice[16] = 75;
	itemProperty[16] = 1;
	str = itemName[16];
	str.append("を　つかった");
	itemNarration[16] = str;

	//17
	itemName[17] = "こーらいにんじん";
	itemEfficacy[17] = 10;
	itemPrice[17] = 125;
	itemProperty[17] = 1;
	str = itemName[17];
	str.append("を　つかった");
	itemNarration[17] = str;

	//18
	itemName[18] = "ふしぎなくすり";
	itemEfficacy[18] = 13;
	itemPrice[18] = 50;
	itemProperty[18] = 1;
	str = itemName[18];
	str.append("を　つかった");
	itemNarration[18] = str;

	//19
	itemName[19] = "しあつ";
	itemEfficacy[19] = 10;
	itemPrice[19] = 5;
	itemProperty[19] = 0;
	str = itemName[19];
	str.append("を　してもらった");
	itemNarration[19] = str;

	//20
	itemName[20] = "はり";
	itemEfficacy[20] = 10;
	itemPrice[20] = 10;
	itemProperty[20] = 0;
	str = itemName[20];
	str.append("を　うってもらった");
	itemNarration[20] = str;

	//21
	itemName[21] = "やいと";
	itemEfficacy[21] = 10;
	itemPrice[21] = 20;
	itemProperty[21] = 0;
	str = itemName[21];
	str.append("を　してもらった");
	itemNarration[21] = str;

	//22
	itemName[22] = "とうじ";
	itemEfficacy[22] = 10;
	itemPrice[22] = 40;
	itemProperty[22] = 0;
	str = itemName[22];
	str.append("を　した");
	itemNarration[22] = str;

	//23
	itemName[23] = "もち";
	itemEfficacy[23] = 11;
	itemPrice[23] = 20;
	itemProperty[23] = 1;
	str = itemName[23];
	str.append("を　たべた");
	itemNarration[23] = str;

	//24
	itemName[24] = "かすてら";
	itemEfficacy[24] = 11;
	itemPrice[24] = 120;
	itemProperty[24] = 1;
	str = itemName[24];
	str.append("を　たべた");
	itemNarration[24] = str;

	//25
	itemName[25] = "するめ";
	itemEfficacy[25] = 11;
	itemPrice[25] = 35;
	itemProperty[25] = 1;
	str = itemName[25];
	str.append("を　たべた");
	itemNarration[25] = str;

	//26
	itemName[26] = "こんぶ";
	itemEfficacy[26] = 11;
	itemPrice[26] = 45;
	itemProperty[26] = 1;
	str = itemName[26];
	str.append("を　たべた");
	itemNarration[26] = str;

	//27
	itemName[27] = "くり";
	itemEfficacy[27] = 11;
	itemPrice[27] = 70;
	itemProperty[27] = 1;
	str = itemName[27];
	str.append("を　たべた");
	itemNarration[27] = str;

	//28
	itemName[28] = "あわび";
	itemEfficacy[28] = 11;
	itemPrice[28] = 200;
	itemProperty[28] = 1;
	str = itemName[28];
	str.append("を　たべた");
	itemNarration[28] = str;

	//29
	itemName[29] = "なおりんなんこう";
	itemEfficacy[29] = 14;
	itemPrice[29] = 50;
	itemProperty[29] = 1;
	str = itemName[29];
	str.append("を　つかった");
	itemNarration[29] = str;

	//30
	itemName[30] = "みなげんき";
	itemEfficacy[30] = 15;
	itemPrice[30] = 80;
	itemProperty[30] = 1;
	str = itemName[30];
	str.append("を　つかった");
	itemNarration[30] = str;

	//31
	itemName[31] = "ぎんぎんぜっと";
	itemEfficacy[31] = 14;
	itemPrice[31] = 100;
	itemProperty[31] = 1;
	str = itemName[31];
	str.append("を　つかった");
	itemNarration[31] = str;

	//32
	itemName[32] = "すっぽんぱわー";
	itemEfficacy[32] = 14;
	itemPrice[32] = 200;
	itemProperty[32] = 1;
	str = itemName[32];
	str.append("を　つかった");
	itemNarration[32] = str;

	//33
	itemName[33] = "さらうどん";
	itemEfficacy[33] = 11;
	itemPrice[33] = 30;
	itemProperty[33] = 0;
	str = itemName[33];
	str.append("を　たべた");
	itemNarration[33] = str;

	//34
	itemName[34] = "おらんだくすり";
	itemEfficacy[34] = 10;
	itemPrice[34] = 100;
	itemProperty[34] = 1;
	str = itemName[34];
	str.append("を　つかった");
	itemNarration[34] = str;

	//50
	itemName[50] = "もめんのてっこう";
	itemEfficacy[50] = 0;
	itemPrice[50] = 150;
	itemProperty[50] = 1;
	str = itemName[50];
	str.append("を　つかった");
	itemNarration[50] = str;

	//51
	itemName[51] = "もめんのきゃはん";
	itemEfficacy[51] = 1;
	itemPrice[51] = 150;
	itemProperty[51] = 1;
	str = itemName[51];
	str.append("を　つかった");
	itemNarration[51] = str;

	//52
	itemName[52] = "ながいたすき";
	itemEfficacy[52] = 2;
	itemPrice[52] = 150;
	itemProperty[52] = 1;
	str = itemName[52];
	str.append("を　つかった");
	itemNarration[52] = str;

	//53
	itemName[53] = "えっちうふんどし";
	itemEfficacy[53] = 3;
	itemPrice[53] = 150;
	itemProperty[53] = 1;
	str = itemName[53];
	str.append("を　つかった");
	itemNarration[53] = str;

	//54
	itemName[54] = "はばひろせった";
	itemEfficacy[54] = 4;
	itemPrice[54] = 150;
	itemProperty[54] = 1;
	str = itemName[54];
	str.append("を　つかった");
	itemNarration[54] = str;

	//55
	itemName[55] = "あつでのたび";
	itemEfficacy[55] = 5;
	itemPrice[55] = 150;
	itemProperty[55] = 1;
	str = itemName[55];
	str.append("を　つかった");
	itemNarration[55] = str;

	//56
	itemName[56] = "ふつうのおまもり";
	itemEfficacy[56] = 6;
	itemPrice[56] = 150;
	itemProperty[56] = 1;
	str = itemName[56];
	str.append("を　つかった");
	itemNarration[56] = str;

	//57
	itemName[57] = "しろいさらし";
	itemEfficacy[57] = 7;
	itemPrice[57] = 150;
	itemProperty[57] = 1;
	str = itemName[57];
	str.append("を　つかった");
	itemNarration[57] = str;

	//58
	itemName[58] = "ひのまるはちまき";
	itemEfficacy[58] = 8;
	itemPrice[58] = 150;
	itemProperty[58] = 1;
	str = itemName[58];
	str.append("を　つかった");
	itemNarration[58] = str;

	//59
	itemName[59] = "たかいきもの";
	itemEfficacy[59] = 9;
	itemPrice[59] = 150;
	itemProperty[59] = 1;
	str = itemName[59];
	str.append("を　つかった");
	itemNarration[59] = str;

	//60
	itemName[60] = "きぬのてっこう";
	itemEfficacy[60] = 0;
	itemPrice[60] = 500;
	itemProperty[60] = 1;
	str = itemName[60];
	str.append("を　つかった");
	itemNarration[60] = str;

	//61
	itemName[61] = "きぬのきゃはん";
	itemEfficacy[61] = 1;
	itemPrice[61] = 500;
	itemProperty[61] = 1;
	str = itemName[61];
	str.append("を　つかった");
	itemNarration[61] = str;

	//62
	itemName[62] = "ふといたすき";
	itemEfficacy[62] = 2;
	itemPrice[62] = 500;
	itemProperty[62] = 1;
	str = itemName[62];
	str.append("を　つかった");
	itemNarration[62] = str;

	//63
	itemName[63] = "ごしゃくふんどし";
	itemEfficacy[63] = 3;
	itemPrice[63] = 500;
	itemProperty[63] = 1;
	str = itemName[63];
	str.append("を　つかった");
	itemNarration[63] = str;

	//64
	itemName[64] = "じぇっとせった";
	itemEfficacy[64] = 4;
	itemPrice[64] = 500;
	itemProperty[64] = 1;
	str = itemName[64];
	str.append("を　つかった");
	itemNarration[64] = str;

	//65
	itemName[65] = "そふとなたび";
	itemEfficacy[65] = 5;
	itemPrice[65] = 500;
	itemProperty[65] = 1;
	str = itemName[65];
	str.append("を　つかった");
	itemNarration[65] = str;

	//66
	itemName[66] = "なりたのおまもり";
	itemEfficacy[66] = 6;
	itemPrice[66] = 500;
	itemProperty[66] = 1;
	str = itemName[66];
	str.append("を　つかった");
	itemNarration[66] = str;

	//67
	itemName[67] = "うーるのさらし";
	itemEfficacy[67] = 7;
	itemPrice[67] = 500;
	itemProperty[67] = 1;
	str = itemName[67];
	str.append("を　つかった");
	itemNarration[67] = str;

	//68
	itemName[68] = "ねじりはちまき";
	itemEfficacy[68] = 8;
	itemPrice[68] = 500;
	itemProperty[68] = 1;
	str = itemName[68];
	str.append("を　つかった");
	itemNarration[68] = str;

	//69
	itemName[69] = "つむぎのきもの";
	itemEfficacy[69] = 9;
	itemPrice[69] = 500;
	itemProperty[69] = 1;
	str = itemName[69];
	str.append("を　つかった");
	itemNarration[69] = str;

	//70
	itemName[70] = "すのーせった";
	itemEfficacy[70] = 50;
	itemPrice[70] = 700;
	itemProperty[70] = 1;
	str = itemName[70];
	str.append("を　つかった");
	itemNarration[70] = str;

	//71
	itemName[71] = "すぱいくせった";
	itemEfficacy[71] = 51;
	itemPrice[71] = 700;
	itemProperty[71] = 1;
	str = itemName[71];
	str.append("を　つかった");
	itemNarration[71] = str;

	//72
	itemName[72] = "らくだのきゃはん";
	itemEfficacy[72] = 52;
	itemPrice[72] = 700;
	itemProperty[72] = 1;
	str = itemName[72];
	str.append("を　つかった");
	itemNarration[72] = str;

	//73
	itemName[73] = "かっぱのきゃはん";
	itemEfficacy[73] = 53;
	itemPrice[73] = 1000;
	itemProperty[73] = 1;
	str = itemName[73];
	str.append("を　つかった");
	itemNarration[73] = str;

	//74
	itemName[74] = "すけすけのたび";
	itemEfficacy[74] = 54;
	itemPrice[74] = 800;
	itemProperty[74] = 1;
	str = itemName[74];
	str.append("を　つかった");
	itemNarration[74] = str;

	//75
	itemName[75] = "まほうのきもの";
	itemEfficacy[75] = 55;
	itemPrice[75] = 2000;
	itemProperty[75] = 1;
	str = itemName[75];
	str.append("を　つかった");
	itemNarration[75] = str;

	//76
	itemName[76] = "さんきちおまもり";
	itemEfficacy[76] = 56;
	itemPrice[76] = 0;
	itemProperty[76] = 1;
	str = itemName[76];
	str.append("を　つかった");
	itemNarration[76] = str;

	//77
	itemName[77] = "めりけんてっこう";
	itemEfficacy[77] = 57;
	itemPrice[77] = 1000;
	itemProperty[77] = 1;
	str = itemName[77];
	str.append("を　つかった");
	itemNarration[77] = str;

	//78
	itemName[78] = "くっつきたすき";
	itemEfficacy[78] = 58;
	itemPrice[78] = 1000;
	itemProperty[78] = 1;
	str = itemName[78];
	str.append("を　つかった");
	itemNarration[78] = str;

	//79
	itemName[79] = "やわらふんどし";
	itemEfficacy[79] = 59;
	itemPrice[79] = 1200;
	itemProperty[79] = 1;
	str = itemName[79];
	str.append("を　つかった");
	itemNarration[79] = str;

	//80
	itemName[80] = "くーらーさらし";
	itemEfficacy[80] = 60;
	itemPrice[80] = 1000;
	itemProperty[80] = 1;
	str = itemName[80];
	str.append("を　つかった");
	itemNarration[80] = str;

	//81
	itemName[81] = "どれいんはちまき";
	itemEfficacy[81] = 61;
	itemPrice[81] = 2000;
	itemProperty[81] = 1;
	str = itemName[81];
	str.append("を　つかった");
	itemNarration[81] = str;

	//82
	itemName[82] = "とげとげさらし";
	itemEfficacy[82] = 62;
	itemPrice[82] = 800;
	itemProperty[82] = 1;
	str = itemName[82];
	str.append("を　つかった");
	itemNarration[82] = str;

	//83
	itemName[83] = "かいしんたすき";
	itemEfficacy[83] = 63;
	itemPrice[83] = 1200;
	itemProperty[83] = 1;
	str = itemName[83];
	str.append("を　つかった");
	itemNarration[83] = str;

	//84
	itemName[84] = "かんふーきゃはん";
	itemEfficacy[84] = 64;
	itemPrice[84] = 1000;
	itemProperty[84] = 1;
	str = itemName[84];
	str.append("を　つかった");
	itemNarration[84] = str;

	//85
	itemName[85] = "しびれふんどし";
	itemEfficacy[85] = 65;
	itemPrice[85] = 700;
	itemProperty[85] = 1;
	str = itemName[85];
	str.append("を　つかった");
	itemNarration[85] = str;

	//86
	itemName[86] = "てんぐのたび";
	itemEfficacy[86] = 66;
	itemPrice[86] = 700;
	itemProperty[86] = 1;
	str = itemName[86];
	str.append("を　つかった");
	itemNarration[86] = str;

	//87
	itemName[87] = "まじんのてっこう";
	itemEfficacy[87] = 67;
	itemPrice[87] = 1000;
	itemProperty[87] = 1;
	str = itemName[87];
	str.append("を　つかった");
	itemNarration[87] = str;

	//88
	itemName[88] = "めがみのおまもり";
	itemEfficacy[88] = 68;
	itemPrice[88] = 1500;
	itemProperty[88] = 1;
	str = itemName[88];
	str.append("を　つかった");
	itemNarration[88] = str;

	//89
	itemName[89] = "かじばはちまき";
	itemEfficacy[89] = 69;
	itemPrice[89] = 1000;
	itemProperty[89] = 1;
	str = itemName[89];
	str.append("を　つかった");
	itemNarration[89] = str;

	//90
	itemName[90] = "ころびのきもの";
	itemEfficacy[90] = 70;
	itemPrice[90] = 200;
	itemProperty[90] = 1;
	str = itemName[90];
	str.append("を　つかった");
	itemNarration[90] = str;

	//91
	itemName[91] = "ぬめぬめせった";
	itemEfficacy[91] = 71;
	itemPrice[91] = 400;
	itemProperty[91] = 1;
	str = itemName[91];
	str.append("を　つかった");
	itemNarration[91] = str;

	//92
	itemName[92] = "えるぼーせった";
	itemEfficacy[92] = 72;
	itemPrice[92] = 1500;
	itemProperty[92] = 1;
	str = itemName[92];
	str.append("を　つかった");
	itemNarration[92] = str;

	//93
	itemName[93] = "うっかりたすき";
	itemEfficacy[93] = 73;
	itemPrice[93] = 250;
	itemProperty[93] = 1;
	str = itemName[93];
	str.append("を　つかった");
	itemNarration[93] = str;

	//94
	itemName[94] = "てつのきゃはん";
	itemEfficacy[94] = 74;
	itemPrice[94] = 300;
	itemProperty[94] = 1;
	str = itemName[94];
	str.append("を　つかった");
	itemNarration[94] = str;

	//95
	itemName[95] = "まんぷくさらし";
	itemEfficacy[95] = 75;
	itemPrice[95] = 1800;
	itemProperty[95] = 1;
	str = itemName[95];
	str.append("を　つかった");
	itemNarration[95] = str;

	//96
	itemName[96] = "ぶっとびふんどし";
	itemEfficacy[96] = 76;
	itemPrice[96] = 900;
	itemProperty[96] = 1;
	str = itemName[96];
	str.append("を　つかった");
	itemNarration[96] = str;

	//97
	itemName[97] = "ぼまーふんどし";
	itemEfficacy[97] = 77;
	itemPrice[97] = 1500;
	itemProperty[97] = 1;
	str = itemName[97];
	str.append("を　つかった");
	itemNarration[97] = str;

	//98
	itemName[98] = "げきりんはちまき";
	itemEfficacy[98] = 78;
	itemPrice[98] = 500;
	itemProperty[98] = 1;
	str = itemName[98];
	str.append("を　つかった");
	itemNarration[98] = str;

	//99
	itemName[99] = "はんてんさらし";
	itemEfficacy[99] = 79;
	itemPrice[99] = 600;
	itemProperty[99] = 1;
	str = itemName[99];
	str.append("を　つかった");
	itemNarration[99] = str;

	//100
	itemName[100] = "よろよろのたび";
	itemEfficacy[100] = 80;
	itemPrice[100] = 200;
	itemProperty[100] = 1;
	str = itemName[100];
	str.append("を　つかった");
	itemNarration[100] = str;

	//101
	itemName[101] = "けずりおまもり";
	itemEfficacy[101] = 81;
	itemPrice[101] = 1200;
	itemProperty[101] = 1;
	str = itemName[101];
	str.append("を　つかった");
	itemNarration[101] = str;

	//102
	itemName[102] = "ふんわりきもの";
	itemEfficacy[102] = 82;
	itemPrice[102] = 1000;
	itemProperty[102] = 1;
	str = itemName[102];
	str.append("を　つかった");
	itemNarration[102] = str;

	//103
	itemName[103] = "がまんてっこう";
	itemEfficacy[103] = 83;
	itemPrice[103] = 1100;
	itemProperty[103] = 1;
	str = itemName[103];
	str.append("を　つかった");
	itemNarration[103] = str;

	//104
	itemName[104] = "ざんてつたすき";
	itemEfficacy[104] = 84;
	itemPrice[104] = 2000;
	itemProperty[104] = 1;
	str = itemName[104];
	str.append("を　つかった");
	itemNarration[104] = str;

	//105
	itemName[105] = "ひけしのきもの";
	itemEfficacy[105] = 85;
	itemPrice[105] = 900;
	itemProperty[105] = 1;
	str = itemName[105];
	str.append("を　つかった");
	itemNarration[105] = str;

	//106
	itemName[106] = "めどぅさおまもり";
	itemEfficacy[106] = 86;
	itemPrice[106] = 600;
	itemProperty[106] = 1;
	str = itemName[106];
	str.append("を　つかった");
	itemNarration[106] = str;

	//107
	itemName[107] = "ぞうぜいてっこう";
	itemEfficacy[107] = 87;
	itemPrice[107] = 250;
	itemProperty[107] = 1;
	str = itemName[107];
	str.append("を　つかった");
	itemNarration[107] = str;

	//108
	itemName[108] = "もうどくのたび";
	itemEfficacy[108] = 88;
	itemPrice[108] = 2000;
	itemProperty[108] = 1;
	str = itemName[108];
	str.append("を　つかった");
	itemNarration[108] = str;

	//109
	itemName[109] = "とりけしはちまき";
	itemEfficacy[109] = 89;
	itemPrice[109] = 2500;
	itemProperty[109] = 1;
	str = itemName[109];
	str.append("を　つかった");
	itemNarration[109] = str;

	//150
	itemName[150] = "ＵＰが２ばい";
	itemEfficacy[150] = 100;
	itemPrice[150] = 2000;
	itemProperty[150] = 1;
	str = itemName[150];
	str.append("を　つかった");
	itemNarration[150] = str;

	//151
	itemName[151] = "こうかが２ばい";
	itemEfficacy[151] = 101;
	itemPrice[151] = 5000;
	itemProperty[151] = 1;
	str = itemName[151];
	str.append("を　つかった");
	itemNarration[151] = str;

	//152
	itemName[152] = "たつじんめがね";
	itemEfficacy[152] = 102;
	itemPrice[152] = 3000;
	itemProperty[152] = 1;
	str = itemName[152];
	str.append("を　つかった");
	itemNarration[152] = str;

	//153
	itemName[153] = "やまだのまきもの";
	itemEfficacy[153] = 103;
	itemPrice[153] = 0;
	itemProperty[153] = 1;
	str = itemName[153];
	str.append("を　つかった");
	itemNarration[153] = str;

	//154
	itemName[154] = "おかねが２ばい";
	itemEfficacy[154] = 104;
	itemPrice[154] = 3000;
	itemProperty[154] = 1;
	str = itemName[154];
	str.append("を　つかった");
	itemNarration[154] = str;

/*	//155
	itemName[155] = "かくとうのかた";
	itemEfficacy[155] = 105;
	itemPrice[155] = 1200;
	itemProperty[155] = 1;
	str = itemName[155];
	str.append("を　つかった");
	itemNarration[155] = str;

	//156
	itemName[156] = "まーしゃるのかた";
	itemEfficacy[156] = 106;
	itemPrice[156] = 1200;
	itemProperty[156] = 1;
	str = itemName[156];
	str.append("を　つかった");
	itemNarration[156] = str;

	//157
	itemName[157] = "かんふーのかた";
	itemEfficacy[157] = 107;
	itemPrice[157] = 1200;
	itemProperty[157] = 1;
	str = itemName[157];
	str.append("を　つかった");
	itemNarration[157] = str;

	//158
	itemName[158] = "じゅうどうのかた";
	itemEfficacy[158] = 108;
	itemPrice[158] = 1200;
	itemProperty[158] = 1;
	str = itemName[158];
	str.append("を　つかった");
	itemNarration[158] = str;
*/
	//200
	itemName[200] = "まっぷのかーそる";
	itemEfficacy[200] = 150;
	itemPrice[200] = 3000;
	itemProperty[200] = 1;
	str = itemName[200];
	str.append("を　つかった");
	itemNarration[200] = str;

	//201
	itemName[201] = "てきのすてーたす";
	itemEfficacy[201] = 151;
	itemPrice[201] = 300;
	itemProperty[201] = 1;
	str = itemName[201];
	str.append("を　つかった");
	itemNarration[201] = str;

	//202
	itemName[202] = "ＣＯＭがふたり";
	itemEfficacy[202] = 152;
	itemPrice[202] = 30000;
	itemProperty[202] = 1;
	str = itemName[202];
	str.append("を　つかった");
	itemNarration[202] = str;

	//203
	itemName[203] = "ＣＯＭがさんにん";
	itemEfficacy[203] = 153;
	itemPrice[203] = 50000;
	itemProperty[203] = 1;
	str = itemName[203];
	str.append("を　つかった");
	itemNarration[203] = str;

	//204
	itemName[204] = "いっかふっかつ";
	itemEfficacy[204] = 154;
	itemPrice[204] = 7000;
	itemProperty[204] = 1;
	str = itemName[204];
	str.append("を　つかった");
	itemNarration[204] = str;

	//205
	itemName[205] = "せっていぷらす";
	itemEfficacy[205] = 155;
	itemPrice[205] = 50000;
	itemProperty[205] = 1;
	str = itemName[205];
	str.append("を　つかった");
	itemNarration[205] = str;

	//206
	itemName[206] = "さくせんぷらす";
	itemEfficacy[206] = 156;
	itemPrice[206] = 50000;
	itemProperty[206] = 1;
	str = itemName[206];
	str.append("を　つかった");
	itemNarration[206] = str;

	//207
	itemName[207] = "げんていかいじょ";
	itemEfficacy[207] = 157;
	itemPrice[207] = 50000;
	itemProperty[207] = 1;
	str = itemName[207];
	str.append("を　つかった");
	itemNarration[207] = str;

	//208
	itemName[208] = "すてーたすだうん";
	itemEfficacy[208] = 158;
	itemPrice[208] = 1000;
	itemProperty[208] = 1;
	str = itemName[208];
	str.append("を　つかった");
	itemNarration[208] = str;

	//209
	itemName[209] = "わりふりあっぷ";
	itemEfficacy[209] = 159;
	itemPrice[209] = 1000;
	itemProperty[209] = 1;
	str = itemName[209];
	str.append("を　つかった");
	itemNarration[209] = str;

	//250
	itemName[250] = "すてきなひととき";
	itemEfficacy[250] = 200;
	itemPrice[250] = 50;
	itemProperty[250] = 1;
	str = itemName[250];
	str.append("を　つかった");
	itemNarration[250] = str;

	//251
	itemName[251] = "やごろうのどす";
	itemEfficacy[251] = 201;
	itemPrice[251] = 0;
	itemProperty[251] = 1;
	str = itemName[251];
	str.append("を　つかった");
	itemNarration[251] = str;

	//252
	itemName[252] = "はなびぶくろ";
	itemEfficacy[252] = 202;
	itemPrice[252] = 2000;
	itemProperty[252] = 1;
	str = itemName[252];
	str.append("を　つかった");
	itemNarration[252] = str;

	//253
	itemName[253] = "ずたぶくろ";
	itemEfficacy[253] = 203;
	itemPrice[253] = 350;
	itemProperty[253] = 1;
	str = itemName[253];
	str.append("を　つかった");
	itemNarration[253] = str;

	//254
	itemName[254] = "おおづつ";
	itemEfficacy[254] = 204;
	itemPrice[254] = 1200;
	itemProperty[254] = 1;
	str = itemName[254];
	str.append("を　つかった");
	itemNarration[254] = str;

	//263
	itemName[263] = "うえだのたね";
	itemEfficacy[263] = 213;
	itemPrice[263] = 1500;
	itemProperty[263] = 1;
	str = itemName[263];
	str.append("を　つかった");
	itemNarration[263] = str;

	//300
	itemName[300] = "まっはぱんち";
	itemEfficacy[300] = 250;
	itemPrice[300] = 600;
	itemProperty[300] = 1;
	str = itemName[300];
	str.append("を　つかった");
	itemNarration[300] = str;

	//301
	itemName[301] = "まっはきっく";
	itemEfficacy[301] = 250;
	itemPrice[301] = 600;
	itemProperty[301] = 1;
	str = itemName[301];
	str.append("を　つかった");
	itemNarration[301] = str;

	//302
	itemName[302] = "まっはたたき";
	itemEfficacy[302] = 250;
	itemPrice[302] = 1000;
	itemProperty[302] = 1;
	str = itemName[302];
	str.append("を　つかった");
	itemNarration[302] = str;

	//303
	itemName[303] = "まっはきうきう";
	itemEfficacy[303] = 250;
	itemPrice[303] = 500;
	itemProperty[303] = 1;
	str = itemName[303];
	str.append("を　つかった");
	itemNarration[303] = str;

	//304
	itemName[304] = "まっはすいんぐ";
	itemEfficacy[304] = 250;
	itemPrice[304] = 500;
	itemProperty[304] = 1;
	str = itemName[304];
	str.append("を　つかった");
	itemNarration[304] = str;

	//305
	itemName[305] = "まっはふみふみ";
	itemEfficacy[305] = 250;
	itemPrice[305] = 500;
	itemProperty[305] = 1;
	str = itemName[305];
	str.append("を　つかった");
	itemNarration[305] = str;

	//306
	itemName[306] = "すくりゅう";
	itemEfficacy[306] = 250;
	itemPrice[306] = 800;
	itemProperty[306] = 1;
	str = itemName[306];
	str.append("を　つかった");
	itemNarration[306] = str;

	//307
	itemName[307] = "にとろあたっく";
	itemEfficacy[307] = 250;
	itemPrice[307] = 800;
	itemProperty[307] = 1;
	str = itemName[307];
	str.append("を　つかった");
	itemNarration[307] = str;

	//308
	itemName[308] = "はいぱーがーど";
	itemEfficacy[308] = 250;
	itemPrice[308] = 1500;
	itemProperty[308] = 1;
	str = itemName[308];
	str.append("を　つかった");
	itemNarration[308] = str;

	//309
	itemName[309] = "せんぷうきゃく";
	itemEfficacy[309] = 250;
	itemPrice[309] = 1000;
	itemProperty[309] = 1;
	str = itemName[309];
	str.append("を　つかった");
	itemNarration[309] = str;

	//310
	itemName[310] = "わーぷしゅーと";
	itemEfficacy[310] = 250;
	itemPrice[310] = 1000;
	itemProperty[310] = 1;
	str = itemName[310];
	str.append("を　つかった");
	itemNarration[310] = str;

	//311
	itemName[311] = "にんげんどりる";
	itemEfficacy[311] = 250;
	itemPrice[311] = 800;
	itemProperty[311] = 1;
	str = itemName[311];
	str.append("を　つかった");
	itemNarration[311] = str;

	//312
	itemName[312] = "にんげんへり";
	itemEfficacy[312] = 250;
	itemPrice[312] = 800;
	itemProperty[312] = 1;
	str = itemName[312];
	str.append("を　つかった");
	itemNarration[312] = str;

	//313
	itemName[313] = "にんげんぎょらい";
	itemEfficacy[313] = 250;
	itemPrice[313] = 800;
	itemProperty[313] = 1;
	str = itemName[313];
	str.append("を　つかった");
	itemNarration[313] = str;

	//314
	itemName[314] = "じぶんぎょらい";
	itemEfficacy[314] = 250;
	itemPrice[314] = 1200;
	itemProperty[314] = 1;
	str = itemName[314];
	str.append("を　つかった");
	itemNarration[314] = str;

	//315
	itemName[315] = "まっはぱんちⅡ";
	itemEfficacy[315] = 250;
	itemPrice[315] = 800;
	itemProperty[315] = 1;
	str = itemName[315];
	str.append("を　つかった");
	itemNarration[315] = str;

	//316
	itemName[316] = "まっはきっくⅡ";
	itemEfficacy[316] = 250;
	itemPrice[316] = 800;
	itemProperty[316] = 1;
	str = itemName[316];
	str.append("を　つかった");
	itemNarration[316] = str;

	//317
	itemName[317] = "すくりゅうⅡ";
	itemEfficacy[317] = 250;
	itemPrice[317] = 1200;
	itemProperty[317] = 1;
	str = itemName[317];
	str.append("を　つかった");
	itemNarration[317] = str;

	//318
	itemName[318] = "はりてすぺしゃる";
	itemEfficacy[318] = 250;
	itemPrice[318] = 800;
	itemProperty[318] = 1;
	str = itemName[318];
	str.append("を　つかった");
	itemNarration[318] = str;

	//319
	itemName[319] = "どすすぺしゃる";
	itemEfficacy[319] = 250;
	itemPrice[319] = 1000;
	itemProperty[319] = 1;
	str = itemName[319];
	str.append("を　つかった");
	itemNarration[319] = str;

	//320
	itemName[320] = "ずつきすぺしゃる";
	itemEfficacy[320] = 250;
	itemPrice[320] = 1000;
	itemProperty[320] = 1;
	str = itemName[320];
	str.append("を　つかった");
	itemNarration[320] = str;

	//321
	itemName[321] = "あんますぺしゃる";
	itemEfficacy[321] = 250;
	itemPrice[321] = 800;
	itemProperty[321] = 1;
	str = itemName[321];
	str.append("を　つかった");
	itemNarration[321] = str;

	//322
	itemName[322] = "へんしんわざ";
	itemEfficacy[322] = 250;
	itemPrice[322] = 1500;
	itemProperty[322] = 1;
	str = itemName[322];
	str.append("を　つかった");
	itemNarration[322] = str;

	//323
	itemName[323] = "びっぐばんぐ";
	itemEfficacy[323] = 250;
	itemPrice[323] = 9999;
	itemProperty[323] = 1;
	str = itemName[323];
	str.append("を　つかった");
	itemNarration[323] = str;

	//324
	itemName[324] = "やまだのじゅつ";
	itemEfficacy[324] = 250;
	itemPrice[324] = 9999;
	itemProperty[324] = 1;
	str = itemName[324];
	str.append("を　つかった");
	itemNarration[324] = str;

	//347
	itemName[347] = "じゃんぷえるぼー";
	itemEfficacy[347] = 250;
	itemPrice[347] = 800;
	itemProperty[347] = 1;
	str = itemName[347];
	str.append("を　つかった");
	itemNarration[347] = str;

	//348
	itemName[348] = "じゃんぷぎろちん";
	itemEfficacy[348] = 250;
	itemPrice[348] = 800;
	itemProperty[348] = 1;
	str = itemName[348];
	str.append("を　つかった");
	itemNarration[348] = str;

	//349
	itemName[349] = "とるねどあたっく";
	itemEfficacy[349] = 250;
	itemPrice[349] = 800;
	itemProperty[349] = 1;
	str = itemName[349];
	str.append("を　つかった");
	itemNarration[349] = str;

	//350
	itemName[350] = "はいすぴんきっく";
	itemEfficacy[350] = 250;
	itemPrice[350] = 800;
	itemProperty[350] = 1;
	str = itemName[350];
	str.append("を　つかった");
	itemNarration[350] = str;

	//351
	itemName[351] = "すとーんがーど";
	itemEfficacy[351] = 250;
	itemPrice[351] = 500;
	itemProperty[351] = 1;
	str = itemName[351];
	str.append("を　つかった");
	itemNarration[351] = str;

	//354
	itemName[354] = "じゃんぷあっぱー";
	itemEfficacy[354] = 250;
	itemPrice[354] = 300;
	itemProperty[354] = 1;
	str = itemName[354];
	str.append("を　つかった");
	itemNarration[354] = str;

	//356
	itemName[356] = "とるねーどきっく";
	itemEfficacy[356] = 250;
	itemPrice[356] = 1000;
	itemProperty[356] = 1;
	str = itemName[356];
	str.append("を　つかった");
	itemNarration[356] = str;

	//360
	itemName[360] = "とるねーどぱんち";
	itemEfficacy[360] = 250;
	itemPrice[360] = 1000;
	itemProperty[360] = 1;
	str = itemName[360];
	str.append("を　つかった");
	itemNarration[360] = str;

	//362
	itemName[362] = "とさがつを";
	itemEfficacy[362] = 250;
	itemPrice[362] = 800;
	itemProperty[362] = 1;
	str = itemName[362];
	str.append("を　つかった");
	itemNarration[362] = str;

	//367
	itemName[367] = "しんくうぎり";
	itemEfficacy[367] = 250;
	itemPrice[367] = 1500;
	itemProperty[367] = 1;
	str = itemName[367];
	str.append("を　つかった");
	itemNarration[367] = str;

	//374
	itemName[374] = "ＮＹきっく";
	itemEfficacy[374] = 250;
	itemPrice[374] = 1000;
	itemProperty[374] = 1;
	str = itemName[374];
	str.append("を　つかった");
	itemNarration[374] = str;

	//377
	itemName[377] = "きこうは";
	itemEfficacy[377] = 250;
	itemPrice[377] = 1500;
	itemProperty[377] = 1;
	str = itemName[377];
	str.append("を　つかった");
	itemNarration[377] = str;

	//380
	itemName[380] = "くさりすくりゅー";
	itemEfficacy[380] = 250;
	itemPrice[380] = 800;
	itemProperty[380] = 1;
	str = itemName[380];
	str.append("を　つかった");
	itemNarration[380] = str;

	//381
	itemName[381] = "みけんづき";
	itemEfficacy[381] = 250;
	itemPrice[381] = 500;
	itemProperty[381] = 1;
	str = itemName[381];
	str.append("を　つかった");
	itemNarration[381] = str;

	//386
	itemName[386] = "はわいＳＰ";
	itemEfficacy[386] = 250;
	itemPrice[386] = 1200;
	itemProperty[386] = 1;
	str = itemName[386];
	str.append("を　つかった");
	itemNarration[386] = str;

	//387
	itemName[387] = "たけやりつき";
	itemEfficacy[387] = 250;
	itemPrice[387] = 300;
	itemProperty[387] = 1;
	str = itemName[387];
	str.append("を　つかった");
	itemNarration[387] = str;

	//388
	itemName[388] = "かいてんづき";
	itemEfficacy[388] = 250;
	itemPrice[388] = 1000;
	itemProperty[388] = 1;
	str = itemName[388];
	str.append("を　つかった");
	itemNarration[388] = str;

	//392
	itemName[392] = "もずおとし";
	itemEfficacy[392] = 250;
	itemPrice[392] = 1200;
	itemProperty[392] = 1;
	str = itemName[392];
	str.append("を　つかった");
	itemNarration[392] = str;

	//393
	itemName[393] = "あとみっくおとし";
	itemEfficacy[393] = 250;
	itemPrice[393] = 800;
	itemProperty[393] = 1;
	str = itemName[393];
	str.append("を　つかった");
	itemNarration[393] = str;

	//394
	itemName[394] = "にんげんすたんぷ";
	itemEfficacy[394] = 250;
	itemPrice[394] = 800;
	itemProperty[394] = 1;
	str = itemName[394];
	str.append("を　つかった");
	itemNarration[394] = str;

	//395
	itemName[395] = "すらいでぃんぐ";
	itemEfficacy[395] = 250;
	itemPrice[395] = 500;
	itemProperty[395] = 1;
	str = itemName[395];
	str.append("を　つかった");
	itemNarration[395] = str;

	//396
	itemName[396] = "かんつうしゅーと";
	itemEfficacy[396] = 250;
	itemPrice[396] = 800;
	itemProperty[396] = 1;
	str = itemName[396];
	str.append("を　つかった");
	itemNarration[396] = str;

	//397
	itemName[397] = "ほえほえしゅーと";
	itemEfficacy[397] = 250;
	itemPrice[397] = 1000;
	itemProperty[397] = 1;
	str = itemName[397];
	str.append("を　つかった");
	itemNarration[397] = str;

	//399
	itemName[399] = "らいげきかーぶ";
	itemEfficacy[399] = 250;
	itemPrice[399] = 300;
	itemProperty[399] = 1;
	str = itemName[399];
	str.append("を　つかった");
	itemNarration[399] = str;

	//406
	itemName[406] = "こうだ";
	itemEfficacy[406] = 250;
	itemPrice[406] = 400;
	itemProperty[406] = 1;
	str = itemName[406];
	str.append("を　つかった");
	itemNarration[406] = str;

	//407
	itemName[407] = "ほっぷ";
	itemEfficacy[407] = 250;
	itemPrice[407] = 700;
	itemProperty[407] = 1;
	str = itemName[407];
	str.append("を　つかった");
	itemNarration[407] = str;

	//408
	itemName[408] = "おんそくなげ";
	itemEfficacy[408] = 250;
	itemPrice[408] = 800;
	itemProperty[408] = 1;
	str = itemName[408];
	str.append("を　つかった");
	itemNarration[408] = str;

	//409
	itemName[409] = "ぼでぃぷれす";
	itemEfficacy[409] = 250;
	itemPrice[409] = 900;
	itemProperty[409] = 1;
	str = itemName[409];
	str.append("を　つかった");
	itemNarration[409] = str;
}

bool ItemList::Efficacy(		//アイテム効果
		bool &enemyStatusOn,
		int itemNum,
		Status *status,
		vector<byte> &specialEfficacy		//特殊効果一覧
	)
{
	string str;
	int efficacyDouble;
	if (status->efficacyDoubleOn) efficacyDouble = 2;
	else efficacyDouble = 1;
	if (itemEfficacy[itemNum] != 15) efficacyNarration.clear();
	if (itemEfficacy[itemNum] == 0){	//手甲装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　ぱんちが　");
		if (itemPrice[itemNum] == 150){
			efficacyNarration.back().append("１０あがった！！");
			status->pStatus += 10 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			efficacyNarration.back().append("３０あがった！！");
			status->pStatus += 30 * efficacyDouble;
		}
		return true;
	}else if (itemEfficacy[itemNum] == 1){	//脚半装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　きっくが　");
		if (itemPrice[itemNum] == 150){
			efficacyNarration.back().append("１０あがった！！");
			status->kStatus += 10 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			efficacyNarration.back().append("３０あがった！！");
			status->kStatus += 30 * efficacyDouble;
		}
		return true;
	}else if (itemEfficacy[itemNum] == 2){	//襷装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　ぶきが　");
		if (itemPrice[itemNum] == 150){
			efficacyNarration.back().append("１０あがった！！");
			status->wStatus += 10 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			efficacyNarration.back().append("３０あがった！！");
			status->wStatus += 30 * efficacyDouble;
		}
		return true;
	}else if (itemEfficacy[itemNum] == 3){	//褌装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　ぶきなげが　");
		if (itemPrice[itemNum] == 150){
			efficacyNarration.back().append("１０あがった！！");
			status->tStatus += 10 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			efficacyNarration.back().append("３０あがった！！");
			status->tStatus += 30 * efficacyDouble;
		}
		return true;
	}else if (itemEfficacy[itemNum] == 4){	//雪駄装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　すばやさが　");
		if (itemPrice[itemNum] == 150){
			efficacyNarration.back().append("１０あがった！！");
			status->aStatus += 10 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			efficacyNarration.back().append("３０あがった！！");
			status->aStatus += 30 * efficacyDouble;
		}
		return true;
	}else if (itemEfficacy[itemNum] == 5){	//足袋装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　ばねが　");
		if (itemPrice[itemNum] == 150){
			efficacyNarration.back().append("１０あがった！！");
			status->jStatus += 10 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			efficacyNarration.back().append("３０あがった！！");
			status->jStatus += 30 * efficacyDouble;
		}
		return true;
	}else if (itemEfficacy[itemNum] == 6){	//御守り装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　ぼうぎょが　");
		if (itemPrice[itemNum] == 150){
			efficacyNarration.back().append("１０あがった！！");
			status->gStatus += 10 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			efficacyNarration.back().append("３０あがった！！");
			status->gStatus += 30 * efficacyDouble;
		}
		return true;
	}else if (itemEfficacy[itemNum] == 7){	//晒し装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　うたれづよさが　");
		if (itemPrice[itemNum] == 150){
			efficacyNarration.back().append("１０あがった！！");
			status->hStatus += 10 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			efficacyNarration.back().append("３０あがった！！");
			status->hStatus += 30 * efficacyDouble;
		}
		return true;
	}else if (itemEfficacy[itemNum] == 8){	//鉢巻装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　きりょくＭＡＸが　");
		if (itemPrice[itemNum] == 150){
			efficacyNarration.back().append("２０あがった！！");
			status->eMStatus += 20 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			efficacyNarration.back().append("６０あがった！！");
			status->eMStatus += 60 * efficacyDouble;
		}
		return true;
	}else if (itemEfficacy[itemNum] == 9){	//着物装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　たいりょくＭＡＸが　");
		if (itemPrice[itemNum] == 150){
			efficacyNarration.back().append("２０あがった！！");
			status->sMStatus += 20 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			efficacyNarration.back().append("６０あがった！！");
			status->sMStatus += 60 * efficacyDouble;
		}
		return true;
	}else if (itemEfficacy[itemNum] == 50){	//スノー雪駄装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　すばやさが　２０あがった！！");
		status->aStatus += 20 * efficacyDouble;
		status->snowCleatOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 51){	//スパイク雪駄装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　すばやさが　２０あがった！！");
		status->aStatus += 20 * efficacyDouble;
		status->spikeCleatOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 52){	//駱駝の脚半装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　きっくが　２０あがった！！");
		status->kStatus += 20 * efficacyDouble;
		status->camelCleatOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 53){	//河童の脚半装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　きっくが　２０あがった！！");
		status->kStatus += 20 * efficacyDouble;
		status->kappaCleatOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 54){	//すけすけの足袋装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("は　からだが　かるくなったきがした…");
		status->jStatus += 20 * efficacyDouble;
		status->airFreeOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 55){	//魔法の着物装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　たいりょくＭＡＸが　４０あがった！！");
		status->sMStatus += 40 * efficacyDouble;
		status->magicRecoverOn = true;
		status->magicCount = 960;
		return true;
	}else if (itemEfficacy[itemNum] == 56){	//三吉御守り装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　ぼうぎょが　２０あがった！！");
		status->gStatus += 20 * efficacyDouble;
		status->sankichiOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 57){	//メリケン手甲装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　ぱんちが　２０あがった！！");
		status->pStatus += 20 * efficacyDouble;
		status->merikenOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 58){	//くっつき襷装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("は　てが　べとついてきた…");
		status->wStatus += 20 * efficacyDouble;
		status->stickOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 59){	//柔褌装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("は　なげわざのごくいを　かんじた！！");
		status->tStatus += 20 * efficacyDouble;
		status->yawaraOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 60){	//クーラー晒し装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("は　ここちよいつめたさに　きもちよくなった！！");
		status->hStatus += 20 * efficacyDouble;
		status->coolerOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 61){	//ドレイン鉢巻装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　きりょくＭＡＸが　４０あがった！！");
		status->eMStatus += 40 * efficacyDouble;
		status->drainOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 62){	//棘棘晒し装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　うたれづよさが　２０あがった！！");
		status->hStatus += 20 * efficacyDouble;
		status->thornOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 63){	//会心襷装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　ぶきが　２０あがった！！");
		status->wStatus += 20 * efficacyDouble;
		status->criticalOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 64){	//カンフー脚半装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　きっくが　２０あがった！！");
		status->kStatus += 20 * efficacyDouble;
		status->kungfuOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 65){	//痺れ褌装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　ぶきなげが　２０あがった！！");
		status->tStatus += 20 * efficacyDouble;
		status->paralyzeOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 66){	//天狗の足袋装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　ばねが　２０あがった！！");
		status->jStatus += 20 * efficacyDouble;
		status->tenguOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 67){	//魔神の手甲装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("のてに　はかいのしょうどうがみゃくをうつ…！！");
		status->pStatus += 20 * efficacyDouble;
		status->malevolentOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 68){	//女神の御守り装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　ぼうぎょが　２０あがった！！");
		status->gStatus += 20 * efficacyDouble;
		status->goddessOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 69){	//火事場鉢巻装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　きりょくＭＡＸが　４０あがった！！");
		status->eMStatus += 40 * efficacyDouble;
		status->firepowerOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 70){	//転びの着物装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　たいりょくＭＡＸが　４０あがった！！");
		status->sMStatus += 40 * efficacyDouble;
		status->tumbleOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 71){	//ぬめぬめ雪駄装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("は　あしが　ぬめぬめしてきた…");
		status->aStatus += 20 * efficacyDouble;
		status->slipperyOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 72){	//エルボー雪駄装備
		efficacyNarration.push_back("さかみちで　↓↓だっ！！");
		status->aStatus += 20 * efficacyDouble;
		status->elbowOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 73){	//うっかり襷装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　ぶきが　２０あがった！！");
		status->wStatus += 20 * efficacyDouble;
		status->carelessOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 74){	//鉄の脚半装備
		efficacyNarration.push_back("てつのきゃはんは　とてもおもい…");
		status->kStatus += 20 * efficacyDouble;
		status->ironOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 75){	//満腹晒し装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("は　ごはんがいっそうおいしくたべられる！！");
		status->hStatus += 20 * efficacyDouble;
		status->stuffedOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 76){	//ぶっ飛び褌装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("は　なにかがかくせいした　きがする…");
		status->tStatus += 20 * efficacyDouble;
		status->blowOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 77){	//ボマー褌装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　ぶきなげが　２０あがった！！");
		status->tStatus += 20 * efficacyDouble;
		status->bomberOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 78){	//逆鱗鉢巻装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("は　ふれてはいけないものに　ふれたきがした…");
		status->eMStatus += 40 * efficacyDouble;
		status->wrathOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 79){	//反転晒し装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("は　うんどうりきがくを　こくふくした！！");
		status->hStatus += 20 * efficacyDouble;
		status->reverseOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 80){	//よろよろの足袋装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　ばねが　２０あがった！！");
		status->jStatus += 20 * efficacyDouble;
		status->staggerOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 81){	//削り御守り装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("は　まもりのすきが　みえてきた！！");
		status->gStatus += 20 * efficacyDouble;
		status->reduceOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 82){	//ふんわり着物装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("は　かるいきごこちに　つつまれた！！");
		status->sMStatus += 40 * efficacyDouble;
		status->lightOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 83){	//我慢手甲装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("は　つよくこぶしを　にぎりしめ　あいをこめた！！");
		status->pStatus += 20 * efficacyDouble;
		status->patienceOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 84){	//斬鉄襷装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("は　てつをもきりさく　けんじゅつにめざめた！！");
		status->wStatus += 20 * efficacyDouble;
		status->zantetsuOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 85){	//火消しの着物装備
		efficacyNarration.push_back("てやんでぇ！！　かじとけんかは　えどのはなでぇ！！");
		status->sMStatus += 40 * efficacyDouble;
		status->firefightOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 86){	//メドゥサ御守り装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("に　めどぅーさのかごが　やどる…！！");
		status->gStatus += 20 * efficacyDouble;
		status->medusaOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 87){	//増税手甲装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("に　きびしいざいせいなんが　のしかかる！！");
		status->pStatus += 20 * efficacyDouble;
		status->taxOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 88){	//猛毒の足袋装備
		efficacyNarration.push_back("もうどくのたびから　まがまがしいどくが　したたりおちる…！！");
		status->jStatus += 20 * efficacyDouble;
		status->venomOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 89){	//取り消し鉢巻装備
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("は　わざをとりけすわざをみにつけた！！");
		status->eMStatus += 40 * efficacyDouble;
		status->cancelOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 100){	//ＵＰが２倍装備
		efficacyNarration.push_back("いまから　すてーたすあっぷが　２ばいになります心");
		status->upDoubleOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 101){	//効果が２倍装備
		efficacyNarration.push_back("みにつけているものの　こうかが　２ばいになります心");
		status->efficacyDoubleOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 102){	//達人眼鏡装備
		efficacyNarration.push_back("");
		status->specialMasterOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 103){	//山田の巻物装備
		efficacyNarration.push_back("↑↑で　ひっさつわざのこうかを　うちけすぞ！！");
		status->yamadaScrollOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 104){	//お金が２倍装備
		efficacyNarration.push_back("てきからてにはいる　おかねが　２ばいになります心");
		status->moneyDoubleOn = true;
		return true;
	}else if (itemEfficacy[itemNum] == 10){		//気力回復
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　");
		if (!status->loseOn) status->eStatus += itemPrice[itemNum] * 2;
		if (status->eStatus > status->eMStatus){
			status->eStatus = status->eMStatus;
			efficacyNarration.back().append("きりょくは　さいこうだっ！！");
		}else{
			efficacyNarration.back().append("きりょくが　");
			int j;
			string thisString;
			char statuschar[10];
			j = itemPrice[itemNum] * 2;
			sprintf(statuschar, "%d0", j % 10);
			str = statuschar;
			thisString = statuschar;
			j = j / 10;
			for (int k = 0;k < 7;k++){
				if (j > 0){
					sprintf(statuschar, "%d0", j % 10);
					str = statuschar;
					j = j / 10;
					str.append(thisString);
					thisString = str;
				}else{
					break;
				}
			}
			efficacyNarration.back().append(str);
			efficacyNarration.back().append("かいふくした！！");
		}
	}else if (itemEfficacy[itemNum] == 11){		//体力回復
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　");
		if (!status->loseOn){
			if (status->stuffedOn) status->sStatus += itemPrice[itemNum] * 1.5;
			else status->sStatus += itemPrice[itemNum];
		}
		if (status->sStatus > status->sMStatus){
			status->sStatus = status->sMStatus;
			efficacyNarration.back().append("たいりょくは　さいこうだっ！！");
		}else{
			efficacyNarration.back().append("たいりょくが　");
			int j;
			string thisString;
			char statuschar[10];
			if (status->stuffedOn) j = itemPrice[itemNum] * 1.5;
			else j = itemPrice[itemNum];
			sprintf(statuschar, "%d0", j % 10);
			str = statuschar;
			thisString = statuschar;
			j = j / 10;
			for (int k = 0;k < 7;k++){
				if (j > 0){
					sprintf(statuschar, "%d0", j % 10);
					str = statuschar;
					j = j / 10;
					str.append(thisString);
					thisString = str;
				}else{
					break;
				}
			}
			efficacyNarration.back().append(str);
			efficacyNarration.back().append("かいふくした！！");
		}
	}else if (itemEfficacy[itemNum] == 12){		//宿屋
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　");
		if (!status->loseOn) status->sStatus = status->sMStatus;
		efficacyNarration.back().append("たいりょくは　さいこうだっ！！");
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　");
		if (!status->loseOn) status->eStatus = status->eMStatus;
		efficacyNarration.back().append("きりょくは　さいこうだっ！！");
	}else if (itemEfficacy[itemNum] == 13){		//ふしぎなくすり
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("は　にこにこしてきた！！");
		int rnd = (int)(rand() * 11 / (1.0 + RAND_MAX));
		if (rnd == 0){
			if (!status->mysteriousOn[0]){
				status->pStatus += itemPrice[itemNum] / 2;
				status->mysteriousOn[0] = true;
			}
			status->mysteriousCount = 3600;
		}else if (rnd == 1){
			if (!status->mysteriousOn[1]){
				status->kStatus += itemPrice[itemNum] / 2;
				status->mysteriousOn[1] = true;
			}
			status->mysteriousCount = 3600;
		}else if (rnd == 2){
			if (!status->mysteriousOn[2]){
				status->wStatus += itemPrice[itemNum] / 2;
				status->mysteriousOn[2] = true;
			}
			status->mysteriousCount = 3600;
		}else if (rnd == 3){
			if (!status->mysteriousOn[3]){
				status->tStatus += itemPrice[itemNum] / 2;
				status->mysteriousOn[3] = true;
			}
			status->mysteriousCount = 3600;
		}else if (rnd == 4){
			if (!status->mysteriousOn[4]){
				status->aStatus += itemPrice[itemNum] / 2;
				status->mysteriousOn[4] = true;
			}
			status->mysteriousCount = 3600;
		}else if (rnd == 5){
			if (!status->mysteriousOn[5]){
				status->jStatus += itemPrice[itemNum] / 2;
				status->mysteriousOn[5] = true;
			}
			status->mysteriousCount = 3600;
		}else if (rnd == 6){
			if (!status->mysteriousOn[6]){
				status->gStatus += itemPrice[itemNum] / 2;
				status->mysteriousOn[6] = true;
			}
			status->mysteriousCount = 3600;
		}else if (rnd == 7){
			if (!status->mysteriousOn[7]){
				status->hStatus += itemPrice[itemNum] / 2;
				status->mysteriousOn[7] = true;
			}
			status->mysteriousCount = 3600;
		}else if (rnd == 8){
			status->eStatus += itemPrice[itemNum];
			if (status->eStatus > status->eMStatus){
				status->eStatus = status->eMStatus;
			}
		}else if (rnd == 9){
			status->sStatus += itemPrice[itemNum];
			if (status->sStatus > status->sMStatus){
				status->sStatus = status->sMStatus;
			}
		}else if (rnd == 10){
			status->mysteriousOn[8] = true;
			status->mysteriousCount = 1800;
		}
	}else if (itemEfficacy[itemNum] == 14){		//体力気力回復
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　");
		if (!status->loseOn) status->eStatus += itemPrice[itemNum] / 2;
		if (status->eStatus > status->eMStatus){
			status->eStatus = status->eMStatus;
			efficacyNarration.back().append("きりょくは　さいこうだっ！！");
		}else{
			efficacyNarration.back().append("きりょくが　");
			int j;
			string thisString;
			char statuschar[10];
			j = itemPrice[itemNum] / 2;
			sprintf(statuschar, "%d0", j % 10);
			str = statuschar;
			thisString = statuschar;
			j = j / 10;
			for (int k = 0;k < 7;k++){
				if (j > 0){
					sprintf(statuschar, "%d0", j % 10);
					str = statuschar;
					j = j / 10;
					str.append(thisString);
					thisString = str;
				}else{
					break;
				}
			}
			efficacyNarration.back().append(str);
			efficacyNarration.back().append("かいふくした！！");
		}
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　");
		if (!status->loseOn) status->sStatus += itemPrice[itemNum] / 2;
		if (status->sStatus > status->sMStatus){
			status->sStatus = status->sMStatus;
			efficacyNarration.back().append("たいりょくは　さいこうだっ！！");
		}else{
			efficacyNarration.back().append("たいりょくが　");
			int j;
			string thisString;
			char statuschar[10];
			j = itemPrice[itemNum] / 2;
			sprintf(statuschar, "%d0", j % 10);
			str = statuschar;
			thisString = statuschar;
			j = j / 10;
			for (int k = 0;k < 7;k++){
				if (j > 0){
					sprintf(statuschar, "%d0", j % 10);
					str = statuschar;
					j = j / 10;
					str.append(thisString);
					thisString = str;
				}else{
					break;
				}
			}
			efficacyNarration.back().append(str);
			efficacyNarration.back().append("かいふくした！！");
		}
	}else if (itemEfficacy[itemNum] == 15){		//全員体力回復
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("の　");
		if (!status->loseOn) status->sStatus += itemPrice[itemNum] / 2;
		if (status->sStatus > status->sMStatus){
			status->sStatus = status->sMStatus;
			efficacyNarration.back().append("たいりょくは　さいこうだっ！！");
		}else{
			efficacyNarration.back().append("たいりょくが　");
			int j;
			string thisString;
			char statuschar[10];
			j = itemPrice[itemNum] / 2;
			sprintf(statuschar, "%d0", j % 10);
			str = statuschar;
			thisString = statuschar;
			j = j / 10;
			for (int k = 0;k < 7;k++){
				if (j > 0){
					sprintf(statuschar, "%d0", j % 10);
					str = statuschar;
					j = j / 10;
					str.append(thisString);
					thisString = str;
				}else{
					break;
				}
			}
			efficacyNarration.back().append(str);
			efficacyNarration.back().append("かいふくした！！");
		}
	}else if (itemEfficacy[itemNum] == 150){		//マップのカーソル
		efficacyNarration.push_back("かーそるで　すきなばしょに　いどうできます心");
		specialEfficacy[0] = 2;
	}else if (itemEfficacy[itemNum] == 151){		//敵のステータス
		efficacyNarration.push_back("てきのすてーたすを　みれるようになります心");
		enemyStatusOn = true;
		specialEfficacy[1] = 2;
	}else if (itemEfficacy[itemNum] == 152){		//ＣＯＭが二人
		efficacyNarration.push_back("ＣＯＭをふたりまで　つれていけます心");
		specialEfficacy[2] = 2;
	}else if (itemEfficacy[itemNum] == 153){		//ＣＯＭが三人
		efficacyNarration.push_back("ＣＯＭをさんにんまで　つれていけます心");
		specialEfficacy[3] = 2;
	}else if (itemEfficacy[itemNum] == 154){		//一家復活
		efficacyNarration.push_back("いままでにたおしたいっかを　ふっかつできます心");
		specialEfficacy[4] = 2;
	}else if (itemEfficacy[itemNum] == 157){		//限定解除
		efficacyNarration.push_back("すてーたすの　じょうげんが　あがります心");
		specialEfficacy[7] = 2;
	}else if (itemEfficacy[itemNum] == 158){		//ステータスダウン
		efficacyNarration.push_back("すてーたすを　さげることができます心");
		specialEfficacy[8] = 2;
	}else if (itemEfficacy[itemNum] == 200){		//すてきなひととき
		efficacyNarration.push_back("これは　りっちな　ひととき心心心");
		wonderfulCount = 481;
	}else if (itemEfficacy[itemNum] == 250){		//必殺技習得
		efficacyNarration.push_back(status->charaName);
		efficacyNarration.back().append("は　");
		efficacyNarration.back().append(itemName[itemNum]);
		efficacyNarration.back().append("を　おぼえた！！");
		status->special[itemNum - 300] = 2;
		status->specialdefault[itemNum - 300] = 2;
	}else if (itemEfficacy[itemNum] == 201){		//長ドス入手
		if (status->takeWeaponType == 0){
			status->weaponCall = 12;
			efficacyNarration.push_back(status->charaName);
			efficacyNarration.back().append("は　やごろうのあついどすを　さやからぬいた…");
		}else{
			efficacyNarration.push_back("");
		}
	}else if (itemEfficacy[itemNum] == 202){		//花火入手
		if (status->takeWeaponType == 0){
			status->weaponCall = 17;
			efficacyNarration.push_back(status->charaName);
			efficacyNarration.back().append("は　はなびをとりだした…");
		}else{
			efficacyNarration.push_back("");
		}
	}else if (itemEfficacy[itemNum] == 203){		//石ころ入手
		if (status->takeWeaponType == 0){
			status->weaponCall = 11;
			efficacyNarration.push_back(status->charaName);
			efficacyNarration.back().append("は　ずたぶくろのなかのいしころを　とりだした…");
		}else{
			efficacyNarration.push_back("");
		}
	}else if (itemEfficacy[itemNum] == 204){		//焙烙玉入手
		if (status->takeWeaponType == 0){
			status->weaponCall = 16;
			efficacyNarration.push_back(status->charaName);
			efficacyNarration.back().append("は　おおづつのたまを　てにとった…");
		}else{
			efficacyNarration.push_back("");
		}
	}
	return false;
}

void ItemList::Remove(		//アイテム外し
		int itemNum,
		Status *status,
		vector<byte> &specialEfficacy		//特殊効果一覧
	)
{
	string str;
	int efficacyDouble;
	if (status->efficacyDoubleOn) efficacyDouble = 2;
	else efficacyDouble = 1;
	if (itemEfficacy[itemNum] == 0){	//手甲
		if (itemPrice[itemNum] == 150){
			status->pStatus -= 10 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			status->pStatus -= 30 * efficacyDouble;
		}
	}else if (itemEfficacy[itemNum] == 1){	//脚半
		if (itemPrice[itemNum] == 150){
			status->kStatus -= 10 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			status->kStatus -= 30 * efficacyDouble;
		}
	}else if (itemEfficacy[itemNum] == 2){	//襷
		if (itemPrice[itemNum] == 150){
			status->wStatus -= 10 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			status->wStatus -= 30 * efficacyDouble;
		}
	}else if (itemEfficacy[itemNum] == 3){	//褌
		if (itemPrice[itemNum] == 150){
			status->tStatus -= 10 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			status->tStatus -= 30 * efficacyDouble;
		}
	}else if (itemEfficacy[itemNum] == 4){	//雪駄
		if (itemPrice[itemNum] == 150){
			status->aStatus -= 10 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			status->aStatus -= 30 * efficacyDouble;
		}
	}else if (itemEfficacy[itemNum] == 5){	//足袋
		if (itemPrice[itemNum] == 150){
			status->jStatus -= 10 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			status->jStatus -= 30 * efficacyDouble;
		}
	}else if (itemEfficacy[itemNum] == 6){	//御守り
		if (itemPrice[itemNum] == 150){
			status->gStatus -= 10 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			status->gStatus -= 30 * efficacyDouble;
		}
	}else if (itemEfficacy[itemNum] == 7){	//晒し
		if (itemPrice[itemNum] == 150){
			status->hStatus -= 10 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			status->hStatus -= 30 * efficacyDouble;
		}
	}else if (itemEfficacy[itemNum] == 8){	//鉢巻
		if (itemPrice[itemNum] == 150){
			status->eMStatus -= 20 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			status->eMStatus -= 60 * efficacyDouble;
		}
	}else if (itemEfficacy[itemNum] == 9){	//着物
		if (itemPrice[itemNum] == 150){
			status->sMStatus -= 20 * efficacyDouble;
		}else if (itemPrice[itemNum] == 500){
			status->sMStatus -= 60 * efficacyDouble;
		}
//		if (status->sStatus > status->sMStatus) status->sStatus = status->sMStatus;
	}else if (itemEfficacy[itemNum] == 50){	//スノー雪駄
		status->aStatus -= 20 * efficacyDouble;
		status->snowCleatOn = false;
	}else if (itemEfficacy[itemNum] == 51){	//スパイク雪駄
		status->aStatus -= 20 * efficacyDouble;
		status->spikeCleatOn = false;
	}else if (itemEfficacy[itemNum] == 52){	//駱駝の脚半
		status->kStatus -= 20 * efficacyDouble;
		status->camelCleatOn = false;
	}else if (itemEfficacy[itemNum] == 53){	//河童の脚半
		status->kStatus -= 20 * efficacyDouble;
		status->kappaCleatOn = false;
	}else if (itemEfficacy[itemNum] == 54){	//すけすけの足袋
		status->jStatus -= 20 * efficacyDouble;
		status->airFreeOn = false;
	}else if (itemEfficacy[itemNum] == 55){	//魔法の着物
		status->sMStatus -= 40 * efficacyDouble;
		status->magicRecoverOn = false;
		status->magicCount = 0;
//		if (status->sStatus > status->sMStatus) status->sStatus = status->sMStatus;
	}else if (itemEfficacy[itemNum] == 56){	//三吉御守り
		status->gStatus -= 20 * efficacyDouble;
		status->sankichiOn = false;
	}else if (itemEfficacy[itemNum] == 57){	//メリケン手甲
		status->pStatus -= 20 * efficacyDouble;
		status->merikenOn = false;
	}else if (itemEfficacy[itemNum] == 58){	//くっつき襷
		status->wStatus -= 20 * efficacyDouble;
		status->stickOn = false;
	}else if (itemEfficacy[itemNum] == 59){	//柔褌
		status->tStatus -= 20 * efficacyDouble;
		status->yawaraOn = false;
	}else if (itemEfficacy[itemNum] == 60){	//クーラー晒し
		status->hStatus -= 20 * efficacyDouble;
		status->coolerOn = false;
	}else if (itemEfficacy[itemNum] == 61){	//ドレイン鉢巻
		status->eMStatus -= 40 * efficacyDouble;
		status->drainOn = false;
//		if (status->eStatus > status->eMStatus) status->eStatus = status->eMStatus;
	}else if (itemEfficacy[itemNum] == 62){	//棘棘晒し
		status->hStatus -= 20 * efficacyDouble;
		status->thornOn = false;
	}else if (itemEfficacy[itemNum] == 63){	//会心襷
		status->wStatus -= 20 * efficacyDouble;
		status->criticalOn = false;
	}else if (itemEfficacy[itemNum] == 64){	//カンフー脚半
		status->kStatus -= 20 * efficacyDouble;
		status->kungfuOn = false;
	}else if (itemEfficacy[itemNum] == 65){	//柔褌
		status->tStatus -= 20 * efficacyDouble;
		status->paralyzeOn = false;
	}else if (itemEfficacy[itemNum] == 66){	//天狗の足袋
		status->jStatus -= 20 * efficacyDouble;
		status->tenguOn = false;
	}else if (itemEfficacy[itemNum] == 67){	//魔神の手甲
		status->pStatus -= 20 * efficacyDouble;
		status->malevolentOn = false;
	}else if (itemEfficacy[itemNum] == 68){	//女神の御守り
		status->gStatus -= 20 * efficacyDouble;
		status->goddessOn = false;
	}else if (itemEfficacy[itemNum] == 69){	//火事場鉢巻
		status->eMStatus -= 40 * efficacyDouble;
		status->firepowerOn = false;
//		if (status->eStatus > status->eMStatus) status->eStatus = status->eMStatus;
	}else if (itemEfficacy[itemNum] == 70){	//転びの着物
		status->sMStatus -= 40 * efficacyDouble;
		status->tumbleOn = false;
	}else if (itemEfficacy[itemNum] == 71){	//ぬめぬめ雪駄
		status->aStatus -= 20 * efficacyDouble;
		status->slipperyOn = false;
	}else if (itemEfficacy[itemNum] == 72){	//エルボー雪駄
		status->aStatus -= 20 * efficacyDouble;
		status->elbowOn = false;
	}else if (itemEfficacy[itemNum] == 73){	//うっかり襷
		status->wStatus -= 20 * efficacyDouble;
		status->carelessOn = false;
	}else if (itemEfficacy[itemNum] == 74){	//鉄の脚半
		status->kStatus -= 20 * efficacyDouble;
		status->ironOn = false;
	}else if (itemEfficacy[itemNum] == 75){	//満腹晒し
		status->hStatus -= 20 * efficacyDouble;
		status->stuffedOn = false;
	}else if (itemEfficacy[itemNum] == 76){	//ぶっ飛び褌
		status->tStatus -= 20 * efficacyDouble;
		status->blowOn = false;
	}else if (itemEfficacy[itemNum] == 77){	//ボマー褌
		status->tStatus -= 20 * efficacyDouble;
		status->bomberOn = false;
	}else if (itemEfficacy[itemNum] == 78){	//逆鱗鉢巻
		status->eMStatus -= 40 * efficacyDouble;
		status->wrathOn = false;
	}else if (itemEfficacy[itemNum] == 79){	//反転晒し
		status->hStatus -= 20 * efficacyDouble;
		status->reverseOn = false;
	}else if (itemEfficacy[itemNum] == 80){	//よろよろの足袋
		status->jStatus -= 20 * efficacyDouble;
		status->staggerOn = false;
	}else if (itemEfficacy[itemNum] == 81){	//削り御守り
		status->gStatus -= 20 * efficacyDouble;
		status->reduceOn = false;
	}else if (itemEfficacy[itemNum] == 82){	//ふんわり着物
		status->sMStatus -= 40 * efficacyDouble;
		status->lightOn = false;
	}else if (itemEfficacy[itemNum] == 83){	//我慢手甲
		status->pStatus -= 20 * efficacyDouble;
		status->patienceOn = false;
	}else if (itemEfficacy[itemNum] == 84){	//斬鉄襷
		status->wStatus -= 20 * efficacyDouble;
		status->zantetsuOn = false;
	}else if (itemEfficacy[itemNum] == 85){	//火消しの着物
		status->sMStatus -= 40 * efficacyDouble;
		status->firefightOn = false;
	}else if (itemEfficacy[itemNum] == 86){	//メドゥサ御守り
		status->gStatus -= 20 * efficacyDouble;
		status->medusaOn = false;
	}else if (itemEfficacy[itemNum] == 87){	//増税手甲
		status->pStatus -= 20 * efficacyDouble;
		status->taxOn = false;
	}else if (itemEfficacy[itemNum] == 88){	//猛毒の足袋
		status->jStatus -= 20 * efficacyDouble;
		status->venomOn = false;
	}else if (itemEfficacy[itemNum] == 89){	//取り消し鉢巻
		status->eMStatus -= 40 * efficacyDouble;
		status->cancelOn = false;
	}else if (itemEfficacy[itemNum] == 100){	//ＵＰが２倍
		status->upDoubleOn = false;
	}else if (itemEfficacy[itemNum] == 101){	//効果が２倍
		status->efficacyDoubleOn = false;
	}else if (itemEfficacy[itemNum] == 102){	//達人眼鏡
		status->specialMasterOn = false;
	}else if (itemEfficacy[itemNum] == 103){	//山田の巻物
		status->yamadaScrollOn = false;
	}else if (itemEfficacy[itemNum] == 104){	//お金が２倍
		status->moneyDoubleOn = false;
	}
}

string ItemList::Explanation(		//アイテム解説
		int itemNum
	)
{
	string str;
	if (itemEfficacy[itemNum] >= 0 && itemEfficacy[itemNum] < 10){
		if (itemEfficacy[itemNum] == 0) str = "ぱんち";
		else if (itemEfficacy[itemNum] == 1) str = "きっく";
		else if (itemEfficacy[itemNum] == 2) str = "ぶき";
		else if (itemEfficacy[itemNum] == 3) str = "ぶきなげ";
		else if (itemEfficacy[itemNum] == 4) str = "すばやさ";
		else if (itemEfficacy[itemNum] == 5) str = "ばね";
		else if (itemEfficacy[itemNum] == 6) str = "ぼうぎょ";
		else if (itemEfficacy[itemNum] == 7) str = "うたれづよさ";
		else if (itemEfficacy[itemNum] == 8) str = "きりょくＭＡＸ";
		else if (itemEfficacy[itemNum] == 9) str = "たいりょくＭＡＸ";
		str.append("＋");
		if (itemEfficacy[itemNum] < 8){
			if (itemPrice[itemNum] == 150) str.append("１０");
			else if (itemPrice[itemNum] == 500) str.append("３０");
		}else{
			if (itemPrice[itemNum] == 150) str.append("２０");
			else if (itemPrice[itemNum] == 500) str.append("６０");
		}
	}else if (itemEfficacy[itemNum] == 10){		//気力回復
		str = "きりょく";
		int j;
		string strr;
		string thisString;
		char statuschar[10];
		j = itemPrice[itemNum] * 2;
		sprintf(statuschar, "%d0", j % 10);
		strr = statuschar;
		thisString = statuschar;
		j = j / 10;
		for (int k = 0;k < 7;k++){
			if (j > 0){
				sprintf(statuschar, "%d0", j % 10);
				strr = statuschar;
				j = j / 10;
				strr.append(thisString);
				thisString = strr;
			}else{
				break;
			}
		}
		str.append(strr);
		str.append("かいふく");
		if (itemProperty[itemNum] == 1) str.append("　　ていくあうと");
	}else if (itemEfficacy[itemNum] == 11){		//体力回復
		str = "たいりょく";
		int j;
		string strr;
		string thisString;
		char statuschar[10];
		j = itemPrice[itemNum];
		sprintf(statuschar, "%d0", j % 10);
		strr = statuschar;
		thisString = statuschar;
		j = j / 10;
		for (int k = 0;k < 7;k++){
			if (j > 0){
				sprintf(statuschar, "%d0", j % 10);
				strr = statuschar;
				j = j / 10;
				strr.append(thisString);
				thisString = strr;
			}else{
				break;
			}
		}
		str.append(strr);
		str.append("かいふく");
		if (itemProperty[itemNum] == 1) str.append("　　ていくあうと");
	}else if (itemEfficacy[itemNum] == 12){		//宿屋
		str = "きりょくたいりょく　かんぜんかいふく";
	}else if (itemEfficacy[itemNum] == 13){		//ふしぎなくすり
		str = "ふしぎなこうかが　えられるぞ！";
	}else if (itemEfficacy[itemNum] == 14){		//体力気力回復
		str = "きりょくたいりょく";
		int j;
		string strr;
		string thisString;
		char statuschar[10];
		j = itemPrice[itemNum] / 2;
		sprintf(statuschar, "%d0", j % 10);
		strr = statuschar;
		thisString = statuschar;
		j = j / 10;
		for (int k = 0;k < 7;k++){
			if (j > 0){
				sprintf(statuschar, "%d0", j % 10);
				strr = statuschar;
				j = j / 10;
				strr.append(thisString);
				thisString = strr;
			}else{
				break;
			}
		}
		str.append(strr);
		str.append("かいふく");
		if (itemProperty[itemNum] == 1) str.append("　　ていくあうと");
	}else if (itemEfficacy[itemNum] == 15){		//全員体力回復
		str = "ぜんいんのたいりょく";
		int j;
		string strr;
		string thisString;
		char statuschar[10];
		j = itemPrice[itemNum] / 2;
		sprintf(statuschar, "%d0", j % 10);
		strr = statuschar;
		thisString = statuschar;
		j = j / 10;
		for (int k = 0;k < 7;k++){
			if (j > 0){
				sprintf(statuschar, "%d0", j % 10);
				strr = statuschar;
				j = j / 10;
				strr.append(thisString);
				thisString = strr;
			}else{
				break;
			}
		}
		str.append(strr);
		str.append("かいふく");
		if (itemProperty[itemNum] == 1) str.append("　　ていくあうと");
	}else if (itemEfficacy[itemNum] == 50){	//スノー雪駄装備
		str = "すばやさ＋２０";
	}else if (itemEfficacy[itemNum] == 51){	//スパイク雪駄装備
		str = "すばやさ＋２０";
	}else if (itemEfficacy[itemNum] == 52){	//駱駝の脚半装備
		str = "きっく＋２０";
	}else if (itemEfficacy[itemNum] == 53){	//河童の脚半装備
		str = "きっく＋２０";
	}else if (itemEfficacy[itemNum] == 54){	//すけすけの足袋装備
		str = "ばね＋２０";
	}else if (itemEfficacy[itemNum] == 55){	//魔法の着物装備
		str = "たいりょくＭＡＸ＋４０";
	}else if (itemEfficacy[itemNum] == 56){	//三吉御守り装備
		str = "ぼうぎょ＋２０";
	}else if (itemEfficacy[itemNum] == 57){	//メリケン手甲装備
		str = "ぱんち＋２０";
	}else if (itemEfficacy[itemNum] == 58){	//くっつき襷装備
		str = "ぶき＋２０";
	}else if (itemEfficacy[itemNum] == 59){	//柔褌装備
		str = "ぶきなげ＋２０";
	}else if (itemEfficacy[itemNum] == 60){	//クーラー晒し装備
		str = "うたれづよさ＋２０";
	}else if (itemEfficacy[itemNum] == 61){	//ドレイン鉢巻装備
		str = "きりょくＭＡＸ＋４０";
	}else if (itemEfficacy[itemNum] == 62){	//棘棘晒し装備
		str = "うたれづよさ＋２０";
	}else if (itemEfficacy[itemNum] == 63){	//会心襷装備
		str = "ぶき＋２０";
	}else if (itemEfficacy[itemNum] == 64){	//カンフー脚半装備
		str = "きっく＋２０";
	}else if (itemEfficacy[itemNum] == 65){	//痺れ褌装備
		str = "ぶきなげ＋２０";
	}else if (itemEfficacy[itemNum] == 66){	//天狗の足袋装備
		str = "ばね＋２０";
	}else if (itemEfficacy[itemNum] == 67){	//魔神の手甲装備
		str = "ぱんち＋２０";
	}else if (itemEfficacy[itemNum] == 68){	//女神の御守り装備
		str = "ぼうぎょ＋２０";
	}else if (itemEfficacy[itemNum] == 69){	//火事場鉢巻
		str = "きりょくＭＡＸ＋４０";
	}else if (itemEfficacy[itemNum] == 70){	//転びの着物装備
		str = "たいりょくＭＡＸ＋４０";
	}else if (itemEfficacy[itemNum] == 71){	//ぬめぬめ雪駄装備
		str = "すばやさ＋２０";
	}else if (itemEfficacy[itemNum] == 72){	//エルボー雪駄装備
		str = "すばやさ＋２０";
	}else if (itemEfficacy[itemNum] == 73){	//うっかり襷装備
		str = "ぶき＋２０";
	}else if (itemEfficacy[itemNum] == 74){	//鉄の脚半装備
		str = "きっく＋２０";
	}else if (itemEfficacy[itemNum] == 75){	//満腹晒し装備
		str = "うたれづよさ＋２０";
	}else if (itemEfficacy[itemNum] == 76){	//ぶっ飛び褌装備
		str = "ぶきなげ＋２０";
	}else if (itemEfficacy[itemNum] == 77){	//ボマー褌装備
		str = "ぶきなげ＋２０";
	}else if (itemEfficacy[itemNum] == 78){	//逆鱗鉢巻
		str = "きりょくＭＡＸ＋４０";
	}else if (itemEfficacy[itemNum] == 79){	//反転晒し
		str = "うたれづよさ＋２０";
	}else if (itemEfficacy[itemNum] == 80){	//よろよろの足袋
		str = "ばね＋２０";
	}else if (itemEfficacy[itemNum] == 81){	//削り御守り
		str = "ぼうぎょ＋２０";
	}else if (itemEfficacy[itemNum] == 82){	//ふんわり着物
		str = "たいりょくＭＡＸ＋４０";
	}else if (itemEfficacy[itemNum] == 83){	//我慢手甲
		str = "ぱんち＋２０";
	}else if (itemEfficacy[itemNum] == 84){	//斬鉄襷装備
		str = "ぶき＋２０";
	}else if (itemEfficacy[itemNum] == 85){	//火消しの着物
		str = "たいりょくＭＡＸ＋４０";
	}else if (itemEfficacy[itemNum] == 86){	//メドゥサ御守り
		str = "ぼうぎょ＋２０";
	}else if (itemEfficacy[itemNum] == 87){	//増税手甲
		str = "ぱんち＋２０";
	}else if (itemEfficacy[itemNum] == 88){	//猛毒の足袋
		str = "ばね＋２０";
	}else if (itemEfficacy[itemNum] == 89){	//取り消し鉢巻
		str = "きりょくＭＡＸ＋４０";
	}else if (itemEfficacy[itemNum] == 100){	//ＵＰが２倍装備
		str = "とくしゅなそうび";
	}else if (itemEfficacy[itemNum] == 101){	//効果が２倍装備
		str = "とくしゅなそうび";
	}else if (itemEfficacy[itemNum] == 102){	//達人眼鏡装備
		str = "とくしゅなそうび";
	}else if (itemEfficacy[itemNum] == 103){	//山田の巻物装備
		str = "とくしゅなそうび";
	}else if (itemEfficacy[itemNum] == 104){	//お金が２倍装備
		str = "とくしゅなそうび";
	}else if (itemEfficacy[itemNum] == 150){		//マップのカーソル
		str = "とくしゅなこうか";
	}else if (itemEfficacy[itemNum] == 151){		//敵のステータス
		str = "とくしゅなこうか";
	}else if (itemEfficacy[itemNum] == 152){		//ＣＯＭが二人
		str = "とくしゅなこうか";
	}else if (itemEfficacy[itemNum] == 153){		//ＣＯＭが三人
		str = "とくしゅなこうか";
	}else if (itemEfficacy[itemNum] == 154){		//一家復活
		str = "とくしゅなこうか";
	}else if (itemEfficacy[itemNum] == 157){		//限定解除
		str = "とくしゅなこうか";
	}else if (itemEfficacy[itemNum] == 158){		//ステータスダウン
		str = "とくしゅなこうか";
	}else if (itemEfficacy[itemNum] == 200){		//すてきなひととき
		str = "すてきなひとときをあじわえる心";
	}else if (itemEfficacy[itemNum] == 250){		//必殺技習得
		str = "ひっさつわざのしょ";
	}else if (itemEfficacy[itemNum] == 201){		//長ドス入手
		str = "やごろうのいのちのどす";
	}else if (itemEfficacy[itemNum] == 202){		//花火入手
		str = "はなびのはいったふくろ";
	}else if (itemEfficacy[itemNum] == 203){		//石ころ入手
		str = "いしころのはいったふくろ";
	}else if (itemEfficacy[itemNum] == 204){		//焙烙玉入手
		str = "おおづつのたま";
	}else{
		str = "";
	}
	return str;
}

//====================================================================
//			ShopList クラスの実装
//====================================================================
ShopList::ShopList(		//アイテム性質
	)
{
/*	Udonya.resize(5);
	Udonya[0].push_back(0);		//うどん
	Udonya[0].push_back(1);		//そば
	Udonya[0].push_back(2);		//いも
*/

	shop.resize(12);		//店種類決定
	
	//店タイプ数決定
	//文蔵の家
	shop[0].resize(1);
	shopName.push_back("ぶんぞうのいえ");

	//饂飩屋
	shop[1].resize(5);
	shopName.push_back("　　うどんや");
	shop[1][0].push_back(0);		//うどん
	shop[1][0].push_back(1);		//そば
	shop[1][0].push_back(2);		//いも

	shop[1][1].push_back(0);		//うどん
	shop[1][1].push_back(3);		//てんぷら

	shop[1][2].push_back(0);		//うどん
	
	shop[1][3].push_back(0);		//うどん
	shop[1][3].push_back(2);		//いも
	shop[1][3].push_back(23);		//もち

	shop[1][4].push_back(2);		//いも
	shop[1][4].push_back(33);		//さらうどん

	//蕎麦屋
	shop[2].resize(5);
	shopName.push_back("　　そばや");
	shop[2][0].push_back(1);		//そば
	shop[2][0].push_back(2);		//いも
	shop[2][0].push_back(3);		//てんぷら
	shop[2][0].push_back(25);		//ひもの
	
	//飯屋
	shop[3].resize(5);
	shopName.push_back("　　めしや");
	shop[3][0].push_back(4);		//めし
	shop[3][0].push_back(5);		//しる
	shop[3][0].push_back(6);		//つけもの
	shop[3][0].push_back(7);		//さかな
	shop[3][0].push_back(23);		//もち
	shop[3][0].push_back(8);		//すし
	
	shop[3][1].push_back(4);		//めし
	shop[3][1].push_back(5);		//しる
	shop[3][1].push_back(6);		//つけもの
	shop[3][1].push_back(2);		//いも
	shop[3][1].push_back(7);		//さかな
	shop[3][1].push_back(26);		//するめ
	
	shop[3][2].push_back(4);		//めし
	shop[3][2].push_back(5);		//しる
	shop[3][2].push_back(6);		//つけもの
	shop[3][2].push_back(7);		//さかな
	shop[3][2].push_back(3);		//てんぷら
	
	shop[3][3].push_back(4);		//めし
	shop[3][3].push_back(5);		//しる
	shop[3][3].push_back(6);		//つけもの
	shop[3][3].push_back(7);		//さかな

	shop[3][4].push_back(4);		//めし
	shop[3][4].push_back(5);		//しる
	shop[3][4].push_back(6);		//つけもの
	shop[3][4].push_back(2);		//いも
	shop[3][4].push_back(7);		//さかな
	shop[3][4].push_back(3);		//てんぷら
	
	//団子屋
	shop[4].resize(5);
	shopName.push_back("　　だんごや");
	shop[4][0].push_back(9);		//だんご
	shop[4][0].push_back(10);		//にぎりめし
	shop[4][0].push_back(11);		//まんじゅう
	
	shop[4][1].push_back(9);		//だんご
	shop[4][1].push_back(10);		//にぎりめし
	shop[4][1].push_back(27);		//くり

	//薬屋
	shop[5].resize(6);
	shopName.push_back("　　くすりや");
	shop[5][0].push_back(13);		//ぬりぐすり
	shop[5][0].push_back(14);		//はりぐすり
	shop[5][0].push_back(15);		//のみぐすり
	shop[5][0].push_back(20);		//はり
	shop[5][0].push_back(22);		//とうじ

	shop[5][1].push_back(13);		//ぬりぐすり
	shop[5][1].push_back(14);		//はりぐすり
	shop[5][1].push_back(15);		//のみぐすり
	shop[5][1].push_back(19);		//しあつ
	shop[5][1].push_back(21);		//やいと
	
	shop[5][2].push_back(13);		//ぬりぐすり
	shop[5][2].push_back(14);		//はりぐすり
	shop[5][2].push_back(15);		//のみぐすり
	shop[5][2].push_back(16);		//とやまのくすり

	shop[5][3].push_back(13);		//ぬりぐすり
	shop[5][3].push_back(14);		//はりぐすり
	shop[5][3].push_back(15);		//のみぐすり
	shop[5][3].push_back(20);		//はり
	shop[5][3].push_back(21);		//やいと

	shop[5][4].push_back(13);		//ぬりぐすり
	shop[5][4].push_back(14);		//はりぐすり
	shop[5][4].push_back(15);		//のみぐすり
	shop[5][4].push_back(17);		//こーらいにんじん
	shop[5][4].push_back(19);		//しあつ

	shop[5][5].push_back(13);		//ぬりぐすり
	shop[5][5].push_back(14);		//はりぐすり
	shop[5][5].push_back(34);		//おらんだくすり
	
	//万屋
	shop[6].resize(10);
	shopName.push_back("　　よろずや");
	shop[6][0].push_back(50);		//もめんのてっこう
	shop[6][0].push_back(201);		//てきのすてーたす
	shop[6][0].push_back(354);		//じゃんぷあっぱー
	shop[6][0].push_back(300);		//まっはぱんち
	shop[6][0].push_back(301);		//まっはきっく
	shop[6][0].push_back(306);		//すくりゅう

	shop[6][1].push_back(52);		//ながいたすき
	shop[6][1].push_back(351);		//すとーんがーど
	shop[6][1].push_back(302);		//まっはたたき
	shop[6][1].push_back(208);		//すてーたすだうん

	shop[6][2].push_back(53);		//えっちうふんどし
	shop[6][2].push_back(59);		//たかいきもの
	shop[6][2].push_back(94);		//てつのきゃはん
	shop[6][2].push_back(406);		//こうだ

	shop[6][3].push_back(58);		//ひのまるはちまき
	shop[6][3].push_back(387);		//たけやりつき
	shop[6][3].push_back(312);		//にんげんへり

	shop[6][4].push_back(51);		//もめんのきゃはん
	shop[6][4].push_back(303);		//まっはきうきう
	shop[6][4].push_back(305);		//まっはふみふみ
	shop[6][4].push_back(381);		//みけんづき
	shop[6][4].push_back(96);		//ぶっとびふんどし

	shop[6][5].push_back(54);		//はばひろせった
	shop[6][5].push_back(57);		//しろいさらし
	shop[6][5].push_back(307);		//にとろあたっく
	shop[6][5].push_back(393);		//あとみっくおとし

	shop[6][6].push_back(56);		//ふつうのおまもり
	shop[6][6].push_back(55);		//あつでのたび
	shop[6][6].push_back(309);		//せんぷうきゃく
	shop[6][6].push_back(24);		//かすてら

	shop[6][7].push_back(253);		//ずたぶくろ
	shop[6][7].push_back(85);		//しびれふんどし
	shop[6][7].push_back(396);		//かんつうしゅーと
	shop[6][7].push_back(347);		//じゃんぷえるぼー
	
	//宿屋
	shop[7].resize(1);
	shopName.push_back("　　やどや");
	shop[7][0].push_back(12);		//とまる

	//謎の店
	shop[8].resize(100);
	shopName.push_back("なぞのみせ");
	shop[8][1].push_back(100);		//よろよろのたび
	shop[8][1].push_back(70);		//すのーせった
	shop[8][1].push_back(26);		//こんぶ

	shop[8][3].push_back(67);		//うーるのさらし
	shop[8][3].push_back(72);		//らくだのきゃはん
	shop[8][3].push_back(349);		//とるねどあたっく

	shop[8][5].push_back(63);		//ごしゃくふんどし
	shop[8][5].push_back(92);		//えるぼーせった
	shop[8][5].push_back(18);		//ふしぎなくすり

	shop[8][8].push_back(107);		//ぞうぜいてっこう
	shop[8][8].push_back(61);		//きぬのきゃはん
	shop[8][8].push_back(65);		//そふとなたび

	shop[8][10].push_back(64);		//じぇっとせった
	shop[8][10].push_back(318);		//はりてすぺしゃる
	shop[8][10].push_back(380);		//くさりすくりゅー

	shop[8][12].push_back(399);		//らいげきかーぶ
	shop[8][12].push_back(91);		//ぬめぬめせった
	shop[8][12].push_back(409);		//ぼでぃぷれす
	shop[8][12].push_back(79);		//やわらふんどし

	shop[8][17].push_back(62);		//ふといたすき
	shop[8][17].push_back(66);		//なりたのおまもり
	shop[8][17].push_back(74);		//すけすけのたび
	shop[8][17].push_back(80);		//くーらーさらし
	shop[8][17].push_back(109);		//とりけしはちまき

	shop[8][24].push_back(60);		//きぬのてっこう
	shop[8][24].push_back(311);		//にんげんどりる
	shop[8][24].push_back(105);		//ひけしのきもの
	shop[8][24].push_back(360);		//とるねーどぱんち

	shop[8][30].push_back(68);		//ねじりはちまき
	shop[8][30].push_back(106);		//めどぅさおまもり
	shop[8][30].push_back(315);		//まっはぱんちⅡ

	shop[8][36].push_back(394);		//にんげんすたんぷ
	shop[8][36].push_back(78);		//くっつきたすき
	shop[8][36].push_back(254);		//おおづつ
	shop[8][36].push_back(88);		//めがみのおまもり

	shop[8][39].push_back(69);		//つむぎのきもの
	shop[8][39].push_back(407);		//ほっぷ
	shop[8][39].push_back(73);		//かっぱのきゃはん
	shop[8][39].push_back(150);		//ＵＰが２ばい

	shop[8][40].push_back(90);		//ころびのきもの
	shop[8][40].push_back(395);		//すらいでぃんぐ
	shop[8][40].push_back(362);		//とさがつを
	shop[8][40].push_back(108);		//もうどくのたび

	shop[8][44].push_back(99);		//はんてんさらし
	shop[8][44].push_back(316);		//まっはきっくⅡ
	shop[8][44].push_back(319);		//どすすぺしゃる
	shop[8][44].push_back(386);		//はわいＳＰ
	shop[8][44].push_back(28);		//あわび

	shop[8][52].push_back(350);		//はいすぴんきっく
	shop[8][52].push_back(397);		//ほえほえしゅーと

	shop[8][56].push_back(77);		//めりけんてっこう
	shop[8][56].push_back(102);		//ふんわりきもの
	shop[8][56].push_back(310);		//わーぷしゅーと
	shop[8][56].push_back(320);		//ずつきすぺしゃる
	shop[8][56].push_back(388);		//かいてんづき

	shop[8][62].push_back(86);		//てんぐのたび
	shop[8][62].push_back(374);		//ＮＹきっく
	shop[8][62].push_back(317);		//すくりゅうⅡ
	shop[8][62].push_back(200);		//まっぷのかーそる

	shop[8][68].push_back(93);		//うっかりたすき
	shop[8][68].push_back(71);		//すぱいくせった
	shop[8][68].push_back(101);		//けずりおまもり

	shop[8][75].push_back(98);		//げきりんはちまき
	shop[8][75].push_back(321);		//あんますぺしゃる
	shop[8][75].push_back(356);		//とるねーどきっく
	shop[8][75].push_back(314);		//じぶんぎょらい
	shop[8][75].push_back(75);		//まほうのきもの

	shop[8][81].push_back(87);		//まじんのてっこう
	shop[8][81].push_back(322);		//へんしんわざ
	shop[8][81].push_back(81);		//どれいんはちまき
	shop[8][81].push_back(151);		//こうかが２ばい

	shop[8][99].push_back(308);		//はいぱーがーど
	shop[8][99].push_back(367);		//しんくうぎり
	shop[8][99].push_back(97);		//ぼまーふんどし
	shop[8][99].push_back(152);		//たつじんめがね

	//賭場
	shop[9].resize(2);
	shopName.push_back("　　　とば");
	shop[9][0].push_back(202);		//ＣＯＭがふたり
	shop[9][0].push_back(154);		//おかねが２ばい
	shop[9][0].push_back(392);		//もずおとし
	shop[9][0].push_back(348);		//じゃんぷぎろちん
	shop[9][0].push_back(408);		//おんそくなげ
	shop[9][0].push_back(31);		//ぎんぎんぜっと
	shop[9][0].push_back(29);		//なおりんなんこう

	shop[9][1].push_back(207);		//げんていかいじょ
	shop[9][1].push_back(204);		//いっかふっかつ
	shop[9][1].push_back(83);		//かいしんたすき
	shop[9][1].push_back(89);		//かじばはちまき
	shop[9][1].push_back(82);		//とげとげさらし
	shop[9][1].push_back(30);		//みなげんき

	//謎の店
	shop[10].resize(1);
	shopName.push_back("　なぞのみせ");
	shop[10][0].push_back(32);		//すっぽんぱわー
	shop[10][0].push_back(84);		//かんふーきゃはん
	shop[10][0].push_back(103);		//がまんてっこう
	shop[10][0].push_back(377);		//きこうは
	shop[10][0].push_back(95);		//まんぷくさらし
	shop[10][0].push_back(104);		//ざんてつたすき
	shop[10][0].push_back(252);		//はなびぶくろ

	//格闘場
	shop[11].resize(1);
	shopName.push_back("　かくとうば");
}
