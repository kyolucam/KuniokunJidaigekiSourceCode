//====================================================================
//			CScreenStage クラス
//--------------------------------------------------------------------
//	処理内容 : ステージの処理
//	ﾌｧｲﾙ名	 : ScreenStage.cpp
//	作成者	 : Copyright(C) 2003 ※※ ※※
//====================================================================

#pragma	once

//====================================================================
//			プリコンパイル済みヘッダの使用
//====================================================================
#include	"..\Header\StdAfx.h"


//====================================================================
//			ヘッダファイルのインクルード
//====================================================================
#pragma warning(disable:4786)  // VisualC++6.0の警告対策
#include <set>
using namespace std;
#include	"..\Header\Screen.h"
/*#include	<d3dx9.h>
#include	<dxerr9.h> 
#include	<dinput.h>
#include	<dmusici.h>
*/
//====================================================================
//			CScreenStage クラスの実装
//====================================================================


//持ち物表示処理
void CScreenStage::ItemShow(void)
{
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int x = 0;
	int y = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	if (pageNumX < playerNum){
		xPush = inpc[pageNumX]->xPush;
		yPush = inpc[pageNumX]->yPush;
		x = inpc[pageNumX]->x;
		y = inpc[pageNumX]->y;
		punchPush = inpc[pageNumX]->punchPush;
		startPush = inpc[pageNumX]->startPush;
	}else{
		for (int i = 0;i < playerNum;i++){
			if (inpc[i]->xPush > 0){
				xPush = 1;
				inputEnd = true;
			}else if (inpc[i]->xPush < 0){
				xPush = -1;
				inputEnd = true;
			}
			if (inpc[i]->yPush > 0){
				yPush = 1;
				inputEnd = true;
			}else if (inpc[i]->yPush < 0){
				yPush = -1;
				inputEnd = true;
			}
			if (inpc[i]->x > 0){
				x = 1;
				inputEnd = true;
			}else if (inpc[i]->x < 0){
				x = -1;
				inputEnd = true;
			}
			if (inpc[i]->y > 0){
				y = 1;
				inputEnd = true;
			}else if (inpc[i]->y < 0){
				y = -1;
				inputEnd = true;
			}
			if (inpc[i]->punchPush > 0){
				punchPush = 1;
				inputEnd = true;
			}
			if (inpc[i]->startPush > 0){
				startPush = 1;
				inputEnd = true;
			}
			if (inputEnd) break; 
		}
	}
	for (int i = 0;i < playerNum;i++){
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
		}
	}
	
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->party == pageNumX + 1) thisChara = chara[i];
	}
	
	//メニュー実行
	if (tradeFlow == 0){
		if (xPush > 0) menuCursorX++;
		else if (xPush < 0) menuCursorX--;
		if (menuCursorX > 3) menuCursorX--;
		else if (menuCursorX < 0) menuCursorX++;
		else if (xPush != 0) sound[23]->play(false);
		if (thisChara->status->partyStatus->item.size() > 0){
			if (guidanceOn){
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				if (menuCursorY >= thisChara->status->partyStatus->item.size()) menuCursorY = thisChara->status->partyStatus->item.size() - 1;
				str = il->Explanation(thisChara->status->partyStatus->item[menuCursorY]);
				if (str.find("ひっさつわざのしょ") != string::npos){
					str.append("　　");
					str.append(etc->SpecialCommand(thisChara->status->partyStatus->item[menuCursorY] - 300));
				}
				string stnull = "";
				spchal.push_back(new SpeakChara(stcha[0], str, stnull));
				speakCount[0] = 500 / (speakSpeed + 1);
			}
			if (yPush > 0) menuCursorY++;
			else if (yPush < 0) menuCursorY--;
			
			if (y > 0 && yPushCount < 32) yPushCount++;
			else if (y < 0 && yPushCount > -32) yPushCount--;
			else if (y == 0) yPushCount = 0;
			if (yPushCount == 32){
				menuCursorY++;
				yPushCount -= 4;
				sound[23]->play(false);
			}else if (yPushCount == -32){
				menuCursorY--;
				yPushCount += 4;
				sound[23]->play(false);
			}
			if (menuCursorY < 0) menuCursorY++;
			else if (menuCursorY >= thisChara->status->partyStatus->item.size()) menuCursorY--;
			else if (yPush != 0) sound[23]->play(false);
			if (yPush != 0 || yPushCount == 28 || yPushCount == -28){	//アイテム解説
				if (spchas[0]) delete spchas[0];
				spchas[0] = NULL;
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				str = il->Explanation(thisChara->status->partyStatus->item[menuCursorY]);
				if (str.find("ひっさつわざのしょ") != string::npos){
					str.append("　　");
					str.append(etc->SpecialCommand(thisChara->status->partyStatus->item[menuCursorY] - 300));
				}
				string stnull = "";
				spchal.push_back(new SpeakChara(stcha[0], str, stnull));
				speakCount[0] = 500 / (speakSpeed + 1);
			}
		}
		guidanceOn = false;
		if (kickPush > 0){
			Menu = 2;
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
			for (int i = 0;i < chara.size();i++){
				if (chara[i]->status->party >= 1){
					if (chara[i]->status->eStatus > chara[i]->status->eMStatus) chara[i]->status->eStatus = chara[i]->status->eMStatus;
					if (chara[i]->status->sStatus > chara[i]->status->sMStatus) chara[i]->status->sStatus = chara[i]->status->sMStatus;
				}
			}
			bgms[0]->stop();
			if (bgms[0]) delete bgms[0];
			bgms[0] = NULL;
			sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
			sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			if (spchas[0]) delete spchas[0];
			spchas[0] = NULL;
			speakCount[0] = 0;
		}else if (punchPush > 0){
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
			if (thisChara->status->partyStatus->item.size() > 0){
				if (menuCursorX == 0 && !thisChara->status->partyStatus->equipment[menuCursorY]){		//アイテム使用
					tradeFlow = 1;
					str = thisChara->status->charaName;
					str.append("は　");
					str.append(il->itemNarration[thisChara->status->partyStatus->item[menuCursorY]]);
					delete spchas[0];
					spchas[0] = new SpeakChara(stcha[0], str);
					speakCount[0] = 500 / (speakSpeed + 1);
					sound[38]->play(false);
				}else if (menuCursorX == 1 && thisChara->status->partyStatus->equipment[menuCursorY]){		//アイテム外し
					tradeFlow = 6;
					str = thisChara->status->charaName;
					str.append("は　");
					str.append(il->itemName[thisChara->status->partyStatus->item[menuCursorY]]);
					str.append("を　はずした…");
					delete spchas[0];
					spchas[0] = new SpeakChara(stcha[0], str);
					speakCount[0] = 500 / (speakSpeed + 1);
					sound[33]->play(false);
				}else if (menuCursorX == 2 && !thisChara->status->partyStatus->equipment[menuCursorY] && playerNum + COMNum >= 2){		//アイテム譲渡
					tradeFlow = 3;
					menuCursorX = 0;
					sound[23]->play(false);
				}else if (menuCursorX == 3){		//アイテム捨て
					tradeFlow = 5;
					menuCursorX = 0;
					str = thisChara->status->charaName;
					str.append("は　");
					str.append(il->itemName[thisChara->status->partyStatus->item[menuCursorY]]);
					str.append("を　すてた…");
					delete spchas[0];
					spchas[0] = new SpeakChara(stcha[0], str);
					speakCount[0] = 500 / (speakSpeed + 1);
					sound[33]->play(false);
				}
			}
		}else if (selectPush > 0){
			if (spchas[0]) delete spchas[0];
			spchas[0] = NULL;
			pageNumX++;
			guidanceOn = true;
			sound[22]->play(false);
			if (pageNumX >= playerNum + COMNum){
				pageNumX = 0;
			}
		}
	}else if (tradeFlow == 1){		//アイテム使用
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
			tradeFlow = 2;
			if (thisChara->status->partyStatus->item[menuCursorY] == 151){	//効果が２倍
				bool efficacyDoubleOn = false;
				for (int i = 0;i < thisChara->status->partyStatus->equipment.size();i++){
					if (thisChara->status->partyStatus->equipment[i] && thisChara->status->partyStatus->item[i] == 151 && i != menuCursorY){
						efficacyDoubleOn = true;
					}
				}
				if (!efficacyDoubleOn){
					for (int i = 0;i < thisChara->status->partyStatus->equipment.size();i++){
						if (thisChara->status->partyStatus->equipment[i]){
							il->Remove(thisChara->status->partyStatus->item[i], thisChara->status, specialEfficacy);
						}
					}
				}
			}
			il->efficacyNarration.clear();
			if (il->itemEfficacy[thisChara->status->partyStatus->item[menuCursorY]] == 15){	//全員回復
				for (int i = 0;i < playerNum + COMNum;i++){
					for (int j = 0;j < chara.size();j++){
						if (chara[j]->status->party == i + 1){
							equipmentOn = il->Efficacy(enemyStatusOn, thisChara->status->partyStatus->item[menuCursorY], chara[j]->status, specialEfficacy);
						}
					}
				}
			}else{
				equipmentOn = il->Efficacy(enemyStatusOn, thisChara->status->partyStatus->item[menuCursorY], thisChara->status, specialEfficacy);
			}
			str = il->efficacyNarration.front();
			delete spchas[0];
			spchas[0] = new SpeakChara(stcha[0], str);
			speakCount[0] = 500 / (speakSpeed + 1);
			if (thisChara->status->partyStatus->item[menuCursorY] == 151){	//効果が２倍
				bool efficacyDoubleOn = false;
				for (int i = 0;i < thisChara->status->partyStatus->equipment.size();i++){
					if (thisChara->status->partyStatus->equipment[i] && thisChara->status->partyStatus->item[i] == 151 && i != menuCursorY){
						efficacyDoubleOn = true;
					}
				}
				if (!efficacyDoubleOn){
					for (int i = 0;i < thisChara->status->partyStatus->equipment.size();i++){
						if (thisChara->status->partyStatus->equipment[i]){
							il->Efficacy(enemyStatusOn, thisChara->status->partyStatus->item[i], thisChara->status, specialEfficacy);
						}
					}
				}
			}
		}
	}else if (tradeFlow == 2){		//アイテム効果
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
			vector<string>::iterator it2 = il->efficacyNarration.begin();
			il->efficacyNarration.erase(it2);
			if (il->efficacyNarration.empty()){
				tradeFlow = 0;
				if (!equipmentOn && il->itemEfficacy[thisChara->status->partyStatus->item[menuCursorY]] != 201 && il->itemEfficacy[thisChara->status->partyStatus->item[menuCursorY]] != 202 && il->itemEfficacy[thisChara->status->partyStatus->item[menuCursorY]] != 203 && il->itemEfficacy[thisChara->status->partyStatus->item[menuCursorY]] != 204){
					vector<short>::iterator it4 = thisChara->status->partyStatus->item.begin();
					int i = 0;
					while (it4 != thisChara->status->partyStatus->item.end())  // 末尾要素まで
					{
						if (i == menuCursorY){
							thisChara->status->partyStatus->item.erase(it4);
						}else{
							++it4;                 // イテレータを１つ進める
						}
						++i;
					}
					vector<bool>::iterator it3 = thisChara->status->partyStatus->equipment.begin();
					i = 0;
					while (it3 != thisChara->status->partyStatus->equipment.end())  // 末尾要素まで
					{
						if (i == menuCursorY){
							thisChara->status->partyStatus->equipment.erase(it3);
						}else{
							++it3;                 // イテレータを１つ進める
						}
						++i;
					}
				}else if (equipmentOn){
					thisChara->status->partyStatus->equipment[menuCursorY] = true;
				}
			}else{
				str = il->efficacyNarration.front();
				delete spchas[0];
				spchas[0] = new SpeakChara(stcha[0], str);
				speakCount[0] = 500 / (speakSpeed + 1);
			}
			//武器持ち込み処理
			if (thisChara->status->weaponCall && !thisChara->status->takeStatus){
				//配置
				int wNum = 0;
				for (int j = 0;j < chara.size();j++){
					if (chara[j]->status->weaponType >= 2) wNum++;
				}
				if (wNum < weaponMaxNum){
					chara.push_back(new Weapon(
						hdcSurface,
						we->hdcCompleteWeapon,			//色加工された完成品武器画像のデバイス
						hdcWeaponMask,			//色加工された完成品武マスク器画像のデバイス
						hdcWeaponBlack,				//武器ブラック画像のデバイス
						we->weaponbmp,		//武器画像データ構造体
						5,  			//キャラの識別
						thisChara->status->weaponCall,	 		//武器種類の識別
						thisChara->status->x,					//キャラのx座標
						thisChara->status->y,					//キャラのy座標
						thisChara->status->z,					//キャラのz座標
						topographyZ,		//地形情報
						1				//キャラの向き 0:左、1:右
					));
					thisChara->status->takeStatus = chara.back()->status;
					thisChara->status->takeWeaponType = chara.back()->status->weaponType;
					thisChara->status->takeType = 2;
					chara.back()->status->holdStatus = thisChara->status;
					chara.back()->status->holdType = 2;
					chara.back()->status->hitType = 12;
					chara.back()->dsp->holdStatus = thisChara->status;
					chara.back()->status->areaXLB = thisChara->status->areaXLB;
					chara.back()->status->areaXCB = thisChara->status->areaXCB;
					chara.back()->status->areaXRB = thisChara->status->areaXRB;
					chara.back()->status->areaYB = thisChara->status->areaYB;
					chara.back()->status->areaXOB = thisChara->status->areaXOB;
					chara.back()->status->areaXLA = thisChara->status->areaXLA;
					chara.back()->status->areaXCA = thisChara->status->areaXCA;
					chara.back()->status->areaXRA = thisChara->status->areaXRA;
					chara.back()->status->areaYA = thisChara->status->areaYA;
					chara.back()->status->areaXOA = thisChara->status->areaXOA;
					chara.back()->status->areaA = thisChara->status->areaA;
					chara.back()->status->x = thisChara->status->x;
					chara.back()->status->y = thisChara->status->y;
					chara.back()->status->z = thisChara->status->z;
					chara.back()->status->screenX = thisChara->status->screenX;
					chara.back()->status->topographyZ = thisChara->status->topographyZ;
					chara.back()->status->topographyZW = thisChara->status->topographyZW;
					chara.back()->status->topographyWidth = thisChara->status->topographyWidth;
					chara.back()->status->topographyDepth = thisChara->status->topographyDepth;
					//持ち上げ判定領域移動
					for (int i = 0;i < chara.size();i++){
						if (chara[i]->dsp) chara[i]->dsp->Move();
					}
					chara.back()->status->screenX += chara.back()->dsp->gapHoldx;
				}
				thisChara->status->weaponCall = 0;
			}
		}
	}else if (tradeFlow == 3){		//アイテム譲渡
		if (xPush > 0) menuCursorX++;
		else if (xPush < 0) menuCursorX--;
		if (menuCursorX >= playerNum + COMNum - 1) menuCursorX--;
		else if (menuCursorX < 0) menuCursorX++;
		else if (xPush != 0) sound[23]->play(false);
		if (kickPush > 0){
			tradeFlow = 0;
			menuCursorX = 2;
		}else if (punchPush > 0){
			bool transferOk = false;
			if (thisChara->status->party <= menuCursorX + 1){
				for (int i = 0;i < chara.size();i++){
					if (chara[i]->status->weaponType == 1 && chara[i]->status->party == menuCursorX + 2){
						if (chara[i]->status->partyStatus->item.size() < 16) transferOk = true;
					}
				}
			}else{
				for (int i = 0;i < chara.size();i++){
					if (chara[i]->status->weaponType == 1 && chara[i]->status->party == menuCursorX + 1){
						if (chara[i]->status->partyStatus->item.size() < 16) transferOk = true;
					}
				}
			}
			if (transferOk){
				tradeFlow = 4;
				str = thisChara->status->charaName;
				str.append("は　");
				if (thisChara->status->party <= menuCursorX + 1){
					for (int i = 0;i < chara.size();i++){
						if (chara[i]->status->weaponType == 1 && chara[i]->status->party == menuCursorX + 2){
							str.append(chara[i]->status->charaName);
						}
					}
				}else{
					for (int i = 0;i < chara.size();i++){
						if (chara[i]->status->weaponType == 1 && chara[i]->status->party == menuCursorX + 1){
							str.append(chara[i]->status->charaName);
						}
					}
				}
				str.append("に　");
				str.append(il->itemName[thisChara->status->partyStatus->item[menuCursorY]]);
				str.append("を　わたした…");
				sound[39]->play(false);
			}else{
				str = "";
				if (thisChara->status->party <= menuCursorX + 1){
					for (int i = 0;i < chara.size();i++){
						if (chara[i]->status->weaponType == 1 && chara[i]->status->party == menuCursorX + 2){
							str.append(chara[i]->status->charaName);
						}
					}
				}else{
					for (int i = 0;i < chara.size();i++){
						if (chara[i]->status->weaponType == 1 && chara[i]->status->party == menuCursorX + 1){
							str.append(chara[i]->status->charaName);
						}
					}
				}
				str.append("は　もちものが　いっぱいです…");
			}
			delete spchas[0];
			spchas[0] = new SpeakChara(stcha[0], str);
			speakCount[0] = 500 / (speakSpeed + 1);
		}
	}else if (tradeFlow == 4){		//アイテム譲渡中
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
			if (thisChara->status->party <= menuCursorX + 1){
				for (int i = 0;i < chara.size();i++){
					if (chara[i]->status->weaponType == 1 && chara[i]->status->party == menuCursorX + 2){
						chara[i]->status->partyStatus->item.push_back(thisChara->status->partyStatus->item[menuCursorY]);
						chara[i]->status->partyStatus->equipment.push_back(false);
					}
				}
			}else{
				for (int i = 0;i < chara.size();i++){
					if (chara[i]->status->weaponType == 1 && chara[i]->status->party == menuCursorX + 1){
						chara[i]->status->partyStatus->item.push_back(thisChara->status->partyStatus->item[menuCursorY]);
						chara[i]->status->partyStatus->equipment.push_back(false);
					}
				}
			}
			vector<short>::iterator it2 = thisChara->status->partyStatus->item.begin();
			int i = 0;
			while (it2 != thisChara->status->partyStatus->item.end())  // 末尾要素まで
			{
				if (i == menuCursorY){
					thisChara->status->partyStatus->item.erase(it2);
				}else{
					++it2;                 // イテレータを１つ進める
				}
				++i;
			}
			vector<bool>::iterator it3 = thisChara->status->partyStatus->equipment.begin();
			i = 0;
			while (it3 != thisChara->status->partyStatus->equipment.end())  // 末尾要素まで
			{
				if (i == menuCursorY){
					thisChara->status->partyStatus->equipment.erase(it3);
				}else{
					++it3;                 // イテレータを１つ進める
				}
				++i;
			}
			tradeFlow = 0;
			menuCursorX = 0;
		}
	}else if (tradeFlow == 5){		//アイテム捨て
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
			tradeFlow = 0;
			if (thisChara->status->partyStatus->equipment[menuCursorY]){
				if (thisChara->status->partyStatus->item[menuCursorY] == 151){	//効果が２倍
					bool efficacyDoubleOn = false;
					for (int i = 0;i < thisChara->status->partyStatus->equipment.size();i++){
						if (thisChara->status->partyStatus->equipment[i] && thisChara->status->partyStatus->item[i] == 151 && i != menuCursorY){
							efficacyDoubleOn = true;
						}
					}
					if (!efficacyDoubleOn){
						for (int i = 0;i < thisChara->status->partyStatus->equipment.size();i++){
							if (thisChara->status->partyStatus->equipment[i] && i != menuCursorY){
								il->Remove(thisChara->status->partyStatus->item[i], thisChara->status, specialEfficacy);
							}
						}
					}
				}
				//重複装備
				bool sameEquipmentOn = false;
				int sameEquipment;
				for (int i = 0;i < thisChara->status->partyStatus->equipment.size();i++){
					if (thisChara->status->partyStatus->equipment[i] && thisChara->status->partyStatus->item[i] == thisChara->status->partyStatus->item[menuCursorY] && i != menuCursorY){
						sameEquipmentOn = true;
						sameEquipment = i;
					}
				}
				il->Remove(thisChara->status->partyStatus->item[menuCursorY], thisChara->status, specialEfficacy);
				if (sameEquipmentOn){
					il->Remove(thisChara->status->partyStatus->item[sameEquipment], thisChara->status, specialEfficacy);
					il->Efficacy(enemyStatusOn, thisChara->status->partyStatus->item[sameEquipment], thisChara->status, specialEfficacy);
				}
				thisChara->status->partyStatus->equipment[menuCursorY] = false;
	//			if (spchas[0]) delete spchas[0];
	//			spchas[0] = NULL;
	//			speakCount[0] = 0;
				if (thisChara->status->partyStatus->item[menuCursorY] == 151){	//効果が２倍
					bool efficacyDoubleOn = false;
					for (int i = 0;i < thisChara->status->partyStatus->equipment.size();i++){
						if (thisChara->status->partyStatus->equipment[i] && thisChara->status->partyStatus->item[i] == 151 && i != menuCursorY){
							efficacyDoubleOn = true;
						}
					}
					if (!efficacyDoubleOn){
						for (int i = 0;i < thisChara->status->partyStatus->equipment.size();i++){
							if (thisChara->status->partyStatus->equipment[i]){
								il->Efficacy(enemyStatusOn, thisChara->status->partyStatus->item[i], thisChara->status, specialEfficacy);
							}
						}
					}
				}
			}
			vector<short>::iterator it2 = thisChara->status->partyStatus->item.begin();
			int i = 0;
			while (it2 != thisChara->status->partyStatus->item.end())  // 末尾要素まで
			{
				if (i == menuCursorY){
					thisChara->status->partyStatus->item.erase(it2);
				}else{
					++it2;                 // イテレータを１つ進める
				}
				++i;
			}
			vector<bool>::iterator it3 = thisChara->status->partyStatus->equipment.begin();
			i = 0;
			while (it3 != thisChara->status->partyStatus->equipment.end())  // 末尾要素まで
			{
				if (i == menuCursorY){
					thisChara->status->partyStatus->equipment.erase(it3);
				}else{
					++it3;                 // イテレータを１つ進める
				}
				++i;
			}
		}
	}else if (tradeFlow == 6){		//アイテム外し
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
			tradeFlow = 0;
			if (thisChara->status->partyStatus->item[menuCursorY] == 151){	//効果が２倍
				bool efficacyDoubleOn = false;
				for (int i = 0;i < thisChara->status->partyStatus->equipment.size();i++){
					if (thisChara->status->partyStatus->equipment[i] && thisChara->status->partyStatus->item[i] == 151 && i != menuCursorY){
						efficacyDoubleOn = true;
					}
				}
				if (!efficacyDoubleOn){
					for (int i = 0;i < thisChara->status->partyStatus->equipment.size();i++){
						if (thisChara->status->partyStatus->equipment[i] && i != menuCursorY){
							il->Remove(thisChara->status->partyStatus->item[i], thisChara->status, specialEfficacy);
						}
					}
				}
			}
			//重複装備
			bool sameEquipmentOn = false;
			int sameEquipment;
			for (int i = 0;i < thisChara->status->partyStatus->equipment.size();i++){
				if (thisChara->status->partyStatus->equipment[i] && thisChara->status->partyStatus->item[i] == thisChara->status->partyStatus->item[menuCursorY] && i != menuCursorY){
					sameEquipmentOn = true;
					sameEquipment = i;
				}
			}
			il->Remove(thisChara->status->partyStatus->item[menuCursorY], thisChara->status, specialEfficacy);
			if (sameEquipmentOn){
				il->Remove(thisChara->status->partyStatus->item[sameEquipment], thisChara->status, specialEfficacy);
				il->Efficacy(enemyStatusOn, thisChara->status->partyStatus->item[sameEquipment], thisChara->status, specialEfficacy);
			}
			thisChara->status->partyStatus->equipment[menuCursorY] = false;
//			if (spchas[0]) delete spchas[0];
//			spchas[0] = NULL;
//			speakCount[0] = 0;
			if (thisChara->status->partyStatus->item[menuCursorY] == 151){	//効果が２倍
				bool efficacyDoubleOn = false;
				for (int i = 0;i < thisChara->status->partyStatus->equipment.size();i++){
					if (thisChara->status->partyStatus->equipment[i] && thisChara->status->partyStatus->item[i] == 151 && i != menuCursorY){
						efficacyDoubleOn = true;
					}
				}
				if (!efficacyDoubleOn){
					for (int i = 0;i < thisChara->status->partyStatus->equipment.size();i++){
						if (thisChara->status->partyStatus->equipment[i]){
							il->Efficacy(enemyStatusOn, thisChara->status->partyStatus->item[i], thisChara->status, specialEfficacy);
						}
					}
				}
			}
		}
	}

	if (menuScreenX > -640 * pageNumX) menuScreenX -= 16;
	else if (menuScreenX < -640 * pageNumX) menuScreenX += 64;
	
	
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(27, 63, 95));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 80, 641, 401);

	string str;
	int followerNum = 0;
	int transfer = 0;
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->weaponType == 1 && chara[i]->status->party >= 0){
			int page;
			if (chara[i]->status->party > 0){
				page = chara[i]->status->party - 1;
			}else{
				page = followerNum + 4;
				followerNum++;
			}
/*			StretchBlt(
				hdcSurface, menuScreenX + page * 640, 80, statusMenubmp.bmWidth * 2, statusMenubmp.bmHeight * 2,
				hdcStatusMenu, 0, 0, statusMenubmp.bmWidth, statusMenubmp.bmHeight,
				SRCCOPY
			);
*/			str = "心　　　　　　の　もちもの　りすと　心";
			stcha[0]->Draw(hdcSurface, str, 160 + menuScreenX + page * 640, 96);
			str = chara[i]->status->charaName;
			stcha[0]->Draw(hdcSurface, str, 192 + menuScreenX + page * 640, 96);
			if (chara[i]->status->partyStatus->item.empty()){
				str = "なにもない";
				stcha[0]->Draw(hdcSurface, str, 160 + menuScreenX + page * 640, 144);
			}else{
				for (int j = 0;j < chara[i]->status->partyStatus->item.size();j++){
					if (j < 8){
						str = il->itemName[chara[i]->status->partyStatus->item[j]];
						stcha[0]->Draw(hdcSurface, str, 160 + menuScreenX + page * 640, 144 + 32 * j);
						if (chara[i]->status->partyStatus->equipment[j]){
							str = "心";
							stcha[0]->Draw(hdcSurface, str, 144 + menuScreenX + page * 640, 144 + 32 * j);
						}
					}else{
						str = il->itemName[chara[i]->status->partyStatus->item[j]];
						stcha[0]->Draw(hdcSurface, str, 352 + menuScreenX + page * 640, -112 + 32 * j);
						if (chara[i]->status->partyStatus->equipment[j]){
							str = "心";
							stcha[0]->Draw(hdcSurface, str, 336 + menuScreenX + page * 640, -112 + 32 * j);
						}
					}
				}
			}
			if (tradeFlow == 0 || tradeFlow == 3){
				if (chara[i]->status->partyStatus->item.size() > 0){
					if (page == pageNumX){
						if (cursorCount >= 16){
							if (page < 4){
								if (page < playerNum){
									if (page == 0) str = "1P";
									else if (page == 1) str = "2P";
									else if (page == 2) str = "3P";
									else if (page == 3) str = "4P";
								}else{
									str = "Co";
								}
								if (menuCursorY < 8){
									stcha[0]->Draw(hdcSurface, str, 128 + menuScreenX + 640 * page, 144 + menuCursorY * 32);
								}else{
									stcha[0]->Draw(hdcSurface, str, 320 + menuScreenX + 640 * page, -112 + menuCursorY * 32);
								}
							}
						}
					}
				}
			}
			if (tradeFlow == 3 || tradeFlow == 4){		//アイテム譲渡選択
				if (page != thisChara->status->party - 1){
					if (page < playerNum){
						if (page == 0) str = "１Ｐ";
						else if (page == 1) str = "２Ｐ";
						else if (page == 2) str = "３Ｐ";
						else if (page == 3) str = "４Ｐ";
					}else{
						if (page - playerNum == 0) str = "１Ｃ";
						else if (page - playerNum == 1) str = "２Ｃ";
						else if (page - playerNum == 2) str = "３Ｃ";
						else if (page - playerNum == 3) str = "４Ｃ";
					}
					if (chara[i]->status->partyStatus->item.size() < 16) stcha[0]->Draw(hdcSurface, str, 112 + 128 * transfer, 448);
					else stcha[1]->Draw(hdcSurface, str, 112 + 128 * transfer, 448);
					transfer++;
				}
			}
		}
	}
	if (tradeFlow != 3 && tradeFlow != 4){
		str = "つかう　　　　　はずす　　　　　わたす　　　　　すてる";
		stcha[0]->Draw(hdcSurface, str, 112, 448);
	}
	if (tradeFlow == 0 || tradeFlow == 3){
		if (cursorCount >= 16){
			str = "＞";
			stcha[0]->Draw(hdcSurface, str, 96 + 128 * menuCursorX, 448);
		}
	}
	if (spchas[0]){
		spchas[0]->ShortSpeakDraw(hdcSurface, speakSpeed, 0, 0);
		if (speakCount[0] == 0){
			delete spchas[0];
			spchas[0] = NULL;
		}
	}


	vector<SpeakChara*>::iterator it2 = spchal.begin();
	int i = 0;
	while (it2 != spchal.end())  // 末尾要素まで
	{
		spchal[i]->LongSpeakDraw(hdcSurface, speakSpeed, 0);
		if (speakCount[0] == 0){
			delete spchal[i];
			spchal.erase(it2);
		}else{
			++it2;                 // イテレータを１つ進める
			++i;
		}
	}


	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;


	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}

//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());
}


//ステータス表示処理
void CScreenStage::StatusShow(void)
{
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int x = 0;
	int yPush = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	for (int i = 0;i < playerNum;i++){
		if (inpc[i]->xPush > 0){
			xPush = 1;
			inputEnd = true;
		}else if (inpc[i]->xPush < 0){
			xPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->x > 0){
			x = 1;
			inputEnd = true;
		}else if (inpc[i]->x < 0){
			x = -1;
			inputEnd = true;
		}
		if (inpc[i]->yPush > 0){
			yPush = 1;
			inputEnd = true;
		}else if (inpc[i]->yPush < 0){
			yPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->punchPush > 0){
			punchPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->startPush > 0){
			startPush = 1;
			inputEnd = true;
		}
		if (inputEnd) break; 
	}
	string str1;
	string str2;
	if (tradeFlow == 0){
		if (kickPush > 0){
			Menu = 2;
			tradeFlow = 0;
			vector<SpeakChara*>::iterator it2 = spchaq.begin();
			int i = 0;
			while (it2 != spchaq.end())  // 末尾要素まで
			{
				delete spchaq[i];
				spchaq.erase(it2);
			}
			bgms[0]->stop();
			if (bgms[0]) delete bgms[0];
			bgms[0] = NULL;
			sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
			sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			statusDown.clear();
		}else if (selectPush > 0){
			pageNumX++;
			sound[22]->play(false);
			if (enemyStatusOn){
				if (pageNumX >= 8){
					pageNumX = 0;
				}
			}else{
				if (pageNumX >= 4){
					pageNumX = 0;
				}
			}
		}else if (punchPush > 0){
			bool downOn = false;
			for (int i = 0;i < statusDown.size();i++){
				for (int j = 0;j < 10;j++){
					if (statusDown[i][j] != 0) downOn = true;
				}
			}
			if (downOn){
				tradeFlow = 1;
				menuCursorX = 0;
				str1 = "ほんとうに　すてーたすをさげますか？";
				str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
				spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				sound[23]->play(false);
			}
		}else if (specialEfficacy[8] == 2 && pageNumX < playerNum + COMNum){
			if (xPush > 0 || xPushCount == 8) statusDown[pageNumX][menuCursorY]++;
			else if (xPush < 0 || xPushCount == -8) statusDown[pageNumX][menuCursorY]--;
			if (statusDown[pageNumX][menuCursorY] > 0) statusDown[pageNumX][menuCursorY]--;
			else if (xPush != 0 || xPushCount == 8 || xPushCount == -8) sound[23]->play(false);
			if (yPush > 0) menuCursorY++;
			else if (yPush < 0) menuCursorY--;
			if (menuCursorY < 0) menuCursorY++;
			else if (menuCursorY >= 10) menuCursorY--;
			else if (yPush != 0) sound[23]->play(false);
			if (x > 0 && xPushCount < 8) xPushCount++;
			else if (x < 0 && xPushCount > -8) xPushCount--;
			else xPushCount = 0;
		}
	//確認
	}else if (tradeFlow == 1){
		if (xPush > 0) menuCursorX++;
		else if (xPush < 0) menuCursorX--;
		if (menuCursorX < 0) menuCursorX++;
		else if (menuCursorX >= 2) menuCursorX--;
		else if (xPush != 0) sound[23]->play(false);
		if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
			tradeFlow = 0;
			vector<SpeakChara*>::iterator it2 = spchaq.begin();
			int i = 0;
			while (it2 != spchaq.end())  // 末尾要素まで
			{
				delete spchaq[i];
				spchaq.erase(it2);
			}
		}else if (punchPush > 0 && menuCursorX == 0){
			for (int i = 0;i < chara.size();i++){
				if (chara[i]->status->weaponType == 1 && Menu != 2){
					int page;
					if (chara[i]->status->party > 0){
						page = chara[i]->status->party - 1;
						chara[i]->status->pBaseStatus += statusDown[page][0];
						chara[i]->status->kBaseStatus += statusDown[page][1];
						chara[i]->status->wBaseStatus += statusDown[page][2];
						chara[i]->status->tBaseStatus += statusDown[page][3];
						chara[i]->status->aBaseStatus += statusDown[page][4];
						chara[i]->status->jBaseStatus += statusDown[page][5];
						chara[i]->status->gBaseStatus += statusDown[page][6];
						chara[i]->status->hBaseStatus += statusDown[page][7];
						chara[i]->status->eBaseStatus += statusDown[page][8];
						chara[i]->status->sBaseStatus += statusDown[page][9];
						chara[i]->status->pStatus += statusDown[page][0];
						chara[i]->status->kStatus += statusDown[page][1];
						chara[i]->status->wStatus += statusDown[page][2];
						chara[i]->status->tStatus += statusDown[page][3];
						chara[i]->status->aStatus += statusDown[page][4];
						chara[i]->status->jStatus += statusDown[page][5];
						chara[i]->status->gStatus += statusDown[page][6];
						chara[i]->status->hStatus += statusDown[page][7];
						chara[i]->status->eMStatus += statusDown[page][8] * 2;
						chara[i]->status->sMStatus += statusDown[page][9] * 2;
					}
				}
			}
			Menu = 2;
			tradeFlow = 0;
			vector<SpeakChara*>::iterator it2 = spchaq.begin();
			int i = 0;
			while (it2 != spchaq.end())  // 末尾要素まで
			{
				delete spchaq[i];
				spchaq.erase(it2);
			}
			bgms[0]->stop();
			if (bgms[0]) delete bgms[0];
			bgms[0] = NULL;
			sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
			sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			statusDown.clear();
		}
	}
	
	if (menuScreenX > -640 * pageNumX) menuScreenX -= 16;
	else if (menuScreenX < -640 * pageNumX) menuScreenX += 64;
	
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(27, 63, 95));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 80, 641, 401);

	//ステータスメニュー描画
	string str;
	int followerNum = 0;
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->weaponType == 1 && Menu != 2){
			int page;
			if (chara[i]->status->party > 0){
				page = chara[i]->status->party - 1;
				if (chara[i]->status->pBaseStatus + statusDown[page][0] < 0) statusDown[pageNumX][0]++;
				else if (chara[i]->status->kBaseStatus + statusDown[page][1] < 0) statusDown[pageNumX][1]++;
				else if (chara[i]->status->wBaseStatus + statusDown[page][2] < 0) statusDown[pageNumX][2]++;
				else if (chara[i]->status->tBaseStatus + statusDown[page][3] < 0) statusDown[pageNumX][3]++;
				else if (chara[i]->status->aBaseStatus + statusDown[page][4] < 0) statusDown[pageNumX][4]++;
				else if (chara[i]->status->jBaseStatus + statusDown[page][5] < 0) statusDown[pageNumX][5]++;
				else if (chara[i]->status->gBaseStatus + statusDown[page][6] < 0) statusDown[pageNumX][6]++;
				else if (chara[i]->status->hBaseStatus + statusDown[page][7] < 0) statusDown[pageNumX][7]++;
				else if (chara[i]->status->eBaseStatus + statusDown[page][8] < 0) statusDown[pageNumX][8]++;
				else if (chara[i]->status->sBaseStatus + statusDown[page][9] < 0) statusDown[pageNumX][9]++;
			}else{
				page = followerNum + 4;
				followerNum++;
			}
/*			StretchBlt(
				hdcSurface, menuScreenX + page * 640, 80, statusMenubmp.bmWidth * 2, statusMenubmp.bmHeight * 2,
				hdcStatusMenu, 0, 0, statusMenubmp.bmWidth, statusMenubmp.bmHeight,
				SRCCOPY
			);
*/			str = "心　　　　　　の　すてーたす　心";
			stcha[0]->Draw(hdcSurface, str, 192 + menuScreenX + page * 640, 96);
			str = "ぱんち";
			stcha[0]->Draw(hdcSurface, str, 112 + menuScreenX + page * 640, 160);
			str = "きっく";
			stcha[0]->Draw(hdcSurface, str, 112 + menuScreenX + page * 640, 192);
			str = "ぶき";
			stcha[0]->Draw(hdcSurface, str, 112 + menuScreenX + page * 640, 224);
			str = "ぶきなげ";
			stcha[0]->Draw(hdcSurface, str, 112 + menuScreenX + page * 640, 256);
			str = "すばやさ";
			stcha[0]->Draw(hdcSurface, str, 352 + menuScreenX + page * 640, 160);
			str = "ばね";
			stcha[0]->Draw(hdcSurface, str, 352 + menuScreenX + page * 640, 192);
			str = "ぼうぎょ";
			stcha[0]->Draw(hdcSurface, str, 352 + menuScreenX + page * 640, 224);
			str = "うたれづよさ";
			stcha[0]->Draw(hdcSurface, str, 352 + menuScreenX + page * 640, 256);
			str = "きりょく";
			stcha[0]->Draw(hdcSurface, str, 96 + menuScreenX + page * 640, 304);
			str = "たいりょく";
			stcha[0]->Draw(hdcSurface, str, 96 + menuScreenX + page * 640, 336);
			str = "／";
			stcha[0]->Draw(hdcSurface, str, 240 + menuScreenX + page * 640, 304);
			stcha[0]->Draw(hdcSurface, str, 240 + menuScreenX + page * 640, 336);
			str = "そうごうりょく";
			stcha[0]->Draw(hdcSurface, str, 352 + menuScreenX + page * 640, 304);
			str = "ＣＯＭの　りゅうは";
			stcha[0]->Draw(hdcSurface, str, 352 + menuScreenX + page * 640, 336);
			str = "りゅう";
			stcha[0]->Draw(hdcSurface, str, 496 + menuScreenX + page * 640, 368);
			str = COMDataName[chara[i]->status->COMdata];
			stcha[0]->Draw(hdcSurface, str, 400 + menuScreenX + page * 640, 368);
			str = chara[i]->status->charaName;
			stcha[0]->Draw(hdcSurface, str, 224 + menuScreenX + page * 640, 96);
			for (int h = 0;h < 13;h++){
				int j;
				if (chara[i]->status->party > 0){
					if (h == 0) j = chara[i]->status->pStatus + statusDown[page][0];
					else if (h == 1) j = chara[i]->status->kStatus + statusDown[page][1];
					else if (h == 2) j = chara[i]->status->wStatus + statusDown[page][2];
					else if (h == 3) j = chara[i]->status->tStatus + statusDown[page][3];
					else if (h == 4) j = chara[i]->status->aStatus + statusDown[page][4];
					else if (h == 5) j = chara[i]->status->jStatus + statusDown[page][5];
					else if (h == 6) j = chara[i]->status->gStatus + statusDown[page][6];
					else if (h == 7) j = chara[i]->status->hStatus + statusDown[page][7];
					else if (h == 8) j = chara[i]->status->eStatus;
					else if (h == 9) j = chara[i]->status->eMStatus + statusDown[page][8] * 2;
					else if (h == 10) j = chara[i]->status->sStatus;
					else if (h == 11) j = chara[i]->status->sMStatus + statusDown[page][9] * 2;
					else if (h == 12) j = chara[i]->status->pStatus + chara[i]->status->kStatus + chara[i]->status->wStatus + chara[i]->status->tStatus + chara[i]->status->aStatus + chara[i]->status->jStatus + chara[i]->status->gStatus + chara[i]->status->hStatus + chara[i]->status->eMStatus / 2 + chara[i]->status->sMStatus / 2
					 + statusDown[page][0] + statusDown[page][1] + statusDown[page][2] + statusDown[page][3] + statusDown[page][4] + statusDown[page][5] + statusDown[page][6] + statusDown[page][7] + statusDown[page][8] + statusDown[page][9];
				}else{
					if (h == 0) j = chara[i]->status->pStatus;
					else if (h == 1) j = chara[i]->status->kStatus;
					else if (h == 2) j = chara[i]->status->wStatus;
					else if (h == 3) j = chara[i]->status->tStatus;
					else if (h == 4) j = chara[i]->status->aStatus;
					else if (h == 5) j = chara[i]->status->jStatus;
					else if (h == 6) j = chara[i]->status->gStatus;
					else if (h == 7) j = chara[i]->status->hStatus;
					else if (h == 8) j = chara[i]->status->eStatus;
					else if (h == 9) j = chara[i]->status->eMStatus;
					else if (h == 10) j = chara[i]->status->sStatus;
					else if (h == 11) j = chara[i]->status->sMStatus;
					else if (h == 12) j = chara[i]->status->pStatus + chara[i]->status->kStatus + chara[i]->status->wStatus + chara[i]->status->tStatus + chara[i]->status->aStatus + chara[i]->status->jStatus + chara[i]->status->gStatus + chara[i]->status->hStatus + chara[i]->status->eMStatus / 2 + chara[i]->status->sMStatus / 2;
				}
				sprintf(statuschar, "%d0", j % 10);
				str = statuschar;
				int stNum = 0;
				if (chara[i]->status->party > 0){
					if ((h == 0 && statusDown[page][0] != 0) || 
					(h == 1 && statusDown[page][1]) || 
					(h == 2 && statusDown[page][2]) || 
					(h == 3 && statusDown[page][3]) || 
					(h == 4 && statusDown[page][4]) || 
					(h == 5 && statusDown[page][5]) || 
					(h == 6 && statusDown[page][6]) || 
					(h == 7 && statusDown[page][7]) || 
					(h == 9 && statusDown[page][8]) || 
					(h == 11 && statusDown[page][9])) stNum = 5;
				}
				if (h == 0) ststcha[stNum]->Draw(hdcSurface, str, 272 + menuScreenX + page * 640, 160);
				else if (h == 1) ststcha[stNum]->Draw(hdcSurface, str, 272 + menuScreenX + page * 640, 192);
				else if (h == 2) ststcha[stNum]->Draw(hdcSurface, str, 272 + menuScreenX + page * 640, 224);
				else if (h == 3) ststcha[stNum]->Draw(hdcSurface, str, 272 + menuScreenX + page * 640, 256);
				else if (h == 4) ststcha[stNum]->Draw(hdcSurface, str, 512 + menuScreenX + page * 640, 160);
				else if (h == 5) ststcha[stNum]->Draw(hdcSurface, str, 512 + menuScreenX + page * 640, 192);
				else if (h == 6) ststcha[stNum]->Draw(hdcSurface, str, 512 + menuScreenX + page * 640, 224);
				else if (h == 7) ststcha[stNum]->Draw(hdcSurface, str, 512 + menuScreenX + page * 640, 256);
				else if (h == 8) ststcha[stNum]->Draw(hdcSurface, str, 224 + menuScreenX + page * 640, 304);
				else if (h == 9) ststcha[stNum]->Draw(hdcSurface, str, 304 + menuScreenX + page * 640, 304);
				else if (h == 10) ststcha[stNum]->Draw(hdcSurface, str, 224 + menuScreenX + page * 640, 336);
				else if (h == 11) ststcha[stNum]->Draw(hdcSurface, str, 304 + menuScreenX + page * 640, 336);
				else if (h == 12) ststcha[stNum]->Draw(hdcSurface, str, 528 + menuScreenX + page * 640, 304);
				j = j / 10;
				if (j > 0){
					sprintf(statuschar, "%d0", j % 10);
					str = statuschar;
					if (h == 0) ststcha[stNum]->Draw(hdcSurface, str, 256 + menuScreenX + page * 640, 160);
					else if (h == 1) ststcha[stNum]->Draw(hdcSurface, str, 256 + menuScreenX + page * 640, 192);
					else if (h == 2) ststcha[stNum]->Draw(hdcSurface, str, 256 + menuScreenX + page * 640, 224);
					else if (h == 3) ststcha[stNum]->Draw(hdcSurface, str, 256 + menuScreenX + page * 640, 256);
					else if (h == 4) ststcha[stNum]->Draw(hdcSurface, str, 496 + menuScreenX + page * 640, 160);
					else if (h == 5) ststcha[stNum]->Draw(hdcSurface, str, 496 + menuScreenX + page * 640, 192);
					else if (h == 6) ststcha[stNum]->Draw(hdcSurface, str, 496 + menuScreenX + page * 640, 224);
					else if (h == 7) ststcha[stNum]->Draw(hdcSurface, str, 496 + menuScreenX + page * 640, 256);
					else if (h == 8) ststcha[stNum]->Draw(hdcSurface, str, 208 + menuScreenX + page * 640, 304);
					else if (h == 9) ststcha[stNum]->Draw(hdcSurface, str, 288 + menuScreenX + page * 640, 304);
					else if (h == 10) ststcha[stNum]->Draw(hdcSurface, str, 208 + menuScreenX + page * 640, 336);
					else if (h == 11) ststcha[stNum]->Draw(hdcSurface, str, 288 + menuScreenX + page * 640, 336);
					else if (h == 12) ststcha[stNum]->Draw(hdcSurface, str, 512 + menuScreenX + page * 640, 304);
					j = j / 10;
				}
				if (j > 0){
					sprintf(statuschar, "%d0", j % 10);
					str = statuschar;
					if (h == 0) ststcha[stNum]->Draw(hdcSurface, str, 240 + menuScreenX + page * 640, 160);
					else if (h == 1) ststcha[stNum]->Draw(hdcSurface, str, 240 + menuScreenX + page * 640, 192);
					else if (h == 2) ststcha[stNum]->Draw(hdcSurface, str, 240 + menuScreenX + page * 640, 224);
					else if (h == 3) ststcha[stNum]->Draw(hdcSurface, str, 240 + menuScreenX + page * 640, 256);
					else if (h == 4) ststcha[stNum]->Draw(hdcSurface, str, 480 + menuScreenX + page * 640, 160);
					else if (h == 5) ststcha[stNum]->Draw(hdcSurface, str, 480 + menuScreenX + page * 640, 192);
					else if (h == 6) ststcha[stNum]->Draw(hdcSurface, str, 480 + menuScreenX + page * 640, 224);
					else if (h == 7) ststcha[stNum]->Draw(hdcSurface, str, 480 + menuScreenX + page * 640, 256);
					else if (h == 8) ststcha[stNum]->Draw(hdcSurface, str, 192 + menuScreenX + page * 640, 304);
					else if (h == 9) ststcha[stNum]->Draw(hdcSurface, str, 272 + menuScreenX + page * 640, 304);
					else if (h == 10) ststcha[stNum]->Draw(hdcSurface, str, 192 + menuScreenX + page * 640, 336);
					else if (h == 11) ststcha[stNum]->Draw(hdcSurface, str, 272 + menuScreenX + page * 640, 336);
					else if (h == 12) ststcha[stNum]->Draw(hdcSurface, str, 496 + menuScreenX + page * 640, 304);
					j = j / 10;
				}
				if (j > 0){
					sprintf(statuschar, "%d0", j % 10);
					str = statuschar;
					if (h == 0) ststcha[stNum]->Draw(hdcSurface, str, 224 + menuScreenX + page * 640, 160);
					else if (h == 1) ststcha[stNum]->Draw(hdcSurface, str, 224 + menuScreenX + page * 640, 192);
					else if (h == 2) ststcha[stNum]->Draw(hdcSurface, str, 224 + menuScreenX + page * 640, 224);
					else if (h == 3) ststcha[stNum]->Draw(hdcSurface, str, 224 + menuScreenX + page * 640, 256);
					else if (h == 4) ststcha[stNum]->Draw(hdcSurface, str, 464 + menuScreenX + page * 640, 160);
					else if (h == 5) ststcha[stNum]->Draw(hdcSurface, str, 464 + menuScreenX + page * 640, 192);
					else if (h == 6) ststcha[stNum]->Draw(hdcSurface, str, 464 + menuScreenX + page * 640, 224);
					else if (h == 7) ststcha[stNum]->Draw(hdcSurface, str, 464 + menuScreenX + page * 640, 256);
					else if (h == 8) ststcha[stNum]->Draw(hdcSurface, str, 176 + menuScreenX + page * 640, 304);
					else if (h == 9) ststcha[stNum]->Draw(hdcSurface, str, 256 + menuScreenX + page * 640, 304);
					else if (h == 10) ststcha[stNum]->Draw(hdcSurface, str, 176 + menuScreenX + page * 640, 336);
					else if (h == 11) ststcha[stNum]->Draw(hdcSurface, str, 256 + menuScreenX + page * 640, 336);
					else if (h == 12) ststcha[stNum]->Draw(hdcSurface, str, 480 + menuScreenX + page * 640, 304);
					j = j / 10;
				}
				if (j > 0){
					sprintf(statuschar, "%d0", j % 10);
					str = statuschar;
					if (h == 12) ststcha[0]->Draw(hdcSurface, str, 464 + menuScreenX + page * 640, 304);
				}
				if (specialEfficacy[8] == 2 && pageNumX < playerNum + COMNum){
					if (cursorCount < 16){
						str = "＞";
						if (menuCursorY == 0) stcha[0]->Draw(hdcSurface, str, 96 + menuScreenX + page * 640, 160);
						else if (menuCursorY == 1) stcha[0]->Draw(hdcSurface, str, 96 + menuScreenX + page * 640, 192);
						else if (menuCursorY == 2) stcha[0]->Draw(hdcSurface, str, 96 + menuScreenX + page * 640, 224);
						else if (menuCursorY == 3) stcha[0]->Draw(hdcSurface, str, 96 + menuScreenX + page * 640, 256);
						else if (menuCursorY == 4) stcha[0]->Draw(hdcSurface, str, 336 + menuScreenX + page * 640, 160);
						else if (menuCursorY == 5) stcha[0]->Draw(hdcSurface, str, 336 + menuScreenX + page * 640, 192);
						else if (menuCursorY == 6) stcha[0]->Draw(hdcSurface, str, 336 + menuScreenX + page * 640, 224);
						else if (menuCursorY == 7) stcha[0]->Draw(hdcSurface, str, 336 + menuScreenX + page * 640, 256);
						else if (menuCursorY == 8) stcha[0]->Draw(hdcSurface, str, 80 + menuScreenX + page * 640, 304);
						else if (menuCursorY == 9) stcha[0]->Draw(hdcSurface, str, 80 + menuScreenX + page * 640, 336);
					}
				}
			}
	//		if (i == 0) strs = str;
	//		stcha[0]->Draw(hdcSurface, str, 256 + page * 640, 336);
		}
	}
	if (tradeFlow == 1){
		if (speechFinishOn){
			str = "＞";
			stcha[0]->Draw(hdcSurface, str, 192 + 192 * menuCursorX, 448);
		}
	}
	
	
	vector<SpeakChara*>::iterator it2 = spchaq.begin();
	int i = 0;
	speechFinishOn = false;
	while (it2 != spchaq.end())  // 末尾要素まで
	{
		speechFinishOn = spchaq[i]->LongSpeakDraw(hdcSurface, speakSpeed, 0);
		++it2;                 // イテレータを１つ進める
		++i;
	}

	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;

	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}

//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());
}


//割り振り
void CScreenStage::DivideShow(void)
{
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int x = 0;
	int y = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	if (pageNumX < playerNum){
		xPush = inpc[pageNumX]->xPush;
		yPush = inpc[pageNumX]->yPush;
		x = inpc[pageNumX]->x;
		y = inpc[pageNumX]->y;
		punchPush = inpc[pageNumX]->punchPush;
		startPush = inpc[pageNumX]->startPush;
	}else{
		for (int i = 0;i < playerNum;i++){
			if (inpc[i]->xPush > 0){
				xPush = 1;
				inputEnd = true;
			}else if (inpc[i]->xPush < 0){
				xPush = -1;
				inputEnd = true;
			}
			if (inpc[i]->yPush > 0){
				yPush = 1;
				inputEnd = true;
			}else if (inpc[i]->yPush < 0){
				yPush = -1;
				inputEnd = true;
			}
			if (inpc[i]->x > 0){
				x = 1;
				inputEnd = true;
			}else if (inpc[i]->x < 0){
				x = -1;
				inputEnd = true;
			}
			if (inpc[i]->y > 0){
				y = 1;
				inputEnd = true;
			}else if (inpc[i]->y < 0){
				y = -1;
				inputEnd = true;
			}
			if (inpc[i]->punchPush > 0){
				punchPush = 1;
				inputEnd = true;
			}
			if (inpc[i]->startPush > 0){
				startPush = 1;
				inputEnd = true;
			}
			if (inputEnd) break; 
		}
	}
	for (int i = 0;i < playerNum;i++){
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
		}
	}
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->party == pageNumX + 1) thisChara = chara[i];
	}
	
	int restDivide;
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->weaponType == 1 && chara[i]->status->barPos == pageNumX){
			restDivide = 10 - (chara[i]->status->pDivide + chara[i]->status->kDivide + chara[i]->status->wDivide + chara[i]->status->tDivide + chara[i]->status->aDivide + chara[i]->status->jDivide + chara[i]->status->gDivide + chara[i]->status->hDivide + chara[i]->status->eDivide + chara[i]->status->sDivide);
		}
	}

	if (xPush > 0) menuCursorY += 6;
	else if (xPush < 0) menuCursorY -= 6;
	
	if (y > 0 && yPushCount < 32) yPushCount++;
	else if (y < 0 && yPushCount > -32) yPushCount--;
	else if (y == 0) yPushCount = 0;
	if (yPushCount == 32){
		menuCursorY++;
		yPushCount -= 4;
		sound[23]->play(false);
	}else if (yPushCount == -32){
		menuCursorY--;
		yPushCount += 4;
		sound[23]->play(false);
	}
	if (menuCursorY > 11) menuCursorY -= 6;
	else if (menuCursorY < 0) menuCursorY += 6;
	else if (xPush != 0) sound[23]->play(false);
	if (xPush < 0 && menuCursorY == 4) menuCursorY = 5;
	if (yPush > 0) menuCursorY++;
	else if (yPush < 0) menuCursorY--;
	if (menuCursorY < 0) menuCursorY++;
	else if (menuCursorY >= 11) menuCursorY--;
	else if (yPush != 0) sound[23]->play(false);
	if (kickPush > 0 && menuCursorY != 10){
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->weaponType == 1 && chara[i]->status->barPos == pageNumX){
				bool changed = true;
				if (menuCursorY == 0 && chara[i]->status->pDivide > 0) chara[i]->status->pDivide--;
				else if (menuCursorY == 1 && chara[i]->status->kDivide > 0) chara[i]->status->kDivide--;
				else if (menuCursorY == 2 && chara[i]->status->wDivide > 0) chara[i]->status->wDivide--;
				else if (menuCursorY == 3 && chara[i]->status->tDivide > 0) chara[i]->status->tDivide--;
				else if (menuCursorY == 4 && chara[i]->status->eDivide > 0) chara[i]->status->eDivide--;
				else if (menuCursorY == 5 && chara[i]->status->sDivide > 0) chara[i]->status->sDivide--;
				else if (menuCursorY == 6 && chara[i]->status->aDivide > 0) chara[i]->status->aDivide--;
				else if (menuCursorY == 7 && chara[i]->status->jDivide > 0) chara[i]->status->jDivide--;
				else if (menuCursorY == 8 && chara[i]->status->gDivide > 0) chara[i]->status->gDivide--;
				else if (menuCursorY == 9 && chara[i]->status->hDivide > 0) chara[i]->status->hDivide--;
				else changed = false;
				if (changed) sound[23]->play(false);
			}
		}
	}else if (punchPush > 0 && menuCursorY != 10){
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->weaponType == 1 && chara[i]->status->barPos == pageNumX){
				if (restDivide > 0){
					if (menuCursorY == 0) chara[i]->status->pDivide++;
					else if (menuCursorY == 1) chara[i]->status->kDivide++;
					else if (menuCursorY == 2) chara[i]->status->wDivide++;
					else if (menuCursorY == 3) chara[i]->status->tDivide++;
					else if (menuCursorY == 4) chara[i]->status->eDivide++;
					else if (menuCursorY == 5) chara[i]->status->sDivide++;
					else if (menuCursorY == 6) chara[i]->status->aDivide++;
					else if (menuCursorY == 7) chara[i]->status->jDivide++;
					else if (menuCursorY == 8) chara[i]->status->gDivide++;
					else if (menuCursorY == 9) chara[i]->status->hDivide++;
					sound[23]->play(false);
				}
			}
		}
	}else if (startPush > 0 || ((punchPush > 0 || kickPush > 0) && menuCursorY == 10)){
		Menu = 2;
		bgms[0]->stop();
		if (bgms[0]) delete bgms[0];
		bgms[0] = NULL;
		sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
		sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
	}else if (selectPush > 0){
		pageNumX++;
		menuCursorY = 0;
		sound[22]->play(false);
		if (pageNumX >= 4){
			pageNumX = 0;
		}
	}

	if (menuScreenX > -640 * pageNumX) menuScreenX -= 16;
	else if (menuScreenX < -640 * pageNumX) menuScreenX += 64;
	
	
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(27, 63, 95));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 80, 641, 401);

	string str;
	int followerNum = 0;
	int transfer = 0;
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->weaponType == 1 && chara[i]->status->party >= 0){
			int page;
			if (chara[i]->status->party > 0){
				page = chara[i]->status->party - 1;
			}else{
				page = followerNum + 4;
				followerNum++;
			}
/*			StretchBlt(
				hdcSurface, menuScreenX + page * 640, 80, statusMenubmp.bmWidth * 2, statusMenubmp.bmHeight * 2,
				hdcStatusMenu, 0, 0, statusMenubmp.bmWidth, statusMenubmp.bmHeight,
				SRCCOPY
			);
*/			str = "心　　　　　　の　すてーたすＵＰ　わりふり　心";
			stcha[0]->Draw(hdcSurface, str, 128 + menuScreenX + page * 640, 96);
			str = chara[i]->status->charaName;
			stcha[0]->Draw(hdcSurface, str, 160 + menuScreenX + page * 640, 96);
			str = "ぱんち";
			stcha[0]->Draw(hdcSurface, str, 112 + menuScreenX + page * 640, 160);
			str = "きっく";
			stcha[0]->Draw(hdcSurface, str, 112 + menuScreenX + page * 640, 192);
			str = "ぶき";
			stcha[0]->Draw(hdcSurface, str, 112 + menuScreenX + page * 640, 224);
			str = "ぶきなげ";
			stcha[0]->Draw(hdcSurface, str, 112 + menuScreenX + page * 640, 256);
			str = "すばやさ";
			stcha[0]->Draw(hdcSurface, str, 352 + menuScreenX + page * 640, 160);
			str = "ばね";
			stcha[0]->Draw(hdcSurface, str, 352 + menuScreenX + page * 640, 192);
			str = "ぼうぎょ";
			stcha[0]->Draw(hdcSurface, str, 352 + menuScreenX + page * 640, 224);
			str = "うたれづよさ";
			stcha[0]->Draw(hdcSurface, str, 352 + menuScreenX + page * 640, 256);
			str = "きりょく";
			stcha[0]->Draw(hdcSurface, str, 112 + menuScreenX + page * 640, 304);
			str = "たいりょく";
			stcha[0]->Draw(hdcSurface, str, 112 + menuScreenX + page * 640, 336);
			str = "のこり";
			stcha[0]->Draw(hdcSurface, str, 352 + menuScreenX + page * 640, 336);
			str = "おわる";
			stcha[0]->Draw(hdcSurface, str, 352 + menuScreenX + page * 640, 368);
			for (int h = 0;h < 13;h++){
				int j;
				if (h == 0) j = chara[i]->status->pDivide;
				else if (h == 1) j = chara[i]->status->kDivide;
				else if (h == 2) j = chara[i]->status->wDivide;
				else if (h == 3) j = chara[i]->status->tDivide;
				else if (h == 4) j = chara[i]->status->aDivide;
				else if (h == 5) j = chara[i]->status->jDivide;
				else if (h == 6) j = chara[i]->status->gDivide;
				else if (h == 7) j = chara[i]->status->hDivide;
				else if (h == 8) j = chara[i]->status->eDivide;
				else if (h == 9) j = chara[i]->status->sDivide;
				else if (h == 10) j = 10 - (chara[i]->status->pDivide + chara[i]->status->kDivide + chara[i]->status->wDivide + chara[i]->status->tDivide + chara[i]->status->aDivide + chara[i]->status->jDivide + chara[i]->status->gDivide + chara[i]->status->hDivide + chara[i]->status->eDivide + chara[i]->status->sDivide);
				str = "00％";
				if (h == 0) stcha[0]->Draw(hdcSurface, str, 256 + menuScreenX + page * 640, 160);
				else if (h == 1) stcha[0]->Draw(hdcSurface, str, 256 + menuScreenX + page * 640, 192);
				else if (h == 2) stcha[0]->Draw(hdcSurface, str, 256 + menuScreenX + page * 640, 224);
				else if (h == 3) stcha[0]->Draw(hdcSurface, str, 256 + menuScreenX + page * 640, 256);
				else if (h == 4) stcha[0]->Draw(hdcSurface, str, 496 + menuScreenX + page * 640, 160);
				else if (h == 5) stcha[0]->Draw(hdcSurface, str, 496 + menuScreenX + page * 640, 192);
				else if (h == 6) stcha[0]->Draw(hdcSurface, str, 496 + menuScreenX + page * 640, 224);
				else if (h == 7) stcha[0]->Draw(hdcSurface, str, 496 + menuScreenX + page * 640, 256);
				else if (h == 8) stcha[0]->Draw(hdcSurface, str, 256 + menuScreenX + page * 640, 304);
				else if (h == 9) stcha[0]->Draw(hdcSurface, str, 256 + menuScreenX + page * 640, 336);
				else if (h == 10) stcha[0]->Draw(hdcSurface, str, 496 + menuScreenX + page * 640, 336);
				sprintf(statuschar, "%d0", j % 10);
				str = statuschar;
				if (j > 0){
					if (h == 0) stcha[0]->Draw(hdcSurface, str, 240 + menuScreenX + page * 640, 160);
					else if (h == 1) stcha[0]->Draw(hdcSurface, str, 240 + menuScreenX + page * 640, 192);
					else if (h == 2) stcha[0]->Draw(hdcSurface, str, 240 + menuScreenX + page * 640, 224);
					else if (h == 3) stcha[0]->Draw(hdcSurface, str, 240 + menuScreenX + page * 640, 256);
					else if (h == 4) stcha[0]->Draw(hdcSurface, str, 480 + menuScreenX + page * 640, 160);
					else if (h == 5) stcha[0]->Draw(hdcSurface, str, 480 + menuScreenX + page * 640, 192);
					else if (h == 6) stcha[0]->Draw(hdcSurface, str, 480 + menuScreenX + page * 640, 224);
					else if (h == 7) stcha[0]->Draw(hdcSurface, str, 480 + menuScreenX + page * 640, 256);
					else if (h == 8) stcha[0]->Draw(hdcSurface, str, 240 + menuScreenX + page * 640, 304);
					else if (h == 9) stcha[0]->Draw(hdcSurface, str, 240 + menuScreenX + page * 640, 336);
					else if (h == 10) stcha[0]->Draw(hdcSurface, str, 480 + menuScreenX + page * 640, 336);
					j = j / 10;
				}
				if (j > 0){
					sprintf(statuschar, "%d0", j % 10);
					str = statuschar;
					if (h == 0) stcha[0]->Draw(hdcSurface, str, 224 + menuScreenX + page * 640, 160);
					else if (h == 1) stcha[0]->Draw(hdcSurface, str, 224 + menuScreenX + page * 640, 192);
					else if (h == 2) stcha[0]->Draw(hdcSurface, str, 224 + menuScreenX + page * 640, 224);
					else if (h == 3) stcha[0]->Draw(hdcSurface, str, 224 + menuScreenX + page * 640, 256);
					else if (h == 4) stcha[0]->Draw(hdcSurface, str, 464 + menuScreenX + page * 640, 160);
					else if (h == 5) stcha[0]->Draw(hdcSurface, str, 464 + menuScreenX + page * 640, 192);
					else if (h == 6) stcha[0]->Draw(hdcSurface, str, 464 + menuScreenX + page * 640, 224);
					else if (h == 7) stcha[0]->Draw(hdcSurface, str, 464 + menuScreenX + page * 640, 256);
					else if (h == 8) stcha[0]->Draw(hdcSurface, str, 224 + menuScreenX + page * 640, 304);
					else if (h == 9) stcha[0]->Draw(hdcSurface, str, 224 + menuScreenX + page * 640, 336);
					else if (h == 10) stcha[0]->Draw(hdcSurface, str, 464 + menuScreenX + page * 640, 336);
				}
			}
			if (page == pageNumX){
				if (cursorCount >= 16){
					if (page < 4){
						if (page < playerNum){
							if (page == 0) str = "1P";
							else if (page == 1) str = "2P";
							else if (page == 2) str = "3P";
							else if (page == 3) str = "4P";
						}else{
							str = "Co";
						}
						if (menuCursorY < 4) stcha[0]->Draw(hdcSurface, str, 96 + menuScreenX + 640 * page, 160 + menuCursorY * 32);
						else if (menuCursorY < 6) stcha[0]->Draw(hdcSurface, str, 96 + menuScreenX + 640 * page, 176 + menuCursorY * 32);
						else if (menuCursorY < 10) stcha[0]->Draw(hdcSurface, str, 336 + menuScreenX + 640 * page, -32 + menuCursorY * 32);
						else stcha[0]->Draw(hdcSurface, str, 336 + menuScreenX + 640 * page, 368);
					}
				}
			}
		}
	}
	if (spchas[0]){
		spchas[0]->ShortSpeakDraw(hdcSurface, speakSpeed, 0, 0);
		if (speakCount[0] == 0){
			delete spchas[0];
			spchas[0] = NULL;
		}
	}


	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;


	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}

//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());
}


//必殺技表示処理
void CScreenStage::SpecialShow(void)
{
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int x = 0;
	int y = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	for (int i = 0;i < playerNum;i++){
		if (inpc[i]->xPush > 0){
			xPush = 1;
			inputEnd = true;
		}else if (inpc[i]->xPush < 0){
			xPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->yPush > 0){
			yPush = 1;
			inputEnd = true;
		}else if (inpc[i]->yPush < 0){
			yPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->x > 0){
			x = 1;
			inputEnd = true;
		}else if (inpc[i]->x < 0){
			x = -1;
			inputEnd = true;
		}
		if (inpc[i]->y > 0){
			y = 1;
			inputEnd = true;
		}else if (inpc[i]->y < 0){
			y = -1;
			inputEnd = true;
		}
		if (inpc[i]->punchPush > 0){
			punchPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->startPush > 0){
			startPush = 1;
			inputEnd = true;
		}
		if (inputEnd) break; 
	}
	if (kickPush > 0 || startPush > 0){
		Menu = 2;
		vector<SpeakChara*>::iterator it2 = spchal.begin();
		int i = 0;
		while (it2 != spchal.end())  // 末尾要素まで
		{
			delete spchal[i];
			spchal.erase(it2);
		}
		bgms[0]->stop();
		if (bgms[0]) delete bgms[0];
		bgms[0] = NULL;
		sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
		sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
	}
	if (selectPush > 0){
		pageNumX++;
		menuCursorX = 0;
		menuCursorY = 0;
		pageNumY = 0;
		sound[22]->play(false);
		if (enemyStatusOn){
			if (pageNumX >= 8){
				pageNumX = 0;
			}
		}else{
			if (pageNumX >= 4){
				pageNumX = 0;
			}
		}
	}
	//カーソル表示位置
	if (pageNumX < playerNum + COMNum){
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->weaponType == 1 && chara[i]->status->barPos == pageNumX){
				if (chara[i]->status->player > 0){
					if (inpc[pageNumX]->punchPush > 0){
						if (chara[i]->status->special[menuCursorY + menuCursorX * 9 + pageNumY * 36] == 2){
							chara[i]->status->special[menuCursorY + menuCursorX * 9 + pageNumY * 36] = 1;
							if (chara[i]->status->specialdefault[menuCursorY + menuCursorX * 9 + pageNumY * 36] == 2) chara[i]->status->specialdefault[menuCursorY + menuCursorX * 9 + pageNumY * 36] = 1;
							sound[23]->play(false);
						}else if (chara[i]->status->special[menuCursorY + menuCursorX * 9 + pageNumY * 36] == 1){
							chara[i]->status->special[menuCursorY + menuCursorX * 9 + pageNumY * 36] = 2;
							if (chara[i]->status->specialdefault[menuCursorY + menuCursorX * 9 + pageNumY * 36] == 1) chara[i]->status->specialdefault[menuCursorY + menuCursorX * 9 + pageNumY * 36] = 2;
							sound[23]->play(false);
						}
					}
					if (inpc[pageNumX]->xPush > 0) menuCursorX++;
					else if (inpc[pageNumX]->xPush < 0) menuCursorX--;
					if (inpc[pageNumX]->yPush > 0) menuCursorY++;
					else if (inpc[pageNumX]->yPush < 0) menuCursorY--;
					if (inpc[pageNumX]->xPush != 0 || inpc[pageNumX]->yPush != 0) sound[23]->play(false);
					
					if (inpc[pageNumX]->x > 0 && xPushCount < 32) xPushCount++;
					else if (inpc[pageNumX]->x < 0 && xPushCount > -32) xPushCount--;
					else if (inpc[pageNumX]->x == 0) xPushCount = 0;
					if (inpc[pageNumX]->y > 0 && yPushCount < 32) yPushCount++;
					else if (inpc[pageNumX]->y < 0 && yPushCount > -32) yPushCount--;
					else if (inpc[pageNumX]->y == 0) yPushCount = 0;
					if (xPushCount == 32){
						menuCursorX++;
						xPushCount -= 4;
						sound[23]->play(false);
					}else if (xPushCount == -32){
						menuCursorX--;
						xPushCount += 4;
						sound[23]->play(false);
					}
					if (yPushCount == 32){
						menuCursorY++;
						yPushCount -= 4;
						sound[23]->play(false);
					}else if (yPushCount == -32){
						menuCursorY--;
						yPushCount += 4;
						sound[23]->play(false);
					}
				}else if (chara[i]->status->player == 0){
					for (int j = 0;j < playerNum;j++){
						if (inpc[j]->punchPush > 0){
							if (chara[i]->status->special[menuCursorY + menuCursorX * 9 + pageNumY * 36] == 2){
								chara[i]->status->special[menuCursorY + menuCursorX * 9 + pageNumY * 36] = 1;
								if (chara[i]->status->specialdefault[menuCursorY + menuCursorX * 9 + pageNumY * 36] == 2) chara[i]->status->specialdefault[menuCursorY + menuCursorX * 9 + pageNumY * 36] = 1;
								sound[23]->play(false);
								break;
							}else if (chara[i]->status->special[menuCursorY + menuCursorX * 9 + pageNumY * 36] == 1){
								chara[i]->status->special[menuCursorY + menuCursorX * 9 + pageNumY * 36] = 2;
								if (chara[i]->status->specialdefault[menuCursorY + menuCursorX * 9 + pageNumY * 36] == 1) chara[i]->status->specialdefault[menuCursorY + menuCursorX * 9 + pageNumY * 36] = 2;
								sound[23]->play(false);
								break;
							}
						}
						if (inpc[j]->xPush != 0 || inpc[j]->yPush != 0) sound[23]->play(false);
						if (inpc[j]->xPush > 0){
							menuCursorX++;
							break;
						}else if (inpc[j]->xPush < 0){
							menuCursorX--;
							break;
						}
						if (inpc[j]->yPush > 0){
							menuCursorY++;
							break;
						}else if (inpc[j]->yPush < 0){
							menuCursorY--;
							break;
						}
					}
					if (x > 0 && xPushCount < 32) xPushCount++;
					else if (x < 0 && xPushCount > -32) xPushCount--;
					else if (x == 0) xPushCount = 0;
					if (y > 0 && yPushCount < 32) yPushCount++;
					else if (y < 0 && yPushCount > -32) yPushCount--;
					else if (y == 0) yPushCount = 0;
					if (xPushCount == 32){
						menuCursorX++;
						xPushCount -= 4;
						sound[23]->play(false);
					}else if (xPushCount == -32){
						menuCursorX--;
						xPushCount += 4;
						sound[23]->play(false);
					}
					if (yPushCount == 32){
						menuCursorY++;
						yPushCount -= 4;
						sound[23]->play(false);
					}else if (yPushCount == -32){
						menuCursorY--;
						yPushCount += 4;
						sound[23]->play(false);
					}
				}
			}
		}
		if (menuCursorX < 0) menuCursorX = 0;
		else if (menuCursorX >= 4) menuCursorX = 3;
		if (menuCursorY < 0){
			menuCursorY = 8;
			pageNumY--;
		}else if (menuCursorY >= 9){
			menuCursorY = 0;
			pageNumY++;
		}
		if (pageNumY < 0){
			menuCursorY = 0;
			pageNumY = 0;
		}else if (pageNumY >= 5){
			menuCursorY = 8;
			pageNumY = 4;
		}
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->weaponType == 1 && chara[i]->status->barPos == pageNumX){
				if (chara[i]->status->player > 0){
					if (inpc[pageNumX]->xPush != 0 || inpc[pageNumX]->yPush != 0 || (inpc[pageNumX]->x != 0 && abs(xPushCount) == 28) || (inpc[pageNumX]->y != 0 && abs(yPushCount) == 28)){
						if (chara[i]->status->special[menuCursorY + menuCursorX * 9 + pageNumY * 36] > 0){
							str = etc->SpecialCommand(menuCursorY + menuCursorX * 9 + pageNumY * 36);
							vector<SpeakChara*>::iterator it2 = spchal.begin();
							int i = 0;
							while (it2 != spchal.end())  // 末尾要素まで
							{
								delete spchal[i];
								spchal.erase(it2);
							}
							string stnull = "";
							spchal.push_back(new SpeakChara(stcha[0], str, stnull));
							speakCount[0] = 500 / (speakSpeed + 1);
						}
					}
				}
			}
		}
	}else{
		for (int j = 0;j < playerNum;j++){
			if (inpc[j]->yPush > 0){
				pageNumY++;
				sound[23]->play(false);
				break;
			}else if (inpc[j]->yPush < 0){
				pageNumY--;
				sound[23]->play(false);
				break;
			}
		}
		if (pageNumY < 0){
			menuCursorY = 0;
			pageNumY = 0;
		}else if (pageNumY >= 5){
			menuCursorY = 8;
			pageNumY = 4;
		}
	}
	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;

	if (menuScreenX > -640 * pageNumX) menuScreenX -= 16;
	else if (menuScreenX < -640 * pageNumX) menuScreenX += 64;
	


	
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(27, 63, 95));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 80, 641, 401);

	//必殺技メニュー描画
	string str;
	int followerNum = 0;
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->weaponType == 1){
			int page;
/*			if (chara[i]->status->party > 0){
				page = chara[i]->status->party - 1;
			}else{
				page = followerNum + 4;
				followerNum++;
			}
*/			page = chara[i]->status->barPos;
			str = chara[i]->status->charaName;
			stcha[0]->Draw(hdcSurface, str, 192 + menuScreenX + page * 640, 96);
			str = "心　　　　　　の　ひっさつわざ　りすと　心";
			stcha[0]->Draw(hdcSurface, str, 160 + menuScreenX + page * 640, 96);
			int spNum;
			for (int j = 0;j < 180;j++){
				if (pageNumY == j / 36){
					str = etc->SpecialName(j);
					if (chara[i]->status->special[j] == 2){
						stcha[0]->Draw(hdcSurface, str, 24 + 160 * ((j % 36) / 9) + menuScreenX + page * 640, 128 + 32 * ((j % 36) % 9));
					}else if (chara[i]->status->special[j] == 1){
						stcha[1]->Draw(hdcSurface, str, 24 + 160 * ((j % 36) / 9) + menuScreenX + page * 640, 128 + 32 * ((j % 36) % 9));
					}
				}
			}
			if (page == pageNumX){
				if (cursorCount >= 16){
					if (page < 4){
						if (page < playerNum){
							if (page == 0) str = "1P";
							else if (page == 1) str = "2P";
							else if (page == 2) str = "3P";
							else if (page == 3) str = "4P";
						}else{
							str = "Co";
						}
						stcha[0]->Draw(hdcSurface, str, 8 + menuScreenX + menuCursorX * 160 + 640 * page, 128 + menuCursorY * 32);
					}
				}
			}
		}
		if (pageNumY == 0){
			str = "↓";
			stcha[0]->Draw(hdcSurface, str, 616, 400);
		}else if (pageNumY >= 1 && pageNumY < 4){
			str = "↓";
			stcha[0]->Draw(hdcSurface, str, 616, 400);
			str = "↑";
			stcha[0]->Draw(hdcSurface, str, 616, 112);
		}else if (pageNumY == 4){
			str = "↑";
			stcha[0]->Draw(hdcSurface, str, 616, 112);
		}
	}


	vector<SpeakChara*>::iterator it2 = spchal.begin();
	int i = 0;
	while (it2 != spchal.end())  // 末尾要素まで
	{
		spchal[i]->LongSpeakDraw(hdcSurface, speakSpeed, 0);
		if (speakCount[0] == 0){
			delete spchal[i];
			spchal.erase(it2);
		}else{
			++it2;                 // イテレータを１つ進める
			++i;
		}
	}


	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}

//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());
}


//特殊効果
void CScreenStage::EfficacyShow(void)
{
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int x = 0;
	int y = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	for (int i = 0;i < playerNum;i++){
		if (inpc[i]->xPush > 0){
			xPush = 1;
			inputEnd = true;
		}else if (inpc[i]->xPush < 0){
			xPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->yPush > 0){
			yPush = 1;
			inputEnd = true;
		}else if (inpc[i]->yPush < 0){
			yPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->x > 0){
			x = 1;
			inputEnd = true;
		}else if (inpc[i]->x < 0){
			x = -1;
			inputEnd = true;
		}
		if (inpc[i]->y > 0){
			y = 1;
			inputEnd = true;
		}else if (inpc[i]->y < 0){
			y = -1;
			inputEnd = true;
		}
		if (inpc[i]->punchPush > 0){
			punchPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->startPush > 0){
			startPush = 1;
			inputEnd = true;
		}
		if (inputEnd) break; 
	}
	if (kickPush > 0 || startPush > 0){
		Menu = 2;
		for (int i = 0;i < specialEfficacy.size();i++){
			if (specialEfficacy[1] == 1) enemyStatusOn = false;
			else if (specialEfficacy[1] == 2) enemyStatusOn = true;
		}
		bgms[0]->stop();
		if (bgms[0]) delete bgms[0];
		bgms[0] = NULL;
		sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
		sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
	}

	if (yPush > 0) menuCursorY++;
	else if (yPush < 0) menuCursorY--;
	
	if (y > 0 && yPushCount < 32) yPushCount++;
	else if (y < 0 && yPushCount > -32) yPushCount--;
	else if (y == 0) yPushCount = 0;
	if (yPushCount == 32){
		menuCursorY++;
		yPushCount -= 4;
		sound[23]->play(false);
	}else if (yPushCount == -32){
		menuCursorY--;
		yPushCount += 4;
		sound[23]->play(false);
	}
	if (menuCursorY < 0) menuCursorY++;
	else if (menuCursorY >= specialEfficacy.size()) menuCursorY--;
	else if (yPush != 0) sound[23]->play(false);
	if (xPush > 0) menuCursorY += 9;
	else if (xPush < 0) menuCursorY -= 9;
	if (menuCursorY < 0) menuCursorY += 9;
	else if (menuCursorY >= specialEfficacy.size()) menuCursorY -= 9;
	else if (xPush != 0) sound[23]->play(false);
	if (punchPush > 0){
		if (specialEfficacy[menuCursorY] == 2){
			specialEfficacy[menuCursorY] = 1;
			sound[23]->play(false);
		}else if (specialEfficacy[menuCursorY] == 1){
			specialEfficacy[menuCursorY] = 2;
			sound[23]->play(false);
		}
	}



	if (menuScreenX > -640 * pageNumX) menuScreenX -= 16;
	else if (menuScreenX < -640 * pageNumX) menuScreenX += 64;
	
	
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(27, 63, 95));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 80, 641, 401);

	string str;
	str = "心　とくしゅこうか　りすと　心";
	stcha[0]->Draw(hdcSurface, str, 192, 96);

	str = "まっぷのかーそる";
	if (specialEfficacy[0] == 2) stcha[0]->Draw(hdcSurface, str, 160, 128);
	else if (specialEfficacy[0] == 1) stcha[1]->Draw(hdcSurface, str, 160, 128);
	str = "てきのすてーたす";
	if (specialEfficacy[1] == 2) stcha[0]->Draw(hdcSurface, str, 160, 160);
	else if (specialEfficacy[1] == 1) stcha[1]->Draw(hdcSurface, str, 160, 160);
	str = "ＣＯＭがふたり";
	if (specialEfficacy[2] == 2) stcha[0]->Draw(hdcSurface, str, 160, 192);
	else if (specialEfficacy[2] == 1) stcha[1]->Draw(hdcSurface, str, 160, 192);
	str = "ＣＯＭがさんにん";
	if (specialEfficacy[3] == 2) stcha[0]->Draw(hdcSurface, str, 160, 224);
	else if (specialEfficacy[3] == 1) stcha[1]->Draw(hdcSurface, str, 160, 224);
	str = "いっかふっかつ";
	if (specialEfficacy[4] == 2) stcha[0]->Draw(hdcSurface, str, 160, 256);
	else if (specialEfficacy[4] == 1) stcha[1]->Draw(hdcSurface, str, 160, 256);
/*	str = "せっていぷらす";
	if (specialEfficacy[5] == 2) stcha[0]->Draw(hdcSurface, str, 160, 288);
	else if (specialEfficacy[5] == 1) stcha[1]->Draw(hdcSurface, str, 160, 288);
	str = "さくせんぷらす";
	if (specialEfficacy[6] == 2) stcha[0]->Draw(hdcSurface, str, 160, 320);
	else if (specialEfficacy[6] == 1) stcha[1]->Draw(hdcSurface, str, 160, 320);
*/	str = "げんていかいじょ";
	if (specialEfficacy[7] == 2) stcha[0]->Draw(hdcSurface, str, 160, 352);
	else if (specialEfficacy[7] == 1) stcha[1]->Draw(hdcSurface, str, 160, 352);
	str = "すてーたすだうん";
	if (specialEfficacy[8] == 2) stcha[0]->Draw(hdcSurface, str, 160, 384);
	else if (specialEfficacy[8] == 1) stcha[1]->Draw(hdcSurface, str, 160, 384);
	if (cursorCount >= 16){
		str = "＞";
		if (menuCursorY < 9){
			stcha[0]->Draw(hdcSurface, str, 144, 128 + 32 * menuCursorY);
		}else{
			stcha[0]->Draw(hdcSurface, str, 336, 128 + 32 * (menuCursorY - 9));
		}
	}


	if (spchas[0]){
		spchas[0]->ShortSpeakDraw(hdcSurface, speakSpeed, 0, 0);
		if (speakCount[0] == 0){
			delete spchas[0];
			spchas[0] = NULL;
		}
	}


	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;


	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}

//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());
}


//セーブ
void CScreenStage::SaveShow(void)
{
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	for (int i = 0;i < playerNum;i++){
		if (inpc[i]->xPush > 0){
			xPush = 1;
			inputEnd = true;
		}else if (inpc[i]->xPush < 0){
			xPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->yPush > 0){
			yPush = 1;
			inputEnd = true;
		}else if (inpc[i]->yPush < 0){
			yPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->punchPush > 0){
			punchPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->startPush > 0){
			startPush = 1;
			inputEnd = true;
		}
		if (inputEnd) break; 
	}
	
	if (guidanceOn){
		nameSaveData.resize(8);
		totalSaveData.resize(8);
		useSaveData.resize(8);
		SaveDataOn.clear();
		for (int i = 0;i < 8;i++){
			//セーブデータ読み込み
			sprintf(fileChar, "Datas/Save%d.txt", i);
			fi.open(fileChar, ios::in | ios::binary);
//			fi.open(fileChar);
			if (fi){
				SaveDataOn.push_back(true);
				char cha1[2];
				char cha2[2];
				char chan[4];
				sprintf(cha1, "");
				sprintf(cha2, "");
				while(!fi.eof()) //ファイルの最後にきたら終了
				{
					cha2[0] = '\0';
					sprintf(cha2, "%s", cha1);
					fi.read(cha1, 1);
					cha1[1] = '\0';
					sprintf(chan, "%s%s", cha2, cha1);
					if (strcmp(chan, "\r\n") == 0){	//改行
						strs.append(cha1);		//文字を保存
						int point = strs.find("\r\n", 0);
						strs = strs.substr(0, point);
						strvec.push_back(new string(strs, 0, strs.size()));
						strs = "";
//						if (fi.good()) fi.seekg(2, ios::cur);
					}else{
						strs.append(cha1);		//文字を保存
					}
				}
				fi.close();
				start = 0;
				end = 1;
				for (int h = 0;h < strvec.size();h++){
					if ((LPCTSTR)strcmp(strvec[h]->c_str(), "#CHARADATASTART#") == 0) start = h;
				}
				for (int h = 0;h < strvec.size();h++){
					if ((LPCTSTR)strcmp(strvec[h]->c_str(), "#CHARADATAEND#") == 0) end = h;
				}
				str = "";
				for (int g = 0;g < end - start - 1;g++){
					string strr;
					int h = 0;int j = 0;
					h = strvec[g + start + 1]->find(",",0) + 1;
					j = strvec[g + start + 1]->find(",",h);
					str.append(strvec[g + start + 1]->substr(h, j - h));		//文字を保存
					nameSaveData[i].push_back(str);
					str = "";
				}
				vector<int> party;
				for (int g = 0;g < end - start - 1;g++){
					string strr;
					totalSaveData[i].push_back(0);
					int h = 0;
					for (int j = 0;j < 2;j++){
						h = strvec[g + start + 1]->find(",",h) + 1;
					}
					int j = 0;
					h = strvec[g + start + 1]->find(",",h) + 1;
					j = strvec[g + start + 1]->find(",",h);
					str.append(strvec[g + start + 1]->substr(h, j - h));		//文字を保存
					int l;
					l = atol(str.c_str());
					party.push_back(l);
					str = "";
					for (int l = 0;l < 10;l++){
						h = strvec[g + start + 1]->find(",",h) + 1;
						j = strvec[g + start + 1]->find(",",h);
						str.append(strvec[g + start + 1]->substr(h, j - h));		//文字を保存
						int h;
						h = atol(str.c_str());
						totalSaveData[i][g] += h;
						str = "";
					}
				}
				for (int h = 1;h <= 2;h++){
					bool partyOn = false;
					for (int j = 0;j < party.size();j++){
						if (party[j] == h){
							useSaveData[i].push_back(j);
							partyOn = true;
						}
					}
					if (!partyOn){
						for (int j = 0;j < party.size();j++){
							if (party[j] == 0){
								useSaveData[i].push_back(j);
								break;
							}
						}
					}
				}
				for (int i = 0;i < strvec.size();i++){
					delete strvec[i];
				}
				strvec.clear();
			}else{
				SaveDataOn.push_back(false);
			}
		}
		guidanceOn = false;
	}
	
/*	if (tradeFlow == 0){
		if (yPush > 0) menuCursorY++;
		else if (yPush < 0) menuCursorY--;
		if (menuCursorY < 0) menuCursorY++;
		else if (menuCursorY >= 2) menuCursorY--;
		else if (yPush != 0) sound[23]->play(false);
		if (menuCursorY == 0 && punchPush > 0){
			tradeFlow = 1;
			menuCursorY = 0;
			sound[22]->play(false);
		}else if ((menuCursorY == 1 && punchPush > 0) || kickPush > 0){
			Menu = 2;
			bgms[0]->stop();
			if (bgms[0]) delete bgms[0];
			bgms[0] = NULL;
			sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
			sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		}
*/	if (tradeFlow == 0){
		if (yPush > 0) saveCursor++;
		else if (yPush < 0) saveCursor--;
		if (saveCursor < 0) saveCursor++;
		else if (saveCursor >= 8) saveCursor--;
		else if (yPush != 0) sound[23]->play(false);
		if (xPush > 0) saveCursor += 4;
		else if (xPush < 0) saveCursor -= 4;
		if (saveCursor < 0) saveCursor += 4;
		else if (saveCursor >= 8) saveCursor -= 4;
		else if (xPush != 0) sound[23]->play(false);
		if (punchPush > 0){
			tradeFlow = 1;
			menuCursorX = 1;
			sound[22]->play(false);
			delete spchas[0];
			spchas[0] = NULL;
		}else if (kickPush > 0){
			Menu = 2;
			SaveDataOn.clear();
			nameSaveData.clear();
			totalSaveData.clear();
			useSaveData.clear();
			for (int i = 0;i < spchas.size();i++){
				if (spchas[i]){
					delete spchas[i];
					spchas[i] = NULL;
				}
			}
			bgms[0]->stop();
			if (bgms[0]) delete bgms[0];
			bgms[0] = NULL;
			sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
			sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		}
	}else if (tradeFlow == 1){	//確認
		if (xPush > 0) menuCursorX = 1;
		else if (xPush < 0) menuCursorX = 0;
		if (xPush != 0) sound[23]->play(false);
		if ((punchPush > 0 && menuCursorX == 1) || kickPush > 0){
			tradeFlow = 0;
			menuCursorX = 1;
		}else if (punchPush > 0 && menuCursorX == 0){
			if (wonderfulCount > 0){
				for (int i = 0;i < partyStatus.size();i++){
					partyStatus[i]->money = partyStatus[i]->outMoney;
					partyStatus[i]->outMoney = 0;
				}
				wonderfulCount = 0;
			}
			strs = "#CHARADATASTART#\n";
			int pass1, pass2;
			string strr;
			char charr[512];
			for (int i = 0;i < partyChara.size();i++){
				//キャラの名前
				strr = ",";
				strs.append(strr);		//文字を保存
				strr = partyChara[i]->status->charaName;
				strs.append(strr);		//文字を保存
				//キャラ番号
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->chaNum);
				strr = charr;
				strs.append(strr);		//文字を保存
				//ＮＰＣ含めた味方全員
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->party);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラのパンチ力基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->pBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラのキック力基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->kBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの武器力基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->wBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの投げ基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->tBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの素早さ基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->aBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラのばね基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->jBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの防御力基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->gBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの打たれ強さ基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->hBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの気力上限基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->eBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの体力上限基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->sBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの気力
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->eStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの体力
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->sStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラのパンチ力割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->pDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラのキック力割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->kDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの武器力割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->wDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの投げ割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->tDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの素早さ割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->aDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラのばね割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->jDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの防御力割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->gDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの打たれ強さ割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->hDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの気力割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->eDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの体力割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->sDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//経験値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyChara[i]->status->experience);
				strr = charr;
				strs.append(strr);		//文字を保存
				//所持している武器のタイプ
				strr = ", ";
				strs.append(strr);		//文字を保存
				if (partyChara[i]->status->takeWeaponType == 1) sprintf(charr, "%d", 0);
				else sprintf(charr, "%d", partyChara[i]->status->takeWeaponType);
				strr = charr;
				strs.append(strr);		//文字を保存
				//必殺技使用中
				strr = ",";
				strs.append(strr);		//文字を保存
				for (int j = 0;j < partyChara[i]->status->specialdefault.size();j++){
					if (partyChara[i]->status->specialdefault[j] == 2){
						strr = "-";
						strs.append(strr);		//文字を保存
						sprintf(charr, "%d", j);
						strr = charr;
						strs.append(strr);		//文字を保存
					}
				}
				strr = "-";
				strs.append(strr);		//文字を保存
				//必殺技非使用
				strr = ",";
				strs.append(strr);		//文字を保存
				for (int j = 0;j < partyChara[i]->status->specialdefault.size();j++){
					if (partyChara[i]->status->specialdefault[j] == 1){
						strr = "-";
						strs.append(strr);		//文字を保存
						sprintf(charr, "%d", j);
						strr = charr;
						strs.append(strr);		//文字を保存
					}
				}
				strr = "-";
				strs.append(strr);		//文字を保存
				//作戦標的
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyComa[i]->targetOperations);
				strr = charr;
				strs.append(strr);		//文字を保存
				//作戦攻撃
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyComa[i]->styleOperations);
				strr = charr;
				strs.append(strr);		//文字を保存
				//作戦速さ
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyComa[i]->speedOperations);
				strr = charr;
				strs.append(strr);		//文字を保存
				//作戦武器
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyComa[i]->weaponOperations);
				strr = charr;
				strs.append(strr);		//文字を保存
				
				strr = ",\n";
				strs.append(strr);		//文字を保存
			}
			strr = "#CHARADATAEND#\n\n#OUTDATASTART#\n";
			strs.append(strr);		//文字を保存
			for (int i = 0;i < outChara.size();i++){
				//キャラの名前
				strr = ",";
				strs.append(strr);		//文字を保存
				strr = outChara[i]->status->charaName;
				strs.append(strr);		//文字を保存
				//キャラ番号
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->chaNum);
				strr = charr;
				strs.append(strr);		//文字を保存
				//ＮＰＣ含めた味方全員
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->party);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラのパンチ力基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->pBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラのキック力基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->kBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの武器力基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->wBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの投げ基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->tBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの素早さ基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->aBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラのばね基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->jBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの防御力基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->gBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの打たれ強さ基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->hBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの気力上限基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->eBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの体力上限基準値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->sBaseStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの気力
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->eStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの体力
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->sStatus);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラのパンチ力割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->pDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラのキック力割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->kDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの武器力割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->wDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの投げ割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->tDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの素早さ割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->aDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラのばね割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->jDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの防御力割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->gDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの打たれ強さ割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->hDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの気力割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->eDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//キャラの体力割り振り
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->sDivide);
				strr = charr;
				strs.append(strr);		//文字を保存
				//経験値
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outChara[i]->status->experience);
				strr = charr;
				strs.append(strr);		//文字を保存
				//所持している武器のタイプ
				strr = ", ";
				strs.append(strr);		//文字を保存
				if (outChara[i]->status->takeWeaponType == 1) sprintf(charr, "%d", 0);
				else sprintf(charr, "%d", outChara[i]->status->takeWeaponType);
				strr = charr;
				strs.append(strr);		//文字を保存
				//必殺技使用中
				strr = ",";
				strs.append(strr);		//文字を保存
				for (int j = 0;j < outChara[i]->status->specialdefault.size();j++){
					if (outChara[i]->status->specialdefault[j] == 2){
						strr = "-";
						strs.append(strr);		//文字を保存
						sprintf(charr, "%d", j);
						strr = charr;
						strs.append(strr);		//文字を保存
					}
				}
				strr = "-";
				strs.append(strr);		//文字を保存
				//必殺技非使用
				strr = ",";
				strs.append(strr);		//文字を保存
				for (int j = 0;j < outChara[i]->status->specialdefault.size();j++){
					if (outChara[i]->status->specialdefault[j] == 1){
						strr = "-";
						strs.append(strr);		//文字を保存
						sprintf(charr, "%d", j);
						strr = charr;
						strs.append(strr);		//文字を保存
					}
				}
				strr = "-";
				strs.append(strr);		//文字を保存
				//作戦標的
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outComa[i]->targetOperations);
				strr = charr;
				strs.append(strr);		//文字を保存
				//作戦攻撃
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outComa[i]->styleOperations);
				strr = charr;
				strs.append(strr);		//文字を保存
				//作戦速さ
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outComa[i]->speedOperations);
				strr = charr;
				strs.append(strr);		//文字を保存
				//作戦武器
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", outComa[i]->weaponOperations);
				strr = charr;
				strs.append(strr);		//文字を保存
				
				strr = ",\n";
				strs.append(strr);		//文字を保存
			}


			strr = "#OUTDATAEND#\n\n#PLAYERDATASTART#\n";
			strs.append(strr);		//文字を保存
			for (int i = 0;i < partyStatus.size();i++){
				//所持金
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyStatus[i]->money);
				strr = charr;
				strs.append(strr);		//文字を保存
				//所持札
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyStatus[i]->tip);
				strr = charr;
				strs.append(strr);		//文字を保存
				//所持アイテム
				strr = ",";
				strs.append(strr);		//文字を保存
				for (int j = 0;j < partyStatus[i]->item.size();j++){
					strr = "-";
					strs.append(strr);		//文字を保存
					sprintf(charr, "%d", partyStatus[i]->item[j]);
					strr = charr;
					strs.append(strr);		//文字を保存
				}
				strr = "-";
				strs.append(strr);		//文字を保存
				//装備アイテム
				strr = ",";
				strs.append(strr);		//文字を保存
				for (int j = 0;j < partyStatus[i]->equipment.size();j++){
					if (partyStatus[i]->equipment[j]){
						strr = "-";
						strs.append(strr);		//文字を保存
						sprintf(charr, "%d", j);
						strr = charr;
						strs.append(strr);		//文字を保存
					}
				}
				strr = "-";
				strs.append(strr);		//文字を保存
				//預金
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", partyStatus[i]->putMoney);
				strr = charr;
				strs.append(strr);		//文字を保存
				//預けたアイテム
				strr = ",";
				strs.append(strr);		//文字を保存
				for (int j = 0;j < partyStatus[i]->putItem.size();j++){
					strr = "-";
					strs.append(strr);		//文字を保存
					sprintf(charr, "%d", partyStatus[i]->putItem[j]);
					strr = charr;
					strs.append(strr);		//文字を保存
				}
				strr = "-";
				strs.append(strr);		//文字を保存

				strr = ",\n";
				strs.append(strr);		//文字を保存
			}
			strr = "#PLAYERDATAEND#\n\n#EFFICACYDATASTART#\n";
			strs.append(strr);		//文字を保存
			//使用中特殊効果リスト
			strr = ",";
			strs.append(strr);		//文字を保存
			for (int i = 0;i < specialEfficacy.size();i++){
				if (specialEfficacy[i] == 2){
					strr = "-";
					strs.append(strr);		//文字を保存
					sprintf(charr, "%d", i);
					strr = charr;
					strs.append(strr);		//文字を保存
				}
			}
			strr = "-";
			strs.append(strr);		//文字を保存
			//非使用中特殊効果リスト
			strr = ",";
			strs.append(strr);		//文字を保存
			for (int i = 0;i < specialEfficacy.size();i++){
				if (specialEfficacy[i] == 1){
					strr = "-";
					strs.append(strr);		//文字を保存
					sprintf(charr, "%d", i);
					strr = charr;
					strs.append(strr);		//文字を保存
				}
			}
			strr = "-";
			strs.append(strr);		//文字を保存

			strr = ",\n";
			strs.append(strr);		//文字を保存
			strr = "#EFFICACYDATAEND#\n\n#ESTABLISHDATASTART#\n";
			strs.append(strr);		//文字を保存
			//難易度
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", difficulty);
			strr = charr;
			strs.append(strr);		//文字を保存
			//メッセージ表示速度
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", speakSpeed);
			strr = charr;
			strs.append(strr);		//文字を保存
			//水流の加速
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", accelType);
			strr = charr;
			strs.append(strr);		//文字を保存
			//水流の影響
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", influence);
			strr = charr;
			strs.append(strr);		//文字を保存
			//最大武器数
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", weaponMaxNum);
			strr = charr;
			strs.append(strr);		//文字を保存
			//敵の出現数
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", enemyAppear);
			strr = charr;
			strs.append(strr);		//文字を保存
			//第二雑魚の出現
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", secondFollower);
			strr = charr;
			strs.append(strr);		//文字を保存
			//必殺技の習得
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", specialLearning);
			strr = charr;
			strs.append(strr);		//文字を保存
			//攻撃バランス
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", attackBalance);
			strr = charr;
			strs.append(strr);		//文字を保存
			//防御バランス
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", guardBalance);
			strr = charr;
			strs.append(strr);		//文字を保存
			//堅さバランス
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", hardnessBalance);
			strr = charr;
			strs.append(strr);		//文字を保存
			//敵同士の当たり判定
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", enemyHit);
			strr = charr;
			strs.append(strr);		//文字を保存

			strr = ",\n#ESTABLISHDATAEND#\n\n#CHANGEDATASTART#\n";
			strs.append(strr);		//文字を保存

			//主役キャラの変更
			for (int i = 0;i < leadingCharaNum.size();i++){
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", leadingCharaNum[i]);
				strr = charr;
				strs.append(strr);		//文字を保存
			}

			strr = ",\n#CHANGEDATAEND#\n\n#AREADATASTART#\n";
			strs.append(strr);		//文字を保存

			//国番号
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", countryNum);
			strr = charr;
			strs.append(strr);		//文字を保存
			//エリア番号
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", areaNum);
			strr = charr;
			strs.append(strr);		//文字を保存

			strr = ",\n#AREADATAEND#\n\n#EVENTDATASTART#\n";
			strs.append(strr);		//文字を保存
			//賭場の許可
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", gambleOn);
			strr = charr;
			strs.append(strr);		//文字を保存

			//さんきち離脱
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", sankichileaveOn);
			strr = charr;
			strs.append(strr);		//文字を保存

			//エンディング許可
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", endingOn);
			strr = charr;
			strs.append(strr);		//文字を保存

			//一貫した難易度
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", consistentDifficulty);
			strr = charr;
			strs.append(strr);		//文字を保存

			//独りプレイ
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", solitaryOn);
			strr = charr;
			strs.append(strr);		//文字を保存

			//特殊マップ発生国番号リスト
			strr = ", ";
			strs.append(strr);		//文字を保存
			for (int i = 0;i < specialCountry.size();i++){
				strr = "-";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", specialCountry[i]);
				strr = charr;
				strs.append(strr);		//文字を保存
			}
			strr = "-";
			strs.append(strr);		//文字を保存

			//特殊マップ発生エリア番号リスト
			strr = ", ";
			strs.append(strr);		//文字を保存
			for (int i = 0;i < specialArea.size();i++){
				strr = "-";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", specialArea[i]);
				strr = charr;
				strs.append(strr);		//文字を保存
			}
			strr = "-";
			strs.append(strr);		//文字を保存

			//特殊マップ特性リスト
			strr = ", ";
			strs.append(strr);		//文字を保存
			for (int i = 0;i < mapProperty.size();i++){
				strr = "-";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", mapProperty[i]);
				strr = charr;
				strs.append(strr);		//文字を保存
			}
			strr = "-";
			strs.append(strr);		//文字を保存

			//発動中イベントスイッチリスト
			strr = ", ";
			strs.append(strr);		//文字を保存
			for (int i = 0;i < eventSwitch.size();i++){
				if (eventSwitch[i]){
					strr = "-";
					strs.append(strr);		//文字を保存
					sprintf(charr, "%d", i);
					strr = charr;
					strs.append(strr);		//文字を保存
				}
			}
			strr = "-";
			strs.append(strr);		//文字を保存
			//発動済みスイッチリスト
			strr = ", ";
			strs.append(strr);		//文字を保存
			for (int i = 0;i < eventOn.size();i++){
				if (eventOn[i]){
					strr = "-";
					strs.append(strr);		//文字を保存
					sprintf(charr, "%d", i);
					strr = charr;
					strs.append(strr);		//文字を保存
				}
			}
			strr = "-";
			strs.append(strr);		//文字を保存
			//出現中一家番号リスト
			strr = ", ";
			strs.append(strr);		//文字を保存
			for (int i = 0;i < fm.size();i++){
				if (fm[i]->processNum >= 0){
					strr = "-";
					strs.append(strr);		//文字を保存
					sprintf(charr, "%d", fm[i]->processNum);
					strr = charr;
					strs.append(strr);		//文字を保存
				}
			}
			strr = "-";
			strs.append(strr);		//文字を保存
			//一定時間後発生イベントリスト
			strr = ", ";
			strs.append(strr);		//文字を保存
			for (int i = 0;i < timeEvent.size();i++){
				strr = "-";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", timeEvent[i]);
				strr = charr;
				strs.append(strr);		//文字を保存
			}
			strr = "-";
			strs.append(strr);		//文字を保存

			strr = ",\n#EVENTDATAEND#\n\n#EXPANDEVENTDATASTART#\n";
			strs.append(strr);		//文字を保存

			//お琴予想参加
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", battleOkotoOn);
			strr = charr;
			strs.append(strr);		//文字を保存

			strr = ",\n#EXPANDEVENTDATAEND#\n";
			strs.append(strr);		//文字を保存



			
			pass1 = 0;
			for (int i = 0;i < partyChara.size();i++){
				for (int j = 0;j < partyChara[i]->status->charaName.size();j += 2){
					string thisStr = partyChara[i]->status->charaName.substr(j, 2);
					etc->StringPass(thisStr, pass1);
				}
				pass1 += partyChara[i]->status->chaNum * 6;
				pass1 += partyChara[i]->status->party * 163;
				pass1 += partyChara[i]->status->pBaseStatus * 41;
				pass1 += partyChara[i]->status->kBaseStatus * 703;
				pass1 += partyChara[i]->status->wBaseStatus * 593;
				pass1 *= partyChara[i]->status->tBaseStatus + 7;
				pass1 += partyChara[i]->status->aBaseStatus * 3;
				pass1 *= partyChara[i]->status->jBaseStatus + 71;
				pass1 += partyChara[i]->status->gBaseStatus * 19;
				pass1 *= partyChara[i]->status->hBaseStatus + 71;
				pass1 *= partyChara[i]->status->eBaseStatus + 12;
				pass1 *= partyChara[i]->status->sBaseStatus + 49;
				pass1 += partyChara[i]->status->eStatus * 2819;
				pass1 += partyChara[i]->status->sStatus + 75649;
				pass1 += partyChara[i]->status->pDivide * 67857 + 4435;
				pass1 += partyChara[i]->status->kDivide * 5670 + 3456;
				pass1 += partyChara[i]->status->wDivide * 1765 + 98347;
				pass1 += partyChara[i]->status->tDivide * 454 + 47679;
				pass1 += partyChara[i]->status->aDivide * 11189 + 73;
				pass1 += partyChara[i]->status->jDivide * 874 + 2100064;
				pass1 += partyChara[i]->status->gDivide * 914 + 62666;
				pass1 += partyChara[i]->status->hDivide * 5559 + 670;
				pass1 += partyChara[i]->status->eDivide * 3 + 8032753;
				pass1 += partyChara[i]->status->sDivide * 453 + 186534;
				pass1 += partyChara[i]->status->experience * 39 + 7346912;
				pass1 += partyChara[i]->status->takeWeaponType * 448 + 4563;
				pass1 += partyComa[i]->targetOperations * 333 + 395;
				pass1 += partyComa[i]->styleOperations * 50321 + 111;
				pass1 += partyComa[i]->speedOperations * 432 + 64;
				pass1 += partyComa[i]->weaponOperations * 91 + 1050;
				for (int j = 0;j < partyChara[i]->status->specialdefault.size();j++){
					if (partyChara[i]->status->specialdefault[j] == 2){
						pass1 += j * 48 + 133354563;
					}
				}
				for (int j = 0;j < partyChara[i]->status->specialdefault.size();j++){
					if (partyChara[i]->status->specialdefault[j] == 1){
						pass1 *= j * 7850 + 6743;
					}
				}
				pass1 *= i + 3;
			}
			for (int i = 0;i < outChara.size();i++){
				for (int j = 0;j < outChara[i]->status->charaName.size();j += 2){
					string thisStr = outChara[i]->status->charaName.substr(j, 2);
					etc->StringPass(thisStr, pass1);
				}
				pass1 += outChara[i]->status->chaNum * 6;
				pass1 += outChara[i]->status->party * 163;
				pass1 += outChara[i]->status->pBaseStatus * 41;
				pass1 += outChara[i]->status->kBaseStatus * 703;
				pass1 += outChara[i]->status->wBaseStatus * 593;
				pass1 *= outChara[i]->status->tBaseStatus + 7;
				pass1 += outChara[i]->status->aBaseStatus * 3;
				pass1 *= outChara[i]->status->jBaseStatus + 71;
				pass1 += outChara[i]->status->gBaseStatus * 19;
				pass1 *= outChara[i]->status->hBaseStatus + 71;
				pass1 *= outChara[i]->status->eBaseStatus + 12;
				pass1 *= outChara[i]->status->sBaseStatus + 49;
				pass1 += outChara[i]->status->eStatus * 2819;
				pass1 += outChara[i]->status->sStatus + 75649;
				pass1 += outChara[i]->status->pDivide * 67857 + 4435;
				pass1 += outChara[i]->status->kDivide * 5670 + 3456;
				pass1 += outChara[i]->status->wDivide * 1765 + 98347;
				pass1 += outChara[i]->status->tDivide * 454 + 47679;
				pass1 += outChara[i]->status->aDivide * 11189 + 73;
				pass1 += outChara[i]->status->jDivide * 874 + 2100064;
				pass1 += outChara[i]->status->gDivide * 914 + 62666;
				pass1 += outChara[i]->status->hDivide * 5559 + 670;
				pass1 += outChara[i]->status->eDivide * 3 + 8032753;
				pass1 += outChara[i]->status->sDivide * 453 + 186534;
				pass1 += outChara[i]->status->experience * 39 + 7346912;
				pass1 += outChara[i]->status->takeWeaponType * 448 + 4563;
				pass1 += outComa[i]->targetOperations * 333 + 395;
				pass1 += outComa[i]->styleOperations * 50321 + 111;
				pass1 += outComa[i]->speedOperations * 432 + 64;
				pass1 += outComa[i]->weaponOperations * 91 + 1050;
				for (int j = 0;j < outChara[i]->status->specialdefault.size();j++){
					if (outChara[i]->status->special[j] == 2){
						pass1 += j * 48 + 133354563;
					}
				}
				for (int j = 0;j < outChara[i]->status->specialdefault.size();j++){
					if (outChara[i]->status->special[j] == 1){
						pass1 *= j * 7850 + 6743;
					}
				}
				pass1 *= i + 3;
			}
			for (int i = 0;i < partyStatus.size();i++){
				pass1 += partyStatus[i]->money * 3446 + 78;
				pass1 += partyStatus[i]->tip * 1062 + 4381;
				for (int j = 0;j < partyStatus[i]->item.size();j++){
					pass1 *= partyStatus[i]->item[j] * 775 + 14636;
				}
				for (int j = 0;j < partyStatus[i]->equipment.size();j++){
					if (partyStatus[i]->equipment[j]) pass1 *= j * 61 + 3;
				}
				pass1 += partyStatus[i]->putMoney * 761 + 19;
				for (int j = 0;j < partyStatus[i]->putItem.size();j++){
					pass1 *= partyStatus[i]->putItem[j] * 84 + 5289;
				}
				pass1 *= i + 4;
			}
			for (int i = 0;i < specialEfficacy.size();i++){
				if (specialEfficacy[i] == 2){
					pass1 += i * 5991 + 753617;
				}
			}
			for (int i = 0;i < specialEfficacy.size();i++){
				if (specialEfficacy[i] == 1){
					pass1 += i * 701 + 222;
				}
			}
			pass1 *= difficulty * 539 + 734691201;
			pass1 += speakSpeed * 113451 + 478963424;
			pass1 *= accelType * 6572 + 907678215;
			pass1 += influence * 98 + 4;
			pass1 *= weaponMaxNum * 213 + 7680;
			pass1 += enemyAppear * 859 + 805342316;
			pass1 *= secondFollower * 7654 + 347;
			pass1 += specialLearning * 453 + 146802351643;
			pass1 *= attackBalance * 4164 + 235767;
			pass1 += guardBalance * 74 + 977580;
			pass1 *= hardnessBalance * 401 + 60403;
			pass1 += enemyHit * 7770 + 54568;

			pass1 *= leadingCharaNum[0] * 25 + 4256;
			pass1 += leadingCharaNum[1] * 8 + 2382;
			pass1 *= leadingCharaNum[2] * 47 + 745;
			pass1 += leadingCharaNum[3] * 8331 + 51168;

			pass1 *= countryNum * 73 + 875036;
			pass1 += areaNum * 8735 + 757778344555;

			pass1 += gambleOn * 747 + 234829;
			pass1 += sankichileaveOn * 832 + 14;
			pass1 += endingOn * 32 + 291;
			pass1 += consistentDifficulty * 128 + 66;
			pass1 += solitaryOn * 906 + 8357;
			for (int i = 0;i < specialCountry.size();i++){
				pass1 += specialCountry[i] * 13 + 518;
			}
			for (int i = 0;i < specialArea.size();i++){
				pass1 *= specialArea[i] * 843 + 4544;
			}
			for (int i = 0;i < mapProperty.size();i++){
				pass1 *= mapProperty[i] * 547 + 1857;
			}
			for (int i = 0;i < eventSwitch.size();i++){
				if (eventSwitch[i]){
					pass1 += i * 1843 + 599;
				}
			}
			for (int i = 0;i < eventOn.size();i++){
				if (eventOn[i]){
					pass1 += i * 741 + 907;
				}
			}
			for (int i = 0;i < fm.size();i++){
				if (fm[i]->processNum >= 0){
					pass1 += fm[i]->processNum * 3171 + 61;
				}
			}
			for (int i = 0;i < timeEvent.size();i++){
				pass1 += timeEvent[i] * 14 + 7384;
			}
			pass1 *= battleOkotoOn * 33 + 562;

			string passstr;
			sprintf(charr, "%d", pass1);
			passstr = charr;

			pass2 = 0;
			for (int i = 0;i < partyChara.size();i++){
				pass2 += partyChara[i]->status->charaName.size() + 65754;
				pass2 += partyChara[i]->status->chaNum * 56765;
				pass2 += partyChara[i]->status->kBaseStatus * 634456;
				pass2 += partyChara[i]->status->wBaseStatus * 10763;
				pass2 += partyChara[i]->status->aBaseStatus * 234;
				pass2 *= partyChara[i]->status->jBaseStatus + 954;
				pass2 += partyChara[i]->status->gBaseStatus * 176579;
				pass2 *= partyChara[i]->status->eBaseStatus + 2436;
				pass2 *= partyChara[i]->status->sBaseStatus + 7862;
				pass2 += partyChara[i]->status->eStatus * 456;
				pass2 *= partyChara[i]->status->sStatus + 18;
				pass2 += partyChara[i]->status->kDivide * 4332 + 35464576;
				pass2 += partyChara[i]->status->wDivide * 23425 + 23447;
				pass2 += partyChara[i]->status->jDivide * 814 + 2346564;
				pass2 += partyChara[i]->status->gDivide * 43 + 621;
				pass2 *= partyChara[i]->status->hDivide * 532 + 9874;
				pass2 += partyChara[i]->status->sDivide * 111 + 222227;
				pass2 *= partyChara[i]->status->experience * 567 + 67274587;
				for (int j = 0;j < partyChara[i]->status->specialdefault.size();j++){
					if (partyChara[i]->status->specialdefault[j] == 2){
						pass2 += j * 879456 + 56753;
					}
				}
			}
			for (int i = 0;i < partyStatus.size();i++){
				pass2 += partyStatus[i]->money * 213423 + 678768;
				for (int j = 0;j < partyStatus[i]->item.size();j++){
					pass2 *= partyStatus[i]->item[j] * 342 + 1543576;
				}
			}
			for (int i = 0;i < specialEfficacy.size();i++){
				if (specialEfficacy[i] == 2){
					pass2 *= i * 67330 + 4532;
				}
			}
			pass2 *= difficulty * 43257 + 435;
			pass2 += speakSpeed * 1251 + 7633;
			pass2 *= weaponMaxNum * 935 + 74;
			pass2 += enemyAppear * 3443 + 575689;
			pass2 += specialLearning * 23425432 + 56858;
			pass2 += areaNum * 2345 + 789567464;
			pass2 *= pass1;
			sprintf(charr, "%d", pass2);
			strr = charr;
			passstr.append(strr);		//文字を保存

			pass2 += secondFollower * 7564876 + 789567464;
			for (int i = 0;i < partyChara.size();i++){
				pass2 *= partyChara[i]->status->hBaseStatus * 435 + 76547;
				pass2 *= partyChara[i]->status->eBaseStatus * 877864 + 54612;
			}
			pass2 += pass1 * 564566457 + 5492582425;
			sprintf(charr, "%d\n", pass2);
			strr = charr;
			passstr.append(strr);		//文字を保存

			passstr.append(strs);		//文字を保存

			sprintf(fileChar, "Datas/Save%d.txt", saveCursor);
			fo.open(fileChar);
			fo.write(passstr.c_str(), passstr.size());
			fo.close();
			strs.clear();
			passstr.clear();
			
/*			passstr.append(strstotal);		//文字を保存
			sprintf(fileChar, "Datas/TotalSave.txt");
			fo.open(fileChar);
			fo.write(passstr.c_str(), passstr.size());
			fo.close();
*/			TotalSave();

			//セーブデータ読み込み
			sprintf(fileChar, "Datas/Save%d.txt", saveCursor);
			fi.open(fileChar, ios::in | ios::binary);
//			fi.open(fileChar);
			if (fi){
				SaveDataOn[saveCursor] = true;
				nameSaveData[saveCursor].clear();
				totalSaveData[saveCursor].clear();
				useSaveData[saveCursor].clear();
				char cha1[2];
				char cha2[2];
				char chan[4];
				sprintf(cha1, "");
				sprintf(cha2, "");
				while(!fi.eof()) //ファイルの最後にきたら終了
				{
					cha2[0] = '\0';
					sprintf(cha2, "%s", cha1);
					fi.read(cha1, 1);
					cha1[1] = '\0';
					sprintf(chan, "%s%s", cha2, cha1);
					if (strcmp(chan, "\r\n") == 0){	//改行
						strs.append(cha1);		//文字を保存
						int point = strs.find("\r\n", 0);
						strs = strs.substr(0, point);
						strvec.push_back(new string(strs, 0, strs.size()));
						strs = "";
//						if (fi.good()) fi.seekg(2, ios::cur);
					}else{
						strs.append(cha1);		//文字を保存
					}
				}
				fi.close();
				start = 0;
				end = 1;
				for (int h = 0;h < strvec.size();h++){
					if ((LPCTSTR)strcmp(strvec[h]->c_str(), "#CHARADATASTART#") == 0) start = h;
				}
				for (int h = 0;h < strvec.size();h++){
					if ((LPCTSTR)strcmp(strvec[h]->c_str(), "#CHARADATAEND#") == 0) end = h;
				}
				str = "";
				for (int g = 0;g < end - start - 1;g++){
					string strr;
					int h = 0;int j = 0;
					h = strvec[g + start + 1]->find(",",0) + 1;
					j = strvec[g + start + 1]->find(",",h);
					str.append(strvec[g + start + 1]->substr(h, j - h));		//文字を保存
					nameSaveData[saveCursor].push_back(str);
					str = "";
				}
				vector<int> party;
				for (int g = 0;g < end - start - 1;g++){
					string strr;
					totalSaveData[saveCursor].push_back(0);
					int h = 0;
					for (int j = 0;j < 2;j++){
						h = strvec[g + start + 1]->find(",",h) + 1;
					}
					int j = 0;
					h = strvec[g + start + 1]->find(",",h) + 1;
					j = strvec[g + start + 1]->find(",",h);
					str.append(strvec[g + start + 1]->substr(h, j - h));		//文字を保存
					int l;
					l = atol(str.c_str());
					party.push_back(l);
					str = "";
					for (int l = 0;l < 10;l++){
						h = strvec[g + start + 1]->find(",",h) + 1;
						j = strvec[g + start + 1]->find(",",h);
						str.append(strvec[g + start + 1]->substr(h, j - h));		//文字を保存
						int h;
						h = atol(str.c_str());
						totalSaveData[saveCursor][g] += h;
						str = "";
					}
				}
				for (int h = 1;h <= 2;h++){
					bool partyOn = false;
					for (int j = 0;j < party.size();j++){
						if (party[j] == h){
							useSaveData[saveCursor].push_back(j);
							partyOn = true;
						}
					}
					if (!partyOn){
						for (int j = 0;j < party.size();j++){
							if (party[j] == 0){
								useSaveData[saveCursor].push_back(j);
								break;
							}
						}
					}
				}
				for (int i = 0;i < strvec.size();i++){
					delete strvec[i];
				}
				strvec.clear();
			}


			str = "ばっちり　きろくしました";
			delete spchas[0];
			spchas[0] = new SpeakChara(stcha[0], str);
			speakCount[0] = 500 / (speakSpeed + 1);
			tradeFlow = 0;
			menuCursorX = 1;
			sound[22]->play(false);
		}
	}
	

	if (menuScreenX > -640 * pageNumX) menuScreenX -= 16;
	else if (menuScreenX < -640 * pageNumX) menuScreenX += 64;
	
	
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(27, 63, 95));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 80, 641, 401);

	string str;
	str = "心　げーむないようの　きろく　心";
	stcha[0]->Draw(hdcSurface, str, 192, 96);
	for (int i = 0;i < SaveDataOn.size();i++){
		if (SaveDataOn[i]){
			string thisString;
			for (int j = 0;j < useSaveData[i].size();j++){
				int h;
				string thisString;
				h = totalSaveData[i][useSaveData[i][j]];
				sprintf(statuschar, "%d0", h % 10);
				str = statuschar;
				thisString = statuschar;
				h = h / 10;
				for (int k = 0;k < 4;k++){
					if (h > 0){
						sprintf(statuschar, "%d0", h % 10);
						str = statuschar;
						h = h / 10;
						str.append(thisString);
						thisString = str;
					}
				}
				if (i < 4){
					stcha[0]->Draw(hdcSurface, nameSaveData[i][useSaveData[i][j]], 32 + 144 * j, 176 + 64 * i);
					stcha[0]->Draw(hdcSurface, str, 112 + 144 * j, 176 + 64 * i);
				}else{
					stcha[0]->Draw(hdcSurface, nameSaveData[i][useSaveData[i][j]], 352 + 144 * j, 176 + 64 * (i - 4));
					stcha[0]->Draw(hdcSurface, str, 432 + 144 * j, 176 + 64 * (i - 4));
				}
			}
			str = "でーた";
			sprintf(statuschar, "%d0", i);
			thisString = statuschar;
			str.append(thisString);
			if (i < 4){
				stcha[0]->Draw(hdcSurface, str, 32, 144 + 64 * i);
			}else{
				stcha[0]->Draw(hdcSurface, str, 352, 144 + 64 * (i - 4));
			}
		}else{
			str = "でーたはありません";
			if (i < 4){
				stcha[0]->Draw(hdcSurface, str, 32, 144 + 64 * i);
			}else{
				stcha[0]->Draw(hdcSurface, str, 352, 144 + 64 * (i - 4));
			}
		}
	}
	if (tradeFlow == 0){
	}else if (tradeFlow == 1){
		str = "きろくしますか？";
		stcha[0]->Draw(hdcSurface, str, 96, 416);
		str = "きろくする　　　やっぱりやめる";
		stcha[0]->Draw(hdcSurface, str, 112, 448);
		if (cursorCount >= 16){
			str = "＞";
			stcha[0]->Draw(hdcSurface, str, 96 + 128 * menuCursorX, 448);
		}
	}
	if (cursorCount >= 16){
		str = "＞";
		if (saveCursor < 4){
			stcha[0]->Draw(hdcSurface, str, 16, 144 + 64 * saveCursor);
		}else{
			stcha[0]->Draw(hdcSurface, str, 336, 144 + 64 * (saveCursor - 4));
		}
	}
	if (spchas[0]){
		spchas[0]->ShortSpeakDraw(hdcSurface, speakSpeed, 0, 0);
		if (speakCount[0] == 0){
			delete spchas[0];
			spchas[0] = NULL;
		}
	}


	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;


	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}
	
//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());
}


//作戦
void CScreenStage::OperationsShow(void)
{
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int x = 0;
	int y = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	for (int i = 0;i < playerNum;i++){
		if (inpc[i]->xPush > 0){
			xPush = 1;
			inputEnd = true;
		}else if (inpc[i]->xPush < 0){
			xPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->yPush > 0){
			yPush = 1;
			inputEnd = true;
		}else if (inpc[i]->yPush < 0){
			yPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->x > 0){
			x = 1;
			inputEnd = true;
		}else if (inpc[i]->x < 0){
			x = -1;
			inputEnd = true;
		}
		if (inpc[i]->y > 0){
			y = 1;
			inputEnd = true;
		}else if (inpc[i]->y < 0){
			y = -1;
			inputEnd = true;
		}
		if (inpc[i]->punchPush > 0){
			punchPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->startPush > 0){
			startPush = 1;
			inputEnd = true;
		}
		if (inputEnd) break; 
	}
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->party == pageNumX + 1) thisChara = chara[i];
	}

	if (guidanceOn){
		targetOperations.clear();
		styleOperations.clear();
		speedOperations.clear();
		weaponOperations.clear();
		targetOperations.resize(playerNum + COMNum);
		styleOperations.resize(playerNum + COMNum);
		speedOperations.resize(playerNum + COMNum);
		weaponOperations.resize(playerNum + COMNum);
		//作戦情報読み込み
		for (int i = 0;i < partyComa.size();i++){
			if (partyComa[i]->chara->status->party > 0){
				if (partyComa[i]->targetOperations == 0) targetOperations[partyComa[i]->chara->status->party - 1] = 5;
				else targetOperations[partyComa[i]->chara->status->party - 1] = partyComa[i]->targetOperations - 1;
				if (partyComa[i]->styleOperations == 0) styleOperations[partyComa[i]->chara->status->party - 1] = 3;
				else styleOperations[partyComa[i]->chara->status->party - 1] = partyComa[i]->styleOperations - 1;
				if (partyComa[i]->speedOperations == 0) speedOperations[partyComa[i]->chara->status->party - 1] = 4;
				else speedOperations[partyComa[i]->chara->status->party - 1] = partyComa[i]->speedOperations - 1;
				if (partyComa[i]->weaponOperations == 0) weaponOperations[partyComa[i]->chara->status->party - 1] = 4;
				else weaponOperations[partyComa[i]->chara->status->party - 1] = partyComa[i]->weaponOperations - 1;
			}
		}
		guidanceOn = false;
	}

	
	if (yPush > 0) menuCursorY++;
	else if (yPush < 0) menuCursorY--;
	
	if (y > 0 && yPushCount < 32) yPushCount++;
	else if (y < 0 && yPushCount > -32) yPushCount--;
	else if (y == 0) yPushCount = 0;
	if (yPushCount == 32){
		menuCursorY++;
		yPushCount -= 4;
		sound[23]->play(false);
	}else if (yPushCount == -32){
		menuCursorY--;
		yPushCount += 4;
		sound[23]->play(false);
	}
	if (menuCursorY < 0) menuCursorY++;
	else if (menuCursorY >= 4) menuCursorY--;
	else if (yPush != 0) sound[23]->play(false);
	//狙い
	if (menuCursorY == 0){
		if (xPush > 0) targetOperations[pageNumX]++;
		else if (xPush < 0) targetOperations[pageNumX]--;
		if (targetOperations[pageNumX] > 250) targetOperations[pageNumX] = 0;
		else if (targetOperations[pageNumX] > 5) targetOperations[pageNumX]--;
		else if (xPush != 0) sound[23]->play(false);
	//攻撃スタイル
	}else if (menuCursorY == 1){
		if (xPush > 0) styleOperations[pageNumX]++;
		else if (xPush < 0) styleOperations[pageNumX]--;
		if (styleOperations[pageNumX] > 250) styleOperations[pageNumX] = 0;
		else if (styleOperations[pageNumX] > 3) styleOperations[pageNumX]--;
		else if (xPush != 0) sound[23]->play(false);
	//スピード
	}else if (menuCursorY == 2){
		if (xPush > 0) speedOperations[pageNumX]++;
		else if (xPush < 0) speedOperations[pageNumX]--;
		if (speedOperations[pageNumX] > 250) speedOperations[pageNumX] = 0;
		else if (speedOperations[pageNumX] > 4) speedOperations[pageNumX]--;
		else if (xPush != 0) sound[23]->play(false);
	//武器
	}else if (menuCursorY == 3){
		if (xPush > 0) weaponOperations[pageNumX]++;
		else if (xPush < 0) weaponOperations[pageNumX]--;
		if (weaponOperations[pageNumX] > 250) weaponOperations[pageNumX] = 0;
		else if (weaponOperations[pageNumX] > 4) weaponOperations[pageNumX]--;
		else if (xPush != 0) sound[23]->play(false);
	}


	if (punchPush > 0 || kickPush > 0 || startPush > 0){
		Menu = 2;
		bgms[0]->stop();
		if (bgms[0]) delete bgms[0];
		bgms[0] = NULL;
		sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
		sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		if (punchPush > 0 || startPush > 0){
			//作戦情報反映
			for (int i = 0;i < partyComa.size();i++){
				if (partyComa[i]->chara->status->party > 0){
					if (targetOperations[partyComa[i]->chara->status->party - 1] == 5) partyComa[i]->targetOperations = 0;
					else partyComa[i]->targetOperations = targetOperations[partyComa[i]->chara->status->party - 1] + 1;
					if (styleOperations[partyComa[i]->chara->status->party - 1] == 3) partyComa[i]->styleOperations = 0;
					else partyComa[i]->styleOperations = styleOperations[partyComa[i]->chara->status->party - 1] + 1;
					if (speedOperations[partyComa[i]->chara->status->party - 1] == 4) partyComa[i]->speedOperations = 0;
					else partyComa[i]->speedOperations = speedOperations[partyComa[i]->chara->status->party - 1] + 1;
					if (weaponOperations[partyComa[i]->chara->status->party - 1] == 4) partyComa[i]->weaponOperations = 0;
					else partyComa[i]->weaponOperations = weaponOperations[partyComa[i]->chara->status->party - 1] + 1;
				}
			}
		}
		targetOperations.clear();
		styleOperations.clear();
		speedOperations.clear();
		weaponOperations.clear();
	}
	if (selectPush > 0){
		pageNumX++;
		menuCursorY = 0;
		sound[22]->play(false);
		if (pageNumX >= playerNum + COMNum){
			pageNumX = 0;
		}
	}

	if (menuScreenX > -640 * pageNumX) menuScreenX -= 16;
	else if (menuScreenX < -640 * pageNumX) menuScreenX += 64;
	
	
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(27, 63, 95));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 80, 641, 401);

	string str;
	int followerNum = 0;
	int transfer = 0;
	if (Menu != 2){
		for (int i = 0;i < partyComa.size();i++){
			if (partyComa[i]->chara->status->party > 0){
				int page = partyComa[i]->chara->status->party - 1;
				str = "心　　　　　　の　さくせん　心";
				stcha[0]->Draw(hdcSurface, str, 192 + menuScreenX + page * 640, 96);
				str = partyComa[i]->chara->status->charaName;
				stcha[0]->Draw(hdcSurface, str, 224 + menuScreenX + page * 640, 96);
				str = "せいかく　…　";
				if (partyComa[i]->COMData[PERSONALITY] == 0){
					str.append("じぶんかって");
				}else if (partyComa[i]->COMData[PERSONALITY] == 1){
					str.append("わがまま");
				}else if (partyComa[i]->COMData[PERSONALITY] == 2){
					str.append("きぶんや");
				}else if (partyComa[i]->COMData[PERSONALITY] == 3){
					str.append("やるときはやる");
				}else if (partyComa[i]->COMData[PERSONALITY] == 4){
					str.append("がらすのはーと");
				}else if (partyComa[i]->COMData[PERSONALITY] == 5){
					str.append("よくわからない");
				}else if (partyComa[i]->COMData[PERSONALITY] == 6){
					str.append("おこるときけん");
				}else if (partyComa[i]->COMData[PERSONALITY] == 7){
					str.append("きょうりょくてき");
				}
				stcha[0]->Draw(hdcSurface, str, 64 + menuScreenX + page * 640, 128);
				str = "じょうたい　…　";
				if (partyComa[i]->chara->status->player > 0){
					str.append("ぷれいやー　です");
				}else{
					str.append("ＣＯＭ　です");
				}
				stcha[0]->Draw(hdcSurface, str, 336 + menuScreenX + page * 640, 128);
				str = "心　ねらい　心";
				stcha[0]->Draw(hdcSurface, str, 256 + menuScreenX + page * 640, 160);
				str = "ちかいやつ　　よわいやつ　　おなじやつ　　つよいやつ　　ちがうやつ　　まかせる";
				stcha[1]->Draw(hdcSurface, str, 16 + menuScreenX + page * 640, 192);
				if (targetOperations[page] == 0){
					str = "ちかいやつ";
				}else if (targetOperations[page] == 1){
					str = "よわいやつ";
				}else if (targetOperations[page] == 2){
					str = "おなじやつ";
				}else if (targetOperations[page] == 3){
					str = "つよいやつ";
				}else if (targetOperations[page] == 4){
					str = "ちがうやつ";
				}else if (targetOperations[page] == 5){
					str = "まかせる";
				}
				stcha[0]->Draw(hdcSurface, str, 16 + 112 * targetOperations[page] + menuScreenX + page * 640, 192);
				str = "心　こうげき　すたいる　心";
				stcha[0]->Draw(hdcSurface, str, 208 + menuScreenX + page * 640, 224);
				str = "ちかよる　　　はなれる　　　のーまる　　　まかせる";
				stcha[1]->Draw(hdcSurface, str, 112 + menuScreenX + page * 640, 256);
				if (styleOperations[page] == 0){
					str = "ちかよる";
				}else if (styleOperations[page] == 1){
					str = "はなれる";
				}else if (styleOperations[page] == 2){
					str = "のーまる";
				}else if (styleOperations[page] == 3){
					str = "まかせる";
				}
				stcha[0]->Draw(hdcSurface, str, 112 + 112 * styleOperations[page] + menuScreenX + page * 640, 256);
				str = "心　すぴーど　心";
				stcha[0]->Draw(hdcSurface, str, 256 + menuScreenX + page * 640, 288);
				str = "そっこう　　　じっくり　　　のーまる　　　もてあそび　　まかせる";
				stcha[1]->Draw(hdcSurface, str, 64 + menuScreenX + page * 640, 320);
				if (speedOperations[page] == 0){
					str = "そっこう";
				}else if (speedOperations[page] == 1){
					str = "じっくり";
				}else if (speedOperations[page] == 2){
					str = "のーまる";
				}else if (speedOperations[page] == 3){
					str = "もてあそび";
				}else if (speedOperations[page] == 4){
					str = "まかせる";
				}
				stcha[0]->Draw(hdcSurface, str, 64 + 112 * speedOperations[page] + menuScreenX + page * 640, 320);
				str = "心　ぶき　心";
				stcha[0]->Draw(hdcSurface, str, 272 + menuScreenX + page * 640, 352);
				str = "なげまくり　　つかう　　　　のーまる　　　いらない　　　まかせる";
				stcha[1]->Draw(hdcSurface, str, 64 + menuScreenX + page * 640, 384);
				if (weaponOperations[page] == 0){
					str = "なげまくり";
				}else if (weaponOperations[page] == 1){
					str = "つかう";
				}else if (weaponOperations[page] == 2){
					str = "のーまる";
				}else if (weaponOperations[page] == 3){
					str = "いらない";
				}else if (weaponOperations[page] == 4){
					str = "まかせる";
				}
				stcha[0]->Draw(hdcSurface, str, 64 + 112 * weaponOperations[page] + menuScreenX + page * 640, 384);
				if (cursorCount < 16){
					str = "＞";
					if (menuCursorY == 0){
						stcha[0]->Draw(hdcSurface, str, 0 + 112 * targetOperations[page] + menuScreenX + page * 640, 192);
					}else if (menuCursorY == 1){
						stcha[0]->Draw(hdcSurface, str, 96 + 112 * styleOperations[page] + menuScreenX + page * 640, 256);
					}else if (menuCursorY == 2){
						stcha[0]->Draw(hdcSurface, str, 48 + 112 * speedOperations[page] + menuScreenX + page * 640, 320);
					}else if (menuCursorY == 3){
						stcha[0]->Draw(hdcSurface, str, 48 + 112 * weaponOperations[page] + menuScreenX + page * 640, 384);
					}
				}
			}
		}
	}
	if (spchas[0]){
		spchas[0]->ShortSpeakDraw(hdcSurface, speakSpeed, 0, 0);
		if (speakCount[0] == 0){
			delete spchas[0];
			spchas[0] = NULL;
		}
	}


	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;


	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}

//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());
}



//設定
void CScreenStage::EstablishShow(void)
{
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int x = 0;
	int y = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	for (int i = 0;i < playerNum;i++){
		if (inpc[i]->xPush > 0){
			xPush = 1;
			inputEnd = true;
		}else if (inpc[i]->xPush < 0){
			xPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->yPush > 0){
			yPush = 1;
			inputEnd = true;
		}else if (inpc[i]->yPush < 0){
			yPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->x > 0){
			x = 1;
			inputEnd = true;
		}else if (inpc[i]->x < 0){
			x = -1;
			inputEnd = true;
		}
		if (inpc[i]->y > 0){
			y = 1;
			inputEnd = true;
		}else if (inpc[i]->y < 0){
			y = -1;
			inputEnd = true;
		}
		if (inpc[i]->punchPush > 0){
			punchPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->startPush > 0){
			startPush = 1;
			inputEnd = true;
		}
		if (inputEnd) break; 
	}
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->party == pageNumX + 1) thisChara = chara[i];
	}
	
	if (yPush > 0) menuCursorY++;
	else if (yPush < 0) menuCursorY--;
	
	if (y > 0 && yPushCount < 32) yPushCount++;
	else if (y < 0 && yPushCount > -32) yPushCount--;
	else if (y == 0) yPushCount = 0;
	if (yPushCount == 32){
		menuCursorY++;
		yPushCount -= 4;
		sound[23]->play(false);
	}else if (yPushCount == -32){
		menuCursorY--;
		yPushCount += 4;
		sound[23]->play(false);
	}
	if (menuCursorY < 0) menuCursorY++;
	else if (menuCursorY >= 12) menuCursorY--;
	else if (yPush != 0) sound[23]->play(false);
	//難易度
	if (menuCursorY == 0){
		if (xPush > 0) difficulty++;
		else if (xPush < 0) difficulty--;
		if (difficulty > 6) difficulty--;
		else if (difficulty < 0) difficulty++;
		else if (xPush != 0) sound[23]->play(false);
	//メッセージスピード
	}else if (menuCursorY == 1){
		if (xPush > 0) speakSpeed++;
		else if (xPush < 0) speakSpeed--;
		if (speakSpeed > 4) speakSpeed--;
		else if (speakSpeed < 0) speakSpeed++;
		else if (xPush != 0) sound[23]->play(false);
	//水流
	}else if (menuCursorY == 2){
		if (xPush > 0) accelType++;
		else if (xPush < 0) accelType--;
		if (accelType > 4) accelType--;
		else if (accelType < 0) accelType++;
		else if (xPush != 0) sound[23]->play(false);
	//水流の影響
	}else if (menuCursorY == 3){
		if (xPush > 0) influence++;
		else if (xPush < 0) influence--;
		if (influence > 2) influence--;
		else if (influence < 0) influence++;
		else if (xPush != 0) sound[23]->play(false);
	//武器の上限
	}else if (menuCursorY == 4){
		if (xPush > 0) weaponMaxNum++;
		else if (xPush < 0) weaponMaxNum--;
		if (weaponMaxNum > 8) weaponMaxNum--;
		else if (weaponMaxNum < 4) weaponMaxNum++;
		else if (xPush != 0) sound[23]->play(false);
	//敵の出現
	}else if (menuCursorY == 5){
		if (xPush > 0) enemyAppear++;
		else if (xPush < 0) enemyAppear--;
		if (enemyAppear > 4) enemyAppear--;
		else if (enemyAppear < 1) enemyAppear++;
		else if (xPush != 0) sound[23]->play(false);
	//手下の総数
	}else if (menuCursorY == 6){
		if (xPush > 0) secondFollower++;
		else if (xPush < 0) secondFollower--;
		if (secondFollower > 2) secondFollower--;
		else if (secondFollower < 0) secondFollower++;
		else if (xPush != 0) sound[23]->play(false);
	//必殺技の習得
	}else if (menuCursorY == 7){
		if (xPush > 0 && !specialLearning){
			specialLearning = true;
			sound[23]->play(false);
		}else if (xPush < 0 && specialLearning){
			specialLearning = false;
			sound[23]->play(false);
		}
	//攻撃力の全体バランス
	}else if (menuCursorY == 8){
		if (xPush > 0) attackBalance++;
		else if (xPush < 0) attackBalance--;
		if (attackBalance > 4) attackBalance--;
		else if (attackBalance < 0) attackBalance++;
		else if (xPush != 0) sound[23]->play(false);
	//守備力の全体バランス
	}else if (menuCursorY == 9){
		if (xPush > 0) guardBalance++;
		else if (xPush < 0) guardBalance--;
		if (guardBalance > 4) guardBalance--;
		else if (guardBalance < 0) guardBalance++;
		else if (xPush != 0) sound[23]->play(false);
	//堅さの全体バランス
	}else if (menuCursorY == 10){
		if (xPush > 0) hardnessBalance++;
		else if (xPush < 0) hardnessBalance--;
		if (hardnessBalance > 4) hardnessBalance--;
		else if (hardnessBalance < 0) hardnessBalance++;
		else if (xPush != 0) sound[23]->play(false);
	//敵同士の当たり判定
	}else if (menuCursorY == 11){
		if (xPush > 0 && !enemyHit){
			enemyHit = true;
			sound[23]->play(false);
		}else if (xPush < 0 && enemyHit){
			enemyHit = false;
			sound[23]->play(false);
		}
	}
	if (punchPush > 0 || kickPush > 0 || startPush > 0){
		Menu = 2;
		bgms[0]->stop();
		if (bgms[0]) delete bgms[0];
		bgms[0] = NULL;
		sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
		sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
	}

	if (menuCursorY / 4 > pageNumX){
		pageNumX++;
	}else if (menuCursorY / 4 < pageNumX){
		pageNumX--;
	}

	if (menuScreenX > -640 * pageNumX) menuScreenX -= 16;
	else if (menuScreenX < -640 * pageNumX) menuScreenX += 16;
	
	
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(27, 63, 95));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 80, 641, 401);

	string str;
	int followerNum = 0;
	int transfer = 0;
	str = "心　なんいど　心";
	stcha[0]->Draw(hdcSurface, str, 256 + menuScreenX, 96);
	str = "ちょやさ　　やさしい　　やややさ　　ふつう　　　ややむず　　むずい　　　ちょむず";
	stcha[1]->Draw(hdcSurface, str, 0 + menuScreenX, 128);
	if (difficulty == 0){
		str = "ちょやさ";
		stcha[0]->Draw(hdcSurface, str, 0 + menuScreenX, 128);
	}else if (difficulty == 1){
		str = "やさしい";
		stcha[0]->Draw(hdcSurface, str, 96 + menuScreenX, 128);
	}else if (difficulty == 2){
		str = "やややさ";
		stcha[0]->Draw(hdcSurface, str, 192 + menuScreenX, 128);
	}else if (difficulty == 3){
		str = "ふつう";
		stcha[0]->Draw(hdcSurface, str, 288 + menuScreenX, 128);
	}else if (difficulty == 4){
		str = "ややむず";
		stcha[0]->Draw(hdcSurface, str, 384 + menuScreenX, 128);
	}else if (difficulty == 5){
		str = "むずい";
		stcha[0]->Draw(hdcSurface, str, 480 + menuScreenX, 128);
	}else if (difficulty == 6){
		str = "ちょむず";
		stcha[0]->Draw(hdcSurface, str, 576 + menuScreenX, 128);
	}
	str = "心　めっせーじ　すぴーど　心";
	stcha[0]->Draw(hdcSurface, str, 208 + menuScreenX, 176);
	str = "ちょおそ　　おそい　　　ふつう　　　はやい　　　ちょはや";
	stcha[1]->Draw(hdcSurface, str, 96 + menuScreenX, 208);
	if (speakSpeed == 0){
		str = "ちょおそ";
		stcha[0]->Draw(hdcSurface, str, 96 + menuScreenX, 208);
	}else if (speakSpeed == 1){
		str = "おそい";
		stcha[0]->Draw(hdcSurface, str, 192 + menuScreenX, 208);
	}else if (speakSpeed == 2){
		str = "ふつう";
		stcha[0]->Draw(hdcSurface, str, 288 + menuScreenX, 208);
	}else if (speakSpeed == 3){
		str = "はやい";
		stcha[0]->Draw(hdcSurface, str, 384 + menuScreenX, 208);
	}else if (speakSpeed == 4){
		str = "ちょはや";
		stcha[0]->Draw(hdcSurface, str, 480 + menuScreenX, 208);
	}
	str = "心　すいりゅう　心";
	stcha[0]->Draw(hdcSurface, str, 240 + menuScreenX, 256);
	str = "なし　　　　おそい　　　ふつう　　　はやい　　　ちょはや";
	stcha[1]->Draw(hdcSurface, str, 96 + menuScreenX, 288);
	if (accelType == 0){
		str = "なし";
		stcha[0]->Draw(hdcSurface, str, 96 + menuScreenX, 288);
	}else if (accelType == 1){
		str = "おそい";
		stcha[0]->Draw(hdcSurface, str, 192 + menuScreenX, 288);
	}else if (accelType == 2){
		str = "ふつう";
		stcha[0]->Draw(hdcSurface, str, 288 + menuScreenX, 288);
	}else if (accelType == 3){
		str = "はやい";
		stcha[0]->Draw(hdcSurface, str, 384 + menuScreenX, 288);
	}else if (accelType == 4){
		str = "ちょはや";
		stcha[0]->Draw(hdcSurface, str, 480 + menuScreenX, 288);
	}
	str = "心　すいりゅうの　えいきょう　心";
	stcha[0]->Draw(hdcSurface, str, 192 + menuScreenX, 336);
	str = "なし　　　　ややあり　　あり";
	stcha[1]->Draw(hdcSurface, str, 192 + menuScreenX, 368);
	if (influence == 0){
		str = "なし";
		stcha[0]->Draw(hdcSurface, str, 192 + menuScreenX, 368);
	}else if (influence == 1){
		str = "ややあり";
		stcha[0]->Draw(hdcSurface, str, 288 + menuScreenX, 368);
	}else if (influence == 2){
		str = "あり";
		stcha[0]->Draw(hdcSurface, str, 384 + menuScreenX, 368);
	}
	str = "心　ぶきの　じょうげん　心";
	stcha[0]->Draw(hdcSurface, str, 848 + menuScreenX, 96);
	str = "４　　　５　　　６　　　７　　　８";
	stcha[1]->Draw(hdcSurface, str, 800 + menuScreenX, 128);
	sprintf(statuschar, "%d0", weaponMaxNum);
	str = statuschar;
	stcha[0]->Draw(hdcSurface, str, 544 + 64 * weaponMaxNum + menuScreenX, 128);
	str = "心　てきの　しゅつげん　心";
	stcha[0]->Draw(hdcSurface, str, 848 + menuScreenX, 176);
	str = "１　　　２　　　３　　　４";
	stcha[1]->Draw(hdcSurface, str, 832 + menuScreenX, 208);
	sprintf(statuschar, "%d0", enemyAppear);
	str = statuschar;
	stcha[0]->Draw(hdcSurface, str, 768 + 64 * enemyAppear + menuScreenX, 208);
	str = "心　てしたの　そうすう　心";
	stcha[0]->Draw(hdcSurface, str, 848 + menuScreenX, 256);
	str = "　４　　　　１０　　　　２０";
	stcha[1]->Draw(hdcSurface, str, 832 + menuScreenX, 288);
	if (secondFollower == 0){
		str = "　４";
		stcha[0]->Draw(hdcSurface, str, 832 + menuScreenX, 288);
	}else if (secondFollower == 1){
		str = "１０";
		stcha[0]->Draw(hdcSurface, str, 928 + menuScreenX, 288);
	}else if (secondFollower == 2){
		str = "２０";
		stcha[0]->Draw(hdcSurface, str, 1024 + menuScreenX, 288);
	}
	str = "心　ひっさつわざの　しゅうとく　心";
	stcha[0]->Draw(hdcSurface, str, 816 + menuScreenX, 336);
	str = "なし　　　　　　　　　　あり";
	stcha[1]->Draw(hdcSurface, str, 832 + menuScreenX, 368);
	if (!specialLearning){
		str = "なし";
		stcha[0]->Draw(hdcSurface, str, 832 + menuScreenX, 368);
	}else{
		str = "あり";
		stcha[0]->Draw(hdcSurface, str, 1024 + menuScreenX, 368);
	}
	str = "心　こうげきりょくの　ぜんたいばらんす　心";
	stcha[0]->Draw(hdcSurface, str, 1440 + menuScreenX, 96);
	str = "うんと↓　　すこし↓　　そのまま　　すこし↑　　うんと↑";
	stcha[1]->Draw(hdcSurface, str, 1376 + menuScreenX, 128);
	if (attackBalance == 0){
		str = "うんと↓";
		stcha[0]->Draw(hdcSurface, str, 1376 + menuScreenX, 128);
	}else if (attackBalance == 1){
		str = "すこし↓";
		stcha[0]->Draw(hdcSurface, str, 1472 + menuScreenX, 128);
	}else if (attackBalance == 2){
		str = "そのまま";
		stcha[0]->Draw(hdcSurface, str, 1568 + menuScreenX, 128);
	}else if (attackBalance == 3){
		str = "すこし↑";
		stcha[0]->Draw(hdcSurface, str, 1664 + menuScreenX, 128);
	}else if (attackBalance == 4){
		str = "うんと↑";
		stcha[0]->Draw(hdcSurface, str, 1760 + menuScreenX, 128);
	}
	str = "心　しゅびりょくの　ぜんたいばらんす　心";
	stcha[0]->Draw(hdcSurface, str, 1440 + menuScreenX, 176);
	str = "うんと↓　　すこし↓　　そのまま　　すこし↑　　うんと↑";
	stcha[1]->Draw(hdcSurface, str, 1376 + menuScreenX, 208);
	if (guardBalance == 0){
		str = "うんと↓";
		stcha[0]->Draw(hdcSurface, str, 1376 + menuScreenX, 208);
	}else if (guardBalance == 1){
		str = "すこし↓";
		stcha[0]->Draw(hdcSurface, str, 1472 + menuScreenX, 208);
	}else if (guardBalance == 2){
		str = "そのまま";
		stcha[0]->Draw(hdcSurface, str, 1568 + menuScreenX, 208);
	}else if (guardBalance == 3){
		str = "すこし↑";
		stcha[0]->Draw(hdcSurface, str, 1664 + menuScreenX, 208);
	}else if (guardBalance == 4){
		str = "うんと↑";
		stcha[0]->Draw(hdcSurface, str, 1760 + menuScreenX, 208);
	}
	str = "心　かたさの　ぜんたいばらんす　心";
	stcha[0]->Draw(hdcSurface, str, 1456 + menuScreenX, 256);
	str = "うんと↓　　すこし↓　　そのまま　　すこし↑　　うんと↑";
	stcha[1]->Draw(hdcSurface, str, 1376 + menuScreenX, 288);
	if (hardnessBalance == 0){
		str = "うんと↓";
		stcha[0]->Draw(hdcSurface, str, 1376 + menuScreenX, 288);
	}else if (hardnessBalance == 1){
		str = "すこし↓";
		stcha[0]->Draw(hdcSurface, str, 1472 + menuScreenX, 288);
	}else if (hardnessBalance == 2){
		str = "そのまま";
		stcha[0]->Draw(hdcSurface, str, 1568 + menuScreenX, 288);
	}else if (hardnessBalance == 3){
		str = "すこし↑";
		stcha[0]->Draw(hdcSurface, str, 1664 + menuScreenX, 288);
	}else if (hardnessBalance == 4){
		str = "うんと↑";
		stcha[0]->Draw(hdcSurface, str, 1760 + menuScreenX, 288);
	}
	str = "心　てきどうしの　あたりはんてい　心";
	stcha[0]->Draw(hdcSurface, str, 1456 + menuScreenX, 336);
	str = "ない　　　　　　　　　　ある";
	stcha[1]->Draw(hdcSurface, str, 1472 + menuScreenX, 368);
	if (!enemyHit){
		str = "ない";
		stcha[0]->Draw(hdcSurface, str, 1472 + menuScreenX, 368);
	}else{
		str = "ある";
		stcha[0]->Draw(hdcSurface, str, 1664 + menuScreenX, 368);
	}

	if (cursorCount < 16){
		str = "＞";
		//難易度
		if (menuCursorY == 0){
			stcha[0]->Draw(hdcSurface, str, -16 + 96 * difficulty + menuScreenX, 128);
		//メッセージスピード
		}else if (menuCursorY == 1){
			stcha[0]->Draw(hdcSurface, str, 80 + 96 * speakSpeed + menuScreenX, 208);
		//水流
		}else if (menuCursorY == 2){
			stcha[0]->Draw(hdcSurface, str, 80 + 96 * accelType + menuScreenX, 288);
		//水流の影響
		}else if (menuCursorY == 3){
			stcha[0]->Draw(hdcSurface, str, 176 + 96 * influence + menuScreenX, 368);
		//武器の上限
		}else if (menuCursorY == 4){
			stcha[0]->Draw(hdcSurface, str, 528 + 64 * weaponMaxNum + menuScreenX, 128);
		//敵の出現
		}else if (menuCursorY == 5){
			stcha[0]->Draw(hdcSurface, str, 752 + 64 * enemyAppear + menuScreenX, 208);
		//手下の総数
		}else if (menuCursorY == 6){
			stcha[0]->Draw(hdcSurface, str, 816 + 96 * secondFollower + menuScreenX, 288);
		//必殺技の習得
		}else if (menuCursorY == 7){
			if (!specialLearning) stcha[0]->Draw(hdcSurface, str, 816 + menuScreenX, 368);
			else stcha[0]->Draw(hdcSurface, str, 1008 + menuScreenX, 368);
		//攻撃力の全体バランス
		}else if (menuCursorY == 8){
			stcha[0]->Draw(hdcSurface, str, 1360 + 96 * attackBalance + menuScreenX, 128);
		//守備力の全体バランス
		}else if (menuCursorY == 9){
			stcha[0]->Draw(hdcSurface, str, 1360 + 96 * guardBalance + menuScreenX, 208);
		//堅さの全体バランス
		}else if (menuCursorY == 10){
			stcha[0]->Draw(hdcSurface, str, 1360 + 96 * hardnessBalance + menuScreenX, 288);
		//敵同士の当たり判定
		}else if (menuCursorY == 11){
			if (!enemyHit) stcha[0]->Draw(hdcSurface, str, 1456 + menuScreenX, 368);
			else stcha[0]->Draw(hdcSurface, str, 1648 + menuScreenX, 368);
		}
	}
	if (spchas[0]){
		spchas[0]->ShortSpeakDraw(hdcSurface, speakSpeed, 0, 0);
		if (speakCount[0] == 0){
			delete spchas[0];
			spchas[0] = NULL;
		}
	}


	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;


	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}

//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());
}

//ゲームモード
void CScreenStage::GamemodeShow(void)
{
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	for (int i = 0;i < inpc.size();i++){
		if (inpc[i]->xPush > 0){
			xPush = 1;
			inputEnd = true;
		}else if (inpc[i]->xPush < 0){
			xPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->punchPush > 0){
			punchPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->startPush > 0){
			startPush = 1;
			inputEnd = true;
		}
		if (inputEnd) break; 
	}
	
	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;
	if (xPush != 0) sound[23]->play(false);
	
	if (charaInitOn){
		playerNumTemp = playerNum;
		COMNumTemp = COMNum;
		partyHitTemp = partyHit;
		chaNumTemp.clear();
		chaSelectTemp.clear();
//		menuCursorX = playerNum - 1;
		charaInitOn = false;
	}
	chaNumTemp.clear();
	int chaNumSize = playerNumTemp + COMNumTemp;
	if (chaNumSize > 4) chaNumSize = 4; 
	chaNumTemp.resize(chaNumSize);
	for (int i = 0;i < playerNum + COMNum;i++){
		for (int j = 0;j < partyChara.size();j++){
			if (partyChara[j]->status->party == i + 1) chaNumTemp[i] = j;
		}
	}
	int point = 0;
	for (int i = playerNum + COMNum;i < chaNumTemp.size();i++){
		for (int j = point;j < partyChara.size();j++){
			if (partyChara[j]->status->party == 0){
				chaNumTemp[i] = j;
				point = j + 1;
				break;
			}
		}
	}

	if (selectPush > 0){		//名前入力モード
		Menu = 21;
		//ＢＧＭ再読み込み
		if (bgms[0]) delete bgms[0];
		sprintf(fileChar, "Bgms/Menu.wav");
		sprintf(fileIntroChar, "Bgms/Menu.txt");
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		bgms[0]->play(true);
		guidanceOn = true;
	}


	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(27, 63, 95));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 80, 641, 401);

	//タイトルメニュー描画
	string str;
	str = "心　げーむもーど　心";
	stcha[0]->Draw(hdcSurface, str, 224, 96);
	str = "ぷれいやー";
	stcha[0]->Draw(hdcSurface, str, 256, 128);
	str = "ＣＯＭ";
	stcha[0]->Draw(hdcSurface, str, 272, 192);
	str = "きょうりょく　　　　　　　　たいせん";
	stcha[0]->Draw(hdcSurface, str, 176, 336);
	//プレイヤー人数選択
	if (!playerNumOn){
		if (cursorCount < 16){
			str = "＞";
			stcha[0]->Draw(hdcSurface, str, 112 + playerNumTemp * 64, 160);
		}
		//カーソル表示位置
		if (xPush > 0) playerNumTemp++;
		else if (xPush < 0) playerNumTemp--;
		if (playerNumTemp < 1) playerNumTemp = 1;
		else if (playerNumTemp > 4) playerNumTemp = 4;
		str = "１Ｐ　　２Ｐ　　３Ｐ　　４Ｐ";
		stcha[0]->Draw(hdcSurface, str, 192, 160);
		if (punchPush > 0){
			sound[23]->play(false);
			playerNumOn = true;
//			playerNum = menuCursorX + 1;
//			menuCursorX = 1;
			if (playerNumTemp == 4){
				COMNumOn = true;
				COMNumTemp = 0;
//				menuCursorX = 0;
			}
			if (playerNumTemp == 3 && COMNumTemp >= 2) COMNumTemp = 1;
			else if (playerNumTemp == 2 && COMNumTemp >= 3) COMNumTemp = 2;
		}else if (kickPush > 0){
			Menu = 2;
			bgms[0]->stop();
			if (bgms[0]) delete bgms[0];
			bgms[0] = NULL;
			sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
			sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		}
	}else{
		if (playerNumTemp == 1){
			str = "１Ｐ";
			stcha[0]->Draw(hdcSurface, str, 192, 160);
			str = "２Ｐ　　３Ｐ　　４Ｐ";
			stcha[1]->Draw(hdcSurface, str, 256, 160);
		}else if (playerNumTemp == 2){
			str = "２Ｐ";
			stcha[0]->Draw(hdcSurface, str, 256, 160);
			str = "１Ｐ　　　　　　３Ｐ　　４Ｐ";
			stcha[1]->Draw(hdcSurface, str, 192, 160);
		}else if (playerNumTemp == 3){
			str = "３Ｐ";
			stcha[0]->Draw(hdcSurface, str, 320, 160);
			str = "１Ｐ　　２Ｐ　　　　　　４Ｐ";
			stcha[1]->Draw(hdcSurface, str, 192, 160);
		}else if (playerNumTemp == 4){
			str = "４Ｐ";
			stcha[0]->Draw(hdcSurface, str, 384, 160);
			str = "１Ｐ　　２Ｐ　　３Ｐ";
			stcha[1]->Draw(hdcSurface, str, 192, 160);
		}
		//ＣＯＭ人数選択
		if (!COMNumOn){
			if (cursorCount < 16){
				str = "＞";
				stcha[0]->Draw(hdcSurface, str, 176 + COMNumTemp * 64, 224);
			}
			//カーソル表示位置
			if (xPush > 0) COMNumTemp++;
			else if (xPush < 0) COMNumTemp--;
			if (COMNumTemp < 0) COMNumTemp = 0;
			else if (COMNumTemp > 1 && (specialEfficacy[2] < 2 || playerNumTemp == 3)) COMNumTemp = 1;
			else if (COMNumTemp > 2 && specialEfficacy[2] == 2 && specialEfficacy[3] != 2) COMNumTemp = 2;
			else if (COMNumTemp > 2 && specialEfficacy[2] == 2 && specialEfficacy[3] == 2 && playerNumTemp == 2) COMNumTemp = 2;
			else if (COMNumTemp > 3 && specialEfficacy[2] == 2 && specialEfficacy[3] == 2) COMNumTemp = 3;
			if (punchPush > 0){
				sound[23]->play(false);
				COMNumOn = true;
//				COMNum = menuCursorX;
				menuCursorX = 0;
			}else if (kickPush > 0){
				playerNumOn = false;
//				menuCursorX = playerNum - 1;
			}
			if (specialEfficacy[2] < 2){
				str = "０Ｃ　　１Ｃ";
				stcha[0]->Draw(hdcSurface, str, 192, 224);
			}else if (specialEfficacy[2] == 2 && specialEfficacy[3] != 2){
				str = "０Ｃ　　１Ｃ　　２Ｃ";
				stcha[0]->Draw(hdcSurface, str, 192, 224);
			}else{
				str = "０Ｃ　　１Ｃ　　２Ｃ　　３Ｃ";
				stcha[0]->Draw(hdcSurface, str, 192, 224);
			}
		}else{
			if (specialEfficacy[2] < 2){
				if (COMNumTemp == 0){
					str = "０Ｃ";
					stcha[0]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[1]->Draw(hdcSurface, str, 256, 224);
				}else if (COMNumTemp == 1){
					str = "０Ｃ";
					stcha[1]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[0]->Draw(hdcSurface, str, 256, 224);
				}
			}else if (specialEfficacy[2] == 2 && specialEfficacy[3] != 2){
				if (COMNumTemp == 0){
					str = "０Ｃ";
					stcha[0]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[1]->Draw(hdcSurface, str, 256, 224);
					str = "２Ｃ";
					stcha[1]->Draw(hdcSurface, str, 320, 224);
				}else if (COMNumTemp == 1){
					str = "０Ｃ";
					stcha[1]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[0]->Draw(hdcSurface, str, 256, 224);
					str = "２Ｃ";
					stcha[1]->Draw(hdcSurface, str, 320, 224);
				}else if (COMNumTemp == 2){
					str = "０Ｃ";
					stcha[1]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[1]->Draw(hdcSurface, str, 256, 224);
					str = "２Ｃ";
					stcha[0]->Draw(hdcSurface, str, 320, 224);
				}
			}else{
				if (COMNumTemp == 0){
					str = "０Ｃ";
					stcha[0]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[1]->Draw(hdcSurface, str, 256, 224);
					str = "２Ｃ";
					stcha[1]->Draw(hdcSurface, str, 320, 224);
					str = "３Ｃ";
					stcha[1]->Draw(hdcSurface, str, 384, 224);
				}else if (COMNumTemp == 1){
					str = "０Ｃ";
					stcha[1]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[0]->Draw(hdcSurface, str, 256, 224);
					str = "２Ｃ";
					stcha[1]->Draw(hdcSurface, str, 320, 224);
					str = "３Ｃ";
					stcha[1]->Draw(hdcSurface, str, 384, 224);
				}else if (COMNumTemp == 2){
					str = "０Ｃ";
					stcha[1]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[1]->Draw(hdcSurface, str, 256, 224);
					str = "２Ｃ";
					stcha[0]->Draw(hdcSurface, str, 320, 224);
					str = "３Ｃ";
					stcha[1]->Draw(hdcSurface, str, 384, 224);
				}else if (COMNumTemp == 3){
					str = "０Ｃ";
					stcha[1]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[1]->Draw(hdcSurface, str, 256, 224);
					str = "２Ｃ";
					stcha[1]->Draw(hdcSurface, str, 320, 224);
					str = "３Ｃ";
					stcha[0]->Draw(hdcSurface, str, 384, 224);
				}
			}
			//キャラ選択
			if (!charaSelectOn){
				if (punchPush > 0){
					sound[23]->play(false);
					chaSelectTemp.push_back(menuCursorX);
					menuCursorX = 0;
				}
				if (chaSelectTemp.size() >= chaNumTemp.size()){
					menuCursorX = partyHitTemp;
					charaSelectOn = true;
				}else{
					if (cursorCount < 16){
						if (chaSelectTemp.size() < playerNumTemp){
							if (chaSelectTemp.size() == 0) str = "1P";
							else if (chaSelectTemp.size() == 1) str = "2P";
							else if (chaSelectTemp.size() == 2) str = "3P";
							else if (chaSelectTemp.size() == 3) str = "4P";
						}else{
							str = "Co";
						}
						stcha[0]->Draw(hdcSurface, str, 160 + menuCursorX * 80, 280);
					}
					//カーソル表示位置
					if (xPush > 0){
						menuCursorX++;
						bool CursorOn;
						do {
							CursorOn = false;
							for (int i = 0;i < chaSelectTemp.size();i++){
								if (chaSelectTemp[i] == menuCursorX){
									menuCursorX++;
									CursorOn = true;
								}
							}
						}while (CursorOn);
					}else if (xPush < 0){
						menuCursorX--;
						bool CursorOn;
						do {
							CursorOn = false;
							for (int i = 0;i < chaSelectTemp.size();i++){
								if (chaSelectTemp[i] == menuCursorX){
									menuCursorX--;
									CursorOn = true;
								}
							}
						}while (CursorOn);
					}else if (xPush == 0){
						bool CursorOn;
						do {
							CursorOn = false;
							for (int i = 0;i < chaSelectTemp.size();i++){
								if (chaSelectTemp[i] == menuCursorX){
									menuCursorX++;
									CursorOn = true;
								}
							}
						}while (CursorOn);
					}
					if (menuCursorX < 0){
						menuCursorX++;
						bool CursorOn;
						do {
							CursorOn = false;
							for (int i = 0;i < chaSelectTemp.size();i++){
								if (chaSelectTemp[i] == menuCursorX){
									menuCursorX++;
									CursorOn = true;
								}
							}
						}while (CursorOn);
					}else if (menuCursorX >= chaNumTemp.size()){
						menuCursorX--;
						bool CursorOn;
						do {
							CursorOn = false;
							for (int i = 0;i < chaSelectTemp.size();i++){
								if (chaSelectTemp[i] == menuCursorX){
									menuCursorX--;
									CursorOn = true;
								}
							}
						}while (CursorOn);
					}
				}
				//キャンセル
				if (kickPush > 0){
					if (chaSelectTemp.size() > 0){
						menuCursorX = chaSelectTemp.back();
						chaSelectTemp.pop_back();
					}else{
						COMNumOn = false;
						menuCursorX = 0;
						chaSelectTemp.clear();
						if (playerNumTemp == 4){
							playerNumOn = false;
						}
					}
				}
				for (int i = 0;i < chaSelectTemp.size();i++){
					if (i < playerNumTemp){
						if (i == 0) str = "1P";
						else if (i == 1) str = "2P";
						else if (i == 2) str = "3P";
						else if (i == 3) str = "4P";
					}else{
						str = "Co";
					}
					stcha[0]->Draw(hdcSurface, str, 160 + chaSelectTemp[i] * 80, 280);
				}
			}else{
				//味方同士の当たり判定
				if (!partyHitOn){
					if (cursorCount < 16){
						str = "＞";
						stcha[0]->Draw(hdcSurface, str, 160 + partyHitTemp * 224, 336);
					}
					//カーソル表示位置
					if (xPush > 0) partyHitTemp = true;
					else if (xPush < 0) partyHitTemp = false;
					if (punchPush > 0){
						sound[23]->play(false);
						partyHitOn = true;
						menuCursorX = 0;
					}else if (kickPush > 0){
						charaSelectOn = false;
						menuCursorX = 0;
						chaSelectTemp.clear();
					}
					for (int i = 0;i < chaSelectTemp.size();i++){
						if (i < playerNumTemp){
							if (i == 0) str = "1P";
							else if (i == 1) str = "2P";
							else if (i == 2) str = "3P";
							else if (i == 3) str = "4P";
						}else{
							str = "Co";
						}
						stcha[0]->Draw(hdcSurface, str, 160 + chaSelectTemp[i] * 80, 280);
					}
				//最終確認
				}else{
					if (cursorCount < 16){
						str = "＞";
						stcha[0]->Draw(hdcSurface, str, 240 + menuCursorX * 64, 368);
					}
					//カーソル表示位置
					if (xPush > 0) menuCursorX++;
					else if (xPush < 0) menuCursorX--;
					if (menuCursorX < 0) menuCursorX = 0;
					else if (menuCursorX >= 2) menuCursorX = 1;
					//ゲーム開始
					if (punchPush > 0 && menuCursorX == 0){
						//キャラ入れ替え
						vector<Status*> partyTakeStatus;		//所持キャラ
						vector<Status*> pastPStatus;		//以前のステータスポインタ
						for (int i = 0;i < playerNum + COMNum;i++){
							for (int j = 0;j < partyChara.size();j++){
								if (partyChara[j]->status->party == i + 1) pastPStatus.push_back(partyChara[j]->status);
							}
						}
						for (int i = playerNum + COMNum;i < playerNumTemp + COMNumTemp;i++){
							for (int j = 0;j < partyChara.size();j++){
								if (partyChara[j]->status->party == i + 1) pastPStatus.push_back(NULL);
							}
						}
						vector<HoldSphere*> pastDsp;		//以前の持ち上げられ状態
						vector<int> faceWidth, faceHeight;		//使用する顔画像の幅、高さ
						vector<int> faceWidth2, faceHeight2;		//使用する顔画像の幅、高さ
						vector<int> bodyWidth, bodyHeight;		//使用する体画像の幅、高さ
						vector<int> bodyWidth2, bodyHeight2;		//使用する体画像の幅、高さ
						vector<int> facePosx, facePosy;			//使用する顔画像の開始点
						vector<int> facePosx2, facePosy2;			//使用する顔画像の開始点
						vector<int> bodyPosx, bodyPosy;			//使用する体画像の開始点
						vector<int> bodyPosx2, bodyPosy2;			//使用する体画像の開始点
						vector<int> faceGapx, faceGapy;			//使用する顔画像のずれ
						vector<int> faceGapx2, faceGapy2;			//使用する顔画像のずれ
						vector<int> bodyGapx, bodyGapy;			//使用する体画像のずれ
						vector<int> bodyGapx2, bodyGapy2;			//使用する体画像のずれ
						vector<double> waterfh, waterbh;		//水面の高さによる描画カット
						vector<byte> faceNum;		//顔回転
						vector<Status> pastStatus;		//以前のステータス
						for (int i = 0;i < playerNum + COMNum;i++){
							for (int j = 0;j < partyChara.size();j++){
								if (partyChara[j]->status->party == i + 1){
									pastStatus.push_back(*partyChara[j]->status);
									faceWidth.push_back(partyChara[j]->faceWidth);
									faceHeight.push_back(partyChara[j]->faceHeight);
									faceWidth2.push_back(partyChara[j]->faceWidth2);
									faceHeight2.push_back(partyChara[j]->faceHeight2);
									bodyWidth.push_back(partyChara[j]->bodyWidth);
									bodyHeight.push_back(partyChara[j]->bodyHeight);
									bodyWidth2.push_back(partyChara[j]->bodyWidth2);
									bodyHeight2.push_back(partyChara[j]->bodyHeight2);
									facePosx.push_back(partyChara[j]->facePosx);
									facePosy.push_back(partyChara[j]->facePosy);
									facePosx2.push_back(partyChara[j]->facePosx2);
									facePosy2.push_back(partyChara[j]->facePosy2);
									bodyPosx.push_back(partyChara[j]->bodyPosx);
									bodyPosy.push_back(partyChara[j]->bodyPosy);
									bodyPosx2.push_back(partyChara[j]->bodyPosx2);
									bodyPosy2.push_back(partyChara[j]->bodyPosy2);
									faceGapx.push_back(partyChara[j]->faceGapx);
									faceGapy.push_back(partyChara[j]->faceGapy);
									faceGapx2.push_back(partyChara[j]->faceGapx2);
									faceGapy2.push_back(partyChara[j]->faceGapy2);
									bodyGapx.push_back(partyChara[j]->bodyGapx);
									bodyGapy.push_back(partyChara[j]->bodyGapy);
									bodyGapx2.push_back(partyChara[j]->bodyGapx2);
									bodyGapy2.push_back(partyChara[j]->bodyGapy2);
									waterfh.push_back(partyChara[j]->waterfh);
									waterbh.push_back(partyChara[j]->waterbh);
									faceNum.push_back(partyChara[j]->faceNum);
								}
							}
						}
						for (int i = 0;i < playerNum + COMNum;i++){
							for (int j = 0;j < partyChara.size();j++){
								if (partyChara[j]->status->party == i + 1){
									pastDsp.push_back(partyChara[j]->dsp);
									partyChara[j]->bsp->holdStatus.clear();
									partyChara[j]->status->baseOn = false;
								}
							}
						}
						for (int i = playerNum + COMNum;i < playerNumTemp + COMNumTemp;i++){
							for (int j = 0;j < partyChara.size();j++){
								if (partyChara[j]->status->party == i + 1){
									pastDsp.push_back(NULL);
								}
							}
						}
						partyTakeStatus.resize(playerNum + COMNum);
						//ＣＰＵ思考除外
						vector<COMAction*>::iterator it3 = coma.begin();
						int i = 0;
						while (it3 != coma.end())  // 末尾要素まで
						{
							coma[i]->AreachangeReset(stg);
							if (coma[i]->chara->status->party > 0){
								coma.erase(it3);
							}else{
								++it3;                 // イテレータを１つ進める
								++i;
							}
						}
						//装備アイテム解除
						for (int i = 0;i < chara.size();i++){
							if (chara[i]->status->party >= 1){
								for (int j = 0;j < chara[i]->status->partyStatus->equipment.size();j++){
									if (chara[i]->status->partyStatus->equipment[j] && chara[i]->status->partyStatus->item[j] != 151) il->Remove(chara[i]->status->partyStatus->item[j], chara[i]->status, specialEfficacy);
								}
								for (int j = 0;j < chara[i]->status->partyStatus->equipment.size();j++){
									if (chara[i]->status->partyStatus->equipment[j] && chara[i]->status->partyStatus->item[j] == 151) il->Remove(chara[i]->status->partyStatus->item[j], chara[i]->status, specialEfficacy);
								}
								for (int k = 0;k < chara[i]->status->mysteriousOn.size();k++){
									if (chara[i]->status->mysteriousOn[k]){
										if (k == 0) chara[i]->status->pStatus -= 25;
										else if (k == 1) chara[i]->status->kStatus -= 25;
										else if (k == 2) chara[i]->status->wStatus -= 25;
										else if (k == 3) chara[i]->status->tStatus -= 25;
										else if (k == 4) chara[i]->status->aStatus -= 25;
										else if (k == 5) chara[i]->status->jStatus -= 25;
										else if (k == 6) chara[i]->status->gStatus -= 25;
										else if (k == 7) chara[i]->status->hStatus -= 25;
										chara[i]->status->mysteriousOn[k] = false;
									}
								}
							}
						}
						//不要キャラ除外
						vector<Chara*>::iterator it2 = chara.begin();
						i = 0;
						while (it2 != chara.end())  // 末尾要素まで
						{
							if (chara[i]->status->party > 0){
								partyTakeStatus[chara[i]->status->party - 1] = chara[i]->status->takeStatus;
								chara[i]->GameModeReset();
								chara[i]->inpc = new Inputconvert();
								chara[i]->status->partyStatus = NULL;
								chara[i]->status->player = 0;
								chara[i]->status->party = 0;
								chara[i]->status->barPos = 0;
								chara.erase(it2);
							}else{
								++it2;                 // イテレータを１つ進める
								++i;
							}
						}
						//新規キャラ追加
						for (int i = 0;i < chaSelectTemp.size();i++){
							chara.push_back(partyChara[chaNumTemp[chaSelectTemp[i]]]);
							chara.back()->status->partyStatus = partyStatus[i];
							chara.back()->status->party = i + 1;
							chara.back()->status->barPos = i;
							if (i < playerNum + COMNum){
								chara.back()->faceWidth = faceWidth[i];
								chara.back()->faceHeight = faceHeight[i];
								chara.back()->faceWidth2 = faceWidth2[i];
								chara.back()->faceHeight2 = faceHeight2[i];
								chara.back()->bodyWidth = bodyWidth[i];
								chara.back()->bodyHeight = bodyHeight[i];
								chara.back()->bodyWidth2 = bodyWidth2[i];
								chara.back()->bodyHeight2 = bodyHeight2[i];
								chara.back()->facePosx = facePosx[i];
								chara.back()->facePosy = facePosy[i];
								chara.back()->facePosx2 = facePosx2[i];
								chara.back()->facePosy2 = facePosy2[i];
								chara.back()->bodyPosx = bodyPosx[i];
								chara.back()->bodyPosy = bodyPosy[i];
								chara.back()->bodyPosx2 = bodyPosx2[i];
								chara.back()->bodyPosy2 = bodyPosy2[i];
								chara.back()->faceGapx = faceGapx[i];
								chara.back()->faceGapy = faceGapy[i];
								chara.back()->faceGapx2 = faceGapx2[i];
								chara.back()->faceGapy2 = faceGapy2[i];
								chara.back()->bodyGapx = bodyGapx[i];
								chara.back()->bodyGapy = bodyGapy[i];
								chara.back()->bodyGapx2 = bodyGapx2[i];
								chara.back()->bodyGapy2 = bodyGapy2[i];
								chara.back()->waterfh = waterfh[i];
								chara.back()->waterbh = waterbh[i];
								chara.back()->faceNum = faceNum[i];
								
								chara.back()->status->jumpStart = pastStatus[i].jumpStart;
								chara.back()->status->landOn = pastStatus[i].landOn;
								chara.back()->status->watershadowOn = pastStatus[i].watershadowOn;
								chara.back()->status->topographyZW = pastStatus[i].topographyZW;
								chara.back()->status->splashCount = pastStatus[i].splashCount;
								chara.back()->status->waveCount = pastStatus[i].waveCount;
								chara.back()->status->floatZ = pastStatus[i].floatZ;
								chara.back()->status->floatCount = pastStatus[i].floatCount;
								chara.back()->status->slideStart = pastStatus[i].slideStart;
								chara.back()->status->topographyResist = pastStatus[i].topographyResist;
								chara.back()->status->baseOn = pastStatus[i].baseOn;
								chara.back()->status->resistCount = pastStatus[i].resistCount;
								chara.back()->status->resistType = pastStatus[i].resistType;
								chara.back()->status->accelType = pastStatus[i].accelType;
								chara.back()->status->accelX = pastStatus[i].accelX;
								chara.back()->status->accelY = pastStatus[i].accelY;
								chara.back()->status->x = pastStatus[i].x;
								chara.back()->status->y = pastStatus[i].y;
								chara.back()->status->z = pastStatus[i].z;
								chara.back()->status->gapX = pastStatus[i].gapX;
								chara.back()->status->width = pastStatus[i].width;
								chara.back()->status->widthdefault = pastStatus[i].widthdefault;
								chara.back()->status->depth = pastStatus[i].depth;
								chara.back()->status->height = pastStatus[i].height;
								chara.back()->status->moveX = pastStatus[i].moveX;
								chara.back()->status->moveY = pastStatus[i].moveY;
								chara.back()->status->moveZ = pastStatus[i].moveZ;
								chara.back()->status->direc = pastStatus[i].direc;
								chara.back()->status->takeStatus = pastStatus[i].takeStatus;
								chara.back()->status->holdStatus = pastStatus[i].holdStatus;
								chara.back()->status->areaXLB = pastStatus[i].areaXLB;
								chara.back()->status->areaXCB = pastStatus[i].areaXCB;
								chara.back()->status->areaXRB = pastStatus[i].areaXRB;
								chara.back()->status->areaYB = pastStatus[i].areaYB;
								chara.back()->status->areaXLA = pastStatus[i].areaXLA;
								chara.back()->status->areaXCA = pastStatus[i].areaXCA;
								chara.back()->status->areaXRA = pastStatus[i].areaXRA;
								chara.back()->status->objectType = pastStatus[i].objectType;
								chara.back()->status->objectOn = pastStatus[i].objectOn;
								chara.back()->status->deleteCall = pastStatus[i].deleteCall;
								chara.back()->status->gapX = pastStatus[i].gapX;
								chara.back()->status->areachangeOn = pastStatus[i].areachangeOn;
								chara.back()->status->areachangeCountry = pastStatus[i].areachangeCountry;
								chara.back()->status->areachangeArea = pastStatus[i].areachangeArea;
								chara.back()->status->areachangePoint = pastStatus[i].areachangePoint;
								chara.back()->status->screenX = pastStatus[i].screenX;
								chara.back()->status->state = pastStatus[i].state;
								chara.back()->status->count = pastStatus[i].count;
								chara.back()->status->dashCount = pastStatus[i].dashCount;
								chara.back()->status->movestate = pastStatus[i].movestate;
								chara.back()->status->dashStopCount = pastStatus[i].dashStopCount;
								chara.back()->status->deleteCall = pastStatus[i].deleteCall;
								chara.back()->status->weaponType = pastStatus[i].weaponType;
								chara.back()->status->takeWeaponType = pastStatus[i].takeWeaponType;
								chara.back()->status->takeChara = pastStatus[i].takeChara;
								chara.back()->status->holdChara = pastStatus[i].holdChara;
								chara.back()->status->movestateGet = pastStatus[i].movestateGet;
								chara.back()->status->tStatusGet = pastStatus[i].tStatusGet;
								chara.back()->status->aStatusGet = pastStatus[i].aStatusGet;
								chara.back()->status->jStatusGet = pastStatus[i].jStatusGet;
								chara.back()->status->finishDownCount = pastStatus[i].finishDownCount;
								chara.back()->status->attackType = pastStatus[i].attackType;
								chara.back()->status->rollOn = pastStatus[i].rollOn;
								chara.back()->status->guardOn = pastStatus[i].guardOn;
								chara.back()->status->guardRangeOn = pastStatus[i].guardRangeOn;
								chara.back()->status->damagePoint = pastStatus[i].damagePoint;
								chara.back()->status->hitType = pastStatus[i].hitType;
								chara.back()->status->takeType = pastStatus[i].takeType;
								chara.back()->status->holdType = pastStatus[i].holdType;
								chara.back()->status->fgapY = pastStatus[i].fgapY;
								chara.back()->status->bgapY = pastStatus[i].bgapY;
								chara.back()->status->downCount = pastStatus[i].downCount;
								chara.back()->status->downfreezeOn = pastStatus[i].downfreezeOn;
								chara.back()->status->boundOn = pastStatus[i].boundOn;
								chara.back()->status->solidType = pastStatus[i].solidType;
								chara.back()->status->angryCount = pastStatus[i].angryCount;
								chara.back()->status->depressiveCount = pastStatus[i].depressiveCount;
								chara.back()->status->sufferStatus = pastStatus[i].sufferStatus;
								chara.back()->status->gravAcc = pastStatus[i].gravAcc;
								chara.back()->status->topographyWidth = pastStatus[i].topographyWidth;
								chara.back()->status->topographyDepth = pastStatus[i].topographyDepth;
								chara.back()->status->freezeOn = pastStatus[i].freezeOn;
								chara.back()->status->loseOn = pastStatus[i].loseOn;
								chara.back()->status->loseMessageOn = pastStatus[i].loseMessageOn;
								chara.back()->status->coinOn = pastStatus[i].coinOn;
								chara.back()->status->baseOn = pastStatus[i].baseOn;
								chara.back()->status->shopType = pastStatus[i].shopType;
								chara.back()->status->shopList = pastStatus[i].shopList;
								chara.back()->status->areachangeHide = pastStatus[i].areachangeHide;
								chara.back()->status->bringResetOn = pastStatus[i].bringResetOn;
								chara.back()->status->carryWeight = pastStatus[i].carryWeight;
								chara.back()->status->carryWeightGet = pastStatus[i].carryWeightGet;
								chara.back()->status->attackWait = pastStatus[i].attackWait;
								chara.back()->status->attackWaitCount = pastStatus[i].attackWaitCount;
								chara.back()->status->nextAttackOn = pastStatus[i].nextAttackOn;
								chara.back()->dsp = pastDsp[i];
								if (chara.back()->dsp){
									if (chara.back()->status == chara.back()->dsp->holdStatus) chara.back()->dsp->holdStatus = chara.back()->dsp->status;
									chara.back()->dsp->status = chara.back()->status;
								}
							}else{
								chara.back()->faceWidth = 16;
								chara.back()->faceHeight = 8;
								chara.back()->faceWidth2 = 0;
								chara.back()->faceHeight2 = 0;
								chara.back()->bodyWidth = 17;
								chara.back()->bodyHeight = 24;
								chara.back()->bodyWidth2 = 0;
								chara.back()->bodyHeight2 = 0;
								chara.back()->facePosx = 0;
								chara.back()->facePosy = 0;
								chara.back()->facePosx2 = 0;
								chara.back()->facePosy2 = 0;
								chara.back()->bodyPosx = 0;
								chara.back()->bodyPosy = 0;
								chara.back()->bodyPosx2 = 0;
								chara.back()->bodyPosy2 = 0;
								chara.back()->faceGapx = 1;
								chara.back()->faceGapy = 0;
								chara.back()->faceGapx2 = 0;
								chara.back()->faceGapy2 = 0;
								chara.back()->bodyGapx = 0;
								chara.back()->bodyGapy = 0;
								chara.back()->bodyGapx2 = 0;
								chara.back()->bodyGapy2 = 0;
								chara.back()->waterfh = 0;
								chara.back()->waterbh = 0;
								chara.back()->faceNum = 0;
								chara.back()->ShopReset(stg->topographyWidth, stg->topographyDepth);
								stg->StandPointReset(chara.back()->status, 0);
							}
							if (i < playerNumTemp){
								delete chara.back()->inpc;
								chara.back()->inpc = inpc[i];
								chara.back()->status->player = i + 1;
							}else{
								coma.push_back(partyComa[chaNumTemp[chaSelectTemp[i]]]);
								coma.back()->stg = stg;
//								coma.back()->stcha = nowststcha;
								coma.back()->stcha = ststcha[stg->colorType];
							}
						}
						for (int i = playerNumTemp + COMNumTemp;i < playerNum + COMNum;i++){
							if (pastDsp[i]){
								delete pastDsp[i];
								pastDsp[i] = NULL;
							}
						}
						for (int i = 0;i < chara.size();i++){
							bool takeOK = false;
							bool holdOK = false;
							bool sufferOK = false;
							bool dspOK = false;
							for (int j = 0;j < pastPStatus.size();j++){
								if (!takeOK && chara[i]->status->takeStatus == pastPStatus[j]){
									chara[i]->status->takeStatus = partyChara[chaNumTemp[j]]->status;
									takeOK = true;
								}
								if (!holdOK && chara[i]->status->holdStatus == pastPStatus[j]){
									chara[i]->status->holdStatus = partyChara[chaNumTemp[j]]->status;
									holdOK = true;
								}
								if (!sufferOK && chara[i]->status->sufferStatus == pastPStatus[j]){
									chara[i]->status->sufferStatus = partyChara[chaNumTemp[j]]->status;
									sufferOK = true;
								}
								if (chara[i]->bsp){
									for (int h = 0;h < chara[i]->bsp->holdStatus.size();h++){
										if (chara[i]->bsp->holdStatus[h] == pastPStatus[j]){
											chara[i]->bsp->holdStatus[h] = partyChara[chaNumTemp[j]]->status;
										}
									}
								}
								if (!dspOK && chara[i]->dsp && chara[i]->dsp->holdStatus == pastPStatus[j]){
									chara[i]->dsp->holdStatus = partyChara[chaNumTemp[j]]->status;
									dspOK = true;
								}
							}
						}
						for (int i = 0;i < partyChara.size();i++){
							if (partyChara[i]->status->party == 0){
								//他のキャラの取得情報も消去
								for (int j = 0;j < chara.size();j++){
									if (chara[j]->dsp && chara[j]->dsp->holdStatus == partyChara[i]->status){
										chara[j]->dsp->holdStatus = NULL;
										chara[j]->status->holdType = 0;
										chara[j]->status->hitType = 11;
										chara[j]->status->downfreezeOn = false;
									}
									if (chara[j]->status->takeStatus == partyChara[i]->status){
										chara[j]->status->takeStatus = NULL;
										chara[j]->status->takeType = 0;
									}
									if (chara[j]->status->holdStatus == partyChara[i]->status) chara[j]->status->holdStatus = NULL;
									if (chara[j]->status->sufferStatus == partyChara[i]->status) chara[j]->status->sufferStatus = NULL;
									if (chara[j]->bsp){
										vector<Status*>::iterator it2 = chara[j]->bsp->holdStatus.begin();
										int k = 0;
										while (it2 != chara[j]->bsp->holdStatus.end()){
											if (chara[j]->bsp->holdStatus[k] == partyChara[i]->status){
								//				delete chara[j]->bsp->holdStatus[k];
												chara[j]->bsp->holdStatus.erase(it2);
											}else{
												++it2;                 // イテレータを１つ進める
												++k;
											}
										}
									}
								}
								for (int j = 0;j < coma.size();j++){
									if (coma[j]->targetChara == partyChara[i]) coma[j]->targetChara = NULL;
									if (coma[j]->weaponChara == partyChara[i]) coma[j]->weaponChara = NULL;
								}
							}
						}
						//バー情報受け渡し
						for (int i = 0;i < chara.size();i++){
//							chara[i]->Recieve(hdcNowConsum, consumbmp, dm->hdcDamage, dm->hdcDamageMask, dm->damagebmp);
							chara[i]->Recieve(cs[stg->colorType]->hdcColoredConsum, cs.back()->hdcColoredConsum, consumbmp, dm->hdcDamage, dm->hdcDamageMask, dm->damagebmp);
						}
						//装備アイテム反映
						for (int i = 0;i < chara.size();i++){
							if (chara[i]->status->party >= 1){
								for (int j = 0;j < chara[i]->status->partyStatus->item.size();j++){
									if (chara[i]->status->partyStatus->equipment[j] && chara[i]->status->partyStatus->item[j] == 151) il->Efficacy(enemyStatusOn, chara[i]->status->partyStatus->item[j], chara[i]->status, specialEfficacy);
								}
								for (int j = 0;j < chara[i]->status->partyStatus->equipment.size();j++){
									if (chara[i]->status->partyStatus->equipment[j]) il->Efficacy(enemyStatusOn, chara[i]->status->partyStatus->item[j], chara[i]->status, specialEfficacy);
								}
								if (chara[i]->status->eStatus > chara[i]->status->eMStatus) chara[i]->status->eStatus = chara[i]->status->eMStatus;
								if (chara[i]->status->sStatus > chara[i]->status->sMStatus) chara[i]->status->sStatus = chara[i]->status->sMStatus;
							}
						}
						


						playerNum = playerNumTemp;
						COMNum = COMNumTemp;
						partyHit = partyHitTemp;
						chaNumTemp.clear();
						chaSelectTemp.clear();
						Menu = 2;
						if (playerNum + COMNum > 1) solitaryOn = false;
						cursorCount = 0;
						playerNumOn = false;
						COMNumOn = false;
						charaSelectOn = false;
						partyHitOn = false;
						bgms[0]->stop();
						if (bgms[0]) delete bgms[0];
						bgms[0] = NULL;
						sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
						sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
						bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
						//画面上の表示位置を計算
						moveX.clear();
						mainXChara.clear();
						for (int i = 0;i < chara.size();i++){
							if (chara[i]->status->player > 0 && !chara[i]->status->loseOn) mainXChara.push_back(i);
							moveX.push_back(chara[i]->status->moveX);
						}
						
						screencheck = 0;
						if (mainXChara.size() == 1){
							if ((chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] < 176.0 && backX <= 0.0 && moveX[mainXChara[0]] < 0.0)
							 || (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] > 430.0 && backX >= 640.0 - backbmp.bmWidth && moveX[mainXChara[0]] > 0.0)){
								if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] < 176.0 && chara[mainXChara[0]]->status->screenX > 176.0 && backX <= 0.0)
									gosa = chara[mainXChara[0]]->status->screenX - 176.0;
								else if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] > 430.0 && chara[mainXChara[0]]->status->screenX < 430.0 && backX > 640.0 - backbmp.bmWidth)
									gosa = chara[mainXChara[0]]->status->screenX - 430.0;
								else gosa = 0;
								for (int i = 0;i < moveX.size();i++){
									if (i != mainXChara[0]) moveX[i] -= moveX[mainXChara[0]] + gosa;
								}
								moveX[mainXChara[0]] -= moveX[mainXChara[0]] + gosa;
									screencheck = 3;
								//範囲外時の調整
								if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] < 176.0){
									for (int i = 0;i < moveX.size();i++){
										moveX[i] += 1.0;
									}
								}else if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] > 430.0){
									for (int i = 0;i < moveX.size();i++){
										moveX[i] -= 1.0;
									}
								}
							}
							//背景範囲外時の調整
							if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] - chara[mainXChara[0]]->status->x > 0.0){
								screencheck = 2;
								for (int i = 0;i < moveX.size();i++){
									moveX[i] = -(chara[mainXChara[0]]->status->screenX - chara[mainXChara[0]]->status->x);
								}
							}else if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] - chara[mainXChara[0]]->status->x < 640.0 - backbmp.bmWidth){
								screencheck = 1;
								for (int i = 0;i < moveX.size();i++){
									moveX[i] = 640.0 - backbmp.bmWidth - (chara[mainXChara[0]]->status->screenX - chara[mainXChara[0]]->status->x);
								}
							}
							chara[mainXChara[0]]->status->screenX += moveX[mainXChara[0]];
							backX = chara[mainXChara[0]]->status->screenX - chara[mainXChara[0]]->status->x;
							//表示誤差修正
							for (int i = 0;i < chara.size();i++){
								if (i != mainXChara[0]){
									chara[i]->status->screenX = chara[mainXChara[0]]->status->screenX + chara[i]->status->x - chara[mainXChara[0]]->status->x;
									if (chara[i]->status->screenX >= 0.0){
										if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) >= 0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) + 1;
										else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
									}else{
										if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) <= -0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) - 1;
										else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
									}
								}
							}
							if (backX >= 0.0){
								if (backX - (double)((int)(backX)) >= 0.5) backX = (int)(backX) + 1;
								else backX = (int)(backX);
							}else{
								if (backX - (double)((int)(backX)) <= -0.5) backX = (int)(backX) - 1;
								else backX = (int)(backX);
							}
						}else if (mainXChara.size() > 1){
							screenXAVE = 0.0;
							XAVE = 0.0;
							for(int i = 0;i < chara.size();i++){
								if (chara[i]->status->player > 0 && !chara[i]->status->loseOn){
									screenXAVE += chara[i]->status->screenX;
									XAVE += chara[i]->status->x;
								}
							}
							screenXAVE = screenXAVE / mainXChara.size();
							XAVE = XAVE / mainXChara.size();
							if ((304.0 - XAVE > 0.0) || (304.0 - XAVE < 640.0 - backbmp.bmWidth)){
								if (XAVE - 304.0 < 0.0){
									gosa = XAVE - 304.0;
								}else if (XAVE - 304.0 > 640.0 - backbmp.bmWidth){
									gosa = 640.0 - backbmp.bmWidth + XAVE - 304.0;
								}
								XAVE -= gosa;
							}
							backX = 304.0 - XAVE;
							for (int i = 0;i < chara.size();i++){
								chara[i]->status->screenX = 304.0 - XAVE + chara[i]->status->x;
							}
							//表示誤差修正
							for (int i = 0;i < chara.size();i++){
								if (chara[i]->status->screenX >= 0.0){
									if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) >= 0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) + 1;
									else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
								}else{
									if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) <= -0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) - 1;
									else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
								}
							}
							if (backX >= 0.0){
								if (backX - (double)((int)(backX)) >= 0.5) backX = (int)(backX) + 1;
								else backX = (int)(backX);
							}else{
								if (backX - (double)((int)(backX)) <= -0.5) backX = (int)(backX) - 1;
								else backX = (int)(backX);
							}
						}else if (mainXChara.size() == 0 && playerNum > 0){
							backX += 2.0;
							if (backX > 0.0) backX = 0.0;
							for (int i = 0;i < chara.size();i++){
								chara[i]->status->screenX = chara[i]->status->x + backX;
							}
							//表示誤差修正
							for (int i = 0;i < chara.size();i++){
								if (chara[i]->status->screenX >= 0.0){
									if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) >= 0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) + 1;
									else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
								}else{
									if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) <= -0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) - 1;
									else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
								}
							}
							if (backX >= 0.0){
								if (backX - (double)((int)(backX)) >= 0.5) backX = (int)(backX) + 1;
								else backX = (int)(backX);
							}else{
								if (backX - (double)((int)(backX)) <= -0.5) backX = (int)(backX) - 1;
								else backX = (int)(backX);
							}
						}
						bk->status->screenX = backX;
						
					}else if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
						partyHitOn = false;
						menuCursorX = partyHit;
					}
					for (int i = 0;i < chaSelectTemp.size();i++){
						if (i < playerNumTemp){
							if (i == 0) str = "1P";
							else if (i == 1) str = "2P";
							else if (i == 2) str = "3P";
							else if (i == 3) str = "4P";
						}else{
							str = "Co";
						}
						stcha[0]->Draw(hdcSurface, str, 160 + chaSelectTemp[i] * 80, 280);
					}
					str = "＞";
					stcha[0]->Draw(hdcSurface, str, 160 + partyHitTemp * 224, 336);
					str = "ＯＫ　　やりなおし";
					stcha[0]->Draw(hdcSurface, str, 256, 368);
	testt = true;
				}
			}
		}
	}
	
	for (int i = 0;i < chaNumTemp.size();i++){
		partyChara[chaNumTemp[i]]->PaletteChange();
		if (cursorCount < 8 || (cursorCount >= 16 && cursorCount < 24)){
			BitBlt(hdcSurface, 176 + 80 * i, 256, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[chaNumTemp[i]]->status->face * 2 * 8, SRCPAINT);
			BitBlt(hdcSurface, 176 + 80 * i, 256, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[chaNumTemp[i]]->status->face * 2 * 8, SRCAND);
			BitBlt(hdcSurface, 176 + 80 * i, 272, 17 * 2, 24 * 2, partyChara[chaNumTemp[i]]->hdcBodyMask, 0, 0, SRCPAINT);
			BitBlt(hdcSurface, 176 + 80 * i, 272, 17 * 2, 24 * 2, partyChara[chaNumTemp[i]]->hdcColoredBody, 0, 0, SRCAND);
		}else if (cursorCount >= 8 && cursorCount < 16){
			BitBlt(hdcSurface, 176 + 80 * i, 254, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[chaNumTemp[i]]->status->face * 2 * 8, SRCPAINT);
			BitBlt(hdcSurface, 176 + 80 * i, 254, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[chaNumTemp[i]]->status->face * 2 * 8, SRCAND);
			BitBlt(hdcSurface, 176 + 80 * i, 270, 17 * 2, 24 * 2, partyChara[chaNumTemp[i]]->hdcBodyMask, 17 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, 176 + 80 * i, 270, 17 * 2, 24 * 2, partyChara[chaNumTemp[i]]->hdcColoredBody, 17 * 2, 0, SRCAND);
		}else if (cursorCount >= 24 && cursorCount < 32){
			BitBlt(hdcSurface, 176 + 80 * i, 254, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[chaNumTemp[i]]->status->face * 2 * 8, SRCPAINT);
			BitBlt(hdcSurface, 176 + 80 * i, 254, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[chaNumTemp[i]]->status->face * 2 * 8, SRCAND);
			BitBlt(hdcSurface, 176 + 80 * i, 270, 17 * 2, 24 * 2, partyChara[chaNumTemp[i]]->hdcBodyMask, 34 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, 176 + 80 * i, 270, 17 * 2, 24 * 2, partyChara[chaNumTemp[i]]->hdcColoredBody, 34 * 2, 0, SRCAND);
		}
	}


	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}

//	m_Text.Draw(250, 20, 0xffffffff, "chara.size() = %d", chara.size());
//	m_Text.Draw(250, 40, 0xffffffff, "nowChara.size() = %d", nowChara.size());
//	m_Text.Draw(250, 60, 0xffffffff, "coma.size() = %d", coma.size());
}


//名前入力
void CScreenStage::NamingShow(void)
{
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int x = 0;
	int y = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	for (int i = 0;i < playerNum;i++){
		if (inpc[i]->xPush > 0){
			xPush = 1;
			inputEnd = true;
		}else if (inpc[i]->xPush < 0){
			xPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->yPush > 0){
			yPush = 1;
			inputEnd = true;
		}else if (inpc[i]->yPush < 0){
			yPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->x > 0){
			x = 1;
			inputEnd = true;
		}else if (inpc[i]->x < 0){
			x = -1;
			inputEnd = true;
		}
		if (inpc[i]->y > 0){
			y = 1;
			inputEnd = true;
		}else if (inpc[i]->y < 0){
			y = -1;
			inputEnd = true;
		}
		if (inpc[i]->punchPush > 0){
			punchPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->startPush > 0){
			startPush = 1;
			inputEnd = true;
		}
		if (inputEnd) break; 
	}
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->party == pageNumX + 1) thisChara = chara[i];
	}
	
	if (guidanceOn){
		namePoint = 0;
		nowCharaNum = 0;
		nextChara = 0;
		nowCharaX = 640;
		nowCharaState = 0;
		nowCharaCount = 0;
		menuCursorX = 0;
		menuCursorY = 0;
		tradeFlow = 0;
		guidanceOn = false;
	}


	if (menuScreenX > -640 * pageNumX) menuScreenX -= 16;
	else if (menuScreenX < -640 * pageNumX) menuScreenX += 64;
	
	
	if (xPush > 0) menuCursorX++;
	else if (xPush < 0) menuCursorX--;
	if (xPush != 0) sound[23]->play(false);
	if (yPush > 0) menuCursorY++;
	else if (yPush < 0) menuCursorY--;
	if (yPush != 0) sound[23]->play(false);
	
	if (x > 0 && xPushCount < 32) xPushCount++;
	else if (x < 0 && xPushCount > -32) xPushCount--;
	else if (x == 0) xPushCount = 0;
	if (y > 0 && yPushCount < 32) yPushCount++;
	else if (y < 0 && yPushCount > -32) yPushCount--;
	else if (y == 0) yPushCount = 0;
	if (xPushCount == 32){
		menuCursorX++;
		xPushCount -= 4;
		sound[23]->play(false);
	}else if (xPushCount == -32){
		menuCursorX--;
		xPushCount += 4;
		sound[23]->play(false);
	}
	if (yPushCount == 32){
		menuCursorY++;
		yPushCount -= 4;
		sound[23]->play(false);
	}else if (yPushCount == -32){
		menuCursorY--;
		yPushCount += 4;
		sound[23]->play(false);
	}
	if (menuCursorX == 16 && menuCursorY >= 4){
		if (xPush > 0) menuCursorX++;
		else menuCursorX--;
	}
	if (menuCursorX < 0){
		menuCursorX = 16;
		menuCursorY--;
	}else if (menuCursorX >= 17){
		menuCursorX = 0;
		menuCursorY++;
	}
	if (menuCursorY < 0){
		menuCursorY = 6;
	}else if (menuCursorY >= 7){
		menuCursorY = 0;
	}
	if (menuCursorX < 0){
		menuCursorX = 16;
	}else if (menuCursorX >= 17){
		menuCursorX = 0;
	}
	if (menuCursorX == 16 && menuCursorY >= 4){
		menuCursorX--;
	}

	if (tradeFlow == 0){
		if (nextChara != nowCharaNum){
			nowCharaState = 2;
			if (nowCharaX < 640) nowCharaX += 16;
			else nowCharaNum = nextChara;
		}else{
			nowCharaState = 0;
			if (nowCharaX > 384) nowCharaX -= 16;
			else{
				tradeFlow = 1;
				nowCharaState = 1;
			}
		}
	}else{
		bool endOn = false;
		if (punchPush > 0){		//文字入力
			bool namingOn = true;
			if (menuCursorX == 0 && menuCursorY == 0){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "あ");
			}else if (menuCursorX == 1 && menuCursorY == 0){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "い");
			}else if (menuCursorX == 2 && menuCursorY == 0){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "う");
			}else if (menuCursorX == 3 && menuCursorY == 0){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "え");
			}else if (menuCursorX == 4 && menuCursorY == 0){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "お");
			}else if (menuCursorX == 0 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "か");
			}else if (menuCursorX == 1 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "き");
			}else if (menuCursorX == 2 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "く");
			}else if (menuCursorX == 3 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "け");
			}else if (menuCursorX == 4 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "こ");
			}else if (menuCursorX == 0 && menuCursorY == 2){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "さ");
			}else if (menuCursorX == 1 && menuCursorY == 2){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "し");
			}else if (menuCursorX == 2 && menuCursorY == 2){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "す");
			}else if (menuCursorX == 3 && menuCursorY == 2){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "せ");
			}else if (menuCursorX == 4 && menuCursorY == 2){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "そ");
			}else if (menuCursorX == 0 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "た");
			}else if (menuCursorX == 1 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ち");
			}else if (menuCursorX == 2 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "つ");
			}else if (menuCursorX == 3 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "て");
			}else if (menuCursorX == 4 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "と");
			}else if (menuCursorX == 0 && menuCursorY == 4){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "な");
			}else if (menuCursorX == 1 && menuCursorY == 4){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "に");
			}else if (menuCursorX == 2 && menuCursorY == 4){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぬ");
			}else if (menuCursorX == 3 && menuCursorY == 4){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ね");
			}else if (menuCursorX == 4 && menuCursorY == 4){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "の");
			}else if (menuCursorX == 5 && menuCursorY == 0){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "は");
			}else if (menuCursorX == 6 && menuCursorY == 0){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ひ");
			}else if (menuCursorX == 7 && menuCursorY == 0){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ふ");
			}else if (menuCursorX == 8 && menuCursorY == 0){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "へ");
			}else if (menuCursorX == 9 && menuCursorY == 0){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ほ");
			}else if (menuCursorX == 5 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ま");
			}else if (menuCursorX == 6 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "み");
			}else if (menuCursorX == 7 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "む");
			}else if (menuCursorX == 8 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "め");
			}else if (menuCursorX == 9 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "も");
			}else if (menuCursorX == 5 && menuCursorY == 2){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "や");
			}else if (menuCursorX == 7 && menuCursorY == 2){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ゆ");
			}else if (menuCursorX == 9 && menuCursorY == 2){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "よ");
			}else if (menuCursorX == 5 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ら");
			}else if (menuCursorX == 6 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "り");
			}else if (menuCursorX == 7 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "る");
			}else if (menuCursorX == 8 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "れ");
			}else if (menuCursorX == 9 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ろ");
			}else if (menuCursorX == 5 && menuCursorY == 4){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "わ");
			}else if (menuCursorX == 7 && menuCursorY == 4){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "を");
			}else if (menuCursorX == 9 && menuCursorY == 4){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ん");
			}else if (menuCursorX == 0 && menuCursorY == 5){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "っ");
			}else if (menuCursorX == 1 && menuCursorY == 5){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ゃ");
			}else if (menuCursorX == 2 && menuCursorY == 5){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ゅ");
			}else if (menuCursorX == 3 && menuCursorY == 5){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ょ");
			}else if (menuCursorX == 5 && menuCursorY == 5){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぁ");
			}else if (menuCursorX == 6 && menuCursorY == 5){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぃ");
			}else if (menuCursorX == 7 && menuCursorY == 5){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぅ");
			}else if (menuCursorX == 8 && menuCursorY == 5){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぇ");
			}else if (menuCursorX == 9 && menuCursorY == 5){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぉ");
			}else if (menuCursorX == 0 && menuCursorY == 6){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "０");
			}else if (menuCursorX == 1 && menuCursorY == 6){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "１");
			}else if (menuCursorX == 2 && menuCursorY == 6){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "２");
			}else if (menuCursorX == 3 && menuCursorY == 6){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "３");
			}else if (menuCursorX == 4 && menuCursorY == 6){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "４");
			}else if (menuCursorX == 5 && menuCursorY == 6){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "５");
			}else if (menuCursorX == 6 && menuCursorY == 6){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "６");
			}else if (menuCursorX == 7 && menuCursorY == 6){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "７");
			}else if (menuCursorX == 8 && menuCursorY == 6){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "８");
			}else if (menuCursorX == 9 && menuCursorY == 6){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "９");
			}else if (menuCursorX == 10 && menuCursorY == 0){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ａ");
			}else if (menuCursorX == 11 && menuCursorY == 0){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｂ");
			}else if (menuCursorX == 12 && menuCursorY == 0){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｃ");
			}else if (menuCursorX == 13 && menuCursorY == 0){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｄ");
			}else if (menuCursorX == 14 && menuCursorY == 0){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｅ");
			}else if (menuCursorX == 10 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｆ");
			}else if (menuCursorX == 11 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｇ");
			}else if (menuCursorX == 12 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｈ");
			}else if (menuCursorX == 13 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｉ");
			}else if (menuCursorX == 14 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｊ");
			}else if (menuCursorX == 10 && menuCursorY == 2){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｋ");
			}else if (menuCursorX == 11 && menuCursorY == 2){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｌ");
			}else if (menuCursorX == 12 && menuCursorY == 2){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｍ");
			}else if (menuCursorX == 13 && menuCursorY == 2){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｎ");
			}else if (menuCursorX == 14 && menuCursorY == 2){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｏ");
			}else if (menuCursorX == 10 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｐ");
			}else if (menuCursorX == 11 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｑ");
			}else if (menuCursorX == 12 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｒ");
			}else if (menuCursorX == 13 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｓ");
			}else if (menuCursorX == 14 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｔ");
			}else if (menuCursorX == 10 && menuCursorY == 4){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｕ");
			}else if (menuCursorX == 11 && menuCursorY == 4){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｖ");
			}else if (menuCursorX == 12 && menuCursorY == 4){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｗ");
			}else if (menuCursorX == 13 && menuCursorY == 4){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｘ");
			}else if (menuCursorX == 14 && menuCursorY == 4){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｙ");
			}else if (menuCursorX == 10 && menuCursorY == 5){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ｚ");
			}else if (menuCursorX == 11 && menuCursorY == 5){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "Ⅱ");
			}else if (menuCursorX == 12 && menuCursorY == 5){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "％");
			}else if (menuCursorX == 13 && menuCursorY == 5){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "（");
			}else if (menuCursorX == 14 && menuCursorY == 5){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "）");
			}else if (menuCursorX == 10 && menuCursorY == 6){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "「");
			}else if (menuCursorX == 11 && menuCursorY == 6){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "／");
			}else if (menuCursorX == 12 && menuCursorY == 6){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "，");
			}else if (menuCursorX == 13 && menuCursorY == 6){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "．");
			}else if (menuCursorX == 15 && menuCursorY == 0){
				str = partyChara[nowCharaNum]->status->charaName.substr(namePoint * 2, 2);
				if (str.find("　") != string::npos && namePoint > 0){
					namePoint--;
					str = partyChara[nowCharaNum]->status->charaName.substr(namePoint * 2, 2);
				}
				if (str.find("か") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "が");
				}else if (str.find("き") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぎ");
				}else if (str.find("く") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぐ");
				}else if (str.find("け") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "げ");
				}else if (str.find("こ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ご");
				}else if (str.find("さ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ざ");
				}else if (str.find("し") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "じ");
				}else if (str.find("す") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ず");
				}else if (str.find("せ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぜ");
				}else if (str.find("そ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぞ");
				}else if (str.find("た") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "だ");
				}else if (str.find("ち") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぢ");
				}else if (str.find("つ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "づ");
				}else if (str.find("て") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "で");
				}else if (str.find("と") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ど");
				}else if (str.find("は") != string::npos || str.find("ぱ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ば");
				}else if (str.find("ひ") != string::npos || str.find("ぴ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "び");
				}else if (str.find("ふ") != string::npos || str.find("ぷ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぶ");
				}else if (str.find("へ") != string::npos || str.find("ぺ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "べ");
				}else if (str.find("ほ") != string::npos || str.find("ぽ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぼ");
				}else if (str.find("が") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "か");
				}else if (str.find("ぎ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "き");
				}else if (str.find("ぐ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "く");
				}else if (str.find("げ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "け");
				}else if (str.find("ご") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "こ");
				}else if (str.find("ざ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "さ");
				}else if (str.find("じ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "し");
				}else if (str.find("ず") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "す");
				}else if (str.find("ぜ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "せ");
				}else if (str.find("ぞ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "そ");
				}else if (str.find("だ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "た");
				}else if (str.find("ぢ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ち");
				}else if (str.find("づ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "つ");
				}else if (str.find("で") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "て");
				}else if (str.find("ど") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "と");
				}else if (str.find("ば") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "は");
				}else if (str.find("び") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ひ");
				}else if (str.find("ぶ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ふ");
				}else if (str.find("べ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "へ");
				}else if (str.find("ぼ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ほ");
				}else{
					namingOn = false;
				}
			}else if (menuCursorX == 16 && menuCursorY == 0){
				str = partyChara[nowCharaNum]->status->charaName.substr(namePoint * 2, 2);
				if (str.find("は") != string::npos || str.find("ば") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぱ");
				}else if (str.find("ひ") != string::npos || str.find("び") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぴ");
				}else if (str.find("ふ") != string::npos || str.find("ぶ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぷ");
				}else if (str.find("へ") != string::npos || str.find("べ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぺ");
				}else if (str.find("ほ") != string::npos || str.find("ぼ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ぽ");
				}else if (str.find("ぱ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "は");
				}else if (str.find("ぴ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ひ");
				}else if (str.find("ぷ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ふ");
				}else if (str.find("ぺ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "へ");
				}else if (str.find("ぽ") != string::npos){
					partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ほ");
				}else{
					namingOn = false;
				}
			}else if (menuCursorX == 15 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "ー");
			}else if (menuCursorX == 16 && menuCursorY == 1){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "…");
			}else if (menuCursorX == 15 && menuCursorY == 2){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "！");
			}else if (menuCursorX == 16 && menuCursorY == 2){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "？");
			}else if (menuCursorX == 15 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "心");
			}else if (menuCursorX == 16 && menuCursorY == 3){
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "^2");
			}else if (menuCursorX == 15 && menuCursorY == 4){
			}else if (menuCursorX == 15 && menuCursorY == 5){
				namePoint -= 2;
			}else if (menuCursorX == 15 && menuCursorY == 6){
				endOn = true;
				namingOn = false;
			}else{
				partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "　");
			}
			if (namingOn){
				nowCharaState = 3;
				nowCharaCount = 20;
				sound[4]->play(false);
				namePoint++;
			}
		}else if (kickPush > 0){
			partyChara[nowCharaNum]->status->charaName.replace(namePoint * 2, 2, "　");
			nowCharaState = 3;
			nowCharaCount = 20;
			sound[4]->play(false);
			namePoint--;
		}
		if (startPush > 0 || selectPush > 0 || endOn){
			namePoint = 0;
			if (partyChara[nowCharaNum]->status->charaName.find("こがねむし") != string::npos && 
			difficultyEndMax < 3){
				nowCharaState = 4;
				nowCharaCount = 12;
				sound[3]->play(false);
				str = "そのなまえは　つかえません";
				delete spchas[0];
				spchas[0] = new SpeakChara(stcha[0], str);
				speakCount[0] = 500 / (speakSpeed + 1);
			}else if (partyChara[nowCharaNum]->status->charaName.find("いいかんじ") != string::npos && 
			!endingExperience){
				nowCharaState = 4;
				nowCharaCount = 12;
				sound[3]->play(false);
				str = "そのなまえは　つかえません";
				delete spchas[0];
				spchas[0] = new SpeakChara(stcha[0], str);
				speakCount[0] = 500 / (speakSpeed + 1);
			}else{
				if (partyChara[nowCharaNum]->status->charaName.find("いいかんじ") != string::npos){
					for (int i = 0;i < 144;i++){
						if (partyChara[nowCharaNum]->status->special[i] == 0) partyChara[nowCharaNum]->status->special[i] = 1;
						if (partyChara[nowCharaNum]->status->specialdefault[i] == 0) partyChara[nowCharaNum]->status->specialdefault[i] = 1;
					}
					if (partyChara[nowCharaNum]->status->partyStatus) partyChara[nowCharaNum]->status->partyStatus->money = 9999999;
					sound[38]->play(false);
				}else if (partyChara[nowCharaNum]->status->charaName.find("こがねむし") != string::npos){
					for (int i = 0;i < 144;i++){
						if (partyChara[nowCharaNum]->status->special[i] == 0) partyChara[nowCharaNum]->status->special[i] = 1;
						if (partyChara[nowCharaNum]->status->specialdefault[i] == 0) partyChara[nowCharaNum]->status->specialdefault[i] = 1;
					}
					if (partyChara[nowCharaNum]->status->partyStatus) partyChara[nowCharaNum]->status->partyStatus->money = 9999999;
					if (partyChara[nowCharaNum]->status->partyStatus) partyChara[nowCharaNum]->status->partyStatus->tip = 999999;
					for (int i = 0;i < specialEfficacy.size();i++){
						if (specialEfficacy[i] == 0) specialEfficacy[i] = 1;
					}
					sound[38]->play(false);
				}
				if (startPush > 0 || endOn){
					namePoint = 0;
					nowCharaNum = 0;
					nextChara = 0;
					nowCharaX = 640;
					nowCharaState = 0;
					nowCharaCount = 0;
					menuCursorX = 0;
					menuCursorY = 0;
					tradeFlow = 0;
					if (thisChaNum.size() > 0) Menu = -2;
					else Menu = 11;
					//ＢＧＭ再読み込み
					if (bgms[0]) delete bgms[0];
					sprintf(fileChar, "Bgms/Menu.wav");
					sprintf(fileIntroChar, "Bgms/Menu.txt");
					bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
					bgms[0]->play(true);
				}else if (selectPush > 0){
					nextChara++;
					sound[22]->play(false);
					if (nextChara >= partyChara.size()) nextChara = 0;
					tradeFlow = 0;
				}
				for (int i = partyChara[nowCharaNum]->status->charaName.size() - 2;i >= 0;i -= 2){
					str = partyChara[nowCharaNum]->status->charaName.substr(i, 2);
					if (str.find("　") != string::npos) partyChara[nowCharaNum]->status->charaName.replace(i, 2, "");
					else break;
				}
			}
		}
	}
	
	if (namePoint < 0) namePoint = 0;
	else if (namePoint >= 5) namePoint = 4;
	
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(27, 63, 95));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 80, 641, 401);
	StretchBlt(
		hdcSurface, 0, 80, namingbmp.bmWidth * 2, namingbmp.bmHeight * 2,
		hdcNaming, 0, 0, namingbmp.bmWidth * 2, namingbmp.bmHeight * 2,
		SRCCOPY
	);

	string str;
	int followerNum = 0;
	int transfer = 0;
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->weaponType == 1 && chara[i]->status->party >= 0){
			int page;
			if (chara[i]->status->party > 0){
				page = chara[i]->status->party - 1;
			}else{
				page = followerNum + 4;
				followerNum++;
			}
		}
	}
	for (int i = 0;i < 5;i++){
		if (cursorCount < 16 || i != namePoint){
			str = "￣";
			stcha[0]->Draw(hdcSurface, str, 272 + i * 16, 160);
		}
	}
	stcha[0]->Draw(hdcSurface, partyChara[nowCharaNum]->status->charaName, 272, 144);
	
	
	if (spchas[0]){
		spchas[0]->ShortSpeakDraw(hdcSurface, speakSpeed, 0, 0);
		if (speakCount[0] == 0){
			delete spchas[0];
			spchas[0] = NULL;
		}
	}

	if (cursorCount < 16){
		str = "＞";
		if (menuCursorX < 5){
			stcha[0]->Draw(hdcSurface, str, 16 + menuCursorX * 32, 176 + menuCursorY * 32);
		}else if (menuCursorX < 10){
			stcha[0]->Draw(hdcSurface, str, 32 + menuCursorX * 32, 176 + menuCursorY * 32);
		}else if (menuCursorX < 15){
			stcha[0]->Draw(hdcSurface, str, 48 + menuCursorX * 32, 176 + menuCursorY * 32);
		}else{
			stcha[0]->Draw(hdcSurface, str, 64 + menuCursorX * 32, 176 + menuCursorY * 32);
		}
	}
	
	if (nowCharaState == 3){
		if (nowCharaCount == 0) nowCharaState = 1;
	}else if (nowCharaState == 4){
		if (nowCharaCount == 0) nowCharaState = 1;
	}
	
	
	partyChara[nowCharaNum]->PaletteChange();
	if (nowCharaState == 0){		//左走行
		if (nowCharaCount < 8 || (nowCharaCount >= 16 && nowCharaCount < 24)){
			BitBlt(hdcSurface, nowCharaX, 98, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcFaceMask, 0, partyChara[nowCharaNum]->status->face * 2 * 8, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX, 98, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcColoredFace, 0, partyChara[nowCharaNum]->status->face * 2 * 8, SRCAND);
			BitBlt(hdcSurface, nowCharaX, 114, 17 * 2, 24 * 2, partyChara[nowCharaNum]->hdcBodyMask, 0, 0, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX, 114, 17 * 2, 24 * 2, partyChara[nowCharaNum]->hdcColoredBody, 0, 0, SRCAND);
		}else if ((nowCharaCount >= 8 && nowCharaCount < 16) || (nowCharaCount >= 24 && nowCharaCount < 32)){
			BitBlt(hdcSurface, nowCharaX, 96, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcFaceMask, 0, partyChara[nowCharaNum]->status->face * 2 * 8, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX, 96, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcColoredFace, 0, partyChara[nowCharaNum]->status->face * 2 * 8, SRCAND);
			BitBlt(hdcSurface, nowCharaX - 6, 112, 22 * 2, 24 * 2, partyChara[nowCharaNum]->hdcBodyMask, 51 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX - 6, 112, 22 * 2, 24 * 2, partyChara[nowCharaNum]->hdcColoredBody, 51 * 2, 0, SRCAND);
		}
	}else if (nowCharaState == 1){			//歩行
		if (nowCharaCount < 8 || (nowCharaCount >= 16 && nowCharaCount < 24)){
			BitBlt(hdcSurface, nowCharaX, 98, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcFaceMask, 0, partyChara[nowCharaNum]->status->face * 2 * 8, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX, 98, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcColoredFace, 0, partyChara[nowCharaNum]->status->face * 2 * 8, SRCAND);
			BitBlt(hdcSurface, nowCharaX, 114, 17 * 2, 24 * 2, partyChara[nowCharaNum]->hdcBodyMask, 0, 0, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX, 114, 17 * 2, 24 * 2, partyChara[nowCharaNum]->hdcColoredBody, 0, 0, SRCAND);
		}else if (nowCharaCount >= 8 && nowCharaCount < 16){
			BitBlt(hdcSurface, nowCharaX, 96, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcFaceMask, 0, partyChara[nowCharaNum]->status->face * 2 * 8, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX, 96, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcColoredFace, 0, partyChara[nowCharaNum]->status->face * 2 * 8, SRCAND);
			BitBlt(hdcSurface, nowCharaX, 112, 17 * 2, 24 * 2, partyChara[nowCharaNum]->hdcBodyMask, 17 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX, 112, 17 * 2, 24 * 2, partyChara[nowCharaNum]->hdcColoredBody, 17 * 2, 0, SRCAND);
		}else if (nowCharaCount >= 24 && nowCharaCount < 32){
			BitBlt(hdcSurface, nowCharaX, 96, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcFaceMask, 0, partyChara[nowCharaNum]->status->face * 2 * 8, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX, 96, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcColoredFace, 0, partyChara[nowCharaNum]->status->face * 2 * 8, SRCAND);
			BitBlt(hdcSurface, nowCharaX, 112, 17 * 2, 24 * 2, partyChara[nowCharaNum]->hdcBodyMask, 34 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX, 112, 17 * 2, 24 * 2, partyChara[nowCharaNum]->hdcColoredBody, 34 * 2, 0, SRCAND);
		}
	}else if (nowCharaState == 2){				//右走行
		if (nowCharaCount < 8 || (nowCharaCount >= 16 && nowCharaCount < 24)){
			BitBlt(hdcSurface, nowCharaX + 2, 98, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcFaceMask, partyChara[nowCharaNum]->facebmp.bmWidth - 16 * 2, partyChara[nowCharaNum]->status->face * 2 * 8, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX + 2, 98, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcColoredFace, partyChara[nowCharaNum]->facebmp.bmWidth - 16 * 2, partyChara[nowCharaNum]->status->face * 2 * 8, SRCAND);
			BitBlt(hdcSurface, nowCharaX, 114, 17 * 2, 24 * 2, partyChara[nowCharaNum]->hdcBodyMask, partyChara[nowCharaNum]->bodybmp.bmWidth - 17 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX, 114, 17 * 2, 24 * 2, partyChara[nowCharaNum]->hdcColoredBody, partyChara[nowCharaNum]->bodybmp.bmWidth - 17 * 2, 0, SRCAND);
		}else if ((nowCharaCount >= 8 && nowCharaCount < 16) || (nowCharaCount >= 24 && nowCharaCount < 32)){
			BitBlt(hdcSurface, nowCharaX + 2, 96, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcFaceMask, partyChara[nowCharaNum]->facebmp.bmWidth - 16 * 2, partyChara[nowCharaNum]->status->face * 2 * 8, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX + 2, 96, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcColoredFace, partyChara[nowCharaNum]->facebmp.bmWidth - 16 * 2, partyChara[nowCharaNum]->status->face * 2 * 8, SRCAND);
			BitBlt(hdcSurface, nowCharaX - 4, 112, 22 * 2, 24 * 2, partyChara[nowCharaNum]->hdcBodyMask, partyChara[nowCharaNum]->bodybmp.bmWidth - 73 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX - 4, 112, 22 * 2, 24 * 2, partyChara[nowCharaNum]->hdcColoredBody, partyChara[nowCharaNum]->bodybmp.bmWidth - 73 * 2, 0, SRCAND);
		}
	}else if (nowCharaState == 3){			//入力
		if (nowCharaCount < 21 || (nowCharaCount >= 25 && nowCharaCount < 29)){
			BitBlt(hdcSurface, nowCharaX - 2, 98, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcFaceMask, 0, partyChara[nowCharaNum]->status->face * 2 * 8, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX - 2, 98, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcColoredFace, 0, partyChara[nowCharaNum]->status->face * 2 * 8, SRCAND);
			BitBlt(hdcSurface, nowCharaX, 114, 17 * 2, 24 * 2, partyChara[nowCharaNum]->hdcBodyMask, 94 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX, 114, 17 * 2, 24 * 2, partyChara[nowCharaNum]->hdcColoredBody, 94 * 2, 0, SRCAND);
		}else if (nowCharaCount >= 21 && nowCharaCount < 25){
			BitBlt(hdcSurface, nowCharaX - 10, 98, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcFaceMask, 16 * 2, partyChara[nowCharaNum]->status->face * 2 * 8, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX - 10, 98, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcColoredFace, 16 * 2, partyChara[nowCharaNum]->status->face * 2 * 8, SRCAND);
			BitBlt(hdcSurface, nowCharaX - 22, 114, 24 * 2, 24 * 2, partyChara[nowCharaNum]->hdcBodyMask, 0 * 2, 24 * 2, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX - 22, 114, 24 * 2, 24 * 2, partyChara[nowCharaNum]->hdcColoredBody, 0 * 2, 24 * 2, SRCAND);
		}else if (nowCharaCount < 32){
			BitBlt(hdcSurface, nowCharaX, 96, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcFaceMask, 0, partyChara[nowCharaNum]->status->face * 2 * 8, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX, 96, 16 * 2, 8 * 2, partyChara[nowCharaNum]->hdcColoredFace, 0, partyChara[nowCharaNum]->status->face * 2 * 8, SRCAND);
			BitBlt(hdcSurface, nowCharaX - 6, 112, 22 * 2, 24 * 2, partyChara[nowCharaNum]->hdcBodyMask, 51 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX - 6, 112, 22 * 2, 24 * 2, partyChara[nowCharaNum]->hdcColoredBody, 51 * 2, 0, SRCAND);
		}
	}else if (nowCharaState == 4){			//当たり状態背後
		if (nowCharaCount < 17){
			BitBlt(hdcSurface, nowCharaX - 5 - (nowCharaCount / 2), 98, 20 * 2, 32 * 2, partyChara[nowCharaNum]->hdcBodyMask, 43 * 2, 176 * 2, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX - 5 - (nowCharaCount / 2), 98, 20 * 2, 32 * 2, partyChara[nowCharaNum]->hdcColoredBody, 43 * 2, 176 * 2, SRCAND);
		}else{
			BitBlt(hdcSurface, nowCharaX - 10, 98, 20 * 2, 32 * 2, partyChara[nowCharaNum]->hdcBodyMask, 43 * 2, 176 * 2, SRCPAINT);
			BitBlt(hdcSurface, nowCharaX - 10, 98, 20 * 2, 32 * 2, partyChara[nowCharaNum]->hdcColoredBody, 43 * 2, 176 * 2, SRCAND);
		}
	}

	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;
	nowCharaCount++;
	if (nowCharaCount >= 32) nowCharaCount = 0;


	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}

//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());

}


//敵復活
void CScreenStage::EnemyRevivalShow(void)
{
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int x = 0;
	int y = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	for (int i = 0;i < playerNum;i++){
		if (inpc[i]->xPush > 0){
			xPush = 1;
			inputEnd = true;
		}else if (inpc[i]->xPush < 0){
			xPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->yPush > 0){
			yPush = 1;
			inputEnd = true;
		}else if (inpc[i]->yPush < 0){
			yPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->x > 0){
			x = 1;
			inputEnd = true;
		}else if (inpc[i]->x < 0){
			x = -1;
			inputEnd = true;
		}
		if (inpc[i]->y > 0){
			y = 1;
			inputEnd = true;
		}else if (inpc[i]->y < 0){
			y = -1;
			inputEnd = true;
		}
		if (inpc[i]->punchPush > 0){
			punchPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->startPush > 0){
			startPush = 1;
			inputEnd = true;
		}
		if (inputEnd) break; 
	}
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->party == pageNumX + 1) thisChara = chara[i];
	}
	
	string str;
	string str1;
	string str2;
	if (charaInitOn){
		for (int i = 0;i < InputSwitch.size();i++){
			if (eventOn[i]){
				bool switchOn = true;
				for (int j = 0;j < OutputYesSwitch[i].size();j++){
					if (OutputYesSwitch[i][j] >= eventSwitch.size()){
						for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
							eventSwitch.push_back(false);
						}
					}
					if (!eventSwitch[OutputYesSwitch[i][j]]) switchOn = false;
				}
				if (!switchOn && !OutputNoSwitch[i].empty()){
					switchOn = true;
					for (int j = 0;j < OutputNoSwitch[i].size();j++){
						if (OutputNoSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputNoSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						if (!eventSwitch[OutputNoSwitch[i][j]]) switchOn = false;
					}
				}
				if (switchOn && EventType[i] == 0 && FamilyEvent[EventNum[i]][2] == 1){
					pastFamily.push_back(EventNum[i]);
				}
			}
		}
		pageNumX = 0;
		menuCursorY = 0;
		charaInitOn = false;
	}
	
	if (tradeFlow == 0){
		if (yPush > 0) menuCursorY++;
		else if (yPush < 0) menuCursorY--;
		if (menuCursorY < 0) menuCursorY++;
		else if (menuCursorY >= 18) menuCursorY--;
		else if (yPush != 0) sound[23]->play(false);
		if (xPush > 0) menuCursorY += 9;
		else if (xPush < 0) menuCursorY -= 9;
		
		if (y > 0 && yPushCount < 32) yPushCount++;
		else if (y < 0 && yPushCount > -32) yPushCount--;
		else if (y == 0) yPushCount = 0;
		if (yPushCount == 32){
			menuCursorY++;
			yPushCount -= 4;
			sound[23]->play(false);
		}else if (yPushCount == -32){
			menuCursorY--;
			yPushCount += 4;
			sound[23]->play(false);
		}
		if (menuCursorY < 0) menuCursorY += 9;
		else if (menuCursorY >= 18) menuCursorY -= 9;
		else if (xPush != 0) sound[23]->play(false);
		if (kickPush > 0){
			Menu = 2;
			tradeFlow = 0;
			vector<SpeakChara*>::iterator it2 = spchaq.begin();
			int i = 0;
			while (it2 != spchaq.end())  // 末尾要素まで
			{
				delete spchaq[i];
				spchaq.erase(it2);
			}
			if (spchas[0]) delete spchas[0];
			spchas[0] = NULL;
			bgms[0]->stop();
			if (bgms[0]) delete bgms[0];
			bgms[0] = NULL;
			sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
			sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			pastFamily.clear();
		}else if (punchPush > 0){
			if (menuCursorY + pageNumX * 18 < pastFamily.size()){
				tradeFlow = 1;
				menuCursorX = 0;
				if (spchas[0]) delete spchas[0];
				spchas[0] = NULL;
				str1 = "ほんとうに　このいっかをふっかつさせますか？";
				str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
				spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				sound[23]->play(false);
			}
		}else if (selectPush > 0){
			pageNumX++;
			sound[22]->play(false);
			if (pageNumX * 18 > pastFamily.size()){
				pageNumX = 0;
			}
		}
	//確認
	}else if (tradeFlow == 1){
		if (xPush > 0) menuCursorX++;
		else if (xPush < 0) menuCursorX--;
		if (menuCursorX < 0) menuCursorX++;
		else if (menuCursorX >= 2) menuCursorX--;
		else if (xPush != 0) sound[23]->play(false);
		if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
			tradeFlow = 0;
			vector<SpeakChara*>::iterator it2 = spchaq.begin();
			int i = 0;
			while (it2 != spchaq.end())  // 末尾要素まで
			{
				delete spchaq[i];
				spchaq.erase(it2);
			}
		}else if (punchPush > 0 && menuCursorX == 0){
			int countrySum = 0;
			for (int j = 0;j < countryFileNum.size();j++){
				countrySum += countryFileNum[j];
			}
			if (fm.size() <= countrySum - 2){
				str = "ふっかつさせました心";
				int fmEventNum = pastFamily[menuCursorY + pageNumX * 18];
				vector<int> ReFirstMeetSpeech;	//初対面セリフ格納
				vector<int> ReAfterMeetSpeech;	//２回目以降セリフ格納
				vector<int> ReWinSpeech;			//勝利時セリフ格納
				vector<int> ReLoseSpeech;		//敗北時セリフ格納
				vector<int> ReSelectSpeech;		//選択セリフ格納
				vector<int> ReConfirmSpeech;		//選択確認セリフ格納
				vector<int> ReSelectOnceSpeech;		//再選択セリフ格納
				vector<int> ReYesSpeech;			//承諾セリフ格納
				vector<int> ReNoSpeech;			//拒否セリフ格納
				ReFirstMeetSpeech.push_back(380);
				ReFirstMeetSpeech.push_back(10);
				ReAfterMeetSpeech.push_back(10);
				ReWinSpeech.push_back(390);
				ReLoseSpeech.push_back(70);
				ReLoseSpeech.push_back(71);
				ReLoseSpeech.push_back(72);
				ReLoseSpeech.push_back(73);
				int chaNum = BossNum[fmEventNum][0];
				//主役キャラと一致した場合
				for (int k = 0;k < leadingCharaNum.size();k++){
					if (chaNum == leadingCharaNum[k]){
						if (k == 0) chaNum = 0;
						else if (k == 1) chaNum = 2;
						else if (k == 2) chaNum = 4;
						else if (k == 3) chaNum = 5;
					}
				}
				if (FamilyEvent[fmEventNum][0] >= 0){
					fm.push_back(new Family(
						fmEventNum,
						BossNum[fmEventNum],
						BattleNum[fmEventNum],
						CharaData[chaNum][5],
						FamilyEvent[fmEventNum][0],
						FamilyData[FamilyEvent[fmEventNum][0]],
						FamilyDataName[FamilyEvent[fmEventNum][0]],
						FollowerDataName[FamilyEvent[fmEventNum][0]],
						2,	//移動タイプ
						ReFirstMeetSpeech,	//初対面セリフ格納
						ReAfterMeetSpeech,	//２回目以降セリフ格納
						ReWinSpeech,			//勝利時セリフ格納
						ReLoseSpeech,		//敗北時セリフ格納
						ReSelectSpeech,		//選択セリフ格納
						ReConfirmSpeech,		//選択確認セリフ格納
						0,	//選択確認セリフ条件格納
						ReSelectOnceSpeech,		//再選択セリフ格納
						ReYesSpeech,			//承諾セリフ格納
						ReNoSpeech,			//拒否セリフ格納
						ststcha[stg->colorType],		//文字
						spc[1],			//台詞データ
						CharaData[chaNum][11],		//ＢＧＭ番号
						-1
					));
				}else{
					vector<byte> FamilyData;	//一家データ格納
					string FamilyDataName;		//一家の名前データ
					vector<string> FollowerDataName;	//雑魚の名前データ格納
					fm.push_back(new Family(
						fmEventNum,
						BossNum[fmEventNum],
						BattleNum[fmEventNum],
						CharaData[chaNum][5],
						FamilyEvent[fmEventNum][0],
						FamilyData,
						FamilyDataName,
						FollowerDataName,
						2,	//移動タイプ
						ReFirstMeetSpeech,	//初対面セリフ格納
						ReAfterMeetSpeech,	//２回目以降セリフ格納
						ReWinSpeech,			//勝利時セリフ格納
						ReLoseSpeech,		//敗北時セリフ格納
						ReSelectSpeech,		//選択セリフ格納
						ReConfirmSpeech,		//選択確認セリフ格納
						0,	//選択確認セリフ条件格納
						ReSelectOnceSpeech,		//再選択セリフ格納
						ReYesSpeech,			//承諾セリフ格納
						ReNoSpeech,			//拒否セリフ格納
						ststcha[stg->colorType],		//文字
						spc[1],			//台詞データ
						CharaData[chaNum][11],		//ＢＧＭ番号
						-1
					));
				}
				//一家初期配置
				bool duplication;
				do {
					duplication = false;
					fm.back()->countryNum = (int)(rand() * countryFileNum.size() / (1.0 + RAND_MAX));
					fm.back()->areaNum = (int)(rand() * countryFileNum[fm.back()->countryNum] / (1.0 + RAND_MAX));
					for (int j = 0;j < fm.size();j++){
						if (j != fm.size() - 1){
							if (fm.back()->countryNum == fm[j]->countryNum && fm.back()->areaNum == fm[j]->areaNum) duplication = true;
						}
					}
					if (fm.back()->countryNum == countryNum && fm.back()->areaNum == areaNum) duplication = true;
				}while (duplication);
			}else{
				str = "これいじょう　ふっかつできません…";
			}
			if (spchas[0]) delete spchas[0];
			spchas[0] = new SpeakChara(stcha[0], str);
			speakCount[0] = 500 / (speakSpeed + 1);
			sound[38]->play(false);
			tradeFlow = 0;
			vector<SpeakChara*>::iterator it2 = spchaq.begin();
			int i = 0;
			while (it2 != spchaq.end())  // 末尾要素まで
			{
				delete spchaq[i];
				spchaq.erase(it2);
			}
		}
	}

	if (menuScreenX > -640 * pageNumX) menuScreenX -= 16;
	else if (menuScreenX < -640 * pageNumX) menuScreenX += 64;
	
	
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(27, 63, 95));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 80, 641, 401);

	str = "心　いままでにたおした　てきいっか　心";
	stcha[0]->Draw(hdcSurface, str, 160, 96);
	if (pastFamily.size() <= (pageNumX + 1) * 18){
		for (int i = pageNumX * 18;i < pastFamily.size();i++){
			int chaNum = BossNum[pastFamily[i]][0];
			//主役キャラと一致した場合
			for (int k = 0;k < leadingCharaNum.size();k++){
				if (chaNum == leadingCharaNum[k]){
					if (k == 0) chaNum = 0;
					else if (k == 1) chaNum = 2;
					else if (k == 2) chaNum = 4;
					else if (k == 3) chaNum = 5;
				}
			}
			str = CharaDataName[chaNum];
			if (i < pageNumX * 18 + 9){
				stcha[0]->Draw(hdcSurface, str, 48, 128 + (i - pageNumX * 18) * 32);
				if (FamilyEvent[pastFamily[i]][0] >= 0){
					str = FamilyDataName[FamilyEvent[pastFamily[i]][0]];
					str.append("いっか");
					stcha[0]->Draw(hdcSurface, str, 160, 128 + (i - pageNumX * 18) * 32);
				}else{
					str = "ー";
					stcha[0]->Draw(hdcSurface, str, 160, 128 + (i - pageNumX * 18) * 32);
				}
			}else{
				stcha[0]->Draw(hdcSurface, str, 368, 128 + (i - pageNumX * 18 - 9) * 32);
				if (FamilyEvent[pastFamily[i]][0] >= 0){
					str = FamilyDataName[FamilyEvent[pastFamily[i]][0]];
					str.append("いっか");
					stcha[0]->Draw(hdcSurface, str, 480, 128 + (i - pageNumX * 18 - 9) * 32);
				}else{
					str = "ー";
					stcha[0]->Draw(hdcSurface, str, 480, 128 + (i - pageNumX * 18 - 9) * 32);
				}
			}
		}
	}else{
		for (int i = pageNumX * 18;i < (pageNumX + 1) * 18;i++){
			int chaNum = BossNum[pastFamily[i]][0];
			//主役キャラと一致した場合
			for (int k = 0;k < leadingCharaNum.size();k++){
				if (chaNum == leadingCharaNum[k]){
					if (k == 0) chaNum = 0;
					else if (k == 1) chaNum = 2;
					else if (k == 2) chaNum = 4;
					else if (k == 3) chaNum = 5;
				}
			}
			str = CharaDataName[chaNum];
			if (i < pageNumX * 18 + 9){
				stcha[0]->Draw(hdcSurface, str, 48, 128 + (i - pageNumX * 18) * 32);
				if (FamilyEvent[pastFamily[i]][0] >= 0){
					str = FamilyDataName[FamilyEvent[pastFamily[i]][0]];
					str.append("いっか");
					stcha[0]->Draw(hdcSurface, str, 160, 128 + (i - pageNumX * 18) * 32);
				}else{
					str = "ー";
					stcha[0]->Draw(hdcSurface, str, 160, 128 + (i - pageNumX * 18) * 32);
				}
			}else{
				stcha[0]->Draw(hdcSurface, str, 368, 128 + (i - pageNumX * 18 - 9) * 32);
				if (FamilyEvent[pastFamily[i]][0] >= 0){
					str = FamilyDataName[FamilyEvent[pastFamily[i]][0]];
					str.append("いっか");
					stcha[0]->Draw(hdcSurface, str, 480, 128 + (i - pageNumX * 18 - 9) * 32);
				}else{
					str = "ー";
					stcha[0]->Draw(hdcSurface, str, 480, 128 + (i - pageNumX * 18 - 9) * 32);
				}
			}
		}
	}

	if (cursorCount < 16){
		str = "＞";
		if (menuCursorY < 9){
			stcha[0]->Draw(hdcSurface, str, 32, 128 + menuCursorY * 32);
		}else{
			stcha[0]->Draw(hdcSurface, str, 352, -160 + menuCursorY * 32);
		}
	}
	if (tradeFlow == 1){
		if (speechFinishOn){
			str = "＞";
			stcha[0]->Draw(hdcSurface, str, 192 + 192 * menuCursorX, 448);
		}
	}
	
	
	vector<SpeakChara*>::iterator it2 = spchaq.begin();
	int i = 0;
	speechFinishOn = false;
	while (it2 != spchaq.end())  // 末尾要素まで
	{
		speechFinishOn = spchaq[i]->LongSpeakDraw(hdcSurface, speakSpeed, 0);
		++it2;                 // イテレータを１つ進める
		++i;
	}
	if (spchas[0]){
		spchas[0]->ShortSpeakDraw(hdcSurface, speakSpeed, 0, 0);
		if (speakCount[0] == 0){
			delete spchas[0];
			spchas[0] = NULL;
		}
	}


	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;


	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}

//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());
}


//マップ表示処理
void CScreenStage::MapShow(void)
{
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	for (int i = 0;i < playerNum;i++){
		if (inpc[i]->xPush > 0){
			xPush = 1;
			inputEnd = true;
		}else if (inpc[i]->xPush < 0){
			xPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->yPush > 0){
			yPush = 1;
			inputEnd = true;
		}else if (inpc[i]->yPush < 0){
			yPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->punchPush > 0){
			punchPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->startPush > 0){
			startPush = 1;
			inputEnd = true;
		}
		if (inputEnd) break; 
	}
	

	if (guidanceOn){
		countryNumTemp = countryNum;
		playerMapX = 0, playerMapY = 0;
		movePlayerMapX = 0, movePlayerMapY = 0;
		movePlayerMapX = MapX[countryNumTemp];movePlayerMapY = MapY[countryNumTemp];
		for (int i = 0;i < fm.size();i++){
			enemyMapX.push_back(MapX[fm[i]->countryNum]);enemyMapY.push_back(MapY[fm[i]->countryNum]);
			moveEnemyMapX.push_back(MapX[fm[i]->countryNum]);moveEnemyMapY.push_back(MapY[fm[i]->countryNum]);
			enemyGapMapX.push_back(0);
			int chaNum = fm[i]->BossNum[0];
			//主役キャラと一致した場合
			for (int k = 0;k < leadingCharaNum.size();k++){
				if (chaNum == leadingCharaNum[k]){
					if (k == 0) chaNum = 0;
					else if (k == 1) chaNum = 2;
					else if (k == 2) chaNum = 4;
					else if (k == 3) chaNum = 5;
				}
			}
		}
		for (int i = 0;i < fm.size();i++){
			mapRnd.push_back((int)(rand() * 2 / (1.0 + RAND_MAX)));
		}
		//重複処理
		alreadyPoint.clear();	//既定位置
		alreadyPoint.push_back(countryNumTemp);
		for (int i = 0;i < fm.size();i++){
			int duplicateCount = 0;
			for (int j = 0;j < alreadyPoint.size();j++){
				if (fm[i]->countryNum == alreadyPoint[j]){
					if (duplicateCount == 0){
						enemyGapMapX[i] = -16 * 2;
					}else if (duplicateCount == 1){
						enemyGapMapX[i] = 16 * 2;
					}else if (duplicateCount == 2){
						enemyGapMapX[i] = -24 * 2;
					}else if (duplicateCount == 3){
						enemyGapMapX[i] = 24 * 2;
					}
					duplicateCount++;
				}
			}
			alreadyPoint.push_back(fm[i]->countryNum);
		}
		for (int i = 0;i < fm.size();i++){
			moveEnemyMapX[i] += enemyGapMapX[i];
		}
		guidanceOn = false;
	}

	if (kickPush > 0 || (startPush > 0 && specialEfficacy[0] != 2)){
		Menu = 2;
		enemyMapX.clear(), enemyMapY.clear();
		moveEnemyMapX.clear(), moveEnemyMapY.clear();
		enemyGapMapX.clear();
		mapRnd.clear();
		bgms[0]->stop();
		if (bgms[0]) delete bgms[0];
		bgms[0] = NULL;
		sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
		sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
	}
	if (specialEfficacy[0] == 2){		//マップのカーソル
		
		if (xPush > 0){
			if (countryRight[countryNumTemp] != -1){
				countryNumTemp = countryRight[countryNumTemp];
				sound[23]->play(false);
			}
		}else if (xPush < 0){
			if (countryLeft[countryNumTemp] != -1){
				countryNumTemp = countryLeft[countryNumTemp];
				sound[23]->play(false);
			}
		}else if (yPush > 0){
			if (countryDown[countryNumTemp] != -1){
				countryNumTemp = countryDown[countryNumTemp];
				sound[23]->play(false);
			}
		}else if (yPush < 0){
			if (countryUp[countryNumTemp] != -1){
				countryNumTemp = countryUp[countryNumTemp];
				sound[23]->play(false);
			}
		}

		if (punchPush > 0 || startPush > 0){	//カーソル移動
			countryNum = countryNumTemp;
			areaNum = 0;
			Menu = 2;
			enemyMapX.clear(), enemyMapY.clear();
			moveEnemyMapX.clear(), moveEnemyMapY.clear();
			enemyGapMapX.clear();
			mapRnd.clear();
			DeleteDC(hdcMapFam);
			DeleteObject(hMapFambmp);
			//台詞削除
			for (int i = 0;i < spchas.size();i++){
				if (spchas[i]){
					delete spchas[i];
					spchas[i] = NULL;
				}
			}
			vector<SpeakChara*>::iterator it = spchal.begin();
			while (it != spchal.end())  // 末尾要素まで
			{
				delete spchal[0];
				spchal.erase(it);
			}
			//ステージデータの更新
			delete stg;
			bool specialOn = false;
			for (int i = 0;i < specialCountry.size();i++){
				if (specialCountry[i] == countryNum && specialArea[i] == areaNum){
					if (mapProperty[i] == 0){
						specialOn = true;
					}else if (mapProperty[i] == 2){
						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (rnd == 0) specialOn = true;
					}
				}
			}
			stg = new Stage(countryNum, areaNum, false, specialOn);
			
			//出現済み雑魚キャラクリア
			bossOn = false;
			SpeechEnd = 0;
			advertisementOn = false;
			loseStart = false;
			loseCount = 0;
			followerEndNum.clear();
			bossSpeechFlow.clear();
			bossYesNo = true;
			bossLoseSpeech.clear();
			bossSelectSpeech.clear();
			bossConfirmSpeech.clear();
			bossYesSpeech.clear();
			bossNoSpeech.clear();
			bossWinSpeech.clear();
			bossWinOn = false;
			areachangeInitOn = true;
			bossAlive.clear();
					
			//ステージ画像の更新
			//サーフェス表示
			if (DRAW_MODE == 0) hrs = main_Surface->GetDC(&hdcDirectX);
		
			DeleteDC(hdcBack);
			DeleteDC(hdcObject);
			ZeroMemory(&backbmp, sizeof(BITMAP));
			ZeroMemory(&objectbmp, sizeof(BITMAP));
			DeleteObject(hBackbmp);
			DeleteObject(hObjectbmp);
			DeleteDC(hdcObjectMask);
			DeleteObject(hObjectMaskbmp);
			//背景画像読み込み							
			if (!specialOn) sprintf(fileChar, "Stages/Stage%d-%d.bmp", countryNum, areaNum);
			else sprintf(fileChar, "Stages/Stage%d-%ds.bmp", countryNum, areaNum);
			hDefaultbmp = (HBITMAP)LoadImage(
				NULL, fileChar, IMAGE_BITMAP,
				0, 0, LR_LOADFROMFILE
			);
			GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
			hdcDefault = CreateCompatibleDC(NULL);
			SelectObject(hdcDefault, hDefaultbmp);
			if (defaultbmp.bmHeight == 0){
	char chaa[20];
	char chaaa[20];
	sprintf(chaa, "デフォ失敗　%d", 75);
	sprintf(chaaa, "枠　%d", 46);
	MessageBox(NULL,chaa,chaaa,MB_OK);
			}
				

			//拡大画像作成
			if (DRAW_MODE == 0) hrs = main_Surface->GetDC(&hdcDirectX);
//			bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//			bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//			hBackbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
			hBackbmp = CreateCompatibleBitmap(hdc, (int)(defaultbmp.bmWidth * 2), (int)(defaultbmp.bmHeight * 2));
			byte tttt = 0;
			tttt = GetObject(hBackbmp, sizeof(BITMAP), &backbmp);
			if (tttt == 0){
	char chaa[20];
	char chaaa[20];
	sprintf(chaa, "ゲットオブジェ失敗　%d", 75);
	sprintf(chaaa, "枠　%d", 46);
	MessageBox(NULL,chaa,chaaa,MB_OK);
			}
			hdcBack = CreateCompatibleDC(NULL);
			SelectObject(hdcBack, hBackbmp);
			if (backbmp.bmHeight == 0){
	char chaa[20];
	char chaaa[20];
	sprintf(chaa, "バック失敗　%d", 75);
	sprintf(chaaa, "枠　%d", 46);
	MessageBox(NULL,chaa,chaaa,MB_OK);
			}
			tttt = StretchBlt(
				hdcBack, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2,
				hdcDefault, 0, 0, defaultbmp.bmWidth, defaultbmp.bmHeight,
				SRCCOPY
			);
			if (tttt == 0){
	char chaa[20];
	char chaaa[20];
	sprintf(chaa, "ストレッチ失敗　%d", 75);
	sprintf(chaaa, "枠　%d", 46);
	MessageBox(NULL,chaa,chaaa,MB_OK);
			}
			DeleteDC(hdcDefault);
			DeleteObject(hDefaultbmp);
			//オブジェクト画像読み込み							
			if (!specialOn) sprintf(fileChar, "Stages/Stage%d-%d_Object.bmp", countryNum, areaNum);
			else sprintf(fileChar, "Stages/Stage%d-%ds_Object.bmp", countryNum, areaNum);
			hDefaultbmp = (HBITMAP)LoadImage(
				NULL, fileChar, IMAGE_BITMAP,
				0, 0, LR_LOADFROMFILE
			);
			GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
			hdcDefault = CreateCompatibleDC(NULL);
			SelectObject(hdcDefault, hDefaultbmp);
			//拡大画像作成
//			bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//			bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//			hObjectbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
			hObjectbmp = CreateCompatibleBitmap(hdc, (int)(defaultbmp.bmWidth * 2), (int)(defaultbmp.bmHeight * 2));
			GetObject(hObjectbmp, sizeof(BITMAP), &objectbmp);
			hdcObject = CreateCompatibleDC(NULL);
			SelectObject(hdcObject, hObjectbmp);
			StretchBlt(
				hdcObject, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2,
				hdcDefault, 0, 0, defaultbmp.bmWidth, defaultbmp.bmHeight,
				SRCCOPY
			);
			//マスク画像作成
			hMonobmp = CreateBitmap(defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, 1, 1, NULL);
			hdcMono = CreateCompatibleDC(NULL);
			SelectObject(hdcMono, hMonobmp);
			bkcolor = SetBkColor(hdcObject, RGB(0, 200, 200));
			BitBlt(hdcMono, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcObject, 0, 0, SRCCOPY);
			SetBkColor(hdcObject, bkcolor);
//			bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//			bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//			hObjectMaskbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
			hObjectMaskbmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
			hdcObjectMask = CreateCompatibleDC(NULL);
			SelectObject(hdcObjectMask, hObjectMaskbmp);
			BitBlt(hdcObjectMask, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcMono, 0, 0, NOTSRCCOPY);
			BitBlt(hdcObject, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcObjectMask, 0, 0, MERGEPAINT);
			DeleteDC(hdcMono);
			DeleteObject(hMonobmp);
			DeleteDC(hdcDefault);
			DeleteObject(hDefaultbmp);
			bk->GraphicGet(hdcBack, backbmp);
			bk->status->objectType = stg->aniType;
			bk->aniCount = 0;

			if (stg->girlOn && !fm.empty()){
				rnd = (int)(rand() * fm.size() / (1.0 + RAND_MAX));
				girlChaNum = fm[rnd]->BossNum[0];
				//主役キャラと一致した場合
				for (int k = 0;k < leadingCharaNum.size();k++){
					if (girlChaNum == leadingCharaNum[k]){
						if (k == 0) girlChaNum = 0;
						else if (k == 1) girlChaNum = 2;
						else if (k == 2) girlChaNum = 4;
						else if (k == 3) girlChaNum = 5;
					}
				}
			}
			if (DRAW_MODE == 0) main_Surface->ReleaseDC(hdcDirectX);
				
			//キャラの再配置
			for (int i = 0;i < chara.size();i++){
				if (chara[i]->status->party <= 0 && chara[i]->status->weaponType < 2){
					//他のキャラの取得情報も消去
					for (int j = 0;j < chara.size();j++){
						if (chara[j]->dsp && chara[j]->dsp->holdStatus == chara[i]->status) chara[j]->dsp->holdStatus = NULL;
						if (chara[j]->status->takeStatus == chara[i]->status) chara[j]->status->takeStatus = NULL;
						if (chara[j]->status->holdStatus == chara[i]->status) chara[j]->status->holdStatus = NULL;
						if (chara[j]->status->sufferStatus == chara[i]->status) chara[j]->status->sufferStatus = NULL;
						if (chara[j]->status->hitStatus == chara[i]->status) chara[j]->status->hitStatus = NULL;
						if (chara[j]->bsp){
							vector<Status*>::iterator it2 = chara[j]->bsp->holdStatus.begin();
							int k = 0;
							while (it2 != chara[j]->bsp->holdStatus.end()){
								if (chara[j]->bsp->holdStatus[k] == chara[i]->status){
					//				delete chara[j]->bsp->holdStatus[k];
									chara[j]->bsp->holdStatus.erase(it2);
								}else{
									++it2;                 // イテレータを１つ進める
									++k;
								}
							}
						}
					}
					for (int j = 0;j < coma.size();j++){
						if (coma[j]->targetChara == chara[i]) coma[j]->targetChara = NULL;
						if (coma[j]->weaponChara == chara[i]) coma[j]->weaponChara = NULL;
					}
				}
			}
			vector<Chara*>::iterator it1 = chara.begin();
			int i = 0;
			while (it1 != chara.end()){
				if (chara[i]->status->party <= 0 && 
				(chara[i]->status->weaponType < 2 || 
				(chara[i]->status->weaponType >= 2 && (!chara[i]->dsp->holdStatus || !chara[i]->status->holdStatus)))
				){
					if (chara[i]->status->weaponType == 1){
						//ＣＰＵ思考も削除
						vector<COMAction*>::iterator it2 = coma.begin();
						int j = 0;
						while (it2 != coma.end()){
							if (coma[j]->chara == chara[i]){
								delete coma[j];
								coma.erase(it2);
							}else{
								++it2;                 // イテレータを１つ進める
								++j;
							}
						}
					}
					delete chara[i];
					chara.erase(it1);
				}else{
					++it1;                 // イテレータを１つ進める
					++i;
				}
			}
			//バー情報受け渡し
			for (int i = 0;i < chara.size();i++){
				chara[i]->Recieve(cs[stg->colorType]->hdcColoredConsum, cs.back()->hdcColoredConsum, consumbmp, dm->hdcDamage, dm->hdcDamageMask, dm->damagebmp);
			}
			//ステージ武器再配置
			for (int i = 0;i < stg->WeaponType.size();i++){
				weapon.clear();
				if (stg->fieldType == 0){	//街タイプ
					if (stg->WeaponType[i] == 0){
						for (int j = 0;j < 3;j++){
							weapon.push_back(2);	//戸板
							weapon.push_back(6);	//大八車
						}
						for (int j = 0;j < 2;j++){
							weapon.push_back(11);	//石ころ
						}
						weapon.push_back(4);	//切り株
					}else if (stg->WeaponType[i] == 1){
						for (int j = 0;j < 3;j++){
							weapon.push_back(3);	//桶
							weapon.push_back(6);	//大八車
						}
						for (int j = 0;j < 2;j++){
							weapon.push_back(4);	//切り株
						}
						weapon.push_back(5);	//岩
					}else if (stg->WeaponType[i] == 2){
						for (int j = 0;j < 3;j++){
							weapon.push_back(2);	//戸板
							weapon.push_back(3);	//桶
						}
						for (int j = 0;j < 2;j++){
							weapon.push_back(5);	//岩
						}
						weapon.push_back(11);	//石ころ
					}
				}else if (stg->fieldType == 1){	//自然タイプ
					if (stg->WeaponType[i] == 0){
						for (int j = 0;j < 3;j++){
							weapon.push_back(4);	//切り株
							weapon.push_back(5);	//岩
						}
						for (int j = 0;j < 2;j++){
							weapon.push_back(6);	//大八車
						}
						weapon.push_back(3);	//桶
					}else if (stg->WeaponType[i] == 1){
						for (int j = 0;j < 3;j++){
							weapon.push_back(4);	//切り株
							weapon.push_back(11);	//石ころ
						}
						for (int j = 0;j < 2;j++){
							weapon.push_back(2);	//戸板
						}
						weapon.push_back(6);	//大八車
					}else if (stg->WeaponType[i] == 2){
						for (int j = 0;j < 3;j++){
							weapon.push_back(5);	//岩
							weapon.push_back(11);	//石ころ
						}
						for (int j = 0;j < 2;j++){
							weapon.push_back(3);	//桶
						}
						weapon.push_back(2);	//戸板
					}
				}
				rnd = (int)(rand() * weapon.size() / (1.0 + RAND_MAX));
				chara.push_back(new Weapon(
					hdcSurface,
					we->hdcCompleteWeapon,			//色加工された完成品武器画像のデバイス
					hdcWeaponMask,			//色加工された完成品武マスク器画像のデバイス
					hdcWeaponBlack,				//武器ブラック画像のデバイス
					we->weaponbmp,		//武器画像データ構造体
					15,  			//キャラの識別
					weapon[rnd],	 		//武器種類の識別
					0.0,					//キャラのx座標
					0.0,					//キャラのy座標
					0.0,					//キャラのz座標
					topographyZ,		//地形情報
					1				//キャラの向き 0:左、1:右
				));
				stg->WeaponPointReset(chara.back()->status, i);
				weapon.clear();
			}
			//キャラ情報初期化
			for (int i = 0;i < chara.size();i++){
				chara[i]->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
				if (chara[i]->status->party >= 1){
					stg->StandPointReset(chara[i]->status, 0);
				}
			}
			//ＣＰＵの思考情報初期化
			for (int i = 0;i < coma.size();i++){
				coma[i]->AreachangeReset(stg);
				coma[i]->stcha = ststcha[stg->colorType];
			}
		
			for (int i = 0;i < chara.size();i++){
				chara[i]->status->areachangeOn = false;
				if (chara[i]->status->player > 0) chara[i]->status->screenX = 304.0;
			}
		
		
			for (int i = 0;i < stg->ObjectGX.size();i++){
				chara.push_back(new Back(
					hdcSurface,
					hdcObject,
					hdcObjectMask,
					objectbmp,
					i + 8,  			//キャラの識別
					stg->ObjectGX[i],				//使用画像のｘ座標
					stg->ObjectGY[i],				//使用画像のｙ座標
					stg->ObjectGWidth[i],			//使用画像の幅
					stg->ObjectGHeight[i],			//使用画像の高さ
					stg->ObjectType[i],				//キャラのタイプ
					stg->ObjectSX[i],				//キャラのx座標
					stg->ObjectSY[i],				//キャラのy座標
					stg->ObjectSZ[i],				//キャラのz座標
					stg->ObjectSWidth[i],			//キャラの幅
					stg->ObjectSDepth[i],			//キャラの奥行き
					stg->ObjectSHeight[i]			//キャラの高さ
				));
				charX[i + 8] = stg->ObjectSX[i];
				charY[i + 8] = stg->ObjectSY[i];
			}
		
			//移動オブジェクト読み込み
			for (int i = 0;i < stg->moveObjectType.size();i++){
				chara.push_back(new Back(
					hdcSurface,
					hdcObject,
					hdcObjectMask,
					objectbmp,
					i + 10,  			//キャラの識別
					stg->moveObjectType[i],				//移動オブジェクト
					stg->moveObjectGraphic[i],				//使用画像
					stg->moveObjectX[i],				//キャラのx座標
					stg->moveObjectY[i],				//キャラのy座標
					stg->moveObjectZ[i],				//キャラのz座標
					stg->moveObjectWidth[i],				//キャラの幅
					stg->moveObjectDepth[i],				//キャラの奥行き
					stg->moveObjectHeight[i],				//キャラの高さ
					stg->moveObjectAttribute[i]				//キャラの属性
				));
				//時間調整
				if (!stg->time.empty()){
					for (int j = 0;j < stg->time[0];j++){
						//ステージ移動
						for (int k = 0;k < stg->objectMoveTime.size();k++){
							if (stg->objectMoveObject[k] == i){
								if (stg->objectMovePassage[k] == j){
									if (stg->objectMoveAction[k] == 0){		//オブジェクト移動
										chara.back()->status->moveX = (double)(stg->objectMove0[k]) / 100.0;
										chara.back()->status->moveY = (double)(stg->objectMove1[k]) / 100.0;
										chara.back()->status->moveZ = (double)(stg->objectMove2[k]) / 100.0;
									}else if (stg->objectMoveAction[k] == 1){		//グラフィック変更
										chara.back()->status->moveObjectGraphic = stg->objectMove0[k];
									}else if (stg->objectMoveAction[k] == 3){		//オブジェクトを初期位置に
										chara.back()->status->moveX = 0.0;
										chara.back()->status->moveY = 0.0;
										chara.back()->status->moveZ = 0.0;
										chara.back()->status->moveObjectGraphic = stg->moveObjectGraphic[i];
										chara.back()->status->x = stg->moveObjectX[i];
										chara.back()->status->y = stg->moveObjectY[i];
										chara.back()->status->z = stg->moveObjectZ[i];
										chara.back()->status->width = stg->moveObjectWidth[i];
										chara.back()->status->widthdefault = stg->moveObjectWidth[i];
										chara.back()->status->depth = stg->moveObjectDepth[i];
										chara.back()->status->height = stg->moveObjectHeight[i];
									}
								}
							}
						}
						chara.back()->Move();
					}
				}
				if (chara.back()->status->moveObjectGraphic >= 0){
					chara.back()->bodyPosx = stg->moveGraphicGX[chara.back()->status->moveObjectGraphic];
					chara.back()->bodyPosy = stg->moveGraphicGY[chara.back()->status->moveObjectGraphic];
					chara.back()->bodyWidth = stg->moveGraphicGWidth[chara.back()->status->moveObjectGraphic];
					chara.back()->bodyHeight = stg->moveGraphicGHeight[chara.back()->status->moveObjectGraphic];
					chara.back()->bodyGapx = stg->moveGraphicX[chara.back()->status->moveObjectGraphic];
					chara.back()->bodyGapy = stg->moveGraphicY[chara.back()->status->moveObjectGraphic];
					chara.back()->bodyGapz = stg->moveGraphicZ[chara.back()->status->moveObjectGraphic];
					chara.back()->defaultBodyPosx = chara.back()->bodyPosx;
				}
			}
			//画面上の表示位置を計算
			moveX.clear();
			mainXChara.clear();
			for (int i = 0;i < chara.size();i++){
				if (chara[i]->status->player > 0 && !chara[i]->status->loseOn) mainXChara.push_back(i);
				moveX.push_back(chara[i]->status->moveX);
			}
			
			systemTime = 3600;
			
			screencheck = 0;
			if (mainXChara.size() == 1){
				if ((chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] < 176.0 && backX <= 0.0 && moveX[mainXChara[0]] < 0.0)
				 || (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] > 430.0 && backX >= 640.0 - backbmp.bmWidth && moveX[mainXChara[0]] > 0.0)){
					if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] < 176.0 && chara[mainXChara[0]]->status->screenX > 176.0 && backX <= 0.0)
						gosa = chara[mainXChara[0]]->status->screenX - 176.0;
					else if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] > 430.0 && chara[mainXChara[0]]->status->screenX < 430.0 && backX > 640.0 - backbmp.bmWidth)
						gosa = chara[mainXChara[0]]->status->screenX - 430.0;
					else gosa = 0;
					for (int i = 0;i < moveX.size();i++){
						if (i != mainXChara[0]) moveX[i] -= moveX[mainXChara[0]] + gosa;
					}
					moveX[mainXChara[0]] -= moveX[mainXChara[0]] + gosa;
						screencheck = 3;
					//範囲外時の調整
					if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] < 176.0){
						for (int i = 0;i < moveX.size();i++){
							moveX[i] += 1.0;
						}
					}else if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] > 430.0){
						for (int i = 0;i < moveX.size();i++){
							moveX[i] -= 1.0;
						}
					}
				}
				//背景範囲外時の調整
				if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] - chara[mainXChara[0]]->status->x > 0.0){
					screencheck = 2;
					for (int i = 0;i < moveX.size();i++){
						moveX[i] = -(chara[mainXChara[0]]->status->screenX - chara[mainXChara[0]]->status->x);
					}
				}else if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] - chara[mainXChara[0]]->status->x < 640.0 - backbmp.bmWidth){
					screencheck = 1;
					for (int i = 0;i < moveX.size();i++){
						moveX[i] = 640.0 - backbmp.bmWidth - (chara[mainXChara[0]]->status->screenX - chara[mainXChara[0]]->status->x);
					}
				}
				chara[mainXChara[0]]->status->screenX += moveX[mainXChara[0]];
				backX = chara[mainXChara[0]]->status->screenX - chara[mainXChara[0]]->status->x;
				//表示誤差修正
				for (int i = 0;i < chara.size();i++){
					if (i != mainXChara[0]){
						chara[i]->status->screenX = chara[mainXChara[0]]->status->screenX + chara[i]->status->x - chara[mainXChara[0]]->status->x;
						if (chara[i]->status->screenX >= 0.0){
							if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) >= 0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) + 1;
							else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
						}else{
							if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) <= -0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) - 1;
							else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
						}
					}
				}
				if (backX >= 0.0){
					if (backX - (double)((int)(backX)) >= 0.5) backX = (int)(backX) + 1;
					else backX = (int)(backX);
				}else{
					if (backX - (double)((int)(backX)) <= -0.5) backX = (int)(backX) - 1;
					else backX = (int)(backX);
				}
			}else if (mainXChara.size() > 1){
				screenXAVE = 0.0;
				XAVE = 0.0;
				for(int i = 0;i < chara.size();i++){
					if (chara[i]->status->player > 0 && !chara[i]->status->loseOn){
						screenXAVE += chara[i]->status->screenX;
						XAVE += chara[i]->status->x;
					}
				}
				screenXAVE = screenXAVE / mainXChara.size();
				XAVE = XAVE / mainXChara.size();
				if ((304.0 - XAVE > 0.0) || (304.0 - XAVE < 640.0 - backbmp.bmWidth)){
					if (XAVE - 304.0 < 0.0){
						gosa = XAVE - 304.0;
					}else if (XAVE - 304.0 > 640.0 - backbmp.bmWidth){
						gosa = 640.0 - backbmp.bmWidth + XAVE - 304.0;
					}
					XAVE -= gosa;
				}
				backX = 304.0 - XAVE;
				for (int i = 0;i < chara.size();i++){
					chara[i]->status->screenX = 304.0 - XAVE + chara[i]->status->x;
				}
				//表示誤差修正
				for (int i = 0;i < chara.size();i++){
					if (chara[i]->status->screenX >= 0.0){
						if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) >= 0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) + 1;
						else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
					}else{
						if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) <= -0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) - 1;
						else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
					}
				}
				if (backX >= 0.0){
					if (backX - (double)((int)(backX)) >= 0.5) backX = (int)(backX) + 1;
					else backX = (int)(backX);
				}else{
					if (backX - (double)((int)(backX)) <= -0.5) backX = (int)(backX) - 1;
					else backX = (int)(backX);
				}
			}else if (mainXChara.size() == 0 && playerNum > 0){
				backX += 2.0;
				if (backX > 0.0) backX = 0.0;
				for (int i = 0;i < chara.size();i++){
					chara[i]->status->screenX = chara[i]->status->x + backX;
				}
				//表示誤差修正
				for (int i = 0;i < chara.size();i++){
					if (chara[i]->status->screenX >= 0.0){
						if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) >= 0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) + 1;
						else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
					}else{
						if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) <= -0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) - 1;
						else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
					}
				}
				if (backX >= 0.0){
					if (backX - (double)((int)(backX)) >= 0.5) backX = (int)(backX) + 1;
					else backX = (int)(backX);
				}else{
					if (backX - (double)((int)(backX)) <= -0.5) backX = (int)(backX) - 1;
					else backX = (int)(backX);
				}
			}
			bk->status->screenX = backX;
			for (int i = 0;i < inpc.size();i++){
				inpc[i]->x = 0;
				inpc[i]->xPush = 0;
				inpc[i]->xPull = 0;
				inpc[i]->y = 0;
				inpc[i]->yPush = 0;
				inpc[i]->yPull = 0;
				inpc[i]->select = 0;
				inpc[i]->selectPush = 0;
				inpc[i]->selectPull = 0;
				inpc[i]->start = 0;
				inpc[i]->startPush = 0;
				inpc[i]->startPull = 0;
				inpc[i]->kick = 0;
				inpc[i]->kickPush = 0;
				inpc[i]->kickPull = 0;
				inpc[i]->punch = 0;
				inpc[i]->punchPush = 0;
				inpc[i]->punchPull = 0;
			}
			//ボスＢＧＭ読み込み
			for (int i = 0;i < fm.size();i++){
				if (fm[i]->countryNum == countryNum && fm[i]->areaNum == areaNum){
					if (bgms[1]){
						delete bgms[1];
						bgms[1] = NULL;
					}
					sprintf(fileChar, "Bgms/Boss%d.wav", fm[i]->BGMNum);
					sprintf(fileIntroChar, "Bgms/Boss%d.txt", fm[i]->BGMNum);
					bgms[1] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				}
			}
			Move();
			bgms[0]->stop();
			if (bgms[0]) delete bgms[0];
			bgms[0] = NULL;
			sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
			sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			if (bgms[1]) bgms[1]->resetstop();
			//３Ｄサウンドリスナー配置
			listenerX = 320.0;
			listenerY = (406.0 - (double)(stg->topographyDepth - 1) * 4.0 / 2.0) ;
			listenerZ = 0.0;
			pDSListener->SetPosition(listenerX / 40.0, listenerZ / 40.0, -listenerY / 40.0, DS3D_IMMEDIATE);	// 位置(0,0,0)
			pDSListener->SetVelocity(0, 0, 0, DS3D_IMMEDIATE);	// 速度(0,0,0)
		}
	}
	
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	StretchBlt(
		hdcSurface, 0, 80, mapbmp.bmWidth * 2, mapbmp.bmHeight * 2,
		hdcMap, 0, 0, mapbmp.bmWidth * 2, mapbmp.bmHeight * 2,
		SRCCOPY
	);

	if (Menu != 2){
		playerMapX = MapX[countryNumTemp];playerMapY = MapY[countryNumTemp];
		for (int i = 0;i < fm.size();i++){
			enemyMapX[i] = MapX[fm[i]->countryNum];enemyMapY[i] = MapY[fm[i]->countryNum];
		}
		
		//重複処理
		for (int i = 0;i < fm.size();i++){
			enemyGapMapX[i] = 0;
		}
		alreadyPoint.clear();	//既定位置
		alreadyPoint.push_back(countryNumTemp);
		for (int i = 0;i < fm.size();i++){
			int duplicateCount = 0;
			for (int j = 0;j < alreadyPoint.size();j++){
				if (fm[i]->countryNum == alreadyPoint[j]){
					if (duplicateCount == 0){
						enemyGapMapX[i] = -16 * 2;
					}else if (duplicateCount == 1){
						enemyGapMapX[i] = 16 * 2;
					}else if (duplicateCount == 2){
						enemyGapMapX[i] = -24 * 2;
					}else if (duplicateCount == 3){
						enemyGapMapX[i] = 24 * 2;
					}
					duplicateCount++;
				}
			}
			alreadyPoint.push_back(fm[i]->countryNum);
		}
	
		//マップ移動処理
		if (playerMapX != movePlayerMapX){
			if (fabs(playerMapX - movePlayerMapX) + fabs(playerMapY - movePlayerMapY) != 0) movePlayerMapX += (playerMapX - movePlayerMapX) * 2.0 / (fabs(playerMapX - movePlayerMapX) + fabs(playerMapY - movePlayerMapY));
			if (playerMapX - movePlayerMapX > -1.0 && playerMapX - movePlayerMapX < 1.0) movePlayerMapX = playerMapX;
		}
		if (playerMapY != movePlayerMapY){
			if (fabs(playerMapX - movePlayerMapX) + fabs(playerMapY - movePlayerMapY) != 0) movePlayerMapY += (playerMapY - movePlayerMapY) * 2.0 / (fabs(playerMapX - movePlayerMapX) + fabs(playerMapY - movePlayerMapY));
			if (playerMapY - movePlayerMapY > -1.0 && playerMapY - movePlayerMapY < 1.0) movePlayerMapY = playerMapY;
		}
		for (int i = 0;i < fm.size();i++){
			if (enemyMapX[i] + enemyGapMapX[i] != moveEnemyMapX[i]){
				if (fabs(enemyMapX[i] + enemyGapMapX[i] - moveEnemyMapX[i]) + fabs(enemyMapY[i] - moveEnemyMapY[i]) != 0) moveEnemyMapX[i] += (enemyMapX[i] + enemyGapMapX[i] - moveEnemyMapX[i]) * 2.0 / (fabs(enemyMapX[i] + enemyGapMapX[i] - moveEnemyMapX[i]) + fabs(enemyMapY[i] - moveEnemyMapY[i]));
				if (enemyMapX[i] + enemyGapMapX[i] - moveEnemyMapX[i] > -1.0 && enemyMapX[i] + enemyGapMapX[i] - moveEnemyMapX[i] < 1.0) moveEnemyMapX[i] = enemyMapX[i] + enemyGapMapX[i];
			}
			if (enemyMapY[i] != moveEnemyMapY[i]){
				if (fabs(enemyMapX[i] + enemyGapMapX[i] - moveEnemyMapX[i]) + fabs(enemyMapY[i] - moveEnemyMapY[i]) != 0) moveEnemyMapY[i] += (enemyMapY[i] - moveEnemyMapY[i]) * 2.0 / (fabs(enemyMapX[i] + enemyGapMapX[i] - moveEnemyMapX[i]) + fabs(enemyMapY[i] - moveEnemyMapY[i]));
				if (enemyMapY[i] - moveEnemyMapY[i] > -1.0 && enemyMapY[i] - moveEnemyMapY[i] < 1.0) moveEnemyMapY[i] = enemyMapY[i];
			}
		}
		
		//マップのカーソル
		if (specialEfficacy[0] == 2){
			if (cursorCount >= 16){
				str = "＞";
				stcha[0]->Draw(hdcSurface, str, MapCursorX[countryNumTemp], playerMapY + 32);
			}
		}
		
		//位置表示
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->player == 1){
				chara[i]->PaletteChange();
				if (playerMapX == movePlayerMapX && playerMapY == movePlayerMapY){	//静止中
					if ((mapcharaCount >= 0 && mapcharaCount < 8) || (mapcharaCount >= 16 && mapcharaCount < 24)){
						if (playerMapX > 152 * 2){	//左向き描画
							BitBlt(hdcSurface, playerMapX, playerMapY + 8 * 2, 14 * 2, 8 * 2, chara[i]->hdcBodyMask, 54 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, playerMapX, playerMapY + 8 * 2, 14 * 2, 8 * 2, chara[i]->hdcColoredBody, 54 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, playerMapX + 10 * 2, playerMapY, 6 * 2, 8 * 2, chara[i]->hdcBodyMask, 49 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, playerMapX + 10 * 2, playerMapY, 6 * 2, 8 * 2, chara[i]->hdcColoredBody, 49 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, playerMapX, playerMapY, 10 * 2, 8 * 2, chara[i]->hdcFaceMask, 64 * 2, chara[i]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcSurface, playerMapX, playerMapY, 10 * 2, 8 * 2, chara[i]->hdcColoredFace, 64 * 2, chara[i]->status->face * 2 * 8, SRCAND);
						}else{					//右向き描画
							BitBlt(hdcSurface, playerMapX + 2 * 2, playerMapY + 8 * 2, 14 * 2, 8 * 2, chara[i]->hdcBodyMask, bodybmp.bmWidth - 68 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, playerMapX + 2 * 2, playerMapY + 8 * 2, 14 * 2, 8 * 2, chara[i]->hdcColoredBody, bodybmp.bmWidth - 68 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, playerMapX, playerMapY, 6 * 2, 8 * 2, chara[i]->hdcBodyMask, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, playerMapX, playerMapY, 6 * 2, 8 * 2, chara[i]->hdcColoredBody, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, playerMapX + 6 * 2, playerMapY, 10 * 2, 8 * 2, chara[i]->hdcFaceMask, facebmp.bmWidth * 4 - 74 * 2, chara[i]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcSurface, playerMapX + 6 * 2, playerMapY, 10 * 2, 8 * 2, chara[i]->hdcColoredFace, facebmp.bmWidth * 4 - 74 * 2, chara[i]->status->face * 2 * 8, SRCAND);
						}
					}else if (mapcharaCount >= 8 && mapcharaCount < 16){
						if (playerMapX > 152 * 2){	//左向き描画
							BitBlt(hdcSurface, playerMapX, playerMapY + 9 * 2, 15 * 2, 8 * 2, chara[i]->hdcBodyMask, 68 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, playerMapX, playerMapY + 9 * 2, 15 * 2, 8 * 2, chara[i]->hdcColoredBody, 68 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, playerMapX + 10 * 2, playerMapY + 1 * 2, 6 * 2, 8 * 2, chara[i]->hdcBodyMask, 49 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, playerMapX + 10 * 2, playerMapY + 1 * 2, 6 * 2, 8 * 2, chara[i]->hdcColoredBody, 49 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, playerMapX, playerMapY + 1 * 2, 10 * 2, 8 * 2, chara[i]->hdcFaceMask, 64 * 2, chara[i]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcSurface, playerMapX, playerMapY + 1 * 2, 10 * 2, 8 * 2, chara[i]->hdcColoredFace, 64 * 2, chara[i]->status->face * 2 * 8, SRCAND);
						}else{					//右向き描画
							BitBlt(hdcSurface, playerMapX + 1 * 2, playerMapY + 9 * 2, 15 * 2, 8 * 2, chara[i]->hdcBodyMask, bodybmp.bmWidth - 83 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, playerMapX + 1 * 2, playerMapY + 9 * 2, 15 * 2, 8 * 2, chara[i]->hdcColoredBody, bodybmp.bmWidth - 83 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, playerMapX, playerMapY + 1 * 2, 6 * 2, 8 * 2, chara[i]->hdcBodyMask, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, playerMapX, playerMapY + 1 * 2, 6 * 2, 8 * 2, chara[i]->hdcColoredBody, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, playerMapX + 6 * 2, playerMapY + 1 * 2, 10 * 2, 8 * 2, chara[i]->hdcFaceMask, facebmp.bmWidth * 4 - 74 * 2, chara[i]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcSurface, playerMapX + 6 * 2, playerMapY + 1 * 2, 10 * 2, 8 * 2, chara[i]->hdcColoredFace, facebmp.bmWidth * 4 - 74 * 2, chara[i]->status->face * 2 * 8, SRCAND);
						}
					}else if (mapcharaCount >= 24 && mapcharaCount < 32){
						if (playerMapX > 152 * 2){	//左向き描画
							BitBlt(hdcSurface, playerMapX + 1 * 2, playerMapY + 9 * 2, 13 * 2, 8 * 2, chara[i]->hdcBodyMask, 83 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, playerMapX + 1 * 2, playerMapY + 9 * 2, 13 * 2, 8 * 2, chara[i]->hdcColoredBody, 83 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, playerMapX + 10 * 2, playerMapY + 1 * 2, 6 * 2, 8 * 2, chara[i]->hdcBodyMask, 49 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, playerMapX + 10 * 2, playerMapY + 1 * 2, 6 * 2, 8 * 2, chara[i]->hdcColoredBody, 49 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, playerMapX, playerMapY + 1 * 2, 10 * 2, 8 * 2, chara[i]->hdcFaceMask, 64 * 2, chara[i]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcSurface, playerMapX, playerMapY + 1 * 2, 10 * 2, 8 * 2, chara[i]->hdcColoredFace, 64 * 2, chara[i]->status->face * 2 * 8, SRCAND);
						}else{					//右向き描画
							BitBlt(hdcSurface, playerMapX + 2 * 2, playerMapY + 9 * 2, 13 * 2, 8 * 2, chara[i]->hdcBodyMask, bodybmp.bmWidth - 96 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, playerMapX + 2 * 2, playerMapY + 9 * 2, 13 * 2, 8 * 2, chara[i]->hdcColoredBody, bodybmp.bmWidth - 96 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, playerMapX, playerMapY + 1 * 2, 6 * 2, 8 * 2, chara[i]->hdcBodyMask, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, playerMapX, playerMapY + 1 * 2, 6 * 2, 8 * 2, chara[i]->hdcColoredBody, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, playerMapX + 6 * 2, playerMapY + 1 * 2, 10 * 2, 8 * 2, chara[i]->hdcFaceMask, facebmp.bmWidth * 4 - 74 * 2, chara[i]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcSurface, playerMapX + 6 * 2, playerMapY + 1 * 2, 10 * 2, 8 * 2, chara[i]->hdcColoredFace, facebmp.bmWidth * 4 - 74 * 2, chara[i]->status->face * 2 * 8, SRCAND);
						}
					}
				}else{		//移動中
					if ((mapcharaCount >= 0 && mapcharaCount < 4) || (mapcharaCount >= 8 && mapcharaCount < 12) || (mapcharaCount >= 16 && mapcharaCount < 20) || (mapcharaCount >= 24 && mapcharaCount < 28)){
						if (movePlayerMapX > playerMapX){	//左向き描画
							BitBlt(hdcSurface, movePlayerMapX, movePlayerMapY + 8 * 2, 14 * 2, 8 * 2, chara[i]->hdcBodyMask, 54 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX, movePlayerMapY + 8 * 2, 14 * 2, 8 * 2, chara[i]->hdcColoredBody, 54 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, movePlayerMapX + 10 * 2, movePlayerMapY, 6 * 2, 8 * 2, chara[i]->hdcBodyMask, 49 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX + 10 * 2, movePlayerMapY, 6 * 2, 8 * 2, chara[i]->hdcColoredBody, 49 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, movePlayerMapX, movePlayerMapY, 10 * 2, 8 * 2, chara[i]->hdcFaceMask, 64 * 2, chara[i]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX, movePlayerMapY, 10 * 2, 8 * 2, chara[i]->hdcColoredFace, 64 * 2, chara[i]->status->face * 2 * 8, SRCAND);
						}else{					//右向き描画
							BitBlt(hdcSurface, movePlayerMapX + 2 * 2, movePlayerMapY + 8 * 2, 14 * 2, 8 * 2, chara[i]->hdcBodyMask, bodybmp.bmWidth - 68 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX + 2 * 2, movePlayerMapY + 8 * 2, 14 * 2, 8 * 2, chara[i]->hdcColoredBody, bodybmp.bmWidth - 68 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, movePlayerMapX, movePlayerMapY, 6 * 2, 8 * 2, chara[i]->hdcBodyMask, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX, movePlayerMapY, 6 * 2, 8 * 2, chara[i]->hdcColoredBody, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, movePlayerMapX + 6 * 2, movePlayerMapY, 10 * 2, 8 * 2, chara[i]->hdcFaceMask, facebmp.bmWidth * 4 - 74 * 2, chara[i]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX + 6 * 2, movePlayerMapY, 10 * 2, 8 * 2, chara[i]->hdcColoredFace, facebmp.bmWidth * 4 - 74 * 2, chara[i]->status->face * 2 * 8, SRCAND);
						}
					}else if ((mapcharaCount >= 4 && mapcharaCount < 8) || (mapcharaCount >= 20 && mapcharaCount < 24)){
						if (movePlayerMapX > playerMapX){	//左向き描画
							BitBlt(hdcSurface, movePlayerMapX, movePlayerMapY + 9 * 2, 15 * 2, 8 * 2, chara[i]->hdcBodyMask, 68 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX, movePlayerMapY + 9 * 2, 15 * 2, 8 * 2, chara[i]->hdcColoredBody, 68 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, movePlayerMapX + 10 * 2, movePlayerMapY + 1 * 2, 6 * 2, 8 * 2, chara[i]->hdcBodyMask, 49 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX + 10 * 2, movePlayerMapY + 1 * 2, 6 * 2, 8 * 2, chara[i]->hdcColoredBody, 49 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, movePlayerMapX, movePlayerMapY + 1 * 2, 10 * 2, 8 * 2, chara[i]->hdcFaceMask, 64 * 2, chara[i]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX, movePlayerMapY + 1 * 2, 10 * 2, 8 * 2, chara[i]->hdcColoredFace, 64 * 2, chara[i]->status->face * 2 * 8, SRCAND);
						}else{					//右向き描画
							BitBlt(hdcSurface, movePlayerMapX + 1 * 2, movePlayerMapY + 9 * 2, 15 * 2, 8 * 2, chara[i]->hdcBodyMask, bodybmp.bmWidth - 83 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX + 1 * 2, movePlayerMapY + 9 * 2, 15 * 2, 8 * 2, chara[i]->hdcColoredBody, bodybmp.bmWidth - 83 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, movePlayerMapX, movePlayerMapY + 1 * 2, 6 * 2, 8 * 2, chara[i]->hdcBodyMask, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX, movePlayerMapY + 1 * 2, 6 * 2, 8 * 2, chara[i]->hdcColoredBody, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, movePlayerMapX + 6 * 2, movePlayerMapY + 1 * 2, 10 * 2, 8 * 2, chara[i]->hdcFaceMask, facebmp.bmWidth * 4 - 74 * 2, chara[i]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX + 6 * 2, movePlayerMapY + 1 * 2, 10 * 2, 8 * 2, chara[i]->hdcColoredFace, facebmp.bmWidth * 4 - 74 * 2, chara[i]->status->face * 2 * 8, SRCAND);
						}
					}else if ((mapcharaCount >= 12 && mapcharaCount < 16) || (mapcharaCount >= 28 && mapcharaCount < 32)){
						if (movePlayerMapX > playerMapX){	//左向き描画
							BitBlt(hdcSurface, movePlayerMapX + 1 * 2, movePlayerMapY + 9 * 2, 13 * 2, 8 * 2, chara[i]->hdcBodyMask, 83 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX + 1 * 2, movePlayerMapY + 9 * 2, 13 * 2, 8 * 2, chara[i]->hdcColoredBody, 83 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, movePlayerMapX + 10 * 2, movePlayerMapY + 1 * 2, 6 * 2, 8 * 2, chara[i]->hdcBodyMask, 49 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX + 10 * 2, movePlayerMapY + 1 * 2, 6 * 2, 8 * 2, chara[i]->hdcColoredBody, 49 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, movePlayerMapX, movePlayerMapY + 1 * 2, 10 * 2, 8 * 2, chara[i]->hdcFaceMask, 64 * 2, chara[i]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX, movePlayerMapY + 1 * 2, 10 * 2, 8 * 2, chara[i]->hdcColoredFace, 64 * 2, chara[i]->status->face * 2 * 8, SRCAND);
						}else{					//右向き描画
							BitBlt(hdcSurface, movePlayerMapX + 2 * 2, movePlayerMapY + 9 * 2, 13 * 2, 8 * 2, chara[i]->hdcBodyMask, bodybmp.bmWidth - 96 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX + 2 * 2, movePlayerMapY + 9 * 2, 13 * 2, 8 * 2, chara[i]->hdcColoredBody, bodybmp.bmWidth - 96 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, movePlayerMapX, movePlayerMapY + 1 * 2, 6 * 2, 8 * 2, chara[i]->hdcBodyMask, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX, movePlayerMapY + 1 * 2, 6 * 2, 8 * 2, chara[i]->hdcColoredBody, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCAND);
							BitBlt(hdcSurface, movePlayerMapX + 6 * 2, movePlayerMapY + 1 * 2, 10 * 2, 8 * 2, chara[i]->hdcFaceMask, facebmp.bmWidth * 4 - 74 * 2, chara[i]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcSurface, movePlayerMapX + 6 * 2, movePlayerMapY + 1 * 2, 10 * 2, 8 * 2, chara[i]->hdcColoredFace, facebmp.bmWidth * 4 - 74 * 2, chara[i]->status->face * 2 * 8, SRCAND);
						}
					}
				}
			}
		}
		for (int i = 0;i < fm.size();i++){
			int chaNum = fm[i]->BossNum[0];
			//主役キャラと一致した場合
			for (int k = 0;k < leadingCharaNum.size();k++){
				if (chaNum == leadingCharaNum[k]){
					if (k == 0) chaNum = 0;
					else if (k == 1) chaNum = 2;
					else if (k == 2) chaNum = 4;
					else if (k == 3) chaNum = 5;
				}
			}
			GetDIBColorTable(hdcBody, 0, 256, rgb);
			rgb[clothesPalette].rgbRed = ClothesColor[CharaData[chaNum][7]][0];
			rgb[clothesPalette].rgbGreen = ClothesColor[CharaData[chaNum][7]][1];
			rgb[clothesPalette].rgbBlue = ClothesColor[CharaData[chaNum][7]][2];
			rgb[skinPalette].rgbRed = SkinColor[0][0];
			rgb[skinPalette].rgbGreen = SkinColor[0][1];
			rgb[skinPalette].rgbBlue = SkinColor[0][2];
			rgb[linePalette].rgbRed = LineColor[0][0];
			rgb[linePalette].rgbGreen = LineColor[0][1];
			rgb[linePalette].rgbBlue = LineColor[0][2];
			rgb[eyePalette].rgbRed = EyeColor[0][0];
			rgb[eyePalette].rgbGreen = EyeColor[0][1];
			rgb[eyePalette].rgbBlue = EyeColor[0][2];
			SetDIBColorTable(hdcBody, 0, 256, rgb);
			if (enemyMapX[i] + enemyGapMapX[i] == moveEnemyMapX[i] && enemyMapY[i] == moveEnemyMapY[i]){
				if ((mapcharaCount >= 0 && mapcharaCount < 8) || (mapcharaCount >= 16 && mapcharaCount < 24)){
					if ((fm[i]->MovePattern == 0 && enemyMapX[i] + enemyGapMapX[i] > playerMapX) || 
					(fm[i]->MovePattern == 1 && enemyMapX[i] + enemyGapMapX[i] < playerMapX) || 
					(fm[i]->MovePattern == 2 && mapRnd[i] == 0)){	//左向き描画
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i], enemyMapY[i] + 8 * 2, 14 * 2, 8 * 2, hdcBodyMask, 54 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i], enemyMapY[i] + 8 * 2, 14 * 2, 8 * 2, hdcBody, 54 * 2, 317 * 2, SRCAND);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i], enemyMapY[i], 16 * 2, 8 * 2, hdcBodyMask, 39 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i], enemyMapY[i], 16 * 2, 8 * 2, hdcBody, 39 * 2, 317 * 2, SRCAND);
					}else{					//右向き描画
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i] + 2 * 2, enemyMapY[i] + 8 * 2, 14 * 2, 8 * 2, hdcBodyMask, bodybmp.bmWidth - 68 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i] + 2 * 2, enemyMapY[i] + 8 * 2, 14 * 2, 8 * 2, hdcBody, bodybmp.bmWidth - 68 * 2, 317 * 2, SRCAND);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i], enemyMapY[i], 16 * 2, 8 * 2, hdcBodyMask, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i], enemyMapY[i], 16 * 2, 8 * 2, hdcBody, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCAND);
					}
				}else if (mapcharaCount >= 8 && mapcharaCount < 16){
					if ((fm[i]->MovePattern == 0 && enemyMapX[i] + enemyGapMapX[i] > playerMapX) || 
					(fm[i]->MovePattern == 1 && enemyMapX[i] + enemyGapMapX[i] < playerMapX) || 
					(fm[i]->MovePattern == 2 && mapRnd[i] == 0)){	//左向き描画
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i], enemyMapY[i] + 9 * 2, 15 * 2, 8 * 2, hdcBodyMask, 68 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i], enemyMapY[i] + 9 * 2, 15 * 2, 8 * 2, hdcBody, 68 * 2, 317 * 2, SRCAND);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i], enemyMapY[i] + 1 * 2, 16 * 2, 8 * 2, hdcBodyMask, 39 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i], enemyMapY[i] + 1 * 2, 16 * 2, 8 * 2, hdcBody, 39 * 2, 317 * 2, SRCAND);
					}else{					//右向き描画
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i] + 1 * 2, enemyMapY[i] + 9 * 2, 15 * 2, 8 * 2, hdcBodyMask, bodybmp.bmWidth - 83 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i] + 1 * 2, enemyMapY[i] + 9 * 2, 15 * 2, 8 * 2, hdcBody, bodybmp.bmWidth - 83 * 2, 317 * 2, SRCAND);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i], enemyMapY[i] + 1 * 2, 16 * 2, 8 * 2, hdcBodyMask, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i], enemyMapY[i] + 1 * 2, 16 * 2, 8 * 2, hdcBody, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCAND);
					}
				}else if (mapcharaCount >= 24 && mapcharaCount < 32){
					if ((fm[i]->MovePattern == 0 && enemyMapX[i] + enemyGapMapX[i] > playerMapX) || 
					(fm[i]->MovePattern == 1 && enemyMapX[i] + enemyGapMapX[i] < playerMapX) || 
					(fm[i]->MovePattern == 2 && mapRnd[i] == 0)){	//左向き描画
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i] + 1 * 2, enemyMapY[i] + 9 * 2, 13 * 2, 8 * 2, hdcBodyMask, 83 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i] + 1 * 2, enemyMapY[i] + 9 * 2, 13 * 2, 8 * 2, hdcBody, 83 * 2, 317 * 2, SRCAND);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i], enemyMapY[i] + 1 * 2, 16 * 2, 8 * 2, hdcBodyMask, 39 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i], enemyMapY[i] + 1 * 2, 16 * 2, 8 * 2, hdcBody, 39 * 2, 317 * 2, SRCAND);
					}else{					//右向き描画
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i] + 2 * 2, enemyMapY[i] + 9 * 2, 13 * 2, 8 * 2, hdcBodyMask, bodybmp.bmWidth - 96 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i] + 2 * 2, enemyMapY[i] + 9 * 2, 13 * 2, 8 * 2, hdcBody, bodybmp.bmWidth - 96 * 2, 317 * 2, SRCAND);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i], enemyMapY[i] + 1 * 2, 16 * 2, 8 * 2, hdcBodyMask, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, enemyMapX[i] + enemyGapMapX[i], enemyMapY[i] + 1 * 2, 16 * 2, 8 * 2, hdcBody, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCAND);
					}
				}
			}else{
				if (enemyMapX[i] + enemyGapMapX[i] < moveEnemyMapX[i]) mapRnd[i] = 0;	//左向き
				else if (enemyMapX[i] + enemyGapMapX[i] > moveEnemyMapX[i]) mapRnd[i] = 1;	//右向き
				if ((mapcharaCount >= 0 && mapcharaCount < 4) || (mapcharaCount >= 8 && mapcharaCount < 12) || (mapcharaCount >= 16 && mapcharaCount < 20) || (mapcharaCount >= 24 && mapcharaCount < 28)){
					if (enemyMapX[i] + enemyGapMapX[i] <= moveEnemyMapX[i]){	//左向き描画
						BitBlt(hdcSurface, moveEnemyMapX[i], moveEnemyMapY[i] + 8 * 2, 14 * 2, 8 * 2, hdcBodyMask, 54 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, moveEnemyMapX[i], moveEnemyMapY[i] + 8 * 2, 14 * 2, 8 * 2, hdcBody, 54 * 2, 317 * 2, SRCAND);
						BitBlt(hdcSurface, moveEnemyMapX[i], moveEnemyMapY[i], 16 * 2, 8 * 2, hdcBodyMask, 39 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, moveEnemyMapX[i], moveEnemyMapY[i], 16 * 2, 8 * 2, hdcBody, 39 * 2, 317 * 2, SRCAND);
					}else{					//右向き描画
						BitBlt(hdcSurface, moveEnemyMapX[i] + 2 * 2, moveEnemyMapY[i] + 8 * 2, 14 * 2, 8 * 2, hdcBodyMask, bodybmp.bmWidth - 68 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, moveEnemyMapX[i] + 2 * 2, moveEnemyMapY[i] + 8 * 2, 14 * 2, 8 * 2, hdcBody, bodybmp.bmWidth - 68 * 2, 317 * 2, SRCAND);
						BitBlt(hdcSurface, moveEnemyMapX[i], moveEnemyMapY[i], 16 * 2, 8 * 2, hdcBodyMask, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, moveEnemyMapX[i], moveEnemyMapY[i], 16 * 2, 8 * 2, hdcBody, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCAND);
					}
				}else if ((mapcharaCount >= 4 && mapcharaCount < 8) || (mapcharaCount >= 20 && mapcharaCount < 24)){
					if (enemyMapX[i] + enemyGapMapX[i] <= moveEnemyMapX[i]){	//左向き描画
						BitBlt(hdcSurface, moveEnemyMapX[i], moveEnemyMapY[i] + 9 * 2, 15 * 2, 8 * 2, hdcBodyMask, 68 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, moveEnemyMapX[i], moveEnemyMapY[i] + 9 * 2, 15 * 2, 8 * 2, hdcBody, 68 * 2, 317 * 2, SRCAND);
						BitBlt(hdcSurface, moveEnemyMapX[i], moveEnemyMapY[i] + 1 * 2, 16 * 2, 8 * 2, hdcBodyMask, 39 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, moveEnemyMapX[i], moveEnemyMapY[i] + 1 * 2, 16 * 2, 8 * 2, hdcBody, 39 * 2, 317 * 2, SRCAND);
					}else{					//右向き描画
						BitBlt(hdcSurface, moveEnemyMapX[i] + 1 * 2, moveEnemyMapY[i] + 9 * 2, 15 * 2, 8 * 2, hdcBodyMask, bodybmp.bmWidth - 83 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, moveEnemyMapX[i] + 1 * 2, moveEnemyMapY[i] + 9 * 2, 15 * 2, 8 * 2, hdcBody, bodybmp.bmWidth - 83 * 2, 317 * 2, SRCAND);
						BitBlt(hdcSurface, moveEnemyMapX[i], moveEnemyMapY[i] + 1 * 2, 16 * 2, 8 * 2, hdcBodyMask, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, moveEnemyMapX[i], moveEnemyMapY[i] + 1 * 2, 16 * 2, 8 * 2, hdcBody, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCAND);
					}
				}else if ((mapcharaCount >= 12 && mapcharaCount < 16) || (mapcharaCount >= 28 && mapcharaCount < 32)){
					if (enemyMapX[i] + enemyGapMapX[i] <= moveEnemyMapX[i]){	//左向き描画
						BitBlt(hdcSurface, moveEnemyMapX[i] + 1 * 2, moveEnemyMapY[i] + 9 * 2, 13 * 2, 8 * 2, hdcBodyMask, 83 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, moveEnemyMapX[i] + 1 * 2, moveEnemyMapY[i] + 9 * 2, 13 * 2, 8 * 2, hdcBody, 83 * 2, 317 * 2, SRCAND);
						BitBlt(hdcSurface, moveEnemyMapX[i], moveEnemyMapY[i] + 1 * 2, 16 * 2, 8 * 2, hdcBodyMask, 39 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, moveEnemyMapX[i], moveEnemyMapY[i] + 1 * 2, 16 * 2, 8 * 2, hdcBody, 39 * 2, 317 * 2, SRCAND);
					}else{					//右向き描画
						BitBlt(hdcSurface, moveEnemyMapX[i] + 2 * 2, moveEnemyMapY[i] + 9 * 2, 13 * 2, 8 * 2, hdcBodyMask, bodybmp.bmWidth - 96 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, moveEnemyMapX[i] + 2 * 2, moveEnemyMapY[i] + 9 * 2, 13 * 2, 8 * 2, hdcBody, bodybmp.bmWidth - 96 * 2, 317 * 2, SRCAND);
						BitBlt(hdcSurface, moveEnemyMapX[i], moveEnemyMapY[i] + 1 * 2, 16 * 2, 8 * 2, hdcBodyMask, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCPAINT);
						BitBlt(hdcSurface, moveEnemyMapX[i], moveEnemyMapY[i] + 1 * 2, 16 * 2, 8 * 2, hdcBody, bodybmp.bmWidth - 55 * 2, 317 * 2, SRCAND);
					}
				}
			}
		}
	}
//						BitBlt(hdcSurface, 0, 0, 200, 200, hdcMapFam, mapfambmp.bmWidth - 17 * 2, 0, SRCCOPY);
	
	for (int i = 0;i < fm.size();i++){
		if (fm[i]->countryNum != countryNum || fm[i]->countryNum != countryNumTemp || fm[i]->areaNum != areaNum){
			//移動カウント
			fm[i]->Count();
			if (fm[i]->moveOn){
				int beforeCountryNum = fm[i]->countryNum;
				int beforeAreaNum = fm[i]->areaNum;
				MapNumX.clear();
				MapNumY.clear();
				MapNumXY.clear();
				int target;
				if (fm[i]->MovePattern == 0){		//追撃
					
					rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
					if (rnd == 0){
						//ｙ軸方向取得
						if (MapY[countryNumTemp] > MapY[fm[i]->countryNum]){
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] > MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}else if (MapY[countryNumTemp] < MapY[fm[i]->countryNum]){
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] < MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}
						//ｘ軸方向取得
						if (MapX[countryNumTemp] > MapX[fm[i]->countryNum]){
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] > MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}else if (MapX[countryNumTemp] < MapX[fm[i]->countryNum]){
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] < MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}
						//ｘｙ軸方向取得
						if (MapX[countryNumTemp] > MapX[fm[i]->countryNum]){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] > MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}else if (MapX[countryNumTemp] < MapX[fm[i]->countryNum]){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] < MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}
					}else{
						//負軸方向取得
						if (MapY[countryNumTemp] - MapY[fm[i]->countryNum] != 0 && MapX[countryNumTemp] - MapX[fm[i]->countryNum] != 0){
							if (MapY[countryNumTemp] - MapY[fm[i]->countryNum] > -(MapX[countryNumTemp] - MapX[fm[i]->countryNum])){
								for (int j = 0;j < MapY.size();j++){
									if (MapY[j] - MapY[fm[i]->countryNum] != 0 && MapX[j] - MapX[fm[i]->countryNum] != 0 && 
									MapY[j] - MapY[fm[i]->countryNum] > -(MapX[j] - MapX[fm[i]->countryNum])) MapNumY.push_back(j);
								}
							}else if (MapY[countryNumTemp] - MapY[fm[i]->countryNum] <= -(MapX[countryNumTemp] - MapX[fm[i]->countryNum])){
								for (int j = 0;j < MapY.size();j++){
									if (MapY[j] - MapY[fm[i]->countryNum] != 0 && MapX[j] - MapX[fm[i]->countryNum] != 0 && 
									MapY[j] - MapY[fm[i]->countryNum] <= -(MapX[j] - MapX[fm[i]->countryNum])) MapNumY.push_back(j);
								}
							}
						}
						//正軸方向取得
						if (MapY[countryNumTemp] - MapY[fm[i]->countryNum] != 0 && MapX[countryNumTemp] - MapX[fm[i]->countryNum] != 0){
							if (MapY[countryNumTemp] - MapY[fm[i]->countryNum] > MapX[countryNumTemp] - MapX[fm[i]->countryNum]){
								for (int j = 0;j < MapY.size();j++){
									if (MapY[j] - MapY[fm[i]->countryNum] != 0 && MapX[j] - MapX[fm[i]->countryNum] != 0 && 
									MapY[j] - MapY[fm[i]->countryNum] > MapX[j] - MapX[fm[i]->countryNum]) MapNumX.push_back(j);
								}
							}else if (MapY[countryNumTemp] - MapY[fm[i]->countryNum] <= MapX[countryNumTemp] - MapX[fm[i]->countryNum]){
								for (int j = 0;j < MapY.size();j++){
									if (MapY[j] - MapY[fm[i]->countryNum] != 0 && MapX[j] - MapX[fm[i]->countryNum] != 0 && 
									MapY[j] - MapY[fm[i]->countryNum] <= MapX[j] - MapX[fm[i]->countryNum]) MapNumX.push_back(j);
								}
							}
						}
						//正負軸方向取得
						if (MapY[countryNumTemp] - MapY[fm[i]->countryNum] > MapX[countryNumTemp] - MapX[fm[i]->countryNum]){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapY[MapNumY[j]] - MapY[fm[i]->countryNum] != 0 && MapX[MapNumY[j]] - MapX[fm[i]->countryNum] != 0 && 
								MapY[MapNumY[j]] - MapY[fm[i]->countryNum] > MapX[MapNumY[j]] - MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}else if (MapY[countryNumTemp] - MapY[fm[i]->countryNum] <= MapX[countryNumTemp] - MapX[fm[i]->countryNum]){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapY[MapNumY[j]] - MapY[fm[i]->countryNum] != 0 && MapX[MapNumY[j]] - MapX[fm[i]->countryNum] != 0 && 
								MapY[MapNumY[j]] - MapY[fm[i]->countryNum] <= MapX[MapNumY[j]] - MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}
					}
					int distance;
					bool distanceOn = false;
					int thisDistance;
					if (!MapNumXY.empty()){
						for (int j = 0;j < MapNumXY.size();j++){
							thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumXY[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumXY[j]]);
							if (!distanceOn || thisDistance < distance){
								target = MapNumXY[j];
								distanceOn = true;
								distance = thisDistance;
							}
						}
						if (distance > 200){
							distanceOn = false;
							for (int j = 0;j < MapNumX.size();j++){
								thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumX[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumX[j]]);
								if (!distanceOn || thisDistance < distance){
									target = MapNumX[j];
									distanceOn = true;
									distance = thisDistance;
								}
							}
							if (distance > 200){
								distanceOn = false;
								for (int j = 0;j < MapNumY.size();j++){
									thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumY[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumY[j]]);
									if (!distanceOn || thisDistance < distance){
										target = MapNumY[j];
										distanceOn = true;
										distance = thisDistance;
									}
								}
							}
						}
						fm[i]->countryNum = target;
					}
				}else if (fm[i]->MovePattern == 1){		//逃走
					//ｙ軸方向取得
					if (MapY[countryNumTemp] > MapY[fm[i]->countryNum]){
						rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] > MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}else{
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] < MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}
					}else if (MapY[countryNumTemp] < MapY[fm[i]->countryNum]){
						rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] < MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}else{
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] > MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}
					}else if (MapY[countryNumTemp] == MapY[fm[i]->countryNum]){
						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] > MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}else{
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] < MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}
					}
					//ｘ軸方向取得
					if (MapX[countryNumTemp] > MapX[fm[i]->countryNum]){
						rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] > MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}else{
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] < MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}
					}else if (MapX[countryNumTemp] < MapX[fm[i]->countryNum]){
						rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] < MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}else{
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] > MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}
					}else if (MapX[countryNumTemp] == MapX[fm[i]->countryNum]){
						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] > MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}else{
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] < MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}
					}
					//ｘｙ軸方向取得
					if (MapX[countryNumTemp] > MapX[fm[i]->countryNum]){
						rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] > MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}else{
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] < MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}
					}else if (MapX[countryNumTemp] < MapX[fm[i]->countryNum]){
						rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] < MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}else{
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] > MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}
					}else if (MapX[countryNumTemp] == MapX[fm[i]->countryNum]){
						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] > MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}else{
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] < MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}
					}
					int distance = 0;
					bool distanceOn = false;
					int thisDistance;
					target = fm[i]->countryNum;
					for (int j = 0;j < MapNumXY.size();j++){
						thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumXY[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumXY[j]]);
						if (!distanceOn || thisDistance < distance){
							target = MapNumXY[j];
							distanceOn = true;
							distance = thisDistance;
						}
					}
					if (MapNumXY.empty() || distance > 200){
						distanceOn = false;
						for (int j = 0;j < MapNumX.size();j++){
							thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumX[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumX[j]]);
							if (!distanceOn || thisDistance < distance){
								target = MapNumX[j];
								distanceOn = true;
								distance = thisDistance;
							}
						}
						if (MapNumX.empty() || distance > 200){
							distanceOn = false;
							for (int j = 0;j < MapNumY.size();j++){
								thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumY[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumY[j]]);
								if (!distanceOn || thisDistance < distance){
									target = MapNumY[j];
									distanceOn = true;
									distance = thisDistance;
								}
							}
						}
					}
					fm[i]->countryNum = target;
				}else if (fm[i]->MovePattern == 2){		//ランダム
//						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
//						fm[i]->countryNum += rnd * 2 - 1;
					
					//ｙ軸方向取得
					rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
					if (rnd == 0){
						for (int j = 0;j < MapY.size();j++){
							if (MapY[j] > MapY[fm[i]->countryNum]) MapNumY.push_back(j);
						}
						if (MapNumY.empty()){
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] < MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}
					}else{
						for (int j = 0;j < MapY.size();j++){
							if (MapY[j] < MapY[fm[i]->countryNum]) MapNumY.push_back(j);
						}
						if (MapNumY.empty()){
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] > MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}
					}
					//ｘ軸方向取得
					rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
					if (rnd == 0){
						for (int j = 0;j < MapX.size();j++){
							if (MapX[j] > MapX[fm[i]->countryNum]) MapNumX.push_back(j);
						}
						if (MapNumX.empty()){
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] < MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}
					}else{
						for (int j = 0;j < MapX.size();j++){
							if (MapX[j] < MapX[fm[i]->countryNum]) MapNumX.push_back(j);
						}
						if (MapNumX.empty()){
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] > MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}
					}
					//ｘｙ軸方向取得
					rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
					if (rnd == 0){
						for (int j = 0;j < MapNumY.size();j++){
							if (MapX[MapNumY[j]] > MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
						}
						if (MapNumXY.empty()){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] < MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}
					}else{
						for (int j = 0;j < MapNumY.size();j++){
							if (MapX[MapNumY[j]] < MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
						}
						if (MapNumXY.empty()){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] > MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}
					}
					int distance;
					bool distanceOn = false;
					int thisDistance;
					if (!MapNumXY.empty()){
						for (int j = 0;j < MapNumXY.size();j++){
							thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumXY[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumXY[j]]);
							if (!distanceOn || thisDistance < distance){
								target = MapNumXY[j];
								distanceOn = true;
								distance = thisDistance;
							}
						}
						if (distance > 200){
							distanceOn = false;
							for (int j = 0;j < MapNumX.size();j++){
								thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumX[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumX[j]]);
								if (!distanceOn || thisDistance < distance){
									target = MapNumX[j];
									distanceOn = true;
									distance = thisDistance;
								}
							}
							if (distance > 200){
								distanceOn = false;
								for (int j = 0;j < MapNumY.size();j++){
									thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumY[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumY[j]]);
									if (!distanceOn || thisDistance < distance){
										target = MapNumY[j];
										distanceOn = true;
										distance = thisDistance;
									}
								}
							}
						}
						fm[i]->countryNum = target;
					}
				}
				if (fm[i]->countryNum < 0) fm[i]->countryNum += 2;
				else if (fm[i]->countryNum >= countryFileNum.size()) fm[i]->countryNum -= 2;
				fm[i]->areaNum = (int)(rand() * countryFileNum[fm[i]->countryNum] / (1.0 + RAND_MAX));
				bool duplication = false;
				//他の一家と重複しない
				for (int j = 0;j < fm.size();j++){
					if (i != j){
						if (fm[i]->countryNum == fm[j]->countryNum && fm[i]->areaNum == fm[j]->areaNum) duplication = true;
					}
				}
				//プレイヤーのいるエリアには移動しない
				if (fm[i]->countryNum == countryNum && fm[i]->areaNum == areaNum) duplication = true;
				//移動できない場合は移動しない
				if (duplication){
					fm[i]->countryNum = beforeCountryNum;
					fm[i]->areaNum = beforeAreaNum;
				}
//				fm[i]->stcha = nowststcha;
				fm[i]->stcha = ststcha[stg->colorType];
			}
		}
	}
	
    mapcharaCount++;
	if (mapcharaCount >= 32) mapcharaCount = 0;

	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;
	

	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}

//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());
//	m_Text.Draw(0, 0, 0xffffffff, "countryUp = %d", countryUp.size());
//	m_Text.Draw(0, 20, 0xffffffff, "countryDown = %d", countryDown.size());
//	m_Text.Draw(0, 40, 0xffffffff, "countryLeft = %d", countryLeft.size());
//	m_Text.Draw(0, 60, 0xffffffff, "countryRight = %d", countryRight.size());

}

//通算セーブ
void CScreenStage::TotalSave(void)
{
	int pass1, pass2;
	string strr;
	char charr[512];
	//通算データセーブ
	string strstotal;
	strstotal = "#TOTALSWITCHSTART#\n";

	//通算スイッチリスト
	strr = ", ";
	strstotal.append(strr);		//文字を保存
	for (int i = 0;i < eventSwitch.size();i++){
		if (eventSwitch[i]){
			bool switchOn = true;
			for (int j = 0;j < totalSwitch.size();j++){
				if (totalSwitch[j] == i) switchOn = false;
			}
			if (switchOn) totalSwitch.push_back(i);
		}
	}
	for (int i = 0;i < totalSwitch.size();i++){
		strr = "-";
		strstotal.append(strr);		//文字を保存
		sprintf(charr, "%d", totalSwitch[i]);
		strr = charr;
		strstotal.append(strr);		//文字を保存
	}
	strr = "-";
	strstotal.append(strr);		//文字を保存
	strr = ",\n#TOTALSWITCHEND#\n";
	strstotal.append(strr);		//文字を保存
			
	//エンディング経験
	if (endingExperience){
		strr = "\n#ENDINGDATASTART#\n";
		strstotal.append(strr);		//文字を保存
	
		//クリアした最高難易度
		strr = ", ";
		strstotal.append(strr);		//文字を保存
		sprintf(charr, "%d", difficultyEndMax);
		strr = charr;
		strstotal.append(strr);		//文字を保存
	
		//独りプレイクリア最高難易度
		strr = ", ";
		strstotal.append(strr);		//文字を保存
		sprintf(charr, "%d", solitaryEndMax);
		strr = charr;
		strstotal.append(strr);		//文字を保存
		
		strr = ",\n#ENDINGDATAEND#\n";
		strstotal.append(strr);		//文字を保存
	}
	
	pass1 = 0;
	for (int i = 0;i < totalSwitch.size();i++){
		pass1 += totalSwitch[i] * 546 + 1394;
	}
	if (endingExperience){
		pass1 *= difficultyEndMax * 324920 + 32937492;
		pass1 += solitaryEndMax * 813122 + 23712103;
	}
	
	string passstr;
	sprintf(charr, "%d", pass1);
	passstr = charr;
	
	pass2 = 0;
	for (int i = 0;i < totalSwitch.size();i++){
		pass2 += totalSwitch[i] * 453248 + 1727232;
	}
	if (endingExperience){
		pass2 += difficultyEndMax * 729823 + 4237413;
		pass2 *= solitaryEndMax * 12937 + 7231219;
	}

	sprintf(charr, "%d", pass2);
	strr = charr;
	passstr.append(strr);		//文字を保存
	
	pass2 += pass1 * 12731092 + 432482932;
	sprintf(charr, "%d\n", pass2);
	strr = charr;
	passstr.append(strr);		//文字を保存
	
	passstr.append(strstotal);		//文字を保存
	sprintf(fileChar, "Datas/TotalSave.txt");
	fo.open(fileChar);
	fo.write(passstr.c_str(), passstr.size());
	fo.close();
	strr.clear();
	strstotal.clear();
	passstr.clear();
}

//パレット読み込み
void CScreenStage::PaletteFile(void)
{
	//パレット情報読み込み
	fi.open("Datas/palette.txt");
	if (fi){
		while(fi.getline(chars, 512)){
			strvec.push_back(new string(chars));
		}
		fi.clear();
		fi.close();
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PALETTEDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PALETTEDATAEND#") == 0) end = i;
		}
		Palette.resize(end - start - 1);
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (str.size() > 0){
					Palette[g].push_back(atoi(str.c_str()));
				}
				h++;
				str = "";
			}
		}
		for (int i = 0;i < strvec.size();i++){
			delete strvec[i];
		}
		strvec.clear();
	}

}

//テンプレ
void CScreenStage::Temple(void)
{
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int x = 0;
	int y = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	for (int i = 0;i < inpc.size();i++){
		if (inpc[i]->xPush > 0){
			xPush = 1;
			inputEnd = true;
		}else if (inpc[i]->xPush < 0){
			xPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->yPush > 0){
			yPush = 1;
			inputEnd = true;
		}else if (inpc[i]->yPush < 0){
			yPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->x > 0){
			x = 1;
			inputEnd = true;
		}else if (inpc[i]->x < 0){
			x = -1;
			inputEnd = true;
		}
		if (inpc[i]->y > 0){
			y = 1;
			inputEnd = true;
		}else if (inpc[i]->y < 0){
			y = -1;
			inputEnd = true;
		}
		if (inpc[i]->punchPush > 0){
			punchPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->startPush > 0){
			startPush = 1;
			inputEnd = true;
		}
		if (inputEnd) break; 
	}
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->party == pageNumX + 1) thisChara = chara[i];
	}
	

	if (menuScreenX > -640 * pageNumX) menuScreenX -= 16;
	else if (menuScreenX < -640 * pageNumX) menuScreenX += 64;
	
	
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(27, 63, 95));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 80, 641, 401);

	string str;
	int followerNum = 0;
	int transfer = 0;
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->weaponType == 1 && chara[i]->status->party >= 0){
			int page;
			if (chara[i]->status->party > 0){
				page = chara[i]->status->party - 1;
			}else{
				page = followerNum + 4;
				followerNum++;
			}
			str = "心　　　　　　の　もちもの　りすと　心";
			stcha[0]->Draw(hdcSurface, str, 160 + menuScreenX + page * 640, 96);
			str = chara[i]->status->charaName;
			stcha[0]->Draw(hdcSurface, str, 192 + menuScreenX + page * 640, 96);
		}
	}
	if (spchas[0]){
		spchas[0]->ShortSpeakDraw(hdcSurface, speakSpeed, 0, 0);
		if (speakCount[0] == 0){
			delete spchas[0];
			spchas[0] = NULL;
		}
	}


	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;


	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}

//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());

}

//セリフ作成
void CScreenStage::SpeechMake(string &str, string &strr, string &partyCharaName, string &leadingCharaName)
{
	int point = str.find("○○○○○", 0);
	if (point != string::npos) str.replace(point, 10, partyCharaName);
	point = 0;
	while (point != string::npos){
		point = str.find("△△△△△", point);
		if (point != string::npos) str.replace(point, 10, leadingCharaName);
	}
	point = str.find("-", 0);
	if (point != string::npos){
		strr = "　";
		for (int h = 0;h < partyCharaName.size();h += 2){
			strr.append("　");
		}
		strr.append(str.substr(point + 1, str.size()));
		str = str.substr(0, point);
	}else{
		strr = "";
	}
}


//ボスセリフ処理
void CScreenStage::BossSpeech(void)
{
	bool speechOn = true;
	for (int i = 0;i < spchas.size();i++){
		if (spchas[i]) speechOn = false;
	}
	if (bossOn && speechOn){
		for (int i = 0;i < fm.size();i++){
			if (fm[i]->countryNum == countryNum && fm[i]->areaNum == areaNum){
				if (fm[i]->speechNum == 1){		//初対面セリフ
					if (SpeechEnd < fm[i]->FirstMeetSpeech.size()){
						if (spchal.empty()){
							string str;
							string strr;
							int chaNum = fm[i]->BossNum[fm[i]->FirstMeetSpeech[SpeechEnd] % 10];
							//主役キャラと一致した場合
							for (int k = 0;k < leadingCharaNum.size();k++){
								if (chaNum == leadingCharaNum[k]){
									if (k == 0) chaNum = 0;
									else if (k == 1) chaNum = 2;
									else if (k == 2) chaNum = 4;
									else if (k == 3) chaNum = 5;
								}
							}
							str = CharaDataName[chaNum];
							strr = "「";
							str.append(strr);		//文字を保存
							strr = fm[i]->spc->speechString[fm[i]->FirstMeetSpeech[SpeechEnd] / 10];
							str.append(strr);		//文字を保存
							int point = str.find("○○○○○", 0);
							if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
							point = str.find("△△△△△", 0);
							if (point != string::npos){
								int player1;
								for (int h = 0;h < chara.size();h++){
									if (chara[h]->status->player == 1) player1 = h;
								}
								str.replace(point, 10, chara[player1]->status->charaName);
							}
							point = str.find("-", 0);
							if (point != string::npos){
								strr = "　";
								for (int h = 0;h < CharaDataName[chaNum].size();h += 2){
									strr.append("　");
								}
								strr.append(str.substr(point + 1, str.size()));
								str = str.substr(0, point);
							}else{
								strr = "";
							}
//							spchal.push_back(new SpeakChara(nowststcha, str, strr));
							spchal.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
							if (fm[i]->FirstMeetSpeech[SpeechEnd] / 10 >= 36){
								char spcChar[100];
								WCHAR spcWChar[100];
								memset(spcChar, 0, sizeof spcChar);
								memset(spcWChar, 0, sizeof spcWChar);
								sprintf(spcChar, "Sounds/serifu%d.wav", fm[i]->FirstMeetSpeech[SpeechEnd] / 10);
							//	MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
								speechSound[fm[i]->FirstMeetSpeech[SpeechEnd] / 10] = new EffectSound((LPSTR)spcChar, false);
							}
							speechSound[fm[i]->FirstMeetSpeech[SpeechEnd] / 10]->play(false);
//							if (fm[i]->FirstMeetSpeech[SpeechEnd] / 10 >= 36){
//								delete speechSound[fm[i]->FirstMeetSpeech[SpeechEnd] / 10];
//								speechSound[fm[i]->FirstMeetSpeech[SpeechEnd] / 10] = NULL;
//							}
							speakCount[0] = 500 / (speakSpeed + 1);
							SpeechEnd++;
						}
					}else if (spchal.empty()){
						fm[i]->meetOn = true;
						advertisementOn = false;
						int battleOffNum = -1;
						for (int j = 0;j < fm[i]->BattleNum.size();j++){
							if (fm[i]->BattleNum[j] == 1){
								battleOffNum = j;
								break;
							}
						}
						if (battleOffNum >= 0 && bossSelectSpeech[battleOffNum] != -1){
							Menu = 31;
							for (int k = 0;k < fm[i]->SelectSpeech.size();k++){
								if (fm[i]->SelectSpeech[k] % 10 == battleOffNum) SpeechEnd = k;
							}
							nowSelectSpeech = battleOffNum;
							menuCursorX = 0;
						}else{
							for (int j = 0;j < chara.size();j++){
								chara[j]->status->battleOff = false;
							}
							SpeechEnd = 0;
							Menu = 0;
						}
					}
				}else if (fm[i]->speechNum == 2){		//２回目以降対面時セリフ
					if (SpeechEnd < fm[i]->AfterMeetSpeech.size()){
						if (spchal.empty()){
							string str;
							string strr;
							int chaNum = fm[i]->BossNum[fm[i]->AfterMeetSpeech[SpeechEnd] % 10];
							//主役キャラと一致した場合
							for (int k = 0;k < leadingCharaNum.size();k++){
								if (chaNum == leadingCharaNum[k]){
									if (k == 0) chaNum = 0;
									else if (k == 1) chaNum = 2;
									else if (k == 2) chaNum = 4;
									else if (k == 3) chaNum = 5;
								}
							}
							str = CharaDataName[chaNum];
							strr = "「";
							str.append(strr);		//文字を保存
							strr = fm[i]->spc->speechString[fm[i]->AfterMeetSpeech[SpeechEnd] / 10];
							str.append(strr);		//文字を保存
							int point = str.find("○○○○○", 0);
							if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
							point = str.find("△△△△△", 0);
							if (point != string::npos){
								int player1;
								for (int h = 0;h < chara.size();h++){
									if (chara[h]->status->player == 1) player1 = h;
								}
								str.replace(point, 10, chara[player1]->status->charaName);
							}
							point = str.find("-", 0);
							if (point != string::npos){
								strr = "　";
								for (int h = 0;h < CharaDataName[chaNum].size();h += 2){
									strr.append("　");
								}
								strr.append(str.substr(point + 1, str.size()));
								str = str.substr(0, point);
							}else{
								strr = "";
							}
//							spchal.push_back(new SpeakChara(nowststcha, str, strr));
							spchal.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
							if (fm[i]->AfterMeetSpeech[SpeechEnd] / 10 >= 36){
								char spcChar[100];
								WCHAR spcWChar[100];
								memset(spcChar, 0, sizeof spcChar);
								memset(spcWChar, 0, sizeof spcWChar);
								sprintf(spcChar, "Sounds/serifu%d.wav", fm[i]->AfterMeetSpeech[SpeechEnd] / 10);
							//	MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
								speechSound[fm[i]->AfterMeetSpeech[SpeechEnd] / 10] = new EffectSound((LPSTR)spcChar, false);
							}
							speechSound[fm[i]->AfterMeetSpeech[SpeechEnd] / 10]->play(false);
//							if (fm[i]->AfterMeetSpeech[SpeechEnd] / 10 >= 36){
//								delete speechSound[fm[i]->AfterMeetSpeech[SpeechEnd] / 10];
//								speechSound[fm[i]->AfterMeetSpeech[SpeechEnd] / 10] = NULL;
//							}
							speakCount[0] = 500 / (speakSpeed + 1);
							SpeechEnd++;
						}
					}else if (spchal.empty()){
						fm[i]->meetOn = true;
						advertisementOn = false;
						int battleOffNum = -1;
						for (int j = 0;j < fm[i]->BattleNum.size();j++){
							if (fm[i]->BattleNum[j] == 1){
								battleOffNum = j;
								break;
							}
						}
						if (battleOffNum >= 0 && bossSelectSpeech[battleOffNum] != -1){
							Menu = 31;
							for (int k = 0;k < fm[i]->SelectSpeech.size();k++){
								if (fm[i]->SelectSpeech[k] % 10 == battleOffNum) SpeechEnd = k;
							}
							nowSelectSpeech = battleOffNum;
							menuCursorX = 0;
						}else{
							for (int j = 0;j < chara.size();j++){
								chara[j]->status->battleOff = false;
							}
							SpeechEnd = 0;
							Menu = 0;
						}
					}
				}
			}
		}
	}
}


//質問セリフ処理
void CScreenStage::QuestionSpeech(void)
{
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	for (int i = 0;i < playerNum;i++){
		if (inpc[i]->xPush > 0){
			xPush = 1;
			inputEnd = true;
		}else if (inpc[i]->xPush < 0){
			xPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->yPush > 0){
			yPush = 1;
			inputEnd = true;
		}else if (inpc[i]->yPush < 0){
			yPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->punchPush > 0){
			punchPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->startPush > 0){
			startPush = 1;
			inputEnd = true;
		}
		if (inputEnd) break; 
	}
	for (int i = 0;i < fm.size();i++){
		if (fm[i]->countryNum == countryNum && fm[i]->areaNum == areaNum){
			if (bossSpeechFlow[nowSelectSpeech] == 0){	//初回質問
				if (SpeechEnd < fm[i]->SelectSpeech.size()){
					if (spchal.empty() && spchaq.empty()){
						string str;
						string strr;
						int chaNum = fm[i]->BossNum[fm[i]->SelectSpeech[SpeechEnd] % 10];
						//主役キャラと一致した場合
						for (int k = 0;k < leadingCharaNum.size();k++){
							if (chaNum == leadingCharaNum[k]){
								if (k == 0) chaNum = 0;
								else if (k == 1) chaNum = 2;
								else if (k == 2) chaNum = 4;
								else if (k == 3) chaNum = 5;
							}
						}
						str = CharaDataName[chaNum];
						strr = "「";
						str.append(strr);		//文字を保存
						strr = fm[i]->spc->speechString[fm[i]->SelectSpeech[SpeechEnd] / 10];
						str.append(strr);		//文字を保存
						int point = str.find("○○○○○", 0);
						if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
						point = str.find("△△△△△", 0);
						if (point != string::npos){
							int player1;
							for (int h = 0;h < chara.size();h++){
								if (chara[h]->status->player == 1) player1 = h;
							}
							str.replace(point, 10, chara[player1]->status->charaName);
						}
						point = str.find("-", 0);
						if (point != string::npos) str = str.substr(0, point);
						strr = "　　　　　　　はい　　　　　　　　　　いいえ";
	//					spchaq.push_back(new SpeakChara(nowststcha, str, strr));
						spchaq.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
						if (fm[i]->SelectSpeech[SpeechEnd] / 10 >= 36){
							char spcChar[100];
							WCHAR spcWChar[100];
							memset(spcChar, 0, sizeof spcChar);
							memset(spcWChar, 0, sizeof spcWChar);
							sprintf(spcChar, "Sounds/serifu%d.wav", fm[i]->SelectSpeech[SpeechEnd] / 10);
						//	MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
							speechSound[fm[i]->SelectSpeech[SpeechEnd] / 10] = new EffectSound((LPSTR)spcChar, false);
						}
						speechSound[fm[i]->SelectSpeech[SpeechEnd] / 10]->play(false);
//						if (fm[i]->SelectSpeech[SpeechEnd] / 10 >= 36){
//							delete speechSound[fm[i]->SelectSpeech[SpeechEnd] / 10];
//							speechSound[fm[i]->SelectSpeech[SpeechEnd] / 10] = NULL;
//						}
						do {
							SpeechEnd++;
						}while (SpeechEnd < fm[i]->SelectSpeech.size() && fm[i]->SelectSpeech[SpeechEnd] % 10 == nowSelectSpeech);
					}
				}
			}else if (bossSpeechFlow[nowSelectSpeech] == 1){	//確認質問
				if (SpeechEnd < fm[i]->SelectOnceSpeech.size()){
					if (spchal.empty() && spchaq.empty()){
						string str;
						string strr;
						int chaNum = fm[i]->BossNum[fm[i]->SelectOnceSpeech[SpeechEnd] % 10];
						//主役キャラと一致した場合
						for (int k = 0;k < leadingCharaNum.size();k++){
							if (chaNum == leadingCharaNum[k]){
								if (k == 0) chaNum = 0;
								else if (k == 1) chaNum = 2;
								else if (k == 2) chaNum = 4;
								else if (k == 3) chaNum = 5;
							}
						}
						str = CharaDataName[chaNum];
						strr = "「";
						str.append(strr);		//文字を保存
						strr = fm[i]->spc->speechString[fm[i]->SelectOnceSpeech[SpeechEnd] / 10];
						str.append(strr);		//文字を保存
						int point = str.find("○○○○○", 0);
						if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
						point = str.find("△△△△△", 0);
						if (point != string::npos){
							int player1;
							for (int h = 0;h < chara.size();h++){
								if (chara[h]->status->player == 1) player1 = h;
							}
							str.replace(point, 10, chara[player1]->status->charaName);
						}
						point = str.find("-", 0);
						if (point != string::npos) str = str.substr(0, point);
						strr = "　　　　　　　はい　　　　　　　　　　いいえ";
	//					spchaq.push_back(new SpeakChara(nowststcha, str, strr));
						spchaq.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
						if (fm[i]->SelectOnceSpeech[SpeechEnd] / 10 >= 36){
							char spcChar[100];
							WCHAR spcWChar[100];
							memset(spcChar, 0, sizeof spcChar);
							memset(spcWChar, 0, sizeof spcWChar);
							sprintf(spcChar, "Sounds/serifu%d.wav", fm[i]->SelectOnceSpeech[SpeechEnd] / 10);
						//	MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
							speechSound[fm[i]->SelectOnceSpeech[SpeechEnd] / 10] = new EffectSound((LPSTR)spcChar, false);
						}
						speechSound[fm[i]->SelectOnceSpeech[SpeechEnd] / 10]->play(false);
//						if (fm[i]->SelectOnceSpeech[SpeechEnd] / 10 >= 36){
//							delete speechSound[fm[i]->SelectOnceSpeech[SpeechEnd] / 10];
//							speechSound[fm[i]->SelectOnceSpeech[SpeechEnd] / 10] = NULL;
//						}
						do {
							SpeechEnd++;
						}while (SpeechEnd < fm[i]->SelectSpeech.size() && fm[i]->SelectOnceSpeech[SpeechEnd] % 10 == nowSelectSpeech);
					}
				}
			}
		}
	}
	if (speechFinishOn){	//質問選択
		if (xPush > 0) menuCursorX++;
		else if (xPush < 0) menuCursorX--;
		if (menuCursorX > 1) menuCursorX--;
		else if (menuCursorX < 0) menuCursorX++;
		if (punchPush > 0 || kickPush > 0){		//肯定
			if (punchPush > 0 && menuCursorX == 0){		//肯定
				bossYesNo = true;
			}else{
				bossYesNo = false;
			}
			Menu = 0;
			SpeechEnd = 0;
			for (int i = 0;i < fm.size();i++){
				if (fm[i]->countryNum == countryNum && fm[i]->areaNum == areaNum){
					if (bossSpeechFlow[nowSelectSpeech] == 0){	//初回質問
						if (fm[i]->ConfirmOnSpeech == 0){	//否定時に確認
							if (bossYesNo){
								bossSpeechFlow[nowSelectSpeech] = 2;	//肯定終了
							}else{
								bossSpeechFlow[nowSelectSpeech] = 1;	//確認
							}
						}else{		//肯定時に確認
							if (!bossYesNo){
								bossSpeechFlow[nowSelectSpeech] = 3;	//否定終了
							}else{
								bossSpeechFlow[nowSelectSpeech] = 1;	//確認
							}
						}
					}else if (bossSpeechFlow[nowSelectSpeech] == 1){	//確認質問
						if (bossYesNo){
							bossSpeechFlow[nowSelectSpeech] = 2;	//肯定終了
						}else{
							bossSpeechFlow[nowSelectSpeech] = 3;	//否定終了
						}
					}
					vector<SpeakChara*>::iterator it2 = spchaq.begin();
					int i = 0;
					while (it2 != spchaq.end())  // 末尾要素まで
					{
						delete spchaq[i];
						spchaq.erase(it2);
					}
				}
			}
		}
	}

	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;
}


//イベント
void CScreenStage::EventSpeech(void)
{
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	for (int i = 0;i < playerNum;i++){
		if (inpc[i]->xPush > 0){
			xPush = 1;
			inputEnd = true;
		}else if (inpc[i]->xPush < 0){
			xPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->yPush > 0){
			yPush = 1;
			inputEnd = true;
		}else if (inpc[i]->yPush < 0){
			yPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->punchPush > 0){
			punchPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->startPush > 0){
			startPush = 1;
			inputEnd = true;
		}
		if (inputEnd) break; 
	}
	
	if (punchPush || kickPush){
		vector<SpeakChara*>::iterator it2 = spchal.begin();
		int i = 0;
		while (it2 != spchal.end())  // 末尾要素まで
		{
			delete spchal[i];
			spchal.erase(it2);
		}
	}
	
	if (guidanceOn){
		//イベントキャラ作成
		chara.push_back(new NeutralHuman(
			hdcSurface,
			fcBoss->hdcColoredFace,
			hdcFaceMask,
			fcGirl->hdcColoredFace,
			hdcGirlFaceMask,
//			bdNeutral.back()->hdcColoredBody,
			hdcBody,
			hdcBodyMask,
			fcBoss->facebmp,
			fcGirl->facebmp,
//			bdNeutral.back()->bodybmp,
			bodybmp,
			fclt1Boss->hdcColoredFace,
			hdcFaceLeftturn1Mask,
			fclt1Boss->facebmp,
			fclt2Boss->hdcColoredFace,
			hdcFaceLeftturn2Mask,
			fclt2Boss->facebmp,
			fclt3Boss->hdcColoredFace,
			hdcFaceLeftturn3Mask,
			fclt3Boss->facebmp,
			NeutralDataName[EventTalk[eventSpeechNum][0]],		//キャラの名前
			NeutralData[EventTalk[eventSpeechNum][0]][1],	 			//顔の識別
			NeutralData[EventTalk[eventSpeechNum][0]][0],  		//キャラタイプ
			-1,	 			//キャラ番号
			charX[0],					//キャラのx座標
			charY[0],					//キャラのy座標
			0.0,					//キャラのz座標
			topographyZ,		//地形情報
			ClothesColor[NeutralData[EventTalk[eventSpeechNum][0]][2]],
			SkinColor[NeutralData[EventTalk[eventSpeechNum][0]][3]],
			LineColor[NeutralData[EventTalk[eventSpeechNum][0]][4]],
			EyeColor[NeutralData[EventTalk[eventSpeechNum][0]][5]],
			1				//キャラの向き 0:左、1:右
		));
		//イベントキャラ配置
		chara.back()->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
		int FollowerPointX = 0;
		for (int k = 0;k < stg->FollowerAreaX.size();k++){
			if (stg->FollowerAreaX[k] - stg->outsideLeft >= (int)(-backX / 16.0) && stg->FollowerAreaWidth[k] - stg->outsideLeft <= (int)((-backX + 640.0) / 16.0)){
				FollowerPointX = k;
				break;
			}
		}
		stg->FollowerPointReset(chara.back()->status, FollowerPointX);
		int mainChara;
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->party == 1) mainChara = i;
		}
		if (chara[mainChara]->status->x > chara.back()->status->x){
			chara[mainChara]->status->direc = 0;
			chara.back()->status->direc = 1;
		}else{
			chara[mainChara]->status->direc = 1;
			chara.back()->status->direc = 0;
		}
		//地形情報取得
		for (int i = 0;i < chara.size();i++){
	//		if (!chara[i]->status->objectOn && ((chara[i]->dsp && !chara[i]->dsp->holdStatus) || !chara[i]->dsp)) stg->TopographyMoveCheck(chara[i]->status, accelType);
			if (!chara[i]->status->objectOn) stg->TopographyMoveCheck(chara[i]->status, accelType);
		}
		SpeechEnd = 0;
		guidanceOn = false;
	}
	
	//会話内容
	if (SpeechEnd < TalkSpeech[eventSpeechNum].size()){
		int mainChara;
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->party == 1) mainChara = i;
		}
		if (spchal.empty()){
			string str;
			string strr;
			if (TalkSpeech[eventSpeechNum][SpeechEnd] % 10 == 0){
				str = chara[mainChara]->status->charaName;
				chara[mainChara]->status->movestate = 9;
				chara.back()->status->movestate = 10;
			}else{
				str = NeutralDataName[EventTalk[eventSpeechNum][0]];
				chara[mainChara]->status->movestate = 10;
				chara.back()->status->movestate = 9;
			}
			strr = "「";
			str.append(strr);		//文字を保存
			strr = spc[1]->speechString[TalkSpeech[eventSpeechNum][SpeechEnd] / 10];
			str.append(strr);		//文字を保存
			int point = str.find("○○○○○", 0);
			if (point != string::npos){
				if (TalkSpeech[eventSpeechNum][SpeechEnd] % 10 == 0) str.replace(point, 10, chara[mainChara]->status->charaName);
				else str.replace(point, 10, NeutralDataName[EventTalk[eventSpeechNum][0]]);
			}
			do {
				point = str.find("△△△△△", 0);
				if (point != string::npos){
					str.replace(point, 10, chara[mainChara]->status->charaName);
				}
			}while (point != string::npos);
			point = str.find("-", 0);
			if (point != string::npos){
				strr = "　";
				if (TalkSpeech[eventSpeechNum][SpeechEnd] % 10 == 0){
					for (int h = 0;h < chara[mainChara]->status->charaName.size();h += 2){
						strr.append("　");
					}
				}else{
					for (int h = 0;h < NeutralDataName[EventTalk[eventSpeechNum][0]].size();h += 2){
						strr.append("　");
					}
				}
				strr.append(str.substr(point + 1, str.size()));
				str = str.substr(0, point);
			}else{
				strr = "";
			}
//			spchal.push_back(new SpeakChara(nowststcha, str, strr));
			spchal.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
			if (TalkSpeech[eventSpeechNum][SpeechEnd] / 10 >= 36){
				char spcChar[100];
				WCHAR spcWChar[100];
				memset(spcChar, 0, sizeof spcChar);
				memset(spcWChar, 0, sizeof spcWChar);
				sprintf(spcChar, "Sounds/serifu%d.wav", TalkSpeech[eventSpeechNum][SpeechEnd] / 10);
//				MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
				speechSound[TalkSpeech[eventSpeechNum][SpeechEnd] / 10] = new EffectSound((LPSTR)spcChar, false);
			}
			speechSound[TalkSpeech[eventSpeechNum][SpeechEnd] / 10]->play(false);
//			if (TalkSpeech[eventSpeechNum][SpeechEnd] / 10 >= 36){
//				delete speechSound[TalkSpeech[eventSpeechNum][SpeechEnd] / 10];
//				speechSound[TalkSpeech[eventSpeechNum][SpeechEnd] / 10] = NULL;
//			}
			speakCount[0] = 500 / (speakSpeed + 1);
			SpeechEnd++;
		}
	}else if (spchal.empty()){
		for (int j = 0;j < chara.size();j++){
			chara[j]->status->areachangeHide = false;
			chara[j]->status->movestate = 0;
		}
		for (int j = 0;j < OutputYesSwitch[scenarioNum].size();j++){
			if (OutputYesSwitch[scenarioNum][j] >= eventSwitch.size()){
				for (int h = eventSwitch.size();h <= OutputYesSwitch[scenarioNum][j];h++){
					eventSwitch.push_back(false);
				}
			}
			eventSwitch[OutputYesSwitch[scenarioNum][j]] = true;
		}
		delete chara.back();
		chara.pop_back();
		//ＢＧＭ再読み込み
		if (bgms[0]) delete bgms[0];
		sprintf(fileChar, "Bgms/Stage%d.wav", nextCountry);
		sprintf(fileIntroChar, "Bgms/Stage%d.txt", nextCountry);
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		bgms[0]->play(true);
		SpeechEnd = 0;
		scenarioNum = 0;
		eventSpeechNum = 0;
		Menu = 0;
	}


	//各キャラ処理
	for (int i = 0;i < chara.size();i++){
		chara[i]->Count();
		if (chara[i]->status->movestate == 9){		//会話
			if (chara[i]->status->count <= 0) chara[i]->status->count = 14;
		}
		chara[i]->SelectGraphic();
	}

	
	//画面上の表示位置を計算
	moveX.clear();
	mainXChara.clear();
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->player > 0 && !chara[i]->status->loseOn) mainXChara.push_back(i);
		moveX.push_back(chara[i]->status->moveX);
	}
	
	screencheck = 0;
	if (mainXChara.size() == 1){
		if ((chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] < 176.0 && backX <= 0.0 && moveX[mainXChara[0]] < 0.0)
		 || (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] > 430.0 && backX >= 640.0 - backbmp.bmWidth && moveX[mainXChara[0]] > 0.0)){
			if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] < 176.0 && chara[mainXChara[0]]->status->screenX > 176.0 && backX <= 0.0)
				gosa = chara[mainXChara[0]]->status->screenX - 176.0;
			else if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] > 430.0 && chara[mainXChara[0]]->status->screenX < 430.0 && backX > 640.0 - backbmp.bmWidth)
				gosa = chara[mainXChara[0]]->status->screenX - 430.0;
			else gosa = 0;
			for (int i = 0;i < moveX.size();i++){
				if (i != mainXChara[0]) moveX[i] -= moveX[mainXChara[0]] + gosa;
			}
			moveX[mainXChara[0]] -= moveX[mainXChara[0]] + gosa;
				screencheck = 3;
			//範囲外時の調整
			if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] < 176.0){
				for (int i = 0;i < moveX.size();i++){
					moveX[i] += 1.0;
				}
			}else if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] > 430.0){
				for (int i = 0;i < moveX.size();i++){
					moveX[i] -= 1.0;
				}
			}
		}
		//背景範囲外時の調整
		if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] - chara[mainXChara[0]]->status->x > 0.0){
			screencheck = 2;
			for (int i = 0;i < moveX.size();i++){
				moveX[i] = -(chara[mainXChara[0]]->status->screenX - chara[mainXChara[0]]->status->x);
			}
		}else if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] - chara[mainXChara[0]]->status->x < 640.0 - backbmp.bmWidth){
			screencheck = 1;
			for (int i = 0;i < moveX.size();i++){
				moveX[i] = 640.0 - backbmp.bmWidth - (chara[mainXChara[0]]->status->screenX - chara[mainXChara[0]]->status->x);
			}
		}
		chara[mainXChara[0]]->status->screenX += moveX[mainXChara[0]];
		backX = chara[mainXChara[0]]->status->screenX - chara[mainXChara[0]]->status->x;
		//表示誤差修正
		for (int i = 0;i < chara.size();i++){
			if (i != mainXChara[0]){
				chara[i]->status->screenX = chara[mainXChara[0]]->status->screenX + chara[i]->status->x - chara[mainXChara[0]]->status->x;
				if (chara[i]->status->screenX >= 0.0){
					if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) >= 0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) + 1;
					else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
				}else{
					if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) < -0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) - 1;
					else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
				}
			}
		}
		if (backX >= 0.0){
			if (backX - (double)((int)(backX)) >= 0.5) backX = (int)(backX) + 1;
			else backX = (int)(backX);
		}else{
			if (backX - (double)((int)(backX)) < -0.5) backX = (int)(backX) - 1;
			else backX = (int)(backX);
		}
	}else if (mainXChara.size() > 1){
		screenXAVE = 0.0;
		XAVE = 0.0;
		for(int i = 0;i < chara.size();i++){
			if (chara[i]->status->player > 0 && !chara[i]->status->loseOn){
				screenXAVE += chara[i]->status->screenX;
				XAVE += chara[i]->status->x;
			}
		}
		screenXAVE = screenXAVE / mainXChara.size();
		XAVE = XAVE / mainXChara.size();
		if ((304.0 - XAVE > 0.0) || (304.0 - XAVE < 640.0 - backbmp.bmWidth)){
			if (XAVE - 304.0 < 0.0){
				gosa = XAVE - 304.0;
			}else if (XAVE - 304.0 > 640.0 - backbmp.bmWidth){
				gosa = 640.0 - backbmp.bmWidth + XAVE - 304.0;
			}
			XAVE -= gosa;
		}
		backX = 304.0 - XAVE;
		for (int i = 0;i < chara.size();i++){
			chara[i]->status->screenX = 304.0 - XAVE + chara[i]->status->x;
		}
		//表示誤差修正
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->screenX >= 0.0){
				if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) >= 0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) + 1;
				else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
			}else{
				if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) < -0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) - 1;
				else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
			}
		}
		if (backX >= 0.0){
			if (backX - (double)((int)(backX)) >= 0.5) backX = (int)(backX) + 1;
			else backX = (int)(backX);
		}else{
			if (backX - (double)((int)(backX)) < -0.5) backX = (int)(backX) - 1;
			else backX = (int)(backX);
		}
	}else if (mainXChara.size() == 0 && playerNum > 0){
		backX += 2.0;
		if (backX > 0.0) backX = 0.0;
		for (int i = 0;i < chara.size();i++){
			chara[i]->status->screenX = chara[i]->status->x + backX;
		}
		//表示誤差修正
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->screenX >= 0.0){
				if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) >= 0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) + 1;
				else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
			}else{
				if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) < -0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) - 1;
				else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
			}
		}
		if (backX >= 0.0){
			if (backX - (double)((int)(backX)) >= 0.5) backX = (int)(backX) + 1;
			else backX = (int)(backX);
		}else{
			if (backX - (double)((int)(backX)) < -0.5) backX = (int)(backX) - 1;
			else backX = (int)(backX);
		}
	}
	bk->status->screenX = backX;
	areachangeInitOn = false;
	
	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;
}


// 動作
// 引数、戻値なし。
void CScreenStage::Move(void)
{
	//キャラ削除処理
	vector<Chara*>::iterator it = chara.begin();
	int i = 0;
	while (it != chara.end())  // 末尾要素まで
	{
		if (chara[i]->status->deleteCall){
			//ＣＰＵ思考も削除
			vector<COMAction*>::iterator it2 = coma.begin();
			int j = 0;
			while (it2 != coma.end()){
				if (coma[j]->chara == chara[i]){
					delete coma[j];
					coma.erase(it2);
				}else{
					++it2;                 // イテレータを１つ進める
					++j;
				}
			}
			//他のキャラの取得情報も消去
			for (int j = 0;j < chara.size();j++){
				if (chara[j]->dsp && chara[j]->dsp->holdStatus == chara[i]->status) chara[j]->dsp->holdStatus = NULL;
				if (chara[j]->status->takeStatus == chara[i]->status) chara[j]->status->takeStatus = NULL;
				if (chara[j]->status->holdStatus == chara[i]->status){
					chara[j]->status->holdType = 0;
					chara[j]->status->holdStatus = NULL;
				}
				if (chara[j]->status->sufferStatus == chara[i]->status) chara[j]->status->sufferStatus = NULL;
				if (chara[j]->status->hitStatus == chara[i]->status) chara[j]->status->hitStatus = NULL;
				if (chara[i]->status->takeStatus == chara[j]->status){
					chara[j]->status->holdType = 0;
					chara[j]->status->holdStatus = NULL;
					if (chara[j]->status->weaponType >= 2) chara[j]->status->deleteCall = true;	//持ってる武器も消える
				}
				if (chara[j]->bsp){
					vector<Status*>::iterator it2 = chara[j]->bsp->holdStatus.begin();
					int k = 0;
					while (it2 != chara[j]->bsp->holdStatus.end()){
						if (chara[j]->bsp->holdStatus[k] == chara[i]->status){
			//				delete chara[j]->bsp->holdStatus[k];
							chara[j]->bsp->holdStatus.erase(it2);
						}else{
							++it2;                 // イテレータを１つ進める
							++k;
						}
					}
				}
			}
			for (int j = 0;j < coma.size();j++){
				if (coma[j]->targetChara == chara[i]) coma[j]->targetChara = NULL;
				if (coma[j]->weaponChara == chara[i]) coma[j]->weaponChara = NULL;
			}
			delete chara[i];
			chara.erase(it);
		//武器消滅
		}else if (chara[i]->status->weaponType >= 2 && 
		!chara[i]->dsp->holdStatus && !duelOn && 
		(chara[i]->status->areaXLA <= 0 || 
		chara[i]->status->areaXRA >= stg->topographyWidth - 1)){
			//他のキャラの取得情報も消去
			for (int j = 0;j < chara.size();j++){
				if (chara[j]->dsp && chara[j]->dsp->holdStatus == chara[i]->status) chara[j]->dsp->holdStatus = NULL;
				if (chara[j]->status->takeStatus == chara[i]->status) chara[j]->status->takeStatus = NULL;
				if (chara[j]->status->holdStatus == chara[i]->status) chara[j]->status->holdStatus = NULL;
				if (chara[j]->status->sufferStatus == chara[i]->status) chara[j]->status->sufferStatus = NULL;
				if (chara[j]->status->hitStatus == chara[i]->status) chara[j]->status->hitStatus = NULL;
				if (chara[i]->status->takeStatus == chara[j]->status){
					chara[j]->status->holdType = 0;
					chara[j]->status->holdStatus = NULL;
				}
				if (chara[j]->bsp){
					vector<Status*>::iterator it2 = chara[j]->bsp->holdStatus.begin();
					int k = 0;
					while (it2 != chara[j]->bsp->holdStatus.end()){
						if (chara[j]->bsp->holdStatus[k] == chara[i]->status){
							chara[j]->bsp->holdStatus.erase(it2);
						}else{
							++it2;                 // イテレータを１つ進める
							++k;
						}
					}
				}
			}
			for (int j = 0;j < coma.size();j++){
				if (coma[j]->weaponChara == chara[i]) coma[j]->weaponChara = NULL;
			}
			delete chara[i];
			chara.erase(it);
		}else{
			++it;                 // イテレータを１つ進める
			++i;
		}
	}
	
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->loseOn){		//やられ状態
			//他のキャラの取得情報も消去
			if (chara[i]->dsp){
				delete chara[i]->dsp;
				chara[i]->dsp = NULL;
			}
			if (chara[i]->status->takeStatus){
				chara[i]->status->takeStatus->hitType = 11;
				chara[i]->status->takeStatus->holdType = 0;
				chara[i]->status->takeStatus = NULL;
			}
			chara[i]->status->holdStatus = NULL;
			chara[i]->status->sufferStatus = NULL;
			chara[i]->status->hitStatus = NULL;
			if (chara[i]->bsp){
				while (!chara[i]->bsp->holdStatus.empty()){ 	//ガード発生領域削除
					delete chara[i]->bsp->holdStatus.back();
					chara[i]->bsp->holdStatus.pop_back();
				}
			}
			for (int j = 0;j < chara.size();j++){
				if (chara[j]->dsp && chara[j]->dsp->holdStatus == chara[i]->status) chara[j]->dsp->holdStatus = NULL;
				if (chara[j]->status->takeStatus == chara[i]->status) chara[j]->status->takeStatus = NULL;
				if (chara[j]->status->holdStatus == chara[i]->status) chara[j]->status->holdStatus = NULL;
				if (chara[j]->status->sufferStatus == chara[i]->status) chara[j]->status->sufferStatus = NULL;
				if (chara[j]->status->hitStatus == chara[i]->status) chara[j]->status->hitStatus = NULL;
				if (chara[j]->bsp){
					vector<Status*>::iterator it2 = chara[j]->bsp->holdStatus.begin();
					int k = 0;
					while (it2 != chara[j]->bsp->holdStatus.end()){
						if (chara[j]->bsp->holdStatus[k] == chara[i]->status){
							chara[j]->bsp->holdStatus.erase(it2);
						}else{
							++it2;                 // イテレータを１つ進める
							++k;
						}
					}
				}
			}
			for (int j = 0;j < coma.size();j++){
				if (coma[j]->targetChara == chara[i]) coma[j]->targetChara = NULL;
				if (coma[j]->weaponChara == chara[i]) coma[j]->weaponChara = NULL;
			}
		}
	}
			
			
	if (duelOn){
		for (int i = 0;i < chara.size();i++){		//果し合い武器画面外反射
			if (chara[i]->status->weaponType >= 2 && 
			!chara[i]->dsp->holdStatus && 
			((chara[i]->status->areaXLA <= 0 && chara[i]->status->moveX <= 0.0) || 
			(chara[i]->status->areaXRA >= stg->topographyWidth - 1 && chara[i]->status->moveX >= 0.0))){
				chara[i]->status->hitType = 48;
				chara[i]->status->count = 16;
				chara[i]->status->jumpStart = true;
			}
		}
	}
	
	//ストーリーイベント処理
	if (!duelOn){
	for (int i = 0;i < InputSwitch.size();i++){
		if (i < InputSwitch.size() - ExtraEndNum.size() || (endingExperience && difficultyEndMax >= ExtraEndNum[i - InputSwitch.size() + ExtraEndNum.size()])){
		if (!eventOn[i]){
			bool switchOn = true;
			for (int j = 0;j < InputSwitch[i].size();j++){
				if (InputSwitch[i][j] >= eventSwitch.size()){
					for (int h = eventSwitch.size();h <= InputSwitch[i][j];h++){
						eventSwitch.push_back(false);
					}
				}
				if (!eventSwitch[InputSwitch[i][j]]) switchOn = false;
			}
			if (switchOn){
				//一家出現
				if (EventType[i] == 0){
					int countrySum = 0;
					for (int j = 0;j < countryFileNum.size();j++){
						countrySum += countryFileNum[j];
					}
					if (fm.size() <= countrySum - 2){
						int fmEventNum = EventNum[i];
						int chaNum = BossNum[fmEventNum][0];
						//主役キャラと一致した場合
						for (int k = 0;k < leadingCharaNum.size();k++){
							if (chaNum == leadingCharaNum[k]){
								if (k == 0) chaNum = 0;
								else if (k == 1) chaNum = 2;
								else if (k == 2) chaNum = 4;
								else if (k == 3) chaNum = 5;
							}
						}
						if (FamilyEvent[fmEventNum][0] >= 0){
							fm.push_back(new Family(
								fmEventNum,
								BossNum[fmEventNum],
								BattleNum[fmEventNum],
								CharaData[chaNum][5],
								FamilyEvent[fmEventNum][0],
								FamilyData[FamilyEvent[fmEventNum][0]],
								FamilyDataName[FamilyEvent[fmEventNum][0]],
								FollowerDataName[FamilyEvent[fmEventNum][0]],
								FamilyEvent[fmEventNum][1],	//移動タイプ
								FirstMeetSpeech[fmEventNum],	//初対面セリフ格納
								AfterMeetSpeech[fmEventNum],	//２回目以降セリフ格納
								WinSpeech[fmEventNum],			//勝利時セリフ格納
								LoseSpeech[fmEventNum],		//敗北時セリフ格納
								SelectSpeech[fmEventNum],		//選択セリフ格納
								ConfirmSpeech[fmEventNum],		//選択確認セリフ格納
								ConfirmOnSpeech[fmEventNum],	//選択確認セリフ条件格納
								SelectOnceSpeech[fmEventNum],		//再選択セリフ格納
								YesSpeech[fmEventNum],			//承諾セリフ格納
								NoSpeech[fmEventNum],			//拒否セリフ格納
								ststcha[stg->colorType],		//文字
								spc[1],			//台詞データ
								CharaData[chaNum][11],		//ＢＧＭ番号
								i
							));
						}else{
							vector<byte> FamilyData;	//一家データ格納
							string FamilyDataName;		//一家の名前データ
							vector<string> FollowerDataName;	//雑魚の名前データ格納
							fm.push_back(new Family(
								fmEventNum,
								BossNum[fmEventNum],
								BattleNum[fmEventNum],
								CharaData[chaNum][5],
								FamilyEvent[fmEventNum][0],
								FamilyData,
								FamilyDataName,
								FollowerDataName,
								FamilyEvent[fmEventNum][1],	//移動タイプ
								FirstMeetSpeech[fmEventNum],	//初対面セリフ格納
								AfterMeetSpeech[fmEventNum],	//２回目以降セリフ格納
								WinSpeech[fmEventNum],			//勝利時セリフ格納
								LoseSpeech[fmEventNum],		//敗北時セリフ格納
								SelectSpeech[fmEventNum],		//選択セリフ格納
								ConfirmSpeech[fmEventNum],		//選択確認セリフ格納
								ConfirmOnSpeech[fmEventNum],	//選択確認セリフ条件格納
								SelectOnceSpeech[fmEventNum],		//再選択セリフ格納
								YesSpeech[fmEventNum],			//承諾セリフ格納
								NoSpeech[fmEventNum],			//拒否セリフ格納
								ststcha[stg->colorType],		//文字
								spc[1],			//台詞データ
								CharaData[chaNum][11],		//ＢＧＭ番号
								i
							));
						}
						//一家初期配置
						bool duplication;
						do {
							duplication = false;
							fm.back()->countryNum = (int)(rand() * countryFileNum.size() / (1.0 + RAND_MAX));
							fm.back()->areaNum = (int)(rand() * countryFileNum[fm.back()->countryNum] / (1.0 + RAND_MAX));
							for (int j = 0;j < fm.size();j++){
								if (j != fm.size() - 1){
									if (fm.back()->countryNum == fm[j]->countryNum && fm.back()->areaNum == fm[j]->areaNum) duplication = true;
								}
							}
							if (fm.back()->countryNum == countryNum && fm.back()->areaNum == areaNum) duplication = true;
						}while (duplication);
						eventOn[i] = true;
					}
				//仲間増加
				}else if (EventType[i] == 1){
					for (int j = 0;j < PartyBossNum[EventNum[i]].size();j++){
						int chaNum = PartyBossNum[EventNum[i]][j];
						//主役キャラと一致した場合
						for (int k = 0;k < leadingCharaNum.size();k++){
							if (chaNum == leadingCharaNum[k]){
								if (k == 0) chaNum = 0;
								else if (k == 1) chaNum = 2;
								else if (k == 2) chaNum = 4;
								else if (k == 3) chaNum = 5;
							}
						}
						int chaNumBase = PartyBossNum[EventNum[i]][j];
						partyChara.push_back(new Human(
							hdcSurface,
							fcBoss->hdcColoredFace,
							hdcFaceMask,
							fcFollower->hdcColoredFace,
							hdcFollowerFaceMask,
							hdcBody,
							hdcBodyMask,
							fcBoss->facebmp,
							fcFollower->facebmp,
							bodybmp,
							fclt1Boss->hdcColoredFace,
							hdcFaceLeftturn1Mask,
							fclt1Boss->facebmp,
							fclt2Boss->hdcColoredFace,
							hdcFaceLeftturn2Mask,
							fclt2Boss->facebmp,
							fclt3Boss->hdcColoredFace,
							hdcFaceLeftturn3Mask,
							fclt3Boss->facebmp,
							fclt1Follower->hdcColoredFace,
							hdcFollowerFaceLeftturn1Mask,
							fclt1Follower->facebmp,
							fclt2Follower->hdcColoredFace,
							hdcFollowerFaceLeftturn2Mask,
							fclt2Follower->facebmp,
							fclt3Follower->hdcColoredFace,
							hdcFollowerFaceLeftturn3Mask,
							fclt3Follower->facebmp,
							CharaDataName[chaNum],		//キャラの名前
							NULL,		//入力値クラス
							0,  			//プレイヤーの識別
							0,  			//味方の識別
							CharaData[chaNum][4],  			//ＣＰＵ思考の識別
							CharaData[chaNum][0],	 			//顔の識別
							true,			//顔タイプ判定
							chaNum,	 			//キャラ番号
							true,			//ボス判定
							CharaData[chaNum][6],  			//所持金
							charX[0],					//キャラのx座標
							charY[0],					//キャラのy座標
							0.0,					//キャラのz座標
							topographyZ,		//地形情報
							1,				//キャラの向き 0:左、1:右
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 0),			//キャラのパンチ力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 1),			//キャラのキック力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 2),			//キャラの武器力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 3),			//キャラの投げ
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 4),			//キャラの素早さ
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 5),			//キャラのばね
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 6),			//キャラの防御力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 7),			//キャラの打たれ強さ
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力上限
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力上限
							SpecialData[chaNum],		//使える必殺技
							ClothesColor[CharaData[chaNum][7]],
							SkinColor[CharaData[chaNum][8]],
							LineColor[CharaData[chaNum][9]],
							EyeColor[CharaData[chaNum][10]],
							0			//バーの位置
						));
						for (int k = 144;k < partyChara.back()->status->special.size();k++){
							partyChara.back()->status->special[k] = 0;
							partyChara.back()->status->specialdefault[k] = 0;
						}
						partyComa.push_back(new COMAction(
							partyChara.back(),
							stg,			//地形
							ststcha[stg->colorType],		//文字
							spc[1],			//台詞データ
							COMDataName[partyChara.back()->status->COMdata],		//思考情報
							COMData[partyChara.back()->status->COMdata]		//思考情報
						));
					}
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
					eventOn[i] = true;
				//仲間直接増加
				}else if (EventType[i] == 3){
					int thisParty;
					for (int j = 0;j < chara.size();j++){
						if (chara[j]->status->party > 0 && chara[j]->status->loseOn){
							thisParty = chara[j]->status->party;
							//主役キャラと一致した場合
							int chaNum = PartyDirectBossNum[EventNum[i]];
							for (int k = 0;k < leadingCharaNum.size();k++){
								if (chaNum == leadingCharaNum[k]){
									if (k == 0) chaNum = 0;
									else if (k == 1) chaNum = 2;
									else if (k == 2) chaNum = 4;
									else if (k == 3) chaNum = 5;
								}
							}
							int chaNumBase = PartyDirectBossNum[EventNum[i]];
							partyChara.push_back(new Human(
								hdcSurface,
								fcBoss->hdcColoredFace,
								hdcFaceMask,
								fcFollower->hdcColoredFace,
								hdcFollowerFaceMask,
								hdcBody,
								hdcBodyMask,
								fcBoss->facebmp,
								fcFollower->facebmp,
								bodybmp,
								fclt1Boss->hdcColoredFace,
								hdcFaceLeftturn1Mask,
								fclt1Boss->facebmp,
								fclt2Boss->hdcColoredFace,
								hdcFaceLeftturn2Mask,
								fclt2Boss->facebmp,
								fclt3Boss->hdcColoredFace,
								hdcFaceLeftturn3Mask,
								fclt3Boss->facebmp,
								fclt1Follower->hdcColoredFace,
								hdcFollowerFaceLeftturn1Mask,
								fclt1Follower->facebmp,
								fclt2Follower->hdcColoredFace,
								hdcFollowerFaceLeftturn2Mask,
								fclt2Follower->facebmp,
								fclt3Follower->hdcColoredFace,
								hdcFollowerFaceLeftturn3Mask,
								fclt3Follower->facebmp,
								CharaDataName[chaNum],		//キャラの名前
								NULL,		//入力値クラス
								0,  			//プレイヤーの識別
								thisParty,  			//味方の識別
								CharaData[chaNum][4],  			//ＣＰＵ思考の識別
								CharaData[chaNum][0],	 			//顔の識別
								true,			//顔タイプ判定
								chaNum,	 			//キャラ番号
								true,			//ボス判定
								CharaData[chaNum][6],  			//所持金
								charX[0],					//キャラのx座標
								charY[0],					//キャラのy座標
								0.0,					//キャラのz座標
								topographyZ,		//地形情報
								1,				//キャラの向き 0:左、1:右
								cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 0),			//キャラのパンチ力
								cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 1),			//キャラのキック力
								cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 2),			//キャラの武器力
								cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 3),			//キャラの投げ
								cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 4),			//キャラの素早さ
								cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 5),			//キャラのばね
								cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 6),			//キャラの防御力
								cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 7),			//キャラの打たれ強さ
								cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力
								cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力上限
								cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力
								cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力上限
								SpecialData[chaNum],		//使える必殺技
								ClothesColor[CharaData[chaNum][7]],
								SkinColor[CharaData[chaNum][8]],
								LineColor[CharaData[chaNum][9]],
								EyeColor[CharaData[chaNum][10]],
								thisParty - 1			//バーの位置
							));
							for (int k = 144;k < partyChara.back()->status->special.size();k++){
								partyChara.back()->status->special[k] = 0;
								partyChara.back()->status->specialdefault[k] = 0;
							}
							partyComa.push_back(new COMAction(
								partyChara.back(),
								stg,			//地形
								ststcha[stg->colorType],		//文字
								spc[1],			//台詞データ
								COMDataName[partyChara.back()->status->COMdata],		//思考情報
								COMData[partyChara.back()->status->COMdata]		//思考情報
							));
							//キャラ入れ替え
							Status* partyTakeStatus;		//所持キャラ
							//ＣＰＵ思考除外
							vector<COMAction*>::iterator it3 = coma.begin();
							int k = 0;
							while (it3 != coma.end())  // 末尾要素まで
							{
								coma[k]->AreachangeReset(stg);
								if (coma[k]->chara->status->party == thisParty){
									coma.erase(it3);
								}else{
									++it3;                 // イテレータを１つ進める
									++k;
								}
							}
							//装備アイテム解除
							for (int k = 0;k < chara.size();k++){
								if (chara[k]->status->party == thisParty){
									for (int l = 0;l < chara[k]->status->partyStatus->equipment.size();l++){
										if (chara[k]->status->partyStatus->equipment[l] && chara[k]->status->partyStatus->item[l] != 151) il->Remove(chara[k]->status->partyStatus->item[l], chara[k]->status, specialEfficacy);
									}
									for (int l = 0;l < chara[k]->status->partyStatus->equipment.size();l++){
										if (chara[k]->status->partyStatus->equipment[l] && chara[k]->status->partyStatus->item[l] == 151) il->Remove(chara[k]->status->partyStatus->item[l], chara[k]->status, specialEfficacy);
									}
								}
							}
							//不要キャラ除外
							vector<Chara*>::iterator it2 = chara.begin();
							k = 0;
							while (it2 != chara.end())  // 末尾要素まで
							{
								if (chara[k]->status->takeStatus && chara[k]->status->takeStatus->party == thisParty){
									chara[k]->status->takeStatus = NULL;
								}
								if (chara[k]->status->sufferStatus && chara[k]->status->sufferStatus->party == thisParty){
									chara[k]->status->sufferStatus = NULL;
								}
								if (chara[k]->status->hitStatus && chara[k]->status->hitStatus->party == thisParty){
									chara[k]->status->hitStatus = NULL;
								}
								if (chara[k]->status->party == thisParty){
									partyTakeStatus = chara[k]->status->takeStatus;
									chara[k]->ShopReset(stg->topographyWidth, stg->topographyDepth);
									chara[k]->inpc = new Inputconvert();
									chara[k]->status->partyStatus = NULL;
									chara[k]->status->player = 0;
									chara[k]->status->party = 0;
									chara[k]->status->barPos = 0;
									chara.erase(it2);
								}else{
									++it2;                 // イテレータを１つ進める
									++k;
								}
							}
							//新規キャラ追加
							chara.push_back(partyChara.back());
							chara.back()->ShopReset(stg->topographyWidth, stg->topographyDepth);
							chara.back()->status->takeStatus = partyTakeStatus;
							if (chara.back()->status->takeStatus){
								chara.back()->status->takeWeaponType = partyTakeStatus->weaponType;
								chara.back()->status->takeType = 2;
								for (int k = 0;k < chara.size();k++){
									if (chara[k]->status == partyTakeStatus){
										chara[k]->status->holdStatus = chara.back()->status;
										chara[k]->status->hitType = 12;
										chara[k]->dsp->holdStatus = chara.back()->status;
									}
								}
							}
							chara.back()->status->partyStatus = partyStatus[thisParty - 1];
							if (thisParty <= playerNum){
								delete chara.back()->inpc;
								chara.back()->inpc = inpc[thisParty - 1];
								chara.back()->status->player = thisParty;
							}else{
								coma.push_back(partyComa.back());
								coma.back()->stg = stg;
								coma.back()->stcha = ststcha[stg->colorType];
								
								vector<SpeakChara*>::iterator it2 = spchal.begin();
								int k = 0;
								while (it2 != spchal.end())  // 末尾要素まで
								{
									delete spchal[k];
									spchal.erase(it2);
								}
								string str;
								string strr;
								str = coma.back()->chara->status->charaName;
								strr = "「";
								str.append(strr);		//文字を保存
								strr = coma.back()->spc->speechString[PartyDirectSpeechNum[EventNum[i]]];
								str.append(strr);		//文字を保存
								int point = str.find("○○○○○", 0);
								if (point != string::npos) str.replace(point, 10, coma.back()->chara->status->charaName);
								point = str.find("△△△△△", 0);
								if (point != string::npos){
									int player1;
									for (int h = 0;h < chara.size();h++){
										if (chara[h]->status->player == 1) player1 = h;
									}
									str.replace(point, 10, chara[player1]->status->charaName);
								}
								point = str.find("-", 0);
								if (point != string::npos){
									strr = "　";
									for (int h = 0;h < coma.back()->chara->status->charaName.size();h += 2){
										strr.append("　");
									}
									strr.append(str.substr(point + 1, str.size()));
									str = str.substr(0, point);
								}else{
									strr = "";
								}
								spchal.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
								if (PartyDirectSpeechNum[EventNum[i]] >= 36){
									char spcChar[100];
									WCHAR spcWChar[100];
									memset(spcChar, 0, sizeof spcChar);
									memset(spcWChar, 0, sizeof spcWChar);
									sprintf(spcChar, "Sounds/serifu%d.wav", PartyDirectSpeechNum[EventNum[i]]);
								//	MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
									speechSound[PartyDirectSpeechNum[EventNum[i]]] = new EffectSound((LPSTR)spcChar, false);
								}
								speechSound[PartyDirectSpeechNum[EventNum[i]]]->play(false);
								speakCount[0] = 500 / (speakSpeed + 1);
							}
							//バー情報受け渡し
							for (int k = 0;k < chara.size();k++){
								chara[k]->Recieve(cs[stg->colorType]->hdcColoredConsum, cs.back()->hdcColoredConsum, consumbmp, dm->hdcDamage, dm->hdcDamageMask, dm->damagebmp);
							}
							//装備アイテム反映
							for (int k = 0;k < chara.size();k++){
								if (chara[k]->status->party == thisParty){
									for (int l = 0;l < chara[k]->status->partyStatus->item.size();l++){
										if (chara[k]->status->partyStatus->equipment[l] && chara[k]->status->partyStatus->item[l] == 151) il->Efficacy(enemyStatusOn, chara[k]->status->partyStatus->item[l], chara[k]->status, specialEfficacy);
									}
									for (int l = 0;l < chara[k]->status->partyStatus->equipment.size();l++){
										if (chara[k]->status->partyStatus->equipment[l]) il->Efficacy(enemyStatusOn, chara[k]->status->partyStatus->item[l], chara[k]->status, specialEfficacy);
									}
								}
								if (chara[k]->status->eStatus > chara[k]->status->eMStatus) chara[k]->status->eStatus = chara[k]->status->eMStatus;
								if (chara[k]->status->sStatus > chara[k]->status->sMStatus) chara[k]->status->sStatus = chara[k]->status->sMStatus;
							}
							//仲間配置
							chara.back()->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
							if (playerNum == 1){
								int areaXOA;
								for (int k = 0;k < chara.size();k++){
									if (chara[k]->status->player == 1) areaXOA = chara[k]->status->areaXOA;
								}
								FollowerPointX.clear();
								for (int k = 0;k < stg->FollowerAreaX.size();k++){
									if (stg->FollowerAreaX[k] - stg->outsideLeft >= (int)((-backX + 640.0) / 16.0) || stg->FollowerAreaWidth[k] - stg->outsideLeft <= (int)(-backX / 16.0)){
										FollowerPointX.push_back(k);
									}
								}
								if (FollowerPointX.size() > 0){
									rnd = (int)(rand() * FollowerPointX.size() / (1.0 + RAND_MAX));
									stg->FollowerPointReset(chara.back()->status, FollowerPointX[rnd]);
								}else{
									int FollowerX = 0;
									int FollowerPoint = 0;
									for (int k = 0;k < stg->FollowerAreaX.size();k++){
										if (abs((stg->FollowerAreaWidth[k] + stg->FollowerAreaX[k]) / 2 - areaXOA) > FollowerX){
											FollowerX = abs((stg->FollowerAreaWidth[k] + stg->FollowerAreaX[k]) / 2 - areaXOA);
											FollowerPoint = i;
										}
									}
									stg->FollowerPointReset(chara.back()->status, FollowerPoint);
								}
							}else{
								FollowerPointX.clear();
								for (int k = 0;k < stg->FollowerAreaX.size();k++){
									if (stg->FollowerAreaX[k] - stg->outsideLeft >= (int)((-backX + 640.0) / 16.0) || stg->FollowerAreaWidth[k] - stg->outsideLeft <= (int)(-backX / 16.0)){
										FollowerPointX.push_back(k);
									}
								}
								if (FollowerPointX.size() > 0){
									rnd = (int)(rand() * FollowerPointX.size() / (1.0 + RAND_MAX));
									stg->FollowerPointReset(chara.back()->status, FollowerPointX[rnd]);
								}else{
									rnd = (int)(rand() * stg->FollowerAreaX.size() / (1.0 + RAND_MAX));
									stg->FollowerPointReset(chara.back()->status, rnd);
								}
							}
							for (int k = 0;k < OutputYesSwitch[i].size();k++){
								if (OutputYesSwitch[i][j] >= eventSwitch.size()){
									for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
										eventSwitch.push_back(false);
									}
								}
								eventSwitch[OutputYesSwitch[i][k]] = true;
							}
							eventOn[i] = true;
							break;
						}
					}
				//一定時間後発生
				}else if (EventType[i] == 5){
					timeEvent.push_back(i);
					eventTime = 54000;
					eventOn[i] = true;
				//仲間離脱
				}else if (EventType[i] == 6){
					bool leaveOn = true;
					for (int j = 0;j < chara.size();j++){
						if (chara[j]->status->party > 0 && chara[j]->status->chaNum == LeaveBossNum[EventNum[i]]) leaveOn = false;
					}
					if (leaveOn){
						for (int j = 0;j < partyChara.size();j++){
							if (partyChara[j]->status->chaNum == LeaveBossNum[EventNum[i]]){
								outChara.push_back(partyChara[j]);
							}
						}
						for (int j = 0;j < partyComa.size();j++){
							if (partyComa[j]->chara->status->chaNum == LeaveBossNum[EventNum[i]]){
								outComa.push_back(partyComa[j]);
							}
						}
						vector<Chara*>::iterator it2 = partyChara.begin();
						int j = 0;
						while (it2 != partyChara.end()){
							if (partyChara[j]->status->chaNum == LeaveBossNum[EventNum[i]]){
								partyChara.erase(it2);
							}else{
								++it2;                 // イテレータを１つ進める
								++j;
							}
						}
						vector<COMAction*>::iterator it3 = partyComa.begin();
						j = 0;
						while (it3 != partyComa.end()){
							if (partyComa[j]->chara->status->chaNum == LeaveBossNum[EventNum[i]]){
								partyComa.erase(it3);
							}else{
								++it3;                 // イテレータを１つ進める
								++j;
							}
						}
						for (int j = 0;j < OutputYesSwitch[i].size();j++){
							if (OutputYesSwitch[i][j] >= eventSwitch.size()){
								for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
									eventSwitch.push_back(false);
								}
							}
							eventSwitch[OutputYesSwitch[i][j]] = true;
						}
						eventOn[i] = true;
					}
				//出現済み一家削除
				}else if (EventType[i] == 7){
					for (int j = 0;j < fm.size();j++){
						if (EventNum[i] == fm[j]->EventNum) fm[j]->deleteCall = true;
					}
					eventOn[i] = true;
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
				//スイッチイベント未化自済化
				}else if (EventType[i] == 8){
					eventOn[EventNum[i]] = false;
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = false;
					}
					for (int j = 0;j < OutputNoSwitch[i].size();j++){
						if (OutputNoSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputNoSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputNoSwitch[i][j]] = true;
					}
					eventOn[i] = true;
				//スイッチイベント未化自未化
				}else if (EventType[i] == 9){
					eventOn[EventNum[i]] = false;
					for (int j = 0;j < InputSwitch[i].size();j++){
						if (InputSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= InputSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[InputSwitch[i][j]] = false;
					}
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
				//スイッチイベント済化自済化
				}else if (EventType[i] == 10){
					eventOn[EventNum[i]] = true;
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
					eventOn[i] = true;
				//スイッチイベント済化自未化
				}else if (EventType[i] == 11){
					eventOn[EventNum[i]] = true;
					for (int j = 0;j < InputSwitch[i].size();j++){
						if (InputSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= InputSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[InputSwitch[i][j]] = false;
					}
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
				//仲間復帰
				}else if (EventType[i] == 12){
					for (int j = 0;j < outChara.size();j++){
						if (outChara[j]->status->chaNum == ComebackBossNum[EventNum[i]]){
							partyChara.push_back(outChara[j]);
						}
					}
					for (int j = 0;j < outComa.size();j++){
						if (outComa[j]->chara->status->chaNum == ComebackBossNum[EventNum[i]]){
							partyComa.push_back(outComa[j]);
						}
					}
					vector<Chara*>::iterator it2 = outChara.begin();
					int j = 0;
					while (it2 != outChara.end()){
						if (outChara[j]->status->chaNum == ComebackBossNum[EventNum[i]]){
							outChara.erase(it2);
						}else{
							++it2;                 // イテレータを１つ進める
							++j;
						}
					}
					vector<COMAction*>::iterator it3 = outComa.begin();
					j = 0;
					while (it3 != outComa.end()){
						if (outComa[j]->chara->status->chaNum == ComebackBossNum[EventNum[i]]){
							outComa.erase(it3);
						}else{
							++it3;                 // イテレータを１つ進める
							++j;
						}
					}
					eventOn[i] = true;
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
				//ショップ変化
				}else if (EventType[i] == 13){
					if (EventNum[i] == 0){	//賭場使用可
						gambleOn = true;
					}
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
					eventOn[i] = true;
				//マップ変化
				}else if (EventType[i] == 14){
					specialCountry.push_back(ChangeCountry[EventNum[i]]);
					specialArea.push_back(ChangeArea[EventNum[i]]);
					mapProperty.push_back(MapProperty[EventNum[i]]);
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
					eventOn[i] = true;
				//マップランダム化
				}else if (EventType[i] == 16){
					if (EventNum[i] < mapProperty.size() && mapProperty[EventNum[i]] != 0){
						mapProperty[EventNum[i]] = 2;
						for (int j = 0;j < OutputYesSwitch[i].size();j++){
							if (OutputYesSwitch[i][j] >= eventSwitch.size()){
								for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
									eventSwitch.push_back(false);
								}
							}
							eventSwitch[OutputYesSwitch[i][j]] = true;
						}
						eventOn[i] = true;
					}
				//アイテム入手
				}else if (EventType[i] == 17){
					bool itemOn = false;
					for (int k = 0;k < playerNum + COMNum;k++){
						for (int j = 0;j < chara.size();j++){
							if (chara[j]->status->party == k + 1){
								if (chara[j]->status->partyStatus->item.size() < 16){
									chara[j]->status->partyStatus->item.push_back(ItemEvent[EventNum[i]]);
									chara[j]->status->partyStatus->equipment.push_back(false);
									itemOn = true;
									break;
								}
							}
						}
						if (itemOn) break; 
					}
					if (!itemOn){	//金品預りに送る
						for (int j = 0;j < chara.size();j++){
							if (chara[j]->status->party == 1){
								chara[j]->status->partyStatus->putItem.push_back(ItemEvent[EventNum[i]]);
								break;
							}
						}
					}
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
					eventOn[i] = true;
				//必殺技習得
				}else if (EventType[i] == 18){
					if (SpecialEvent[EventNum[i]] < 144){
						for (int k = 0;k < playerNum + COMNum;k++){
							for (int j = 0;j < chara.size();j++){
								if (chara[j]->status->party == k + 1){
									if (chara[j]->status->specialdefault[SpecialEvent[EventNum[i]]] == 0){
										chara[j]->status->special[SpecialEvent[EventNum[i]]] = 1;
										chara[j]->status->specialdefault[SpecialEvent[EventNum[i]]] = 1;
									}
								}
							}
						}
					}
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
					eventOn[i] = true;
				//さんきち離脱
				}else if (EventType[i] == 19){
					sankichileaveOn = true;
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
					eventOn[i] = true;
				//エンディング
				}else if (EventType[i] == 20){
					endingOn = true;
					//一家削除処理
					for (int j = 0;j < fm.size();j++){
						delete fm[j];
					}
					fm.clear();
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
					eventOn[i] = true;
				//お琴解放
				}else if (EventType[i] == 21){
					if (EventNum[i] == 0){	//お琴予想参加
						battleOkotoOn = true;
					}
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
					eventOn[i] = true;
				}
			}
		}
		}
	}
	}

if (0){
}
						
	//敵キャラ出現
	int followerNum = 0;
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->weaponType == 1 && chara[i]->status->party <= 0) followerNum++;
	}
	bool fmOn = false;
	for (int i = 0;i < fm.size();i++){
		if (duelOn){
		}else if (fm[i]->countryNum == countryNum && fm[i]->areaNum == areaNum){
			fmOn = true;
			for (int j = 0;j < enemyAppear - followerNum;j++){
				followerYetNum.clear();
				if (fm[i]->familyNum >= 0 && !bossOn){
					if (secondFollower == 0 && followerEndNum.size() < 4){
						for (int k = 0;k < 10;k++){
							bool followerOn = false;
							for (int h = 0;h < followerEndNum.size();h++){
								if (followerEndNum[h] == k) followerOn = true;
							}
							if (!followerOn) followerYetNum.push_back(k);
						}
					}else if (secondFollower >= 1 && followerEndNum.size() < 10){
						for (int k = 0;k < 10;k++){
							bool followerOn = false;
							for (int h = 0;h < followerEndNum.size();h++){
								if (followerEndNum[h] == k) followerOn = true;
							}
							if (!followerOn) followerYetNum.push_back(k);
						}
					}else if (secondFollower == 2){
						if (followerEndNum.size() < 20){
							for (int k = 10;k < 20;k++){
								bool followerOn = false;
								for (int h = 0;h < followerEndNum.size();h++){
									if (followerEndNum[h] == k) followerOn = true;
								}
								if (!followerOn) followerYetNum.push_back(k);
							}
						}
					}
				}
				if (followerYetNum.size() > 0){
					rnd = (int)(rand() * followerYetNum.size() / (1.0 + RAND_MAX));
					followerEndNum.push_back(followerYetNum[rnd]);
					//敵番号処理
					int enemyPartyNum = -1;
					while (true){
						bool enemyPartyOn = false;
						for (int k = 0;k < chara.size();k++){
							if (chara[k]->status->party == enemyPartyNum) enemyPartyOn = true;
						}
						if (!enemyPartyOn) break;
						enemyPartyNum--;
					}
					SpecialDataEmpty.clear();
					chara.push_back(new Human(
						hdcSurface,
						fcBoss->hdcColoredFace,
						hdcFaceMask,
						fcFollower->hdcColoredFace,
						hdcFollowerFaceMask,
						hdcBody,
						hdcBodyMask,
						fcBoss->facebmp,
						fcFollower->facebmp,
						bodybmp,
						fclt1Boss->hdcColoredFace,
						hdcFaceLeftturn1Mask,
						fclt1Boss->facebmp,
						fclt2Boss->hdcColoredFace,
						hdcFaceLeftturn2Mask,
						fclt2Boss->facebmp,
						fclt3Boss->hdcColoredFace,
						hdcFaceLeftturn3Mask,
						fclt3Boss->facebmp,
						fclt1Follower->hdcColoredFace,
						hdcFollowerFaceLeftturn1Mask,
						fclt1Follower->facebmp,
						fclt2Follower->hdcColoredFace,
						hdcFollowerFaceLeftturn2Mask,
						fclt2Follower->facebmp,
						fclt3Follower->hdcColoredFace,
						hdcFollowerFaceLeftturn3Mask,
						fclt3Follower->facebmp,
						FollowerDataName[fm[i]->familyNum][followerYetNum[rnd]],		//キャラの名前
						NULL,		//入力値クラス
						0,  			//プレイヤーの識別
						enemyPartyNum,  			//味方の識別
						FamilyData[fm[i]->familyNum][2],  			//ＣＰＵ思考の識別
						followerYetNum[rnd],	 			//顔の識別
						false,			//顔タイプ判定
						-1,	 			//キャラ番号
						false,			//ボス判定
						FamilyData[fm[i]->familyNum][3],  			//所持金
						charX[0],					//キャラのx座標
						charY[0],					//キャラのy座標
						0.0,					//キャラのz座標
						topographyZ,		//地形情報
						1,				//キャラの向き 0:左、1:右
						cas->StatusVal(FamilyData[fm[i]->familyNum][0], followerYetNum[rnd], FamilyData[fm[i]->familyNum][1], 0),			//キャラのパンチ力
						cas->StatusVal(FamilyData[fm[i]->familyNum][0], followerYetNum[rnd], FamilyData[fm[i]->familyNum][1], 1),			//キャラのキック力
						cas->StatusVal(FamilyData[fm[i]->familyNum][0], followerYetNum[rnd], FamilyData[fm[i]->familyNum][1], 2),			//キャラの武器力
						cas->StatusVal(FamilyData[fm[i]->familyNum][0], followerYetNum[rnd], FamilyData[fm[i]->familyNum][1], 3),			//キャラの投げ
						cas->StatusVal(FamilyData[fm[i]->familyNum][0], followerYetNum[rnd], FamilyData[fm[i]->familyNum][1], 4),			//キャラの素早さ
						cas->StatusVal(FamilyData[fm[i]->familyNum][0], followerYetNum[rnd], FamilyData[fm[i]->familyNum][1], 5),			//キャラのばね
						cas->StatusVal(FamilyData[fm[i]->familyNum][0], followerYetNum[rnd], FamilyData[fm[i]->familyNum][1], 6),			//キャラの防御力
						cas->StatusVal(FamilyData[fm[i]->familyNum][0], followerYetNum[rnd], FamilyData[fm[i]->familyNum][1], 7),			//キャラの打たれ強さ
						cas->StatusVal(FamilyData[fm[i]->familyNum][0], followerYetNum[rnd], FamilyData[fm[i]->familyNum][1], 8),			//キャラの気力
						cas->StatusVal(FamilyData[fm[i]->familyNum][0], followerYetNum[rnd], FamilyData[fm[i]->familyNum][1], 8),			//キャラの気力上限
						cas->StatusVal(FamilyData[fm[i]->familyNum][0], followerYetNum[rnd], FamilyData[fm[i]->familyNum][1], 9),			//キャラの体力
						cas->StatusVal(FamilyData[fm[i]->familyNum][0], followerYetNum[rnd], FamilyData[fm[i]->familyNum][1], 9),			//キャラの体力上限
						SpecialDataEmpty,		//使える必殺技
						ClothesColor[FamilyData[fm[i]->familyNum][4]],
						SkinColor[FamilyData[fm[i]->familyNum][5]],
						LineColor[FamilyData[fm[i]->familyNum][6]],
						EyeColor[FamilyData[fm[i]->familyNum][7]],
						3 - enemyPartyNum			//バーの位置
					));
					//ちょむずでランダムに必殺技を使う
					if (difficulty == 6){
						rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
						if (rnd == 0){
							rnd = (int)(rand() * 144 / (1.0 + RAND_MAX));
							chara.back()->status->special[rnd] = 2;
							chara.back()->status->specialdefault[rnd] = 2;
						}
					}
					//バー情報受け渡し
					chara.back()->Recieve(cs[stg->colorType]->hdcColoredConsum, cs.back()->hdcColoredConsum, consumbmp, dm->hdcDamage, dm->hdcDamageMask, dm->damagebmp);
					//雑魚配置
					chara.back()->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
					if (areachangeInitOn){
						rnd = (int)(rand() * stg->FollowerAreaX.size() / (1.0 + RAND_MAX));
						stg->FollowerPointReset(chara.back()->status, rnd);
						FollowerPointX.clear();
						for (int k = 0;k < stg->FollowerAreaX.size();k++){
							if (stg->FollowerAreaX[k] < stg->topographyWidth - stg->outsideLeft && stg->FollowerAreaWidth[k] > stg->outsideLeft){
								FollowerPointX.push_back(k);
							}
						}
						rnd = (int)(rand() * FollowerPointX.size() / (1.0 + RAND_MAX));
						if (!FollowerPointX.empty()) stg->FollowerPointReset(chara.back()->status, FollowerPointX[rnd]);
					}else{
						if (playerNum == 1){
							int areaXOA;
							for (int k = 0;k < chara.size();k++){
								if (chara[k]->status->player == 1) areaXOA = chara[k]->status->areaXOA;
							}
							FollowerPointX.clear();
							for (int k = 0;k < stg->FollowerAreaX.size();k++){
								if (stg->FollowerAreaX[k] - stg->outsideLeft >= (int)((-backX + 640.0) / 16.0) || stg->FollowerAreaWidth[k] - stg->outsideLeft <= (int)(-backX / 16.0)){
									FollowerPointX.push_back(k);
								}
							}
							if (FollowerPointX.size() > 0){
								rnd = (int)(rand() * FollowerPointX.size() / (1.0 + RAND_MAX));
								stg->FollowerPointReset(chara.back()->status, FollowerPointX[rnd]);
							}else{
								int FollowerX = 0;
								int FollowerPoint = 0;
								for (int k = 0;k < stg->FollowerAreaX.size();k++){
									if (abs((stg->FollowerAreaWidth[k] + stg->FollowerAreaX[k]) / 2 - areaXOA) > FollowerX){
										FollowerX = abs((stg->FollowerAreaWidth[k] + stg->FollowerAreaX[k]) / 2 - areaXOA);
										FollowerPoint = k;
									}
								}
								stg->FollowerPointReset(chara.back()->status, FollowerPoint);
							}
						}else{
							FollowerPointX.clear();
							for (int k = 0;k < stg->FollowerAreaX.size();k++){
								if (stg->FollowerAreaX[k] - stg->outsideLeft >= (int)((-backX + 640.0) / 16.0) || stg->FollowerAreaWidth[k] - stg->outsideLeft <= (int)(-backX / 16.0)){
									FollowerPointX.push_back(k);
								}
							}
							if (FollowerPointX.size() > 0){
								rnd = (int)(rand() * FollowerPointX.size() / (1.0 + RAND_MAX));
								stg->FollowerPointReset(chara.back()->status, FollowerPointX[rnd]);
							}else{
								rnd = (int)(rand() * stg->FollowerAreaX.size() / (1.0 + RAND_MAX));
								stg->FollowerPointReset(chara.back()->status, rnd);
							}
						}
					}
					coma.push_back(new COMAction(
						chara.back(),
						stg,			//地形
						ststcha[stg->colorType],		//文字
						spc[1],			//台詞データ
						COMDataName[chara.back()->status->COMdata],		//思考情報
						COMData[chara.back()->status->COMdata]		//思考情報
					));
					coma.back()->WeaponBring();
				}
			}
			//ボス出現
			if (!bossOn && followerYetNum.size() == 0 && bossAlive.empty()){
				bool followerOn = false;
				for (int j = 0;j < chara.size();j++){
					if (chara[j]->status->party < 0) followerOn = true;
				}
				if (!followerOn){
					for (int h = 0;h < fm[i]->BossNum.size();h++){
						int enemyPartyNum = -1;
						//ボスセリフ取得
						bossLoseSpeech.resize(fm[i]->BossNum.size());
						for (int k = 0;k < bossLoseSpeech.size();k++){
							for (int g = 0;g < fm[i]->LoseSpeech.size();g++){
								if (fm[i]->LoseSpeech[g] % 10 == k){
									bossLoseSpeech[k] = g;
									break;
								}
							}
						}
						for (int k = 0;k < fm[i]->BossNum.size();k++){
							bossConfirmSpeech.push_back(-1);
						}
						for (int k = 0;k < bossConfirmSpeech.size();k++){
							for (int g = 0;g < fm[i]->ConfirmSpeech.size();g++){
								if (fm[i]->ConfirmSpeech[g] % 10 == k){
									bossConfirmSpeech[k] = g;
									break;
								}
							}
						}
						bossYesSpeech.resize(fm[i]->BossNum.size());
						for (int k = 0;k < bossYesSpeech.size();k++){
							for (int g = 0;g < fm[i]->YesSpeech.size();g++){
								if (fm[i]->YesSpeech[g] % 10 == k){
									bossYesSpeech[k] = g;
									break;
								}
							}
						}
						bossNoSpeech.resize(fm[i]->BossNum.size());
						for (int k = 0;k < bossNoSpeech.size();k++){
							for (int g = 0;g < fm[i]->NoSpeech.size();g++){
								if (fm[i]->NoSpeech[g] % 10 == k){
									bossNoSpeech[k] = g;
									break;
								}
							}
						}
						bossWinSpeech.resize(fm[i]->BossNum.size());
						for (int k = 0;k < bossWinSpeech.size();k++){
							for (int g = 0;g < fm[i]->WinSpeech.size();g++){
								if (fm[i]->WinSpeech[g] % 10 == k){
									bossWinSpeech[k] = g;
									break;
								}
							}
						}
						for (int k = 0;k < fm[i]->BossNum.size();k++){
							bossSelectSpeech.push_back(-1);
						}
						for (int k = 0;k < bossSelectSpeech.size();k++){
							for (int g = 0;g < fm[i]->SelectSpeech.size();g++){
								if (fm[i]->SelectSpeech[g] % 10 == k){
									bossSelectSpeech[k] = g;
									break;
								}
							}
						}
						for (int k = 0;k < fm[i]->BossNum.size();k++){
							bossSpeechFlow.push_back(0);
						}
						bossYesNo = true;
						//ボス表示番号
						while (true){
							bool enemyPartyOn = false;
							for (int k = 0;k < chara.size();k++){
								if (chara[k]->status->party == enemyPartyNum) enemyPartyOn = true;
							}
							if (!enemyPartyOn) break;
							enemyPartyNum--;
						}
						int chaNum = fm[i]->BossNum[h];
						//主役キャラと一致した場合
						for (int k = 0;k < leadingCharaNum.size();k++){
							if (chaNum == leadingCharaNum[k]){
								if (k == 0) chaNum = 0;
								else if (k == 1) chaNum = 2;
								else if (k == 2) chaNum = 4;
								else if (k == 3) chaNum = 5;
							}
						}
						int chaNumBase = fm[i]->BossNum[h];
						chara.push_back(new Human(
							hdcSurface,
							fcBoss->hdcColoredFace,
							hdcFaceMask,
							fcFollower->hdcColoredFace,
							hdcFollowerFaceMask,
							hdcBody,
							hdcBodyMask,
							fcBoss->facebmp,
							fcFollower->facebmp,
							bodybmp,
							fclt1Boss->hdcColoredFace,
							hdcFaceLeftturn1Mask,
							fclt1Boss->facebmp,
							fclt2Boss->hdcColoredFace,
							hdcFaceLeftturn2Mask,
							fclt2Boss->facebmp,
							fclt3Boss->hdcColoredFace,
							hdcFaceLeftturn3Mask,
							fclt3Boss->facebmp,
							fclt1Follower->hdcColoredFace,
							hdcFollowerFaceLeftturn1Mask,
							fclt1Follower->facebmp,
							fclt2Follower->hdcColoredFace,
							hdcFollowerFaceLeftturn2Mask,
							fclt2Follower->facebmp,
							fclt3Follower->hdcColoredFace,
							hdcFollowerFaceLeftturn3Mask,
							fclt3Follower->facebmp,
							CharaDataName[chaNum],		//キャラの名前
							NULL,		//入力値クラス
							0,  			//プレイヤーの識別
							enemyPartyNum,  			//味方の識別
							CharaData[chaNum][4],  			//ＣＰＵ思考の識別
							CharaData[chaNum][0],	 			//顔の識別
							true,			//顔タイプ判定
							chaNum,	 			//キャラ番号
							true,			//ボス判定
							CharaData[chaNum][6],  			//ＣＰＵ思考の識別
							charX[0],					//キャラのx座標
							charY[0],					//キャラのy座標
							0.0,					//キャラのz座標
							topographyZ,		//地形情報
							1,				//キャラの向き 0:左、1:右
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 0),			//キャラのパンチ力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 1),			//キャラのキック力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 2),			//キャラの武器力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 3),			//キャラの投げ
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 4),			//キャラの素早さ
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 5),			//キャラのばね
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 6),			//キャラの防御力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 7),			//キャラの打たれ強さ
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力上限
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力上限
							SpecialData[chaNum],		//使える必殺技
							ClothesColor[CharaData[chaNum][7]],
							SkinColor[CharaData[chaNum][8]],
							LineColor[CharaData[chaNum][9]],
							EyeColor[CharaData[chaNum][10]],
							3 - enemyPartyNum			//バーの位置
						));
						//アイテム装備
						for (int k = 0;k < EquipData[chaNum].size() + HardEquipData[chaNum].size();k++){
							if (k >= EquipData[chaNum].size() && difficulty <= 3) break;
							int equipNum;
							if (k < EquipData[chaNum].size()) equipNum = EquipData[chaNum][k];
							else equipNum = HardEquipData[chaNum][k - EquipData[chaNum].size()];
							if (equipNum == 0) chara.back()->status->snowCleatOn = true;
							else if (equipNum == 1) chara.back()->status->spikeCleatOn = true;
							else if (equipNum == 2) chara.back()->status->camelCleatOn = true;
							else if (equipNum == 3) chara.back()->status->kappaCleatOn = true;
							else if (equipNum == 4) chara.back()->status->airFreeOn = true;
							else if (equipNum == 5) chara.back()->status->magicRecoverOn = true;
							else if (equipNum == 6) chara.back()->status->merikenOn = true;
							else if (equipNum == 7) chara.back()->status->stickOn = true;
							else if (equipNum == 8) chara.back()->status->yawaraOn = true;
							else if (equipNum == 9) chara.back()->status->coolerOn = true;
							else if (equipNum == 10) chara.back()->status->drainOn = true;
							else if (equipNum == 11) chara.back()->status->thornOn = true;
							else if (equipNum == 12) chara.back()->status->criticalOn = true;
							else if (equipNum == 13) chara.back()->status->kungfuOn = true;
							else if (equipNum == 14) chara.back()->status->paralyzeOn = true;
							else if (equipNum == 15) chara.back()->status->tenguOn = true;
							else if (equipNum == 16) chara.back()->status->goddessOn = true;
							else if (equipNum == 17) chara.back()->status->tumbleOn = true;
							else if (equipNum == 18) chara.back()->status->slipperyOn = true;
							else if (equipNum == 19) chara.back()->status->specialMasterOn = true;
							else if (equipNum == 20) chara.back()->status->yamadaScrollOn = true;
							else if (equipNum == 21) chara.back()->status->carelessOn = true;
							else if (equipNum == 22) chara.back()->status->ironOn = true;
							else if (equipNum == 23) chara.back()->status->sankichiOn = true;
							else if (equipNum == 24) chara.back()->status->blowOn = true;
							else if (equipNum == 25) chara.back()->status->bomberOn = true;
							else if (equipNum == 26) chara.back()->status->malevolentOn = true;
							else if (equipNum == 27) chara.back()->status->wrathOn = true;
							else if (equipNum == 28) chara.back()->status->reverseOn = true;
							else if (equipNum == 29) chara.back()->status->staggerOn = true;
							else if (equipNum == 30) chara.back()->status->reduceOn = true;
							else if (equipNum == 31) chara.back()->status->firepowerOn = true;
							else if (equipNum == 32) chara.back()->status->lightOn = true;
							else if (equipNum == 33) chara.back()->status->patienceOn = true;
							else if (equipNum == 34) chara.back()->status->zantetsuOn = true;
							else if (equipNum == 35) chara.back()->status->firefightOn = true;
							else if (equipNum == 36) chara.back()->status->medusaOn = true;
							else if (equipNum == 37) chara.back()->status->elbowOn = true;
							else if (equipNum == 38) chara.back()->status->venomOn = true;
							else if (equipNum == 39) chara.back()->status->cancelOn = true;
						}
						//バー情報受け渡し
						chara.back()->Recieve(cs[stg->colorType]->hdcColoredConsum, cs.back()->hdcColoredConsum, consumbmp, dm->hdcDamage, dm->hdcDamageMask, dm->damagebmp);
						chara.back()->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
//						if (chara.back()->status->party >= 1){
//							chara.back()->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
//							stg->StandPointReset(chara.back()->status, nextPoint);
//						}
						if (fm[i]->BattleNum[h] == 1) chara.back()->status->talkOn = true;
						//配置
						int thisBossPoint = 0;
						for (int k = 0;k < stg->BossPointX.size();k++){
							if (abs(stg->BossPointX[k][0] - stg->outsideLeft - (int)((-bk->status->screenX + 304.0) / 16.0)) > abs(stg->BossPointX[thisBossPoint][0] - stg->outsideLeft - (int)((-bk->status->screenX + 304.0) / 16.0))){
								thisBossPoint = k;
							}
						}
						stg->BossPointReset(chara.back()->status, thisBossPoint);
						coma.push_back(new COMAction(
							chara.back(),
							stg,			//地形
							ststcha[stg->colorType],		//文字
							spc[1],			//台詞データ
							COMDataName[chara.back()->status->COMdata],		//思考情報
							COMData[chara.back()->status->COMdata]		//思考情報
						));
						coma.back()->WeaponBring();
						chara.back()->status->battleOff = true;
						bossAlive.push_back(true);
					}
					bossOn = true;
					//ボスＢＧＭ
					bgms[0]->resetstop();
					bgms[1]->play(true);
					//対面セリフ処理
					SpeechEnd = 0;
					advertisementOn = true;
					if (fm[i]->meetOn) fm[i]->speechNum = 2;
					else fm[i]->speechNum = 1;
				}
			}
			if (bossOn){
				//対面状態へ移行
				if (advertisementOn){
					bool speechOn = true;
					for (int j = 0;j < chara.size();j++){
						if (chara[j]->status->party < 0 && 
						(chara[j]->status->screenX <= 0.0 || chara[j]->status->screenX >= 608.0)){
							speechOn = false;
						}
					}
					if (speechOn) Menu = 30;
				}
				//やられ処理
				for (int j = 0;j < chara.size();j++){
					if (chara[j]->status->party < 0 && chara[j]->status->hitType == 26){
						SpeechNum.clear();
						if (bossSpeechFlow[-1 - chara[j]->status->party] == 0){	//やられ
							for (int k = 0;k < fm[i]->LoseSpeech.size();k++){
								if (fm[i]->LoseSpeech[k] % 10 == -1 - chara[j]->status->party) SpeechNum.push_back(k);
							}
						}else if (bossSpeechFlow[-1 - chara[j]->status->party] == 1){	//確認
							for (int k = 0;k < fm[i]->ConfirmSpeech.size();k++){
								if (fm[i]->ConfirmSpeech[k] % 10 == -1 - chara[j]->status->party) SpeechNum.push_back(k);
							}
						}else if (bossSpeechFlow[-1 - chara[j]->status->party] == 2){	//肯定
							for (int k = 0;k < fm[i]->YesSpeech.size();k++){
								if (fm[i]->YesSpeech[k] % 10 == -1 - chara[j]->status->party) SpeechNum.push_back(k);
							}
						}else if (bossSpeechFlow[-1 - chara[j]->status->party] == 3){	//否定
							for (int k = 0;k < fm[i]->NoSpeech.size();k++){
								if (fm[i]->NoSpeech[k] % 10 == -1 - chara[j]->status->party) SpeechNum.push_back(k);
							}
						}
						bool speechOn = true;
						for (int k = 0;k < spchas.size();k++){
							if (spchas[k]) speechOn = false;
						}
						//セリフ発生
						if (spchal.empty() && speechOn){
							if (bossSpeechFlow[-1 - chara[j]->status->party] == 0){	//やられ
								if (!SpeechNum.empty() && bossLoseSpeech[-1 - chara[j]->status->party] <= SpeechNum.back() && bossLoseSpeech[-1 - chara[j]->status->party] >= 0){
									string str;
									string strr;
									int chaNum = fm[i]->BossNum[-1 - chara[j]->status->party];
									//主役キャラと一致した場合
									for (int k = 0;k < leadingCharaNum.size();k++){
										if (chaNum == leadingCharaNum[k]){
											if (k == 0) chaNum = 0;
											else if (k == 1) chaNum = 2;
											else if (k == 2) chaNum = 4;
											else if (k == 3) chaNum = 5;
										}
									}
									str = CharaDataName[chaNum];
									strr = "「";
									str.append(strr);		//文字を保存
									strr = fm[i]->spc->speechString[fm[i]->LoseSpeech[bossLoseSpeech[-1 - chara[j]->status->party]] / 10];
									str.append(strr);		//文字を保存
									int point = str.find("○○○○○", 0);
									if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
									point = str.find("△△△△△", 0);
									if (point != string::npos){
										int player1;
										for (int h = 0;h < chara.size();h++){
											if (chara[h]->status->player == 1) player1 = h;
										}
										str.replace(point, 10, chara[player1]->status->charaName);
									}
									point = str.find("-", 0);
									if (point != string::npos){
										strr = "　";
										for (int h = 0;h < CharaDataName[chaNum].size();h += 2){
											strr.append("　");
										}
										strr.append(str.substr(point + 1, str.size()));
										str = str.substr(0, point);
									}else{
										strr = "";
									}
									if (fm[i]->LoseSpeech[bossLoseSpeech[-1 - chara[j]->status->party]] / 10 >= 36){
										char spcChar[100];
										WCHAR spcWChar[100];
										memset(spcChar, 0, sizeof spcChar);
										memset(spcWChar, 0, sizeof spcWChar);
										sprintf(spcChar, "Sounds/serifu%d.wav", fm[i]->LoseSpeech[bossLoseSpeech[-1 - chara[j]->status->party]] / 10);
									//	MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
										speechSound[fm[i]->LoseSpeech[bossLoseSpeech[-1 - chara[j]->status->party]] / 10] = new EffectSound((LPSTR)spcChar, false);
									}
									speechSound[fm[i]->LoseSpeech[bossLoseSpeech[-1 - chara[j]->status->party]] / 10]->play(false);
									for (int h = SpeechNum.size() - 1;h >= 0;h--){
										if (SpeechNum[h] == bossLoseSpeech[-1 - chara[j]->status->party]){
											if (h == SpeechNum.size() - 1) bossLoseSpeech[-1 - chara[j]->status->party] = -1;
											else bossLoseSpeech[-1 - chara[j]->status->party] = SpeechNum[h + 1];
										}
									}
									spchal.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
									speakCount[0] = 500 / (speakSpeed + 1);
								}else if (bossSelectSpeech[-1 - chara[j]->status->party] != -1){	//質問状態へ移行
									Menu = 31;
									for (int k = 0;k < fm[i]->SelectSpeech.size();k++){
										if (fm[i]->SelectSpeech[k] % 10 == -1 - chara[j]->status->party) SpeechEnd = k;
									}
									nowSelectSpeech = -1 - chara[j]->status->party;
									menuCursorX = 0;
								}else{
									chara[j]->status->coinOn = true;
									bool bossLastOn = true;
									for (int k = 0;k < bossAlive.size();k++){
										if (bossAlive[k] && k != -1 - chara[j]->status->party) bossLastOn = false;
									}
									if (bossLastOn){
										TalkSpeechNum.clear();
										for (int k = 0;k < fm[i]->BattleNum.size();k++){
											if (fm[i]->BattleNum[k] == 1){
												for (int l = 0;l < fm[i]->LoseSpeech.size();l++){
													if (fm[i]->LoseSpeech[l] % 10 == k) TalkSpeechNum.push_back(l);
												}
											}
										}
										for (int k = 0;k < fm[i]->BattleNum.size();k++){
											if (fm[i]->BattleNum[k] == 1){
												if (!TalkSpeechNum.empty() && bossLoseSpeech[k] <= TalkSpeechNum.back() && bossLoseSpeech[k] >= 0){
													string str;
													string strr;
													int chaNum = fm[i]->BossNum[k];
													//主役キャラと一致した場合
													for (int k = 0;k < leadingCharaNum.size();k++){
														if (chaNum == leadingCharaNum[k]){
															if (k == 0) chaNum = 0;
															else if (k == 1) chaNum = 2;
															else if (k == 2) chaNum = 4;
															else if (k == 3) chaNum = 5;
														}
													}
													str = CharaDataName[chaNum];
													strr = "「";
													str.append(strr);		//文字を保存
													strr = fm[i]->spc->speechString[fm[i]->LoseSpeech[bossLoseSpeech[k]] / 10];
													str.append(strr);		//文字を保存
													int point = str.find("○○○○○", 0);
													if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
													point = str.find("△△△△△", 0);
													if (point != string::npos){
														int player1;
														for (int h = 0;h < chara.size();h++){
															if (chara[h]->status->player == 1) player1 = h;
														}
														str.replace(point, 10, chara[player1]->status->charaName);
													}
													point = str.find("-", 0);
													if (point != string::npos){
														strr = "　";
														for (int h = 0;h < CharaDataName[chaNum].size();h += 2){
															strr.append("　");
														}
														strr.append(str.substr(point + 1, str.size()));
														str = str.substr(0, point);
													}else{
														strr = "";
													}
													if (fm[i]->LoseSpeech[bossLoseSpeech[k]] / 10 >= 36){
														char spcChar[100];
														WCHAR spcWChar[100];
														memset(spcChar, 0, sizeof spcChar);
														memset(spcWChar, 0, sizeof spcWChar);
														sprintf(spcChar, "Sounds/serifu%d.wav", fm[i]->LoseSpeech[bossLoseSpeech[k]] / 10);
													//	MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
														speechSound[fm[i]->LoseSpeech[bossLoseSpeech[k]] / 10] = new EffectSound((LPSTR)spcChar, false);
													}
													speechSound[fm[i]->LoseSpeech[bossLoseSpeech[k]] / 10]->play(false);
													for (int h = TalkSpeechNum.size() - 1;h >= 0;h--){
														if (TalkSpeechNum[h] == bossLoseSpeech[k]){
															if (h == TalkSpeechNum.size() - 1) bossLoseSpeech[k] = -1;
															else bossLoseSpeech[k] = TalkSpeechNum[h + 1];
														}
													}
													spchal.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
													speakCount[0] = 500 / (speakSpeed + 1);
													chara[j]->status->coinOn = false;
												}
											}
										}
									}
								}
							}else if (bossSpeechFlow[-1 - chara[j]->status->party] == 1){	//確認
								if (!SpeechNum.empty() && bossConfirmSpeech[-1 - chara[j]->status->party] <= SpeechNum.back() && bossConfirmSpeech[-1 - chara[j]->status->party] >= 0){
									string str;
									string strr;
									int chaNum = fm[i]->BossNum[-1 - chara[j]->status->party];
									//主役キャラと一致した場合
									for (int k = 0;k < leadingCharaNum.size();k++){
										if (chaNum == leadingCharaNum[k]){
											if (k == 0) chaNum = 0;
											else if (k == 1) chaNum = 2;
											else if (k == 2) chaNum = 4;
											else if (k == 3) chaNum = 5;
										}
									}
									str = CharaDataName[chaNum];
									strr = "「";
									str.append(strr);		//文字を保存
									strr = fm[i]->spc->speechString[fm[i]->ConfirmSpeech[bossConfirmSpeech[-1 - chara[j]->status->party]] / 10];
									str.append(strr);		//文字を保存
									int point = str.find("○○○○○", 0);
									if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
									point = str.find("△△△△△", 0);
									if (point != string::npos){
										int player1;
										for (int h = 0;h < chara.size();h++){
											if (chara[h]->status->player == 1) player1 = h;
										}
										str.replace(point, 10, chara[player1]->status->charaName);
									}
									point = str.find("-", 0);
									if (point != string::npos){
										strr = "　";
										for (int h = 0;h < CharaDataName[chaNum].size();h += 2){
											strr.append("　");
										}
										strr.append(str.substr(point + 1, str.size()));
										str = str.substr(0, point);
									}else{
										strr = "";
									}
									if (fm[i]->ConfirmSpeech[bossConfirmSpeech[-1 - chara[j]->status->party]] / 10 >= 36){
										char spcChar[100];
										WCHAR spcWChar[100];
										memset(spcChar, 0, sizeof spcChar);
										memset(spcWChar, 0, sizeof spcWChar);
										sprintf(spcChar, "Sounds/serifu%d.wav", fm[i]->ConfirmSpeech[bossConfirmSpeech[-1 - chara[j]->status->party]] / 10);
									//	MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
										speechSound[fm[i]->ConfirmSpeech[bossConfirmSpeech[-1 - chara[j]->status->party]] / 10] = new EffectSound((LPSTR)spcChar, false);
									}
									speechSound[fm[i]->ConfirmSpeech[bossConfirmSpeech[-1 - chara[j]->status->party]] / 10]->play(false);
									for (int h = SpeechNum.size() - 1;h >= 0;h--){
										if (SpeechNum[h] == bossConfirmSpeech[-1 - chara[j]->status->party]){
											if (h == SpeechNum.size() - 1) bossConfirmSpeech[-1 - chara[j]->status->party] = -1;
											else bossConfirmSpeech[-1 - chara[j]->status->party] = SpeechNum[h + 1];
										}
									}
									spchal.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
									speakCount[0] = 500 / (speakSpeed + 1);
								}else{	//質問状態へ移行
									Menu = 31;
									for (int k = 0;k < fm[i]->SelectSpeech.size();k++){
										if (fm[i]->SelectSpeech[k] % 10 == -1 - chara[j]->status->party) SpeechEnd = k;
									}
									nowSelectSpeech = -1 - chara[j]->status->party;
									menuCursorX = 0;
								}
							}else if (bossSpeechFlow[-1 - chara[j]->status->party] == 2){	//肯定
								if (!SpeechNum.empty() && bossYesSpeech[-1 - chara[j]->status->party] <= SpeechNum.back() && bossYesSpeech[-1 - chara[j]->status->party] >= 0){
									string str;
									string strr;
									int chaNum = fm[i]->BossNum[-1 - chara[j]->status->party];
									//主役キャラと一致した場合
									for (int k = 0;k < leadingCharaNum.size();k++){
										if (chaNum == leadingCharaNum[k]){
											if (k == 0) chaNum = 0;
											else if (k == 1) chaNum = 2;
											else if (k == 2) chaNum = 4;
											else if (k == 3) chaNum = 5;
										}
									}
									str = CharaDataName[chaNum];
									strr = "「";
									str.append(strr);		//文字を保存
									strr = fm[i]->spc->speechString[fm[i]->YesSpeech[bossYesSpeech[-1 - chara[j]->status->party]] / 10];
									str.append(strr);		//文字を保存
									int point = str.find("○○○○○", 0);
									if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
									point = str.find("△△△△△", 0);
									if (point != string::npos){
										int player1;
										for (int h = 0;h < chara.size();h++){
											if (chara[h]->status->player == 1) player1 = h;
										}
										str.replace(point, 10, chara[player1]->status->charaName);
									}
									point = str.find("-", 0);
									if (point != string::npos){
										strr = "　";
										for (int h = 0;h < CharaDataName[chaNum].size();h += 2){
											strr.append("　");
										}
										strr.append(str.substr(point + 1, str.size()));
										str = str.substr(0, point);
									}else{
										strr = "";
									}
									if (fm[i]->YesSpeech[bossYesSpeech[-1 - chara[j]->status->party]] / 10 >= 36){
										char spcChar[100];
										WCHAR spcWChar[100];
										memset(spcChar, 0, sizeof spcChar);
										memset(spcWChar, 0, sizeof spcWChar);
										sprintf(spcChar, "Sounds/serifu%d.wav", fm[i]->YesSpeech[bossYesSpeech[-1 - chara[j]->status->party]] / 10);
									//	MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
										speechSound[fm[i]->YesSpeech[bossYesSpeech[-1 - chara[j]->status->party]] / 10] = new EffectSound((LPSTR)spcChar, false);
									}
									speechSound[fm[i]->YesSpeech[bossYesSpeech[-1 - chara[j]->status->party]] / 10]->play(false);
									for (int h = SpeechNum.size() - 1;h >= 0;h--){
										if (SpeechNum[h] == bossYesSpeech[-1 - chara[j]->status->party]){
											if (h == SpeechNum.size() - 1) bossYesSpeech[-1 - chara[j]->status->party] = -1;
											else bossYesSpeech[-1 - chara[j]->status->party] = SpeechNum[h + 1];
										}
									}
									spchal.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
									speakCount[0] = 500 / (speakSpeed + 1);
								}else{
									chara[j]->status->coinOn = true;
									bool bossLastOn = true;
									for (int k = 0;k < bossAlive.size();k++){
										if (bossAlive[k] && k != -1 - chara[j]->status->party) bossLastOn = false;
									}
									if (bossLastOn){
										TalkSpeechNum.clear();
										for (int k = 0;k < fm[i]->BattleNum.size();k++){
											if (fm[i]->BattleNum[k] == 1){
												for (int l = 0;l < fm[i]->LoseSpeech.size();l++){
													if (fm[i]->LoseSpeech[l] % 10 == k) TalkSpeechNum.push_back(l);
												}
											}
										}
										for (int k = 0;k < fm[i]->BattleNum.size();k++){
											if (fm[i]->BattleNum[k] == 1){
												if (!TalkSpeechNum.empty() && bossLoseSpeech[k] <= TalkSpeechNum.back() && bossLoseSpeech[k] >= 0){
													string str;
													string strr;
													int chaNum = fm[i]->BossNum[k];
													//主役キャラと一致した場合
													for (int k = 0;k < leadingCharaNum.size();k++){
														if (chaNum == leadingCharaNum[k]){
															if (k == 0) chaNum = 0;
															else if (k == 1) chaNum = 2;
															else if (k == 2) chaNum = 4;
															else if (k == 3) chaNum = 5;
														}
													}
													str = CharaDataName[chaNum];
													strr = "「";
													str.append(strr);		//文字を保存
													strr = fm[i]->spc->speechString[fm[i]->LoseSpeech[bossLoseSpeech[k]] / 10];
													str.append(strr);		//文字を保存
													int point = str.find("○○○○○", 0);
													if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
													point = str.find("△△△△△", 0);
													if (point != string::npos){
														int player1;
														for (int h = 0;h < chara.size();h++){
															if (chara[h]->status->player == 1) player1 = h;
														}
														str.replace(point, 10, chara[player1]->status->charaName);
													}
													point = str.find("-", 0);
													if (point != string::npos){
														strr = "　";
														for (int h = 0;h < CharaDataName[chaNum].size();h += 2){
															strr.append("　");
														}
														strr.append(str.substr(point + 1, str.size()));
														str = str.substr(0, point);
													}else{
														strr = "";
													}
													if (fm[i]->LoseSpeech[bossLoseSpeech[k]] / 10 >= 36){
														char spcChar[100];
														WCHAR spcWChar[100];
														memset(spcChar, 0, sizeof spcChar);
														memset(spcWChar, 0, sizeof spcWChar);
														sprintf(spcChar, "Sounds/serifu%d.wav", fm[i]->LoseSpeech[bossLoseSpeech[k]] / 10);
													//	MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
														speechSound[fm[i]->LoseSpeech[bossLoseSpeech[k]] / 10] = new EffectSound((LPSTR)spcChar, false);
													}
													speechSound[fm[i]->LoseSpeech[bossLoseSpeech[k]] / 10]->play(false);
													for (int h = TalkSpeechNum.size() - 1;h >= 0;h--){
														if (TalkSpeechNum[h] == bossLoseSpeech[k]){
															if (h == TalkSpeechNum.size() - 1) bossLoseSpeech[k] = -1;
															else bossLoseSpeech[k] = TalkSpeechNum[h + 1];
														}
													}
													spchal.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
													speakCount[0] = 500 / (speakSpeed + 1);
													chara[j]->status->coinOn = false;
												}
											}
										}
									}
								}
							}else if (bossSpeechFlow[-1 - chara[j]->status->party] == 3){	//否定
								if (!SpeechNum.empty() && bossNoSpeech[-1 - chara[j]->status->party] <= SpeechNum.back() && bossNoSpeech[-1 - chara[j]->status->party] >= 0){
									string str;
									string strr;
									int chaNum = fm[i]->BossNum[-1 - chara[j]->status->party];
									//主役キャラと一致した場合
									for (int k = 0;k < leadingCharaNum.size();k++){
										if (chaNum == leadingCharaNum[k]){
											if (k == 0) chaNum = 0;
											else if (k == 1) chaNum = 2;
											else if (k == 2) chaNum = 4;
											else if (k == 3) chaNum = 5;
										}
									}
									str = CharaDataName[chaNum];
									strr = "「";
									str.append(strr);		//文字を保存
									strr = fm[i]->spc->speechString[fm[i]->NoSpeech[bossNoSpeech[-1 - chara[j]->status->party]] / 10];
									str.append(strr);		//文字を保存
									int point = str.find("○○○○○", 0);
									if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
									point = str.find("△△△△△", 0);
									if (point != string::npos){
										int player1;
										for (int h = 0;h < chara.size();h++){
											if (chara[h]->status->player == 1) player1 = h;
										}
										str.replace(point, 10, chara[player1]->status->charaName);
									}
									point = str.find("-", 0);
									if (point != string::npos){
										strr = "　";
										for (int h = 0;h < CharaDataName[chaNum].size();h += 2){
											strr.append("　");
										}
										strr.append(str.substr(point + 1, str.size()));
										str = str.substr(0, point);
									}else{
										strr = "";
									}
									if (fm[i]->NoSpeech[bossNoSpeech[-1 - chara[j]->status->party]] / 10 >= 36){
										char spcChar[100];
										WCHAR spcWChar[100];
										memset(spcChar, 0, sizeof spcChar);
										memset(spcWChar, 0, sizeof spcWChar);
										sprintf(spcChar, "Sounds/serifu%d.wav", fm[i]->NoSpeech[bossNoSpeech[-1 - chara[j]->status->party]] / 10);
									//	MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
										speechSound[fm[i]->NoSpeech[bossNoSpeech[-1 - chara[j]->status->party]] / 10] = new EffectSound((LPSTR)spcChar, false);
									}
									speechSound[fm[i]->NoSpeech[bossNoSpeech[-1 - chara[j]->status->party]] / 10]->play(false);
									for (int h = SpeechNum.size() - 1;h >= 0;h--){
										if (SpeechNum[h] == bossNoSpeech[-1 - chara[j]->status->party]){
											if (h == SpeechNum.size() - 1) bossNoSpeech[-1 - chara[j]->status->party] = -1;
											else bossNoSpeech[-1 - chara[j]->status->party] = SpeechNum[h + 1];
										}
									}
									spchal.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
									speakCount[0] = 500 / (speakSpeed + 1);
								}else{
									chara[j]->status->coinOn = true;
									bool bossLastOn = true;
									for (int k = 0;k < bossAlive.size();k++){
										if (bossAlive[k] && k != -1 - chara[j]->status->party) bossLastOn = false;
									}
									if (bossLastOn){
										TalkSpeechNum.clear();
										for (int k = 0;k < fm[i]->BattleNum.size();k++){
											if (fm[i]->BattleNum[k] == 1){
												for (int l = 0;l < fm[i]->LoseSpeech.size();l++){
													if (fm[i]->LoseSpeech[l] % 10 == k) TalkSpeechNum.push_back(l);
												}
											}
										}
										for (int k = 0;k < fm[i]->BattleNum.size();k++){
											if (fm[i]->BattleNum[k] == 1){
												if (!TalkSpeechNum.empty() && bossLoseSpeech[k] <= TalkSpeechNum.back() && bossLoseSpeech[k] >= 0){
													string str;
													string strr;
													int chaNum = fm[i]->BossNum[k];
													//主役キャラと一致した場合
													for (int k = 0;k < leadingCharaNum.size();k++){
														if (chaNum == leadingCharaNum[k]){
															if (k == 0) chaNum = 0;
															else if (k == 1) chaNum = 2;
															else if (k == 2) chaNum = 4;
															else if (k == 3) chaNum = 5;
														}
													}
													str = CharaDataName[chaNum];
													strr = "「";
													str.append(strr);		//文字を保存
													strr = fm[i]->spc->speechString[fm[i]->LoseSpeech[bossLoseSpeech[k]] / 10];
													str.append(strr);		//文字を保存
													int point = str.find("○○○○○", 0);
													if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
													point = str.find("△△△△△", 0);
													if (point != string::npos){
														int player1;
														for (int h = 0;h < chara.size();h++){
															if (chara[h]->status->player == 1) player1 = h;
														}
														str.replace(point, 10, chara[player1]->status->charaName);
													}
													point = str.find("-", 0);
													if (point != string::npos){
														strr = "　";
														for (int h = 0;h < CharaDataName[chaNum].size();h += 2){
															strr.append("　");
														}
														strr.append(str.substr(point + 1, str.size()));
														str = str.substr(0, point);
													}else{
														strr = "";
													}
													if (fm[i]->LoseSpeech[bossLoseSpeech[k]] / 10 >= 36){
														char spcChar[100];
														WCHAR spcWChar[100];
														memset(spcChar, 0, sizeof spcChar);
														memset(spcWChar, 0, sizeof spcWChar);
														sprintf(spcChar, "Sounds/serifu%d.wav", fm[i]->LoseSpeech[bossLoseSpeech[k]] / 10);
													//	MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
														speechSound[fm[i]->LoseSpeech[bossLoseSpeech[k]] / 10] = new EffectSound((LPSTR)spcChar, false);
													}
													speechSound[fm[i]->LoseSpeech[bossLoseSpeech[k]] / 10]->play(false);
													for (int h = TalkSpeechNum.size() - 1;h >= 0;h--){
														if (TalkSpeechNum[h] == bossLoseSpeech[k]){
															if (h == TalkSpeechNum.size() - 1) bossLoseSpeech[k] = -1;
															else bossLoseSpeech[k] = TalkSpeechNum[h + 1];
														}
													}
													spchal.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
													speakCount[0] = 500 / (speakSpeed + 1);
													chara[j]->status->coinOn = false;
												}
											}
										}
									}
								}
							}else{
								chara[j]->status->coinOn = true;
							}
						}
					}
					if (chara[j]->status->party < 0 && chara[j]->status->coinOn){
						bossAlive[-1 - chara[j]->status->party] = false;
						if (eventEscape) bossYesNo = chara[j]->status->party + 2;
					}
				}
				//会話キャラ質問
				for (int j = 0;j < fm[i]->BattleNum.size();j++){
					if (fm[i]->BattleNum[j] == 1){
						bool battleOff = false;
						for (int k = 0;k < fm[i]->SelectSpeech.size();k++){
							if (fm[i]->SelectSpeech[k] % 10 == j) battleOff = true;
						}
						if (battleOff){
							SpeechNum.clear();
							if (bossSpeechFlow[j] == 0){
							}else if (bossSpeechFlow[j] == 1){	//確認
								for (int k = 0;k < fm[i]->ConfirmSpeech.size();k++){
									if (fm[i]->ConfirmSpeech[k] % 10 == j) SpeechNum.push_back(k);
								}
							}else if (bossSpeechFlow[j] == 2){	//肯定
								for (int k = 0;k < fm[i]->YesSpeech.size();k++){
									if (fm[i]->YesSpeech[k] % 10 == j) SpeechNum.push_back(k);
								}
							}else if (bossSpeechFlow[j] == 3){	//否定
								for (int k = 0;k < fm[i]->NoSpeech.size();k++){
									if (fm[i]->NoSpeech[k] % 10 == j) SpeechNum.push_back(k);
								}
							}
							bool speechOn = true;
							for (int k = 0;k < spchas.size();k++){
								if (spchas[k]) speechOn = false;
							}
							//セリフ発生
							if (spchal.empty() && speechOn){
								if (bossSpeechFlow[j] == 0){
								}else if (bossSpeechFlow[j] == 1){	//確認
									if (!SpeechNum.empty() && bossConfirmSpeech[j] <= SpeechNum.back() && bossConfirmSpeech[j] >= 0){
										string str;
										string strr;
										int chaNum = fm[i]->BossNum[j];
										//主役キャラと一致した場合
										for (int k = 0;k < leadingCharaNum.size();k++){
											if (chaNum == leadingCharaNum[k]){
												if (k == 0) chaNum = 0;
												else if (k == 1) chaNum = 2;
												else if (k == 2) chaNum = 4;
												else if (k == 3) chaNum = 5;
											}
										}
										str = CharaDataName[chaNum];
										strr = "「";
										str.append(strr);		//文字を保存
										strr = fm[i]->spc->speechString[fm[i]->ConfirmSpeech[bossConfirmSpeech[j]] / 10];
										str.append(strr);		//文字を保存
										int point = str.find("○○○○○", 0);
										if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
										point = str.find("△△△△△", 0);
										if (point != string::npos){
											int player1;
											for (int h = 0;h < chara.size();h++){
												if (chara[h]->status->player == 1) player1 = h;
											}
											str.replace(point, 10, chara[player1]->status->charaName);
										}
										point = str.find("-", 0);
										if (point != string::npos){
											strr = "　";
											for (int h = 0;h < CharaDataName[chaNum].size();h += 2){
												strr.append("　");
											}
											strr.append(str.substr(point + 1, str.size()));
											str = str.substr(0, point);
										}else{
											strr = "";
										}
										if (fm[i]->ConfirmSpeech[bossConfirmSpeech[j]] / 10 >= 36){
											char spcChar[100];
											WCHAR spcWChar[100];
											memset(spcChar, 0, sizeof spcChar);
											memset(spcWChar, 0, sizeof spcWChar);
											sprintf(spcChar, "Sounds/serifu%d.wav", fm[i]->ConfirmSpeech[bossConfirmSpeech[j]] / 10);
										//	MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
											speechSound[fm[i]->ConfirmSpeech[bossConfirmSpeech[j]] / 10] = new EffectSound((LPSTR)spcChar, false);
										}
										speechSound[fm[i]->ConfirmSpeech[bossConfirmSpeech[j]] / 10]->play(false);
										for (int h = SpeechNum.size() - 1;h >= 0;h--){
											if (SpeechNum[h] == bossConfirmSpeech[j]){
												if (h == SpeechNum.size() - 1) bossConfirmSpeech[j] = -1;
												else bossConfirmSpeech[j] = SpeechNum[h + 1];
											}
										}
										spchal.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
										speakCount[0] = 500 / (speakSpeed + 1);
									}else{	//質問状態へ移行
										Menu = 31;
										for (int k = 0;k < fm[i]->SelectSpeech.size();k++){
											if (fm[i]->SelectSpeech[k] % 10 == j) SpeechEnd = k;
										}
										nowSelectSpeech = j;
										menuCursorX = 0;
									}
								}else if (bossSpeechFlow[j] == 2){	//肯定
									if (!SpeechNum.empty() && bossYesSpeech[j] <= SpeechNum.back() && bossYesSpeech[j] >= 0){
										string str;
										string strr;
										int chaNum = fm[i]->BossNum[j];
										//主役キャラと一致した場合
										for (int k = 0;k < leadingCharaNum.size();k++){
											if (chaNum == leadingCharaNum[k]){
												if (k == 0) chaNum = 0;
												else if (k == 1) chaNum = 2;
												else if (k == 2) chaNum = 4;
												else if (k == 3) chaNum = 5;
											}
										}
										str = CharaDataName[chaNum];
										strr = "「";
										str.append(strr);		//文字を保存
										strr = fm[i]->spc->speechString[fm[i]->YesSpeech[bossYesSpeech[j]] / 10];
										str.append(strr);		//文字を保存
										int point = str.find("○○○○○", 0);
										if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
										point = str.find("△△△△△", 0);
										if (point != string::npos){
											int player1;
											for (int h = 0;h < chara.size();h++){
												if (chara[h]->status->player == 1) player1 = h;
											}
											str.replace(point, 10, chara[player1]->status->charaName);
										}
										point = str.find("-", 0);
										if (point != string::npos){
											strr = "　";
											for (int h = 0;h < CharaDataName[chaNum].size();h += 2){
												strr.append("　");
											}
											strr.append(str.substr(point + 1, str.size()));
											str = str.substr(0, point);
										}else{
											strr = "";
										}
										if (fm[i]->YesSpeech[bossYesSpeech[j]] / 10 >= 36){
											char spcChar[100];
											WCHAR spcWChar[100];
											memset(spcChar, 0, sizeof spcChar);
											memset(spcWChar, 0, sizeof spcWChar);
											sprintf(spcChar, "Sounds/serifu%d.wav", fm[i]->YesSpeech[bossYesSpeech[j]] / 10);
										//	MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
											speechSound[fm[i]->YesSpeech[bossYesSpeech[j]] / 10] = new EffectSound((LPSTR)spcChar, false);
										}
										speechSound[fm[i]->YesSpeech[bossYesSpeech[j]] / 10]->play(false);
										for (int h = SpeechNum.size() - 1;h >= 0;h--){
											if (SpeechNum[h] == bossYesSpeech[j]){
												if (h == SpeechNum.size() - 1) bossYesSpeech[j] = -1;
												else bossYesSpeech[j] = SpeechNum[h + 1];
											}
										}
										spchal.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
										speakCount[0] = 500 / (speakSpeed + 1);
									}else{
										for (int h = 0;h < chara.size();h++){
											chara[h]->status->battleOff = false;
										}
									}
								}else if (bossSpeechFlow[j] == 3){	//否定
									if (!SpeechNum.empty() && bossNoSpeech[j] <= SpeechNum.back() && bossNoSpeech[j] >= 0){
										string str;
										string strr;
										int chaNum = fm[i]->BossNum[j];
										//主役キャラと一致した場合
										for (int k = 0;k < leadingCharaNum.size();k++){
											if (chaNum == leadingCharaNum[k]){
												if (k == 0) chaNum = 0;
												else if (k == 1) chaNum = 2;
												else if (k == 2) chaNum = 4;
												else if (k == 3) chaNum = 5;
											}
										}
										str = CharaDataName[chaNum];
										strr = "「";
										str.append(strr);		//文字を保存
										strr = fm[i]->spc->speechString[fm[i]->NoSpeech[bossNoSpeech[j]] / 10];
										str.append(strr);		//文字を保存
										int point = str.find("○○○○○", 0);
										if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
										point = str.find("△△△△△", 0);
										if (point != string::npos){
											int player1;
											for (int h = 0;h < chara.size();h++){
												if (chara[h]->status->player == 1) player1 = h;
											}
											str.replace(point, 10, chara[player1]->status->charaName);
										}
										point = str.find("-", 0);
										if (point != string::npos){
											strr = "　";
											for (int h = 0;h < CharaDataName[chaNum].size();h += 2){
												strr.append("　");
											}
											strr.append(str.substr(point + 1, str.size()));
											str = str.substr(0, point);
										}else{
											strr = "";
										}
										if (fm[i]->NoSpeech[bossNoSpeech[j]] / 10 >= 36){
											char spcChar[100];
											WCHAR spcWChar[100];
											memset(spcChar, 0, sizeof spcChar);
											memset(spcWChar, 0, sizeof spcWChar);
											sprintf(spcChar, "Sounds/serifu%d.wav", fm[i]->NoSpeech[bossNoSpeech[j]] / 10);
										//	MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
											speechSound[fm[i]->NoSpeech[bossNoSpeech[j]] / 10] = new EffectSound((LPSTR)spcChar, false);
										}
										speechSound[fm[i]->NoSpeech[bossNoSpeech[j]] / 10]->play(false);
										for (int h = SpeechNum.size() - 1;h >= 0;h--){
											if (SpeechNum[h] == bossNoSpeech[j]){
												if (h == SpeechNum.size() - 1) bossNoSpeech[j] = -1;
												else bossNoSpeech[j] = SpeechNum[h + 1];
											}
										}
										spchal.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
										speakCount[0] = 500 / (speakSpeed + 1);
									}else{
										for (int h = 0;h < chara.size();h++){
											chara[h]->status->battleOff = false;
										}
									}
								}else{
									for (int h = 0;h < chara.size();h++){
										chara[h]->status->battleOff = false;
									}
								}
							}
						}
					}
				}
				//仲間がやられると逃亡
				if (!eventEscape){
					for (int j = 0;j < chara.size();j++){
						if (chara[j]->status->weaponType == 1 && chara[j]->status->hitType == 26){
							for (int k = 0;k < chara.size();k++){
								if (j != k && chara[k]->status->party < 0 && fm[i]->BattleNum[-1 - chara[k]->status->party] == 2){
									chara[k]->status->talkOn = true;
									chara[k]->status->coinOn = false;
									chara[k]->status->loseOn = false;
									if (chara[k]->status->weaponType == 1 && chara[k]->status->hitType == 26) chara[k]->status->hitType = 11;
									eventEscape = true;
								}
							}
							break;
						}
					}
				}else{
					for (int j = 0;j < fm[i]->BattleNum.size();j++){
						if (fm[i]->BattleNum[j] == 2){
							bool talkOn = false;
							for (int k = 0;k < chara.size();k++){
								if (-1 - chara[k]->status->party == j) talkOn = true;
							}
							if (!talkOn){
								bossAlive[j] = false;
							}
						}
					}
				}
				//会話状態キャラ消滅
				for (int j = 0;j < fm[i]->BattleNum.size();j++){
					if (fm[i]->BattleNum[j] == 1){
						bool talkOn = false;
						for (int k = 0;k < chara.size();k++){
							if (-1 - chara[k]->status->party == j) talkOn = true;
						}
						if (!talkOn){
							bossAlive[j] = false;
						}
					}
				}
				
				//次のイベント発生
				bool bossBeat = true;
				for (int j = 0;j < bossAlive.size();j++){
					if (bossAlive[j]) bossBeat = false;
				}
				if (bossBeat){
					if (fm[i]->processNum >= 0){
						if (bossYesNo){
							for (int j = 0;j < OutputYesSwitch[fm[i]->processNum].size();j++){
								if (OutputYesSwitch[fm[i]->processNum][j] >= eventSwitch.size()){
									for (int h = eventSwitch.size();h <= OutputYesSwitch[fm[i]->processNum][j];h++){
										eventSwitch.push_back(false);
									}
								}
								eventSwitch[OutputYesSwitch[fm[i]->processNum][j]] = true;
							}
						}else{
							for (int j = 0;j < OutputNoSwitch[fm[i]->processNum].size();j++){
								if (OutputNoSwitch[fm[i]->processNum][j] >= eventSwitch.size()){
									for (int h = eventSwitch.size();h <= OutputNoSwitch[fm[i]->processNum][j];h++){
										eventSwitch.push_back(false);
									}
								}
								eventSwitch[OutputNoSwitch[fm[i]->processNum][j]] = true;
							}
						}
					}
					fm[i]->deleteCall = true;
					bossAlive.clear();
					bossSpeechFlow.clear();
					bossYesNo = true;
					bossLoseSpeech.clear();
					bossSelectSpeech.clear();
					bossConfirmSpeech.clear();
					bossYesSpeech.clear();
					bossNoSpeech.clear();
					bossWinSpeech.clear();
					eventEscape = false;
				}
			}
		}else{
			//移動カウント
			fm[i]->Count();
			if (fm[i]->moveOn){
				int beforeCountryNum = fm[i]->countryNum;
				int beforeAreaNum = fm[i]->areaNum;
				MapNumX.clear();
				MapNumY.clear();
				MapNumXY.clear();
				int target;
				if (fm[i]->MovePattern == 0){		//追撃
					rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
					if (rnd == 0){
						//ｙ軸方向取得
						if (MapY[countryNumTemp] > MapY[fm[i]->countryNum]){
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] > MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}else if (MapY[countryNumTemp] < MapY[fm[i]->countryNum]){
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] < MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}
						//ｘ軸方向取得
						if (MapX[countryNumTemp] > MapX[fm[i]->countryNum]){
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] > MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}else if (MapX[countryNumTemp] < MapX[fm[i]->countryNum]){
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] < MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}
						//ｘｙ軸方向取得
						if (MapX[countryNumTemp] > MapX[fm[i]->countryNum]){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] > MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}else if (MapX[countryNumTemp] < MapX[fm[i]->countryNum]){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] < MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}
					}else{
						//負軸方向取得
						if (MapY[countryNumTemp] - MapY[fm[i]->countryNum] != 0 && MapX[countryNumTemp] - MapX[fm[i]->countryNum] != 0){
							if (MapY[countryNumTemp] - MapY[fm[i]->countryNum] > -(MapX[countryNumTemp] - MapX[fm[i]->countryNum])){
								for (int j = 0;j < MapY.size();j++){
									if (MapY[j] - MapY[fm[i]->countryNum] != 0 && MapX[j] - MapX[fm[i]->countryNum] != 0 && 
									MapY[j] - MapY[fm[i]->countryNum] > -(MapX[j] - MapX[fm[i]->countryNum])) MapNumY.push_back(j);
								}
							}else if (MapY[countryNumTemp] - MapY[fm[i]->countryNum] <= -(MapX[countryNumTemp] - MapX[fm[i]->countryNum])){
								for (int j = 0;j < MapY.size();j++){
									if (MapY[j] - MapY[fm[i]->countryNum] != 0 && MapX[j] - MapX[fm[i]->countryNum] != 0 && 
									MapY[j] - MapY[fm[i]->countryNum] <= -(MapX[j] - MapX[fm[i]->countryNum])) MapNumY.push_back(j);
								}
							}
						}
						//正軸方向取得
						if (MapY[countryNumTemp] - MapY[fm[i]->countryNum] != 0 && MapX[countryNumTemp] - MapX[fm[i]->countryNum] != 0){
							if (MapY[countryNumTemp] - MapY[fm[i]->countryNum] > MapX[countryNumTemp] - MapX[fm[i]->countryNum]){
								for (int j = 0;j < MapY.size();j++){
									if (MapY[j] - MapY[fm[i]->countryNum] != 0 && MapX[j] - MapX[fm[i]->countryNum] != 0 && 
									MapY[j] - MapY[fm[i]->countryNum] > MapX[j] - MapX[fm[i]->countryNum]) MapNumX.push_back(j);
								}
							}else if (MapY[countryNumTemp] - MapY[fm[i]->countryNum] <= MapX[countryNumTemp] - MapX[fm[i]->countryNum]){
								for (int j = 0;j < MapY.size();j++){
									if (MapY[j] - MapY[fm[i]->countryNum] != 0 && MapX[j] - MapX[fm[i]->countryNum] != 0 && 
									MapY[j] - MapY[fm[i]->countryNum] <= MapX[j] - MapX[fm[i]->countryNum]) MapNumX.push_back(j);
								}
							}
						}
						//正負軸方向取得
						if (MapY[countryNumTemp] - MapY[fm[i]->countryNum] > MapX[countryNumTemp] - MapX[fm[i]->countryNum]){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapY[MapNumY[j]] - MapY[fm[i]->countryNum] != 0 && MapX[MapNumY[j]] - MapX[fm[i]->countryNum] != 0 && 
								MapY[MapNumY[j]] - MapY[fm[i]->countryNum] > MapX[MapNumY[j]] - MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}else if (MapY[countryNumTemp] - MapY[fm[i]->countryNum] <= MapX[countryNumTemp] - MapX[fm[i]->countryNum]){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapY[MapNumY[j]] - MapY[fm[i]->countryNum] != 0 && MapX[MapNumY[j]] - MapX[fm[i]->countryNum] != 0 && 
								MapY[MapNumY[j]] - MapY[fm[i]->countryNum] <= MapX[MapNumY[j]] - MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}
					}
					int distance;
					bool distanceOn = false;
					int thisDistance;
					if (!MapNumXY.empty()){
						for (int j = 0;j < MapNumXY.size();j++){
							thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumXY[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumXY[j]]);
							if (!distanceOn || thisDistance < distance){
								target = MapNumXY[j];
								distanceOn = true;
								distance = thisDistance;
							}
						}
						if (distance > 200){
							distanceOn = false;
							for (int j = 0;j < MapNumX.size();j++){
								thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumX[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumX[j]]);
								if (!distanceOn || thisDistance < distance){
									target = MapNumX[j];
									distanceOn = true;
									distance = thisDistance;
								}
							}
							if (distance > 200){
								distanceOn = false;
								for (int j = 0;j < MapNumY.size();j++){
									thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumY[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumY[j]]);
									if (!distanceOn || thisDistance < distance){
										target = MapNumY[j];
										distanceOn = true;
										distance = thisDistance;
									}
								}
							}
						}
						fm[i]->countryNum = target;
					}
				}else if (fm[i]->MovePattern == 1){		//逃走
					//ｙ軸方向取得
					if (MapY[countryNum] > MapY[fm[i]->countryNum]){
						rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] > MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}else{
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] < MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}
					}else if (MapY[countryNum] < MapY[fm[i]->countryNum]){
						rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] < MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}else{
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] > MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}
					}else if (MapY[countryNum] == MapY[fm[i]->countryNum]){
						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] > MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}else{
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] < MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}
					}
					//ｘ軸方向取得
					if (MapX[countryNum] > MapX[fm[i]->countryNum]){
						rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] > MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}else{
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] < MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}
					}else if (MapX[countryNum] < MapX[fm[i]->countryNum]){
						rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] < MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}else{
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] > MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}
					}else if (MapX[countryNum] == MapX[fm[i]->countryNum]){
						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] > MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}else{
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] < MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}
					}
					//ｘｙ軸方向取得
					if (MapX[countryNum] > MapX[fm[i]->countryNum]){
						rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] > MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}else{
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] < MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}
					}else if (MapX[countryNum] < MapX[fm[i]->countryNum]){
						rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] < MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}else{
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] > MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}
					}else if (MapX[countryNum] == MapX[fm[i]->countryNum]){
						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (rnd == 0){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] > MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}else{
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] < MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}
					}
					int distance = 0;
					bool distanceOn = false;
					int thisDistance;
					target = fm[i]->countryNum;
					for (int j = 0;j < MapNumXY.size();j++){
						thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumXY[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumXY[j]]);
						if (!distanceOn || thisDistance < distance){
							target = MapNumXY[j];
							distanceOn = true;
							distance = thisDistance;
						}
					}
					if (MapNumXY.empty() || distance > 200){
						distanceOn = false;
						for (int j = 0;j < MapNumX.size();j++){
							thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumX[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumX[j]]);
							if (!distanceOn || thisDistance < distance){
								target = MapNumX[j];
								distanceOn = true;
								distance = thisDistance;
							}
						}
						if (MapNumX.empty() || distance > 200){
							distanceOn = false;
							for (int j = 0;j < MapNumY.size();j++){
								thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumY[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumY[j]]);
								if (!distanceOn || thisDistance < distance){
									target = MapNumY[j];
									distanceOn = true;
									distance = thisDistance;
								}
							}
						}
					}
					fm[i]->countryNum = target;
				}else if (fm[i]->MovePattern == 2){		//ランダム
					//ｙ軸方向取得
					rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
					if (rnd == 0){
						for (int j = 0;j < MapY.size();j++){
							if (MapY[j] > MapY[fm[i]->countryNum]) MapNumY.push_back(j);
						}
						if (MapNumY.empty()){
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] < MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}
					}else{
						for (int j = 0;j < MapY.size();j++){
							if (MapY[j] < MapY[fm[i]->countryNum]) MapNumY.push_back(j);
						}
						if (MapNumY.empty()){
							for (int j = 0;j < MapY.size();j++){
								if (MapY[j] > MapY[fm[i]->countryNum]) MapNumY.push_back(j);
							}
						}
					}
					//ｘ軸方向取得
					rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
					if (rnd == 0){
						for (int j = 0;j < MapX.size();j++){
							if (MapX[j] > MapX[fm[i]->countryNum]) MapNumX.push_back(j);
						}
						if (MapNumX.empty()){
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] < MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}
					}else{
						for (int j = 0;j < MapX.size();j++){
							if (MapX[j] < MapX[fm[i]->countryNum]) MapNumX.push_back(j);
						}
						if (MapNumX.empty()){
							for (int j = 0;j < MapX.size();j++){
								if (MapX[j] > MapX[fm[i]->countryNum]) MapNumX.push_back(j);
							}
						}
					}
					//ｘｙ軸方向取得
					rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
					if (rnd == 0){
						for (int j = 0;j < MapNumY.size();j++){
							if (MapX[MapNumY[j]] > MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
						}
						if (MapNumXY.empty()){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] < MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}
					}else{
						for (int j = 0;j < MapNumY.size();j++){
							if (MapX[MapNumY[j]] < MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
						}
						if (MapNumXY.empty()){
							for (int j = 0;j < MapNumY.size();j++){
								if (MapX[MapNumY[j]] > MapX[fm[i]->countryNum]) MapNumXY.push_back(MapNumY[j]);
							}
						}
					}
					int distance;
					bool distanceOn = false;
					int thisDistance;
					if (!MapNumXY.empty()){
						for (int j = 0;j < MapNumXY.size();j++){
							thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumXY[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumXY[j]]);
							if (!distanceOn || thisDistance < distance){
								target = MapNumXY[j];
								distanceOn = true;
								distance = thisDistance;
							}
						}
						if (distance > 200){
							distanceOn = false;
							for (int j = 0;j < MapNumX.size();j++){
								thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumX[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumX[j]]);
								if (!distanceOn || thisDistance < distance){
									target = MapNumX[j];
									distanceOn = true;
									distance = thisDistance;
								}
							}
							if (distance > 200){
								distanceOn = false;
								for (int j = 0;j < MapNumY.size();j++){
									thisDistance = abs(MapX[fm[i]->countryNum] - MapX[MapNumY[j]]) + abs(MapY[fm[i]->countryNum] - MapY[MapNumY[j]]);
									if (!distanceOn || thisDistance < distance){
										target = MapNumY[j];
										distanceOn = true;
										distance = thisDistance;
									}
								}
							}
						}
						fm[i]->countryNum = target;
					}
				}
				if (fm[i]->countryNum < 0) fm[i]->countryNum += 2;
				else if (fm[i]->countryNum >= countryFileNum.size()) fm[i]->countryNum -= 2;
				fm[i]->areaNum = (int)(rand() * countryFileNum[fm[i]->countryNum] / (1.0 + RAND_MAX));
				bool duplication = false;
				//他の一家と重複しない
				for (int j = 0;j < fm.size();j++){
					if (i != j){
						if (fm[i]->countryNum == fm[j]->countryNum && fm[i]->areaNum == fm[j]->areaNum) duplication = true;
					}
				}
				//プレイヤーのいるエリアには移動しない
				if (fm[i]->countryNum == countryNum && fm[i]->areaNum == areaNum) duplication = true;
				//移動できない場合は移動しない
				if (duplication){
					fm[i]->countryNum = beforeCountryNum;
					fm[i]->areaNum = beforeAreaNum;
				}
				fm[i]->stcha = ststcha[stg->colorType];
			}
		}
	}
	
	//連続撃破モード敵キャラ出現
	followerNum = 0;
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->weaponType == 1 && chara[i]->status->party <= 0) followerNum++;
	}
	if (duelType == 1){
		fmOn = true;
		for (int j = 0;j < 8 - followerNum;j++){
			followerYetNum.clear();
			if (!bossOn){
				if (followerEndNum.size() < 10){
					for (int k = 0;k < 10;k++){
						bool followerOn = false;
						for (int h = 0;h < followerEndNum.size();h++){
							if (followerEndNum[h] == k) followerOn = true;
						}
						if (!followerOn) followerYetNum.push_back(k);
					}
				}else{
					if (followerEndNum.size() < 20){
						for (int k = 10;k < 20;k++){
							bool followerOn = false;
							for (int h = 0;h < followerEndNum.size();h++){
								if (followerEndNum[h] == k) followerOn = true;
							}
							if (!followerOn) followerYetNum.push_back(k);
						}
					}
				}
			}
			if (followerYetNum.size() > 0){
				rnd = (int)(rand() * followerYetNum.size() / (1.0 + RAND_MAX));
				followerEndNum.push_back(followerYetNum[rnd]);
				SpecialData.clear();
				bool direc = (byte)(rand() * 2 / (1.0 + RAND_MAX));
				chara.push_back(new Human(
					hdcSurface,
					fcBoss->hdcColoredFace,
					hdcFaceMask,
					fcFollower->hdcColoredFace,
					hdcFollowerFaceMask,
					hdcBody,
					hdcBodyMask,
					fcBoss->facebmp,
					fcFollower->facebmp,
					bodybmp,
					fclt1Boss->hdcColoredFace,
					hdcFaceLeftturn1Mask,
					fclt1Boss->facebmp,
					fclt2Boss->hdcColoredFace,
					hdcFaceLeftturn2Mask,
					fclt2Boss->facebmp,
					fclt3Boss->hdcColoredFace,
					hdcFaceLeftturn3Mask,
					fclt3Boss->facebmp,
					fclt1Follower->hdcColoredFace,
					hdcFollowerFaceLeftturn1Mask,
					fclt1Follower->facebmp,
					fclt2Follower->hdcColoredFace,
					hdcFollowerFaceLeftturn2Mask,
					fclt2Follower->facebmp,
					fclt3Follower->hdcColoredFace,
					hdcFollowerFaceLeftturn3Mask,
					fclt3Follower->facebmp,
					FollowerDataName[duelFamily][followerYetNum[rnd]],		//キャラの名前
					NULL,		//入力値クラス
					0,  			//プレイヤーの識別
					-1,  			//味方の識別
					FamilyData[duelFamily][2],  			//ＣＰＵ思考の識別
					followerYetNum[rnd],	 			//顔の識別
					false,			//顔タイプ判定
					-1,	 			//キャラ番号
					false,			//ボス判定
					FamilyData[duelFamily][3],  			//所持金
					charX[0],					//キャラのx座標
					charY[0],					//キャラのy座標
					0.0,					//キャラのz座標
					topographyZ,		//地形情報
					direc,				//キャラの向き 0:左、1:右
					cas->StatusVal(FamilyData[duelFamily][0], followerYetNum[rnd], FamilyData[duelFamily][1], 0),			//キャラのパンチ力
					cas->StatusVal(FamilyData[duelFamily][0], followerYetNum[rnd], FamilyData[duelFamily][1], 1),			//キャラのキック力
					cas->StatusVal(FamilyData[duelFamily][0], followerYetNum[rnd], FamilyData[duelFamily][1], 2),			//キャラの武器力
					cas->StatusVal(FamilyData[duelFamily][0], followerYetNum[rnd], FamilyData[duelFamily][1], 3),			//キャラの投げ
					cas->StatusVal(FamilyData[duelFamily][0], followerYetNum[rnd], FamilyData[duelFamily][1], 4),			//キャラの素早さ
					cas->StatusVal(FamilyData[duelFamily][0], followerYetNum[rnd], FamilyData[duelFamily][1], 5),			//キャラのばね
					cas->StatusVal(FamilyData[duelFamily][0], followerYetNum[rnd], FamilyData[duelFamily][1], 6),			//キャラの防御力
					cas->StatusVal(FamilyData[duelFamily][0], followerYetNum[rnd], FamilyData[duelFamily][1], 7),			//キャラの打たれ強さ
					cas->StatusVal(FamilyData[duelFamily][0], followerYetNum[rnd], FamilyData[duelFamily][1], 8),			//キャラの気力
					cas->StatusVal(FamilyData[duelFamily][0], followerYetNum[rnd], FamilyData[duelFamily][1], 8),			//キャラの気力上限
					cas->StatusVal(FamilyData[duelFamily][0], followerYetNum[rnd], FamilyData[duelFamily][1], 9),			//キャラの体力
					cas->StatusVal(FamilyData[duelFamily][0], followerYetNum[rnd], FamilyData[duelFamily][1], 9),			//キャラの体力上限
					SpecialDataEmpty,		//使える必殺技
					ClothesColor[FamilyData[duelFamily][4]],
					SkinColor[FamilyData[duelFamily][5]],
					LineColor[FamilyData[duelFamily][6]],
					EyeColor[FamilyData[duelFamily][7]],
					-1			//バーの位置
				));
				int revise;
				if (duelDifficulty == 0) revise = -255;
				else if (duelDifficulty == 1) revise = -16;
				else if (duelDifficulty == 2) revise = -8;
				else if (duelDifficulty == 3) revise = 0;
				else if (duelDifficulty == 4) revise = 8;
				else if (duelDifficulty == 5) revise = 16;
				else if (duelDifficulty == 6) revise = 64;
				chara.back()->status->pStatus += revise;
				chara.back()->status->kStatus += revise;
				chara.back()->status->wStatus += revise;
				chara.back()->status->tStatus += revise;
				chara.back()->status->aStatus += revise;
				chara.back()->status->jStatus += revise;
				chara.back()->status->gStatus += revise;
				chara.back()->status->hStatus += revise;
				chara.back()->status->eStatus += revise * 2;
				chara.back()->status->eMStatus += revise * 2;
				chara.back()->status->sStatus += revise * 2;
				chara.back()->status->sMStatus += revise * 2;
				if (chara.back()->status->pStatus < 0) chara.back()->status->pStatus = 0;
				if (chara.back()->status->kStatus < 0) chara.back()->status->kStatus = 0;
				if (chara.back()->status->wStatus < 0) chara.back()->status->wStatus = 0;
				if (chara.back()->status->tStatus < 0) chara.back()->status->tStatus = 0;
				if (chara.back()->status->aStatus < 0) chara.back()->status->aStatus = 0;
				if (chara.back()->status->jStatus < 0) chara.back()->status->jStatus = 0;
				if (chara.back()->status->gStatus < 0) chara.back()->status->gStatus = 0;
				if (chara.back()->status->hStatus < 0) chara.back()->status->hStatus = 0;
				if (chara.back()->status->eStatus < 0) chara.back()->status->eStatus = 0;
				if (chara.back()->status->eMStatus < 0) chara.back()->status->eMStatus = 0;
				if (chara.back()->status->sStatus <= 0) chara.back()->status->sStatus = 1;
				if (chara.back()->status->sMStatus <= 0) chara.back()->status->sMStatus = 1;
				//ちょむずでランダムに必殺技を使う
				if (duelDifficulty == 6){
					rnd = (int)(rand() * 5 / (1.0 + RAND_MAX));
					if (rnd == 0){
						rnd = (int)(rand() * 144 / (1.0 + RAND_MAX));
						chara.back()->status->special[rnd] = 2;
						chara.back()->status->specialdefault[rnd] = 2;
					}
				}
				//バー情報受け渡し
				chara.back()->Recieve(cs[stg->colorType]->hdcColoredConsum, cs.back()->hdcColoredConsum, consumbmp, dm->hdcDamage, dm->hdcDamageMask, dm->damagebmp);
				//雑魚配置
				chara.back()->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
				if (areachangeInitOn){
					rnd = (int)(rand() * stg->FollowerAreaX.size() / (1.0 + RAND_MAX));
					stg->FollowerPointReset(chara.back()->status, rnd);
					FollowerPointX.clear();
					for (int k = 0;k < stg->FollowerAreaX.size();k++){
						if (stg->FollowerAreaX[k] < stg->topographyWidth - stg->outsideLeft && stg->FollowerAreaWidth[k] > stg->outsideLeft){
							FollowerPointX.push_back(k);
						}
					}
					rnd = (int)(rand() * FollowerPointX.size() / (1.0 + RAND_MAX));
					if (!FollowerPointX.empty()) stg->FollowerPointReset(chara.back()->status, FollowerPointX[rnd]);
				}else{
					if (playerNum == 1){
						int areaXOA;
						for (int k = 0;k < chara.size();k++){
							if (chara[k]->status->player == 1) areaXOA = chara[k]->status->areaXOA;
						}
						FollowerPointX.clear();
						for (int k = 0;k < stg->FollowerAreaX.size();k++){
							if (stg->FollowerAreaX[k] - stg->outsideLeft >= (int)((-backX + 640.0) / 16.0) || stg->FollowerAreaWidth[k] - stg->outsideLeft <= (int)(-backX / 16.0)){
								FollowerPointX.push_back(k);
							}
						}
						if (FollowerPointX.size() > 0){
							rnd = (int)(rand() * FollowerPointX.size() / (1.0 + RAND_MAX));
							stg->FollowerPointReset(chara.back()->status, FollowerPointX[rnd]);
						}else{
							int FollowerX = 0;
							int FollowerPoint = 0;
							for (int k = 0;k < stg->FollowerAreaX.size();k++){
								if (abs((stg->FollowerAreaWidth[k] + stg->FollowerAreaX[k]) / 2 - areaXOA) > FollowerX){
									FollowerX = abs((stg->FollowerAreaWidth[k] + stg->FollowerAreaX[k]) / 2 - areaXOA);
									FollowerPoint = k;
								}
							}
							stg->FollowerPointReset(chara.back()->status, FollowerPoint);
						}
					}else{
						FollowerPointX.clear();
						for (int k = 0;k < stg->FollowerAreaX.size();k++){
							if (stg->FollowerAreaX[k] - stg->outsideLeft >= (int)((-backX + 640.0) / 16.0) || stg->FollowerAreaWidth[k] - stg->outsideLeft <= (int)(-backX / 16.0)){
								FollowerPointX.push_back(k);
							}
						}
						if (FollowerPointX.size() > 0){
							rnd = (int)(rand() * FollowerPointX.size() / (1.0 + RAND_MAX));
							stg->FollowerPointReset(chara.back()->status, FollowerPointX[rnd]);
						}else{
							rnd = (int)(rand() * stg->FollowerAreaX.size() / (1.0 + RAND_MAX));
							stg->FollowerPointReset(chara.back()->status, rnd);
						}
					}
				}
				coma.push_back(new COMAction(
					chara.back(),
					stg,			//地形
					ststcha[stg->colorType],		//文字
					spc[1],			//台詞データ
					COMDataName[chara.back()->status->COMdata],		//思考情報
					COMData[chara.back()->status->COMdata]		//思考情報
				));
				coma.back()->WeaponBring();
			}
		}
	}
	
	//女の子出現
	if (!fmOn && stg->girlOn && !bossOn && !duelOn && !endingOn){
		//画面外削除
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->girlOn){
				if (chara[i]->status->screenX >= 640.0 || chara[i]->status->screenX <= -32.0) chara[i]->status->deleteCall = true;
				if (chara[i]->status->moveX > 0.0) chara[i]->status->direc = 1;
				else if (chara[i]->status->moveX < 0.0) chara[i]->status->direc = 0;
			}
		}
		byte girlNum = 0;
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->girlOn) girlNum++;
		}
		for (int i = 0;i < 2 - girlNum;i++){
			//イベントキャラ作成
			rnd = (int)(rand() * (fcGeneralGirl->facebmp.bmHeight / 24) / (1.0 + RAND_MAX));
			string charaName = "";
			chara.push_back(new NeutralHuman(
				hdcSurface,
				fcBoss->hdcColoredFace,
				hdcFaceMask,
				fcGeneralGirl->hdcColoredFace,
				hdcGeneralGirlFaceMask,
				hdcBody,
				hdcBodyMask,
				fcBoss->facebmp,
				fcGeneralGirl->facebmp,
				bodybmp,
				fclt1Boss->hdcColoredFace,
				hdcFaceLeftturn1Mask,
				fclt1Boss->facebmp,
				fclt2Boss->hdcColoredFace,
				hdcFaceLeftturn2Mask,
				fclt2Boss->facebmp,
				fclt3Boss->hdcColoredFace,
				hdcFaceLeftturn3Mask,
				fclt3Boss->facebmp,
				charaName,		//キャラの名前
				rnd,	 			//顔の識別
				0,  		//キャラタイプ
				-1,	 			//キャラ番号
				charX[0],					//キャラのx座標
				charY[0],					//キャラのy座標
				0.0,					//キャラのz座標
				topographyZ,		//地形情報
				ClothesColor[CharaData[girlChaNum][7]],
				SkinColor[0],
				LineColor[0],
				EyeColor[0],
				1				//キャラの向き 0:左、1:右
			));
			//イベントキャラ配置
			chara.back()->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
			bool appearOn;
			do {
				appearOn = true;
				rnd = (int)(rand() * stg->topographyDepth / (1.0 + RAND_MAX));
				for (int j = 0;j < stg->topogHeight[rnd].size();j++){
					if (stg->topogHeight[rnd][j] > 255) appearOn = false;
				}
				for (int j = 0;j < stg->topogHeight[rnd].size();j++){
					bool floorOn = false;
					for (int k = 0;k < stg->topogAirObjectFloor.size();k++){
						if (j >= stg->AirObjectX[k] && j < stg->topogAirObjectFloor[k][0].size() + stg->AirObjectX[k] && 
						rnd >= stg->AirObjectY[k] && rnd < stg->topogAirObjectFloor[k].size() + stg->AirObjectY[k]){
							if (stg->topogAirObjectFloor[k][rnd - stg->AirObjectY[k]][j - stg->AirObjectX[k]] == 0) floorOn = true;
						}
					}
					if (stg->topogFloor[rnd][j] != 0 && !floorOn) appearOn = false;
				}
			}while (!appearOn);
			if (areachangeInitOn){
				rnd = (int)(rand() * stg->FollowerAreaX.size() / (1.0 + RAND_MAX));
				stg->FollowerPointReset(chara.back()->status, rnd);
				FollowerPointX.clear();
				for (int k = 0;k < stg->FollowerAreaX.size();k++){
					if (stg->FollowerAreaX[k] - stg->outsideLeft >= (int)(-backX / 16.0) && stg->FollowerAreaWidth[k] - stg->outsideLeft <= (int)((-backX + 640.0) / 16.0)){
						FollowerPointX.push_back(k);
					}
				}
				rnd = (int)(rand() * FollowerPointX.size() / (1.0 + RAND_MAX));
				if (!FollowerPointX.empty()) stg->FollowerPointReset(chara.back()->status, FollowerPointX[rnd]);
			}else{
				byte rndd = (int)(rand() * 2 / (1.0 + RAND_MAX));
				if (rndd == 0){
					chara.back()->status->x = -backX - 32.0;
				}else{
					chara.back()->status->x = -backX + 640.0;
				}
				if (chara.back()->status->x >= 0.0) chara.back()->status->areaXLA = (int)((chara.back()->status->x) / 16.0) + stg->outsideLeft;
				else chara.back()->status->areaXLA = (int)((chara.back()->status->x) / 16.0) + stg->outsideLeft - 1;
				if (chara.back()->status->x + chara.back()->status->widthdefault >= 0.0) chara.back()->status->areaXCA = (int)((chara.back()->status->x + chara.back()->status->widthdefault) / 16.0) + stg->outsideLeft;
				else chara.back()->status->areaXCA = (int)((chara.back()->status->x + chara.back()->status->widthdefault) / 16.0) + stg->outsideLeft - 1;
				if (chara.back()->status->x + chara.back()->status->widthdefault * 2.0 >= 0.0) chara.back()->status->areaXRA = (int)((chara.back()->status->x + chara.back()->status->widthdefault * 2.0) / 16.0) + stg->outsideLeft;
				else chara.back()->status->areaXRA = (int)((chara.back()->status->x + chara.back()->status->widthdefault * 2.0) / 16.0) + stg->outsideLeft - 1;
				chara.back()->status->y = 410.0 - (stg->topographyDepth - rnd) * 4.0;
				chara.back()->status->z = -512.0;
				for (int k = 0;k < stg->topogAirObjectHeight.size();k++){
					if (chara.back()->status->areaXLA >= stg->AirObjectX[k] && chara.back()->status->areaXRA < stg->topogAirObjectHeight[k][0].size() + stg->AirObjectX[k] && 
					rnd >= stg->AirObjectY[k] && rnd < stg->topogAirObjectHeight[k].size() + stg->AirObjectY[k] && 
					(double)(stg->AirObjectZ[k] * 2) > chara.back()->status->z){
						chara.back()->status->z = (stg->topogAirObjectHeight[k][rnd - stg->AirObjectY[k]][chara.back()->status->areaXCA - stg->AirObjectX[k]] + stg->AirObjectZ[k]) * 2.0;
					}
				}
				chara.back()->status->topographyZ = chara.back()->status->z;
			}
			rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
			if (rnd == 0) chara.back()->status->direc = 0;
			else chara.back()->status->direc = 1;
			chara.back()->status->moveX = 0.5 + rand() * 2.0 / (1.0 + RAND_MAX);
			if (chara.back()->status->direc == 0) chara.back()->status->moveX *= -1.0;
			chara.back()->status->movestate = 1;
			//地形情報取得
			for (int i = 0;i < chara.size();i++){
				if (!chara[i]->status->objectOn) stg->TopographyMoveCheck(chara[i]->status, accelType);
			}
		}
	}
	
	//ボス状態解除
	if (bossOn && !duelOn){
		bool enemyOn = false;
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->party < 0) enemyOn = true;
		}
		if (!enemyOn){
			bossOn = false;
			bgms[1]->resetstop();
			bgms[0]->resetstop();
			bgms[0]->play(true);
		}
	}
	
	//一家削除処理
	vector<Family*>::iterator it2 = fm.begin();
	i = 0;
	while (it2 != fm.end()){
		if (fm[i]->deleteCall){
			delete fm[i];
			fm.erase(it2);
		}else{
			++it2;                 // イテレータを１つ進める
			++i;
		}
	}
	
	//一定時間後発生イベント
	if (eventTime == 0 && !duelOn){
		for (int i = 0;i < timeEvent.size();i++){
			for (int j = 0;j < OutputYesSwitch[timeEvent[i]].size();j++){
				if (OutputYesSwitch[timeEvent[i]][j] >= eventSwitch.size()){
					for (int h = eventSwitch.size();h <= OutputYesSwitch[timeEvent[i]][j];h++){
						eventSwitch.push_back(false);
					}
				}
				eventSwitch[OutputYesSwitch[timeEvent[i]][j]] = true;
			}
		}
		timeEvent.clear();
	}
	
	//特定床による武器消滅処理
	bool weaponDelete = true;
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->weaponType >= 2 && !chara[i]->status->deleteFloorOn) weaponDelete = false;
	}
	if (weaponDelete){
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->weaponType >= 2 && chara[i]->status->hitType != 61){
				chara[i]->status->hitType = 61;
				chara[i]->status->jumpCount = 64;
			}
		}
	}
	
	
	//武器持ち込み処理
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->weaponCall && !chara[i]->status->loseOn && !chara[i]->status->coinOn && !chara[i]->status->takeStatus){
			//配置
			if (chara[i]->status->bringResetOn){
				chara[i]->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
				if (playerNum == 1){
					int areaXOA;
					for (int j = 0;j < chara.size();j++){
						if (chara[j]->status->player == 1) areaXOA = chara[j]->status->areaXOA;
					}
					FollowerPointX.clear();
					if (chara[i]->status->x >= (stg->topographyWidth + stg->outsideLeft) * 16.0 || chara[i]->status->x < -stg->outsideLeft * 16.0){
					}else if (chara[i]->status->screenX >= 304.0){
						for (int j = 0;j < stg->FollowerAreaX.size();j++){
							if (stg->FollowerAreaX[j] - stg->outsideLeft >= (int)((-backX + 640.0) / 16.0)){
								FollowerPointX.push_back(j);
							}
						}
					}else{
						for (int j = 0;j < stg->FollowerAreaX.size();j++){
							if (stg->FollowerAreaWidth[j] - stg->outsideLeft <= (int)(-backX / 16.0)){
								FollowerPointX.push_back(j);
							}
						}
					}
					if (FollowerPointX.empty()){
						for (int j = 0;j < stg->FollowerAreaX.size();j++){
							if (stg->FollowerAreaX[j] - stg->outsideLeft >= (int)((-backX + 640.0) / 16.0) || stg->FollowerAreaWidth[j] - stg->outsideLeft <= (int)(-backX / 16.0)){
								FollowerPointX.push_back(j);
							}
						}
					}
					if (!FollowerPointX.empty()){
						rnd = (int)(rand() * FollowerPointX.size() / (1.0 + RAND_MAX));
						stg->FollowerPointReset(chara[i]->status, FollowerPointX[rnd]);
					}else{
						int FollowerX = 0;
						int FollowerPoint = 0;
						for (int j = 0;j < stg->FollowerAreaX.size();j++){
							if (abs((stg->FollowerAreaWidth[j] + stg->FollowerAreaX[j]) / 2 - areaXOA) > FollowerX){
								FollowerX = abs((stg->FollowerAreaWidth[j] + stg->FollowerAreaX[j]) / 2 - areaXOA);
								FollowerPoint = j;
							}
						}
						stg->FollowerPointReset(chara[i]->status, FollowerPoint);
					}
				}else{
					FollowerPointX.clear();
					if (chara[i]->status->x >= (stg->topographyWidth + stg->outsideLeft) * 16.0 || chara[i]->status->x < -stg->outsideLeft * 16.0){
					}else if (chara[i]->status->screenX >= 304.0){
						for (int j = 0;j < stg->FollowerAreaX.size();j++){
							if (stg->FollowerAreaX[j] - stg->outsideLeft >= (int)((-backX + 640.0) / 16.0)){
								FollowerPointX.push_back(j);
							}
						}
					}else{
						for (int j = 0;j < stg->FollowerAreaX.size();j++){
							if (stg->FollowerAreaWidth[j] - stg->outsideLeft <= (int)(-backX / 16.0)){
								FollowerPointX.push_back(j);
							}
						}
					}
					if (FollowerPointX.empty()){
						for (int j = 0;j < stg->FollowerAreaX.size();j++){
							if (stg->FollowerAreaX[j] - stg->outsideLeft >= (int)((-backX + 640.0) / 16.0) || stg->FollowerAreaWidth[j] - stg->outsideLeft <= (int)(-backX / 16.0)){
								FollowerPointX.push_back(j);
							}
						}
					}
					if (!FollowerPointX.empty()){
						rnd = (int)(rand() * FollowerPointX.size() / (1.0 + RAND_MAX));
						stg->FollowerPointReset(chara[i]->status, FollowerPointX[rnd]);
					}else{
						rnd = (int)(rand() * stg->FollowerAreaX.size() / (1.0 + RAND_MAX));
						stg->FollowerPointReset(chara[i]->status, rnd);
					}
				}
				chara[i]->status->screenX = 304.0;
			}
			int wNum = 0;
			for (int j = 0;j < chara.size();j++){
				if (chara[j]->status->weaponType >= 2) wNum++;
			}
			if (wNum < weaponMaxNum){
				chara.push_back(new Weapon(
					hdcSurface,
					we->hdcCompleteWeapon,			//色加工された完成品武器画像のデバイス
					hdcWeaponMask,			//色加工された完成品武マスク器画像のデバイス
					hdcWeaponBlack,				//武器ブラック画像のデバイス
					we->weaponbmp,		//武器画像データ構造体
					5,  			//キャラの識別
					chara[i]->status->weaponCall,	 		//武器種類の識別
					chara[i]->status->x,					//キャラのx座標
					chara[i]->status->y,					//キャラのy座標
					chara[i]->status->z,					//キャラのz座標
					topographyZ,		//地形情報
					1				//キャラの向き 0:左、1:右
				));
				chara[i]->status->takeStatus = chara.back()->status;
				chara[i]->status->takeWeaponType = chara.back()->status->weaponType;
				chara[i]->status->takeType = 2;
				chara.back()->status->holdStatus = chara[i]->status;
				chara.back()->status->hitType = 12;
				chara.back()->dsp->holdStatus = chara[i]->status;
				chara.back()->status->areaXLB = chara[i]->status->areaXLB;
				chara.back()->status->areaXCB = chara[i]->status->areaXCB;
				chara.back()->status->areaXRB = chara[i]->status->areaXRB;
				chara.back()->status->areaYB = chara[i]->status->areaYB;
				chara.back()->status->areaXOB = chara[i]->status->areaXOB;
				chara.back()->status->areaXLA = chara[i]->status->areaXLA;
				chara.back()->status->areaXCA = chara[i]->status->areaXCA;
				chara.back()->status->areaXRA = chara[i]->status->areaXRA;
				chara.back()->status->areaYA = chara[i]->status->areaYA;
				chara.back()->status->areaXOA = chara[i]->status->areaXOA;
				chara.back()->status->areaA = chara[i]->status->areaA;
				chara.back()->status->topographyWidth = chara[i]->status->topographyWidth;
				chara.back()->status->topographyDepth = chara[i]->status->topographyDepth;
			}
			chara[i]->status->weaponCall = 0;
		}else if (chara[i]->status->comebackOn){	//転落からの復帰
			bool pointOk;
			int rndX;
			int rndY;
			do {
				pointOk = true;
				rndX = (int)(rand() * (stg->topographyWidth - 2) / (1.0 + RAND_MAX));
				rndY = (int)(rand() * (stg->topographyDepth) / (1.0 + RAND_MAX));
				for (int j = 0;j < stg->DeleteAreaX.size();j++){
					if (rndX >= stg->DeleteAreaX[j] && rndX <= stg->DeleteAreaWidth[j] && 
					rndY >= stg->DeleteAreaY[j] && rndY <= stg->DeleteAreaDepth[j]){
						pointOk = false;
					}
				}
				if (stg->topogHeight[rndY][rndX] >= 511) pointOk = false;
			}while (!pointOk);
			chara[i]->status->areaXOA = rndX;
			if (rndX - stg->outsideLeft >= 0) chara[i]->status->x = (rndX - stg->outsideLeft) * 16.0;
			else chara[i]->status->x = (rndX - stg->outsideLeft) * 16.0 + 0.01;
			chara[i]->status->screenX = 304.0;
			chara[i]->status->hitType = 84;
			chara[i]->status->takeType = 0;
			chara[i]->status->takeStatus = NULL;
			chara[i]->status->takeWeaponType = 0;
			chara[i]->status->moveX = 0.0;
			chara[i]->status->moveY = 0.0;
			chara[i]->status->sStatus *= 4;
			chara[i]->status->sStatus /= 5;
			chara[i]->status->eStatus *= 4;
			chara[i]->status->eStatus /= 5;
			chara[i]->status->areaXLB = rndX;
			chara[i]->status->areaXCB = rndX;
			chara[i]->status->areaXRB = rndX;
			chara[i]->status->areaXOB = rndX;
			chara[i]->status->areaXLA = rndX;
			chara[i]->status->areaXCA = rndX;
			chara[i]->status->areaXRA = rndX;
			chara[i]->status->areaYA = rndY;
			chara[i]->status->y = 410.0 - (stg->topographyDepth - rndY) * 4.0;
			chara[i]->status->z = 512.0;
			chara[i]->status->topographyZ = stg->topogHeight[rndY][rndX];
			chara[i]->status->areaYB = rndY;
			chara[i]->status->comebackOn = false;
		}
	}

if (0){
}
						
//ＣＰＵの思考
	//他のキャラ情報取得
	for (int i = 0;i < coma.size();i++){
		if (coma[i]->comOn && !coma[i]->chara->status->loseOn){
			coma[i]->otherChara.clear();
		}
	}
	for (int i = 0;i < coma.size();i++){
		if (coma[i]->comOn && !coma[i]->chara->status->loseOn){
			for (int j = 0;j < chara.size();j++){
				coma[i]->OtherCharaGet(chara[j]);
			}
			coma[i]->BackXGet(backX);
		}
	}
	duelloseon = true;
	bool playerloseOn = true;
	bool followerloseOn = true;
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->weaponType == 1 && chara[i]->status->party > 0 && !chara[i]->status->loseOn) playerloseOn = false;
	}
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->weaponType == 1 && chara[i]->status->party < 0) followerloseOn = false;
	}
	if (!playerloseOn && !followerloseOn) duelloseon = false;

	//ＣＰＵの動作
	for (int i = 0;i < coma.size();i++){
		if (coma[i]->comOn && !coma[i]->chara->status->loseOn && !coma[i]->chara->status->coinOn){
			coma[i]->Move();
		}
	}

	for (int i = 0;i < coma.size();i++){
		coma[i]->comOn = true;
	}

	//敵のいない時は自動回復しない
	if (!fmOn && !duelOn){
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->magicRecoverOn) chara[i]->status->magicCount = 960;
		}
	}
	//カウント進める
	for (int i = 0;i < chara.size();i++){
		chara[i]->Count();
	}
	//水流のカウント
	accelCount++;
	if ((accelType == 0 && accelCount >= 66) || 
	(accelType == 1 && accelCount >= 30) || 
	(accelType == 2 && accelCount >= 24) || 
	(accelType == 3 && accelCount >= 18) || 
	(accelType == 4 && accelCount >= 12)) accelCount = 0;
	//やられ状態カウント
	if (loseCount > 0) loseCount--;
	
	
	
	//消滅状態処理
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->loseOn || chara[i]->status->freezeOn || chara[i]->status->coinOn){
			while (!chara[i]->gsp.empty()){ 	//ガード発生領域削除
				delete chara[i]->gsp.back();
				chara[i]->gsp.pop_back();
			}
			while (!chara[i]->sph.empty()){ 	//当たり判定領域削除
				delete chara[i]->sph.back();
				chara[i]->sph.pop_back();
			}
		}
	}
	//地形衝突状態判定処理
	for (int i = 0;i < chara.size();i++){
		if (!chara[i]->status->objectOn && !chara[i]->status->loseOn) stg->TopographyHitCheck(chara[i]->status);
		chara[i]->status->outsideLeft = stg->outsideLeft;
	}
	
//ステージ移動処理
	//他のキャラ情報取得
	stg->status.clear();
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->moveObject >= 0) stg->StatusGet(chara[i]->status);
	}
	
	//ステージ移動処理
	stg->TopographyMove();
	
	//使用画像変更
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->moveObject >= 0 && !stg->moveGraphicGX.empty()){
			if (chara[i]->status->moveObjectGraphic >= 0){
				chara[i]->bodyPosx = (int)(stg->moveGraphicGX[chara[i]->status->moveObjectGraphic]);
				chara[i]->bodyPosy = (int)(stg->moveGraphicGY[chara[i]->status->moveObjectGraphic]);
				chara[i]->bodyWidth = (int)(stg->moveGraphicGWidth[chara[i]->status->moveObjectGraphic]);
				chara[i]->bodyHeight = (int)(stg->moveGraphicGHeight[chara[i]->status->moveObjectGraphic]);
				chara[i]->bodyGapx = (int)(stg->moveGraphicX[chara[i]->status->moveObjectGraphic]);
				chara[i]->bodyGapy = (int)(stg->moveGraphicY[chara[i]->status->moveObjectGraphic]);
				chara[i]->bodyGapz = (int)(stg->moveGraphicZ[chara[i]->status->moveObjectGraphic]);
			}else{
				chara[i]->bodyPosx = 0;
				chara[i]->bodyPosy = 0;
				chara[i]->bodyWidth = 0;
				chara[i]->bodyHeight = 0;
				chara[i]->bodyGapx = 0;
				chara[i]->bodyGapy = 0;
				chara[i]->bodyGapz = 0;
			}
		}
	}

	//当たり判定処理
	for (int i = 0;i < chara.size();i++){
		for (int j = 0;j < chara[i]->sph.size();j++){
			for (int k = 0;k < chara.size();k++){
				chara[i]->sph[j]->Check(chara[k]->status);
			}
		}
	}
	//コイン判定処理
	for (int i = 0;i < chara.size();i++){
		for (int j = 0;j < chara.size();j++){
			if (chara[i] != chara[j] && chara[i]->status->coinOn && chara[j]->status->weaponType == 1 && !chara[j]->status->loseOn) chara[i]->CoinCheck(chara[j]->status);
		}
	}
	//ガード判定処理
	for (int i = 0;i < chara.size();i++){
		for (int j = 0;j < chara[i]->gsp.size();j++){
			for (int k = 0;k < chara.size();k++){
				chara[i]->gsp[j]->Check(chara[k]->status);
			}
		}
	}
	//フィニッシュ攻撃生成判定処理
	for (int i = 0;i < chara.size();i++){
		for (int k = 0;k < chara.size();k++){
			if (chara[i]->fsp) chara[i]->fsp->Check(chara[k]->status);
		}
	}
	//持ち上げ生成判定処理
	for (int i = 0;i < chara.size();i++){
		for (int k = 0;k < chara.size();k++){
			if (chara[i]->dsp){
				if (chara[k]->status->takeStatus){
					for (int j = 0;j < chara.size();j++){
						if (chara[k]->status->takeStatus == chara[j]->status) chara[i]->dsp->Check(chara[k]->status, chara[j]->dsp, chara[i]->sph, chara[i]->bsp);
					}
				}else{
					chara[i]->dsp->Check(chara[k]->status, NULL, chara[i]->sph, chara[i]->bsp);
				}
							
			}
		}
	}
	//状態変化処理
	for (int i = 0;i < chara.size();i++){
		if (!chara[i]->status->freezeOn && !chara[i]->status->loseOn) chara[i]->State();
	}
	//持ち上げ状態変化処理
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->dsp) chara[i]->dsp->State();
	}
	//キャラ領域変化処理
	for (int i = 0;i < chara.size();i++){
		if (!chara[i]->status->freezeOn && !chara[i]->status->loseOn) chara[i]->Aria();
	}

	//ワープポイント判定
	if (!areachangeInitOn){
		for (int i = 0;i < chara.size();i++){
			if (!chara[i]->status->loseOn && !chara[i]->status->freezeOn && !chara[i]->status->coinOn){
				stg->WarpCheck(chara[i]->status, chara[i]->inpc);
				if (stg->warpOn) chara[i]->ShopReset(stg->topographyWidth, stg->topographyDepth);
			}
		}
	}
	//座標系移動処理
	for (int i = 0;i < chara.size();i++){
		if (!chara[i]->status->freezeOn && !chara[i]->status->loseOn) chara[i]->Move();
	}
	//ＣＰＵの危険領域停止処理
	for (int i = 0;i < coma.size();i++){
		if (coma[i]->comOn && !coma[i]->chara->status->loseOn){
			coma[i]->MoveStop();
		}
	}

	//物体の土台判定処理
	for (int i = 0;i < chara.size();i++){
		for (int k = 0;k < chara.size();k++){
			if (chara[i]->bsp) chara[i]->bsp->Check(chara[k]->status);
		}
	}
	//地形情報取得
//	DWORD beforeTime = timeGetTime();
	for (int i = 0;i < chara.size();i++){
//		if (!chara[i]->status->objectOn && ((chara[i]->dsp && !chara[i]->dsp->holdStatus) || !chara[i]->dsp)) stg->TopographyMoveCheck(chara[i]->status, accelType);
		if (!chara[i]->status->objectOn) stg->TopographyMoveCheck(chara[i]->status, accelType);
	}
//	DWORD nowTime = timeGetTime();
//	if (nowTime - beforeTime >= 10){
//		char chaa[200];
//		char chaaa[200];
//		sprintf(chaaa, "MostShort1 %d", nowTime - beforeTime);
//		sprintf(chaa, "");
//		MessageBox(NULL,chaa,chaaa,MB_OK);
//	}

	//プレイヤー画面外吹っ飛び抑止
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->player > 0 && !chara[i]->status->objectOn && !duelOn) stg->AreaOutStop(chara[i]->status, chara[i]->inpc);
	}

	//水流情報取得
	bk->NowAccelType(accelType, accelCount, influence);
	for (int i = 0;i < chara.size();i++){
		chara[i]->NowAccelType(accelType, accelCount, influence);
	}

	//地形による調整処理
	for (int i = 0;i < chara.size();i++){
		chara[i]->TopographyRegu();
	}

	//使用画像選択
	for (int i = 0;i < chara.size();i++){
		chara[i]->SelectGraphic();
	}
	
	//当たり判定領域移動
	for (int i = 0;i < chara.size();i++){
		for (int j = 0;j < chara[i]->sph.size();j++){
			chara[i]->sph[j]->Move();
		}
	}
	//ガード発生領域移動
	for (int i = 0;i < chara.size();i++){
		for (int j = 0;j < chara[i]->gsp.size();j++){
			chara[i]->gsp[j]->Move();
		}
	}
	//ダメージ表示移動
	for (int i = 0;i < chara.size();i++){
		for (int j = 0;j < chara[i]->dac.size();j++){
			chara[i]->dac[j]->Move();
		}
	}
	//フィニッシュ攻撃領域移動
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->fsp) chara[i]->fsp->Move();
	}
	//持ち上げ判定領域移動
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->dsp) chara[i]->dsp->Move();
	}
	//土台判定移動
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->bsp) chara[i]->bsp->Move();
	}
	//エリアチェンジ判定
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->player > 0 && !duelOn) stg->AreaChangeCheck(chara[i]->status, chara[i]->inpc);
	}
	//時間経過
	if (battleOn){		//格闘場
		if (--duelFrame >= 250){
			duelFrame = 59;
			if (--duelSecond >= 250){
				duelSecond = 59;
				duelMinute--;
			}
		}
		if (duelMinute == 0 && duelFrame == 59){
			if (duelSecond == 3 || duelSecond == 2 || duelSecond == 1){
				sound[71]->play(false);
			}else if (duelSecond == 0){
				sound[72]->play(false);
				battleDrawOn = true;
			}
		}
	}else if (duelType == 1){		//連続撃破モード
		if (++duelFrame >= 60){
			duelFrame = 0;
			if (++duelSecond >= 60){
				duelSecond = 0;
				duelMinute++;
			}
		}
	}
	//やられ判定処理
	bool loseOn = true;
	if (!duelOn){
		for (int i = 0;i < chara.size();i++){
			if (playerNum > 0 && chara[i]->status->player > 0 && !chara[i]->status->loseOn) loseOn = false;
		}
	}else{
		if (duelType == 0){		//バトルモード
			aliveNum.clear();
			for (int i = 0;i < chara.size();i++){
				if (chara[i]->status->weaponType == 1 && !chara[i]->status->loseOn) aliveNum.push_back(chara[i]->status->party);
			}
			for (int i = 0;i < aliveNum.size();i++){
				for (int j = 0;j < aliveNum.size();j++){
					if (i != j && aliveNum[i] != aliveNum[j]) loseOn = false;
				}
			}
		}else if (duelType == 1){		//連続撃破モード
			bool playerloseOn = true;
			bool followerloseOn = true;
			for (int i = 0;i < chara.size();i++){
				if (chara[i]->status->weaponType == 1 && chara[i]->status->party > 0 && !chara[i]->status->loseOn) playerloseOn = false;
			}
			for (int i = 0;i < chara.size();i++){
				if (chara[i]->status->weaponType == 1 && chara[i]->status->party < 0) followerloseOn = false;
			}
			if (!playerloseOn && !followerloseOn) loseOn = false;
		}
	}
	if (loseOn || battleDrawOn){
		if (!duelOn){
			if (!loseStart && !bossOn){
				loseStart = true;
				loseCount = 300;
				bgms[0]->stop();
				if (bgms[1]) bgms[1]->stop();
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Lose.wav");
				bgms[0] = new Sound(fileChar, pDSDatas, true, arc);
				bgms[0]->play(false);
			}else if (!loseStart && bossOn && !bossWinOn && !fm.empty()){
				Menu = 0;
				//ボス勝利セリフ処理
				for (int i = 0;i < fm.size();i++){
					if (fm[i]->countryNum == countryNum && fm[i]->areaNum == areaNum){
						if (SpeechEnd < fm[i]->WinSpeech.size()){
							if (spchal.empty()){
								string str;
								string strr;
								int chaNum = fm[i]->BossNum[fm[i]->WinSpeech[SpeechEnd] % 10];
								//主役キャラと一致した場合
								for (int k = 0;k < leadingCharaNum.size();k++){
									if (chaNum == leadingCharaNum[k]){
										if (k == 0) chaNum = 0;
										else if (k == 1) chaNum = 2;
										else if (k == 2) chaNum = 4;
										else if (k == 3) chaNum = 5;
									}
								}
								str = CharaDataName[chaNum];
								strr = "「";
								str.append(strr);		//文字を保存
								strr = fm[i]->spc->speechString[fm[i]->WinSpeech[SpeechEnd] / 10];
								str.append(strr);		//文字を保存
								int point = str.find("○○○○○", 0);
								if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
								point = str.find("△△△△△", 0);
								if (point != string::npos){
									int player1;
									for (int h = 0;h < chara.size();h++){
										if (chara[h]->status->player == 1) player1 = h;
									}
									str.replace(point, 10, chara[player1]->status->charaName);
								}
								point = str.find("-", 0);
								if (point != string::npos){
									strr = "　";
									for (int h = 0;h < CharaDataName[chaNum].size();h += 2){
										strr.append("　");
									}
									strr.append(str.substr(point + 1, str.size()));
									str = str.substr(0, point);
								}else{
									strr = "";
								}
								spchal.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
								if (fm[i]->WinSpeech[SpeechEnd] / 10 >= 36){
									char spcChar[100];
									WCHAR spcWChar[100];
									memset(spcChar, 0, sizeof spcChar);
									memset(spcWChar, 0, sizeof spcWChar);
									sprintf(spcChar, "Sounds/serifu%d.wav", fm[i]->WinSpeech[SpeechEnd] / 10);
								//	MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
									speechSound[fm[i]->WinSpeech[SpeechEnd] / 10] = new EffectSound((LPSTR)spcChar, false);
								}
								speechSound[fm[i]->WinSpeech[SpeechEnd] / 10]->play(false);
								speakCount[0] = 500 / (speakSpeed + 1);
								SpeechEnd++;
							}
						}else if (spchal.empty()){
							bossWinOn = true;
							SpeechEnd = 0;
							loseStart = true;
							loseCount = 300;
							bgms[0]->stop();
							if (bgms[1]) bgms[1]->stop();
							if (bgms[0]) delete bgms[0];
							sprintf(fileChar, "Bgms/Lose.wav");
							bgms[0] = new Sound(fileChar, pDSDatas, true, arc);
							bgms[0]->play(false);
						}
					}
				}
			}else if (!bgms[0]->isPlaying() || loseCount == 0){
				for (int i = 0;i < chara.size();i++){
					if (chara[i]->status->player > 0){
						chara[i]->status->areachangeOn = true;
						chara[i]->status->areachangeCountry = 0;
						chara[i]->status->areachangeArea = 0;
						chara[i]->status->areachangePoint = 0;
					}
				}
			}
		}else{
			Menu = -8;
			if (!battleDrawOn) duelWait = 240;
			else duelWait = 270;
			bgms[0]->stop();
			if (bgms[1]) bgms[1]->stop();
			if (bgms[0]) delete bgms[0];
			if (!battleDrawOn) sprintf(fileChar, "Bgms/DuelFinish.wav");
			else sprintf(fileChar, "Bgms/DuelDraw.wav");
			bgms[0] = new Sound(fileChar, pDSDatas, true, arc);
			bgms[0]->play(false);
			if (duelType == 1){		//連続撃破モード
				for (int i = 0;i < chara.size();i++){
					if (chara[i]->status->weaponType == 1 && chara[i]->status->party > 0) duelPoint[chara[i]->status->party - 1] += chara[i]->status->duelPoint;
				}
			}
			duelTotalFrame += duelFrame;
			if (duelTotalFrame >= 60){
				duelTotalSecond++;
				duelTotalFrame -= 60;
			}
			duelTotalSecond += duelSecond;
			if (duelTotalSecond >= 60){
				duelTotalMinute++;
				duelTotalSecond -= 60;
			}
			duelTotalMinute += duelMinute;
		}
	}
	//画面外削除判定
	for (int i = 0;i < chara.size();i++){
		stg->DeleteAreaCheck(chara[i]->status);
	}
	
	//順位決定
	if (duelOn){
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->weaponType == 1 && chara[i]->status->loseOn && chara[i]->status->rank == 0){
				chara[i]->status->rank = rank;
				rank--;
				chara[i]->status->duelFrame = duelFrame;
				chara[i]->status->duelSecond = duelSecond;
				chara[i]->status->duelMinute = duelMinute;
			}
		}
	}
	
	//山田の巻物
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->attackType == 26){
			for (int j = 0;j < chara.size();j++){
				if (chara[j]->status->weaponType > 1 && chara[j]->status->holdType == 0){
					chara[j]->status->hitType = 11;
					chara[j]->status->rollOn = false;	//転がり状態解除
					chara[j]->status->turn = 0;	//静止時は回転状態を0に戻す
					chara[j]->status->holdStatus = NULL;
					chara[j]->status->takeStatus = NULL;
				}
				if (chara[j]->status->transformOn){
					chara[j]->status->transformOn = false;
					chara[j]->status->transformCall = true;
				}
				chara[j]->status->preserveOn = false;
				while (!chara[j]->gsp.empty()){ 	//ガード発生領域削除
					delete chara[j]->gsp.back();
					chara[j]->gsp.pop_back();
				}
				while (!chara[j]->sph.empty()){ 	//当たり判定領域削除
					delete chara[j]->sph.back();
					chara[j]->sph.pop_back();
				}
			}
		}
	}
	//ターゲット取得等処理
	bool yamadaOn = false;
	bool yamadaShootOn = false;
	for (int i = 0;i < chara.size();i++){
		//やられ時変身技解除
		if (chara[i]->status->transformOn && chara[i]->status->loseOn){
			chara[i]->status->transformOn = false;
			chara[i]->status->transformCall = true;
		}
		bool beginOn = true;
		if (chara[i]->status->targetCall){
			bool targetOn = true;
			for (int j = 0;j < coma.size();j++){
				if (coma[j]->chara == chara[i] && coma[j]->targetChara){
					chara[i]->status->targetX = coma[j]->targetChara->status->x + coma[j]->targetChara->status->moveX * 4.0;
					chara[i]->status->targetY = coma[j]->targetChara->status->y + coma[j]->targetChara->status->moveY * 4.0;
					chara[i]->status->targetZ = coma[j]->targetChara->status->z;
					chara[i]->status->targetTopographyZ = coma[j]->targetChara->status->topographyZ;
					targetOn = false;
				}
			}
			if (targetOn){
				for (int j = 0;j < chara.size();j++){
					if (((chara[i]->status->direc == 0 && 
					chara[i]->status->x - chara[j]->status->x - chara[j]->status->moveX * 4.0 >= -32.0) || 
					(chara[i]->status->direc == 1 && 
					chara[i]->status->x - chara[j]->status->x - chara[j]->status->moveX * 4.0 <= 32.0)) && 
					i != j && chara[j]->status->weaponType == 1 && !chara[j]->status->loseOn && !chara[j]->status->freezeOn && !chara[j]->status->coinOn && 
					((!duelOn && ((chara[i]->status->party > 0 && ((!partyHit && chara[j]->status->party <= 0) || partyHit)) || 		//味方が敵をターゲット
					(chara[i]->status->party < 0 && ((!enemyHit && chara[j]->status->party >= 0) || enemyHit)))) || 		//敵が味方をターゲット
					(duelOn && ((chara[i]->status->party != chara[j]->status->party) || 		//果し合い敵攻撃
					(duelPartyHit && chara[j]->status->weaponType == 1)))) && 		//果し合い仲間攻撃
					chara[i]->status->y - chara[j]->status->y - chara[j]->status->moveY * 4.0 <= 48.0 && 
					chara[i]->status->y - chara[j]->status->y - chara[j]->status->moveY * 4.0 >= -48.0){
						if (beginOn || fabs(chara[i]->status->x - chara[j]->status->x) < fabs(chara[i]->status->x - chara[i]->status->targetX)){
							beginOn = false;
							chara[i]->status->targetX = chara[j]->status->x + chara[j]->status->moveX * 4.0;
							chara[i]->status->targetY = chara[j]->status->y + chara[j]->status->moveY * 4.0;
							chara[i]->status->targetZ = chara[j]->status->z;
							chara[i]->status->targetTopographyZ = chara[j]->status->topographyZ;
						}
					}
				}
			}
		//テレポート
		}else if (chara[i]->status->teleportCall){
			int thisTarget = -1;
			bool targetOn = true;
			for (int j = 0;j < coma.size();j++){
				if (coma[j]->chara == chara[i] && coma[j]->targetChara){
					chara[i]->status->targetX = coma[j]->targetChara->status->x + coma[j]->targetChara->status->moveX * 2.0;
					chara[i]->status->targetY = coma[j]->targetChara->status->y + coma[j]->targetChara->status->moveY * 2.0;
					chara[i]->status->targetZ = coma[j]->targetChara->status->z + coma[j]->targetChara->status->moveZ * 2.0;
					chara[i]->status->targetTopographyZ = coma[j]->targetChara->status->topographyZ;
					if (coma[j]->targetChara->status->direc == 0) chara[i]->status->targetX += 32.0;
					else chara[i]->status->targetX -= 32.0;
					chara[i]->status->direc = coma[j]->targetChara->status->direc;
					targetOn = false;
				}
			}
			if (targetOn){
				for (int j = 0;j < chara.size();j++){
					if (i != j && chara[j]->status->weaponType == 1 && !chara[j]->status->loseOn && !chara[j]->status->freezeOn && !chara[j]->status->coinOn && 
//					((chara[i]->status->party > 0 && ((!partyHit && chara[j]->status->party <= 0) || partyHit)) || 		//味方が敵をターゲット
//					(chara[i]->status->party < 0 && ((!enemyHit && chara[j]->status->party >= 0) || enemyHit)))){		//敵が味方をターゲット
					((!duelOn && ((chara[i]->status->party > 0 && ((!partyHit && chara[j]->status->party <= 0) || partyHit)) || 		//味方が敵をターゲット
					(chara[i]->status->party < 0 && ((!enemyHit && chara[j]->status->party >= 0) || enemyHit)))) || 		//敵が味方をターゲット
					(duelOn && ((chara[i]->status->party != chara[j]->status->party) || 		//果し合い敵攻撃
					(duelPartyHit && chara[j]->status->weaponType == 1))))){		//果し合い仲間攻撃
						if (beginOn || fabs(chara[i]->status->x - chara[j]->status->x) + fabs(chara[i]->status->y - chara[j]->status->y) + fabs(chara[i]->status->z - chara[j]->status->z) < fabs(chara[i]->status->x - chara[i]->status->targetX) + fabs(chara[i]->status->y - chara[i]->status->targetY) + fabs(chara[i]->status->z - chara[i]->status->targetZ)){
							beginOn = false;
							thisTarget = j;
							chara[i]->status->targetX = chara[j]->status->x + chara[j]->status->moveX * 2.0;
							chara[i]->status->targetY = chara[j]->status->y + chara[j]->status->moveY * 2.0;
							chara[i]->status->targetZ = chara[j]->status->z + chara[j]->status->moveZ * 2.0;
							chara[i]->status->targetTopographyZ = chara[j]->status->topographyZ;
						}
					}
				}
				if (thisTarget >= 0){
					if (chara[thisTarget]->status->direc == 0) chara[i]->status->targetX += 32.0;
					else chara[i]->status->targetX -= 32.0;
					chara[i]->status->direc = chara[thisTarget]->status->direc;
				}
			}
		//変身技
		}else if (chara[i]->status->transformCall || chara[i]->status->transformReset){
			if (chara[i]->status->transformOn){
				int thisTarget = -1;
				bool targetOn = true;
				for (int j = 0;j < coma.size();j++){
					if (coma[j]->chara == chara[i] && coma[j]->targetChara){
						chara[i]->status->face = coma[j]->targetChara->status->facedefault;
						chara[i]->status->facetype = coma[j]->targetChara->status->facetypedefault;
						for (int k = 0;k < chara[i]->status->special.size();k++){
							chara[i]->status->special[k] = coma[j]->targetChara->status->specialdefault[k];
						}
						chara[i]->status->pStatus = coma[j]->targetChara->status->pStatus;
						chara[i]->status->kStatus = coma[j]->targetChara->status->kStatus;
						chara[i]->status->wStatus = coma[j]->targetChara->status->wStatus;
						chara[i]->status->tStatus = coma[j]->targetChara->status->tStatus;
						chara[i]->status->aStatus = coma[j]->targetChara->status->aStatus;
						chara[i]->status->jStatus = coma[j]->targetChara->status->jStatus;
						chara[i]->status->gStatus = coma[j]->targetChara->status->gStatus;
						chara[i]->status->hStatus = coma[j]->targetChara->status->hStatus;
						chara[i]->status->eMStatus = coma[j]->targetChara->status->eMStatus;
						chara[i]->status->sMStatus = coma[j]->targetChara->status->sMStatus;
						//装備アイテム反映
						if (chara[i]->status->partyStatus){
							for (int k = 0;k < chara[i]->status->partyStatus->item.size();k++){
								if (chara[i]->status->partyStatus->equipment[k] && chara[i]->status->partyStatus->item[k] == 151) il->Efficacy(enemyStatusOn, chara[i]->status->partyStatus->item[k], chara[i]->status, specialEfficacy);
							}
							for (int k = 0;k < chara[i]->status->partyStatus->equipment.size();k++){
								if (chara[i]->status->partyStatus->equipment[k]) il->Efficacy(enemyStatusOn, chara[i]->status->partyStatus->item[k], chara[i]->status, specialEfficacy);
							}
						}
						for (int k = 0;k < chara[i]->status->mysteriousOn.size();k++){
							if (chara[i]->status->mysteriousOn[k]){
								if (k == 0) chara[i]->status->pStatus += 25;
								else if (k == 1) chara[i]->status->kStatus += 25;
								else if (k == 2) chara[i]->status->wStatus += 25;
								else if (k == 3) chara[i]->status->tStatus += 25;
								else if (k == 4) chara[i]->status->aStatus += 25;
								else if (k == 5) chara[i]->status->jStatus += 25;
								else if (k == 6) chara[i]->status->gStatus += 25;
								else if (k == 7) chara[i]->status->hStatus += 25;
							}
						}
						targetOn = false;
					}
				}
				if (targetOn){
					double targetX;
					double targetY;
					double targetZ;
					for (int j = 0;j < chara.size();j++){
						if (i != j && chara[j]->status->weaponType == 1 && !chara[j]->status->loseOn && !chara[j]->status->freezeOn && !chara[j]->status->coinOn){
							if (beginOn || fabs(chara[i]->status->x - chara[j]->status->x) + fabs(chara[i]->status->y - chara[j]->status->y) + fabs(chara[i]->status->z - chara[j]->status->z) < fabs(chara[i]->status->x - targetX) + fabs(chara[i]->status->y - targetY) + fabs(chara[i]->status->z - targetZ)){
								beginOn = false;
								thisTarget = j;
								targetX = chara[j]->status->x;
								targetY = chara[j]->status->y;
								targetZ = chara[j]->status->z;
							}
						}
					}
					if (thisTarget >= 0){
						chara[i]->status->face = chara[thisTarget]->status->facedefault;
						chara[i]->status->facetype = chara[thisTarget]->status->facetypedefault;
						for (int k = 0;k < chara[i]->status->special.size();k++){
							chara[i]->status->special[k] = chara[thisTarget]->status->specialdefault[k];
						}
						chara[i]->status->pStatus = chara[thisTarget]->status->pBaseStatus;
						chara[i]->status->kStatus = chara[thisTarget]->status->kBaseStatus;
						chara[i]->status->wStatus = chara[thisTarget]->status->wBaseStatus;
						chara[i]->status->tStatus = chara[thisTarget]->status->tBaseStatus;
						chara[i]->status->aStatus = chara[thisTarget]->status->aBaseStatus;
						chara[i]->status->jStatus = chara[thisTarget]->status->jBaseStatus;
						chara[i]->status->gStatus = chara[thisTarget]->status->gBaseStatus;
						chara[i]->status->hStatus = chara[thisTarget]->status->hBaseStatus;
						chara[i]->status->eMStatus = chara[thisTarget]->status->eBaseStatus * 2;
						chara[i]->status->sMStatus = chara[thisTarget]->status->sBaseStatus * 2;
						//装備アイテム反映
						if (chara[i]->status->partyStatus){
							for (int k = 0;k < chara[i]->status->partyStatus->item.size();k++){
								if (chara[i]->status->partyStatus->equipment[k] && chara[i]->status->partyStatus->item[k] == 151) il->Efficacy(enemyStatusOn, chara[i]->status->partyStatus->item[k], chara[i]->status, specialEfficacy);
							}
							for (int k = 0;k < chara[i]->status->partyStatus->equipment.size();k++){
								if (chara[i]->status->partyStatus->equipment[k]) il->Efficacy(enemyStatusOn, chara[i]->status->partyStatus->item[k], chara[i]->status, specialEfficacy);
							}
						}
						for (int k = 0;k < chara[i]->status->mysteriousOn.size();k++){
							if (chara[i]->status->mysteriousOn[k]){
								if (k == 0) chara[i]->status->pStatus += 25;
								else if (k == 1) chara[i]->status->kStatus += 25;
								else if (k == 2) chara[i]->status->wStatus += 25;
								else if (k == 3) chara[i]->status->tStatus += 25;
								else if (k == 4) chara[i]->status->aStatus += 25;
								else if (k == 5) chara[i]->status->jStatus += 25;
								else if (k == 6) chara[i]->status->gStatus += 25;
								else if (k == 7) chara[i]->status->hStatus += 25;
							}
						}
					}
				}
			}else{
				chara[i]->status->face = chara[i]->status->facedefault;
				chara[i]->status->facetype = chara[i]->status->facetypedefault;
				for (int k = 0;k < chara[i]->status->special.size();k++){
					chara[i]->status->special[k] = chara[i]->status->specialdefault[k];
				}
				chara[i]->status->pStatus = chara[i]->status->pBaseStatus;
				chara[i]->status->kStatus = chara[i]->status->kBaseStatus;
				chara[i]->status->wStatus = chara[i]->status->wBaseStatus;
				chara[i]->status->tStatus = chara[i]->status->tBaseStatus;
				chara[i]->status->aStatus = chara[i]->status->aBaseStatus;
				chara[i]->status->jStatus = chara[i]->status->jBaseStatus;
				chara[i]->status->gStatus = chara[i]->status->gBaseStatus;
				chara[i]->status->hStatus = chara[i]->status->hBaseStatus;
				chara[i]->status->eMStatus = chara[i]->status->eBaseStatus * 2;
				chara[i]->status->sMStatus = chara[i]->status->sBaseStatus * 2;
				int revise;
				if (difficulty == 0) revise = -255;
				else if (difficulty == 1) revise = -16;
				else if (difficulty == 2) revise = -8;
				else if (difficulty == 3) revise = 0;
				else if (difficulty == 4) revise = 8;
				else if (difficulty == 5) revise = 16;
				else if (difficulty == 6) revise = 64;
				if (chara[i]->status->party >= 0) revise = 0;
				chara[i]->status->pStatus += revise;				//キャラのパンチ力
				chara[i]->status->kStatus += revise;				//キャラのキック力
				chara[i]->status->wStatus += revise;				//キャラの武器力
				chara[i]->status->tStatus += revise;				//キャラの武器投げ力
				chara[i]->status->aStatus += revise;				//キャラの素早さ
				chara[i]->status->jStatus += revise;				//キャラのジャンプ力
				chara[i]->status->gStatus += revise;				//キャラの防御力
				chara[i]->status->hStatus += revise;				//キャラの打たれ強さ
				chara[i]->status->eMStatus += revise * 2;			//キャラの気力上限
				chara[i]->status->sMStatus += revise * 2;			//キャラの体力上限
				if (chara[i]->status->pStatus < 0) chara[i]->status->pStatus = 0;
				if (chara[i]->status->kStatus < 0) chara[i]->status->kStatus = 0;
				if (chara[i]->status->wStatus < 0) chara[i]->status->wStatus = 0;
				if (chara[i]->status->tStatus < 0) chara[i]->status->tStatus = 0;
				if (chara[i]->status->aStatus < 0) chara[i]->status->aStatus = 0;
				if (chara[i]->status->jStatus < 0) chara[i]->status->jStatus = 0;
				if (chara[i]->status->gStatus < 0) chara[i]->status->gStatus = 0;
				if (chara[i]->status->hStatus < 0) chara[i]->status->hStatus = 0;
				if (chara[i]->status->eMStatus < 0) chara[i]->status->eMStatus = 0;
				if (chara[i]->status->sMStatus <= 0) chara[i]->status->sMStatus = 1;
				//装備アイテム反映
				if (chara[i]->status->partyStatus){
					for (int k = 0;k < chara[i]->status->partyStatus->item.size();k++){
						if (chara[i]->status->partyStatus->equipment[k] && chara[i]->status->partyStatus->item[k] == 151) il->Efficacy(enemyStatusOn, chara[i]->status->partyStatus->item[k], chara[i]->status, specialEfficacy);
					}
					for (int k = 0;k < chara[i]->status->partyStatus->equipment.size();k++){
						if (chara[i]->status->partyStatus->equipment[k]) il->Efficacy(enemyStatusOn, chara[i]->status->partyStatus->item[k], chara[i]->status, specialEfficacy);
					}
				}
				for (int k = 0;k < chara[i]->status->mysteriousOn.size();k++){
					if (chara[i]->status->mysteriousOn[k]){
						if (k == 0) chara[i]->status->pStatus += 25;
						else if (k == 1) chara[i]->status->kStatus += 25;
						else if (k == 2) chara[i]->status->wStatus += 25;
						else if (k == 3) chara[i]->status->tStatus += 25;
						else if (k == 4) chara[i]->status->aStatus += 25;
						else if (k == 5) chara[i]->status->jStatus += 25;
						else if (k == 6) chara[i]->status->gStatus += 25;
						else if (k == 7) chara[i]->status->hStatus += 25;
					}
				}
			}
			chara[i]->status->transformReset = false;
		//武器投げ追尾
		}else if (chara[i]->status->homingCall || chara[i]->status->boomerangCall){
			int thisTarget = -1;
			bool targetOn = true;
			chara[i]->status->targetX = 0.0;
			chara[i]->status->targetY = 0.0;
			chara[i]->status->targetZ = 0.0;
			if (chara[i]->status->holdStatus){
				for (int j = 0;j < coma.size();j++){
					if (coma[j]->chara->status == chara[i]->status->holdStatus && coma[j]->targetChara && 
					(!chara[i]->status->boomerangCall || 
					((chara[i]->status->direc == 0 && coma[j]->targetChara->status->x + coma[j]->targetChara->status->moveX * 4.0 < chara[i]->status->x) || (chara[i]->status->direc == 1 && coma[j]->targetChara->status->x + coma[j]->targetChara->status->moveX * 4.0 > chara[i]->status->x)))){
						chara[i]->status->targetX = coma[j]->targetChara->status->x + coma[j]->targetChara->status->moveX * 4.0;
						chara[i]->status->targetY = coma[j]->targetChara->status->y + coma[j]->targetChara->status->moveY * 4.0;
						chara[i]->status->targetZ = coma[j]->targetChara->status->z + coma[j]->targetChara->status->moveZ * 4.0;
						chara[i]->status->targetTopographyZ = coma[j]->targetChara->status->topographyZ;
						for (int k = 0;k < chara.size();k++){
							if (chara[k] == coma[j]->targetChara) chara[i]->status->targetChaNum = k;
						}
						targetOn = false;
					}
				}
				if (targetOn){
					for (int j = 0;j < chara.size();j++){
						if (i != j && chara[i]->status->holdStatus != chara[j]->status && chara[j]->status->weaponType == 1 && !chara[j]->status->loseOn && !chara[j]->status->freezeOn && !chara[j]->status->coinOn && 
						(!chara[i]->status->boomerangCall || 
						((chara[i]->status->direc == 0 && chara[j]->status->x + chara[j]->status->moveX * 4.0 < chara[i]->status->x) || (chara[i]->status->direc == 1 && chara[j]->status->x + chara[j]->status->moveX * 4.0 > chara[i]->status->x))) && 
//						((chara[i]->status->holdStatus->party > 0 && ((!partyHit && chara[j]->status->party <= 0) || partyHit)) || 		//味方が敵をターゲット
//						(chara[i]->status->holdStatus->party < 0 && ((!enemyHit && chara[j]->status->party >= 0) || enemyHit)))){		//敵が味方をターゲット
						((!duelOn && ((chara[i]->status->holdStatus->party > 0 && ((!partyHit && chara[j]->status->party <= 0) || partyHit)) || 		//味方が敵をターゲット
						(chara[i]->status->holdStatus->party < 0 && ((!enemyHit && chara[j]->status->party >= 0) || enemyHit)))) || 		//敵が味方をターゲット
						(duelOn && ((chara[i]->status->holdStatus->party != chara[j]->status->party) || 		//果し合い敵攻撃
						(duelPartyHit && chara[j]->status->weaponType == 1))))){		//果し合い仲間攻撃
							if (beginOn || fabs(chara[i]->status->x - chara[j]->status->x) + fabs(chara[i]->status->y - chara[j]->status->y) + fabs(chara[i]->status->z - chara[j]->status->z) < fabs(chara[i]->status->x - chara[i]->status->targetX) + fabs(chara[i]->status->y - chara[i]->status->targetY) + fabs(chara[i]->status->z - chara[i]->status->targetZ)){
								beginOn = false;
								thisTarget = j;
								chara[i]->status->targetX = chara[j]->status->x + chara[j]->status->moveX * 4.0;
								chara[i]->status->targetY = chara[j]->status->y + chara[j]->status->moveY * 4.0;
								chara[i]->status->targetZ = chara[j]->status->z + chara[j]->status->moveZ * 4.0;
								chara[i]->status->targetTopographyZ = chara[j]->status->topographyZ;
								chara[i]->status->targetChaNum = j;
							}
						}
					}
					if (thisTarget >= 0){
					}
				}
			}else{
				for (int j = 0;j < coma.size();j++){
					if (coma[j]->chara == chara[i] && coma[j]->targetChara && 
					(!chara[i]->status->boomerangCall || 
					((chara[i]->status->direc == 0 && coma[j]->targetChara->status->x + coma[j]->targetChara->status->moveX * 4.0 < chara[i]->status->x) || (chara[i]->status->direc == 1 && coma[j]->targetChara->status->x + coma[j]->targetChara->status->moveX * 4.0 > chara[i]->status->x)))){
						chara[i]->status->targetX = coma[j]->targetChara->status->x + coma[j]->targetChara->status->moveX * 4.0;
						chara[i]->status->targetY = coma[j]->targetChara->status->y + coma[j]->targetChara->status->moveY * 4.0;
						chara[i]->status->targetZ = coma[j]->targetChara->status->z + coma[j]->targetChara->status->moveZ * 4.0;
						chara[i]->status->targetTopographyZ = coma[j]->targetChara->status->topographyZ;
						for (int k = 0;k < chara.size();k++){
							if (chara[k] == coma[j]->targetChara) chara[i]->status->targetChaNum = k;
						}
						targetOn = false;
					}
				}
				if (targetOn){
					for (int j = 0;j < chara.size();j++){
						if (i != j && chara[j]->status->weaponType == 1 && !chara[j]->status->loseOn && !chara[j]->status->freezeOn && !chara[j]->status->coinOn && 
						(!chara[i]->status->boomerangCall || 
						((chara[i]->status->direc == 0 && chara[j]->status->x + chara[j]->status->moveX * 4.0 < chara[i]->status->x) || (chara[i]->status->direc == 1 && chara[j]->status->x + chara[j]->status->moveX * 4.0 > chara[i]->status->x))) && 
//						((chara[i]->status->party > 0 && ((!partyHit && chara[j]->status->party <= 0) || partyHit)) || 		//味方が敵をターゲット
//						(chara[i]->status->party < 0 && ((!enemyHit && chara[j]->status->party >= 0) || enemyHit)))){		//敵が味方をターゲット
						((!duelOn && ((chara[i]->status->party > 0 && ((!partyHit && chara[j]->status->party <= 0) || partyHit)) || 		//味方が敵をターゲット
						(chara[i]->status->party < 0 && ((!enemyHit && chara[j]->status->party >= 0) || enemyHit)))) || 		//敵が味方をターゲット
						(duelOn && ((chara[i]->status->party != chara[j]->status->party) || 		//果し合い敵攻撃
						(duelPartyHit && chara[j]->status->weaponType == 1))))){		//果し合い仲間攻撃
							if (beginOn || fabs(chara[i]->status->x - chara[j]->status->x) + fabs(chara[i]->status->y - chara[j]->status->y) + fabs(chara[i]->status->z - chara[j]->status->z) < fabs(chara[i]->status->x - chara[i]->status->targetX) + fabs(chara[i]->status->y - chara[i]->status->targetY) + fabs(chara[i]->status->z - chara[i]->status->targetZ)){
								beginOn = false;
								thisTarget = j;
								chara[i]->status->targetX = chara[j]->status->x + chara[j]->status->moveX * 4.0;
								chara[i]->status->targetY = chara[j]->status->y + chara[j]->status->moveY * 4.0;
								chara[i]->status->targetZ = chara[j]->status->z + chara[j]->status->moveZ * 4.0;
								chara[i]->status->targetTopographyZ = chara[j]->status->topographyZ;
								chara[i]->status->targetChaNum = j;
							}
						}
					}
				}
			}
		//山田の術開始
		}else if (chara[i]->status->yamadaCall){
			yamadaOn = true;
			if (chara[i]->status->yamadaStart){
				bool yamadaLearn = true;
				for (int j = 0;j < chara.size();j++){
					if (i != j && chara[j]->status->weaponType > 1 && chara[j]->status->holdType == 0 && !chara[j]->status->explosionOn){
						chara[j]->status->hitType = 40;
						chara[j]->status->jumpStart = true;
						chara[j]->status->holdStatus = chara[i]->status;
						yamadaLearn = false;
					}
				}
				if (!duelOn && chara[i]->status->party > 0){
					//山田のシュート習得
					if (yamadaLearn){
						if (chara[i]->status->weaponType == 1 && chara[i]->status->specialdefault[149] == 0 && systemTime > 0){
							chara[i]->status->specialPoint[5]++;
							if (chara[i]->status->specialPoint[5] >= 50){
								chara[i]->status->special[149] = 2;
								chara[i]->status->specialdefault[149] = 2;
								chara[i]->status->learnedNum = 149;
								sound[38]->play(false);
							}
						}
					}
				}
			}
		//山田の術発射
		}else if (chara[i]->status->yamadaLaunchCall){
			int thisTarget = -1;
			bool targetOn = true;
			chara[i]->status->targetX = 0.0;
			chara[i]->status->targetY = 0.0;
			chara[i]->status->targetZ = 0.0;
			for (int j = 0;j < coma.size();j++){
				if (coma[j]->chara == chara[i] && coma[j]->targetChara){
					chara[i]->status->targetX = coma[j]->targetChara->status->x + coma[j]->targetChara->status->moveX * 4.0;
					chara[i]->status->targetY = coma[j]->targetChara->status->y + coma[j]->targetChara->status->moveY * 4.0;
					chara[i]->status->targetZ = coma[j]->targetChara->status->z + coma[j]->targetChara->status->moveZ * 4.0;
					chara[i]->status->targetTopographyZ = coma[j]->targetChara->status->topographyZ;
					targetOn = false;
				}
			}
			if (targetOn){
				for (int j = 0;j < chara.size();j++){
					if (i != j && chara[j]->status->weaponType == 1 && !chara[j]->status->loseOn && !chara[j]->status->freezeOn && !chara[j]->status->coinOn && 
//					((chara[i]->status->party > 0 && ((!partyHit && chara[j]->status->party <= 0) || partyHit)) || 		//味方が敵をターゲット
//					(chara[i]->status->party < 0 && ((!enemyHit && chara[j]->status->party >= 0) || enemyHit)))){		//敵が味方をターゲット
					((!duelOn && ((chara[i]->status->party > 0 && ((!partyHit && chara[j]->status->party <= 0) || partyHit)) || 		//味方が敵をターゲット
					(chara[i]->status->party < 0 && ((!enemyHit && chara[j]->status->party >= 0) || enemyHit)))) || 		//敵が味方をターゲット
					(duelOn && ((chara[i]->status->party != chara[j]->status->party) || 		//果し合い敵攻撃
					(duelPartyHit && chara[j]->status->weaponType == 1))))){		//果し合い仲間攻撃
						if (beginOn || fabs(chara[i]->status->x - chara[j]->status->x) + fabs(chara[i]->status->y - chara[j]->status->y) + fabs(chara[i]->status->z - chara[j]->status->z) < fabs(chara[i]->status->x - chara[i]->status->targetX) + fabs(chara[i]->status->y - chara[i]->status->targetY) + fabs(chara[i]->status->z - chara[i]->status->targetZ)){
							beginOn = false;
							thisTarget = j;
							chara[i]->status->targetX = chara[j]->status->x + chara[j]->status->moveX * 4.0;
							chara[i]->status->targetY = chara[j]->status->y + chara[j]->status->moveY * 4.0;
							chara[i]->status->targetZ = chara[j]->status->z + chara[j]->status->moveZ * 4.0;
							chara[i]->status->targetTopographyZ = chara[j]->status->topographyZ;
						}
					}
				}
				if (thisTarget >= 0){
				}
			}
			for (int j = 0;j < chara.size();j++){
				if (i != j && chara[j]->status->weaponType > 1 && chara[j]->status->hitType == 40 && chara[j]->status->holdStatus == chara[i]->status){
					chara[j]->status->targetX = chara[i]->status->targetX;
					chara[j]->status->targetY = chara[i]->status->targetY;
					chara[j]->status->targetZ = chara[i]->status->targetZ;
					chara[j]->status->targetTopographyZ = chara[i]->status->topographyZ;
					chara[j]->status->hitType = 41;
					chara[j]->status->movestateGet = chara[i]->status->movestate;
					chara[j]->status->wStatusGet = chara[i]->status->wStatus * (40 - chara[i]->status->preserveCount) / 40;
					chara[j]->status->tStatusGet = chara[i]->status->tStatus * (40 - chara[i]->status->preserveCount) / 40;
					chara[j]->status->aStatusGet = chara[i]->status->aStatus * (40 - chara[i]->status->preserveCount) / 40;
					chara[j]->status->jStatusGet = chara[i]->status->jStatus * (40 - chara[i]->status->preserveCount) / 40;
					chara[j]->status->gStatusGet = chara[i]->status->gStatus * (40 - chara[i]->status->preserveCount) / 40;
					chara[j]->status->eMStatusGet = chara[i]->status->eMStatus * (40 - chara[i]->status->preserveCount) / 40;
					chara[j]->status->jumpStart = true;
				}
			}
		//山田のシュート開始
		}else if (chara[i]->status->yamadaShootCall){
			yamadaShootOn = true;
			for (int j = 0;j < chara.size();j++){
				if (chara[i]->status->targetChaNum != j && chara[j]->status->weaponType == 1 && chara[j]->status->holdType == 0 && !chara[j]->status->loseOn && !chara[j]->status->freezeOn && !chara[j]->status->coinOn){
					chara[j]->status->hitType = 67;
					chara[j]->status->holdStatus = chara[i]->status;
				}
			}
		//山田のシュート発射
		}else if (chara[i]->status->yamadaShootLaunchCall && chara[i]->status->targetChaNum < chara.size()){
			int thisTarget = -1;
			bool targetOn = false;
			chara[i]->status->targetX = 0.0;
			chara[i]->status->targetY = 0.0;
			chara[i]->status->targetZ = 0.0;
			if (beginOn){
				beginOn = false;
				for (int j = 0;j < chara.size();j++){
					if (chara[i]->status->targetChaNum != j && chara[j]->status->weaponType == 1 && !chara[j]->status->loseOn && !chara[j]->status->freezeOn && !chara[j]->status->coinOn){
						chara[j]->status->targetX = chara[chara[i]->status->targetChaNum]->status->x + chara[chara[i]->status->targetChaNum]->status->moveX * 4.0;
						chara[j]->status->targetY = chara[chara[i]->status->targetChaNum]->status->y + chara[chara[i]->status->targetChaNum]->status->moveY * 4.0;
						chara[j]->status->targetZ = chara[chara[i]->status->targetChaNum]->status->z + chara[chara[i]->status->targetChaNum]->status->moveZ * 4.0;
						if (chara[j]->status->targetX > chara[j]->status->x) chara[j]->status->hitDirec = 0;
						else chara[j]->status->hitDirec = 1;
						chara[j]->status->targetTopographyZ = chara[j]->status->topographyZ;
						chara[j]->status->hitType = 68;
						chara[j]->status->movestateGet = chara[i]->status->movestate;
						chara[j]->status->wStatusGet = chara[i]->status->wStatusGet;
						chara[j]->status->tStatusGet = chara[i]->status->tStatusGet;
						chara[j]->status->aStatusGet = chara[i]->status->aStatusGet;
						chara[j]->status->jStatusGet = chara[i]->status->jStatusGet;
						chara[j]->status->gStatusGet = chara[i]->status->gStatusGet;
						chara[j]->status->eMStatusGet = chara[i]->status->eMStatusGet;
						chara[j]->status->count = 2;
						chara[j]->status->attackType = 0;
						chara[j]->status->takeStatus = NULL;
						chara[j]->status->takeType = 0;
						chara[j]->status->holdType = 0;
						chara[j]->status->attackSucceed = false;
						chara[j]->status->attackHit = false;
						chara[j]->status->attackOnceSucceedOn = false;
						chara[j]->status->criticalHit = false;
						chara[j]->status->counterOn = false;
					}
				}
			}
		//罠追尾
		}else if (chara[i]->status->trapCall){
			int thisTarget = -1;
			chara[i]->status->targetX = 0.0;
			chara[i]->status->targetY = 0.0;
			chara[i]->status->targetZ = 0.0;
			for (int j = 0;j < chara.size();j++){
				if (i != j && chara[j]->status->weaponType == 1 && !chara[j]->status->loseOn && !chara[j]->status->freezeOn && !chara[j]->status->coinOn){
					if (beginOn || fabs(chara[i]->status->x - chara[j]->status->x) + fabs(chara[i]->status->y - chara[j]->status->y) + fabs(chara[i]->status->z - chara[j]->status->z) < fabs(chara[i]->status->x - chara[i]->status->targetX) + fabs(chara[i]->status->y - chara[i]->status->targetY) + fabs(chara[i]->status->z - chara[i]->status->targetZ)){
						beginOn = false;
						thisTarget = j;
						chara[i]->status->targetX = chara[j]->status->x;
						chara[i]->status->targetY = chara[j]->status->y;
						chara[i]->status->targetZ = chara[j]->status->z;
						chara[i]->status->targetTopographyZ = chara[j]->status->topographyZ;
						chara[i]->status->targetChaNum = j;
					}
				}
			}
		}
	}
	if (!yamadaOn){
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->weaponType > 1 && chara[i]->status->hitType == 40) chara[i]->status->hitType = 11;
		}
	}
	if (!yamadaShootOn){
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->weaponType == 1 && chara[i]->status->hitType == 67){
				chara[i]->status->hitType = 0;
				chara[i]->status->attackType = 0;
				chara[i]->status->movestate = 3;
				if (chara[i]->status->takeType != 0) chara[i]->status->takeType = 2;
			}
		}
	}

	//エリアチェンジの判定
	areachangeOn = false;
	mainCharaNum.clear();
	if (!duelOn){
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->player > 0 && !chara[i]->status->loseOn) mainCharaNum.push_back(chara[i]->status->player);
		}
		if (playerNum > 0 && !mainCharaNum.empty()){
			areachangeOn = true;
			for (int i = 0;i < chara.size();i++){
				if (chara[i]->status->player > 0 && !chara[i]->status->loseOn && !chara[i]->status->areachangeOn) areachangeOn = false;
			}
		}else if (!bgms[0]->isPlaying() || loseCount == 0){
			areachangeOn = false;
			for (int i = 0;i < chara.size();i++){
				if (chara[i]->status->player > 0 && chara[i]->status->loseOn && chara[i]->status->areachangeOn){
					areachangeOn = true;
					mainCharaNum.push_back(chara[i]->status->player);
				}
			}
		}
		if (areachangeOn){
			Menu = 1;
			for (int i = 0;i < chara.size();i++){
				chara[i]->status->areachangeHide = false;
			}
		}
	}


	//画面上の表示位置を計算
	moveX.clear();
	mainXChara.clear();
	bool playerOn = false;
	//リスナー速度計算
	double beforeScreenX = bk->status->screenX;
	if (duelOn){
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->weaponType == 1 && chara[i]->status->player > 0 && !chara[i]->status->loseOn) playerOn = true;
			moveX.push_back(chara[i]->status->moveX);
		}
		if (playerOn){
			for (int i = 0;i < chara.size();i++){
				if (chara[i]->status->weaponType == 1 && chara[i]->status->player > 0 && !chara[i]->status->loseOn) mainXChara.push_back(i);
			}
		}else{
			for (int i = 0;i < chara.size();i++){
				if (chara[i]->status->weaponType == 1 && chara[i]->status->party >= 0 && !chara[i]->status->loseOn) mainXChara.push_back(i);
			}
		}
	}else{
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->weaponType == 1 && chara[i]->status->player > 0 && !chara[i]->status->loseOn) mainXChara.push_back(i);
			moveX.push_back(chara[i]->status->moveX);
		}
	}
	
	screencheck = 0;
	if (mainXChara.size() == 1){
		if ((chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] < 176.0 && backX <= 0.0 && moveX[mainXChara[0]] <= 0.0)
		 || (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] > 430.0 && backX >= 640.0 - backbmp.bmWidth && moveX[mainXChara[0]] >= 0.0)){
			if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] < 176.0 && chara[mainXChara[0]]->status->screenX > 176.0 && backX <= 0.0)
				gosa = chara[mainXChara[0]]->status->screenX - 176.0;
			else if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] > 430.0 && chara[mainXChara[0]]->status->screenX < 430.0 && backX > 640.0 - backbmp.bmWidth)
				gosa = chara[mainXChara[0]]->status->screenX - 430.0;
			else gosa = 0;
			for (int i = 0;i < moveX.size();i++){
				if (i != mainXChara[0]) moveX[i] -= moveX[mainXChara[0]] + gosa;
			}
			moveX[mainXChara[0]] -= moveX[mainXChara[0]] + gosa;
			screencheck = 3;
		}
		if ((chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] < 176.0 && backX <= 0.0)
		 || (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] > 430.0 && backX >= 640.0 - backbmp.bmWidth)){
			//範囲外時の調整
			if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] < 176.0){
				for (int i = 0;i < moveX.size();i++){
					moveX[i] += 1.0;
				}
			}else if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] > 430.0){
				for (int i = 0;i < moveX.size();i++){
					moveX[i] -= 1.0;
				}
			}
		}
		//背景範囲外時の調整
		if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] - chara[mainXChara[0]]->status->x > 0.0){
			screencheck = 2;
			for (int i = 0;i < moveX.size();i++){
				moveX[i] = -(chara[mainXChara[0]]->status->screenX - chara[mainXChara[0]]->status->x);
			}
		}else if (chara[mainXChara[0]]->status->screenX + moveX[mainXChara[0]] - chara[mainXChara[0]]->status->x < 640.0 - backbmp.bmWidth){
			screencheck = 1;
			for (int i = 0;i < moveX.size();i++){
				moveX[i] = 640.0 - backbmp.bmWidth - (chara[mainXChara[0]]->status->screenX - chara[mainXChara[0]]->status->x);
			}
		}
		chara[mainXChara[0]]->status->screenX += moveX[mainXChara[0]];
		backX = chara[mainXChara[0]]->status->screenX - chara[mainXChara[0]]->status->x;
		//表示誤差修正
		defaultbackX = backX;
		for (int i = 0;i < chara.size();i++){
			if (i != mainXChara[0]){
				double backgap;
				chara[i]->status->screenX = chara[mainXChara[0]]->status->screenX + chara[i]->status->x - chara[mainXChara[0]]->status->x;
				//ちゃんとキャストすら出来てないので
				if (fabs(chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX))) >= 0.999999){
					if (chara[i]->status->screenX >= 0.0) chara[i]->status->screenX += 0.000001;
					else chara[i]->status->screenX -= 0.000001;
				}
				backgap = backX - chara[i]->status->screenX - (double)((int)(backX - chara[i]->status->screenX));
				if (backgap >= 0.499999) backgap = 1.0 - backgap;
				else if (backgap <= -0.499999) backgap = 1.0 + backgap;
				chara[i]->status->screenX += backgap;
				if (i == 1){
					defaultscreenX = chara[i]->status->screenX;
					defaultbackgap = backgap;
					defaultbackgapint = (int)(chara[i]->status->screenX);
				}
				if (chara[i]->status->screenX >= 0.0){
					if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) >= 0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) + 1;
					else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
				}else{
					if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) < -0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) - 1;
					else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
				}
			}
		}
		if (backX >= 0.0){
			if (backX - (double)((int)(backX)) >= 0.5) backX = (int)(backX) + 1;
			else backX = (int)(backX);
		}else{
			if (backX - (double)((int)(backX)) < -0.5) backX = (int)(backX) - 1;
			else backX = (int)(backX);
		}
	}else if (mainXChara.size() > 1){
		screenXAVE = 0.0;
		XAVE = 0.0;
		if (duelOn){
			if (playerOn){
				for (int i = 0;i < chara.size();i++){
					if (chara[i]->status->weaponType == 1 && chara[i]->status->player > 0 && !chara[i]->status->loseOn){
						screenXAVE += chara[i]->status->screenX;
						XAVE += chara[i]->status->x;
					}
				}
			}else{
				for (int i = 0;i < chara.size();i++){
					if (chara[i]->status->weaponType == 1 && chara[i]->status->party >= 0 && !chara[i]->status->loseOn){
						screenXAVE += chara[i]->status->screenX;
						XAVE += chara[i]->status->x;
					}
				}
			}
		}else{
			for (int i = 0;i < chara.size();i++){
				if (chara[i]->status->weaponType == 1 && chara[i]->status->player > 0 && !chara[i]->status->loseOn){
					screenXAVE += chara[i]->status->screenX;
					XAVE += chara[i]->status->x;
				}
			}
		}
		screenXAVE /= mainXChara.size();
		XAVE /= mainXChara.size();
		if (304.0 - XAVE > 0.0 || 304.0 - XAVE < 640.0 - backbmp.bmWidth){
			if (XAVE - 304.0 < 0.0){
				gosa = XAVE - 304.0;
			}else if (XAVE - 304.0 > 640.0 - backbmp.bmWidth){
				gosa = 640.0 - backbmp.bmWidth + XAVE - 304.0;
			}
			XAVE -= gosa;
		}
		if (duelOn){
			if (backX - (304.0 - XAVE) > 2.0) backX -= 1.0 + (backX - (304.0 - XAVE)) / 16.0;
			else if (backX - (304.0 - XAVE) < -2.0) backX += 1.0 - (backX - (304.0 - XAVE)) / 16.0;
			else backX = 304.0 - XAVE;
		}else backX = 304.0 - XAVE;
		for (int i = 0;i < chara.size();i++){
			chara[i]->status->screenX = backX + chara[i]->status->x;
		}
		//表示誤差修正
		for (int i = 0;i < chara.size();i++){
			double backgap;
			//ちゃんとキャストすら出来てないので
			if (fabs(chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX))) >= 0.999999){
				if (chara[i]->status->screenX >= 0.0) chara[i]->status->screenX += 0.000001;
				else chara[i]->status->screenX -= 0.000001;
			}
			backgap = backX - chara[i]->status->screenX - (double)((int)(backX - chara[i]->status->screenX));
			if (backgap >= 0.499999) backgap = 1.0 - backgap;
			else if (backgap <= -0.499999) backgap = 1.0 + backgap;
			chara[i]->status->screenX += backgap;
			if (chara[i]->status->screenX >= 0.0){
				if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) >= 0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) + 1;
				else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
			}else{
				if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) < -0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) - 1;
				else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
			}
		}
		if (backX >= 0.0){
			if (backX - (double)((int)(backX)) >= 0.5) backX = (int)(backX) + 1;
			else backX = (int)(backX);
		}else{
			if (backX - (double)((int)(backX)) < -0.5) backX = (int)(backX) - 1;
			else backX = (int)(backX);
		}
	}else if (mainXChara.size() == 0 && playerNum > 0){
		backX += 2.0;
		if (backX > 0.0) backX = 0.0;
		for (int i = 0;i < chara.size();i++){
			chara[i]->status->screenX = chara[i]->status->x + backX;
		}
		//表示誤差修正
		for (int i = 0;i < chara.size();i++){
			double backgap;
			//ちゃんとキャストすら出来てないので
			if (fabs(chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX))) >= 0.999999){
				if (chara[i]->status->screenX >= 0.0) chara[i]->status->screenX += 0.000001;
				else chara[i]->status->screenX -= 0.000001;
			}
			backgap = backX - chara[i]->status->screenX - (double)((int)(backX - chara[i]->status->screenX));
			if (backgap >= 0.499999) backgap = 1.0 - backgap;
			else if (backgap <= -0.499999) backgap = 1.0 + backgap;
			chara[i]->status->screenX += backgap;
			if (chara[i]->status->screenX >= 0.0){
				if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) >= 0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) + 1;
				else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
			}else{
				if (chara[i]->status->screenX - (double)((int)(chara[i]->status->screenX)) < -0.5) chara[i]->status->screenX = (int)(chara[i]->status->screenX) - 1;
				else chara[i]->status->screenX = (int)(chara[i]->status->screenX);
			}
		}
		if (backX >= 0.0){
			if (backX - (double)((int)(backX)) >= 0.5) backX = (int)(backX) + 1;
			else backX = (int)(backX);
		}else{
			if (backX - (double)((int)(backX)) < -0.5) backX = (int)(backX) - 1;
			else backX = (int)(backX);
		}
	}
	bk->status->screenX = backX;
	
	//３Ｄサウンドリスナー配置
	pDSListener->SetVelocity((backX - beforeScreenX) / 40.0, 0, 0, DS3D_IMMEDIATE);	// 速度(0,0,0)

	if (wonderfulCount == 481){
		for (int i = 0;i < partyStatus.size();i++){
			partyStatus[i]->outMoney = partyStatus[i]->money;
			partyStatus[i]->money = 9999999;
		}
	}else if (wonderfulCount == 1){
		for (int i = 0;i < partyStatus.size();i++){
			partyStatus[i]->money = partyStatus[i]->outMoney;
			partyStatus[i]->outMoney = 0;
		}
	}

	areachangeInitOn = false;
	if (flashCount > 0) flashCount--; 
	if (mineCount > 0) mineCount--; 
	if (eventTime > 0) eventTime--;
	if (wonderfulCount > 0) wonderfulCount--;
	if (systemTime > 0) systemTime--;
}


//店関連処理
void CScreenStage::Shop(void)
{
	
	bool eventFinishOn = false;
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->party == tradeTurn + 1) thisChara = chara[i];
	}
	//案内セリフ
	string str1;
	string str2;
	if (guidanceOn){
		vector<SpeakChara*>::iterator it2 = spchal.begin();
		int i = 0;
		while (it2 != spchal.end())  // 末尾要素まで
		{
			delete spchal[i];
			spchal.erase(it2);
		}
		it2 = spchaq.begin();
		i = 0;
		while (it2 != spchaq.end())  // 末尾要素まで
		{
			delete spchaq[i];
			spchaq.erase(it2);
		}
		if (shopType == 0){
			str1 = "さんきち「";
			str2 = "";
			if (tradeFlow == 0){	//帰還挨拶
				int mainChara;
				for (int i = 0;i < chara.size();i++){
					if (chara[i]->status->party == 1) mainChara = i;
				}
				if (!eventOn[scenarioNum] && SpeechEnd < HomeTalkSpeech[eventSpeechNum].size()){
					bool nameOn = true;
					for (int h = 0;h < spc[1]->nameOff.size();h++){
						if (spc[1]->nameOff[h] == HomeTalkSpeech[eventSpeechNum][SpeechEnd]) nameOn = false;
					}
					int chaNum = HomeTalkBossNum[eventSpeechNum];
					//主役キャラと一致した場合
					for (int k = 0;k < leadingCharaNum.size();k++){
						if (chaNum == leadingCharaNum[k]){
							if (k == 0) chaNum = 0;
							else if (k == 1) chaNum = 2;
							else if (k == 2) chaNum = 4;
							else if (k == 3) chaNum = 5;
						}
					}
					if (nameOn){
						if (chaNum >= 0) str1 = CharaDataName[chaNum];
						else str1 = "さんきち";
						str2 = "「";
						str1.append(str2);		//文字を保存
					}
					str2 = spc[1]->speechString[HomeTalkSpeech[eventSpeechNum][SpeechEnd]];
					str1.append(str2);		//文字を保存
					int point = str1.find("○○○○○", 0);
					if (point != string::npos){
						str1.replace(point, 10, CharaDataName[chaNum]);
					}
					point = str1.find("△△△△△", 0);
					if (point != string::npos){
						str1.replace(point, 10, chara[mainChara]->status->charaName);
					}
					point = str1.find("-", 0);
					if (point != string::npos){
						str2 = "";
						if (nameOn){
							str2 = "　";
							if (chaNum >= 0){
								for (int h = 0;h < CharaDataName[chaNum].size();h += 2){
									str2.append("　");
								}
							}else{
								for (int h = 0;h < 8;h += 2){
									str2.append("　");
								}
							}
						}
						str2.append(str1.substr(point + 1, str1.size()));
						str1 = str1.substr(0, point);
					}else{
						str2 = "";
					}
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
					if (subcharaCount == 0){
						subcharaMove = 1;
						subcharaCount = 52;
					}
				}else if (sankichileaveOn){
				}else{
					str1.append(spc[3]->speechString[0]);
					SpeechMake(str1, str2, "さんきち", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
					if (subcharaCount == 0){
						subcharaMove = 1;
						subcharaCount = 52;
					}
				}
			}else if (tradeFlow == 1 && !sankichileaveOn){	//用件質問
				str1.append(spc[3]->speechString[1]);
				SpeechMake(str1, str2, "さんきち", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if (tradeFlow == 3 && !sankichileaveOn){	//無事祈願
				str1.append(spc[3]->speechString[2]);
				SpeechMake(str1, str2, "さんきち", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if (tradeFlow == 4 && !sankichileaveOn){	//出発挨拶
				str1.append(spc[3]->speechString[3]);
				SpeechMake(str1, str2, "さんきち", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if ((tradeFlow == 5 || tradeFlow == 6) && !sankichileaveOn){	//仲間入れ替え
				str1.append(spc[3]->speechString[4]);
				SpeechMake(str1, str2, "さんきち", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if (tradeFlow == 7 && !sankichileaveOn){	//金品預かり
				str1.append(thisChara->status->charaName);
				str1.append(spc[3]->speechString[135]);
				SpeechMake(str1, str2, "さんきち", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if (tradeFlow == 8 && !sankichileaveOn){	//金預け引き出し
				str1.append(spc[3]->speechString[136]);
				SpeechMake(str1, str2, "さんきち", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if (tradeFlow == 11 && !sankichileaveOn){	//アイテム預け引き出し
				str1.append(spc[3]->speechString[137]);
				SpeechMake(str1, str2, "さんきち", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if ((tradeFlow == 9 || tradeFlow == 12) && !sankichileaveOn){	//預け
				str1.append(spc[3]->speechString[138]);
				SpeechMake(str1, str2, "さんきち", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if ((tradeFlow == 10 || tradeFlow == 13) && !sankichileaveOn){	//引き出し
				str1.append(spc[3]->speechString[139]);
				SpeechMake(str1, str2, "さんきち", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}
		}else if ((shopType >= 1 && shopType <= 6) || shopType == 8){
			str1 = "おみつ「";
			str2 = "";
			if (tradeFlow == 0){	//来客挨拶
				str1.append(spc[3]->speechString[5]);
				SpeechMake(str1, str2, "おみつ", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 1;
					subcharaCount = 64;
				}
			}else if (tradeFlow == 1){	//用件質問
				str1.append(spc[3]->speechString[6]);
				SpeechMake(str1, str2, "おみつ", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}else if (tradeFlow == 2){
				str1.append(spc[3]->speechString[7]);
				SpeechMake(str1, str2, "おみつ", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 1;
					subcharaCount = 64;
				}
			}else if (tradeFlow == 3){
				str1.append(spc[3]->speechString[8]);
				SpeechMake(str1, str2, "おみつ", str);
				str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
				spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}else if (tradeFlow == 4){
				str1.append(spc[3]->speechString[9]);
				SpeechMake(str1, str2, "おみつ", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}else if (tradeFlow == 5){
				str1.append(spc[3]->speechString[10]);
				SpeechMake(str1, str2, "おみつ", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}else if (tradeFlow == 6){	//所持金不足
				str1.append(spc[3]->speechString[11]);
				SpeechMake(str1, str2, "おみつ", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}else if (tradeFlow == 7){	//取引実行
				str1 = thisChara->status->charaName;
				str1.append("は　");
				str1.append(il->itemNarration[sl->shop[shopType][shopList][menuCursorY]]);
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if (tradeFlow == 8){	//実行効果
				str1 = il->efficacyNarration.front();
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if (tradeFlow == 9){	//受け取り
				str1 = thisChara->status->charaName;
				str1.append("は　");
				str1.append(il->itemName[sl->shop[shopType][shopList][menuCursorY]]);
				str1.append("を　うけとった");
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if (tradeFlow == 10){	//持ち物過多
				str1.append(spc[3]->speechString[12]);
				SpeechMake(str1, str2, "おみつ", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}
		}else if (shopType == 7){
			str1 = "おみつ「";
			str2 = "";
			if (tradeFlow == 0){	//来客挨拶
				str1.append(spc[3]->speechString[5]);
				SpeechMake(str1, str2, "おみつ", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 1;
					subcharaCount = 64;
				}
			}else if (tradeFlow == 1){	//用件質問
				str1.append(spc[3]->speechString[13]);
				SpeechMake(str1, str2, "おみつ", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}else if (tradeFlow == 2){
				str1.append(spc[3]->speechString[7]);
				SpeechMake(str1, str2, "おみつ", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 1;
					subcharaCount = 64;
				}
			}else if (tradeFlow == 3){
				str1.append(spc[3]->speechString[8]);
				SpeechMake(str1, str2, "おみつ", str);
				str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
				spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}else if (tradeFlow == 4){
				str1.append(spc[3]->speechString[14]);
				SpeechMake(str1, str2, "おみつ", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}else if (tradeFlow == 5){
				str1.append(spc[3]->speechString[15]);
				SpeechMake(str1, str2, "おみつ", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}else if (tradeFlow == 6){	//所持金不足
				str1.append(spc[3]->speechString[11]);
				SpeechMake(str1, str2, "おみつ", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}else if (tradeFlow == 7){	//取引実行
				str1 = thisChara->status->charaName;
				str1.append("は　");
				str1.append(il->itemNarration[sl->shop[shopType][shopList][menuCursorY]]);
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if (tradeFlow == 8){	//実行効果
				str1 = il->efficacyNarration.front();
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if (tradeFlow == 9){	//受け取り
				str1 = thisChara->status->charaName;
				str1.append("は　");
				str1.append(il->itemName[sl->shop[shopType][shopList][menuCursorY]]);
				str1.append("を　うけとった");
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if (tradeFlow == 10){	//持ち物過多
				str1.append(spc[3]->speechString[12]);
				SpeechMake(str1, str2, "おみつ", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}
		//賭場
		}else if (shopType == 9){
			str1 = "おもん「";
			str2 = "";
			if (!gambleOn){
				if (tradeFlow == 0){	//来客挨拶
					str1.append(spc[3]->speechString[16]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
					subcharaMove = 1;
					subcharaCount = 56;
				}else if (tradeFlow == 1){	//退去
					str1.append(spc[3]->speechString[17]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}
			}else{
				if (tradeFlow == 0){	//来客挨拶
					str1.append(spc[3]->speechString[5]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
					subcharaMove = 1;
					subcharaCount = 56;
				}else if (tradeFlow == 1){	//用件質問
					str1.append(spc[3]->speechString[18]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 2){	//退去
					str1.append(spc[3]->speechString[7]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 3){	//勝負参加確認
					str1.append(spc[3]->speechString[19]);
					SpeechMake(str1, str2, "おもん", str);
					str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
					spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 4){	//札購入
					str1.append(spc[3]->speechString[20]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 5){	//所持金不足
					str1.append(spc[3]->speechString[11]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 6){	//購入確認
					str1 = "おもん「";
					int j = 0;
					int figure = 1;
					string thisString;
					for (int i = 0;i < inputTipNum.size();i++){
						j += inputTipNum[i] * figure;
						figure *= 10;
					}
					j *= 10;
					if (thisChara->status->taxOn){
						if (j / 10 < 1) j++;
						else j *= 1.1;
					}
					sprintf(statuschar, "%d0", j % 10);
					str = statuschar;
					thisString = statuschar;
					j = j / 10;
					for (int k = 0;k < 5;k++){
						if (j > 0){
							sprintf(statuschar, "%d0", j % 10);
							str = statuschar;
							j = j / 10;
						}else{
							str = "";
						}
						str.append(thisString);
						thisString = str;
					}
					thisString = "文";
					str.append(thisString);
					str1.append(str);
					str1.append(spc[3]->speechString[21]);
					SpeechMake(str1, str2, "おもん", str);
					str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
					spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 7){		//感謝
					str1.append(spc[3]->speechString[10]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 8){	//用件再質問
					str1.append(spc[3]->speechString[14]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 9){	//勝負参加受付
					str1.append(spc[3]->speechString[22]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 10){	//勝負選択
					str1.append(spc[3]->speechString[23]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 11){	//丁半コマ選択
					str1.append(spc[3]->speechString[24]);
					str2 = "　　　　";
					if (tradeTurn < playerNum){
						if (tradeTurn == 0) str2.append("１Ｐ");
						else if (tradeTurn == 1) str2.append("２Ｐ");
						else if (tradeTurn == 2) str2.append("３Ｐ");
						else if (tradeTurn == 3) str2.append("４Ｐ");
					}else{
						if (tradeTurn - playerNum == 0) str2.append("１Ｃ");
						else if (tradeTurn - playerNum == 1) str2.append("２Ｃ");
						else if (tradeTurn - playerNum == 2) str2.append("３Ｃ");
						else if (tradeTurn - playerNum == 3) str2.append("４Ｃ");
					}
					str2.append(spc[3]->speechString[25]);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 12){	//丁半コマ確認
					menuCursorX = 0;
					str1.append(spc[3]->speechString[8]);
					SpeechMake(str1, str2, "おもん", str);
					str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
					spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 13){	//所持札不足
					str1.append(spc[3]->speechString[26]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 14){	//丁半開始
					str1.append(spc[3]->speechString[27]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
					subcharaMove = 2;
					subcharaCount = 140;
				}else if (tradeFlow == 15){	//丁半確認
					str1.append(spc[3]->speechString[28]);
					SpeechMake(str1, str2, "おもん", str);
					str2 = "　　　　　　　ちょう　　　　　　　　　はん";
					spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
					menuCursorX = 0;
					speechFinishOn = false;
				}else if (tradeFlow == 16){	//丁半結果
					int j = dice1;
					sprintf(statuschar, "%d0", j % 10);
					str = statuschar;
					str1.append(str);
					str1.append("　");
					j = dice2;
					sprintf(statuschar, "%d0", j % 10);
					str = statuschar;
					str1.append(str);
					str1.append("の　");
					if ((dice1 + dice2) % 2 == 0){
						str1.append("ちょう");
					}else{
						str1.append("はん");
					}
					str1.append(spc[3]->speechString[29]);
					SpeechMake(str1, str2, "おもん", str);
					spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
					subcharaMove = 1;
					subcharaCount = 56;
				}else if (tradeFlow == 17){	//丁半勝敗
					if (tradeTurn < playerNum){
						if (tradeTurn == 0) str1.append("１Ｐ");
						else if (tradeTurn == 1) str1.append("２Ｐ");
						else if (tradeTurn == 2) str1.append("３Ｐ");
						else if (tradeTurn == 3) str1.append("４Ｐ");
					}else{
						if (tradeTurn - playerNum == 0) str1.append("１Ｃ");
						else if (tradeTurn - playerNum == 1) str1.append("２Ｃ");
						else if (tradeTurn - playerNum == 2) str1.append("３Ｃ");
						else if (tradeTurn - playerNum == 3) str1.append("４Ｃ");
					}
					str1.append(spc[3]->speechString[30]);
					SpeechMake(str1, str2, "おもん", str);
					if ((dice1 + dice2) % 2 == oddeven[tradeTurn]){
						str1.append("かち");
					}else{
						str1.append("まけ");
					}
					str1.append(spc[3]->speechString[31]);
					SpeechMake(str1, str2, "おもん", str);
					str2 = "";
					spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 18 || tradeFlow == 28){	//丁半再質問
					str1.append(spc[3]->speechString[14]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 19){	//おいちょかぶ選択
					str1 = "";
					str2 = "";
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
					subcharaMove = 4;
					subcharaCount = 80;
				}else if (tradeFlow == 20){	//おいちょかぶコマ選択
					str1.append(spc[3]->speechString[32]);
					str2 = "　　　　";
					if (tradeTurn < playerNum){
						if (tradeTurn == 0) str2.append("１Ｐ");
						else if (tradeTurn == 1) str2.append("２Ｐ");
						else if (tradeTurn == 2) str2.append("３Ｐ");
						else if (tradeTurn == 3) str2.append("４Ｐ");
					}else{
						if (tradeTurn - playerNum == 0) str2.append("１Ｃ");
						else if (tradeTurn - playerNum == 1) str2.append("２Ｃ");
						else if (tradeTurn - playerNum == 2) str2.append("３Ｃ");
						else if (tradeTurn - playerNum == 3) str2.append("４Ｃ");
					}
					str2.append(spc[3]->speechString[25]);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 21 || tradeFlow == 24){	//おいちょかぶコマ確認
					menuCursorX = 0;
					str1.append(spc[3]->speechString[8]);
					SpeechMake(str1, str2, "おもん", str);
					str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
					spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 22){	//所持札不足
					str1.append(spc[3]->speechString[26]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 23){	//おいちょかぶ選択
					str1.append(spc[3]->speechString[33]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 25){	//おいちょかぶ配布
					if (tradeTurn < playerNum){
						if (tradeTurn == 0) str1.append("１Ｐ");
						else if (tradeTurn == 1) str1.append("２Ｐ");
						else if (tradeTurn == 2) str1.append("３Ｐ");
						else if (tradeTurn == 3) str1.append("４Ｐ");
					}else{
						if (tradeTurn - playerNum == 0) str1.append("１Ｃ");
						else if (tradeTurn - playerNum == 1) str1.append("２Ｃ");
						else if (tradeTurn - playerNum == 2) str1.append("３Ｃ");
						else if (tradeTurn - playerNum == 3) str1.append("４Ｃ");
					}
					str1.append(spc[3]->speechString[34]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
					subcharaMove = 6;
					subcharaCount = 20;
				}else if (tradeFlow == 26){	//おいちょかぶ追加確認
					str1.append(spc[3]->speechString[35]);
					SpeechMake(str1, str2, "おもん", str);
					str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
					spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 27){	//おいちょかぶ自札結果
					if (tradeTurn < playerNum){
						if (tradeTurn == 0) str1.append("１Ｐ");
						else if (tradeTurn == 1) str1.append("２Ｐ");
						else if (tradeTurn == 2) str1.append("３Ｐ");
						else if (tradeTurn == 3) str1.append("４Ｐ");
					}else{
						if (tradeTurn - playerNum == 0) str1.append("１Ｃ");
						else if (tradeTurn - playerNum == 1) str1.append("２Ｃ");
						else if (tradeTurn - playerNum == 2) str1.append("３Ｃ");
						else if (tradeTurn - playerNum == 3) str1.append("４Ｃ");
					}
					str1.append(spc[3]->speechString[36]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 29){	//シロクの逃げ確認
					str1.append(spc[3]->speechString[37]);
					SpeechMake(str1, str2, "おもん", str);
					str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
					spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 30){	//おいちょかぶ親勝負開始
					str1.append(spc[3]->speechString[38]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
					subcharaMove = 6;
					subcharaCount = 20;
				}else if (tradeFlow == 31){	//おいちょかぶ親再引き
					str1.append(spc[3]->speechString[39]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
					subcharaMove = 6;
					subcharaCount = 20;
				}else if (tradeFlow == 32){	//おいちょかぶ親確認
					str1.append(spc[3]->speechString[28]);
					SpeechMake(str1, str2, "おもん", str);
					spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
					menuCursorX = 0;
					speechFinishOn = false;
				}else if (tradeFlow == 33){	//おいちょかぶ親結果
					if (dealerCard.size() == 2 && ((dealerCard[0] == 9 && dealerCard[1] == 1) || (dealerCard[0] == 1 && dealerCard[1] == 9))){
						str1.append("くっぴん");
					}else if (dealerCard.size() == 3 && dealerCard[0] == dealerCard[1] && dealerCard[0] == dealerCard[2]){
						str1.append("あらし");
					}else{
						int j = 0;
						for (int i = 0;i < dealerCard.size();i++){
							j += dealerCard[i];
						}
						j %= 10;
						sprintf(statuschar, "%d0", j);
						str = statuschar;
						str1.append(str);
					}
					str1.append(spc[3]->speechString[29]);
					SpeechMake(str1, str2, "おもん", str);
					spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 34){	//おいちょかぶ勝敗
					str1 = "おもん「";
					if (tradeTurn < playerNum){
						if (tradeTurn == 0) str1.append("１Ｐ");
						else if (tradeTurn == 1) str1.append("２Ｐ");
						else if (tradeTurn == 2) str1.append("３Ｐ");
						else if (tradeTurn == 3) str1.append("４Ｐ");
					}else{
						if (tradeTurn - playerNum == 0) str1.append("１Ｃ");
						else if (tradeTurn - playerNum == 1) str1.append("２Ｃ");
						else if (tradeTurn - playerNum == 2) str1.append("３Ｃ");
						else if (tradeTurn - playerNum == 3) str1.append("４Ｃ");
					}
					str1.append(spc[3]->speechString[30]);
					SpeechMake(str1, str2, "おもん", str);
					//ピンばさみ
					if (playerCard[selectCard[tradeTurn]].size() == 3 && playerCard[selectCard[tradeTurn]][0] == 1 && playerCard[selectCard[tradeTurn]][2] == 1 && playerCard[selectCard[tradeTurn]][1] != 1){
						str1.append("ぴんばさみ　で　かち");
					//親のアラシ
					}else if (dealerCard.size() == 3 && dealerCard[0] == dealerCard[1] && dealerCard[0] == dealerCard[2]){
						str1.append("まけ");
					//子のアラシ
					}else if (playerCard[selectCard[tradeTurn]].size() == 3 && playerCard[selectCard[tradeTurn]][0] == playerCard[selectCard[tradeTurn]][1] && playerCard[selectCard[tradeTurn]][0] == playerCard[selectCard[tradeTurn]][2]){
						str1.append("あらし　で　かち");
					//親のクッピン
					}else if (dealerCard.size() == 2 && ((dealerCard[0] == 9 && dealerCard[1] == 1) || (dealerCard[0] == 1 && dealerCard[1] == 9))){
						str1.append("まけ");
					//子のシッピン
					}else if (playerCard[selectCard[tradeTurn]].size() == 2 && ((playerCard[selectCard[tradeTurn]][0] == 4 && playerCard[selectCard[tradeTurn]][1] == 1) || (playerCard[selectCard[tradeTurn]][0] == 1 && playerCard[selectCard[tradeTurn]][1] == 4))){
						str1.append("しっぴん　で　かち");
					}else{
						byte playerBet = 0;
						byte dealerBet = 0;
						for (int i = 0;i < playerCard[selectCard[tradeTurn]].size();i++){
							playerBet += playerCard[selectCard[tradeTurn]][i];
						}
						for (int i = 0;i < dealerCard.size();i++){
							dealerBet += dealerCard[i];
						}
						if (playerBet % 10 > dealerBet % 10) str1.append("かち");
						else if (playerBet % 10 == dealerBet % 10) str1.append("ひきわけ");
						else str1.append("まけ");
					}
					str1.append(spc[3]->speechString[31]);
					SpeechMake(str1, str2, "おもん", str);
					str2 = "";
					spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 35){	//景品交換メニュー選択
					str1.append(spc[3]->speechString[6]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 36){	//景品交換確認
					str1.append(spc[3]->speechString[8]);
					SpeechMake(str1, str2, "おもん", str);
					str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
					spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 37){	//景品交換感謝
					str1.append(spc[3]->speechString[10]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 38){	//景品交換所持札不足
					str1.append(spc[3]->speechString[40]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 39){	//景品受け取り
					str1 = thisChara->status->charaName;
					str1.append("は　");
					str1.append(il->itemName[sl->shop[shopType][shopList][menuCursorY]]);
					str1.append("を　うけとった");
					str2 = "";
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 40){	//持ち物過多
					str1.append(spc[3]->speechString[12]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}
			}
		//謎の店
		}else if (shopType == 10){
			str1 = "らおちぇん「";
			str2 = "";
			if (tradeFlow == 0){	//来客挨拶
				str1.append(spc[3]->speechString[5]);
				SpeechMake(str1, str2, "らおちぇん", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 1;
					subcharaCount = 64;
				}
			}else if (tradeFlow == 1){	//用件質問
				str1.append(spc[3]->speechString[6]);
				SpeechMake(str1, str2, "らおちぇん", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}else if (tradeFlow == 2){
				str1.append(spc[3]->speechString[7]);
				SpeechMake(str1, str2, "らおちぇん", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 1;
					subcharaCount = 64;
				}
				for (int i = 0;i < specialCountry.size();i++){
					if (specialCountry[i] == countryNum && specialArea[i] == areaNum){
						if (mapProperty[i] == 0) mapProperty[i] = 1;
					}
				}
			}else if (tradeFlow == 3){
				str1.append(spc[3]->speechString[8]);
				SpeechMake(str1, str2, "らおちぇん", str);
				str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
				spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}else if (tradeFlow == 4){
				str1.append(spc[3]->speechString[9]);
				SpeechMake(str1, str2, "らおちぇん", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}else if (tradeFlow == 5){
				str1.append(spc[3]->speechString[10]);
				SpeechMake(str1, str2, "らおちぇん", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}else if (tradeFlow == 6){	//所持金不足
				str1.append(spc[3]->speechString[11]);
				SpeechMake(str1, str2, "らおちぇん", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}else if (tradeFlow == 7){	//取引実行
				str1 = thisChara->status->charaName;
				str1.append("は　");
				str1.append(il->itemNarration[sl->shop[shopType][shopList][menuCursorY]]);
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if (tradeFlow == 8){	//実行効果
				str1 = il->efficacyNarration.front();
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if (tradeFlow == 9){	//受け取り
				str1 = thisChara->status->charaName;
				str1.append("は　");
				str1.append(il->itemName[sl->shop[shopType][shopList][menuCursorY]]);
				str1.append("を　うけとった");
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if (tradeFlow == 10){	//持ち物過多
				str1.append(spc[3]->speechString[12]);
				SpeechMake(str1, str2, "らおちぇん", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				if (subcharaCount == 0){
					subcharaMove = 2;
					subcharaCount = 88;
				}
			}
		//格闘場
		}else if (shopType == 11){
			str1 = "ゆずね「";
			str2 = "";
			if (!gambleOn){
				if (tradeFlow == 0){	//来客挨拶
					str1.append(spc[3]->speechString[41]);
					SpeechMake(str1, str2, "ゆずね", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
					subcharaMove = 1;
					subcharaCount = 56;
				}else if (tradeFlow == 1){	//退去
					str1.append(spc[3]->speechString[17]);
					SpeechMake(str1, str2, "ゆずね", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}
			}else{
				if (tradeFlow == 0){	//来客挨拶
					str1.append(spc[3]->speechString[5]);
					SpeechMake(str1, str2, "ゆずね", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
					subcharaMove = 1;
					subcharaCount = 56;
				}else if (tradeFlow == 1){	//用件質問
					str1.append(spc[3]->speechString[18]);
					SpeechMake(str1, str2, "ゆずね", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 2){	//退去
					str1.append(spc[3]->speechString[7]);
					SpeechMake(str1, str2, "ゆずね", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 3){	//勝負参加確認
					str1.append(spc[3]->speechString[19]);
					SpeechMake(str1, str2, "おもん", str);
					str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
					spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 4){	//用件再質問
					str1.append(spc[3]->speechString[14]);
					SpeechMake(str1, str2, "おもん", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 5){	//勝負参加受付
					str1.append(spc[3]->speechString[22]);
					SpeechMake(str1, str2, "ゆずね", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}else if (tradeFlow == 6){	//参戦者紹介
					str1.append(spc[3]->speechString[42]);
					SpeechMake(str1, str2, "ゆずね", str);
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				}
			}
		}
		speakCount[0] = 500 / (speakSpeed + 1);
		guidanceOn = false;
	}
	
	
if (0){
}

	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int x = 0;
	int y = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	if (shopType == 0){		//文蔵家
		if (tradeFlow >= 7 && tradeTurn < playerNum){
			xPush = inpc[tradeTurn]->xPush;
			yPush = inpc[tradeTurn]->yPush;
			x = inpc[tradeTurn]->x;
			y = inpc[tradeTurn]->y;
			punchPush = inpc[tradeTurn]->punchPush;
			kickPush = inpc[tradeTurn]->kickPush;
			selectPush = inpc[tradeTurn]->selectPush;
			startPush = inpc[tradeTurn]->startPush;
		}else{
			for (int i = 0;i < playerNum;i++){
				if (inpc[i]->xPush > 0){
					xPush = 1;
					inputEnd = true;
				}else if (inpc[i]->xPush < 0){
					xPush = -1;
					inputEnd = true;
				}
				if (inpc[i]->yPush > 0){
					yPush = 1;
					inputEnd = true;
				}else if (inpc[i]->yPush < 0){
					yPush = -1;
					inputEnd = true;
				}
				if (inpc[i]->x > 0){
					x = 1;
					inputEnd = true;
				}else if (inpc[i]->x < 0){
					x = -1;
					inputEnd = true;
				}
				if (inpc[i]->y > 0){
					y = 1;
					inputEnd = true;
				}else if (inpc[i]->y < 0){
					y = -1;
					inputEnd = true;
				}
				if (inpc[i]->punchPush > 0){
					punchPush = 1;
					inputEnd = true;
				}
				if (inpc[i]->kickPush > 0){
					kickPush = 1;
					inputEnd = true;
				}
				if (inpc[i]->selectPush > 0){
					selectPush = 1;
					inputEnd = true;
				}
				if (inpc[i]->startPush > 0){
					startPush = 1;
					inputEnd = true;
				}
				if (inputEnd) break;
			}
		}
		if (tradeFlow == 0){	//帰還挨拶
			if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
				guidanceOn = true;
				if (!eventOn[scenarioNum]){
					SpeechEnd++;
					if (SpeechEnd >= HomeTalkSpeech[eventSpeechNum].size()){
						tradeFlow = 2;
					}
				}else{
					tradeFlow = 1;
				}
			}
		}else if (tradeFlow == 1){	//用件質問
			if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
				guidanceOn = true;
				tradeFlow = 2;
			}
		}else if (tradeFlow == 2){	//メニュー選択、再選択
			if (yPush > 0) menuCursorY++;
			else if (yPush < 0) menuCursorY--;
			if (menuCursorY < 0) menuCursorY++;
			else if (menuCursorY > 3) menuCursorY--;
			else if (yPush != 0) sound[23]->play(false);
			if (kickPush > 0){
				if (menuCursorY != 3){
					menuCursorY = 3;
				}else{
					guidanceOn = true;
					tradeFlow = 3;
				}
				sound[23]->play(false);
			}
			if (punchPush > 0){
				if (menuCursorY == 0){		//仲間チェンジ
					guidanceOn = true;
					tradeFlow = 5;
				}else if (menuCursorY == 1){		//武器持ち出し
					int weaponNum = 0;
					for (int i = 0;i < chara.size();i++){
						if (chara[i]->status->weaponType >= 2){
							if (!chara[i]->dsp->holdStatus || 
							(chara[i]->dsp->holdStatus && chara[i]->dsp->holdStatus->player == 0)) weaponNum++;
						}
					}
					if (weaponMaxNum >= weaponNum + playerNum){
						guidanceOn = true;
						tradeFlow = 6;
					}
				}else if (menuCursorY == 2){		//金品預かり
					menuCursorY = 0;
					tradeTurn = 0;
					guidanceOn = true;
					tradeFlow = 7;
				}else{
					guidanceOn = true;
					tradeFlow = 3;
				}
				sound[23]->play(false);
			}
		}else if (tradeFlow == 3){	//無事祈願
			if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
				guidanceOn = true;
				tradeFlow = 4;
			}
		}else if (tradeFlow == 4){	//出発挨拶
			if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
				menuCursorY = 0;
				guidanceOn = true;
				Menu = 0;
				indicationPage = 0;
				indicationX = 0;
				if (!eventOn[scenarioNum]) eventFinishOn = true;
				mainCharaMove.clear();
				mainCharaCount.clear();
				eventTime = 36000;
				//キャラ情報初期化
				for (int i = 0;i < chara.size();i++){
					if (chara[i]->status->party > 0){
						chara[i]->ShopReset(stg->topographyWidth, stg->topographyDepth);
						stg->ShopPointReset(chara[i]->status, nextPoint);
					}
				}
				for (int i = 0;i < chara.size();i++){
					chara[i]->status->areachangeOn = false;
					if (chara[i]->status->player > 0) chara[i]->status->screenX = 304.0;
				}
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
				sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				if (!bossOn){
					bgms[0]->play(true);
				}else{
					bgms[1]->play(true);
				}
			}
		}else if (tradeFlow == 5){	//仲間入れ替え
			if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
				Menu = 51;
				if (!eventOn[scenarioNum]) eventFinishOn = true;
				guidanceOn = true;
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Menu.wav");
				sprintf(fileIntroChar, "Bgms/Menu.txt");
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				bgms[0]->play(true);
			}
		}else if (tradeFlow == 6){	//武器持ち出し
			if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
				Menu = 52;
				if (!eventOn[scenarioNum]) eventFinishOn = true;
				guidanceOn = true;
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Menu.wav");
				sprintf(fileIntroChar, "Bgms/Menu.txt");
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				bgms[0]->play(true);
			}
		}else if (tradeFlow == 7){	//金品預け引き出し選択
			if (yPush > 0) menuCursorY++;
			else if (yPush < 0) menuCursorY--;
			if (menuCursorY < 0) menuCursorY++;
			else if (menuCursorY >= 3) menuCursorY--;
			else if (yPush != 0) sound[23]->play(false);
			if (kickPush > 0){
				if (menuCursorY != 2){
					menuCursorY = 2;
				}else{
					guidanceOn = true;
					tradeTurn++;
					menuCursorY = 0;
				}
				sound[23]->play(false);
			}else if (punchPush > 0){
				if (menuCursorY == 0){		//金
					guidanceOn = true;
					tradeFlow = 8;
				}else if (menuCursorY == 1){		//アイテム
					guidanceOn = true;
					tradeFlow = 11;
				}else{
					guidanceOn = true;
					tradeTurn++;
				}
				menuCursorY = 0;
				sound[23]->play(false);
			}
			if (tradeTurn >= playerNum + COMNum){
				menuCursorY = 2;
				guidanceOn = true;
				tradeFlow = 2;
			}
		}else if (tradeFlow == 8){	//金預け引き出し選択
			if (yPush > 0) menuCursorY++;
			else if (yPush < 0) menuCursorY--;
			if (menuCursorY < 0) menuCursorY++;
			else if (menuCursorY >= 2) menuCursorY--;
			else if (yPush != 0) sound[23]->play(false);
			if (kickPush > 0){
				menuCursorY = 0;
				guidanceOn = true;
				tradeFlow = 7;
				sound[23]->play(false);
			}else if (punchPush > 0){
				if (menuCursorY == 0){		//預ける
					guidanceOn = true;
					tradeFlow = 9;
				}else{		//引き出す
					guidanceOn = true;
					tradeFlow = 10;
				}
				inputTipNum.clear();
				for (int i = 0;i < 7;i++){
					inputTipNum.push_back(0);
				}
				inputTipFigure = 0;
				sound[23]->play(false);
			}
		}else if (tradeFlow == 9){	//金預け
			if (yPush < 0) inputTipNum[inputTipFigure]++;
			else if (yPush > 0) inputTipNum[inputTipFigure]--;
			
			if (y < 0 && yPushCount < 32) yPushCount++;
			else if (y > 0 && yPushCount > -32) yPushCount--;
			else if (y == 0) yPushCount = 0;
			if (yPushCount == 32){
				inputTipNum[inputTipFigure]++;
				yPushCount -= 4;
				sound[23]->play(false);
			}else if (yPushCount == -32){
				inputTipNum[inputTipFigure]--;
				yPushCount += 4;
				sound[23]->play(false);
			}
			if (inputTipNum[inputTipFigure] > 250) inputTipNum[inputTipFigure] = 9;
			else if (inputTipNum[inputTipFigure] > 9) inputTipNum[inputTipFigure] = 0;
			if (yPush != 0) sound[23]->play(false);
			
			if (xPush < 0) inputTipFigure++;
			else if (xPush > 0) inputTipFigure--;
			
			if (x < 0 && xPushCount < 32) xPushCount++;
			else if (x > 0 && xPushCount > -32) xPushCount--;
			else if (x == 0) xPushCount = 0;
			if (xPushCount == 32){
				inputTipFigure++;
				xPushCount -= 4;
				sound[23]->play(false);
			}else if (xPushCount == -32){
				inputTipFigure--;
				xPushCount += 4;
				sound[23]->play(false);
			}
			if (inputTipFigure > 250) inputTipFigure++;
			else if (inputTipFigure >= 7) inputTipFigure--;
			else if (xPush != 0) sound[23]->play(false);
			if (kickPush > 0){
				guidanceOn = true;
				tradeFlow = 8;
				inputTipNum.clear();
				inputTipFigure = 0;
			}else if (punchPush > 0){
				int inputTip = 0;
				int figure = 1;
				for (int i = 0;i < inputTipNum.size();i++){
					inputTip += inputTipNum[i] * figure;
					figure *= 10;
				}
				if (inputTip != 0 && inputTip <= thisChara->status->partyStatus->money){
					thisChara->status->partyStatus->putMoney += inputTip;
					thisChara->status->partyStatus->money -= inputTip;
					inputTipNum.clear();
					for (int i = 0;i < 7;i++){
						inputTipNum.push_back(0);
					}
					sound[37]->play(false);
				}
			}
		}else if (tradeFlow == 10){	//金引き出し
			if (yPush < 0) inputTipNum[inputTipFigure]++;
			else if (yPush > 0) inputTipNum[inputTipFigure]--;
			
			if (y < 0 && yPushCount < 32) yPushCount++;
			else if (y > 0 && yPushCount > -32) yPushCount--;
			else if (y == 0) yPushCount = 0;
			if (yPushCount == 32){
				inputTipNum[inputTipFigure]++;
				yPushCount -= 4;
				sound[23]->play(false);
			}else if (yPushCount == -32){
				inputTipNum[inputTipFigure]--;
				yPushCount += 4;
				sound[23]->play(false);
			}
			if (inputTipNum[inputTipFigure] > 250) inputTipNum[inputTipFigure] = 9;
			else if (inputTipNum[inputTipFigure] > 9) inputTipNum[inputTipFigure] = 0;
			if (yPush != 0) sound[23]->play(false);
			
			if (xPush < 0) inputTipFigure++;
			else if (xPush > 0) inputTipFigure--;
			
			if (x < 0 && xPushCount < 32) xPushCount++;
			else if (x > 0 && xPushCount > -32) xPushCount--;
			else if (x == 0) xPushCount = 0;
			if (xPushCount == 32){
				inputTipFigure++;
				xPushCount -= 4;
				sound[23]->play(false);
			}else if (xPushCount == -32){
				inputTipFigure--;
				xPushCount += 4;
				sound[23]->play(false);
			}
			if (inputTipFigure > 250) inputTipFigure++;
			else if (inputTipFigure >= 7) inputTipFigure--;
			else if (xPush != 0) sound[23]->play(false);
			if (kickPush > 0){
				guidanceOn = true;
				tradeFlow = 8;
				inputTipNum.clear();
				inputTipFigure = 0;
			}else if (punchPush > 0){
				int inputTip = 0;
				int figure = 1;
				for (int i = 0;i < inputTipNum.size();i++){
					inputTip += inputTipNum[i] * figure;
					figure *= 10;
				}
				if (inputTip != 0 && inputTip <= thisChara->status->partyStatus->putMoney){
					thisChara->status->partyStatus->putMoney -= inputTip;
					thisChara->status->partyStatus->money += inputTip;
					inputTipNum.clear();
					for (int i = 0;i < 7;i++){
						inputTipNum.push_back(0);
					}
					sound[37]->play(false);
				}
			}
		}else if (tradeFlow == 11){	//アイテム預け引き出し選択
			if (yPush > 0) menuCursorY++;
			else if (yPush < 0) menuCursorY--;
			if (menuCursorY < 0) menuCursorY++;
			else if (menuCursorY >= 2) menuCursorY--;
			else if (yPush != 0) sound[23]->play(false);
			if (kickPush > 0){
				menuCursorY = 1;
				guidanceOn = true;
				tradeFlow = 7;
				sound[23]->play(false);
			}else if (punchPush > 0){
				if (menuCursorY == 0){		//預ける
					guidanceOn = true;
					tradeFlow = 12;
				}else{		//引き出す
					guidanceOn = true;
					tradeFlow = 13;
					menuCursorX = 0;
				}
				menuCursorY = 0;
				sound[23]->play(false);
			}
		}else if (tradeFlow == 12){	//アイテム預け
			if (thisChara->status->partyStatus->item.size() > 0){
				if (yPush > 0) menuCursorY++;
				else if (yPush < 0) menuCursorY--;
				
				if (y > 0 && yPushCount < 32) yPushCount++;
				else if (y < 0 && yPushCount > -32) yPushCount--;
				else if (y == 0) yPushCount = 0;
				if (yPushCount == 32){
					menuCursorY++;
					yPushCount -= 4;
					sound[23]->play(false);
				}else if (yPushCount == -32){
					menuCursorY--;
					yPushCount += 4;
					sound[23]->play(false);
				}
				if (menuCursorY < 0) menuCursorY++;
				else if (menuCursorY >= thisChara->status->partyStatus->item.size()) menuCursorY--;
				else if (yPush != 0) sound[23]->play(false);
			}
			if (kickPush > 0){
				vector<SpeakChara*>::iterator it = spchal.begin();
				int j = 0;
				while (it != spchal.end())  // 末尾要素まで
				{
					delete spchal[j];
					spchal.erase(it);
				}
				guidanceOn = true;
				menuCursorY = 0;
				tradeFlow = 11;
			}else if (punchPush > 0 && thisChara->status->partyStatus->item.size() > 0 && !thisChara->status->partyStatus->equipment[menuCursorY]){
				vector<SpeakChara*>::iterator it = spchal.begin();
				int j = 0;
				while (it != spchal.end())  // 末尾要素まで
				{
					delete spchal[j];
					spchal.erase(it);
				}
				thisChara->status->partyStatus->putItem.push_back(thisChara->status->partyStatus->item[menuCursorY]);
				vector<short>::iterator it2 = thisChara->status->partyStatus->item.begin();
				int i = 0;
				while (it2 != thisChara->status->partyStatus->item.end())  // 末尾要素まで
				{
					if (i == menuCursorY){
						thisChara->status->partyStatus->item.erase(it2);
					}else{
						++it2;                 // イテレータを１つ進める
					}
					++i;
				}
				vector<bool>::iterator it3 = thisChara->status->partyStatus->equipment.begin();
				i = 0;
				while (it3 != thisChara->status->partyStatus->equipment.end())  // 末尾要素まで
				{
					if (i == menuCursorY){
						thisChara->status->partyStatus->equipment.erase(it3);
					}else{
						++it3;                 // イテレータを１つ進める
					}
					++i;
				}
				if (menuCursorY >= thisChara->status->partyStatus->item.size()) menuCursorY--;
				if (menuCursorY < 0) menuCursorY = 0;
				sound[39]->play(false);
			}
			if (thisChara->status->partyStatus->item.size() > 0){	//アイテム解説
				if (punchPush > 0 || yPush != 0 || yPushCount == 28 || yPushCount == -28){
					if (spchas[0]) delete spchas[0];
					spchas[0] = NULL;
					vector<SpeakChara*>::iterator it2 = spchal.begin();
					int i = 0;
					while (it2 != spchal.end())  // 末尾要素まで
					{
						delete spchal[i];
						spchal.erase(it2);
					}
					str = il->Explanation(thisChara->status->partyStatus->item[menuCursorY]);
					if (str.find("ひっさつわざのしょ") != string::npos){
						str.append("　　");
						str.append(etc->SpecialCommand(thisChara->status->partyStatus->item[menuCursorY] - 300));
					}
					string stnull = "";
					spchal.push_back(new SpeakChara(stcha[0], str, stnull));
					speakCount[0] = 500 / (speakSpeed + 1);
				}
			}
		}else if (tradeFlow == 13){	//アイテム引き出し
			if (thisChara->status->partyStatus->putItem.size() > 0){
				if (yPush > 0) menuCursorY++;
				else if (yPush < 0) menuCursorY--;
				
				if (y > 0 && yPushCount < 32) yPushCount++;
				else if (y < 0 && yPushCount > -32) yPushCount--;
				else if (y == 0) yPushCount = 0;
				if (yPushCount == 32){
					menuCursorY++;
					yPushCount -= 4;
					sound[23]->play(false);
				}else if (yPushCount == -32){
					menuCursorY--;
					yPushCount += 4;
					sound[23]->play(false);
				}
				if (menuCursorY < 0) menuCursorY++;
				else if (menuCursorY >= thisChara->status->partyStatus->putItem.size() - (menuCursorX * 16) || menuCursorY >= 16) menuCursorY--;
				else if (yPush != 0) sound[23]->play(false);
				
				if (thisChara->status->partyStatus->putItem.size() > 16){
					if (xPush > 0) menuCursorX++;
					else if (xPush < 0) menuCursorX--;
					
					if (x > 0 && xPushCount < 32) xPushCount++;
					else if (x < 0 && xPushCount > -32) xPushCount--;
					else if (x == 0) xPushCount = 0;
					if (xPushCount == 32){
						menuCursorX++;
						xPushCount -= 4;
						sound[23]->play(false);
					}else if (xPushCount == -32){
						menuCursorX--;
						xPushCount += 4;
						sound[23]->play(false);
					}
					if (menuCursorX < 0) menuCursorX++;
					else if (menuCursorX >= (thisChara->status->partyStatus->putItem.size() + 15) / 16) menuCursorX--;
					else if (xPush != 0) sound[23]->play(false);
					if (menuCursorY >= thisChara->status->partyStatus->putItem.size() - (menuCursorX * 16)) menuCursorY = thisChara->status->partyStatus->putItem.size() - (menuCursorX * 16) - 1;
				}
			}
			if (kickPush > 0){
				vector<SpeakChara*>::iterator it = spchal.begin();
				int j = 0;
				while (it != spchal.end())  // 末尾要素まで
				{
					delete spchal[j];
					spchal.erase(it);
				}
				guidanceOn = true;
				menuCursorY = 0;
				menuCursorX = 0;
				tradeFlow = 11;
			}else if (punchPush > 0 && thisChara->status->partyStatus->putItem.size() > 0 && thisChara->status->partyStatus->item.size() < 16){
				vector<SpeakChara*>::iterator it = spchal.begin();
				int j = 0;
				while (it != spchal.end())  // 末尾要素まで
				{
					delete spchal[j];
					spchal.erase(it);
				}
				thisChara->status->partyStatus->item.push_back(thisChara->status->partyStatus->putItem[menuCursorY + menuCursorX * 16]);
				thisChara->status->partyStatus->equipment.push_back(false);
				vector<short>::iterator it2 = thisChara->status->partyStatus->putItem.begin();
				int i = 0;
				while (it2 != thisChara->status->partyStatus->putItem.end())  // 末尾要素まで
				{
					if (i == menuCursorY + menuCursorX * 16){
						thisChara->status->partyStatus->putItem.erase(it2);
					}else{
						++it2;                 // イテレータを１つ進める
					}
					++i;
				}
				if (menuCursorY + menuCursorX * 16 >= thisChara->status->partyStatus->putItem.size()) menuCursorY--;
				if (menuCursorY < 0){
					if (menuCursorX > 0){
						menuCursorY = 15;
						menuCursorX--;
					}else{
						menuCursorY = 0;
					}
				}
				sound[39]->play(false);
			}
			if (thisChara->status->partyStatus->putItem.size() > 0){	//アイテム解説
				if (punchPush > 0 || yPush != 0 || yPushCount == 28 || yPushCount == -28 || xPush != 0 || xPushCount == 28 || xPushCount == -28){
					if (spchas[0]) delete spchas[0];
					spchas[0] = NULL;
					vector<SpeakChara*>::iterator it2 = spchal.begin();
					int i = 0;
					while (it2 != spchal.end())  // 末尾要素まで
					{
						delete spchal[i];
						spchal.erase(it2);
					}
					str = il->Explanation(thisChara->status->partyStatus->putItem[menuCursorY + menuCursorX * 16]);
					if (str.find("ひっさつわざのしょ") != string::npos){
						str.append("　　");
						str.append(etc->SpecialCommand(thisChara->status->partyStatus->putItem[menuCursorY + menuCursorX * 16] - 300));
					}
					string stnull = "";
					spchal.push_back(new SpeakChara(stcha[0], str, stnull));
					speakCount[0] = 500 / (speakSpeed + 1);
				}
			}
		}
	}else if ((shopType >= 1 && shopType <= 8) || shopType == 10){		//その他店
		if (tradeTurn < playerNum){
			xPush = inpc[tradeTurn]->xPush;
			yPush = inpc[tradeTurn]->yPush;
			x = inpc[tradeTurn]->x;
			y = inpc[tradeTurn]->y;
			punchPush = inpc[tradeTurn]->punchPush;
			kickPush = inpc[tradeTurn]->kickPush;
			selectPush = inpc[tradeTurn]->selectPush;
			startPush = inpc[tradeTurn]->startPush;
		}else{
			for (int i = 0;i < playerNum;i++){
				if (inpc[i]->xPush > 0){
					xPush = 1;
					inputEnd = true;
				}else if (inpc[i]->xPush < 0){
					xPush = -1;
					inputEnd = true;
				}
				if (inpc[i]->yPush > 0){
					yPush = 1;
					inputEnd = true;
				}else if (inpc[i]->yPush < 0){
					yPush = -1;
					inputEnd = true;
				}
				if (inpc[i]->x > 0){
					x = 1;
					inputEnd = true;
				}else if (inpc[i]->x < 0){
					x = -1;
					inputEnd = true;
				}
				if (inpc[i]->y > 0){
					y = 1;
					inputEnd = true;
				}else if (inpc[i]->y < 0){
					y = -1;
					inputEnd = true;
				}
				if (inpc[i]->punchPush > 0){
					punchPush = 1;
					inputEnd = true;
				}
				if (inpc[i]->kickPush > 0){
					kickPush = 1;
					inputEnd = true;
				}
				if (inpc[i]->selectPush > 0){
					selectPush = 1;
					inputEnd = true;
				}
				if (inpc[i]->startPush > 0){
					startPush = 1;
					inputEnd = true;
				}
				if (inputEnd) break;
			}
		}
		if (tradeFlow == 0){	//来客挨拶
			if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
				guidanceOn = true;
				tradeFlow = 1;
			}
		}else if (tradeFlow == 1 || tradeFlow == 4){	//メニュー選択、再選択
			if (yPush > 0) menuCursorY++;
			else if (yPush < 0) menuCursorY--;
			
			if (y > 0 && yPushCount < 32) yPushCount++;
			else if (y < 0 && yPushCount > -32) yPushCount--;
			else if (y == 0) yPushCount = 0;
			if (yPushCount == 32){
				menuCursorY++;
				yPushCount -= 4;
				sound[23]->play(false);
			}else if (yPushCount == -32){
				menuCursorY--;
				yPushCount += 4;
				sound[23]->play(false);
			}
			if (menuCursorY < 0) menuCursorY++;
			else if (menuCursorY > sl->shop[shopType][shopList].size()) menuCursorY--;
			else if (yPush != 0) sound[23]->play(false);
			if (yPush != 0 || yPushCount == 28 || yPushCount == -28){	//アイテム解説
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				if (menuCursorY < sl->shop[shopType][shopList].size()){
					str = il->Explanation(sl->shop[shopType][shopList][menuCursorY]);
					if (str.find("ひっさつわざのしょ") != string::npos){
						str.append("　　");
						str.append(etc->SpecialCommand(sl->shop[shopType][shopList][menuCursorY] - 300));
					}
					string stnull = "";
					spchal.push_back(new SpeakChara(stcha[0], str, stnull));
					speakCount[0] = 500 / (speakSpeed + 1);
				}
			}
			if (kickPush > 0){
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				if (menuCursorY != sl->shop[shopType][shopList].size()){
					menuCursorY = sl->shop[shopType][shopList].size();
				}else{
					guidanceOn = true;
					tradeFlow = 2;
				}
				sound[23]->play(false);
			}
			if (punchPush > 0){
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				if (menuCursorY < sl->shop[shopType][shopList].size()){
					int price = il->itemPrice[sl->shop[shopType][shopList][menuCursorY]];
					if (thisChara->status->taxOn){
						if (price / 10 < 1) price++;
						else price *= 1.1;
					}
					if (shopType == 7){
						int j;
//						j = thisChara->status->pBaseStatus;
//						j += thisChara->status->kBaseStatus;
//						j += thisChara->status->wBaseStatus;
//						j += thisChara->status->tBaseStatus;
//						j += thisChara->status->aBaseStatus;
//						j += thisChara->status->jBaseStatus;
//						j += thisChara->status->gBaseStatus;
//						j += thisChara->status->hBaseStatus;
//						j += thisChara->status->eBaseStatus;
//						j += thisChara->status->sBaseStatus;
//						j /= 3;
//						j += thisChara->status->pStatus - thisChara->status->pBaseStatus;
//						j += thisChara->status->kStatus - thisChara->status->kBaseStatus;
//						j += thisChara->status->wStatus - thisChara->status->wBaseStatus;
//						j += thisChara->status->tStatus - thisChara->status->tBaseStatus;
//						j += thisChara->status->aStatus - thisChara->status->aBaseStatus;
//						j += thisChara->status->jStatus - thisChara->status->jBaseStatus;
//						j += thisChara->status->gStatus - thisChara->status->gBaseStatus;
//						j += thisChara->status->hStatus - thisChara->status->hBaseStatus;
//						j += thisChara->status->eMStatus / 2 - thisChara->status->eBaseStatus;
//						j += thisChara->status->sMStatus / 2 - thisChara->status->sBaseStatus;
						j = thisChara->status->pStatus;
						j += thisChara->status->kStatus;
						j += thisChara->status->wStatus;
						j += thisChara->status->tStatus;
						j += thisChara->status->aStatus;
						j += thisChara->status->jStatus;
						j += thisChara->status->gStatus;
						j += thisChara->status->hStatus;
						j += thisChara->status->eMStatus / 2;
						j += thisChara->status->sMStatus / 2;
						j /= 3;
						if (thisChara->status->taxOn){
							if (j / 10 < 1) j++;
							else j *= 1.1;
						}
						if (thisChara->status->partyStatus->money - j < 0){
							guidanceOn = true;
							tradeFlow = 6;
						}else{
							guidanceOn = true;
							tradeFlow = 3;
							menuCursorX = 0;
							mainCharaMove[tradeTurn] = 1;
							mainCharaCount[tradeTurn] = 40;
						}
					}else if (thisChara->status->partyStatus->money - price < 0){
						guidanceOn = true;
						tradeFlow = 6;
					}else if (thisChara->status->partyStatus->item.size() >= 16 && il->itemProperty[sl->shop[shopType][shopList][menuCursorY]] == 1){
						guidanceOn = true;
						tradeFlow = 10;
					}else{
						guidanceOn = true;
						tradeFlow = 3;
						menuCursorX = 0;
						mainCharaMove[tradeTurn] = 1;
						mainCharaCount[tradeTurn] = 40;
					}
				}else{
					guidanceOn = true;
					tradeFlow = 2;
				}
				sound[23]->play(false);
			}
		}else if (tradeFlow == 2){	//退去
			if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
				tradeTurn++;
				menuCursorY = 0;
				guidanceOn = true;
				tradeFlow = 0;
			}
			if (tradeTurn >= playerNum + COMNum){
				Menu = 0;
				indicationPage = 0;
				indicationX = 0;
				mainCharaMove.clear();
				mainCharaCount.clear();
				//キャラ情報初期化
				for (int i = 0;i < chara.size();i++){
					if (chara[i]->status->party >= 1){
			//			chara[i]->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
			//			stg->StandPointReset(chara[i]->status, nextPoint);
					}
				}
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
				sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				if (!bossOn){
					bgms[0]->play(true);
				}else{
					bgms[1]->play(true);
				}
			}
		}else if (tradeFlow == 3){	//確認
			if (xPush > 0) menuCursorX++;
			else if (xPush < 0) menuCursorX--;
			if (menuCursorX > 1) menuCursorX--;
			else if (menuCursorX < 0) menuCursorX++;
			if (kickPush > 0){
				guidanceOn = true;
				tradeFlow = 4;
				mainCharaMove[tradeTurn] = 2;
				mainCharaCount[tradeTurn] = 36;
			}
			if (punchPush > 0){
				if (menuCursorX == 0){
					if (shopType == 7){
						int j;
						j = thisChara->status->pStatus;
						j += thisChara->status->kStatus;
						j += thisChara->status->wStatus;
						j += thisChara->status->tStatus;
						j += thisChara->status->aStatus;
						j += thisChara->status->jStatus;
						j += thisChara->status->gStatus;
						j += thisChara->status->hStatus;
						j += thisChara->status->eMStatus / 2;
						j += thisChara->status->sMStatus / 2;
						j /= 3;
						if (thisChara->status->taxOn){
							if (j / 10 < 1) j++;
							else j *= 1.1;
						}
						thisChara->status->partyStatus->money -= j;
					}else{
						int price = il->itemPrice[sl->shop[shopType][shopList][menuCursorY]];
						if (thisChara->status->taxOn){
							if (price / 10 < 1) price++;
							else price *= 1.1;
						}
						thisChara->status->partyStatus->money -= price;
					}
					guidanceOn = true;
					tradeFlow = 5;
					mainCharaMove[tradeTurn] = 3;
					mainCharaCount[tradeTurn] = 20;
				}else{
					guidanceOn = true;
					tradeFlow = 4;
					mainCharaMove[tradeTurn] = 2;
					mainCharaCount[tradeTurn] = 36;
				}
			}
		}else if (tradeFlow == 5){	//感謝
			if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
				if (il->itemProperty[sl->shop[shopType][shopList][menuCursorY]] == 0){
					guidanceOn = true;
					tradeFlow = 7;
					if (il->itemEfficacy[sl->shop[shopType][shopList][menuCursorY]] == 11) mainCharaMove[tradeTurn] = 4;
					mainCharaCount[tradeTurn] = 50;
				}else{
					guidanceOn = true;
					tradeFlow = 9;
					mainCharaMove[tradeTurn] = 5;
					mainCharaCount[tradeTurn] = 85;
				}
			}
		}else if (tradeFlow == 6){	//所持金不足
			if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
				guidanceOn = true;
				tradeFlow = 4;
			}
		}else if (tradeFlow == 7){	//取引実行
			if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
				il->efficacyNarration.clear();
				il->Efficacy(enemyStatusOn, sl->shop[shopType][shopList][menuCursorY], thisChara->status, specialEfficacy);
				guidanceOn = true;
				tradeFlow = 8;
			}
		}else if (tradeFlow == 8){	//実行効果
			if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
				vector<string>::iterator it2 = il->efficacyNarration.begin();
				il->efficacyNarration.erase(it2);
				guidanceOn = true;
				if (il->efficacyNarration.empty()){
					if (shopType == 7) tradeFlow = 2;
					else tradeFlow = 4;
				}
			}
		}else if (tradeFlow == 9){	//受け取り
			if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
				thisChara->status->partyStatus->item.push_back(sl->shop[shopType][shopList][menuCursorY]);
				thisChara->status->partyStatus->equipment.push_back(false);
				guidanceOn = true;
				tradeFlow = 4;
			}
		}else if (tradeFlow == 10){	//持ち物過多
			if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
				guidanceOn = true;
				tradeFlow = 4;
			}
		}
	//賭場
	}else if (shopType == 9){
		if (tradeTurn < playerNum){
			xPush = inpc[tradeTurn]->xPush;
			yPush = inpc[tradeTurn]->yPush;
			x = inpc[tradeTurn]->x;
			y = inpc[tradeTurn]->y;
			punchPush = inpc[tradeTurn]->punchPush;
			kickPush = inpc[tradeTurn]->kickPush;
			selectPush = inpc[tradeTurn]->selectPush;
			startPush = inpc[tradeTurn]->startPush;
		}else{
			bool joinOff = false;
			if (gambleOn){
				for (int i = 0;i < playerNum;i++){
					if (joinGamble[i]) joinOff = true;
				}
			}
			for (int i = 0;i < playerNum;i++){
				if (!gambleOn || tradeFlow < 10 || joinGamble[i] || !joinOff){
					if (inpc[i]->xPush > 0){
						xPush = 1;
						inputEnd = true;
					}else if (inpc[i]->xPush < 0){
						xPush = -1;
						inputEnd = true;
					}
					if (inpc[i]->yPush > 0){
						yPush = 1;
						inputEnd = true;
					}else if (inpc[i]->yPush < 0){
						yPush = -1;
						inputEnd = true;
					}
					if (inpc[i]->x > 0){
						x = 1;
						inputEnd = true;
					}else if (inpc[i]->x < 0){
						x = -1;
						inputEnd = true;
					}
					if (inpc[i]->y > 0){
						y = 1;
						inputEnd = true;
					}else if (inpc[i]->y < 0){
						y = -1;
						inputEnd = true;
					}
					if (inpc[i]->punchPush > 0){
						punchPush = 1;
						inputEnd = true;
					}
					if (inpc[i]->kickPush > 0){
						kickPush = 1;
						inputEnd = true;
					}
					if (inpc[i]->selectPush > 0){
						selectPush = 1;
						inputEnd = true;
					}
					if (inpc[i]->startPush > 0){
						startPush = 1;
						inputEnd = true;
					}
					if (inputEnd) break;
				}
			}
		}
		if (!gambleOn){
			if (tradeFlow == 0){	//来客挨拶
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 1;
					tradeTurn = playerNum + COMNum - 1;
				}
			}else if (tradeFlow == 1){	//退去
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					tradeTurn++;
					menuCursorY = 0;
					guidanceOn = true;
					tradeFlow = 0;
				}
				if (tradeTurn >= playerNum + COMNum){
					Menu = 0;
					indicationPage = 0;
					indicationX = 0;
					mainCharaMove.clear();
					mainCharaCount.clear();
					//キャラ情報初期化
					for (int i = 0;i < chara.size();i++){
						if (chara[i]->status->party >= 1){
				//			chara[i]->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
				//			stg->StandPointReset(chara[i]->status, nextPoint);
						}
					}
					vector<SpeakChara*>::iterator it2 = spchal.begin();
					int i = 0;
					while (it2 != spchal.end())  // 末尾要素まで
					{
						delete spchal[i];
						spchal.erase(it2);
					}
					if (bgms[0]) delete bgms[0];
					sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
					sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
					bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
					if (!bossOn){
						bgms[0]->play(true);
					}else{
						bgms[1]->play(true);
					}
				}
			}
		}else{
			if (tradeFlow == 0){	//来客挨拶
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 1;
				}
			}else if (tradeFlow == 1 || tradeFlow == 8){	//メニュー選択、再選択
				if (yPush > 0) menuCursorY++;
				else if (yPush < 0) menuCursorY--;
				if (menuCursorY < 0) menuCursorY++;
				else if (menuCursorY > 3) menuCursorY--;
				else if (yPush != 0) sound[23]->play(false);
				if (kickPush > 0){
					if (menuCursorY != 3){
						menuCursorY = 3;
					}else{
						guidanceOn = true;
						tradeFlow = 2;
					}
					sound[23]->play(false);
				}
				if (punchPush > 0){
					if (menuCursorY == 0){	//勝負選択
						guidanceOn = true;
						tradeFlow = 3;
						menuCursorX = 0;
					}else if (menuCursorY == 1){	//札購入
						guidanceOn = true;
						tradeFlow = 4;
						menuCursorY = 0;
						inputTipNum.clear();
						for (int i = 0;i < 6;i++){
							inputTipNum.push_back(0);
						}
						inputTipFigure = 0;
					}else if (menuCursorY == 2){	//景品交換
						guidanceOn = true;
						menuCursorY = 0;
						tradeFlow = 35;
					}else{
						guidanceOn = true;
						tradeFlow = 2;
					}
					sound[23]->play(false);
				}
			}else if (tradeFlow == 2){	//退去
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					tradeTurn++;
					menuCursorY = 0;
					guidanceOn = true;
					tradeFlow = 0;
					joinGamble.push_back(false);
				}
				if (tradeTurn >= playerNum + COMNum){
					bool gamble = false;
					for (int i = 0;i < joinGamble.size();i++){
						if (joinGamble[i]) gamble = true;
					}
					if (gamble){
						guidanceOn = true;
						tradeFlow = 10;
					}else{
						Menu = 0;
						indicationPage = 0;
						indicationX = 0;
						mainCharaMove.clear();
						mainCharaCount.clear();
						joinGamble.clear();
						inputTipNum.clear();
						betOn.clear();
						betNum.clear();
						oddeven.clear();
						selectCard.clear();
						//キャラ情報初期化
						for (int i = 0;i < chara.size();i++){
							if (chara[i]->status->party >= 1){
					//			chara[i]->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
					//			stg->StandPointReset(chara[i]->status, nextPoint);
							}
						}
						vector<SpeakChara*>::iterator it2 = spchal.begin();
						int i = 0;
						while (it2 != spchal.end())  // 末尾要素まで
						{
							delete spchal[i];
							spchal.erase(it2);
						}
						if (bgms[0]) delete bgms[0];
						sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
						sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
						bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
						if (!bossOn){
							bgms[0]->play(true);
						}else{
							bgms[1]->play(true);
						}
					}
				}
			}else if (tradeFlow == 3){	//勝負参加確認
				if (xPush > 0) menuCursorX++;
				else if (xPush < 0) menuCursorX--;
				if (menuCursorX > 1) menuCursorX--;
				else if (menuCursorX < 0) menuCursorX++;
				if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
					guidanceOn = true;
					tradeFlow = 8;
					menuCursorX = 0;
				}else if (punchPush > 0 && menuCursorX == 0){
					menuCursorY = 0;
					guidanceOn = true;
					tradeFlow = 9;
				}
			}else if (tradeFlow == 4){	//札購入
				if (yPush < 0) inputTipNum[inputTipFigure]++;
				else if (yPush > 0) inputTipNum[inputTipFigure]--;
				
				if (y < 0 && yPushCount < 32) yPushCount++;
				else if (y > 0 && yPushCount > -32) yPushCount--;
				else if (y == 0) yPushCount = 0;
				if (yPushCount == 32){
					inputTipNum[inputTipFigure]++;
					yPushCount -= 4;
					sound[23]->play(false);
				}else if (yPushCount == -32){
					inputTipNum[inputTipFigure]--;
					yPushCount += 4;
					sound[23]->play(false);
				}
				if (inputTipNum[inputTipFigure] > 250) inputTipNum[inputTipFigure] = 9;
				else if (inputTipNum[inputTipFigure] > 9) inputTipNum[inputTipFigure] = 0;
				if (yPush != 0) sound[23]->play(false);
				if (xPush < 0) inputTipFigure++;
				else if (xPush > 0) inputTipFigure--;
				if (inputTipFigure > 250) inputTipFigure++;
				else if (inputTipFigure >= 6) inputTipFigure--;
				else if (xPush != 0) sound[23]->play(false);
				if (kickPush > 0){
					guidanceOn = true;
					tradeFlow = 8;
					menuCursorY = 0;
					inputTipNum.clear();
					inputTipFigure = 0;
				}else if (punchPush > 0){
					int inputTip = 0;
					int figure = 1;
					for (int i = 0;i < inputTipNum.size();i++){
						inputTip += inputTipNum[i] * figure;
						figure *= 10;
					}
					inputTip *= 10;
					if (thisChara->status->taxOn){
						if (inputTip / 10 < 1) inputTip++;
						else inputTip *= 1.1;
					}
					if (inputTip != 0){
						if (inputTip > thisChara->status->partyStatus->money){
							guidanceOn = true;
							tradeFlow = 5;
						}else{
							guidanceOn = true;
							tradeFlow = 6;
							menuCursorX = 0;
							mainCharaMove[tradeTurn] = 1;
							mainCharaCount[tradeTurn] = 40;
						}
					}
				}
			}else if (tradeFlow == 5){	//所持金不足
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 4;
				}
			}else if (tradeFlow == 6){	//札購入確認
				if (xPush > 0) menuCursorX++;
				else if (xPush < 0) menuCursorX--;
				if (menuCursorX > 1) menuCursorX--;
				else if (menuCursorX < 0) menuCursorX++;
				if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
					guidanceOn = true;
					tradeFlow = 4;
				}else if (punchPush > 0 && menuCursorX == 0){
					int inputTip = 0;
					int figure = 1;
					for (int i = 0;i < inputTipNum.size();i++){
						inputTip += inputTipNum[i] * figure;
						figure *= 10;
					}
					thisChara->status->partyStatus->tip += inputTip;
					inputTip *= 10;
					if (thisChara->status->taxOn){
						if (inputTip / 10 < 1) inputTip++;
						else inputTip *= 1.1;
					}
					thisChara->status->partyStatus->money -= inputTip;
					guidanceOn = true;
					tradeFlow = 7;
					inputTipNum.clear();
					for (int i = 0;i < 6;i++){
						inputTipNum.push_back(0);
					}
					inputTipFigure = 0;
					mainCharaMove[tradeTurn] = 2;
					mainCharaCount[tradeTurn] = 20;
				}
			}else if (tradeFlow == 7){	//感謝
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 4;
				}
			}else if (tradeFlow == 9){	//勝負参加受付
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					tradeTurn++;
					menuCursorY = 0;
					guidanceOn = true;
					tradeFlow = 0;
					joinGamble.push_back(true);
				}
				if (tradeTurn >= playerNum + COMNum){
					guidanceOn = true;
					tradeFlow = 10;
				}
			}else if (tradeFlow == 10){	//勝負選択
				if (yPush > 0) menuCursorY++;
				else if (yPush < 0) menuCursorY--;
				if (menuCursorY < 0) menuCursorY++;
				else if (menuCursorY > 1) menuCursorY--;
				else if (yPush != 0) sound[23]->play(false);
				if (menuCursorY == 0) subcharaMove = 0;
				else subcharaMove = 3;
				if (punchPush > 0){
					betNum.clear();
					betOn.clear();
					oddeven.clear();
					selectCard.clear();
					tradeTurn = 0;
					if (menuCursorY == 0){	//丁半
						guidanceOn = true;
						tradeFlow = 11;
						menuCursorY = 0;
						while (tradeTurn < joinGamble.size() && !joinGamble[tradeTurn]){
							tradeTurn++;
							betOn.push_back(false);
							betNum.push_back(0);
						}
					}else if (menuCursorY == 1){	//おいちょかぶ
						guidanceOn = true;
						tradeFlow = 19;
						menuCursorY = 0;
						waitCount = 40;
						for (int i = 0;i < joinGamble.size();i++){
							betOn.push_back(false);
							betNum.push_back(0);
							selectCard.push_back(11);
						}
						betOrder = 0;
						while (betOrder < joinGamble.size() && !joinGamble[betOrder]) betOrder++;
						tradeTurn = betOrder;
					}
					sound[23]->play(false);
				}
			}else if (tradeFlow == 11 || tradeFlow == 18){	//丁半コマ選択
				if (yPush > 0) menuCursorY++;
				else if (yPush < 0) menuCursorY--;
				
				if (y > 0 && yPushCount < 32) yPushCount++;
				else if (y < 0 && yPushCount > -32) yPushCount--;
				else if (y == 0) yPushCount = 0;
				if (yPushCount == 32){
					menuCursorY++;
					yPushCount -= 4;
					sound[23]->play(false);
				}else if (yPushCount == -32){
					menuCursorY--;
					yPushCount += 4;
					sound[23]->play(false);
				}
				if (menuCursorY < 0) menuCursorY++;
				else if (menuCursorY > 6) menuCursorY--;
				else if (yPush != 0) sound[23]->play(false);
				if (kickPush > 0 && menuCursorY != 5){
					menuCursorY = 5;
					sound[23]->play(false);
				}else if (punchPush > 0 && menuCursorY == 6){
					guidanceOn = true;
					menuCursorY = 0;
					joinGamble[tradeTurn] = false;
					betOn.push_back(false);
					betNum.push_back(0);
					sound[23]->play(false);
					do {
						tradeTurn++;
					}while (tradeTurn < joinGamble.size() && !joinGamble[tradeTurn]);
					bool joinOn = false;
					for (int i = 0;i < joinGamble.size();i++){
						if (joinGamble[i]) joinOn = true;
					}
					if (!joinOn){
						tradeFlow = 2;
						tradeTurn = playerNum + COMNum - 1;
					}else{
						if (tradeTurn >= playerNum + COMNum){
							tradeFlow = 14;
							waitCount = 80;
						}
					}
				}else if (kickPush > 0 || punchPush > 0){
					int betNum;
					if (menuCursorY == 0){	//かんぎ
						betNum = 100;
					}else if (menuCursorY == 1){	//びたこま
						betNum = 10;
					}else if (menuCursorY == 2){	//きんこま
						betNum = 400;
					}else if (menuCursorY == 3){	//半分かける
						betNum = thisChara->status->partyStatus->tip / 2;
					}else if (menuCursorY == 4){	//全部かける
						betNum = thisChara->status->partyStatus->tip;
					}
					if ((betNum > thisChara->status->partyStatus->tip || thisChara->status->partyStatus->tip == 0) && menuCursorY != 5){
						guidanceOn = true;
						tradeFlow = 13;
					}else{
						guidanceOn = true;
						tradeFlow = 12;
					}
					sound[23]->play(false);
					mainCharaMove[tradeTurn] = 1;
					mainCharaCount[tradeTurn] = 40;
				}
			}else if (tradeFlow == 12){	//丁半コマ確認
				if (xPush > 0) menuCursorX++;
				else if (xPush < 0) menuCursorX--;
				if (menuCursorX > 1) menuCursorX--;
				else if (menuCursorX < 0) menuCursorX++;
				if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
					guidanceOn = true;
					tradeFlow = 18;
					menuCursorX = 0;
				}else if (punchPush > 0 && menuCursorX == 0){
					if (menuCursorY == 0){	//かんぎ
						betNum.push_back(100);
						thisChara->status->partyStatus->tip -= betNum.back();
						betOn.push_back(true);
					}else if (menuCursorY == 1){	//びたこま
						betNum.push_back(10);
						thisChara->status->partyStatus->tip -= betNum.back();
						betOn.push_back(true);
					}else if (menuCursorY == 2){	//きんこま
						betNum.push_back(400);
						thisChara->status->partyStatus->tip -= betNum.back();
						betOn.push_back(true);
					}else if (menuCursorY == 3){	//半分かける
						betNum.push_back(thisChara->status->partyStatus->tip / 2);
						thisChara->status->partyStatus->tip -= betNum.back();
						betOn.push_back(true);
					}else if (menuCursorY == 4){	//全部かける
						betNum.push_back(thisChara->status->partyStatus->tip);
						thisChara->status->partyStatus->tip -= betNum.back();
						betOn.push_back(true);
					}else if (menuCursorY == 5){	//飛ばす
						betNum.push_back(0);
						betOn.push_back(false);
					}
					guidanceOn = true;
					tradeTurn++;
					while (tradeTurn < joinGamble.size() && !joinGamble[tradeTurn]){
						tradeTurn++;
						betOn.push_back(false);
						betNum.push_back(0);
					}
					tradeFlow = 11;
					menuCursorY = 0;
					mainCharaMove[tradeTurn] = 2;
					mainCharaCount[tradeTurn] = 20;
				}
				if (tradeTurn >= playerNum + COMNum){
					tradeFlow = 14;
					waitCount = 80;
				}
			}else if (tradeFlow == 13){	//丁半所持札不足
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 18;
				}
			}else if (tradeFlow == 14 && waitCount == 0){	//丁半開始
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 15;
					menuCursorX = 0;
					tradeTurn = 0;
					while (tradeTurn < betOn.size() && !betOn[tradeTurn]){
						tradeTurn++;
						oddeven.push_back(false);
					}
					if (tradeTurn >= playerNum + COMNum){
						tradeFlow = 16;
					}
					dice1 = (int)(rand() * 6 / (1.0 + RAND_MAX)) + 1;
					dice2 = (int)(rand() * 6 / (1.0 + RAND_MAX)) + 1;
				}
			}else if (tradeFlow == 15){	//丁半確認
				if (xPush > 0) menuCursorX++;
				else if (xPush < 0) menuCursorX--;
				if (menuCursorX > 1) menuCursorX--;
				else if (menuCursorX < 0) menuCursorX++;
				if (kickPush > 0 || punchPush > 0){
					if (kickPush > 0) menuCursorX = 1;
					guidanceOn = true;
					oddeven.push_back(menuCursorX);
					tradeTurn++;
					while (tradeTurn < betOn.size() && !betOn[tradeTurn]){
						tradeTurn++;
						oddeven.push_back(false);
					}
				}
				if (tradeTurn >= playerNum + COMNum){
					tradeFlow = 16;
				}
			}else if (tradeFlow == 16){	//丁半結果
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 17;
					tradeTurn = 0;
					while (tradeTurn < betOn.size() && !betOn[tradeTurn]) tradeTurn++;
					if (tradeTurn >= playerNum + COMNum){
						tradeFlow = 18;
						tradeTurn = 0;
						betNum.clear();
						betOn.clear();
						oddeven.clear();
						while (tradeTurn < joinGamble.size() && !joinGamble[tradeTurn]){
							tradeTurn++;
							betOn.push_back(false);
							betNum.push_back(0);
						}
					}
				}
			}else if (tradeFlow == 17){	//丁半勝敗
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					if ((dice1 + dice2) % 2 == oddeven[tradeTurn]) thisChara->status->partyStatus->tip += betNum[tradeTurn] * 2;
					guidanceOn = true;
					do {
						tradeTurn++;
					}while (tradeTurn < betOn.size() && !betOn[tradeTurn]);
				}
				if (tradeTurn >= playerNum + COMNum){
					tradeFlow = 18;
					tradeTurn = 0;
					betNum.clear();
					betOn.clear();
					oddeven.clear();
					while (tradeTurn < joinGamble.size() && !joinGamble[tradeTurn]){
						tradeTurn++;
						betOn.push_back(false);
						betNum.push_back(0);
					}
				}
			}else if (tradeFlow == 19 && waitCount == 0){	//おいちょかぶ選択
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 20;
					deck.clear();
					for (int i = 0;i < defaultDeck.size();i++){
						rnd = (int)(rand() * (i + 1) / (1.0 + RAND_MAX));
						int j = 0;
						if (rnd == i){
							deck.push_back(defaultDeck[i]);
						}else{
							vector<byte>::iterator it2 = deck.begin();
							while (it2 != deck.end()){
								if (j == rnd){
									deck.insert(it2, defaultDeck[i]);
									it2++;
									j++;
									break;
								}
								it2++;
								j++;
							}
						}
					}
					dealerCard.clear();
					playerCard.clear();
					playerCard.resize(4);
					dealerCard.push_back(deck.back());
					deck.pop_back();
					for (int i = 0;i < playerCard.size();i++){
						playerCard[i].push_back(deck.back());
						deck.pop_back();
					}
				}
			}else if (tradeFlow == 20 || tradeFlow == 28){	//おいちょかぶコマ選択
				if (yPush > 0) menuCursorY++;
				else if (yPush < 0) menuCursorY--;
				
				if (y > 0 && yPushCount < 32) yPushCount++;
				else if (y < 0 && yPushCount > -32) yPushCount--;
				else if (y == 0) yPushCount = 0;
				if (yPushCount == 32){
					menuCursorY++;
					yPushCount -= 4;
					sound[23]->play(false);
				}else if (yPushCount == -32){
					menuCursorY--;
					yPushCount += 4;
					sound[23]->play(false);
				}
				if (menuCursorY < 0) menuCursorY++;
				else if (menuCursorY > 6) menuCursorY--;
				else if (yPush != 0) sound[23]->play(false);
				if (kickPush > 0 && menuCursorY != 5){
					menuCursorY = 5;
					sound[23]->play(false);
				}else if (punchPush > 0 && menuCursorY == 6){	//退去
					guidanceOn = true;
					menuCursorY = 0;
					betOn[tradeTurn] = false;
					betNum[tradeTurn] = 0;
					selectCard[tradeTurn] = 11;
					sound[23]->play(false);
					byte beforeTradeTurn = tradeTurn;
					do {
						tradeTurn++;
					}while (tradeTurn < joinGamble.size() && !joinGamble[tradeTurn]);
					if (tradeTurn >= playerNum + COMNum){
						tradeTurn = 0;
						while (tradeTurn < joinGamble.size() && !joinGamble[tradeTurn]) tradeTurn++;
					}
					joinGamble[beforeTradeTurn] = false;
					bool joinOn = false;
					for (int i = 0;i < joinGamble.size();i++){
						if (joinGamble[i]) joinOn = true;
					}
					if (!joinOn){
						tradeFlow = 2;
						tradeTurn = playerNum + COMNum - 1;
					}else if (tradeTurn == betOrder){	//ターンが一巡する場合
						while (tradeTurn < betOn.size() && !betOn[tradeTurn]) tradeTurn++;
						if (tradeTurn >= playerNum + COMNum){
							tradeTurn = 0;
							while (tradeTurn < betOn.size() && !betOn[tradeTurn]) tradeTurn++;
						}
						if (tradeTurn >= playerNum + COMNum){
							tradeFlow = 30;
							waitCount = 20;
							dealerCard.push_back(deck.back());
							deck.pop_back();
						}else{
							tradeFlow = 25;
						}
					}else{		//賭け順が空席になった場合、残ったキャラに賭け順を動かす
						bool orderOn = false;
						for (int i = 0;i < joinGamble.size();i++){
							if (joinGamble[i] && i == betOrder) orderOn = true;
						}
						if (!orderOn){
							do {
								betOrder++;
							}while (betOrder < joinGamble.size() && !joinGamble[betOrder]);
							if (betOrder >= joinGamble.size()){
								betOrder = 0;
								while (betOrder < joinGamble.size() && !joinGamble[betOrder]) betOrder++;
							}
						}
					}
//					byte thisJoin = 0;
//					for (int i = 0;i < joinGamble.size();i++){
//						if (joinGamble[i]) thisJoin++;
//					}
//					if (betOrder >= thisJoin) betOrder = thisJoin - 1;
				}else if (kickPush > 0 || punchPush > 0){
					int betNum;
					if (menuCursorY == 0){	//かんぎ
						betNum = 100;
					}else if (menuCursorY == 1){	//びたこま
						betNum = 10;
					}else if (menuCursorY == 2){	//きんこま
						betNum = 400;
					}else if (menuCursorY == 3){	//半分かける
						betNum = thisChara->status->partyStatus->tip / 2;
					}else if (menuCursorY == 4){	//全部かける
						betNum = thisChara->status->partyStatus->tip;
					}
					if ((betNum > thisChara->status->partyStatus->tip || thisChara->status->partyStatus->tip == 0) && menuCursorY != 5){
						guidanceOn = true;
						tradeFlow = 22;
					}else{
						guidanceOn = true;
						tradeFlow = 21;
					}
					sound[23]->play(false);
					mainCharaMove[tradeTurn] = 1;
					mainCharaCount[tradeTurn] = 40;
				}
			}else if (tradeFlow == 21){	//おいちょかぶコマ確認
				if (xPush > 0) menuCursorX++;
				else if (xPush < 0) menuCursorX--;
				if (menuCursorX > 1) menuCursorX--;
				else if (menuCursorX < 0) menuCursorX++;
				if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
					guidanceOn = true;
					tradeFlow = 28;
					menuCursorX = 0;
				}else if (punchPush > 0 && menuCursorX == 0){
					if (menuCursorY == 0){	//かんぎ
						betNum[tradeTurn] = 100;
						thisChara->status->partyStatus->tip -= betNum[tradeTurn];
						betOn[tradeTurn] = true;
					}else if (menuCursorY == 1){	//びたこま
						betNum[tradeTurn] = 10;
						thisChara->status->partyStatus->tip -= betNum[tradeTurn];
						betOn[tradeTurn] = true;
					}else if (menuCursorY == 2){	//きんこま
						betNum[tradeTurn] = 400;
						thisChara->status->partyStatus->tip -= betNum[tradeTurn];
						betOn[tradeTurn] = true;
					}else if (menuCursorY == 3){	//半分かける
						betNum[tradeTurn] = thisChara->status->partyStatus->tip / 2;
						thisChara->status->partyStatus->tip -= betNum[tradeTurn];
						betOn[tradeTurn] = true;
					}else if (menuCursorY == 4){	//全部かける
						betNum[tradeTurn] = thisChara->status->partyStatus->tip;
						thisChara->status->partyStatus->tip -= betNum[tradeTurn];
						betOn[tradeTurn] = true;
					}else if (menuCursorY == 5){	//飛ばす
						betOn[tradeTurn] = false;
					}
					guidanceOn = true;
					mainCharaMove[tradeTurn] = 2;
					mainCharaCount[tradeTurn] = 20;
					if (menuCursorY == 5){	//飛ばす
						tradeFlow = 20;
						menuCursorY = 0;
						do {
							tradeTurn++;
						}while (tradeTurn < joinGamble.size() && !joinGamble[tradeTurn]);
						if (tradeTurn >= playerNum + COMNum){
							tradeTurn = 0;
							while (tradeTurn < joinGamble.size() && !joinGamble[tradeTurn]) tradeTurn++;
						}
						if (tradeTurn == betOrder){
							while (tradeTurn < betOn.size() && !betOn[tradeTurn]) tradeTurn++;
							if (tradeTurn >= playerNum + COMNum){
								tradeTurn = 0;
								while (tradeTurn < betOn.size() && !betOn[tradeTurn]) tradeTurn++;
							}
							if (tradeTurn >= playerNum + COMNum){
								tradeFlow = 30;
								waitCount = 20;
								dealerCard.push_back(deck.back());
								deck.pop_back();
							}else{
								tradeFlow = 25;
							}
						}
					}else{
						tradeFlow = 23;
					}
					menuCursorY = 0;
				}
			}else if (tradeFlow == 22){	//おいちょかぶ所持札不足
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 28;
				}
			}else if (tradeFlow == 23){	//おいちょかぶ選択
				bool selectOn;
				do {
					selectOn = false;
					for (int i = 0;i < selectCard.size();i++){
						if (selectCard[i] == menuCursorY){
							selectOn = true;
							menuCursorY++;
						}
					}
				}while (selectOn);
				if (xPush > 0){
					bool selectOn;
					do {
						menuCursorY++;
						selectOn = false;
						for (int i = 0;i < selectCard.size();i++){
							if (selectCard[i] == menuCursorY) selectOn = true;
						}
					}while (selectOn);
				}else if (xPush < 0){
					bool selectOn;
					do {
						menuCursorY--;
						selectOn = false;
						for (int i = 0;i < selectCard.size();i++){
							if (selectCard[i] == menuCursorY) selectOn = true;
						}
					}while (selectOn);
				}
				if (menuCursorY < 0){
					bool selectOn;
					do {
						menuCursorY++;
						selectOn = false;
						for (int i = 0;i < selectCard.size();i++){
							if (selectCard[i] == menuCursorY) selectOn = true;
						}
					}while (selectOn);
				}else if (menuCursorY >= playerCard.size()){
					bool selectOn;
					do {
						menuCursorY--;
						selectOn = false;
						for (int i = 0;i < selectCard.size();i++){
							if (selectCard[i] == menuCursorY) selectOn = true;
						}
					}while (selectOn);
				}
				if (punchPush > 0){
					guidanceOn = true;
					tradeFlow = 24;
				}
			}else if (tradeFlow == 24){	//おいちょかぶ選択確認
				if (xPush > 0) menuCursorX++;
				else if (xPush < 0) menuCursorX--;
				if (menuCursorX > 1) menuCursorX--;
				else if (menuCursorX < 0) menuCursorX++;
				if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
					guidanceOn = true;
					tradeFlow = 23;
					menuCursorX = 0;
				}else if (punchPush > 0 && menuCursorX == 0){
					guidanceOn = true;
					selectCard[tradeTurn] = menuCursorY;
					tradeFlow = 20;
					menuCursorY = 0;
					do {
						tradeTurn++;
					}while (tradeTurn < joinGamble.size() && !joinGamble[tradeTurn]);
					if (tradeTurn >= playerNum + COMNum){
						tradeTurn = 0;
						while (tradeTurn < joinGamble.size() && !joinGamble[tradeTurn]) tradeTurn++;
					}
					if (tradeTurn == betOrder){
						tradeFlow = 25;
						while (tradeTurn < betOn.size() && !betOn[tradeTurn]) tradeTurn++;
						if (tradeTurn >= playerNum + COMNum){
							tradeTurn = 0;
							while (tradeTurn < betOn.size() && !betOn[tradeTurn]) tradeTurn++;
						}
					}
				}
			}else if (tradeFlow == 25 && waitCount == 0){	//おいちょかぶ配布
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush){
					guidanceOn = true;
					tradeFlow = 26;
					menuCursorX = 1;
					playerCard[selectCard[tradeTurn]].push_back(deck.back());
					deck.pop_back();
					if ((playerCard[selectCard[tradeTurn]][0] == 4 && playerCard[selectCard[tradeTurn]][1] == 6) || (playerCard[selectCard[tradeTurn]][0] == 6 && playerCard[selectCard[tradeTurn]][1] == 4)){
						tradeFlow = 29;
					}
				}
			}else if (tradeFlow == 26){	//おいちょかぶ追加確認
				if (xPush > 0) menuCursorX++;
				else if (xPush < 0) menuCursorX--;
				if (menuCursorX > 1) menuCursorX--;
				else if (menuCursorX < 0) menuCursorX++;
				if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
					guidanceOn = true;
					tradeFlow = 27;
					menuCursorX = 0;
				}else if (punchPush > 0 && menuCursorX == 0){
					guidanceOn = true;
					tradeFlow = 27;
					waitCount = 20;
					subcharaMove = 6;
					subcharaCount = 20;
					playerCard[selectCard[tradeTurn]].push_back(deck.back());
					deck.pop_back();
				}
			}else if (tradeFlow == 27 && waitCount == 0){	//おいちょかぶ自札結果
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush){
					guidanceOn = true;
					tradeFlow = 25;
					menuCursorY = 0;
					do {
						do {
							tradeTurn++;
						}while (tradeTurn < joinGamble.size() && !joinGamble[tradeTurn]);
						if (tradeTurn >= playerNum + COMNum){
							tradeTurn = 0;
							while (tradeTurn < joinGamble.size() && !joinGamble[tradeTurn]) tradeTurn++;
						}
						if (tradeTurn == betOrder){
/*							betOrder++;
							byte thisJoin = 0;
							for (int i = 0;i < joinGamble.size();i++){
								if (joinGamble[i]) thisJoin++;
							}
							if (betOrder >= thisJoin) betOrder = 0;
*/							tradeFlow = 30;
							waitCount = 20;
							tradeTurn = playerNum + COMNum;
							dealerCard.push_back(deck.back());
							deck.pop_back();
						}
					}while (tradeFlow != 30 && tradeTurn < betOn.size() && !betOn[tradeTurn]);
				}
			}else if (tradeFlow == 29){	//おいちょかぶシロクの逃げ確認
				if (xPush > 0) menuCursorX++;
				else if (xPush < 0) menuCursorX--;
				if (menuCursorX > 1) menuCursorX--;
				else if (menuCursorX < 0) menuCursorX++;
				if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
					guidanceOn = true;
					tradeFlow = 26;
					menuCursorX = 1;
				}else if (punchPush > 0 && menuCursorX == 0){
					guidanceOn = true;
					betOn[tradeTurn] = false;
					thisChara->status->partyStatus->tip += betNum[tradeTurn];
					betNum[tradeTurn] = 0;
					tradeFlow = 27;
					waitCount = 20;
					subcharaMove = 6;
					subcharaCount = 20;
				}
			}else if (tradeFlow == 30 && waitCount == 0){	//親勝負開始
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 32;
					if ((dealerCard[0] == 9 && dealerCard[1] == 1) || (dealerCard[0] == 1 && dealerCard[1] == 9)){
					}else if ((dealerCard[0] + dealerCard[1]) % 10 <= 2){
						tradeFlow = 31;
						waitCount = 20;
						dealerCard.push_back(deck.back());
						deck.pop_back();
					}else if ((dealerCard[0] + dealerCard[1]) % 10 == 3){
						rnd = (int)(rand() * 100 / (1.0 + RAND_MAX));
						if (rnd != 0){
							tradeFlow = 31;
							waitCount = 20;
							dealerCard.push_back(deck.back());
							deck.pop_back();
						}
					}else if ((dealerCard[0] + dealerCard[1]) % 10 == 4){
						rnd = (int)(rand() * 10 / (1.0 + RAND_MAX));
						if (rnd < 7){
							tradeFlow = 31;
							waitCount = 20;
							dealerCard.push_back(deck.back());
							deck.pop_back();
						}
					}else if ((dealerCard[0] + dealerCard[1]) % 10 == 5){
						rnd = (int)(rand() * 2 / (1.0 + RAND_MAX));
						if (rnd == 0){
							tradeFlow = 31;
							waitCount = 20;
							dealerCard.push_back(deck.back());
							deck.pop_back();
						}
					}else if ((dealerCard[0] + dealerCard[1]) % 10 == 6){
						rnd = (int)(rand() * 10 / (1.0 + RAND_MAX));
						if (rnd < 3){
							tradeFlow = 31;
							waitCount = 20;
							dealerCard.push_back(deck.back());
							deck.pop_back();
						}
					}else if ((dealerCard[0] + dealerCard[1]) % 10 == 7){
						rnd = (int)(rand() * 10 / (1.0 + RAND_MAX));
						if (rnd == 0){
							tradeFlow = 31;
							waitCount = 20;
							dealerCard.push_back(deck.back());
							deck.pop_back();
						}
					}else if ((dealerCard[0] + dealerCard[1]) % 10 == 8){
						rnd = (int)(rand() * 1000 / (1.0 + RAND_MAX));
						if (rnd == 0){
							tradeFlow = 31;
							waitCount = 20;
							dealerCard.push_back(deck.back());
							deck.pop_back();
						}
					}
				}
			}else if (tradeFlow == 31 && waitCount == 0){	//おいちょかぶ親再引き
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 32;
				}
			}else if (tradeFlow == 32 && waitCount == 0){	//おいちょかぶ親確認
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush){
					guidanceOn = true;
					tradeFlow = 33;
					waitCount = 20;
				}
			}else if (tradeFlow == 33){	//おいちょかぶ親結果
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 34;
					tradeTurn = 0;
					for (int i = 0;i < betOn.size();i++){
						if (betOn[i]) break;
						tradeTurn++;
					}
					if (tradeTurn >= playerNum + COMNum){
						do {
							betOrder++;
						}while (betOrder < joinGamble.size() && !joinGamble[betOrder]);
						if (betOrder >= joinGamble.size()){
							betOrder = 0;
							while (betOrder < joinGamble.size() && !joinGamble[betOrder]) betOrder++;
						}
						tradeTurn = betOrder;
						tradeFlow = 19;
						menuCursorY = 0;
						waitCount = 40;
						for (int i = 0;i < joinGamble.size();i++){
							betOn[i] = false;
							betNum[i] = 0;
							selectCard[i] = 11;
						}
					}
				}
			}else if (tradeFlow == 34){	//おいちょかぶ勝敗
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush){
					//ピンばさみ
					if (playerCard[selectCard[tradeTurn]].size() == 3 && playerCard[selectCard[tradeTurn]][0] == 1 && playerCard[selectCard[tradeTurn]][2] == 1 && playerCard[selectCard[tradeTurn]][1] != 1){
						thisChara->status->partyStatus->tip += betNum[tradeTurn] * playerCard[selectCard[tradeTurn]][1];
					//親のアラシ
					}else if (dealerCard.size() == 3 && dealerCard[0] == dealerCard[1] && dealerCard[0] == dealerCard[2]){
					//子のアラシ
					}else if (playerCard[selectCard[tradeTurn]].size() == 3 && playerCard[selectCard[tradeTurn]][0] == playerCard[selectCard[tradeTurn]][1] && playerCard[selectCard[tradeTurn]][0] == playerCard[selectCard[tradeTurn]][2]){
						thisChara->status->partyStatus->tip += betNum[tradeTurn] * 3;
					//親のクッピン
					}else if (dealerCard.size() == 2 && ((dealerCard[0] == 9 && dealerCard[1] == 1) || (dealerCard[0] == 1 && dealerCard[1] == 9))){
					//子のシッピン
					}else if (playerCard[selectCard[tradeTurn]].size() == 2 && ((playerCard[selectCard[tradeTurn]][0] == 4 && playerCard[selectCard[tradeTurn]][1] == 1) || (playerCard[selectCard[tradeTurn]][0] == 1 && playerCard[selectCard[tradeTurn]][1] == 4))){
						thisChara->status->partyStatus->tip += betNum[tradeTurn] * 2;
					}else{
						byte playerBet = 0;
						byte dealerBet = 0;
						for (int i = 0;i < playerCard[selectCard[tradeTurn]].size();i++){
							playerBet += playerCard[selectCard[tradeTurn]][i];
						}
						for (int i = 0;i < dealerCard.size();i++){
							dealerBet += dealerCard[i];
						}
						if (playerBet % 10 > dealerBet % 10) thisChara->status->partyStatus->tip += betNum[tradeTurn] * 2;
						else if (playerBet % 10 == dealerBet % 10) thisChara->status->partyStatus->tip += betNum[tradeTurn];
					}
					guidanceOn = true;
					do {
						tradeTurn++;
					}while (tradeTurn < betOn.size() && !betOn[tradeTurn]);
					if (tradeTurn >= playerNum + COMNum){
						do {
							betOrder++;
						}while (betOrder < joinGamble.size() && !joinGamble[betOrder]);
						if (betOrder >= joinGamble.size()){
							betOrder = 0;
							while (betOrder < joinGamble.size() && !joinGamble[betOrder]) betOrder++;
						}
						tradeTurn = betOrder;
						tradeFlow = 19;
						menuCursorY = 0;
						waitCount = 40;
						for (int i = 0;i < joinGamble.size();i++){
							betOn[i] = false;
							betNum[i] = 0;
							selectCard[i] = 11;
						}
					}
				}
			}else if (tradeFlow == 35){	//景品交換メニュー選択
				if (yPush > 0) menuCursorY++;
				else if (yPush < 0) menuCursorY--;
				
				if (y > 0 && yPushCount < 32) yPushCount++;
				else if (y < 0 && yPushCount > -32) yPushCount--;
				else if (y == 0) yPushCount = 0;
				if (yPushCount == 32){
					menuCursorY++;
					yPushCount -= 4;
					sound[23]->play(false);
				}else if (yPushCount == -32){
					menuCursorY--;
					yPushCount += 4;
					sound[23]->play(false);
				}
				if (menuCursorY < 0) menuCursorY++;
				else if (menuCursorY > sl->shop[shopType][shopList].size()) menuCursorY--;
				else if (yPush != 0) sound[23]->play(false);
				if (yPush != 0 || yPushCount == 28 || yPushCount == -28){	//アイテム解説
					vector<SpeakChara*>::iterator it2 = spchal.begin();
					int i = 0;
					while (it2 != spchal.end())  // 末尾要素まで
					{
						delete spchal[i];
						spchal.erase(it2);
					}
					if (menuCursorY < sl->shop[shopType][shopList].size()){
						str = il->Explanation(sl->shop[shopType][shopList][menuCursorY]);
						if (str.find("ひっさつわざのしょ") != string::npos){
							str.append("　　");
							str.append(etc->SpecialCommand(sl->shop[shopType][shopList][menuCursorY] - 300));
						}
						string stnull = "";
						spchal.push_back(new SpeakChara(stcha[0], str, stnull));
						speakCount[0] = 500 / (speakSpeed + 1);
					}
				}
				if (kickPush > 0){
					vector<SpeakChara*>::iterator it2 = spchal.begin();
					int i = 0;
					while (it2 != spchal.end())  // 末尾要素まで
					{
						delete spchal[i];
						spchal.erase(it2);
					}
					if (menuCursorY != sl->shop[shopType][shopList].size()){
						menuCursorY = sl->shop[shopType][shopList].size();
					}else{
						guidanceOn = true;
						tradeFlow = 8;
						menuCursorY = 0;
					}
					sound[23]->play(false);
				}
				if (punchPush > 0){
					vector<SpeakChara*>::iterator it2 = spchal.begin();
					int i = 0;
					while (it2 != spchal.end())  // 末尾要素まで
					{
						delete spchal[i];
						spchal.erase(it2);
					}
					if (menuCursorY < sl->shop[shopType][shopList].size()){
						if (thisChara->status->partyStatus->tip - il->itemPrice[sl->shop[shopType][shopList][menuCursorY]] / 10 < 0){
							guidanceOn = true;
							tradeFlow = 38;
						}else if (thisChara->status->partyStatus->item.size() >= 16 && il->itemProperty[sl->shop[shopType][shopList][menuCursorY]] == 1){
							guidanceOn = true;
							tradeFlow = 40;
						}else{
							guidanceOn = true;
							tradeFlow = 36;
							menuCursorX = 0;
							mainCharaMove[tradeTurn] = 1;
							mainCharaCount[tradeTurn] = 40;
						}
					}else{
						guidanceOn = true;
						tradeFlow = 8;
						menuCursorY = 0;
					}
					sound[23]->play(false);
				}
			}else if (tradeFlow == 36){	//景品交換確認
				if (xPush > 0) menuCursorX++;
				else if (xPush < 0) menuCursorX--;
				if (menuCursorX > 1) menuCursorX--;
				else if (menuCursorX < 0) menuCursorX++;
				if (kickPush > 0){
					guidanceOn = true;
					tradeFlow = 35;
					mainCharaMove[tradeTurn] = 2;
					mainCharaCount[tradeTurn] = 35;
				}
				if (punchPush > 0){
					if (menuCursorX == 0){
						thisChara->status->partyStatus->tip -= il->itemPrice[sl->shop[shopType][shopList][menuCursorY]] / 10;
						guidanceOn = true;
						tradeFlow = 37;
						mainCharaMove[tradeTurn] = 3;
						mainCharaCount[tradeTurn] = 20;
					}else{
						guidanceOn = true;
						tradeFlow = 35;
						mainCharaMove[tradeTurn] = 2;
						mainCharaCount[tradeTurn] = 36;
					}
				}
			}else if (tradeFlow == 37){	//景品交換感謝
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 39;
					mainCharaMove[tradeTurn] = 5;
					mainCharaCount[tradeTurn] = 85;
				}
			}else if (tradeFlow == 38){	//景品交換所持札不足
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 35;
				}
			}else if (tradeFlow == 39){	//景品受け取り
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					thisChara->status->partyStatus->item.push_back(sl->shop[shopType][shopList][menuCursorY]);
					thisChara->status->partyStatus->equipment.push_back(false);
					guidanceOn = true;
					tradeFlow = 35;
				}
			}else if (tradeFlow == 40){	//持ち物過多
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 35;
				}
			}
		}
	//格闘場
	}else if (shopType == 11){
		if (tradeTurn < playerNum){
			xPush = inpc[tradeTurn]->xPush;
			yPush = inpc[tradeTurn]->yPush;
			x = inpc[tradeTurn]->x;
			y = inpc[tradeTurn]->y;
			punchPush = inpc[tradeTurn]->punchPush;
			kickPush = inpc[tradeTurn]->kickPush;
			selectPush = inpc[tradeTurn]->selectPush;
			startPush = inpc[tradeTurn]->startPush;
		}else{
			bool joinOff = false;
			if (gambleOn){
				for (int i = 0;i < playerNum;i++){
					if (joinGamble[i]) joinOff = true;
				}
			}
			for (int i = 0;i < playerNum;i++){
				if (!gambleOn || tradeFlow < 10 || joinGamble[i] || !joinOff){
					if (inpc[i]->xPush > 0){
						xPush = 1;
						inputEnd = true;
					}else if (inpc[i]->xPush < 0){
						xPush = -1;
						inputEnd = true;
					}
					if (inpc[i]->yPush > 0){
						yPush = 1;
						inputEnd = true;
					}else if (inpc[i]->yPush < 0){
						yPush = -1;
						inputEnd = true;
					}
					if (inpc[i]->x > 0){
						x = 1;
						inputEnd = true;
					}else if (inpc[i]->x < 0){
						x = -1;
						inputEnd = true;
					}
					if (inpc[i]->y > 0){
						y = 1;
						inputEnd = true;
					}else if (inpc[i]->y < 0){
						y = -1;
						inputEnd = true;
					}
					if (inpc[i]->punchPush > 0){
						punchPush = 1;
						inputEnd = true;
					}
					if (inpc[i]->kickPush > 0){
						kickPush = 1;
						inputEnd = true;
					}
					if (inpc[i]->selectPush > 0){
						selectPush = 1;
						inputEnd = true;
					}
					if (inpc[i]->startPush > 0){
						startPush = 1;
						inputEnd = true;
					}
					if (inputEnd) break;
				}
			}
		}
		if (!gambleOn){
			if (tradeFlow == 0){	//来客挨拶
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 1;
					tradeTurn = playerNum + COMNum - 1;
				}
			}else if (tradeFlow == 1){	//退去
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					tradeTurn++;
					menuCursorY = 0;
					guidanceOn = true;
					tradeFlow = 0;
				}
				if (tradeTurn >= playerNum + COMNum){
					Menu = 0;
					indicationPage = 0;
					indicationX = 0;
					mainCharaMove.clear();
					mainCharaCount.clear();
					//キャラ情報初期化
					for (int i = 0;i < chara.size();i++){
						if (chara[i]->status->party >= 1){
				//			chara[i]->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
				//			stg->StandPointReset(chara[i]->status, nextPoint);
						}
					}
					vector<SpeakChara*>::iterator it2 = spchal.begin();
					int i = 0;
					while (it2 != spchal.end())  // 末尾要素まで
					{
						delete spchal[i];
						spchal.erase(it2);
					}
					if (bgms[0]) delete bgms[0];
					sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
					sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
					bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
					if (!bossOn){
						bgms[0]->play(true);
					}else{
						bgms[1]->play(true);
					}
				}
			}
		}else{
			if (tradeFlow == 0){	//来客挨拶
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					guidanceOn = true;
					tradeFlow = 1;
				}
			}else if (tradeFlow == 1 || tradeFlow == 4){	//メニュー選択、再選択
				if (yPush > 0) menuCursorY++;
				else if (yPush < 0) menuCursorY--;
				if (menuCursorY < 0) menuCursorY++;
				else if (menuCursorY > 1) menuCursorY--;
				else if (yPush != 0) sound[23]->play(false);
				if (kickPush > 0){
					if (menuCursorY != 1){
						menuCursorY = 1;
					}else{
						guidanceOn = true;
						tradeFlow = 2;
					}
					sound[23]->play(false);
				}
				if (punchPush > 0){
					if (menuCursorY == 0){	//勝負選択
						guidanceOn = true;
						tradeFlow = 3;
						menuCursorX = 0;
					}else{
						guidanceOn = true;
						tradeFlow = 2;
					}
					sound[23]->play(false);
				}
			}else if (tradeFlow == 2){	//退去
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					tradeTurn++;
					menuCursorY = 0;
					guidanceOn = true;
					tradeFlow = 0;
					joinGamble.push_back(false);
				}
				if (tradeTurn >= playerNum + COMNum){
					bool gamble = false;
					for (int i = 0;i < joinGamble.size();i++){
						if (joinGamble[i]) gamble = true;
					}
					if (gamble){
						guidanceOn = true;
						tradeFlow = 6;
					}else{
						Menu = 0;
						indicationPage = 0;
						indicationX = 0;
						mainCharaMove.clear();
						mainCharaCount.clear();
						joinGamble.clear();
						inputTipNum.clear();
						betOn.clear();
						betNum.clear();
						oddeven.clear();
						selectCard.clear();
						//キャラ情報初期化
						for (int i = 0;i < chara.size();i++){
							if (chara[i]->status->party >= 1){
					//			chara[i]->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
					//			stg->StandPointReset(chara[i]->status, nextPoint);
							}
						}
						vector<SpeakChara*>::iterator it2 = spchal.begin();
						int i = 0;
						while (it2 != spchal.end())  // 末尾要素まで
						{
							delete spchal[i];
							spchal.erase(it2);
						}
						if (bgms[0]) delete bgms[0];
						sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
						sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
						bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
						if (!bossOn){
							bgms[0]->play(true);
						}else{
							bgms[1]->play(true);
						}
					}
				}
			}else if (tradeFlow == 3){	//勝負参加確認
				if (xPush > 0) menuCursorX++;
				else if (xPush < 0) menuCursorX--;
				if (menuCursorX > 1) menuCursorX--;
				else if (menuCursorX < 0) menuCursorX++;
				if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
					guidanceOn = true;
					tradeFlow = 4;
					menuCursorX = 0;
				}else if (punchPush > 0 && menuCursorX == 0){
					menuCursorY = 0;
					guidanceOn = true;
					tradeFlow = 5;
				}
			}else if (tradeFlow == 5){	//勝負参加受付
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					tradeTurn++;
					menuCursorY = 0;
					guidanceOn = true;
					tradeFlow = 0;
					joinGamble.push_back(true);
				}
				if (tradeTurn >= playerNum + COMNum){
					guidanceOn = true;
					tradeFlow = 6;
				}
			}else if (tradeFlow == 6){	//参戦者紹介
				if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
					Menu = 53;
					tradeTurn = 0;
					while (!joinGamble[tradeTurn]){
						tradeTurn++;
					}
					menuCursorY = 0;
					guidanceOn = true;
					charaInitOn = true;
					tradeFlow = 0;
				}
			}
		}
	}


	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(27, 63, 95));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 80, 641, 401);
	
	if (selectPush > 0) indicationPage++;
	if (indicationPage > 1) indicationPage = 0;
	
	if (indicationX > -640 * indicationPage) indicationX -= 16;
	else if (indicationX < -640 * indicationPage) indicationX += 16;

	//所持札
	if (shopType == 9 && gambleOn && (tradeFlow < 4 || tradeFlow > 7)){
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->weaponType == 1 && chara[i]->status->party >= 0){
				int j;
				string thisString;
				j = chara[i]->status->partyStatus->tip;
				sprintf(statuschar, "%d0", j % 10);
				str = statuschar;
				thisString = statuschar;
				j = j / 10;
				for (int k = 0;k < 6;k++){
					if (j > 0){
						sprintf(statuschar, "%d0", j % 10);
						str = statuschar;
						j = j / 10;
					}else{
						str = "　";
					}
					str.append(thisString);
					thisString = str;
				}
				thisString = "まい";
				str.append(thisString);
				if (chara[i]->status->party >= 0){
					if (chara[i]->status->barPos % 2 == 0){
						stcha[0]->Draw(hdcSurface, chara[i]->status->charaName, 8 + 320 * (chara[i]->status->barPos / 2), 16);
						stcha[0]->Draw(hdcSurface, str, 88 + 320 * (chara[i]->status->barPos / 2), 16);
					}else if (chara[i]->status->barPos % 2 == 1){
						stcha[0]->Draw(hdcSurface, chara[i]->status->charaName, 8 + 320 * (chara[i]->status->barPos / 2), 56);
						stcha[0]->Draw(hdcSurface, str, 88 + 320 * (chara[i]->status->barPos / 2), 56);
					}
				}
			}
		}
	//所持金
	}else{
		//所持金
		str = "文";
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->weaponType == 1 && chara[i]->status->party >= 0){
				if (chara[i]->status->party >= 0){
					if (chara[i]->status->barPos % 2 == 0){
						stcha[0]->Draw(hdcSurface, chara[i]->status->charaName, 8 + 320 * (chara[i]->status->barPos / 2) + indicationX, 16);
						stcha[0]->NumberDraw(hdcSurface, chara[i]->status->partyStatus->money, 216 + 320 * (chara[i]->status->barPos / 2) + indicationX, 16);
						stcha[0]->Draw(hdcSurface, str, 216 + 320 * (chara[i]->status->barPos / 2) + indicationX, 16);
					}else if (chara[i]->status->barPos % 2 == 1){
						stcha[0]->Draw(hdcSurface, chara[i]->status->charaName, 8 + 320 * (chara[i]->status->barPos / 2) + indicationX, 56);
						stcha[0]->NumberDraw(hdcSurface, chara[i]->status->partyStatus->money, 216 + 320 * (chara[i]->status->barPos / 2) + indicationX, 56);
						stcha[0]->Draw(hdcSurface, str, 216 + 320 * (chara[i]->status->barPos / 2) + indicationX, 56);
					}
				}
			}
		}
		for (int h = 0;h < 4;h++){
			str = "／";
			stcha[0]->Draw(hdcSurface, str, 824 + indicationX, 56);
			stcha[0]->Draw(hdcSurface, str, 1084 + indicationX, 56);
			str = "きりょく";
			stcha[0]->Draw(hdcSurface, str, 664 + indicationX, 56);
			str = "たいりょく";
			stcha[0]->Draw(hdcSurface, str, 920 + indicationX, 56);
			int j;
			if (h == 0) j = thisChara->status->eStatus;
			else if (h == 1) j = thisChara->status->eMStatus;
			else if (h == 2) j = thisChara->status->sStatus;
			else if (h == 3) j = thisChara->status->sMStatus;
			sprintf(statuschar, "%d0", j % 10);
			str = statuschar;
			stcha[0]->Draw(hdcSurface, thisChara->status->charaName, 648 + indicationX, 16);
			if (h == 0) stcha[0]->Draw(hdcSurface, str, 808 + indicationX, 56);
			else if (h == 1) stcha[0]->Draw(hdcSurface, str, 888 + indicationX, 56);
			else if (h == 2) stcha[0]->Draw(hdcSurface, str, 1064 + indicationX, 56);
			else if (h == 3) stcha[0]->Draw(hdcSurface, str, 1144 + indicationX, 56);
			j = j / 10;
			if (j > 0){
				sprintf(statuschar, "%d0", j % 10);
				str = statuschar;
				if (h == 0) stcha[0]->Draw(hdcSurface, str, 792 + indicationX, 56);
				else if (h == 1) stcha[0]->Draw(hdcSurface, str, 872 + indicationX, 56);
				else if (h == 2) stcha[0]->Draw(hdcSurface, str, 1048 + indicationX, 56);
				else if (h == 3) stcha[0]->Draw(hdcSurface, str, 1128 + indicationX, 56);
				j = j / 10;
			}
			if (j > 0){
				sprintf(statuschar, "%d0", j % 10);
				str = statuschar;
				if (h == 0) stcha[0]->Draw(hdcSurface, str, 776 + indicationX, 56);
				else if (h == 1) stcha[0]->Draw(hdcSurface, str, 856 + indicationX, 56);
				else if (h == 2) stcha[0]->Draw(hdcSurface, str, 1032 + indicationX, 56);
				else if (h == 3) stcha[0]->Draw(hdcSurface, str, 1112 + indicationX, 56);
				j = j / 10;
			}
			if (j > 0){
				sprintf(statuschar, "%d0", j % 10);
				str = statuschar;
				if (h == 0) stcha[0]->Draw(hdcSurface, str, 760 + indicationX, 56);
				else if (h == 1) stcha[0]->Draw(hdcSurface, str, 840 + indicationX, 56);
				else if (h == 2) stcha[0]->Draw(hdcSurface, str, 1016 + indicationX, 56);
				else if (h == 3) stcha[0]->Draw(hdcSurface, str, 1096 + indicationX, 56);
				j = j / 10;
			}
		}
	}
	
if (0){
}

	//メニュー描画
	string str;
	str = "心　めにゅー　心";
	stcha[0]->Draw(hdcSurface, str, 256, 96);
	str = sl->shopName[shopType];
	if (shopType == 8){		//謎の店レベル
		int j;
		string thisString;
		string strr;
		j = shopList;
		if (j >= 10) str.append("Ｌ");
		else str.append("　Ｌ");
		sprintf(statuschar, "%d0", j % 10);
		strr = statuschar;
		thisString = statuschar;
		j = j / 10;
		if (j > 0){
			sprintf(statuschar, "%d0", j % 10);
			strr = statuschar;
		}else{
			strr = "";
		}
		strr.append(thisString);
		str.append(strr);
	}
	stcha[0]->Draw(hdcSurface, str, 96, 336);
	if (shopType == 0){
		if (tradeFlow >= 2 && tradeFlow < 7){
			str = "なかまをかえる";
			stcha[0]->Draw(hdcSurface, str, 288, 144);
			str = "ぶき";
			stcha[0]->Draw(hdcSurface, str, 288, 176);
			str = "きんぴんあずかり";
			stcha[0]->Draw(hdcSurface, str, 288, 208);
			str = "べつにない";
			stcha[0]->Draw(hdcSurface, str, 288, 240);
			str = "＞";
			stcha[0]->Draw(hdcSurface, str, 272, 144 + menuCursorY * 32);
		}else if (tradeFlow == 7){
			str = "おかね";
			stcha[0]->Draw(hdcSurface, str, 288, 144);
			str = "もちもの";
			stcha[0]->Draw(hdcSurface, str, 288, 176);
			str = "おわる";
			stcha[0]->Draw(hdcSurface, str, 288, 208);
			if (tradeTurn < playerNum){
				if (tradeTurn == 0) str = "1P";
				else if (tradeTurn == 1) str = "2P";
				else if (tradeTurn == 2) str = "3P";
				else if (tradeTurn == 3) str = "4P";
			}else{
				str = "Co";
			}
			stcha[0]->Draw(hdcSurface, str, 272, 144 + menuCursorY * 32);
		}else if (tradeFlow == 8 || tradeFlow == 9 || tradeFlow == 10){
			str = "おかねあずける";
			stcha[0]->Draw(hdcSurface, str, 288, 144);
			str = "おかねひきだす";
			stcha[0]->Draw(hdcSurface, str, 288, 176);
			if (tradeTurn < playerNum){
				if (tradeTurn == 0) str = "1P";
				else if (tradeTurn == 1) str = "2P";
				else if (tradeTurn == 2) str = "3P";
				else if (tradeTurn == 3) str = "4P";
			}else{
				str = "Co";
			}
			stcha[0]->Draw(hdcSurface, str, 272, 144 + menuCursorY * 32);
			int j = 0;
			string thisString;
			int figure = 1;
			for (int i = 0;i < inputTipNum.size();i++){
				j += inputTipNum[i] * figure;
				figure *= 10;
			}
			if (tradeFlow == 10) j = -j;
			str = "よきん";
			stcha[0]->Draw(hdcSurface, str, 288, 240);
			str = "しょじきん";
			stcha[0]->Draw(hdcSurface, str, 288, 336);
			if (j > 0) stcha[3]->NumberDraw(hdcSurface, thisChara->status->partyStatus->putMoney + j, 448, 272);
			else if (j < 0) stcha[2]->NumberDraw(hdcSurface, thisChara->status->partyStatus->putMoney + j, 448, 272);
			else stcha[0]->NumberDraw(hdcSurface, thisChara->status->partyStatus->putMoney + j, 448, 272);
			if (j > 0) stcha[2]->NumberDraw(hdcSurface, thisChara->status->partyStatus->money - j, 448, 368);
			else if (j < 0) stcha[3]->NumberDraw(hdcSurface, thisChara->status->partyStatus->money - j, 448, 368);
			else stcha[0]->NumberDraw(hdcSurface, thisChara->status->partyStatus->money - j, 448, 368);
			str = "文";
			if (j > 0) stcha[3]->Draw(hdcSurface, str, 448, 272);
			else if (j < 0) stcha[2]->Draw(hdcSurface, str, 448, 272);
			else stcha[0]->Draw(hdcSurface, str, 448, 272);
			if (j > 0) stcha[2]->Draw(hdcSurface, str, 448, 368);
			else if (j < 0) stcha[3]->Draw(hdcSurface, str, 448, 368);
			else stcha[0]->Draw(hdcSurface, str, 448, 368);
			if (tradeFlow >= 9){
				stcha[0]->Draw(hdcSurface, str, 448, 304);
				for (int i = 0;i < inputTipNum.size();i++){
					stcha[0]->NumberDraw(hdcSurface, inputTipNum[i], 448 - i * 16, 304);
				}
				str = "￣";
				if (cursorCount >= 16) stcha[0]->Draw(hdcSurface, str, 432 - inputTipFigure * 16, 320);
			}
		}else if (tradeFlow == 11){
			str = "もちものあずける";
			stcha[0]->Draw(hdcSurface, str, 288, 144);
			str = "もちものひきだす";
			stcha[0]->Draw(hdcSurface, str, 288, 176);
			if (tradeTurn < playerNum){
				if (tradeTurn == 0) str = "1P";
				else if (tradeTurn == 1) str = "2P";
				else if (tradeTurn == 2) str = "3P";
				else if (tradeTurn == 3) str = "4P";
			}else{
				str = "Co";
			}
			stcha[0]->Draw(hdcSurface, str, 272, 144 + menuCursorY * 32);
		}else if (tradeFlow == 12){	//アイテム預け
			if (thisChara->status->partyStatus->item.empty()){
				str = "なにもない";
				stcha[0]->Draw(hdcSurface, str, 304 + menuScreenX, 144);
			}else{
				for (int j = 0;j < thisChara->status->partyStatus->item.size();j++){
					if (j < 8){
						str = il->itemName[thisChara->status->partyStatus->item[j]];
						stcha[0]->Draw(hdcSurface, str, 304 + menuScreenX, 144 + 32 * j);
						if (thisChara->status->partyStatus->equipment[j]){
							str = "心";
							stcha[0]->Draw(hdcSurface, str, 288 + menuScreenX, 144 + 32 * j);
						}
					}else{
						str = il->itemName[thisChara->status->partyStatus->item[j]];
						stcha[0]->Draw(hdcSurface, str, 496 + menuScreenX, -112 + 32 * j);
						if (thisChara->status->partyStatus->equipment[j]){
							str = "心";
							stcha[0]->Draw(hdcSurface, str, 480 + menuScreenX, -112 + 32 * j);
						}
					}
				}
				if (cursorCount >= 16){
					if (tradeTurn < playerNum){
						if (tradeTurn == 0) str = "1P";
						else if (tradeTurn == 1) str = "2P";
						else if (tradeTurn == 2) str = "3P";
						else if (tradeTurn == 3) str = "4P";
					}else{
						str = "Co";
					}
					if (menuCursorY < 8){
						stcha[0]->Draw(hdcSurface, str, 272 + menuScreenX, 144 + menuCursorY * 32);
					}else{
						stcha[0]->Draw(hdcSurface, str, 464 + menuScreenX, -112 + menuCursorY * 32);
					}
				}
			}
		}else if (tradeFlow == 13){	//アイテム引き出し
			if (thisChara->status->partyStatus->putItem.empty()){
				str = "なにもない";
				stcha[0]->Draw(hdcSurface, str, 304, 144);
			}else{
				for (int j = menuCursorX * 16;j < thisChara->status->partyStatus->putItem.size();j++){
					if (j - menuCursorX * 16 < 8){
						str = il->itemName[thisChara->status->partyStatus->putItem[j]];
						stcha[0]->Draw(hdcSurface, str, 304, 144 + 32 * (j - menuCursorX * 16));
					}else if (j - menuCursorX * 16 < 16){
						str = il->itemName[thisChara->status->partyStatus->putItem[j]];
						stcha[0]->Draw(hdcSurface, str, 496, -112 + 32 * (j - menuCursorX * 16));
					}else{
						break;
					}
				}
				if (cursorCount >= 16){
					if (tradeTurn < playerNum){
						if (tradeTurn == 0) str = "1P";
						else if (tradeTurn == 1) str = "2P";
						else if (tradeTurn == 2) str = "3P";
						else if (tradeTurn == 3) str = "4P";
					}else{
						str = "Co";
					}
					if (menuCursorY < 8){
						stcha[0]->Draw(hdcSurface, str, 272, 144 + menuCursorY * 32);
					}else{
						stcha[0]->Draw(hdcSurface, str, 464, -112 + menuCursorY * 32);
					}
					if ((thisChara->status->partyStatus->putItem.size() + 15) / 16 > menuCursorX + 1){
						str = "→";
						stcha[0]->Draw(hdcSurface, str, 576, 384);
					}
					if (menuCursorX > 0){
						str = "←";
						stcha[0]->Draw(hdcSurface, str, 256, 384);
					}
				}
			}
		}
	}else if ((shopType >= 1 && shopType <= 8) || shopType == 10){
		if (tradeFlow != 0){
			for (int i = 0;i < sl->shop[shopType][shopList].size();i++){
				str = il->itemName[sl->shop[shopType][shopList][i]];
				stcha[0]->Draw(hdcSurface, str, 288, 144 + i * 32);
				int j;
				string thisString;
				if (shopType == 7){
					j = thisChara->status->pStatus;
					j += thisChara->status->kStatus;
					j += thisChara->status->wStatus;
					j += thisChara->status->tStatus;
					j += thisChara->status->aStatus;
					j += thisChara->status->jStatus;
					j += thisChara->status->gStatus;
					j += thisChara->status->hStatus;
					j += thisChara->status->eMStatus / 2;
					j += thisChara->status->sMStatus / 2;
					j /= 3;
				}else{
					j = il->itemPrice[sl->shop[shopType][shopList][i]];
				}
				if (thisChara->status->taxOn){
					if (j / 10 < 1) j++;
					else j *= 1.1;
				}
				sprintf(statuschar, "%d0", j % 10);
				str = statuschar;
				thisString = statuschar;
				j = j / 10;
				for (int k = 0;k < 7;k++){
					if (j > 0){
						sprintf(statuschar, "%d0", j % 10);
						str = statuschar;
						j = j / 10;
					}else{
						str = "　";
					}
					str.append(thisString);
					thisString = str;
				}
				thisString = "文";
				str.append(thisString);
				stcha[0]->Draw(hdcSurface, str, 416, 144 + i * 32);
			}
			if (shopType == 7) str = "とまらない";
			else str = "かわない";
			stcha[0]->Draw(hdcSurface, str, 288, 144 + sl->shop[shopType][shopList].size() * 32);
			if (tradeTurn < playerNum){
				if (tradeTurn == 0) str = "1P";
				else if (tradeTurn == 1) str = "2P";
				else if (tradeTurn == 2) str = "3P";
				else if (tradeTurn == 3) str = "4P";
			}else{
				str = "Co";
			}
			stcha[0]->Draw(hdcSurface, str, 272, 144 + menuCursorY * 32);
		}
		if (tradeFlow == 3){		//確認
			if (speechFinishOn){
				str = "＞";
				stcha[0]->Draw(hdcSurface, str, 192 + 192 * menuCursorX, 448);
			}
		}
	}else if (shopType == 9){
		if (gambleOn){
			if (tradeFlow == 0 || tradeFlow == 1 || tradeFlow == 2 || tradeFlow == 3 || tradeFlow == 8 || tradeFlow == 9){
				str = "しょうぶさんか";
				stcha[0]->Draw(hdcSurface, str, 288, 144);
				str = "ふだをかう";
				stcha[0]->Draw(hdcSurface, str, 288, 176);
				str = "けいひんこうかん";
				stcha[0]->Draw(hdcSurface, str, 288, 208);
				str = "やらない";
				stcha[0]->Draw(hdcSurface, str, 288, 240);
				if (tradeTurn < playerNum){
					if (tradeTurn == 0) str = "1P";
					else if (tradeTurn == 1) str = "2P";
					else if (tradeTurn == 2) str = "3P";
					else if (tradeTurn == 3) str = "4P";
				}else{
					str = "Co";
				}
				stcha[0]->Draw(hdcSurface, str, 272, 144 + menuCursorY * 32);
				if (tradeFlow == 3){
					if (speechFinishOn){
						str = "＞";
						stcha[0]->Draw(hdcSurface, str, 192 + 192 * menuCursorX, 448);
					}
				}
			}else if (tradeFlow == 4 || tradeFlow == 5 || tradeFlow == 6 || tradeFlow == 7){
				str = "もちふだ";
				stcha[0]->Draw(hdcSurface, str, 288, 176);
				int j;
				string thisString;
				j = thisChara->status->partyStatus->tip;
				sprintf(statuschar, "%d0", j % 10);
				str = statuschar;
				thisString = statuschar;
				j = j / 10;
				for (int k = 0;k < 6;k++){
					if (j > 0){
						sprintf(statuschar, "%d0", j % 10);
						str = statuschar;
						j = j / 10;
					}else{
						str = "　";
					}
					str.append(thisString);
					thisString = str;
				}
				thisString = "まい";
				str.append(thisString);
				stcha[0]->Draw(hdcSurface, str, 416, 176);
				j = 0;
				int figure = 1;
				for (int i = 0;i < inputTipNum.size();i++){
					j += inputTipNum[i] * figure;
					figure *= 10;
				}
				sprintf(statuschar, "%d0", j % 10);
				str = statuschar;
				thisString = statuschar;
				j = j / 10;
				for (int k = 0;k < 5;k++){
					sprintf(statuschar, "%d0", j % 10);
					str = statuschar;
					j = j / 10;
					str.append(thisString);
					thisString = str;
				}
				thisString = "まい";
				str.append(thisString);
				stcha[0]->Draw(hdcSurface, str, 432, 240);
				str = "￣";
				if (cursorCount >= 16) stcha[0]->Draw(hdcSurface, str, 512 - inputTipFigure * 16, 256);
				if (tradeFlow == 6){
					if (speechFinishOn){
						str = "＞";
						stcha[0]->Draw(hdcSurface, str, 192 + 192 * menuCursorX, 448);
					}
				}
			}else if (tradeFlow == 10){
				str = "ちょうはん";
				stcha[0]->Draw(hdcSurface, str, 288, 144);
				str = "おいちょかぶ";
				stcha[0]->Draw(hdcSurface, str, 288, 176);
				str = "＞";
				stcha[0]->Draw(hdcSurface, str, 272, 144 + menuCursorY * 32);
			}else if ((tradeFlow >= 11 && tradeFlow < 23) || tradeFlow == 28){
				str = "かんぎ　　　　　　　　　１００まい";
				stcha[0]->Draw(hdcSurface, str, 288, 144);
				str = "びたこま　　　　　　　　　１０まい";
				stcha[0]->Draw(hdcSurface, str, 288, 176);
				str = "きんこま　　　　　　　　４００まい";
				stcha[0]->Draw(hdcSurface, str, 288, 208);
				str = "はんぶんかける";
				stcha[0]->Draw(hdcSurface, str, 288, 240);
				str = "ぜんぶかける";
				stcha[0]->Draw(hdcSurface, str, 288, 272);
				str = "とばす";
				stcha[0]->Draw(hdcSurface, str, 288, 304);
				str = "やらない";
				stcha[0]->Draw(hdcSurface, str, 288, 336);
				if (tradeFlow >= 20){
					for (int i = 0;i < playerCard.size();i++){
						int j;
						string thisString;
						j = playerCard[i].back();
						sprintf(statuschar, "%d0", j % 10);
						str = statuschar;
						thisString = statuschar;
						j = j / 10;
						for (int k = 0;k < 1;k++){
							if (j > 0){
								sprintf(statuschar, "%d0", j % 10);
								str = statuschar;
								j = j / 10;
							}else{
								str = "　";
							}
							str.append(thisString);
							thisString = str;
						}
						stcha[0]->Draw(hdcSurface, str, 304 + 64 * i, 368);
					}
					str = "ばのふだ";
					stcha[0]->Draw(hdcSurface, str, 208, 368);
					for (int i = 0;i < selectCard.size();i++){
						if (selectCard[i] != 11){
							if (i < playerNum){
								if (i == 0) str = "1P";
								else if (i == 1) str = "2P";
								else if (i == 2) str = "3P";
								else if (i == 3) str = "4P";
							}else{
								str = "Co";
							}
							stcha[0]->Draw(hdcSurface, str, 288 + selectCard[i] * 64, 368);
						}
					}
				}
				if (tradeFlow == 14 || tradeFlow == 16){
					str = "＞";
				}else if (tradeTurn < playerNum){
					if (tradeTurn == 0) str = "1P";
					else if (tradeTurn == 1) str = "2P";
					else if (tradeTurn == 2) str = "3P";
					else if (tradeTurn == 3) str = "4P";
				}else{
					str = "Co";
				}
				stcha[0]->Draw(hdcSurface, str, 272, 144 + menuCursorY * 32);
				if (tradeFlow == 12 || tradeFlow == 15 || tradeFlow == 21){
					if (speechFinishOn){
						str = "＞";
						stcha[0]->Draw(hdcSurface, str, 192 + 192 * menuCursorX, 448);
					}
				}
			}else if (tradeFlow >= 23 && tradeFlow < 35){
				for (int i = 0;i < playerCard.size();i++){
					byte sum = 0;
					for (int h = 0;h < playerCard[i].size();h++){
						int j;
						string thisString;
						j = playerCard[i][h];
						sum += playerCard[i][h];
						sprintf(statuschar, "%d0", j % 10);
						str = statuschar;
						thisString = statuschar;
						j = j / 10;
						for (int k = 0;k < 1;k++){
							if (j > 0){
								sprintf(statuschar, "%d0", j % 10);
								str = statuschar;
								j = j / 10;
							}else{
								str = "　";
							}
							str.append(thisString);
							thisString = str;
						}
						stcha[0]->Draw(hdcSurface, str, 288 + 64 * i, 176 + 32 * h);
					}
					if (playerCard[i].size() == 3 && playerCard[i][0] == playerCard[i][1] && playerCard[i][0] == playerCard[i][2]){
						str = "あらし";
						stcha[0]->Draw(hdcSurface, str, 288 + 64 * i, 304);
					}else if (playerCard[i].size() == 2 && ((playerCard[i][0] == 4 && playerCard[i][1] == 1) || (playerCard[i][0] == 1 && playerCard[i][1] == 4))){
						str = "しっぴ";
						stcha[0]->Draw(hdcSurface, str, 288 + 64 * i, 304);
					}else if (playerCard[i].size() == 3 && (playerCard[i][0] == 1 && playerCard[i][2] == 1)){
						str = "はさみ";
						stcha[0]->Draw(hdcSurface, str, 288 + 64 * i, 304);
					}else if (playerCard[i].size() == 2 && ((playerCard[i][0] == 4 && playerCard[i][1] == 6) || (playerCard[i][0] == 6 && playerCard[i][1] == 4))){
						str = "しろく";
						stcha[0]->Draw(hdcSurface, str, 288 + 64 * i, 304);
					}else{
						int j;
						j = sum;
						sprintf(statuschar, "%d0", j % 10);
						str = statuschar;
						stcha[0]->Draw(hdcSurface, str, 304 + 64 * i, 304);
					}
				}
				str = "ばのふだ";
				stcha[0]->Draw(hdcSurface, str, 288, 144);
				str = "ごうけい";
				stcha[0]->Draw(hdcSurface, str, 288, 272);
				str = "おや";
				stcha[0]->Draw(hdcSurface, str, 288, 336);
				str = "ごうけい";
				stcha[0]->Draw(hdcSurface, str, 288, 368);
				byte sum = 0;
				for (int i = 0;i < dealerCard.size();i++){
					if (tradeFlow < 33){
						str = "　？";
					}else{
						int j;
						string thisString;
						j = dealerCard[i];
						sum += dealerCard[i];
						sprintf(statuschar, "%d0", j % 10);
						str = statuschar;
						thisString = statuschar;
						j = j / 10;
						for (int k = 0;k < 1;k++){
							if (j > 0){
								sprintf(statuschar, "%d0", j % 10);
								str = statuschar;
								j = j / 10;
							}else{
								str = "　";
							}
							str.append(thisString);
							thisString = str;
						}
					}
					stcha[0]->Draw(hdcSurface, str, 368 + i * 48, 336);
				}
				if (tradeFlow < 33){
					str = "？";
					stcha[0]->Draw(hdcSurface, str, 384, 368);
				}else{
					if (dealerCard.size() == 3 && dealerCard[0] == dealerCard[1] && dealerCard[0] == dealerCard[2]){
						str = "あらし";
						stcha[0]->Draw(hdcSurface, str, 368, 368);
					}else if (dealerCard.size() == 2 && ((dealerCard[0] == 9 && dealerCard[1] == 1) || (dealerCard[0] == 1 && dealerCard[1] == 9))){
						str = "くっぴ";
						stcha[0]->Draw(hdcSurface, str, 368, 368);
					}else{
						int j;
						j = sum;
						sprintf(statuschar, "%d0", j % 10);
						str = statuschar;
						stcha[0]->Draw(hdcSurface, str, 384, 368);
					}
				}
				if (tradeFlow == 14 || tradeFlow == 16){
					str = "＞";
				}else if (tradeTurn < playerNum){
					if (tradeTurn == 0) str = "1P";
					else if (tradeTurn == 1) str = "2P";
					else if (tradeTurn == 2) str = "3P";
					else if (tradeTurn == 3) str = "4P";
				}else{
					str = "Co";
				}
				if (tradeFlow >= 25 && tradeFlow < 30){
					stcha[0]->Draw(hdcSurface, str, 272 + selectCard[tradeTurn] * 64, 176);
					stcha[0]->Draw(hdcSurface, str, 272 + selectCard[tradeTurn] * 64, 304);
				}else{
					string strr;
					for (int i = 0;i < selectCard.size();i++){
						if (selectCard[i] != 11){
							if (i < playerNum){
								if (i == 0) strr = "1P";
								else if (i == 1) strr = "2P";
								else if (i == 2) strr = "3P";
								else if (i == 3) strr = "4P";
							}else{
								strr = "Co";
							}
							stcha[0]->Draw(hdcSurface, strr, 272 + selectCard[i] * 64, 176);
							stcha[0]->Draw(hdcSurface, strr, 272 + selectCard[i] * 64, 304);
						}
					}
					if (tradeFlow < 25) stcha[0]->Draw(hdcSurface, str, 272 + menuCursorY * 64, 176);
				}
				if (tradeFlow == 24 || tradeFlow == 26 || tradeFlow == 29){
					if (speechFinishOn){
						str = "＞";
						stcha[0]->Draw(hdcSurface, str, 192 + 192 * menuCursorX, 448);
					}
				}
			}else if (tradeFlow >= 35){
				for (int i = 0;i < sl->shop[shopType][shopList].size();i++){
					str = il->itemName[sl->shop[shopType][shopList][i]];
					stcha[0]->Draw(hdcSurface, str, 288, 144 + i * 32);
					int j;
					string thisString;
					j = il->itemPrice[sl->shop[shopType][shopList][i]] / 10;
					sprintf(statuschar, "%d0", j % 10);
					str = statuschar;
					thisString = statuschar;
					j = j / 10;
					for (int k = 0;k < 7;k++){
						if (j > 0){
							sprintf(statuschar, "%d0", j % 10);
							str = statuschar;
							j = j / 10;
						}else{
							str = "　";
						}
						str.append(thisString);
						thisString = str;
					}
					thisString = "まい";
					str.append(thisString);
					stcha[0]->Draw(hdcSurface, str, 416, 144 + i * 32);
				}
				str = "こうかんしない";
				stcha[0]->Draw(hdcSurface, str, 288, 144 + sl->shop[shopType][shopList].size() * 32);
				if (tradeTurn < playerNum){
					if (tradeTurn == 0) str = "1P";
					else if (tradeTurn == 1) str = "2P";
					else if (tradeTurn == 2) str = "3P";
					else if (tradeTurn == 3) str = "4P";
				}else{
					str = "Co";
				}
				stcha[0]->Draw(hdcSurface, str, 272, 144 + menuCursorY * 32);
				if (tradeFlow == 36){		//確認
					if (speechFinishOn){
						str = "＞";
						stcha[0]->Draw(hdcSurface, str, 192 + 192 * menuCursorX, 448);
					}
				}
			}
		}
	}else if (shopType == 11){
		if (gambleOn){
			if (tradeFlow == 0 || tradeFlow == 1 || tradeFlow == 2 || tradeFlow == 3 || tradeFlow == 4 || tradeFlow == 5 || tradeFlow == 6){
				str = "さんかする";
				stcha[0]->Draw(hdcSurface, str, 288, 144);
				str = "やらない";
				stcha[0]->Draw(hdcSurface, str, 288, 176);
				if (tradeTurn < playerNum){
					if (tradeTurn == 0) str = "1P";
					else if (tradeTurn == 1) str = "2P";
					else if (tradeTurn == 2) str = "3P";
					else if (tradeTurn == 3) str = "4P";
				}else{
					str = "Co";
				}
				stcha[0]->Draw(hdcSurface, str, 272, 144 + menuCursorY * 32);
				if (tradeFlow == 3){
					if (speechFinishOn){
						str = "＞";
						stcha[0]->Draw(hdcSurface, str, 192 + 192 * menuCursorX, 448);
					}
				}
			}
		}
	}
	
	//室内描画
	int indoor;
	if (shopType == 0 || shopType == 7 || shopType == 10){
		indoor = 0;
	}else if ((shopType >= 1 && shopType <= 6) || shopType == 8){
		indoor = 1;
	}else if (shopType == 9 || shopType == 11){
		indoor = 2;
	}
	StretchBlt(
		hdcSurface, 96, 144, 64 * 2, indoorbmp.bmHeight,
		hdcIndoor, indoor * 64 * 2, 0, 64 * 2, indoorbmp.bmHeight,
		SRCCOPY
	);

	//サブキャラ描画
	int subcharaPosx, subcharaPosy;			//使用するサブキャラ画像の開始点
	int subcharaWidth, subcharaHeight;		//使用するサブキャラ画像の幅、高さ
	int subcharaX, subcharaY;			//使用するサブキャラ画像の座標

	if (shopType == 0){		//さんきち
		if (!eventOn[scenarioNum] && HomeTalkBossNum[eventSpeechNum] >= 0){
			subcharaPosx = 0;subcharaPosy = 0;
			subcharaWidth = 17;subcharaHeight = 24;
			subcharaX = 24;subcharaY = 9;
		}else if (sankichileaveOn){
			subcharaPosx = 0;subcharaPosy = 0;
			subcharaWidth = 0;subcharaHeight = 0;
			subcharaX = 0;subcharaY = 0;
		}else{
			if (subcharaMove == 0){		//通常
				subcharaPosx = 40;subcharaPosy = 0;
				subcharaWidth = 20;subcharaHeight = 28;
				subcharaX = 22;subcharaY = 8;
			}else if (subcharaMove == 1){	//おじぎ
				if (subcharaCount > 48){
					subcharaPosx = 40;subcharaPosy = 0;
					subcharaWidth = 20;subcharaHeight = 28;
					subcharaX = 22;subcharaY = 8;
				}else if (subcharaCount > 0){
					subcharaPosx = 60;subcharaPosy = 0;
					subcharaWidth = 20;subcharaHeight = 28;
					subcharaX = 22;subcharaY = 8;
				}else{
					subcharaPosx = 40;subcharaPosy = 0;
					subcharaWidth = 20;subcharaHeight = 28;
					subcharaX = 22;subcharaY = 8;
				}
			}
		}
	}else if ((shopType >= 1 && shopType <= 6) || shopType == 8){		//おみつ立ち
		if (subcharaMove == 0){		//通常
			subcharaPosx = 0;subcharaPosy = 68;
			subcharaWidth = 16;subcharaHeight = 36;
			subcharaX = 24;subcharaY = 13;
		}else if (subcharaMove == 1){	//おじぎ
			if (subcharaCount > 56){
				subcharaPosx = 0;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 52){
				subcharaPosx = 16;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 48){
				subcharaPosx = 32;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 44){
				subcharaPosx = 48;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 12){
				subcharaPosx = 64;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 8){
				subcharaPosx = 48;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 4){
				subcharaPosx = 32;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 0){
				subcharaPosx = 16;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else{
				subcharaPosx = 0;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}
		}else if (subcharaMove == 2){	//会話
			if (subcharaCount > 82){
				subcharaPosx = 0;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 76){
				subcharaPosx = 80;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 70){
				subcharaPosx = 0;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 64){
				subcharaPosx = 80;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 58){
				subcharaPosx = 0;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 52){
				subcharaPosx = 80;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 46){
				subcharaPosx = 0;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 40){
				subcharaPosx = 80;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 34){
				subcharaPosx = 0;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 28){
				subcharaPosx = 80;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 12){
				subcharaPosx = 0;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 8){
				subcharaPosx = 16;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 4){
				subcharaPosx = 32;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else if (subcharaCount > 0){
				subcharaPosx = 16;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}else{
				subcharaPosx = 0;subcharaPosy = 68;
				subcharaWidth = 16;subcharaHeight = 36;
				subcharaX = 24;subcharaY = 13;
			}
		}
	}else if (shopType == 7){		//おみつ座り
		if (subcharaMove == 0){		//通常
			subcharaPosx = 0;subcharaPosy = 36;
			subcharaWidth = 16;subcharaHeight = 32;
			subcharaX = 24;subcharaY = 1;
		}else if (subcharaMove == 1){	//おじぎ
			if (subcharaCount > 56){
				subcharaPosx = 0;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 52){
				subcharaPosx = 16;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 48){
				subcharaPosx = 32;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 44){
				subcharaPosx = 48;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 12){
				subcharaPosx = 64;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 8){
				subcharaPosx = 48;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 4){
				subcharaPosx = 32;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 0){
				subcharaPosx = 16;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else{
				subcharaPosx = 0;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}
		}else if (subcharaMove == 2){	//会話
			if (subcharaCount > 82){
				subcharaPosx = 0;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 76){
				subcharaPosx = 80;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 70){
				subcharaPosx = 0;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 64){
				subcharaPosx = 80;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 58){
				subcharaPosx = 0;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 52){
				subcharaPosx = 80;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 46){
				subcharaPosx = 0;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 40){
				subcharaPosx = 80;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 34){
				subcharaPosx = 0;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 28){
				subcharaPosx = 80;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 12){
				subcharaPosx = 0;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 8){
				subcharaPosx = 16;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 4){
				subcharaPosx = 32;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else if (subcharaCount > 0){
				subcharaPosx = 16;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}else{
				subcharaPosx = 0;subcharaPosy = 36;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}
		}
	}else if (shopType == 9){		//おもん
		if (subcharaMove == 0){		//通常
			if (subcharaCount > 114){
				subcharaPosx = 38;subcharaPosy = 104;
				subcharaWidth = 19;subcharaHeight = 32;
				subcharaX = 21;subcharaY = 1;
			}else if (subcharaCount > 112){
				subcharaPosx = 57;subcharaPosy = 104;
				subcharaWidth = 19;subcharaHeight = 32;
				subcharaX = 21;subcharaY = 1;
			}else{
				subcharaPosx = 0;subcharaPosy = 104;
				subcharaWidth = 19;subcharaHeight = 32;
				subcharaX = 21;subcharaY = 1;
			}
			if (subcharaCount <= 0) subcharaCount = 116;
		}else if (subcharaMove == 1){	//会話
			if (subcharaCount > 16){
				if (subcharaCount % 8 > 0 && subcharaCount % 8 <= 4){
					subcharaPosx = 19;subcharaPosy = 104;
					subcharaWidth = 19;subcharaHeight = 32;
					subcharaX = 21;subcharaY = 1;
				}else{
					subcharaPosx = 0;subcharaPosy = 104;
					subcharaWidth = 19;subcharaHeight = 32;
					subcharaX = 21;subcharaY = 1;
				}
			}else{
				subcharaPosx = 0;subcharaPosy = 104;
				subcharaWidth = 19;subcharaHeight = 32;
				subcharaX = 21;subcharaY = 1;
			}
			if (subcharaCount <= 0){
				subcharaMove = 0;
				subcharaCount = 116;
			}
		}else if (subcharaMove == 2){		//丁半開始
			if (subcharaCount > 56){
				subcharaPosx = 0;subcharaPosy = 104;
				subcharaWidth = 19;subcharaHeight = 32;
				subcharaX = 21;subcharaY = 1;
			}else if (subcharaCount > 54){
				subcharaPosx = 38;subcharaPosy = 104;
				subcharaWidth = 19;subcharaHeight = 32;
				subcharaX = 21;subcharaY = 1;
			}else if (subcharaCount > 52){
				subcharaPosx = 57;subcharaPosy = 104;
				subcharaWidth = 19;subcharaHeight = 32;
				subcharaX = 21;subcharaY = 1;
			}else if (subcharaCount > 48){
				subcharaPosx = 0;subcharaPosy = 136;
				subcharaWidth = 32;subcharaHeight = 32;
				subcharaX = 16;subcharaY = 1;
			}else if (subcharaCount > 44){
				subcharaPosx = 32;subcharaPosy = 136;
				subcharaWidth = 32;subcharaHeight = 32;
				subcharaX = 16;subcharaY = 1;
			}else if (subcharaCount > 40){
				subcharaPosx = 0;subcharaPosy = 136;
				subcharaWidth = 32;subcharaHeight = 32;
				subcharaX = 16;subcharaY = 1;
			}else if (subcharaCount > 38){
				subcharaPosx = 32;subcharaPosy = 136;
				subcharaWidth = 32;subcharaHeight = 32;
				subcharaX = 16;subcharaY = 1;
			}else if (subcharaCount > 34){
				subcharaPosx = 0;subcharaPosy = 136;
				subcharaWidth = 32;subcharaHeight = 32;
				subcharaX = 16;subcharaY = 1;
			}else if (subcharaCount > 26){
				subcharaPosx = 32;subcharaPosy = 136;
				subcharaWidth = 32;subcharaHeight = 32;
				subcharaX = 16;subcharaY = 1;
			}else if (subcharaCount > 6){
				subcharaPosx = 0;subcharaPosy = 136;
				subcharaWidth = 32;subcharaHeight = 32;
				subcharaX = 16;subcharaY = 1;
			}else if (subcharaCount > 2){
				subcharaPosx = 0;subcharaPosy = 104;
				subcharaWidth = 19;subcharaHeight = 32;
				subcharaX = 21;subcharaY = 1;
			}else if (subcharaCount == 2){
				subcharaPosx = 64;subcharaPosy = 136;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
				sound[46]->play(false);
			}else{
				subcharaPosx = 64;subcharaPosy = 136;
				subcharaWidth = 16;subcharaHeight = 32;
				subcharaX = 24;subcharaY = 1;
			}
		}else if (subcharaMove == 3){		//おいちょかぶ
			if (subcharaCount > 114){
				subcharaPosx = 42;subcharaPosy = 168;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else if (subcharaCount > 112){
				subcharaPosx = 63;subcharaPosy = 168;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else{
				subcharaPosx = 0;subcharaPosy = 168;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}
			if (subcharaCount <= 0) subcharaCount = 116;
		}else if (subcharaMove == 4){		//おいちょかぶ配布
			if (subcharaCount > 72){
				subcharaPosx = 0;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else if (subcharaCount > 68){
				subcharaPosx = 21;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else if (subcharaCount == 68){
				subcharaPosx = 42;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
				sound[46]->play(false);
			}else if (subcharaCount > 60){
				subcharaPosx = 42;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else if (subcharaCount > 52){
				subcharaPosx = 0;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else if (subcharaCount > 48){
				subcharaPosx = 21;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else if (subcharaCount == 48){
				subcharaPosx = 42;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
				sound[46]->play(false);
			}else if (subcharaCount > 40){
				subcharaPosx = 42;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else if (subcharaCount > 32){
				subcharaPosx = 0;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else if (subcharaCount > 28){
				subcharaPosx = 21;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else if (subcharaCount == 28){
				subcharaPosx = 42;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
				sound[46]->play(false);
			}else if (subcharaCount > 20){
				subcharaPosx = 42;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else if (subcharaCount > 12){
				subcharaPosx = 0;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else if (subcharaCount > 8){
				subcharaPosx = 21;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else if (subcharaCount == 8){
				subcharaPosx = 42;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
				sound[46]->play(false);
			}else if (subcharaCount > 0){
				subcharaPosx = 42;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else{
				subcharaPosx = 0;subcharaPosy = 168;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}
			int num;
			if (subcharaCount > 68) num = 0;
			else if (subcharaCount > 48) num = 1;
			else if (subcharaCount > 28) num = 2;
			else if (subcharaCount > 8) num = 3;
			else num = 4;
			for (int i = 0;i < num;i++){
				BitBlt(hdcSurface, 140 + 5 * i * 2, 210, 3 * 2, 5 * 2, hdcSubcharaMask, 63 * 2, 200 * 2, SRCPAINT);
				BitBlt(hdcSurface, 140 + 5 * i * 2, 210, 3 * 2, 5 * 2, hdcSubchara, 63 * 2, 200 * 2, SRCAND);
			}
			if (subcharaCount <= 0){
				subcharaMove = 5;
				subcharaCount = 116;
			}
		}else if (subcharaMove == 5){		//おいちょかぶ配布済み
			if (subcharaCount > 114){
				subcharaPosx = 42;subcharaPosy = 168;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else if (subcharaCount > 112){
				subcharaPosx = 63;subcharaPosy = 168;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else{
				subcharaPosx = 0;subcharaPosy = 168;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}
			if (subcharaCount <= 0) subcharaCount = 116;
			for (int i = 0;i < 4;i++){
				BitBlt(hdcSurface, 140 + 5 * i * 2, 210, 3 * 2, 5 * 2, hdcSubcharaMask, 63 * 2, 200 * 2, SRCPAINT);
				BitBlt(hdcSurface, 140 + 5 * i * 2, 210, 3 * 2, 5 * 2, hdcSubchara, 63 * 2, 200 * 2, SRCAND);
			}
		}else if (subcharaMove == 6){		//おいちょかぶ１枚配布
			if (subcharaCount > 12){
				subcharaPosx = 0;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else if (subcharaCount > 8){
				subcharaPosx = 21;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else if (subcharaCount == 8){
				subcharaPosx = 42;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
				sound[46]->play(false);
			}else if (subcharaCount > 0){
				subcharaPosx = 42;subcharaPosy = 200;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}else{
				subcharaPosx = 0;subcharaPosy = 168;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}
			for (int i = 0;i < 4;i++){
				BitBlt(hdcSurface, 140 + 5 * i * 2, 210, 3 * 2, 5 * 2, hdcSubcharaMask, 63 * 2, 200 * 2, SRCPAINT);
				BitBlt(hdcSurface, 140 + 5 * i * 2, 210, 3 * 2, 5 * 2, hdcSubchara, 63 * 2, 200 * 2, SRCAND);
			}
			if (subcharaCount <= 0){
				subcharaMove = 5;
				subcharaCount = 116;
			}
		}else if (subcharaMove == 7){	//おいちょかぶ会話
			if (subcharaCount > 16){
				if (subcharaCount % 8 > 0 && subcharaCount % 8 <= 4){
					subcharaPosx = 21;subcharaPosy = 168;
					subcharaWidth = 21;subcharaHeight = 32;
					subcharaX = 19;subcharaY = 1;
				}else{
					subcharaPosx = 0;subcharaPosy = 168;
					subcharaWidth = 21;subcharaHeight = 32;
					subcharaX = 19;subcharaY = 1;
				}
			}else{
				subcharaPosx = 0;subcharaPosy = 168;
				subcharaWidth = 21;subcharaHeight = 32;
				subcharaX = 19;subcharaY = 1;
			}
			if (subcharaCount <= 0){
				subcharaMove = 3;
				subcharaCount = 116;
			}
		}
	}else if (shopType == 10){		//らおちぇん
		subcharaPosx = 0;subcharaPosy = 232;
		subcharaWidth = 24;subcharaHeight = 31;
		subcharaX = 20;subcharaY = 3;
	}else if (shopType == 11){		//ゆずね
		if (subcharaMove == 0){		//通常
			if (subcharaCount > 114){
				subcharaPosx = 0;subcharaPosy = 269;
				subcharaWidth = 39;subcharaHeight = 37;
				subcharaX = 17;subcharaY = 1;
			}else if (subcharaCount > 112){
				subcharaPosx = 39;subcharaPosy = 269;
				subcharaWidth = 39;subcharaHeight = 37;
				subcharaX = 17;subcharaY = 1;
			}else{
				subcharaPosx = 24;subcharaPosy = 232;
				subcharaWidth = 39;subcharaHeight = 37;
				subcharaX = 17;subcharaY = 1;
			}
			if (subcharaCount <= 0) subcharaCount = 116;
		}else if (subcharaMove == 1){	//会話
			if (subcharaCount > 16){
				if (subcharaCount % 8 > 0 && subcharaCount % 8 <= 4){
					subcharaPosx = 63;subcharaPosy = 232;
					subcharaWidth = 39;subcharaHeight = 37;
					subcharaX = 17;subcharaY = 1;
				}else{
					subcharaPosx = 24;subcharaPosy = 232;
					subcharaWidth = 39;subcharaHeight = 37;
					subcharaX = 17;subcharaY = 1;
				}
			}else{
				subcharaPosx = 24;subcharaPosy = 232;
				subcharaWidth = 39;subcharaHeight = 37;
				subcharaX = 17;subcharaY = 1;
			}
			if (subcharaCount <= 0){
				subcharaMove = 0;
				subcharaCount = 116;
			}
		}
	}
	if (!eventOn[scenarioNum] && HomeTalkBossNum[eventSpeechNum] >= 0){
		int chaNum = HomeTalkBossNum[eventSpeechNum];
		//主役キャラと一致した場合
		for (int k = 0;k < leadingCharaNum.size();k++){
			if (chaNum == leadingCharaNum[k]){
				if (k == 0) chaNum = 0;
				else if (k == 1) chaNum = 2;
				else if (k == 2) chaNum = 4;
				else if (k == 3) chaNum = 5;
			}
		}
		GetDIBColorTable(hdcBody, 0, 256, rgb);
		rgb[clothesPalette].rgbRed = ShopClothesColor[0];
		rgb[clothesPalette].rgbGreen = ShopClothesColor[1];
		rgb[clothesPalette].rgbBlue = ShopClothesColor[2];
		rgb[skinPalette].rgbRed = ShopSkinColor[0];
		rgb[skinPalette].rgbGreen = ShopSkinColor[1];
		rgb[skinPalette].rgbBlue = ShopSkinColor[2];
		rgb[linePalette].rgbRed = ShopLineColor[0];
		rgb[linePalette].rgbGreen = ShopLineColor[1];
		rgb[linePalette].rgbBlue = ShopLineColor[2];
		rgb[eyePalette].rgbRed = ShopEyeColor[0];
		rgb[eyePalette].rgbGreen = ShopEyeColor[1];
		rgb[eyePalette].rgbBlue = ShopEyeColor[2];
		SetDIBColorTable(hdcBody, 0, 256, rgb);
		GetDIBColorTable(fcBoss->hdcColoredFace, 0, 256, rgb);
		rgb[clothesPalette].rgbRed = ShopClothesColor[0];
		rgb[clothesPalette].rgbGreen = ShopClothesColor[1];
		rgb[clothesPalette].rgbBlue = ShopClothesColor[2];
		rgb[skinPalette].rgbRed = ShopSkinColor[0];
		rgb[skinPalette].rgbGreen = ShopSkinColor[1];
		rgb[skinPalette].rgbBlue = ShopSkinColor[2];
		rgb[linePalette].rgbRed = ShopLineColor[0];
		rgb[linePalette].rgbGreen = ShopLineColor[1];
		rgb[linePalette].rgbBlue = ShopLineColor[2];
		rgb[eyePalette].rgbRed = ShopEyeColor[0];
		rgb[eyePalette].rgbGreen = ShopEyeColor[1];
		rgb[eyePalette].rgbBlue = ShopEyeColor[2];
		SetDIBColorTable(fcBoss->hdcColoredFace, 0, 256, rgb);
		BitBlt(hdcSurface, 96 + subcharaX * 2, 144 + subcharaY * 2 - 8 * 2, 16 * 2, 8 * 2, hdcFaceMask, 0 * 2, CharaData[chaNum][0] * 8 * 2, SRCPAINT);
		BitBlt(hdcSurface, 96 + subcharaX * 2, 144 + subcharaY * 2 - 8 * 2, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0 * 2, CharaData[chaNum][0] * 8 * 2, SRCAND);
		BitBlt(hdcSurface, 96 + subcharaX * 2, 144 + subcharaY * 2, subcharaWidth * 2, subcharaHeight * 2, hdcBodyMask, subcharaPosx * 2, subcharaPosy * 2, SRCPAINT);
		BitBlt(hdcSurface, 96 + subcharaX * 2, 144 + subcharaY * 2, subcharaWidth * 2, subcharaHeight * 2, hdcBody, subcharaPosx * 2, subcharaPosy * 2, SRCAND);
	}else{
		BitBlt(hdcSurface, 96 + subcharaX * 2, 144 + subcharaY * 2, subcharaWidth * 2, subcharaHeight * 2, hdcSubcharaMask, subcharaPosx * 2, subcharaPosy * 2, SRCPAINT);
		BitBlt(hdcSurface, 96 + subcharaX * 2, 144 + subcharaY * 2, subcharaWidth * 2, subcharaHeight * 2, hdcSubchara, subcharaPosx * 2, subcharaPosy * 2, SRCAND);
	}
	
	//メインキャラ描画
	int maincharaPosx, maincharaPosy;			//使用するメインキャラ画像の開始点
	int maincharaWidth, maincharaHeight;		//使用するメインキャラ画像の幅、高さ
	int maincharaX, maincharaY;			//使用するメインキャラ画像の座標

	if (!mainCharaMove.empty()){
	for (int j = 1;j <= playerNum + COMNum;j++){
		if (shopType == 0){
			maincharaPosx = 0;maincharaPosy = 448;
			maincharaWidth = 23;maincharaHeight = 32;
			maincharaX = 4;maincharaY = 45;
		}else if ((shopType >= 1 && shopType <= 6) || shopType >= 8){
			if (mainCharaMove[j - 1] == 0){		//通常
				maincharaPosx = 0;maincharaPosy = 448;
				maincharaWidth = 23;maincharaHeight = 32;
				maincharaX = 4;maincharaY = 45;
			}else if (mainCharaMove[j - 1] == 1){	//指差し
				if (mainCharaCount[j - 1] > 32){
					maincharaPosx = 23;maincharaPosy = 448;
					maincharaWidth = 25;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 24){
					maincharaPosx = 48;maincharaPosy = 448;
					maincharaWidth = 25;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 16){
					maincharaPosx = 23;maincharaPosy = 448;
					maincharaWidth = 25;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 0){
					maincharaPosx = 48;maincharaPosy = 448;
					maincharaWidth = 25;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else{
					maincharaPosx = 0;maincharaPosy = 448;
					maincharaWidth = 23;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}
			}else if (mainCharaMove[j - 1] == 2){	//首振り
				if (mainCharaCount[j - 1] > 28){
					maincharaPosx = 0;maincharaPosy = 448;
					maincharaWidth = 23;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 22){
					maincharaPosx = 0;maincharaPosy = 480;
					maincharaWidth = 23;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 6){
					maincharaPosx = 0;maincharaPosy = 448;
					maincharaWidth = 23;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 0){
					maincharaPosx = 0;maincharaPosy = 480;
					maincharaWidth = 23;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else{
					maincharaPosx = 0;maincharaPosy = 448;
					maincharaWidth = 23;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}
			}else if (mainCharaMove[j - 1] == 3){	//うなずき
				if (mainCharaCount[j - 1] > 16){
					maincharaPosx = 73;maincharaPosy = 481;
					maincharaWidth = 23;maincharaHeight = 31;
					maincharaX = 4;maincharaY = 46;
				}else if (mainCharaCount[j - 1] > 12){
					maincharaPosx = 50;maincharaPosy = 480;
					maincharaWidth = 23;maincharaHeight = 30;
					maincharaX = 4;maincharaY = 47;
				}else if (mainCharaCount[j - 1] > 8){
					maincharaPosx = 73;maincharaPosy = 453;
					maincharaWidth = 23;maincharaHeight = 28;
					maincharaX = 4;maincharaY = 49;
				}else if (mainCharaCount[j - 1] > 4){
					maincharaPosx = 50;maincharaPosy = 480;
					maincharaWidth = 23;maincharaHeight = 30;
					maincharaX = 4;maincharaY = 47;
				}else if (mainCharaCount[j - 1] > 0){
					maincharaPosx = 73;maincharaPosy = 481;
					maincharaWidth = 23;maincharaHeight = 31;
					maincharaX = 4;maincharaY = 46;
				}else{
					maincharaPosx = 0;maincharaPosy = 448;
					maincharaWidth = 23;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}
			}else if (mainCharaMove[j - 1] == 4){	//食事
				if (mainCharaCount[j - 1] > 45){
					maincharaPosx = 96;maincharaPosy = 480;
					maincharaWidth = 24;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 40){
					maincharaPosx = 23;maincharaPosy = 480;
					maincharaWidth = 27;maincharaHeight = 32;
					maincharaX = 2;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 35){
					maincharaPosx = 96;maincharaPosy = 480;
					maincharaWidth = 24;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 30){
					maincharaPosx = 23;maincharaPosy = 480;
					maincharaWidth = 27;maincharaHeight = 32;
					maincharaX = 2;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 25){
					maincharaPosx = 96;maincharaPosy = 480;
					maincharaWidth = 24;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 20){
					maincharaPosx = 23;maincharaPosy = 480;
					maincharaWidth = 27;maincharaHeight = 32;
					maincharaX = 2;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 15){
					maincharaPosx = 96;maincharaPosy = 480;
					maincharaWidth = 24;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 10){
					maincharaPosx = 23;maincharaPosy = 480;
					maincharaWidth = 27;maincharaHeight = 32;
					maincharaX = 2;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 5){
					maincharaPosx = 96;maincharaPosy = 480;
					maincharaWidth = 24;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 0){
					maincharaPosx = 23;maincharaPosy = 480;
					maincharaWidth = 27;maincharaHeight = 32;
					maincharaX = 2;maincharaY = 45;
				}else{
					maincharaPosx = 0;maincharaPosy = 448;
					maincharaWidth = 23;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}
			}else if (mainCharaMove[j - 1] == 5){	//受け取り
				if (mainCharaCount[j - 1] > 65){
					maincharaPosx = 0;maincharaPosy = 448;
					maincharaWidth = 23;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 60){
					maincharaPosx = 24;maincharaPosy = 512;
					maincharaWidth = 24;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 40;
				}else if (mainCharaCount[j - 1] > 37){
					maincharaPosx = 0;maincharaPosy = 512;
					maincharaWidth = 24;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 35;
				}else if (mainCharaCount[j - 1] > 32){
					maincharaPosx = 24;maincharaPosy = 512;
					maincharaWidth = 24;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 40;
				}else if (mainCharaCount[j - 1] > 0){
					maincharaPosx = 96;maincharaPosy = 480;
					maincharaWidth = 24;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else{
					maincharaPosx = 0;maincharaPosy = 448;
					maincharaWidth = 23;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}
			}
		}else if (shopType == 7){		//宿屋
			maincharaPosx = 0;maincharaPosy = 448;
			maincharaWidth = 23;maincharaHeight = 32;
			maincharaX = 4;maincharaY = 45;
		}else if (shopType == 9){
			if (mainCharaMove[j - 1] == 0){		//通常
				maincharaPosx = 0;maincharaPosy = 448;
				maincharaWidth = 23;maincharaHeight = 32;
				maincharaX = 4;maincharaY = 45;
			}else if (mainCharaMove[j - 1] == 1){	//指差し
				if (mainCharaCount[j - 1] > 32){
					maincharaPosx = 23;maincharaPosy = 448;
					maincharaWidth = 25;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 24){
					maincharaPosx = 48;maincharaPosy = 448;
					maincharaWidth = 25;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 16){
					maincharaPosx = 23;maincharaPosy = 448;
					maincharaWidth = 25;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else if (mainCharaCount[j - 1] > 0){
					maincharaPosx = 48;maincharaPosy = 448;
					maincharaWidth = 25;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else{
					maincharaPosx = 0;maincharaPosy = 448;
					maincharaWidth = 23;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}
			}else if (mainCharaMove[j - 1] == 2){	//うなずき
				if (mainCharaCount[j - 1] > 16){
					maincharaPosx = 73;maincharaPosy = 481;
					maincharaWidth = 23;maincharaHeight = 31;
					maincharaX = 4;maincharaY = 46;
				}else if (mainCharaCount[j - 1] > 12){
					maincharaPosx = 50;maincharaPosy = 480;
					maincharaWidth = 23;maincharaHeight = 30;
					maincharaX = 4;maincharaY = 47;
				}else if (mainCharaCount[j - 1] > 8){
					maincharaPosx = 73;maincharaPosy = 453;
					maincharaWidth = 23;maincharaHeight = 28;
					maincharaX = 4;maincharaY = 49;
				}else if (mainCharaCount[j - 1] > 4){
					maincharaPosx = 50;maincharaPosy = 480;
					maincharaWidth = 23;maincharaHeight = 30;
					maincharaX = 4;maincharaY = 47;
				}else if (mainCharaCount[j - 1] > 0){
					maincharaPosx = 73;maincharaPosy = 481;
					maincharaWidth = 23;maincharaHeight = 31;
					maincharaX = 4;maincharaY = 46;
				}else{
					maincharaPosx = 0;maincharaPosy = 448;
					maincharaWidth = 23;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}
			}
		}
		if (j == 1){
		}else if (j == 2){
			maincharaX += 32;
		}else if (j == 3){
			maincharaY += 20;
		}else if (j == 4){
			maincharaX += 32;maincharaY += 20;
		}
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->party == j){
				chara[i]->PaletteChange();
				BitBlt(hdcSurface, 96 + maincharaX * 2, 144 + maincharaY * 2, maincharaWidth * 2, maincharaHeight * 2, chara[i]->hdcBodyMask, maincharaPosx * 2, maincharaPosy * 2, SRCPAINT);
				BitBlt(hdcSurface, 96 + maincharaX * 2, 144 + maincharaY * 2, maincharaWidth * 2, maincharaHeight * 2, chara[i]->hdcColoredBody, maincharaPosx * 2, maincharaPosy * 2, SRCAND);
			}
		}
	}
	}
	
	
	for (int i = 0;i < spchas.size();i++){
		if (spchas[i]){
			spchas[i]->ShortSpeakDraw(hdcSurface, speakSpeed, i, menuX);
			if (speakCount[i] == 0){
				delete spchas[i];
				spchas[i] = NULL;
			}
		}
	}
	vector<SpeakChara*>::iterator it2 = spchal.begin();
	int i = 0;
	while (it2 != spchal.end())  // 末尾要素まで
	{
		spchal[i]->LongSpeakDraw(hdcSurface, speakSpeed, 0);
		if (speakCount[0] == 0){
			delete spchal[i];
			spchal.erase(it2);
		}else{
			++it2;                 // イテレータを１つ進める
			++i;
		}
	}
	it2 = spchaq.begin();
	i = 0;
	speechFinishOn = false;
	while (it2 != spchaq.end())  // 末尾要素まで
	{
		speechFinishOn = spchaq[i]->LongSpeakDraw(hdcSurface, speakSpeed, 0);
		++it2;                 // イテレータを１つ進める
		++i;
	}
	
	if (subcharaCount > 0) subcharaCount--;
	for (int i = 0;i < mainCharaCount.size();i++){
		if (mainCharaCount[i] > 0) mainCharaCount[i]--;
	}
	if (eventFinishOn){
		eventOn[scenarioNum] = true;
		for (int j = 0;j < OutputYesSwitch[scenarioNum].size();j++){
			if (OutputYesSwitch[scenarioNum][j] >= eventSwitch.size()){
				for (int h = eventSwitch.size();h <= OutputYesSwitch[scenarioNum][j];h++){
					eventSwitch.push_back(false);
				}
			}
			eventSwitch[OutputYesSwitch[scenarioNum][j]] = true;
		}
/*		if (HomeTalkBossNum[eventSpeechNum] >= 0){
			delete bdBoss.back();
			bdBoss.pop_back();
		}
*/		scenarioNum = 0;
		eventSpeechNum = 0;
		SpeechEnd = 0;
	}
	//ストーリーイベント処理
	for (int i = 0;i < InputSwitch.size();i++){
		if (i < InputSwitch.size() - ExtraEndNum.size() || (endingExperience && difficultyEndMax >= ExtraEndNum[i - InputSwitch.size() + ExtraEndNum.size()])){
		if (!eventOn[i]){
			bool switchOn = true;
			for (int j = 0;j < InputSwitch[i].size();j++){
				if (InputSwitch[i][j] >= eventSwitch.size()){
					for (int h = eventSwitch.size();h <= InputSwitch[i][j];h++){
						eventSwitch.push_back(false);
					}
				}
				if (!eventSwitch[InputSwitch[i][j]]) switchOn = false;
			}
			if (switchOn){
				//一家出現
				if (EventType[i] == 0){
					int fmEventNum = EventNum[i];
					int chaNum = BossNum[fmEventNum][0];
					//主役キャラと一致した場合
					for (int k = 0;k < leadingCharaNum.size();k++){
						if (chaNum == leadingCharaNum[k]){
							if (k == 0) chaNum = 0;
							else if (k == 1) chaNum = 2;
							else if (k == 2) chaNum = 4;
							else if (k == 3) chaNum = 5;
						}
					}
					if (FamilyEvent[fmEventNum][0] >= 0){
						fm.push_back(new Family(
							fmEventNum,
							BossNum[fmEventNum],
							BattleNum[fmEventNum],
							CharaData[chaNum][5],
							FamilyEvent[fmEventNum][0],
							FamilyData[FamilyEvent[fmEventNum][0]],
							FamilyDataName[FamilyEvent[fmEventNum][0]],
							FollowerDataName[FamilyEvent[fmEventNum][0]],
							FamilyEvent[fmEventNum][1],	//移動タイプ
							FirstMeetSpeech[fmEventNum],	//初対面セリフ格納
							AfterMeetSpeech[fmEventNum],	//２回目以降セリフ格納
							WinSpeech[fmEventNum],			//勝利時セリフ格納
							LoseSpeech[fmEventNum],		//敗北時セリフ格納
							SelectSpeech[fmEventNum],		//選択セリフ格納
							ConfirmSpeech[fmEventNum],		//選択確認セリフ格納
							ConfirmOnSpeech[fmEventNum],	//選択確認セリフ条件格納
							SelectOnceSpeech[fmEventNum],		//再選択セリフ格納
							YesSpeech[fmEventNum],			//承諾セリフ格納
							NoSpeech[fmEventNum],			//拒否セリフ格納
							ststcha[stg->colorType],		//文字
							spc[1],			//台詞データ
							CharaData[chaNum][11],		//ＢＧＭ番号
							i
						));
					}else{
						vector<byte> FamilyData;	//一家データ格納
						string FamilyDataName;		//一家の名前データ
						vector<string> FollowerDataName;	//雑魚の名前データ格納
						fm.push_back(new Family(
							fmEventNum,
							BossNum[fmEventNum],
							BattleNum[fmEventNum],
							CharaData[chaNum][5],
							FamilyEvent[fmEventNum][0],
							FamilyData,
							FamilyDataName,
							FollowerDataName,
							FamilyEvent[fmEventNum][1],	//移動タイプ
							FirstMeetSpeech[fmEventNum],	//初対面セリフ格納
							AfterMeetSpeech[fmEventNum],	//２回目以降セリフ格納
							WinSpeech[fmEventNum],			//勝利時セリフ格納
							LoseSpeech[fmEventNum],		//敗北時セリフ格納
							SelectSpeech[fmEventNum],		//選択セリフ格納
							ConfirmSpeech[fmEventNum],		//選択確認セリフ格納
							ConfirmOnSpeech[fmEventNum],	//選択確認セリフ条件格納
							SelectOnceSpeech[fmEventNum],		//再選択セリフ格納
							YesSpeech[fmEventNum],			//承諾セリフ格納
							NoSpeech[fmEventNum],			//拒否セリフ格納
							ststcha[stg->colorType],		//文字
							spc[1],			//台詞データ
							CharaData[chaNum][11],		//ＢＧＭ番号
							i
						));
					}
					//一家初期配置
					bool duplication;
					do {
						duplication = false;
						fm.back()->countryNum = (int)(rand() * countryFileNum.size() / (1.0 + RAND_MAX));
						fm.back()->areaNum = (int)(rand() * countryFileNum[fm.back()->countryNum] / (1.0 + RAND_MAX));
						for (int j = 0;j < fm.size();j++){
							if (j != fm.size() - 1){
								if (fm.back()->countryNum == fm[j]->countryNum && fm.back()->areaNum == fm[j]->areaNum) duplication = true;
							}
						}
						if (fm.back()->countryNum == countryNum && fm.back()->areaNum == areaNum) duplication = true;
					}while (duplication);
					eventOn[i] = true;
				//仲間増加
				}else if (EventType[i] == 1){
					for (int j = 0;j < PartyBossNum[EventNum[i]].size();j++){
						int chaNum = PartyBossNum[EventNum[i]][j];
						//主役キャラと一致した場合
						for (int k = 0;k < leadingCharaNum.size();k++){
							if (chaNum == leadingCharaNum[k]){
								if (k == 0) chaNum = 0;
								else if (k == 1) chaNum = 2;
								else if (k == 2) chaNum = 4;
								else if (k == 3) chaNum = 5;
							}
						}
						int chaNumBase = PartyBossNum[EventNum[i]][j];
/*						bdParty.push_back(new BodyGraphic(hdcSurface,
							RGB(ClothesColor[CharaData[chaNum][7]][0], ClothesColor[CharaData[chaNum][7]][1], ClothesColor[CharaData[chaNum][7]][2]),
							RGB(SkinColor[CharaData[chaNum][8]][0], SkinColor[CharaData[chaNum][8]][1], SkinColor[CharaData[chaNum][8]][2]),
							RGB(LineColor[CharaData[chaNum][9]][0], LineColor[CharaData[chaNum][9]][1], LineColor[CharaData[chaNum][9]][2]),
							RGB(EyeColor[CharaData[chaNum][10]][0], EyeColor[CharaData[chaNum][10]][1], EyeColor[CharaData[chaNum][10]][2]),
							hdcBody, bodybmp)
						);
						BitBlt(bdParty.back()->hdcColoredBody, 0, 0, bdParty.back()->bodybmp.bmWidth, bdParty.back()->bodybmp.bmHeight, hdcBodyMask, 0, 0, MERGEPAINT);
*/						partyChara.push_back(new Human(
							hdcSurface,
							fcBoss->hdcColoredFace,
							hdcFaceMask,
							fcFollower->hdcColoredFace,
							hdcFollowerFaceMask,
//							bdParty.back()->hdcColoredBody,
							hdcBody,
							hdcBodyMask,
							fcBoss->facebmp,
							fcFollower->facebmp,
							bodybmp,
							fclt1Boss->hdcColoredFace,
							hdcFaceLeftturn1Mask,
							fclt1Boss->facebmp,
							fclt2Boss->hdcColoredFace,
							hdcFaceLeftturn2Mask,
							fclt2Boss->facebmp,
							fclt3Boss->hdcColoredFace,
							hdcFaceLeftturn3Mask,
							fclt3Boss->facebmp,
							fclt1Follower->hdcColoredFace,
							hdcFollowerFaceLeftturn1Mask,
							fclt1Follower->facebmp,
							fclt2Follower->hdcColoredFace,
							hdcFollowerFaceLeftturn2Mask,
							fclt2Follower->facebmp,
							fclt3Follower->hdcColoredFace,
							hdcFollowerFaceLeftturn3Mask,
							fclt3Follower->facebmp,
							CharaDataName[chaNum],		//キャラの名前
							NULL,		//入力値クラス
							0,  			//プレイヤーの識別
							0,  			//味方の識別
							CharaData[chaNum][4],  			//ＣＰＵ思考の識別
							CharaData[chaNum][0],	 			//顔の識別
							true,			//顔タイプ判定
							chaNum,	 			//キャラ番号
							true,			//ボス判定
							CharaData[chaNum][6],  			//所持金
							charX[0],					//キャラのx座標
							charY[0],					//キャラのy座標
							0.0,					//キャラのz座標
							topographyZ,		//地形情報
							1,				//キャラの向き 0:左、1:右
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 0),			//キャラのパンチ力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 1),			//キャラのキック力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 2),			//キャラの武器力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 3),			//キャラの投げ
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 4),			//キャラの素早さ
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 5),			//キャラのばね
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 6),			//キャラの防御力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 7),			//キャラの打たれ強さ
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力上限
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力
							cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力上限
							SpecialData[chaNum],		//使える必殺技
							ClothesColor[CharaData[chaNum][7]],
							SkinColor[CharaData[chaNum][8]],
							LineColor[CharaData[chaNum][9]],
							EyeColor[CharaData[chaNum][10]],
							0			//バーの位置
						));
						partyComa.push_back(new COMAction(
							partyChara.back(),
							stg,			//地形
							ststcha[stg->colorType],		//文字
							spc[1],			//台詞データ
							COMDataName[partyChara.back()->status->COMdata],		//思考情報
							COMData[partyChara.back()->status->COMdata]		//思考情報
						));
					}
					for (int j = 144;j < partyChara.back()->status->special.size();j++){
						partyChara.back()->status->special[j] = 0;
						partyChara.back()->status->specialdefault[j] = 0;
					}
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
					eventOn[i] = true;
				//仲間離脱
				}else if (EventType[i] == 6){
					bool leaveOn = true;
					for (int j = 0;j < chara.size();j++){
						if (chara[j]->status->party > 0 && chara[j]->status->chaNum == LeaveBossNum[EventNum[i]]) leaveOn = false;
					}
					if (leaveOn){
						for (int j = 0;j < partyChara.size();j++){
							if (partyChara[j]->status->chaNum == LeaveBossNum[EventNum[i]]){
								outChara.push_back(partyChara[j]);
							}
						}
						for (int j = 0;j < partyComa.size();j++){
							if (partyComa[j]->chara->status->chaNum == LeaveBossNum[EventNum[i]]){
								outComa.push_back(partyComa[j]);
							}
						}
						vector<Chara*>::iterator it2 = partyChara.begin();
						int j = 0;
						while (it2 != partyChara.end()){
							if (partyChara[j]->status->chaNum == LeaveBossNum[EventNum[i]]){
								partyChara.erase(it2);
							}else{
								++it2;                 // イテレータを１つ進める
								++j;
							}
						}
						vector<COMAction*>::iterator it3 = partyComa.begin();
						j = 0;
						while (it3 != partyComa.end()){
							if (partyComa[j]->chara->status->chaNum == LeaveBossNum[EventNum[i]]){
								partyComa.erase(it3);
							}else{
								++it3;                 // イテレータを１つ進める
								++j;
							}
						}
						for (int j = 0;j < OutputYesSwitch[i].size();j++){
							if (OutputYesSwitch[i][j] >= eventSwitch.size()){
								for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
									eventSwitch.push_back(false);
								}
							}
							eventSwitch[OutputYesSwitch[i][j]] = true;
						}
						eventOn[i] = true;
					}
				//出現済み一家削除
				}else if (EventType[i] == 7){
					for (int j = 0;j < fm.size();j++){
						if (EventNum[i] == fm[j]->EventNum) fm[j]->deleteCall = true;
					}
					eventOn[i] = true;
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
				//スイッチイベント未化自済化
				}else if (EventType[i] == 8){
					eventOn[EventNum[i]] = false;
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = false;
					}
					for (int j = 0;j < OutputNoSwitch[i].size();j++){
						if (OutputNoSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputNoSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputNoSwitch[i][j]] = true;
					}
					eventOn[i] = true;
				//スイッチイベント未化自未化
				}else if (EventType[i] == 9){
					eventOn[EventNum[i]] = false;
					for (int j = 0;j < InputSwitch[i].size();j++){
						if (InputSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= InputSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[InputSwitch[i][j]] = false;
					}
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
				//スイッチイベント済化自済化
				}else if (EventType[i] == 10){
					eventOn[EventNum[i]] = true;
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
					eventOn[i] = true;
				//スイッチイベント済化自未化
				}else if (EventType[i] == 11){
					eventOn[EventNum[i]] = true;
					for (int j = 0;j < InputSwitch[i].size();j++){
						if (InputSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= InputSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[InputSwitch[i][j]] = false;
					}
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
				//仲間復帰
				}else if (EventType[i] == 12){
					for (int j = 0;j < outChara.size();j++){
						if (outChara[j]->status->chaNum == ComebackBossNum[EventNum[i]]){
							partyChara.push_back(outChara[j]);
						}
					}
					for (int j = 0;j < outComa.size();j++){
						if (outComa[j]->chara->status->chaNum == ComebackBossNum[EventNum[i]]){
							partyComa.push_back(outComa[j]);
						}
					}
					vector<Chara*>::iterator it2 = outChara.begin();
					int j = 0;
					while (it2 != outChara.end()){
						if (outChara[j]->status->chaNum == ComebackBossNum[EventNum[i]]){
							outChara.erase(it2);
						}else{
							++it2;                 // イテレータを１つ進める
							++j;
						}
					}
					vector<COMAction*>::iterator it3 = outComa.begin();
					j = 0;
					while (it3 != outComa.end()){
						if (outComa[j]->chara->status->chaNum == ComebackBossNum[EventNum[i]]){
							outComa.erase(it3);
						}else{
							++it3;                 // イテレータを１つ進める
							++j;
						}
					}
					eventOn[i] = true;
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
				//ショップイベント
				}else if (EventType[i] == 15){
					if (shopType == ShopEventType[EventNum[i]] && shopList == ShopEventList[EventNum[i]] && mapProperty[ShopEventMap[ShopEventList[EventNum[i]]]] == 0){
						mapProperty[ShopEventMap[ShopEventList[EventNum[i]]]] = 1;
						for (int j = 0;j < OutputYesSwitch[i].size();j++){
							if (OutputYesSwitch[i][j] >= eventSwitch.size()){
								for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
									eventSwitch.push_back(false);
								}
							}
							eventSwitch[OutputYesSwitch[i][j]] = true;
						}
						eventOn[i] = true;
					}
				//アイテム入手
				}else if (EventType[i] == 17){
					bool itemOn = false;
					for (int k = 0;k < playerNum + COMNum;k++){
						for (int j = 0;j < chara.size();j++){
							if (chara[j]->status->party == k + 1){
								if (chara[j]->status->partyStatus->item.size() < 16){
									chara[j]->status->partyStatus->item.push_back(ItemEvent[EventNum[i]]);
									chara[j]->status->partyStatus->equipment.push_back(false);
									itemOn = true;
									break;
								}
							}
						}
						if (itemOn) break; 
					}
					if (!itemOn){	//金品預りに送る
						for (int j = 0;j < chara.size();j++){
							if (chara[j]->status->party == 1){
								chara[j]->status->partyStatus->putItem.push_back(ItemEvent[EventNum[i]]);
								break;
							}
						}
					}
					for (int j = 0;j < OutputYesSwitch[i].size();j++){
						if (OutputYesSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						eventSwitch[OutputYesSwitch[i][j]] = true;
					}
					eventOn[i] = true;
				}
			}
		}
		}
	}

	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}

	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;
	waitCount--;
	if (waitCount < 0) waitCount = 0;

//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());
//	m_Text.Draw(250, 20, 0xffffffff, "menuCursorY = %d", menuCursorY - sl->shop[shopType][shopList].size());
//	m_Text.Draw(250, 40, 0xffffffff, "sl->shop[shopType][shopList].size() = %d", sl->shop[shopType][shopList].size());

}


//格闘場
void CScreenStage::BattleGamble(void)
{
	string str1;
	string str2;
	if (charaInitOn){
#ifdef	_DEBUG
//		battleTipsterNum = 5;
#endif	// _DEBUG
		if (battleOkotoOn) battleTipsterNum = 5;
		else battleTipsterNum = 4;
		battleBetList.clear();
		battleBetMoney.clear();
		for (int i = 0;i < InputSwitch.size();i++){
			if (eventOn[i]){
				bool switchOn = true;
				for (int j = 0;j < OutputYesSwitch[i].size();j++){
					if (OutputYesSwitch[i][j] >= eventSwitch.size()){
						for (int h = eventSwitch.size();h <= OutputYesSwitch[i][j];h++){
							eventSwitch.push_back(false);
						}
					}
					if (!eventSwitch[OutputYesSwitch[i][j]]) switchOn = false;
				}
				if (!switchOn && !OutputNoSwitch[i].empty()){
					switchOn = true;
					for (int j = 0;j < OutputNoSwitch[i].size();j++){
						if (OutputNoSwitch[i][j] >= eventSwitch.size()){
							for (int h = eventSwitch.size();h <= OutputNoSwitch[i][j];h++){
								eventSwitch.push_back(false);
							}
						}
						if (!eventSwitch[OutputNoSwitch[i][j]]) switchOn = false;
					}
				}
				if (switchOn && EventType[i] == 0 && FamilyEvent[EventNum[i]][2] == 1){
					pastFamily.push_back(EventNum[i]);
				}
			}
		}
		//脇役キャラ
		supportingChara.push_back(new NeutralHuman(
			hdcSurface,
			fcBoss->hdcColoredFace,
			hdcFaceMask,
			fcGirl->hdcColoredFace,
			hdcGirlFaceMask,
//			bdNeutral[i]->hdcColoredBody,
			hdcBody,
			hdcBodyMask,
			fcBoss->facebmp,
			fcGirl->facebmp,
//			bdNeutral[i]->bodybmp,
			bodybmp,
			fclt1Boss->hdcColoredFace,
			hdcFaceLeftturn1Mask,
			fclt1Boss->facebmp,
			fclt2Boss->hdcColoredFace,
			hdcFaceLeftturn2Mask,
			fclt2Boss->facebmp,
			fclt3Boss->hdcColoredFace,
			hdcFaceLeftturn3Mask,
			fclt3Boss->facebmp,
			NeutralDataName[0],		//キャラの名前
			NeutralData[0][1],	 			//顔の識別
			NeutralData[0][0],  		//キャラタイプ
			0,	 			//キャラ番号
			charX[0],					//キャラのx座標
			charY[0],					//キャラのy座標
			0.0,					//キャラのz座標
			topographyZ,		//地形情報
			ClothesColor[NeutralData[0][2]],
			SkinColor[NeutralData[0][3]],
			LineColor[NeutralData[0][4]],
			EyeColor[NeutralData[0][5]],
			1				//キャラの向き 0:左、1:右
		));
		
		if (BattleOutStg){
			delete BattleOutStg;
			BattleOutStg = NULL;
		}
		BattleOutStg = stg;
		stg = NULL;
		while (!BattleOutChara.empty()){
			delete BattleOutChara.back();
			BattleOutChara.back() = NULL;
		}
		BattleOutChara = chara;
		chara.clear();
		while (!BattleOutComa.empty()){
			delete BattleOutComa.back();
			BattleOutComa.back() = NULL;
		}
		BattleOutComa = coma;
		coma.clear();
		if (BattleOutBk){
			delete BattleOutBk;
			BattleOutBk = NULL;
		}
		BattleOutBk = bk;
		bk = NULL;
		
		hdcBattleBack = hdcBack;
		hdcBattleObject = hdcObject;
		battleBackbmp = backbmp;
		battleObjectbmp = objectbmp;
		hBattleBackbmp = hBackbmp;
		hBattleObjectbmp = hObjectbmp;
		hdcBattleObjectMask = hdcObjectMask;
		hBattleObjectMaskbmp = hObjectMaskbmp;
			
		hdcBack = NULL;
		hdcObject = NULL;
		hBackbmp = NULL;
		hObjectbmp = NULL;
		hdcObjectMask = NULL;
		hObjectMaskbmp = NULL;
			
		battleBetList.resize(playerNum + COMNum);
		battleBetMoney.resize(playerNum + COMNum);
		BattleExpectType.resize(battleTipsterNum);
		BattleFavoriteNum.resize(battleTipsterNum);
		pageNumX = 0;
		charaInitOn = false;
	}
	
	for (int i = 0;i < BattleOutChara.size();i++){
		if (BattleOutChara[i]->status->party == tradeTurn + 1) thisChara = BattleOutChara[i];
	}
	
	if (guidanceOn){
		vector<SpeakChara*>::iterator it2 = spchal.begin();
		int i = 0;
		while (it2 != spchal.end())  // 末尾要素まで
		{
			delete spchal[i];
			spchal.erase(it2);
		}
		it2 = spchaq.begin();
		i = 0;
		while (it2 != spchaq.end())  // 末尾要素まで
		{
			delete spchaq[i];
			spchaq.erase(it2);
		}
		//参戦キャラ表示
		if (tradeFlow == 0){
			BattleCharaNum.clear();
			BattleBossOn.clear();
			BattleMagnification.clear();
			battleBossMaxNum = 0;
			battleStageNum = 0;
			battleHallOn = false;
			BattleQuinella.clear();
			BattleCorrectOn.clear();
			int followerMaxNum = 0;
			duelBringWeapon.clear();
			for (int i = 0;i < battleBetList.size();i++){
				battleBetList[i].clear();
			}
			for (int i = 0;i < battleBetMoney.size();i++){
				battleBetMoney[i].clear();
			}
			for (int i = 0;i < BattleFavoriteNum.size();i++){
				BattleFavoriteNum[i].clear();
			}
			for (int i = 0;i < pastFamily.size();i++){
				battleBossMaxNum += BossNum[pastFamily[i]].size();
				if (FamilyEvent[pastFamily[i]][0] >= 0) followerMaxNum++;
			}
			int battlePlayerNum;	//参加人数
			if (battleBossMaxNum + followerMaxNum * 20 >= 8) battlePlayerNum = 8;
			else battlePlayerNum = battleBossMaxNum + followerMaxNum * 20;
			//ボス雑魚振り分け
			byte bossInNum;
			do {
				BattleBossOn.clear();
				bossInNum = 0;
				for (int i = 0;i < battlePlayerNum;i++){
					rnd = (short)(rand() * (battleBossMaxNum * 2 + followerMaxNum * 3) / (1.0 + RAND_MAX));
					if (rnd < battleBossMaxNum * 2) BattleBossOn.push_back(true);
					else BattleBossOn.push_back(false);
				}
				for (int i = 0;i < battlePlayerNum;i++){
					if (BattleBossOn[i]) bossInNum++;
				}
			}while (bossInNum > battleBossMaxNum);
			
			vector<short> BattleTempNum;	//格闘参加キャラ一時番号格納
			for (int i = 0;i < battlePlayerNum;i++){
				bool battleChaOn;
				short chaNum;
				do {
					battleChaOn = false;
					if (BattleBossOn[i]){
						chaNum = (short)(rand() * battleBossMaxNum / (1.0 + RAND_MAX));
						for (int j = 0;j < BattleTempNum.size();j++){
							if (BattleTempNum[j] == chaNum) battleChaOn = true;
						}
					}else{
						chaNum = battleBossMaxNum + (short)(rand() * followerMaxNum * 20 / (1.0 + RAND_MAX));
						for (int j = 0;j < BattleTempNum.size();j++){
							if (BattleTempNum[j] == chaNum) battleChaOn = true;
						}
					}
				}while (battleChaOn);
				BattleTempNum.push_back(chaNum);
			}
			//実際の参加キャラ番号取得
			for (int i = 0;i < BattleTempNum.size();i++){
				int bossMax = 0;
				int pastNum = 0;
				if (BattleBossOn[i]){
					for (int j = 0;j < pastFamily.size();j++){
						bossMax += BossNum[pastFamily[j]].size();
						if (bossMax > BattleTempNum[i]){
							bossMax -= BossNum[pastFamily[j]].size();
							break;
						}
						pastNum++;
					}
					BattleCharaNum.push_back(BossNum[pastFamily[pastNum]][BattleTempNum[i] - bossMax]);
				}else{
					BattleCharaNum.push_back(BattleTempNum[i]);
				}
			}
			
			//ステージ決定
			battleStageNum = (int)(rand() * duelStageName.size() / (1.0 + RAND_MAX));
			int stageNum = 0;
			int countryNum = 0;
			int areaNum = 0;
			for (int j = 0;j < countryFileNum.size();j++){
				stageNum += countryFileNum[j];
			}
			if (battleStageNum >= stageNum) duelStageOn = true;
			else duelStageOn = false;
			if (!duelStageOn){
				countryNum = 0;
				areaNum = 0;
				for (int j = 0;j <= battleStageNum;j++){
					if (areaNum >= countryFileNum[countryNum]){
						countryNum++;
						areaNum = 0;
					}
					while (countryFileNum[countryNum] == 0){
						countryNum++;
					}
					areaNum++;
				}
				areaNum--;
			}else{
				countryNum = battleStageNum - stageNum;
			}
			stg = new Stage(countryNum, areaNum, duelStageOn, false);
			if (stg->DeleteAreaX.empty()) battleHallOn = false;
			else battleHallOn = true;
			
			
			vector<double> BattleTotalStatus;		//総合力
			set<double> BattleTotalStatusSet;		//総合力並び替え
			double statusAverage = 0.0;
			for (int i = 0;i < BattleCharaNum.size();i++){
				int chaNum = BattleCharaNum[i];
				//主役キャラと一致した場合
				for (int k = 0;k < leadingCharaNum.size();k++){
					if (chaNum == leadingCharaNum[k]){
						if (k == 0) chaNum = 0;
						else if (k == 1) chaNum = 2;
						else if (k == 2) chaNum = 4;
						else if (k == 3) chaNum = 5;
					}
				}
				int chaNumBase = BattleCharaNum[i];
				int take;
				int bring;
				if (BattleBossOn[i]){
					take = COMData[CharaData[chaNum][4]][11];
					bring = COMData[CharaData[chaNum][4]][12];
				}else{
					take = COMData[FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][2]][11];
					bring = COMData[FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][2]][12];
				}
				bool bringOn = false;
				if (take > (int)(rand() * 7 / (1.0 + RAND_MAX))) bringOn = true;
				if (bringOn && bring > 0){
					weapon.clear();
					int weaponType = bring;
					if (weaponType / 32){		//花火
						weapon.push_back(6);
						weaponType = weaponType % 32;
					}
					if (weaponType / 16){		//焙烙玉
						weapon.push_back(5);
						weaponType = weaponType % 16;
					}
					if (weaponType / 8){		//分銅鎖
						weapon.push_back(4);
						weaponType = weaponType % 8;
					}
					if (weaponType / 4){			//寸鉄
						weapon.push_back(3);
						weaponType = weaponType % 4;
					}
					if (weaponType / 2){			//竹やり
						weapon.push_back(2);
						weaponType = weaponType % 2;
					}
					if (weaponType){			//長ドス
						weapon.push_back(1);
					}
					rnd = (int)(rand() * weapon.size() / (1.0 + RAND_MAX));
					duelBringWeapon.push_back(weapon[rnd]);
				}else{
					duelBringWeapon.push_back(0);
				}
				double totalStatus = 0;
				if (BattleBossOn[i]){
					totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 0);			//キャラのパンチ力
					totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 1);			//キャラのキック力
					totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 2);			//キャラの武器力
					totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 3);			//キャラの投げ
					totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 4);			//キャラの素早さ
					totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 5);			//キャラのばね
					totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 6);			//キャラの防御力
					totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 7);			//キャラの打たれ強さ
					totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 8);			//キャラの気力
					totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 9);			//キャラの体力
				}else{
					totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 0);			//キャラのパンチ力
					totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 1);			//キャラのキック力
					totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 2);			//キャラの武器力
					totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 3);			//キャラの投げ
					totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 4);			//キャラの素早さ
					totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 5);			//キャラのばね
					totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 6);			//キャラの防御力
					totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 7);			//キャラの打たれ強さ
					totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 8);			//キャラの気力
					totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 9);			//キャラの体力
				}
				totalStatus /= 10.0;
				if (battleHallOn) totalStatus *= totalStatus;
				else totalStatus *= totalStatus * totalStatus;
				BattleTotalStatus.push_back(totalStatus);
				BattleTotalStatusSet.insert(totalStatus);
				statusAverage += totalStatus;
			}
			//倍率計算
			for (int i = 0;i < BattleTotalStatus.size();i++){
				int battleMag = statusAverage * 10.0 / BattleTotalStatus[i];
				battleMag *= 0.7 + (rand() * 0.5 / (1.0 + RAND_MAX));
				if (battleMag < 11) battleMag = 11;
				BattleMagnification.push_back(battleMag);
			}
			for (int i = 0;i < BattleTotalStatus.size();i++){
				for (int j = i + 1;j < BattleTotalStatus.size();j++){
					int battleMag = (statusAverage * (statusAverage - BattleTotalStatus[i]) * (statusAverage - BattleTotalStatus[j])) * 10.0 / (BattleTotalStatus[i] * BattleTotalStatus[j] * (statusAverage * 2 - BattleTotalStatus[i] - BattleTotalStatus[j]));
					battleMag *= 0.7 + (rand() * 0.5 / (1.0 + RAND_MAX));
					if (battleMag < 11) battleMag = 11;
					BattleQuinella.push_back(battleMag);
				}
			}
			
			//予想
			for (int i = 0;i < battleTipsterNum;i++){
				vector<byte> BattleStrengthList;		//強さリスト
				set<double>::reverse_iterator it1 = BattleTotalStatusSet.rbegin();
				while(it1 != BattleTotalStatusSet.rend()){
					for (int k = 0;k < BattleTotalStatus.size();k++){
						if (*it1 == BattleTotalStatus[k]){
							BattleStrengthList.push_back(k);
							if (BattleStrengthList.size() >= 4) break;
						}
					}
					if (BattleStrengthList.size() >= 4) break;
					it1++;
				}
				int darkRnd;
				darkRnd = (int)(rand() * (BattleTotalStatus[BattleStrengthList[2]] + BattleTotalStatus[BattleStrengthList[3]]) / (1.0 + RAND_MAX));
				if (darkRnd < (int)(BattleTotalStatus[BattleStrengthList[2]])){
					BattleStrengthList.pop_back();
				}else{
					vector<byte>::iterator it = BattleStrengthList.begin();
					int i = 0;
					while (it != BattleStrengthList.end())  // 末尾要素まで
					{
						if (i == 2){
							BattleStrengthList.erase(it);
							break;
						}else{
							++it;                 // イテレータを１つ進める
							++i;
						}
					}
				}
				vector<double> BattleStrength;		//強さリスト
				BattleStrength.push_back(BattleTotalStatus[BattleStrengthList[0]]);
				BattleStrength.push_back(BattleTotalStatus[BattleStrengthList[1]]);
				BattleStrength.push_back(BattleTotalStatus[BattleStrengthList[2]]);
				BattleStrength.push_back((statusAverage - BattleTotalStatus[BattleStrengthList[0]] - BattleTotalStatus[BattleStrengthList[1]] - BattleTotalStatus[BattleStrengthList[2]]) / 2.0);
				double BattleProbability;		//確率
				double battleRevise;			//性格補正
				vector<byte> BattleFavoriteOk;		//選択済み予想
				while (BattleFavoriteOk.size() < 4){
					byte winNum = 3;
					byte champNum = 2;
					for (int j = 0;j < 3 - BattleFavoriteOk.size();j++){
						bool everOn;
						do {
							everOn = false;
							for (int k = 0;k < BattleFavoriteOk.size();k++){
								if (BattleFavoriteOk[k] == winNum) everOn = true;
							}
							if (everOn) winNum--;
						}while (everOn);
						do {
							everOn = false;
							for (int k = 0;k < BattleFavoriteOk.size();k++){
								if (BattleFavoriteOk[k] == champNum){
									everOn = true;
								}
							}
							if (everOn) champNum--;
							if (winNum == champNum){
								champNum--;
								everOn = true;
							}
						}while (everOn);
						BattleProbability = BattleStrength[winNum] / BattleStrength[champNum];
						if (i == 0){		//お紋
							if (champNum == 0) battleRevise = -0.3;
							else battleRevise = 0.0;
						}else if (i == 1 && !battleHallOn){		//てくのす亭通常
							if (champNum == 2) battleRevise = -0.3;
							else if (winNum == 2) battleRevise = 0.4;
							else if (champNum == 1) battleRevise = -0.2;
							else if (winNum == 1) battleRevise = 0.3;
							else battleRevise = 0.0;
						}else if (i == 1 && battleHallOn){		//てくのす亭荒れ場
							if (winNum == 3) battleRevise = 0.7;
							else battleRevise = 0.0;
						}else if (i == 2){		//善兵衛
							battleRevise = 0.0;
						}else if (i == 3){		//晃之介
							if (winNum == 2 || winNum == 3) battleRevise = 0.5;
							else battleRevise = 0.0;
						}else if (i == 4){		//お琴
							if (champNum == 1) battleRevise = -0.4;
							else if (winNum == 1) battleRevise = 0.5;
							else battleRevise = 0.0;
						}
						BattleProbability = 1.0 / (BattleProbability + battleRevise + 1.0);
						rnd = (int)(rand() * 100 / (1.0 + RAND_MAX));
						if (rnd < (int)(BattleProbability * 100.0)){	//チャンプ側の勝ち
							winNum = champNum;
						}
						champNum--;
					}
					BattleFavoriteOk.push_back(winNum);
					if (winNum != 3){
						BattleFavoriteNum[i].push_back(BattleStrengthList[winNum]);
					}else{
						bool battleChaOn;
						int chaNum;
						do {
							battleChaOn = false;
							chaNum = (short)(rand() * BattleCharaNum.size() / (1.0 + RAND_MAX));
							for (int k = 0;k < BattleStrengthList.size();k++){
								if (BattleStrengthList[k] == chaNum) battleChaOn = true;
							}
						}while (battleChaOn);
						BattleFavoriteNum[i].push_back(chaNum);
					}
					//残りを格納
					if (BattleFavoriteNum[i].size() == 3){
						byte leaveNum = 0;
						bool leaveOn;
						do {
							leaveOn = false;
							for (int j = 0;j < BattleFavoriteOk.size();j++){
								if (BattleFavoriteOk[j] == leaveNum) leaveOn = true;
							}
							if (leaveOn) leaveNum++;
						}while (leaveOn);
						BattleFavoriteOk.push_back(leaveNum);
						if (leaveNum != 3){
							BattleFavoriteNum[i].push_back(BattleStrengthList[leaveNum]);
						}else{
							bool battleChaOn;
							int chaNum;
							do {
								battleChaOn = false;
								chaNum = (short)(rand() * BattleCharaNum.size() / (1.0 + RAND_MAX));
								for (int k = 0;k < BattleStrengthList.size();k++){
									if (BattleStrengthList[k] == chaNum) battleChaOn = true;
								}
							}while (battleChaOn);
							BattleFavoriteNum[i].push_back(chaNum);
						}
					}
				}
				if (BattleFavoriteNum[i].front() == BattleStrengthList[0]) BattleExpectType[i] = (byte)(rand() * 4 / (1.0 + RAND_MAX));
				else if (BattleFavoriteNum[i].front() == BattleStrengthList[1]) BattleExpectType[i] = (byte)(rand() * 4 / (1.0 + RAND_MAX)) + 4;
				else if (BattleFavoriteNum[i].front() == BattleStrengthList[2]) BattleExpectType[i] = (byte)(rand() * 4 / (1.0 + RAND_MAX)) + 8;
				else BattleExpectType[i] = (byte)(rand() * 4 / (1.0 + RAND_MAX)) + 12;
/*	char chaa[20];
	char chaaa[20];
	sprintf(chaa, "予想　%d　%d　%d　%d", BattleFavoriteOk[0], BattleFavoriteOk[1], BattleFavoriteOk[2], BattleFavoriteOk[3]);
	sprintf(chaaa, "枠　%d", i);
	MessageBox(NULL,chaa,chaaa,MB_OK);
	sprintf(chaa, "%d 手前　%d", i, BattleFavoriteNum[i][1]);
	sprintf(chaaa, "枠　%d", BattleFavoriteNum[i][0]);
	MessageBox(NULL,chaa,chaaa,MB_OK);
	sprintf(chaa, "手前　%d", BattleFavoriteNum[i][3]);
	sprintf(chaaa, "枠　%d", BattleFavoriteNum[i][2]);
	MessageBox(NULL,chaa,chaaa,MB_OK);
*/			}
							
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[43]);
			SpeechMake(str1, str2, "ゆずね", str);
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			subcharaMove = 0;
			subcharaCount = 0;
		//メニュー表示
		}else if (tradeFlow == 1){
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[14]);
			SpeechMake(str1, str2, "ゆずね", str);
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		//単勝買い
		}else if (tradeFlow == 2){
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[44]);
			SpeechMake(str1, str2, "ゆずね", str);
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		//単勝購入
		}else if (tradeFlow == 3){
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[45]);
			SpeechMake(str1, str2, "ゆずね", str);
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		//所持金不足
		}else if (tradeFlow == 4){
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[11]);
			SpeechMake(str1, str2, "ゆずね", str);
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		//単勝購入確認
		}else if (tradeFlow == 5){
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[8]);
			SpeechMake(str1, str2, "ゆずね", str);
			str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
			spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
		//感謝
		}else if (tradeFlow == 6){
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[10]);
			SpeechMake(str1, str2, "ゆずね", str);
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		//購入過多
		}else if (tradeFlow == 7){
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[46]);
			SpeechMake(str1, str2, "ゆずね", str);
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		//連勝複式買い
		}else if (tradeFlow == 8){
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[47]);
			SpeechMake(str1, str2, "ゆずね", str);
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		//所持金不足
		}else if (tradeFlow == 10){
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[11]);
			SpeechMake(str1, str2, "ゆずね", str);
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		//連勝複式購入確認
		}else if (tradeFlow == 11){
			str1 = "";
			str2 = "";
			str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
			spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
		//感謝
		}else if (tradeFlow == 12){
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[10]);
			SpeechMake(str1, str2, "ゆずね", str);
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		//購入過多
		}else if (tradeFlow == 13){
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[46]);
			SpeechMake(str1, str2, "ゆずね", str);
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		//予想
		}else if (tradeFlow == 14){
			int firstChaNum = BattleCharaNum[BattleFavoriteNum[battleNowTipster][0]];
			int secondChaNum = BattleCharaNum[BattleFavoriteNum[battleNowTipster][1]];
			//主役キャラと一致した場合
			for (int k = 0;k < leadingCharaNum.size();k++){
				if (firstChaNum == leadingCharaNum[k]){
					if (k == 0) firstChaNum = 0;
					else if (k == 1) firstChaNum = 2;
					else if (k == 2) firstChaNum = 4;
					else if (k == 3) firstChaNum = 5;
				}
				if (secondChaNum == leadingCharaNum[k]){
					if (k == 0) secondChaNum = 0;
					else if (k == 1) secondChaNum = 2;
					else if (k == 2) secondChaNum = 4;
					else if (k == 3) secondChaNum = 5;
				}
			}
			int point;
			str2 = "";
			if (battleNowTipster == 0){
				str1 = "おもん「";
				str1.append(spc[3]->speechString[48 + BattleExpectType[battleNowTipster]]);
			}else if (battleNowTipster == 1){
				str1 = "てくのすてい「";
				str1.append(spc[3]->speechString[64 + BattleExpectType[battleNowTipster]]);
			}else if (battleNowTipster == 2){
				str1 = "ぜんべえ「";
				str1.append(spc[3]->speechString[80 + BattleExpectType[battleNowTipster]]);
			}else if (battleNowTipster == 3){
				str1 = "こうのすけ「";
				str1.append(spc[3]->speechString[96 + BattleExpectType[battleNowTipster]]);
			}else if (battleNowTipster == 4){
				str1 = "おこと「";
				str1.append(spc[3]->speechString[112 + BattleExpectType[battleNowTipster]]);
			}
			string firstName;
			string secondName;
			if (BattleBossOn[BattleFavoriteNum[battleNowTipster][0]]){
				firstName = CharaDataName[firstChaNum];
			}else{
				firstName = FollowerDataName[(BattleCharaNum[BattleFavoriteNum[battleNowTipster][0]] - battleBossMaxNum) / 20][(BattleCharaNum[BattleFavoriteNum[battleNowTipster][0]] - battleBossMaxNum) % 20];
			}
			if (BattleBossOn[BattleFavoriteNum[battleNowTipster][1]]){
				secondName = CharaDataName[secondChaNum];
			}else{
				secondName = FollowerDataName[(BattleCharaNum[BattleFavoriteNum[battleNowTipster][1]] - battleBossMaxNum) / 20][(BattleCharaNum[BattleFavoriteNum[battleNowTipster][1]] - battleBossMaxNum) % 20];
			}
			point = 0;
			while (point != string::npos){
				point = str1.find("○○○○○", point);
				if (point != string::npos) str1.replace(point, 10, firstName);
			}
			point = 0;
			while (point != string::npos){
				point = str1.find("△△△△△", point);
				if (point != string::npos) str1.replace(point, 10, secondName);
			}
			if (battleNowTipster == 0) SpeechMake(str1, str2, "おもん", str);
			else if (battleNowTipster == 1) SpeechMake(str1, str2, "てくのすてい", str);
			else if (battleNowTipster == 2) SpeechMake(str1, str2, "ぜんべえ", str);
			else if (battleNowTipster == 3) SpeechMake(str1, str2, "こうのすけ", str);
			else if (battleNowTipster == 4) SpeechMake(str1, str2, "おこと", str);
			spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
			subcharaCount = 16;
		//完了確認
		}else if (tradeFlow == 16){
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[8]);
			SpeechMake(str1, str2, "ゆずね", str);
			str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
			spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
		//完了挨拶
		}else if (tradeFlow == 17){
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[128]);
			SpeechMake(str1, str2, "ゆずね", str);
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		//格闘開始挨拶
		}else if (tradeFlow == 18){
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[129]);
			SpeechMake(str1, str2, "ゆずね", str);
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		//結果表示
		}else if (tradeFlow == 19){
			str1 = "ゆずね「";
			str2 = "";
			BattleCorrectOn.clear();
			if (!battleDrawOn){
				if (tradeTurn < playerNum){
					if (tradeTurn == 0) str1.append("１Ｐ");
					else if (tradeTurn == 1) str1.append("２Ｐ");
					else if (tradeTurn == 2) str1.append("３Ｐ");
					else if (tradeTurn == 3) str1.append("４Ｐ");
				}else{
					if (tradeTurn - playerNum == 0) str1.append("１Ｃ");
					else if (tradeTurn - playerNum == 1) str1.append("２Ｃ");
					else if (tradeTurn - playerNum == 2) str1.append("３Ｃ");
					else if (tradeTurn - playerNum == 3) str1.append("４Ｃ");
				}
				str1.append(spc[3]->speechString[130]);
				SpeechMake(str1, str2, "ゆずね", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				for (int i = 0;i < battleBetList[tradeTurn].size();i++){
					if (battleBetList[tradeTurn][i] / 10 == 0){	//単勝払い戻し
						for (int j = 0;j < chara.size();j++){
							if (chara[j]->status->weaponType == 1 && chara[j]->status->rank == 1){
								if (chara[j]->status->party == battleBetList[tradeTurn][i]){
									battleBetMoney[tradeTurn][i] *= (double)(BattleMagnification[battleBetList[tradeTurn][i] - 1]) / 10.0;
									BattleCorrectOn.push_back(true);
								}else{
									BattleCorrectOn.push_back(false);
								}
							}
						}
					}else if (battleBetList[tradeTurn][i] / 10 != 0){	//連勝複式払い戻し
						for (int j = 0;j < chara.size();j++){
							if (chara[j]->status->weaponType == 1 && chara[j]->status->rank == 1){
								if (chara[j]->status->party == battleBetList[tradeTurn][i] / 10){
									for (int k = 0;k < chara.size();k++){
										if (chara[k]->status->weaponType == 1 && chara[k]->status->rank == 2){
											if (chara[k]->status->party == battleBetList[tradeTurn][i] % 10){
												int thisMCY = 0;
												for (int l = 0;l < BattleCharaNum.size();l++){
													for (int m = l + 1;m < BattleCharaNum.size();m++){
														if (l + 1 == battleBetList[tradeTurn][i] / 10 && m + 1 == battleBetList[tradeTurn][i] % 10){
															battleBetMoney[tradeTurn][i] *= (double)(BattleQuinella[thisMCY]) / 10.0;
															BattleCorrectOn.push_back(true);
														}
														thisMCY++;
													}
												}
											}else{
												BattleCorrectOn.push_back(false);
											}
										}
									}
								}else if (chara[j]->status->party == battleBetList[tradeTurn][i] % 10){
									for (int k = 0;k < chara.size();k++){
										if (chara[k]->status->weaponType == 1 && chara[k]->status->rank == 2){
											if (chara[k]->status->party == battleBetList[tradeTurn][i] / 10){
												int thisMCY = 0;
												for (int l = 0;l < BattleCharaNum.size();l++){
													for (int m = l + 1;m < BattleCharaNum.size();m++){
														if (l + 1 == battleBetList[tradeTurn][i] / 10 && m + 1 == battleBetList[tradeTurn][i] % 10){
															battleBetMoney[tradeTurn][i] *= (double)(BattleQuinella[thisMCY]) / 10.0;
															BattleCorrectOn.push_back(true);
														}
														thisMCY++;
													}
												}
											}else{
												BattleCorrectOn.push_back(false);
											}
										}
									}
								}else{
									BattleCorrectOn.push_back(false);
								}
							}
						}
					}
				}
				for (int i = 0;i < battleBetMoney[tradeTurn].size();i++){
					if (BattleCorrectOn[i]) thisChara->status->partyStatus->money += battleBetMoney[tradeTurn][i];
				}
			}else{
				str1.append(spc[3]->speechString[131]);
				SpeechMake(str1, str2, "ゆずね", str);
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				for (int i = 0;i < battleBetMoney[tradeTurn].size();i++){
					thisChara->status->partyStatus->money += battleBetMoney[tradeTurn][i];
				}
			}
		//次の格闘挨拶
		}else if (tradeFlow == 20){
			delete stg;
			stg = NULL;
			for (int i = 0;i < coma.size();i++){
				delete coma[i];
			}
			coma.clear();
			for (int i = 0;i < chara.size();i++){
				delete chara[i];
			}
			chara.clear();
			delete bk;
			bk = NULL;
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[133]);
			SpeechMake(str1, str2, "ゆずね", str);
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			subcharaMove = 2;
			subcharaCount = 32;
		//終了確認
		}else if (tradeFlow == 21){
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[134]);
			SpeechMake(str1, str2, "ゆずね", str);
			str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
			spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
		//終了
		}else if (tradeFlow == 22){
			str1 = "ゆずね「";
			str2 = "";
			str1.append(spc[3]->speechString[7]);
			SpeechMake(str1, str2, "ゆずね", str);
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		}
		speakCount[0] = 500 / (speakSpeed + 1);
		guidanceOn = false;
	}

	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int x = 0;
	int y = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	if (tradeTurn < playerNum){
		xPush = inpc[tradeTurn]->xPush;
		yPush = inpc[tradeTurn]->yPush;
		x = inpc[tradeTurn]->x;
		y = inpc[tradeTurn]->y;
		punchPush = inpc[tradeTurn]->punchPush;
		kickPush = inpc[tradeTurn]->kickPush;
		selectPush = inpc[tradeTurn]->selectPush;
		startPush = inpc[tradeTurn]->startPush;
	}else{
		for (int i = 0;i < playerNum;i++){
			if (inpc[i]->xPush > 0){
				xPush = 1;
				inputEnd = true;
			}else if (inpc[i]->xPush < 0){
				xPush = -1;
				inputEnd = true;
			}
			if (inpc[i]->yPush > 0){
				yPush = 1;
				inputEnd = true;
			}else if (inpc[i]->yPush < 0){
				yPush = -1;
				inputEnd = true;
			}
			if (inpc[i]->x > 0){
				x = 1;
				inputEnd = true;
			}else if (inpc[i]->x < 0){
				x = -1;
				inputEnd = true;
			}
			if (inpc[i]->y > 0){
				y = 1;
				inputEnd = true;
			}else if (inpc[i]->y < 0){
				y = -1;
				inputEnd = true;
			}
			if (inpc[i]->punchPush > 0){
				punchPush = 1;
				inputEnd = true;
			}
			if (inpc[i]->kickPush > 0){
				kickPush = 1;
				inputEnd = true;
			}
			if (inpc[i]->selectPush > 0){
				selectPush = 1;
				inputEnd = true;
			}
			if (inpc[i]->startPush > 0){
				startPush = 1;
				inputEnd = true;
			}
			if (inputEnd) break;
		}
	}
	if (tradeFlow == 0){	//参戦キャラ表示
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush){
			guidanceOn = true;
			tradeFlow = 1;
		}
	}else if (tradeFlow == 1){	//メニュー選択
		if (yPush > 0) menuCursorY++;
		else if (yPush < 0) menuCursorY--;
			
		if (y > 0 && yPushCount < 32) yPushCount++;
		else if (y < 0 && yPushCount > -32) yPushCount--;
		else if (y == 0) yPushCount = 0;
		if (yPushCount == 32){
			menuCursorY++;
			yPushCount -= 4;
			sound[23]->play(false);
		}else if (yPushCount == -32){
			menuCursorY--;
			yPushCount += 4;
			sound[23]->play(false);
		}
		if (menuCursorY < 0) menuCursorY++;
		else if (menuCursorY >= 6) menuCursorY--;
		else if (yPush != 0) sound[23]->play(false);
		if (kickPush > 0){
			menuCursorY = 4;
			sound[23]->play(false);
		}
		if (punchPush > 0){
			if (menuCursorY == 0){		//単勝買い
				guidanceOn = true;
				tradeFlow = 2;
				menuCursorY = 0;
			}else if (menuCursorY == 1){		//連勝複式買い
				guidanceOn = true;
				tradeFlow = 8;
				menuCursorY = 0;
			}else if (menuCursorY == 2){		//予想
				guidanceOn = true;
				tradeFlow = 14;
				battleNowTipster = 0;
			}else if (menuCursorY == 3){		//渡世人券確認
				guidanceOn = true;
				tradeFlow = 15;
			}else if (menuCursorY == 4){		//完了確認
				guidanceOn = true;
				tradeFlow = 16;
			}else if (menuCursorY == 5){		//終了確認
				guidanceOn = true;
				tradeFlow = 21;
			}
			sound[23]->play(false);
		}
	}else if (tradeFlow == 2){	//単勝買い
		if (yPush > 0) menuCursorY++;
		else if (yPush < 0) menuCursorY--;
		if (menuCursorY < 0) menuCursorY++;
		else if (menuCursorY >= BattleCharaNum.size()) menuCursorY--;
		else if (yPush != 0) sound[23]->play(false);
		if (xPush > 0) menuCursorY += 4;
		else if (xPush < 0) menuCursorY -= 4;
		if (menuCursorY < 0) menuCursorY += 4;
		else if (menuCursorY >= BattleCharaNum.size()) menuCursorY -= 4;
		else if (xPush != 0) sound[23]->play(false);
		if (kickPush > 0){
			guidanceOn = true;
			tradeFlow = 1;
			menuCursorY = 0;
			sound[23]->play(false);
		}
		if (punchPush > 0){		//単勝購入
			if (battleBetList[tradeTurn].size() >= 8){	//購入過多
				guidanceOn = true;
				tradeFlow = 7;
			}else{
				guidanceOn = true;
				tradeFlow = 3;
				inputTipNum.clear();
				for (int i = 0;i < 6;i++){
					inputTipNum.push_back(0);
				}
				inputTipFigure = 0;
			}
			sound[23]->play(false);
		}
	}else if (tradeFlow == 3){	//単勝購入
		if (yPush < 0) inputTipNum[inputTipFigure]++;
		else if (yPush > 0) inputTipNum[inputTipFigure]--;
		
		if (y < 0 && yPushCount < 32) yPushCount++;
		else if (y > 0 && yPushCount > -32) yPushCount--;
		else if (y == 0) yPushCount = 0;
		if (yPushCount == 32){
			inputTipNum[inputTipFigure]++;
			yPushCount -= 4;
			sound[23]->play(false);
		}else if (yPushCount == -32){
			inputTipNum[inputTipFigure]--;
			yPushCount += 4;
			sound[23]->play(false);
		}
		if (inputTipNum[inputTipFigure] > 250) inputTipNum[inputTipFigure] = 9;
		else if (inputTipNum[inputTipFigure] > 9) inputTipNum[inputTipFigure] = 0;
		if (yPush != 0) sound[23]->play(false);
		if (xPush < 0) inputTipFigure++;
		else if (xPush > 0) inputTipFigure--;
		if (inputTipFigure > 250) inputTipFigure++;
		else if (inputTipFigure >= 6) inputTipFigure--;
		else if (xPush != 0) sound[23]->play(false);
		if (kickPush > 0){
			tradeFlow = 2;
			inputTipNum.clear();
			inputTipFigure = 0;
		}else if (punchPush > 0){
			int inputTip = 0;
			int figure = 1;
			for (int i = 0;i < inputTipNum.size();i++){
				inputTip += inputTipNum[i] * figure;
				figure *= 10;
			}
			if (inputTip != 0){
				if (inputTip > thisChara->status->partyStatus->money){		//所持金不足
					guidanceOn = true;
					tradeFlow = 4;
				}else{	//単勝購入確認
					guidanceOn = true;
					tradeFlow = 5;
					menuCursorX = 0;
					mainCharaMove[tradeTurn] = 1;
					mainCharaCount[tradeTurn] = 40;
				}
			}
		}
	}else if (tradeFlow == 4){	//所持金不足
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
			guidanceOn = true;
			tradeFlow = 3;
		}
	}else if (tradeFlow == 5){	//単勝購入確認
		if (xPush > 0) menuCursorX++;
		else if (xPush < 0) menuCursorX--;
		if (menuCursorX > 1) menuCursorX--;
		else if (menuCursorX < 0) menuCursorX++;
		if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
			guidanceOn = true;
			tradeFlow = 3;
		}else if (punchPush > 0 && menuCursorX == 0){
			int inputTip = 0;
			int figure = 1;
			for (int i = 0;i < inputTipNum.size();i++){
				inputTip += inputTipNum[i] * figure;
				figure *= 10;
			}
			battleBetList[tradeTurn].push_back(menuCursorY + 1);
			battleBetMoney[tradeTurn].push_back(inputTip);
			thisChara->status->partyStatus->money -= inputTip;
			guidanceOn = true;
			tradeFlow = 6;
			mainCharaMove[tradeTurn] = 2;
			mainCharaCount[tradeTurn] = 20;
		}
	}else if (tradeFlow == 6){	//感謝
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
			guidanceOn = true;
			inputTipNum.clear();
			for (int i = 0;i < 6;i++){
				inputTipNum.push_back(0);
			}
			inputTipFigure = 0;
			tradeFlow = 2;
		}
	}else if (tradeFlow == 7){	//購入過多
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
			guidanceOn = true;
			tradeFlow = 2;
		}
	}else if (tradeFlow == 8){	//連勝複式買い
		int thisMCY = 0;
		short BattleChaA = 0;
		short BattleChaB = 0;
		bool endon = false;
		for (int i = 0;i < BattleCharaNum.size();i++){
			for (int j = i + 1;j < BattleCharaNum.size();j++){
				if (thisMCY == menuCursorY){
					endon = true;
					break;
				}
				thisMCY++;
				BattleChaB++;
			}
			if (endon) break;
			BattleChaB = 0;
			BattleChaA++;
		}
		if (yPush > 0){
			menuCursorY++;
			if (BattleCharaNum.size() - BattleChaA - 1 <= BattleChaB + 1){
				if (BattleChaA >= 4 || (BattleChaA < 4 && 8 - BattleCharaNum.size() >= BattleChaA)) menuCursorY--;
				else{
					for (int i = 0;i < 3 - BattleChaA;i++){
						menuCursorY += BattleCharaNum.size() - 1;
					}
				}
			}
		}else if (yPush < 0){
			menuCursorY--;
			if (BattleChaB == 0){
				if (BattleChaA < 4) menuCursorY++;
				else{
					for (int i = 0;i < BattleChaA - 4;i++){
						menuCursorY -= BattleCharaNum.size() - 1;
					}
				}
			}
		}
		if (yPush != 0) sound[23]->play(false);
		if (y > 0 && yPushCount < 32) yPushCount++;
		else if (y < 0 && yPushCount > -32) yPushCount--;
		else if (y == 0) yPushCount = 0;
		if (yPushCount == 32){
			menuCursorY++;
			if (BattleCharaNum.size() - BattleChaA - 1 <= BattleChaB + 1){
				if (BattleChaA >= 4 || (BattleChaA < 4 && 8 - BattleCharaNum.size() >= BattleChaA)) menuCursorY--;
				else{
					for (int i = 0;i < 3 - BattleChaA;i++){
						menuCursorY += BattleCharaNum.size() - 1;
					}
				}
			}
			yPushCount -= 4;
			sound[23]->play(false);
		}else if (yPushCount == -32){
			menuCursorY--;
			if (BattleChaB == 0){
				if (BattleChaA < 4) menuCursorY++;
				else{
					for (int i = 0;i < BattleChaA - 4;i++){
						menuCursorY -= BattleCharaNum.size() - 1;
					}
				}
			}
			yPushCount += 4;
			sound[23]->play(false);
		}
		if (xPush > 0){
			if (BattleChaA < 3){
				if (BattleCharaNum.size() - BattleChaA - 2 == BattleChaB){
					menuCursorY++;
					for (int i = 0;i < (3 - BattleChaA) * 2 - 1;i++){
						menuCursorY += BattleCharaNum.size() - BattleChaA - 2 - i;
					}
				}else{
					menuCursorY += BattleCharaNum.size() - BattleChaA - 1;
				}
			}else if (BattleChaA >= 5) menuCursorY -= BattleCharaNum.size() - BattleChaA - 1;
		}else if (xPush < 0){
			if (BattleChaA > 0 && BattleChaA < 4) menuCursorY -= BattleCharaNum.size() - BattleChaA;
			else if (BattleChaA >= 4){
				if (BattleChaB == 0){
					menuCursorY--;
					for (int i = 0;i < (BattleChaA - 4) * 2 + 1;i++){
						menuCursorY -= BattleCharaNum.size() - BattleChaA + i;
					}
				}else menuCursorY += BattleCharaNum.size() - BattleChaA - 2;
			}
		}
		if (xPush != 0) sound[23]->play(false);
		if (kickPush > 0){
			guidanceOn = true;
			tradeFlow = 1;
			menuCursorY = 1;
			sound[23]->play(false);
		}
		if (punchPush > 0){		//連勝複式購入
			if (battleBetList[tradeTurn].size() >= 8){	//購入過多
				guidanceOn = true;
				tradeFlow = 13;
			}else{
				guidanceOn = true;
				tradeFlow = 9;
				inputTipNum.clear();
				for (int i = 0;i < 6;i++){
					inputTipNum.push_back(0);
				}
				inputTipFigure = 0;
			}
			sound[23]->play(false);
		}
	}else if (tradeFlow == 9){	//連勝複式購入
		if (yPush < 0) inputTipNum[inputTipFigure]++;
		else if (yPush > 0) inputTipNum[inputTipFigure]--;
		
		if (y < 0 && yPushCount < 32) yPushCount++;
		else if (y > 0 && yPushCount > -32) yPushCount--;
		else if (y == 0) yPushCount = 0;
		if (yPushCount == 32){
			inputTipNum[inputTipFigure]++;
			yPushCount -= 4;
			sound[23]->play(false);
		}else if (yPushCount == -32){
			inputTipNum[inputTipFigure]--;
			yPushCount += 4;
			sound[23]->play(false);
		}
		if (inputTipNum[inputTipFigure] > 250) inputTipNum[inputTipFigure] = 9;
		else if (inputTipNum[inputTipFigure] > 9) inputTipNum[inputTipFigure] = 0;
		if (yPush != 0) sound[23]->play(false);
		if (xPush < 0) inputTipFigure++;
		else if (xPush > 0) inputTipFigure--;
		if (inputTipFigure > 250) inputTipFigure++;
		else if (inputTipFigure >= 6) inputTipFigure--;
		else if (xPush != 0) sound[23]->play(false);
		if (kickPush > 0){
			tradeFlow = 8;
			inputTipNum.clear();
			inputTipFigure = 0;
		}else if (punchPush > 0){
			int inputTip = 0;
			int figure = 1;
			for (int i = 0;i < inputTipNum.size();i++){
				inputTip += inputTipNum[i] * figure;
				figure *= 10;
			}
			if (inputTip != 0){
				if (inputTip > thisChara->status->partyStatus->money){		//所持金不足
					guidanceOn = true;
					tradeFlow = 10;
				}else{	//連勝複式購入確認
					guidanceOn = true;
					tradeFlow = 11;
					menuCursorX = 0;
					mainCharaMove[tradeTurn] = 1;
					mainCharaCount[tradeTurn] = 40;
				}
			}
		}
	}else if (tradeFlow == 10){	//所持金不足
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
			guidanceOn = true;
			tradeFlow = 9;
		}
	}else if (tradeFlow == 11){	//連勝複式購入確認
		if (xPush > 0) menuCursorX++;
		else if (xPush < 0) menuCursorX--;
		if (menuCursorX > 1) menuCursorX--;
		else if (menuCursorX < 0) menuCursorX++;
		if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
			guidanceOn = true;
			tradeFlow = 9;
		}else if (punchPush > 0 && menuCursorX == 0){
			int inputTip = 0;
			int figure = 1;
			for (int i = 0;i < inputTipNum.size();i++){
				inputTip += inputTipNum[i] * figure;
				figure *= 10;
			}
			int thisMCY = 0;
			short BattleChaA = 0;
			short BattleChaB = 0;
			for (int i = 0;i < BattleCharaNum.size();i++){
				for (int j = i + 1;j < BattleCharaNum.size();j++){
					if (thisMCY == menuCursorY){
						BattleChaA = i;
						BattleChaB = j;
					}
					thisMCY++;
				}
			}
			battleBetList[tradeTurn].push_back((BattleChaA + 1) * 10 + BattleChaB + 1);
			battleBetMoney[tradeTurn].push_back(inputTip);
			thisChara->status->partyStatus->money -= inputTip;
			guidanceOn = true;
			tradeFlow = 12;
			mainCharaMove[tradeTurn] = 2;
			mainCharaCount[tradeTurn] = 20;
		}
	}else if (tradeFlow == 12){	//感謝
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
			guidanceOn = true;
			inputTipNum.clear();
			for (int i = 0;i < 6;i++){
				inputTipNum.push_back(0);
			}
			inputTipFigure = 0;
			tradeFlow = 8;
		}
	}else if (tradeFlow == 13){	//購入過多
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
			guidanceOn = true;
			tradeFlow = 8;
		}
	}else if (tradeFlow == 14){	//予想
		if (xPush || yPush || punchPush || selectPush){
			guidanceOn = true;
			battleNowTipster++;
		}
		if (battleNowTipster >= battleTipsterNum || kickPush || startPush){
			guidanceOn = true;
			tradeFlow = 1;
		}
	}else if (tradeFlow == 15){	//渡世人券確認
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush){
			guidanceOn = true;
			tradeFlow = 1;
		}
	}else if (tradeFlow == 16){	//完了確認
		if (xPush > 0) menuCursorX++;
		else if (xPush < 0) menuCursorX--;
		if (menuCursorX > 1) menuCursorX--;
		else if (menuCursorX < 0) menuCursorX++;
		if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
			guidanceOn = true;
			tradeFlow = 1;
		}else if (punchPush > 0 && menuCursorX == 0){
			guidanceOn = true;
			tradeFlow = 17;
		}
	}else if (tradeFlow == 17){	//完了挨拶
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush){
			guidanceOn = true;
			menuCursorY = 0;
			tradeFlow = 1;
			do {
				tradeTurn++;
			}while (tradeTurn < joinGamble.size() && !joinGamble[tradeTurn]);
			if (tradeTurn >= playerNum + COMNum){		//格闘開始挨拶
				tradeFlow = 18;
				tradeTurn = 0;
			}
		}
	}else if (tradeFlow == 18){	//格闘開始挨拶
		//格闘開始
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush){
			int stageNum = 0;
			int countryNum = 0;
			int areaNum = 0;
			for (int j = 0;j < countryFileNum.size();j++){
				stageNum += countryFileNum[j];
			}
			if (battleStageNum >= stageNum) duelStageOn = true;
			else duelStageOn = false;
			if (!duelStageOn){
				countryNum = 0;
				areaNum = 0;
				for (int j = 0;j <= battleStageNum;j++){
					if (areaNum >= countryFileNum[countryNum]){
						countryNum++;
						areaNum = 0;
					}
					while (countryFileNum[countryNum] == 0){
						countryNum++;
					}
					areaNum++;
				}
				areaNum--;
			}else{
				countryNum = battleStageNum - stageNum;
			}
			stg = new Stage(countryNum, areaNum, duelStageOn, false);
			if (DRAW_MODE == 0) main_Surface->ReleaseDC(hdcDirectX);
			for (int i = 0;i < BattleCharaNum.size();i++){
				//ボスキャラ作成
				if (BattleBossOn[i]){
					int chaNum = BattleCharaNum[i];
					//主役キャラと一致した場合
					for (int k = 0;k < leadingCharaNum.size();k++){
						if (chaNum == leadingCharaNum[k]){
							if (k == 0) chaNum = 0;
							else if (k == 1) chaNum = 2;
							else if (k == 2) chaNum = 4;
							else if (k == 3) chaNum = 5;
						}
					}
					int chaNumBase = BattleCharaNum[i];
					chara.push_back(new Human(
						hdcSurface,
						fcBoss->hdcColoredFace,
						hdcFaceMask,
						fcFollower->hdcColoredFace,
						hdcFollowerFaceMask,
						hdcBody,
						hdcBodyMask,
						fcBoss->facebmp,
						fcFollower->facebmp,
						bodybmp,
						fclt1Boss->hdcColoredFace,
						hdcFaceLeftturn1Mask,
						fclt1Boss->facebmp,
						fclt2Boss->hdcColoredFace,
						hdcFaceLeftturn2Mask,
						fclt2Boss->facebmp,
						fclt3Boss->hdcColoredFace,
						hdcFaceLeftturn3Mask,
						fclt3Boss->facebmp,
						fclt1Follower->hdcColoredFace,
						hdcFollowerFaceLeftturn1Mask,
						fclt1Follower->facebmp,
						fclt2Follower->hdcColoredFace,
						hdcFollowerFaceLeftturn2Mask,
						fclt2Follower->facebmp,
						fclt3Follower->hdcColoredFace,
						hdcFollowerFaceLeftturn3Mask,
						fclt3Follower->facebmp,
						CharaDataName[chaNum],		//キャラの名前
						NULL,		//入力値クラス
						0,  			//プレイヤーの識別
						i + 1,  			//味方の識別
						CharaData[chaNum][4],  			//ＣＰＵ思考の識別
						CharaData[chaNum][0],	 			//顔の識別
						true,			//顔タイプ判定
						chaNum,	 			//キャラ番号
						true,			//ボス判定
						CharaData[chaNum][6],  			//所持金
						charX[0],					//キャラのx座標
						charY[0],					//キャラのy座標
						0.0,					//キャラのz座標
						topographyZ,		//地形情報
						(i + 1) % 2,				//キャラの向き 0:左、1:右
						cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 0),			//キャラのパンチ力
						cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 1),			//キャラのキック力
						cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 2),			//キャラの武器力
						cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 3),			//キャラの投げ
						cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 4),			//キャラの素早さ
						cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 5),			//キャラのばね
						cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 6),			//キャラの防御力
						cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 7),			//キャラの打たれ強さ
						cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力
						cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力上限
						cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力
						cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力上限
						SpecialData[chaNum],		//使える必殺技
						ClothesColor[CharaData[chaNum][7]],
						SkinColor[CharaData[chaNum][8]],
						LineColor[CharaData[chaNum][9]],
						EyeColor[CharaData[chaNum][10]],
						i			//バーの位置
					));
					//アイテム装備
					for (int k = 0;k < EquipData[chaNum].size() + HardEquipData[chaNum].size();k++){
						if (k >= EquipData[chaNum].size() && difficulty <= 3) break;
						int equipNum;
						if (k < EquipData[chaNum].size()) equipNum = EquipData[chaNum][k];
						else equipNum = HardEquipData[chaNum][k - EquipData[chaNum].size()];
						if (equipNum == 0) chara.back()->status->snowCleatOn = true;
						else if (equipNum == 1) chara.back()->status->spikeCleatOn = true;
						else if (equipNum == 2) chara.back()->status->camelCleatOn = true;
						else if (equipNum == 3) chara.back()->status->kappaCleatOn = true;
						else if (equipNum == 4) chara.back()->status->airFreeOn = true;
						else if (equipNum == 5) chara.back()->status->magicRecoverOn = true;
						else if (equipNum == 6) chara.back()->status->merikenOn = true;
						else if (equipNum == 7) chara.back()->status->stickOn = true;
						else if (equipNum == 8) chara.back()->status->yawaraOn = true;
						else if (equipNum == 9) chara.back()->status->coolerOn = true;
						else if (equipNum == 10) chara.back()->status->drainOn = true;
						else if (equipNum == 11) chara.back()->status->thornOn = true;
						else if (equipNum == 12) chara.back()->status->criticalOn = true;
						else if (equipNum == 13) chara.back()->status->kungfuOn = true;
						else if (equipNum == 14) chara.back()->status->paralyzeOn = true;
						else if (equipNum == 15) chara.back()->status->tenguOn = true;
						else if (equipNum == 16) chara.back()->status->goddessOn = true;
						else if (equipNum == 17) chara.back()->status->tumbleOn = true;
						else if (equipNum == 18) chara.back()->status->slipperyOn = true;
						else if (equipNum == 19) chara.back()->status->specialMasterOn = true;
						else if (equipNum == 20) chara.back()->status->yamadaScrollOn = true;
						else if (equipNum == 21) chara.back()->status->carelessOn = true;
						else if (equipNum == 22) chara.back()->status->ironOn = true;
						else if (equipNum == 23) chara.back()->status->sankichiOn = true;
						else if (equipNum == 24) chara.back()->status->blowOn = true;
						else if (equipNum == 25) chara.back()->status->bomberOn = true;
						else if (equipNum == 26) chara.back()->status->malevolentOn = true;
						else if (equipNum == 27) chara.back()->status->wrathOn = true;
						else if (equipNum == 28) chara.back()->status->reverseOn = true;
						else if (equipNum == 29) chara.back()->status->staggerOn = true;
						else if (equipNum == 30) chara.back()->status->reduceOn = true;
						else if (equipNum == 31) chara.back()->status->firepowerOn = true;
						else if (equipNum == 32) chara.back()->status->lightOn = true;
						else if (equipNum == 33) chara.back()->status->patienceOn = true;
						else if (equipNum == 34) chara.back()->status->zantetsuOn = true;
						else if (equipNum == 35) chara.back()->status->firefightOn = true;
						else if (equipNum == 36) chara.back()->status->medusaOn = true;
						else if (equipNum == 37) chara.back()->status->elbowOn = true;
						else if (equipNum == 38) chara.back()->status->venomOn = true;
						else if (equipNum == 39) chara.back()->status->cancelOn = true;
					}
					if (duelBringWeapon[i] == 1) chara.back()->status->weaponCall = 12;
					else if (duelBringWeapon[i] == 2) chara.back()->status->weaponCall = 13;
					else if (duelBringWeapon[i] == 3) chara.back()->status->weaponCall = 14;
					else if (duelBringWeapon[i] == 4) chara.back()->status->weaponCall = 15;
					else if (duelBringWeapon[i] == 5) chara.back()->status->weaponCall = 16;
					else if (duelBringWeapon[i] == 6) chara.back()->status->weaponCall = 17;
					int revise;
					if (difficulty == 0) revise = -255;
					else if (difficulty == 1) revise = -16;
					else if (difficulty == 2) revise = -8;
					else if (difficulty == 3) revise = 0;
					else if (difficulty == 4) revise = 8;
					else if (difficulty == 5) revise = 16;
					else if (difficulty == 6) revise = 64;
					chara.back()->status->pStatus += revise;
					chara.back()->status->kStatus += revise;
					chara.back()->status->wStatus += revise;
					chara.back()->status->tStatus += revise;
					chara.back()->status->aStatus += revise;
					chara.back()->status->jStatus += revise;
					chara.back()->status->gStatus += revise;
					chara.back()->status->hStatus += revise;
					chara.back()->status->eMStatus += revise * 2;
					chara.back()->status->sMStatus += revise * 2;
					if (chara.back()->status->pStatus < 0) chara.back()->status->pStatus = 0;
					if (chara.back()->status->kStatus < 0) chara.back()->status->kStatus = 0;
					if (chara.back()->status->wStatus < 0) chara.back()->status->wStatus = 0;
					if (chara.back()->status->tStatus < 0) chara.back()->status->tStatus = 0;
					if (chara.back()->status->aStatus < 0) chara.back()->status->aStatus = 0;
					if (chara.back()->status->jStatus < 0) chara.back()->status->jStatus = 0;
					if (chara.back()->status->gStatus < 0) chara.back()->status->gStatus = 0;
					if (chara.back()->status->hStatus < 0) chara.back()->status->hStatus = 0;
					if (chara.back()->status->eStatus < 0) chara.back()->status->eStatus = 0;
					if (chara.back()->status->eMStatus < 0) chara.back()->status->eMStatus = 0;
					if (chara.back()->status->sStatus <= 0) chara.back()->status->sStatus = 1;
					if (chara.back()->status->sMStatus <= 0) chara.back()->status->sMStatus = 1;
					coma.push_back(new COMAction(
						chara.back(),
						stg,			//地形
						ststcha[stg->colorType],		//文字
						spc[1],			//台詞データ
						COMDataName[chara.back()->status->COMdata],		//思考情報
						COMData[chara.back()->status->COMdata]		//思考情報
					));
					chara.back()->status->eStatus = chara.back()->status->eMStatus;
					chara.back()->status->sStatus = chara.back()->status->sMStatus;
				//手下キャラ作成
				}else{
					SpecialDataEmpty.clear();
					chara.push_back(new Human(
						hdcSurface,
						fcBoss->hdcColoredFace,
						hdcFaceMask,
						fcFollower->hdcColoredFace,
						hdcFollowerFaceMask,
						hdcBody,
						hdcBodyMask,
						fcBoss->facebmp,
						fcFollower->facebmp,
						bodybmp,
						fclt1Boss->hdcColoredFace,
						hdcFaceLeftturn1Mask,
						fclt1Boss->facebmp,
						fclt2Boss->hdcColoredFace,
						hdcFaceLeftturn2Mask,
						fclt2Boss->facebmp,
						fclt3Boss->hdcColoredFace,
						hdcFaceLeftturn3Mask,
						fclt3Boss->facebmp,
						fclt1Follower->hdcColoredFace,
						hdcFollowerFaceLeftturn1Mask,
						fclt1Follower->facebmp,
						fclt2Follower->hdcColoredFace,
						hdcFollowerFaceLeftturn2Mask,
						fclt2Follower->facebmp,
						fclt3Follower->hdcColoredFace,
						hdcFollowerFaceLeftturn3Mask,
						fclt3Follower->facebmp,
						FollowerDataName[(BattleCharaNum[i] - battleBossMaxNum) / 20][(BattleCharaNum[i] - battleBossMaxNum) % 20],		//キャラの名前
						NULL,		//入力値クラス
						0,  			//プレイヤーの識別
						i + 1,  			//味方の識別
						FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][2],  			//ＣＰＵ思考の識別
						(BattleCharaNum[i] - battleBossMaxNum) % 20,	 			//顔の識別
						false,			//顔タイプ判定
						(BattleCharaNum[i] - battleBossMaxNum) / 20,	 			//キャラ番号
						true,			//ボス判定
						FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][3],  			//所持金
						charX[0],					//キャラのx座標
						charY[0],					//キャラのy座標
						0.0,					//キャラのz座標
						topographyZ,		//地形情報
						(i + 1) % 2,				//キャラの向き 0:左、1:右
						cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 0),			//キャラのパンチ力
						cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 1),			//キャラのキック力
						cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 2),			//キャラの武器力
						cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 3),			//キャラの投げ
						cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 4),			//キャラの素早さ
						cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 5),			//キャラのばね
						cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 6),			//キャラの防御力
						cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 7),			//キャラの打たれ強さ
						cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 8),			//キャラの気力
						cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 8),			//キャラの気力上限
						cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 9),			//キャラの体力
						cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 9),			//キャラの体力上限
						SpecialDataEmpty,		//使える必殺技
						ClothesColor[FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][4]],
						SkinColor[FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][5]],
						LineColor[FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][6]],
						EyeColor[FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][7]],
						i			//バーの位置
					));
					if (duelBringWeapon[i] == 1) chara.back()->status->weaponCall = 12;
					else if (duelBringWeapon[i] == 2) chara.back()->status->weaponCall = 13;
					else if (duelBringWeapon[i] == 3) chara.back()->status->weaponCall = 14;
					else if (duelBringWeapon[i] == 4) chara.back()->status->weaponCall = 15;
					else if (duelBringWeapon[i] == 5) chara.back()->status->weaponCall = 16;
					else if (duelBringWeapon[i] == 6) chara.back()->status->weaponCall = 17;
					int revise;
					if (difficulty == 0) revise = -255;
					else if (difficulty == 1) revise = -16;
					else if (difficulty == 2) revise = -8;
					else if (difficulty == 3) revise = 0;
					else if (difficulty == 4) revise = 8;
					else if (difficulty == 5) revise = 16;
					else if (difficulty == 6) revise = 64;
					chara.back()->status->pStatus += revise;
					chara.back()->status->kStatus += revise;
					chara.back()->status->wStatus += revise;
					chara.back()->status->tStatus += revise;
					chara.back()->status->aStatus += revise;
					chara.back()->status->jStatus += revise;
					chara.back()->status->gStatus += revise;
					chara.back()->status->hStatus += revise;
					chara.back()->status->eMStatus += revise * 2;
					chara.back()->status->sMStatus += revise * 2;
					if (chara.back()->status->pStatus < 0) chara.back()->status->pStatus = 0;
					if (chara.back()->status->kStatus < 0) chara.back()->status->kStatus = 0;
					if (chara.back()->status->wStatus < 0) chara.back()->status->wStatus = 0;
					if (chara.back()->status->tStatus < 0) chara.back()->status->tStatus = 0;
					if (chara.back()->status->aStatus < 0) chara.back()->status->aStatus = 0;
					if (chara.back()->status->jStatus < 0) chara.back()->status->jStatus = 0;
					if (chara.back()->status->gStatus < 0) chara.back()->status->gStatus = 0;
					if (chara.back()->status->hStatus < 0) chara.back()->status->hStatus = 0;
					if (chara.back()->status->eStatus < 0) chara.back()->status->eStatus = 0;
					if (chara.back()->status->eMStatus < 0) chara.back()->status->eMStatus = 0;
					if (chara.back()->status->sStatus <= 0) chara.back()->status->sStatus = 1;
					if (chara.back()->status->sMStatus <= 0) chara.back()->status->sMStatus = 1;
					coma.push_back(new COMAction(
						chara.back(),
						stg,			//地形
						ststcha[stg->colorType],		//文字
						spc[1],			//台詞データ
						COMDataName[chara.back()->status->COMdata],		//思考情報
						COMData[chara.back()->status->COMdata]		//思考情報
					));
					chara.back()->status->eStatus = chara.back()->status->eMStatus;
					chara.back()->status->sStatus = chara.back()->status->sMStatus;
				}
			}
			DeleteDC(hdcBack);
			DeleteDC(hdcObject);
			ZeroMemory(&backbmp, sizeof(BITMAP));
			ZeroMemory(&objectbmp, sizeof(BITMAP));
			DeleteObject(hBackbmp);
			DeleteObject(hObjectbmp);
			DeleteDC(hdcObjectMask);
			DeleteObject(hObjectMaskbmp);
			DeleteDC(hdcDefault);
			DeleteObject(hDefaultbmp);
			ZeroMemory(&defaultbmp, sizeof(BITMAP));
			//背景画像読み込み							
			if (!duelStageOn){
				sprintf(fileChar, "Stages/Stage%d-%d.bmp", countryNum, areaNum);
			}else{
				sprintf(fileChar, "Stages/DuelStage%d.bmp", countryNum);
			}
			hDefaultbmp = (HBITMAP)LoadImage(
				NULL, fileChar, IMAGE_BITMAP,
				0, 0, LR_LOADFROMFILE
			);
			GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
			hdcDefault = CreateCompatibleDC(NULL);
			SelectObject(hdcDefault, hDefaultbmp);
			//拡大画像作成
//			bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//			bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//			hBackbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
			hBackbmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
			GetObject(hBackbmp, sizeof(BITMAP), &backbmp);
			hdcBack = CreateCompatibleDC(NULL);
			SelectObject(hdcBack, hBackbmp);
			StretchBlt(
				hdcBack, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2,
				hdcDefault, 0, 0, defaultbmp.bmWidth, defaultbmp.bmHeight,
				SRCCOPY
			);
			DeleteDC(hdcDefault);
			DeleteObject(hDefaultbmp);
		
			//オブジェクト画像読み込み							
			if (!duelStageOn){
				sprintf(fileChar, "Stages/Stage%d-%d_Object.bmp", countryNum, areaNum);
			}else{
				sprintf(fileChar, "Stages/DuelStage%d_Object.bmp", countryNum);
			}
			hDefaultbmp = (HBITMAP)LoadImage(
				NULL, fileChar, IMAGE_BITMAP,
				0, 0, LR_LOADFROMFILE
			);
			GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
			hdcDefault = CreateCompatibleDC(NULL);
			SelectObject(hdcDefault, hDefaultbmp);
			//拡大画像作成
//			bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//			bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//			hObjectbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
			hObjectbmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
			GetObject(hObjectbmp, sizeof(BITMAP), &objectbmp);
			hdcObject = CreateCompatibleDC(NULL);
			SelectObject(hdcObject, hObjectbmp);
			StretchBlt(
				hdcObject, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2,
				hdcDefault, 0, 0, defaultbmp.bmWidth, defaultbmp.bmHeight,
				SRCCOPY
			);
			//マスク画像作成
			hMonobmp = CreateBitmap(defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, 1, 1, NULL);
			hdcMono = CreateCompatibleDC(NULL);
			SelectObject(hdcMono, hMonobmp);
			bkcolor = SetBkColor(hdcObject, RGB(0, 200, 200));
			BitBlt(hdcMono, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcObject, 0, 0, SRCCOPY);
			SetBkColor(hdcObject, bkcolor);
//			bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//			bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//			hObjectMaskbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
			hObjectMaskbmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
			hdcObjectMask = CreateCompatibleDC(NULL);
			SelectObject(hdcObjectMask, hObjectMaskbmp);
			BitBlt(hdcObjectMask, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcMono, 0, 0, NOTSRCCOPY);
			BitBlt(hdcObject, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcObjectMask, 0, 0, MERGEPAINT);
			DeleteDC(hdcMono);
			DeleteObject(hMonobmp);
			DeleteDC(hdcDefault);
			DeleteObject(hDefaultbmp);
			if (DRAW_MODE == 0) main_Surface->ReleaseDC(hdcDirectX);
			//バー情報受け渡し
			for (int i = 0;i < chara.size();i++){
				chara[i]->Recieve(cs[stg->colorType]->hdcColoredConsum, cs.back()->hdcColoredConsum, consumbmp, dm->hdcDamage, dm->hdcDamageMask, dm->damagebmp);
			}
			//配置
			for (int i = 0;i < chara.size();i++){
				if (chara[i]->status->weaponType == 1){
					chara[i]->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
					stg->DuelStandPointReset(chara[i]->status);
				}
			}
			backX = 0.0;
			for (int i = 0;i < chara.size();i++) backX += chara[i]->status->x;
			backX /= chara.size();
			if (304.0 - backX > 0.0 || 304.0 - backX < 640.0 - backbmp.bmWidth){
				double gosa = 0.0;
				if (backX - 304.0 < 0.0){
					gosa = backX - 304.0;
				}else if (backX - 304.0 > 640.0 - backbmp.bmWidth){
					gosa = 640.0 - backbmp.bmWidth + backX - 304.0;
				}
				backX -= gosa;
			}
			backX = 304.0 - backX;
			
			//ステージ武器配置
			bool weapOn;
			int weapNum;
			if (weaponMaxNum <= stg->WeaponType.size()) weapNum = weaponMaxNum;
			else weapNum = stg->WeaponType.size();
			for (int i = 0;i < weapNum;i++){
				weapOn = true;
				if (weaponMaxNum <= stg->WeaponType.size()) weapOn = (int)(rand() * 2 / (1.0 + RAND_MAX));
				if (weapOn){
					weapon.clear();
					if (stg->fieldType == 0){	//街タイプ
						if (stg->WeaponType[i] == 0){
							for (int j = 0;j < 3;j++){
								weapon.push_back(2);	//戸板
								weapon.push_back(6);	//大八車
							}
							for (int j = 0;j < 2;j++){
								weapon.push_back(11);	//石ころ
							}
							weapon.push_back(4);	//切り株
						}else if (stg->WeaponType[i] == 1){
							for (int j = 0;j < 3;j++){
								weapon.push_back(3);	//桶
								weapon.push_back(6);	//大八車
							}
							for (int j = 0;j < 2;j++){
								weapon.push_back(4);	//切り株
							}
							weapon.push_back(5);	//岩
						}else if (stg->WeaponType[i] == 2){
							for (int j = 0;j < 3;j++){
								weapon.push_back(2);	//戸板
								weapon.push_back(3);	//桶
							}
							for (int j = 0;j < 2;j++){
								weapon.push_back(5);	//岩
							}
							weapon.push_back(11);	//石ころ
						}
					}else if (stg->fieldType == 1){	//自然タイプ
						if (stg->WeaponType[i] == 0){
							for (int j = 0;j < 3;j++){
								weapon.push_back(4);	//切り株
								weapon.push_back(5);	//岩
							}
							for (int j = 0;j < 2;j++){
								weapon.push_back(6);	//大八車
							}
							weapon.push_back(3);	//桶
						}else if (stg->WeaponType[i] == 1){
							for (int j = 0;j < 3;j++){
								weapon.push_back(4);	//切り株
								weapon.push_back(11);	//石ころ
								}
							for (int j = 0;j < 2;j++){
								weapon.push_back(2);	//戸板
							}
							weapon.push_back(6);	//大八車
						}else if (stg->WeaponType[i] == 2){
							for (int j = 0;j < 3;j++){
								weapon.push_back(5);	//岩
								weapon.push_back(11);	//石ころ
							}
							for (int j = 0;j < 2;j++){
								weapon.push_back(3);	//桶
							}
							weapon.push_back(2);	//戸板
						}
					}
					rnd = (int)(rand() * weapon.size() / (1.0 + RAND_MAX));
					chara.push_back(new Weapon(
						hdcSurface,
						we->hdcCompleteWeapon,			//色加工された完成品武器画像のデバイス
						hdcWeaponMask,			//色加工された完成品武マスク器画像のデバイス
						hdcWeaponBlack,				//武器ブラック画像のデバイス
						we->weaponbmp,		//武器画像データ構造体
						15,  			//キャラの識別
						weapon[rnd],	 		//武器種類の識別
						0.0,					//キャラのx座標
						0.0,					//キャラのy座標
						0.0,					//キャラのz座標
						topographyZ,		//地形情報
						1				//キャラの向き 0:左、1:右
					));
					stg->WeaponPointReset(chara.back()->status, i);
					weapon.clear();
				}
			}
			for (int i = 0;i < stg->ObjectGX.size();i++){
				chara.push_back(new Back(
					hdcSurface,
					hdcObject,
					hdcObjectMask,
					objectbmp,
					i + 8,  			//キャラの識別
					stg->ObjectGX[i],				//使用画像のｘ座標
					stg->ObjectGY[i],				//使用画像のｙ座標
					stg->ObjectGWidth[i],			//使用画像の幅
					stg->ObjectGHeight[i],			//使用画像の高さ
					stg->ObjectType[i],				//キャラのタイプ
					stg->ObjectSX[i],				//キャラのx座標
					stg->ObjectSY[i],				//キャラのy座標
					stg->ObjectSZ[i],				//キャラのz座標
					stg->ObjectSWidth[i],			//キャラの幅
					stg->ObjectSDepth[i],			//キャラの奥行き
					stg->ObjectSHeight[i]			//キャラの高さ
				));
				charX[i + 8] = stg->ObjectSX[i];
				charY[i + 8] = stg->ObjectSY[i];
			}

			//移動オブジェクト読み込み
			for (int i = 0;i < stg->moveObjectType.size();i++){
				chara.push_back(new Back(
					hdcSurface,
					hdcObject,
					hdcObjectMask,
					objectbmp,
					i + 10,  			//キャラの識別
					stg->moveObjectType[i],				//移動オブジェクト
					stg->moveObjectGraphic[i],				//使用画像
					stg->moveObjectX[i],				//キャラのx座標
					stg->moveObjectY[i],				//キャラのy座標
					stg->moveObjectZ[i],				//キャラのz座標
					stg->moveObjectWidth[i],				//キャラの幅
					stg->moveObjectDepth[i],				//キャラの奥行き
					stg->moveObjectHeight[i],				//キャラの高さ
					stg->moveObjectAttribute[i]				//キャラの属性
				));
				//時間調整
				if (!stg->time.empty()){
					for (int j = 0;j < stg->time[0];j++){
						//ステージ移動
						for (int k = 0;k < stg->objectMoveTime.size();k++){
							if (stg->objectMoveObject[k] == i){
								if (stg->objectMovePassage[k] == j){
									if (stg->objectMoveAction[k] == 0){		//オブジェクト移動
										chara.back()->status->moveX = (double)(stg->objectMove0[k]) / 100.0;
										chara.back()->status->moveY = (double)(stg->objectMove1[k]) / 100.0;
										chara.back()->status->moveZ = (double)(stg->objectMove2[k]) / 100.0;
									}else if (stg->objectMoveAction[k] == 1){		//グラフィック変更
										chara.back()->status->moveObjectGraphic = stg->objectMove0[k];
									}else if (stg->objectMoveAction[k] == 3){		//オブジェクトを初期位置に
										chara.back()->status->moveX = 0.0;
										chara.back()->status->moveY = 0.0;
										chara.back()->status->moveZ = 0.0;
										chara.back()->status->moveObjectGraphic = stg->moveObjectGraphic[i];
										chara.back()->status->x = stg->moveObjectX[i];
										chara.back()->status->y = stg->moveObjectY[i];
										chara.back()->status->z = stg->moveObjectZ[i];
										chara.back()->status->width = stg->moveObjectWidth[i];
										chara.back()->status->widthdefault = stg->moveObjectWidth[i];
										chara.back()->status->depth = stg->moveObjectDepth[i];
										chara.back()->status->height = stg->moveObjectHeight[i];
									}
								}
							}
						}
						chara.back()->Move();
					}
				}
				if (chara.back()->status->moveObjectGraphic >= 0){
					chara.back()->bodyPosx = stg->moveGraphicGX[chara.back()->status->moveObjectGraphic];
					chara.back()->bodyPosy = stg->moveGraphicGY[chara.back()->status->moveObjectGraphic];
					chara.back()->bodyWidth = stg->moveGraphicGWidth[chara.back()->status->moveObjectGraphic];
					chara.back()->bodyHeight = stg->moveGraphicGHeight[chara.back()->status->moveObjectGraphic];
					chara.back()->bodyGapx = stg->moveGraphicX[chara.back()->status->moveObjectGraphic];
					chara.back()->bodyGapy = stg->moveGraphicY[chara.back()->status->moveObjectGraphic];
					chara.back()->bodyGapz = stg->moveGraphicZ[chara.back()->status->moveObjectGraphic];
					chara.back()->defaultBodyPosx = chara.back()->bodyPosx;
				}
			}
			
			bk = new Back(
				hdcSurface,
				hdcBack,
				hdcBackMask,
				backbmp,
				0,
				0,						//使用画像のｘ座標
				0,						//使用画像のｙ座標
				0,						//使用画像の幅
				0,						//使用画像の高さ
				stg->aniType,						//キャラのタイプ
				backX,					//キャラのx座標
				0.0,					//キャラのy座標
				0.0,					//キャラのz座標
				0.0,					//キャラの幅
				0.0,					//キャラの奥行き
				0.0						//キャラの高さ
			);
			for (int i = 0;i < chara.size();i++){
				if (chara[i]->status->weaponType == 1) chara[i]->status->screenX = 304.0;
			}
			
			Menu = 0;
			battleOn = true;
			battleDrawOn = false;
			duelOn = true;
			duelType = 0;
			duelFrame = 1;
			duelSecond = 0;
			if (difficulty == 0) duelMinute = 2;
			else if (difficulty == 1) duelMinute = 2;
			else if (difficulty == 2) duelMinute = 3;
			else if (difficulty == 3) duelMinute = 3;
			else if (difficulty == 4) duelMinute = 4;
			else if (difficulty == 5) duelMinute = 5;
			else if (difficulty == 6) duelMinute = 6;
			cursorCount = 0;
			areachangeInitOn = true;
			rank = BattleCharaNum.size();
			duelWait = 64;
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
			bgms[0]->stop();
			if (bgms[0]) delete bgms[0];
			bgms[0] = NULL;
			//サウンド読み込み
			if (!duelStageOn){
				sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
				sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
			}else{
				sprintf(fileChar, "Bgms/Duel%d.wav", countryNum);
				sprintf(fileIntroChar, "Bgms/Duel%d.txt", countryNum);
			}
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			//ＢＧＭランダム再生
			bool bossExist = false;
			for (int i = 0;i < BattleBossOn.size();i++){
				if (BattleBossOn[i]) bossExist = true;
			}
			if (!bgms[0]->pDSData && bossExist){
				do {
					rnd = (int)(rand() * BattleCharaNum.size() / (1.0 + RAND_MAX));
				}while (!BattleBossOn[rnd]);
				//ボスキャラ
				if (BattleBossOn[rnd]){
					if (bgms[0]) delete bgms[0];
					int chaNum = BattleCharaNum[rnd];
					//主役キャラと一致した場合
					for (int k = 0;k < leadingCharaNum.size();k++){
						if (chaNum == leadingCharaNum[k]){
							if (k == 0) chaNum = 0;
							else if (k == 1) chaNum = 2;
							else if (k == 2) chaNum = 4;
							else if (k == 3) chaNum = 5;
						}
					}
					sprintf(fileChar, "Bgms/Boss%d.wav", CharaData[chaNum][11]);
					sprintf(fileIntroChar, "Bgms/Boss%d.txt", CharaData[chaNum][11]);
					bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				}
			}
			//３Ｄサウンドリスナー配置
			listenerX = 320.0;
			listenerY = (406.0 - (double)(stg->topographyDepth - 1) * 4.0 / 2.0) ;
			listenerZ = 0.0;
			pDSListener->SetPosition(listenerX / 40.0, listenerZ / 40.0, -listenerY / 40.0, DS3D_IMMEDIATE);	// 位置(0,0,0)
			pDSListener->SetVelocity(0, 0, 0, DS3D_IMMEDIATE);	// 速度(0,0,0)
		}
	}else if (tradeFlow == 19){	//結果表示
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush){
			guidanceOn = true;
			do {
				tradeTurn++;
			}while (tradeTurn < joinGamble.size() && !joinGamble[tradeTurn]);
			if (tradeTurn >= playerNum + COMNum){		//次の試合挨拶
				tradeFlow = 20;
				tradeTurn = 0;
				while (!joinGamble[tradeTurn]){
					tradeTurn++;
				}
			}
		}
	}else if (tradeFlow == 20){	//次の格闘挨拶
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush){
			guidanceOn = true;
			tradeFlow = 0;
		}
	}else if (tradeFlow == 21){	//終了確認
		if (xPush > 0) menuCursorX++;
		else if (xPush < 0) menuCursorX--;
		if (menuCursorX > 1) menuCursorX--;
		else if (menuCursorX < 0) menuCursorX++;
		if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
			guidanceOn = true;
			tradeFlow = 1;
		}else if (punchPush > 0 && menuCursorX == 0){
			guidanceOn = true;
			tradeFlow = 1;
			menuCursorY = 0;
			joinGamble[tradeTurn] = false;
			do {
				tradeTurn++;
			}while (tradeTurn < joinGamble.size() && !joinGamble[tradeTurn]);
			if (tradeTurn >= playerNum + COMNum){		//格闘開始挨拶
				bool leaveOn = true;
				for (int i = 0;i < joinGamble.size();i++){
					if (joinGamble[i]) leaveOn = false;
				}
				if (leaveOn) tradeFlow = 22;
				else tradeFlow = 18;
				tradeTurn = 0;
			}
		}
	}else if (tradeFlow == 22){	//終了
		if (xPush || yPush || punchPush || kickPush || selectPush || startPush || speakCount[0] == 0){
			Menu = 0;
			indicationPage = 0;
			indicationX = 0;
			mainCharaMove.clear();
			mainCharaCount.clear();
			pastFamily.clear();
			BattleCharaNum.clear();
			BattleBossOn.clear();
			BattleMagnification.clear();
			battleBossMaxNum = 0;
			battleBetList.clear();
			battleBetMoney.clear();
			battleStageNum = 0;
			battleHallOn = false;
			BattleQuinella.clear();
			battleNowTipster = 0;
			BattleExpectType.clear();
			BattleFavoriteNum.clear();
			battleOn = false;
			battleDrawOn = false;
			BattleCorrectOn.clear();
			joinGamble.clear();
			duelStageOn = false;
			duelBringWeapon.clear();
			if (!supportingChara.empty()){
				delete supportingChara.back();
				supportingChara.pop_back();
			}
			battleOn = false;
			battleDrawOn = false;
			duelOn = false;
			duelType = 0;
			duelFrame = 0;
			duelSecond = 0;
			duelMinute = 0;
			//キャラ情報初期化
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
			if (stg){
				delete stg;
				stg = NULL;
			}
			stg = BattleOutStg;
			BattleOutStg = NULL;
			while (!chara.empty()){
				delete chara.back();
				chara.back() = NULL;
			}
			chara = BattleOutChara;
			BattleOutChara.clear();
			while (!coma.empty()){
				delete coma.back();
				coma.back() = NULL;
			}
			coma = BattleOutComa;
			BattleOutComa.clear();
			if (bk){
				delete bk;
				bk = NULL;
			}
			bk = BattleOutBk;
			BattleOutBk = NULL;
		
			DeleteDC(hdcBack);
			DeleteDC(hdcObject);
			ZeroMemory(&backbmp, sizeof(BITMAP));
			ZeroMemory(&objectbmp, sizeof(BITMAP));
			DeleteObject(hBackbmp);
			DeleteObject(hObjectbmp);
			DeleteDC(hdcObjectMask);
			DeleteObject(hObjectMaskbmp);
			DeleteDC(hdcDefault);
			DeleteObject(hDefaultbmp);
			ZeroMemory(&defaultbmp, sizeof(BITMAP));
			
			hdcBack = hdcBattleBack;
			hdcObject = hdcBattleObject;
			backbmp = battleBackbmp;
			objectbmp = battleObjectbmp;
			hBackbmp = hBattleBackbmp;
			hObjectbmp = hBattleObjectbmp;
			hdcObjectMask = hdcBattleObjectMask;
			hObjectMaskbmp = hBattleObjectMaskbmp;
			
			hdcBattleBack = NULL;
			hdcBattleObject = NULL;
			hBattleBackbmp = NULL;
			hBattleObjectbmp = NULL;
			hdcBattleObjectMask = NULL;
			hBattleObjectMaskbmp = NULL;
			
			if (bgms[0]) delete bgms[0];
			sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
			sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			if (!bossOn){
				bgms[0]->play(true);
			}else{
				bgms[1]->play(true);
			}
		}
	}
		
		
		
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(27, 63, 95));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	if (tradeFlow == 0 || (tradeFlow >= 2 && tradeFlow <= 7) || tradeFlow == 14){
		Rectangle(hdcSurface, 0, 0, 641, 401);
	}else{
		Rectangle(hdcSurface, 0, 80, 641, 401);
	}
	
	string strr;
	//参戦キャラ表示
	if ((tradeFlow == 0 && !guidanceOn) || tradeFlow == 2 || (tradeFlow >= 2 && tradeFlow <= 7) || tradeFlow == 14){
		str = "心　すてーじ　心";
		stcha[0]->Draw(hdcSurface, str, 256, 32);
		str = duelStageName[battleStageNum];
		stcha[0]->Draw(hdcSurface, str, 256, 64);
		str = "心　あな　心";
		stcha[0]->Draw(hdcSurface, str, 256, 96);
		if (battleHallOn) str = "あり";
		else str = "なし";
		stcha[0]->Draw(hdcSurface, str, 256, 128);
		for (int i = 0;i < BattleCharaNum.size();i++){
			int chaNum = BattleCharaNum[i];
			//主役キャラと一致した場合
			if (BattleBossOn[i]){
				for (int k = 0;k < leadingCharaNum.size();k++){
					if (chaNum == leadingCharaNum[k]){
						if (k == 0) chaNum = 0;
						else if (k == 1) chaNum = 2;
						else if (k == 2) chaNum = 4;
						else if (k == 3) chaNum = 5;
					}
				}
			}
			int chaNumBase = BattleCharaNum[i];
			//体描画
			int chaX, chaY;
			int posX, posY;
			int width, height;
			if (cursorCount >= 8 && cursorCount < 16){
				posX = 17 * 2; posY = 0 * 2;
				width = 17 * 2; height = 24 * 2;
				if (i < 4){
					chaX = 32; chaY = 46 + i * 48 * 2;
				}else{
					chaX = 432; chaY = -338 + i * 48 * 2;
				}
			}else if (cursorCount >= 24 && cursorCount < 32){
				posX = 34 * 2; posY = 0 * 2;
				width = 17 * 2; height = 24 * 2;
				if (i < 4){
					chaX = 32; chaY = 46 + i * 48 * 2;
				}else{
					chaX = 432; chaY = -338 + i * 48 * 2;
				}
			}else{
				posX = 0 * 2; posY = 0 * 2;
				width = 17 * 2; height = 24 * 2;
				if (i < 4){
					chaX = 32; chaY = 48 + i * 48 * 2;
				}else{
					chaX = 432; chaY = -336 + i * 48 * 2;
				}
			}
			BitBlt(hdcSurface, chaX, chaY, width, height, hdcBodyMask, posX, posY, SRCPAINT);
			int clothesNum;
			int skinNum;
			int lineNum;
			int eyeNum;
			if (BattleBossOn[i]){
				clothesNum = CharaData[chaNum][7];
				skinNum = CharaData[chaNum][8];
				lineNum = CharaData[chaNum][9];
				eyeNum = CharaData[chaNum][10];
			}else{
				clothesNum = FamilyData[(chaNum - battleBossMaxNum) / 20][4];
				skinNum = FamilyData[(chaNum - battleBossMaxNum) / 20][5];
				lineNum = FamilyData[(chaNum - battleBossMaxNum) / 20][6];
				eyeNum = FamilyData[(chaNum - battleBossMaxNum) / 20][7];
			}
			for (int j = 0;j < 3;j++){
				if (j == 0) GetDIBColorTable(hdcBody, 0, 256, rgb);
				else if (j == 1) GetDIBColorTable(fcBoss->hdcColoredFace, 0, 256, rgb);
				else if (j == 2) GetDIBColorTable(fcFollower->hdcColoredFace, 0, 256, rgb);
				rgb[clothesPalette].rgbRed = ClothesColor[clothesNum][0];
				rgb[clothesPalette].rgbGreen = ClothesColor[clothesNum][1];
				rgb[clothesPalette].rgbBlue = ClothesColor[clothesNum][2];
				rgb[skinPalette].rgbRed = SkinColor[skinNum][0];
				rgb[skinPalette].rgbGreen = SkinColor[skinNum][1];
				rgb[skinPalette].rgbBlue = SkinColor[skinNum][2];
				rgb[linePalette].rgbRed = LineColor[lineNum][0];
				rgb[linePalette].rgbGreen = LineColor[lineNum][1];
				rgb[linePalette].rgbBlue = LineColor[lineNum][2];
				rgb[eyePalette].rgbRed = EyeColor[eyeNum][0];
				rgb[eyePalette].rgbGreen = EyeColor[eyeNum][1];
				rgb[eyePalette].rgbBlue = EyeColor[eyeNum][2];
				if (j == 0) SetDIBColorTable(hdcBody, 0, 256, rgb);
				else if (j == 1) SetDIBColorTable(fcBoss->hdcColoredFace, 0, 256, rgb);
				else if (j == 2) SetDIBColorTable(fcFollower->hdcColoredFace, 0, 256, rgb);
			}
			GetDIBColorTable(hdcBody, 0, 256, rgb);
#ifdef	_DEBUG
#else
#endif	// _DEBUG
			if (i + 1 == 1){
				rgb[teamPalette].rgbRed = 255;
				rgb[teamPalette].rgbGreen = 255;
				rgb[teamPalette].rgbBlue = 255;
			}else if (i + 1 == 2){
				rgb[teamPalette].rgbRed = 35;
				rgb[teamPalette].rgbGreen = 59;
				rgb[teamPalette].rgbBlue = 239;
			}else if (i + 1 == 3){
				rgb[teamPalette].rgbRed = 219;
				rgb[teamPalette].rgbGreen = 43;
				rgb[teamPalette].rgbBlue = 0;
			}else if (i + 1 == 4){
				rgb[teamPalette].rgbRed = 0;
				rgb[teamPalette].rgbGreen = 147;
				rgb[teamPalette].rgbBlue = 59;
			}else if (i + 1 == 5){
				rgb[teamPalette].rgbRed = 102;
				rgb[teamPalette].rgbGreen = 102;
				rgb[teamPalette].rgbBlue = 102;
			}else if (i + 1 == 6){
				rgb[teamPalette].rgbRed = 0;
				rgb[teamPalette].rgbGreen = 131;
				rgb[teamPalette].rgbBlue = 139;
			}else if (i + 1 == 7){
				rgb[teamPalette].rgbRed = 143;
				rgb[teamPalette].rgbGreen = 0;
				rgb[teamPalette].rgbBlue = 119;
			}else if (i + 1 == 8){
				rgb[teamPalette].rgbRed = 139;
				rgb[teamPalette].rgbGreen = 115;
				rgb[teamPalette].rgbBlue = 0;
			}
//			if (i + 1 == 1){
//				rgb[teamPalette].rgbRed = 255;
//				rgb[teamPalette].rgbGreen = 255;
//				rgb[teamPalette].rgbBlue = 255;
//			}else if (i + 1 == 2){
//				rgb[teamPalette].rgbRed = 35;
//				rgb[teamPalette].rgbGreen = 59;
//				rgb[teamPalette].rgbBlue = 239;
//			}else if (i + 1 == 3){
//				rgb[teamPalette].rgbRed = 219;
//				rgb[teamPalette].rgbGreen = 43;
//				rgb[teamPalette].rgbBlue = 0;
//			}else if (i + 1 == 4){
//				rgb[teamPalette].rgbRed = 0;
//				rgb[teamPalette].rgbGreen = 147;
//				rgb[teamPalette].rgbBlue = 59;
//			}else if (i + 1 == 5){
//				rgb[teamPalette].rgbRed = 0;
//				rgb[teamPalette].rgbGreen = 235;
//				rgb[teamPalette].rgbBlue = 219;
//			}else if (i + 1 == 6){
//				rgb[teamPalette].rgbRed = 255;
//				rgb[teamPalette].rgbGreen = 119;
//				rgb[teamPalette].rgbBlue = 183;
//			}else if (i + 1 == 7){
//				rgb[teamPalette].rgbRed = 255;
//				rgb[teamPalette].rgbGreen = 231;
//				rgb[teamPalette].rgbBlue = 163;
//			}else if (i + 1 == 8){
//				rgb[teamPalette].rgbRed = 188;
//				rgb[teamPalette].rgbGreen = 188;
//				rgb[teamPalette].rgbBlue = 188;
//			}
			SetDIBColorTable(hdcBody, 0, 256, rgb);
			BitBlt(hdcSurface, chaX, chaY, width, height, hdcBody, posX, posY, SRCAND);
			int facechaX, facechaY;
			int faceposX, faceposY;
			int facewidth, faceheight;
			if ((cursorCount >= 8 && cursorCount < 16) || (cursorCount >= 24 && cursorCount < 32)){
				faceposX = 0 * 2; faceposY = 0 * 2;
				facewidth = 16 * 2; faceheight = 8 * 2;
				if (i < 4){
					facechaX = 32; facechaY = 30 + i * 48 * 2;
				}else{
					facechaX = 432; facechaY = -354 + i * 48 * 2;
				}
			}else{
				faceposX = 0 * 2; faceposY = 0 * 2;
				facewidth = 16 * 2; faceheight = 8 * 2;
				if (i < 4){
					facechaX = 32; facechaY = 32 + i * 48 * 2;
				}else{
					facechaX = 432; facechaY = -352 + i * 48 * 2;
				}
			}
			int totalStatus = 0;
			str = "";
			if (BattleBossOn[i]){
				str.append(CharaDataName[chaNum]);
				BitBlt(hdcSurface, facechaX, facechaY, facewidth, faceheight, hdcFaceMask, faceposX, CharaData[chaNum][0] * 8 * 2 + faceposY, SRCPAINT);
				BitBlt(hdcSurface, facechaX, facechaY, facewidth, faceheight, fcBoss->hdcColoredFace, faceposX, CharaData[chaNum][0] * 8 * 2 + faceposY, SRCAND);
			}else{
				str.append(FollowerDataName[(BattleCharaNum[i] - battleBossMaxNum) / 20][(BattleCharaNum[i] - battleBossMaxNum) % 20]);
				BitBlt(hdcSurface, facechaX, facechaY, facewidth, faceheight, hdcFollowerFaceMask, faceposX, ((BattleCharaNum[i] - battleBossMaxNum) % 20) * 8 * 2 + faceposY, SRCPAINT);
				BitBlt(hdcSurface, facechaX, facechaY, facewidth, faceheight, fcFollower->hdcColoredFace, faceposX, ((BattleCharaNum[i] - battleBossMaxNum) % 20) * 8 * 2 + faceposY, SRCAND);
			}
			if (i < 4){
				stcha[0]->Draw(hdcSurface, str, 80, 32 + i * 48 * 2);
			}else{
				stcha[0]->Draw(hdcSurface, str, 480, -352 + i * 48 * 2);
			}
			str = "つよさ";
			if (BattleBossOn[i]){
				totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 0);			//キャラのパンチ力
				totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 1);			//キャラのキック力
				totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 2);			//キャラの武器力
				totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 3);			//キャラの投げ
				totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 4);			//キャラの素早さ
				totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 5);			//キャラのばね
				totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 6);			//キャラの防御力
				totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 7);			//キャラの打たれ強さ
				totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 8);			//キャラの気力
				totalStatus += cas->StatusVal(CharaData[chaNumBase][1], CharaData[chaNum][2], CharaData[chaNum][3], 9);			//キャラの体力
			}else{
				totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 0);			//キャラのパンチ力
				totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 1);			//キャラのキック力
				totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 2);			//キャラの武器力
				totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 3);			//キャラの投げ
				totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 4);			//キャラの素早さ
				totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 5);			//キャラのばね
				totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 6);			//キャラの防御力
				totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 7);			//キャラの打たれ強さ
				totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 8);			//キャラの気力
				totalStatus += cas->StatusVal(FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][0], (BattleCharaNum[i] - battleBossMaxNum) % 20, FamilyData[(BattleCharaNum[i] - battleBossMaxNum) / 20][1], 9);			//キャラの体力
			}
			if (i < 4){
				stcha[0]->Draw(hdcSurface, str, 80, 64 + i * 48 * 2);
				stcha[0]->NumberDraw(hdcSurface, totalStatus, 224, 64 + i * 48 * 2);
			}else{
				stcha[0]->Draw(hdcSurface, str, 480, -320 + i * 48 * 2);
				stcha[0]->NumberDraw(hdcSurface, totalStatus, 624, -320 + i * 48 * 2);
			}
			//倍率表示
			int h;
			string thisString;
			str = "ばいりつ";
			h = BattleMagnification[i];
			sprintf(statuschar, "．%d0", h % 10);
			strr = statuschar;
			thisString = statuschar;
			h = h / 10;
			for (int k = 0;k < 3;k++){
				if (h > 0){
					sprintf(statuschar, "%d0", h % 10);
					strr = statuschar;
					h = h / 10;
					strr.append(thisString);
					thisString = strr;
				}else{
					strr = "　";
					strr.append(thisString);
					thisString = strr;
				}
			}
			str.append(strr);
			if (i < 4){
				if (h == 0) stcha[0]->Draw(hdcSurface, str, 80, 96 + i * 48 * 2);
				else stcha[1]->Draw(hdcSurface, str, 80, 96 + i * 48 * 2);
			}else{
				if (h == 0) stcha[0]->Draw(hdcSurface, str, 480, -288 + i * 48 * 2);
				else stcha[1]->Draw(hdcSurface, str, 480, -288 + i * 48 * 2);
			}
			if (duelBringWeapon[i] == 0){
			}else if (duelBringWeapon[i] == 1){		//長ドス
				BitBlt(hdcSurface, chaX + 9 * 2, chaY - 18, 9 * 2, 16 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 9 - 0) * 2, 16 * 2, SRCPAINT);
				BitBlt(hdcSurface, chaX + 9 * 2, chaY - 18, 9 * 2, 16 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 9 - 0) * 2, 16 * 2, SRCAND);
			}else if (duelBringWeapon[i] == 2){		//竹やり
				BitBlt(hdcSurface, chaX + 9 * 2, chaY - 30, 12 * 2, 22 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 12 - 25) * 2, 16 * 2, SRCPAINT);
				BitBlt(hdcSurface, chaX + 9 * 2, chaY - 30, 12 * 2, 22 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 12 - 25) * 2, 16 * 2, SRCAND);
			}else if (duelBringWeapon[i] == 3){		//寸鉄
				BitBlt(hdcSurface, chaX + 4 * 2, chaY + 6, 8 * 2, 8 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 8 - 0) * 2, 55 * 2, SRCPAINT);
				BitBlt(hdcSurface, chaX + 4 * 2, chaY + 6, 8 * 2, 8 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 8 - 0) * 2, 55 * 2, SRCAND);
			}else if (duelBringWeapon[i] == 4){		//分銅鎖
				BitBlt(hdcSurface, chaX + 9 * 2, chaY + 10, 8 * 2, 16 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 8 - 85) * 2, 38 * 2, SRCPAINT);
				BitBlt(hdcSurface, chaX + 9 * 2, chaY + 10, 8 * 2, 16 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 8 - 85) * 2, 38 * 2, SRCAND);
			}else if (duelBringWeapon[i] == 5){		//焙烙玉
				BitBlt(hdcSurface, chaX + 4 * 2, chaY + 6, 8 * 2, 8 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 8 - 8) * 2, 55 * 2, SRCPAINT);
				BitBlt(hdcSurface, chaX + 4 * 2, chaY + 6, 8 * 2, 8 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 8 - 8) * 2, 55 * 2, SRCAND);
			}else if (duelBringWeapon[i] == 6){		//花火
				BitBlt(hdcSurface, chaX + 4 * 2, chaY + 6, 8 * 2, 8 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 8 - 74) * 2, 30 * 2, SRCPAINT);
				BitBlt(hdcSurface, chaX + 4 * 2, chaY + 6, 8 * 2, 8 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 8 - 74) * 2, 30 * 2, SRCAND);
				BitBlt(hdcSurface, chaX + 4 * 2 + 2 * 2, chaY + 6 - 6 * 2, 4 * 2, 6 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 4 - 82) * 2, 20 * 2, SRCPAINT);
				BitBlt(hdcSurface, chaX + 4 * 2 + 2 * 2, chaY + 6 - 6 * 2, 4 * 2, 6 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 4 - 82) * 2, 20 * 2, SRCAND);
			}
			if (i < 4){
				stcha[3]->NumberDraw(hdcSurface, i + 1, 32, 32 + i * 48 * 2);
			}else{
				stcha[3]->NumberDraw(hdcSurface, i + 1, 432, -352 + i * 48 * 2);
			}
		}
		if (tradeFlow >= 2 && tradeFlow <= 7){
			str = "心　しょじきん　心";
			stcha[0]->Draw(hdcSurface, str, 256, 256);
			stcha[0]->NumberDraw(hdcSurface, thisChara->status->partyStatus->money, 384, 288);
			str = "文";
			stcha[0]->Draw(hdcSurface, str, 384, 288);
			if (cursorCount >= 16){
				if (tradeTurn < playerNum){
					if (tradeTurn == 0) str = "1P";
					else if (tradeTurn == 1) str = "2P";
					else if (tradeTurn == 2) str = "3P";
					else if (tradeTurn == 3) str = "4P";
				}else{
					str = "Co";
				}
				if (menuCursorY < 4){
					stcha[0]->Draw(hdcSurface, str, 16, 48 + menuCursorY * 48 * 2);
				}else{
					stcha[0]->Draw(hdcSurface, str, 416, -336 + menuCursorY * 48 * 2);
				}
			}
		}
		if (tradeFlow == 3 || tradeFlow == 4 || tradeFlow == 5 || tradeFlow == 6){
			int j = 0;
			int figure = 1;
			for (int i = 0;i < inputTipNum.size();i++){
				j += inputTipNum[i] * figure;
				figure *= 10;
			}
			sprintf(statuschar, "%d0", j % 10);
			str = statuschar;
			string thisString = statuschar;
			j = j / 10;
			for (int k = 0;k < 5;k++){
				sprintf(statuschar, "%d0", j % 10);
				str = statuschar;
				j = j / 10;
				str.append(thisString);
				thisString = str;
			}
			thisString = "文";
			str.append(thisString);
			stcha[0]->Draw(hdcSurface, str, 288, 352);
			str = "￣";
			if (cursorCount >= 16) stcha[0]->Draw(hdcSurface, str, 368 - inputTipFigure * 16, 368);
			if (tradeFlow == 5){
				if (speechFinishOn){
					str = "＞";
					stcha[0]->Draw(hdcSurface, str, 192 + 192 * menuCursorX, 448);
				}
			}
		}
		//予想
		if (tradeFlow == 14){
			str = "よそうし";
			stcha[0]->Draw(hdcSurface, str, 256, 224);
			if (battleNowTipster == 0) str = "おもん";
			else if (battleNowTipster == 1) str = "てくのすてい";
			else if (battleNowTipster == 2) str = "ぜんべえ";
			else if (battleNowTipster == 3) str = "こうのすけ";
			else if (battleNowTipster == 4) str = "おこと";
			stcha[0]->Draw(hdcSurface, str, 304, 256);
			for (int i = 0;i < BattleFavoriteNum.size();i++){
				for (int j = 0;j < BattleFavoriteNum[i].size();j++){
					if (j == 0) str = "◎";
					else if (j == 1) str = "○";
					else if (j == 2) str = "▲";
					else if (j == 3) str = "×";
					if (BattleFavoriteNum[i][j] < 4){
						if (i != battleNowTipster) stcha[0]->Draw(hdcSurface, str, 160 + 16 * i, 32 + BattleFavoriteNum[i][j] * 48 * 2);
						else stcha[2]->Draw(hdcSurface, str, 160 + 16 * i, 32 + BattleFavoriteNum[i][j] * 48 * 2);
					}else{
						if (i != battleNowTipster) stcha[0]->Draw(hdcSurface, str, 560 + 16 * i, -352 + BattleFavoriteNum[i][j] * 48 * 2);
						else stcha[2]->Draw(hdcSurface, str, 560 + 16 * i, -352 + BattleFavoriteNum[i][j] * 48 * 2);
					}
				}
			}
		}
	//メニュー表示
	}else if (tradeFlow == 1 || (tradeFlow >= 15 && tradeFlow <= 22)){
		//所持金
		str = "文";
		for (int i = 0;i < BattleOutChara.size();i++){
			if (BattleOutChara[i]->status->weaponType == 1 && BattleOutChara[i]->status->party >= 0){
				if (BattleOutChara[i]->status->party >= 0){
					if (BattleOutChara[i]->status->barPos % 2 == 0){
						stcha[0]->Draw(hdcSurface, BattleOutChara[i]->status->charaName, 8 + 320 * (BattleOutChara[i]->status->barPos / 2) + indicationX, 16);
						stcha[0]->NumberDraw(hdcSurface, BattleOutChara[i]->status->partyStatus->money, 216 + 320 * (BattleOutChara[i]->status->barPos / 2) + indicationX, 16);
						stcha[0]->Draw(hdcSurface, str, 216 + 320 * (BattleOutChara[i]->status->barPos / 2) + indicationX, 16);
					}else if (BattleOutChara[i]->status->barPos % 2 == 1){
						stcha[0]->Draw(hdcSurface, BattleOutChara[i]->status->charaName, 8 + 320 * (BattleOutChara[i]->status->barPos / 2) + indicationX, 56);
						stcha[0]->NumberDraw(hdcSurface, BattleOutChara[i]->status->partyStatus->money, 216 + 320 * (BattleOutChara[i]->status->barPos / 2) + indicationX, 56);
						stcha[0]->Draw(hdcSurface, str, 216 + 320 * (BattleOutChara[i]->status->barPos / 2) + indicationX, 56);
					}
				}
			}
		}
		if (tradeFlow == 1 || tradeFlow == 16 || tradeFlow == 17 || tradeFlow == 18 || tradeFlow == 21 || tradeFlow == 22){
			str = "心　めにゅー　心";
			stcha[0]->Draw(hdcSurface, str, 256, 96);
			str = "たんしょう";
			stcha[0]->Draw(hdcSurface, str, 288, 144);
			str = "れんしょうふくしき";
			stcha[0]->Draw(hdcSurface, str, 288, 176);
			str = "よそうをきく";
			stcha[0]->Draw(hdcSurface, str, 288, 208);
			str = "かくにん";
			stcha[0]->Draw(hdcSurface, str, 288, 240);
			str = "しあいみる";
			stcha[0]->Draw(hdcSurface, str, 288, 272);
			str = "やらない";
			stcha[0]->Draw(hdcSurface, str, 288, 304);
			if (tradeTurn < playerNum){
				if (tradeTurn == 0) str = "1P";
				else if (tradeTurn == 1) str = "2P";
				else if (tradeTurn == 2) str = "3P";
				else if (tradeTurn == 3) str = "4P";
			}else{
				str = "Co";
			}
			stcha[0]->Draw(hdcSurface, str, 272, 144 + menuCursorY * 32);
			if (tradeFlow == 3 || tradeFlow == 16 || tradeFlow == 21){
				if (speechFinishOn){
					str = "＞";
					stcha[0]->Draw(hdcSurface, str, 192 + 192 * menuCursorX, 448);
				}
			}
		}else if (tradeFlow == 15){		//購入確認
			str = "心　こうにゅういちらん　心";
			stcha[0]->Draw(hdcSurface, str, 224, 96);
			for (int i = 0;i < battleBetList[tradeTurn].size();i++){
				if (battleBetList[tradeTurn][i] / 10 == 0){		//購入単勝券
					str = "たん";
					stcha[0]->Draw(hdcSurface, str, 288, 144 + 32 * i);
					stcha[0]->NumberDraw(hdcSurface, battleBetList[tradeTurn][i], 368, 144 + 32 * i);
				}else if (battleBetList[tradeTurn][i] / 10 != 0){		//購入複勝券
					str = "れんぷく";
					stcha[0]->Draw(hdcSurface, str, 288, 144 + 32 * i);
					stcha[0]->NumberDraw(hdcSurface, battleBetList[tradeTurn][i] / 10, 368, 144 + 32 * i);
					stcha[0]->NumberDraw(hdcSurface, battleBetList[tradeTurn][i] % 10, 400, 144 + 32 * i);
					str = "ー";
					stcha[0]->Draw(hdcSurface, str, 368, 144 + 32 * i);
				}
				stcha[0]->NumberDraw(hdcSurface, battleBetMoney[tradeTurn][i], 544, 144 + 32 * i);
				str = "文";
				stcha[0]->Draw(hdcSurface, str, 544, 144 + 32 * i);
			}
		}else if (tradeFlow == 19){		//払い戻し一覧
			if (!guidanceOn){
				int refund = 0;
				for (int i = 0;i < battleBetList[tradeTurn].size();i++){
					byte colorNum;
					if (!battleDrawOn){
						if (BattleCorrectOn[i] && cursorCount >= 16) colorNum = 2;
						else if (BattleCorrectOn[i]) colorNum = 0;
						else colorNum = 1;
					}else{
						colorNum = 0;
					}
					if (battleBetList[tradeTurn][i] / 10 == 0){		//購入単勝券
						str = "たん";
						stcha[colorNum]->Draw(hdcSurface, str, 88, 112 + 32 * i);
						stcha[colorNum]->NumberDraw(hdcSurface, battleBetList[tradeTurn][i], 168, 112 + 32 * i);
					}else if (battleBetList[tradeTurn][i] / 10 != 0){		//購入複勝券
						str = "れんぷく";
						stcha[colorNum]->Draw(hdcSurface, str, 88, 112 + 32 * i);
						stcha[colorNum]->NumberDraw(hdcSurface, battleBetList[tradeTurn][i] / 10, 168, 112 + 32 * i);
						stcha[colorNum]->NumberDraw(hdcSurface, battleBetList[tradeTurn][i] % 10, 200, 112 + 32 * i);
						str = "ー";
						stcha[colorNum]->Draw(hdcSurface, str, 168, 112 + 32 * i);
					}
					stcha[colorNum]->NumberDraw(hdcSurface, battleBetMoney[tradeTurn][i], 544, 112 + 32 * i);
					str = "文";
					stcha[colorNum]->Draw(hdcSurface, str, 544, 112 + 32 * i);
					if (battleDrawOn || BattleCorrectOn[i]) refund += battleBetMoney[tradeTurn][i];
				}
				str = "ごうけい";
				stcha[0]->Draw(hdcSurface, str, 88, 368);
				stcha[0]->NumberDraw(hdcSurface, refund, 544, 368);
				str = "文";
				stcha[0]->Draw(hdcSurface, str, 544, 368);
			}
		}
	//連勝複式表示
	}else if (tradeFlow >= 8 && tradeFlow <= 13){
		//所持金
		str = "文";
		for (int i = 0;i < BattleOutChara.size();i++){
			if (BattleOutChara[i]->status->weaponType == 1 && BattleOutChara[i]->status->party >= 0){
				if (BattleOutChara[i]->status->party >= 0){
					if (BattleOutChara[i]->status->barPos % 2 == 0){
						stcha[0]->Draw(hdcSurface, BattleOutChara[i]->status->charaName, 8 + 320 * (BattleOutChara[i]->status->barPos / 2) + indicationX, 16);
						stcha[0]->NumberDraw(hdcSurface, BattleOutChara[i]->status->partyStatus->money, 216 + 320 * (BattleOutChara[i]->status->barPos / 2) + indicationX, 16);
						stcha[0]->Draw(hdcSurface, str, 216 + 320 * (BattleOutChara[i]->status->barPos / 2) + indicationX, 16);
					}else if (BattleOutChara[i]->status->barPos % 2 == 1){
						stcha[0]->Draw(hdcSurface, BattleOutChara[i]->status->charaName, 8 + 320 * (BattleOutChara[i]->status->barPos / 2) + indicationX, 56);
						stcha[0]->NumberDraw(hdcSurface, BattleOutChara[i]->status->partyStatus->money, 216 + 320 * (BattleOutChara[i]->status->barPos / 2) + indicationX, 56);
						stcha[0]->Draw(hdcSurface, str, 216 + 320 * (BattleOutChara[i]->status->barPos / 2) + indicationX, 56);
					}
				}
			}
		}
		str = "心　れんしょうふくしき　心";
		stcha[0]->Draw(hdcSurface, str, 224, 96);
		int quinellaNum = 0;
		for (int i = 0;i < BattleCharaNum.size();i++){
			if (i < 4) stcha[3]->NumberDraw(hdcSurface, i + 1, 88 + 160 * i, 128);
			else stcha[3]->NumberDraw(hdcSurface, i + 1, 1208 - 160 * i, 160 + 32 * i);
			for (int j = i + 1;j < BattleCharaNum.size();j++){
				//倍率表示
				int h;
				string thisString;
				str = "";
				h = BattleQuinella[quinellaNum];
				sprintf(statuschar, "．%d0", h % 10);
				strr = statuschar;
				thisString = statuschar;
				h = h / 10;
				for (int k = 0;k < 4;k++){
					if (h > 0){
						sprintf(statuschar, "%d0", h % 10);
						strr = statuschar;
						h = h / 10;
						strr.append(thisString);
						thisString = strr;
					}else{
						strr = "　";
						strr.append(thisString);
						thisString = strr;
					}
				}
				str.append(strr);
				if (i < 4){
					stcha[2]->NumberDraw(hdcSurface, j + 1, 40 + 160 * i, 128 + 32 * (j - i));
					if (h == 0) stcha[0]->Draw(hdcSurface, str, 56 + 160 * i, 128 + 32 * (j - i));
					else stcha[1]->Draw(hdcSurface, str, 56 + 160 * i, 128 + 32 * (j - i));
				}else{
					stcha[2]->NumberDraw(hdcSurface, j + 1, 1160 - 160 * i, 160 + 32 * j);
					if (h == 0) stcha[0]->Draw(hdcSurface, str, 1176 - 160 * i, 160 + 32 * j);
					else stcha[1]->Draw(hdcSurface, str, 1176 - 160 * i, 160 + 32 * j);
				}
				if (quinellaNum == menuCursorY){
					if (cursorCount >= 16){
						if (tradeTurn < playerNum){
							if (tradeTurn == 0) str = "1P";
							else if (tradeTurn == 1) str = "2P";
							else if (tradeTurn == 2) str = "3P";
							else if (tradeTurn == 3) str = "4P";
						}else{
							str = "Co";
						}
						if (i < 4){
							stcha[0]->Draw(hdcSurface, str, 8 + 160 * i, 128 + 32 * (j - i));
						}else{
							stcha[0]->Draw(hdcSurface, str, 1128 - 160 * i, 160 + 32 * j);
						}
					}
				}
				quinellaNum++;
			}
		}
		if (tradeFlow == 9 || tradeFlow == 10 || tradeFlow == 11){
			int j = 0;
			int figure = 1;
			for (int i = 0;i < inputTipNum.size();i++){
				j += inputTipNum[i] * figure;
				figure *= 10;
			}
			sprintf(statuschar, "%d0", j % 10);
			str = statuschar;
			string thisString = statuschar;
			j = j / 10;
			for (int k = 0;k < 5;k++){
				sprintf(statuschar, "%d0", j % 10);
				str = statuschar;
				j = j / 10;
				str.append(thisString);
				thisString = str;
			}
			thisString = "文";
			str.append(thisString);
			stcha[0]->Draw(hdcSurface, str, 120, 416);
			str = "￣";
			if (cursorCount >= 16) stcha[0]->Draw(hdcSurface, str, 200 - inputTipFigure * 16, 432);
			if (tradeFlow == 11){
				if (speechFinishOn){
					str = "＞";
					stcha[0]->Draw(hdcSurface, str, 192 + 192 * menuCursorX, 448);
				}
			}
		}
	}
	
	//メニュー表示
	if (tradeFlow == 1 || (tradeFlow >= 15 && tradeFlow <= 18) || tradeFlow == 20 || tradeFlow == 21 || tradeFlow == 22){
		str = sl->shopName[shopType];
		stcha[0]->Draw(hdcSurface, str, 96, 336);
		//室内描画
		int indoor = 2;
		StretchBlt(
			hdcSurface, 96, 144, 64 * 2, indoorbmp.bmHeight,
			hdcIndoor, indoor * 64 * 2, 0, 64 * 2, indoorbmp.bmHeight,
			SRCCOPY
		);
	
		//サブキャラ描画
		int subcharaPosx, subcharaPosy;			//使用するサブキャラ画像の開始点
		int subcharaWidth, subcharaHeight;		//使用するサブキャラ画像の幅、高さ
		int subcharaX, subcharaY;			//使用するサブキャラ画像の座標
	
		//ゆずね
		if (subcharaMove == 0){		//通常
			if (subcharaCount > 114){
				subcharaPosx = 0;subcharaPosy = 269;
				subcharaWidth = 39;subcharaHeight = 37;
				subcharaX = 17;subcharaY = 1;
			}else if (subcharaCount > 112){
				subcharaPosx = 39;subcharaPosy = 269;
				subcharaWidth = 39;subcharaHeight = 37;
				subcharaX = 17;subcharaY = 1;
			}else{
				subcharaPosx = 24;subcharaPosy = 232;
				subcharaWidth = 39;subcharaHeight = 37;
				subcharaX = 17;subcharaY = 1;
			}
			if (subcharaCount <= 0) subcharaCount = 116;
		}else if (subcharaMove == 1){	//会話
			if (subcharaCount > 16){
				if (subcharaCount % 8 > 0 && subcharaCount % 8 <= 4){
					subcharaPosx = 63;subcharaPosy = 232;
					subcharaWidth = 39;subcharaHeight = 37;
					subcharaX = 17;subcharaY = 1;
				}else{
					subcharaPosx = 24;subcharaPosy = 232;
					subcharaWidth = 39;subcharaHeight = 37;
					subcharaX = 17;subcharaY = 1;
				}
			}else{
				subcharaPosx = 24;subcharaPosy = 232;
				subcharaWidth = 39;subcharaHeight = 37;
				subcharaX = 17;subcharaY = 1;
			}
			if (subcharaCount <= 0){
				subcharaMove = 0;
				subcharaCount = 116;
			}
		}else if (subcharaMove == 2){	//喜び
			if (subcharaCount > 16){
				subcharaPosx = 78;subcharaPosy = 269;
				subcharaWidth = 39;subcharaHeight = 37;
				subcharaX = 17;subcharaY = 1;
			}else{
				subcharaPosx = 24;subcharaPosy = 232;
				subcharaWidth = 39;subcharaHeight = 37;
				subcharaX = 17;subcharaY = 1;
			}
			if (subcharaCount <= 0) subcharaCount = 32;
		}
		BitBlt(hdcSurface, 96 + subcharaX * 2, 144 + subcharaY * 2, subcharaWidth * 2, subcharaHeight * 2, hdcSubcharaMask, subcharaPosx * 2, subcharaPosy * 2, SRCPAINT);
		BitBlt(hdcSurface, 96 + subcharaX * 2, 144 + subcharaY * 2, subcharaWidth * 2, subcharaHeight * 2, hdcSubchara, subcharaPosx * 2, subcharaPosy * 2, SRCAND);
	
		//メインキャラ描画
		int maincharaPosx, maincharaPosy;			//使用するメインキャラ画像の開始点
		int maincharaWidth, maincharaHeight;		//使用するメインキャラ画像の幅、高さ
		int maincharaX, maincharaY;			//使用するメインキャラ画像の座標
	
		if (!mainCharaMove.empty()){
			for (int j = 1;j <= playerNum + COMNum;j++){
				if (mainCharaMove[j - 1] == 0){		//通常
					maincharaPosx = 0;maincharaPosy = 448;
					maincharaWidth = 23;maincharaHeight = 32;
					maincharaX = 4;maincharaY = 45;
				}else if (mainCharaMove[j - 1] == 1){	//指差し
					if (mainCharaCount[j - 1] > 32){
						maincharaPosx = 23;maincharaPosy = 448;
						maincharaWidth = 25;maincharaHeight = 32;
						maincharaX = 4;maincharaY = 45;
					}else if (mainCharaCount[j - 1] > 24){
						maincharaPosx = 48;maincharaPosy = 448;
						maincharaWidth = 25;maincharaHeight = 32;
						maincharaX = 4;maincharaY = 45;
					}else if (mainCharaCount[j - 1] > 16){
						maincharaPosx = 23;maincharaPosy = 448;
						maincharaWidth = 25;maincharaHeight = 32;
						maincharaX = 4;maincharaY = 45;
					}else if (mainCharaCount[j - 1] > 0){
						maincharaPosx = 48;maincharaPosy = 448;
						maincharaWidth = 25;maincharaHeight = 32;
						maincharaX = 4;maincharaY = 45;
					}else{
						maincharaPosx = 0;maincharaPosy = 448;
						maincharaWidth = 23;maincharaHeight = 32;
						maincharaX = 4;maincharaY = 45;
					}
				}else if (mainCharaMove[j - 1] == 2){	//うなずき
					if (mainCharaCount[j - 1] > 16){
						maincharaPosx = 73;maincharaPosy = 481;
						maincharaWidth = 23;maincharaHeight = 31;
						maincharaX = 4;maincharaY = 46;
					}else if (mainCharaCount[j - 1] > 12){
						maincharaPosx = 50;maincharaPosy = 480;
						maincharaWidth = 23;maincharaHeight = 30;
						maincharaX = 4;maincharaY = 47;
					}else if (mainCharaCount[j - 1] > 8){
						maincharaPosx = 73;maincharaPosy = 453;
						maincharaWidth = 23;maincharaHeight = 28;
						maincharaX = 4;maincharaY = 49;
					}else if (mainCharaCount[j - 1] > 4){
						maincharaPosx = 50;maincharaPosy = 480;
						maincharaWidth = 23;maincharaHeight = 30;
						maincharaX = 4;maincharaY = 47;
					}else if (mainCharaCount[j - 1] > 0){
						maincharaPosx = 73;maincharaPosy = 481;
						maincharaWidth = 23;maincharaHeight = 31;
						maincharaX = 4;maincharaY = 46;
					}else{
						maincharaPosx = 0;maincharaPosy = 448;
						maincharaWidth = 23;maincharaHeight = 32;
						maincharaX = 4;maincharaY = 45;
					}
				}
				if (j == 1){
				}else if (j == 2){
					maincharaX += 32;
				}else if (j == 3){
					maincharaY += 20;
				}else if (j == 4){
					maincharaX += 32;maincharaY += 20;
				}
				for (int i = 0;i < BattleOutChara.size();i++){
					if (BattleOutChara[i]->status->party == j){
						BattleOutChara[i]->PaletteChange();
						BitBlt(hdcSurface, 96 + maincharaX * 2, 144 + maincharaY * 2, maincharaWidth * 2, maincharaHeight * 2, BattleOutChara[i]->hdcBodyMask, maincharaPosx * 2, maincharaPosy * 2, SRCPAINT);
						BitBlt(hdcSurface, 96 + maincharaX * 2, 144 + maincharaY * 2, maincharaWidth * 2, maincharaHeight * 2, BattleOutChara[i]->hdcColoredBody, maincharaPosx * 2, maincharaPosy * 2, SRCAND);
					}
				}
			}
		}
	//予想屋表示
	}else if (tradeFlow == 14){
		int subcharaPosx, subcharaPosy;			//使用するサブキャラ画像の開始点
		int subcharaWidth, subcharaHeight;		//使用するサブキャラ画像の幅、高さ
		int subcharaX, subcharaY;			//使用するサブキャラ画像の座標
		if (battleNowTipster == 0){		//お紋
			if (subcharaCount % 16 > 0 && subcharaCount % 16 <= 8){
				subcharaPosx = 19;subcharaPosy = 104;
				subcharaWidth = 19;subcharaHeight = 32;
				subcharaX = 152;subcharaY = 160;
			}else{
				subcharaPosx = 0;subcharaPosy = 104;
				subcharaWidth = 19;subcharaHeight = 32;
				subcharaX = 152;subcharaY = 160;
			}
		}else if (battleNowTipster == 1){		//てくのす亭
			if (subcharaCount % 16 > 0 && subcharaCount % 16 <= 8){
				subcharaPosx = 39;subcharaPosy = 0;
				subcharaWidth = 39;subcharaHeight = 37;
				subcharaX = 144;subcharaY = 156;
			}else{
				subcharaPosx = 0;subcharaPosy = 0;
				subcharaWidth = 39;subcharaHeight = 37;
				subcharaX = 144;subcharaY = 156;
			}
		}else if (battleNowTipster == 2){		//善兵衛
			if (subcharaCount % 16 > 0 && subcharaCount % 16 <= 8){
				subcharaPosx = 94;subcharaPosy = 306;
				subcharaWidth = 16;subcharaHeight = 40;
				subcharaX = 156;subcharaY = 152;
			}else{
				subcharaPosx = 78;subcharaPosy = 306;
				subcharaWidth = 16;subcharaHeight = 40;
				subcharaX = 156;subcharaY = 152;
			}
		}else if (battleNowTipster == 3){		//晃之介
			if (subcharaCount % 16 > 0 && subcharaCount % 16 <= 8){
				subcharaPosx = 39;subcharaPosy = 306;
				subcharaWidth = 39;subcharaHeight = 44;
				subcharaX = 144;subcharaY = 149;
			}else{
				subcharaPosx = 0;subcharaPosy = 306;
				subcharaWidth = 39;subcharaHeight = 44;
				subcharaX = 144;subcharaY = 149;
			}
		}else if (battleNowTipster == 4){		//お琴
			supportingChara.back()->status->direc = 0;
			supportingChara.back()->status->movestate = 9;
			supportingChara.back()->status->count = subcharaCount;
			supportingChara.back()->status->screenX = 312.0;
			supportingChara.back()->status->x = 312.0;
			supportingChara.back()->status->y = 384.0;
		}
		if (subcharaCount <= 0){
			subcharaCount = 16;
		}
		if (battleNowTipster == 0 || battleNowTipster == 2 || battleNowTipster == 3){
			BitBlt(hdcSurface, subcharaX * 2, subcharaY * 2, subcharaWidth * 2, subcharaHeight * 2, hdcSubcharaMask, subcharaPosx * 2, subcharaPosy * 2, SRCPAINT);
			BitBlt(hdcSurface, subcharaX * 2, subcharaY * 2, subcharaWidth * 2, subcharaHeight * 2, hdcSubchara, subcharaPosx * 2, subcharaPosy * 2, SRCAND);
		}else if (battleNowTipster == 1){
			BitBlt(hdcSurface, subcharaX * 2, subcharaY * 2, subcharaWidth * 2, subcharaHeight * 2, hdcTechTeiMask, subcharaPosx * 2, subcharaPosy * 2, SRCPAINT);
			BitBlt(hdcSurface, subcharaX * 2, subcharaY * 2, subcharaWidth * 2, subcharaHeight * 2, hdcTechTei, subcharaPosx * 2, subcharaPosy * 2, SRCAND);
		}else if (battleNowTipster == 4){
			supportingChara.back()->SelectGraphic();
			supportingChara.back()->Draw(hdcSurface);
		}
	}
	
	if (spchas[0]){
		spchas[0]->ShortSpeakDraw(hdcSurface, speakSpeed, 0, 0);
		if (speakCount[0] == 0){
			delete spchas[0];
			spchas[0] = NULL;
		}
	}

	
	vector<SpeakChara*>::iterator it2 = spchal.begin();
	int i = 0;
	while (it2 != spchal.end())  // 末尾要素まで
	{
		spchal[i]->LongSpeakDraw(hdcSurface, speakSpeed, 0);
		if (speakCount[0] == 0){
			delete spchal[i];
			spchal.erase(it2);
		}else{
			++it2;                 // イテレータを１つ進める
			++i;
		}
	}
	it2 = spchaq.begin();
	i = 0;
	speechFinishOn = false;
	while (it2 != spchaq.end())  // 末尾要素まで
	{
		speechFinishOn = spchaq[i]->LongSpeakDraw(hdcSurface, speakSpeed, 0);
		++it2;                 // イテレータを１つ進める
		++i;
	}
	
	if (subcharaCount > 0) subcharaCount--;
	for (int i = 0;i < mainCharaCount.size();i++){
		if (mainCharaCount[i] > 0) mainCharaCount[i]--;
	}

	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;


	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}

}


//キャラ入れ替え
void CScreenStage::CharaChange(void)
{
	string str1;
	string str2;
	if (guidanceOn){
		vector<SpeakChara*>::iterator it2 = spchal.begin();
		int i = 0;
		while (it2 != spchal.end())  // 末尾要素まで
		{
			delete spchal[i];
			spchal.erase(it2);
		}
		it2 = spchaq.begin();
		i = 0;
		while (it2 != spchaq.end())  // 末尾要素まで
		{
			delete spchaq[i];
			spchaq.erase(it2);
		}
		str1 = "いっしょにいく　なかまを　えらんでください心";
		str2 = "";
		spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		speakCount[0] = 500 / (speakSpeed + 1);
		guidanceOn = false;
		menuCursorX = 0;
		menuCursorY = 0;
		mainCharaCursor.clear();
		defaultCharaCursor.clear();
		mainCharaX.clear();
		mainCharaMove.clear();
		mainCharaCursor.resize(playerNum + COMNum);
		for (int i = 0;i < partyChara.size();i++){
			if (partyChara[i]->status->party > 0) mainCharaCursor[partyChara[i]->status->party - 1] = i;
		}
		defaultCharaCursor.resize(playerNum + COMNum);
		for (int i = 0;i < partyChara.size();i++){
			if (partyChara[i]->status->party > 0) defaultCharaCursor[partyChara[i]->status->party - 1] = i;
		}
		for (int i = 0;i < playerNum + COMNum;i++){
			mainCharaX.push_back(640);
		}
		for (int i = 0;i < playerNum + COMNum;i++){
			mainCharaMove.push_back(0);
		}
		tradeFlow = 0;
		tradeTurn = 0;
		pageNumX = 0;
	}
	
	
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int x = 0;
	int yPush = 0;
	int y = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	if (tradeTurn < playerNum){
		xPush = inpc[tradeTurn]->xPush;
		x = inpc[tradeTurn]->x;
		yPush = inpc[tradeTurn]->yPush;
		y = inpc[tradeTurn]->y;
		punchPush = inpc[tradeTurn]->punchPush;
		kickPush = inpc[tradeTurn]->kickPush;
		selectPush = inpc[tradeTurn]->selectPush;
		startPush = inpc[tradeTurn]->startPush;
	}else{
		for (int i = 0;i < playerNum;i++){
			if (inpc[i]->xPush > 0){
				xPush = 1;
				inputEnd = true;
			}else if (inpc[i]->xPush < 0){
				xPush = -1;
				inputEnd = true;
			}
			if (inpc[i]->x > 0){
				x = 1;
				inputEnd = true;
			}else if (inpc[i]->x < 0){
				x = -1;
				inputEnd = true;
			}
			if (inpc[i]->yPush > 0){
				yPush = 1;
				inputEnd = true;
			}else if (inpc[i]->yPush < 0){
				yPush = -1;
				inputEnd = true;
			}
			if (inpc[i]->y > 0){
				y = 1;
				inputEnd = true;
			}else if (inpc[i]->y < 0){
				y = -1;
				inputEnd = true;
			}
			if (inpc[i]->punchPush > 0){
				punchPush = 1;
				inputEnd = true;
			}
			if (inpc[i]->kickPush > 0){
				kickPush = 1;
				inputEnd = true;
			}
			if (inpc[i]->selectPush > 0){
				selectPush = 1;
				inputEnd = true;
			}
			if (inpc[i]->startPush > 0){
				startPush = 1;
				inputEnd = true;
			}
			if (inputEnd) break; 
		}
	}
	for (int i = 0;i < playerNum;i++){
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
		}
	}
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->party == pageNumX + 1) thisChara = chara[i];
	}
	
	
	//入力処理
	if (tradeFlow == 0){
		if (yPush > 0){
			int defaultCursor = mainCharaCursor[tradeTurn];
			bool cursor;
			do {
				cursor = false;
				mainCharaCursor[tradeTurn] += 2;
				for (int i = 0;i < tradeTurn;i++){
					if (mainCharaCursor[tradeTurn] == mainCharaCursor[i]) cursor = true;
				}
			}while (cursor);
			if (mainCharaCursor[tradeTurn] >= partyChara.size()){
				if (mainCharaCursor[tradeTurn] == partyChara.size()){
					bool cursor = false;
					for (int i = 0;i < tradeTurn;i++){
						if (mainCharaCursor[tradeTurn] - 1 == mainCharaCursor[i]){
							cursor = true;
						}
					}
					if (!cursor){
						mainCharaCursor[tradeTurn] -= 1;
						sound[23]->play(false);
					}else{
						mainCharaCursor[tradeTurn] = defaultCursor;
					}
				}else{
					mainCharaCursor[tradeTurn] = defaultCursor;
				}
			}else{
				sound[23]->play(false);
			}
		}else if (yPush < 0){
			int defaultCursor = mainCharaCursor[tradeTurn];
			bool cursor;
			do {
				cursor = false;
				mainCharaCursor[tradeTurn] -= 2;
				for (int i = 0;i < tradeTurn;i++){
					if (mainCharaCursor[tradeTurn] == mainCharaCursor[i]) cursor = true;
				}
			}while (cursor);
			if (mainCharaCursor[tradeTurn] < 0){
				mainCharaCursor[tradeTurn] = defaultCursor;
			}else{
				sound[23]->play(false);
			}
		}
			
		if (y > 0 && yPushCount < 32) yPushCount++;
		else if (y < 0 && yPushCount > -32) yPushCount--;
		else if (y == 0) yPushCount = 0;
		if (yPushCount == 32){
			int defaultCursor = mainCharaCursor[tradeTurn];
			bool cursor;
			do {
				cursor = false;
				mainCharaCursor[tradeTurn] += 2;
				for (int i = 0;i < tradeTurn;i++){
					if (mainCharaCursor[tradeTurn] == mainCharaCursor[i]) cursor = true;
				}
			}while (cursor);
			if (mainCharaCursor[tradeTurn] >= partyChara.size()){
				if (mainCharaCursor[tradeTurn] == partyChara.size()){
					bool cursor = false;
					for (int i = 0;i < tradeTurn;i++){
						if (mainCharaCursor[tradeTurn] - 1 == mainCharaCursor[i]){
							cursor = true;
						}
					}
					if (!cursor){
						mainCharaCursor[tradeTurn] -= 1;
						sound[23]->play(false);
					}else{
						mainCharaCursor[tradeTurn] = defaultCursor;
					}
				}else{
					mainCharaCursor[tradeTurn] = defaultCursor;
				}
			}else{
				sound[23]->play(false);
			}
			yPushCount -= 4;
		}else if (yPushCount == -32){
			int defaultCursor = mainCharaCursor[tradeTurn];
			bool cursor;
			do {
				cursor = false;
				mainCharaCursor[tradeTurn] -= 2;
				for (int i = 0;i < tradeTurn;i++){
					if (mainCharaCursor[tradeTurn] == mainCharaCursor[i]) cursor = true;
				}
			}while (cursor);
			if (mainCharaCursor[tradeTurn] < 0){
				mainCharaCursor[tradeTurn] = defaultCursor;
			}else{
				sound[23]->play(false);
			}
			yPushCount += 4;
		}
		if (xPush > 0 && mainCharaCursor[tradeTurn] % 2 == 0){
			bool cursor = false;
			for (int i = 0;i < tradeTurn;i++){
				if (mainCharaCursor[tradeTurn] + 1 == mainCharaCursor[i]) cursor = true;
			}
			if (mainCharaCursor[tradeTurn] + 1 >= partyChara.size()) cursor = true;
			if (cursor){
				bool thiscursor;
				for (int i = 1;i < partyChara.size();i += 2){
					thiscursor = false;
					for (int j = 0;j < tradeTurn;j++){
						if (mainCharaCursor[j] == i) thiscursor = true;
					}
					if (!thiscursor){
						mainCharaCursor[tradeTurn] = i;
						sound[23]->play(false);
						break;
					}
				}
			}else{
				mainCharaCursor[tradeTurn]++;
				sound[23]->play(false);
			}
		}else if (xPush < 0 && mainCharaCursor[tradeTurn] % 2 == 1 && mainCharaCursor[tradeTurn] > 0){
			bool cursor = false;
			for (int i = 0;i < tradeTurn;i++){
				if (mainCharaCursor[tradeTurn] - 1 == mainCharaCursor[i]) cursor = true;
			}
			if (cursor){
				bool thiscursor;
				for (int i = 0;i < partyChara.size();i += 2){
					thiscursor = false;
					for (int j = 0;j < tradeTurn;j++){
						if (mainCharaCursor[j] == i) thiscursor = true;
					}
					if (!thiscursor){
						mainCharaCursor[tradeTurn] = i;
						sound[23]->play(false);
						break;
					}
				}
			}else{
				mainCharaCursor[tradeTurn]--;
				sound[23]->play(false);
			}
		}
		if (punchPush > 0){
			mainCharaMove[tradeTurn] = 1;
			tradeTurn++;
			if (tradeTurn >= playerNum + COMNum){
				tradeTurn = 0;
				tradeFlow = 1;
			}else{
				for (int i = 0;i < mainCharaCursor.size();i++){
					if (i != tradeTurn && mainCharaCursor[tradeTurn] == mainCharaCursor[i]){
						bool charaCursor = false;
						while (mainCharaCursor[tradeTurn] > 0){
							mainCharaCursor[tradeTurn]--;
							bool cursor = false;
							for (int j = 0;j < mainCharaCursor.size();j++){
								if (j != tradeTurn && mainCharaCursor[tradeTurn] == mainCharaCursor[j]) cursor = true;
							}
							if (!cursor){
								charaCursor = true;
								break;
							}
						}
						if (!charaCursor){
							while (mainCharaCursor[tradeTurn] < mainCharaCursor.size()){
								mainCharaCursor[tradeTurn]++;
								bool cursor = false;
								for (int j = 0;j < mainCharaCursor.size();j++){
									if (j != tradeTurn && mainCharaCursor[tradeTurn] == mainCharaCursor[j]) cursor = true;
								}
								if (!cursor){
									break;
								}
							}
						}
						break;
					}
				}
			}
		}else if (kickPush > 0){
			mainCharaMove[tradeTurn] = 2;
			tradeTurn--;
			if (tradeTurn < 0){
				Menu = 50;
				mainCharaCursor.clear();
				defaultCharaCursor.clear();
				mainCharaX.clear();
				mainCharaMove.clear();
				for (int i = 0;i < playerNum + COMNum;i++){
					mainCharaMove.push_back(0);
				}
				tradeFlow = 1;
				guidanceOn = true;
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Map.wav");
				sprintf(fileIntroChar, "Bgms/Map.txt");
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				bgms[0]->play(true);
			}else{
				mainCharaMove[tradeTurn] = 2;
			}
		}else if (startPush > 0){
			tradeFlow = 1;
			for (int i = 0;i < mainCharaCursor.size();i++){
				if (i != tradeTurn && mainCharaCursor[tradeTurn] == mainCharaCursor[i]){
					bool charaCursor = false;
					while (mainCharaCursor[tradeTurn] > 0){
						mainCharaCursor[tradeTurn]--;
						bool cursor = false;
						for (int j = 0;j < mainCharaCursor.size();j++){
							if (j != tradeTurn && mainCharaCursor[tradeTurn] == mainCharaCursor[j]) cursor = true;
						}
						if (!cursor){
							charaCursor = true;
							break;
						}
					}
					if (!charaCursor){
						while (mainCharaCursor[tradeTurn] < mainCharaCursor.size()){
							mainCharaCursor[tradeTurn]++;
							bool cursor = false;
							for (int j = 0;j < mainCharaCursor.size();j++){
								if (j != tradeTurn && mainCharaCursor[tradeTurn] == mainCharaCursor[j]) cursor = true;
							}
							if (!cursor){
								break;
							}
						}
					}
					break;
				}
			}
			for (int i = 0;i < mainCharaMove.size();i++){
				mainCharaMove[i] = 1;
			}
		}
	}else if (tradeFlow == 1){
		bool charaX = false;
		for (int i = 0;i < mainCharaX.size();i++){
			if (mainCharaX[i] > -40) charaX = true;
		}
		if (!charaX){
			//キャラ入れ替え
			vector<Status*> partyTakeStatus;		//所持キャラ
			partyTakeStatus.resize(playerNum + COMNum);
			vector<bool> partyLoseOn;		//やられ状態
			partyLoseOn.resize(playerNum + COMNum);
			//ＣＰＵ思考除外
			vector<COMAction*>::iterator it3 = coma.begin();
			int i = 0;
			while (it3 != coma.end())  // 末尾要素まで
			{
				coma[i]->AreachangeReset(stg);
				if (coma[i]->chara->status->party > 0){
					coma.erase(it3);
				}else{
					++it3;                 // イテレータを１つ進める
					++i;
				}
			}
			//装備アイテム解除
			for (int i = 0;i < chara.size();i++){
				if (chara[i]->status->party >= 1){
					for (int j = 0;j < chara[i]->status->partyStatus->equipment.size();j++){
						if (chara[i]->status->partyStatus->equipment[j] && chara[i]->status->partyStatus->item[j] != 151) il->Remove(chara[i]->status->partyStatus->item[j], chara[i]->status, specialEfficacy);
					}
					for (int j = 0;j < chara[i]->status->partyStatus->equipment.size();j++){
						if (chara[i]->status->partyStatus->equipment[j] && chara[i]->status->partyStatus->item[j] == 151) il->Remove(chara[i]->status->partyStatus->item[j], chara[i]->status, specialEfficacy);
					}
				}
			}
			//不要キャラ除外
			vector<Chara*>::iterator it2 = chara.begin();
			i = 0;
			while (it2 != chara.end())  // 末尾要素まで
			{
				if (chara[i]->status->takeStatus && chara[i]->status->takeStatus->party > 0){
					chara[i]->status->takeStatus = NULL;
				}
				if (chara[i]->status->sufferStatus && chara[i]->status->sufferStatus->party > 0){
					chara[i]->status->sufferStatus = NULL;
				}
				if (chara[i]->status->hitStatus && chara[i]->status->hitStatus->party > 0){
					chara[i]->status->hitStatus = NULL;
				}
				if (chara[i]->status->party > 0){
					partyTakeStatus[chara[i]->status->party - 1] = chara[i]->status->takeStatus;
					partyLoseOn[chara[i]->status->party - 1] = chara[i]->status->loseOn;
					chara[i]->ShopReset(stg->topographyWidth, stg->topographyDepth);
					chara[i]->inpc = new Inputconvert();
					chara[i]->status->partyStatus = NULL;
					chara[i]->status->player = 0;
					chara[i]->status->party = 0;
					chara[i]->status->barPos = 0;
					chara.erase(it2);
				}else{
					++it2;                 // イテレータを１つ進める
					++i;
				}
			}
			//新規キャラ追加
			for (int i = 0;i < mainCharaCursor.size();i++){
				chara.push_back(partyChara[mainCharaCursor[i]]);
				chara.back()->ShopReset(stg->topographyWidth, stg->topographyDepth);
				chara.back()->status->takeStatus = partyTakeStatus[i];
				if (chara.back()->status->takeStatus){
					chara.back()->status->takeWeaponType = partyTakeStatus[i]->weaponType;
					chara.back()->status->takeType = 2;
					for (int j = 0;j < chara.size();j++){
						if (chara[j]->status == partyTakeStatus[i]){
							chara[j]->status->holdStatus = chara.back()->status;
							chara[j]->status->hitType = 12;
							chara[j]->dsp->holdStatus = chara.back()->status;
						}
					}
				}
				chara.back()->status->partyStatus = partyStatus[i];
				chara.back()->status->loseOn = partyLoseOn[i];
				chara.back()->status->party = i + 1;
				chara.back()->status->barPos = i;
				if (i < playerNum){
					delete chara.back()->inpc;
					chara.back()->inpc = inpc[i];
					chara.back()->status->player = i + 1;
				}else{
					coma.push_back(partyComa[mainCharaCursor[i]]);
					coma.back()->stg = stg;
//					coma.back()->stcha = nowststcha;
					coma.back()->stcha = ststcha[stg->colorType];
				}
			}
			//バー情報受け渡し
			for (int i = 0;i < chara.size();i++){
//				chara[i]->Recieve(hdcNowConsum, consumbmp, dm->hdcDamage, dm->hdcDamageMask, dm->damagebmp);
				chara[i]->Recieve(cs[stg->colorType]->hdcColoredConsum, cs.back()->hdcColoredConsum, consumbmp, dm->hdcDamage, dm->hdcDamageMask, dm->damagebmp);
			}
			//装備アイテム反映
			for (int i = 0;i < chara.size();i++){
				if (chara[i]->status->party >= 1){
					for (int j = 0;j < chara[i]->status->partyStatus->item.size();j++){
						if (chara[i]->status->partyStatus->equipment[j] && chara[i]->status->partyStatus->item[j] == 151) il->Efficacy(enemyStatusOn, chara[i]->status->partyStatus->item[j], chara[i]->status, specialEfficacy);
					}
					for (int j = 0;j < chara[i]->status->partyStatus->equipment.size();j++){
						if (chara[i]->status->partyStatus->equipment[j]) il->Efficacy(enemyStatusOn, chara[i]->status->partyStatus->item[j], chara[i]->status, specialEfficacy);
					}
				}
				if (chara[i]->status->eStatus > chara[i]->status->eMStatus) chara[i]->status->eStatus = chara[i]->status->eMStatus;
				if (chara[i]->status->sStatus > chara[i]->status->sMStatus) chara[i]->status->sStatus = chara[i]->status->sMStatus;
			}
			Menu = 50;
			mainCharaCursor.clear();
			defaultCharaCursor.clear();
			mainCharaX.clear();
			mainCharaMove.clear();
			tradeFlow = 1;
			guidanceOn = true;
			if (bgms[0]) delete bgms[0];
			sprintf(fileChar, "Bgms/Map.wav");
			sprintf(fileIntroChar, "Bgms/Map.txt");
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			bgms[0]->play(true);
			menuX = 0;
			subcharaMove = 0;
			subcharaCount = 0;
			for (int i = 0;i < playerNum + COMNum;i++){
				mainCharaMove.push_back(0);
			}
			menuCursorX = 0;
			menuCursorY = 0;
			tradeTurn = 0;
			speechFinishOn = false;
			thisChara = NULL;
		}
	}
	
	

	if (menuScreenX > -640 * pageNumX) menuScreenX -= 16;
	else if (menuScreenX < -640 * pageNumX) menuScreenX += 64;
	
	
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(27, 63, 95));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 80, 641, 401);

	string str;
	str = "心　なかま　りすと　心";
	stcha[0]->Draw(hdcSurface, str, 224, 96);
	if (Menu != 50){
		//キャラ名
		if (partyChara.size() <= 12 + (mainCharaCursor[tradeTurn] / 12) * 12){
			for (int i = (mainCharaCursor[tradeTurn] / 12) * 12;i < partyChara.size();i++){
				if (i % 2 == 0){
					str = partyChara[i]->status->charaName;
					stcha[0]->Draw(hdcSurface, str, 176, 144 + 16 * (i - (mainCharaCursor[tradeTurn] / 12) * 12));
				}else{
					str = partyChara[i]->status->charaName;
					stcha[0]->Draw(hdcSurface, str, 384, 128 + 16 * (i - (mainCharaCursor[tradeTurn] / 12) * 12));
				}
			}
		}else{
			for (int i = (mainCharaCursor[tradeTurn] / 12) * 12;i < 12 + (mainCharaCursor[tradeTurn] / 12) * 12;i++){
				if (i % 2 == 0){
					str = partyChara[i]->status->charaName;
					stcha[0]->Draw(hdcSurface, str, 176, 144 + 16 * (i - (mainCharaCursor[tradeTurn] / 12) * 12));
				}else{
					str = partyChara[i]->status->charaName;
					stcha[0]->Draw(hdcSurface, str, 384, 128 + 16 * (i - (mainCharaCursor[tradeTurn] / 12) * 12));
				}
			}
		}
		//カーソル
		if (tradeFlow == 0){
			for (int i = 0;i <= tradeTurn;i++){
				if (i < playerNum){
					if (i == 0) str = "1P";
					else if (i == 1) str = "2P";
					else if (i == 2) str = "3P";
					else if (i == 3) str = "4P";
				}else{
					str = "Co";
				}
				if (cursorCount >= 16 || i < tradeTurn){
					if (mainCharaCursor[i] >= (mainCharaCursor[tradeTurn] / 12) * 12 && mainCharaCursor[i] < 12 + (mainCharaCursor[tradeTurn] / 12) * 12){
						if (mainCharaCursor[i] % 2 == 0){
							stcha[0]->Draw(hdcSurface, str, 160, 144 + (mainCharaCursor[i] - (mainCharaCursor[i] / 12) * 12) * 16);
						}else{
							stcha[0]->Draw(hdcSurface, str, 368, 128 + (mainCharaCursor[i] - (mainCharaCursor[i] / 12) * 12) * 16);
						}
					}
				}
			}
		}
	
		if (spchas[0]){
			spchas[0]->ShortSpeakDraw(hdcSurface, speakSpeed, 0, 0);
			if (speakCount[0] == 0){
				delete spchas[0];
				spchas[0] = NULL;
			}
		}
		vector<SpeakChara*>::iterator it2 = spchal.begin();
		int i = 0;
		while (it2 != spchal.end())  // 末尾要素まで
		{
			spchal[i]->LongSpeakDraw(hdcSurface, speakSpeed, 0);
			if (speakCount[0] == 0){
				delete spchal[i];
				spchal.erase(it2);
			}else{
				++it2;                 // イテレータを１つ進める
				++i;
			}
		}
	
		//キャラ描画
		for (int i = 0;i < mainCharaX.size();i++){
			if (mainCharaMove[i] == 0){
				if (i == tradeTurn && mainCharaX[i] > 256) mainCharaX[i] -= 2;
				else if (mainCharaX[i] <= -40) mainCharaX[i] = 640;
			}else if (mainCharaMove[i] == 1){
				if (mainCharaX[i] > -40) mainCharaX[i] -= 4;
			}else if (mainCharaMove[i] == 2){
				if (mainCharaX[i] > -40) mainCharaX[i] -= 4;
				else{
					mainCharaMove[i] = 0;
					mainCharaX[i] = 640;
				}
			}
		}
		if (!mainCharaMove.empty()){
			for (int i = 0;i < mainCharaCursor.size();i++){
				partyChara[mainCharaCursor[i]]->PaletteChange();
				if (mainCharaMove[i] == 0){
					if (cursorCount < 8 || (cursorCount >= 16 && cursorCount < 24)){
						BitBlt(hdcSurface, mainCharaX[i], 320, 16 * 2, 8 * 2, partyChara[mainCharaCursor[i]]->hdcFaceMask, 0, partyChara[mainCharaCursor[i]]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcSurface, mainCharaX[i], 320, 16 * 2, 8 * 2, partyChara[mainCharaCursor[i]]->hdcColoredFace, 0, partyChara[mainCharaCursor[i]]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcSurface, mainCharaX[i], 336, 17 * 2, 24 * 2, partyChara[mainCharaCursor[i]]->hdcBodyMask, 0, 0, SRCPAINT);
						BitBlt(hdcSurface, mainCharaX[i], 336, 17 * 2, 24 * 2, partyChara[mainCharaCursor[i]]->hdcColoredBody, 0, 0, SRCAND);
					}else if (cursorCount >= 8 && cursorCount < 16){
						BitBlt(hdcSurface, mainCharaX[i], 318, 16 * 2, 8 * 2, partyChara[mainCharaCursor[i]]->hdcFaceMask, 0, partyChara[mainCharaCursor[i]]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcSurface, mainCharaX[i], 318, 16 * 2, 8 * 2, partyChara[mainCharaCursor[i]]->hdcColoredFace, 0, partyChara[mainCharaCursor[i]]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcSurface, mainCharaX[i], 334, 17 * 2, 24 * 2, partyChara[mainCharaCursor[i]]->hdcBodyMask, 17 * 2, 0, SRCPAINT);
						BitBlt(hdcSurface, mainCharaX[i], 334, 17 * 2, 24 * 2, partyChara[mainCharaCursor[i]]->hdcColoredBody, 17 * 2, 0, SRCAND);
					}else if (cursorCount >= 24 && cursorCount < 32){
						BitBlt(hdcSurface, mainCharaX[i], 318, 16 * 2, 8 * 2, partyChara[mainCharaCursor[i]]->hdcFaceMask, 0, partyChara[mainCharaCursor[i]]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcSurface, mainCharaX[i], 318, 16 * 2, 8 * 2, partyChara[mainCharaCursor[i]]->hdcColoredFace, 0, partyChara[mainCharaCursor[i]]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcSurface, mainCharaX[i], 334, 17 * 2, 24 * 2, partyChara[mainCharaCursor[i]]->hdcBodyMask, 34 * 2, 0, SRCPAINT);
						BitBlt(hdcSurface, mainCharaX[i], 334, 17 * 2, 24 * 2, partyChara[mainCharaCursor[i]]->hdcColoredBody, 34 * 2, 0, SRCAND);
					}
				}else{
					if (cursorCount < 8 || (cursorCount >= 16 && cursorCount < 24)){
						BitBlt(hdcSurface, mainCharaX[i], 320, 16 * 2, 8 * 2, partyChara[mainCharaCursor[i]]->hdcFaceMask, 0, partyChara[mainCharaCursor[i]]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcSurface, mainCharaX[i], 320, 16 * 2, 8 * 2, partyChara[mainCharaCursor[i]]->hdcColoredFace, 0, partyChara[mainCharaCursor[i]]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcSurface, mainCharaX[i], 336, 17 * 2, 24 * 2, partyChara[mainCharaCursor[i]]->hdcBodyMask, 0, 0, SRCPAINT);
						BitBlt(hdcSurface, mainCharaX[i], 336, 17 * 2, 24 * 2, partyChara[mainCharaCursor[i]]->hdcColoredBody, 0, 0, SRCAND);
					}else if ((cursorCount >= 8 && cursorCount < 16) || (cursorCount >= 24 && cursorCount < 32)){
						BitBlt(hdcSurface, mainCharaX[i], 318, 16 * 2, 8 * 2, partyChara[mainCharaCursor[i]]->hdcFaceMask, 0, partyChara[mainCharaCursor[i]]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcSurface, mainCharaX[i], 318, 16 * 2, 8 * 2, partyChara[mainCharaCursor[i]]->hdcColoredFace, 0, partyChara[mainCharaCursor[i]]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcSurface, mainCharaX[i] - 6, 334, 22 * 2, 24 * 2, partyChara[mainCharaCursor[i]]->hdcBodyMask, 51 * 2, 0, SRCPAINT);
						BitBlt(hdcSurface, mainCharaX[i] - 6, 334, 22 * 2, 24 * 2, partyChara[mainCharaCursor[i]]->hdcColoredBody, 51 * 2, 0, SRCAND);
					}
				}
			}
		}
	}


	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;


	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}

//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());

}


//武器持ち出し
void CScreenStage::WeaponTake(void)
{
	string str1;
	string str2;
	if (guidanceOn){
		vector<SpeakChara*>::iterator it2 = spchal.begin();
		int i = 0;
		while (it2 != spchal.end())  // 末尾要素まで
		{
			delete spchal[i];
			spchal.erase(it2);
		}
		it2 = spchaq.begin();
		i = 0;
		while (it2 != spchaq.end())  // 末尾要素まで
		{
			delete spchaq[i];
			spchaq.erase(it2);
		}
		str1 = "もっていく　ぶきを　えらんでください心";
		str2 = "";
		spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		speakCount[0] = 500 / (speakSpeed + 1);
		guidanceOn = false;
		menuCursorX = 0;
		menuCursorY = 0;
		mainCharaCursor.clear();
		defaultCharaCursor.clear();
		mainCharaX.clear();
		mainCharaMove.clear();
		mainTakeWeaponType.clear();
		mainSelectWeapon.clear();
		mainCharaCursor.resize(playerNum);
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->player > 0) mainCharaCursor[chara[i]->status->player - 1] = i;
		}
		defaultCharaCursor.resize(playerNum);
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->player > 0) defaultCharaCursor[chara[i]->status->player - 1] = i;
		}
		for (int i = 0;i < playerNum;i++){
			mainCharaX.push_back(176 + 80 * i);
		}
		for (int i = 0;i < playerNum;i++){
			mainCharaMove.push_back(0);
		}
		mainTakeWeaponType.resize(playerNum);
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->player > 0) mainTakeWeaponType[chara[i]->status->player - 1] = chara[i]->status->takeWeaponType;
		}
		for (int i = 0;i < playerNum;i++){
			mainSelectWeapon.push_back(0);
		}
		tradeFlow = 0;
		tradeTurn = 0;
	}
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	for (int i = 0;i < playerNum;i++){
		if (inpc[i]->xPush > 0){
			xPush = 1;
			inputEnd = true;
		}else if (inpc[i]->xPush < 0){
			xPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->yPush > 0){
			yPush = 1;
			inputEnd = true;
		}else if (inpc[i]->yPush < 0){
			yPush = -1;
			inputEnd = true;
		}
		if (inpc[i]->punchPush > 0){
			punchPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->kickPush > 0){
			kickPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->selectPush > 0){
			selectPush = 1;
			inputEnd = true;
		}
		if (inpc[i]->startPush > 0){
			startPush = 1;
			inputEnd = true;
		}
		if (inputEnd) break; 
	}
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->party == pageNumX + 1) thisChara = chara[i];
	}
	tradeFlow = 1;
	for (int i = 0;i < mainCharaX.size();i++){
		if (mainCharaX[i] > -40) tradeFlow = 0;
	}
	
	//入力処理
	for (int i = 0;i < playerNum;i++){
		if (mainCharaMove[i] == 0){
			if (inpc[i]->xPush > 0){
				mainSelectWeapon[i]++;
				if (mainSelectWeapon[i] > 6) mainSelectWeapon[i] = 0;
				sound[23]->play(false);
			}else if (inpc[i]->xPush < 0){
				mainSelectWeapon[i]--;
				if (mainSelectWeapon[i] < 0) mainSelectWeapon[i] = 6;
				sound[23]->play(false);
			}
			if (inpc[i]->punchPush > 0){
				mainCharaMove[i] = 1;
				sound[22]->play(false);
			}
		}else if (mainCharaMove[i] == 1){
			if (inpc[i]->kickPush > 0){
				tradeFlow = 0;
				mainCharaMove[i] = 2;
				sound[23]->play(false);
			}
		}
		if (startPush > 0){
			tradeFlow = 1;
		}
	}
	
	for (int i = 0;i < mainCharaX.size();i++){
		if (mainCharaMove[i] == 0){
			if (i == tradeTurn && mainCharaX[i] > 176 + 80 * i) mainCharaX[i] -= 2;
			else if (mainCharaX[i] <= -44) mainCharaX[i] = 640;
		}else if (mainCharaMove[i] == 1){
			if (mainCharaX[i] > -44) mainCharaX[i] -= 4;
		}else if (mainCharaMove[i] == 2){
			tradeFlow = 0;
			if (mainCharaX[i] > -44) mainCharaX[i] -= 4;
			else{
				mainCharaMove[i] = 0;
				mainCharaX[i] = 640;
			}
		}
	}
	
	if (tradeFlow == 1){
		for (int i = 0;i < mainSelectWeapon.size();i++){
			int weaponNum;
			if (mainSelectWeapon[i] == 0){
				if (mainTakeWeaponType[i] == 1){
					weaponNum = 0;
				}else{
					weaponNum = mainTakeWeaponType[i];
				}
			}else if (mainSelectWeapon[i] == 1){
				weaponNum = 12;
			}else if (mainSelectWeapon[i] == 2){
				weaponNum = 13;
			}else if (mainSelectWeapon[i] == 3){
				weaponNum = 14;
			}else if (mainSelectWeapon[i] == 4){
				weaponNum = 15;
			}else if (mainSelectWeapon[i] == 5){
				weaponNum = 16;
			}else if (mainSelectWeapon[i] == 6){
				weaponNum = 17;
			}
			if (weaponNum != mainTakeWeaponType[i] && weaponNum != 0){
				if (chara[mainCharaCursor[i]]->status->takeWeaponType >= 2){
					vector<Chara*>::iterator it = chara.begin();
					int j = 0;
					while (it != chara.end()){
						if (chara[j]->dsp && chara[mainCharaCursor[i]]->status == chara[j]->dsp->holdStatus){
							delete chara[j];
							chara.erase(it);
						}else{
							++it;                 // イテレータを１つ進める
							++j;
						}
					}
				}else if (chara[mainCharaCursor[i]]->status->takeWeaponType == 1){
					for (int j = 0;j < chara.size();j++){
						if (chara[j]->dsp && chara[mainCharaCursor[i]]->status == chara[j]->dsp->holdStatus){
							chara[j]->status->holdStatus = NULL;
							chara[j]->status->hitType = 10;
							chara[j]->dsp->holdStatus = NULL;
						}
					}
				}
				for (int j = 0;j < chara.size();j++){
					if (chara[j]->status->player > 0) mainCharaCursor[chara[j]->status->player - 1] = j;
				}
				chara.push_back(new Weapon(
					hdcSurface,
					we->hdcCompleteWeapon,			//色加工された完成品武器画像のデバイス
					hdcWeaponMask,			//色加工された完成品武マスク器画像のデバイス
					hdcWeaponBlack,				//武器ブラック画像のデバイス
					we->weaponbmp,		//武器画像データ構造体
					5,  			//キャラの識別
					weaponNum,	 		//武器種類の識別
					chara[mainCharaCursor[i]]->status->x,					//キャラのx座標
					chara[mainCharaCursor[i]]->status->y,					//キャラのy座標
					chara[mainCharaCursor[i]]->status->z,					//キャラのz座標
					topographyZ,		//地形情報
					1				//キャラの向き 0:左、1:右
				));
				chara[mainCharaCursor[i]]->status->takeStatus = chara.back()->status;
				chara[mainCharaCursor[i]]->status->takeWeaponType = chara.back()->status->weaponType;
				chara[mainCharaCursor[i]]->status->takeType = 2;
				chara.back()->status->holdStatus = chara[mainCharaCursor[i]]->status;
				chara.back()->status->hitType = 12;
				chara.back()->dsp->holdStatus = chara[mainCharaCursor[i]]->status;
				chara.back()->status->areaXLB = chara[mainCharaCursor[i]]->status->areaXLB;
				chara.back()->status->areaXCB = chara[mainCharaCursor[i]]->status->areaXCB;
				chara.back()->status->areaXRB = chara[mainCharaCursor[i]]->status->areaXRB;
				chara.back()->status->areaYB = chara[mainCharaCursor[i]]->status->areaYB;
				chara.back()->status->areaXOB = chara[mainCharaCursor[i]]->status->areaXOB;
				chara.back()->status->areaXLA = chara[mainCharaCursor[i]]->status->areaXLA;
				chara.back()->status->areaXCA = chara[mainCharaCursor[i]]->status->areaXCA;
				chara.back()->status->areaXRA = chara[mainCharaCursor[i]]->status->areaXRA;
				chara.back()->status->areaYA = chara[mainCharaCursor[i]]->status->areaYA;
				chara.back()->status->areaXOA = chara[mainCharaCursor[i]]->status->areaXOA;
				chara.back()->status->areaA = chara[mainCharaCursor[i]]->status->areaA;
				chara.back()->status->topographyWidth = chara[mainCharaCursor[i]]->status->topographyWidth;
				chara.back()->status->topographyDepth = chara[mainCharaCursor[i]]->status->topographyDepth;
			}
		}
		Menu = 50;
		mainCharaCursor.clear();
		defaultCharaCursor.clear();
		mainCharaX.clear();
		mainCharaMove.clear();
		mainTakeWeaponType.clear();
		mainSelectWeapon.clear();
		tradeFlow = 1;
		guidanceOn = true;
		if (bgms[0]) delete bgms[0];
		sprintf(fileChar, "Bgms/Map.wav");
		sprintf(fileIntroChar, "Bgms/Map.txt");
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		bgms[0]->play(true);
		menuX = 0;
		subcharaMove = 0;
		subcharaCount = 0;
		for (int i = 0;i < playerNum + COMNum;i++){
			mainCharaMove.push_back(0);
			mainCharaCount.push_back(0);
		}
		menuCursorX = 0;
		menuCursorY = 0;
		tradeTurn = 0;
		speechFinishOn = false;
		thisChara = NULL;
	}
	

	if (menuScreenX > -640 * pageNumX) menuScreenX -= 16;
	else if (menuScreenX < -640 * pageNumX) menuScreenX += 64;
	
	
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(27, 63, 95));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 80, 641, 401);

	string str;
	str = "心　ぶき　せんたく　心";
	stcha[0]->Draw(hdcSurface, str, 224, 96);


	if (spchas[0]){
		spchas[0]->ShortSpeakDraw(hdcSurface, speakSpeed, 0, 0);
		if (speakCount[0] == 0){
			delete spchas[0];
			spchas[0] = NULL;
		}
	}
	vector<SpeakChara*>::iterator it2 = spchal.begin();
	int i = 0;
	while (it2 != spchal.end())  // 末尾要素まで
	{
		spchal[i]->LongSpeakDraw(hdcSurface, speakSpeed, 0);
		if (speakCount[0] == 0){
			delete spchal[i];
			spchal.erase(it2);
		}else{
			++it2;                 // イテレータを１つ進める
			++i;
		}
	}


	int weaponGapX;
	int weaponGapY;
	for (int i = 0;i < mainCharaCursor.size();i++){
		if (i == 0) str = "１Ｐ";
		else if (i == 1) str = "２Ｐ";
		else if (i == 2) str = "３Ｐ";
		else if (i == 3) str = "４Ｐ";
		stcha[0]->Draw(hdcSurface, str, 112 + 112 * i, 144);
		int weaponNum;
		if (mainSelectWeapon[i] == 0){
			if (mainTakeWeaponType[i] == 1){
				weaponNum = 0;
			}else{
				weaponNum = mainTakeWeaponType[i];
			}
		}else if (mainSelectWeapon[i] == 1){
			weaponNum = 12;
		}else if (mainSelectWeapon[i] == 2){
			weaponNum = 13;
		}else if (mainSelectWeapon[i] == 3){
			weaponNum = 14;
		}else if (mainSelectWeapon[i] == 4){
			weaponNum = 15;
		}else if (mainSelectWeapon[i] == 5){
			weaponNum = 16;
		}else if (mainSelectWeapon[i] == 6){
			weaponNum = 17;
		}
		chara[mainCharaCursor[i]]->PaletteChange();
		if (weaponNum >= 2 && weaponNum <= 10){
			if (mainCharaMove[i] == 0){
				if (cursorCount < 8 || (cursorCount >= 16 && cursorCount < 24)){
					weaponGapX = 0;
					weaponGapY = 0;
					BitBlt(hdcSurface, mainCharaX[i], 256, 17 * 2, 32 * 2, chara[mainCharaCursor[i]]->hdcBodyMask, 0, 122 * 2, SRCPAINT);
					BitBlt(hdcSurface, mainCharaX[i], 256, 17 * 2, 32 * 2, chara[mainCharaCursor[i]]->hdcColoredBody, 0, 122 * 2, SRCAND);
				}else if (cursorCount >= 8 && cursorCount < 16){
					weaponGapX = 0;
					weaponGapY = 2;
					BitBlt(hdcSurface, mainCharaX[i], 254, 16 * 2, 32 * 2, chara[mainCharaCursor[i]]->hdcBodyMask, 17 * 2, 122 * 2, SRCPAINT);
					BitBlt(hdcSurface, mainCharaX[i], 254, 16 * 2, 32 * 2, chara[mainCharaCursor[i]]->hdcColoredBody, 17 * 2, 122 * 2, SRCAND);
				}else if (cursorCount >= 24 && cursorCount < 32){
					weaponGapX = 0;
					weaponGapY = 2;
					BitBlt(hdcSurface, mainCharaX[i], 254, 16 * 2, 32 * 2, chara[mainCharaCursor[i]]->hdcBodyMask, 33 * 2, 122 * 2, SRCPAINT);
					BitBlt(hdcSurface, mainCharaX[i], 254, 16 * 2, 32 * 2, chara[mainCharaCursor[i]]->hdcColoredBody, 33 * 2, 122 * 2, SRCAND);
				}
			}else{
				if (cursorCount < 8 || (cursorCount >= 16 && cursorCount < 24)){
					weaponGapX = 0;
					weaponGapY = 0;
					BitBlt(hdcSurface, mainCharaX[i], 256, 17 * 2, 32 * 2, chara[mainCharaCursor[i]]->hdcBodyMask, 0, 122 * 2, SRCPAINT);
					BitBlt(hdcSurface, mainCharaX[i], 256, 17 * 2, 32 * 2, chara[mainCharaCursor[i]]->hdcColoredBody, 0, 122 * 2, SRCAND);
				}else if ((cursorCount >= 8 && cursorCount < 16) || (cursorCount >= 24 && cursorCount < 32)){
					weaponGapX = 2;
					weaponGapY = 2;
					BitBlt(hdcSurface, mainCharaX[i] - 5, 254, 22 * 2, 32 * 2, chara[mainCharaCursor[i]]->hdcBodyMask, 49 * 2, 122 * 2, SRCPAINT);
					BitBlt(hdcSurface, mainCharaX[i] - 5, 254, 22 * 2, 32 * 2, chara[mainCharaCursor[i]]->hdcColoredBody, 49 * 2, 122 * 2, SRCAND);
				}
			}
		}else{
			if (mainCharaMove[i] == 0){
				if (cursorCount < 8 || (cursorCount >= 16 && cursorCount < 24)){
					weaponGapX = 0;
					weaponGapY = 0;
					BitBlt(hdcSurface, mainCharaX[i], 256, 16 * 2, 8 * 2, chara[mainCharaCursor[i]]->hdcFaceMask, 0, chara[mainCharaCursor[i]]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcSurface, mainCharaX[i], 256, 16 * 2, 8 * 2, chara[mainCharaCursor[i]]->hdcColoredFace, 0, chara[mainCharaCursor[i]]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcSurface, mainCharaX[i], 272, 17 * 2, 24 * 2, chara[mainCharaCursor[i]]->hdcBodyMask, 0, 0, SRCPAINT);
					BitBlt(hdcSurface, mainCharaX[i], 272, 17 * 2, 24 * 2, chara[mainCharaCursor[i]]->hdcColoredBody, 0, 0, SRCAND);
				}else if (cursorCount >= 8 && cursorCount < 16){
					weaponGapX = 0;
					weaponGapY = 2;
					BitBlt(hdcSurface, mainCharaX[i], 254, 16 * 2, 8 * 2, chara[mainCharaCursor[i]]->hdcFaceMask, 0, chara[mainCharaCursor[i]]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcSurface, mainCharaX[i], 254, 16 * 2, 8 * 2, chara[mainCharaCursor[i]]->hdcColoredFace, 0, chara[mainCharaCursor[i]]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcSurface, mainCharaX[i], 270, 17 * 2, 24 * 2, chara[mainCharaCursor[i]]->hdcBodyMask, 17 * 2, 0, SRCPAINT);
					BitBlt(hdcSurface, mainCharaX[i], 270, 17 * 2, 24 * 2, chara[mainCharaCursor[i]]->hdcColoredBody, 17 * 2, 0, SRCAND);
				}else if (cursorCount >= 24 && cursorCount < 32){
					weaponGapX = 0;
					weaponGapY = 2;
					BitBlt(hdcSurface, mainCharaX[i], 254, 16 * 2, 8 * 2, chara[mainCharaCursor[i]]->hdcFaceMask, 0, chara[mainCharaCursor[i]]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcSurface, mainCharaX[i], 254, 16 * 2, 8 * 2, chara[mainCharaCursor[i]]->hdcColoredFace, 0, chara[mainCharaCursor[i]]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcSurface, mainCharaX[i], 270, 17 * 2, 24 * 2, chara[mainCharaCursor[i]]->hdcBodyMask, 34 * 2, 0, SRCPAINT);
					BitBlt(hdcSurface, mainCharaX[i], 270, 17 * 2, 24 * 2, chara[mainCharaCursor[i]]->hdcColoredBody, 34 * 2, 0, SRCAND);
				}
			}else{
				if (cursorCount < 8 || (cursorCount >= 16 && cursorCount < 24)){
					weaponGapX = 0;
					weaponGapY = 0;
					BitBlt(hdcSurface, mainCharaX[i], 256, 16 * 2, 8 * 2, chara[mainCharaCursor[i]]->hdcFaceMask, 0, chara[mainCharaCursor[i]]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcSurface, mainCharaX[i], 256, 16 * 2, 8 * 2, chara[mainCharaCursor[i]]->hdcColoredFace, 0, chara[mainCharaCursor[i]]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcSurface, mainCharaX[i], 272, 17 * 2, 24 * 2, chara[mainCharaCursor[i]]->hdcBodyMask, 0, 0, SRCPAINT);
					BitBlt(hdcSurface, mainCharaX[i], 272, 17 * 2, 24 * 2, chara[mainCharaCursor[i]]->hdcColoredBody, 0, 0, SRCAND);
				}else if ((cursorCount >= 8 && cursorCount < 16) || (cursorCount >= 24 && cursorCount < 32)){
					weaponGapX = 0;
					weaponGapY = 2;
					BitBlt(hdcSurface, mainCharaX[i], 254, 16 * 2, 8 * 2, chara[mainCharaCursor[i]]->hdcFaceMask, 0, chara[mainCharaCursor[i]]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcSurface, mainCharaX[i], 254, 16 * 2, 8 * 2, chara[mainCharaCursor[i]]->hdcColoredFace, 0, chara[mainCharaCursor[i]]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcSurface, mainCharaX[i] - 6, 270, 22 * 2, 24 * 2, chara[mainCharaCursor[i]]->hdcBodyMask, 51 * 2, 0, SRCPAINT);
					BitBlt(hdcSurface, mainCharaX[i] - 6, 270, 22 * 2, 24 * 2, chara[mainCharaCursor[i]]->hdcColoredBody, 51 * 2, 0, SRCAND);
				}
			}
		}
		if (weaponNum == 0){
			str = "なにもない";
		}else if (weaponNum == 2){		//戸板
			str = "といた";
			BitBlt(hdcSurface, mainCharaX[i] - 4 * 2 + weaponGapX, 248 - weaponGapY, 24 * 2, 8 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 24 - 0) * 2, 0 * 2, SRCPAINT);
			BitBlt(hdcSurface, mainCharaX[i] - 4 * 2 + weaponGapX, 248 - weaponGapY, 24 * 2, 8 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 24 - 0) * 2, 0 * 2, SRCAND);
		}else if (weaponNum == 3){		//桶
			str = "おけ";
			BitBlt(hdcSurface, mainCharaX[i] - 0 * 2 + weaponGapX, 224 - weaponGapY, 16 * 2, 16 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 16 - 24) * 2, 0 * 2, SRCPAINT);
			BitBlt(hdcSurface, mainCharaX[i] - 0 * 2 + weaponGapX, 224 - weaponGapY, 16 * 2, 16 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 16 - 24) * 2, 0 * 2, SRCAND);
		}else if (weaponNum == 4){		//切り株
			str = "きりかぶ";
			BitBlt(hdcSurface, mainCharaX[i] - 0 * 2 + weaponGapX, 224 - weaponGapY, 16 * 2, 16 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 16 - 40) * 2, 0 * 2, SRCPAINT);
			BitBlt(hdcSurface, mainCharaX[i] - 0 * 2 + weaponGapX, 224 - weaponGapY, 16 * 2, 16 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 16 - 40) * 2, 0 * 2, SRCAND);
		}else if (weaponNum == 5){		//岩
			str = "いわ";
			BitBlt(hdcSurface, mainCharaX[i] - 0 * 2 + weaponGapX, 224 - weaponGapY, 16 * 2, 16 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 16 - 56) * 2, 0 * 2, SRCPAINT);
			BitBlt(hdcSurface, mainCharaX[i] - 0 * 2 + weaponGapX, 224 - weaponGapY, 16 * 2, 16 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 16 - 56) * 2, 0 * 2, SRCAND);
		}else if (weaponNum == 6){		//大八車
			str = "だいはちぐるま";
			BitBlt(hdcSurface, mainCharaX[i] - 0 * 2 + weaponGapX, 234 - weaponGapY, 24 * 2, 14 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 24 - 72) * 2, 0 * 2, SRCPAINT);
			BitBlt(hdcSurface, mainCharaX[i] - 0 * 2 + weaponGapX, 234 - weaponGapY, 24 * 2, 14 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 24 - 72) * 2, 0 * 2, SRCAND);
		}else if (weaponNum == 11){		//石ころ
			str = "いしころ";
			BitBlt(hdcSurface, mainCharaX[i] + 4 * 2 + weaponGapX, 278 - weaponGapY, 8 * 2, 8 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 8 - 16) * 2, 8 * 2, SRCPAINT);
			BitBlt(hdcSurface, mainCharaX[i] + 4 * 2 + weaponGapX, 278 - weaponGapY, 8 * 2, 8 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 8 - 16) * 2, 8 * 2, SRCAND);
		}else if (weaponNum == 12){		//長ドス
			str = "ながどす";
			BitBlt(hdcSurface, mainCharaX[i] + 9 * 2 + weaponGapX, 256 - weaponGapY, 9 * 2, 16 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 9 - 0) * 2, 16 * 2, SRCPAINT);
			BitBlt(hdcSurface, mainCharaX[i] + 9 * 2 + weaponGapX, 256 - weaponGapY, 9 * 2, 16 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 9 - 0) * 2, 16 * 2, SRCAND);
		}else if (weaponNum == 13){		//竹やり
			str = "たけやり";
			BitBlt(hdcSurface, mainCharaX[i] + 9 * 2 + weaponGapX, 242 - weaponGapY, 12 * 2, 22 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 12 - 25) * 2, 16 * 2, SRCPAINT);
			BitBlt(hdcSurface, mainCharaX[i] + 9 * 2 + weaponGapX, 242 - weaponGapY, 12 * 2, 22 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 12 - 25) * 2, 16 * 2, SRCAND);
		}else if (weaponNum == 14){		//寸鉄
			str = "すんてつ";
			BitBlt(hdcSurface, mainCharaX[i] + 4 * 2 + weaponGapX, 278 - weaponGapY, 8 * 2, 8 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 8 - 0) * 2, 55 * 2, SRCPAINT);
			BitBlt(hdcSurface, mainCharaX[i] + 4 * 2 + weaponGapX, 278 - weaponGapY, 8 * 2, 8 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 8 - 0) * 2, 55 * 2, SRCAND);
		}else if (weaponNum == 15){		//分銅鎖
			str = "ふんどうくさり";
			BitBlt(hdcSurface, mainCharaX[i] + 9 * 2 + weaponGapX, 282 - weaponGapY, 8 * 2, 16 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 8 - 85) * 2, 38 * 2, SRCPAINT);
			BitBlt(hdcSurface, mainCharaX[i] + 9 * 2 + weaponGapX, 282 - weaponGapY, 8 * 2, 16 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 8 - 85) * 2, 38 * 2, SRCAND);
		}else if (weaponNum == 16){		//焙烙玉
			str = "ほうろくだま";
			BitBlt(hdcSurface, mainCharaX[i] + 4 * 2 + weaponGapX, 278 - weaponGapY, 8 * 2, 8 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 8 - 8) * 2, 55 * 2, SRCPAINT);
			BitBlt(hdcSurface, mainCharaX[i] + 4 * 2 + weaponGapX, 278 - weaponGapY, 8 * 2, 8 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 8 - 8) * 2, 55 * 2, SRCAND);
		}else if (weaponNum == 17){		//花火
			str = "はなび";
			BitBlt(hdcSurface, mainCharaX[i] + 4 * 2 + weaponGapX, 278 - weaponGapY, 8 * 2, 8 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 8 - 74) * 2, 30 * 2, SRCPAINT);
			BitBlt(hdcSurface, mainCharaX[i] + 4 * 2 + weaponGapX, 278 - weaponGapY, 8 * 2, 8 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 8 - 74) * 2, 30 * 2, SRCAND);
			BitBlt(hdcSurface, mainCharaX[i] + 4 * 2 + weaponGapX + 2 * 2, 278 - weaponGapY - 6 * 2, 4 * 2, 6 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 4 - 82) * 2, 20 * 2, SRCPAINT);
			BitBlt(hdcSurface, mainCharaX[i] + 4 * 2 + weaponGapX + 2 * 2, 278 - weaponGapY - 6 * 2, 4 * 2, 6 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 4 - 82) * 2, 20 * 2, SRCAND);
		}
		stcha[0]->Draw(hdcSurface, str, 112 + 112 * i, 176);
	}

	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;


	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
		// テキストを描画する前に呼び出す。
		m_Text.Begin();
	}

//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());

}


//====================================================================
