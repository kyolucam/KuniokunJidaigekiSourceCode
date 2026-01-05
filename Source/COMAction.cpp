#include	"..\Header\StdAfx.h"

#include	"..\Header\COMAction.h"
#include	"..\Header\InitialSetting.h"

//====================================================================
//			COMAction クラスの実装
//====================================================================
COMAction::COMAction(
		Chara *chara,
		Stage *stg,
		StringChara *stcha,		//文字
		Speech *spc,			//台詞データ
		string &COMDataName,		//ＣＰＵの名前データ
		vector<short> &COMData
	)
{
	this->chara = chara;
	this->stg = stg;
	this->stcha = stcha;
	this->spc = spc;
	this->COMDataName = COMDataName;
	this->COMData = COMData;
	targetChara = NULL;
	weaponChara = NULL;
	mostJumpHeight = 0.0;
	mostDushJumpHeight = 0.0;
	mostDushHeighJumpHeight = 0.0;
	mostJumpLength = 0.0;
	mostDushJumpLength = 0.0;
	mostDushHeighJumpLength = 0.0;
	closeRangeOn = false;
	nearRangeOn = false;
	middleRangeOn = false;
	farRangeOn = false;
	enemyRangeOn = false;
	nearEnemyX = 0;
	nearEnemyY = 0;
	jumpRangeOn = false;
	activeTime = 0;
	attackTime = 0;
	movePattern = 0;
	actionPattern = 0;
	jumpStart = false;
	wallXTime = 0;
	wallTime = 0;
	backTime = 0;
	takeCount = 0;
	speakCount = 0;
	comOn = false;
	spchas = NULL;
	tactics = 0;			//戦術
	tacticsTime = 0;		//戦術時間
	tacticsEndCall = false;
	jumpMode = 0;		//ジャンプパターン
	jumpModeOn = false;
	jumpTime = 0;
	moveMode = 0;		//移動パターン
	moveModeOn = false;
	moveTime = 0;
	GuardType = 0;
	attackSucceed = false;
	backY = 0;
	emotion = 0;
	bringWeapon = 0;
	favoriteWeapon = 0;
	emotionTime = 0;
	targetTime = 0;
	closeTime = 0;
	speechOff = false;
	dangerousAreaOn = false;
	cliffJumpOn = false;
	targetOperations = 0;
	styleOperations = 0;
	speedOperations = 0;
	weaponOperations = 0;
	obedienceOn = false;
	rndRange = 0;
	deleteCount = 1200;
	specialTime = 0;
	backX = 0.0;
	walloutOn = false;
	anotherwalloutOn = false;
	secondTargetOn = false;
	secondTargetAreaX = 0;
	secondTargetAreaY = 0;
	secondTargetZ = 0.0;
	secondTargetXdirec = 0;
	secondTargetYdirec = 0;
	searchTime = 0;
	recklesschange = false;
	mostshortCall = false;
	forbidJump = false;
	// 高さが 11 ﾄﾞｯﾄ のフォントを作成
//	m_Text.InitFont(g_pD3DDevice, 11);
}

//標的キャラ取得
COMAction::TargetGet(
		Chara *targetChara
	)
{
	this->targetChara = targetChara;
}

//他のキャラ情報取得
COMAction::OtherCharaGet(
		Chara *otherChara
	)
{
	if (otherChara != chara) this->otherChara.push_back(otherChara);
}

//背景座標取得
COMAction::BackXGet(
		double backX
	)
{
	this->backX = backX;
}

//キャラの行動
COMAction::Move(
	)
{
	chara->inpc->x = 0;
	chara->inpc->xPush = 0;
	chara->inpc->xPull = 0;
	chara->inpc->y = 0;
	chara->inpc->yPush = 0;
	chara->inpc->yPull = 0;
	chara->inpc->xBack = 0;
	chara->inpc->xBackPush = 0;
	chara->inpc->xBackPull = 0;
	chara->inpc->yBack = 0;
	chara->inpc->yBackPush = 0;
	chara->inpc->yBackPull = 0;
	chara->inpc->punch = 0;
	chara->inpc->punchPush = 0;
	chara->inpc->punchPull = 0;
	chara->inpc->kick = 0;
	chara->inpc->kickPush = 0;
	chara->inpc->kickPull = 0;
	chara->inpc->start = 0;								// スタート情報を取得
	chara->inpc->startPush = 0;							// スタート情報を取得
	chara->inpc->startPull = 0;							// スタート情報を取得
	chara->inpc->select = 0;								// セレクト情報を取得
	chara->inpc->selectPush = 0;							// セレクト情報を取得
	chara->inpc->selectPull = 0;							// セレクト情報を取得
	for (int i = 0;i < chara->inpc->special.size();i++){
		chara->inpc->special[i] = 0;
	}
	for (int i = 0;i < chara->inpc->specialPush.size();i++){
		chara->inpc->specialPush[i] = 0;
	}
	for (int i = 0;i < chara->inpc->specialPull.size();i++){
		chara->inpc->specialPull[i] = 0;
	}

	//最高点計算
	mostJumpHeight = 0.0;
	mostDushJumpHeight = 0.0;
	mostDushHeighJumpHeight = 0.0;
	mostJumpLength = 0.0;
	mostDushJumpLength = 0.0;
	mostDushHeighJumpLength = 0.0;
	double i = 8.0 + chara->status->jStatus / 60.0;
	while (i > 0.0){
		mostJumpHeight += i;
		mostJumpLength += 1.75 + chara->status->aStatus / 60.0;
		i -= chara->status->gravAcc;
	}
	i = (8.0 + chara->status->jStatus / 60.0) * 1.2;
	while (i > 0.0){
		mostDushJumpHeight += i;
		mostDushJumpLength += (1.75 + chara->status->aStatus / 60.0) * 2.0;
		i -= chara->status->gravAcc;
	}
	i = (8.0 + chara->status->jStatus / 60.0) * 1.44;
	while (i > 0.0){
		mostDushHeighJumpHeight += i;
		mostDushHeighJumpLength += (1.75 + chara->status->aStatus / 60.0) * 2.0;
		i -= chara->status->gravAcc;
	}
	
	wallXOn = false;
	wallYOn = false;
	if (chara->status->z - chara->status->topographyZ - chara->status->floatZ == 0.0) cliffJumpOn = false;
	forbidJump = false;
	
	if (takeCount > 0) takeCount--;
	if (speakCount > 0) speakCount--;
	
	//後ずさり時間
	if (backTime > 0) backTime--;
	else if (backTime < 0) backTime++;


	
	//感情変化
	if (chara->status->depressiveCount >= 10 - COMData[DEPRESSIVE] * 2){	//落ち込み
		emotion = 36;
		emotionTime = 2700;
		tacticsTime = 0;
		targetTime = 0;
		chara->status->depressiveCount -= 14;
	}
	if (chara->status->angryCount >= 9 - COMData[ANGRY] * 2){		//怒り
		emotion = 18;
		emotionTime = 2700;
		tacticsTime = 0;
		targetTime = 0;
		chara->status->angryCount -= 14;
	}
	if (chara->status->wrathy){		//逆鱗効果
		emotion = 18;
		emotionTime = 2700;
		tacticsTime = 0;
		targetTime = 0;
		chara->status->wrathy = false;
	}
	
	//作戦追従判定
	if (activeTime == 0){
		if (COMData[PERSONALITY] == 0){								//自分勝手
			if (emotion == 0) obedienceOn = false;	//平常時
			else if (emotion == 18) obedienceOn = false;	//怒り
			else obedienceOn = false;	//落ち込み
		}else if (COMData[PERSONALITY] == 1){						//わがまま
			if (emotion == 0) obedienceOn = false;	//平常時
			else if (emotion == 18) obedienceOn = false;	//怒り
			else obedienceOn = true;	//落ち込み
		}else if (COMData[PERSONALITY] == 2){						//気分屋
			if (emotion == 0) obedienceOn = true;	//平常時
			else if (emotion == 18) obedienceOn = false;	//怒り
			else obedienceOn = false;	//落ち込み
		}else if (COMData[PERSONALITY] == 3){						//やる時はやる
			if (emotion == 0) obedienceOn = false;	//平常時
			else if (emotion == 18) obedienceOn = true;	//怒り
			else obedienceOn = false;	//落ち込み
		}else if (COMData[PERSONALITY] == 4){						//ガラスのハート
			if (emotion == 0) obedienceOn = true;	//平常時
			else if (emotion == 18) obedienceOn = true;	//怒り
			else obedienceOn = false;	//落ち込み
		}else if (COMData[PERSONALITY] == 5){						//よく分からない
			if (emotion == 0) obedienceOn = false;	//平常時
			else if (emotion == 18) obedienceOn = true;	//怒り
			else obedienceOn = true;	//落ち込み
		}else if (COMData[PERSONALITY] == 6){						//怒ると危険
			if (emotion == 0) obedienceOn = true;	//平常時
			else if (emotion == 18) obedienceOn = false;	//怒り
			else obedienceOn = true;	//落ち込み
		}else if (COMData[PERSONALITY] == 7){						//協力的
			if (emotion == 0) obedienceOn = true;	//平常時
			else if (emotion == 18) obedienceOn = true;	//怒り
			else obedienceOn = true;	//落ち込み
		}
		if (!obedienceOn){	//たまに従う
			if (!duelOn){
				rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
				if (rnd == 0) obedienceOn = true;
			}else{		//仲間攻撃
				if (COMData[RELATIONSHIP] == 0){		//人間不信
					rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
					if (rnd == 0) obedienceOn = true;
				}else if (COMData[RELATIONSHIP] == 1){		//つかず離れず
					rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
					if (rnd > 0) obedienceOn = true;
				}else if (COMData[RELATIONSHIP] == 2){		//べったり
					rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
					if (rnd > 0) obedienceOn = true;
				}
			}
		}
	}
	
	//不意突かれ
	if (chara->status->sufferStatus && targetChara && chara->status->sufferStatus != targetChara->status){
		rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
		str = chara->status->charaName;
		str.append("「");
		str.append(spc->speechString[28 + rnd]);
		if (spchas) delete spchas;
		spchas = new SpeakChara(stcha, str);
		speakCount = 300;
		speechSound[28 + rnd]->play(chara->status->screenX + chara->status->width, chara->status->y, chara->status->z, chara->status->moveX, chara->status->moveY, chara->status->moveZ, false);
		if (COMData[TARGET + emotion] == 5) rnd = (int)(rand() * (1 + COMData[CHANGE + emotion] * 2) / (1.0 + RAND_MAX));	//ターゲット変更発生憎い奴狙い
		else rnd = (int)(rand() * (3 + COMData[CHANGE + emotion] * 4) / (1.0 + RAND_MAX));	//ターゲット変更発生
		if (rnd > 0 && targetTime != 0) chara->status->sufferStatus = NULL;
	}else{
		chara->status->sufferStatus = NULL;
	}

	//ターゲットの変更
	bool targetDelete = true;
//	bool noTarget = true;
	for (int i = 0;i < otherChara.size();i++){
		if (otherChara[i] == targetChara && !otherChara[i]->status->loseOn && !otherChara[i]->status->freezeOn) targetDelete = false;
	}
	short targetNum = 0;	//ターゲット数
	short sankichiNum = 0;	//三吉数
	for (int i = 0;i < otherChara.size();i++){
		if (otherChara[i]->status->weaponType == 1 && !otherChara[i]->status->loseOn && !otherChara[i]->status->freezeOn && (chara->status->party == 0 || 		//全ターゲット
		(!duelOn && ((chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
		(chara->status->party < 0 && otherChara[i]->status->party >= 0))) || 		//敵が味方をターゲット
		(duelOn && ((chara->status->party != otherChara[i]->status->party) || 		//果し合い敵攻撃
		(!obedienceOn && duelPartyHit && otherChara[i]->status->weaponType == 1)))		//果し合い仲間攻撃
		)){
			targetNum++;
			if (!otherChara[i]->status->sankichiOn) sankichiNum++;
		}
	}
	bool sankichiOn = false;
	if (targetNum > 0 && sankichiNum == 0) sankichiOn = true;
	if (targetDelete) targetChara = NULL;
	if ((targetTime == 0 || chara->status->sufferStatus || !targetChara) && (attackPattern != -114 || (attackPattern == -114 && chara->status->attackType == -114)) && chara->status->attackType != 117 && chara->status->attackType != 124 && chara->status->attackWait != 124 && chara->status->attackType != 139 && chara->status->attackType != -139){
		rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
		if (rnd == 0 && duelOn && duelType == 1 && chara->status->party >= 0){		//連続撃破雑魚狙い
			double distance;
			bool distanceOn = false;
			double thisDistance;
			for (int i = 0;i < otherChara.size();i++){
				if (otherChara[i]->status->weaponType == 1 && !otherChara[i]->status->loseOn && !otherChara[i]->status->freezeOn && (!otherChara[i]->status->sankichiOn || sankichiOn) && 
				otherChara[i]->status->party < 0){		//全ターゲット
					thisDistance = fabs(otherChara[i]->status->x + otherChara[i]->status->y + otherChara[i]->status->z - chara->status->x - chara->status->y - chara->status->z);
					if (!distanceOn || thisDistance < distance){
						targetChara = otherChara[i];
						distanceOn = true;
						distance = thisDistance;
					}
				}
			}
		}else if (((!obedienceOn || targetOperations == 0) && COMData[TARGET + emotion] == 0) || (obedienceOn && targetOperations == 1)){	//近い奴
			double distance;
			bool distanceOn = false;
			double thisDistance;
			for (int i = 0;i < otherChara.size();i++){
				if (otherChara[i]->status->weaponType == 1 && !otherChara[i]->status->loseOn && !otherChara[i]->status->freezeOn && (!otherChara[i]->status->sankichiOn || sankichiOn) && (chara->status->party == 0 || 		//全ターゲット
				(!duelOn && ((chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
				(chara->status->party < 0 && otherChara[i]->status->party >= 0))) || 		//敵が味方をターゲット
				(duelOn && ((chara->status->party != otherChara[i]->status->party) || 		//果し合い敵攻撃
				(!obedienceOn && duelPartyHit && otherChara[i]->status->weaponType == 1)))		//果し合い仲間攻撃
				)){
					thisDistance = fabs(otherChara[i]->status->x + otherChara[i]->status->y + otherChara[i]->status->z - chara->status->x - chara->status->y - chara->status->z);
					if (!distanceOn || thisDistance < distance){
						targetChara = otherChara[i];
						distanceOn = true;
						distance = thisDistance;
					}
				}
			}
		}else if (((!obedienceOn || targetOperations == 0) && COMData[TARGET + emotion] == 1) || (obedienceOn && targetOperations == 2)){	//弱い奴
			int strength;
			bool strengthOn = false;
			int thisStrength;
			for (int i = 0;i < otherChara.size();i++){
				if (otherChara[i]->status->weaponType == 1 && !otherChara[i]->status->loseOn && !otherChara[i]->status->freezeOn && (!otherChara[i]->status->sankichiOn || sankichiOn) && (chara->status->party == 0 || 		//全ターゲット
				(!duelOn && ((chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
				(chara->status->party < 0 && otherChara[i]->status->party >= 0))) || 		//敵が味方をターゲット
				(duelOn && ((chara->status->party != otherChara[i]->status->party) || 		//果し合い敵攻撃
				(!obedienceOn && duelPartyHit && otherChara[i]->status->weaponType == 1)))		//果し合い仲間攻撃
				)){
					thisStrength = otherChara[i]->status->sStatus + otherChara[i]->status->eStatus;
					if (!strengthOn || thisStrength < strength){
						targetChara = otherChara[i];
						strengthOn = true;
						strength = thisStrength;
					}else if (thisStrength == strength){
						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (rnd == 0){
							targetChara = otherChara[i];
							strength = thisStrength;
						}
					}
				}
			}
		}else if (((!obedienceOn || targetOperations == 0) && COMData[TARGET + emotion] == 2) || (obedienceOn && targetOperations == 3)){	//同じ奴
			enemyNum.clear();
			for (int i = 0;i < otherChara.size();i++){		//敵数取得
				if (otherChara[i]->status->weaponType == 1 && !otherChara[i]->status->loseOn && !otherChara[i]->status->freezeOn && (!otherChara[i]->status->sankichiOn || sankichiOn) && 
				((!duelOn && ((chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
				(chara->status->party < 0 && otherChara[i]->status->party >= 0))) || 		//敵が味方をターゲット
				(duelOn && ((chara->status->party != otherChara[i]->status->party) || 		//果し合い敵攻撃
				(!obedienceOn && duelPartyHit && otherChara[i]->status->weaponType == 1)))		//果し合い仲間攻撃
				))
					enemyNum.push_back(i);
			}
			partyNum.clear();
			for (int i = 0;i < otherChara.size();i++){		//味方数取得
				if (otherChara[i]->status->weaponType == 1 && !otherChara[i]->status->loseOn && !otherChara[i]->status->freezeOn && (!otherChara[i]->status->sankichiOn || sankichiOn) && 
//				((chara->status->party > 0 && otherChara[i]->status->party > 0) || 
//				(chara->status->party < 0 && otherChara[i]->status->party < 0)))
				((!duelOn && ((chara->status->party > 0 && otherChara[i]->status->party > 0) || 
				(chara->status->party < 0 && otherChara[i]->status->party < 0))) || 
				(duelOn && chara->status->party == otherChara[i]->status->party)
				))
					partyNum.push_back(i);
			}
			//条件満たさなければランダム
			if (chara->status->party == 0 || enemyNum.size() <= 1 || partyNum.size() == 0){
				charaNum.clear();
				for (int i = 0;i < otherChara.size();i++){
					if (otherChara[i]->status->weaponType == 1 && !otherChara[i]->status->loseOn && !otherChara[i]->status->freezeOn && (!otherChara[i]->status->sankichiOn || sankichiOn) && (chara->status->party == 0 || 		//全ターゲット
//					(chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
//					(chara->status->party < 0 && otherChara[i]->status->party >= 0)))		//敵が味方をターゲット
					(!duelOn && ((chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
					(chara->status->party < 0 && otherChara[i]->status->party >= 0))) || 		//敵が味方をターゲット
					(duelOn && ((chara->status->party != otherChara[i]->status->party) || 		//果し合い敵攻撃
					(!obedienceOn && duelPartyHit && otherChara[i]->status->weaponType == 1)))		//果し合い仲間攻撃
					))
						charaNum.push_back(i);
				}
				if (charaNum.size() > 0){
					rnd = (int)(rand() * charaNum.size() / (1.0 + RAND_MAX));
					targetChara = otherChara[charaNum[rnd]];
				}
			}else{
				rnd = (int)(rand() * partyNum.size() / (1.0 + RAND_MAX));
				double distance;
				bool distanceOn = false;
				double thisDistance;
				for (int i = 0;i < enemyNum.size();i++){
					thisDistance = fabs(otherChara[enemyNum[i]]->status->x + otherChara[enemyNum[i]]->status->y + otherChara[enemyNum[i]]->status->z - otherChara[partyNum[rnd]]->status->x - otherChara[partyNum[rnd]]->status->y - otherChara[partyNum[rnd]]->status->z);
					if (!distanceOn || thisDistance < distance){
						targetChara = otherChara[enemyNum[i]];
						distanceOn = true;
						distance = thisDistance;
					}
				}
			}
		}else if (((!obedienceOn || targetOperations == 0) && COMData[TARGET + emotion] == 3) || (obedienceOn && targetOperations == 4)){	//強い奴
			int strength;
			bool strengthOn = false;
			int thisStrength;
			for (int i = 0;i < otherChara.size();i++){
				if (otherChara[i]->status->weaponType == 1 && !otherChara[i]->status->loseOn && !otherChara[i]->status->freezeOn && (!otherChara[i]->status->sankichiOn || sankichiOn) && (chara->status->party == 0 || 		//全ターゲット
//				(chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
//				(chara->status->party < 0 && otherChara[i]->status->party >= 0))){		//敵が味方をターゲット
				(!duelOn && ((chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
				(chara->status->party < 0 && otherChara[i]->status->party >= 0))) || 		//敵が味方をターゲット
				(duelOn && ((chara->status->party != otherChara[i]->status->party) || 		//果し合い敵攻撃
				(!obedienceOn && duelPartyHit && otherChara[i]->status->weaponType == 1)))		//果し合い仲間攻撃
				)){
					thisStrength = otherChara[i]->status->sStatus + otherChara[i]->status->eStatus;
					if (!strengthOn || thisStrength > strength){
						targetChara = otherChara[i];
						strengthOn = true;
						strength = thisStrength;
					}else if (thisStrength == strength){
						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (rnd == 0){
							targetChara = otherChara[i];
							strength = thisStrength;
						}
					}
				}
			}
		}else if (((!obedienceOn || targetOperations == 0) && COMData[TARGET + emotion] == 4) || (obedienceOn && targetOperations == 5)){	//違う奴
			enemyNum.clear();
			for (int i = 0;i < otherChara.size();i++){		//敵数取得
				if (otherChara[i]->status->weaponType == 1 && !otherChara[i]->status->loseOn && !otherChara[i]->status->freezeOn && (!otherChara[i]->status->sankichiOn || sankichiOn) && 
//				((chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
//				(chara->status->party < 0 && otherChara[i]->status->party >= 0)))		//敵が味方をターゲット
				((!duelOn && ((chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
				(chara->status->party < 0 && otherChara[i]->status->party >= 0))) || 		//敵が味方をターゲット
				(duelOn && ((chara->status->party != otherChara[i]->status->party) || 		//果し合い敵攻撃
				(!obedienceOn && duelPartyHit && otherChara[i]->status->weaponType == 1)))		//果し合い仲間攻撃
				))
					enemyNum.push_back(i);
			}
			partyNum.clear();
			for (int i = 0;i < otherChara.size();i++){		//味方数取得
				if (otherChara[i]->status->weaponType == 1 && !otherChara[i]->status->loseOn && !otherChara[i]->status->freezeOn && (!otherChara[i]->status->sankichiOn || sankichiOn) && 
//				((chara->status->party > 0 && otherChara[i]->status->party > 0) || 		//味方が敵をターゲット
//				(chara->status->party < 0 && otherChara[i]->status->party < 0)))		//敵が味方をターゲット
				((!duelOn && ((chara->status->party > 0 && otherChara[i]->status->party > 0) || 
				(chara->status->party < 0 && otherChara[i]->status->party < 0))) || 
				(duelOn && chara->status->party == otherChara[i]->status->party)
				))
					partyNum.push_back(i);
			}
			//条件満たさなければ近い奴
			if (chara->status->party == 0 || enemyNum.size() <= 1 || partyNum.size() == 0){
				double distance;
				bool distanceOn = false;
				double thisDistance;
				for (int i = 0;i < otherChara.size();i++){
					if (otherChara[i]->status->weaponType == 1 && !otherChara[i]->status->loseOn && !otherChara[i]->status->freezeOn && (!otherChara[i]->status->sankichiOn || sankichiOn) && (chara->status->party == 0 || 		//全ターゲット
//					(chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
//					(chara->status->party < 0 && otherChara[i]->status->party >= 0))){		//敵が味方をターゲット
					(!duelOn && ((chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
					(chara->status->party < 0 && otherChara[i]->status->party >= 0))) || 		//敵が味方をターゲット
					(duelOn && ((chara->status->party != otherChara[i]->status->party) || 		//果し合い敵攻撃
					(!obedienceOn && duelPartyHit && otherChara[i]->status->weaponType == 1)))		//果し合い仲間攻撃
					)){
						thisDistance = fabs(otherChara[i]->status->x + otherChara[i]->status->y + otherChara[i]->status->z - chara->status->x - chara->status->y - chara->status->z);
						if (!distanceOn || thisDistance < distance){
							targetChara = otherChara[i];
							distanceOn = true;
							distance = thisDistance;
						}
					}
				}
			}else{
				rnd = (int)(rand() * partyNum.size() / (1.0 + RAND_MAX));
				double distance;
				bool distanceOn = false;
				double thisDistance;
				for (int i = 0;i < enemyNum.size();i++){
					thisDistance = fabs(otherChara[enemyNum[i]]->status->x + otherChara[enemyNum[i]]->status->y + otherChara[enemyNum[i]]->status->z - otherChara[partyNum[rnd]]->status->x - otherChara[partyNum[rnd]]->status->y - otherChara[partyNum[rnd]]->status->z);
					if (!distanceOn || thisDistance > distance){
						targetChara = otherChara[enemyNum[i]];
						distanceOn = true;
						distance = thisDistance;
					}
				}
			}
		}else if (COMData[TARGET + emotion] == 5){	//憎い奴
			if (chara->status->sufferStatus && chara->status->sufferStatus->weaponType == 1 && !chara->status->sufferStatus->loseOn && !chara->status->sufferStatus->freezeOn && 
			(chara->status->party == 0 || 		//全ターゲット
//			(chara->status->party > 0 && chara->status->sufferStatus->party <= 0) || 		//味方が敵をターゲット
//			(chara->status->party < 0 && chara->status->sufferStatus->party >= 0))){		//敵が味方をターゲット
			(!duelOn && ((chara->status->party > 0 && chara->status->sufferStatus->party <= 0) || 		//味方が敵をターゲット
			(chara->status->party < 0 && chara->status->sufferStatus->party >= 0))) || 		//敵が味方をターゲット
			(duelOn && ((chara->status->party != chara->status->sufferStatus->party) || 		//果し合い敵攻撃
			(!obedienceOn && duelPartyHit && chara->status->sufferStatus->weaponType == 1)))		//果し合い仲間攻撃
			)){
				for (int i = 0;i < otherChara.size();i++){
					if (otherChara[i]->status == chara->status->sufferStatus) targetChara = otherChara[i];
				}
			}else if (!targetChara){
				double distance;
				bool distanceOn = false;
				double thisDistance;
				for (int i = 0;i < otherChara.size();i++){
					if (otherChara[i]->status->weaponType == 1 && !otherChara[i]->status->loseOn && !otherChara[i]->status->freezeOn && (!otherChara[i]->status->sankichiOn || sankichiOn) && (chara->status->party == 0 || 		//全ターゲット
//					(chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
//					(chara->status->party < 0 && otherChara[i]->status->party >= 0))){		//敵が味方をターゲット
					(!duelOn && ((chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
					(chara->status->party < 0 && otherChara[i]->status->party >= 0))) || 		//敵が味方をターゲット
					(duelOn && ((chara->status->party != otherChara[i]->status->party) || 		//果し合い敵攻撃
					(!obedienceOn && duelPartyHit && otherChara[i]->status->weaponType == 1)))		//果し合い仲間攻撃
					)){
						thisDistance = fabs(otherChara[i]->status->x + otherChara[i]->status->y + otherChara[i]->status->z - chara->status->x - chara->status->y - chara->status->z);
						if (!distanceOn || thisDistance < distance){
							targetChara = otherChara[i];
							distanceOn = true;
							distance = thisDistance;
						}
					}
				}
			}
		}else if (COMData[TARGET + emotion] == 6){	//ランダム
			charaNum.clear();
			for (int i = 0;i < otherChara.size();i++){
				if (otherChara[i]->status->weaponType == 1 && !otherChara[i]->status->loseOn && !otherChara[i]->status->freezeOn && (!otherChara[i]->status->sankichiOn || sankichiOn) && (chara->status->party == 0 || 		//全ターゲット
//				(chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
//				(chara->status->party < 0 && otherChara[i]->status->party >= 0)))		//敵が味方をターゲット
				(!duelOn && ((chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
				(chara->status->party < 0 && otherChara[i]->status->party >= 0))) || 		//敵が味方をターゲット
				(duelOn && ((chara->status->party != otherChara[i]->status->party) || 		//果し合い敵攻撃
				(!obedienceOn && duelPartyHit && otherChara[i]->status->weaponType == 1)))		//果し合い仲間攻撃
				))
					charaNum.push_back(i);
			}
			if (charaNum.size() > 0){
				rnd = (int)(rand() * charaNum.size() / (1.0 + RAND_MAX));
				targetChara = otherChara[charaNum[rnd]];
			}
		}
		targetTime = (int)(rand() * COMData[CHANGE + emotion] * 150 / (1.0 + RAND_MAX)) + 60 + COMData[CHANGE + emotion] * 150;
	}
	if (targetChara && (targetChara->status->weaponType > 1 || targetChara->status->loseOn)){
		char chaa[20];
		char chaaa[20];
		sprintf(chaa, "手前　%d", 1175);
		sprintf(chaaa, "枠　%d", 46);
		MessageBox(NULL,chaa,chaaa,MB_OK);
	}

	//現ターゲット維持時間
	targetTime--;
	if (targetTime <= 0) targetTime = 0;
	closeTime--;
	if (closeTime <= 0) closeTime = 0;


	jumpStart = false;
	if (targetChara && targetChara->status->hitType != 25 && targetChara->status->hitType != 26 && !targetChara->status->battleOff && 
	!chara->status->battleOff && chara->status->hitType != 25 && chara->status->hitType != 26 && chara->status->hitType != 27 && !chara->status->talkOn){
	
	//射程範囲判定
	//接近
	double weaponX;
	if (chara->status->takeWeaponType == 2){		//戸板
		weaponX = 17.0;
	}else if (chara->status->takeWeaponType == 3){			//桶
		weaponX = 13.0;
	}else if (chara->status->takeWeaponType == 4){			//切り株
		weaponX = 11.0;
	}else if (chara->status->takeWeaponType == 5){			//岩
		weaponX = 13.0;
	}else if (chara->status->takeWeaponType == 6){			//大八車
		weaponX = 23.0;
	}else if (chara->status->takeWeaponType == 11){		//石ころ
		weaponX = 5.0;
	}else if (chara->status->takeWeaponType == 12){		//長ドス
		weaponX = 14.0;
	}else if (chara->status->takeWeaponType == 13){		//竹やり
		weaponX = 19.0;
	}else if (chara->status->takeWeaponType == 14){		//寸鉄
		weaponX = 7.0;
	}else if (chara->status->takeWeaponType == 15){		//分銅鎖
		weaponX = 19.0;
	}else if (chara->status->takeWeaponType == 16){		//焙烙玉
		weaponX = 9.0;
	}else if (chara->status->takeWeaponType == 17){		//花火
		weaponX = 9.0;
	}else{			//素手
		weaponX = 9.0;
	}
	//至近距離
	if (targetChara->status->x - chara->status->x <= (20.0 + weaponX - 1) * 2.0
	 && targetChara->status->x - chara->status->x >= -(20.0 + weaponX - 1) * 2.0
	 && targetChara->status->y - chara->status->y <= 5.0 * 2.0
	 && targetChara->status->y - chara->status->y >= -5.0 * 2.0
	 && targetChara->status->z - chara->status->z <= 40.0 * 2.0
	 && targetChara->status->z - chara->status->z >= -40.0 * 2.0){
		closeRangeOn = true;
	}else{
	 	closeRangeOn = false;
	}
	//近距離
	if (targetChara->status->x - chara->status->x <= 40.0 * 2.0
	 && targetChara->status->x - chara->status->x >= -40.0 * 2.0
	 && targetChara->status->y - chara->status->y <= 12.0 * 2.0
	 && targetChara->status->y - chara->status->y >= -12.0 * 2.0
	 && targetChara->status->z - chara->status->z <= 60.0 * 2.0
	 && targetChara->status->z - chara->status->z >= -60.0 * 2.0){
		nearRangeOn = true;
	}else{
	 	nearRangeOn = false;
	}
	//中距離
	if (targetChara->status->x - chara->status->x <= 80.0 * 2.0
	 && targetChara->status->x - chara->status->x >= -80.0 * 2.0
	 && targetChara->status->y - chara->status->y <= 24.0 * 2.0
	 && targetChara->status->y - chara->status->y >= -24.0 * 2.0
	 && targetChara->status->z - chara->status->z <= 80.0 * 2.0
	 && targetChara->status->z - chara->status->z >= -80.0 * 2.0){
		middleRangeOn = true;
	}else{
	 	middleRangeOn = false;
	}
	//遠距離
	if (targetChara->status->x - chara->status->x <= 120.0 * 2.0
	 && targetChara->status->x - chara->status->x >= -120.0 * 2.0
	 && targetChara->status->y - chara->status->y <= 48.0 * 2.0
	 && targetChara->status->y - chara->status->y >= -48.0 * 2.0
	 && targetChara->status->z - chara->status->z <= 100.0 * 2.0
	 && targetChara->status->z - chara->status->z >= -100.0 * 2.0){
		farRangeOn = true;
	}else{
	 	farRangeOn = false;
	}
	//全敵範囲
	enemyRangeOn = false;
	int nearEnemy;
	double distance;
	bool distanceOn = false;
	double thisDistance;
	for (int i = 0;i < otherChara.size();i++){
		if (otherChara[i]->status->weaponType == 1 && !otherChara[i]->status->loseOn && !otherChara[i]->status->freezeOn && (chara->status->party == 0 || 		//全ターゲット
//		(chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
//		(chara->status->party < 0 && otherChara[i]->status->party >= 0))){		//敵が味方をターゲット
		(!duelOn && ((chara->status->party > 0 && otherChara[i]->status->party <= 0) || 		//味方が敵をターゲット
		(chara->status->party < 0 && otherChara[i]->status->party >= 0))) || 		//敵が味方をターゲット
		(duelOn && ((chara->status->party != otherChara[i]->status->party) || 		//果し合い敵攻撃
		duelPartyHit))		//果し合い仲間攻撃
		)){
			if (otherChara[i]->status->x - chara->status->x <= 80.0 * 2.0
			 && otherChara[i]->status->x - chara->status->x >= -80.0 * 2.0
			 && otherChara[i]->status->y - chara->status->y <= 24.0 * 2.0
			 && otherChara[i]->status->y - chara->status->y >= -24.0 * 2.0
			 && otherChara[i]->status->z - chara->status->z <= 80.0 * 2.0
			 && otherChara[i]->status->z - chara->status->z >= -80.0 * 2.0){
				enemyRangeOn = true;
			}
			thisDistance = fabs(otherChara[i]->status->x + otherChara[i]->status->y + otherChara[i]->status->z - chara->status->x - chara->status->y - chara->status->z);
			if (!distanceOn || thisDistance < distance){
				nearEnemy = i;
				distanceOn = true;
				distance = thisDistance;
			}
		}
	}
	if (!otherChara.empty()){
		if (otherChara[nearEnemy]->status->x - chara->status->x <= 60.0 * 2.0 && 
		otherChara[nearEnemy]->status->x - chara->status->x >= -60.0 * 2.0){
		 	nearEnemyX = 2;
		}else if (otherChara[nearEnemy]->status->x - chara->status->x > 60.0 * 2.0){
		 	nearEnemyX = 3;
		}else if (otherChara[nearEnemy]->status->x - chara->status->x < -60.0 * 2.0){
		 	nearEnemyX = 1;
		}
		if (otherChara[nearEnemy]->status->y - chara->status->y <= 4.0 * 2.0 && 
		otherChara[nearEnemy]->status->y - chara->status->y >= -4.0 * 2.0){
		 	nearEnemyY = 2;
		}else if (otherChara[nearEnemy]->status->y - chara->status->y > 4.0 * 2.0){
		 	nearEnemyY = 3;
		}else if (otherChara[nearEnemy]->status->y - chara->status->y < -4.0 * 2.0){
		 	nearEnemyY = 1;
		}
	}
	//ジャンプ範囲
	JustjumpRangeOn = false;
	if (chara->status->movestate != 2 && chara->status->movestate != 4
	 && targetChara->status->x - (chara->status->x + mostJumpLength * 2.0) <= 40.0 * 2.0
	 && targetChara->status->x - (chara->status->x - mostJumpLength * 2.0) >= -40.0 * 2.0){
		jumpRangeOn = true;
	}else if ((chara->status->movestate == 2 || chara->status->movestate == 4) && chara->status->dashjumpCount < 80
	 && targetChara->status->x - (chara->status->x + mostDushJumpLength * 2.0) <= 40.0 * 2.0
	 && targetChara->status->x - (chara->status->x - mostDushJumpLength * 2.0) >= -40.0 * 2.0){
	 	if (!jumpRangeOn) JustjumpRangeOn = true;
		jumpRangeOn = true;
	}else if ((chara->status->movestate == 2 || chara->status->movestate == 4) && chara->status->dashjumpCount >= 80
	 && targetChara->status->x - (chara->status->x + mostDushHeighJumpLength * 2.0) <= 40.0 * 2.0
	 && targetChara->status->x - (chara->status->x - mostDushHeighJumpLength * 2.0) >= -40.0 * 2.0){
	 	if (!jumpRangeOn) JustjumpRangeOn = true;
		jumpRangeOn = true;
	}else{
	 	jumpRangeOn = false;
	}
	
	
	
	//戦術変化
	if (chara->status->takeType > 0 && tactics == 2) tacticsEndCall = true;
	if ((tacticsTime == 0 || tacticsEndCall) && attackPattern != 114 && attackPattern != -114 && chara->status->attackType != 117 && chara->status->attackType != 124 && chara->status->attackWait != 124 && chara->status->attackType != 139 && chara->status->attackType != -139){
		activeTime = 0;
		attackTime = 0;
		tacticsTime = 0;
		searchTime = 1;
		if (chara->status->boss){
			rnd = (int)(rand() * 10 / (1.0 + RAND_MAX));
			if (chara->status->takeType > 0){		//武器持ち時
				if (rnd > COMData[ARMED + emotion] + 3) tactics = 0;		//静観
				else tactics = 1;		//攻撃
			}else{								//素手時
				if (rnd > COMData[UNARMED + emotion] + 3) tactics = 0;		//静観
				else tactics = 1;		//攻撃
			}
		}else{
			rnd = (int)(rand() * 7 / (1.0 + RAND_MAX));
			if (chara->status->takeType > 0){		//武器持ち時
				if (rnd > COMData[ARMED + emotion] + 0) tactics = 0;		//静観
				else tactics = 1;		//攻撃
			}else{								//素手時
				if (rnd > COMData[UNARMED + emotion] + 0) tactics = 0;		//静観
				else tactics = 1;		//攻撃
			}
		}
		if (chara->status->takeType == 0){
			int weaponNum = 0;
			int wNum = 0;
			for (int i = 0;i < otherChara.size();i++){
				if (otherChara[i]->status->weaponType >= 2 && !otherChara[i]->dsp->holdStatus && otherChara[i]->status->resistType != 22 && otherChara[i]->status->resistType != 26) weaponNum++;
				if (otherChara[i]->status->weaponType >= 2) wNum++;
			}
			if (wNum < weaponMaxNum || weaponNum > 0){
				byte weaponPlus;
//				if (chara->status->bomberOn || chara->status->firefightOn || 
				if (chara->status->special[2] == 2 || chara->status->special[10] == 2 || chara->status->special[19] == 2 || chara->status->special[31] == 2 || chara->status->special[35] == 2 || chara->status->special[37] == 2 || chara->status->special[41] == 2 || chara->status->special[42] == 2 || chara->status->special[44] == 2 || chara->status->special[58] == 2 || chara->status->special[61] == 2 || 
				chara->status->special[62] == 2 || chara->status->special[63] == 2 || chara->status->special[64] == 2 || chara->status->special[65] == 2 || chara->status->special[66] == 2 || chara->status->special[67] == 2 || chara->status->special[72] == 2 || chara->status->special[80] == 2 || chara->status->special[83] == 2 || chara->status->special[87] == 2 || chara->status->special[88] == 2 || chara->status->special[89] == 2 || 
				chara->status->special[90] == 2 || chara->status->special[91] == 2 || chara->status->special[92] == 2 || chara->status->special[96] == 2 || chara->status->special[97] == 2 || chara->status->special[99] == 2 || chara->status->special[101] == 2 || chara->status->special[102] == 2 || chara->status->special[103] == 2 || chara->status->special[104] == 2 || chara->status->special[105] == 2 || chara->status->special[106] == 2 || chara->status->special[107] == 2 || 
				chara->status->special[144] == 2 || chara->status->special[145] == 2 || chara->status->special[146] == 2 || chara->status->special[147] == 2 || chara->status->special[148] == 2 || 
				chara->status->special[149] == 2 || chara->status->special[150] == 2 || chara->status->special[153] == 2 || chara->status->special[154] == 2 || chara->status->special[155] == 2) weaponPlus = 1;
				else weaponPlus = 0;
				rnd = (int)(rand() * (7 + weaponPlus) / (1.0 + RAND_MAX));
				if (obedienceOn && weaponOperations == 4 && rnd < 0) tactics = 2; 	 //作戦いらない
				else if ((!obedienceOn || weaponOperations < 4) && rnd < COMData[TAKE + emotion] + weaponPlus) tactics = 2;		//武器入手
			}
		}
		
		if (tactics == 0){
		}else if (tactics == 1){
			if (!speechOff){
				if (emotion == 18){
					rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
					str = chara->status->charaName;
					str.append("「");
					str.append(spc->speechString[8 + rnd]);
					if (spchas) delete spchas;
					spchas = new SpeakChara(stcha, str);
					speakCount = 300;
					speechSound[8 + rnd]->play(chara->status->screenX + chara->status->width, chara->status->y, chara->status->z, chara->status->moveX, chara->status->moveY, chara->status->moveZ, false);
				}else if (emotion == 0){
					rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
					if (rnd == 0){
						rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
						str = chara->status->charaName;
						str.append("「");
						str.append(spc->speechString[12 + rnd]);
						if (spchas) delete spchas;
						spchas = new SpeakChara(stcha, str);
						speakCount = 300;
						speechSound[12 + rnd]->play(chara->status->screenX + chara->status->width, chara->status->y, chara->status->z, chara->status->moveX, chara->status->moveY, chara->status->moveZ, false);
					}
				}
			}
		}else if (tactics == 2){
			if (chara->status->takeType != 0) tactics = 1;
		}else if (tactics == 3){
			actionPattern = 2;	//離脱
		}
		rnd = (int)(rand() * 6 / (1.0 + RAND_MAX));
		if (rnd >= COMData[DASH + emotion]) movePattern = 0;	//歩行
		else movePattern = 1;	//走行
		tacticsEndCall = false;
		speechOff = false;
		secondTargetOn = false;
		mostshortCall = false;
	}
		
	if (targetChara->status->coinOn) tactics = 4;		//コイン拾い
	
	//戦術
	if (tactics == 0){	//静観
		attackPattern = 0;
		if (activeTime == 0){
			rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
			if (rnd == 0 && !enemyRangeOn){
				actionPattern = 0;
			}else if (!enemyRangeOn){
				rnd = (int)(rand() * 9 / (1.0 + RAND_MAX));
				if (rnd < 8){
					if (moveMode == 0){
						moveMode = rnd + 1;
						if (moveTime == 0) moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
					}
				}else if (rnd == 8) actionPattern = 2;	//離脱
		//		else if (rnd < 12) actionPattern = 4;	//武器入手
		//		else if (rnd < 14) actionPattern = 6;	//武器持ち込み
			}
			if (!chara->status->boss){
				rnd = (int)(rand() * 24 / (1.0 + RAND_MAX));
				if (rnd >= COMData[ESCAPE + emotion]){
				}else{
					tactics = 3;		//逃亡
					actionPattern = 2;	//離脱
				}
			}
			backY = (int)(rand() * 3 / (1.0 + RAND_MAX));
		}
		if (enemyRangeOn){
			if (nearEnemyX == 1 && nearEnemyY == 2){	//右へ
				if (moveMode != 1) moveMode = 1;
			}else if (nearEnemyX == 1 && nearEnemyY == 1){	//右下へ
				if (moveMode != 2) moveMode = 2;
			}else if (nearEnemyX == 2 && nearEnemyY == 1){	//下へ
				if (moveMode != 3) moveMode = 3;
			}else if (nearEnemyX == 3 && nearEnemyY == 1){	//左下へ
				if (moveMode != 4) moveMode = 4;
			}else if (nearEnemyX == 3 && nearEnemyY == 2){	//左へ
				if (moveMode != 5) moveMode = 5;
			}else if (nearEnemyX == 3 && nearEnemyY == 3){	//左上へ
				if (moveMode != 6) moveMode = 6;
			}else if (nearEnemyX == 2 && nearEnemyY == 3){	//上へ
				if (moveMode != 7) moveMode = 7;
			}else if (nearEnemyX == 1 && nearEnemyY == 3){	//右上へ
				if (moveMode != 8) moveMode = 8;
			}else if (nearEnemyX == 2 && nearEnemyY == 2){	//中へ
				if (moveMode == 0) moveMode = (int)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
			}
			if (moveTime == 0) moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
		}
		if (chara->status->areaXRA < stg->outsideLeft){	//左画面外は右に移動
			if ((moveMode != 1 && moveMode != 2 && moveMode != 8) || moveTime == 0){
				rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
				if (rnd == 0) moveMode = 1;
				else if (rnd == 1) moveMode = 2;
				else if (rnd == 2) moveMode = 8;
				moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
			}
		}else if (chara->status->areaXLA >= stg->topographyWidth - stg->outsideLeft){		//右画面外は左に移動
			if ((moveMode != 4 && moveMode != 5 && moveMode != 6) || moveTime == 0){
				rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
				if (rnd == 0) moveMode = 4;
				else if (rnd == 1) moveMode = 5;
				else if (rnd == 2) moveMode = 6;
				moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
			}
		}
		if (wallXOn || ((moveMode == 3 || moveMode == 7) && wallYOn)) tacticsEndCall = true;
	}else if (tactics == 1){	//攻撃
		if (attackTime == 0 && attackPattern != -114 && chara->status->attackType != 117 && chara->status->attackType != 124 && chara->status->attackWait != 124 && chara->status->attackType != 139 && chara->status->attackType != -139) attackSucceed = true;
		if (activeTime == 0){
			moveMode = 0;
			//距離計り
			rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
			if (rnd < 2) actionPattern = 2;
			else actionPattern = 1;
			backY = (int)(rand() * 3 / (1.0 + RAND_MAX));
			//移動方法
			rnd = (int)(rand() * 6 / (1.0 + RAND_MAX));
			if (rnd >= COMData[DASH + emotion]) movePattern = 0;	//歩行
			else movePattern = 1;	//走行
			tacticsEndCall = false;
		}
		if (((!obedienceOn || styleOperations == 0) && COMData[APPROACH + emotion] == 0) || (obedienceOn && styleOperations == 1)){
			//近距離範囲内
			if (nearRangeOn){
			//近距離範囲外
			}else if (!nearRangeOn){
				actionPattern = 1;	//攻撃範囲にいなかったら接近
			}
		}else if (((!obedienceOn || styleOperations == 0) && COMData[APPROACH + emotion] == 1) || (obedienceOn && styleOperations == 3)){
			//中距離範囲内
			if (middleRangeOn){
			//中距離範囲外
			}else if (!middleRangeOn){
				actionPattern = 1;	//攻撃範囲にいなかったら接近
			}
		}else if (((!obedienceOn || styleOperations == 0) && COMData[APPROACH + emotion] == 2) || (obedienceOn && styleOperations == 2)){
			//遠距離範囲内
			if (farRangeOn){
			//遠距離範囲外
			}else if (!farRangeOn){
				actionPattern = 1;	//攻撃範囲にいなかったら接近
			}
		}else if (COMData[APPROACH + emotion] == 3){
			if (activeTime == 0){
				rndRange = (int)(rand() * 3 / (1.0 + RAND_MAX));
			}
			if (rndRange == 0){
				//近距離範囲内
				if (nearRangeOn){
				//近距離範囲外
				}else if (!nearRangeOn){
					actionPattern = 1;	//攻撃範囲にいなかったら接近
				}
			}else if (rndRange == 1){
				//中距離範囲内
				if (middleRangeOn){
				//中距離範囲外
				}else if (!middleRangeOn){
					actionPattern = 1;	//攻撃範囲にいなかったら接近
				}
			}else{
				//遠距離範囲内
				if (farRangeOn){
				//遠距離範囲外
				}else if (!farRangeOn){
					actionPattern = 1;	//攻撃範囲にいなかったら接近
				}
			}
		}
		//過剰接近
		if (closeRangeOn && targetChara->status->hitType != 11 && !(targetChara->status->hitType == 3 && chara->status->yawaraOn && chara->status->takeType == 0 && targetChara->status->direc != chara->status->direc)){
			if (attackPattern == 0){
				actionPattern = 2;	//離脱
			}else if (closeTime == 0){
				rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
				if (rnd == 0) actionPattern = 2;	//離脱
				else actionPattern = 0;	//静止
				closeTime = (int)(rand() * 60 / (1.0 + RAND_MAX)) + 60;
			}
		}
		
		//ジャンプ
		if (COMData[JUMP + emotion] != 0 && jumpRangeOn){
			if (jumpMode == 0){
				if (JustjumpRangeOn) rnd = (int)(rand() * (40 - COMData[JUMP + emotion] * 5) / (1.0 + RAND_MAX));
				else rnd = (int)(rand() * (480 - COMData[JUMP + emotion] * 60) / (1.0 + RAND_MAX));
				if (chara->status->movestate == 2){
					LandingFloat(chara->status->direc, mostDushJumpHeight, mostDushJumpLength);
					if (!dangerousAreaOn){
						if (rnd == 0){
							jumpMode = 1;
						}else if (rnd == 1){
							jumpMode = 2;
						}else if (rnd == 2){
							jumpMode = 3;
						}
					}
				}else{
					if (rnd == 0){
						jumpMode = 1;
					}else if (rnd == 1){
						jumpMode = 2;
					}else if (rnd == 2){
						jumpMode = 3;
					}
				}
			}
		}
		if (targetChara->status->player <= 0){	//プレイヤーが画面外に逃げた場合は画面外でも戦う
			if (chara->status->areaXRA < stg->outsideLeft){	//左画面外は右に移動
				if ((moveMode != 1 && moveMode != 2 && moveMode != 8) || moveTime == 0){
					rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
					if (rnd == 0) moveMode = 1;
					else if (rnd == 1) moveMode = 2;
					else if (rnd == 2) moveMode = 8;
					moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
				}
			}else if (chara->status->areaXLA >= stg->topographyWidth - stg->outsideLeft){		//右画面外は左に移動
				if ((moveMode != 4 && moveMode != 5 && moveMode != 6) || moveTime == 0){
					rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
					if (rnd == 0) moveMode = 4;
					else if (rnd == 1) moveMode = 5;
					else if (rnd == 2) moveMode = 6;
					moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
				}
			}
		}
	}else if (tactics == 2){	//武器入手
		attackPattern = 0;
		if (weaponChara && weaponChara->dsp->holdStatus){
			weaponChara = NULL;
			actionPattern = 0;
		}
		if (!weaponChara && actionPattern == 4) actionPattern = 0;	//拾いたい武器消滅時対応
		if (chara->status->takeWeaponType == 0){
			if (!weaponChara || (weaponChara && (weaponChara->dsp->holdStatus || weaponChara->status->resistType == 22 || weaponChara->status->resistType == 26))){
				if (actionPattern != 4 && actionPattern != 6){
					bool weaponSucceed = false;
					if (COMData[WEAPON + emotion] != 0){		//好きな武器あり
						weapon.clear();
						int weaponType = COMData[WEAPON + emotion];
						if (weaponType / 2048){		//石ころ
							weapon.push_back(11);
							weaponType = weaponType % 2048;
						}
						if (weaponType / 1024){		//大八車
							weapon.push_back(6);
							weaponType = weaponType % 1024;
						}
						if (weaponType / 512){			//岩
							weapon.push_back(5);
							weaponType = weaponType % 512;
						}
						if (weaponType / 256){			//切り株
							weapon.push_back(4);
							weaponType = weaponType % 256;
						}
						if (weaponType / 128){			//桶
							weapon.push_back(3);
							weaponType = weaponType % 128;
						}
						if (weaponType / 64){			//戸板
							weapon.push_back(2);
							weaponType = weaponType % 64;
						}
						if (weaponType / 32){			//花火
							weapon.push_back(17);
							weaponType = weaponType % 32;
						}
						if (weaponType / 16){		//焙烙玉
							weapon.push_back(16);
							weaponType = weaponType % 16;
						}
						if (weaponType / 8){		//分銅鎖
							weapon.push_back(15);
							weaponType = weaponType % 8;
						}
						if (weaponType / 4){			//寸鉄
							weapon.push_back(14);
							weaponType = weaponType % 4;
						}
						if (weaponType / 2){			//竹やり
							weapon.push_back(13);
							weaponType = weaponType % 2;
						}
						if (weaponType){			//長ドス
							weapon.push_back(12);
						}
						//ドススペシャル
						if (chara->status->special[19] == 2){
							weapon.push_back(12);
						}
						//五代スペシャル
						if (chara->status->special[31] == 2){
							weapon.push_back(12);
						}
						//デビルチェーン
						if (chara->status->special[35] == 2){
							weapon.push_back(15);
						}
						//ドスクラッシュ
						if (chara->status->special[41] == 2){
							weapon.push_back(12);
						}
						//飛翔斬り
						if (chara->status->special[65] == 2){
							weapon.push_back(12);
						}
						//メリケン状態
						if (chara->status->merikenOn){
							rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
							if (rnd == 0) weapon.push_back(14);
						}
						//真空斬り
						if (chara->status->special[67] == 2){
							weapon.push_back(12);
						}
						//分銅ＳＰ
						if (chara->status->special[72] == 2){
							weapon.push_back(15);
						}
						//鎖スクリュー
						if (chara->status->special[80] == 2){
							weapon.push_back(15);
						}
						//竹槍突き
						if (chara->status->special[87] == 2){
							weapon.push_back(13);
						}
						//ボマー状態
						if (chara->status->bomberOn){
							rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
							if (rnd == 0) weapon.push_back(17);
						}
						//斬鉄状態
						if (chara->status->zantetsuOn){
							rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
							if (rnd == 0) weapon.push_back(12);
						}
						//火消し状態
						if (chara->status->firefightOn){
							rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
							if (rnd == 0) weapon.push_back(17);
						}
						rnd = (int)(rand() * weapon.size() / (1.0 + RAND_MAX));
						favoriteWeapon = weapon[rnd];
						weapon.clear();
						weaponNum = 0;
						int wNum = 0;
						for (int i = 0;i < otherChara.size();i++){
							if (otherChara[i]->status->weaponType == favoriteWeapon && !otherChara[i]->dsp->holdStatus && !otherChara[i]->status->deleteFloorOn) weaponNum++;
							if (otherChara[i]->status->weaponType >= 2) wNum++;
						}
						rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
						if (rnd > 0 && weaponNum > 0){
							rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
							if (rnd == 0){
								//適当に拾う
								rnd = (int)(rand() * weaponNum / (1.0 + RAND_MAX));
								for (int i = 0;i < otherChara.size();i++){
									if (otherChara[i]->status->weaponType == favoriteWeapon && !otherChara[i]->dsp->holdStatus && !otherChara[i]->status->deleteFloorOn){
										if (rnd == 0){
											weaponChara = otherChara[i];
											break;
										}
										rnd--;
									}
								}
							}else{
								//近いのを拾う
								double distance;
								bool distanceOn = false;
								double thisDistance;
								for (int i = 0;i < otherChara.size();i++){
									if (otherChara[i]->status->weaponType == favoriteWeapon && !otherChara[i]->dsp->holdStatus && !otherChara[i]->status->deleteFloorOn){
										thisDistance = fabs(otherChara[i]->status->x + otherChara[i]->status->y + otherChara[i]->status->z - chara->status->x - chara->status->y - chara->status->z);
										if (!distanceOn || thisDistance < distance){
											weaponChara = otherChara[i];
											distanceOn = true;
											distance = thisDistance;
										}
									}
								}
							}
							if (weaponChara){
								actionPattern = 4;	//武器拾い
								weaponSucceed = true;
							}
						}else if (wNum < weaponMaxNum){
							weapon.clear();
							int weaponType = COMData[BRING + emotion];
							if (weaponType / 32){		//花火
								weapon.push_back(17);
								weaponType = weaponType % 32;
							}
							if (weaponType / 16){		//焙烙玉
								weapon.push_back(16);
								weaponType = weaponType % 16;
							}
							if (weaponType / 8){		//分銅鎖
								weapon.push_back(15);
								weaponType = weaponType % 8;
							}
							if (weaponType / 4){			//寸鉄
								weapon.push_back(14);
								weaponType = weaponType % 4;
							}
							if (weaponType / 2){			//竹やり
								weapon.push_back(13);
								weaponType = weaponType % 2;
							}
							if (weaponType){			//長ドス
								weapon.push_back(12);
							}
							//ドススペシャル
							if (chara->status->special[19] == 2){
								weapon.push_back(12);
							}
							//五代スペシャル
							if (chara->status->special[31] == 2){
								weapon.push_back(12);
							}
							//デビルチェーン
							if (chara->status->special[35] == 2){
								weapon.push_back(15);
							}
							//ドスクラッシュ
							if (chara->status->special[41] == 2){
								weapon.push_back(12);
							}
							//飛翔斬り
							if (chara->status->special[65] == 2){
								weapon.push_back(12);
							}
							//メリケン状態
							if (chara->status->merikenOn){
								rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
								if (rnd == 0) weapon.push_back(14);
							}
							//真空斬り
							if (chara->status->special[67] == 2){
								weapon.push_back(12);
							}
							//分銅ＳＰ
							if (chara->status->special[72] == 2){
								weapon.push_back(15);
							}
							//鎖スクリュー
							if (chara->status->special[80] == 2){
								weapon.push_back(15);
							}
							//竹槍突き
							if (chara->status->special[87] == 2){
								weapon.push_back(13);
							}
							//ボマー状態
							if (chara->status->bomberOn){
								rnd = (int)(rand() * 1 / (1.0 + RAND_MAX));
								if (rnd == 0) weapon.push_back(17);
							}
							//斬鉄状態
							if (chara->status->zantetsuOn){
								rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
								if (rnd == 0) weapon.push_back(12);
							}
							if (weapon.size() > 0){
								actionPattern = 6;	//武器持込
								rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
								str = chara->status->charaName;
								str.append("「");
								str.append(spc->speechString[24 + rnd]);
								if (spchas) delete spchas;
								spchas = new SpeakChara(stcha, str);
								speakCount = 300;
								speechSound[24 + rnd]->play(chara->status->screenX + chara->status->width, chara->status->y, chara->status->z, chara->status->moveX, chara->status->moveY, chara->status->moveZ, false);
								rnd = (int)(rand() * weapon.size() / (1.0 + RAND_MAX));
								bringWeapon = weapon[rnd];
								weaponSucceed = true;
							}
							weapon.clear();
						}
					}
					int freeWeaponNum = 0;
					if (COMData[WEAPON + emotion] == 0 || !weaponSucceed){		//好きな武器特になし
						weaponNum = 0;
						for (int i = 0;i < otherChara.size();i++){
							if (otherChara[i]->status->weaponType >= 2 && !otherChara[i]->dsp->holdStatus && !otherChara[i]->status->deleteFloorOn) freeWeaponNum++;
							if (otherChara[i]->status->weaponType >= 2) weaponNum++;
						}
						rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
						if (weaponNum < weaponMaxNum && (rnd == 0 || freeWeaponNum == 0)){
							rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
							weapon.clear();
							int weaponType = COMData[BRING + emotion];
							if (weaponType / 32){		//花火
								weapon.push_back(17);
								weaponType = weaponType % 32;
							}
							if (weaponType / 16){		//焙烙玉
								weapon.push_back(16);
								weaponType = weaponType % 16;
							}
							if (weaponType / 8){		//分銅鎖
								weapon.push_back(15);
								weaponType = weaponType % 8;
							}
							if (weaponType / 4){			//寸鉄
								weapon.push_back(14);
								weaponType = weaponType % 4;
							}
							if (weaponType / 2){			//竹やり
								weapon.push_back(13);
								weaponType = weaponType % 2;
							}
							if (weaponType){			//長ドス
								weapon.push_back(12);
							}
							//ドススペシャル
							if (chara->status->special[19] == 2){
								weapon.push_back(12);
							}
							//五代スペシャル
							if (chara->status->special[31] == 2){
								weapon.push_back(12);
							}
							//デビルチェーン
							if (chara->status->special[35] == 2){
								weapon.push_back(15);
							}
							//ドスクラッシュ
							if (chara->status->special[41] == 2){
								weapon.push_back(12);
							}
							//飛翔斬り
							if (chara->status->special[65] == 2){
								weapon.push_back(12);
							}
							//メリケン状態
							if (chara->status->merikenOn){
								rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
								if (rnd == 0) weapon.push_back(14);
							}
							//真空斬り
							if (chara->status->special[67] == 2){
								weapon.push_back(12);
							}
							//分銅ＳＰ
							if (chara->status->special[72] == 2){
								weapon.push_back(15);
							}
							//鎖スクリュー
							if (chara->status->special[80] == 2){
								weapon.push_back(15);
							}
							//竹槍突き
							if (chara->status->special[87] == 2){
								weapon.push_back(13);
							}
							//ボマー状態
							if (chara->status->bomberOn){
								rnd = (int)(rand() * 1 / (1.0 + RAND_MAX));
								if (rnd == 0) weapon.push_back(17);
							}
							//斬鉄状態
							if (chara->status->zantetsuOn){
								rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
								if (rnd == 0) weapon.push_back(12);
							}
							if (weapon.size() > 0){
								actionPattern = 6;	//武器持込
								rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
								str = chara->status->charaName;
								str.append("「");
								str.append(spc->speechString[24 + rnd]);
								if (spchas) delete spchas;
								spchas = new SpeakChara(stcha, str);
								speakCount = 300;
								speechSound[24 + rnd]->play(chara->status->screenX + chara->status->width, chara->status->y, chara->status->z, chara->status->moveX, chara->status->moveY, chara->status->moveZ, false);
								rnd = (int)(rand() * weapon.size() / (1.0 + RAND_MAX));
								bringWeapon = weapon[rnd];
							}else{
								tacticsEndCall = true;
							}
							weapon.clear();
						}else{
							weapon.clear();
							//ドススペシャル
							if (chara->status->special[19] == 2){
								weapon.push_back(12);
							}
							//五代スペシャル
							if (chara->status->special[31] == 2){
								weapon.push_back(12);
							}
							//デビルチェーン
							if (chara->status->special[35] == 2){
								weapon.push_back(15);
							}
							//ドスクラッシュ
							if (chara->status->special[41] == 2){
								weapon.push_back(12);
							}
							//飛翔斬り
							if (chara->status->special[65] == 2){
								weapon.push_back(12);
							}
							//メリケン状態
							if (chara->status->merikenOn){
								rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
								if (rnd == 0) weapon.push_back(14);
							}
							//真空斬り
							if (chara->status->special[67] == 2){
								weapon.push_back(12);
							}
							//分銅ＳＰ
							if (chara->status->special[72] == 2){
								weapon.push_back(15);
							}
							//鎖スクリュー
							if (chara->status->special[80] == 2){
								weapon.push_back(15);
							}
							//竹槍突き
							if (chara->status->special[87] == 2){
								weapon.push_back(13);
							}
							//ボマー状態
							if (chara->status->bomberOn){
								rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
								if (rnd == 0) weapon.push_back(17);
							}
							//斬鉄状態
							if (chara->status->zantetsuOn){
								rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
								if (rnd == 0) weapon.push_back(12);
							}
							//火消し状態
							if (chara->status->firefightOn){
								rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
								if (rnd == 0) weapon.push_back(17);
							}
							favoriteWeapon = 0;
							if (!weapon.empty()){
								rnd = (int)(rand() * weapon.size() / (1.0 + RAND_MAX));
								favoriteWeapon = weapon[rnd];
								weapon.clear();
							}
							weaponNum = 0;
							rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
							if (favoriteWeapon > 0){
								for (int i = 0;i < otherChara.size();i++){
									if (otherChara[i]->status->weaponType == favoriteWeapon && !otherChara[i]->dsp->holdStatus && !otherChara[i]->status->deleteFloorOn) weaponNum++;
								}
								rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
								if (rnd == 0){
									//適当に拾う
									rnd = (int)(rand() * weaponNum / (1.0 + RAND_MAX));
									for (int i = 0;i < otherChara.size();i++){
										if (otherChara[i]->status->weaponType == favoriteWeapon && !otherChara[i]->dsp->holdStatus && !otherChara[i]->status->deleteFloorOn){
											if (rnd == 0){
												weaponChara = otherChara[i];
												break;
											}
											rnd--;
										}
									}
								}else{
									//近いのを拾う
									double distance;
									bool distanceOn = false;
									double thisDistance;
									for (int i = 0;i < otherChara.size();i++){
										if (otherChara[i]->status->weaponType == favoriteWeapon && !otherChara[i]->dsp->holdStatus && !otherChara[i]->status->deleteFloorOn){
											thisDistance = fabs(otherChara[i]->status->x + otherChara[i]->status->y + otherChara[i]->status->z - chara->status->x - chara->status->y - chara->status->z);
											if (!distanceOn || thisDistance < distance){
												weaponChara = otherChara[i];
												distanceOn = true;
												distance = thisDistance;
											}
										}
									}
								}
							}
							if (weaponChara){
								actionPattern = 4;	//武器拾い
								weaponSucceed = true;
							}else{
								rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
								if (rnd == 0){
									//適当に拾う
									rnd = (int)(rand() * freeWeaponNum / (1.0 + RAND_MAX));
									for (int i = 0;i < otherChara.size();i++){
										if (otherChara[i]->status->weaponType >= 2 && !otherChara[i]->dsp->holdStatus && !otherChara[i]->status->deleteFloorOn){
											if (rnd == 0){
												weaponChara = otherChara[i];
												break;
											}
											rnd--;
										}
									}
								}else{
									//近いのを拾う
									double distance;
									bool distanceOn = false;
									double thisDistance;
									for (int i = 0;i < otherChara.size();i++){
										if (otherChara[i]->status->weaponType >= 2 && !otherChara[i]->dsp->holdStatus && !otherChara[i]->status->deleteFloorOn){
											thisDistance = fabs(otherChara[i]->status->x + otherChara[i]->status->y + otherChara[i]->status->z - chara->status->x - chara->status->y - chara->status->z);
											if (!distanceOn || thisDistance < distance){
												weaponChara = otherChara[i];
												distanceOn = true;
												distance = thisDistance;
											}
										}
									}
								}
								if (weaponChara) actionPattern = 4;	//武器拾い
							}
						}
						if (weaponChara && weaponChara->status->weaponType <= 1){
							char chaa[20];
							char chaaa[20];
							sprintf(chaa, "tactics　%d", 7666);
							sprintf(chaaa, "枠　%d", 46);
							MessageBox(NULL,chaa,chaaa,MB_OK);
						}
				//		weaponChara = otherChara[5];
					}
				}
			}
		}else{
			tacticsEndCall = true;
		}
		bool weaponTakeOn = false;
		if (actionPattern == 6){
			for (int i = 0;i < stg->topographyDepth;i++){
				if (stg->topogHeight[i][(int)(-backX / 16.0) + stg->outsideLeft] < 500 && (int)(-backX / 16.0) + stg->outsideLeft - 1 >= 0 && stg->topogHeight[i][(int)(-backX / 16.0) + stg->outsideLeft - 1] < 500 && (int)(-backX / 16.0) + stg->outsideLeft - 2 >= 0 && stg->topogHeight[i][(int)(-backX / 16.0) + stg->outsideLeft - 2] < 500){
					weaponTakeOn = true;
				}else if (stg->topogHeight[i][(int)((-backX + 640.0) / 16.0) + stg->outsideLeft] < 500 && (int)((-backX + 640.0) / 16.0) + stg->outsideLeft + 1 < stg->topographyWidth && stg->topogHeight[i][(int)((-backX + 640.0) / 16.0) + stg->outsideLeft + 1] < 500 && (int)((-backX + 640.0) / 16.0) + stg->outsideLeft + 2 < stg->topographyWidth && stg->topogHeight[i][(int)((-backX + 640.0) / 16.0) + stg->outsideLeft + 2] < 500){
					weaponTakeOn = true;
				}
			}
		}else{
			weaponTakeOn = true;
		}
		if (chara->status->takeType != 0) tacticsEndCall = true;
		if (!weaponTakeOn){
			tacticsEndCall = true;
			actionPattern = 0;
		}
	}else if (tactics == 3){	//逃亡
		attackPattern = 0;
		moveMode = 0;
		if (activeTime == 0 && actionPattern != 5){
			rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
			if (rnd == 0){
				actionPattern = 5;	//逃亡
				rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
				str = chara->status->charaName;
				str.append("「");
				str.append(spc->speechString[16 + rnd]);
				if (spchas) delete spchas;
				spchas = new SpeakChara(stcha, str);
				speakCount = 300;
				speechSound[16 + rnd]->play(chara->status->screenX + chara->status->width, chara->status->y, chara->status->z, chara->status->moveX, chara->status->moveY, chara->status->moveZ, false);
			}
		}
	}else if (tactics == 4){	//コイン拾い
		actionPattern = 1;
		attackPattern = 0;
		attackSucceed = false;
		moveMode = 0;
		if (!targetChara->status->coinOn) tacticsEndCall = true;
		if (chara->status->party < 0) targetTime = 0;
	}

	//攻撃
	//ため攻撃系は注意
	if ((attackSucceed && chara->status->attackType != 117 && chara->status->attackType != 123 && chara->status->attackType != 124 && chara->status->attackWait != 124 && chara->status->attackType != 136 && chara->status->attackType != -136 && chara->status->attackType != 139 && chara->status->attackType != -139) || 
	(targetChara->status->hitType == 3 && chara->status->yawaraOn && chara->status->takeType == 0 && targetChara->status->direc != chara->status->direc)){
		attackTime = 0;
		if (closeRangeOn && chara->status->takeType != 0){
			rnd = (int)(rand() * 11 / (1.0 + RAND_MAX));
		}else{
			rnd = (int)(rand() * 13 / (1.0 + RAND_MAX));
		}
		if ((!obedienceOn || speedOperations == 0 || speedOperations == 4) && rnd >= COMData[SPEED + emotion] + 7){
			attackPattern = 0;
		}else if (obedienceOn && speedOperations == 1 && rnd >= 12){ //作戦速攻
			attackPattern = 0;
		}else if (obedienceOn && speedOperations == 2 && rnd >= 8){ //作戦じっくり
			attackPattern = 0;
		}else if (obedienceOn && speedOperations == 3 && rnd >= 10){ //作戦ノーマル
			attackPattern = 0;
		}else{
			//ダウン攻撃
			if ((targetChara->status->hitType == 10 || targetChara->status->hitType == 11) && (((!obedienceOn || speedOperations <= 3) && COMData[DOWN + emotion] > 0) || (obedienceOn && speedOperations == 4)) && chara->status->takeType == 0){
				actionPattern = 1;
				jumpMode = 0;
				down.clear();
				int downType;
				if (obedienceOn && speedOperations == 4) downType = 31;
				else downType = COMData[DOWN + emotion];
				if (downType / 16){		//直撃
					down.push_back(10);
					downType = downType % 16;
				}
				if (downType / 8){		//踏み付け
					down.push_back(9);
					downType = downType % 8;
				}
				if (downType / 4){		//馬乗り
					down.push_back(8);
					downType = downType % 4;
				}
				if (downType / 2){		//足持ち
					down.push_back(7);
					downType = downType % 2;
				}
				if (downType){			//持ち上げ
					down.push_back(6);
				}
				if (chara->status->special[3] == 2){	//マッハきうきう
					down.push_back(8);
					down.push_back(8);
					down.push_back(8);
				}
				if (chara->status->special[4] == 2){	//マッハスイング
					down.push_back(7);
					down.push_back(7);
					down.push_back(7);
				}
				if (chara->status->special[5] == 2){	//マッハふみふみ
					down.push_back(105);
					down.push_back(105);
					down.push_back(105);
				}
				if (chara->status->special[12] == 2){	//人間ヘリ
					down.push_back(6);
					down.push_back(6);
					down.push_back(6);
				}
				if (chara->status->special[13] == 2){	//人間魚雷
					down.push_back(6);
					down.push_back(6);
					down.push_back(6);
				}
				if (chara->status->special[21] == 2){	//あんまスペシャル
					down.push_back(7);
					down.push_back(7);
					down.push_back(7);
				}
				if (chara->status->special[33] == 2){	//大車輪投げ
					down.push_back(7);
					down.push_back(7);
					down.push_back(7);
				}
				if (chara->status->special[43] == 2){	//窒息飛ばし
					down.push_back(6);
					down.push_back(6);
					down.push_back(6);
				}
				if (chara->status->special[45] == 2){	//加速落とし
					down.push_back(6);
					down.push_back(6);
					down.push_back(6);
				}
				if (chara->status->special[53] == 2){	//スクリューパイル
					down.push_back(7);
					down.push_back(7);
					down.push_back(7);
				}
				if (chara->status->special[69] == 2){	//地獄車
					down.push_back(6);
					down.push_back(6);
					down.push_back(6);
				}
				if (chara->status->special[93] == 2){	//アトミック落とし
					down.push_back(6);
					down.push_back(6);
					down.push_back(6);
				}
				if (chara->status->special[94] == 2){	//人間スタンプ
					down.push_back(7);
					down.push_back(7);
					down.push_back(7);
				}
				if (chara->status->special[151] == 2){	//ばく転首投げ
					down.push_back(8);
					down.push_back(8);
					down.push_back(8);
				}
				if (chara->status->special[152] == 2){	//首掴み落とし
					down.push_back(6);
					down.push_back(6);
					down.push_back(6);
				}
				if (down.size() > 0){
					rnd = (int)(rand() * down.size() / (1.0 + RAND_MAX));
					attackPattern = down[rnd];
					down.clear();
				}else{
					attackPattern = 0;
				}
			}
			if (targetChara->status->hitType != 11 || attackPattern == 10 || chara->status->takeType != 0){	//通常攻撃
				bool specialSucceed = false;
				if (chara->status->takeType == 0) rnd = (int)(rand() * 8 / (1.0 + RAND_MAX));
				else rnd = (int)(rand() * 6 / (1.0 + RAND_MAX));
				if (rnd < COMData[SPECIAL + emotion] + 1){	//必殺技
					special.clear();
					if (chara->status->takeType == 0){
						//山田の巻物
						if (chara->status->yamadaScrollOn && (targetChara->status->attackType == 124 || targetChara->status->transformOn || targetChara->status->preserveOn)){
							special.push_back(10);
						}
						//スライディングエルボー
						if (chara->status->elbowOn && 
						((chara->status->direc == 0 && (chara->status->topographySlope >= 1 && chara->status->topographySlope <= 5)) || 
						(chara->status->direc == 1 && (chara->status->topographySlope >= 6 && chara->status->topographySlope <= 10)))){
							special.push_back(12);
							special.push_back(12);
							special.push_back(12);
						}
						//スライディングエルボー手前
						if (chara->status->elbowOn && 
						chara->status->topographySlope >= 11 && chara->status->topographySlope <= 14){
							special.push_back(13);
							special.push_back(13);
							special.push_back(13);
						}
						//スライディングエルボー奥
						if (chara->status->elbowOn && 
						chara->status->topographySlope >= 15 && chara->status->topographySlope <= 18){
							special.push_back(14);
							special.push_back(14);
							special.push_back(14);
						}
						//マッハキック
						if (chara->status->special[1] == 2){
							special.push_back(101);
							if (nearRangeOn) special.push_back(101);
							if (nearRangeOn) special.push_back(101);
							if (nearRangeOn) special.push_back(101);
						}
						//すくりゅう
						if (chara->status->special[6] == 2){
							special.push_back(106);
						}
						//ニトロアタック
						if (chara->status->special[7] == 2){
							special.push_back(107);
						}
						//旋風脚
						if (chara->status->special[9] == 2){
							special.push_back(109);
						}
						//人間ドリル
						if (chara->status->special[11] == 2){
							special.push_back(111);
							if (nearRangeOn) special.push_back(111);
							if (nearRangeOn) special.push_back(111);
							if (nearRangeOn) special.push_back(111);
						}
						//自分魚雷
						if (chara->status->special[14] == 2){
							special.push_back(114);
						}
						//マッハキックⅡ
						if (chara->status->special[16] == 2){
							special.push_back(116);
							if (nearRangeOn) special.push_back(116);
							if (nearRangeOn) special.push_back(116);
							if (nearRangeOn) special.push_back(116);
						}
						//すくりゅうⅡ
						if (chara->status->special[17] == 2){
							special.push_back(117);
						}
						//張り手スペシャル
						if (chara->status->special[18] == 2){
							special.push_back(118);
							if (nearRangeOn) special.push_back(118);
							if (nearRangeOn) special.push_back(118);
							if (nearRangeOn) special.push_back(118);
						}
						//頭突きスペシャル
						if (chara->status->special[20] == 2){
							special.push_back(120);
							if (nearRangeOn) special.push_back(120);
							if (nearRangeOn) special.push_back(120);
							if (nearRangeOn) special.push_back(120);
						}
						//山田の術
						if (chara->status->special[24] == 2){
							special.push_back(124);
						}
						//スピンアタック
						if (chara->status->special[25] == 2){
							special.push_back(125);
						}
						//爆裂キック
						if (chara->status->special[26] == 2){
							special.push_back(126);
						}
						//ダブルチョップ
						if (chara->status->special[28] == 2){
							special.push_back(128);
						}
						//爆魔脚
						if (chara->status->special[29] == 2){
							special.push_back(129);
						}
						//ヘッドボム
						if (chara->status->special[32] == 2){
							special.push_back(132);
						}
						//マッハチョップ
						if (chara->status->special[34] == 2){
							special.push_back(134);
							if (nearRangeOn) special.push_back(134);
							if (nearRangeOn) special.push_back(134);
							if (nearRangeOn) special.push_back(134);
						}
						//自分手裏剣
						if (chara->status->special[38] == 2){
							special.push_back(138);
						}
						//前田の飛び蹴り
						if (chara->status->special[40] == 2){
							special.push_back(140);
							if (nearRangeOn) special.push_back(140);
							if (nearRangeOn) special.push_back(140);
							if (nearRangeOn) special.push_back(140);
						}
						//のーてんチョップ
						if (chara->status->special[46] == 2){
							special.push_back(146);
						}
						//ジャンプエルボー
						if (chara->status->special[47] == 2){
							special.push_back(147);
						}
						//ジャンプギロチン
						if (chara->status->special[48] == 2){
							special.push_back(148);
						}
						//トルネドアタック
						if (chara->status->special[49] == 2){
							special.push_back(149);
						}
						//ハイスピンキック
						if (chara->status->special[50] == 2){
							special.push_back(150);
						}
						//ダブルラリアット
						if (chara->status->special[52] == 2){
							special.push_back(152);
						}
						//トルネードキック
						if (chara->status->special[56] == 2){
							special.push_back(156);
						}
						//ドリルアタック
						if (chara->status->special[57] == 2){
							special.push_back(157);
						}
						//トリプルアクセル
						if (chara->status->special[59] == 2){
							special.push_back(159);
						}
						//Ｊ・スルー
						if (chara->status->special[68] == 2){
							special.push_back(168);
							if (nearRangeOn) special.push_back(168);
							if (nearRangeOn) special.push_back(168);
							if (nearRangeOn) special.push_back(168);
						}
						//回転アタック
						if (chara->status->special[70] == 2){
							special.push_back(170);
						}
						//大車輪
						if (chara->status->special[73] == 2){
							special.push_back(173);
						}
						//ＮＹキック
						if (chara->status->special[74] == 2){
							special.push_back(174);
						}
						//とびうおＳＰ
						if (chara->status->special[75] == 2){
							special.push_back(175);
						}
						//気功波
						if (chara->status->special[77] == 2){
							special.push_back(177);
							if (nearRangeOn) special.push_back(177);
						}
						//ラリアット
						if (chara->status->special[78] == 2){
							special.push_back(178);
							if (nearRangeOn) special.push_back(178);
							if (nearRangeOn) special.push_back(178);
							if (nearRangeOn) special.push_back(178);
						}
						//Ｆ・シュタイナー
						if (chara->status->special[79] == 2){
							special.push_back(179);
							if (nearRangeOn) special.push_back(179);
							if (nearRangeOn) special.push_back(179);
							if (nearRangeOn) special.push_back(179);
						}
						//眉間突き
						if (chara->status->special[81] == 2){
							special.push_back(181);
							if (nearRangeOn) special.push_back(181);
							if (nearRangeOn) special.push_back(181);
							if (nearRangeOn) special.push_back(181);
						}
						//ヒートタックル
						if (chara->status->special[82] == 2){
							special.push_back(182);
							if (nearRangeOn) special.push_back(182);
							if (nearRangeOn) special.push_back(182);
						}
						//メテオアッパー
						if (chara->status->special[84] == 2){
							special.push_back(184);
						}
						//ちゃぶ台返し
						if (chara->status->special[85] == 2){
							special.push_back(185);
							if (nearRangeOn) special.push_back(185);
							if (nearRangeOn) special.push_back(185);
							if (nearRangeOn) special.push_back(185);
						}
						//ハワイＳＰ
						if (chara->status->special[86] == 2){
							special.push_back(186);
							if (nearRangeOn) special.push_back(186);
							if (nearRangeOn) special.push_back(186);
						}
						//スライディング
						if (chara->status->special[95] == 2){
							special.push_back(195);
							if (nearRangeOn) special.push_back(195);
							if (nearRangeOn) special.push_back(195);
							if (nearRangeOn) special.push_back(195);
						}
						//ハリケーン
						if (chara->status->special[98] == 2){
							special.push_back(198);
							if (nearRangeOn) special.push_back(198);
							if (nearRangeOn) special.push_back(198);
							if (nearRangeOn) special.push_back(198);
						}
						//ファンキーキック
						if (chara->status->special[100] == 2){
							special.push_back(200);
							if (nearRangeOn) special.push_back(200);
							if (nearRangeOn) special.push_back(200);
							if (nearRangeOn) special.push_back(200);
						}
						//ボディプレス
						if (chara->status->special[109] == 2){
							special.push_back(209);
						}
						//グライドチョップ
						if (chara->status->special[156] == 2){
							special.push_back(256);
						}
					}else{
						//マッハ叩き
						if (chara->status->special[2] == 2 && ((chara->status->takeType == 2 && chara->status->takeWeaponType == 1) || chara->status->takeWeaponType > 1)){
							special.push_back(102);
							if (middleRangeOn) special.push_back(102);
							if (middleRangeOn) special.push_back(102);
							if (nearRangeOn) special.push_back(102);
						}
						//マッハきうきう
						if (chara->status->special[3] == 2 && chara->status->takeType == 12){
							special.push_back(103);
						}
						//マッハスイング
						if (chara->status->special[4] == 2 && chara->status->takeType == 6){
							special.push_back(104);
						}
						//ワープシュート
						if (chara->status->special[10] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(110);
						}
						//人間ヘリ
						if (chara->status->special[12] == 2 && chara->status->takeWeaponType == 1 && chara->status->takeType == 2){
							special.push_back(112);
						}
						//人間魚雷
						if (chara->status->special[13] == 2 && chara->status->takeWeaponType == 1 && chara->status->takeType == 2){
							special.push_back(113);
						}
						//ダブル魚雷
						if (chara->status->special[13] == 2 && chara->status->special[14] == 2 && chara->status->takeWeaponType == 1 && chara->status->takeType == 2){
							special.push_back(-114);
							special.push_back(-114);
						}
						//ドススペシャル
						if (chara->status->special[19] == 2 && chara->status->takeWeaponType == 12){
							special.push_back(119);
							if (middleRangeOn) special.push_back(119);
							if (middleRangeOn) special.push_back(119);
							if (nearRangeOn) special.push_back(119);
						}
						//あんまスペシャル
						if (chara->status->special[21] == 2 && chara->status->takeType == 6){
							special.push_back(121);
						}
						//五代スペシャル
						if (chara->status->special[31] == 2 && chara->status->takeWeaponType == 12){
							special.push_back(131);
						}
						//大車輪投げ
						if (chara->status->special[33] == 2 && chara->status->takeType == 6){
							special.push_back(133);
						}
						//デビルチェーン
						if (chara->status->special[35] == 2 && chara->status->takeWeaponType == 15){
							if (!nearRangeOn) special.push_back(135);
						}
						//ブーメラン投げ
						if (chara->status->special[37] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(137);
						}
						//ドスクラッシュ
						if (chara->status->special[41] == 2 && chara->status->takeWeaponType == 12){
							special.push_back(141);
							if (middleRangeOn) special.push_back(141);
							if (nearRangeOn) special.push_back(141);
							if (nearRangeOn) special.push_back(141);
						}
						//気合打
						if (chara->status->special[42] == 2 && ((chara->status->takeType == 2 && chara->status->takeWeaponType == 1) || chara->status->takeWeaponType > 1)){
							special.push_back(142);
							if (middleRangeOn) special.push_back(142);
							if (middleRangeOn) special.push_back(142);
							if (nearRangeOn) special.push_back(142);
						}
						//窒息飛ばし
						if (chara->status->special[43] == 2 && chara->status->takeWeaponType == 1 && chara->status->takeType == 2){
							special.push_back(143);
						}
						//加速落とし
						if (chara->status->special[45] == 2 && chara->status->takeWeaponType == 1 && chara->status->takeType == 2){
							special.push_back(145);
						}
						//スクリューパイル
						if (chara->status->special[53] == 2 && chara->status->takeType == 6){
							special.push_back(153);
						}
						//必殺ドリブル
						if (chara->status->special[58] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(158);
							if (middleRangeOn) special.push_back(158);
							if (middleRangeOn) special.push_back(158);
							if (nearRangeOn) special.push_back(158);
						}
						//メガドライブ
						if (chara->status->special[61] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(161);
						}
						//土佐がつを
						if (chara->status->special[62] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(162);
						}
						//忍者シュート
						if (chara->status->special[63] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(163);
						}
						//バナナワニ
						if (chara->status->special[64] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(164);
						}
						//飛翔斬り
						if (chara->status->special[65] == 2 && chara->status->takeWeaponType == 12){
							special.push_back(165);
							if (middleRangeOn) special.push_back(165);
							if (middleRangeOn) special.push_back(165);
							if (nearRangeOn) special.push_back(165);
						}
						//ブレードシュート
						if (chara->status->special[66] == 2 && chara->status->takeWeaponType > 1 && !nearRangeOn){
							special.push_back(166);
						}
						//真空斬り
						if (chara->status->special[67] == 2 && chara->status->takeWeaponType == 12){
							special.push_back(167);
						}
						//地獄車
						if (chara->status->special[69] == 2 && chara->status->takeWeaponType == 1 && chara->status->takeType == 2){
							special.push_back(169);
						}
						//分銅ＳＰ
						if (chara->status->special[72] == 2 && chara->status->takeWeaponType == 15){
							special.push_back(172);
							if (middleRangeOn) special.push_back(172);
							if (middleRangeOn) special.push_back(172);
							if (nearRangeOn) special.push_back(172);
						}
						//鎖スクリュー
						if (chara->status->special[80] == 2 && chara->status->takeWeaponType == 15){
							special.push_back(180);
						}
						//ジャイアント
						if (chara->status->special[83] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(183);
						}
						//竹槍突き
						if (chara->status->special[87] == 2 && chara->status->takeWeaponType == 13){
							special.push_back(187);
							if (middleRangeOn) special.push_back(187);
							if (middleRangeOn) special.push_back(187);
							if (nearRangeOn) special.push_back(187);
						}
						//回転突き
						if (chara->status->special[88] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(188);
						}
						//ぶよぶよシュート
						if (chara->status->special[89] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(189);
						}
						//かっくんシュート
						if (chara->status->special[90] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(190);
						}
						//圧縮投げ
						if (chara->status->special[91] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(191);
						}
						//百舌落とし
						if (chara->status->special[92] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(192);
						}
						//アトミック落とし
						if (chara->status->special[93] == 2 && chara->status->takeWeaponType == 1 && chara->status->takeType == 2){
							special.push_back(193);
						}
						//人間スタンプ
						if (chara->status->special[94] == 2 && chara->status->takeType == 6){
							special.push_back(194);
						}
						//貫通シュート
						if (chara->status->special[96] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(196);
						}
						//ほえほえシュート
						if (chara->status->special[97] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(197);
						}
						//雷撃カーブ
						if (chara->status->special[99] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(199);
						}
						//忍打
						if (chara->status->special[101] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(201);
							if (middleRangeOn) special.push_back(201);
							if (middleRangeOn) special.push_back(201);
							if (middleRangeOn) special.push_back(201);
						}
						//モンゴルシュート
						if (chara->status->special[102] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(202);
						}
						//カナリアシュート
						if (chara->status->special[103] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(203);
						}
						//ピラニアシュート
						if (chara->status->special[104] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(204);
						}
						//オーソレシュート
						if (chara->status->special[105] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(205);
						}
						//巧打
						if (chara->status->special[106] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(206);
							if (middleRangeOn) special.push_back(206);
							if (middleRangeOn) special.push_back(206);
							if (nearRangeOn) special.push_back(206);
						}
						//ホップ
						if (chara->status->special[107] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(207);
						}
						//ナッツシュート
						if (chara->status->special[144] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(244);
						}
						//アッパーシュート
						if (chara->status->special[145] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(245);
						}
						//爆風シュート
						if (chara->status->special[146] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(246);
						}
						//真空シュート
						if (chara->status->special[147] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(247);
						}
						//ゼットシュート
						if (chara->status->special[148] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(248);
						}
						//山田のシュート
						if (chara->status->special[149] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(249);
						}
						//気合球
						if (chara->status->special[150] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(250);
						}
						//ばく転首投げ
						if (chara->status->special[151] == 2 && (chara->status->takeType == 12 || chara->status->takeType == 142)){
							special.push_back(251);
						}
						//首掴み落とし
						if (chara->status->special[152] == 2 && chara->status->takeWeaponType == 1 && (chara->status->takeType == 2 || chara->status->takeType == 142)){
							special.push_back(252);
						}
						//超速球
						if (chara->status->special[153] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(253);
						}
						//串刺しシュート
						if (chara->status->special[154] == 2 && chara->status->takeWeaponType > 1){
							special.push_back(254);
						}
						//強打
						if (chara->status->special[155] == 2 && ((chara->status->takeType == 2 && chara->status->takeWeaponType == 1) || chara->status->takeWeaponType > 1)){
							special.push_back(255);
							if (middleRangeOn) special.push_back(255);
							if (middleRangeOn) special.push_back(255);
							if (nearRangeOn) special.push_back(255);
						}
					}
					//マッハパンチ
					if (chara->status->special[0] == 2 && (chara->status->takeType == 0 || (chara->status->merikenOn && chara->status->takeWeaponType == 14))){
						special.push_back(100);
						if (nearRangeOn) special.push_back(100);
						if (nearRangeOn) special.push_back(100);
						if (nearRangeOn) special.push_back(100);
					}
					//マッハパンチⅡ
					if (chara->status->special[15] == 2 && (chara->status->takeType == 0 || (chara->status->merikenOn && chara->status->takeWeaponType == 14))){
						special.push_back(115);
						if (nearRangeOn) special.push_back(115);
						if (nearRangeOn) special.push_back(115);
						if (nearRangeOn) special.push_back(115);
					}
					//変身技
					if ((chara->status->special[22] == 2 || chara->status->transformOn) && specialTime <= 0){
						special.push_back(122);
					}
					//ビッグバング
					if (chara->status->special[23] == 2 && chara->status->hitType == 3){
						special.push_back(123);
					}
					//爆弾パンチ
					if (chara->status->special[27] == 2 && (chara->status->takeType == 0 || (chara->status->merikenOn && chara->status->takeWeaponType == 14))){
						special.push_back(127);
					}
					//天殺拳
					if (chara->status->special[30] == 2 && (chara->status->takeType == 0 || (chara->status->merikenOn && chara->status->takeWeaponType == 14))){
						special.push_back(130);
					}
					//ためパンチ
					if (chara->status->special[36] == 2 && (chara->status->takeType == 0 || (chara->status->merikenOn && chara->status->takeWeaponType == 14))){
						special.push_back(136);
					}
					//オーラパンチ
					if (chara->status->special[39] == 2 && (chara->status->takeType == 0 || (chara->status->merikenOn && chara->status->takeWeaponType == 14))){
						special.push_back(139);
					}
					//ジャンプアッパー
					if (chara->status->special[54] == 2 && (chara->status->takeType == 0 || (chara->status->merikenOn && chara->status->takeWeaponType == 14))){
						special.push_back(154);
					}
					//燕返し
					if (chara->status->special[55] == 2 && chara->status->takeType != 12){
						special.push_back(155);
					}
					//トルネードパンチ
					if (chara->status->special[60] == 2 && (chara->status->takeType == 0 || (chara->status->merikenOn && chara->status->takeWeaponType == 14))){
						special.push_back(160);
					}
					//すーぱーげんこつ
					if (chara->status->special[71] == 2 && (chara->status->takeType == 0 || (chara->status->merikenOn && chara->status->takeWeaponType == 14))){
						special.push_back(171);
					}
					//テレポート
					if (chara->status->special[76] == 2){
						special.push_back(176);
					}
					//背負いスペシャル
					if (chara->status->special[157] == 2 && (chara->status->takeType == 0 || chara->status->takeType == 142)){
						special.push_back(257);
						if (nearRangeOn && chara->status->takeType == 0){
							special.push_back(257);
							special.push_back(257);
							special.push_back(257);
						}
					}
					if (special.size() > 0){
						rnd = (int)(rand() * special.size() / (1.0 + RAND_MAX));
						attackPattern = special[rnd];
						specialSucceed = true;
					}
					special.clear();
				}
				if (!specialSucceed){
					if (chara->status->takeType == 0 || (chara->status->merikenOn && chara->status->takeWeaponType == 14)){	//素手時
						rnd = (int)(rand() * 6 / (1.0 + RAND_MAX));
						if (rnd >= COMData[ATTACK + emotion]) attackPattern = 1;	//パンチ
						else attackPattern = 2;	//キック
					}else{	//武器持ち
						rnd = (int)(rand() * 72 / (1.0 + RAND_MAX));
						if (obedienceOn && weaponOperations == 1 && rnd > 20){	//作戦投げまくり
							rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
							if (rnd >= COMData[THROW + emotion]) attackPattern = 5;	//武器めちゃ投げ
							else attackPattern = 4;	//武器正確投げ
						}else if (obedienceOn && weaponOperations == 2 && rnd > 80){	//作戦使う
							rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
							if (rnd >= COMData[THROW + emotion]) attackPattern = 5;	//武器めちゃ投げ
							else attackPattern = 4;	//武器正確投げ
						}else if (obedienceOn && weaponOperations == 3 && rnd > 50){	//作戦ノーマル
							rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
							if (rnd >= COMData[THROW + emotion]) attackPattern = 5;	//武器めちゃ投げ
							else attackPattern = 4;	//武器正確投げ
						}else if ((!obedienceOn || weaponOperations == 0 || weaponOperations == 4) && rnd > COMData[USE + emotion] * 10 + 20){
							rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
							if (rnd >= COMData[THROW + emotion]) attackPattern = 5;	//武器めちゃ投げ
							else attackPattern = 4;	//武器正確投げ
						}else{
							attackPattern = 3;	//武器叩き
						}
					}
				}
				//襟つかみ
				if (targetChara->status->hitType == 3 && chara->status->yawaraOn && chara->status->takeType == 0 && targetChara->status->direc != chara->status->direc){
					rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
					if (rnd != 0){
						actionPattern = 1;
						jumpMode = 0;
						attackPattern = 0;
					}
				}else if (chara->status->takeType == 142){
					if (abs(attackPattern) < 100) attackPattern = 11;
				}
			}
		}
	}

	//武器持ち判定
	if (actionPattern != 4 && chara->status->takeWeaponType == 0) weaponChara = NULL;
	
//実行動
	//静止
	if (actionPattern == 0){
		//標的が右方向
		if (targetChara->status->x - chara->status->x > 0.0 * 2.0){
			if (chara->status->direc == 0) chara->inpc->xPush = 1;
		//標的が左方向
		}else if (targetChara->status->x - chara->status->x < 0.0 * 2.0){
			if (chara->status->direc == 1) chara->inpc->xPush = -1;
		}
		//走行は中止する
		if (chara->status->movestate == 2){
			if (chara->status->direc == 1) chara->inpc->xPush = -1;
			else if (chara->status->direc == 0) chara->inpc->xPush = 1;
		}
	//接近
	}else if (actionPattern == 1){
		if (movePattern == 0){			//歩行で近づく
			if (searchTime == 0 || 
			(secondTargetOn && 
			((secondTargetXdirec == 1 && chara->status->areaXCA >= secondTargetAreaX) || 
			(secondTargetXdirec == 0 && chara->status->areaXCA <= secondTargetAreaX)) && 
			((secondTargetYdirec == 1 && chara->status->areaYA >= secondTargetAreaY) || 
			(secondTargetYdirec == 0 && chara->status->areaYA <= secondTargetAreaY)))
			){
				secondTargetOn = false;
				searchTime = 0;
			}
			if (searchTime == 0 && !nowwallsearch){
				MostShort(targetChara->status->x, targetChara->status->y, targetChara->status->z, targetChara->status->widthdefault, targetChara->status->height, mostJumpHeight, mostJumpLength);
//				char chaa[20];
//				char chaaa[20];
//				sprintf(chaa, "手前　%d　%d", secondTargetAreaY, (int)(secondTargetOn));
//				sprintf(chaaa, "枠枠　%d", secondTargetAreaX);
//				MessageBox(NULL,chaa,chaaa,MB_OK);
			}
			//最短経路が有効か再チェック
			if (secondTargetOn && mostshortCall && !nowwallsearch){
				MostShort(secondTargetAreaX, secondTargetAreaY, secondTargetZ, mostJumpHeight, mostJumpLength);
				secondTargetOn = true;
			}
			//壁の前での後ずさり
			if (backTime != 0){
				chara->inpc->xPush = 0;
				chara->inpc->x = 0;
				//走行は中止する
				if (chara->status->movestate == 2){
					if (chara->status->direc == 1) chara->inpc->xPush = -1;
					else if (chara->status->direc == 0) chara->inpc->xPush = 1;
				}
			}
			if (backTime > 0) chara->inpc->xBack = -1;
			else if (backTime < 0) chara->inpc->xBack = 1;
			else{
				if (secondTargetOn){
					//標的が右方向
					if (secondTargetAreaX - chara->status->areaXCA > 0){
						if (chara->status->movestate == 2) chara->inpc->xPush = -1;
						ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostJumpHeight, mostJumpLength);
					//標的が左方向
					}else if (secondTargetAreaX - chara->status->areaXCA < 0){
						if (chara->status->movestate == 2) chara->inpc->xPush = 1;
						ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostJumpHeight, mostJumpLength);
					}else{
						chara->inpc->xPush = 0;
						chara->inpc->x = 0;
					}
				//標的が右方向
				}else if (targetChara->status->x - chara->status->x > 4.0 * 2.0){
					if (chara->status->movestate == 2) chara->inpc->xPush = -1;
					ObstacleMoveX(targetChara, 1, mostJumpHeight, mostJumpLength);
				//標的が左方向
				}else if (targetChara->status->x - chara->status->x < -4.0 * 2.0){
					if (chara->status->movestate == 2) chara->inpc->xPush = 1;
					ObstacleMoveX(targetChara, 0, mostJumpHeight, mostJumpLength);
				}else{
					chara->inpc->xPush = 0;
					chara->inpc->x = 0;
				}
			}
			//壁で進めない時
			if (wallXOn || wallXTime != 0){
				if (wallXTime == 0){
					wallXTime = (int)(rand() * 120 / (1.0 + RAND_MAX)) + 120;
					rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
					if (rnd == 0) wallXTime = -wallXTime;
				}
				if (secondTargetOn){
					if (secondTargetAreaY - chara->status->areaYA >= 0){
						ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostJumpHeight, mostJumpLength);
					}else if (secondTargetAreaY - chara->status->areaYA <= 0){
						ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostJumpHeight, mostJumpLength);
					}
				}else if (wallXTime > 0){
					ObstacleMoveY(targetChara, 1, mostJumpHeight, mostJumpLength);
				}else if (wallXTime < 0){
					ObstacleMoveY(targetChara, 0, mostJumpHeight, mostJumpLength);
				}
				if (!wallXOn) wallXTime *= 9;
				if (!wallXOn) wallXTime /= 10;
				if (wallYOn) wallXTime = -wallXTime;
			}else{
				if (secondTargetOn){
					//標的が下方向
					if (secondTargetAreaY - chara->status->areaYA > 0){
						ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostJumpHeight, mostJumpLength);
					//標的が上方向
					}else if (secondTargetAreaY - chara->status->areaYA < 0){
						ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostJumpHeight, mostJumpLength);
					}else{
						chara->inpc->yPush = 0;
						chara->inpc->y = 0;
					}
				//標的が下方向
				}else if (targetChara->status->y - chara->status->y > 4.0 * 2.0){
					ObstacleMoveY(targetChara, 1, mostJumpHeight, mostJumpLength);
				//標的が上方向
				}else if (targetChara->status->y - chara->status->y < -4.0 * 2.0){
					ObstacleMoveY(targetChara, 0, mostJumpHeight, mostJumpLength);
				}else{
					chara->inpc->yPush = 0;
					chara->inpc->y = 0;
				}
				//壁で進めない時
				if (secondTargetOn){
					if ((wallYOn && (double)((secondTargetAreaX - stg->outsideLeft) * 16) - chara->status->x - chara->status->widthdefault > -8.0 * 2.0 && (double)((secondTargetAreaX - stg->outsideLeft) * 16) - chara->status->x - chara->status->widthdefault < 8.0 * 2.0) || 
					wallTime != 0){
						//標的が下方向
						if (secondTargetAreaY - chara->status->areaYA > 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
						//標的が上方向
						}else if (secondTargetAreaY - chara->status->areaYA < 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
						}
						if (!wallYOn && wallTime == 0){
							wallTime = (int)(rand() * 10 / (1.0 + RAND_MAX)) + 5;
//							if ((double)((secondTargetAreaX - stg->outsideLeft) * 16) < chara->status->x) wallTime = -wallTime;
							rnd2 = (int)(rand() * 2 / (1.0 + RAND_MAX));
							if (rnd2 == 0) wallTime = -wallTime;
						}
						if (wallTime > 0){
							if (chara->status->movestate != 2 && chara->status->movestate != 4) chara->inpc->xPush = 1;
							else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
		//					ObstacleMoveX(targetChara, 1, mostDushJumpHeight, mostDushJumpLength);
						}else if (wallTime < 0){
							if (chara->status->movestate != 2 && chara->status->movestate != 4) chara->inpc->xPush = -1;
							else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
		//					ObstacleMoveX(targetChara, 0, mostDushJumpHeight, mostDushJumpLength);
						}
						if (wallXOn) wallTime = -wallTime;
						if (chara->status->movestate != 2 && chara->status->movestate != 4 && wallXTime == 0 && wallTime != 0){
							chara->inpc->punchPush = 0;
							chara->inpc->kickPush = 0;
							chara->inpc->punch = 0;
							chara->inpc->kick = 0;
						}
					}
				}else if ((wallYOn && targetChara->status->x - chara->status->x > -8.0 * 2.0 && targetChara->status->x - chara->status->x < 8.0 * 2.0) || 
				wallTime != 0){
					//標的が下方向
					if (targetChara->status->y - chara->status->y > 4.0 * 2.0){
						ObstacleMoveY(targetChara, 1, mostDushJumpHeight, mostDushJumpLength);
					//標的が上方向
					}else if (targetChara->status->y - chara->status->y < -4.0 * 2.0){
						ObstacleMoveY(targetChara, 0, mostDushJumpHeight, mostDushJumpLength);
					}
					if (!wallYOn && wallTime == 0){
						wallTime = (int)(rand() * 10 / (1.0 + RAND_MAX)) + 5;
//						if (targetChara->status->x < chara->status->x) wallTime = -wallTime;
						rnd2 = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (rnd2 == 0) wallTime = -wallTime;
					}
					if (wallTime > 0){
						if (chara->status->movestate != 2 && chara->status->movestate != 4) chara->inpc->xPush = 1;
						else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
	//					ObstacleMoveX(targetChara, 1, mostDushJumpHeight, mostDushJumpLength);
					}else if (wallTime < 0){
						if (chara->status->movestate != 2 && chara->status->movestate != 4) chara->inpc->xPush = -1;
						else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
	//					ObstacleMoveX(targetChara, 0, mostDushJumpHeight, mostDushJumpLength);
					}
					if (wallXOn) wallTime = -wallTime;
					if (chara->status->movestate != 2 && chara->status->movestate != 4 && wallXTime == 0 && wallTime != 0){
//					if (chara->status->movestate != 2 && chara->status->movestate != 4){
						chara->inpc->punchPush = 0;
						chara->inpc->kickPush = 0;
						chara->inpc->punch = 0;
						chara->inpc->kick = 0;
						jumpMode = 0;
					}
				}
			}
		}else if (movePattern == 1){	//走行で近づく
			if (searchTime == 0 || 
			(secondTargetOn && 
			((secondTargetXdirec == 1 && chara->status->areaXCA >= secondTargetAreaX) || 
			(secondTargetXdirec == 0 && chara->status->areaXCA <= secondTargetAreaX)) && 
			((secondTargetYdirec == 1 && chara->status->areaYA >= secondTargetAreaY) || 
			(secondTargetYdirec == 0 && chara->status->areaYA <= secondTargetAreaY)))
			){
				secondTargetOn = false;
				searchTime = 0;
			}
			if (searchTime == 0 && !nowwallsearch) MostShort(targetChara->status->x, targetChara->status->y, targetChara->status->z, targetChara->status->widthdefault, targetChara->status->height, mostDushJumpHeight, mostDushJumpLength);
			if (secondTargetOn && mostshortCall && !nowwallsearch){
				MostShort(secondTargetAreaX, secondTargetAreaY, secondTargetZ, mostDushJumpHeight, mostDushJumpLength);
				secondTargetOn = true;
			}
			//壁の前での後ずさり
			if (backTime != 0){
				chara->inpc->xPush = 0;
				chara->inpc->x = 0;
				//走行は中止する
				if (chara->status->movestate == 2){
					if (chara->status->direc == 1) chara->inpc->xPush = -1;
					else if (chara->status->direc == 0) chara->inpc->xPush = 1;
				}
			}
			if (backTime > 0) chara->inpc->xBack = -1;
			else if (backTime < 0) chara->inpc->xBack = 1;
			else{
				if (secondTargetOn){
					//標的が右方向
					if (secondTargetAreaX - chara->status->areaXCA >= 0){
						if (chara->status->movestate != 2) chara->inpc->xPush = 1;
						else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
						ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
					//標的が左方向
					}else if (secondTargetAreaX - chara->status->areaXCA <= 0){
						if (chara->status->movestate != 2) chara->inpc->xPush = -1;
						else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
						ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
					}
				//標的が右方向
				}else if (targetChara->status->x - chara->status->x > 0.0 * 2.0){
//					if (chara->status->yPushCount < 0) chara->inpc->xPush = -1;		//ぶるぶるして走らないのを防ぐ
					if (chara->status->movestate != 2) chara->inpc->xPush = 1;
					else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
					ObstacleMoveX(targetChara, 1, mostDushJumpHeight, mostDushJumpLength);
				//標的が左方向
				}else if (targetChara->status->x - chara->status->x <= 0.0 * 2.0){
//					if (chara->status->yPushCount > 0) chara->inpc->xPush = 1;		//ぶるぶるして走らないのを防ぐ
					if (chara->status->movestate != 2) chara->inpc->xPush = -1;
					else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
					ObstacleMoveX(targetChara, 0, mostDushJumpHeight, mostDushJumpLength);
				}
				if (chara->status->movestate != 2 && chara->status->movestate != 4){
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
				}
			}
			//壁で進めない時
			if (wallXOn || wallXTime != 0){
				chara->inpc->xPush = 0;
				//走行は中止する
				if (chara->status->movestate == 2){
					if (chara->status->direc == 1) chara->inpc->xPush = -1;
					else if (chara->status->direc == 0) chara->inpc->xPush = 1;
				}
				if (wallXTime == 0){
					wallXTime = (int)(rand() * 120 / (1.0 + RAND_MAX)) + 120;
					rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
					if (rnd == 0) wallXTime = -wallXTime;
				}
				if (secondTargetOn){
					if (secondTargetAreaY - chara->status->areaYA >= 0){
						ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
					}else if (secondTargetAreaY - chara->status->areaYA <= 0){
						ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
					}
				}else if (wallXTime > 0){
					ObstacleMoveY(targetChara, 1, mostDushJumpHeight, mostDushJumpLength);
				}else if (wallXTime < 0){
					ObstacleMoveY(targetChara, 0, mostDushJumpHeight, mostDushJumpLength);
				}
				if (!wallXOn) wallXTime *= 9;
				if (!wallXOn) wallXTime /= 10;
				if (wallYOn) wallXTime = -wallXTime;
			}else{
				if (secondTargetOn){
					//標的が下方向
					if (secondTargetAreaY - chara->status->areaYA > 0){
						ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
					//標的が上方向
					}else if (secondTargetAreaY - chara->status->areaYA < 0){
						ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
					}else{
						chara->inpc->yPush = 0;
						chara->inpc->y = 0;
					}
				//標的が下方向
				}else if (targetChara->status->y - chara->status->y > 4.0 * 2.0){
					ObstacleMoveY(targetChara, 1, mostDushJumpHeight, mostDushJumpLength);
				//標的が上方向
				}else if (targetChara->status->y - chara->status->y < -4.0 * 2.0){
					ObstacleMoveY(targetChara, 0, mostDushJumpHeight, mostDushJumpLength);
				}else{
					chara->inpc->yPush = 0;
					chara->inpc->y = 0;
				}
				//壁で進めない時
				if (secondTargetOn){
					if (wallYOn && (double)((secondTargetAreaX - stg->outsideLeft) * 16) - chara->status->x - chara->status->widthdefault > -4.0 * 2.0 && (double)((secondTargetAreaX - stg->outsideLeft) * 16) - chara->status->x - chara->status->widthdefault < 4.0 * 2.0){
						if (wallTime == 0){
							wallTime = (int)(rand() * 10 / (1.0 + RAND_MAX)) + 5;
							if ((double)((secondTargetAreaX - stg->outsideLeft) * 16) < chara->status->x) wallTime = -wallTime;
						}
						if (wallTime > 0){
							if (chara->status->movestate != 2) chara->inpc->xPush = 1;
							else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
							ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
						}else if (wallTime < 0){
							if (chara->status->movestate != 2) chara->inpc->xPush = -1;
							else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
							ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
						}
						if (wallXOn) wallTime = -wallTime;
					}
				}else if (wallYOn && targetChara->status->x - chara->status->x > -4.0 * 2.0 && targetChara->status->x - chara->status->x < 4.0 * 2.0){
					if (wallTime == 0){
						wallTime = (int)(rand() * 10 / (1.0 + RAND_MAX)) + 5;
						if (targetChara->status->x < chara->status->x) wallTime = -wallTime;
					}
					if (wallTime > 0){
						if (chara->status->movestate != 2) chara->inpc->xPush = 1;
						else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
						ObstacleMoveX(targetChara, 1, mostDushJumpHeight, mostDushJumpLength);
					}else if (wallTime < 0){
						if (chara->status->movestate != 2) chara->inpc->xPush = -1;
						else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
						ObstacleMoveX(targetChara, 0, mostDushJumpHeight, mostDushJumpLength);
					}
					if (wallXOn) wallTime = -wallTime;
				}
				if (chara->status->movestate != 2 && chara->status->movestate != 4 && wallXTime == 0){
//				if (chara->status->movestate != 2 && chara->status->movestate != 4){
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					jumpMode = 0;
				}
			}
		}
		if (targetChara->status->x - chara->status->x <= 8.0 * 2.0
		 && targetChara->status->x - chara->status->x >= -8.0 * 2.0
		 && targetChara->status->y - chara->status->y <= 4.0 * 2.0
		 && targetChara->status->y - chara->status->y >= -4.0 * 2.0
		 && targetChara->status->z - chara->status->z <= 8.0 * 2.0
		 && targetChara->status->z - chara->status->z >= -8.0 * 2.0){
			//走行は中止する
			if (chara->status->movestate == 2){
				if (chara->status->direc == 1) chara->inpc->xPush = -1;
				else if (chara->status->direc == 0) chara->inpc->xPush = 1;
			}
		}
	//離脱
	}else if (actionPattern == 2){
		//標的が右方向
		if (targetChara->status->x - chara->status->x >= 0.0 * 2.0){
			if (chara->status->movestate != 7) chara->inpc->xBackPush = -1;
			chara->inpc->xBack = -1;
		//標的が左方向
		}else if (targetChara->status->x - chara->status->x <= 0.0 * 2.0){
			if (chara->status->movestate != 7) chara->inpc->xBackPush = 1;
			chara->inpc->xBack = 1;
		}
		if (backY == 1){
			ObstacleMoveY(targetChara, 1, mostJumpHeight, mostJumpLength);
		}else if (backY == 2){
			ObstacleMoveY(targetChara, 0, mostJumpHeight, mostJumpLength);
		}
	//武器入手
	}else if (actionPattern == 4){
		if (!weaponChara){
			weaponNum = 0;
			for (int i = 0;i < otherChara.size();i++){
				if (otherChara[i]->status->weaponType >= 2) weaponNum++;
			}
			rnd = (int)(rand() * weaponNum / (1.0 + RAND_MAX));
			for (int i = 0;i < otherChara.size();i++){
				if (otherChara[i]->status->weaponType >= 2){
					if (rnd == 0){
						weaponChara = otherChara[i];
						break;
					}
					rnd--;
				}
			}
	//		weaponChara = otherChara[5];
		}
		if (weaponChara && weaponChara->status->weaponType <= 1){
			char chaa[20];
			char chaaa[20];
			sprintf(chaa, "actionPattern　%d", 73335);
			sprintf(chaaa, "枠　%d", 46);
			MessageBox(NULL,chaa,chaaa,MB_OK);
		}
		if (takeCount == 0 && chara->status->takeWeaponType == 0 && weaponChara){
			if (movePattern == 0){			//歩行で近づく
				if (searchTime == 0 || 
				(secondTargetOn && 
				((secondTargetXdirec == 1 && chara->status->areaXCA >= secondTargetAreaX) || 
				(secondTargetXdirec == 0 && chara->status->areaXCA <= secondTargetAreaX)) && 
				((secondTargetYdirec == 1 && chara->status->areaYA >= secondTargetAreaY) || 
				(secondTargetYdirec == 0 && chara->status->areaYA <= secondTargetAreaY)))
				){
					secondTargetOn = false;
					searchTime = 0;
				}
				if (searchTime == 0 && !nowwallsearch) MostShort(weaponChara->status->x + weaponChara->status->moveX * 2.0, weaponChara->status->y + weaponChara->status->moveY * 2.0, weaponChara->status->z, weaponChara->status->widthdefault, weaponChara->status->height, mostJumpHeight, mostJumpLength);
				if (secondTargetOn && mostshortCall && !nowwallsearch){
					MostShort(secondTargetAreaX, secondTargetAreaY, secondTargetZ, mostJumpHeight, mostJumpLength);
					secondTargetOn = true;
				}
				//壁の前での後ずさり
				if (backTime != 0){
					chara->inpc->xPush = 0;
					chara->inpc->x = 0;
					//走行は中止する
					if (chara->status->movestate == 2){
						if (chara->status->direc == 1) chara->inpc->xPush = -1;
						else if (chara->status->direc == 0) chara->inpc->xPush = 1;
					}
				}
				if (backTime > 0) chara->inpc->xBack = -1;
				else if (backTime < 0) chara->inpc->xBack = 1;
				else{
					if (secondTargetOn){
						//武器が右方向
						if (secondTargetAreaX - chara->status->areaXCA > 0){
							if (chara->status->movestate == 2) chara->inpc->xPush = -1;
							ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostJumpHeight, mostJumpLength);
						//武器が左方向
						}else if (secondTargetAreaX - chara->status->areaXCA < 0){
							if (chara->status->movestate == 2) chara->inpc->xPush = 1;
							ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostJumpHeight, mostJumpLength);
						}else{
							chara->inpc->xPush = 0;
							chara->inpc->x = 0;
						}
					//武器が右方向
					}else if (weaponChara->status->x + weaponChara->status->moveX * 2.0 + weaponChara->status->width * 2.0 - chara->status->x - chara->status->accelX * 2.0 - chara->status->width * 2.0 > 2.0 * 2.0){
						if (chara->status->movestate == 2) chara->inpc->xPush = -1;
						ObstacleMoveX(weaponChara, 1, mostJumpHeight, mostJumpLength);
					//武器が左方向
					}else if (weaponChara->status->x + weaponChara->status->moveX * 2.0 - chara->status->x - chara->status->accelX * 2.0 < -2.0 * 2.0){
						if (chara->status->movestate == 2) chara->inpc->xPush = 1;
						ObstacleMoveX(weaponChara, 0, mostJumpHeight, mostJumpLength);
					}else{
						chara->inpc->xPush = 0;
						chara->inpc->x = 0;
					}
				}
				//壁で進めない時
				if (wallXOn || wallXTime != 0){
					if (wallXTime == 0){
						wallXTime = (int)(rand() * 120 / (1.0 + RAND_MAX)) + 120;
						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (rnd == 0) wallXTime = -wallXTime;
					}
					if (secondTargetOn){
						if (secondTargetAreaY - chara->status->areaYA >= 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostJumpHeight, mostJumpLength);
						}else if (secondTargetAreaY - chara->status->areaYA <= 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostJumpHeight, mostJumpLength);
						}
					}else if (wallXTime > 0){
						ObstacleMoveY(weaponChara, 1, mostJumpHeight, mostJumpLength);
					}else if (wallXTime < 0){
						ObstacleMoveY(weaponChara, 0, mostJumpHeight, mostJumpLength);
					}
					if (!wallXOn) wallXTime *= 9;
					if (!wallXOn) wallXTime /= 10;
					if (wallYOn) wallXTime = -wallXTime;
				}else{
					if (secondTargetOn){
						//武器が下方向
						if (secondTargetAreaY - chara->status->areaYA > 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostJumpHeight, mostJumpLength);
						//武器が上方向
						}else if (secondTargetAreaY - chara->status->areaYA < 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostJumpHeight, mostJumpLength);
						}else{
							chara->inpc->yPush = 0;
							chara->inpc->y = 0;
						}
					//武器が下方向
					}else if (weaponChara->status->y + weaponChara->status->moveY * 2.0 - chara->status->y - chara->status->accelY > 1.0 * 2.0){
						ObstacleMoveY(weaponChara, 1, mostJumpHeight, mostJumpLength);
					//武器が上方向
					}else if (weaponChara->status->y + weaponChara->status->moveY * 2.0 - chara->status->y - chara->status->accelY < -1.0 * 2.0){
						ObstacleMoveY(weaponChara, 0, mostJumpHeight, mostJumpLength);
					}else{
						chara->inpc->yPush = 0;
						chara->inpc->y = 0;
					}
					//壁で進めない時
					if (secondTargetOn){
						if ((wallYOn && (double)((secondTargetAreaX - stg->outsideLeft) * 16) - chara->status->x - chara->status->accelX * 2.0 - chara->status->widthdefault > -8.0 * 2.0 && (double)((secondTargetAreaX - stg->outsideLeft) * 16) - chara->status->x - chara->status->accelX * 2.0 - chara->status->widthdefault < 8.0 * 2.0) || 
						wallTime != 0){
							//武器が下方向
							if (secondTargetAreaY - chara->status->areaYA > 0){
								ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
							//武器が上方向
							}else if (secondTargetAreaY - chara->status->areaYA < 0){
								ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
							}
							if (!wallYOn && wallTime == 0){
								wallTime = (int)(rand() * 10 / (1.0 + RAND_MAX)) + 5;
//								if ((double)((secondTargetAreaX - stg->outsideLeft) * 16) - chara->status->x - chara->status->accelX * 2.0 < 0.0 * 2.0) wallTime = -wallTime;
								rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
								if (rnd == 0) wallTime = -wallTime;
							}
							if (wallTime > 0){
								if (secondTargetZ == chara->status->z){
									ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
								}else{
									if (chara->status->movestate != 2 && chara->status->movestate != 4) chara->inpc->xPush = 1;
									else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
								}
		//						ObstacleMoveX(weaponChara, 1, mostDushJumpHeight, mostDushJumpLength);
							}else if (wallTime < 0){
								if (secondTargetZ == chara->status->z){
									ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
								}else{
									if (chara->status->movestate != 2 && chara->status->movestate != 4) chara->inpc->xPush = -1;
									else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
								}
		//						ObstacleMoveX(weaponChara, 0, mostDushJumpHeight, mostDushJumpLength);
							}
							if (wallXOn) wallTime = -wallTime;
							if (chara->status->movestate != 2 && chara->status->movestate != 4 && wallXTime == 0 && wallTime != 0){
								chara->inpc->punchPush = 0;
								chara->inpc->kickPush = 0;
								chara->inpc->punch = 0;
								chara->inpc->kick = 0;
							}
						}
//					if ((wallYOn && weaponChara->status->x + weaponChara->status->moveX * 2.0 + weaponChara->status->width * 2.0 - chara->status->x - chara->status->accelX * 2.0 - chara->status->width * 2.0 > 0.0 * 2.0 && weaponChara->status->x + weaponChara->status->moveX - chara->status->x - chara->status->accelX * 2.0 < 0.0 * 2.0) || 
					}else if ((wallYOn && weaponChara->status->x + weaponChara->status->moveX * 2.0 - chara->status->x - chara->status->accelX * 2.0 > -8.0 * 2.0 && weaponChara->status->x + weaponChara->status->moveX * 2.0 - chara->status->x - chara->status->accelX * 2.0 < 16.0 * 2.0) || 
					wallTime != 0){
						//武器が下方向
						if (weaponChara->status->y + weaponChara->status->moveY * 2.0 - chara->status->y - chara->status->accelY > 1.0 * 2.0){
							ObstacleMoveY(weaponChara, 1, mostDushJumpHeight, mostDushJumpLength);
						//武器が上方向
						}else if (weaponChara->status->y + weaponChara->status->moveY * 2.0 - chara->status->y - chara->status->accelY < -1.0 * 2.0){
							ObstacleMoveY(weaponChara, 0, mostDushJumpHeight, mostDushJumpLength);
						}
						if (!wallYOn && wallTime == 0){
							wallTime = (int)(rand() * 10 / (1.0 + RAND_MAX)) + 5;
//							if (weaponChara->status->x + weaponChara->status->moveX * 2.0 - chara->status->x - chara->status->accelX * 2.0 < 0.0 * 2.0) wallTime = -wallTime;
							rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
							if (rnd == 0) wallTime = -wallTime;
						}
						if (wallTime > 0){
							if (weaponChara->status->z == chara->status->z){
								ObstacleMoveX(weaponChara, 1, mostDushJumpHeight, mostDushJumpLength);
							}else{
								if (chara->status->movestate != 2 && chara->status->movestate != 4) chara->inpc->xPush = 1;
								else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
							}
	//						ObstacleMoveX(weaponChara, 1, mostDushJumpHeight, mostDushJumpLength);
						}else if (wallTime < 0){
							if (weaponChara->status->z == chara->status->z){
								ObstacleMoveX(weaponChara, 0, mostDushJumpHeight, mostDushJumpLength);
							}else{
								if (chara->status->movestate != 2 && chara->status->movestate != 4) chara->inpc->xPush = -1;
								else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
							}
	//						ObstacleMoveX(weaponChara, 0, mostDushJumpHeight, mostDushJumpLength);
						}
						if (wallXOn) wallTime = -wallTime;
						if (chara->status->movestate != 2 && chara->status->movestate != 4 && wallXTime == 0 && wallTime != 0){
//						if (chara->status->movestate != 2 && chara->status->movestate != 4){
							chara->inpc->punchPush = 0;
							chara->inpc->kickPush = 0;
							chara->inpc->punch = 0;
							chara->inpc->kick = 0;
							jumpMode = 0;
						}
					}else{
						wallTime = 0;
					}
				}
			}else if (movePattern == 1){	//走行で近づく
				if (searchTime == 0 || 
				(secondTargetOn && 
				((secondTargetXdirec == 1 && chara->status->areaXCA >= secondTargetAreaX) || 
				(secondTargetXdirec == 0 && chara->status->areaXCA <= secondTargetAreaX)) && 
				((secondTargetYdirec == 1 && chara->status->areaYA >= secondTargetAreaY) || 
				(secondTargetYdirec == 0 && chara->status->areaYA <= secondTargetAreaY)))
				){
					secondTargetOn = false;
					searchTime = 0;
				}
				if (searchTime == 0 && !nowwallsearch) MostShort(weaponChara->status->x + weaponChara->status->moveX * 2.0, weaponChara->status->y + weaponChara->status->moveY * 2.0, weaponChara->status->z, weaponChara->status->widthdefault, weaponChara->status->height, mostDushJumpHeight, mostDushJumpLength);
				if (secondTargetOn && mostshortCall && !nowwallsearch){
					MostShort(secondTargetAreaX, secondTargetAreaY, secondTargetZ, mostDushJumpHeight, mostDushJumpLength);
					secondTargetOn = true;
				}
				//壁の前での後ずさり
				if (backTime != 0){
					chara->inpc->xPush = 0;
					chara->inpc->x = 0;
					//走行は中止する
					if (chara->status->movestate == 2){
						if (chara->status->direc == 1) chara->inpc->xPush = -1;
						else if (chara->status->direc == 0) chara->inpc->xPush = 1;
					}
				}
				if (backTime > 0) chara->inpc->xBack = -1;
				else if (backTime < 0) chara->inpc->xBack = 1;
				else{
					if (secondTargetOn){
						//武器が右方向
						if (secondTargetAreaX - chara->status->areaXCA >= 0){
							if (chara->status->movestate != 2) chara->inpc->xPush = 1;
							else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
							ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
						//武器が左方向
						}else if (secondTargetAreaX - chara->status->areaXCA <= 0){
							if (chara->status->movestate != 2) chara->inpc->xPush = -1;
							else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
							ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
						}
					//武器が右方向
					}else if (weaponChara->status->x + weaponChara->status->moveX * 2.0 + weaponChara->status->width - chara->status->x - chara->status->accelX * 2.0 - chara->status->width >= 1.0 * 2.0){
						if (chara->status->movestate != 2) chara->inpc->xPush = 1;
						else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
						ObstacleMoveX(weaponChara, 1, mostDushJumpHeight, mostDushJumpLength);
					//武器が左方向
					}else if (weaponChara->status->x + weaponChara->status->moveX * 2.0 + weaponChara->status->width - chara->status->x - chara->status->accelX * 2.0 - chara->status->width < -1.0 * 2.0){
						if (chara->status->movestate != 2) chara->inpc->xPush = -1;
						else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
						ObstacleMoveX(weaponChara, 0, mostDushJumpHeight, mostDushJumpLength);
					}
					if (chara->status->movestate != 2 && chara->status->movestate != 4){
						chara->inpc->punchPush = 0;
						chara->inpc->kickPush = 0;
						chara->inpc->punch = 0;
						chara->inpc->kick = 0;
					}
				}
				//壁で進めない時
				if (wallXOn || wallXTime != 0){
					chara->inpc->xPush = 0;
					//走行は中止する
					if (chara->status->movestate == 2){
						if (chara->status->direc == 1) chara->inpc->xPush = -1;
						else if (chara->status->direc == 0) chara->inpc->xPush = 1;
					}
					if (wallXTime == 0){
						wallXTime = (int)(rand() * 120 / (1.0 + RAND_MAX)) + 120;
						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (rnd == 0) wallXTime = -wallXTime;
					}
					if (secondTargetOn){
						if (secondTargetAreaY - chara->status->areaYA >= 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
						}else if (secondTargetAreaY - chara->status->areaYA <= 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
						}
					}else if (wallXTime > 0){
						ObstacleMoveY(weaponChara, 1, mostDushJumpHeight, mostDushJumpLength);
					}else if (wallXTime < 0){
						ObstacleMoveY(weaponChara, 0, mostDushJumpHeight, mostDushJumpLength);
					}
					if (!wallXOn) wallXTime *= 9;
					if (!wallXOn) wallXTime /= 10;
					if (wallYOn) wallXTime = -wallXTime;
				}else{
					if (secondTargetOn){
						//武器が下方向
						if (secondTargetAreaY - chara->status->areaYA > 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
						//武器が上方向
						}else if (secondTargetAreaY - chara->status->areaYA < 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
						}else{
							chara->inpc->yPush = 0;
							chara->inpc->y = 0;
						}
					//武器が下方向
					}else if (weaponChara->status->y + weaponChara->status->moveY * 2.0 - chara->status->y - chara->status->accelY > 1.0 * 2.0){
						ObstacleMoveY(weaponChara, 1, mostDushJumpHeight, mostDushJumpLength);
					//武器が上方向
					}else if (weaponChara->status->y + weaponChara->status->moveY * 2.0 - chara->status->y - chara->status->accelY < -1.0 * 2.0){
						ObstacleMoveY(weaponChara, 0, mostDushJumpHeight, mostDushJumpLength);
					}else{
						chara->inpc->yPush = 0;
						chara->inpc->y = 0;
					}
					//壁で進めない時
					if (secondTargetOn){
						if (wallYOn && (double)((secondTargetAreaX - stg->outsideLeft) * 16) - chara->status->x - chara->status->accelX * 2.0 - chara->status->widthdefault > -8.0 * 2.0 && (double)((secondTargetAreaX - stg->outsideLeft) * 16) - chara->status->x - chara->status->accelX * 2.0 - chara->status->widthdefault < 8.0 * 2.0){
							if (wallTime == 0){
								wallTime = (int)(rand() * 10 / (1.0 + RAND_MAX)) + 5;
								if ((double)((secondTargetAreaX - stg->outsideLeft) * 16) < chara->status->x + chara->status->accelX * 2.0) wallTime = -wallTime;
							}
							if (wallTime > 0){
								if (chara->status->movestate != 2) chara->inpc->xPush = 1;
								else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
								ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
							}else if (wallTime < 0){
								if (chara->status->movestate != 2) chara->inpc->xPush = -1;
								else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
								ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
							}
							if (wallXOn) wallTime = -wallTime;
						}
					}else if (wallYOn && weaponChara->status->x + weaponChara->status->moveX * 2.0 - chara->status->x - chara->status->accelX * 2.0 > -8.0 * 2.0 && weaponChara->status->x + weaponChara->status->moveX * 2.0 - chara->status->x - chara->status->accelX * 2.0 < 16.0 * 2.0){
						if (wallTime == 0){
							wallTime = (int)(rand() * 10 / (1.0 + RAND_MAX)) + 5;
							if (weaponChara->status->x + weaponChara->status->moveX * 2.0 < chara->status->x + chara->status->accelX * 2.0) wallTime = -wallTime;
						}
						if (wallTime > 0){
							if (chara->status->movestate != 2) chara->inpc->xPush = 1;
							else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
							ObstacleMoveX(weaponChara, 1, mostDushJumpHeight, mostDushJumpLength);
						}else if (wallTime < 0){
							if (chara->status->movestate != 2) chara->inpc->xPush = -1;
							else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
							ObstacleMoveX(weaponChara, 0, mostDushJumpHeight, mostDushJumpLength);
						}
						if (wallXOn) wallTime = -wallTime;
					}
					if (chara->status->movestate != 2 && chara->status->movestate != 4 && wallXTime == 0){
//					if (chara->status->movestate != 2 && chara->status->movestate != 4){
						chara->inpc->punchPush = 0;
						chara->inpc->kickPush = 0;
						chara->inpc->punch = 0;
						chara->inpc->kick = 0;
						jumpMode = 0;
					}
				}
			}
			//武器拾い
			if (weaponChara->status->x + weaponChara->status->moveX * 2.0 - chara->status->x - chara->status->accelX * 2.0 <= 12.0 * 2.0
			 && weaponChara->status->x + weaponChara->status->moveX * 2.0 - chara->status->x - chara->status->accelX * 2.0 >= -4.0 * 2.0
			 && weaponChara->status->y + weaponChara->status->moveY * 2.0 - chara->status->y - chara->status->accelY <= 4.0 * 2.0
			 && weaponChara->status->y + weaponChara->status->moveY * 2.0 - chara->status->y - chara->status->accelY >= -4.0 * 2.0){
				//走行は中止する
				if (chara->status->movestate == 2){
					if (chara->status->direc == 1) chara->inpc->xPush = -1;
					else if (chara->status->direc == 0) chara->inpc->xPush = 1;
				}
				movePattern = 0;
			}
//			if (((chara->status->width >= weaponChara->status->width
//			 && weaponChara->status->x + weaponChara->status->moveX * 2.0 + weaponChara->status->width * 2.0 - chara->status->x - chara->status->accelX * 2.0 - chara->status->width * 2.0 <= 2.0 * 2.0
//			 && weaponChara->status->x + weaponChara->status->moveX * 2.0 - chara->status->x - chara->status->accelX * 2.0 >= -2.0 * 2.0)
//			 || (chara->status->width < weaponChara->status->width
//			 && chara->status->x + chara->status->accelX * 2.0 + chara->status->width * 2.0 - weaponChara->status->x + weaponChara->status->moveX * 2.0 - weaponChara->status->width * 2.0 <= 2.0 * 2.0
//			 && chara->status->x + chara->status->accelX * 2.0 - weaponChara->status->x + weaponChara->status->moveX * 2.0 >= -2.0 * 2.0))
			if (((weaponChara->status->width >= 8.5 && chara->status->x + chara->status->accelX * 2.0 + chara->status->width < weaponChara->status->x + weaponChara->status->moveX * 2.0 + weaponChara->status->width * 2.0 && chara->status->x + chara->status->accelX * 2.0 + chara->status->width > weaponChara->status->x + weaponChara->status->moveX * 2.0)		//基点は中心
			 || (weaponChara->status->width < 8.5 && chara->status->x + chara->status->accelX * 2.0 + chara->status->width < weaponChara->status->x + weaponChara->status->moveX * 2.0 + weaponChara->status->width * 2.0 + 4.0 * 2.0 && chara->status->x + chara->status->accelX * 2.0 + chara->status->width > weaponChara->status->x + weaponChara->status->moveX * 2.0 - 4.0 * 2.0))		//基点は中心
			 && weaponChara->status->y + weaponChara->status->moveY * 2.0 - chara->status->y - chara->status->accelY <= 4.0 * 2.0
			 && weaponChara->status->y + weaponChara->status->moveY * 2.0 - chara->status->y - chara->status->accelY >= -4.0 * 2.0){
				if (weaponChara->status->z - chara->status->z < 32.0 * 2.0
				 && weaponChara->status->z - chara->status->z > -2.0 * 2.0
				 && chara->status->hitType == 0){
					rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
					if (rnd == 0) chara->inpc->punchPush = 1;
					else chara->inpc->kickPush = 1;
					takeCount = 20;
					//台詞発生
					rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
					str = chara->status->charaName;
					str.append("「");
					str.append(spc->speechString[0 + rnd]);
					if (spchas) delete spchas;
					spchas = new SpeakChara(stcha, str);
					speakCount = 300;
					speechSound[0 + rnd]->play(chara->status->screenX + chara->status->width, chara->status->y, chara->status->z, chara->status->moveX, chara->status->moveY, chara->status->moveZ, false);
					speechOff = true;
				}else if (weaponChara->status->z - chara->status->z < -2.0 * 2.0 && chara->status->hitType == 0){
					rnd = (int)(rand() * 9 / (1.0 + RAND_MAX));
					if (rnd < 8){
						if (moveMode == 0){
							moveMode = rnd + 1;
							if (moveTime == 0) moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
						}
					}
				}else if (weaponChara->status->z - chara->status->z > 32.0 * 2.0 && chara->status->hitType == 0){
					jumpMode = 3;
				}
			}
		}else{
			//走行は中止する
			if (chara->status->movestate == 2){
				if (chara->status->direc == 1) chara->inpc->xPush = -1;
				else if (chara->status->direc == 0) chara->inpc->xPush = 1;
			}
		}
	//逃亡
	}else if (actionPattern == 5){
		//壁の前での後ずさり
		if (backTime != 0){
			chara->inpc->xPush = 0;
			chara->inpc->x = 0;
			//走行は中止する
			if (chara->status->movestate == 2){
				if (chara->status->direc == 1) chara->inpc->xPush = -1;
				else if (chara->status->direc == 0) chara->inpc->xPush = 1;
			}
		}
		if (backTime > 0) chara->inpc->xBack = -1;
		else if (backTime < 0) chara->inpc->xBack = 1;
		else{
			//標的が右方向
			if (targetChara->status->x - chara->status->x >= 0.0 * 2.0){
				if (chara->status->movestate != 2) chara->inpc->xPush = -1;
				else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
				ObstacleMoveX(targetChara, 0, mostDushJumpHeight, mostDushJumpLength);
			//標的が左方向
			}else if (targetChara->status->x - chara->status->x <= 0.0 * 2.0){
				if (chara->status->movestate != 2) chara->inpc->xPush = 1;
				else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
				ObstacleMoveX(targetChara, 1, mostDushJumpHeight, mostDushJumpLength);
			}
			if (chara->status->movestate != 2 && chara->status->movestate != 4){
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
			}
		}
		if (chara->status->screenX - 0.01 <= -16.0 * 2.0 || chara->status->screenX + 0.01 >= 640.0){
			chara->status->deleteCall = true;
			if (chara->status->takeStatus && chara->status->takeStatus->weaponType >= 2) chara->status->takeStatus->deleteCall = true;
		}
	//武器持ち込み
	}else if (actionPattern == 6){
		bool leftOn = false;
		bool rightOn = false;
		for (int i = 0;i < stg->topographyDepth;i++){
			if (stg->topogHeight[i][(int)(-backX / 16.0) + stg->outsideLeft] < 500 && (int)(-backX / 16.0) + stg->outsideLeft - 1 >= 0 && stg->topogHeight[i][(int)(-backX / 16.0) + stg->outsideLeft - 1] < 500 && (int)(-backX / 16.0) + stg->outsideLeft - 2 >= 0 && stg->topogHeight[i][(int)(-backX / 16.0) + stg->outsideLeft - 2] < 500){
				leftOn = true;
			}
			if (stg->topogHeight[i][(int)((-backX + 640.0) / 16.0) + stg->outsideLeft - 1] < 500 && (int)((-backX + 640.0) / 16.0) + stg->outsideLeft < stg->topographyWidth && stg->topogHeight[i][(int)((-backX + 640.0) / 16.0) + stg->outsideLeft] < 500 && (int)((-backX + 640.0) / 16.0) + stg->outsideLeft + 1 < stg->topographyWidth && stg->topogHeight[i][(int)((-backX + 640.0) / 16.0) + stg->outsideLeft + 1] < 500){
				rightOn = true;
			}
		}
		if (searchTime == 0 || 
		(secondTargetOn && 
		((secondTargetXdirec == 1 && chara->status->areaXCA >= secondTargetAreaX) || 
		(secondTargetXdirec == 0 && chara->status->areaXCA <= secondTargetAreaX)) && 
		((secondTargetYdirec == 1 && chara->status->areaYA >= secondTargetAreaY) || 
		(secondTargetYdirec == 0 && chara->status->areaYA <= secondTargetAreaY)))
		){
			secondTargetOn = false;
			searchTime = 0;
		}
		if (searchTime == 0 && !nowwallsearch){
			if ((targetChara->status->x - chara->status->x >= 0.0 * 2.0 && leftOn) || !rightOn) MostShort((double)((0 - stg->outsideLeft) * 16), chara->status->y, chara->status->z, chara->status->widthdefault, chara->status->height, mostDushJumpHeight, mostDushJumpLength);
			else if ((targetChara->status->x - chara->status->x <= 0.0 * 2.0 && rightOn) || !leftOn) MostShort((double)((stg->topographyWidth - 1 - stg->outsideLeft - 1) * 16), chara->status->y, chara->status->z, chara->status->widthdefault, chara->status->height, mostDushJumpHeight, mostDushJumpLength);
		}
		if (secondTargetOn && mostshortCall && !nowwallsearch){
			MostShort(secondTargetAreaX, secondTargetAreaY, secondTargetZ, mostDushJumpHeight, mostDushJumpLength);
			secondTargetOn = true;
		}
		//壁の前での後ずさり
		if (backTime != 0){
			chara->inpc->xPush = 0;
			chara->inpc->x = 0;
			//走行は中止する
			if (chara->status->movestate == 2){
				if (chara->status->direc == 1) chara->inpc->xPush = -1;
				else if (chara->status->direc == 0) chara->inpc->xPush = 1;
			}
		}
		if (backTime > 0) chara->inpc->xBack = -1;
		else if (backTime < 0) chara->inpc->xBack = 1;
		else{
			if (secondTargetOn){
				//標的が右方向
				if (secondTargetAreaX - chara->status->areaXCA >= 0){
					if (chara->status->movestate != 2) chara->inpc->xPush = 1;
					else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
					ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
				//標的が左方向
				}else if (secondTargetAreaX - chara->status->areaXCA <= 0){
					if (chara->status->movestate != 2) chara->inpc->xPush = -1;
					else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
					ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
				}
			//標的が右方向
			}else if ((targetChara->status->x - chara->status->x >= 0.0 * 2.0 && leftOn) || !rightOn){
				if (chara->status->movestate != 2) chara->inpc->xPush = -1;
				else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
				ObstacleMoveX(targetChara, 0, mostDushJumpHeight, mostDushJumpLength);
			//標的が左方向
			}else if ((targetChara->status->x - chara->status->x <= 0.0 * 2.0 && rightOn) || !leftOn){
				if (chara->status->movestate != 2) chara->inpc->xPush = 1;
				else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
				ObstacleMoveX(targetChara, 1, mostDushJumpHeight, mostDushJumpLength);
			}
			if (chara->status->movestate != 2 && chara->status->movestate != 4){
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
			}
		}
		//壁で進めない時
		if (wallXOn || wallXTime != 0){
			chara->inpc->xPush = 0;
			//走行は中止する
			if (chara->status->movestate == 2){
				if (chara->status->direc == 1) chara->inpc->xPush = -1;
				else if (chara->status->direc == 0) chara->inpc->xPush = 1;
			}
			if (wallXTime == 0){
				wallXTime = (int)(rand() * 120 / (1.0 + RAND_MAX)) + 120;
				rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
				if (rnd == 0) wallXTime = -wallXTime;
			}
			if (wallXTime > 0){
				ObstacleMoveY(NULL, 1, mostDushJumpHeight, mostDushJumpLength);
			}else if (wallXTime < 0){
				ObstacleMoveY(NULL, 0, mostDushJumpHeight, mostDushJumpLength);
			}
			if (!wallXOn) wallXTime *= 9;
			if (!wallXOn) wallXTime /= 10;
			if (wallYOn) wallXTime = -wallXTime;
		}else{
			if (secondTargetOn){
				//標的が下方向
				if (secondTargetAreaY - chara->status->areaYA > 0){
					ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
				//標的が上方向
				}else if (secondTargetAreaY - chara->status->areaYA < 0){
					ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
				}else{
					chara->inpc->yPush = 0;
					chara->inpc->y = 0;
				}
				//壁で進めない時
				if (wallYOn && (double)((secondTargetAreaX - stg->outsideLeft) * 16) - chara->status->x - chara->status->widthdefault > -8.0 * 2.0 && (double)((secondTargetAreaX - stg->outsideLeft) * 16) - chara->status->x - chara->status->widthdefault < 8.0 * 2.0){
					if (wallTime == 0){
						wallTime = (int)(rand() * 10 / (1.0 + RAND_MAX)) + 5;
						if ((double)((secondTargetAreaX - stg->outsideLeft) * 16) < chara->status->x) wallTime = -wallTime;
					}
					if (wallTime > 0){
						if (chara->status->movestate != 2) chara->inpc->xPush = 1;
						else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
						ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
					}else if (wallTime < 0){
						if (chara->status->movestate != 2) chara->inpc->xPush = -1;
						else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
						ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
					}
					if (wallXOn) wallTime = -wallTime;
				}
			}
			if (chara->status->movestate != 2 && chara->status->movestate != 4 && wallXTime == 0){
//			if (chara->status->movestate != 2 && chara->status->movestate != 4){
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				jumpMode = 0;
			}
		}
		if (chara->status->takeWeaponType == 0 && chara->status->hitType == 0){
			if (chara->status->screenX - 0.01 <= -16.0 * 2.0 || chara->status->screenX + 0.01 >= 640.0){
				chara->status->weaponCall = bringWeapon;
				chara->status->bringResetOn = true;
//				tacticsEndCall = true;
				actionPattern = 1;
				speechOff = true;
			}
		}
	}else{
		//標的が右方向
		if (targetChara->status->x - chara->status->x >= 0.0 * 2.0){
			if (chara->status->direc == 0) chara->inpc->x = 1;
		//標的が左方向
		}else if (targetChara->status->x - chara->status->x <= 0.0 * 2.0){
			if (chara->status->direc == 1) chara->inpc->x = -1;
		}
		//走行は中止する
		if (chara->status->movestate == 2){
			if (chara->status->direc == 1) chara->inpc->xPush = -1;
			else if (chara->status->direc == 0) chara->inpc->xPush = 1;
		}
	}


	//現行動維持時間
	if (activeTime <= 0){
		activeTime = (int)(rand() * 90 / (1.0 + RAND_MAX)) + 30;
	}
	activeTime--;

	//現攻撃維持時間
	if (attackTime <= 0){
		attackTime = (int)(rand() * 20 / (1.0 + RAND_MAX)) + 10;
	}
	attackTime--;
	
	//現戦術維持時間
	if (tacticsTime <= 0){
		tacticsTime = (int)(rand() * 240 / (1.0 + RAND_MAX)) + 180;
	}
	tacticsTime--;

	//現移動維持時間
	if (moveTime > 0) moveTime--;

	//現感情維持時間
	emotionTime--;
	if (emotionTime <= 0){
		emotionTime = 0;
		emotion = 0;
	}
	
	//必殺技維持時間
	if (specialTime > 0) specialTime--;
	
	//捜査維持時間
	if (searchTime <= 0){
		searchTime = (int)(rand() * 120 / (1.0 + RAND_MAX)) + 60;
	}
	searchTime--;

if (0){
}
	
	//攻撃動作
	double moveX;
	double moveY;
	double moveZ;
	if (abs(attackPattern) < 100){
	if (attackPattern == 0){		//無攻撃
		attackSucceed = false;
	}else if (attackPattern == 1){		//パンチ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = chara->status->moveY * 10.0;
			moveZ = 0.0;
		}
		if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 28.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -28.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->punchPush = 1;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 2){		//キック
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->kungfuOn && chara->status->movestate == 4){	//カンフーキック時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = chara->status->moveY * 10.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->kungfuOn && chara->status->movestate == 4 && 
		((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 27.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -14.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -27.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 14.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 17.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -36.0 * 2.0){
			if (chara->status->attackType == 0 || chara->status->cancelOn || chara->status->attackType == 26){
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 1;
				chara->inpc->punch = 0;
				chara->inpc->kick = 1;
				attackSucceed = true;
			}
		}else if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 29.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -29.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 21.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 1;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 3){		//武器叩き
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = chara->status->moveY * 10.0;
			moveZ = 0.0;
		}
		double weaponX;
		if (chara->status->takeWeaponType == 2){		//戸板
			weaponX = 17.0;
		}else if (chara->status->takeWeaponType == 3){			//桶
			weaponX = 13.0;
		}else if (chara->status->takeWeaponType == 4){			//切り株
			weaponX = 11.0;
		}else if (chara->status->takeWeaponType == 5){			//岩
			weaponX = 13.0;
		}else if (chara->status->takeWeaponType == 6){			//大八車
			weaponX = 23.0;
		}else if (chara->status->takeWeaponType == 11){		//石ころ
			weaponX = 7.0;
		}else if (chara->status->takeWeaponType == 12){		//長ドス
			weaponX = 14.0;
		}else if (chara->status->takeWeaponType == 13){		//竹やり
			weaponX = 19.0;
		}else if (chara->status->takeWeaponType == 14){		//寸鉄
			weaponX = 5.0;
		}else if (chara->status->takeWeaponType == 15){		//分銅鎖
			weaponX = 19.0;
		}else if (chara->status->takeWeaponType == 16){		//焙烙玉
			weaponX = 9.0;
		}else if (chara->status->takeWeaponType == 17){		//花火
			weaponX = 9.0;
		}
		if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= (19.0 + weaponX) * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -8.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -(19.0 + weaponX) * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 8.0 * 2.0 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
		targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0 && 
		(targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0 || 
		chara->status->zantetsuOn && chara->status->takeWeaponType == 12 && targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0)){	//斬鉄状態
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->punchPush = 1;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 4){		//武器正確投げ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		if (chara->status->takeType == 0){	//アイテム無ければ終了
			attackSucceed = true;
		}else{
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= 0.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 0.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ <= 120.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ >= -80.0 * 2.0){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
					if (chara->status->takeWeaponType == 1 && takeCount <= 0){
						rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
						str = chara->status->charaName;
						str.append("「");
						str.append(spc->speechString[32 + rnd]);
						if (spchas) delete spchas;
						spchas = new SpeakChara(stcha, str);
						speakCount = 300;
						speechSound[32 + rnd]->play(chara->status->screenX + chara->status->width, chara->status->y, chara->status->z, chara->status->moveX, chara->status->moveY, chara->status->moveZ, false);
						takeCount = 20;
					}
				}
			}else{
				attackSucceed = false;
			}
		}
	}else if (attackPattern == 5){		//武器めちゃ投げ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
		if (chara->status->takeType == 0){	//アイテム無ければ終了
			attackSucceed = true;
		}else{
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= 0.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 0.0 * 2.0
			 && chara->status->direc == 0))
			 && rnd == 0){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
					if (chara->status->takeWeaponType == 1 && takeCount <= 0){
						rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
						str = chara->status->charaName;
						str.append("「");
						str.append(spc->speechString[32 + rnd]);
						if (spchas) delete spchas;
						spchas = new SpeakChara(stcha, str);
						speakCount = 300;
						speechSound[32 + rnd]->play(chara->status->screenX + chara->status->width, chara->status->y, chara->status->z, chara->status->moveX, chara->status->moveY, chara->status->moveZ, false);
						takeCount = 20;
					}
				}
			}else{
				attackSucceed = false;
			}
		}
	}else if (attackPattern == 6){		//持ち上げ
		if (chara->status->takeTopType == 1){
			if (chara->status->takeType != 2){
				chara->inpc->punchPush = 1;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
			}else{
				attackSucceed = true;
			}
			if (chara->status->takeType == 0 && chara->status->hitType == 0 && takeCount <= 0){
				rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
				str = chara->status->charaName;
				str.append("「");
				str.append(spc->speechString[20 + rnd]);
				if (spchas) delete spchas;
				spchas = new SpeakChara(stcha, str);
				speakCount = 300;
				speechSound[20 + rnd]->play(chara->status->screenX + chara->status->width, chara->status->y, chara->status->z, chara->status->moveX, chara->status->moveY, chara->status->moveZ, false);
				takeCount = 20;
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 7){		//足持ち
		if (chara->status->takeMiddleType == 2){
			if (chara->status->takeType != 6){
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 1;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}else{
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 8){		//馬乗り
/*		if (chara->status->takeBottomType == 3){
			if (chara->status->groundDirec == 1){
				chara->inpc->y = -1;
			}else if (chara->status->groundDirec == 2){
				chara->inpc->y = 1;
			}
		}
*/		if (chara->status->y < targetChara->status->y){
				chara->inpc->y = 1;
		}else{
				chara->inpc->y = -1;
		}
		attackSucceed = false;
		if (chara->status->takeType != 0) attackSucceed = true;
	}else if (attackPattern == 9){		//ストンピング
		attackSucceed = false;
		if (chara->status->takeBottomType == 3){
			if (chara->status->movestate != 3 && chara->status->movestate != 4){
				chara->inpc->punchPush = 1;
				chara->inpc->kickPush = 1;
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}else{
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}
		}
		if (chara->status->z - chara->status->topographyZ - chara->status->floatZ == 0.0 && chara->status->attackType == 17){
			attackSucceed = true;
		}
	}else if (attackPattern == 10){		//山田の巻物
		attackSucceed = false;
		if (chara->status->takeType == 0){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->yPush = -1;
				chara->inpc->y = -1;
			}
		}else{
			attackSucceed = true;
		}
		if (chara->status->attackType == 26) attackSucceed = true;
	}else if (attackPattern == 11){		//背負い投げ、よろめき飛ばし
		rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
		if (rnd == 0){
			chara->inpc->punchPush = 1;
			chara->inpc->kickPush = 0;
		}else{
			chara->inpc->punchPush = 0;
			chara->inpc->kickPush = 1;
		}
		chara->inpc->punch = 0;
		chara->inpc->kick = 0;
		attackSucceed = true;
	}else if (attackPattern == 12){		//スライディングエルボー
		moveX = 0.0;
		moveY = 0.0;
		moveZ = 0.0;
		attackSucceed = false;
		jumpMode = 0;
		if (targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
		targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				chara->inpc->xPush = 0;
				chara->inpc->x = 0;
				chara->inpc->yPush = 1;
				chara->inpc->y = 1;
			}
		}
		if (chara->status->attackType != 0 || chara->status->takeType != 0 || chara->status->baseOn || 
		(chara->status->direc == 0 && !(chara->status->topographySlope >= 1 && chara->status->topographySlope <= 5)) || 
		(chara->status->direc == 1 && !(chara->status->topographySlope >= 6 && chara->status->topographySlope <= 10))
		){
			attackSucceed = true;
		}
	}else if (attackPattern == 13){		//スライディングエルボー手前
		moveX = 0.0;
		moveY = 0.0;
		moveZ = 0.0;
		attackSucceed = false;
		jumpMode = 0;
		if ((chara->status->movestate != 2 && 
		((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 24.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -10.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -24.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 10.0 * 2.0 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0) || 
		(chara->status->movestate == 2 && 
		((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -10.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 10.0 * 2.0 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				chara->inpc->xPush = 0;
				chara->inpc->x = 0;
				chara->inpc->yPush = 1;
				chara->inpc->y = 1;
			}
		}
		if (chara->status->attackType != 0 || chara->status->takeType != 0 || chara->status->baseOn || 
		!(chara->status->topographySlope >= 11 && chara->status->topographySlope <= 14)){
			attackSucceed = true;
		}
	}else if (attackPattern == 14){		//スライディングエルボー奥
		moveX = 0.0;
		moveY = 0.0;
		moveZ = 0.0;
		attackSucceed = false;
		jumpMode = 0;
		if ((chara->status->movestate != 2 && 
		((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 24.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -10.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -24.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 10.0 * 2.0 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0) || 
		(chara->status->movestate == 2 && 
		((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -10.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 10.0 * 2.0 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				chara->inpc->xPush = 0;
				chara->inpc->x = 0;
				chara->inpc->yPush = 1;
				chara->inpc->y = 1;
			}
		}
		if (chara->status->attackType != 0 || chara->status->takeType != 0 || chara->status->baseOn || 
		!(chara->status->topographySlope >= 15 && chara->status->topographySlope <= 18)){
			attackSucceed = true;
		}
	}
	}else if (abs(attackPattern) < 200){
	if (attackPattern == 100){		//マッハパンチ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 28.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -8.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -28.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 8.0 * 2.0 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
		targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && (chara->status->takeType == 0 || (chara->status->merikenOn && chara->status->takeWeaponType == 14))){
				chara->inpc->specialPush[0] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 101){		//マッハキック
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 29.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -8.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -29.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 8.0 * 2.0 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
		targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ <= 21.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeType == 0){
				chara->inpc->specialPush[1] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 102){		//マッハ叩き
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		double weaponX;
		if (chara->status->takeWeaponType == 2){		//戸板
			weaponX = 17.0;
		}else if (chara->status->takeWeaponType == 3){			//桶
			weaponX = 13.0;
		}else if (chara->status->takeWeaponType == 4){			//切り株
			weaponX = 11.0;
		}else if (chara->status->takeWeaponType == 5){			//岩
			weaponX = 13.0;
		}else if (chara->status->takeWeaponType == 6){			//大八車
			weaponX = 23.0;
		}else if (chara->status->takeWeaponType == 11){		//石ころ
			weaponX = 5.0;
		}else if (chara->status->takeWeaponType == 12){		//長ドス
			weaponX = 14.0;
		}else if (chara->status->takeWeaponType == 13){		//竹やり
			weaponX = 19.0;
		}else if (chara->status->takeWeaponType == 14){		//寸鉄
			weaponX = 7.0;
		}else if (chara->status->takeWeaponType == 15){		//分銅鎖
			weaponX = 19.0;
		}else if (chara->status->takeWeaponType == 16){		//焙烙玉
			weaponX = 9.0;
		}else if (chara->status->takeWeaponType == 17){		//花火
			weaponX = 9.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= (19.0 + weaponX) * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -8.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -(19.0 + weaponX) * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 8.0 * 2.0 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
		targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeType > 0 && chara->status->takeType != 6 && chara->status->takeType != 12){
				chara->inpc->specialPush[2] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 103){		//マッハきうきう
		chara->inpc->specialPush[3] = 1;
		chara->inpc->punchPush = 0;
		chara->inpc->kickPush = 0;
		chara->inpc->punch = 0;
		chara->inpc->kick = 0;
		attackSucceed = true;
	}else if (attackPattern == 104){		//マッハスイング
		chara->inpc->specialPush[4] = 1;
		rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
		if (rnd == 0){
			chara->inpc->punchPush = 1;
			chara->inpc->kickPush = 0;
			chara->inpc->punch = 0;
			chara->inpc->kick = 0;
		}else{
			chara->inpc->punchPush = 0;
			chara->inpc->kickPush = 1;
			chara->inpc->punch = 0;
			chara->inpc->kick = 0;
		}
		attackSucceed = true;
	}else if (attackPattern == 105){		//マッハふみふみ
		attackSucceed = false;
		if (chara->status->takeBottomType == 3){
			if (chara->status->movestate != 3 && chara->status->movestate != 4){
				chara->inpc->specialPush[5] = 1;
			}else if (chara->status->attackType == 105){
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
			}
		}
		if (chara->status->z - chara->status->topographyZ - chara->status->floatZ == 0.0 && chara->status->attackType == 105 && chara->status->attackCount == 0){
			attackSucceed = true;
		}
	}else if (attackPattern == 106){		//すくりゅう
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		if (chara->status->movestate != 2){	//歩行時
			if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= mostJumpLength * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -mostJumpLength * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
			 && chara->status->movestate != 3 && chara->status->movestate != 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[6] = 1;
					jumpMode = 3;
					attackSucceed = true;
				}else{
					attackSucceed = false;
				}
			}else{
				attackSucceed = false;
			}
		}else if (chara->status->movestate == 2){	//走行時
			if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= mostDushJumpLength * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -mostDushJumpLength * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
			 && chara->status->movestate != 3 && chara->status->movestate != 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[6] = 1;
					jumpMode = 3;
					attackSucceed = true;
				}else{
					attackSucceed = false;
				}
			}else{
				attackSucceed = false;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 107){		//ニトロアタック
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = chara->status->moveY * 10.0;
			moveZ = 0.0;
		}
		if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 24.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -24.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[7] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 109){		//旋風脚
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 4){	//ダッシュジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->x - mostJumpLength - chara->status->x <= 30.0 * 2.0
			 && targetChara->status->x + mostJumpLength - chara->status->x >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->x - mostDushJumpLength - chara->status->x <= 30.0 * 2.0
			 && targetChara->status->x + mostDushJumpLength - chara->status->x >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 2;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 38.0 * 2.0 + chara->status->moveX * 32.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -25.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -38.0 * 2.0 + chara->status->moveX * 32.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 25.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 15.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -15.0 * 2.0
		 && (chara->status->movestate == 3 || chara->status->movestate == 4)){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeType == 0){
				chara->inpc->specialPush[9] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 110){		//ワープシュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 24.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -24.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ <= 120.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ >= -80.0 * 2.0
			 && chara->status->movestate != 3 && chara->status->movestate != 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[10] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 111){		//人間ドリル
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		if (((targetChara->status->x + targetChara->status->moveX * 18.0 - chara->status->x - moveX <= 28.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 18.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 18.0 - chara->status->x - moveX >= -28.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 18.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 18.0 - chara->status->y - moveY < 15.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 18.0 - chara->status->y - moveY > -15.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 28.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -28.0 * 2.0){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[11] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 112){		//人間ヘリ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType == 1 && chara->status->takeType == 2){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[12] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 113){		//人間魚雷
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType == 1 && chara->status->takeType == 2){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[13] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
				rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
				str = chara->status->charaName;
				str.append("「");
				str.append(spc->speechString[32 + rnd]);
				if (spchas) delete spchas;
				spchas = new SpeakChara(stcha, str);
				speakCount = 300;
				speechSound[32 + rnd]->play(chara->status->screenX + chara->status->width, chara->status->y, chara->status->z, chara->status->moveX, chara->status->moveY, chara->status->moveZ, false);
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 114){		//自分魚雷
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->x - mostJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 16.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -16.0 * 2.0){
				jumpMode = 3;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->x - mostDushJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostDushJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 16.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -16.0 * 2.0){
				jumpMode = 3;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -25.0 * 2.0 && 
		chara->status->moveX >= 0.0) || 
		(targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 25.0 * 2.0 && 
		chara->status->moveX <= 0.0) || 
		(targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -25.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 25.0 * 2.0)) && 
		(chara->status->movestate == 3 || chara->status->movestate == 4)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[14] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackTime = (int)(rand() * 60 / (1.0 + RAND_MAX)) + 30;
			}
		}
		if (chara->status->attackType == 114 && 
		(chara->status->attackHit || 
		(targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX < -25.0 * 2.0 && 
		chara->status->moveX >= 0.0) || 
		(targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX > 25.0 * 2.0 && 
		chara->status->moveX <= 0.0))){
			attackSucceed = true;
		}
		if (chara->status->takeType != 0) attackSucceed = true;
	}else if (attackPattern == -114){		//ダブル魚雷
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType == 1 && chara->status->takeType == 2){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[13] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				chara->inpc->y = -1;
				rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
				str = chara->status->charaName;
				str.append("「");
				str.append(spc->speechString[32 + rnd]);
				if (spchas) delete spchas;
				spchas = new SpeakChara(stcha, str);
				speakCount = 300;
				speechSound[32 + rnd]->play(chara->status->screenX + chara->status->width, chara->status->y, chara->status->z, chara->status->moveX, chara->status->moveY, chara->status->moveZ, false);
			}
		}else if (targetChara->status->hitType == 44){
			jumpMode = 0;
			moveMode = 0;
			if (chara->status->movestate != 3 && chara->status->movestate != 4){
				chara->inpc->punchPush = 1;
				chara->inpc->kickPush = 1;
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}else{
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}
			if (targetChara->status->x - chara->status->x > 2.0 * 2.0){
				chara->inpc->x = 1;
				chara->inpc->xBack = 1;
			}else if (targetChara->status->x - chara->status->x < 0.0 * 2.0){
				chara->inpc->x = -1;
				chara->inpc->xBack = -1;
			}else{
				chara->inpc->x = 0;
				chara->inpc->xPush = 0;
				chara->inpc->xBack = 0;
			}
			if (targetChara->status->y - chara->status->y > 10.0 * 2.0){
				chara->inpc->y = 1;
				chara->inpc->yPush = 1;
			}else if (targetChara->status->y - chara->status->y < -10.0 * 2.0){
				chara->inpc->y = -1;
				chara->inpc->yPush = -1;
			}else{
				chara->inpc->y = 0;
				chara->inpc->yPush = 0;
			}
			if ((targetChara->status->z + targetChara->status->moveZ * 2.0 - chara->status->z - chara->status->moveZ * 2.0 <= 20.0 * 2.0 || 
			targetChara->status->z + targetChara->status->moveZ * 2.0 - chara->status->z - chara->status->moveZ * 2.0 <= 20.0 * 2.0) && 
			(chara->status->movestate == 3 || chara->status->movestate == 4)){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[14] = 1;
				}
				specialTime = (int)(rand() * 240 / (1.0 + RAND_MAX)) + 120;
			}
		}
		if (targetChara->status->hitType != 12 && targetChara->status->hitType != 44){
			attackSucceed = true;
			specialTime = 0;
		}else if (chara->status->attackType == -114 && specialTime <= 0){
			chara->inpc->punchPush = 1;
			chara->inpc->kickPush = 1;
			chara->inpc->punch = 1;
			chara->inpc->kick = 1;
			if (chara->status->z - chara->status->topographyZ > 0.0){
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 115){		//マッハパンチⅡ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 28.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -8.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -28.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 8.0 * 2.0 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
		targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && (chara->status->takeType == 0 || (chara->status->merikenOn && chara->status->takeWeaponType == 14))){
				chara->inpc->specialPush[15] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 116){		//マッハキックⅡ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 29.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -8.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -29.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 8.0 * 2.0 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
		targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ <= 21.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeType == 0){
				chara->inpc->specialPush[16] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 117){		//すくりゅうⅡ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -20.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 20.0 * 2.0
		 && chara->status->direc == 0))
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[17] = 1;
				jumpMode = 3;
			}
		}
		if (chara->status->attackType == 117 && 
		((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX < -20.0 * 2.0 && 
		chara->status->moveX >= 0.0) || 
		(targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX > 20.0 * 2.0 && 
		chara->status->moveX <= 0.0))){
			chara->inpc->punchPush = 1;
			chara->inpc->kickPush = 1;
			chara->inpc->punch = 1;
			chara->inpc->kick = 1;
			if (chara->status->z - chara->status->topographyZ > 0.0){
				attackSucceed = true;
			}
		}
		if (chara->status->takeType != 0) attackSucceed = true;
	}else if (attackPattern == 118){		//張り手スペシャル
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 28.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -28.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 15.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -15.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[18] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 119){		//ドススペシャル
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 36.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -36.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 15.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -15.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 28.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeWeaponType == 12){
				chara->inpc->specialPush[19] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 120){		//頭突きスペシャル
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = chara->status->moveY * 10.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 33.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -33.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -28.0 * 2.0){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeType == 0){
				chara->inpc->specialPush[20] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 121){		//あんまスペシャル
		chara->inpc->specialPush[21] = 1;
		chara->inpc->punchPush = 0;
		chara->inpc->kickPush = 0;
		chara->inpc->punch = 0;
		chara->inpc->kick = 0;
		attackSucceed = true;
	}else if (attackPattern == 122){		//変身技
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if (chara->status->movestate != 3 && chara->status->movestate != 4){ 
				jumpMode = 1;
			}
		}
		if (chara->status->movestate == 3 || chara->status->movestate == 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[22] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
				specialTime = (int)(rand() * 480 / (1.0 + RAND_MAX)) + 120;
			}
		}
	}else if (attackPattern == 123){		//ビッグバング
		chara->inpc->specialPush[23] = 1;
		attackSucceed = true;
	}else if (attackPattern == 124){		//山田の術
		attackSucceed = false;
		if ((chara->status->attackType == 0 && chara->status->attackWait == 0) || (chara->status->cancelOn && chara->status->attackType != 124 && chara->status->attackWait != 124)){
			chara->inpc->specialPush[24] = 1;
			chara->inpc->punchPush = 0;
			chara->inpc->kickPush = 0;
			chara->inpc->punch = 0;
			chara->inpc->kick = 0;
		}else if (chara->status->attackType == 124){
			chara->inpc->specialPush[24] = 0;
			if ((enemyRangeOn && chara->status->preserveCount <= 28) || chara->status->preserveCount <= 0){
				chara->inpc->punchPush = 1;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
			}else{
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
			}
			if (chara->status->attackSucceed && chara->status->count < 10){
				attackSucceed = true;
			}
		}
		if (chara->status->takeType != 0) attackSucceed = true;
	}else if (attackPattern == 125){		//スピンアタック
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 120.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -120.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeType == 0){
				chara->inpc->specialPush[25] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 126){		//爆裂キック
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 96.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -12.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -96.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 12.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeType == 0){
				chara->inpc->specialPush[26] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 127){		//爆弾パンチ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 96.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -96.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && (chara->status->takeType == 0 || (chara->status->merikenOn && chara->status->takeWeaponType == 14))){
				chara->inpc->specialPush[27] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 128){		//ダブルチョップ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->x - mostJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->x - mostDushJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostDushJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 2;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 29.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -29.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && (chara->status->movestate == 3 || chara->status->movestate == 4)){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeType == 0){
				chara->inpc->specialPush[28] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 129){		//爆魔脚
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 96.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -96.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeType == 0){
				chara->inpc->specialPush[29] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 130){		//天殺拳
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 46.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -46.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeType == 0){
				chara->inpc->specialPush[30] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 131){		//五代スペシャル
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 77.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -77.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeWeaponType == 12){
				chara->inpc->specialPush[31] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 132){		//ヘッドボム
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 48.0 + (1.75 + chara->status->aStatus / 60.0) * 40.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -48.0 - (1.75 + chara->status->aStatus / 60.0) * 40.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0 + (1.75 + chara->status->aStatus / 60.0) * 20.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0 - (1.75 + chara->status->aStatus / 60.0) * 20.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeType == 0){
				chara->inpc->specialPush[32] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 133){		//大車輪投げ
		attackSucceed = false;
		if (chara->status->takeWeaponType == 1 && chara->status->takeType == 6){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[33] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 134){		//マッハチョップ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 28.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -28.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeType == 0){
				chara->inpc->specialPush[34] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 135){		//デビルチェーン
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		if (chara->status->takeType == 0){	//アイテムなければ終了
			attackSucceed = true;
		}else{
			if (((targetChara->status->x + targetChara->status->moveX * 12.0 - chara->status->x - moveX >= 0.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 12.0 - chara->status->x - moveX <= 0.0 * 2.0
			 && chara->status->direc == 0))
			){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[35] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 2;
				}
			}else{
				attackSucceed = false;
			}
		}
	}else if (attackPattern == 136){		//ためパンチ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeType != 0 && (!chara->status->merikenOn || chara->status->takeWeaponType != 14)){	//アイテム保持なら捨てる
			chara->inpc->punchPush = 0;
			chara->inpc->kickPush = 1;
			chara->inpc->punch = 0;
			chara->inpc->kick = 0;
		}else{
			if (!chara->status->preserveOn){	//ため保持でない時
				if ((chara->status->attackType == 0 || chara->status->cancelOn) && !chara->status->punchEndOn && !chara->status->weaponEndOn){
					chara->inpc->punchPush = 1;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
				}else if ((chara->status->attackType == 136 || chara->status->attackType == -136) && chara->status->count <= 28 && chara->status->count > 2){	//ためて敵がいたら発射
					if (targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
					 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
					 && targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0
					 && targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
						if (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 28.0 * 2.0
						 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0){
//							if (chara->status->attackType == 0 || chara->status->cancelOn){
								chara->inpc->specialPush[36] = 0;
								chara->inpc->punchPush = 0;
								chara->inpc->kickPush = 0;
								chara->inpc->punch = 0;
								chara->inpc->kick = 0;
								attackSucceed = true;
//							}
							if (chara->status->direc == 0) chara->inpc->xPush = 1;
						}else if (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -28.0 * 2.0
						 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0){
//							if (chara->status->attackType == 0 || chara->status->cancelOn){
								chara->inpc->specialPush[36] = 0;
								chara->inpc->punchPush = 0;
								chara->inpc->kickPush = 0;
								chara->inpc->punch = 0;
								chara->inpc->kick = 0;
								attackSucceed = true;
//							}
							if (chara->status->direc == 1) chara->inpc->xPush = -1;
						}else{
							chara->inpc->special[36] = 1;
							chara->inpc->punchPush = 0;
							chara->inpc->kickPush = 0;
							chara->inpc->punch = 0;
							chara->inpc->kick = 0;
						}
					}else{
						chara->inpc->special[36] = 1;
						chara->inpc->punchPush = 0;
						chara->inpc->kickPush = 0;
						chara->inpc->punch = 0;
						chara->inpc->kick = 0;
					}
				}else if ((chara->status->attackType == 136 || chara->status->attackType == -136) && chara->status->count == 2){	//ためて敵がいなければ保持
					chara->inpc->special[36] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
				}else{
					chara->inpc->special[36] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
				}
			}else{		//ため保持状態
				if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 28.0 * 2.0
				 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
				 && chara->status->direc == 1)
				 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -28.0 * 2.0
				 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
				 && chara->status->direc == 0))
				 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
				 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
				 && targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0
				 && targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
					if (chara->status->attackType == 0 || chara->status->cancelOn){
						chara->inpc->specialPush[36] = 1;
						chara->inpc->punchPush = 0;
						chara->inpc->kickPush = 0;
						chara->inpc->punch = 0;
						chara->inpc->kick = 0;
						attackSucceed = true;
					}
				}
			}
		}
	}else if (attackPattern == 137){		//ブーメラン投げ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -160.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 160.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->z - chara->status->z - moveZ <= 120.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ >= -80.0 * 2.0
			 && chara->status->movestate != 3 && chara->status->movestate != 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[37] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 138){		//自分手裏剣
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 96.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -96.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[38] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 139){		//オーラパンチ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeType != 0 && (!chara->status->merikenOn || chara->status->takeWeaponType != 14)){	//アイテム保持なら捨てる
			chara->inpc->punchPush = 0;
			chara->inpc->kickPush = 1;
			chara->inpc->punch = 0;
			chara->inpc->kick = 0;
		}else{
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && !chara->status->punchEndOn && !chara->status->weaponEndOn){
				if (targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 12.0 * 2.0 && 
				targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -12.0 * 2.0){
//				targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0 && 
//				targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
					chara->inpc->punchPush = 1;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
				}
			}else if ((chara->status->attackType == 139 || chara->status->attackType == -139) && chara->status->count <= 78 && chara->status->count > 2){	//ためて敵がいたら発射
				if (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0){
					if (chara->status->direc == 0) chara->inpc->xPush = 1;
				}else if (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0){
					if (chara->status->direc == 1) chara->inpc->xPush = -1;
				}
				if (chara->status->count <= 10 || (chara->status->count <= 78 && enemyRangeOn)){
					chara->inpc->special[39] = 0;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
				}else if (targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 12.0 * 2.0 && 
				targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -12.0 * 2.0 && 
//				targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0 && 
//				targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0 && 
				chara->status->count <= 40){ 
					rnd = (int)(rand() * 40 / (1.0 + RAND_MAX));
					if (rnd == 0){
						chara->inpc->special[39] = 0;
						chara->inpc->punchPush = 0;
						chara->inpc->kickPush = 0;
						chara->inpc->punch = 0;
						chara->inpc->kick = 0;
						attackSucceed = true;
					}else{
						chara->inpc->special[39] = 1;
						chara->inpc->punchPush = 0;
						chara->inpc->kickPush = 0;
						chara->inpc->punch = 0;
						chara->inpc->kick = 0;
					}
				}else if (chara->status->count <= 78){
					rnd = (int)(rand() * 90 / (1.0 + RAND_MAX));
					if (rnd == 0){
						chara->inpc->special[39] = 0;
						chara->inpc->punchPush = 0;
						chara->inpc->kickPush = 0;
						chara->inpc->punch = 0;
						chara->inpc->kick = 0;
						attackSucceed = true;
					}else{
						chara->inpc->special[39] = 1;
						chara->inpc->punchPush = 0;
						chara->inpc->kickPush = 0;
						chara->inpc->punch = 0;
						chara->inpc->kick = 0;
					}
				}else{
					chara->inpc->special[39] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
				}
			}else if (chara->status->attackType == 139 || chara->status->attackType == -139 || chara->status->punchEndOn || chara->status->weaponEndOn){	//ため継続
				chara->inpc->special[39] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
			}else{
			}
		}
	}else if (attackPattern == 140){		//前田の飛び蹴り
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 25.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -25.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -25.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 25.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[40] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 141){		//ドスクラッシュ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = chara->status->moveX * 16.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 16.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 16.0;
			moveY = chara->status->moveY * 16.0;
			moveZ = 0.0;
		}
		if (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 32.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -32.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 44.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[41] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 142){		//気合打
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		double weaponX;
		if (chara->status->takeWeaponType == 2){		//戸板
			weaponX = 17.0;
		}else if (chara->status->takeWeaponType == 3){			//桶
			weaponX = 13.0;
		}else if (chara->status->takeWeaponType == 4){			//切り株
			weaponX = 11.0;
		}else if (chara->status->takeWeaponType == 5){			//岩
			weaponX = 13.0;
		}else if (chara->status->takeWeaponType == 6){			//大八車
			weaponX = 23.0;
		}else if (chara->status->takeWeaponType == 11){		//石ころ
			weaponX = 5.0;
		}else if (chara->status->takeWeaponType == 12){		//長ドス
			weaponX = 14.0;
		}else if (chara->status->takeWeaponType == 13){		//竹やり
			weaponX = 19.0;
		}else if (chara->status->takeWeaponType == 14){		//寸鉄
			weaponX = 7.0;
		}else if (chara->status->takeWeaponType == 15){		//分銅鎖
			weaponX = 19.0;
		}else if (chara->status->takeWeaponType == 16){		//焙烙玉
			weaponX = 9.0;
		}else if (chara->status->takeWeaponType == 17){		//花火
			weaponX = 9.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 24.0 - chara->status->x - moveX <= (19.0 + weaponX) * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 24.0 - chara->status->x - moveX >= -8.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 24.0 - chara->status->x - moveX >= -(19.0 + weaponX) * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 24.0 - chara->status->x - moveX <= 8.0 * 2.0 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 24.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
		targetChara->status->y + targetChara->status->moveY * 24.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && !chara->status->weaponEndOn){
				chara->inpc->punchPush = 1;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
			}
		}
		if ((chara->status->attackType == 0 || chara->status->cancelOn) && !chara->status->weaponEndOn){
		}else if (chara->status->attackType == 142){
			attackSucceed = true;
		}else{
			chara->inpc->special[42] = 1;
			chara->inpc->punchPush = 0;
			chara->inpc->kickPush = 0;
			chara->inpc->punch = 0;
			chara->inpc->kick = 0;
		}
		if (chara->status->takeType == 0) attackSucceed = true;
	}else if (attackPattern == 143){		//窒息飛ばし
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType == 1 && chara->status->takeType == 2){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[43] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 145){		//加速落とし
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType == 1 && chara->status->takeType == 2){
			if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
				if (chara->status->movestate == 0 || chara->status->movestate == 1)
					jumpMode = 3;
				else if (chara->status->movestate == 2)
					jumpMode = 3;
			}
			if (chara->status->movestate == 3 || chara->status->movestate == 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[45] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
				}
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 146){		//のーてんチョップ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->x - mostJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->x - mostDushJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostDushJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 2;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 28.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -28.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && (chara->status->movestate == 3 || chara->status->movestate == 4)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[46] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 147){		//ジャンプエルボー
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->x - mostJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 3;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->x - mostDushJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostDushJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 3;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 24.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -10.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -24.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 10.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && (chara->status->movestate == 3 || chara->status->movestate == 4)
		 && chara->status->moveZ <= 2.0){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[47] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 148){		//ジャンプギロチン
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->x - mostJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 3;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->x - mostDushJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostDushJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 3;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 24.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -10.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -24.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 10.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && (chara->status->movestate == 3 || chara->status->movestate == 4)
		 && chara->status->moveZ <= 2.0){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[48] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 149){		//トルネドアタック
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->kungfuOn && chara->status->movestate == 4){	//カンフーキック時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = chara->status->moveY * 10.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if ((chara->status->attackType == 2 || chara->status->attackType == 4 || chara->status->attackType == 27 || chara->status->attackType == 109 || chara->status->attackType == 156) && chara->status->movestate == 4){
			if (chara->status->attackSucceed){
				chara->inpc->specialPush[49] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else if (chara->status->movestate == 4){
			if (chara->status->kungfuOn && chara->status->movestate == 4 && 
			((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 27.0 * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -14.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -27.0 * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 14.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ <= 17.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ >= -36.0 * 2.0){
				if ((chara->status->attackType == 0 || chara->status->cancelOn) || chara->status->attackType == 26){
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 0;
					chara->inpc->kick = 1;
				}
			}else if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 29.0 * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -8.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -29.0 * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 8.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ <= 21.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
				}
			}
		}else if (chara->status->movestate == 2 
		 && targetChara->status->x - mostDushJumpLength - chara->status->x - moveX <= 30.0 * 2.0
		 && targetChara->status->x + mostDushJumpLength - chara->status->x - moveX >= -30.0 * 2.0
		 && targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0
		 && targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
			jumpMode = 1;
		}else{
			movePattern = 1;
			actionPattern = 1;	//接近
		}
	}else if (attackPattern == 150){		//ハイスピンキック
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->x - mostJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->x - mostDushJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostDushJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 2;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 77.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -77.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && (chara->status->movestate == 3 || chara->status->movestate == 4)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[50] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 152){		//ダブルラリアット
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 28.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -28.0 * 2.0 && 
		targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 15.0 * 2.0 && 
		targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -15.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ <= 32.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[52] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 153){		//スクリューパイル
		attackSucceed = false;
		if (chara->status->takeWeaponType == 1 && chara->status->takeType == 6 && 
		chara->status->movestate != 3 && chara->status->movestate != 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[53] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 154){		//ジャンプアッパー
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3){	//ジャンプ時
			moveX = chara->status->moveX * 10.0 + mostJumpLength * 2.0;
			moveY = chara->status->moveY * 10.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 4){	//ダッシュジャンプ時
			moveX = chara->status->moveX * 10.0 + mostDushJumpLength * 2.0;
			moveY = chara->status->moveY * 10.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 30.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -30.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 24.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -24.0 * 2.0
		 && (chara->status->attackType == 0 || chara->status->cancelOn)){
			if (chara->status->movestate != 3 && chara->status->movestate != 4){
				jumpMode = 2;
			}else{
				if (chara->status->jumpCount >= 4 && chara->status->jumpCount <= 8){
					chara->inpc->specialPush[54] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
				}
			}
		}
	}else if (attackPattern == 155){		//燕返し
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 32.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 32.0;
			moveY = chara->status->moveY * 32.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->x - mostJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->x - mostDushJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostDushJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 2;
			}
		}
		if ((chara->status->movestate == 3 || chara->status->movestate == 4) && 
		chara->status->moveZ > 2.0){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[55] = 1;
				chara->inpc->special[55] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
			}
		}
		if (chara->status->attackType == 155 || ((chara->status->movestate == 3 || chara->status->movestate == 4) && chara->status->moveZ < 3.0)){
			attackSucceed = true;
		}
	}else if (attackPattern == 156){		//トルネードキック
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->x - mostJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->x - mostDushJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostDushJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 2;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 22.0 * 2.0 + chara->status->moveX * 60.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -22.0 * 2.0 + chara->status->moveX * 60.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->z - chara->status->z - moveZ <= 24.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0
		 && (chara->status->movestate == 3 || chara->status->movestate == 4) && !chara->status->airAttackEnd){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[56] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 157){		//ドリルアタック
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 9.0;
			moveY = chara->status->moveY * 9.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 9.0;
			moveY = chara->status->moveY * 9.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if (chara->status->movestate != 2) movePattern = 1;
			actionPattern = 1;	//接近
		}
		if (((targetChara->status->x + targetChara->status->moveX * 9.0 - chara->status->x - moveX <= 25.0 * 2.0 + chara->status->moveX * 27.0
		 && targetChara->status->x + targetChara->status->moveX * 9.0 - chara->status->x - moveX >= -25.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 9.0 - chara->status->x - moveX >= -25.0 * 2.0 + chara->status->moveX * 27.0
		 && targetChara->status->x + targetChara->status->moveX * 9.0 - chara->status->x - moveX <= 25.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->z - chara->status->z - moveZ <= 26.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0
		 && chara->status->movestate == 2){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[57] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 158){		//必殺ドリブル
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 28.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -28.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 32.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeWeaponType > 1){
				chara->inpc->specialPush[58] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 159){		//トリプルアクセル
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		if (chara->status->movestate != 2){	//歩行時
			if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= mostJumpLength * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -mostJumpLength * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
			 && chara->status->movestate != 3 && chara->status->movestate != 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[59] = 1;
					jumpMode = 3;
					attackSucceed = true;
				}else{
					attackSucceed = false;
				}
			}else{
				attackSucceed = false;
			}
		}else if (chara->status->movestate == 2){	//走行時
			if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= mostDushJumpLength * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -mostDushJumpLength * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
			 && chara->status->movestate != 3 && chara->status->movestate != 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[59] = 1;
					jumpMode = 3;
					attackSucceed = true;
				}else{
					attackSucceed = false;
				}
			}else{
				attackSucceed = false;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 160){		//トルネードパンチ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 162.0 + 28.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -16.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -162.0 - 28.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[60] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 161){		//メガドライブ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0
			 && chara->status->direc == 0))
			 && chara->status->movestate != 3 && chara->status->movestate != 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[61] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 162){		//土佐がつを
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 2;
			}
		}
		if (chara->status->takeType == 0){	//アイテムなければ終了
			attackSucceed = true;
		}else if (((targetChara->status->x + targetChara->status->moveX * 12.0 - chara->status->x - moveX >= 0.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 12.0 - chara->status->x - moveX <= 0.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && (chara->status->movestate == 3 || chara->status->movestate == 4)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[62] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
				tacticsTime /= 3;
			}
		}
	}else if (attackPattern == 163){		//忍者シュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 2;
			}
		}
		if (chara->status->takeType == 0){	//アイテムなければ終了
			attackSucceed = true;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[63] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
				tacticsTime /= 3;
			}
		}
	}else if (attackPattern == 164){		//バナナワニ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeType == 0){	//アイテムなければ終了
			attackSucceed = true;
		}else if (((targetChara->status->x + targetChara->status->moveX * 12.0 - chara->status->x - moveX >= 0.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 12.0 - chara->status->x - moveX <= 0.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->z - chara->status->z - moveZ <= 32.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0
		){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[64] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
				tacticsTime /= 3;
			}
		}
	}else if (attackPattern == 165){		//飛翔斬り
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		double weaponX = 14.0;
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= (21.0 + weaponX) * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -(21.0 + weaponX) * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 32.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -26.0 * 2.0){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeWeaponType == 12){
				chara->inpc->specialPush[65] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 166){		//ブレードシュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0 && 
			chara->status->direc == 1) || 
			(targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0 && 
			chara->status->direc == 0)) && 
			((middleRangeOn && 
			targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
			targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0) || 
			!middleRangeOn) && 
			targetChara->status->z - chara->status->z - moveZ <= 47.0 * 2.0 && 
			targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0 && 
			chara->status->movestate != 3 && chara->status->movestate != 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[66] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 167){		//真空斬り
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->x - mostJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 16.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -16.0 * 2.0){
				jumpMode = 3;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->x - mostDushJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostDushJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 16.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -16.0 * 2.0){
				jumpMode = 3;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -3.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 3.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 15.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -15.0 * 2.0
		 && targetChara->status->topographyZ - chara->status->topographyZ <= 32.0 * 2.0
		 && targetChara->status->topographyZ - chara->status->topographyZ >= -24.0 * 2.0
		 && (chara->status->movestate == 3 || chara->status->movestate == 4)){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && chara->status->takeWeaponType == 12){
				chara->inpc->specialPush[67] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 168){		//Ｊ・スルー
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 25.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -11.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -25.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 11.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[68] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 169){		//地獄車
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType == 1 && chara->status->takeType == 2){
			if (chara->status->movestate != 3 && chara->status->movestate != 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[69] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
				}
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 170){		//回転アタック
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->x - mostJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 16.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -16.0 * 2.0){
				jumpMode = 3;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->x - mostDushJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostDushJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 16.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -16.0 * 2.0){
				jumpMode = 3;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 54.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -38.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -54.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 38.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && (chara->status->movestate == 3 || chara->status->movestate == 4)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[70] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 171){		//すーぱーげんこつ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->x - mostJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->x - mostDushJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostDushJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 2;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 21.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -12.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -21.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 12.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && (chara->status->movestate == 3 || chara->status->movestate == 4)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[71] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 172){		//分銅ＳＰ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 33.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -33.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 44.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -10.0 * 2.0){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[72] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 173){		//大車輪
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->x - mostJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 16.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -16.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->x - mostDushJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostDushJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 16.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -16.0 * 2.0){
				jumpMode = 2;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 19.0 * 2.0 + chara->status->moveX * 60.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -19.0 * 2.0 + chara->status->moveX * 60.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 24.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0
		 && (chara->status->movestate == 3 || chara->status->movestate == 4) && !chara->status->airAttackEnd){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[73] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 174){		//ＮＹキック
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 96.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -96.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 32.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -32.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[74] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 175){		//とびうおＳＰ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->x - chara->status->x - moveX <= 320.0
			 && targetChara->status->x - chara->status->x - moveX >= -320.0
			 && targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->x - chara->status->x - moveX <= 320.0
			 && targetChara->status->x - chara->status->x - moveX >= -320.0
			 && targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 2;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 320.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -320.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && (chara->status->movestate == 3 || chara->status->movestate == 4)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[75] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 176){		//テレポート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if (chara->status->movestate != 3 && chara->status->movestate != 4 && chara->status->movestate != 5 && chara->status->movestate != 6){ 
				jumpMode = 1;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 32.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= 0.0 * 2.0 && 
		targetChara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -32.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 0.0 * 2.0 && 
		targetChara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
		targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ <= 64.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ >= -64.0 * 2.0){
			attackSucceed = true;
		}else{
			if (chara->status->movestate == 5 || chara->status->movestate == 6){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[76] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
				}
			}
		}
	}else if (attackPattern == 177){		//気功波
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 44.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= 4.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -44.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= -4.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 24.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -30.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[77] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 178){		//ラリアット
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if (chara->status->movestate != 2 && chara->status->movestate != 4) movePattern = 1;
			actionPattern = 1;	//接近
		}
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 26.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -26.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 32.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -22.0 * 2.0
		 && (chara->status->movestate == 2 || chara->status->movestate == 4)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[78] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 179){		//Ｆ・シュタイナー
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 20.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -16.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -20.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 16.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[79] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 180){		//鎖スクリュー
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->x - mostJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 16.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -16.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->x - mostDushJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostDushJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 16.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -16.0 * 2.0){
				jumpMode = 2;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 5.0 * 2.0 + 360.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -22.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -5.0 * 2.0 - 360.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 22.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0
//		 && targetChara->status->z - chara->status->z - moveZ <= 25.0 * 2.0
//		 && targetChara->status->z - chara->status->z - moveZ >= -39.0 * 2.0
		 && (chara->status->movestate == 3 || chara->status->movestate == 4)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[80] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 181){		//眉間突き
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 29.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -29.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[81] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 182){		//ヒートタックル
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 28.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -28.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[82] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 183){		//ジャイアント
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= 0.0 * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= (9.0 + chara->status->tStatus / 30.0 + chara->status->eMStatus / 60.0) * 16.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 0.0 * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -(9.0 + chara->status->tStatus / 30.0 + chara->status->eMStatus / 60.0) * 16.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 15.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -15.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ <= 120.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ >= -80.0 * 2.0){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[83] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}else if (attackPattern == 184){		//メテオアッパー
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 32.0 * 2.0 + targetChara->status->z + targetChara->status->moveZ * 6.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -32.0 * 2.0 - targetChara->status->z - targetChara->status->moveZ * 6.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[84] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 185){		//ちゃぶ台返し
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = chara->status->moveY * 10.0;
			moveZ = 0.0;
		}
		if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 33.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -8.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -33.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 8.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[85] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 186){		//ハワイＳＰ
		moveX = 0.0;
		moveY = 0.0;
		moveZ = 0.0;
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 24.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -13.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -24.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 13.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[86] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}else{
			attackSucceed = false;
		}
	}else if (attackPattern == 187){		//竹槍突き
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 4.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 4.0;
			moveY = chara->status->moveY * 4.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1)
			 && targetChara->status->x - mostJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 
			 && targetChara->status->x - mostDushJumpLength - chara->status->x - moveX <= 30.0 * 2.0
			 && targetChara->status->x + mostDushJumpLength - chara->status->x - moveX >= -30.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0
			 && targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 2;
			}
		}
		if (chara->status->takeWeaponType == 13 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 39.0 * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -10.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -39.0 * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 10.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
			 && (chara->status->movestate == 3 || chara->status->movestate == 4)){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[87] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
				}
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 188){		//回転突き
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		double weaponX;
		if (chara->status->takeWeaponType == 2){		//戸板
			weaponX = 17.0;
		}else if (chara->status->takeWeaponType == 3){			//桶
			weaponX = 13.0;
		}else if (chara->status->takeWeaponType == 4){			//切り株
			weaponX = 11.0;
		}else if (chara->status->takeWeaponType == 5){			//岩
			weaponX = 13.0;
		}else if (chara->status->takeWeaponType == 6){			//大八車
			weaponX = 23.0;
		}else if (chara->status->takeWeaponType == 11){		//石ころ
			weaponX = 5.0;
		}else if (chara->status->takeWeaponType == 12){		//長ドス
			weaponX = 14.0;
		}else if (chara->status->takeWeaponType == 13){		//竹やり
			weaponX = 19.0;
		}else if (chara->status->takeWeaponType == 14){		//寸鉄
			weaponX = 7.0;
		}else if (chara->status->takeWeaponType == 15){		//分銅鎖
			weaponX = 19.0;
		}else if (chara->status->takeWeaponType == 16){		//焙烙玉
			weaponX = 9.0;
		}else if (chara->status->takeWeaponType == 17){		//花火
			weaponX = 9.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= (18.0 + weaponX) * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -10.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -(18.0 + weaponX) * 2.0
			 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 10.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
			 && chara->status->movestate != 3 && chara->status->movestate != 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[88] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
				}
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 189){		//ぶよぶよシュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if (chara->status->movestate != 3 && chara->status->movestate != 4)
				jumpMode = 3;
		}
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (chara->status->movestate == 3 || chara->status->movestate == 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[89] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}else if (attackPattern == 190){		//かっくんシュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->z - chara->status->z - moveZ <= 120.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ >= -80.0 * 2.0
			 && chara->status->movestate != 3 && chara->status->movestate != 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[90] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 191){		//圧縮投げ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if (chara->status->movestate != 3 && chara->status->movestate != 4)
				jumpMode = 3;
		}
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0
			 && (chara->status->movestate == 3 || chara->status->movestate == 4)){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[91] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}else if (attackPattern == 192){		//百舌落とし
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if (chara->status->movestate != 3 && chara->status->movestate != 4)
				jumpMode = 3;
		}
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (chara->status->movestate == 3 || chara->status->movestate == 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[92] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}else if (attackPattern == 193){		//アトミック落とし
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType == 1 && chara->status->takeType == 2){
			if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
				if (chara->status->movestate == 0 || chara->status->movestate == 1)
					jumpMode = 3;
				else if (chara->status->movestate == 2)
					jumpMode = 3;
			}
			if (chara->status->movestate == 3 || chara->status->movestate == 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[93] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
				}
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 194){		//人間スタンプ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType == 1 && chara->status->takeType == 6){
			if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
				if (chara->status->movestate == 0 || chara->status->movestate == 1)
					jumpMode = 3;
				else if (chara->status->movestate == 2)
					jumpMode = 3;
			}
			if (chara->status->movestate == 3 || chara->status->movestate == 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[94] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
				}
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 195){		//スライディング
		double slideX = 1.0;
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
			slideX = 1.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
			slideX = fabs(chara->status->moveX);
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
			slideX = fabs(chara->status->moveX);
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 24.0 * 2.0 + slideX * 30.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -11.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -24.0 * 2.0 - slideX * 30.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 11.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 21.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0
		 && chara->status->movestate != 3 && chara->status->movestate != 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[95] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 196){		//貫通シュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if (chara->status->movestate != 2) movePattern = 1;
			actionPattern = 1;	//接近
		}
		jumpMode = 0;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ <= 32.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0
			 && chara->status->movestate == 2){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[96] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}else if (attackPattern == 197){		//ほえほえシュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if (chara->status->movestate != 3 && chara->status->movestate != 4)
				jumpMode = 3;
		}
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0
			 && (chara->status->movestate == 3 || chara->status->movestate == 4)){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[97] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}else if (attackPattern == 198){		//ハリケーン
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 26.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -24.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -26.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 24.0 * 2.0 && 
		chara->status->direc == 0)) && 
		chara->status->movestate != 3 && chara->status->movestate != 4){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[98] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 199){		//雷撃カーブ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= (8.0 + 15.0 + chara->status->pStatusGet / 8.0) * 2.0
			 && targetChara->status->z - chara->status->z - moveZ <= 32.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0
			){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[99] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}
	}else if (abs(attackPattern) < 300){
	if (attackPattern == 200){		//ファンキーキック
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 29.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -26.0 * 2.0
		 && chara->status->direc == 1)
		 || (targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX >= -29.0 * 2.0
		 && targetChara->status->x + targetChara->status->moveX * 8.0 - chara->status->x - moveX <= 26.0 * 2.0
		 && chara->status->direc == 0))
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY <= 8.0 * 2.0
		 && targetChara->status->y + targetChara->status->moveY * 8.0 - chara->status->y - moveY >= -8.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ <= 33.0 * 2.0
		 && targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0){
			if ((chara->status->attackType == 0 || chara->status->cancelOn) && !chara->status->kickEndOn){
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 1;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
			}else if (chara->status->attackType == 200){
				attackSucceed = true;
			}else{
				chara->inpc->special[100] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
			}
		}
		if (chara->status->takeType != 0) attackSucceed = true;
	}else if (attackPattern == 201){		//忍打
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		double weaponX;
		if (chara->status->takeWeaponType == 2){		//戸板
			weaponX = 17.0;
		}else if (chara->status->takeWeaponType == 3){			//桶
			weaponX = 13.0;
		}else if (chara->status->takeWeaponType == 4){			//切り株
			weaponX = 11.0;
		}else if (chara->status->takeWeaponType == 5){			//岩
			weaponX = 13.0;
		}else if (chara->status->takeWeaponType == 6){			//大八車
			weaponX = 23.0;
		}else if (chara->status->takeWeaponType == 11){		//石ころ
			weaponX = 5.0;
		}else if (chara->status->takeWeaponType == 12){		//長ドス
			weaponX = 14.0;
		}else if (chara->status->takeWeaponType == 13){		//竹やり
			weaponX = 19.0;
		}else if (chara->status->takeWeaponType == 14){		//寸鉄
			weaponX = 7.0;
		}else if (chara->status->takeWeaponType == 15){		//分銅鎖
			weaponX = 19.0;
		}else if (chara->status->takeWeaponType == 16){		//焙烙玉
			weaponX = 9.0;
		}else if (chara->status->takeWeaponType == 17){		//花火
			weaponX = 9.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= (106.0 + weaponX) * 2.0 && 
			targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -2.0 * 2.0 && 
			chara->status->direc == 1) || 
			(targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -(106.0 + weaponX) * 2.0 && 
			targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 2.0 * 2.0 && 
			chara->status->direc == 0)) && 
			targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
			targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
			targetChara->status->z - chara->status->z - moveZ <= 22.0 * 2.0 && 
			targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0 && 
			chara->status->movestate != 3 && chara->status->movestate != 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[101] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
				}
			}
		}else{
			attackSucceed = true;
		}
	}else if (attackPattern == 202){		//モンゴルシュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1) &&  
			targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0 && 
			targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 &&  
			targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0 && 
			targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 2;
			}
		}
		if (chara->status->takeType == 0){	//アイテムなければ終了
			attackSucceed = true;
		}else if (((targetChara->status->x + targetChara->status->moveX * 12.0 - chara->status->x - moveX >= 0.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 12.0 - chara->status->x - moveX <= 0.0 * 2.0 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
		targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
		(chara->status->movestate == 3 || chara->status->movestate == 4)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[102] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
				tacticsTime /= 3;
			}
		}
	}else if (attackPattern == 203){		//カナリアシュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1) &&  
			targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0 && 
			targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 &&  
			targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0 && 
			targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 2;
			}
		}
		if (chara->status->takeType == 0){	//アイテムなければ終了
			attackSucceed = true;
		}else if (((targetChara->status->x + targetChara->status->moveX * 12.0 - chara->status->x - moveX >= 0.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 12.0 - chara->status->x - moveX <= 0.0 * 2.0 && 
		chara->status->direc == 0)) && 
		(chara->status->movestate == 3 || chara->status->movestate == 4)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[103] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
				tacticsTime /= 3;
			}
		}
	}else if (attackPattern == 204){		//ピラニアシュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1) &&  
			targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0 && 
			targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 &&  
			targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0 && 
			targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 2;
			}
		}
		if (chara->status->takeType == 0){	//アイテムなければ終了
			attackSucceed = true;
		}else if (((targetChara->status->x + targetChara->status->moveX * 12.0 - chara->status->x - moveX >= 0.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 12.0 - chara->status->x - moveX <= 0.0 * 2.0 && 
		chara->status->direc == 0)) && 
		(chara->status->movestate == 3 || chara->status->movestate == 4)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[104] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
				tacticsTime /= 3;
			}
		}
	}else if (attackPattern == 205){		//オーソレシュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1) &&  
			targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0 && 
			targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 2;
			}else if (chara->status->movestate == 2 &&  
			targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0 && 
			targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 2;
			}
		}
		if (chara->status->takeType == 0){	//アイテムなければ終了
			attackSucceed = true;
		}else if (((targetChara->status->x + targetChara->status->moveX * 12.0 - chara->status->x - moveX >= 0.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 12.0 - chara->status->x - moveX <= 0.0 * 2.0 && 
		chara->status->direc == 0)) && 
		(chara->status->movestate == 3 || chara->status->movestate == 4)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[105] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
				tacticsTime /= 3;
			}
		}
	}else if (attackPattern == 206){		//巧打
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		double weaponX;
		if (chara->status->takeWeaponType == 2){		//戸板
			weaponX = 17.0;
		}else if (chara->status->takeWeaponType == 3){			//桶
			weaponX = 13.0;
		}else if (chara->status->takeWeaponType == 4){			//切り株
			weaponX = 11.0;
		}else if (chara->status->takeWeaponType == 5){			//岩
			weaponX = 13.0;
		}else if (chara->status->takeWeaponType == 6){			//大八車
			weaponX = 23.0;
		}else if (chara->status->takeWeaponType == 11){		//石ころ
			weaponX = 5.0;
		}else if (chara->status->takeWeaponType == 12){		//長ドス
			weaponX = 14.0;
		}else if (chara->status->takeWeaponType == 13){		//竹やり
			weaponX = 19.0;
		}else if (chara->status->takeWeaponType == 14){		//寸鉄
			weaponX = 7.0;
		}else if (chara->status->takeWeaponType == 15){		//分銅鎖
			weaponX = 19.0;
		}else if (chara->status->takeWeaponType == 16){		//焙烙玉
			weaponX = 9.0;
		}else if (chara->status->takeWeaponType == 17){		//花火
			weaponX = 9.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 24.0 - chara->status->x - moveX <= (19.0 + weaponX) * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 24.0 - chara->status->x - moveX >= -8.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 24.0 - chara->status->x - moveX >= -(19.0 + weaponX) * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 24.0 - chara->status->x - moveX <= 8.0 * 2.0 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 24.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
		targetChara->status->y + targetChara->status->moveY * 24.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
			chara->inpc->specialPush[106] = 1;
			chara->inpc->punchPush = 0;
			chara->inpc->kickPush = 0;
			chara->inpc->punch = 0;
			chara->inpc->kick = 0;
			attackSucceed = true;
		}
		if (chara->status->takeType == 0) attackSucceed = true;
	}else if (attackPattern == 207){		//ホップ
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0 && 
			chara->status->direc == 1) || 
			(targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0 && 
			chara->status->direc == 0)) && 
			targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
			targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[107] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}else if (attackPattern == 209){		//ボディプレス
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 6.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 6.0;
			moveY = chara->status->moveY * 6.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1) && 
			targetChara->status->x - mostJumpLength - chara->status->x - moveX <= 30.0 * 2.0 && 
			targetChara->status->x + mostJumpLength - chara->status->x - moveX >= -30.0 * 2.0 && 
			targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0 && 
			targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 3;
			}else if (chara->status->movestate == 2 && 
			targetChara->status->x - mostDushJumpLength - chara->status->x - moveX <= 30.0 * 2.0 && 
			targetChara->status->x + mostDushJumpLength - chara->status->x - moveX >= -30.0 * 2.0 && 
			targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0 && 
			targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 3;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 24.0 * 2.0 + chara->status->moveX * 12 && 
		targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -10.0 * 2.0 + chara->status->moveX * 12 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX >= -24.0 * 2.0 - chara->status->moveX * 12 && 
		targetChara->status->x + targetChara->status->moveX * 6.0 - chara->status->x - moveX <= 10.0 * 2.0 - chara->status->moveX * 12 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY <= 8.0 * 2.0 + chara->status->moveY * 12 && 
		targetChara->status->y + targetChara->status->moveY * 6.0 - chara->status->y - moveY >= -8.0 * 2.0 - chara->status->moveY * 12 && 
		(chara->status->movestate == 3 || chara->status->movestate == 4)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[109] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 244){		//ナッツシュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if (chara->status->movestate != 3 && chara->status->movestate != 4)
				jumpMode = 3;
		}
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0 && 
			chara->status->direc == 1) || 
			(targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0 && 
			chara->status->direc == 0)) && 
			targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
			targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
			(chara->status->movestate == 3 || chara->status->movestate == 4)){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[144] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}else if (attackPattern == 245){		//アッパーシュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if (chara->status->movestate != 2) movePattern = 1;
			actionPattern = 1;	//接近
		}
		jumpMode = 0;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0 && 
			chara->status->direc == 1) || 
			(targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0 && 
			chara->status->direc == 0)) && 
			targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
			targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
			targetChara->status->z - chara->status->z - moveZ <= 120.0 * 2.0 && 
			targetChara->status->z - chara->status->z - moveZ >= -80.0 * 2.0 && 
			chara->status->movestate == 2){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[145] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}else if (attackPattern == 246){		//爆風シュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if (chara->status->movestate != 2) movePattern = 1;
			actionPattern = 1;	//接近
		}
		jumpMode = 0;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0 && 
			chara->status->direc == 1) || 
			(targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0 && 
			chara->status->direc == 0)) && 
			chara->status->movestate == 2){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[146] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}else if (attackPattern == 247){		//真空シュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if ((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0 && 
			chara->status->direc == 1) || 
			(targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0 && 
			chara->status->direc == 0)){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[147] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}else if (attackPattern == 248){		//ゼットシュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		jumpMode = 0;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0 && 
			chara->status->direc == 1) || 
			(targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0 && 
			chara->status->direc == 0)) && 
			targetChara->status->z - chara->status->z - moveZ <= 120.0 * 2.0 && 
			targetChara->status->z - chara->status->z - moveZ >= -80.0 * 2.0 && 
			chara->status->movestate != 3 && chara->status->movestate != 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[148] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}else if (attackPattern == 249){		//山田のシュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if (chara->status->movestate != 2 && chara->status->movestate != 4) movePattern = 1;
			else if (chara->status->movestate == 2) jumpMode = 3;
		}
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (chara->status->movestate == 4){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[149] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}else if (attackPattern == 250){		//気合球
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 250){
			if (chara->status->count >= 8){
				chara->inpc->special[150] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
			}else{
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
				tacticsTime /= 3;
			}
		}else if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 18.0 - chara->status->x - moveX >= -16.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 18.0 - chara->status->x - moveX <= 16.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 18.0 - chara->status->y - moveY <= 8.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 18.0 - chara->status->y - moveY >= -8.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ <= 32.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0
			){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[150] = 1;
					chara->inpc->special[150] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
				}else{
					attackSucceed = true;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}else if (attackPattern == 251){		//ばく転首投げ
		attackSucceed = false;
		//襟掴みから
		if (chara->status->takeType == 142){
			chara->inpc->specialPush[151] = 1;
			chara->inpc->punchPush = 0;
			chara->inpc->kickPush = 0;
			chara->inpc->punch = 0;
			chara->inpc->kick = 0;
			attackSucceed = true;
		}else{
			if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
				if (chara->status->movestate != 3 && chara->status->movestate != 4)
					jumpMode = 1;
			}
			if (chara->status->takeType == 12){
				if ((chara->status->movestate == 3 || chara->status->movestate == 4) && 
				(chara->status->attackType == 0 || chara->status->cancelOn)){
					chara->inpc->specialPush[151] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
				}
			}else{	//アイテムなければ終了
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 252){		//首掴み落とし
		attackSucceed = false;
		//襟掴みから
		if (chara->status->takeType == 142){
			chara->inpc->specialPush[152] = 1;
			chara->inpc->punchPush = 0;
			chara->inpc->kickPush = 0;
			chara->inpc->punch = 0;
			chara->inpc->kick = 0;
			attackSucceed = true;
		}else{
			jumpMode = 0;
			if (chara->status->takeWeaponType == 1 && chara->status->takeType == 2){
				if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
					if (chara->status->movestate != 2){
						movePattern = 1;
						if (moveMode != 1 && moveMode != 5){
							rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
							if (rnd == 0) moveMode = 1;
							else if (rnd == 1) moveMode = 5;
						}
						if (moveTime == 0) moveTime = (int)(rand() * 10 / (1.0 + RAND_MAX)) + 30;
					}
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
				}
				if (chara->status->movestate == 2){
					if (chara->status->attackType == 0 || chara->status->cancelOn){
						chara->inpc->specialPush[152] = 1;
						chara->inpc->punchPush = 0;
						chara->inpc->kickPush = 0;
						chara->inpc->punch = 0;
						chara->inpc->kick = 0;
						attackSucceed = true;
					}
				}
			}else{
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 253){		//超速球
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			movePattern = 0;
		}
		jumpMode = 0;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0
			 && chara->status->direc == 1)
			 || (targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0
			 && chara->status->direc == 0))
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0
			 && targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ <= 32.0 * 2.0
			 && targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0
			 && (chara->status->movestate == 0 || chara->status->movestate == 1)){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[153] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}else if (attackPattern == 254){		//串刺しシュート
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 10.0;
			moveY = 0.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if (chara->status->movestate != 2) movePattern = 1;
			actionPattern = 1;	//接近
		}
		jumpMode = 0;
		if (chara->status->takeWeaponType > 1 && chara->status->takeType == 2){
			if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -16.0 * 2.0 && 
			chara->status->direc == 1) || 
			(targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 16.0 * 2.0 && 
			chara->status->direc == 0)) && 
			targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
			targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
			targetChara->status->z - chara->status->z - moveZ <= 120.0 * 2.0 && 
			targetChara->status->z - chara->status->z - moveZ >= -80.0 * 2.0 && 
			chara->status->movestate == 2){
				if (chara->status->attackType == 0 || chara->status->cancelOn){
					chara->inpc->specialPush[154] = 1;
					chara->inpc->punchPush = 0;
					chara->inpc->kickPush = 0;
					chara->inpc->punch = 0;
					chara->inpc->kick = 0;
					attackSucceed = true;
					tacticsTime /= 3;
				}
			}
		}else{	//アイテムなければ終了
			attackSucceed = true;
		}
	}else if (attackPattern == 255){		//強打
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		double weaponX;
		if (chara->status->takeWeaponType == 2){		//戸板
			weaponX = 17.0;
		}else if (chara->status->takeWeaponType == 3){			//桶
			weaponX = 13.0;
		}else if (chara->status->takeWeaponType == 4){			//切り株
			weaponX = 11.0;
		}else if (chara->status->takeWeaponType == 5){			//岩
			weaponX = 13.0;
		}else if (chara->status->takeWeaponType == 6){			//大八車
			weaponX = 23.0;
		}else if (chara->status->takeWeaponType == 11){		//石ころ
			weaponX = 5.0;
		}else if (chara->status->takeWeaponType == 12){		//長ドス
			weaponX = 14.0;
		}else if (chara->status->takeWeaponType == 13){		//竹やり
			weaponX = 19.0;
		}else if (chara->status->takeWeaponType == 14){		//寸鉄
			weaponX = 7.0;
		}else if (chara->status->takeWeaponType == 15){		//分銅鎖
			weaponX = 19.0;
		}else if (chara->status->takeWeaponType == 16){		//焙烙玉
			weaponX = 9.0;
		}else if (chara->status->takeWeaponType == 17){		//花火
			weaponX = 9.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 24.0 - chara->status->x - moveX <= (19.0 + weaponX) * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 24.0 - chara->status->x - moveX >= -8.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 24.0 - chara->status->x - moveX >= -(19.0 + weaponX) * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 24.0 - chara->status->x - moveX <= 8.0 * 2.0 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 24.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
		targetChara->status->y + targetChara->status->moveY * 24.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
			if ((chara->status->attackWait == 5 || chara->status->attackType == 5 || chara->status->attackWait == 18 || chara->status->attackType == 18 || chara->status->attackWait == 24 || chara->status->attackType == 24 || chara->status->attackWait == 25 || chara->status->attackType == 25) && chara->sph.empty()){
				chara->inpc->specialPush[155] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}else if ((chara->status->attackType == 0 || chara->status->cancelOn) || chara->status->weaponEndOn){
				chara->inpc->punchPush = 1;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
			}
		}
		if (chara->status->takeType == 0) attackSucceed = true;
	}else if (attackPattern == 256){		//グライドチョップ
		moveX = 0.0;
		moveY = 0.0;
		moveZ = 0.0;
		attackSucceed = false;
		if (chara->status->attackType == 0 || chara->status->cancelOn){		//やらないと前の攻撃をキャンセルしてしまう
			if ((chara->status->movestate == 0 || chara->status->movestate == 1) && 
			targetChara->status->y - chara->status->y - moveY <= 80.0 * 2.0 && 
			targetChara->status->y - chara->status->y - moveY >= -80.0 * 2.0){
				jumpMode = 3;
			}else if (chara->status->movestate == 2 && 
			targetChara->status->y - chara->status->y - moveY <= 120.0 * 2.0 && 
			targetChara->status->y - chara->status->y - moveY >= -120.0 * 2.0){
				jumpMode = 3;
			}
		}
		if (((targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 28.0 * 2.0 + 8.0 * (chara->status->z - targetChara->status->topographyZ) * 1.0 && 
		targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -8.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX >= -28.0 * 2.0 - 8.0 * (chara->status->z - targetChara->status->topographyZ) * 1.0 && 
		targetChara->status->x + targetChara->status->moveX * 10.0 - chara->status->x - moveX <= 8.0 * 2.0 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
		targetChara->status->y + targetChara->status->moveY * 10.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ <= 24.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ >= -32.0 * 2.0 && 
		(chara->status->movestate == 3 || chara->status->movestate == 4)){
			if (chara->status->attackType == 0 || chara->status->cancelOn){
				chara->inpc->specialPush[156] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}
		}
	}else if (attackPattern == 257){		//背負いスペシャル
		if (chara->status->movestate == 0 || chara->status->movestate == 1){	//静止、歩行時
			moveX = 0.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 2){	//ダッシュ時
			moveX = chara->status->moveX * 8.0;
			moveY = 0.0;
			moveZ = 0.0;
		}else if (chara->status->movestate == 3 || chara->status->movestate == 4){	//ジャンプ時
			moveX = chara->status->moveX * 8.0;
			moveY = chara->status->moveY * 8.0;
			moveZ = 0.0;
		}
		attackSucceed = false;
		if (((targetChara->status->x + targetChara->status->moveX * 24.0 - chara->status->x - moveX <= 25.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 24.0 - chara->status->x - moveX >= -8.0 * 2.0 && 
		chara->status->direc == 1) || 
		(targetChara->status->x + targetChara->status->moveX * 24.0 - chara->status->x - moveX >= -25.0 * 2.0 && 
		targetChara->status->x + targetChara->status->moveX * 24.0 - chara->status->x - moveX <= 8.0 * 2.0 && 
		chara->status->direc == 0)) && 
		targetChara->status->y + targetChara->status->moveY * 24.0 - chara->status->y - moveY <= 8.0 * 2.0 && 
		targetChara->status->y + targetChara->status->moveY * 24.0 - chara->status->y - moveY >= -8.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ <= 30.0 * 2.0 && 
		targetChara->status->z - chara->status->z - moveZ >= -24.0 * 2.0){
			if (((chara->status->attackWait == 2 || chara->status->attackType == 2 || chara->status->attackWait == 4 || chara->status->attackType == 4 || chara->status->attackWait == 27 || chara->status->attackType == 27) && chara->sph.empty()) || 
			chara->status->takeType == 142){
				chara->inpc->specialPush[157] = 1;
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
				attackSucceed = true;
			}else if ((chara->status->attackType == 0 || chara->status->cancelOn) || chara->status->kickEndOn){
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 1;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
			}
		}
	}
	}
	
	//防御動作
	if (chara->status->guardRangeOn == 2){
		if (chara->status->special[51] == 2 && chara->status->takeType == 0){		//ストーンガード
			if (chara->status->boss){
				rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
				if (rnd == 0) chara->inpc->specialPush[51] = 1;
			}else{
				rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
				if (rnd == 0) chara->inpc->specialPush[51] = 1;
			}
		}else if (chara->status->direc == 1){
			chara->inpc->xPush = -1;
		}else if (chara->status->direc == 0){
			chara->inpc->xPush = 1;
		}
	}else if (chara->status->guardRangeOn == 1){
		chara->inpc->xPush = 0;
		if (chara->status->boss){
			rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
			if (rnd == 0){
				if (chara->status->special[51] == 2 && chara->status->takeType == 0){		//ストーンガード
					chara->inpc->specialPush[51] = 1;
				}
				if (chara->status->takeType == 2 && chara->status->special[44] == 2){				//うまいバント
					chara->inpc->specialPush[44] = 1;
				}else if (chara->status->special[53] == 2 && chara->status->revengeOn && chara->status->movestate != 3 && chara->status->movestate != 4 && chara->status->takeType == 0){				//スクリューパイル
					chara->inpc->specialPush[53] = 1;
				}else if (chara->status->special[108] == 2 && chara->status->revengeDJOn && chara->status->takeType == 0){				//音速投げ
					chara->inpc->specialPush[108] = 1;
				}else if (chara->status->special[8] == 2 && chara->status->takeType == 0){				//ハイパーガード
					chara->inpc->specialPush[8] = 1;
				}else if (chara->status->takeType == 0){
					chara->inpc->punchPush = 1;
					chara->inpc->kickPush = 0;
				}
				jumpMode = 0;
				moveTime = 0;
			}
		}else{
			rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
			if (rnd == 0){
				if (chara->status->special[51] == 2 && chara->status->takeType == 0){		//ストーンガード
					chara->inpc->specialPush[51] = 1;
				}
				if (chara->status->takeType == 2 && chara->status->special[44] == 2){				//うまいバント
					chara->inpc->specialPush[44] = 1;
				}else if (chara->status->special[53] == 2 && chara->status->revengeOn && chara->status->movestate != 3 && chara->status->movestate != 4 && chara->status->takeType == 0){				//スクリューパイル
					chara->inpc->specialPush[53] = 1;
				}else if (chara->status->special[108] == 2 && chara->status->revengeDJOn && chara->status->takeType == 0){				//音速投げ
					chara->inpc->specialPush[108] = 1;
				}else if (chara->status->special[8] == 2 && chara->status->takeType == 0){				//ハイパーガード
					chara->inpc->specialPush[8] = 1;
				}else if (chara->status->takeType == 0){
					chara->inpc->punchPush = 1;
					chara->inpc->kickPush = 0;
				}
				jumpMode = 0;
				moveTime = 0;
			}
		}
	}
	//武器投げ等防御
	bool weapongOn = false;
	for (int i = 0;i < otherChara.size();i++){
		if (((otherChara[i]->status->weaponType >= 2 && !otherChara[i]->sph.empty()) || 
		(otherChara[i]->status->weaponType == 1 && (otherChara[i]->status->attackType > 0 || otherChara[i]->status->movestate == 2 || otherChara[i]->status->movestate == 4))) && 
		otherChara[i]->status->holdStatus != chara->status && 
		otherChara[i]->status->y - otherChara[i]->status->depth + otherChara[i]->status->moveY * 14.0 <= chara->status->y + chara->status->depth + chara->status->moveY * 14.0 && otherChara[i]->status->y + otherChara[i]->status->depth + otherChara[i]->status->moveY * 14.0 >= chara->status->y - chara->status->depth + chara->status->moveY * 14.0							//基点は中心
//		otherChara[i]->status->z + otherChara[i]->status->moveZ * 10.0 < chara->status->z + chara->status->height * 2.0 && otherChara[i]->status->z + otherChara[i]->status->height * 2.0 + otherChara[i]->status->moveZ * 10.0 > chara->status->z
		){				//基点は底辺
			if ((otherChara[i]->status->moveX > 0.0 && 		//左から飛んできた場合
			otherChara[i]->status->x + otherChara[i]->status->width * 2.0 < chara->status->x && 
			otherChara[i]->status->x + otherChara[i]->status->width * 2.0 + otherChara[i]->status->moveX * 14.0 >= chara->status->x + chara->status->moveX * 14.0) || 
			(otherChara[i]->status->attackType != 0 && otherChara[i]->status->direc == 1 && !otherChara[i]->gsp.empty() && 
			otherChara[i]->status->x < chara->status->x && 
			otherChara[i]->status->x + otherChara[i]->status->width * 2.0 + otherChara[i]->gsp.back()->gapx * 2.0 + otherChara[i]->status->moveX * 14.0 >= chara->status->x + chara->status->moveX * 14.0)){
				if (chara->status->direc == 1){
					chara->inpc->xPush = -1;
	//				GuardType = -1;
				}else{
					if (GuardType == -1){
						dodge.clear();
						int dodgeType = COMData[DODGE + emotion];
						if (dodgeType / 4){		//跳ぶ
							rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
							if (rnd == 0) dodge.push_back(3);
							else dodge.push_back(5);
							dodgeType = dodgeType % 4;
						}
						if (dodgeType / 2 && (otherChara[i]->status->attackType == 0 || 
						(!otherChara[i]->gsp.empty() && otherChara[i]->status->x + otherChara[i]->status->width * 2.0 + otherChara[i]->gsp.back()->gapx * 2.0 + otherChara[i]->status->moveX * 9.0 < chara->status->x + chara->status->moveX * 9.0)
						)){			//かわす
							dodge.push_back(4);
							dodgeType = dodgeType % 2;
						}
						if (dodgeType && (otherChara[i]->status->attackType == 0 || 
						(!otherChara[i]->gsp.empty() && otherChara[i]->status->x + otherChara[i]->status->width * 2.0 + otherChara[i]->gsp.back()->gapx * 2.0 + otherChara[i]->status->moveX * 9.0 < chara->status->x + chara->status->moveX * 9.0)
						)){			//叩き落す
							if (chara->status->takeWeaponType == 0){	//素手時
								if (otherChara[i]->status->z + otherChara[i]->status->moveZ * 14.0 + otherChara[i]->status->height * 2.0 - chara->status->z - chara->status->moveZ * 14.0 >= 8.0 * 2.0){
									dodge.push_back(1);
								}else{
									dodge.push_back(2);
								}
							}else{
								dodge.push_back(1);
							}
						}
						if ((chara->status->takeType == 0 || (chara->status->takeType > 0 && chara->status->special[44] == 2)) && otherChara[i]->status->attackType != 0) dodge.push_back(0);	//通常攻撃はかわしすぎない
						if (chara->status->takeType != 0 && !(chara->status->takeType > 0 && chara->status->special[44] == 2) && otherChara[i]->status->attackType != 0) dodge.push_back(5);	//武器持ち時攻撃回避
						if (chara->status->takeType == 0 || (chara->status->takeType > 0 && chara->status->special[44] == 2) || dodge.empty()) dodge.push_back(0);	//通常防御
						rnd = (int)(rand() * dodge.size() / (1.0 + RAND_MAX));
						GuardType = dodge[rnd];
						//マッハ系対策
						if (otherChara[i]->status->attackType == 100 || otherChara[i]->status->attackType == 101 || otherChara[i]->status->attackType == 102 || otherChara[i]->status->attackType == 111 || otherChara[i]->status->attackType == 115 || otherChara[i]->status->attackType == 116 || otherChara[i]->status->attackType == 119 || otherChara[i]->status->attackType == 131 || otherChara[i]->status->attackType == 134 || otherChara[i]->status->attackType == 141 || otherChara[i]->status->attackType == 158 || otherChara[i]->status->attackType == 160 || otherChara[i]->status->attackType == 167 || otherChara[i]->status->attackType == 180 || otherChara[i]->status->attackType == 195) GuardType = 5;
						dodge.clear();
	//					GuardType = 4;
					}
					weapongOn = true;
				}
			}else if ((otherChara[i]->status->moveX < 0.0 && 	//右から飛んできた場合
			otherChara[i]->status->x > chara->status->x + chara->status->width * 2.0 && 
			otherChara[i]->status->x + otherChara[i]->status->moveX * 14.0 <= chara->status->x + chara->status->width * 2.0 + chara->status->moveX * 14.0) || 
			(otherChara[i]->status->attackType != 0 && otherChara[i]->status->direc == 0 && !otherChara[i]->gsp.empty() && 
			otherChara[i]->status->x > chara->status->x && 
			otherChara[i]->status->x - otherChara[i]->gsp.back()->gapx * 2.0 + otherChara[i]->status->moveX * 14.0 <= chara->status->x + chara->status->width * 2.0 + chara->status->moveX * 14.0)){
				if (chara->status->direc == 0){
					chara->inpc->xPush = 1;
	//				GuardType = -1;
				}else{
					if (GuardType == -1){
						dodge.clear();
						int dodgeType = COMData[DODGE + emotion];
						if (dodgeType / 4){		//跳ぶ
							rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
							if (rnd == 0) dodge.push_back(3);
							else dodge.push_back(5);
							dodgeType = dodgeType % 4;
						}
						if (dodgeType / 2 && (otherChara[i]->status->attackType == 0 || 			//叩き落す
						(!otherChara[i]->gsp.empty() && otherChara[i]->status->x - otherChara[i]->gsp.back()->gapx * 2.0 + otherChara[i]->status->moveX * 9.0 > chara->status->x + chara->status->width * 2.0 + chara->status->moveX * 9.0)
						)){			//かわす
							dodge.push_back(4);
							dodgeType = dodgeType % 2;
						}
						if (dodgeType && (otherChara[i]->status->attackType == 0 || 			//叩き落す
						(!otherChara[i]->gsp.empty() && otherChara[i]->status->x - otherChara[i]->gsp.back()->gapx * 2.0 + otherChara[i]->status->moveX * 9.0 > chara->status->x + chara->status->width * 2.0 + chara->status->moveX * 9.0)
						)){			//叩き落す
							if (chara->status->takeWeaponType == 0){	//素手時
								if (otherChara[i]->status->z + otherChara[i]->status->moveZ * 12.0 + otherChara[i]->status->height * 2.0 - chara->status->z - chara->status->moveZ * 12.0 >= 8.0 * 2.0){
									dodge.push_back(1);
								}else{
									dodge.push_back(2);
								}
							}else{
								dodge.push_back(1);
							}
						}
						if ((chara->status->takeType == 0 || (chara->status->takeType > 0 && chara->status->special[44] == 2)) && otherChara[i]->status->attackType != 0) dodge.push_back(0);	//通常攻撃はかわしすぎない
						if (chara->status->takeType != 0 && !(chara->status->takeType > 0 && chara->status->special[44] == 2) && otherChara[i]->status->attackType != 0) dodge.push_back(5);	//武器持ち時攻撃回避
						if (chara->status->takeType == 0 || (chara->status->takeType > 0 && chara->status->special[44] == 2) || dodge.empty()) dodge.push_back(0);	//通常防御
						rnd = (int)(rand() * dodge.size() / (1.0 + RAND_MAX));
						GuardType = dodge[rnd];
						//マッハ系対策
						if (otherChara[i]->status->attackType == 100 || otherChara[i]->status->attackType == 101 || otherChara[i]->status->attackType == 102 || otherChara[i]->status->attackType == 111 || otherChara[i]->status->attackType == 115 || otherChara[i]->status->attackType == 116 || otherChara[i]->status->attackType == 119 || otherChara[i]->status->attackType == 131 || otherChara[i]->status->attackType == 134 || otherChara[i]->status->attackType == 141 || otherChara[i]->status->attackType == 158 || otherChara[i]->status->attackType == 160 || otherChara[i]->status->attackType == 167 || otherChara[i]->status->attackType == 180 || otherChara[i]->status->attackType == 195) GuardType = 5;
						dodge.clear();
	//					GuardType = 4;
					}
					weapongOn = true;
				}
			}
		}
	}
	if (!weapongOn) GuardType = -1;
	
	//実防御行動
	if (GuardType == 1){		//パンチ・武器叩き
		if (chara->status->attackType == 0){
			chara->inpc->punchPush = 1;
			chara->inpc->kickPush = 0;
		}else{
			chara->inpc->punchPush = 0;
			chara->inpc->kickPush = 0;
		}
	}else if (GuardType == 2){	//キック・武器投げ
		if (chara->status->attackType == 0){
			chara->inpc->punchPush = 0;
			chara->inpc->kickPush = 1;
		}else{
			chara->inpc->punchPush = 0;
			chara->inpc->kickPush = 0;
		}
	}else if (GuardType == 3){	//ジャンプ回避
		rnd = (int)(rand() * 8 / (1.0 + RAND_MAX));
		if (rnd == 0){
			chara->inpc->punchPush = 1;
			chara->inpc->kickPush = 0;
		}else if (rnd == 1){
			chara->inpc->punchPush = 0;
			chara->inpc->kickPush = 1;
		}
		if (jumpMode == 0){
			rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
			if (rnd == 0){
				jumpMode = 2;
			}else if (rnd == 1){
				jumpMode = 3;
			}
		}
	}else if (GuardType == 4){	//移動回避
		if (chara->status->movestate == 2){
			rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
			if (rnd == 0){
				jumpMode = 1;
			}else if (rnd == 1){
				jumpMode = 2;
			}else if (rnd == 2){
				jumpMode = 3;
			}
		}
		if (moveMode == 0){
			rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
			if (rnd == 0){
				moveMode = 3;
			}else if (rnd == 1){
				moveMode = 7;
			}
			if (moveTime == 0) moveTime = (int)(rand() * 10 / (1.0 + RAND_MAX)) + 30;
		}
	}else if (GuardType == 5){	//ジャンプ移動回避
/*		rnd = (int)(rand() * 8 / (1.0 + RAND_MAX));
		if (rnd == 0){
			chara->inpc->punchPush = 1;
			chara->inpc->kickPush = 0;
		}else if (rnd == 1){
			chara->inpc->punchPush = 0;
			chara->inpc->kickPush = 1;
		}
*/		if (jumpMode == 0){
			rnd = (int)(rand() * 3 / (1.0 + RAND_MAX));
			if (rnd == 0){
				jumpMode = 1;
			}else if (rnd == 1){
				jumpMode = 2;
			}else if (rnd == 2){
				jumpMode = 3;
			}
		}
		if (moveMode == 0){
			rnd = (int)(rand() * 6 / (1.0 + RAND_MAX));
			if (rnd == 0){
				moveMode = 2;
			}else if (rnd == 1){
				moveMode = 3;
			}else if (rnd == 2){
				moveMode = 4;
			}else if (rnd == 3){
				moveMode = 6;
			}else if (rnd == 4){
				moveMode = 7;
			}else if (rnd == 5){
				moveMode = 8;
			}
			if (moveTime == 0) moveTime = (int)(rand() * 10 / (1.0 + RAND_MAX)) + 30;
		}
	}
	
	if (chara->status->takeType == 31){	//大八車引き持ち
		chara->inpc->punchPush = 1;
		chara->inpc->kickPush = 0;
	}else if (chara->status->takeType == 32){	//大八車押し持ち
		chara->inpc->punchPush = 0;
		rnd = (int)(rand() * 3000 / (1.0 + RAND_MAX));
		if (rnd == 0) chara->inpc->kickPush = 1;
		else chara->inpc->kickPush = 0;
		//壁の前での後ずさり
		if (backTime != 0){
			chara->inpc->xPush = 0;
			chara->inpc->x = 0;
			//走行は中止する
			if (chara->status->movestate == 2){
				if (chara->status->direc == 1) chara->inpc->xPush = -1;
				else if (chara->status->direc == 0) chara->inpc->xPush = 1;
			}
		}
		if (recklesschange){
			backTime = 0;
			if (chara->status->direc == 0){
				chara->inpc->xPush = 1;
				chara->inpc->x = 1;
			}else{
				chara->inpc->xPush = -1;
				chara->inpc->x = -1;
			}
		}else if (backTime > 0) chara->inpc->xBack = -1;
		else if (backTime < 0) chara->inpc->xBack = 1;
		else{
			if (chara->status->direc == 0){
				chara->inpc->xPush = -1;
				ObstacleMoveX(weaponChara, 0, mostDushJumpHeight, mostDushJumpLength);
				if (wallXOn) chara->inpc->xPush = 1;
			}else{
				chara->inpc->xPush = 1;
				ObstacleMoveX(weaponChara, 1, mostDushJumpHeight, mostDushJumpLength);
				if (wallXOn) chara->inpc->xPush = -1;
			}
			chara->inpc->xBackPush = 0;
			chara->inpc->xBack = 0;
			if (chara->status->movestate != 2 && chara->status->movestate != 4){
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
			}
		}
		if (chara->status->screenX - 0.01 <= -16.0 * 2.0) chara->inpc->xPush = 1;
		else if (chara->status->screenX + 0.01 >= 640.0) chara->inpc->xPush = -1;
		jumpMode = 0;
		moveMode = 0;
	}
	//戦闘状態に無い場合
	}else if (targetChara && (targetChara->status->hitType == 25 || targetChara->status->hitType == 26 || targetChara->status->battleOff || chara->status->battleOff)){
		//標的が右方向
		if (targetChara->status->x - chara->status->x > 0.0 * 2.0){
			if (chara->status->direc == 0) chara->inpc->xPush = 1;
		//標的が左方向
		}else if (targetChara->status->x - chara->status->x < 0.0 * 2.0){
			if (chara->status->direc == 1) chara->inpc->xPush = -1;
		}
		//走行は中止する
		if (chara->status->movestate == 2){
			if (chara->status->direc == 1) chara->inpc->xPush = -1;
			else if (chara->status->direc == 0) chara->inpc->xPush = 1;
		}
	//会話状態から退去
	}else if (chara->status->talkOn){
		//壁の前での後ずさり
		if (backTime != 0){
			chara->inpc->xPush = 0;
			chara->inpc->x = 0;
			//走行は中止する
			if (chara->status->movestate == 2){
				if (chara->status->direc == 1) chara->inpc->xPush = -1;
				else if (chara->status->direc == 0) chara->inpc->xPush = 1;
			}
		}
		if (backTime > 0) chara->inpc->xBack = -1;
		else if (backTime < 0) chara->inpc->xBack = 1;
		else{
			//標的が右方向
			if (targetChara->status->x - chara->status->x >= 0.0 * 2.0){
				if (chara->status->movestate != 2) chara->inpc->xPush = -1;
				else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
				ObstacleMoveX(targetChara, 0, mostDushJumpHeight, mostDushJumpLength);
			//標的が左方向
			}else if (targetChara->status->x - chara->status->x <= 0.0 * 2.0){
				if (chara->status->movestate != 2) chara->inpc->xPush = 1;
				else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
				ObstacleMoveX(targetChara, 1, mostDushJumpHeight, mostDushJumpLength);
			}
			if (chara->status->movestate != 2 && chara->status->movestate != 4){
				chara->inpc->punchPush = 0;
				chara->inpc->kickPush = 0;
				chara->inpc->punch = 0;
				chara->inpc->kick = 0;
			}
		}
		if (chara->status->screenX - 0.01 <= -16.0 * 2.0 || chara->status->screenX + 0.01 >= 640.0 || deleteCount <= 0){
			chara->status->deleteCall = true;
			if (chara->status->takeStatus && chara->status->takeStatus->weaponType >= 2) chara->status->takeStatus->deleteCall = true;
		}
		deleteCount--;
	//相方に近寄る
	}else{
		attackPattern = 0;
		partyNum.clear();
		for (int i = 0;i < otherChara.size();i++){
			if (otherChara[i]->status->player > 0 && !otherChara[i]->status->loseOn) partyNum.push_back(i);
		}
		if (!partyNum.empty()){
			moveTime = 0;
			jumpMode = 0;
			int partyRnd = (int)(rand() * partyNum.size() / (1.0 + RAND_MAX));
			//接近
			if (otherChara[partyNum[partyRnd]]->status->x - chara->status->x <= 20.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->x - chara->status->x >= -20.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->y - chara->status->y <= 5.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->y - chara->status->y >= -5.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->z - chara->status->z <= 40.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->z - chara->status->z >= -40.0 * 2.0){
				closeRangeOn = true;
			}else{
			 	closeRangeOn = false;
			}
			//近距離
			if (otherChara[partyNum[partyRnd]]->status->x - chara->status->x <= 40.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->x - chara->status->x >= -40.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->y - chara->status->y <= 12.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->y - chara->status->y >= -12.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->z - chara->status->z <= 60.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->z - chara->status->z >= -60.0 * 2.0){
				nearRangeOn = true;
			}else{
			 	nearRangeOn = false;
			}
			//中距離
			if (otherChara[partyNum[partyRnd]]->status->x - chara->status->x <= 80.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->x - chara->status->x >= -80.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->y - chara->status->y <= 24.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->y - chara->status->y >= -24.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->z - chara->status->z <= 80.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->z - chara->status->z >= -80.0 * 2.0){
				middleRangeOn = true;
			}else{
			 	middleRangeOn = false;
			}
			//遠距離
			if (otherChara[partyNum[partyRnd]]->status->x - chara->status->x <= 120.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->x - chara->status->x >= -120.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->y - chara->status->y <= 48.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->y - chara->status->y >= -48.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->z - chara->status->z <= 100.0 * 2.0
			 && otherChara[partyNum[partyRnd]]->status->z - chara->status->z >= -100.0 * 2.0){
				farRangeOn = true;
			}else{
			 	farRangeOn = false;
			}
			if ((closeRangeOn && COMData[RELATIONSHIP] == 2) || 
			(nearRangeOn && COMData[RELATIONSHIP] == 1) || 
			(middleRangeOn && COMData[RELATIONSHIP] == 0)){			//静止
				chara->inpc->xBack = 0;
				chara->inpc->xBackPush = 0;
				chara->inpc->xPush = 0;
				chara->inpc->x = 0;
				chara->inpc->yPush = 0;
				chara->inpc->y = 0;
				//標的が右方向
				if (otherChara[partyNum[partyRnd]]->status->x - chara->status->x > 0.0 * 2.0){
					if (chara->status->direc == 0) chara->inpc->xPush = 1;
				//標的が左方向
				}else if (otherChara[partyNum[partyRnd]]->status->x - chara->status->x < 0.0 * 2.0){
					if (chara->status->direc == 1) chara->inpc->xPush = -1;
				}
				//走行は中止する
				if (chara->status->movestate == 2){
					if (chara->status->direc == 1) chara->inpc->xPush = -1;
					else if (chara->status->direc == 0) chara->inpc->xPush = 1;
				}
			}else if ((nearRangeOn && COMData[RELATIONSHIP] == 2) || 
			(middleRangeOn && COMData[RELATIONSHIP] == 1) || 
			(farRangeOn && COMData[RELATIONSHIP] == 0)){			//歩行で近づく
				if (searchTime == 0 || 
				(secondTargetOn && 
				((secondTargetXdirec == 1 && chara->status->areaXCA >= secondTargetAreaX) || 
				(secondTargetXdirec == 0 && chara->status->areaXCA <= secondTargetAreaX)) && 
				((secondTargetYdirec == 1 && chara->status->areaYA >= secondTargetAreaY) || 
				(secondTargetYdirec == 0 && chara->status->areaYA <= secondTargetAreaY)))
				){
					secondTargetOn = false;
					searchTime = 0;
				}
				if (searchTime == 0 && !nowwallsearch) MostShort(otherChara[partyNum[partyRnd]]->status->x, otherChara[partyNum[partyRnd]]->status->y, otherChara[partyNum[partyRnd]]->status->z, otherChara[partyNum[partyRnd]]->status->widthdefault, otherChara[partyNum[partyRnd]]->status->height, mostJumpHeight, mostJumpLength);
				if (secondTargetOn && mostshortCall && !nowwallsearch){
					MostShort(secondTargetAreaX, secondTargetAreaY, secondTargetZ, mostJumpHeight, mostJumpLength);
					secondTargetOn = true;
				}
				//壁の前での後ずさり
				if (backTime != 0){
					chara->inpc->xPush = 0;
					chara->inpc->x = 0;
					//走行は中止する
					if (chara->status->movestate == 2){
						if (chara->status->direc == 1) chara->inpc->xPush = -1;
						else if (chara->status->direc == 0) chara->inpc->xPush = 1;
					}
				}
				if (backTime > 0) chara->inpc->xBack = -1;
				else if (backTime < 0) chara->inpc->xBack = 1;
				else{
					if (secondTargetOn){
						//標的が右方向
						if (secondTargetAreaX - chara->status->areaXCA > 0){
							if (chara->status->movestate == 2) chara->inpc->xPush = 1;
							ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostJumpHeight, mostJumpLength);
						//標的が左方向
						}else if (secondTargetAreaX - chara->status->areaXCA < 0){
							if (chara->status->movestate == 2) chara->inpc->xPush = -1;
							ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostJumpHeight, mostJumpLength);
						}else{
							chara->inpc->xPush = 0;
							chara->inpc->x = 0;
						}
					//標的が右方向
					}else if (otherChara[partyNum[partyRnd]]->status->x - chara->status->x > 4.0 * 2.0){
						if (chara->status->movestate == 2) chara->inpc->xPush = -1;
						ObstacleMoveX(otherChara[partyNum[partyRnd]], 1, mostJumpHeight, mostJumpLength);
					//標的が左方向
					}else if (otherChara[partyNum[partyRnd]]->status->x - chara->status->x < -4.0 * 2.0){
						if (chara->status->movestate == 2) chara->inpc->xPush = 1;
						ObstacleMoveX(otherChara[partyNum[partyRnd]], 0, mostJumpHeight, mostJumpLength);
					}else{
						chara->inpc->xPush = 0;
						chara->inpc->x = 0;
					}
				}
				//壁で進めない時
				if (wallXOn || wallXTime != 0){
					if (wallXTime == 0){
						wallXTime = (int)(rand() * 120 / (1.0 + RAND_MAX)) + 120;
						rnd2 = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (rnd2 == 0) wallXTime = -wallXTime;
					}
					if (secondTargetOn){
						if (secondTargetAreaY - chara->status->areaYA >= 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostJumpHeight, mostJumpLength);
						}else if (secondTargetAreaY - chara->status->areaYA <= 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostJumpHeight, mostJumpLength);
						}
					}else if (wallXTime > 0){
						ObstacleMoveY(otherChara[partyNum[partyRnd]], 1, mostJumpHeight, mostJumpLength);
					}else if (wallXTime < 0){
						ObstacleMoveY(otherChara[partyNum[partyRnd]], 0, mostJumpHeight, mostJumpLength);
					}
					if (!wallXOn) wallXTime *= 9;
					if (!wallXOn) wallXTime /= 10;
					if (wallYOn) wallXTime = -wallXTime;
				}else{
					if (secondTargetOn){
						//標的が下方向
						if (secondTargetAreaY - chara->status->areaYA > 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostJumpHeight, mostJumpLength);
						//標的が上方向
						}else if (secondTargetAreaY - chara->status->areaYA < 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostJumpHeight, mostJumpLength);
						}else{
							chara->inpc->yPush = 0;
							chara->inpc->y = 0;
						}
					//標的が下方向
					}else if (otherChara[partyNum[partyRnd]]->status->y - chara->status->y > 4.0 * 2.0){
						ObstacleMoveY(otherChara[partyNum[partyRnd]], 1, mostJumpHeight, mostJumpLength);
					//標的が上方向
					}else if (otherChara[partyNum[partyRnd]]->status->y - chara->status->y < -4.0 * 2.0){
						ObstacleMoveY(otherChara[partyNum[partyRnd]], 0, mostJumpHeight, mostJumpLength);
					}else{
						chara->inpc->yPush = 0;
						chara->inpc->y = 0;
					}
					//壁で進めない時
					if (secondTargetOn){
						if ((wallYOn && (double)((secondTargetAreaX - stg->outsideLeft) * 16) - chara->status->x - chara->status->widthdefault > -8.0 * 2.0 && (double)((secondTargetAreaX - stg->outsideLeft) * 16) - chara->status->x - chara->status->widthdefault < 8.0 * 2.0) || 
						wallTime != 0){
							//標的が下方向
							if (secondTargetAreaY - chara->status->areaYA > 0){
								ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
							//標的が上方向
							}else if (secondTargetAreaY - chara->status->areaYA < 0){
								ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
							}
							if (!wallYOn && wallTime == 0){
								wallTime = (int)(rand() * 10 / (1.0 + RAND_MAX)) + 5;
//								if ((double)((secondTargetAreaX - stg->outsideLeft) * 16) < chara->status->x) wallTime = -wallTime;
								rnd2 = (int)(rand() * 2 / (1.0 + RAND_MAX));
								if (rnd2 == 0) wallTime = -wallTime;
							}
							if (wallTime > 0){
								if (chara->status->movestate != 2 && chara->status->movestate != 4) chara->inpc->xPush = 1;
								else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
			//					ObstacleMoveX(otherChara[partyNum[partyRnd]], 1, mostDushJumpHeight, mostDushJumpLength);
							}else if (wallTime < 0){
								if (chara->status->movestate != 2 && chara->status->movestate != 4) chara->inpc->xPush = -1;
								else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
			//					ObstacleMoveX(otherChara[partyNum[partyRnd]], 0, mostDushJumpHeight, mostDushJumpLength);
							}
							if (wallXOn) wallTime = -wallTime;
							if (chara->status->movestate != 2 && chara->status->movestate != 4 && wallXTime == 0 && wallTime != 0){
								chara->inpc->punchPush = 0;
								chara->inpc->kickPush = 0;
								chara->inpc->punch = 0;
								chara->inpc->kick = 0;
							}
						}
					}else if ((wallYOn && otherChara[partyNum[partyRnd]]->status->x - chara->status->x > -8.0 * 2.0 && otherChara[partyNum[partyRnd]]->status->x - chara->status->x < 8.0 * 2.0) || 
					wallTime != 0){
						//標的が下方向
						if (otherChara[partyNum[partyRnd]]->status->y - chara->status->y > 4.0 * 2.0){
							ObstacleMoveY(otherChara[partyNum[partyRnd]], 1, mostDushJumpHeight, mostDushJumpLength);
						//標的が上方向
						}else if (otherChara[partyNum[partyRnd]]->status->y - chara->status->y < -4.0 * 2.0){
							ObstacleMoveY(otherChara[partyNum[partyRnd]], 0, mostDushJumpHeight, mostDushJumpLength);
						}
						if (!wallYOn && wallTime == 0){
							wallTime = (int)(rand() * 10 / (1.0 + RAND_MAX)) + 5;
//							if (otherChara[partyNum[partyRnd]]->status->x < chara->status->x) wallTime = -wallTime;
							rnd2 = (int)(rand() * 2 / (1.0 + RAND_MAX));
							if (rnd2 == 0) wallTime = -wallTime;
						}
						if (wallTime > 0){
							if (chara->status->movestate != 2 && chara->status->movestate != 4) chara->inpc->xPush = 1;
							else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
		//					ObstacleMoveX(otherChara[partyNum[partyRnd]], 1, mostDushJumpHeight, mostDushJumpLength);
						}else if (wallTime < 0){
							if (chara->status->movestate != 2 && chara->status->movestate != 4) chara->inpc->xPush = -1;
							else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
		//					ObstacleMoveX(otherChara[partyNum[partyRnd]], 0, mostDushJumpHeight, mostDushJumpLength);
						}
						if (wallXOn) wallTime = -wallTime;
						if (chara->status->movestate != 2 && chara->status->movestate != 4 && wallXTime == 0 && wallTime != 0){
//						if (chara->status->movestate != 2 && chara->status->movestate != 4){
							chara->inpc->punchPush = 0;
							chara->inpc->kickPush = 0;
							chara->inpc->punch = 0;
							chara->inpc->kick = 0;
							jumpMode = 0;
						}
					}
				}
			}else{	//走行で近づく
				if (searchTime == 0 || 
				(secondTargetOn && 
				((secondTargetXdirec == 1 && chara->status->areaXCA >= secondTargetAreaX) || 
				(secondTargetXdirec == 0 && chara->status->areaXCA <= secondTargetAreaX)) && 
				((secondTargetYdirec == 1 && chara->status->areaYA >= secondTargetAreaY) || 
				(secondTargetYdirec == 0 && chara->status->areaYA <= secondTargetAreaY)))
				){
					secondTargetOn = false;
					searchTime = 0;
				}
				if (searchTime == 0 && !nowwallsearch){
					MostShort(otherChara[partyNum[partyRnd]]->status->x, otherChara[partyNum[partyRnd]]->status->y, otherChara[partyNum[partyRnd]]->status->z, otherChara[partyNum[partyRnd]]->status->widthdefault, otherChara[partyNum[partyRnd]]->status->height, mostDushJumpHeight, mostDushJumpLength);
//	char chaa[20];
//	char chaaa[20];
//	sprintf(chaa, "手前　%d　%d", secondTargetAreaY, (int)(secondTargetOn));
//	sprintf(chaaa, "枠枠　%d", secondTargetAreaX);
//	MessageBox(NULL,chaa,chaaa,MB_OK);
				}
				if (secondTargetOn && mostshortCall && !nowwallsearch){
					MostShort(secondTargetAreaX, secondTargetAreaY, secondTargetZ, mostDushJumpHeight, mostDushJumpLength);
					secondTargetOn = true;
				}
				//壁の前での後ずさり
				if (backTime != 0){
					chara->inpc->xPush = 0;
					chara->inpc->x = 0;
					//走行は中止する
					if (chara->status->movestate == 2){
						if (chara->status->direc == 1) chara->inpc->xPush = -1;
						else if (chara->status->direc == 0) chara->inpc->xPush = 1;
					}
				}
				if (backTime > 0) chara->inpc->xBack = -1;
				else if (backTime < 0) chara->inpc->xBack = 1;
				else{
					if (secondTargetOn){
						//標的が右方向
						if (secondTargetAreaX - chara->status->areaXCA >= 0){
							if (chara->status->movestate != 2) chara->inpc->xPush = 1;
							else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
							ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
						//標的が左方向
						}else if (secondTargetAreaX - chara->status->areaXCA <= 0){
							if (chara->status->movestate != 2) chara->inpc->xPush = -1;
							else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
							ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
						}else{
							chara->inpc->xPush = 0;
							chara->inpc->x = 0;
						}
					//標的が右方向
					}else if (otherChara[partyNum[partyRnd]]->status->x - chara->status->x >= 0.0 * 2.0){
						if (chara->status->movestate != 2) chara->inpc->xPush = 1;
						else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
						ObstacleMoveX(otherChara[partyNum[partyRnd]], 1, mostDushJumpHeight, mostDushJumpLength);
					//標的が左方向
					}else if (otherChara[partyNum[partyRnd]]->status->x - chara->status->x <= 0.0 * 2.0){
						if (chara->status->movestate != 2) chara->inpc->xPush = -1;
						else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
						ObstacleMoveX(otherChara[partyNum[partyRnd]], 0, mostDushJumpHeight, mostDushJumpLength);
					}else{
						chara->inpc->xPush = 0;
						chara->inpc->x = 0;
					}
					if (chara->status->movestate != 2 && chara->status->movestate != 4){
						chara->inpc->punchPush = 0;
						chara->inpc->kickPush = 0;
						chara->inpc->punch = 0;
						chara->inpc->kick = 0;
					}
				}
				//壁で進めない時
				if (wallXOn || wallXTime != 0){
					chara->inpc->xPush = 0;
					//走行は中止する
					if (chara->status->movestate == 2){
						if (chara->status->direc == 1) chara->inpc->xPush = -1;
						else if (chara->status->direc == 0) chara->inpc->xPush = 1;
					}
					if (wallXTime == 0){
						wallXTime = (int)(rand() * 120 / (1.0 + RAND_MAX)) + 120;
						rnd2 = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (rnd2 == 0) wallXTime = -wallXTime;
					}
					if (secondTargetOn){
						if (secondTargetAreaY - chara->status->areaYA >= 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
						}else if (secondTargetAreaY - chara->status->areaYA <= 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
						}
					}else if (wallXTime > 0){
						ObstacleMoveY(otherChara[partyNum[partyRnd]], 1, mostDushJumpHeight, mostDushJumpLength);
					}else if (wallXTime < 0){
						ObstacleMoveY(otherChara[partyNum[partyRnd]], 0, mostDushJumpHeight, mostDushJumpLength);
					}
					if (!wallXOn) wallXTime *= 9;
					if (!wallXOn) wallXTime /= 10;
					if (wallYOn) wallXTime = -wallXTime;
				}else{
					if (secondTargetOn){
						//標的が下方向
						if (secondTargetAreaY - chara->status->areaYA > 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostDushJumpHeight, mostDushJumpLength);
						//標的が上方向
						}else if (secondTargetAreaY - chara->status->areaYA < 0){
							ObstacleMoveY(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostDushJumpHeight, mostDushJumpLength);
						}else{
							chara->inpc->yPush = 0;
							chara->inpc->y = 0;
						}
					//標的が下方向
					}else if (otherChara[partyNum[partyRnd]]->status->y - chara->status->y > 4.0 * 2.0){
						ObstacleMoveY(otherChara[partyNum[partyRnd]], 1, mostDushJumpHeight, mostDushJumpLength);
					//標的が上方向
					}else if (otherChara[partyNum[partyRnd]]->status->y - chara->status->y < -4.0 * 2.0){
						ObstacleMoveY(otherChara[partyNum[partyRnd]], 0, mostDushJumpHeight, mostDushJumpLength);
					}else{
						chara->inpc->yPush = 0;
						chara->inpc->y = 0;
					}
					//壁で進めない時
					if (secondTargetOn){
						if (wallYOn && (double)((secondTargetAreaX - stg->outsideLeft) * 16) - chara->status->x - chara->status->widthdefault > -8.0 * 2.0 && (double)((secondTargetAreaX - stg->outsideLeft) * 16) - chara->status->x - chara->status->widthdefault < 8.0 * 2.0){
							if (wallTime == 0){
								wallTime = (int)(rand() * 10 / (1.0 + RAND_MAX)) + 5;
								if ((double)((secondTargetAreaX - stg->outsideLeft) * 16) < chara->status->x) wallTime = -wallTime;
							}
							if (wallTime > 0){
								if (chara->status->movestate != 2) chara->inpc->xPush = 1;
								else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
								ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 1, mostJumpHeight, mostJumpLength);
							}else if (wallTime < 0){
								if (chara->status->movestate != 2) chara->inpc->xPush = -1;
								else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
								ObstacleMoveX(secondTargetAreaX, secondTargetAreaY, secondTargetZ, 0, mostJumpHeight, mostJumpLength);
							}
							if (wallXOn) wallTime = -wallTime;
						}
					}else if (wallYOn && otherChara[partyNum[partyRnd]]->status->x - chara->status->x > -8.0 * 2.0 && otherChara[partyNum[partyRnd]]->status->x - chara->status->x < 8.0 * 2.0){
						if (wallTime == 0){
							wallTime = (int)(rand() * 10 / (1.0 + RAND_MAX)) + 5;
							if (otherChara[partyNum[partyRnd]]->status->x < chara->status->x) wallTime = -wallTime;
						}
						if (wallTime > 0){
							if (chara->status->movestate != 2) chara->inpc->xPush = 1;
							else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
							ObstacleMoveX(otherChara[partyNum[partyRnd]], 1, mostJumpHeight, mostJumpLength);
						}else if (wallTime < 0){
							if (chara->status->movestate != 2) chara->inpc->xPush = -1;
							else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
							ObstacleMoveX(otherChara[partyNum[partyRnd]], 0, mostJumpHeight, mostJumpLength);
						}
						if (wallXOn) wallTime = -wallTime;
					}
					if (chara->status->movestate != 2 && chara->status->movestate != 4 && wallXTime == 0){
//					if (chara->status->movestate != 2 && chara->status->movestate != 4 && !wallXOn){
						chara->inpc->punchPush = 0;
						chara->inpc->kickPush = 0;
						chara->inpc->punch = 0;
						chara->inpc->kick = 0;
						jumpMode = 0;
					}
				}
			}
		}
		//捜査維持時間
		if (searchTime <= 0){
			searchTime = (int)(rand() * 120 / (1.0 + RAND_MAX)) + 60;
		}
		searchTime--;
	}
	
	if (wallTime > 0) wallTime--;
	else if (wallTime < 0) wallTime++;
	if (wallXTime > 0) wallXTime--;
	else if (wallXTime < 0) wallXTime++;
		
	
	//ジャンプ行動
	if (jumpMode == 1){		//小ジャンプ
		if (jumpModeOn && chara->status->z - chara->status->topographyZ == 0.0){
			jumpMode = 0;
			jumpModeOn = false;
		}
		if (!jumpModeOn && chara->status->movestate != 3 && chara->status->movestate != 4){
			chara->inpc->punchPush = 1;
			chara->inpc->kickPush = 1;
			chara->inpc->punch = 1;
			chara->inpc->kick = 1;
			jumpModeOn = true;
		}
		if (jumpModeOn && (chara->status->movestate == 3 || chara->status->movestate == 4)){
			chara->inpc->punch = 0;
			chara->inpc->kick = 0;
		}
	}else if (jumpMode == 2){		//中ジャンプ
		if (jumpModeOn && chara->status->z - chara->status->topographyZ == 0.0){
			jumpMode = 0;
			jumpModeOn = false;
		}
		if ((!jumpModeOn && chara->status->movestate != 3 && chara->status->movestate != 4) || (chara->status->tenguOn && !chara->status->onceJumpOn && chara->status->moveZ <= 0.0)){
			chara->inpc->punchPush = 1;
			chara->inpc->kickPush = 1;
			chara->inpc->punch = 1;
			chara->inpc->kick = 1;
			jumpModeOn = true;
			jumpTime = 8;
		}
		if (jumpModeOn && jumpTime > 0 && (chara->status->movestate == 3 || chara->status->movestate == 4)){
			chara->inpc->punch = 1;
			chara->inpc->kick = 1;
		}else if (jumpModeOn && jumpTime <= 0 && (chara->status->movestate == 3 || chara->status->movestate == 4)){
			chara->inpc->punch = 0;
			chara->inpc->kick = 0;
		}
		jumpTime--;
	}else if (jumpMode == 3){		//大ジャンプ
		if (jumpModeOn && chara->status->z - chara->status->topographyZ == 0.0){
			jumpMode = 0;
			jumpModeOn = false;
		}
		if ((!jumpModeOn && chara->status->movestate != 3 && chara->status->movestate != 4) || (chara->status->tenguOn && !chara->status->onceJumpOn && chara->status->moveZ <= 0.0)){
			chara->inpc->punchPush = 1;
			chara->inpc->kickPush = 1;
			chara->inpc->punch = 1;
			chara->inpc->kick = 1;
			jumpModeOn = true;
		}
		if (jumpModeOn && (chara->status->movestate == 3 || chara->status->movestate == 4)){
			chara->inpc->punch = 1;
			chara->inpc->kick = 1;
		}
	}
	//移動行動
	if (moveTime > 0){
		chara->inpc->xBack = 0;
		chara->inpc->xBackPush = 0;
		if (moveMode == 1){		//右
			if (movePattern == 0){			//歩行
				if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
				else chara->inpc->xPush = 0;
				ObstacleMoveX(NULL, 1, mostJumpHeight, mostJumpLength);
			}else if (movePattern == 1){			//走行
				if (chara->status->movestate != 2) chara->inpc->xPush = 1;
				else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
				else chara->inpc->xPush = 0;
				ObstacleMoveX(NULL, 1, mostDushJumpHeight, mostDushJumpLength);
			}
			chara->inpc->y = 0;
		}else if (moveMode == 2){		//右下
			if (movePattern == 0){			//歩行
				if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
				else chara->inpc->xPush = 0;
				ObstacleMoveX(NULL, 1, mostJumpHeight, mostJumpLength);
			}else if (movePattern == 1){			//走行
				if (chara->status->movestate != 2) chara->inpc->xPush = 1;
				else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
				else chara->inpc->xPush = 0;
				ObstacleMoveX(NULL, 1, mostDushJumpHeight, mostDushJumpLength);
			}
			ObstacleMoveY(NULL, 1, mostJumpHeight, mostJumpLength);
		}else if (moveMode == 3){		//下
			chara->inpc->x = 0;
			ObstacleMoveY(NULL, 1, mostJumpHeight, mostJumpLength);
		}else if (moveMode == 4){		//左下
			if (movePattern == 0){			//歩行
				if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
				else chara->inpc->xPush = 0;
				ObstacleMoveX(NULL, 0, mostJumpHeight, mostJumpLength);
			}else if (movePattern == 1){			//走行
				if (chara->status->movestate != 2) chara->inpc->xPush = -1;
				else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
				else chara->inpc->xPush = 0;
				ObstacleMoveX(NULL, 0, mostDushJumpHeight, mostDushJumpLength);
			}
			ObstacleMoveY(NULL, 1, mostJumpHeight, mostJumpLength);
		}else if (moveMode == 5){		//左
			if (movePattern == 0){			//歩行
				if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
				else chara->inpc->xPush = 0;
				ObstacleMoveX(NULL, 0, mostJumpHeight, mostJumpLength);
			}else if (movePattern == 1){			//走行
				if (chara->status->movestate != 2) chara->inpc->xPush = -1;
				else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
				else chara->inpc->xPush = 0;
				ObstacleMoveX(NULL, 0, mostDushJumpHeight, mostDushJumpLength);
			}
			chara->inpc->y = 0;
		}else if (moveMode == 6){		//左上
			if (movePattern == 0){			//歩行
				if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
				else chara->inpc->xPush = 0;
				ObstacleMoveX(NULL, 0, mostJumpHeight, mostJumpLength);
			}else if (movePattern == 1){			//走行
				if (chara->status->movestate != 2) chara->inpc->xPush = -1;
				else if (chara->status->movestate == 2 && chara->status->direc == 1) chara->inpc->xPush = -1;
				else chara->inpc->xPush = 0;
				ObstacleMoveX(NULL, 0, mostDushJumpHeight, mostDushJumpLength);
			}
			ObstacleMoveY(NULL, 0, mostJumpHeight, mostJumpLength);
		}else if (moveMode == 7){		//上
			chara->inpc->x = 0;
			ObstacleMoveY(NULL, 0, mostJumpHeight, mostJumpLength);
		}else if (moveMode == 8){		//右上
			if (movePattern == 0){			//歩行
				if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
				else chara->inpc->xPush = 0;
				ObstacleMoveX(NULL, 1, mostJumpHeight, mostJumpLength);
			}else if (movePattern == 1){			//走行
				if (chara->status->movestate != 2) chara->inpc->xPush = 1;
				else if (chara->status->movestate == 2 && chara->status->direc == 0) chara->inpc->xPush = 1;
				else chara->inpc->xPush = 0;
				ObstacleMoveX(NULL, 1, mostDushJumpHeight, mostDushJumpLength);
			}
			ObstacleMoveY(NULL, 0, mostJumpHeight, mostJumpLength);
		}
	}else{
		moveMode = 0;
	}
	if (chara->status->takeType == 33){	//桶入り
		chara->inpc->punchPush = 1;
		chara->inpc->kickPush = 1;
		chara->inpc->punch = 1;
		chara->inpc->kick = 1;
	}else if (chara->status->takeType == 35 || chara->status->takeType == 72){	//桶被り、デビルチェーン
		if (chara->status->special[55] == 2){
			attackPattern = 155;
		}else{
			chara->inpc->punchPush = 0;
			chara->inpc->kickPush = 0;
		}
		if (chara->status->direc == 0) chara->inpc->xPush = -1;
		else chara->inpc->xPush = 1;
		if (chara->status->screenX - 0.01 <= -16.0 * 2.0) chara->inpc->xPush = 1;
		else if (chara->status->screenX + 0.01 >= 640.0) chara->inpc->xPush = -1;
		if (recklesschange){
			if (chara->status->direc == 0) chara->inpc->xPush = 1;
			else chara->inpc->xPush = -1;
		}
		chara->inpc->xBackPush = 0;
		chara->inpc->xBack = 0;
	}else if (chara->status->firefightOn && chara->status->attackType == 0 && chara->status->takeStatus && chara->status->takeStatus->weaponType == 17 && chara->status->takeStatus->merikenOn){	//火消し効果
		chara->inpc->punchPush = 1;
		chara->inpc->kickPush = 0;
		chara->inpc->punch = 0;
		chara->inpc->kick = 0;
	}else if (chara->status->takeType == 36){	//人乗られ
		chara->inpc->punchPush = 0;
		chara->inpc->kickPush = 1;
	}else if (chara->status->holdType == 36){	//人乗り
		jumpMode = 2;
		chara->inpc->punchPush = 1;
		chara->inpc->kickPush = 1;
		chara->inpc->punch = 1;
		chara->inpc->kick = 1;
	}else if (chara->status->baseOn && chara->status->movestate != 3 && chara->status->movestate != 4){	//武器乗り
		jumpMode = 1 + (int)(rand() * 3 / (1.0 + RAND_MAX));
		chara->inpc->punchPush = 1;
		chara->inpc->kickPush = 1;
		chara->inpc->punch = 1;
		chara->inpc->kick = 1;
		chara->inpc->specialPush[8] = 0;
		chara->inpc->specialPush[44] = 0;
		chara->inpc->specialPush[51] = 0;
	}
	//危険エリアに出てしまった場合脱出
	int thisFloor;
	if (!cliffJumpOn){	//崖越えジャンプ時は除く
		int areaXCL, areaXCR;
		int areaYU, areaYD;
		double moveX, moveY;
		if (chara->status->movestate == 4){	//ダッシュジャンプ
			moveX = (1.75 + chara->status->aStatus / 60.0) * 5.0 / 2.0;
			moveY = (1.75 + chara->status->aStatus / 60.0) * 5.0 / 8.0;
		}else if (chara->status->movestate == 3){	//ジャンプ
			moveX = (1.75 + chara->status->aStatus / 60.0) * 5.0 / 4.0;
			moveY = (1.75 + chara->status->aStatus / 60.0) * 5.0 / 8.0;
		}else if (chara->status->movestate == 2){	//ダッシュ
			moveX = (1.75 + chara->status->aStatus / 60.0) * 2.0;
			moveY = (1.75 + chara->status->aStatus / 60.0);
		}else{	//歩行
			moveX = (1.75 + chara->status->aStatus / 60.0);
			moveY = (1.75 + chara->status->aStatus / 60.0);
		}
		if (chara->status->x - moveX + chara->status->widthdefault >= 0) areaXCL = (int)((chara->status->x - moveX + chara->status->widthdefault) / 16) + stg->outsideLeft;
		else areaXCL = (int)((chara->status->x - moveX + chara->status->widthdefault) / 16) + stg->outsideLeft - 1;
		if (chara->status->x + moveX + chara->status->widthdefault >= 0) areaXCR = (int)((chara->status->x + moveX + chara->status->widthdefault) / 16) + stg->outsideLeft;
		else areaXCR = (int)((chara->status->x + moveX + chara->status->widthdefault) / 16) + stg->outsideLeft - 1;
		if (stg->topographyDepth * 4.0 - 0.0 >= 406.0 - chara->status->y + moveY) areaYU = stg->topographyDepth - (int)((406.0 - chara->status->y + moveY) / 4.0) - 1;
		else areaYU = -1;
		if (stg->topographyDepth * 4.0 - 0.0 >= 406.0 - chara->status->y - moveY) areaYD = stg->topographyDepth - (int)((406.0 - chara->status->y - moveY) / 4.0) - 1;
		else areaYD = -1;
		for (int i = 0;i < stg->DeleteAreaX.size();i++){
			if (chara->status->areaXCA >= stg->DeleteAreaX[i] && chara->status->areaXCA <= stg->DeleteAreaWidth[i] && 
			chara->status->areaYA >= stg->DeleteAreaY[i] && chara->status->areaYA <= stg->DeleteAreaDepth[i] && 
			chara->status->z >= stg->DeleteAreaZ[i] * 2.0){
				if (chara->status->areaXCA < (stg->DeleteAreaX[i] + stg->DeleteAreaWidth[i]) / 2){
					chara->inpc->x = -1;
					chara->inpc->xPush = -1;
				}else{
					chara->inpc->x = 1;
					chara->inpc->xPush = 1;
				}
				if (chara->status->areaYA < (stg->DeleteAreaY[i] + stg->DeleteAreaDepth[i]) / 2){
					chara->inpc->y = -1;
				}else{
					chara->inpc->y = 1;
				}
			}else if (areaXCL >= stg->DeleteAreaX[i] && areaXCL <= stg->DeleteAreaWidth[i] && 
			chara->status->areaYA >= stg->DeleteAreaY[i] && chara->status->areaYA <= stg->DeleteAreaDepth[i] && 
			chara->status->z >= stg->DeleteAreaZ[i] * 2.0 && 
			(chara->status->movestate == 3 || chara->status->movestate == 4)){
				chara->inpc->x = 1;
			}else if (areaXCR >= stg->DeleteAreaX[i] && areaXCR <= stg->DeleteAreaWidth[i] && 
			chara->status->areaYA >= stg->DeleteAreaY[i] && chara->status->areaYA <= stg->DeleteAreaDepth[i] && 
			chara->status->z >= stg->DeleteAreaZ[i] * 2.0 && 
			(chara->status->movestate == 3 || chara->status->movestate == 4)){
				chara->inpc->x = -1;
			}else if (chara->status->areaXCA >= stg->DeleteAreaX[i] && chara->status->areaXCA <= stg->DeleteAreaWidth[i] && 
			areaYU >= stg->DeleteAreaY[i] && areaYU <= stg->DeleteAreaDepth[i] && 
			chara->status->z >= stg->DeleteAreaZ[i] * 2.0 && 
			(chara->status->movestate == 3 || chara->status->movestate == 4)){
				chara->inpc->y = 1;
			}else if (chara->status->areaXCA >= stg->DeleteAreaX[i] && chara->status->areaXCA <= stg->DeleteAreaWidth[i] && 
			areaYD >= stg->DeleteAreaY[i] && areaYD <= stg->DeleteAreaDepth[i] && 
			chara->status->z >= stg->DeleteAreaZ[i] * 2.0 && 
			(chara->status->movestate == 3 || chara->status->movestate == 4)){
				chara->inpc->y = -1;
			}else if (areaXCL >= stg->DeleteAreaX[i] && areaXCL <= stg->DeleteAreaWidth[i] && 
			areaYU >= stg->DeleteAreaY[i] && areaYU <= stg->DeleteAreaDepth[i] && 
			chara->status->z >= stg->DeleteAreaZ[i] * 2.0 && 
			(chara->status->movestate == 3 || chara->status->movestate == 4)){
				chara->inpc->x = 1;
				chara->inpc->y = 1;
			}else if (areaXCR >= stg->DeleteAreaX[i] && areaXCR <= stg->DeleteAreaWidth[i] && 
			areaYU >= stg->DeleteAreaY[i] && areaYU <= stg->DeleteAreaDepth[i] && 
			chara->status->z >= stg->DeleteAreaZ[i] * 2.0 && 
			(chara->status->movestate == 3 || chara->status->movestate == 4)){
				chara->inpc->x = -1;
				chara->inpc->y = 1;
			}else if (areaXCL >= stg->DeleteAreaX[i] && areaXCL <= stg->DeleteAreaWidth[i] && 
			areaYD >= stg->DeleteAreaY[i] && areaYD <= stg->DeleteAreaDepth[i] && 
			chara->status->z >= stg->DeleteAreaZ[i] * 2.0 && 
			(chara->status->movestate == 3 || chara->status->movestate == 4)){
				chara->inpc->x = 1;
				chara->inpc->y = -1;
			}else if (areaXCR >= stg->DeleteAreaX[i] && areaXCR <= stg->DeleteAreaWidth[i] && 
			areaYD >= stg->DeleteAreaY[i] && areaYD <= stg->DeleteAreaDepth[i] && 
			chara->status->z >= stg->DeleteAreaZ[i] * 2.0 && 
			(chara->status->movestate == 3 || chara->status->movestate == 4)){
				chara->inpc->x = -1;
				chara->inpc->y = -1;
/*			}else if (chara->status->areaXCA >= stg->DeleteAreaX[i] - 1 && chara->status->areaXLA <= stg->DeleteAreaX[i] - 1 && 
			chara->status->areaYA >= stg->DeleteAreaY[i] && chara->status->areaYA <= stg->DeleteAreaDepth[i] && 
			chara->status->z >= stg->DeleteAreaZ[i] * 2.0){
				if (chara->inpc->x == 1) chara->inpc->x = 0;
			}else if (areaXC <= stg->DeleteAreaWidth[i] - 1 && chara->status->areaXRA >= stg->DeleteAreaWidth[i] - 1 && 
			chara->status->areaYA >= stg->DeleteAreaY[i] && chara->status->areaYA <= stg->DeleteAreaDepth[i] && 
			chara->status->z >= stg->DeleteAreaZ[i] * 2.0){
				if (chara->inpc->x == -1) chara->inpc->x = 0;
			}else if (chara->status->areaXCA >= stg->DeleteAreaX[i] && chara->status->areaXCA <= stg->DeleteAreaWidth[i] && 
			areaY == stg->DeleteAreaY[i] - 1 && 
			chara->status->z >= stg->DeleteAreaZ[i] * 2.0){
				if (chara->inpc->y == 1) chara->inpc->y = 0;
			}else if (chara->status->areaXCA >= stg->DeleteAreaX[i] && chara->status->areaXCA <= stg->DeleteAreaWidth[i] && 
			areaY == stg->DeleteAreaDepth[i] + 1 && 
			chara->status->z >= stg->DeleteAreaZ[i] * 2.0){
				if (chara->inpc->y == -1) chara->inpc->y = 0;
*/			}
		}
		
		//地雷等回避
/*		double moveXL, moveXR, moveYB, moveYF;
		if (chara->status->moveX > 0.0){
			moveXL = 0.0;
			moveXR = chara->status->moveX * 3;
		}else{
			moveXL = chara->status->moveX * 3;
			moveXR = 0.0;
		}
		if (chara->status->moveY > 0.0){
			moveYB = 0.0;
			moveYF = chara->status->moveY * 3;
		}else{
			moveYB = chara->status->moveY * 3;
			moveYF = 0.0;
		}
		for (int i = 0;i < otherChara.size();i++){
			if (otherChara[i]->status->moveObject == 2 && 
			(chara->status->x + moveXL <= otherChara[i]->status->x + otherChara[i]->status->width * 2.0) && (chara->status->x + moveXR + chara->status->width * 2.0 >= otherChara[i]->status->x) && 
			(chara->status->y + moveYB <= otherChara[i]->status->y) && (chara->status->y + moveYF >= otherChara[i]->status->y - otherChara[i]->status->depth * 2.0)){
				if (otherChara[i]->status->x + otherChara[i]->status->width > chara->status->x + chara->status->width) chara->inpc->x = -1;
				else if (otherChara[i]->status->x + otherChara[i]->status->width <= chara->status->x + chara->status->width) chara->inpc->x = 1;
				else chara->inpc->x = 0;
				if (otherChara[i]->status->y - otherChara[i]->status->depth > chara->status->y) chara->inpc->y = -1;
				else if (otherChara[i]->status->y - otherChara[i]->status->depth <= chara->status->y) chara->inpc->y = 1;
				else chara->inpc->y = 0;
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}
		}
*/		
		thisFloor = stg->TopographyFloorNow(chara->status->areaXCA, chara->status->areaYA, chara->status->z, chara->status->height);
		if (thisFloor == 22 || thisFloor == 26 || thisFloor == 28 || thisFloor == 33 || thisFloor == 34){
			double TopographyHeight = stg->TopographyHeightNow(chara->status->areaXCA, chara->status->areaYA, chara->status->z, chara->status->height) * 2.0;
			int left = 0, right = 0;
			thisFloor = stg->TopographyFloorNow(chara->status->areaXCA - left, chara->status->areaYA, chara->status->z, chara->status->height);
			while (chara->status->areaXCA - ++left >= 0 && (thisFloor == 22 || thisFloor == 26 || thisFloor == 28 || thisFloor == 33 || thisFloor == 34)){
				thisFloor = stg->TopographyFloorNow(chara->status->areaXCA - left, chara->status->areaYA, chara->status->z, chara->status->height);
			}
			thisFloor = stg->TopographyFloorNow(chara->status->areaXCA + right, chara->status->areaYA, chara->status->z, chara->status->height);
			while (chara->status->areaXCA + ++right < stg->topographyWidth && (thisFloor == 22 || thisFloor == 26 || thisFloor == 28 || thisFloor == 33 || thisFloor == 34)){
				thisFloor = stg->TopographyFloorNow(chara->status->areaXCA + right, chara->status->areaYA, chara->status->z, chara->status->height);
			}
			double TopographyLeft = stg->TopographyHeightNow(chara->status->areaXCA - left, chara->status->areaYA, chara->status->z, chara->status->height) * 2.0;
			double TopographyRight = stg->TopographyHeightNow(chara->status->areaXCA + right, chara->status->areaYA, chara->status->z, chara->status->height) * 2.0;
			if ((right > left || (TopographyRight > mostJumpHeight + TopographyHeight && chara->status->z <= TopographyRight)) && (TopographyLeft <= mostJumpHeight + TopographyHeight || chara->status->z > TopographyLeft)) chara->inpc->x = -1;
			else if ((right <= left || (TopographyLeft > mostJumpHeight + TopographyHeight && chara->status->z <= TopographyLeft)) && (TopographyRight <= mostJumpHeight + TopographyHeight || chara->status->z > TopographyRight)) chara->inpc->x = 1;
			else chara->inpc->x = 0;
			int up = 0, down = 0;
			thisFloor = stg->TopographyFloorNow(chara->status->areaXCA, chara->status->areaYA - up, chara->status->z, chara->status->height);
			while (chara->status->areaYA - ++up >= 0 && (thisFloor == 22 || thisFloor == 26 || thisFloor == 28 || thisFloor == 33 || thisFloor == 34)){
				thisFloor = stg->TopographyFloorNow(chara->status->areaXCA, chara->status->areaYA - up, chara->status->z, chara->status->height);
			}
			thisFloor = stg->TopographyFloorNow(chara->status->areaXCA, chara->status->areaYA + down, chara->status->z, chara->status->height);
			while (chara->status->areaYA + ++down < stg->topographyDepth && (thisFloor == 22 || thisFloor == 26 || thisFloor == 28 || thisFloor == 33 || thisFloor == 34)){
				thisFloor = stg->TopographyFloorNow(chara->status->areaXCA, chara->status->areaYA + down, chara->status->z, chara->status->height);
			}
			double TopographyUp = stg->TopographyHeightNow(chara->status->areaXCA, chara->status->areaYA - up, chara->status->z, chara->status->height) * 2.0;
			double TopographyDown = stg->TopographyHeightNow(chara->status->areaXCA, chara->status->areaYA + down, chara->status->z, chara->status->height) * 2.0;
			if ((down > up || (TopographyDown > mostJumpHeight + TopographyHeight && chara->status->z <= TopographyDown)) && (TopographyUp <= mostJumpHeight + TopographyHeight || chara->status->z > TopographyUp)) chara->inpc->y = -1;
			else if ((down <= up || (TopographyUp > mostJumpHeight + TopographyHeight && chara->status->z <= TopographyUp)) && (TopographyDown <= mostJumpHeight + TopographyHeight || chara->status->z > TopographyDown)) chara->inpc->y = 1;
			else chara->inpc->y = 0;
			chara->inpc->punch = 1;
			chara->inpc->kick = 1;
		}
	}
	//電気壁等の前で静止
	//右方向
	for (int i = chara->status->areaXRA;i <= chara->status->areaXRA + 2;i++){
		thisFloor = stg->TopographyFloorNow(i, chara->status->areaYA, chara->status->z, chara->status->height);
		if ((thisFloor == 26 || thisFloor == 27 || thisFloor == 28 || thisFloor == 33 || thisFloor == 34) && 
		stg->TopographyHeightNow(i, chara->status->areaYA, chara->status->z, chara->status->height) * 2.0 - chara->status->topographyZ > mostDushJumpHeight){
			if (chara->inpc->x == 1 || chara->inpc->xBack == 1){
				chara->inpc->x = 0;
				chara->inpc->xBack = 0;
				chara->inpc->xPush = 0;
				chara->inpc->xBackPush = 0;
			}
			if ((chara->status->movestate == 2 || chara->status->movestate == 3 || chara->status->movestate == 4) && chara->status->moveX > 0.0){
				chara->inpc->x = -1;
				chara->inpc->xPush = -1;
			}
		}
	}
	//左方向
	for (int i = chara->status->areaXLA;i >= chara->status->areaXLA - 2;i--){
		thisFloor = stg->TopographyFloorNow(i, chara->status->areaYA, chara->status->z, chara->status->height);
		if ((thisFloor == 26 || thisFloor == 27 || thisFloor == 28 || thisFloor == 33 || thisFloor == 34) && 
		stg->TopographyHeightNow(i, chara->status->areaYA, chara->status->z, chara->status->height) * 2.0 - chara->status->topographyZ > mostDushJumpHeight){
			if (chara->inpc->x == -1 || chara->inpc->xBack == -1){
				chara->inpc->x = 0;
				chara->inpc->xBack = 0;
				chara->inpc->xPush = 0;
				chara->inpc->xBackPush = 0;
			}
			if ((chara->status->movestate == 2 || chara->status->movestate == 3 || chara->status->movestate == 4) && chara->status->moveX < 0.0){
				chara->inpc->x = 1;
				chara->inpc->xPush = 1;
			}
		}
	}

	//攻撃解除
	if ((chara->status->attackType == 114 && attackPattern != 114 && attackPattern != -114) || (chara->status->attackType == -114 && attackPattern != -114) || (chara->status->attackType == 117 && attackPattern != 117)){
		chara->inpc->punchPush = 1;
		chara->inpc->kickPush = 1;
		chara->inpc->punch = 1;
		chara->inpc->kick = 1;
	}else if (chara->status->attackType == 123){	//ビッグバング
		chara->inpc->punchPush = 0;
		chara->inpc->kickPush = 0;
		chara->inpc->punch = 0;
		chara->inpc->kick = 0;
	}else if ((chara->status->attackType == 124 && attackPattern != 124)){
		chara->inpc->punchPush = 1;
		chara->inpc->kickPush = 0;
		chara->inpc->punch = 0;
		chara->inpc->kick = 0;
	}
	//ジャンプ禁止
	if (forbidJump){
		chara->inpc->punchPush = 0;
		chara->inpc->kickPush = 0;
		chara->inpc->punch = 0;
		chara->inpc->kick = 0;
	}
	if (chara->status->hitType == 11 || chara->status->hitType == 12){
		if (chara->status->boss && chara->status->downCount > 1){	//ダウン早起き上がり
			chara->inpc->punchPush = 1;
		}else{
			chara->inpc->punchPush = 0;
			chara->inpc->kickPush = 0;
		}
	}

	if (chara->status->hitType == 25 && chara->status->count == 32 && !chara->status->boss){
		//台詞発生
		rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
		str = chara->status->charaName;
		str.append("「");
		str.append(spc->speechString[4 + rnd]);
		if (spchas) delete spchas;
		spchas = new SpeakChara(stcha, str);
		speakCount = 300;
		speechSound[4 + rnd]->play(chara->status->screenX + chara->status->width, chara->status->y, chara->status->z, chara->status->moveX, chara->status->moveY, chara->status->moveZ, false);
	}
}

//出現時武器持ち込み
COMAction::WeaponBring(
	)
{
	rnd = (int)(rand() * 8 / (1.0 + RAND_MAX));
//	short wRnd;
//	if (duelOn) wRnd = COMData[TAKE + emotion];
//	else wRnd = 0;
	if (rnd <= COMData[TAKE + emotion]){
		weapon.clear();
		int weaponType = COMData[BRING + emotion];
		if (weaponType / 32){		//花火
			weapon.push_back(17);
			weaponType = weaponType % 32;
		}
		if (weaponType / 16){		//焙烙玉
			weapon.push_back(16);
			weaponType = weaponType % 16;
		}
		if (weaponType / 8){		//分銅鎖
			weapon.push_back(15);
			weaponType = weaponType % 8;
		}
		if (weaponType / 4){			//寸鉄
			weapon.push_back(14);
			weaponType = weaponType % 4;
		}
		if (weaponType / 2){			//竹やり
			weapon.push_back(13);
			weaponType = weaponType % 2;
		}
		if (weaponType){			//長ドス
			weapon.push_back(12);
		}
		//ドススペシャル
		if (chara->status->special[19] == 2){
			weapon.push_back(12);
		}
		//五代スペシャル
		if (chara->status->special[31] == 2){
			weapon.push_back(12);
		}
		//デビルチェーン
		if (chara->status->special[35] == 2){
			weapon.push_back(15);
		}
		//ドスクラッシュ
		if (chara->status->special[41] == 2){
			weapon.push_back(12);
		}
		//飛翔斬り
		if (chara->status->special[65] == 2){
			weapon.push_back(12);
		}
		//メリケン状態
		if (chara->status->merikenOn){
			rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
			if (rnd == 0) weapon.push_back(14);
		}
		//真空斬り
		if (chara->status->special[67] == 2){
			weapon.push_back(12);
		}
		//分銅ＳＰ
		if (chara->status->special[72] == 2){
			weapon.push_back(15);
		}
		//鎖スクリュー
		if (chara->status->special[80] == 2){
			weapon.push_back(15);
		}
		//竹槍突き
		if (chara->status->special[87] == 2){
			weapon.push_back(13);
		}
		//ボマー状態
		if (chara->status->bomberOn){
			rnd = (int)(rand() * 1 / (1.0 + RAND_MAX));
			if (rnd == 0) weapon.push_back(17);
		}
		//斬鉄状態
		if (chara->status->zantetsuOn){
			rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
			if (rnd == 0) weapon.push_back(12);
		}
		if (weapon.size() > 0){
			rnd = (int)(rand() * weapon.size() / (1.0 + RAND_MAX));
			chara->status->weaponCall = weapon[rnd];
			chara->status->bringResetOn = false;
		}
	}
}


//ｘ方向障害物対策
COMAction::ObstacleMoveX(
		Chara *nowTargetChara,
		byte direc,
		double mostHeight,
		double mostLength
	)
{
	//天井判定
	ceiling = 1024;
	for (int i = chara->status->areaXLA;i < chara->status->areaXRA;i++){
		if ((double)(stg->TopographyCeilingNow(i, chara->status->areaYA, chara->status->z, chara->status->height) * 2) < ceiling) ceiling = (double)(stg->TopographyCeilingNow(i, chara->status->areaYA, chara->status->z, chara->status->height) * 2);
	}
	double thisLength;
	bool backwall = false;	//後ろが段差
	int thisFloor;
	thisLength = mostLength + chara->status->widthdefault;
	//標的が右方向
	if (direc == 1){
		if (chara->status->areaXOA + (int)(mostLength / 16.0) >= stg->topographyWidth) thisLength = (stg->topographyWidth - chara->status->areaXOA - 1) * 16.0;
		if (nowTargetChara && chara->status->x + chara->status->widthdefault * 2 - 0.0001 <= nowTargetChara->status->x + nowTargetChara->status->widthdefault * 2 - 0.0001 && chara->status->x + chara->status->widthdefault * 2 - 0.0001 + mostLength >= nowTargetChara->status->x + nowTargetChara->status->widthdefault * 2 - 0.0001) thisLength = nowTargetChara->status->x + nowTargetChara->status->widthdefault * 2 - chara->status->x - chara->status->widthdefault * 2;
		//登り段差
		for (int i = chara->status->areaXOA - 1;i < chara->status->areaXOA + (int)(thisLength / 16.0) + 1;i++){
			if (nowTargetChara) stg->RightLevel(i, chara->status->areaYA, chara->status->y, chara->status->z, chara->status->height, nowTargetChara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW);
			else stg->RightLevel(i, chara->status->areaYA, chara->status->y, chara->status->z, chara->status->height, chara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW);
			if (topographyZEL + topographyZELW != topographyZER + topographyZERW && i < chara->status->areaXOA) backwall = true;
			if (topographyZEL + topographyZELW < topographyZER + topographyZERW){
				if (topographyZER - topographyZEL <= mostHeight && ceiling >= topographyZER + chara->status->height * 2.0){
					if (!backwall && i <= chara->status->areaXOA + 1 && chara->status->movestate != 3 && chara->status->movestate != 4){
						backTime = 15 + (int)(rand() * 70 / (1.0 + RAND_MAX));
					}else if (i >= chara->status->areaXOA){
						jumpStart = true;
					}
					break;
				}else if (i >= chara->status->areaXOA && i <= chara->status->areaXOA + 2){
					wallXOn = true;
					break;
				}
			}
		}
		//相手が同高さ以上の場合、低い段差は飛び越える
		if (nowTargetChara){
			for (int i = chara->status->areaXOA;i < chara->status->areaXOA + 1;i++){
				stg->RightLevel(i, chara->status->areaYA, chara->status->y, chara->status->z, chara->status->height, nowTargetChara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW);
				if (topographyZEL + topographyZELW > topographyZER + topographyZERW && nowTargetChara->status->z >= chara->status->z){
					jumpStart = true;
					wallXOn = false;
				}
			}
		}
		//危険床を飛び越える
		int areaXRA;
		double moveX = (1.75 + chara->status->aStatus / 60.0) * 11.0;
		if (chara->status->movestate == 2) moveX *= 2.0;
		if (chara->status->x + moveX + chara->status->widthdefault * 2.0 - 0.0001 >= 0.0) areaXRA = (int)((chara->status->x + moveX + chara->status->widthdefault * 2.0 - 0.0001) / 16.0) + stg->outsideLeft;
		else areaXRA = (int)((chara->status->x + moveX + chara->status->widthdefault * 2.0 - 0.0001) / 16.0) + stg->outsideLeft - 1;
		bool needleOn = false;
		bool needleAll = true;
//		for (int i = chara->status->areaXRA;i <= areaXRA;i++){
//			thisFloor = stg->TopographyFloorNow(i, chara->status->areaYA, chara->status->z, chara->status->height);
//			if (thisFloor == 26 || thisFloor == 28 || thisFloor == 33) needleOn = true;
//		}
		for (int i = chara->status->areaXRA;i < chara->status->areaXRA + (int)(thisLength / 16.0) + 1;i++){
			thisFloor = stg->TopographyFloorNow(i, chara->status->areaYA, chara->status->z, chara->status->height);
			if (i > areaXRA && thisFloor != 26 && thisFloor != 28 && thisFloor != 33 && thisFloor != 34) needleAll = false;
			if (i <= chara->status->areaXRA + 1 && (thisFloor == 26 || thisFloor == 28 || thisFloor == 33 || thisFloor == 34)) needleOn = true;
			if (thisFloor == 34 && chara->status->topographyFloor != 34 && (moveMode == 0 || moveMode == 1)){	//忌避床
				moveMode = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
				if (moveTime == 0) moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
				jumpMode = 0;
			}
		}
		for (int i = 0;i < stg->DeleteAreaX.size();i++){	//転落穴
			if (chara->status->areaXRA + 1 == stg->DeleteAreaX[i] && chara->status->areaYA >= stg->DeleteAreaY[i] && chara->status->areaYA <= stg->DeleteAreaDepth[i]){
				needleOn = true;
				if (chara->status->areaXRA + (int)(thisLength / 16.0) + 1 <= stg->DeleteAreaWidth[i]) needleAll = true;
			}
		}
		//地雷等回避
//		moveX = (1.75 + chara->status->aStatus / 60.0) * 3.0;
//		if (chara->status->movestate == 2) moveX *= 2.0;
		double moveYB, moveYF;
		if (chara->status->moveY > 0.0){
			moveYB = 0.0;
			moveYF = chara->status->moveY;
		}else{
			moveYB = chara->status->moveY;
			moveYF = 0.0;
		}
		for (int i = 0;i < otherChara.size();i++){
			if (otherChara[i]->status->moveObject == 2 && chara->status->y + moveYB <= otherChara[i]->status->y && chara->status->y + moveYF >= otherChara[i]->status->y - otherChara[i]->status->depth * 2.0){
				if (chara->status->x <= otherChara[i]->status->x + otherChara[i]->status->width * 2.0 && chara->status->x + moveX + chara->status->width * 2.0 >= otherChara[i]->status->x){
					needleOn = true;
				}
				if (chara->status->x + moveX + chara->status->width * 2.0 >= otherChara[i]->status->x && chara->status->x + mostLength * 2.0 <= otherChara[i]->status->x + otherChara[i]->status->width * 2.0){
					needleAll = true;
				}
			}
		}
		if (needleAll && needleOn){
			if (movePattern == 0){
				backTime = 10 + (int)(rand() * 20 / (1.0 + RAND_MAX));
	//			wallXOn = true;
				movePattern = 1;	//走行
			}else{
				if (moveMode == 0){
					moveMode = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
					moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
				}
			}
			forbidJump = true;
			return 0;
		}
		if (needleOn) jumpStart = true;
		
		if (jumpStart){
			if (chara->status->movestate != 3 && chara->status->movestate != 4){
				LandingFloat(chara->status->direc, mostDushJumpHeight, mostDushJumpLength);
				if (!dangerousAreaOn){
					chara->inpc->punchPush = 1;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 1;
					chara->inpc->kick = 1;
					cliffJumpOn = true;
				}
			}else{
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}
		}else{
			if (chara->status->movestate == 3 || chara->status->movestate == 4){
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
				wallXOn = false;
			}
		}
		chara->inpc->x = 1;
	//標的が左方向
	}else if (direc == 0){
		if (chara->status->areaXOA - (int)(mostLength / 16.0) < 0) thisLength = chara->status->areaXOA * 16.0;
		if (nowTargetChara && chara->status->x >= nowTargetChara->status->x && chara->status->x - mostLength <= nowTargetChara->status->x) thisLength = chara->status->x - nowTargetChara->status->x;
		//登り段差
		for (int i = chara->status->areaXOA + 1;i > chara->status->areaXOA - (int)(thisLength / 16.0) - 1;i--){
			if (nowTargetChara) stg->LeftLevel(i, chara->status->areaYA, chara->status->y, chara->status->z, chara->status->height, nowTargetChara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW);
			else stg->LeftLevel(i, chara->status->areaYA, chara->status->y, chara->status->z, chara->status->height, chara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW);
			if (topographyZEL + topographyZELW != topographyZER + topographyZERW && i > chara->status->areaXOA) backwall = true;
			if (topographyZEL + topographyZELW > topographyZER + topographyZERW){
				if (topographyZEL - topographyZER <= mostHeight && ceiling >= topographyZEL + chara->status->height * 2.0){
					if (!backwall && i >= chara->status->areaXOA - 1 && chara->status->movestate != 3 && chara->status->movestate != 4){
						backTime = -15 - (int)(rand() * 70 / (1.0 + RAND_MAX));
					}else if (i <= chara->status->areaXOA){
						jumpStart = true;
					}
					break;
				}else if (i <= chara->status->areaXOA && i >= chara->status->areaXOA - 2){
					wallXOn = true;
					break;
				}
			}
		}
		//相手が同高さ以上の場合、低い段差は飛び越える
		if (nowTargetChara){
			for (int i = chara->status->areaXOA;i > chara->status->areaXOA - 1;i--){
				stg->LeftLevel(i, chara->status->areaYA, chara->status->y, chara->status->z, chara->status->height, nowTargetChara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW);
				if (topographyZEL + topographyZELW < topographyZER + topographyZERW && nowTargetChara->status->z >= chara->status->z){
					jumpStart = true;
					wallXOn = false;
				}
			}
		}
		//危険床を飛び越える
		int areaXLA;
		double moveX = -(1.75 + chara->status->aStatus / 60.0) * 11.0;
		if (chara->status->movestate == 2) moveX *= 2.0;
		if (chara->status->x + moveX >= 0.0) areaXLA = (int)((chara->status->x + moveX) / 16) + stg->outsideLeft;
		else areaXLA = (int)((chara->status->x + moveX) / 16.0) + stg->outsideLeft - 1;
		bool needleOn = false;
		bool needleAll = true;
//		for (int i = chara->status->areaXLA;i >= areaXLA;i--){
//			thisFloor = stg->TopographyFloorNow(i, chara->status->areaYA, chara->status->z, chara->status->height);
//			if (thisFloor == 26 || thisFloor == 28 || thisFloor == 33) needleOn = true;
//		}
		for (int i = chara->status->areaXLA;i > chara->status->areaXLA - (int)(thisLength / 16.0) - 1;i--){
			thisFloor = stg->TopographyFloorNow(i, chara->status->areaYA, chara->status->z, chara->status->height);
			if (i < areaXLA && thisFloor != 26 && thisFloor != 28 && thisFloor != 33 && thisFloor != 34) needleAll = false;
			if (i >= chara->status->areaXLA - 1 && (thisFloor == 26 || thisFloor == 28 || thisFloor == 33 || thisFloor == 34)) needleOn = true;
			if (thisFloor == 34 && chara->status->topographyFloor != 34 && (moveMode == 0 || moveMode == 5)){	//忌避床
				moveMode = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
				if (moveTime == 0) moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
				jumpMode = 0;
			}
		}
		for (int i = 0;i < stg->DeleteAreaX.size();i++){	//転落穴
			if (chara->status->areaXLA - 1 == stg->DeleteAreaWidth[i] && chara->status->areaYA >= stg->DeleteAreaY[i] && chara->status->areaYA <= stg->DeleteAreaDepth[i]){
				needleOn = true;
				if (chara->status->areaXLA - (int)(thisLength / 16.0) - 1 >= stg->DeleteAreaX[i]) needleAll = true;
			}
		}
		//地雷等回避
//		moveX = -(1.75 + chara->status->aStatus / 60.0) * 3.0;
//		if (chara->status->movestate == 2) moveX *= 2.0;
		double moveYB, moveYF;
		if (chara->status->moveY > 0.0){
			moveYB = 0.0;
			moveYF = chara->status->moveY;
		}else{
			moveYB = chara->status->moveY;
			moveYF = 0.0;
		}
		for (int i = 0;i < otherChara.size();i++){
			if (otherChara[i]->status->moveObject == 2 && chara->status->y + moveYB <= otherChara[i]->status->y && chara->status->y + moveYF >= otherChara[i]->status->y - otherChara[i]->status->depth * 2.0){
				if (chara->status->x + moveX <= otherChara[i]->status->x + otherChara[i]->status->width * 2.0 && chara->status->x + chara->status->width * 2.0 >= otherChara[i]->status->x){
					needleOn = true;
				}
				if (chara->status->x - mostLength * 2.0 + chara->status->width * 2.0 >= otherChara[i]->status->x && chara->status->x + moveX <= otherChara[i]->status->x + otherChara[i]->status->width * 2.0){
					needleAll = true;
				}
			}
		}
		if (needleAll && needleOn){
			if (movePattern == 0){
				backTime = -10 - (int)(rand() * 20 / (1.0 + RAND_MAX));
	//			wallXOn = true;
				movePattern = 1;	//走行
			}else{
				if (moveMode == 0){
					moveMode = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
					moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
				}
			}
			forbidJump = true;
			return 0;
		}
		if (needleOn) jumpStart = true;
		
		if (jumpStart){
			if (chara->status->movestate != 3 && chara->status->movestate != 4){
				LandingFloat(chara->status->direc, mostDushJumpHeight, mostDushJumpLength);
				if (!dangerousAreaOn){
					chara->inpc->punchPush = 1;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 1;
					chara->inpc->kick = 1;
					cliffJumpOn = true;
				}
			}else{
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}
		}else{
			if (chara->status->movestate == 3 || chara->status->movestate == 4){
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
				wallXOn = false;
			}
		}
		chara->inpc->x = -1;
	}else{
		chara->inpc->x = 0;
	}
}

//ｙ方向障害物対策
COMAction::ObstacleMoveY(
		Chara *nowTargetChara,
		byte direc,
		double mostHeight,
		double mostLength
	)
{
//	int topographySEB, topographySEA;
	wallYOn = false;
	//天井判定
	ceiling = 1024;
	for (int i = chara->status->areaXLA;i < chara->status->areaXRA;i++){
		if ((double)(stg->TopographyCeilingNow(i, chara->status->areaYA, chara->status->z, chara->status->height) * 2) < ceiling) ceiling = (double)(stg->TopographyCeilingNow(i, chara->status->areaYA, chara->status->z, chara->status->height) * 2);
	}
	bool differenceOn = false;
	int thisFloor;
	bool needleOn = false;
	//下方向
	if (direc == 1){
		if (nowTargetChara) stg->FrontLevel(chara->status->areaXOA, chara->status->areaYA, chara->status->x, chara->status->z, chara->status->widthdefault, chara->status->height, nowTargetChara->status->z, topographyZEB, topographyZEF);
		else stg->FrontLevel(chara->status->areaXOA, chara->status->areaYA, chara->status->x, chara->status->z, chara->status->widthdefault, chara->status->height, chara->status->z, topographyZEB, topographyZEF);
		if (topographyZEF > topographyZEB){
			differenceOn = true;
		}else{
			for (int i = chara->status->areaXLA;i < chara->status->areaXRA;i++){
				if (nowTargetChara) stg->RightLevel(i, chara->status->areaYA + 1, chara->status->y, chara->status->z, chara->status->height, nowTargetChara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW);
				else stg->RightLevel(i, chara->status->areaYA + 1, chara->status->y, chara->status->z, chara->status->height, chara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW);
				if ((topographyZEL + topographyZELW > topographyZER + topographyZERW && topographyZEL + topographyZELW > chara->status->topographyZ + chara->status->topographyZW) || 
				(topographyZEL + topographyZELW < topographyZER + topographyZERW && topographyZER + topographyZERW > chara->status->topographyZ + chara->status->topographyZW)){
					differenceOn = true;
				}
			}
		}
		if (differenceOn){
			if ((stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA + 1, chara->status->z, chara->status->height) - stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA, chara->status->z, chara->status->height)) * 2.0 <= mostHeight && 
			(stg->TopographyHeightNow(chara->status->areaXLA, chara->status->areaYA + 1, chara->status->z, chara->status->height) - stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA, chara->status->z, chara->status->height)) * 2.0 <= mostHeight && 
			(stg->TopographyHeightNow(chara->status->areaXRA, chara->status->areaYA + 1, chara->status->z, chara->status->height) - stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA, chara->status->z, chara->status->height)) * 2.0 <= mostHeight && 
			ceiling >= stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA + 1, chara->status->z, chara->status->height) * 2.0 + chara->status->height * 2.0){
				if (chara->status->movestate != 3 && chara->status->movestate != 4){
					chara->inpc->punchPush = 1;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 1;
					chara->inpc->kick = 1;
				}else{
					chara->inpc->punch = 1;
					chara->inpc->kick = 1;
				}
			}else{
				wallYOn = true;
			}
			if ((chara->status->movestate == 3 || chara->status->movestate == 4) && (chara->status->moveZ <= 1.0 || ceiling < chara->status->topographyZ + mostHeight + chara->status->height * 2.0)) chara->inpc->y = 1;
			else chara->inpc->y = 0;
		}else{
			chara->inpc->y = 1;
		}
		//危険床を飛び越える
		bool needleAll = true;
		double moveY = (1.75 + chara->status->aStatus / 60.0) * 3.0;
		int areaYend = chara->status->areaYA + (int)(mostLength / 4.0) / 2;
		if (areaYend >= stg->topographyDepth - 1) areaYend = stg->topographyDepth - 1;
		for (int i = chara->status->areaYA + 1;i <= areaYend;i++){
			thisFloor = stg->TopographyFloorNow(chara->status->areaXOA, i, chara->status->z, chara->status->height);
			if (thisFloor != 26 && thisFloor != 28 && thisFloor != 33 && thisFloor != 34) needleAll = false;
			if (i == chara->status->areaYA + 1 && (thisFloor == 26 || thisFloor == 28 || thisFloor == 33 || thisFloor == 34)) needleOn = true;
			if (thisFloor == 34 && chara->status->topographyFloor != 34 && (moveMode == 0 || moveMode == 3)){	//忌避床
				moveMode = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
				if (moveTime == 0) moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
				jumpMode = 0;
			}
		}
		for (int i = 0;i < stg->DeleteAreaY.size();i++){	//転落穴
			if (chara->status->areaYA + 1 == stg->DeleteAreaY[i] && chara->status->areaXOA >= stg->DeleteAreaX[i] && chara->status->areaXOA <= stg->DeleteAreaWidth[i]){
				needleOn = true;
				if (areaYend <= stg->DeleteAreaDepth[i]) needleAll = true;
			}
		}
		//地雷等回避
		double moveXL, moveXR;
		if (chara->status->moveX > 0.0){
			moveXL = 0.0;
			moveXR = chara->status->moveX;
		}else{
			moveXL = chara->status->moveX;
			moveXR = 0.0;
		}
		for (int i = 0;i < otherChara.size();i++){
			if (otherChara[i]->status->moveObject == 2 && chara->status->x + moveXL <= otherChara[i]->status->x + otherChara[i]->status->width * 2.0 && chara->status->x + moveXR + chara->status->width * 2.0 >= otherChara[i]->status->x){
				if (chara->status->y <= otherChara[i]->status->y && chara->status->y + moveY >= otherChara[i]->status->y - otherChara[i]->status->depth * 2.0){
					needleOn = true;
				}
				if (chara->status->y + moveY >= otherChara[i]->status->y - otherChara[i]->status->depth * 2.0 && chara->status->y + (mostLength * 2.0 / 4.0) <= otherChara[i]->status->y){
					needleAll = true;
				}
			}
		}
		if (needleAll && needleOn){
			wallYOn = true;
			needleOn = false;
			if (moveMode == 0){
				moveMode = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
				moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
			}
			if (chara->status->movestate == 3 || chara->status->movestate == 4) chara->inpc->y = -1;
			else chara->inpc->y = 0;
			forbidJump = true;
		}
		if (needleOn) jumpStart = true;
		
		if (jumpStart){
			if (chara->status->movestate != 3 && chara->status->movestate != 4){
				LandingFloat(chara->status->direc, mostDushJumpHeight, mostDushJumpLength);
				if (!dangerousAreaOn){
					chara->inpc->punchPush = 1;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 1;
					chara->inpc->kick = 1;
					cliffJumpOn = true;
					jumpMode = 3;
				}
			}else{
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}
		}else{
			if (chara->status->movestate == 3 || chara->status->movestate == 4){
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}
		}
	//上方向
	}else if (direc == 0){
		if (nowTargetChara) stg->BackLevel(chara->status->areaXOA, chara->status->areaYA, chara->status->x, chara->status->z, chara->status->widthdefault, chara->status->height, nowTargetChara->status->z, topographyZEB, topographyZEF);
		else stg->BackLevel(chara->status->areaXOA, chara->status->areaYA, chara->status->x, chara->status->z, chara->status->widthdefault, chara->status->height, chara->status->z, topographyZEB, topographyZEF);
		if (topographyZEB > topographyZEF){
			differenceOn = true;
		}else{
			for (int i = chara->status->areaXLA;i < chara->status->areaXRA;i++){
				if (nowTargetChara) stg->RightLevel(i, chara->status->areaYA - 1, chara->status->y, chara->status->z, chara->status->height, nowTargetChara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW);
				else stg->RightLevel(i, chara->status->areaYA - 1, chara->status->y, chara->status->z, chara->status->height, chara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW);
				if ((topographyZEL + topographyZELW > topographyZER + topographyZERW && topographyZEL + topographyZELW > chara->status->topographyZ + chara->status->topographyZW) || 
				(topographyZEL + topographyZELW < topographyZER + topographyZERW && topographyZER + topographyZERW > chara->status->topographyZ + chara->status->topographyZW)){
					differenceOn = true;
				}
			}
		}
		//段差でジャンプ
		if (differenceOn){
			if ((stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA - 1, chara->status->z, chara->status->height) - stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA, chara->status->z, chara->status->height)) * 2.0 <= mostHeight && 
			(stg->TopographyHeightNow(chara->status->areaXLA, chara->status->areaYA - 1, chara->status->z, chara->status->height) - stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA, chara->status->z, chara->status->height)) * 2.0 <= mostHeight && 
			(stg->TopographyHeightNow(chara->status->areaXRA, chara->status->areaYA - 1, chara->status->z, chara->status->height) - stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA, chara->status->z, chara->status->height)) * 2.0 <= mostHeight && 
			ceiling >= stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA - 1, chara->status->z, chara->status->height) * 2.0 + chara->status->height * 2.0){
				if (chara->status->movestate != 3 && chara->status->movestate != 4){
					chara->inpc->punchPush = 1;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 1;
					chara->inpc->kick = 1;
				}else{
					chara->inpc->punch = 1;
					chara->inpc->kick = 1;
				}
			}else{
				wallYOn = true;
			}
			if ((chara->status->movestate == 3 || chara->status->movestate == 4) && (chara->status->moveZ <= 1.0 || ceiling < chara->status->topographyZ + mostHeight + chara->status->height * 2.0)) chara->inpc->y = -1;
			else chara->inpc->y = 0;
		}else{
			chara->inpc->y = -1;
		}
		//危険床を飛び越える
		bool needleAll = true;
		double moveY = -(1.75 + chara->status->aStatus / 60.0) * 3.0;
		int areaYend = chara->status->areaYA - (int)(mostLength / 4.0) / 2;
		if (areaYend < 1) areaYend = 1;
		for (int i = chara->status->areaYA - 1;i >= areaYend;i--){
			thisFloor = stg->TopographyFloorNow(chara->status->areaXOA, i, chara->status->z, chara->status->height);
			if (thisFloor != 26 && thisFloor != 28 && thisFloor != 33 && thisFloor != 34) needleAll = false;
			if (i == chara->status->areaYA - 1 && (thisFloor == 26 || thisFloor == 28 || thisFloor == 33 || thisFloor == 34)) needleOn = true;
			if (thisFloor == 34 && chara->status->topographyFloor != 34 && (moveMode == 0 || moveMode == 7)){	//忌避床
				moveMode = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
				if (moveTime == 0) moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
				jumpMode = 0;
			}
		}
		for (int i = 0;i < stg->DeleteAreaY.size();i++){	//転落穴
			if (chara->status->areaYA - 1 == stg->DeleteAreaDepth[i] && chara->status->areaXOA >= stg->DeleteAreaX[i] && chara->status->areaXOA <= stg->DeleteAreaWidth[i]){
				needleOn = true;
				if (areaYend >= stg->DeleteAreaY[i]) needleAll = true;
			}
		}
		//地雷等回避
		double moveXL, moveXR;
		if (chara->status->moveX > 0.0){
			moveXL = 0.0;
			moveXR = chara->status->moveX;
		}else{
			moveXL = chara->status->moveX;
			moveXR = 0.0;
		}
		for (int i = 0;i < otherChara.size();i++){
			if (otherChara[i]->status->moveObject == 2 && chara->status->x + moveXL <= otherChara[i]->status->x + otherChara[i]->status->width * 2.0 && chara->status->x + moveXR + chara->status->width * 2.0 >= otherChara[i]->status->x){
				if (chara->status->y + moveY <= otherChara[i]->status->y && chara->status->y >= otherChara[i]->status->y - otherChara[i]->status->depth * 2.0){
					needleOn = true;
				}
				if (chara->status->y - (mostLength * 2.0 / 4.0) >= otherChara[i]->status->y - otherChara[i]->status->depth * 2.0 && chara->status->y + moveY <= otherChara[i]->status->y){
					needleAll = true;
				}
			}
		}
		if (needleAll && needleOn){
			wallYOn = true;
			needleOn = false;
			if (moveMode == 0){
				moveMode = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
				moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
			}
			if (chara->status->movestate == 3 || chara->status->movestate == 4) chara->inpc->y = 1;
			else chara->inpc->y = 0;
			forbidJump = true;
		}
		if (needleOn) jumpStart = true;
		
		if (jumpStart){
			if (chara->status->movestate != 3 && chara->status->movestate != 4){
				LandingFloat(chara->status->direc, mostDushJumpHeight, mostDushJumpLength);
				if (!dangerousAreaOn){
					chara->inpc->punchPush = 1;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 1;
					chara->inpc->kick = 1;
					cliffJumpOn = true;
					jumpMode = 3;
				}
			}else{
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}
		}else{
			if (chara->status->movestate == 3 || chara->status->movestate == 4){
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}
		}
	}
}



COMAction::ObstacleMoveX(
		int targetAreaX,	//第二目標のｘエリア
		int targetAreaY,	//第二目標のｙエリア
		double targetZ,		//第二目標のｚ座標
		byte direc,				//向き、0:左、1:右
		double mostHeight,
		double mostLength
	)
{
	//天井判定
	ceiling = 1024;
	for (int i = chara->status->areaXLA;i < chara->status->areaXRA;i++){
		if ((double)(stg->TopographyCeilingNow(i, chara->status->areaYA, chara->status->z, chara->status->height) * 2) < ceiling) ceiling = (double)(stg->TopographyCeilingNow(i, chara->status->areaYA, chara->status->z, chara->status->height) * 2);
	}
	double thisLength;
	bool backwall = false;	//後ろが段差
	int thisFloor;
	thisLength = mostLength + chara->status->widthdefault;
	//標的が右方向
	if (direc == 1){
		if (chara->status->areaXOA + (int)(mostLength / 16.0) >= stg->topographyWidth) thisLength = (stg->topographyWidth - chara->status->areaXOA - 1) * 16.0;
		if (chara->status->x + chara->status->widthdefault * 2 - 0.0001 <= (double)((targetAreaX - stg->outsideLeft) * 16) && chara->status->x + chara->status->widthdefault * 2 - 0.0001 + mostLength >= (double)((targetAreaX - stg->outsideLeft) * 16)) thisLength = (double)((targetAreaX - stg->outsideLeft) * 16) - chara->status->x - chara->status->widthdefault * 2;
		//登り段差
		for (int i = chara->status->areaXOA - 1;i < chara->status->areaXOA + (int)(thisLength / 16.0) + 1;i++){
			stg->RightLevel(i, chara->status->areaYA, chara->status->y, chara->status->z, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
			if (topographyZEL + topographyZELW != topographyZER + topographyZERW && i < chara->status->areaXOA) backwall = true;
			if (topographyZEL + topographyZELW < topographyZER + topographyZERW){
				if (topographyZER - topographyZEL <= mostHeight && ceiling >= topographyZER + chara->status->height * 2.0){
					if (!backwall && i <= chara->status->areaXOA + 1 && chara->status->movestate != 3 && chara->status->movestate != 4){
						backTime = 15 + (int)(rand() * 70 / (1.0 + RAND_MAX));
					}else if (i >= chara->status->areaXOA){
						jumpStart = true;
					}
					break;
				}else if (i >= chara->status->areaXOA && i <= chara->status->areaXOA + 2){
					wallXOn = true;
					break;
				}
			}
		}
		//相手が同高さ以上の場合、低い段差は飛び越える
		for (int i = chara->status->areaXOA;i < chara->status->areaXOA + 1;i++){
			stg->RightLevel(i, chara->status->areaYA, chara->status->y, chara->status->z, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
			if (topographyZEL + topographyZELW > topographyZER + topographyZERW && targetZ >= chara->status->z){
				jumpStart = true;
				wallXOn = false;
			}
		}
		//危険床を飛び越える
		int areaXRA;
		double moveX = (1.75 + chara->status->aStatus / 60.0) * 11.0;
		if (chara->status->movestate == 2) moveX *= 2.0;
		if (chara->status->x + moveX + chara->status->widthdefault * 2.0 - 0.0001 >= 0.0) areaXRA = (int)((chara->status->x + moveX + chara->status->widthdefault * 2.0 - 0.0001) / 16.0) + stg->outsideLeft;
		else areaXRA = (int)((chara->status->x + moveX + chara->status->widthdefault * 2.0 - 0.0001) / 16.0) + stg->outsideLeft - 1;
		bool needleOn = false;
		bool needleAll = true;
//		for (int i = chara->status->areaXRA;i <= areaXRA;i++){
//			thisFloor = stg->TopographyFloorNow(i, chara->status->areaYA, chara->status->z, chara->status->height);
//			if (thisFloor == 26 || thisFloor == 28 || thisFloor == 33) needleOn = true;
//		}
		for (int i = chara->status->areaXRA;i < chara->status->areaXRA + (int)(thisLength / 16.0) + 1;i++){
			thisFloor = stg->TopographyFloorNow(i, chara->status->areaYA, chara->status->z, chara->status->height);
			if (i > areaXRA && thisFloor != 26 && thisFloor != 28 && thisFloor != 33 && thisFloor != 34) needleAll = false;
			if (i <= chara->status->areaXRA + 1 && (thisFloor == 26 || thisFloor == 28 || thisFloor == 33 || thisFloor == 34)) needleOn = true;
			if (thisFloor == 34 && chara->status->topographyFloor != 34 && (moveMode == 0 || moveMode == 1)){	//忌避床
				moveMode = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
				if (moveTime == 0) moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
				jumpMode = 0;
			}
		}
		for (int i = 0;i < stg->DeleteAreaX.size();i++){	//転落穴
			if (chara->status->areaXRA + 1 == stg->DeleteAreaX[i] && chara->status->areaYA >= stg->DeleteAreaY[i] && chara->status->areaYA <= stg->DeleteAreaDepth[i]){
				needleOn = true;
				if (chara->status->areaXRA + (int)(thisLength / 16.0) + 1 <= stg->DeleteAreaWidth[i]) needleAll = true;
			}
		}
		//地雷等回避
//		moveX = 1.75 + chara->status->aStatus / 60.0;
//		if (chara->status->movestate == 2) moveX *= 2.0;
		double moveYB, moveYF;
		if (chara->status->moveY > 0.0){
			moveYB = 0.0;
			moveYF = chara->status->moveY;
		}else{
			moveYB = chara->status->moveY;
			moveYF = 0.0;
		}
		for (int i = 0;i < otherChara.size();i++){
			if (otherChara[i]->status->moveObject == 2 && chara->status->y + moveYB <= otherChara[i]->status->y && chara->status->y + moveYF >= otherChara[i]->status->y - otherChara[i]->status->depth * 2.0){
				if (chara->status->x <= otherChara[i]->status->x + otherChara[i]->status->width * 2.0 && chara->status->x + moveX + chara->status->width * 2.0 >= otherChara[i]->status->x){
					needleOn = true;
				}
				if (chara->status->x + moveX + chara->status->width * 2.0 >= otherChara[i]->status->x && chara->status->x + mostLength * 2.0 <= otherChara[i]->status->x + otherChara[i]->status->width * 2.0){
					needleAll = true;
				}
			}
		}
		if (needleAll && needleOn){
			if (movePattern == 0){
				backTime = 10 + (int)(rand() * 20 / (1.0 + RAND_MAX));
	//			wallXOn = true;
				movePattern = 1;	//走行
			}else{
				if (moveMode == 0){
					moveMode = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
					moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
				}
			}
			forbidJump = true;
			return 0;
		}
		if (needleOn) jumpStart = true;
		
		if (jumpStart){
			if (chara->status->movestate != 3 && chara->status->movestate != 4){
				LandingFloat(chara->status->direc, mostDushJumpHeight, mostDushJumpLength);
				if (!dangerousAreaOn){
					chara->inpc->punchPush = 1;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 1;
					chara->inpc->kick = 1;
					cliffJumpOn = true;
				}
			}else{
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}
		}else{
			if (chara->status->movestate == 3 || chara->status->movestate == 4){
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
				wallXOn = false;
			}
		}
		chara->inpc->x = 1;
	//標的が左方向
	}else if (direc == 0){
		if (chara->status->areaXOA - (int)(mostLength / 16.0) < 0) thisLength = chara->status->areaXOA * 16.0;
		if (chara->status->x >= (double)((targetAreaX - stg->outsideLeft) * 16) && chara->status->x - mostLength <= (double)((targetAreaX - stg->outsideLeft) * 16)) thisLength = chara->status->x - (double)((targetAreaX - stg->outsideLeft) * 16);
		//登り段差
		for (int i = chara->status->areaXOA + 1;i > chara->status->areaXOA - (int)(thisLength / 16.0) - 1;i--){
			stg->LeftLevel(i, chara->status->areaYA, chara->status->y, chara->status->z, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
			if (topographyZEL + topographyZELW != topographyZER + topographyZERW && i > chara->status->areaXOA) backwall = true;
			if (topographyZEL + topographyZELW > topographyZER + topographyZERW){
				if (topographyZEL - topographyZER <= mostHeight && ceiling >= topographyZEL + chara->status->height * 2.0){
					if (!backwall && i >= chara->status->areaXOA - 1 && chara->status->movestate != 3 && chara->status->movestate != 4){
						backTime = -15 - (int)(rand() * 70 / (1.0 + RAND_MAX));
					}else if (i <= chara->status->areaXOA){
						jumpStart = true;
					}
					break;
				}else if (i <= chara->status->areaXOA && i >= chara->status->areaXOA - 2){
					wallXOn = true;
					break;
				}
			}
		}
		//相手が同高さ以上の場合、低い段差は飛び越える
		for (int i = chara->status->areaXOA;i > chara->status->areaXOA - 1;i--){
			stg->LeftLevel(i, chara->status->areaYA, chara->status->y, chara->status->z, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
			if (topographyZEL + topographyZELW < topographyZER + topographyZERW && targetZ >= chara->status->z){
				jumpStart = true;
				wallXOn = false;
			}
		}
		//危険床を飛び越える
		int areaXLA;
		double moveX = -(1.75 + chara->status->aStatus / 60.0) * 11.0;
		if (chara->status->movestate == 2) moveX *= 2.0;
		if (chara->status->x + moveX >= 0.0) areaXLA = (int)((chara->status->x + moveX) / 16) + stg->outsideLeft;
		else areaXLA = (int)((chara->status->x + moveX) / 16.0) + stg->outsideLeft - 1;
		bool needleOn = false;
		bool needleAll = true;
//		for (int i = chara->status->areaXLA;i >= areaXLA;i--){
//			thisFloor = stg->TopographyFloorNow(i, chara->status->areaYA, chara->status->z, chara->status->height);
//			if (thisFloor == 26 || thisFloor == 28 || thisFloor == 33) needleOn = true;
//		}
		for (int i = chara->status->areaXLA;i > chara->status->areaXLA - (int)(thisLength / 16.0) - 1;i--){
			thisFloor = stg->TopographyFloorNow(i, chara->status->areaYA, chara->status->z, chara->status->height);
			if (i < areaXLA && thisFloor != 26 && thisFloor != 28 && thisFloor != 33 && thisFloor != 34) needleAll = false;
			if (i >= chara->status->areaXLA - 1 && (thisFloor == 26 || thisFloor == 28 || thisFloor == 33 || thisFloor == 34)) needleOn = true;
			if (thisFloor == 34 && chara->status->topographyFloor != 34 && (moveMode == 0 || moveMode == 5)){	//忌避床
				moveMode = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
				if (moveTime == 0) moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
				jumpMode = 0;
			}
		}
		for (int i = 0;i < stg->DeleteAreaX.size();i++){	//転落穴
			if (chara->status->areaXLA - 1 == stg->DeleteAreaWidth[i] && chara->status->areaYA >= stg->DeleteAreaY[i] && chara->status->areaYA <= stg->DeleteAreaDepth[i]){
				needleOn = true;
				if (chara->status->areaXLA - (int)(thisLength / 16.0) - 1 >= stg->DeleteAreaX[i]) needleAll = true;
			}
		}
		//地雷等回避
//		moveX = -(1.75 + chara->status->aStatus / 60.0);
//		if (chara->status->movestate == 2) moveX *= 2.0;
		double moveYB, moveYF;
		if (chara->status->moveY > 0.0){
			moveYB = 0.0;
			moveYF = chara->status->moveY;
		}else{
			moveYB = chara->status->moveY;
			moveYF = 0.0;
		}
		for (int i = 0;i < otherChara.size();i++){
			if (otherChara[i]->status->moveObject == 2 && chara->status->y + moveYB <= otherChara[i]->status->y && chara->status->y + moveYF >= otherChara[i]->status->y - otherChara[i]->status->depth * 2.0){
				if (chara->status->x + moveX <= otherChara[i]->status->x + otherChara[i]->status->width * 2.0 && chara->status->x + chara->status->width * 2.0 >= otherChara[i]->status->x){
					needleOn = true;
				}
				if (chara->status->x - mostLength * 2.0 + chara->status->width * 2.0 >= otherChara[i]->status->x && chara->status->x + moveX <= otherChara[i]->status->x + otherChara[i]->status->width * 2.0){
					needleAll = true;
				}
			}
		}
		if (needleAll && needleOn){
			if (movePattern == 0){
				backTime = -10 - (int)(rand() * 20 / (1.0 + RAND_MAX));
	//			wallXOn = true;
				movePattern = 1;	//走行
			}else{
				if (moveMode == 0){
					moveMode = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
					moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
				}
			}
			forbidJump = true;
			return 0;
		}
		if (needleOn) jumpStart = true;
		
		if (jumpStart){
			if (chara->status->movestate != 3 && chara->status->movestate != 4){
				LandingFloat(chara->status->direc, mostDushJumpHeight, mostDushJumpLength);
				if (!dangerousAreaOn){
					chara->inpc->punchPush = 1;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 1;
					chara->inpc->kick = 1;
					cliffJumpOn = true;
				}
			}else{
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}
		}else{
			if (chara->status->movestate == 3 || chara->status->movestate == 4){
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
				wallXOn = false;
			}
		}
		chara->inpc->x = -1;
	}else{
		chara->inpc->x = 0;
	}
}


COMAction::ObstacleMoveY(
		int targetAreaX,	//第二目標のｘエリア
		int targetAreaY,	//第二目標のｙエリア
		double targetZ,		//第二目標のｚ座標
		byte direc,				//向き、0:左、1:右
		double mostHeight,
		double mostLength
	)
{
	wallYOn = false;
	//天井判定
	ceiling = 1024;
	for (int i = chara->status->areaXLA;i < chara->status->areaXRA;i++){
		if ((double)(stg->TopographyCeilingNow(i, chara->status->areaYA, chara->status->z, chara->status->height) * 2) < ceiling) ceiling = (double)(stg->TopographyCeilingNow(i, chara->status->areaYA, chara->status->z, chara->status->height) * 2);
	}
	bool differenceOn = false;
	int thisFloor;
	bool needleOn = false;
	//下方向
	if (direc == 1){
		stg->FrontLevel(chara->status->areaXOA, chara->status->areaYA, chara->status->x, chara->status->z, chara->status->widthdefault, chara->status->height, targetZ, topographyZEB, topographyZEF);
		if (topographyZEF > topographyZEB){
			differenceOn = true;
		}else{
			for (int i = chara->status->areaXLA;i < chara->status->areaXRA;i++){
				stg->RightLevel(i, chara->status->areaYA + 1, chara->status->y, chara->status->z, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
				if ((topographyZEL + topographyZELW > topographyZER + topographyZERW && topographyZEL + topographyZELW > chara->status->topographyZ + chara->status->topographyZW) || 
				(topographyZEL + topographyZELW < topographyZER + topographyZERW && topographyZER + topographyZERW > chara->status->topographyZ + chara->status->topographyZW)){
					differenceOn = true;
				}
			}
		}
		if (differenceOn){
			if ((stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA + 1, chara->status->z, chara->status->height) - stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA, chara->status->z, chara->status->height)) * 2.0 <= mostHeight && 
			(stg->TopographyHeightNow(chara->status->areaXLA, chara->status->areaYA + 1, chara->status->z, chara->status->height) - stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA, chara->status->z, chara->status->height)) * 2.0 <= mostHeight && 
			(stg->TopographyHeightNow(chara->status->areaXRA, chara->status->areaYA + 1, chara->status->z, chara->status->height) - stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA, chara->status->z, chara->status->height)) * 2.0 <= mostHeight && 
			ceiling >= stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA + 1, chara->status->z, chara->status->height) * 2.0 + chara->status->height * 2.0){
				if (chara->status->movestate != 3 && chara->status->movestate != 4){
					chara->inpc->punchPush = 1;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 1;
					chara->inpc->kick = 1;
				}else{
					chara->inpc->punch = 1;
					chara->inpc->kick = 1;
				}
			}else{
				wallYOn = true;
			}
			if ((chara->status->movestate == 3 || chara->status->movestate == 4) && (chara->status->moveZ <= 1.0 || ceiling < chara->status->topographyZ + mostHeight + chara->status->height * 2.0)) chara->inpc->y = 1;
			else chara->inpc->y = 0;
		}else{
			chara->inpc->y = 1;
		}
		//危険床を飛び越える
		bool needleAll = true;
		double moveY = (1.75 + chara->status->aStatus / 60.0) * 3.0;
		int areaYend = chara->status->areaYA + (int)(mostLength / 4.0) / 2;
		if (areaYend >= stg->topographyDepth - 1) areaYend = stg->topographyDepth - 1;
		for (int i = chara->status->areaYA + 1;i <= areaYend;i++){
			thisFloor = stg->TopographyFloorNow(chara->status->areaXOA, i, chara->status->z, chara->status->height);
			if (thisFloor != 26 && thisFloor != 28 && thisFloor != 33 && thisFloor != 34) needleAll = false;
			if (i == chara->status->areaYA + 1 && (thisFloor == 26 || thisFloor == 28 || thisFloor == 33 || thisFloor == 34)) needleOn = true;
			if (thisFloor == 34 && chara->status->topographyFloor != 34 && (moveMode == 0 || moveMode == 3)){	//忌避床
				moveMode = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
				if (moveTime == 0) moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
				jumpMode = 0;
			}
		}
		for (int i = 0;i < stg->DeleteAreaY.size();i++){	//転落穴
			if (chara->status->areaYA + 1 == stg->DeleteAreaY[i] && chara->status->areaXOA >= stg->DeleteAreaX[i] && chara->status->areaXOA <= stg->DeleteAreaWidth[i]){
				needleOn = true;
				if (areaYend <= stg->DeleteAreaDepth[i]) needleAll = true;
			}
		}
		//地雷等回避
		double moveXL, moveXR;
		if (chara->status->moveX > 0.0){
			moveXL = 0.0;
			moveXR = chara->status->moveX;
		}else{
			moveXL = chara->status->moveX;
			moveXR = 0.0;
		}
		for (int i = 0;i < otherChara.size();i++){
			if (otherChara[i]->status->moveObject == 2 && chara->status->x + moveXL <= otherChara[i]->status->x + otherChara[i]->status->width * 2.0 && chara->status->x + moveXR + chara->status->width * 2.0 >= otherChara[i]->status->x){
				if (chara->status->y <= otherChara[i]->status->y && chara->status->y + moveY >= otherChara[i]->status->y - otherChara[i]->status->depth * 2.0){
					needleOn = true;
				}
				if (chara->status->y + moveY >= otherChara[i]->status->y - otherChara[i]->status->depth * 2.0 && chara->status->y + (mostLength / 4.0) <= otherChara[i]->status->y){
					needleAll = true;
				}
			}
		}
		if (needleAll && needleOn){
			wallYOn = true;
			needleOn = false;
			if (moveMode == 0){
				moveMode = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
				moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
			}
			if (chara->status->movestate == 3 || chara->status->movestate == 4) chara->inpc->y = -1;
			else chara->inpc->y = 0;
			forbidJump = true;
		}
		if (needleOn) jumpStart = true;
		
		if (jumpStart){
			if (chara->status->movestate != 3 && chara->status->movestate != 4){
				LandingFloat(chara->status->direc, mostDushJumpHeight, mostDushJumpLength);
				if (!dangerousAreaOn){
					chara->inpc->punchPush = 1;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 1;
					chara->inpc->kick = 1;
					cliffJumpOn = true;
					jumpMode = 3;
				}
			}else{
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}
		}else{
			if (chara->status->movestate == 3 || chara->status->movestate == 4){
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}
		}
	//上方向
	}else if (direc == 0){
		stg->BackLevel(chara->status->areaXOA, chara->status->areaYA, chara->status->x, chara->status->z, chara->status->widthdefault, chara->status->height, targetZ, topographyZEB, topographyZEF);
		if (topographyZEB > topographyZEF){
			differenceOn = true;
		}else{
			for (int i = chara->status->areaXLA;i < chara->status->areaXRA;i++){
				stg->RightLevel(i, chara->status->areaYA - 1, chara->status->y, chara->status->z, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
				if ((topographyZEL + topographyZELW > topographyZER + topographyZERW && topographyZEL + topographyZELW > chara->status->topographyZ + chara->status->topographyZW) || 
				(topographyZEL + topographyZELW < topographyZER + topographyZERW && topographyZER + topographyZERW > chara->status->topographyZ + chara->status->topographyZW)){
					differenceOn = true;
				}
			}
		}
		//段差でジャンプ
		if (differenceOn){
			if ((stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA - 1, chara->status->z, chara->status->height) - stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA, chara->status->z, chara->status->height)) * 2.0 <= mostHeight && 
			(stg->TopographyHeightNow(chara->status->areaXLA, chara->status->areaYA - 1, chara->status->z, chara->status->height) - stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA, chara->status->z, chara->status->height)) * 2.0 <= mostHeight && 
			(stg->TopographyHeightNow(chara->status->areaXRA, chara->status->areaYA - 1, chara->status->z, chara->status->height) - stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA, chara->status->z, chara->status->height)) * 2.0 <= mostHeight && 
			ceiling >= stg->TopographyHeightNow(chara->status->areaXOA, chara->status->areaYA - 1, chara->status->z, chara->status->height) * 2.0 + chara->status->height * 2.0){
				if (chara->status->movestate != 3 && chara->status->movestate != 4){
					chara->inpc->punchPush = 1;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 1;
					chara->inpc->kick = 1;
				}else{
					chara->inpc->punch = 1;
					chara->inpc->kick = 1;
				}
			}else{
				wallYOn = true;
			}
			if ((chara->status->movestate == 3 || chara->status->movestate == 4) && (chara->status->moveZ <= 1.0 || ceiling < chara->status->topographyZ + mostHeight + chara->status->height * 2.0)) chara->inpc->y = -1;
			else chara->inpc->y = 0;
		}else{
			chara->inpc->y = -1;
		}
		//危険床を飛び越える
		bool needleAll = true;
		double moveY = -(1.75 + chara->status->aStatus / 60.0) * 3.0;
		int areaYend = chara->status->areaYA - (int)(mostLength / 4.0) / 2;
		if (areaYend < 1) areaYend = 1;
		for (int i = chara->status->areaYA - 1;i >= areaYend;i--){
			thisFloor = stg->TopographyFloorNow(chara->status->areaXOA, i, chara->status->z, chara->status->height);
			if (thisFloor != 26 && thisFloor != 28 && thisFloor != 33 && thisFloor != 34) needleAll = false;
			if (i == chara->status->areaYA - 1 && (thisFloor == 26 || thisFloor == 28 || thisFloor == 33 || thisFloor == 34)) needleOn = true;
			if (thisFloor == 34 && chara->status->topographyFloor != 34 && (moveMode == 0 || moveMode == 7)){	//忌避床
				moveMode = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
				if (moveTime == 0) moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
				jumpMode = 0;
			}
		}
		for (int i = 0;i < stg->DeleteAreaY.size();i++){	//転落穴
			if (chara->status->areaYA - 1 == stg->DeleteAreaDepth[i] && chara->status->areaXOA >= stg->DeleteAreaX[i] && chara->status->areaXOA <= stg->DeleteAreaWidth[i]){
				needleOn = true;
				if (areaYend >= stg->DeleteAreaY[i]) needleAll = true;
			}
		}
		//地雷等回避
		double moveXL, moveXR;
		if (chara->status->moveX > 0.0){
			moveXL = 0.0;
			moveXR = chara->status->moveX;
		}else{
			moveXL = chara->status->moveX;
			moveXR = 0.0;
		}
		for (int i = 0;i < otherChara.size();i++){
			if (otherChara[i]->status->moveObject == 2 && chara->status->x + moveXL <= otherChara[i]->status->x + otherChara[i]->status->width * 2.0 && chara->status->x + moveXR + chara->status->width * 2.0 >= otherChara[i]->status->x){
				if (chara->status->y + moveY <= otherChara[i]->status->y && chara->status->y >= otherChara[i]->status->y - otherChara[i]->status->depth * 2.0){
					needleOn = true;
				}
				if (chara->status->y - (mostLength / 4.0) >= otherChara[i]->status->y - otherChara[i]->status->depth * 2.0 && chara->status->y + moveY <= otherChara[i]->status->y){
					needleAll = true;
				}
			}
		}
		if (needleAll && needleOn){
			wallYOn = true;
			needleOn = false;
			if (moveMode == 0){
				moveMode = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 1;
				moveTime = (int)(rand() * 60 / (1.0 + RAND_MAX));
			}
			if (chara->status->movestate == 3 || chara->status->movestate == 4) chara->inpc->y = 1;
			else chara->inpc->y = 0;
			forbidJump = true;
		}
		if (needleOn) jumpStart = true;
		
		if (jumpStart){
			if (chara->status->movestate != 3 && chara->status->movestate != 4){
				LandingFloat(chara->status->direc, mostDushJumpHeight, mostDushJumpLength);
				if (!dangerousAreaOn){
					chara->inpc->punchPush = 1;
					chara->inpc->kickPush = 1;
					chara->inpc->punch = 1;
					chara->inpc->kick = 1;
					cliffJumpOn = true;
					jumpMode = 3;
				}
			}else{
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}
		}else{
			if (chara->status->movestate == 3 || chara->status->movestate == 4){
				chara->inpc->punch = 1;
				chara->inpc->kick = 1;
			}
		}
	}
}


void COMAction::AreachangeReset(		//エリアチェンジの再配置時等に状態をリセットする
		Stage *stg
	)
{
	otherChara.clear();
	targetChara = NULL;
	weaponChara = NULL;
	this->stg = stg;
	closeRangeOn = false;
	nearRangeOn = false;
	middleRangeOn = false;
	farRangeOn = false;
	jumpRangeOn = false;
	activeTime = 0;
	attackTime = 0;
	movePattern = 0;
	actionPattern = 0;
	jumpStart = false;
	wallXTime = 0;
	wallTime = 0;
	takeCount = 0;
	speakCount = 0;
	comOn = false;
	if (spchas){
		delete spchas;
		spchas = NULL;
	}
	tactics = 0;			//戦術
	tacticsTime = 0;		//戦術時間
	tacticsEndCall = false;
	jumpMode = 0;		//ジャンプパターン
	jumpModeOn = false;
	jumpTime = 0;
	moveMode = 0;		//移動パターン
	moveModeOn = false;
	moveTime = 0;
	GuardType = 0;
	attackSucceed = false;
	backY = 0;
	emotion = 0;
	bringWeapon = 0;
	favoriteWeapon = 0;
	emotionTime = 0;
	targetTime = 0;
	secondTargetOn = false;
	searchTime = 0;
}

void COMAction::MoveStop(		//危険エリアへの進入を阻止する
	)
{
	recklesschange = false;
	if (chara->status->movestate != 4 && 
	(chara->status->hitType == 0 || (chara->status->hitType != 0 && chara->status->z - chara->status->topographyZ - chara->status->floatZ == 0.0))){
		int areaXL, areaXC, areaXR;
		int areaY;
		if (chara->status->x + chara->status->moveX >= 0) areaXL = (int)((chara->status->x + chara->status->moveX) / 16) + stg->outsideLeft;
		else areaXL = (int)((chara->status->x + chara->status->moveX) / 16) + stg->outsideLeft - 1;
		if (chara->status->x + chara->status->moveX + chara->status->widthdefault >= 0) areaXC = (int)((chara->status->x + chara->status->moveX + chara->status->widthdefault) / 16) + stg->outsideLeft;
		else areaXC = (int)((chara->status->x + chara->status->moveX + chara->status->widthdefault) / 16) + stg->outsideLeft - 1;
		if (chara->status->x + chara->status->moveX + chara->status->widthdefault * 2 >= 0) areaXR = (int)((chara->status->x + chara->status->moveX + chara->status->widthdefault * 2) / 16) + stg->outsideLeft;
		else areaXR = (int)((chara->status->x + chara->status->moveX + chara->status->widthdefault * 2) / 16) + stg->outsideLeft - 1;
		if (stg->topographyDepth * 4.0 - 0.0 >= 406.0 - chara->status->y - chara->status->moveY) areaY = stg->topographyDepth - (int)((406.0 - chara->status->y - chara->status->moveY) / 4.0) - 1;
		else areaY = -1;
		for (int i = 0;i < stg->DeleteAreaX.size();i++){
			if (areaXC >= stg->DeleteAreaX[i] && areaXC <= stg->DeleteAreaWidth[i]
			 && areaY >= stg->DeleteAreaY[i] && areaY <= stg->DeleteAreaDepth[i]
			 && chara->status->z + chara->status->moveZ >= stg->DeleteAreaZ[i] * 2.0){
				if (chara->status->areaXCA < stg->DeleteAreaX[i] || chara->status->areaXCA > stg->DeleteAreaWidth[i]){
					chara->status->moveX = 0.0;
					tacticsTime /= 2;
					recklesschange = true;
				}else if (((chara->status->areaXLA < stg->DeleteAreaX[i] && chara->status->moveX > 0.0) || (chara->status->areaXRA > stg->DeleteAreaWidth[i] && chara->status->moveX < 0.0)) && 
				chara->status->areaYA >= stg->DeleteAreaY[i] && chara->status->areaYA <= stg->DeleteAreaDepth[i]){
					chara->status->moveX = 0.0;
					tacticsTime /= 2;
					recklesschange = true;
				}
				if (chara->status->areaYA < stg->DeleteAreaY[i] || chara->status->areaYA > stg->DeleteAreaDepth[i]){
					chara->status->moveY = 0.0;
					tacticsTime /= 2;
				}
			}
		}
		if (stg->TopographyFloorNow(areaXC, areaY, chara->status->z + chara->status->moveZ, chara->status->height) == 22){
			bool moveXOn = false;
			if (stg->TopographyFloorNow(chara->status->areaXCA, areaY, chara->status->z + chara->status->moveZ, chara->status->height) != 22){
				chara->status->moveX = 0.0;
				tacticsTime /= 2;
				recklesschange = true;
			}else{
				moveXOn = true;
			}
			bool moveYOn = false;
			if (stg->TopographyFloorNow(areaXC, chara->status->areaYA, chara->status->z + chara->status->moveZ, chara->status->height) != 22){
				chara->status->moveY = 0.0;
				tacticsTime /= 2;
			}else{
				moveYOn = true;
			}
			if (stg->TopographyFloorNow(chara->status->areaXCA, chara->status->areaYA, chara->status->z + chara->status->moveZ, chara->status->height) != 22 && moveXOn && moveYOn){
				chara->status->moveX = 0.0;
				chara->status->moveY = 0.0;
				tacticsTime /= 2;
				recklesschange = true;
			}
		}
	}
}

void COMAction::LandingFloat(		//ダッシュジャンプ着地点床情報
		byte direc,				//向き、0:左、1:右
		double mostHeight,
		double mostLength
	)
{
	dangerousAreaOn = false;
	double x;
	double y;
	double moveX;
	double moveY;
	if (direc == 1){
		x = chara->status->x + mostLength;
		moveX = (1.75 + chara->status->aStatus / 60.0) * 2.0;
	}else{
		x = chara->status->x - mostLength;
		moveX = -(1.75 + chara->status->aStatus / 60.0) * 2.0;
	}
	if (chara->inpc->y > 0){
		y = chara->status->y + mostLength / 4.0;
		moveY = (1.75 + chara->status->aStatus / 60.0) * 0.5;
	}else if (chara->inpc->y < 0){
		y = chara->status->y - mostLength / 4.0;
		moveY = (1.75 + chara->status->aStatus / 60.0) * 0.5;
	}else{
		y = chara->status->y;
		moveY = 0.0;
	}
	double z = chara->status->z + mostHeight;
	double moveZ = 0.0;
	int areaXL, areaXC, areaXR, areaY, areaXO;		//座標を配列の添え字に変換
	if (x >= 0.0) areaXL = (int)(x / 16) + stg->outsideLeft;
	else areaXL = (int)(x / 16.0) + stg->outsideLeft - 1;
	if (x + chara->status->widthdefault >= 0.0) areaXC = (int)((x + chara->status->widthdefault) / 16.0) + stg->outsideLeft;
	else areaXC = (int)((x + chara->status->widthdefault) / 16.0) + stg->outsideLeft - 1;
	if (x + chara->status->widthdefault * 2.0 >= 0.0) areaXR = (int)((x + chara->status->widthdefault * 2.0) / 16.0) + stg->outsideLeft;
	else areaXR = (int)((x + chara->status->widthdefault * 2.0) / 16.0) + stg->outsideLeft - 1;
	if (stg->topographyDepth * 4.0 - 0.0 >= 406.0 - y) areaY = stg->topographyDepth - (int)((406.0 - y) / 4.0) - 1;
	else areaY = -1;
	double topographyZ = (double)(stg->TopographyHeightNow(areaXC, areaY, z, chara->status->height) * 2);
	
	//着地点取得
	while (z > topographyZ){
		moveZ -= chara->status->gravAcc;
		x += moveX;
		y += moveY;
		z += moveZ;
		if (x >= 0.0) areaXL = (int)(x / 16) + stg->outsideLeft;
		else areaXL = (int)(x / 16.0) + stg->outsideLeft - 1;
		if (x + chara->status->widthdefault >= 0.0) areaXC = (int)((x + chara->status->widthdefault) / 16.0) + stg->outsideLeft;
		else areaXC = (int)((x + chara->status->widthdefault) / 16.0) + stg->outsideLeft - 1;
		if (x + chara->status->widthdefault * 2.0 >= 0.0) areaXR = (int)((x + chara->status->widthdefault * 2.0) / 16.0) + stg->outsideLeft;
		else areaXR = (int)((x + chara->status->widthdefault * 2.0) / 16.0) + stg->outsideLeft - 1;
		if (stg->topographyDepth * 4.0 - 0.0 >= 406.0 - y) areaY = stg->topographyDepth - (int)((406.0 - y) / 4.0) - 1;
		else areaY = -1;
		if (areaXL < 0) areaXL = 0;
		else if (areaXL >= stg->topographyWidth) areaXL = stg->topographyWidth - 1;
		if (areaXC < 0) areaXC = 0;
		else if (areaXC >= stg->topographyWidth) areaXC = stg->topographyWidth - 1;
		if (areaXR < 0) areaXR = 0;
		else if (areaXR >= stg->topographyWidth) areaXR = stg->topographyWidth - 1;
		if (areaY < 1) areaY = 1;
		else if (areaY >= stg->topographyDepth - 1) areaY = stg->topographyDepth - 2;
		topographyZ = (double)(stg->TopographyHeightNow(areaXC, areaY, z, chara->status->height) * 2);
		if (topographyZ > chara->status->topographyZ + mostHeight){
			x -= moveX;
			y -= moveY;
			z -= moveZ;
			if (x >= 0.0) areaXL = (int)(x / 16) + stg->outsideLeft;
			else areaXL = (int)(x / 16.0) + stg->outsideLeft - 1;
			if (x + chara->status->widthdefault >= 0.0) areaXC = (int)((x + chara->status->widthdefault) / 16.0) + stg->outsideLeft;
			else areaXC = (int)((x + chara->status->widthdefault) / 16.0) + stg->outsideLeft - 1;
			if (x + chara->status->widthdefault * 2.0 >= 0.0) areaXR = (int)((x + chara->status->widthdefault * 2.0) / 16.0) + stg->outsideLeft;
			else areaXR = (int)((x + chara->status->widthdefault * 2.0) / 16.0) + stg->outsideLeft - 1;
			if (stg->topographyDepth * 4.0 - 0.0 >= 406.0 - y) areaY = stg->topographyDepth - (int)((406.0 - y) / 4.0) - 1;
			else areaY = -1;
			break;
		}
	}
	int TopographyFloor = stg->TopographyFloorNow(areaXC, areaY, z, chara->status->height);
	if (TopographyFloor == 22 || TopographyFloor == 26 || TopographyFloor == 33) dangerousAreaOn = true;
	for (int i = 0;i < stg->DeleteAreaX.size();i++){
		if (areaXC >= stg->DeleteAreaX[i] && areaXC <= stg->DeleteAreaWidth[i]
		 && areaY >= stg->DeleteAreaY[i] && areaY <= stg->DeleteAreaDepth[i]
		 && z <= stg->DeleteAreaHeight[i] * 2.0){
			dangerousAreaOn = true;
		}
	}
}

//最短距離進行可能か
bool COMAction::MostShort(
		double targetX,
		double targetY,
		double targetZ,
		double targetWidth,
		double targetHeight,
		double mostHeight,
		double mostLength
	)
{
	DWORD beforeTime = timeGetTime();
	ceilingTimeGetTime = 0;
	wallTimeGetTime = 0;
	int loopNumX = 0;
	int loopNumY = 0;
	int loopNumA = 0;

	int targetAreaX;
	int targetAreaY;
	double targetTopographyZ;
	if (targetX + targetWidth >= 0.0) targetAreaX = (int)((targetX + targetWidth) / 16) + stg->outsideLeft;
	else targetAreaX = (int)((targetX + targetWidth) / 16.0) + stg->outsideLeft - 1;
	if (stg->topographyDepth * 4.0 - 0.0 >= 406.0 - targetY) targetAreaY = stg->topographyDepth - (int)((406.0 - targetY) / 4.0) - 1;
	else targetAreaY = -1;
	targetTopographyZ = (double)(stg->TopographyHeightNow(targetAreaX, targetAreaY, targetZ, targetHeight) * 2);
	secondTargetOn = false;
	secondTargetAreaX = targetAreaX;
	secondTargetAreaY = targetAreaY;
	secondTargetZ = targetZ;
	int areaXnum = 0;
	int areaYnum = 0;
	int thisAreaX = -1;
	int thisAreaY = -1;
	if (targetAreaX >= chara->status->areaXOA) secondTargetXdirec = 1;
	else secondTargetXdirec = 0;
	if (targetAreaY >= chara->status->areaYA) secondTargetYdirec = 1;
	else secondTargetYdirec = 0;
	XdirecAreaX.clear();	//ｘ方向ｘエリア
	XdirecAreaY.clear();	//ｘ方向ｙエリア
	YdirecAreaX.clear();	//ｙ方向ｘエリア
	YdirecAreaY.clear();	//ｙ方向ｙエリア
	
	nowwallsearch = true;	//重いので同時には処理しない
	mostHeight -= 2.0;		//段差の余裕を持たせる
	
	//登り段差
				
	bool levelOn = false;
	int TY, TX;
	short farEconomizeX = 0;
	short farEconomizeY = 0;
	short farRateX = 0;
	short farRateY = 0;
	short economizeNum = (short)(rand() * 8 / (1.0 + RAND_MAX)) + 8;
	if (abs(targetAreaX - chara->status->areaXOA) > economizeNum) farRateX = (abs(targetAreaX - chara->status->areaXOA) / economizeNum) - 1;
	if (abs(targetAreaY - chara->status->areaYA) > economizeNum) farRateY = (abs(targetAreaY - chara->status->areaYA) / economizeNum) - 1;
	
//	bool XdivideY;	//ｘをｙで割るか
//	int vectorMove;		//ベクトル移動量
//	TX = abs(targetAreaX - chara->status->areaXOA) + 1;
//	TY = abs(targetAreaY - chara->status->areaYA) + 1;
//	if (TX >= TY){
//		XdivideY = true;
//		vectorMove = (TX / TY) + 1;
//	}else{
//		XdivideY = false;
//		vectorMove = (TY / TX) + 1;
//	}
//	int searchAreaX = chara->status->areaXOA;
//	int searchAreaY = chara->status->areaYA;
	
	
	//天井調査
	if (CeilingSearch(targetX, targetY, targetZ, targetWidth, targetHeight, mostHeight, mostLength)){
	//標的が右方向
	}else if (targetAreaX >= chara->status->areaXOA){
		TX = targetAreaX;
		secondTargetXdirec = 1;
		//標的が手前方向
		if (targetAreaY >= chara->status->areaYA){
			TY = targetAreaY;
			secondTargetYdirec = 1;
			farEconomizeY = 0;
			for (int h = chara->status->areaYA;h <= TY;h += 1 + farEconomizeY){
				levelOn = false;
				farEconomizeX = 0;
				for (int i = chara->status->areaXOA;i < TX;i += 1 + farEconomizeX){
					loopNumX++;
					ceiling = (double)(stg->TopographyCeilingNow(i, h, chara->status->z, chara->status->height) * 2);
					if (ceiling < targetZ + chara->status->height * 2.0 || targetZ < chara->status->z) stg->Right2Level(i, h, chara->status->y + (h - chara->status->areaYA) * 4.0, chara->status->z, chara->status->height, chara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW, farEconomizeX + 1);
					else stg->Right2Level(i, h, chara->status->y + (h - chara->status->areaYA) * 4.0, chara->status->z, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW, farEconomizeX + 1);
					if (ceiling < topographyZER + chara->status->height * 2.0 || topographyZER - topographyZEL > mostHeight){
						levelOn = true;
						secondTargetOn = true;
						if (thisAreaX == -1){
							thisAreaX = i;
							thisAreaY = h;
						}
						XdirecAreaX.push_back(i + 1);
						XdirecAreaY.push_back(h);
						break;
					}
					if (i - chara->status->areaXOA == economizeNum) farEconomizeX = farRateX;
					if (i + 1 + farEconomizeX >= TX){
						farEconomizeX = TX - i - 2;
						if (farEconomizeX < 0) farEconomizeX = 0;
					}
				}
				if (!levelOn){
					areaYnum++;
					secondTargetAreaY = h;
				}
				if (h - chara->status->areaYA == economizeNum) farEconomizeY = farRateY;
				if (h + 1 + farEconomizeY > TY){
					farEconomizeY = TY - h - 1;
					if (farEconomizeY < 0) farEconomizeY = 0;
				}
			}
			if (areaYnum == 0){	//全部壁
				WallSearch(0, thisAreaX, thisAreaY, chara->status->x + (thisAreaX - chara->status->areaXOA) * 16.0, chara->status->y + (thisAreaY - chara->status->areaYA) * 4.0, chara->status->z, targetX, targetY, targetZ, targetWidth, targetHeight, mostHeight, mostLength);
			}else{
				thisAreaX = -1;
				thisAreaY = -1;
				farEconomizeX = 0;
				for (int i = chara->status->areaXOA;i <= TX;i += 1 + farEconomizeX){
					levelOn = false;
					farEconomizeY = 0;
					for (int h = chara->status->areaYA;h < TY;h += 1 + farEconomizeY){
						loopNumY++;
						ceiling = (double)(stg->TopographyCeilingNow(i, h, chara->status->z, chara->status->height) * 2);
						if (ceiling < targetZ + chara->status->height * 2.0 || targetZ < chara->status->z) stg->Front2Level(i, h, chara->status->x + (i - chara->status->areaXOA) * 16.0, chara->status->z, chara->status->widthdefault, chara->status->height, chara->status->z, topographyZEB, topographyZEF, farEconomizeY + 1);
						else stg->Front2Level(i, h, chara->status->x + (i - chara->status->areaXOA) * 16.0, chara->status->z, chara->status->widthdefault, chara->status->height, targetZ, topographyZEB, topographyZEF, farEconomizeY + 1);
						if (ceiling < topographyZEF + chara->status->height * 2.0 || topographyZEF - topographyZEB > mostHeight){
							levelOn = true;
							secondTargetOn = true;
							if (thisAreaX == -1){
								thisAreaX = i;
								thisAreaY = h;
							}
							YdirecAreaX.push_back(i);
							YdirecAreaY.push_back(h + 1);
							break;
						}
						if (h - chara->status->areaYA == economizeNum) farEconomizeY = farRateY;
						if (h + 1 + farEconomizeY >= TY){
							farEconomizeY = TY - h - 2;
							if (farEconomizeY < 0) farEconomizeY = 0;
						}
					}
					if (!levelOn){
						areaXnum++;
						secondTargetAreaX = i;
					}
					if (i - chara->status->areaXOA == economizeNum) farEconomizeX = farRateX;
					if (i + 1 + farEconomizeX > TX){
						farEconomizeX = TX - i - 1;
						if (farEconomizeX < 0) farEconomizeX = 0;
					}
				}
				if (areaXnum == 0){	//全部壁
					WallSearch(2, thisAreaX, thisAreaY, chara->status->x + (thisAreaX - chara->status->areaXOA) * 16.0, chara->status->y + (thisAreaY - chara->status->areaYA) * 4.0, chara->status->z, targetX, targetY, targetZ, targetWidth, targetHeight, mostHeight, mostLength);
				}else{		//自分が囲まれてるか捜査
					bool wallbreak = false;
					for (int i = 0;i < XdirecAreaX.size();i++){
						for (int h = 0;h < YdirecAreaX.size();h++){
							loopNumA++;
							if (XdirecAreaX[i] == YdirecAreaX[h] + 1 && XdirecAreaY[i] + 1 == YdirecAreaY[h]){
								WallSearch(2, thisAreaX, thisAreaY, chara->status->x + (thisAreaX - chara->status->areaXOA) * 16.0, chara->status->y + (thisAreaY - chara->status->areaYA) * 4.0, chara->status->z, targetX, targetY, targetZ, targetWidth, targetHeight, mostHeight, mostLength);
								wallbreak = true;
								break;
							}
						}
						if (wallbreak) break;
					}
					//角で止まらないように
					if (!wallbreak && secondTargetAreaX != targetAreaX && secondTargetAreaY != targetAreaY) secondTargetAreaX = targetAreaX;
				}
			}
		//標的が奥方向
		}else{
			TY = targetAreaY;
			secondTargetYdirec = 0;
			farEconomizeY = 0;
			for (int h = chara->status->areaYA;h >= TY;h -= 1 + farEconomizeY){
				levelOn = false;
				farEconomizeX = 0;
				for (int i = chara->status->areaXOA;i < TX;i += 1 + farEconomizeX){
					loopNumX++;
					ceiling = (double)(stg->TopographyCeilingNow(i, h, chara->status->z, chara->status->height) * 2);
					if (ceiling < targetZ + chara->status->height * 2.0 || targetZ < chara->status->z) stg->Right2Level(i, h, chara->status->y + (h - chara->status->areaYA) * 4.0, chara->status->z, chara->status->height, chara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW, farEconomizeX + 1);
					else stg->Right2Level(i, h, chara->status->y + (h - chara->status->areaYA) * 4.0, chara->status->z, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW, farEconomizeX + 1);
					if (ceiling < topographyZER + chara->status->height * 2.0 || topographyZER - topographyZEL > mostHeight){
						levelOn = true;
						secondTargetOn = true;
						if (thisAreaX == -1){
							thisAreaX = i;
							thisAreaY = h;
						}
						XdirecAreaX.push_back(i + 1);
						XdirecAreaY.push_back(h);
						break;
					}
					if (i - chara->status->areaXOA == economizeNum) farEconomizeX = farRateX;
					if (i + 1 + farEconomizeX >= TX){
						farEconomizeX = TX - i - 2;
						if (farEconomizeX < 0) farEconomizeX = 0;
					}
				}
				if (!levelOn){
					areaYnum++;
					secondTargetAreaY = h;
				}
				if (h - chara->status->areaYA == -economizeNum) farEconomizeY = farRateY;
				if (h - 1 - farEconomizeY < TY){
					farEconomizeY = h - TY - 1;
					if (farEconomizeY < 0) farEconomizeY = 0;
				}
			}
			if (areaYnum == 0){	//全部壁
				WallSearch(0, thisAreaX, thisAreaY, chara->status->x + (thisAreaX - chara->status->areaXOA) * 16.0, chara->status->y + (thisAreaY - chara->status->areaYA) * 4.0, chara->status->z, targetX, targetY, targetZ, targetWidth, targetHeight, mostHeight, mostLength);
			}else{
				thisAreaX = -1;
				thisAreaY = -1;
				farEconomizeX = 0;
				for (int i = chara->status->areaXOA;i <= TX;i += 1 + farEconomizeX){
					levelOn = false;
					farEconomizeY = 0;
					for (int h = chara->status->areaYA;h > TY;h -= 1 + farEconomizeY){
						loopNumY--;
						ceiling = (double)(stg->TopographyCeilingNow(i, h, chara->status->z, chara->status->height) * 2);
						if (ceiling < targetZ + chara->status->height * 2.0 || targetZ < chara->status->z) stg->Back2Level(i, h, chara->status->x + (i - chara->status->areaXOA) * 16.0, chara->status->z, chara->status->widthdefault, chara->status->height, chara->status->z, topographyZEB, topographyZEF, farEconomizeY + 1);
						else stg->Back2Level(i, h, chara->status->x + (i - chara->status->areaXOA) * 16.0, chara->status->z, chara->status->widthdefault, chara->status->height, targetZ, topographyZEB, topographyZEF, farEconomizeY + 1);
						if (ceiling < topographyZEB + chara->status->height * 2.0 || topographyZEB - topographyZEF > mostHeight){
							levelOn = true;
							secondTargetOn = true;
							if (thisAreaX == -1){
								thisAreaX = i;
								thisAreaY = h;
							}
							YdirecAreaX.push_back(i);
							YdirecAreaY.push_back(h - 1);
							break;
						}
						if (h - chara->status->areaYA == -economizeNum) farEconomizeY = farRateY;
						if (h - 1 - farEconomizeY <= TY){
							farEconomizeY = h - TY - 2;
							if (farEconomizeY < 0) farEconomizeY = 0;
						}
					}
					if (!levelOn){
						areaXnum++;
						secondTargetAreaX = i;
					}
					if (i - chara->status->areaXOA == economizeNum) farEconomizeX = farRateX;
					if (i + 1 + farEconomizeX > TX){
						farEconomizeX = TX - i - 1;
						if (farEconomizeX < 0) farEconomizeX = 0;
					}
				}
				if (areaXnum == 0){	//全部壁
					WallSearch(3, thisAreaX, thisAreaY, chara->status->x + (thisAreaX - chara->status->areaXOA) * 16.0, chara->status->y + (thisAreaY - chara->status->areaYA) * 4.0, chara->status->z, targetX, targetY, targetZ, targetWidth, targetHeight, mostHeight, mostLength);
				}else{		//自分が囲まれてるか捜査
					bool wallbreak = false;
					for (int i = 0;i < XdirecAreaX.size();i++){
						for (int h = 0;h < YdirecAreaX.size();h++){
							loopNumA++;
							if (XdirecAreaX[i] == YdirecAreaX[h] + 1 && XdirecAreaY[i] - 1 == YdirecAreaY[h]){
								WallSearch(3, thisAreaX, thisAreaY, chara->status->x + (thisAreaX - chara->status->areaXOA) * 16.0, chara->status->y + (thisAreaY - chara->status->areaYA) * 4.0, chara->status->z, targetX, targetY, targetZ, targetWidth, targetHeight, mostHeight, mostLength);
								wallbreak = true;
								break;
							}
						}
						if (wallbreak) break;
					}
					//角で止まらないように
					if (!wallbreak && secondTargetAreaX != targetAreaX && secondTargetAreaY != targetAreaY) secondTargetAreaX = targetAreaX;
				}
			}
		}
	//標的が左方向
	}else{
		TX = targetAreaX;
		secondTargetXdirec = 0;
		//標的が手前方向
		if (targetAreaY >= chara->status->areaYA){
			TY = targetAreaY;
			secondTargetYdirec = 1;
			farEconomizeY = 0;
			for (int h = chara->status->areaYA;h <= TY;h += 1 + farEconomizeY){
				levelOn = false;
				farEconomizeX = 0;
				for (int i = chara->status->areaXOA;i > TX;i -= 1 + farEconomizeX){
					loopNumX--;
					ceiling = (double)(stg->TopographyCeilingNow(i, h, chara->status->z, chara->status->height) * 2);
					if (ceiling < targetZ + chara->status->height * 2.0 || targetZ < chara->status->z) stg->Left2Level(i, h, chara->status->y + (h - chara->status->areaYA) * 4.0, chara->status->z, chara->status->height, chara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW, farEconomizeX + 1);
					else stg->Left2Level(i, h, chara->status->y + (h - chara->status->areaYA) * 4.0, chara->status->z, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW, farEconomizeX + 1);
					if (ceiling < topographyZEL + chara->status->height * 2.0 || topographyZEL - topographyZER > mostHeight){
						levelOn = true;
						secondTargetOn = true;
						if (thisAreaX == -1){
							thisAreaX = i;
							thisAreaY = h;
						}
						XdirecAreaX.push_back(i - 1);
						XdirecAreaY.push_back(h);
						break;
					}
					if (i - chara->status->areaXOA == -economizeNum) farEconomizeX = farRateX;
					if (i - 1 - farEconomizeX <= TX){
						farEconomizeX = i - TX - 2;
						if (farEconomizeX < 0) farEconomizeX = 0;
					}
				}
				if (!levelOn){
					areaYnum++;
					secondTargetAreaY = h;
				}
				if (h - chara->status->areaYA == economizeNum) farEconomizeY = farRateY;
				if (h + 1 + farEconomizeY > TY){
					farEconomizeY = TY - h - 1;
					if (farEconomizeY < 0) farEconomizeY = 0;
				}
			}
			if (areaYnum == 0){	//全部壁
				WallSearch(1, thisAreaX, thisAreaY, chara->status->x + (thisAreaX - chara->status->areaXOA) * 16.0, chara->status->y + (thisAreaY - chara->status->areaYA) * 4.0, chara->status->z, targetX, targetY, targetZ, targetWidth, targetHeight, mostHeight, mostLength);
			}else{
				thisAreaX = -1;
				thisAreaY = -1;
				farEconomizeX = 0;
				for (int i = chara->status->areaXOA;i >= TX;i -= 1 + farEconomizeX){
					levelOn = false;
					farEconomizeY = 0;
					for (int h = chara->status->areaYA;h < TY;h += 1 + farEconomizeY){
						loopNumY++;
						ceiling = (double)(stg->TopographyCeilingNow(i, h, chara->status->z, chara->status->height) * 2);
						if (ceiling < targetZ + chara->status->height * 2.0 || targetZ < chara->status->z) stg->Front2Level(i, h, chara->status->x + (i - chara->status->areaXOA) * 16.0, chara->status->z, chara->status->widthdefault, chara->status->height, chara->status->z, topographyZEB, topographyZEF, farEconomizeY + 1);
						else stg->Front2Level(i, h, chara->status->x + (i - chara->status->areaXOA) * 16.0, chara->status->z, chara->status->widthdefault, chara->status->height, targetZ, topographyZEB, topographyZEF, farEconomizeY + 1);
						if (ceiling < topographyZEF + chara->status->height * 2.0 || topographyZEF - topographyZEB > mostHeight){
							levelOn = true;
							secondTargetOn = true;
							if (thisAreaX == -1){
								thisAreaX = i;
								thisAreaY = h;
							}
							YdirecAreaX.push_back(i);
							YdirecAreaY.push_back(h + 1);
							break;
						}
						if (h - chara->status->areaYA == economizeNum) farEconomizeY = farRateY;
						if (h + 1 + farEconomizeY >= TY){
							farEconomizeY = TY - h - 2;
							if (farEconomizeY < 0) farEconomizeY = 0;
						}
					}
					if (!levelOn){
						areaXnum++;
						secondTargetAreaX = i;
					}
					if (i - chara->status->areaXOA == -economizeNum) farEconomizeX = farRateX;
					if (i - 1 - farEconomizeX < TX){
						farEconomizeX = i - TX - 1;
						if (farEconomizeX < 0) farEconomizeX = 0;
					}
				}
				if (areaXnum == 0){	//全部壁
					WallSearch(2, thisAreaX, thisAreaY, chara->status->x + (thisAreaX - chara->status->areaXOA) * 16.0, chara->status->y + (thisAreaY - chara->status->areaYA) * 4.0, chara->status->z, targetX, targetY, targetZ, targetWidth, targetHeight, mostHeight, mostLength);
				}else{		//自分が囲まれてるか捜査
					bool wallbreak = false;
					for (int i = 0;i < XdirecAreaX.size();i++){
						for (int h = 0;h < YdirecAreaX.size();h++){
							loopNumA++;
							if (XdirecAreaX[i] == YdirecAreaX[h] - 1 && XdirecAreaY[i] + 1 == YdirecAreaY[h]){
								WallSearch(2, thisAreaX, thisAreaY, chara->status->x + (thisAreaX - chara->status->areaXOA) * 16.0, chara->status->y + (thisAreaY - chara->status->areaYA) * 4.0, chara->status->z, targetX, targetY, targetZ, targetWidth, targetHeight, mostHeight, mostLength);
								wallbreak = true;
								break;
							}
						}
						if (wallbreak) break;
					}
					if (!wallbreak && secondTargetAreaX != targetAreaX && secondTargetAreaY != targetAreaY) secondTargetAreaX = targetAreaX;
				}
			}
		//標的が奥方向
		}else{
			TY = targetAreaY;
			secondTargetYdirec = 0;
			farEconomizeY = 0;
			for (int h = chara->status->areaYA;h >= TY;h -= 1 + farEconomizeY){
				levelOn = false;
				farEconomizeX = 0;
				for (int i = chara->status->areaXOA;i > TX;i -= 1 + farEconomizeX){
//	char chaa[200];
//	char chaaa[200];
//	sprintf(chaaa, "枠　%d　%d", i, h);
//	sprintf(chaa, "手前x　targetAreaX %d　targetAreaY %d　%d　%d　mostshortCall %d", targetAreaX, targetAreaY, farRateX, farRateY, (int)(mostshortCall));
//	MessageBox(NULL,chaa,chaaa,MB_OK);
					loopNumX--;
					ceiling = (double)(stg->TopographyCeilingNow(i, h, chara->status->z, chara->status->height) * 2);
					if (ceiling < targetZ + chara->status->height * 2.0 || targetZ < chara->status->z) stg->Left2Level(i, h, chara->status->y + (h - chara->status->areaYA) * 4.0, chara->status->z, chara->status->height, chara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW, farEconomizeX + 1);
					else stg->Left2Level(i, h, chara->status->y + (h - chara->status->areaYA) * 4.0, chara->status->z, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW, farEconomizeX + 1);
					if (ceiling < topographyZEL + chara->status->height * 2.0 || topographyZEL - topographyZER > mostHeight){
						levelOn = true;
						secondTargetOn = true;
						if (thisAreaX == -1){
							thisAreaX = i;
							thisAreaY = h;
						}
						XdirecAreaX.push_back(i - 1);
						XdirecAreaY.push_back(h);
						break;
					}
					if (i - chara->status->areaXOA == -economizeNum) farEconomizeX = farRateX;
					if (i - 1 - farEconomizeX <= TX){
						farEconomizeX = i - TX - 2;
						if (farEconomizeX < 0) farEconomizeX = 0;
					}
				}
				if (!levelOn){
					areaYnum++;
					secondTargetAreaY = h;
				}
				if (h - chara->status->areaYA == -economizeNum) farEconomizeY = farRateY;
				if (h - 1 - farEconomizeY < TY){
					farEconomizeY = h - TY - 1;
					if (farEconomizeY < 0) farEconomizeY = 0;
				}
			}
			if (areaYnum == 0){	//全部壁
				WallSearch(1, thisAreaX, thisAreaY, chara->status->x + (thisAreaX - chara->status->areaXOA) * 16.0, chara->status->y + (thisAreaY - chara->status->areaYA) * 4.0, chara->status->z, targetX, targetY, targetZ, targetWidth, targetHeight, mostHeight, mostLength);
			}else{
				thisAreaX = -1;
				thisAreaY = -1;
				farEconomizeX = 0;
				for (int i = chara->status->areaXOA;i >= TX;i -= 1 + farEconomizeX){
					levelOn = false;
					farEconomizeY = 0;
					for (int h = chara->status->areaYA;h > TY;h -= 1 + farEconomizeY){
						loopNumY--;
						ceiling = (double)(stg->TopographyCeilingNow(i, h, chara->status->z, chara->status->height) * 2);
						if (ceiling < targetZ + chara->status->height * 2.0 || targetZ < chara->status->z) stg->Back2Level(i, h, chara->status->x + (i - chara->status->areaXOA) * 16.0, chara->status->z, chara->status->widthdefault, chara->status->height, chara->status->z, topographyZEB, topographyZEF, farEconomizeY + 1);
						else stg->Back2Level(i, h, chara->status->x + (i - chara->status->areaXOA) * 16.0, chara->status->z, chara->status->widthdefault, chara->status->height, targetZ, topographyZEB, topographyZEF, farEconomizeY + 1);
//	char chaa[200];
//	char chaaa[200];
//	sprintf(chaaa, "枠　%d　%d　ceiling %d", i, h, ceiling);
//	sprintf(chaa, "手前y　targetAreaX %d　targetAreaY %d　%d　%d", targetAreaX, targetAreaY, farRateX, farRateY);
//	MessageBox(NULL,chaa,chaaa,MB_OK);
						if (ceiling < topographyZEB + chara->status->height * 2.0 || topographyZEB - topographyZEF > mostHeight){
							levelOn = true;
							secondTargetOn = true;
							if (thisAreaX == -1){
								thisAreaX = i;
								thisAreaY = h;
							}
							YdirecAreaX.push_back(i);
							YdirecAreaY.push_back(h - 1);
							break;
						}
						if (h - chara->status->areaYA == -economizeNum) farEconomizeY = farRateY;
						if (h - 1 - farEconomizeY <= TY){
							farEconomizeY = h - TY - 2;
							if (farEconomizeY < 0) farEconomizeY = 0;
						}
					}
					if (!levelOn){
						areaXnum++;
						secondTargetAreaX = i;
					}
					if (i - chara->status->areaXOA == -economizeNum) farEconomizeX = farRateX;
					if (i - 1 - farEconomizeX < TX){
						farEconomizeX = i - TX - 1;
						if (farEconomizeX < 0) farEconomizeX = 0;
					}
				}
				if (areaXnum == 0){	//全部壁
					WallSearch(3, thisAreaX, thisAreaY, chara->status->x + (thisAreaX - chara->status->areaXOA) * 16.0, chara->status->y + (thisAreaY - chara->status->areaYA) * 4.0, chara->status->z, targetX, targetY, targetZ, targetWidth, targetHeight, mostHeight, mostLength);
				}else{		//自分が囲まれてるか捜査
					bool wallbreak = false;
					for (int i = 0;i < XdirecAreaX.size();i++){
						for (int h = 0;h < YdirecAreaX.size();h++){
							loopNumA++;
							if (XdirecAreaX[i] == YdirecAreaX[h] - 1 && XdirecAreaY[i] - 1 == YdirecAreaY[h]){
								WallSearch(3, thisAreaX, thisAreaY, chara->status->x + (thisAreaX - chara->status->areaXOA) * 16.0, chara->status->y + (thisAreaY - chara->status->areaYA) * 4.0, chara->status->z, targetX, targetY, targetZ, targetWidth, targetHeight, mostHeight, mostLength);
								wallbreak = true;
								break;
							}
						}
						if (wallbreak) break;
					}
					if (!wallbreak && secondTargetAreaX != targetAreaX && secondTargetAreaY != targetAreaY) secondTargetAreaX = targetAreaX;
				}
			}
		}
	
	}
	
	if (secondTargetAreaX >= chara->status->areaXOA) secondTargetXdirec = 1;
	else secondTargetXdirec = 0;
	if (secondTargetAreaY >= chara->status->areaYA) secondTargetYdirec = 1;
	else secondTargetYdirec = 0;
	
	bool rightOn = false;
	bool leftOn = false;
	stg->RightLevel(secondTargetAreaX, secondTargetAreaY, chara->status->y + (secondTargetAreaY - chara->status->areaYA) * 4.0, chara->status->z, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
	if (topographyZER + topographyZERW > topographyZEL + topographyZELW) rightOn = true;
	stg->LeftLevel(secondTargetAreaX, secondTargetAreaY, chara->status->y + (secondTargetAreaY - chara->status->areaYA) * 4.0, chara->status->z, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
	if (topographyZEL + topographyZELW > topographyZER + topographyZERW) leftOn = true;
	if (rightOn && !leftOn) secondTargetAreaX--;
	else if (!rightOn && leftOn) secondTargetAreaX++;
	
	
	//第二目標経路が有効かを再チェック
	if (targetAreaX != secondTargetAreaX || targetAreaY != secondTargetAreaY){
		mostshortCall = true;
	}else{
		mostshortCall = false;
	}
	
	
	DWORD nowTime = timeGetTime();
//	if (nowTime - beforeTime > loopNum) loopNum = nowTime - beforeTime;
//	if (nowTime - beforeTime >= 5){
//		char chaa[200];
//		char chaaa[200];
//		sprintf(chaaa, "MostShort %d loopNumX %d loopNumY %d loopNumA %d", nowTime - beforeTime, loopNumX, loopNumY, loopNumA);
//		sprintf(chaa, "ceiling %d wall %d secondTargetOn %d", ceilingTimeGetTime, wallTimeGetTime, (int)(secondTargetOn));
//		MessageBox(NULL,chaa,chaaa,MB_OK);
//	}
	
//	char chaa[200];
//	char chaaa[200];
//	sprintf(chaaa, "枠　targetAreaX %d　targetAreaY %d　face %d　party %d", targetAreaX, targetAreaY, chara->status->facedefault, chara->status->party);
//	sprintf(chaa, "手前　secondTargetAreaX %d　secondTargetAreaY %d　secondTargetZ %fd　%d　%d", secondTargetAreaX, secondTargetAreaY, secondTargetZ, (int)(secondTargetOn), (int)(mostshortCall));
//	MessageBox(NULL,chaa,chaaa,MB_OK);
	

}

//最短距離進行可能か
bool COMAction::MostShort(
		int targetAreaX,
		int targetAreaY,
		double targetZ,
		double mostHeight,
		double mostLength
	)
{
	double targetX = (double)((targetAreaX - stg->outsideLeft) * 16);
	double targetY = 406.0 - (double)(((int)(stg->topographyDepth) - 1 - targetAreaY) * 4);
	MostShort(targetX, targetY, targetZ, 0.0, 0.0, mostHeight, mostLength);
}

//天井捜査
bool COMAction::CeilingSearch(
		double targetX,
		double targetY,
		double targetZ,
		double targetWidth,
		double targetHeight,
		double mostHeight,
		double mostLength
	)
{
	DWORD beforeTime = timeGetTime();
	ceilingTimeGetTime = 0;
	
	int targetAreaX;
	int targetAreaXL;
	int targetAreaXR;
	int targetAreaY;
	double targetTopographyZ;
	if (targetX + targetWidth >= 0.0) targetAreaX = (int)((targetX + targetWidth) / 16) + stg->outsideLeft;
	else targetAreaX = (int)((targetX + targetWidth) / 16.0) + stg->outsideLeft - 1;
	if (targetX >= 0.0) targetAreaXL = (int)(targetX / 16) + stg->outsideLeft;
	else targetAreaXL = (int)((targetX) / 16.0) + stg->outsideLeft - 1;
	if (targetX + targetWidth * 2.0 >= 0.0) targetAreaXR = (int)((targetX + targetWidth * 2.0) / 16) + stg->outsideLeft;
	else targetAreaXR = (int)((targetX + targetWidth * 2.0) / 16.0) + stg->outsideLeft - 1;
	if (stg->topographyDepth * 4.0 - 0.0 >= 406.0 - targetY) targetAreaY = stg->topographyDepth - (int)((406.0 - targetY) / 4.0) - 1;
	else targetAreaY = -1;

	int airObject = -1;
	int targetAirObject = -1;
	bool topOn = false;
	bool targetTopOn = false;
	connect.clear();			//空中地形の接続
	int searchAreaX;
	int searchAreaY;
	int loopnum = 0;

	
	//天井判定
	for (int i = 0;i < stg->AirObjectX.size();i++){
		if (chara->status->areaXRA >= stg->AirObjectX[i] && chara->status->areaXLA < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] && 
		chara->status->areaYA >= stg->AirObjectY[i] && chara->status->areaYA < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i]){
			airObject = i;
			if (chara->status->z + chara->status->height * 2.0 >= (double)(stg->AirObjectZ[i] * 2)) topOn = true;
			else topOn = false;
		}
		if (targetAreaXR >= stg->AirObjectX[i] && targetAreaXL < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] && 
		targetAreaY >= stg->AirObjectY[i] && targetAreaY < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i]){
			targetAirObject = i;
			if (targetZ + targetHeight * 2.0 >= (double)(stg->AirObjectZ[i] * 2)) targetTopOn = true;
			else targetTopOn = false;
		}
	}
	
	//両方天井になければ終了
	if (airObject == -1 || targetAirObject == -1 || (airObject == targetAirObject && topOn == targetTopOn)) return false;
	
	//接続判定
	for (int i = 0;i < stg->AirObjectX.size();i++) connect.push_back(false);
	connect[airObject] = true;
	searchAirObject.clear();
	searchAirObject.push_back(airObject);
	do {
		loopnum++;
		for (int i = 0;i < stg->AirObjectX.size();i++){
			if (!connect[i] && 
			stg->topogAirObjectHeight[searchAirObject.front()][0].size() + stg->AirObjectX[searchAirObject.front()] + 2 > stg->AirObjectX[i] && stg->AirObjectX[searchAirObject.front()] - 2 < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] && 
			stg->topogAirObjectHeight[searchAirObject.front()].size() + stg->AirObjectY[searchAirObject.front()] > stg->AirObjectY[i] && stg->AirObjectY[searchAirObject.front()] < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i] && 
			(double)(stg->AirObjectZ[searchAirObject.front()] * 2) + chara->status->height * 2.0 > (double)(stg->AirObjectZ[i] * 2) && (double)(stg->AirObjectZ[searchAirObject.front()] * 2) < (double)(stg->AirObjectZ[i] * 2) + chara->status->height * 2.0){
				searchAirObject.push_back(i);
				connect[i] = true;
			}
		}
		vector<short>::iterator it = searchAirObject.begin();
		searchAirObject.erase(it);
	}while (!searchAirObject.empty());
	
	if (!connect[targetAirObject]) return false;
	else if (topOn == targetTopOn) return false;
	
	//はみ出し修正
	if (targetAreaX < stg->AirObjectX[targetAirObject]) targetAreaX = stg->AirObjectX[targetAirObject];
	else if (targetAreaX > stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject] - 1) targetAreaX = stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject] - 1;
	
	//目標の最寄入口捜査
	int entranceX;
	int entranceY;
	byte searchdirec;	//0:右、1:左、2:手前、3:奥、4:追加
	if (targetAreaX - stg->AirObjectX[targetAirObject] < stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject] - targetAreaX) entranceX = targetAreaX - stg->AirObjectX[targetAirObject];
	else entranceX = stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject] - targetAreaX;
	if (targetAreaY - stg->AirObjectY[targetAirObject] < stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject] - targetAreaY) entranceY = targetAreaY - stg->AirObjectY[targetAirObject];
	else entranceY = stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject] - targetAreaY;
	
	//入口横
	if (entranceX <= entranceY){
		//入口左
		if (targetAreaX - stg->AirObjectX[targetAirObject] < stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject] - 1 - targetAreaX){
			searchAreaX = stg->AirObjectX[targetAirObject] - 1;
			searchdirec = 0;
		//入口右
		}else{
			searchAreaX = stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject];
			searchdirec = 1;
		}
		searchAreaY = targetAreaY;
	//入口縦
	}else{
		searchAreaX = targetAreaX;
		//入口奥
		if (targetAreaY - stg->AirObjectY[targetAirObject] < stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject] - 1 - targetAreaY){
			searchAreaY = stg->AirObjectY[targetAirObject] - 1;
			searchdirec = 2;
		//入口手前
		}else{
			searchAreaY = stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject];
			searchdirec = 3;
		}
	}
	
	//直線入口から調査
	bool straightOn = true;
	if (searchdirec == 0){		//右方向へ進入から
		stg->RightLevel(searchAreaX, searchAreaY, targetY + (searchAreaY - targetAreaY) * 4.0, targetZ, targetHeight, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
		if ((!targetTopOn && topographyZEL + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZER - topographyZEL > mostHeight || searchAreaX < 0){
			searchAreaX = stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject];
			searchdirec = 1;
			stg->LeftLevel(searchAreaX, searchAreaY, targetY + (searchAreaY - targetAreaY) * 4.0, targetZ, targetHeight, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
			if ((!targetTopOn && topographyZER + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEL - topographyZER > mostHeight || searchAreaX >= stg->topographyWidth){
				searchAreaX = targetAreaX;
				searchAreaY = stg->AirObjectY[targetAirObject] - 1;
				searchdirec = 2;
				stg->FrontLevel(searchAreaX, searchAreaY, targetX + (searchAreaX - targetAreaX) * 16.0, targetZ, targetWidth, targetHeight, targetZ, topographyZEB, topographyZEF);
				if ((!targetTopOn && topographyZEB + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEF - topographyZEB > mostHeight || searchAreaY < 1){
					searchAreaY = stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject];
					searchdirec = 3;
					stg->BackLevel(searchAreaX, searchAreaY, targetX + (searchAreaX - targetAreaX) * 16.0, targetZ, targetWidth, targetHeight, targetZ, topographyZEB, topographyZEF);
					if ((!targetTopOn && topographyZEF + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEB - topographyZEF > mostHeight || searchAreaY >= stg->topographyDepth - 1){
						straightOn = false;
						searchAreaX = stg->AirObjectX[targetAirObject] - 1;
						searchAreaY = stg->AirObjectY[targetAirObject];
						searchdirec = 0;
					}
				}
			}
		}
	}else if (searchdirec == 1){		//左方向へ進入から
		stg->LeftLevel(searchAreaX, searchAreaY, targetY + (searchAreaY - targetAreaY) * 4.0, targetZ, targetHeight, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
		if ((!targetTopOn && topographyZER + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEL - topographyZER > mostHeight || searchAreaX >= stg->topographyWidth){
			searchAreaX = stg->AirObjectX[targetAirObject] - 1;
			searchdirec = 0;
			stg->RightLevel(searchAreaX, searchAreaY, targetY + (searchAreaY - targetAreaY) * 4.0, targetZ, targetHeight, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
			if ((!targetTopOn && topographyZEL + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZER - topographyZEL > mostHeight || searchAreaX < 0){
				searchAreaX = targetAreaX;
				searchAreaY = stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject];
				searchdirec = 3;
				stg->BackLevel(searchAreaX, searchAreaY, targetX + (searchAreaX - targetAreaX) * 16.0, targetZ, targetWidth, targetHeight, targetZ, topographyZEB, topographyZEF);
				if ((!targetTopOn && topographyZEF + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEB - topographyZEF > mostHeight || searchAreaY >= stg->topographyDepth - 1){
					searchAreaY = stg->AirObjectY[targetAirObject] - 1;
					searchdirec = 2;
					stg->FrontLevel(searchAreaX, searchAreaY, targetX + (searchAreaX - targetAreaX) * 16.0, targetZ, targetWidth, targetHeight, targetZ, topographyZEB, topographyZEF);
					if ((!targetTopOn && topographyZEB + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEF - topographyZEB > mostHeight || searchAreaY < 1){
						straightOn = false;
						searchAreaX = stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject];
						searchAreaY = stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject] - 1;
						searchdirec = 1;
					}
				}
			}
		}
	}else if (searchdirec == 2){		//手前方向へ進入から
		stg->FrontLevel(searchAreaX, searchAreaY, targetX + (searchAreaX - targetAreaX) * 16.0, targetZ, targetWidth, targetHeight, targetZ, topographyZEB, topographyZEF);
		if ((!targetTopOn && topographyZEB + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEF - topographyZEB > mostHeight || searchAreaY < 1){
			searchAreaY = stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject];
			searchdirec = 3;
			stg->BackLevel(searchAreaX, searchAreaY, targetX + (searchAreaX - targetAreaX) * 16.0, targetZ, targetWidth, targetHeight, targetZ, topographyZEB, topographyZEF);
				if ((!targetTopOn && topographyZEF + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEB - topographyZEF > mostHeight || searchAreaY >= stg->topographyDepth - 1){
				searchAreaX = stg->AirObjectX[targetAirObject] - 1;
				searchAreaY = targetAreaY;
				searchdirec = 0;
				stg->RightLevel(searchAreaX, searchAreaY, targetY + (searchAreaY - targetAreaY) * 4.0, targetZ, targetHeight, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
				if ((!targetTopOn && topographyZEL + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZER - topographyZEL > mostHeight || searchAreaX < 0){
					searchAreaX = stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject];
					searchdirec = 1;
					stg->LeftLevel(searchAreaX, searchAreaY, targetY + (searchAreaY - targetAreaY) * 4.0, targetZ, targetHeight, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					if ((!targetTopOn && topographyZER + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEL - topographyZER > mostHeight || searchAreaX >= stg->topographyWidth){
						straightOn = false;
						searchAreaX = stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject] - 1;
						searchAreaY = stg->AirObjectY[targetAirObject] - 1;
						searchdirec = 2;
					}
				}
			}
		}
	}else if (searchdirec == 3){		//奥方向へ進入から
		stg->BackLevel(searchAreaX, searchAreaY, targetX + (searchAreaX - targetAreaX) * 16.0, targetZ, targetWidth, targetHeight, targetZ, topographyZEB, topographyZEF);
			if ((!targetTopOn && topographyZEF + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEB - topographyZEF > mostHeight || searchAreaY >= stg->topographyDepth - 1){
			searchAreaY = stg->AirObjectY[targetAirObject] - 1;
			searchdirec = 2;
			stg->FrontLevel(searchAreaX, searchAreaY, targetX + (searchAreaX - targetAreaX) * 16.0, targetZ, targetWidth, targetHeight, targetZ, topographyZEB, topographyZEF);
				if ((!targetTopOn && topographyZEB + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEF - topographyZEB > mostHeight || searchAreaY < 1){
				searchAreaX = stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject];
				searchAreaY = targetAreaY;
				searchdirec = 1;
				stg->LeftLevel(searchAreaX, searchAreaY, targetY + (searchAreaY - targetAreaY) * 4.0, targetZ, targetHeight, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
				if ((!targetTopOn && topographyZER + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEL - topographyZER > mostHeight || searchAreaX >= stg->topographyWidth){
					searchAreaX = stg->AirObjectX[targetAirObject] - 1;
					searchdirec = 0;
					stg->RightLevel(searchAreaX, searchAreaY, targetY + (searchAreaY - targetAreaY) * 4.0, targetZ, targetHeight, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					if ((!targetTopOn && topographyZEL + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZER - topographyZEL > mostHeight || searchAreaX < 0){
						straightOn = false;
						searchAreaX = stg->AirObjectX[targetAirObject];
						searchAreaY = stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject];
						searchdirec = 3;
					}
				}
			}
		}
	}
	
	//他の天井との接続
	bool otherconnect = false;
	for (int i = 0;i < stg->AirObjectX.size();i++){
		if (connect[i] && i != targetAirObject && 
		searchAreaX >= stg->AirObjectX[i] - 1 && searchAreaX < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] + 1 && 
		searchAreaY >= stg->AirObjectY[i] && searchAreaY < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i]){
			otherconnect = true;
		}
	}
	
	
	//入口全調査
	int startAreaX = searchAreaX;
	int startAreaY = searchAreaY;
	short connectNum;
	searchconnect.clear();			//空中地形の接続
	searchAirObject.clear();
	searchAirObject.push_back(targetAirObject);
	for (int i = 0;i < stg->AirObjectX.size();i++) searchconnect.push_back(false);
	searchconnect[targetAirObject] = true;
	if (!straightOn || otherconnect){
		bool entranceOn = false;
		do {
			loopnum++;
			connectNum = -1;
			//接続チェック
			for (int i = 0;i < stg->AirObjectX.size();i++){
				if (connect[i] && i != targetAirObject && 
				searchAreaX >= stg->AirObjectX[i] - 1 && searchAreaX < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] + 1 && 
				searchAreaY >= stg->AirObjectY[i] && searchAreaY < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i]){
					connectNum = i;
				}
			}
			if (connectNum >= 0 && !searchconnect[connectNum]){
				searchAirObject.push_back(connectNum);
				searchconnect[connectNum] = true;
			}
			if (searchdirec == 0){		//右方向へ進入から
				stg->RightLevel(searchAreaX, searchAreaY, targetY + (searchAreaY - targetAreaY) * 4.0, targetZ, targetHeight, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
				if ((!targetTopOn && topographyZEL + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZER - topographyZEL > mostHeight || searchAreaX < 0 || connectNum >= 0){
					if (searchAreaX < 0 || ++searchAreaY > stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject] - 1){
						searchdirec = 3;	//奥方向
						searchAreaX = stg->AirObjectX[targetAirObject];
						searchAreaY = stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject];
					}
				}else{
					entranceOn = true;
					break;
				}
			}else if (searchdirec == 3){		//奥方向へ進入から
				stg->BackLevel(searchAreaX, searchAreaY, targetX + (searchAreaX - targetAreaX) * 16.0, targetZ, targetWidth, targetHeight, targetZ, topographyZEB, topographyZEF);
				if ((!targetTopOn && topographyZEF + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEB - topographyZEF > mostHeight || searchAreaY >= stg->topographyDepth - 1 || connectNum >= 0){
					if (searchAreaY >= stg->topographyDepth - 1 || ++searchAreaX > stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject] - 1){
						searchdirec = 1;	//左方向
						searchAreaX = stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject];
						searchAreaY = stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject] - 1;
					}
				}else{
					entranceOn = true;
					break;
				}
			}else if (searchdirec == 1){		//左方向へ進入から
				stg->LeftLevel(searchAreaX, searchAreaY, targetY + (searchAreaY - targetAreaY) * 4.0, targetZ, targetHeight, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
				if ((!targetTopOn && topographyZER + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEL - topographyZER > mostHeight || searchAreaX >= stg->topographyWidth || connectNum >= 0){
					if (searchAreaX >= stg->topographyWidth || --searchAreaY < stg->AirObjectY[targetAirObject]){
						searchdirec = 2;	//手前方向
						searchAreaX = stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject] - 1;
						searchAreaY = stg->AirObjectY[targetAirObject] - 1;
					}
				}else{
					entranceOn = true;
					break;
				}
			}else if (searchdirec == 2){		//手前方向へ進入から
				stg->FrontLevel(searchAreaX, searchAreaY, targetX + (searchAreaX - targetAreaX) * 16.0, targetZ, targetWidth, targetHeight, targetZ, topographyZEB, topographyZEF);
				if ((!targetTopOn && topographyZEB + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEF - topographyZEB > mostHeight || searchAreaY < 1 || connectNum >= 0){
					if (searchAreaY < 1 || --searchAreaX < stg->AirObjectX[targetAirObject]){
						searchdirec = 0;	//右方向
						searchAreaX = stg->AirObjectX[targetAirObject] - 1;
						searchAreaY = stg->AirObjectY[targetAirObject];
					}
				}else{
					entranceOn = true;
					break;
				}
			}
			if (startAreaX == searchAreaX && startAreaY == searchAreaY){
				vector<short>::iterator it = searchAirObject.begin();
				searchAirObject.erase(it);
				if (!searchAirObject.empty()){
					targetAirObject = searchAirObject.front();
					searchdirec = 0;	//右方向
					startAreaX = stg->AirObjectX[targetAirObject] - 1;
					startAreaY = stg->AirObjectY[targetAirObject];
					searchAreaX = startAreaX;
					searchAreaY = startAreaY;
				}else{
					break;
				}
			}
		}while (true);
		if (!entranceOn) return false;
	}
	
	
	//入口にもっとも近い出口捜査
	if (searchAreaX == stg->AirObjectX[targetAirObject] - 1){	//入口左
		searchAreaX = stg->AirObjectX[targetAirObject];
		searchdirec = 1;	//左方向
	}else if (searchAreaX == stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject]){	//入口右
		searchAreaX = stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject] - 1;
		searchdirec = 0;	//右方向
	}else if (searchAreaY == stg->AirObjectY[targetAirObject] - 1){	//入口奥
		searchAreaY = stg->AirObjectY[targetAirObject];
		searchdirec = 3;	//奥方向
	}else if (searchAreaY == stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject]){	//入口手前
		searchAreaY = stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject] - 1;
		searchdirec = 2;	//手前方向
	}
	

	startAreaX = searchAreaX;
	startAreaY = searchAreaY;
	int startExitX = -1;
	int startExitY = -1;
	int endExitX = -1;
	int endExitY = -1;
	searchAirObject.clear();
	searchconnect.clear();
	searchAirObject.push_back(targetAirObject);
	for (int i = 0;i < stg->AirObjectX.size();i++) searchconnect.push_back(false);
	searchconnect[targetAirObject] = true;
	bool turnOn;
	do {
		loopnum++;
		ceiling = (double)(stg->TopographyCeilingNow(searchAreaX, searchAreaY, chara->status->z, chara->status->height) * 2);
		connectNum = -1;
		turnOn = false;
		//接続チェック
		for (int i = 0;i < stg->AirObjectX.size();i++){
			if (searchdirec == 0){	//右
				if (connect[i] && i != targetAirObject && 
				searchAreaX + 1 >= stg->AirObjectX[i] - 1 && searchAreaX + 1 < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] + 1 && 
				searchAreaY >= stg->AirObjectY[i] && searchAreaY < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i]){
					connectNum = i;
				}
			}else if (searchdirec == 1){	//左
				if (connect[i] && i != targetAirObject && 
				searchAreaX - 1 >= stg->AirObjectX[i] - 1 && searchAreaX - 1 < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] + 1 && 
				searchAreaY >= stg->AirObjectY[i] && searchAreaY < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i]){
					connectNum = i;
				}
			}else if (searchdirec == 2){	//手前
				if (connect[i] && i != targetAirObject && 
				searchAreaX >= stg->AirObjectX[i] - 1 && searchAreaX < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] + 1 && 
				searchAreaY + 1 >= stg->AirObjectY[i] && searchAreaY + 1 < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i]){
					connectNum = i;
				}
			}else if (searchdirec == 3){	//奥
				if (connect[i] && i != targetAirObject && 
				searchAreaX >= stg->AirObjectX[i] - 1 && searchAreaX < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] + 1 && 
				searchAreaY - 1 >= stg->AirObjectY[i] && searchAreaY - 1 < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i]){
					connectNum = i;
				}
			}
		}
		if (connectNum >= 0 && !searchconnect[connectNum]){
			searchAirObject.push_back(connectNum);
			searchconnect[connectNum] = true;
		}
		//右方向
		if (searchdirec == 0){
			stg->RightLevel(searchAreaX, searchAreaY, chara->status->y + (searchAreaY - chara->status->areaYA) * 4.0, chara->status->z, chara->status->height, chara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW);
			if (searchAreaX + 2 >= stg->topographyWidth || ceiling < topographyZER + chara->status->height * 2.0 || topographyZER - topographyZEL > mostHeight || connectNum >= 0){
			}else{		//出口取得
				if (startExitX == -1){
					startExitX = searchAreaX + 2;
					startExitY = searchAreaY;
				}
				endExitX = searchAreaX + 2;
				endExitY = searchAreaY;
			}
			if (searchAreaY + 1 > stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject] - 1){
				searchdirec = 2;	//手前方向
				turnOn = true;
			}else{
				++searchAreaY;
			}
		//手前方向
		}else if (searchdirec == 2){
			stg->FrontLevel(searchAreaX, searchAreaY, chara->status->x + (searchAreaX - chara->status->areaXOA) * 16.0, chara->status->z, chara->status->widthdefault, chara->status->height, chara->status->z, topographyZEB, topographyZEF);
			if (searchAreaY + 1 >= stg->topographyDepth - 1 || ceiling < topographyZEF + chara->status->height * 2.0 || topographyZEF - topographyZEB > mostHeight || connectNum >= 0){
			}else{		//出口取得
				if (startExitX == -1){
					startExitX = searchAreaX;
					startExitY = searchAreaY + 1;
				}
				endExitX = searchAreaX;
				endExitY = searchAreaY + 1;
			}
			if (searchAreaX - 1 < stg->AirObjectX[targetAirObject]){
				searchdirec = 1;	//左方向
				turnOn = true;
			}else{
				--searchAreaX;
			}
		//左方向
		}else if (searchdirec == 1){
			stg->LeftLevel(searchAreaX, searchAreaY, chara->status->y + (searchAreaY - chara->status->areaYA) * 4.0, chara->status->z, chara->status->height, chara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW);
			if (searchAreaX - 2 < 0 || ceiling < topographyZEL + chara->status->height * 2.0 || topographyZEL - topographyZER > mostHeight || connectNum >= 0){
			}else{		//出口取得
				if (startExitX == -1){
					startExitX = searchAreaX - 2;
					startExitY = searchAreaY;
				}
				endExitX = searchAreaX - 2;
				endExitY = searchAreaY;
			}
			if (searchAreaY - 1 < stg->AirObjectY[targetAirObject]){
				searchdirec = 3;	//奥方向
				turnOn = true;
			}else{
				--searchAreaY;
			}
		//奥方向
		}else if (searchdirec == 3){
			stg->BackLevel(searchAreaX, searchAreaY, chara->status->x + (searchAreaX - chara->status->areaXOA) * 16.0, chara->status->z, chara->status->widthdefault, chara->status->height, chara->status->z, topographyZEB, topographyZEF);
			if (searchAreaY - 1 < 1 || ceiling < topographyZEB + chara->status->height * 2.0 || topographyZEB - topographyZEF > mostHeight || connectNum >= 0){
			}else{		//出口取得
				if (startExitX == -1){
					startExitX = searchAreaX;
					startExitY = searchAreaY - 1;
				}
				endExitX = searchAreaX;
				endExitY = searchAreaY - 1;
			}
			if (searchAreaX + 1 > stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject] - 1){
				searchdirec = 0;	//右方向
				turnOn = true;
			}else{
				++searchAreaX;
			}
		}
		if (startAreaX == searchAreaX && startAreaY == searchAreaY && !turnOn){
			vector<short>::iterator it = searchAirObject.begin();
			searchAirObject.erase(it);
			if (!searchAirObject.empty() && startExitX == -1){
				targetAirObject = searchAirObject.front();
				searchdirec = 1;	//左方向
				startAreaX = stg->AirObjectX[targetAirObject];
				startAreaY = stg->AirObjectY[targetAirObject];
				searchAreaX = startAreaX;
				searchAreaY = startAreaY;
			}else{
				break;
			}
		}
	}while (true);
	
	DWORD nowTime = timeGetTime();
	ceilingTimeGetTime = nowTime - beforeTime;
	
	//第二目標確定
	if (startExitX == -1){
		return false;
	}else{
		secondTargetOn = true;
		rnd = (int)(rand() * (abs(startAreaX - startExitX) * 16 + abs(startAreaY - startExitY) * 4 + abs(startAreaX - endExitX) * 16 + abs(startAreaY - endExitY) * 4) / (1.0 + RAND_MAX));
		if (rnd >= abs(startAreaX - startExitX) * 16 + abs(startAreaY - startExitY) * 4){
			secondTargetAreaX = startExitX;
			secondTargetAreaY = startExitY;
		}else{
			secondTargetAreaX = endExitX;
			secondTargetAreaY = endExitY;
		}
		if (targetZ < chara->status->z) secondTargetZ = targetZ;
		else secondTargetZ = chara->status->z;
		
//	char chaa[20];
//	char chaaa[20];
//	sprintf(chaaa, "枠　%d", secondTargetAreaX);
//	sprintf(chaa, "手前　%d", secondTargetAreaY);
//	MessageBox(NULL,chaa,chaaa,MB_OK);
		return true;
	}
}


//壁捜査
void COMAction::WallSearch(
		byte walldirec,
		int startAreaX,
		int startAreaY,
		double startX,
		double startY,
		double startZ,
		double targetX,
		double targetY,
		double targetZ,
		double targetWidth,
		double targetHeight,
		double mostHeight,
		double mostLength
	)
{
	DWORD beforeTime = timeGetTime();
	wallTimeGetTime = 0;
	
	byte searchdirec;	//0:右、1:左、2:手前、3:奥、4:追加
	int chipNum = 0;
	int anotherchipNum = 0;
	int searchAreaX;
	int searchAreaY;
	walloutOn = false;
	anotherwalloutOn = false;
	secondTargetOn = false;
	bool backOn;  //引き返しがあるか
	int loopnum = 0;
	
	
	if (walldirec == 0){		//右壁
		for (int i = 0;i < 2;i++){
			searchAreaX = startAreaX;
			searchAreaY = startAreaY;
			if (i == 0) searchdirec = 2;	//手前方向から
			else searchdirec = 3;	//奥方向
			backOn = false;
			while (true){
				loopnum++;
				ceiling = (double)(stg->TopographyCeilingNow(searchAreaX, searchAreaY, startZ, chara->status->height) * 2);
				//手前方向
				if (searchdirec == 2){
					if (ceiling < targetZ + chara->status->height * 2.0) stg->FrontLevel(searchAreaX, searchAreaY, startX + (searchAreaX - startAreaX) * 16.0, startZ, chara->status->widthdefault, chara->status->height, startZ, topographyZEB, topographyZEF);
					else stg->FrontLevel(searchAreaX, searchAreaY, startX + (searchAreaX - startAreaX) * 16.0, startZ, chara->status->widthdefault, chara->status->height, targetZ, topographyZEB, topographyZEF);
					if (i == 0) chipNum++;
					else anotherchipNum++;
					if (searchAreaY + 1 >= stg->topographyDepth - 1){
						walloutOn = true;
						break;
					}else if (ceiling < topographyZEF + chara->status->height * 2.0 || topographyZEF - topographyZEB > mostHeight){
						searchdirec = 1;	//左方向へ変更
					}else{
						searchdirec = 0;	//右方向
						searchAreaY++;
					}
				//奥方向
				}else if (searchdirec == 3){
					if (ceiling < targetZ + chara->status->height * 2.0) stg->BackLevel(searchAreaX, searchAreaY, startX + (searchAreaX - startAreaX) * 16.0, startZ, chara->status->widthdefault, chara->status->height, startZ, topographyZEB, topographyZEF);
					else stg->BackLevel(searchAreaX, searchAreaY, startX + (searchAreaX - startAreaX) * 16.0, startZ, chara->status->widthdefault, chara->status->height, targetZ, topographyZEB, topographyZEF);
					if (i == 0) chipNum++;
					else anotherchipNum++;
					if (searchAreaY - 1 < 1){
						walloutOn = true;
						break;
					}else if (ceiling < topographyZEB + chara->status->height * 2.0 || topographyZEB - topographyZEF > mostHeight){
						searchdirec = 1;	//左方向へ変更
					}else{
						searchdirec = 0;	//右方向
						searchAreaY--;
					}
				//左方向
				}else if (searchdirec == 1){
					if (ceiling < targetZ + chara->status->height * 2.0) stg->LeftLevel(searchAreaX, searchAreaY, startY + (searchAreaY - startAreaY) * 4.0, startZ, chara->status->height, startZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					else stg->LeftLevel(searchAreaX, searchAreaY, startY + (searchAreaY - startAreaY) * 4.0, startZ, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					if (i == 0) chipNum++;
					else anotherchipNum++;
					if (searchAreaX - 1 < 0){
						walloutOn = true;
						break;
					}else if (ceiling < topographyZEL + chara->status->height * 2.0 || topographyZEL - topographyZER > mostHeight){
						walloutOn = true;
						break;
					}else{
						if (i == 0) searchdirec = 2;	//手前方向
						else searchdirec = 3;	//奥方向
						searchAreaX--;
						backOn = true;
					}
				//右方向
				}else if (searchdirec == 0){
					if (ceiling < targetZ + chara->status->height * 2.0) stg->RightLevel(searchAreaX, searchAreaY, startY + (searchAreaY - startAreaY) * 4.0, startZ, chara->status->height, startZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					else stg->RightLevel(searchAreaX, searchAreaY, startY + (searchAreaY - startAreaY) * 4.0, startZ, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					if (i == 0) chipNum++;
					else anotherchipNum++;
					if (searchAreaX + 1 >= stg->topographyWidth){
						walloutOn = true;
						break;
					}else if (ceiling < topographyZER + chara->status->height * 2.0 || topographyZER - topographyZEL > mostHeight){
						if (i == 0) searchdirec = 2;	//手前方向
						else searchdirec = 3;	//奥方向
					}else{		//第二目標確定
						secondTargetOn = true;
						if (!backOn) searchAreaX++;
						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
//						if (anotherchipNum < chipNum || walloutOn){
						if (i == 0 || walloutOn || rnd == 0){
							secondTargetAreaX = searchAreaX;
							secondTargetAreaY = searchAreaY;
							secondTargetZ = startZ;
						}
						break;
					}
				}
			}
		}
	}else if (walldirec == 1){		//左壁
		for (int i = 0;i < 2;i++){
			searchAreaX = startAreaX;
			searchAreaY = startAreaY;
			if (i == 0) searchdirec = 2;	//手前方向から
			else searchdirec = 3;	//奥方向
			backOn = false;
			while (true){
				loopnum++;
				ceiling = (double)(stg->TopographyCeilingNow(searchAreaX, searchAreaY, startZ, chara->status->height) * 2);
				//手前方向
				if (searchdirec == 2){
					if (ceiling < targetZ + chara->status->height * 2.0) stg->FrontLevel(searchAreaX, searchAreaY, startX + (searchAreaX - startAreaX) * 16.0, startZ, chara->status->widthdefault, chara->status->height, startZ, topographyZEB, topographyZEF);
					else stg->FrontLevel(searchAreaX, searchAreaY, startX + (searchAreaX - startAreaX) * 16.0, startZ, chara->status->widthdefault, chara->status->height, targetZ, topographyZEB, topographyZEF);
					if (i == 0) chipNum++;
					else anotherchipNum++;
					if (searchAreaY + 1 >= stg->topographyDepth - 1){
						walloutOn = true;
						break;
					}else if (ceiling < topographyZEF + chara->status->height * 2.0 || topographyZEF - topographyZEB > mostHeight){
						searchdirec = 0;	//右方向へ変更
					}else{
						searchdirec = 1;	//左方向
						searchAreaY++;
					}
				//奥方向
				}else if (searchdirec == 3){
					if (ceiling < targetZ + chara->status->height * 2.0) stg->BackLevel(searchAreaX, searchAreaY, startX + (searchAreaX - startAreaX) * 16.0, startZ, chara->status->widthdefault, chara->status->height, startZ, topographyZEB, topographyZEF);
					else stg->BackLevel(searchAreaX, searchAreaY, startX + (searchAreaX - startAreaX) * 16.0, startZ, chara->status->widthdefault, chara->status->height, targetZ, topographyZEB, topographyZEF);
					if (i == 0) chipNum++;
					else anotherchipNum++;
					if (searchAreaY - 1 < 1){
						walloutOn = true;
						break;
					}else if (ceiling < topographyZEB + chara->status->height * 2.0 || topographyZEB - topographyZEF > mostHeight){
						searchdirec = 0;	//右方向へ変更
					}else{
						searchdirec = 1;	//左方向
						searchAreaY--;
					}
				//右方向
				}else if (searchdirec == 0){
					if (ceiling < targetZ + chara->status->height * 2.0) stg->RightLevel(searchAreaX, searchAreaY, startY + (searchAreaY - startAreaY) * 4.0, startZ, chara->status->height, startZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					else stg->RightLevel(searchAreaX, searchAreaY, startY + (searchAreaY - startAreaY) * 4.0, startZ, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					if (i == 0) chipNum++;
					else anotherchipNum++;
					if (searchAreaX + 1 >= stg->topographyWidth){
						walloutOn = true;
						break;
					}else if (ceiling < topographyZER + chara->status->height * 2.0 || topographyZER - topographyZEL > mostHeight){
						walloutOn = true;
						break;
					}else{
						if (i == 0) searchdirec = 2;	//手前方向
						else searchdirec = 3;	//奥方向
						searchAreaX++;
						backOn = true;
					}
				//左方向
				}else if (searchdirec == 1){
					if (ceiling < targetZ + chara->status->height * 2.0) stg->LeftLevel(searchAreaX, searchAreaY, startY + (searchAreaY - startAreaY) * 4.0, startZ, chara->status->height, startZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					else stg->LeftLevel(searchAreaX, searchAreaY, startY + (searchAreaY - startAreaY) * 4.0, startZ, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					if (i == 0) chipNum++;
					else anotherchipNum++;
					if (searchAreaX - 1 < 0){
						walloutOn = true;
						break;
					}else if (ceiling < topographyZEL + chara->status->height * 2.0 || topographyZEL - topographyZER > mostHeight){
						if (i == 0) searchdirec = 2;	//手前方向
						else searchdirec = 3;	//奥方向
					}else{		//第二目標確定
						secondTargetOn = true;
						if (!backOn) searchAreaX--;
						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (i == 0 || walloutOn || rnd == 0){
							secondTargetAreaX = searchAreaX;
							secondTargetAreaY = searchAreaY;
							secondTargetZ = startZ;
						}
						break;
					}
				}
			}
		}
	}else if (walldirec == 2){		//手前壁
		for (int i = 0;i < 2;i++){
			searchAreaX = startAreaX;
			searchAreaY = startAreaY;
			if (i == 0) searchdirec = 0;	//右方向から
			else searchdirec = 1;	//左方向
			backOn = false;
			while (true){
				loopnum++;
				ceiling = (double)(stg->TopographyCeilingNow(searchAreaX, searchAreaY, startZ, chara->status->height) * 2);
				//右方向
				if (searchdirec == 0){
					if (ceiling < targetZ + chara->status->height * 2.0) stg->RightLevel(searchAreaX, searchAreaY, startY + (searchAreaY - startAreaY) * 4.0, startZ, chara->status->height, startZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					else stg->RightLevel(searchAreaX, searchAreaY, startY + (searchAreaY - startAreaY) * 4.0, startZ, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					if (i == 0) chipNum++;
					else anotherchipNum++;
					if (searchAreaX + 1 >= stg->topographyWidth){
						walloutOn = true;
						break;
					}else if (ceiling < topographyZER + chara->status->height * 2.0 || topographyZER - topographyZEL > mostHeight){
						searchdirec = 3;	//奥方向へ変更
					}else{
						searchdirec = 2;	//手前方向
						searchAreaX++;
					}
				//左方向
				}else if (searchdirec == 1){
					if (ceiling < targetZ + chara->status->height * 2.0) stg->LeftLevel(searchAreaX, searchAreaY, startY + (searchAreaY - startAreaY) * 4.0, startZ, chara->status->height, startZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					else stg->LeftLevel(searchAreaX, searchAreaY, startY + (searchAreaY - startAreaY) * 4.0, startZ, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					if (i == 0) chipNum++;
					else anotherchipNum++;
					if (searchAreaX - 1 < 0){
						walloutOn = true;
						break;
					}else if (ceiling < topographyZEL + chara->status->height * 2.0 || topographyZEL - topographyZER > mostHeight){
						searchdirec = 3;	//奥方向へ変更
					}else{
						searchdirec = 2;	//手前方向
						searchAreaX--;
					}
				//奥方向
				}else if (searchdirec == 3){
					if (ceiling < targetZ + chara->status->height * 2.0) stg->BackLevel(searchAreaX, searchAreaY, startX + (searchAreaX - startAreaX) * 16.0, startZ, chara->status->widthdefault, chara->status->height, startZ, topographyZEB, topographyZEF);
					else stg->BackLevel(searchAreaX, searchAreaY, startX + (searchAreaX - startAreaX) * 16.0, startZ, chara->status->widthdefault, chara->status->height, targetZ, topographyZEB, topographyZEF);
					if (i == 0) chipNum++;
					else anotherchipNum++;
					if (searchAreaY - 1 < 1){
						walloutOn = true;
						break;
					}else if (ceiling < topographyZEB + chara->status->height * 2.0 || topographyZEB - topographyZEF > mostHeight){
						walloutOn = true;
						break;
					}else{
						if (i == 0) searchdirec = 0;	//右方向
						else searchdirec = 1;	//左方向
						searchAreaY--;
						backOn = true;
					}
				//手前方向
				}else if (searchdirec == 2){
					if (ceiling < targetZ + chara->status->height * 2.0) stg->FrontLevel(searchAreaX, searchAreaY, startX + (searchAreaX - startAreaX) * 16.0, startZ, chara->status->widthdefault, chara->status->height, startZ, topographyZEB, topographyZEF);
					else stg->FrontLevel(searchAreaX, searchAreaY, startX + (searchAreaX - startAreaX) * 16.0, startZ, chara->status->widthdefault, chara->status->height, targetZ, topographyZEB, topographyZEF);
					if (i == 0) chipNum++;
					else anotherchipNum++;
					if (searchAreaY + 1 >= stg->topographyDepth - 1){
						walloutOn = true;
						break;
					}else if (ceiling < topographyZEF + chara->status->height * 2.0 || topographyZEF - topographyZEB > mostHeight){
						if (i == 0) searchdirec = 0;	//右方向
						else searchdirec = 1;	//左方向
					}else{		//第二目標確定
						secondTargetOn = true;
						if (!backOn) searchAreaY++;
						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (i == 0 || walloutOn || rnd == 0){
							secondTargetAreaX = searchAreaX;
							secondTargetAreaY = searchAreaY;
							secondTargetZ = startZ;
						}
						break;
					}
				}
			}
		}
	}else if (walldirec == 3){		//奥壁
		for (int i = 0;i < 2;i++){
			searchAreaX = startAreaX;
			searchAreaY = startAreaY;
			if (i == 0) searchdirec = 0;	//右方向から
			else searchdirec = 1;	//左方向
			backOn = false;
			while (true){
				loopnum++;
				ceiling = (double)(stg->TopographyCeilingNow(searchAreaX, searchAreaY, startZ, chara->status->height) * 2);
				//右方向
				if (searchdirec == 0){
					if (ceiling < targetZ + chara->status->height * 2.0) stg->RightLevel(searchAreaX, searchAreaY, startY + (searchAreaY - startAreaY) * 4.0, startZ, chara->status->height, startZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					else stg->RightLevel(searchAreaX, searchAreaY, startY + (searchAreaY - startAreaY) * 4.0, startZ, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					if (i == 0) chipNum++;
					else anotherchipNum++;
					if (searchAreaX + 1 >= stg->topographyWidth){
						walloutOn = true;
						break;
					}else if (ceiling < topographyZER + chara->status->height * 2.0 || topographyZER - topographyZEL > mostHeight){
						searchdirec = 2;	//手前方向
					}else{
						searchdirec = 3;	//奥方向へ変更
						searchAreaX++;
					}
				//左方向
				}else if (searchdirec == 1){
					if (ceiling < targetZ + chara->status->height * 2.0) stg->LeftLevel(searchAreaX, searchAreaY, startY + (searchAreaY - startAreaY) * 4.0, startZ, chara->status->height, startZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					else stg->LeftLevel(searchAreaX, searchAreaY, startY + (searchAreaY - startAreaY) * 4.0, startZ, chara->status->height, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					if (i == 0) chipNum++;
					else anotherchipNum++;
					if (searchAreaX - 1 < 0){
						walloutOn = true;
						break;
					}else if (ceiling < topographyZEL + chara->status->height * 2.0 || topographyZEL - topographyZER > mostHeight){
						searchdirec = 2;	//手前方向
					}else{
						searchdirec = 3;	//奥方向へ変更
						searchAreaX--;
					}
				//手前方向
				}else if (searchdirec == 2){
					if (ceiling < targetZ + chara->status->height * 2.0) stg->FrontLevel(searchAreaX, searchAreaY, startX + (searchAreaX - startAreaX) * 16.0, startZ, chara->status->widthdefault, chara->status->height, startZ, topographyZEB, topographyZEF);
					else stg->FrontLevel(searchAreaX, searchAreaY, startX + (searchAreaX - startAreaX) * 16.0, startZ, chara->status->widthdefault, chara->status->height, targetZ, topographyZEB, topographyZEF);
					if (i == 0) chipNum++;
					else anotherchipNum++;
					if (searchAreaY + 1 >= stg->topographyDepth - 1){
						walloutOn = true;
						break;
					}else if (ceiling < topographyZEF + chara->status->height * 2.0 || topographyZEF - topographyZEB > mostHeight){
						walloutOn = true;
						break;
					}else{
						if (i == 0) searchdirec = 0;	//右方向
						else searchdirec = 1;	//左方向
						searchAreaY++;
						backOn = true;
					}
				//奥方向
				}else if (searchdirec == 3){
					if (ceiling < targetZ + chara->status->height * 2.0) stg->BackLevel(searchAreaX, searchAreaY, startX + (searchAreaX - startAreaX) * 16.0, startZ, chara->status->widthdefault, chara->status->height, startZ, topographyZEB, topographyZEF);
					else stg->BackLevel(searchAreaX, searchAreaY, startX + (searchAreaX - startAreaX) * 16.0, startZ, chara->status->widthdefault, chara->status->height, targetZ, topographyZEB, topographyZEF);
					if (i == 0) chipNum++;
					else anotherchipNum++;
					if (searchAreaY - 1 < 1){
						walloutOn = true;
						break;
					}else if (ceiling < topographyZEB + chara->status->height * 2.0 || topographyZEB - topographyZEF > mostHeight){
						if (i == 0) searchdirec = 0;	//右方向
						else searchdirec = 1;	//左方向
					}else{		//第二目標確定
						secondTargetOn = true;
						if (!backOn) searchAreaY--;
						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (i == 0 || walloutOn || rnd == 0){
//							if (searchAreaX > chara->status->areaXOA) searchAreaX++;
//							else if (searchAreaX < chara->status->areaXOA) searchAreaX--;
							secondTargetAreaX = searchAreaX;
							secondTargetAreaY = searchAreaY;
							secondTargetZ = startZ;
						}
						break;
					}
				}
			}
		}
	}
	
	//天井に囲まれてる場合天井からの脱出
	if (!secondTargetOn){
		int airObject = -1;
		int targetAirObject = -1;
		bool topOn = false;
		bool targetTopOn = false;
		connect.clear();			//空中地形の接続
		searchAirObject.clear();
		searchconnect.clear();			//空中地形の接続
		short connectNum;
		int targetAreaX;
		int targetAreaXL;
		int targetAreaXR;
		int targetAreaY;
		double targetTopographyZ;
		if (targetX + targetWidth >= 0.0) targetAreaX = (int)((targetX + targetWidth) / 16) + stg->outsideLeft;
		else targetAreaX = (int)((targetX + targetWidth) / 16.0) + stg->outsideLeft - 1;
		if (targetX >= 0.0) targetAreaXL = (int)(targetX / 16) + stg->outsideLeft;
		else targetAreaXL = (int)((targetX) / 16.0) + stg->outsideLeft - 1;
		if (targetX + targetWidth * 2.0 >= 0.0) targetAreaXR = (int)((targetX + targetWidth * 2.0) / 16) + stg->outsideLeft;
		else targetAreaXR = (int)((targetX + targetWidth * 2.0) / 16.0) + stg->outsideLeft - 1;
		if (stg->topographyDepth * 4.0 - 0.0 >= 406.0 - targetY) targetAreaY = stg->topographyDepth - (int)((406.0 - targetY) / 4.0) - 1;
		else targetAreaY = -1;
		
		
		//天井判定
		for (int i = 0;i < stg->AirObjectX.size();i++){
			if (chara->status->areaXRA >= stg->AirObjectX[i] && chara->status->areaXLA < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] && 
			chara->status->areaYA >= stg->AirObjectY[i] && chara->status->areaYA < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i]){
				airObject = i;
				if (chara->status->z + chara->status->height * 2.0 >= (double)(stg->AirObjectZ[i] * 2)) topOn = true;
				else topOn = false;
			}
			if (targetAreaXR >= stg->AirObjectX[i] && targetAreaXL < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] && 
			targetAreaY >= stg->AirObjectY[i] && targetAreaY < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i]){
				targetAirObject = i;
				if (targetZ + targetHeight * 2.0 >= (double)(stg->AirObjectZ[i] * 2)) targetTopOn = true;
				else targetTopOn = false;
			}
		}
		
		//天井になければ終了
		if (airObject != -1){
			
			//経路チェックで再度ここへ来た場合、もう一つの出口へ行かせる
			if (mostshortCall && ((startAreaX == startExitX && startAreaY == startExitY) || (startAreaX == endExitX && startAreaY == endExitY))){
				if (startAreaX == startExitX && startAreaY == startExitY){
					secondTargetAreaX = endExitX;
					secondTargetAreaY = endExitY;
				}else if (startAreaX == endExitX && startAreaY == endExitY){
					secondTargetAreaX = startExitX;
					secondTargetAreaY = startExitY;
				}
	//		char chaa[200];
	//		char chaaa[200];
	//		sprintf(chaaa, "枠　%d　%d", secondTargetAreaX, (int)(secondTargetOn));
	//		sprintf(chaa, "手前　%d　%d　%d", secondTargetAreaY, (int)(mostshortCall), (int)(mostshortCall));
	//		MessageBox(NULL,chaa,chaaa,MB_OK);
				return;
			}
		
			//接続判定
			for (int i = 0;i < stg->AirObjectX.size();i++) connect.push_back(false);
			connect[airObject] = true;
			searchAirObject.push_back(airObject);
			do {
				loopnum++;
				for (int i = 0;i < stg->AirObjectX.size();i++){
					if (!connect[i] && 
					stg->topogAirObjectHeight[searchAirObject.front()][0].size() + stg->AirObjectX[searchAirObject.front()] + 2 > stg->AirObjectX[i] && stg->AirObjectX[searchAirObject.front()] - 2 < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] && 
					stg->topogAirObjectHeight[searchAirObject.front()].size() + stg->AirObjectY[searchAirObject.front()] > stg->AirObjectY[i] && stg->AirObjectY[searchAirObject.front()] < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i] && 
					(double)(stg->AirObjectZ[searchAirObject.front()] * 2) + chara->status->height * 2.0 > (double)(stg->AirObjectZ[i] * 2) && (double)(stg->AirObjectZ[searchAirObject.front()] * 2) < (double)(stg->AirObjectZ[i] * 2) + chara->status->height * 2.0){
						searchAirObject.push_back(i);
						connect[i] = true;
					}
				}
				vector<short>::iterator it = searchAirObject.begin();
				searchAirObject.erase(it);
			}while (!searchAirObject.empty());
			
			startAreaX = chara->status->areaXOA;
			startAreaY = chara->status->areaYA;
		
			//はみ出し修正
			if (startAreaX < stg->AirObjectX[airObject]) startAreaX = stg->AirObjectX[airObject];
			else if (startAreaX > stg->topogAirObjectHeight[airObject][0].size() + stg->AirObjectX[airObject] - 1) startAreaX = stg->topogAirObjectHeight[airObject][0].size() + stg->AirObjectX[airObject] - 1;
			
			
			//最寄出口捜査
			int exitX;
			int exitY;
			byte searchdirec;	//0:右、1:左、2:手前、3:奥、4:追加
			if (startAreaX - stg->AirObjectX[airObject] < stg->topogAirObjectHeight[airObject][0].size() + stg->AirObjectX[airObject] - startAreaX) exitX = startAreaX - stg->AirObjectX[airObject];
			else exitX = stg->topogAirObjectHeight[airObject][0].size() + stg->AirObjectX[airObject] - startAreaX;
			if (startAreaY - stg->AirObjectY[airObject] < stg->topogAirObjectHeight[airObject].size() + stg->AirObjectY[airObject] - startAreaY) exitY = startAreaY - stg->AirObjectY[airObject];
			else exitY = stg->topogAirObjectHeight[airObject].size() + stg->AirObjectY[airObject] - startAreaY;
			
			//出口横
			if (exitX <= exitY){
				//出口左
				if (startAreaX - stg->AirObjectX[airObject] < stg->topogAirObjectHeight[airObject][0].size() + stg->AirObjectX[airObject] - 1 - startAreaX){
					searchAreaX = stg->AirObjectX[airObject];
					searchdirec = 1;
				//出口右
				}else{
					searchAreaX = stg->topogAirObjectHeight[airObject][0].size() + stg->AirObjectX[airObject] - 1;
					searchdirec = 0;
				}
				searchAreaY = startAreaY;
			//出口縦
			}else{
				searchAreaX = startAreaX;
				//出口奥
				if (startAreaY - stg->AirObjectY[airObject] < stg->topogAirObjectHeight[airObject].size() + stg->AirObjectY[airObject] - 1 - startAreaY){
					searchAreaY = stg->AirObjectY[airObject];
					searchdirec = 3;
				//出口手前
				}else{
					searchAreaY = stg->topogAirObjectHeight[airObject].size() + stg->AirObjectY[airObject] - 1;
					searchdirec = 2;
				}
			}
			
			startAreaX = searchAreaX;
			startAreaY = searchAreaY;
			startExitX = -1;
			startExitY = -1;
			endExitX = -1;
			endExitY = -1;
			searchAirObject.clear();
			searchAirObject.push_back(airObject);
			for (int i = 0;i < stg->AirObjectX.size();i++) searchconnect.push_back(false);
			searchconnect[airObject] = true;
			bool turnOn;
			do {
				loopnum++;
				ceiling = (double)(stg->TopographyCeilingNow(searchAreaX, searchAreaY, chara->status->z, chara->status->height) * 2);
				connectNum = -1;
				turnOn = false;
				//接続チェック
				int connectX;
				for (int i = 0;i < stg->AirObjectX.size();i++){
					if (searchdirec == 0){	//右
						if (connect[i] && i != airObject && 
						searchAreaX + 1 >= stg->AirObjectX[i] - 1 && searchAreaX + 1 < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] + 1 && 
						searchAreaY >= stg->AirObjectY[i] && searchAreaY < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i]){
							if (searchAreaX + 1 < stg->AirObjectX[i]) connectX = 0;
							else if (searchAreaX + 1 >= stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i]) connectX = stg->topogAirObjectHeight[i][0].size() - 1;
							else connectX = searchAreaX + 1 - stg->AirObjectX[i];
							if (stg->topogAirObjectHeight[i][searchAreaY - stg->AirObjectY[i]][connectX - stg->AirObjectX[i]] + stg->AirObjectZ[i] < chara->status->topographyZ + mostHeight) connectNum = i;
						}
					}else if (searchdirec == 1){	//左
						if (connect[i] && i != airObject && 
						searchAreaX - 1 >= stg->AirObjectX[i] - 1 && searchAreaX - 1 < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] + 1 && 
						searchAreaY >= stg->AirObjectY[i] && searchAreaY < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i]){
							if (searchAreaX - 1 < stg->AirObjectX[i]) connectX = 0;
							else if (searchAreaX - 1 >= stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i]) connectX = stg->topogAirObjectHeight[i][0].size() - 1;
							else connectX = searchAreaX - 1 - stg->AirObjectX[i];
							if (stg->topogAirObjectHeight[i][searchAreaY - stg->AirObjectY[i]][connectX - stg->AirObjectX[i]] + stg->AirObjectZ[i] < chara->status->topographyZ + mostHeight) connectNum = i;
						}
					}else if (searchdirec == 2){	//手前
						if (connect[i] && i != airObject && 
						searchAreaX >= stg->AirObjectX[i] - 1 && searchAreaX < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] + 1 && 
						searchAreaY + 1 >= stg->AirObjectY[i] && searchAreaY + 1 < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i]){
							if (searchAreaX < stg->AirObjectX[i]) connectX = 0;
							else if (searchAreaX >= stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i]) connectX = stg->topogAirObjectHeight[i][0].size() - 1;
							else connectX = searchAreaX - stg->AirObjectX[i];
							if (stg->topogAirObjectHeight[i][searchAreaY + 1 - stg->AirObjectY[i]][connectX - stg->AirObjectX[i]] + stg->AirObjectZ[i] < chara->status->topographyZ + mostHeight) connectNum = i;
						}
					}else if (searchdirec == 3){	//奥
						if (connect[i] && i != airObject && 
						searchAreaX >= stg->AirObjectX[i] - 1 && searchAreaX < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] + 1 && 
						searchAreaY - 1 >= stg->AirObjectY[i] && searchAreaY - 1 < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i]){
							if (searchAreaX < stg->AirObjectX[i]) connectX = 0;
							else if (searchAreaX >= stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i]) connectX = stg->topogAirObjectHeight[i][0].size() - 1;
							else connectX = searchAreaX - stg->AirObjectX[i];
							if (stg->topogAirObjectHeight[i][searchAreaY - 1 - stg->AirObjectY[i]][connectX - stg->AirObjectX[i]] + stg->AirObjectZ[i] < chara->status->topographyZ + mostHeight) connectNum = i;
						}
					}
				}
				if (connectNum >= 0 && !searchconnect[connectNum]){
					searchAirObject.push_back(connectNum);
					searchconnect[connectNum] = true;
				}
	//		char chaa[200];
	//		char chaaa[200];
	//		sprintf(chaaa, "枠　%d　%d", searchAreaX, airObject);
	//		sprintf(chaa, "手前　%d　%d", searchAreaY, searchdirec);
	//		if (connectNum < 0) MessageBox(NULL,chaa,chaaa,MB_OK);
				//右方向
				if (searchdirec == 0){
					stg->RightLevel(searchAreaX, searchAreaY, chara->status->y + (searchAreaY - chara->status->areaYA) * 4.0, chara->status->z, chara->status->height, chara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					if (searchAreaX + 2 >= stg->topographyWidth || ceiling < topographyZER + chara->status->height * 2.0 || topographyZER - topographyZEL > mostHeight || connectNum >= 0){
					}else{		//出口取得
						if (startExitX == -1){
							startExitX = searchAreaX + 2;
							startExitY = searchAreaY;
						}
						endExitX = searchAreaX + 2;
						endExitY = searchAreaY;
					}
					if (searchAreaY + 1 > stg->topogAirObjectHeight[airObject].size() + stg->AirObjectY[airObject] - 1){
						searchdirec = 2;	//手前方向
						turnOn = true;
					}else{
						++searchAreaY;
					}
				//手前方向
				}else if (searchdirec == 2){
					stg->FrontLevel(searchAreaX, searchAreaY, chara->status->x + (searchAreaX - chara->status->areaXOA) * 16.0, chara->status->z, chara->status->widthdefault, chara->status->height, chara->status->z, topographyZEB, topographyZEF);
					if (searchAreaY + 1 >= stg->topographyDepth - 1 || ceiling < topographyZEF + chara->status->height * 2.0 || topographyZEF - topographyZEB > mostHeight || connectNum >= 0){
					}else{		//出口取得
						if (startExitX == -1){
							startExitX = searchAreaX;
							startExitY = searchAreaY + 1;
						}
						endExitX = searchAreaX;
						endExitY = searchAreaY + 1;
					}
					if (searchAreaX - 1 < stg->AirObjectX[airObject]){
						searchdirec = 1;	//左方向
						turnOn = true;
					}else{
						--searchAreaX;
					}
				//左方向
				}else if (searchdirec == 1){
					stg->LeftLevel(searchAreaX, searchAreaY, chara->status->y + (searchAreaY - chara->status->areaYA) * 4.0, chara->status->z, chara->status->height, chara->status->z, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					if (searchAreaX - 2 < 0 || ceiling < topographyZEL + chara->status->height * 2.0 || topographyZEL - topographyZER > mostHeight || connectNum >= 0){
					}else{		//出口取得
						if (startExitX == -1){
							startExitX = searchAreaX - 2;
							startExitY = searchAreaY;
						}
						endExitX = searchAreaX - 2;
						endExitY = searchAreaY;
					}
					if (searchAreaY - 1 < stg->AirObjectY[airObject]){
						searchdirec = 3;	//奥方向
						turnOn = true;
					}else{
						--searchAreaY;
					}
				//奥方向
				}else if (searchdirec == 3){
					stg->BackLevel(searchAreaX, searchAreaY, chara->status->x + (searchAreaX - chara->status->areaXOA) * 16.0, chara->status->z, chara->status->widthdefault, chara->status->height, chara->status->z, topographyZEB, topographyZEF);
					if (searchAreaY - 1 < 1 || ceiling < topographyZEB + chara->status->height * 2.0 || topographyZEB - topographyZEF > mostHeight || connectNum >= 0){
					}else{		//出口取得
						if (startExitX == -1){
							startExitX = searchAreaX;
							startExitY = searchAreaY - 1;
						}
						endExitX = searchAreaX;
						endExitY = searchAreaY - 1;
					}
					if (searchAreaX + 1 > stg->topogAirObjectHeight[airObject][0].size() + stg->AirObjectX[airObject] - 1){
						searchdirec = 0;	//右方向
						turnOn = true;
					}else{
						++searchAreaX;
					}
				}
				if (startAreaX == searchAreaX && startAreaY == searchAreaY && !turnOn){
					vector<short>::iterator it = searchAirObject.begin();
					searchAirObject.erase(it);
					if (!searchAirObject.empty() && startExitX == -1){
						airObject = searchAirObject.front();
						searchdirec = 1;	//左方向
						startAreaX = stg->AirObjectX[airObject];
						startAreaY = stg->AirObjectY[airObject];
						searchAreaX = startAreaX;
						searchAreaY = startAreaY;
					}else{
						break;
					}
				}
			}while (true);
			
			//出口確定
			if (startExitX == -1){
			}else{
				secondTargetOn = true;
				rnd = (int)(rand() * (abs(startAreaX - startExitX) * 16 + abs(startAreaY - startExitY) * 4 + abs(startAreaX - endExitX) * 16 + abs(startAreaY - endExitY) * 4) / (1.0 + RAND_MAX));
				if (rnd >= abs(startAreaX - startExitX) * 16 + abs(startAreaY - startExitY) * 4){
					secondTargetAreaX = startExitX;
					secondTargetAreaY = startExitY;
				}else{
					secondTargetAreaX = endExitX;
					secondTargetAreaY = endExitY;
				}
				if (topOn) secondTargetZ = (double)(stg->topogHeight[secondTargetAreaY][secondTargetAreaX] * 2);
				else secondTargetZ = (double)(stg->AirObjectZ[airObject] * 2);
	//	char chaa[200];
	//	char chaaa[200];
	//	sprintf(chaaa, "枠　%d　%d　%d", startExitX, startExitY, (int)(secondTargetOn));
	//	sprintf(chaa, "手前　%d　%d　%d", endExitX, endExitY, (int)(mostshortCall));
	//	MessageBox(NULL,chaa,chaaa,MB_OK);
			}
		
		
		//相手が天井範囲にいる場合
		}else if (targetAirObject != -1){
			//接続判定
			for (int i = 0;i < stg->AirObjectX.size();i++) connect.push_back(false);
			connect[targetAirObject] = true;
			searchAirObject.push_back(targetAirObject);
			do {
				loopnum++;
				for (int i = 0;i < stg->AirObjectX.size();i++){
					if (!connect[i] && 
					stg->topogAirObjectHeight[searchAirObject.front()][0].size() + stg->AirObjectX[searchAirObject.front()] + 2 > stg->AirObjectX[i] && stg->AirObjectX[searchAirObject.front()] - 2 < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] && 
					stg->topogAirObjectHeight[searchAirObject.front()].size() + stg->AirObjectY[searchAirObject.front()] > stg->AirObjectY[i] && stg->AirObjectY[searchAirObject.front()] < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i] && 
					(double)(stg->AirObjectZ[searchAirObject.front()] * 2) + chara->status->height * 2.0 > (double)(stg->AirObjectZ[i] * 2) && (double)(stg->AirObjectZ[searchAirObject.front()] * 2) < (double)(stg->AirObjectZ[i] * 2) + chara->status->height * 2.0){
						searchAirObject.push_back(i);
						connect[i] = true;
					}
				}
				vector<short>::iterator it = searchAirObject.begin();
				searchAirObject.erase(it);
			}while (!searchAirObject.empty());
			
			//はみ出し修正
			if (targetAreaX < stg->AirObjectX[targetAirObject]) targetAreaX = stg->AirObjectX[targetAirObject];
			else if (targetAreaX > stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject] - 1) targetAreaX = stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject] - 1;

			//目標の入口ランダム捜査
			rnd = (int)(rand() * 4 / (1.0 + RAND_MAX));
			//入口左
			if (rnd == 0){
				searchAreaX = stg->AirObjectX[targetAirObject] - 1;
				searchAreaY = targetAreaY;
				searchdirec = 0;
			//入口右
			}else if (rnd == 1){
				searchAreaX = stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject];
				searchAreaY = targetAreaY;
				searchdirec = 1;
			//入口奥
			}else if (rnd == 2){
				searchAreaX = targetAreaX;
				searchAreaY = stg->AirObjectY[targetAirObject] - 1;
				searchdirec = 2;
			//入口手前
			}else{
				searchAreaX = targetAreaX;
				searchAreaY = stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject];
				searchdirec = 3;
			}
			
			if (searchAreaX < 0 || searchAreaX >= stg->topographyWidth || searchAreaY < 1 || searchAreaY >= stg->topographyDepth - 1) return;
			
			
			//他の天井との接続
//			bool otherconnect = false;
//			for (int i = 0;i < stg->AirObjectX.size();i++){
//				if (connect[i] && i != targetAirObject && 
//				searchAreaX >= stg->AirObjectX[i] - 1 && searchAreaX < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] + 1 && 
//				searchAreaY >= stg->AirObjectY[i] && searchAreaY < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i]){
//					otherconnect = true;
//				}
//			}
			
//	char chaa[200];
//	char chaaa[200];
//	sprintf(chaaa, "枠　targetAreaX %d　targetAreaY %d　searchAreaX %d　searchAreaY %d　searchdirec %d face %d　party %d", targetAreaX, targetAreaY, searchAreaX, searchAreaY, searchdirec, chara->status->facedefault, chara->status->party);
//	sprintf(chaa, "手前　secondTargetAreaX %d　secondTargetAreaY %d　secondTargetZ %fd　%d　%d", secondTargetAreaX, secondTargetAreaY, secondTargetZ, (int)(secondTargetOn), (int)(mostshortCall));
//	MessageBox(NULL,chaa,chaaa,MB_OK);
			
			//入口全調査
			int startAreaX = searchAreaX;
			int startAreaY = searchAreaY;
			searchAirObject.clear();
			searchAirObject.push_back(targetAirObject);
			for (int i = 0;i < stg->AirObjectX.size();i++) searchconnect.push_back(false);
			searchconnect[targetAirObject] = true;
			bool entranceOn = false;
			do {
				loopnum++;
				connectNum = -1;
				//接続チェック
				for (int i = 0;i < stg->AirObjectX.size();i++){
					if (connect[i] && i != targetAirObject && 
					searchAreaX >= stg->AirObjectX[i] - 1 && searchAreaX < stg->topogAirObjectHeight[i][0].size() + stg->AirObjectX[i] + 1 && 
					searchAreaY >= stg->AirObjectY[i] && searchAreaY < stg->topogAirObjectHeight[i].size() + stg->AirObjectY[i]){
						connectNum = i;
					}
				}
				if (connectNum >= 0 && !searchconnect[connectNum]){
					searchAirObject.push_back(connectNum);
					searchconnect[connectNum] = true;
				}
				if (searchdirec == 0){		//右方向へ進入から
					stg->RightLevel(searchAreaX, searchAreaY, targetY + (searchAreaY - targetAreaY) * 4.0, targetZ, targetHeight, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					if ((!targetTopOn && topographyZEL + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZER - topographyZEL > mostHeight || searchAreaX < 0 || connectNum >= 0){
						if (searchAreaX < 0 || ++searchAreaY > stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject] - 1){
							searchdirec = 3;	//奥方向
							searchAreaX = stg->AirObjectX[targetAirObject];
							searchAreaY = stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject];
						}
					}else{
						entranceOn = true;
						break;
					}
				}else if (searchdirec == 3){		//奥方向へ進入から
					stg->BackLevel(searchAreaX, searchAreaY, targetX + (searchAreaX - targetAreaX) * 16.0, targetZ, targetWidth, targetHeight, targetZ, topographyZEB, topographyZEF);
					if ((!targetTopOn && topographyZEF + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEB - topographyZEF > mostHeight || searchAreaY >= stg->topographyDepth - 1 || connectNum >= 0){
						if (searchAreaY >= stg->topographyDepth - 1 || ++searchAreaX > stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject] - 1){
							searchdirec = 1;	//左方向
							searchAreaX = stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject];
							searchAreaY = stg->topogAirObjectHeight[targetAirObject].size() + stg->AirObjectY[targetAirObject] - 1;
						}
					}else{
						entranceOn = true;
						break;
					}
				}else if (searchdirec == 1){		//左方向へ進入から
					stg->LeftLevel(searchAreaX, searchAreaY, targetY + (searchAreaY - targetAreaY) * 4.0, targetZ, targetHeight, targetZ, topographyZEL, topographyZER, topographyZELW, topographyZERW);
					if ((!targetTopOn && topographyZER + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEL - topographyZER > mostHeight || searchAreaX >= stg->topographyWidth || connectNum >= 0){
						if (searchAreaX >= stg->topographyWidth || --searchAreaY < stg->AirObjectY[targetAirObject]){
							searchdirec = 2;	//手前方向
							searchAreaX = stg->topogAirObjectHeight[targetAirObject][0].size() + stg->AirObjectX[targetAirObject] - 1;
							searchAreaY = stg->AirObjectY[targetAirObject] - 1;
						}
					}else{
						entranceOn = true;
						break;
					}
				}else if (searchdirec == 2){		//手前方向へ進入から
					stg->FrontLevel(searchAreaX, searchAreaY, targetX + (searchAreaX - targetAreaX) * 16.0, targetZ, targetWidth, targetHeight, targetZ, topographyZEB, topographyZEF);
					if ((!targetTopOn && topographyZEB + chara->status->height * 2.0 > (double)(stg->AirObjectZ[targetAirObject] * 2)) || topographyZEF - topographyZEB > mostHeight || searchAreaY < 1 || connectNum >= 0){
						if (searchAreaY < 1 || --searchAreaX < stg->AirObjectX[targetAirObject]){
							searchdirec = 0;	//右方向
							searchAreaX = stg->AirObjectX[targetAirObject] - 1;
							searchAreaY = stg->AirObjectY[targetAirObject];
						}
					}else{
						entranceOn = true;
						break;
					}
				}
				if (startAreaX == searchAreaX && startAreaY == searchAreaY){
					vector<short>::iterator it = searchAirObject.begin();
					searchAirObject.erase(it);
					if (!searchAirObject.empty()){
						targetAirObject = searchAirObject.front();
						searchdirec = 0;	//右方向
						startAreaX = stg->AirObjectX[targetAirObject] - 1;
						startAreaY = stg->AirObjectY[targetAirObject];
						searchAreaX = startAreaX;
						searchAreaY = startAreaY;
					}else{
						break;
					}
				}
			}while (true);
			if (!entranceOn) return;
			secondTargetOn = true;
			secondTargetAreaX = searchAreaX;
			secondTargetAreaY = searchAreaY;
			if (targetTopOn) secondTargetZ = (double)(stg->AirObjectZ[airObject] * 2) - targetHeight * 2.0 - 2.0;
			else secondTargetZ = (double)(stg->AirObjectZ[airObject] * 2);
		}
	}
	
	
	
	DWORD nowTime = timeGetTime();
	wallTimeGetTime = nowTime - beforeTime;
	
/*
	char chaa[200];
	char chaaa[200];
	sprintf(chaaa, "枠　%d", secondTargetAreaX);
	sprintf(chaa, "手前　%d", secondTargetAreaY);
	MessageBox(NULL,chaa,chaaa,MB_OK);
*/
}


void COMAction::CourseGet(
		int areaX,
		int areaY,
		double topographyZ,
		int areaXT,
		int areaYT,
		double topographyZT
	)
{
	int areaXNow = areaX;
	int areaYNow = areaY;
	double zNow = topographyZ;
	courseX.clear();
	courseY.clear();
	bool courseXOn = true;
	bool courseYOn = true;
	double TopographyHeightNow;
	while (areaXNow == areaXT && areaYNow == areaYT){
		TopographyHeightNow = (double)(stg->TopographyHeightNow(areaXT + 1, areaYNow, zNow, chara->status->height) * 2);
		if (TopographyHeightNow - zNow <= mostDushJumpHeight){
			areaXNow += 1;
			courseX.push_back(areaXNow);
			courseY.push_back(areaYNow);
			if (TopographyHeightNow < mostDushJumpHeight){
			}
		}
	}
}


void COMAction::Text(
		CText2D &m_Text			//テキスト
	)
{
	// テキストを描画する前に呼び出す。
	m_Text.Begin();
	
	// テキストを描画する。
/*	m_Text.Draw(300, 410, 0xff7777ff, "otherChara.size() = %d", otherChara.size());
	m_Text.Draw(300, 420, 0xff7777ff, "wallTime = %d", wallTime);
	m_Text.Draw(300, 430, 0xff7777ff, "activeTime = %d", activeTime);
	m_Text.Draw(300, 440, 0xff7777ff, "tacticsTime = %d", tacticsTime);
	m_Text.Draw(300, 450, 0xff7777ff, "GuardType = %d", GuardType);
	m_Text.Draw(300, 460, 0xff7777ff, "thisRnd = %d", thisRnd);
	m_Text.Draw(300, 470, 0xff7777ff, "ATTACK = %d", COMData[ATTACK + emotion]);
	m_Text.Draw(450, 400, 0xff7777ff, "tactics = %d", tactics);
	m_Text.Draw(450, 410, 0xff7777ff, "actionPattern = %d", actionPattern);
	m_Text.Draw(450, 420, 0xff7777ff, "movePattern = %d", movePattern);
	m_Text.Draw(450, 440, 0xff7777ff, "emotion = %d", emotion);
	m_Text.Draw(400, 350 + chara->status->party * 15, 0xff7777ff, "moveMode[%d] = %d", chara->status->party, moveMode);
	m_Text.Draw(500, 350 + chara->status->party * 15, 0xff7777ff, "moveTime[%d] = %d", chara->status->party, moveTime);
	m_Text.Draw(400, 380 + chara->status->party * 15, 0xff7777ff, "wallXTime[%d] = %d", chara->status->party, wallXTime);
	m_Text.Draw(400, 410 + chara->status->party * 15, 0xff7777ff, "jumpMode[%d] = %d", chara->status->party, jumpMode);
*/	m_Text.Draw(400, 210 + chara->status->party * 15, 0xff7777ff, "tactics[%d] = %d", chara->status->party, tactics);
	m_Text.Draw(500, 210 + chara->status->party * 15, 0xff7777ff, "actionPattern[%d] = %d", chara->status->party, actionPattern);
/*	m_Text.Draw(450, 170, 0xff7777ff, "TARGET = %d", COMData[TARGET + emotion]);
	m_Text.Draw(450, 180, 0xff7777ff, "targetTime = %d", targetTime);
	m_Text.Draw(450, 190, 0xff7777ff, "targetChara = %d", targetChara);
	m_Text.Draw(450, 200, 0xff7777ff, "wallXOn = %d", wallXOn);
	m_Text.Draw(450, 210, 0xff7777ff, "RELATIONSHIP = %d", COMData[RELATIONSHIP + emotion]);
	m_Text.Draw(450, 220, 0xff7777ff, "TAKE = %d", COMData[TAKE + emotion]);
	m_Text.Draw(450, 230, 0xff7777ff, "%s", (LPCTSTR)COMDataName.c_str());
*/	if (chara->status->party >= 0){
//		m_Text.Draw(450, 210, 0xffffff00, "ttt = %d", ttt);
		m_Text.Draw(450, 430, 0xff7777ff, "attackPattern = %d", attackPattern);
	}
/*	for (int i = 0;i < COMData.size();i++){
		m_Text.Draw(0 + i * 15, 0, 0xff00ffff, "%d", COMData[i]);
	}
*/	// テキストを描画した後に呼び出す。
	m_Text.End();
}

COMAction::~COMAction()
{
	chara->inpc->x = 0;
	chara->inpc->xPush = 0;
	chara->inpc->xPull = 0;
	chara->inpc->y = 0;
	chara->inpc->yPush = 0;
	chara->inpc->yPull = 0;
	chara->inpc->xBack = 0;
	chara->inpc->xBackPush = 0;
	chara->inpc->xBackPull = 0;
	chara->inpc->yBack = 0;
	chara->inpc->yBackPush = 0;
	chara->inpc->yBackPull = 0;
	chara->inpc->punch = 0;
	chara->inpc->punchPush = 0;
	chara->inpc->punchPull = 0;
	chara->inpc->kick = 0;
	chara->inpc->kickPush = 0;
	chara->inpc->kickPull = 0;
	chara->inpc->start = 0;								// スタート情報を取得
	chara->inpc->startPush = 0;							// スタート情報を取得
	chara->inpc->startPull = 0;							// スタート情報を取得
	chara->inpc->select = 0;								// セレクト情報を取得
	chara->inpc->selectPush = 0;							// セレクト情報を取得
	chara->inpc->selectPull = 0;							// セレクト情報を取得
	for (int i = 0;i < chara->inpc->special.size();i++){
		chara->inpc->special[i] = 0;
	}
	for (int i = 0;i < chara->inpc->specialPush.size();i++){
		chara->inpc->specialPush[i] = 0;
	}
	for (int i = 0;i < chara->inpc->specialPull.size();i++){
		chara->inpc->specialPull[i] = 0;
	}
	if (spchas) delete spchas;
}



//====================================================================
//			Family クラスの実装
//====================================================================
Family::Family(
		int EventNum,	//イベント番号
		vector<short> BossNum,	//ボスデータ格納
		vector<byte> BattleNum,	//戦闘有無データ格納
		int moveSpeed,		//移動速さ
		int familyNum,	//一家番号格納
		vector<byte> FamilyData,	//一家データ格納
		string FamilyDataName,		//一家の名前データ
		vector<string> FollowerDataName,	//雑魚の名前データ格納
		int MovePattern,	//移動タイプ、0:追撃、1:逃走、2:ランダム
		vector<int> FirstMeetSpeech,	//初対面セリフ格納
		vector<int> AfterMeetSpeech,	//２回目以降セリフ格納
		vector<int> WinSpeech,			//勝利時セリフ格納
		vector<int> LoseSpeech,		//敗北時セリフ格納
		vector<int> SelectSpeech,		//選択セリフ格納
		vector<int> ConfirmSpeech,		//選択確認セリフ格納
		int ConfirmOnSpeech,	//選択確認セリフ条件格納
		vector<int> SelectOnceSpeech,		//再選択セリフ格納
		vector<int> YesSpeech,			//承諾セリフ格納
		vector<int> NoSpeech,			//拒否セリフ格納
		StringChara *stcha,		//文字
		Speech *spc,			//台詞データ
		int BGMNum,			//ＢＧＭ番号
		int processNum		//ストーリープロセス番号
	)
{
	this->EventNum = EventNum;
	this->familyNum = familyNum;
	this->moveSpeed = moveSpeed;
	this->BossNum = BossNum;
	this->BattleNum = BattleNum;
	this->FamilyData = FamilyData;
	this->FamilyDataName = FamilyDataName;
	this->FollowerDataName = FollowerDataName;
	this->MovePattern = MovePattern;
	this->FirstMeetSpeech = FirstMeetSpeech;
	this->AfterMeetSpeech = AfterMeetSpeech;
	this->WinSpeech = WinSpeech;
	this->LoseSpeech = LoseSpeech;
	this->SelectSpeech = SelectSpeech;
	this->ConfirmSpeech = ConfirmSpeech;
	this->ConfirmOnSpeech = ConfirmOnSpeech;
	this->SelectOnceSpeech = SelectOnceSpeech;
	this->YesSpeech = YesSpeech;
	this->NoSpeech = NoSpeech;
	this->stcha = stcha;
	this->spc = spc;
	this->BGMNum = BGMNum;
	this->processNum = processNum;
	speechNum = 0;
	meetOn = false;
	moveCount = 0;
	moveOn = false;
	deleteCall = false;
}

void Family::Count( 	//カウント進める
	)
{
	//移動発生カウント
	moveCount++;
	moveOn = false;
	if ((moveSpeed == 0 && moveCount == 3840) || 	//遅い
	(moveSpeed == 1 && moveCount == 2880) || 	//やや遅い
	(moveSpeed == 2 && moveCount == 1920) || 	//遅い
	(moveSpeed == 3 && moveCount == 1440) || 	//やや遅い
	(moveSpeed == 4 && moveCount == 960) || 	//普通
	(moveSpeed == 5 && moveCount == 720) || 	//やや速い
	(moveSpeed == 6 && moveCount == 360)){	//速い
		moveCount = 0;
		moveOn = true;
	}
}
