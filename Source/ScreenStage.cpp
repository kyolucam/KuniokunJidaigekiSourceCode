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

// コンストラクタ
CScreenStage::CScreenStage()
{
	loopNum = 0;
	sphchanum = 0;
	SENum = 0;
	
	srand((unsigned int) time(0));
	
//サーフェス
	g_lpBackBuffer = NULL;
	main_Surface = NULL;
	if (DRAW_MODE == 0){
		ZeroMemory(&s_desc, sizeof(D3DSURFACE_DESC));
		hr = g_pD3DDevice->GetBackBuffer( 0, 0, D3DBACKBUFFER_TYPE_MONO, &g_lpBackBuffer );
		if (FAILED(hr)){
			char chaa[20];
			char chaaa[20];
			sprintf(chaa, "バックバッファの取得に失敗");
			sprintf(chaaa, "警告");
			MessageBox(NULL,chaa,chaaa,MB_OK);
		}
		hr = g_lpBackBuffer->GetDesc(&s_desc);
		if (WIDTH * 3 == HEIGHT * 4){
			surfaceWIDTH = 640;
			surfaceHEIGHT = 480;
		}else if (BackBuffer == 2){
			surfaceWIDTH = 480 * WIDTH / HEIGHT;		// ウィンドウの幅
			surfaceHEIGHT = 480;		// ウィンドウの高さ
		}else{
			surfaceWIDTH = WIDTH;
			surfaceHEIGHT = HEIGHT;
		}
		hr = g_pD3DDevice->CreateOffscreenPlainSurface(
			surfaceWIDTH,
			surfaceHEIGHT,
			D3DFMT_X8R8G8B8,
			D3DPOOL_DEFAULT,
			&main_Surface,
			NULL
		);
	}
/*	if (s_desc.Width == 0 || s_desc.Height == 0){
		SetRect( &SrcRect, 0, 0, 640, 480 );
		SetRect( &DestRect, 0, 0, 640, 480 );
		hr = g_pD3DDevice->CreateOffscreenPlainSurface(
									640,
									480,
									D3DFMT_X8R8G8B8,
									D3DPOOL_DEFAULT,
									&main_Surface,
									NULL
		);
	}else{
		SetRect( &SrcRect, 0, 0, s_desc.Width, s_desc.Height );
		SetRect( &DestRect, 0, 0, s_desc.Width, s_desc.Height );
		hr = g_pD3DDevice->CreateOffscreenPlainSurface(
									s_desc.Width,
									s_desc.Height,
									D3DFMT_X8R8G8B8,
									D3DPOOL_DEFAULT,
									&main_Surface,
									NULL
		);
	}
*/	if (FAILED(hr)){
		char chaa[20];
		char chaaa[20];
		sprintf(chaa, "サーフェスの作成に失敗");
		sprintf(chaaa, "警告");
		MessageBox(NULL,chaa,chaaa,MB_OK);
	}
	bmpInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bmpInfo.bmiHeader.biPlanes = 1;
	bmpInfo.bmiHeader.biBitCount = 32;
	bmpInfo.bmiHeader.biCompression = BI_RGB;

	beforeTime = timeGetTime();
	frames = 0;
	FPS = 0;


//各種ファイル読み込み
	//ステージデータ数把握
	int cnt = 0; int are = 0;
	while (true){
		//０番目の有無から
		sprintf(fileChar, "Stages/Stage%d-%d.txt", cnt, are);
		fi.open(fileChar);
		if (!fi){
			break;
		}else{
			while(fi.getline(chars, 512)){
				strvec.push_back(new string(chars));
			}
			fi.close();
			fi.clear();
			start = 0;
			end = 1;
			for (int i = 0;i < strvec.size();i++){
				if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#CONNECTSTART#") == 0) start = i;
			}
			for (int i = 0;i < strvec.size();i++){
				if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#CONNECTEND#") == 0) end = i;
			}
			str = "";
			int i = 0;int j = 0;
			bool nameOn = false;
			int h = 0;
			while (j != string::npos){
				i = strvec[start + 1]->find(",",i) + 1;
				j = strvec[start + 1]->find(",",i);
				str.append(strvec[start + 1]->substr(i, j - i));		//文字を保存
				if (h == 0){
					countryUp.push_back(atol(str.c_str()));
				}else if (h == 1){
					countryDown.push_back(atol(str.c_str()));
				}else if (h == 2){
					countryLeft.push_back(atol(str.c_str()));
				}else if (h == 3){
					countryRight.push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
			for (int i = 0;i < strvec.size();i++){
				delete strvec[i];
			}
			strvec.clear();
		}
		are++;
		while (true){
			sprintf(fileChar, "Stages/Stage%d-%d.txt", cnt, are);
			fi.open(fileChar, ios::in | ios::binary);
			if (!fi){
				countryFileNum.push_back(are);
				are = 0;
				break;
			}else{
				fi.close();
				fi.clear();
			}
			are++;
		}
		cnt++;
	}
//	cnt = 0;
//	while (true){
//		sprintf(fileChar, "Stages/DuelStage%d.txt", cnt);
//		fi.open(fileChar, ios::in | ios::binary);
//		if (fi){
//			cnt++;
//			fi.close();
//			fi.clear();
//		}else{
//			break;
//		}
//	}
//	duelStageNum = cnt;
	
	for (int s = 0;s < countryFileNum.size();s++){
		for (int t = 0;t < countryFileNum[s];t++){
			//ステージデータ読み込み
			sprintf(fileChar, "Stages/Stage%d-%d.txt", s, t);
			fi.open(fileChar, ios::in | ios::binary);
		//	fi.open(fileChar);
			if (fi){
				char cha1[2];
				char cha2[2];
				char chan[4];
				sprintf(cha1, "");
				sprintf(cha2, "");
				strs = "";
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
					}else{
						strs.append(cha1);		//文字を保存
					}
				}
				fi.close();
				fi.clear();
				int i = 0;int j = 0;
				int h = 0;
				str = "";
				string strr;
				thisstr = *strvec[0];
				str = "";
				//ステージ名取得
				start = 0;
				end = 1;
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#COUNTRYNAMESTART#") == 0) start = i;
				}
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#COUNTRYNAMEEND#") == 0) end = i;
				}
				for (int g = 0;g < end - start - 1;g++){
					int i = 0;int j = 0;
					char *stop;
					long l;
					double d;
					i = strvec[g + start + 1]->find(",",i) + 1;
					j = strvec[g + start + 1]->find(",",i);
					str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				}
				h = t;
				sprintf(statuschar, "%d0", h);
				strr = statuschar;
				str.append(strr);
				duelStageName.push_back(str);		//文字を保存
				str = "";
				//ステージ紹介取得
				start = 0;
				end = 1;
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#INTRODUCESTART#") == 0) start = i;
				}
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#INTRODUCEEND#") == 0) end = i;
				}
				for (int g = 0;g < end - start - 1;g++){
					int i = 0;int j = 0;
					char *stop;
					long l;
					double d;
					i = strvec[g + start + 1]->find(",",i) + 1;
					j = strvec[g + start + 1]->find(",",i);
					str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				}
				duelStageIntroduce.push_back(str);		//文字を保存
				str = "";
				for (int i = 0;i < strvec.size();i++){
					delete strvec[i];
				}
				strvec.clear();
			}
		}
	}
	duelStageNum = 0;
	while (true){
		//ステージデータ読み込み
		sprintf(fileChar, "Stages/DuelStage%d.txt", duelStageNum);
		fi.open(fileChar, ios::in | ios::binary);
	//	fi.open(fileChar);
		if (fi){
			duelStageNum++;
			char cha1[2];
			char cha2[2];
			char chan[4];
			sprintf(cha1, "");
			sprintf(cha2, "");
			strs = "";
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
				}else{
					strs.append(cha1);		//文字を保存
				}
			}
			fi.close();
			fi.clear();
			int i = 0;int j = 0;
			int h = 0;
			str = "";
			string strr;
			thisstr = *strvec[0];
			str = "";
			//ステージ名取得
			start = 0;
			end = 1;
			for (int i = 0;i < strvec.size();i++){
				if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#COUNTRYNAMESTART#") == 0) start = i;
			}
			for (int i = 0;i < strvec.size();i++){
				if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#COUNTRYNAMEEND#") == 0) end = i;
			}
			for (int g = 0;g < end - start - 1;g++){
				int i = 0;int j = 0;
				char *stop;
				long l;
				double d;
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
			}
			duelStageName.push_back(str);		//文字を保存
			str = "";
			//ステージ紹介取得
			start = 0;
			end = 1;
			for (int i = 0;i < strvec.size();i++){
				if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#INTRODUCESTART#") == 0) start = i;
			}
			for (int i = 0;i < strvec.size();i++){
				if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#INTRODUCEEND#") == 0) end = i;
			}
			for (int g = 0;g < end - start - 1;g++){
				int i = 0;int j = 0;
				char *stop;
				long l;
				double d;
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
			}
			duelStageIntroduce.push_back(str);		//文字を保存
			str = "";
			for (int i = 0;i < strvec.size();i++){
				delete strvec[i];
			}
			strvec.clear();
		}else break;
	}


	//キャラ情報読み込み
	fi.open("Datas/storycharadata.txt");
	if (fi){
		vector<string> SpecialDataSet;		//必殺技一覧の名前データ
		vector<string> EquipDataSet;		//通常装備一覧の名前データ
		vector<string> HardEquipDataSet;		//高難度装備一覧の名前データ
		while(fi.getline(chars, 512)){
			strvec.push_back(new string(chars));
		}
		fi.close();
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#CHARADATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#CHARADATAEND#") == 0) end = i;
		}
		CharaData.resize(end - start - 1);
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			bool nameOn = false;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (!nameOn){
					CharaDataName.push_back(str);
					nameOn = true;
				}else if (h == 13){
					SpecialDataSet.push_back(str);
				}else if (h == 14){
					EquipDataSet.push_back(str);
				}else if (h == 15){
					HardEquipDataSet.push_back(str);
				}else{
					CharaData[g].push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
			CharaData[g].pop_back();
		}
		SpecialData.resize(SpecialDataSet.size());
		for (int g = 0;g < SpecialDataSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = SpecialDataSet[g].find("-",i) + 1;
				j = SpecialDataSet[g].find("-",i);
				str.append(SpecialDataSet[g].substr(i, j - i));		//文字を保存
				int h;
				if (str.size() > 0){
					h = atol(str.c_str());
					SpecialData[g].push_back(h);
				}
				str = "";
			}
		}
		EquipData.resize(EquipDataSet.size());
		for (int g = 0;g < EquipDataSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = EquipDataSet[g].find("-",i) + 1;
				j = EquipDataSet[g].find("-",i);
				str.append(EquipDataSet[g].substr(i, j - i));		//文字を保存
				int h;
				if (str.size() > 0){
					h = atol(str.c_str());
					EquipData[g].push_back(h);
				}
				str = "";
			}
		}
		HardEquipData.resize(HardEquipDataSet.size());
		for (int g = 0;g < HardEquipDataSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = HardEquipDataSet[g].find("-",i) + 1;
				j = HardEquipDataSet[g].find("-",i);
				str.append(HardEquipDataSet[g].substr(i, j - i));		//文字を保存
				int h;
				if (str.size() > 0){
					h = atol(str.c_str());
					HardEquipData[g].push_back(h);
				}
				str = "";
			}
		}
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#NEUTRALCHARADATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#NEUTRALCHARADATAEND#") == 0) end = i;
		}
		NeutralData.resize(end - start - 1);
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			bool nameOn = false;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (!nameOn){
					NeutralDataName.push_back(str);
					nameOn = true;
				}else{
					NeutralData[g].push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
			NeutralData[g].pop_back();
		}
		for (int i = 0;i < strvec.size();i++){
			delete strvec[i];
		}
		strvec.clear();
		SpecialDataSet.clear();
		EquipDataSet.clear();
		HardEquipDataSet.clear();
	}
	//一家情報読み込み
	fi.open("Datas/familydata.txt");
	if (fi){
		while(fi.getline(chars, 512)){
			strvec.push_back(new string(chars));
		}
		fi.close();
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#FAMILYDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#FAMILYDATAEND#") == 0) end = i;
		}
		FamilyData.resize(end - start - 1);
		str = "";
		vector<string> FollowerDataNameSet;		//雑魚の名前データ一覧
		vector<string> FollowerDataDuelSwitchSet;
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			bool nameOn = false;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (!nameOn){
					FamilyDataName.push_back(str);
					nameOn = true;
				}else if (h == 9){
					FollowerDataDuelSwitchSet.push_back(str);
				}else if (h == 10){
					FollowerDataNameSet.push_back(str);
				}else{
					FamilyData[g].push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
			FamilyData[g].pop_back();
		}
		FollowerDataName.resize(FollowerDataNameSet.size());
		for (int g = 0;g < FollowerDataNameSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = FollowerDataNameSet[g].find("-",i) + 1;
				j = FollowerDataNameSet[g].find("-",i);
				str.append(FollowerDataNameSet[g].substr(i, j - i));		//文字を保存
				FollowerDataName[g].push_back(str);
				str = "";
			}
			FollowerDataName[g].pop_back();
		}
		FollowerDataDuelSwitch.resize(FollowerDataDuelSwitchSet.size());
		for (int g = 0;g < FollowerDataDuelSwitchSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = FollowerDataDuelSwitchSet[g].find("-",i) + 1;
				j = FollowerDataDuelSwitchSet[g].find("-",i);
				str.append(FollowerDataDuelSwitchSet[g].substr(i, j - i));		//文字を保存
				FollowerDataDuelSwitch[g].push_back(atol(str.c_str()));
				str = "";
			}
			FollowerDataDuelSwitch[g].pop_back();
		}
		for (int i = 0;i < strvec.size();i++){
			delete strvec[i];
		}
		strvec.clear();
	}
	//ＣＰＵ情報読み込み
	fi.open("Datas/comstyledata.txt");
	if (fi){
		while(fi.getline(chars, 512)){
			strvec.push_back(new string(chars));
		}
		fi.close();
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#COMSTYLEDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#COMSTYLEDATAEND#") == 0) end = i;
		}
		COMData.resize(end - start - 1);
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			bool nameOn = false;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (!nameOn){
					COMDataName.push_back(str);
					nameOn = true;
				}else{
					char *stop;
					long l;
					l = strtol(str.c_str(), &stop, 16);
					COMData[g].push_back(l);
				}
				str = "";
			}
			COMData[g].pop_back();
		}
		for (int i = 0;i < strvec.size();i++){
			delete strvec[i];
		}
		strvec.clear();
	}
	//イベント情報読み込み
	fi.open("Datas/eventdata.txt");
	if (fi){
		while(fi.getline(chars, 512)){
			strvec.push_back(new string(chars));
		}
		fi.close();
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#FAMILYTYPEDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#FAMILYTYPEDATAEND#") == 0) end = i;
		}
		FamilyEvent.resize(end - start - 1);
		FamilyEventStringSet.resize(end - start - 1);
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (h <= 1 || h >= 5){
					FamilyEventStringSet[g].push_back(str);
				}else{
					FamilyEvent[g].push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
			FamilyEventStringSet[g].pop_back();
		}
		BossNum.resize(FamilyEventStringSet.size());
		for (int g = 0;g < FamilyEventStringSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = FamilyEventStringSet[g][0].find("-",i) + 1;
				j = FamilyEventStringSet[g][0].find("-",i);
				str.append(FamilyEventStringSet[g][0].substr(i, j - i));		//文字を保存
				BossNum[g].push_back(atol(str.c_str()));
				str = "";
			}
			BossNum[g].pop_back();
		}
		BattleNum.resize(FamilyEventStringSet.size());
		for (int g = 0;g < FamilyEventStringSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = FamilyEventStringSet[g][1].find("-",i) + 1;
				j = FamilyEventStringSet[g][1].find("-",i);
				str.append(FamilyEventStringSet[g][1].substr(i, j - i));		//文字を保存
				BattleNum[g].push_back(atol(str.c_str()));
				str = "";
			}
			BattleNum[g].pop_back();
		}
		FirstMeetSpeech.resize(FamilyEventStringSet.size());
		for (int g = 0;g < FamilyEventStringSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = FamilyEventStringSet[g][2].find("-",i) + 1;
				j = FamilyEventStringSet[g][2].find("-",i);
				str.append(FamilyEventStringSet[g][2].substr(i, j - i));		//文字を保存
				FirstMeetSpeech[g].push_back(atol(str.c_str()));
				str = "";
			}
			FirstMeetSpeech[g].pop_back();
		}
		AfterMeetSpeech.resize(FamilyEventStringSet.size());
		for (int g = 0;g < FamilyEventStringSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = FamilyEventStringSet[g][3].find("-",i) + 1;
				j = FamilyEventStringSet[g][3].find("-",i);
				str.append(FamilyEventStringSet[g][3].substr(i, j - i));		//文字を保存
				AfterMeetSpeech[g].push_back(atol(str.c_str()));
				str = "";
			}
			AfterMeetSpeech[g].pop_back();
		}
		WinSpeech.resize(FamilyEventStringSet.size());
		for (int g = 0;g < FamilyEventStringSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = FamilyEventStringSet[g][4].find("-",i) + 1;
				j = FamilyEventStringSet[g][4].find("-",i);
				str.append(FamilyEventStringSet[g][4].substr(i, j - i));		//文字を保存
				WinSpeech[g].push_back(atol(str.c_str()));
				str = "";
			}
			WinSpeech[g].pop_back();
		}
		LoseSpeech.resize(FamilyEventStringSet.size());
		for (int g = 0;g < FamilyEventStringSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = FamilyEventStringSet[g][5].find("-",i) + 1;
				j = FamilyEventStringSet[g][5].find("-",i);
				str.append(FamilyEventStringSet[g][5].substr(i, j - i));		//文字を保存
				LoseSpeech[g].push_back(atol(str.c_str()));
				str = "";
			}
			LoseSpeech[g].pop_back();
		}
		SelectSpeech.resize(FamilyEventStringSet.size());
		for (int g = 0;g < FamilyEventStringSet.size();g++){
			if (FamilyEventStringSet[g].size() > 6){
				string strr;
				int i = 0;int j = 0;
				while (j != string::npos){
					i = FamilyEventStringSet[g][6].find("-",i) + 1;
					j = FamilyEventStringSet[g][6].find("-",i);
					str.append(FamilyEventStringSet[g][6].substr(i, j - i));		//文字を保存
					SelectSpeech[g].push_back(atol(str.c_str()));
					str = "";
				}
				SelectSpeech[g].pop_back();
			}else{
				SelectSpeech[g].push_back(-1);
			}
		}
		ConfirmSpeech.resize(FamilyEventStringSet.size());
		for (int g = 0;g < FamilyEventStringSet.size();g++){
			if (FamilyEventStringSet[g].size() > 6){
				string strr;
				int i = 0;int j = 0;
				while (j != string::npos){
					i = FamilyEventStringSet[g][7].find("-",i) + 1;
					j = FamilyEventStringSet[g][7].find("-",i);
					str.append(FamilyEventStringSet[g][7].substr(i, j - i));		//文字を保存
					ConfirmSpeech[g].push_back(atol(str.c_str()));
					str = "";
				}
				ConfirmSpeech[g].pop_back();
			}else{
				ConfirmSpeech[g].push_back(-1);
			}
		}
		for (int g = 0;g < FamilyEventStringSet.size();g++){
			if (FamilyEventStringSet[g].size() > 6){
				str = FamilyEventStringSet[g][8];
				ConfirmOnSpeech.push_back(atol(str.c_str()));
			}else{
				ConfirmOnSpeech.push_back(-1);
			}
		}
		str = "";
		SelectOnceSpeech.resize(FamilyEventStringSet.size());
		for (int g = 0;g < FamilyEventStringSet.size();g++){
			if (FamilyEventStringSet[g].size() > 6){
				string strr;
				int i = 0;int j = 0;
				while (j != string::npos){
					i = FamilyEventStringSet[g][9].find("-",i) + 1;
					j = FamilyEventStringSet[g][9].find("-",i);
					str.append(FamilyEventStringSet[g][9].substr(i, j - i));		//文字を保存
					SelectOnceSpeech[g].push_back(atol(str.c_str()));
					str = "";
				}
				SelectOnceSpeech[g].pop_back();
			}else{
				SelectOnceSpeech[g].push_back(-1);
			}
		}
		YesSpeech.resize(FamilyEventStringSet.size());
		for (int g = 0;g < FamilyEventStringSet.size();g++){
			if (FamilyEventStringSet[g].size() > 6){
				string strr;
				int i = 0;int j = 0;
				while (j != string::npos){
					i = FamilyEventStringSet[g][10].find("-",i) + 1;
					j = FamilyEventStringSet[g][10].find("-",i);
					str.append(FamilyEventStringSet[g][10].substr(i, j - i));		//文字を保存
					YesSpeech[g].push_back(atol(str.c_str()));
					str = "";
				}
				YesSpeech[g].pop_back();
			}else{
				YesSpeech[g].push_back(-1);
			}
		}
		NoSpeech.resize(FamilyEventStringSet.size());
		for (int g = 0;g < FamilyEventStringSet.size();g++){
			if (FamilyEventStringSet[g].size() > 6){
				string strr;
				int i = 0;int j = 0;
				while (j != string::npos){
					i = FamilyEventStringSet[g][11].find("-",i) + 1;
					j = FamilyEventStringSet[g][11].find("-",i);
					str.append(FamilyEventStringSet[g][11].substr(i, j - i));		//文字を保存
					NoSpeech[g].push_back(atol(str.c_str()));
					str = "";
				}
				NoSpeech[g].pop_back();
			}else{
				NoSpeech[g].push_back(-1);
			}
		}

		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PARTYJOINDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PARTYJOINDATAEND#") == 0) end = i;
		}
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			i = strvec[g + start + 1]->find(",",i) + 1;
			j = strvec[g + start + 1]->find(",",i);
			str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
			PartyJoinStringSet.push_back(str);
			str = "";
		}
		PartyBossNum.resize(PartyJoinStringSet.size());
		for (int g = 0;g < PartyJoinStringSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = PartyJoinStringSet[g].find("-",i) + 1;
				j = PartyJoinStringSet[g].find("-",i);
				str.append(PartyJoinStringSet[g].substr(i, j - i));		//文字を保存
				PartyBossNum[g].push_back(atol(str.c_str()));
				str = "";
			}
			PartyBossNum[g].pop_back();
		}

		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PARTYDIRECTJOINDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PARTYDIRECTJOINDATAEND#") == 0) end = i;
		}
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (h == 0){
					PartyDirectBossNum.push_back(atol(str.c_str()));
				}else if (h == 1){
					PartyDirectSpeechNum.push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
		}


		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#EVENTTALKDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#EVENTTALKDATAEND#") == 0) end = i;
		}
		EventTalk.resize(end - start - 1);
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (h <= 1){
					EventTalk[g].push_back(atol(str.c_str()));
				}else if (h == 2){
					EventTalkStringSet.push_back(str);
				}
				h++;
				str = "";
			}
//			EventTalkStringSet[g].pop_back();
		}
		TalkSpeech.resize(EventTalkStringSet.size());
		for (int g = 0;g < EventTalkStringSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = EventTalkStringSet[g].find("-",i) + 1;
				j = EventTalkStringSet[g].find("-",i);
				str.append(EventTalkStringSet[g].substr(i, j - i));		//文字を保存
				TalkSpeech[g].push_back(atol(str.c_str()));
				str = "";
			}
			TalkSpeech[g].pop_back();
		}


		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#HOMETALKDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#HOMETALKDATAEND#") == 0) end = i;
		}
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (h == 0){
					HomeTalkBossNum.push_back(atol(str.c_str()));
				}else if (h == 1){
					HomeTalkSpeechStringSet.push_back(str);
				}
				h++;
				str = "";
			}
//			EventTalkStringSet[g].pop_back();
		}
		HomeTalkSpeech.resize(HomeTalkSpeechStringSet.size());
		for (int g = 0;g < HomeTalkSpeechStringSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = HomeTalkSpeechStringSet[g].find("-",i) + 1;
				j = HomeTalkSpeechStringSet[g].find("-",i);
				str.append(HomeTalkSpeechStringSet[g].substr(i, j - i));		//文字を保存
				HomeTalkSpeech[g].push_back(atol(str.c_str()));
				str = "";
			}
			HomeTalkSpeech[g].pop_back();
		}

		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PARTYLEAVEDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PARTYLEAVEDATAEND#") == 0) end = i;
		}
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (h == 0){
					LeaveBossNum.push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
		}
 
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PARTYCOMEBACKDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PARTYCOMEBACKDATAEND#") == 0) end = i;
		}
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (h == 0){
					ComebackBossNum.push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
		}

		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#SHOPCHANGESTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#SHOPCHANGEEND#") == 0) end = i;
		}
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (h == 0){
					ChangeNum.push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
		}

		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#MAPCHANGESTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#MAPCHANGEEND#") == 0) end = i;
		}
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (h == 0){
					ChangeCountry.push_back(atol(str.c_str()));
				}else if (h == 1){
					ChangeArea.push_back(atol(str.c_str()));
				}else if (h == 2){
					MapProperty.push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
		}

		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#SHOPEVENTSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#SHOPEVENTEND#") == 0) end = i;
		}
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (h == 0){
					ShopEventType.push_back(atol(str.c_str()));
				}else if (h == 1){
					ShopEventList.push_back(atol(str.c_str()));
				}else if (h == 2){
					ShopEventMap.push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
		}

		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#ITEMEVENTSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#ITEMEVENTEND#") == 0) end = i;
		}
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (h == 0){
					ItemEvent.push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
		}

		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#SPECIALEVENTSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#SPECIALEVENTEND#") == 0) end = i;
		}
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (h == 0){
					SpecialEvent.push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
		}

		for (int i = 0;i < strvec.size();i++){
			delete strvec[i];
		}
		strvec.clear();
		FamilyEventStringSet.clear();
		PartyJoinStringSet.clear();
		EventTalkStringSet.clear();
		HomeTalkSpeechStringSet.clear();
	}
	//ストーリープロセス情報読み込み
	fi.open("Datas/scenario.txt");
	if (fi){
		while(fi.getline(chars, 512)){
			strvec.push_back(new string(chars));
		}
		fi.close();
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PROCESSSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PROCESSEND#") == 0) end = i;
		}
		StoryProcessStringSet.resize(end - start - 1);
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (h == 0 || h >= 3){
					StoryProcessStringSet[g].push_back(str);
				}else if (h == 1){
					EventType.push_back(atol(str.c_str()));
				}else if (h == 2){
					EventNum.push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
			StoryProcessStringSet[g].pop_back();
		}
		InputSwitch.resize(StoryProcessStringSet.size());
		for (int g = 0;g < StoryProcessStringSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = StoryProcessStringSet[g][0].find("-",i) + 1;
				j = StoryProcessStringSet[g][0].find("-",i);
				str.append(StoryProcessStringSet[g][0].substr(i, j - i));		//文字を保存
				InputSwitch[g].push_back(atol(str.c_str()));
				str = "";
			}
			InputSwitch[g].pop_back();
		}
		OutputYesSwitch.resize(StoryProcessStringSet.size());
		for (int g = 0;g < StoryProcessStringSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = StoryProcessStringSet[g][1].find("-",i) + 1;
				j = StoryProcessStringSet[g][1].find("-",i);
				str.append(StoryProcessStringSet[g][1].substr(i, j - i));		//文字を保存
				OutputYesSwitch[g].push_back(atol(str.c_str()));
				str = "";
			}
			OutputYesSwitch[g].pop_back();
		}
		OutputNoSwitch.resize(StoryProcessStringSet.size());
		for (int g = 0;g < StoryProcessStringSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = StoryProcessStringSet[g][2].find("-",i) + 1;
				j = StoryProcessStringSet[g][2].find("-",i);
				str.append(StoryProcessStringSet[g][2].substr(i, j - i));		//文字を保存
				OutputNoSwitch[g].push_back(atol(str.c_str()));
				str = "";
			}
			OutputNoSwitch[g].pop_back();
		}
		StoryProcessStringSet.clear();
		
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#EXTRAPROCESSSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#EXTRAPROCESSEND#") == 0) end = i;
		}
		StoryProcessStringSet.resize(end - start - 1);
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (h == 1 || h >= 4){
					StoryProcessStringSet[g].push_back(str);
				}else if (h == 0){
					ExtraEndNum.push_back(atol(str.c_str()));
				}else if (h == 2){
					EventType.push_back(atol(str.c_str()));
				}else if (h == 3){
					EventNum.push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
			StoryProcessStringSet[g].pop_back();
		}
		InputSwitch.resize(InputSwitch.size() + StoryProcessStringSet.size());
		for (int g = 0;g < StoryProcessStringSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = StoryProcessStringSet[g][0].find("-",i) + 1;
				j = StoryProcessStringSet[g][0].find("-",i);
				str.append(StoryProcessStringSet[g][0].substr(i, j - i));		//文字を保存
				InputSwitch[InputSwitch.size() - StoryProcessStringSet.size() + g].push_back(atol(str.c_str()));
				str = "";
			}
			InputSwitch[InputSwitch.size() - StoryProcessStringSet.size() + g].pop_back();
		}
		OutputYesSwitch.resize(OutputYesSwitch.size() + StoryProcessStringSet.size());
		for (int g = 0;g < StoryProcessStringSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = StoryProcessStringSet[g][1].find("-",i) + 1;
				j = StoryProcessStringSet[g][1].find("-",i);
				str.append(StoryProcessStringSet[g][1].substr(i, j - i));		//文字を保存
				OutputYesSwitch[OutputYesSwitch.size() - StoryProcessStringSet.size() + g].push_back(atol(str.c_str()));
				str = "";
			}
			OutputYesSwitch[OutputYesSwitch.size() - StoryProcessStringSet.size() + g].pop_back();
		}
		OutputNoSwitch.resize(OutputNoSwitch.size() + StoryProcessStringSet.size());
		for (int g = 0;g < StoryProcessStringSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = StoryProcessStringSet[g][2].find("-",i) + 1;
				j = StoryProcessStringSet[g][2].find("-",i);
				str.append(StoryProcessStringSet[g][2].substr(i, j - i));		//文字を保存
				OutputNoSwitch[OutputNoSwitch.size() - StoryProcessStringSet.size() + g].push_back(atol(str.c_str()));
				str = "";
			}
			OutputNoSwitch[OutputNoSwitch.size() - StoryProcessStringSet.size() + g].pop_back();
		}
		for (int i = 0;i < strvec.size();i++){
			delete strvec[i];
		}
		strvec.clear();
		StoryProcessStringSet.clear();
	}
	//通算セーブデータ読み込み
	passstr = "";
	sprintf(fileChar, "Datas/TotalSave.txt");
	fi.open(fileChar, ios::in | ios::binary);
	if (fi){
		char cha1[2];
		char cha2[2];
		char chan[4];
		sprintf(cha1, "");
		sprintf(cha2, "");
		strs = "";
		vector<int> TotalSwitchSaveData;		//通算スイッチセーブデータ格納
		vector<int> EndingSaveData;		//エンディングセーブデータ格納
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
			}else{
				strs.append(cha1);		//文字を保存
			}
		}
		fi.close();
		thisstr = *strvec[0];
//		thisstr.replace(0, 1, "");
		int i = 0;int j = 0;
		int h = 0;
		string strr;
		int pass1, pass2;
		char charr[512];
		str = "";
		start = 0;
		end = 1;
		string TotalSaveDataSet;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#TOTALSWITCHSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#TOTALSWITCHEND#") == 0) end = i;
		}
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			string strr;
			int i = 0;int j = 0;
			bool nameOn = false;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (h == 0){
					TotalSaveDataSet = str;
				}
				h++;
				str = "";
			}
		}
		i = 0;j = 0;
		str = "";
		strr = "";
		while (j != string::npos){
			i = TotalSaveDataSet.find("-",i) + 1;
			j = TotalSaveDataSet.find("-",i);
			str.append(TotalSaveDataSet.substr(i, j - i));		//文字を保存
			if (str.size() > 0) TotalSwitchSaveData.push_back(atol(str.c_str()));
			str = "";
		}
		i = 0;j = 0;
		h = 0;
		str = "";
		strr = "";
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#ENDINGDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#ENDINGDATAEND#") == 0) end = i;
		}
		if (start != 0 && end != 1){
			endingExperience = true;
			for (int g = 0;g < end - start - 1;g++){
				string strr;
				int i = 0;int j = 0;
				bool nameOn = false;
				int h = 0;
				while (j != string::npos){
					i = strvec[g + start + 1]->find(",",i) + 1;
					j = strvec[g + start + 1]->find(",",i);
					str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
					if (h == 0){
						EndingSaveData.push_back(atol(str.c_str()));
					}else if (h == 1){
						EndingSaveData.push_back(atol(str.c_str()));
					}
					h++;
					str = "";
				}
			}
		}else{
			endingExperience = false;
			EndingSaveData.push_back(0);
			EndingSaveData.push_back(0);
		}
		pass1 = 0;
		for (int i = 0;i < TotalSwitchSaveData.size();i++){
			pass1 += TotalSwitchSaveData[i] * 546 + 1394;
		}
		if (endingExperience){
			pass1 *= EndingSaveData[0] * 324920 + 32937492;
			pass1 += EndingSaveData[1] * 813122 + 23712103;
		}
		
		string passstr;
		sprintf(charr, "%d", pass1);
		passstr = charr;
		
		pass2 = 0;
		for (int i = 0;i < TotalSwitchSaveData.size();i++){
			pass2 += TotalSwitchSaveData[i] * 453248 + 1727232;
		}
		if (endingExperience){
			pass2 += EndingSaveData[0] * 729823 + 4237413;
			pass2 *= EndingSaveData[1] * 12937 + 7231219;
		}
	
		sprintf(charr, "%d", pass2);
		strr = charr;
		passstr.append(strr);		//文字を保存
		
		pass2 += pass1 * 12731092 + 432482932;
		sprintf(charr, "%d", pass2);
		strr = charr;
		passstr.append(strr);		//文字を保存
		
		if (passstr.compare(thisstr) == 0){
//		if (1){
			for (int i = 0;i < TotalSwitchSaveData.size();i++){
				totalSwitch.push_back(TotalSwitchSaveData[i]);
			}
			difficultyEndMax = EndingSaveData[0];
			solitaryEndMax = EndingSaveData[1];
		}else{
			char chaa[20];
			char chaaa[20];
//			sprintf(chaa, "セーブデータを読み込めません %s", (LPCTSTR)passstr.c_str());
//			sprintf(chaaa, "警告 %s", (LPCTSTR)thisstr.c_str());
			sprintf(chaa, "セーブデータを読み込めません");
			sprintf(chaaa, "警告");
			MessageBox(NULL,chaa,chaaa,MB_OK);
		}
		for (int i = 0;i < strvec.size();i++){
			delete strvec[i];
		}
		strvec.clear();
	}else{
		endingExperience = false;
		difficultyEndMax = 0;
		solitaryEndMax = 0;
		totalSwitch.push_back(0);
		TotalSave();
	}
	//果し合いキャラ情報読み込み
	fi.open("Datas/duelcharadata.txt");
	if (fi){
		vector<string> DuelSpecialDataSet;		//必殺技一覧の名前データ
		vector<string> DuelSwithDataSet;		//スイッチ一覧の名前データ
		while(fi.getline(chars, 512)){
			strvec.push_back(new string(chars));
		}
		fi.close();
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#CHARADATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#CHARADATAEND#") == 0) end = i;
		}
		DuelCharaData.resize(end - start - 1);
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			bool nameOn = false;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (!nameOn){
					DuelCharaDataName.push_back(str);
					nameOn = true;
				}else if (h == 13){
					DuelSpecialDataSet.push_back(str);
				}else if (h == 14){
					DuelSwithDataSet.push_back(str);
				}else{
					DuelCharaData[g].push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
			DuelCharaData[g].pop_back();
		}
		DuelSpecialData.resize(DuelSpecialDataSet.size());
		for (int g = 0;g < DuelSpecialDataSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = DuelSpecialDataSet[g].find("-",i) + 1;
				j = DuelSpecialDataSet[g].find("-",i);
				str.append(DuelSpecialDataSet[g].substr(i, j - i));		//文字を保存
				int h;
				if (str.size() > 0){
					h = atol(str.c_str());
					DuelSpecialData[g].push_back(h);
				}
				str = "";
			}
		}
		DuelSwitchData.resize(DuelSwithDataSet.size());
		for (int g = 0;g < DuelSwithDataSet.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = DuelSwithDataSet[g].find("-",i) + 1;
				j = DuelSwithDataSet[g].find("-",i);
				str.append(DuelSwithDataSet[g].substr(i, j - i));		//文字を保存
				int h;
				if (str.size() > 0){
					h = atol(str.c_str());
					DuelSwitchData[g].push_back(h);
				}
				str = "";
			}
		}
		for (int i = 0;i < strvec.size();i++){
			delete strvec[i];
		}
		strvec.clear();
		DuelSpecialDataSet.clear();
		DuelSwithDataSet.clear();
	}
	//果し合い直接設定キャラ情報読み込み
	fi.open("Datas/duelcharadata2.txt", ios::in | ios::binary);
	if (fi){
		vector<string> DuelSpecialDataSet2;		//必殺技一覧の名前データ
		vector<string> DuelEquipDataSet2;		//装備の名前データ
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
				strvec2.push_back(strs);
				strs = "";
			}else{
				strs.append(cha1);		//文字を保存
			}
		}
		fi.close();
		start = 0;
		end = 1;
		for (int i = 0;i < strvec2.size();i++){
			if ((LPCTSTR)strcmp(strvec2[i].c_str(), "#CHARADATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec2.size();i++){
			if ((LPCTSTR)strcmp(strvec2[i].c_str(), "#CHARADATAEND#") == 0) end = i;
		}
		DuelCharaData2.resize(end - start - 1);
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			bool nameOn = false;
			int h = 0;
			while (j != string::npos){
				i = strvec2[g + start + 1].find(",",i) + 1;
				j = strvec2[g + start + 1].find(",",i);
				str.append(strvec2[g + start + 1].substr(i, j - i));		//文字を保存
				if (!nameOn){
					DuelCharaDataName2.push_back(str);
					nameOn = true;
				}else if (h == 18){
					DuelSpecialDataSet2.push_back(str);
				}else if (h == 19){
					DuelEquipDataSet2.push_back(str);
				}else{
					DuelCharaData2[g].push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
			DuelCharaData2[g].pop_back();
		}
		DuelSpecialData2.resize(DuelSpecialDataSet2.size());
		for (int g = 0;g < DuelSpecialDataSet2.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = DuelSpecialDataSet2[g].find("-",i) + 1;
				j = DuelSpecialDataSet2[g].find("-",i);
				str.append(DuelSpecialDataSet2[g].substr(i, j - i));		//文字を保存
				int h;
				if (str.size() > 0){
					h = atol(str.c_str());
					DuelSpecialData2[g].push_back(h);
				}
				str = "";
			}
		}
		DuelEquipData2.resize(DuelEquipDataSet2.size());
		for (int g = 0;g < DuelEquipDataSet2.size();g++){
			string strr;
			int i = 0;int j = 0;
			while (j != string::npos){
				i = DuelEquipDataSet2[g].find("-",i) + 1;
				j = DuelEquipDataSet2[g].find("-",i);
				str.append(DuelEquipDataSet2[g].substr(i, j - i));		//文字を保存
				int h;
				if (str.size() > 0){
					h = atol(str.c_str());
					DuelEquipData2[g].push_back(h);
				}
				str = "";
			}
		}
		strvec2.clear();
		DuelSpecialDataSet2.clear();
		DuelEquipDataSet2.clear();
	}
	//果し合い設定データ読み込み
	duelAttackBalance = 2;
	duelGuardBalance = 2;
	duelHardnessBalance = 2;
	fallLose = true;
	passstr = "";
	sprintf(fileChar, "Datas/duelsetting.txt");
	fi.open(fileChar, ios::in | ios::binary);
	if (fi){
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
			}else{
				strs.append(cha1);		//文字を保存
			}
		}
		fi.close();
		int i = 0;int j = 0;
		int h = 0;
		string strr;
		str = "";
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#SETTINGDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#SETTINGDATAEND#") == 0) end = i;
		}
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			string strr;
			int i = 0;int j = 0;
			bool nameOn = false;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (str.size() > 0){
					if (h == 0){
						duelDifficulty = atol(str.c_str());
					}else if (h == 1){
						duelSpeakSpeed = atol(str.c_str());
					}else if (h == 2){
						duelAccelType = atol(str.c_str());
					}else if (h == 3){
						duelInfluence = atol(str.c_str());
					}else if (h == 4){
						duelWeaponMaxNum = atol(str.c_str());
					}else if (h == 5){
						duelSecondFollower = atol(str.c_str());
					}else if (h == 6){
						duelPartyHit = atol(str.c_str());
					}else if (h == 7){
						duelSameChara = atol(str.c_str());
					}else if (h == 8){
						duelAttackBalance = atol(str.c_str());
					}else if (h == 9){
						duelGuardBalance = atol(str.c_str());
					}else if (h == 10){
						duelHardnessBalance = atol(str.c_str());
					}else if (h == 11){
						fallLose = atol(str.c_str());
					}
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
	//果し合いハンデデータ読み込み
	for (int i = 0;i < 64;i++){
		duelHandicap.push_back(false);
	}
	passstr = "";
	sprintf(fileChar, "Datas/duelhandi.txt");
	fi.open(fileChar, ios::in | ios::binary);
	if (fi){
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
			}else{
				strs.append(cha1);		//文字を保存
			}
		}
		fi.close();
		int i = 0;int j = 0;
		int h = 0;
		string strr;
		str = "";
		start = 0;
		end = 1;
		string TotalSaveDataSet;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#HANDIDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#HANDIDATAEND#") == 0) end = i;
		}
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			string strr;
			int i = 0;int j = 0;
			bool nameOn = false;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (str.size() > 0) duelHandicap[h] = atol(str.c_str());
				h++;
				str = "";
			}
		}
		for (int i = 0;i < strvec.size();i++){
			delete strvec[i];
		}
		strvec.clear();
	}
	//カラー情報読み込み
	fi.open("Datas/colordata.txt");
	if (fi){
		while(fi.getline(chars, 512)){
			strvec.push_back(new string(chars));
		}
		fi.close();
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#CLOTHESCOLORDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#CLOTHESCOLORDATAEND#") == 0) end = i;
		}
		ClothesColor.resize(end - start - 1);
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (str.size() > 0){
					ClothesColor[g].push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
		}
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#SKINCOLORDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#SKINCOLORDATAEND#") == 0) end = i;
		}
		SkinColor.resize(end - start - 1);
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (str.size() > 0){
					SkinColor[g].push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
		}
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#LINECOLORDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#LINECOLORDATAEND#") == 0) end = i;
		}
		LineColor.resize(end - start - 1);
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (str.size() > 0){
					LineColor[g].push_back(atol(str.c_str()));
				}
				h++;
				str = "";
			}
		}
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#EYECOLORDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#EYECOLORDATAEND#") == 0) end = i;
		}
		EyeColor.resize(end - start - 1);
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			int h = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				if (str.size() > 0){
					EyeColor[g].push_back(atol(str.c_str()));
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
	PaletteFile();
	//キー入力情報読み込み
	fi.open("Datas/config.txt");
	if (fi){
		while(fi.getline(chars, 512)){
			strvec.push_back(new string(chars));
		}
		fi.close();
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#JOYSTICKPLACESTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#JOYSTICKPLACEEND#") == 0) end = i;
		}
		str = "";
		int i = 0;int j = 0;
		while (j != string::npos){
			i = strvec[start + 1]->find(",",i) + 1;
			j = strvec[start + 1]->find(",",i);
			str.append(strvec[start + 1]->substr(i, j - i));		//文字を保存
			JoystickPlace.push_back(atol(str.c_str()));
			str = "";
		}
		JoystickPlace.pop_back();
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#KEYPLACESTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#KEYPLACEEND#") == 0) end = i;
		}
		KeyPlace.resize(end - start - 1);
		str = "";
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			while (j != string::npos){
				i = strvec[g + start + 1]->find(",",i) + 1;
				j = strvec[g + start + 1]->find(",",i);
				str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
				KeyPlace[g].push_back(atol(str.c_str()));
				str = "";
			}
			KeyPlace[g].pop_back();
		}
		for (int i = 0;i < strvec.size();i++){
			delete strvec[i];
		}
		strvec.clear();
		for (int i = 0;i < JoystickPlace.size();i++){
			if (JoystickPlace[i] >= JoystickCount){
				JoystickPlace[i] = -1;
				if (i == 0 || i == 4){
					KeyPlace[i][0] = 200;
					KeyPlace[i][1] = 208;
					KeyPlace[i][2] = 203;
					KeyPlace[i][3] = 205;
					KeyPlace[i][4] = 123;
					KeyPlace[i][5] = 57;
					KeyPlace[i][6] = 54;
					KeyPlace[i][7] = 28;
					KeyPlace[i][8] = 125;
				}else if (i == 1 || i == 5){
					KeyPlace[i][0] = 17;
					KeyPlace[i][1] = 44;
					KeyPlace[i][2] = 30;
					KeyPlace[i][3] = 31;
					KeyPlace[i][4] = 45;
					KeyPlace[i][5] = 32;
					KeyPlace[i][6] = 46;
					KeyPlace[i][7] = 33;
					KeyPlace[i][8] = 19;
				}else if (i == 2 || i == 6){
					KeyPlace[i][0] = 21;
					KeyPlace[i][1] = 48;
					KeyPlace[i][2] = 34;
					KeyPlace[i][3] = 35;
					KeyPlace[i][4] = 49;
					KeyPlace[i][5] = 36;
					KeyPlace[i][6] = 50;
					KeyPlace[i][7] = 37;
					KeyPlace[i][8] = 23;
				}else if (i == 3 || i == 7){
					KeyPlace[i][0] = 72;
					KeyPlace[i][1] = 80;
					KeyPlace[i][2] = 75;
					KeyPlace[i][3] = 77;
					KeyPlace[i][4] = 79;
					KeyPlace[i][5] = 82;
					KeyPlace[i][6] = 83;
					KeyPlace[i][7] = 156;
					KeyPlace[i][8] = 78;
				}
			}
		}
	}else{
		for (int i = 0;i < JoystickCount;i++){
			JoystickPlace.push_back(i);
		}
		while (JoystickPlace.size() < 8){
			JoystickPlace.push_back(-1);
		}
		KeyPlace.resize(8);
		for (int i = 0;i < KeyPlace.size();i++){
			if (JoystickPlace[i] >= 0){
				KeyPlace[i].push_back(-1);
				KeyPlace[i].push_back(-2);
				KeyPlace[i].push_back(-3);
				KeyPlace[i].push_back(-4);
				KeyPlace[i].push_back(0);
				KeyPlace[i].push_back(1);
				KeyPlace[i].push_back(2);
				KeyPlace[i].push_back(3);
				KeyPlace[i].push_back(4);
			}else if (i == 0 || i == 4){
				KeyPlace[i].push_back(200);
				KeyPlace[i].push_back(208);
				KeyPlace[i].push_back(203);
				KeyPlace[i].push_back(205);
				KeyPlace[i].push_back(123);
				KeyPlace[i].push_back(57);
				KeyPlace[i].push_back(54);
				KeyPlace[i].push_back(28);
				KeyPlace[i].push_back(125);
			}else if (i == 1 || i == 5){
				KeyPlace[i].push_back(17);
				KeyPlace[i].push_back(44);
				KeyPlace[i].push_back(30);
				KeyPlace[i].push_back(31);
				KeyPlace[i].push_back(45);
				KeyPlace[i].push_back(32);
				KeyPlace[i].push_back(46);
				KeyPlace[i].push_back(33);
				KeyPlace[i].push_back(19);
			}else if (i == 2 || i == 6){
				KeyPlace[i].push_back(21);
				KeyPlace[i].push_back(48);
				KeyPlace[i].push_back(34);
				KeyPlace[i].push_back(35);
				KeyPlace[i].push_back(49);
				KeyPlace[i].push_back(36);
				KeyPlace[i].push_back(50);
				KeyPlace[i].push_back(37);
				KeyPlace[i].push_back(23);
			}else if (i == 3 || i == 7){
				KeyPlace[i].push_back(72);
				KeyPlace[i].push_back(80);
				KeyPlace[i].push_back(75);
				KeyPlace[i].push_back(77);
				KeyPlace[i].push_back(79);
				KeyPlace[i].push_back(82);
				KeyPlace[i].push_back(83);
				KeyPlace[i].push_back(156);
				KeyPlace[i].push_back(78);
			}
		}
		strs = "#JOYSTICKPLACESTART#\n";
		string strr;
		char keycha[10];
		for (int i = 0;i < JoystickPlace.size();i++){
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(keycha, "%d", JoystickPlace[i]);
			strr = keycha;
			strs.append(strr);		//文字を保存
		}
		strr = ",\n#JOYSTICKPLACEEND#\n\n/Up/Down/Left/Right/Select/Start/Kick/Punch\n\n#KEYPLACESTART#\n";
		strs.append(strr);		//文字を保存
		for (int i = 0;i < KeyPlace.size();i++){
			for (int j = 0;j < KeyPlace[i].size();j++){
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(keycha, "%d", KeyPlace[i][j]);
				strr = keycha;
				strs.append(strr);		//文字を保存
			}
			strr = ",\n";
			strs.append(strr);		//文字を保存
		}
		strr = "#KEYPLACEEND#";
		strs.append(strr);		//文字を保存

		fo.open("Datas/config.txt");
		fo.write(strs.c_str(), strs.size());
		fo.close();
		strs.clear();
	}


	//ゲーム状態
	playerNum = 1;
	COMNum = 0;
	playerNumOn = false;
	COMNumOn = false;
	charaSelectOn = false;
	partyHitOn = false;
	Menu = -1;
	menuX = 0;
	menuScreenX = 0;
	backX = 0.0;
	//水流
	accelType = 2;
	accelCount = 0;
	influence = 1;
	//難易度
	difficulty = 3;
	//ステージ
	countryNum = 0;
	areaNum = 0;
	//台詞速度
	speakSpeed = 2;
	enemyAppear = 4;
	secondFollower = 1;
	partyHit = false;
	enemyHit = false;
	enemyStatusOn = false;
	
	bk = NULL;
	tempEquipStatus = NULL;

	topographyZ = 0.0;
	
	nextCountry = 0;
	nextArea = 0;
	nextPoint = 0;
	nextCharaNum = 0;
	shopType = 0;
	shopList = 0;

	TechteiCount = 0;
	latterAreaChangePoint = 0;
	cursorPoint = 0;
	cursorLevel = false;
	cursorCount = 0;
	showChara = 0;
	flashCount = 0;
	mineCount = 0;
	pageNumX = 0;
	pageNumY = 0;
	menuCursorX = 0;
	menuCursorY = 0;
	mapcharaCount = 0;
	playerOn = false;
	
	bossOn = false;
	SpeechEnd = 0;
	advertisementOn = false;
	loseStart = false;
	loseCount = 0;
	bossWinOn = false;
	indicationX = 0;
	indicationPage = 0;
	subcharaMove = 0;
	subcharaCount = 0;
	tradeFlow = 0;
	guidanceOn = true;
	tradeTurn = 0;
	speechFinishOn = false;
	thisChara = NULL;
	charaInitOn = false;
	saveCursor = 0;
	saveOn = false;
	areachangeInitOn = false;
	namePoint = 0;
	nowCharaNum = 0;
	nextChara = 0;
	nowCharaX = 0;
	nowCharaState = 0;
	nowCharaCount = 0;
	scenarioNum = 0;
	eventSpeechNum = 0;
	eventTime = 0;
	eventEscape = false;
	gambleOn = false;
	sankichileaveOn = false;
	endingOn = false;
	endingCount = 0;
	telopCount = 0;
	trueEndingOn = false;
	tempDifEndMax = 0;
	tempSolEndMax = 0;
	consistentDifficulty = 6;
	solitaryOn = true;
	statusLimit = false;
	wonderfulCount = 0;
	xPushCount = 0;
	yPushCount = 0;
	duelNum = 0;
	duelRndOn = false;
	duelStage = 0;
	duelOn = false;
	duelWait = 0;
	duelStageOn = false;
	attackBalance = 2;
	guardBalance = 2;
	hardnessBalance = 2;
	specialLearning = true;
	girlChaNum = 0;
	tempEquipStatus = NULL;
	ShopClothesColor.resize(3);
	ShopSkinColor.resize(3);
	ShopLineColor.resize(3);
	ShopEyeColor.resize(3);
	duelType = 0;
	duelFrequency = 0;
	duelFamily = 0;
	duelNowFrequency = 0;
	duelFrame = 0;
	duelSecond = 0;
	duelMinute = 0;
	duelTotalFrame = 0;
	duelTotalSecond = 0;
	duelTotalMinute = 0;
	battleBossMaxNum = 0;
	battleStageNum = 0;
	battleHallOn = false;
	battleTipsterNum = 4;
	battleNowTipster = 0;
	battleOkotoOn = false;
	battleOn = false;
	battleDrawOn = false;
	nowwallsearch = false;
	essential = false;
	
	etc = new Etc();
	
	for (int i = 0;i < 10;i++){
		for (int j = 0;j < 4;j++){
			defaultDeck.push_back(i + 1);
		}
	}

	for (int i = 0;i < 8;i++) inpc.push_back(new Inputconvert());
	
	//領域表示の初期化
	for (int i = 0;i < 12;i++) aria[i] = false;
	
	for (int i = 0;i < 255;i++) bgms[i] = NULL;
	
	//主役キャラの初期化
	leadingCharaNum.push_back(0);
	leadingCharaNum.push_back(2);
	leadingCharaNum.push_back(4);
	leadingCharaNum.push_back(5);
	
	testt = false;


//画像読み込み

	//サーフェスでGDI
	if (DRAW_MODE == 0){
		hr = main_Surface->GetDC(&hdcDirectX);
		if (FAILED(hr)){
			char chaa[20];
			char chaaa[20];
			sprintf(chaa, "デバイスの取得に失敗");
			sprintf(chaaa, "警告");
			MessageBox(NULL,chaa,chaaa,MB_OK);
		}
	//オフスクリーン画像作成
	}else{
	}
	if (BUFFERMEMORY){
		bmpInfo.bmiHeader.biWidth = 640;
		bmpInfo.bmiHeader.biHeight = 480;
		hSurfacebmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	}else{
		hSurfacebmp = CreateCompatibleBitmap(hdc, 640, 480);
	}
//		hSurfacebmp = CreateCompatibleBitmap(hdc, s_desc.Width, s_desc.Height);
	GetObject(hSurfacebmp, sizeof(BITMAP), &surfacebmp);
	hdcSurface = CreateCompatibleDC(NULL);
	SelectObject(hdcSurface, hSurfacebmp);
	
	surfaceMAG = surfaceHEIGHT * 2 / surfacebmp.bmHeight;
	
	//テキスト設定
	SetTextColor(hdcSurface, RGB(255, 255, 255));
	SetBkMode(hdcSurface, TRANSPARENT);
	lfFont.lfHeight = 15;
	lfFont.lfWidth = 0;
	lfFont.lfEscapement = 0;
	lfFont.lfOrientation = 0;
	lfFont.lfWeight = FW_REGULAR;
	lfFont.lfItalic = FALSE;
	lfFont.lfUnderline = FALSE;
	lfFont.lfStrikeOut = FALSE; 
	lfFont.lfCharSet = SHIFTJIS_CHARSET;
	lfFont.lfOutPrecision = OUT_DEFAULT_PRECIS;
	lfFont.lfClipPrecision = CLIP_DEFAULT_PRECIS;
	lfFont.lfQuality = DEFAULT_QUALITY;
	lfFont.lfPitchAndFamily = 0;
	lfFont.lfFaceName[0] = '\0';
	hFont = CreateFontIndirect(&lfFont);
	SelectObject(hdcSurface, hFont);
	DeleteObject(hFont);
	
	transOK = 0;
	bmpInfo2 = (BITMAPINFO*) new BYTE [offsetof(BITMAPINFO, bmiColors) + sizeof (RGBQUAD) * 256];
	bmpInfo2->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bmpInfo2->bmiHeader.biPlanes = 1;
	bmpInfo2->bmiHeader.biCompression = BI_RGB;
	bmpInfo2->bmiHeader.biBitCount = 8;
	bmpInfo2->bmiHeader.biClrUsed = 0;
	for (int i = 0;i < Palette.size();i++){
		bmpInfo2->bmiColors[i].rgbRed = Palette[i][0];
		bmpInfo2->bmiColors[i].rgbGreen = Palette[i][1];
		bmpInfo2->bmiColors[i].rgbBlue = Palette[i][2];
	}
	for (int i = Palette.size();i < 256;i++){
		bmpInfo2->bmiColors[i].rgbRed = 255;
		bmpInfo2->bmiColors[i].rgbGreen = 255;
		bmpInfo2->bmiColors[i].rgbBlue = 255;
	}
	transmitPalette = 253;
	clothesPalette = 252;
	skinPalette = 251;
	linePalette = 250;
	eyePalette = 249;
	teamPalette = 248;
	bmpInfo2->bmiColors[248].rgbRed = 250;
	bmpInfo2->bmiColors[248].rgbGreen = 0;
	bmpInfo2->bmiColors[248].rgbBlue = 250;
	bmpInfo2->bmiColors[249].rgbRed = 250;
	bmpInfo2->bmiColors[249].rgbGreen = 250;
	bmpInfo2->bmiColors[249].rgbBlue = 250;
	bmpInfo2->bmiColors[250].rgbRed = 4;
	bmpInfo2->bmiColors[250].rgbGreen = 4;
	bmpInfo2->bmiColors[250].rgbBlue = 4;
	bmpInfo2->bmiColors[251].rgbRed = 250;
	bmpInfo2->bmiColors[251].rgbGreen = 120;
	bmpInfo2->bmiColors[251].rgbBlue = 100;
	bmpInfo2->bmiColors[252].rgbRed = 200;
	bmpInfo2->bmiColors[252].rgbGreen = 200;
	bmpInfo2->bmiColors[252].rgbBlue = 200;
	bmpInfo2->bmiColors[253].rgbRed = 0;
	bmpInfo2->bmiColors[253].rgbGreen = 200;
	bmpInfo2->bmiColors[253].rgbBlue = 200;
	bmpInfo2->bmiColors[254].rgbRed = 0;
	bmpInfo2->bmiColors[254].rgbGreen = 0;
	bmpInfo2->bmiColors[254].rgbBlue = 0;
	bmpInfo2->bmiColors[255].rgbRed = 255;
	bmpInfo2->bmiColors[255].rgbGreen = 255;
	bmpInfo2->bmiColors[255].rgbBlue = 255;
	//顔画像読み込み							
	hFacebmp = (HBITMAP)LoadImage(
		NULL, "Graphics/face.bmp", IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hFacebmp, sizeof(BITMAP), &facebmp);
	hdcFace = CreateCompatibleDC(NULL);
	SelectObject(hdcFace, hFacebmp);
	//回転画像作成
	bmpInfo2->bmiHeader.biWidth = facebmp.bmHeight;
	bmpInfo2->bmiHeader.biHeight = facebmp.bmWidth;
	hFaceLeftturn1bmp = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hFaceLeftturn1bmp, sizeof(BITMAP), &faceleftturn1bmp);
	hdcFaceLeftturn1 = CreateCompatibleDC(NULL);
	SelectObject(hdcFaceLeftturn1, hFaceLeftturn1bmp);
	POINT point[3] = {{0, faceleftturn1bmp.bmHeight}, {0, 0}, {faceleftturn1bmp.bmWidth, faceleftturn1bmp.bmHeight}};
	PlgBlt(
		hdcFaceLeftturn1, point, hdcFace, 0, 0,
		facebmp.bmWidth, facebmp.bmHeight, NULL, 0, 0
	);
	ZeroMemory(point, sizeof(point));
	bmpInfo2->bmiHeader.biWidth = facebmp.bmWidth;
	bmpInfo2->bmiHeader.biHeight = facebmp.bmHeight;
	hFaceLeftturn2bmp = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hFaceLeftturn2bmp, sizeof(BITMAP), &faceleftturn2bmp);
	hdcFaceLeftturn2 = CreateCompatibleDC(NULL);
	SelectObject(hdcFaceLeftturn2, hFaceLeftturn2bmp);
	point[0].x = faceleftturn2bmp.bmWidth - 1;	point[0].y = faceleftturn2bmp.bmHeight - 1;
	point[1].x =  - 1;							point[1].y = faceleftturn2bmp.bmHeight - 1;
	point[2].x = faceleftturn2bmp.bmWidth - 1;	point[2].y =  - 1;
	PlgBlt(
		hdcFaceLeftturn2, point, hdcFace, 0, 0,
		facebmp.bmWidth, facebmp.bmHeight, NULL, 0, 0
	);
	ZeroMemory(point, sizeof(point));
	bmpInfo2->bmiHeader.biWidth = facebmp.bmHeight;
	bmpInfo2->bmiHeader.biHeight = facebmp.bmWidth;
	hFaceLeftturn3bmp = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hFaceLeftturn3bmp, sizeof(BITMAP), &faceleftturn3bmp);
	hdcFaceLeftturn3 = CreateCompatibleDC(NULL);
	SelectObject(hdcFaceLeftturn3, hFaceLeftturn3bmp);
	point[0].x = faceleftturn3bmp.bmWidth;	point[0].y = 0;
	point[1].x = faceleftturn3bmp.bmWidth;	point[1].y = faceleftturn3bmp.bmHeight;
	point[2].x = 0;							point[2].y = 0;
	PlgBlt(
		hdcFaceLeftturn3, point, hdcFace, 0, 0,
		facebmp.bmWidth, facebmp.bmHeight, NULL, 0, 0
	);
	ZeroMemory(point, sizeof(point));
	//雑魚顔画像読み込み							
	hFollowerFacebmp = (HBITMAP)LoadImage(
		NULL, "Graphics/followerface.bmp", IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hFollowerFacebmp, sizeof(BITMAP), &followerfacebmp);
	hdcFollowerFace = CreateCompatibleDC(NULL);
	SelectObject(hdcFollowerFace, hFollowerFacebmp);
	//回転画像作成
	bmpInfo2->bmiHeader.biWidth = followerfacebmp.bmHeight;
	bmpInfo2->bmiHeader.biHeight = followerfacebmp.bmWidth;
	hFollowerFaceLeftturn1bmp = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hFollowerFaceLeftturn1bmp, sizeof(BITMAP), &followerfaceleftturn1bmp);
	hdcFollowerFaceLeftturn1 = CreateCompatibleDC(NULL);
	SelectObject(hdcFollowerFaceLeftturn1, hFollowerFaceLeftturn1bmp);
	point[0].x = 0;									point[0].y = followerfaceleftturn1bmp.bmHeight;
	point[1].x = 0;									point[1].y = 0;
	point[2].x = followerfaceleftturn1bmp.bmWidth;	point[2].y = followerfaceleftturn1bmp.bmHeight;
	PlgBlt(
		hdcFollowerFaceLeftturn1, point, hdcFollowerFace, 0, 0,
		followerfacebmp.bmWidth, followerfacebmp.bmHeight, NULL, 0, 0
	);
	ZeroMemory(point, sizeof(point));
	bmpInfo2->bmiHeader.biWidth = followerfacebmp.bmWidth;
	bmpInfo2->bmiHeader.biHeight = followerfacebmp.bmHeight;
	hFollowerFaceLeftturn2bmp = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hFollowerFaceLeftturn2bmp, sizeof(BITMAP), &followerfaceleftturn2bmp);
	hdcFollowerFaceLeftturn2 = CreateCompatibleDC(NULL);
	SelectObject(hdcFollowerFaceLeftturn2, hFollowerFaceLeftturn2bmp);
	point[0].x = followerfaceleftturn2bmp.bmWidth - 1;	point[0].y = followerfaceleftturn2bmp.bmHeight - 1;
	point[1].x =  - 1;							point[1].y = followerfaceleftturn2bmp.bmHeight - 1;
	point[2].x = followerfaceleftturn2bmp.bmWidth - 1;	point[2].y =  - 1;
	PlgBlt(
		hdcFollowerFaceLeftturn2, point, hdcFollowerFace, 0, 0,
		followerfacebmp.bmWidth, followerfacebmp.bmHeight, NULL, 0, 0
	);
	ZeroMemory(point, sizeof(point));
	bmpInfo2->bmiHeader.biWidth = followerfacebmp.bmHeight;
	bmpInfo2->bmiHeader.biHeight = followerfacebmp.bmWidth;
	hFollowerFaceLeftturn3bmp = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hFollowerFaceLeftturn3bmp, sizeof(BITMAP), &followerfaceleftturn3bmp);
	hdcFollowerFaceLeftturn3 = CreateCompatibleDC(NULL);
	SelectObject(hdcFollowerFaceLeftturn3, hFollowerFaceLeftturn3bmp);
	point[0].x = followerfaceleftturn3bmp.bmWidth;	point[0].y = 0;
	point[1].x = followerfaceleftturn3bmp.bmWidth;	point[1].y = followerfaceleftturn3bmp.bmHeight;
	point[2].x = 0;							point[2].y = 0;
	PlgBlt(
		hdcFollowerFaceLeftturn3, point, hdcFollowerFace, 0, 0,
		followerfacebmp.bmWidth, followerfacebmp.bmHeight, NULL, 0, 0
	);
	ZeroMemory(point, sizeof(point));
	//女子顔画像読み込み							
	hGirlFacebmp = (HBITMAP)LoadImage(
		NULL, "Graphics/girlface.bmp", IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hGirlFacebmp, sizeof(BITMAP), &girlfacebmp);
	hdcGirlFace = CreateCompatibleDC(NULL);
	SelectObject(hdcGirlFace, hGirlFacebmp);
	//一般女子顔画像読み込み							
	hGeneralGirlFacebmp = (HBITMAP)LoadImage(
		NULL, "Graphics/generalgirlface.bmp", IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hGeneralGirlFacebmp, sizeof(BITMAP), &generalgirlfacebmp);
	hdcGeneralGirlFace = CreateCompatibleDC(NULL);
	SelectObject(hdcGeneralGirlFace, hGeneralGirlFacebmp);
	//体画像読み込み							
	hDefaultbmp = (HBITMAP)LoadImage(
		NULL, "Graphics/charaaction.bmp", IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
	hdcDefault = CreateCompatibleDC(NULL);
	SelectObject(hdcDefault, hDefaultbmp);
	//拡大画像作成
//	hBodybmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 4, defaultbmp.bmHeight * 2);
	bmpInfo2->bmiHeader.biWidth = defaultbmp.bmWidth * 4;
	bmpInfo2->bmiHeader.biHeight = defaultbmp.bmHeight * 2;
	hBodybmp = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hBodybmp, sizeof(BITMAP), &bodybmp);
	hdcBody = CreateCompatibleDC(NULL);
	SelectObject(hdcBody, hBodybmp);
	StretchBlt(
		hdcBody, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2,
		hdcDefault, 0, 0, defaultbmp.bmWidth, defaultbmp.bmHeight,
		SRCCOPY
	);
	StretchBlt(
		hdcBody, defaultbmp.bmWidth * 2, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2,
		hdcBody, defaultbmp.bmWidth * 2 - 1, 0, -defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2,
		SRCCOPY
	);
	DeleteDC(hdcDefault);
	DeleteObject(hDefaultbmp);
	//体力気力バー画像読み込み							
	hConsumbmp = (HBITMAP)LoadImage(
		NULL, "Graphics/system.bmp", IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hConsumbmp, sizeof(BITMAP), &consumbmp);
	hdcConsum = CreateCompatibleDC(NULL);
	SelectObject(hdcConsum, hConsumbmp);
	//武器画像読み込み							
	hWeaponbmp = (HBITMAP)LoadImage(
		NULL, "Graphics/weapon.bmp", IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hWeaponbmp, sizeof(BITMAP), &weaponbmp);
	hdcWeapon = CreateCompatibleDC(NULL);
	SelectObject(hdcWeapon, hWeaponbmp);
	//マップ画像読み込み							
	hDefaultbmp = (HBITMAP)LoadImage(
		NULL, "Graphics/map.bmp", IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
	hdcDefault = CreateCompatibleDC(NULL);
	SelectObject(hdcDefault, hDefaultbmp);
	//拡大画像作成
	hMapbmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
//	bmpInfo2->bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//	bmpInfo2->bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//	hMapbmp = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hMapbmp, sizeof(BITMAP), &mapbmp);
	hdcMap = CreateCompatibleDC(NULL);
	SelectObject(hdcMap, hMapbmp);
	StretchBlt(
		hdcMap, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2,
		hdcDefault, 0, 0, defaultbmp.bmWidth, defaultbmp.bmHeight,
		SRCCOPY
	);
	DeleteDC(hdcDefault);
	DeleteObject(hDefaultbmp);

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(100, 200, 127));
	SelectObject(hdcMap, hbrush);
	SelectObject(hdcMap, GetStockObject(NULL_PEN));
//	Rectangle(hdcMap, 0, 0, 641, 281);
	
	//てくのす亭画像読み込み							
	hDefaultbmp = (HBITMAP)LoadImage(
		NULL, "Graphics/technostei.bmp", IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
	hdcDefault = CreateCompatibleDC(NULL);
	SelectObject(hdcDefault, hDefaultbmp);
	//拡大画像作成
//	hTechTeibmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
	bmpInfo2->bmiHeader.biWidth = defaultbmp.bmWidth * 2;
	bmpInfo2->bmiHeader.biHeight = defaultbmp.bmHeight * 2;
	hTechTeibmp = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hTechTeibmp, sizeof(BITMAP), &techteibmp);
	hdcTechTei = CreateCompatibleDC(NULL);
	SelectObject(hdcTechTei, hTechTeibmp);
	StretchBlt(
		hdcTechTei, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2,
		hdcDefault, 0, 0, defaultbmp.bmWidth, defaultbmp.bmHeight,
		SRCCOPY
	);
	bmpInfo3 = (BITMAPINFO*) new BYTE [offsetof(BITMAPINFO, bmiColors) + sizeof (RGBQUAD) * 256];
	bmpInfo3->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bmpInfo3->bmiHeader.biPlanes = 1;
	bmpInfo3->bmiHeader.biCompression = BI_RGB;
	bmpInfo3->bmiHeader.biBitCount = 1;
	bmpInfo3->bmiHeader.biClrUsed = 0;
	bmpInfo3->bmiColors[0].rgbRed = 0;
	bmpInfo3->bmiColors[0].rgbGreen = 0;
	bmpInfo3->bmiColors[0].rgbBlue = 0;
	bmpInfo3->bmiColors[1].rgbRed = 255;
	bmpInfo3->bmiColors[1].rgbGreen = 255;
	bmpInfo3->bmiColors[1].rgbBlue = 255;
	if (!transOK){
	//マスク画像作成
		hMonobmp = CreateBitmap(defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, 1, 1, NULL);
		hdcMono = CreateCompatibleDC(NULL);
		SelectObject(hdcMono, hMonobmp);
		bkcolor = SetBkColor(hdcTechTei, RGB(0, 200, 200));
		BitBlt(hdcMono, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcTechTei, 0, 0, SRCCOPY);
		SetBkColor(hdcTechTei, bkcolor);
//		hTechTeiMaskbmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
		bmpInfo3->bmiHeader.biWidth = defaultbmp.bmWidth * 2;
		bmpInfo3->bmiHeader.biHeight = defaultbmp.bmHeight * 2;
		hTechTeiMaskbmp = CreateDIBSection(hdc, bmpInfo3, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
		hdcTechTeiMask = CreateCompatibleDC(NULL);
		SelectObject(hdcTechTeiMask, hTechTeiMaskbmp);
		BitBlt(hdcTechTeiMask, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcMono, 0, 0, NOTSRCCOPY);
		GetDIBColorTable(hdcTechTei, 0, 256, rgb);
		rgb[transmitPalette].rgbRed = 255;
		rgb[transmitPalette].rgbGreen = 255;
		rgb[transmitPalette].rgbBlue = 255;
		SetDIBColorTable(hdcTechTei, 0, 256, rgb);
//		BitBlt(hdcTechTei, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcTechTeiMask, 0, 0, MERGEPAINT);
		DeleteDC(hdcMono);
		DeleteObject(hMonobmp);
	}
	DeleteDC(hdcDefault);
	DeleteObject(hDefaultbmp);

	//室内画像読み込み							
	hDefaultbmp = (HBITMAP)LoadImage(
		NULL, "Graphics/indoor.bmp", IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
	hdcDefault = CreateCompatibleDC(NULL);
	SelectObject(hdcDefault, hDefaultbmp);
	//拡大画像作成
	hIndoorbmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
//	bmpInfo2->bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//	bmpInfo2->bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//	hIndoorbmp = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hIndoorbmp, sizeof(BITMAP), &indoorbmp);
	hdcIndoor = CreateCompatibleDC(NULL);
	SelectObject(hdcIndoor, hIndoorbmp);
	StretchBlt(
		hdcIndoor, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2,
		hdcDefault, 0, 0, defaultbmp.bmWidth, defaultbmp.bmHeight,
		SRCCOPY
	);
	DeleteDC(hdcDefault);
	DeleteObject(hDefaultbmp);

	//サブキャラ画像読み込み							
	hDefaultbmp = (HBITMAP)LoadImage(
		NULL, "Graphics/subcharacter.bmp", IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
	hdcDefault = CreateCompatibleDC(NULL);
	SelectObject(hdcDefault, hDefaultbmp);
	//拡大画像作成
//	hSubcharabmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
	bmpInfo2->bmiHeader.biWidth = defaultbmp.bmWidth * 2;
	bmpInfo2->bmiHeader.biHeight = defaultbmp.bmHeight * 2;
	hSubcharabmp = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hSubcharabmp, sizeof(BITMAP), &subcharabmp);
	hdcSubchara = CreateCompatibleDC(NULL);
	SelectObject(hdcSubchara, hSubcharabmp);
	StretchBlt(
		hdcSubchara, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2,
		hdcDefault, 0, 0, defaultbmp.bmWidth, defaultbmp.bmHeight,
		SRCCOPY
	);
	if (!transOK){
		//マスク画像作成
		hMonobmp = CreateBitmap(defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, 1, 1, NULL);
		hdcMono = CreateCompatibleDC(NULL);
		SelectObject(hdcMono, hMonobmp);
		bkcolor = SetBkColor(hdcSubchara, RGB(0, 200, 200));
		BitBlt(hdcMono, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcSubchara, 0, 0, SRCCOPY);
		SetBkColor(hdcSubchara, bkcolor);
//		hSubcharaMaskbmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
		bmpInfo3->bmiHeader.biWidth = defaultbmp.bmWidth * 2;
		bmpInfo3->bmiHeader.biHeight = defaultbmp.bmHeight * 2;
		hSubcharaMaskbmp = CreateDIBSection(hdc, bmpInfo3, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
		hdcSubcharaMask = CreateCompatibleDC(NULL);
		SelectObject(hdcSubcharaMask, hSubcharaMaskbmp);
		BitBlt(hdcSubcharaMask, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcMono, 0, 0, NOTSRCCOPY);
		GetDIBColorTable(hdcSubchara, 0, 256, rgb);
		rgb[transmitPalette].rgbRed = 255;
		rgb[transmitPalette].rgbGreen = 255;
		rgb[transmitPalette].rgbBlue = 255;
		SetDIBColorTable(hdcSubchara, 0, 256, rgb);
//		BitBlt(hdcSubchara, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcSubcharaMask, 0, 0, MERGEPAINT);
		DeleteDC(hdcMono);
		DeleteObject(hMonobmp);
	}
	DeleteDC(hdcDefault);
	DeleteObject(hDefaultbmp);

	//名前入力画像読み込み							
	hDefaultbmp = (HBITMAP)LoadImage(
		NULL, "Graphics/naming.bmp", IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
	hdcDefault = CreateCompatibleDC(NULL);
	SelectObject(hdcDefault, hDefaultbmp);
	//拡大画像作成
//	hNamingbmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
	bmpInfo2->bmiHeader.biWidth = defaultbmp.bmWidth * 2;
	bmpInfo2->bmiHeader.biHeight = defaultbmp.bmHeight * 2;
	hNamingbmp = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hNamingbmp, sizeof(BITMAP), &namingbmp);
	hdcNaming = CreateCompatibleDC(NULL);
	SelectObject(hdcNaming, hNamingbmp);
	StretchBlt(
		hdcNaming, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2,
		hdcDefault, 0, 0, defaultbmp.bmWidth, defaultbmp.bmHeight,
		SRCCOPY
	);
	DeleteDC(hdcDefault);
	DeleteObject(hDefaultbmp);

	//タイトル画像読み込み							
	hDefaultbmp = (HBITMAP)LoadImage(
		NULL, "Graphics/title.bmp", IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
	hdcDefault = CreateCompatibleDC(NULL);
	SelectObject(hdcDefault, hDefaultbmp);
	//拡大画像作成
//	hTitlebmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
	bmpInfo2->bmiHeader.biWidth = defaultbmp.bmWidth * 2;
	bmpInfo2->bmiHeader.biHeight = defaultbmp.bmHeight * 2;
	hTitlebmp = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hTitlebmp, sizeof(BITMAP), &titlebmp);
	hdcTitle = CreateCompatibleDC(NULL);
	SelectObject(hdcTitle, hTitlebmp);
	StretchBlt(
		hdcTitle, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2,
		hdcDefault, 0, 0, defaultbmp.bmWidth, defaultbmp.bmHeight,
		SRCCOPY
	);
	DeleteDC(hdcDefault);
	DeleteObject(hDefaultbmp);

	//タイトルスペシャル画像読み込み							
	hDefaultbmp = (HBITMAP)LoadImage(
		NULL, "Graphics/specialspecial.bmp", IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
	hdcDefault = CreateCompatibleDC(NULL);
	SelectObject(hdcDefault, hDefaultbmp);
	//拡大画像作成
//	hTitleSpecialbmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
	bmpInfo2->bmiHeader.biWidth = defaultbmp.bmWidth * 2;
	bmpInfo2->bmiHeader.biHeight = defaultbmp.bmHeight * 2;
	hTitleSpecialbmp = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hTitleSpecialbmp, sizeof(BITMAP), &titlespecialbmp);
	hdcTitleSpecial = CreateCompatibleDC(NULL);
	SelectObject(hdcTitleSpecial, hTitleSpecialbmp);
	StretchBlt(
		hdcTitleSpecial, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2,
		hdcDefault, 0, 0, defaultbmp.bmWidth, defaultbmp.bmHeight,
		SRCCOPY
	);
	if (!transOK){
		//マスク画像作成
		hMonobmp = CreateBitmap(defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, 1, 1, NULL);
		hdcMono = CreateCompatibleDC(NULL);
		SelectObject(hdcMono, hMonobmp);
		bkcolor = SetBkColor(hdcTitleSpecial, RGB(0, 200, 200));
		BitBlt(hdcMono, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcTitleSpecial, 0, 0, SRCCOPY);
		SetBkColor(hdcTitleSpecial, bkcolor);
//		hTitleSpecialMaskbmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
		bmpInfo3->bmiHeader.biWidth = defaultbmp.bmWidth * 2;
		bmpInfo3->bmiHeader.biHeight = defaultbmp.bmHeight * 2;
		hTitleSpecialMaskbmp = CreateDIBSection(hdc, bmpInfo3, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
		hdcTitleSpecialMask = CreateCompatibleDC(NULL);
		SelectObject(hdcTitleSpecialMask, hTitleSpecialMaskbmp);
		BitBlt(hdcTitleSpecialMask, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcMono, 0, 0, NOTSRCCOPY);
		GetDIBColorTable(hdcTitleSpecial, 0, 256, rgb);
		rgb[transmitPalette].rgbRed = 255;
		rgb[transmitPalette].rgbGreen = 255;
		rgb[transmitPalette].rgbBlue = 255;
		SetDIBColorTable(hdcTitleSpecial, 0, 256, rgb);
//		BitBlt(hdcTitleSpecial, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcTitleSpecialMask, 0, 0, MERGEPAINT);
		DeleteDC(hdcMono);
		DeleteObject(hMonobmp);
	}
	DeleteDC(hdcDefault);
	DeleteObject(hDefaultbmp);

	//タイトルスペシャル作業画像作成							
	bmpInfo.bmiHeader.biWidth = titlespecialbmp.bmWidth;
	bmpInfo.bmiHeader.biHeight = titlespecialbmp.bmHeight;
	hTitleSpecialWorkbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
//	hTitleSpecialWorkbmp = CreateCompatibleBitmap(hdc, titlespecialbmp.bmWidth, titlespecialbmp.bmHeight);
	hdcTitleSpecialWork = CreateCompatibleDC(NULL);
	SelectObject(hdcTitleSpecialWork, hTitleSpecialWorkbmp);

	if (!transOK){
		//マスク画像作成
		hMonobmp = CreateBitmap(bodybmp.bmWidth, bodybmp.bmHeight, 1, 1, NULL);
		hdcMono = CreateCompatibleDC(NULL);
		SelectObject(hdcMono, hMonobmp);
		bkcolor = SetBkColor(hdcBody, RGB(0, 200, 200));
		BitBlt(hdcMono, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcBody, 0, 0, SRCCOPY);
		SetBkColor(hdcBody, bkcolor);
//		hBodyMaskbmp = CreateCompatibleBitmap(hdc, bodybmp.bmWidth, bodybmp.bmHeight);
		bmpInfo3->bmiHeader.biWidth = bodybmp.bmWidth;
		bmpInfo3->bmiHeader.biHeight = bodybmp.bmHeight;
		hBodyMaskbmp = CreateDIBSection(hdc, bmpInfo3, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
		hdcBodyMask = CreateCompatibleDC(NULL);
		SelectObject(hdcBodyMask, hBodyMaskbmp);
		BitBlt(hdcBodyMask, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcMono, 0, 0, NOTSRCCOPY);
		GetDIBColorTable(hdcBody, 0, 256, rgb);
		rgb[transmitPalette].rgbRed = 255;
		rgb[transmitPalette].rgbGreen = 255;
		rgb[transmitPalette].rgbBlue = 255;
		SetDIBColorTable(hdcBody, 0, 256, rgb);
		DeleteDC(hdcMono);
		DeleteObject(hMonobmp);
	}
	
	fcBoss = new FaceGraphic(hdcSurface, hdcFace, facebmp);
	//マスク画像作成
	hMonobmp = CreateBitmap(fcBoss->facebmp.bmWidth, fcBoss->facebmp.bmHeight, 1, 1, NULL);
	hdcMono = CreateCompatibleDC(NULL);
	SelectObject(hdcMono, hMonobmp);
	bkcolor = SetBkColor(fcBoss->hdcColoredFace, RGB(0, 200, 200));
	BitBlt(hdcMono, 0, 0, fcBoss->facebmp.bmWidth, fcBoss->facebmp.bmHeight, fcBoss->hdcColoredFace, 0, 0, SRCCOPY);
	SetBkColor(fcBoss->hdcColoredFace, bkcolor);
//	hFaceMaskbmp = CreateCompatibleBitmap(hdc, fcBoss->facebmp.bmWidth, fcBoss->facebmp.bmHeight);
	bmpInfo3->bmiHeader.biWidth = fcBoss->facebmp.bmWidth;
	bmpInfo3->bmiHeader.biHeight = fcBoss->facebmp.bmHeight;
	hFaceMaskbmp = CreateDIBSection(hdc, bmpInfo3, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	hdcFaceMask = CreateCompatibleDC(NULL);
	SelectObject(hdcFaceMask, hFaceMaskbmp);
	BitBlt(hdcFaceMask, 0, 0, fcBoss->facebmp.bmWidth, fcBoss->facebmp.bmHeight, hdcMono, 0, 0, NOTSRCCOPY);
	GetDIBColorTable(fcBoss->hdcColoredFace, 0, 256, rgb);
	rgb[transmitPalette].rgbRed = 255;
	rgb[transmitPalette].rgbGreen = 255;
	rgb[transmitPalette].rgbBlue = 255;
	SetDIBColorTable(fcBoss->hdcColoredFace, 0, 256, rgb);
//	BitBlt(fcBoss->hdcColoredFace, 0, 0, fcBoss->facebmp.bmWidth, fcBoss->facebmp.bmHeight, hdcFaceMask, 0, 0, MERGEPAINT);
	DeleteDC(hdcMono);
	DeleteObject(hMonobmp);

	fclt1Boss = new FaceGraphic(hdcSurface, hdcFaceLeftturn1, faceleftturn1bmp);
	//マスク画像作成
	hMonobmp = CreateBitmap(fclt1Boss->facebmp.bmWidth, fclt1Boss->facebmp.bmHeight, 1, 1, NULL);
	hdcMono = CreateCompatibleDC(NULL);
	SelectObject(hdcMono, hMonobmp);
	bkcolor = SetBkColor(fclt1Boss->hdcColoredFace, RGB(0, 200, 200));
	BitBlt(hdcMono, 0, 0, fclt1Boss->facebmp.bmWidth, fclt1Boss->facebmp.bmHeight, fclt1Boss->hdcColoredFace, 0, 0, SRCCOPY);
	SetBkColor(fclt1Boss->hdcColoredFace, bkcolor);
//	hFaceLeftturn1bmpMask = CreateCompatibleBitmap(hdc, fclt1Boss->facebmp.bmWidth, fclt1Boss->facebmp.bmHeight);
	bmpInfo3->bmiHeader.biWidth = fclt1Boss->facebmp.bmWidth;
	bmpInfo3->bmiHeader.biHeight = fclt1Boss->facebmp.bmHeight;
	hFaceLeftturn1bmpMask = CreateDIBSection(hdc, bmpInfo3, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	hdcFaceLeftturn1Mask = CreateCompatibleDC(NULL);
	SelectObject(hdcFaceLeftturn1Mask, hFaceLeftturn1bmpMask);
	BitBlt(hdcFaceLeftturn1Mask, 0, 0, fclt1Boss->facebmp.bmWidth, fclt1Boss->facebmp.bmHeight, hdcMono, 0, 0, NOTSRCCOPY);
	GetDIBColorTable(fclt1Boss->hdcColoredFace, 0, 256, rgb);
	rgb[transmitPalette].rgbRed = 255;
	rgb[transmitPalette].rgbGreen = 255;
	rgb[transmitPalette].rgbBlue = 255;
	SetDIBColorTable(fclt1Boss->hdcColoredFace, 0, 256, rgb);
//	BitBlt(fclt1Boss->hdcColoredFace, 0, 0, fclt1Boss->facebmp.bmWidth, fclt1Boss->facebmp.bmHeight, hdcFaceLeftturn1Mask, 0, 0, MERGEPAINT);
	DeleteDC(hdcMono);
	DeleteObject(hMonobmp);

	fclt2Boss = new FaceGraphic(hdcSurface, hdcFaceLeftturn2, faceleftturn2bmp);
	//マスク画像作成
	hMonobmp = CreateBitmap(fclt2Boss->facebmp.bmWidth, fclt2Boss->facebmp.bmHeight, 1, 1, NULL);
	hdcMono = CreateCompatibleDC(NULL);
	SelectObject(hdcMono, hMonobmp);
	bkcolor = SetBkColor(fclt2Boss->hdcColoredFace, RGB(0, 200, 200));
	BitBlt(hdcMono, 0, 0, fclt2Boss->facebmp.bmWidth, fclt2Boss->facebmp.bmHeight, fclt2Boss->hdcColoredFace, 0, 0, SRCCOPY);
	SetBkColor(fclt2Boss->hdcColoredFace, bkcolor);
//	hFaceLeftturn2bmpMask = CreateCompatibleBitmap(hdc, fclt2Boss->facebmp.bmWidth, fclt2Boss->facebmp.bmHeight);
	bmpInfo3->bmiHeader.biWidth = fclt2Boss->facebmp.bmWidth;
	bmpInfo3->bmiHeader.biHeight = fclt2Boss->facebmp.bmHeight;
	hFaceLeftturn2bmpMask = CreateDIBSection(hdc, bmpInfo3, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	hdcFaceLeftturn2Mask = CreateCompatibleDC(NULL);
	SelectObject(hdcFaceLeftturn2Mask, hFaceLeftturn2bmpMask);
	BitBlt(hdcFaceLeftturn2Mask, 0, 0, fclt2Boss->facebmp.bmWidth, fclt2Boss->facebmp.bmHeight, hdcMono, 0, 0, NOTSRCCOPY);
	GetDIBColorTable(fclt2Boss->hdcColoredFace, 0, 256, rgb);
	rgb[transmitPalette].rgbRed = 255;
	rgb[transmitPalette].rgbGreen = 255;
	rgb[transmitPalette].rgbBlue = 255;
	SetDIBColorTable(fclt2Boss->hdcColoredFace, 0, 256, rgb);
//	BitBlt(fclt2Boss->hdcColoredFace, 0, 0, fclt2Boss->facebmp.bmWidth, fclt2Boss->facebmp.bmHeight, hdcFaceLeftturn2Mask, 0, 0, MERGEPAINT);
	DeleteDC(hdcMono);
	DeleteObject(hMonobmp);

	fclt3Boss = new FaceGraphic(hdcSurface, hdcFaceLeftturn3, faceleftturn3bmp);
	//マスク画像作成
	hMonobmp = CreateBitmap(fclt3Boss->facebmp.bmWidth, fclt3Boss->facebmp.bmHeight, 1, 1, NULL);
	hdcMono = CreateCompatibleDC(NULL);
	SelectObject(hdcMono, hMonobmp);
	bkcolor = SetBkColor(fclt3Boss->hdcColoredFace, RGB(0, 200, 200));
	BitBlt(hdcMono, 0, 0, fclt3Boss->facebmp.bmWidth, fclt3Boss->facebmp.bmHeight, fclt3Boss->hdcColoredFace, 0, 0, SRCCOPY);
	SetBkColor(fclt3Boss->hdcColoredFace, bkcolor);
//	hFaceLeftturn3bmpMask = CreateCompatibleBitmap(hdc, fclt3Boss->facebmp.bmWidth, fclt3Boss->facebmp.bmHeight);
	bmpInfo3->bmiHeader.biWidth = fclt3Boss->facebmp.bmWidth;
	bmpInfo3->bmiHeader.biHeight = fclt3Boss->facebmp.bmHeight;
	hFaceLeftturn3bmpMask = CreateDIBSection(hdc, bmpInfo3, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	hdcFaceLeftturn3Mask = CreateCompatibleDC(NULL);
	SelectObject(hdcFaceLeftturn3Mask, hFaceLeftturn3bmpMask);
	BitBlt(hdcFaceLeftturn3Mask, 0, 0, fclt3Boss->facebmp.bmWidth, fclt3Boss->facebmp.bmHeight, hdcMono, 0, 0, NOTSRCCOPY);
	GetDIBColorTable(fclt3Boss->hdcColoredFace, 0, 256, rgb);
	rgb[transmitPalette].rgbRed = 255;
	rgb[transmitPalette].rgbGreen = 255;
	rgb[transmitPalette].rgbBlue = 255;
	SetDIBColorTable(fclt3Boss->hdcColoredFace, 0, 256, rgb);
//	BitBlt(fclt3Boss->hdcColoredFace, 0, 0, fclt3Boss->facebmp.bmWidth, fclt3Boss->facebmp.bmHeight, hdcFaceLeftturn3Mask, 0, 0, MERGEPAINT);
	DeleteDC(hdcMono);
	DeleteObject(hMonobmp);

	fcFollower = new FaceGraphic(hdcSurface, hdcFollowerFace, followerfacebmp);
	hMonobmp = CreateBitmap(fcFollower->facebmp.bmWidth, fcFollower->facebmp.bmHeight, 1, 1, NULL);
	hdcMono = CreateCompatibleDC(NULL);
	SelectObject(hdcMono, hMonobmp);
	bkcolor = SetBkColor(fcFollower->hdcColoredFace, RGB(0, 200, 200));
	BitBlt(hdcMono, 0, 0, fcFollower->facebmp.bmWidth, fcFollower->facebmp.bmHeight, fcFollower->hdcColoredFace, 0, 0, SRCCOPY);
	SetBkColor(fcFollower->hdcColoredFace, bkcolor);
//	hFollowerFaceMaskbmp = CreateCompatibleBitmap(hdc, fcFollower->facebmp.bmWidth, fcFollower->facebmp.bmHeight);
	bmpInfo3->bmiHeader.biWidth = fcFollower->facebmp.bmWidth;
	bmpInfo3->bmiHeader.biHeight = fcFollower->facebmp.bmHeight;
	hFollowerFaceMaskbmp = CreateDIBSection(hdc, bmpInfo3, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	hdcFollowerFaceMask = CreateCompatibleDC(NULL);
	SelectObject(hdcFollowerFaceMask, hFollowerFaceMaskbmp);
	BitBlt(hdcFollowerFaceMask, 0, 0, fcFollower->facebmp.bmWidth, fcFollower->facebmp.bmHeight, hdcMono, 0, 0, NOTSRCCOPY);
	GetDIBColorTable(fcFollower->hdcColoredFace, 0, 256, rgb);
	rgb[transmitPalette].rgbRed = 255;
	rgb[transmitPalette].rgbGreen = 255;
	rgb[transmitPalette].rgbBlue = 255;
	SetDIBColorTable(fcFollower->hdcColoredFace, 0, 256, rgb);
//	BitBlt(fcFollower->hdcColoredFace, 0, 0, fcFollower->facebmp.bmWidth, fcFollower->facebmp.bmHeight, hdcFollowerFaceMask, 0, 0, MERGEPAINT);
	DeleteDC(hdcMono);
	DeleteObject(hMonobmp);

	fclt1Follower = new FaceGraphic(hdcSurface, hdcFollowerFaceLeftturn1, followerfaceleftturn1bmp);
	hMonobmp = CreateBitmap(fclt1Follower->facebmp.bmWidth, fclt1Follower->facebmp.bmHeight, 1, 1, NULL);
	hdcMono = CreateCompatibleDC(NULL);
	SelectObject(hdcMono, hMonobmp);
	bkcolor = SetBkColor(fclt1Follower->hdcColoredFace, RGB(0, 200, 200));
	BitBlt(hdcMono, 0, 0, fclt1Follower->facebmp.bmWidth, fclt1Follower->facebmp.bmHeight, fclt1Follower->hdcColoredFace, 0, 0, SRCCOPY);
	SetBkColor(fclt1Follower->hdcColoredFace, bkcolor);
//	hFollowerFaceLeftturn1bmpMask = CreateCompatibleBitmap(hdc, fclt1Follower->facebmp.bmWidth, fclt1Follower->facebmp.bmHeight);
	bmpInfo3->bmiHeader.biWidth = fclt1Follower->facebmp.bmWidth;
	bmpInfo3->bmiHeader.biHeight = fclt1Follower->facebmp.bmHeight;
	hFollowerFaceLeftturn1bmpMask = CreateDIBSection(hdc, bmpInfo3, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	hdcFollowerFaceLeftturn1Mask = CreateCompatibleDC(NULL);
	SelectObject(hdcFollowerFaceLeftturn1Mask, hFollowerFaceLeftturn1bmpMask);
	BitBlt(hdcFollowerFaceLeftturn1Mask, 0, 0, fclt1Follower->facebmp.bmWidth, fclt1Follower->facebmp.bmHeight, hdcMono, 0, 0, NOTSRCCOPY);
	GetDIBColorTable(fclt1Follower->hdcColoredFace, 0, 256, rgb);
	rgb[transmitPalette].rgbRed = 255;
	rgb[transmitPalette].rgbGreen = 255;
	rgb[transmitPalette].rgbBlue = 255;
	SetDIBColorTable(fclt1Follower->hdcColoredFace, 0, 256, rgb);
//	BitBlt(fclt1Follower->hdcColoredFace, 0, 0, fclt1Follower->facebmp.bmWidth, fclt1Follower->facebmp.bmHeight, hdcFollowerFaceLeftturn1Mask, 0, 0, MERGEPAINT);
	DeleteDC(hdcMono);
	DeleteObject(hMonobmp);

	fclt2Follower = new FaceGraphic(hdcSurface, hdcFollowerFaceLeftturn2, followerfaceleftturn2bmp);
	hMonobmp = CreateBitmap(fclt2Follower->facebmp.bmWidth, fclt2Follower->facebmp.bmHeight, 1, 1, NULL);
	hdcMono = CreateCompatibleDC(NULL);
	SelectObject(hdcMono, hMonobmp);
	bkcolor = SetBkColor(fclt2Follower->hdcColoredFace, RGB(0, 200, 200));
	BitBlt(hdcMono, 0, 0, fclt2Follower->facebmp.bmWidth, fclt2Follower->facebmp.bmHeight, fclt2Follower->hdcColoredFace, 0, 0, SRCCOPY);
	SetBkColor(fclt2Follower->hdcColoredFace, bkcolor);
//	hFollowerFaceLeftturn2bmpMask = CreateCompatibleBitmap(hdc, fclt2Follower->facebmp.bmWidth, fclt2Follower->facebmp.bmHeight);
	bmpInfo3->bmiHeader.biWidth = fclt2Follower->facebmp.bmWidth;
	bmpInfo3->bmiHeader.biHeight = fclt2Follower->facebmp.bmHeight;
	hFollowerFaceLeftturn2bmpMask = CreateDIBSection(hdc, bmpInfo3, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	hdcFollowerFaceLeftturn2Mask = CreateCompatibleDC(NULL);
	SelectObject(hdcFollowerFaceLeftturn2Mask, hFollowerFaceLeftturn2bmpMask);
	BitBlt(hdcFollowerFaceLeftturn2Mask, 0, 0, fclt2Follower->facebmp.bmWidth, fclt2Follower->facebmp.bmHeight, hdcMono, 0, 0, NOTSRCCOPY);
	GetDIBColorTable(fclt2Follower->hdcColoredFace, 0, 256, rgb);
	rgb[transmitPalette].rgbRed = 255;
	rgb[transmitPalette].rgbGreen = 255;
	rgb[transmitPalette].rgbBlue = 255;
	SetDIBColorTable(fclt2Follower->hdcColoredFace, 0, 256, rgb);
//	BitBlt(fclt2Follower->hdcColoredFace, 0, 0, fclt2Follower->facebmp.bmWidth, fclt2Follower->facebmp.bmHeight, hdcFollowerFaceLeftturn2Mask, 0, 0, MERGEPAINT);
	DeleteDC(hdcMono);
	DeleteObject(hMonobmp);

	fclt3Follower = new FaceGraphic(hdcSurface, hdcFollowerFaceLeftturn3, followerfaceleftturn3bmp);
	hMonobmp = CreateBitmap(fclt3Follower->facebmp.bmWidth, fclt3Follower->facebmp.bmHeight, 1, 1, NULL);
	hdcMono = CreateCompatibleDC(NULL);
	SelectObject(hdcMono, hMonobmp);
	bkcolor = SetBkColor(fclt3Follower->hdcColoredFace, RGB(0, 200, 200));
	BitBlt(hdcMono, 0, 0, fclt3Follower->facebmp.bmWidth, fclt3Follower->facebmp.bmHeight, fclt3Follower->hdcColoredFace, 0, 0, SRCCOPY);
	SetBkColor(fclt3Follower->hdcColoredFace, bkcolor);
//	hFollowerFaceLeftturn3bmpMask = CreateCompatibleBitmap(hdc, fclt3Follower->facebmp.bmWidth, fclt3Follower->facebmp.bmHeight);
	bmpInfo3->bmiHeader.biWidth = fclt3Follower->facebmp.bmWidth;
	bmpInfo3->bmiHeader.biHeight = fclt3Follower->facebmp.bmHeight;
	hFollowerFaceLeftturn3bmpMask = CreateDIBSection(hdc, bmpInfo3, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	hdcFollowerFaceLeftturn3Mask = CreateCompatibleDC(NULL);
	SelectObject(hdcFollowerFaceLeftturn3Mask, hFollowerFaceLeftturn3bmpMask);
	BitBlt(hdcFollowerFaceLeftturn3Mask, 0, 0, fclt3Follower->facebmp.bmWidth, fclt3Follower->facebmp.bmHeight, hdcMono, 0, 0, NOTSRCCOPY);
	GetDIBColorTable(fclt3Follower->hdcColoredFace, 0, 256, rgb);
	rgb[transmitPalette].rgbRed = 255;
	rgb[transmitPalette].rgbGreen = 255;
	rgb[transmitPalette].rgbBlue = 255;
	SetDIBColorTable(fclt3Follower->hdcColoredFace, 0, 256, rgb);
//	BitBlt(fclt3Follower->hdcColoredFace, 0, 0, fclt3Follower->facebmp.bmWidth, fclt3Follower->facebmp.bmHeight, hdcFollowerFaceLeftturn3Mask, 0, 0, MERGEPAINT);
	DeleteDC(hdcMono);
	DeleteObject(hMonobmp);

	fcGirl = new FaceGraphic(hdcSurface, hdcGirlFace, girlfacebmp);
	hMonobmp = CreateBitmap(fcGirl->facebmp.bmWidth, fcGirl->facebmp.bmHeight, 1, 1, NULL);
	hdcMono = CreateCompatibleDC(NULL);
	SelectObject(hdcMono, hMonobmp);
	bkcolor = SetBkColor(fcGirl->hdcColoredFace, RGB(0, 200, 200));
	BitBlt(hdcMono, 0, 0, fcGirl->facebmp.bmWidth, fcGirl->facebmp.bmHeight, fcGirl->hdcColoredFace, 0, 0, SRCCOPY);
	SetBkColor(fcGirl->hdcColoredFace, bkcolor);
//	hGirlFacebmpMask = CreateCompatibleBitmap(hdc, fcGirl->facebmp.bmWidth, fcGirl->facebmp.bmHeight);
	bmpInfo3->bmiHeader.biWidth = fcGirl->facebmp.bmWidth;
	bmpInfo3->bmiHeader.biHeight = fcGirl->facebmp.bmHeight;
	hGirlFacebmpMask = CreateDIBSection(hdc, bmpInfo3, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	hdcGirlFaceMask = CreateCompatibleDC(NULL);
	SelectObject(hdcGirlFaceMask, hGirlFacebmpMask);
	BitBlt(hdcGirlFaceMask, 0, 0, fcGirl->facebmp.bmWidth, fcGirl->facebmp.bmHeight, hdcMono, 0, 0, NOTSRCCOPY);
	GetDIBColorTable(fcGirl->hdcColoredFace, 0, 256, rgb);
	rgb[transmitPalette].rgbRed = 255;
	rgb[transmitPalette].rgbGreen = 255;
	rgb[transmitPalette].rgbBlue = 255;
	SetDIBColorTable(fcGirl->hdcColoredFace, 0, 256, rgb);
//	BitBlt(fcGirl->hdcColoredFace, 0, 0, fcGirl->facebmp.bmWidth, fcGirl->facebmp.bmHeight, hdcGirlFaceMask, 0, 0, MERGEPAINT);
	DeleteDC(hdcMono);
	DeleteObject(hMonobmp);

	fcGeneralGirl = new FaceGraphic(hdcSurface, hdcGeneralGirlFace, generalgirlfacebmp);
	hMonobmp = CreateBitmap(fcGeneralGirl->facebmp.bmWidth, fcGeneralGirl->facebmp.bmHeight, 1, 1, NULL);
	hdcMono = CreateCompatibleDC(NULL);
	SelectObject(hdcMono, hMonobmp);
	bkcolor = SetBkColor(fcGeneralGirl->hdcColoredFace, RGB(0, 200, 200));
	BitBlt(hdcMono, 0, 0, fcGeneralGirl->facebmp.bmWidth, fcGeneralGirl->facebmp.bmHeight, fcGeneralGirl->hdcColoredFace, 0, 0, SRCCOPY);
	SetBkColor(fcGeneralGirl->hdcColoredFace, bkcolor);
//	hGeneralGirlFacebmpMask = CreateCompatibleBitmap(hdc, fcGeneralGirl->facebmp.bmWidth, fcGeneralGirl->facebmp.bmHeight);
	bmpInfo3->bmiHeader.biWidth = fcGeneralGirl->facebmp.bmWidth;
	bmpInfo3->bmiHeader.biHeight = fcGeneralGirl->facebmp.bmHeight;
	hGeneralGirlFacebmpMask = CreateDIBSection(hdc, bmpInfo3, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	hdcGeneralGirlFaceMask = CreateCompatibleDC(NULL);
	SelectObject(hdcGeneralGirlFaceMask, hGeneralGirlFacebmpMask);
	BitBlt(hdcGeneralGirlFaceMask, 0, 0, fcGeneralGirl->facebmp.bmWidth, fcGeneralGirl->facebmp.bmHeight, hdcMono, 0, 0, NOTSRCCOPY);
	GetDIBColorTable(fcGeneralGirl->hdcColoredFace, 0, 256, rgb);
	rgb[transmitPalette].rgbRed = 255;
	rgb[transmitPalette].rgbGreen = 255;
	rgb[transmitPalette].rgbBlue = 255;
	SetDIBColorTable(fcGeneralGirl->hdcColoredFace, 0, 256, rgb);
//	BitBlt(fcGeneralGirl->hdcColoredFace, 0, 0, fcGeneralGirl->facebmp.bmWidth, fcGeneralGirl->facebmp.bmHeight, hdcGeneralGirlFaceMask, 0, 0, MERGEPAINT);
	DeleteDC(hdcMono);
	DeleteObject(hMonobmp);

	cs.push_back(new ConsumptionGraphic(hdcSurface, RGB(255, 255, 255), RGB(188, 188, 188), hdcConsum, consumbmp));		//体力気力バー
	cs.push_back(new ConsumptionGraphic(hdcSurface, RGB(255, 255, 255), RGB( 63, 191, 255), hdcConsum, consumbmp));		//体力気力バー
	cs.push_back(new ConsumptionGraphic(hdcSurface, RGB(255, 255, 255), RGB(159, 255, 243), hdcConsum, consumbmp));		//体力気力バー
	cs.push_back(new ConsumptionGraphic(hdcSurface, RGB(255, 255, 255), RGB(255, 219, 171), hdcConsum, consumbmp));		//体力気力バー
	cs.push_back(new ConsumptionGraphic(hdcSurface, RGB(255, 255, 255), RGB(117, 117, 117), hdcConsum, consumbmp));		//体力気力バー
	cs.push_back(new ConsumptionGraphic(hdcSurface, RGB(255, 191, 179), RGB(  0, 151,   0), hdcConsum, consumbmp));		//体力気力バー
	cs.push_back(new ConsumptionGraphic(hdcSurface, RGB( 63, 191, 255), RGB(  0, 115, 239), hdcConsum, consumbmp));		//体力気力バー
	cs.push_back(new ConsumptionGraphic(hdcSurface, RGB(171, 231, 255), RGB( 63, 191, 255), hdcConsum, consumbmp));		//体力気力バー
	cs.push_back(new ConsumptionGraphic(hdcSurface, RGB(188, 188, 188), RGB(117, 117, 117), hdcConsum, consumbmp));		//体力気力バー
	cs.push_back(new ConsumptionGraphic(hdcSurface, RGB(227, 255, 163), RGB(  0, 151,   0), hdcConsum, consumbmp));		//体力気力バー
	cs.push_back(new ConsumptionGraphic(hdcSurface, RGB(255, 231, 163), RGB(255, 155,  59), hdcConsum, consumbmp));		//体力気力バー
	we = new WeaponGraphic(hdcSurface, hdcWeapon, weaponbmp);
	if (!transOK){
		//マスク画像作成
		hMonobmp = CreateBitmap(we->weaponbmp.bmWidth * 4, we->weaponbmp.bmHeight * 8, 1, 1, NULL);
		hdcMono = CreateCompatibleDC(NULL);
		SelectObject(hdcMono, hMonobmp);
		bkcolor = SetBkColor(we->hdcCompleteWeapon, RGB(0, 200, 200));
		BitBlt(hdcMono, 0, 0, we->weaponbmp.bmWidth * 4, we->weaponbmp.bmHeight * 8, we->hdcCompleteWeapon, 0, 0, SRCCOPY);
		SetBkColor(we->hdcCompleteWeapon, bkcolor);
//		hWeaponMaskbmp = CreateCompatibleBitmap(hdc, we->weaponbmp.bmWidth * 4, we->weaponbmp.bmHeight * 8);
		bmpInfo3->bmiHeader.biWidth = we->weaponbmp.bmWidth * 4;
		bmpInfo3->bmiHeader.biHeight = we->weaponbmp.bmHeight * 8;
		hWeaponMaskbmp = CreateDIBSection(hdc, bmpInfo3, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
		hdcWeaponMask = CreateCompatibleDC(NULL);
		SelectObject(hdcWeaponMask, hWeaponMaskbmp);
		BitBlt(hdcWeaponMask, 0, 0, we->weaponbmp.bmWidth * 4, we->weaponbmp.bmHeight * 8, hdcMono, 0, 0, NOTSRCCOPY);
		GetDIBColorTable(we->hdcCompleteWeapon, 0, 256, rgb);
		rgb[transmitPalette].rgbRed = 255;
		rgb[transmitPalette].rgbGreen = 255;
		rgb[transmitPalette].rgbBlue = 255;
		SetDIBColorTable(we->hdcCompleteWeapon, 0, 256, rgb);
//		BitBlt(we->hdcCompleteWeapon, 0, 0, we->weaponbmp.bmWidth * 4, we->weaponbmp.bmHeight * 8, hdcWeaponMask, 0, 0, MERGEPAINT);
		DeleteDC(hdcMono);
		DeleteObject(hMonobmp);
	}
	//文字列バー画像読み込み							
	hDefaultbmp = (HBITMAP)LoadImage(
		NULL, "Graphics/string.bmp", IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
	hdcDefault = CreateCompatibleDC(NULL);
	SelectObject(hdcDefault, hDefaultbmp);
	//拡大画像作成
//	hSubcharabmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
	bmpInfo2->bmiHeader.biWidth = defaultbmp.bmWidth * 2;
	bmpInfo2->bmiHeader.biHeight = defaultbmp.bmHeight * 2;
	hStringbmp = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hStringbmp, sizeof(BITMAP), &stringbmp);
	hdcString = CreateCompatibleDC(NULL);
	SelectObject(hdcString, hStringbmp);
	StretchBlt(
		hdcString, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2,
		hdcDefault, 0, 0, defaultbmp.bmWidth, defaultbmp.bmHeight,
		SRCCOPY
	);
	DeleteDC(hdcDefault);
	DeleteObject(hDefaultbmp);
//	st.push_back(new StringGraphic(hdcSurface, RGB(255, 255, 255), hdcString, stringbmp));
//	st.push_back(new StringGraphic(hdcSurface, RGB(117, 117, 117), hdcString, stringbmp));
//	st.push_back(new StringGraphic(hdcSurface, RGB(255, 191, 179), hdcString, stringbmp));
//	st.push_back(new StringGraphic(hdcSurface, RGB( 63, 191, 255), hdcString, stringbmp));
//	st.push_back(new StringGraphic(hdcSurface, RGB(171, 231, 255), hdcString, stringbmp));
//	st.push_back(new StringGraphic(hdcSurface, RGB(188, 188, 188), hdcString, stringbmp));
//	st.push_back(new StringGraphic(hdcSurface, RGB(227, 255, 163), hdcString, stringbmp));
	//マスク画像作成
	hMonobmp = CreateBitmap(stringbmp.bmWidth, stringbmp.bmHeight, 1, 1, NULL);
	hdcMono = CreateCompatibleDC(NULL);
	SelectObject(hdcMono, hMonobmp);
	bkcolor = SetBkColor(hdcString, RGB(0, 200, 200));
	BitBlt(hdcMono, 0, 0, stringbmp.bmWidth, stringbmp.bmHeight, hdcString, 0, 0, SRCCOPY);
	SetBkColor(hdcString, bkcolor);
//	hStringMaskbmp = CreateCompatibleBitmap(hdc, stringbmp.bmWidth, stringbmp.bmHeight);
	bmpInfo3->bmiHeader.biWidth = stringbmp.bmWidth;
	bmpInfo3->bmiHeader.biHeight = stringbmp.bmHeight;
	hStringMaskbmp = CreateDIBSection(hdc, bmpInfo3, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	hdcStringMask = CreateCompatibleDC(NULL);
	SelectObject(hdcStringMask, hStringMaskbmp);
	BitBlt(hdcStringMask, 0, 0, stringbmp.bmWidth, stringbmp.bmHeight, hdcMono, 0, 0, NOTSRCCOPY);
	GetDIBColorTable(hdcString, 0, 256, rgb);
	rgb[transmitPalette].rgbRed = 255;
	rgb[transmitPalette].rgbGreen = 255;
	rgb[transmitPalette].rgbBlue = 255;
	SetDIBColorTable(hdcString, 0, 256, rgb);
	DeleteDC(hdcMono);
	DeleteObject(hMonobmp);
	
	dm = new DamageGraphic(hdcSurface);		//ダメージグラフィック

	//ステータス計算
	cas = new CalculateStatus();

	//文字画像
	stcha.push_back(new StringChara(255, 255, 255, hdcString, hdcStringMask, stringbmp));
	stcha.push_back(new StringChara(117, 117, 117, hdcString, hdcStringMask, stringbmp));
	stcha.push_back(new StringChara(255, 191, 179, hdcString, hdcStringMask, stringbmp));
	stcha.push_back(new StringChara(227, 255, 163, hdcString, hdcStringMask, stringbmp));
	ststcha.push_back(stcha[0]);
	ststcha.push_back(stcha[0]);
	ststcha.push_back(stcha[0]);
	ststcha.push_back(stcha[0]);
	ststcha.push_back(stcha[0]);
	ststcha.push_back(new StringChara(255, 191, 179, hdcString, hdcStringMask, stringbmp));
	ststcha.push_back(new StringChara( 63, 191, 255, hdcString, hdcStringMask, stringbmp));
	ststcha.push_back(new StringChara(171, 231, 255, hdcString, hdcStringMask, stringbmp));
	ststcha.push_back(new StringChara(188, 188, 188, hdcString, hdcStringMask, stringbmp));
	ststcha.push_back(new StringChara(227, 255, 163, hdcString, hdcStringMask, stringbmp));
	//台詞データ
	spc.push_back(new Speech("Speech/technostei.txt"));
	spc.push_back(new Speech("Speech/serifu.txt"));
	spc.push_back(new Speech("Speech/eventserifu.txt"));
	spc.push_back(new Speech("Speech/shopserifu.txt"));
	techteiSound.resize(spc[0]->speechString.size());
	speechSound.resize(spc[1]->speechString.size());
	eventSound.resize(spc[2]->speechString.size());
	for (int i = 0;i < 2;i++){
		char spcChar[100];
		WCHAR spcWChar[100];
		memset(spcChar, 0, sizeof spcChar);
		memset(spcWChar, 0, sizeof spcWChar);
		sprintf(spcChar, "Sounds/techtei%d.wav", i);
//		MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
		if (i < techteiSound.size()) techteiSound[i] = new EffectSound((LPSTR)spcChar, false);
	}
	for (int i = 0;i < 36;i++){
		char spcChar[100];
		WCHAR spcWChar[100];
		memset(spcChar, 0, sizeof spcChar);
		memset(spcWChar, 0, sizeof spcWChar);
		sprintf(spcChar, "Sounds/serifu%d.wav", i);
//		MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
		if (i < speechSound.size()) speechSound[i] = new EffectSound((LPSTR)spcChar, false);
	}
	spchas.resize(2);
	spchas[0] = NULL;
	spchas[1] = NULL;
	speakCount.resize(2);
	speakCount[0] = 0;
	speakCount[1] = 0;
	il = new ItemList();		//アイテムリスト
	sl = new ShopList();		//ショップリスト
	MapX.push_back(176 * 2);MapCursorX.push_back(167 * 2);MapY.push_back(176 * 2);		//駿河
	MapX.push_back(216 * 2);MapCursorX.push_back(199 * 2);MapY.push_back(128 * 2);		//上野
	MapX.push_back(248 * 2);MapCursorX.push_back(231 * 2);MapY.push_back(80 * 2);		//陸中
	MapX.push_back(232 * 2);MapCursorX.push_back(223 * 2);MapY.push_back(32 * 2);		//蝦夷
	MapX.push_back(168 * 2);MapCursorX.push_back(151 * 2);MapY.push_back(96 * 2);		//越中
	MapX.push_back(128 * 2);MapCursorX.push_back(119 * 2);MapY.push_back(144 * 2);		//河内
	MapX.push_back(121 * 2);MapCursorX.push_back(111 * 2);MapY.push_back(64 * 2);		//因幡
	MapX.push_back(72 * 2);MapCursorX.push_back(63 * 2);MapY.push_back(48 * 2);		//長門
	MapX.push_back(80 * 2);MapCursorX.push_back(71 * 2);MapY.push_back(160 * 2);		//土佐
	MapX.push_back(56 * 2);MapCursorX.push_back(47 * 2);MapY.push_back(112 * 2);		//肥前

	
	//背景ベース作成
	hbrush = CreateSolidBrush(RGB(255, 255, 0));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
//	Rectangle(hdcSurface, 0, 20, 600, 400);
	
	if (DRAW_MODE == 0) main_Surface->ReleaseDC(hdcDirectX);
	


	// 高さが 32 ﾄﾞｯﾄ のフォントを作成
	if (WINDOWED == 0){
		m_Text.InitFont(g_pD3DDevice, 15 * GetSystemMetrics(SM_CYSCREEN) / 480);
	}else{
		m_Text.InitFont(g_pD3DDevice, 15);
	}

	hr = *DXGetErrorString9(hr);

	
	//サーフェスの大きさ
	rectSurface.left = 0;
	rectSurface.top = 0;
	rectSurface.right = 640;
	rectSurface.bottom = 480;
	
	arc = false;

	// 描画の初期設定等
	InitRender();
}


// デストラクタ
CScreenStage::~CScreenStage()
{
	DeleteDC(hdcBody);
	DeleteDC(hdcFace);
	DeleteDC(hdcFollowerFace);
	DeleteDC(hdcBack);
	DeleteDC(hdcObject);
	DeleteDC(hdcConsum);
	DeleteDC(hdcWeapon);
	DeleteDC(hdcString);
	DeleteDC(hdcBackMask);
	DeleteDC(hdcObjectMask);
	DeleteDC(hdcFaceMask);
	DeleteDC(hdcFollowerFaceMask);
	DeleteDC(hdcWeaponMask);
	DeleteDC(hdcBodyMask);
	DeleteDC(hdcStringMask);
	DeleteDC(hdcTechTei);
	DeleteDC(hdcTechTeiMask);
	DeleteDC(hdcMap);
	DeleteDC(hdcMapFam);
	DeleteDC(hdcIndoor);
	DeleteDC(hdcSubchara);
	DeleteDC(hdcSubcharaMask);
	DeleteDC(hdcNaming);
	DeleteDC(hdcGirlFace);
	DeleteDC(hdcGirlFaceMask);
	DeleteDC(hdcTitle);
	DeleteDC(hdcTitleSpecial);
	DeleteDC(hdcTitleSpecialMask);
	DeleteDC(hdcTitleSpecialWork);
	DeleteObject(hBodybmp);
	DeleteObject(hBackbmp);
	DeleteObject(hObjectbmp);
	DeleteObject(hFacebmp);
	DeleteObject(hFollowerFacebmp);
	DeleteObject(hConsumbmp);
	DeleteObject(hWeaponbmp);
	DeleteObject(hStringbmp);
	DeleteObject(hBackMaskbmp);
	DeleteObject(hObjectMaskbmp);
	DeleteObject(hFaceMaskbmp);
	DeleteObject(hFollowerFaceMaskbmp);
	DeleteObject(hWeaponMaskbmp);
	DeleteObject(hBodyMaskbmp);
	DeleteObject(hStringMaskbmp);
	DeleteObject(hTechTeibmp);
	DeleteObject(hTechTeiMaskbmp);
	DeleteObject(hMapbmp);
	DeleteObject(hMapFambmp);
	DeleteObject(hIndoorbmp);
	DeleteObject(hSubcharabmp);
	DeleteObject(hSubcharaMaskbmp);
	DeleteObject(hNamingbmp);
	DeleteObject(hGirlFacebmp);
	DeleteObject(hGirlFacebmpMask);
	DeleteObject(hTitlebmp);
	DeleteObject(hTitleSpecialbmp);
	DeleteObject(hTitleSpecialMaskbmp);
	DeleteObject(hTitleSpecialWorkbmp);
	DeleteObject(hbrush);
	RELEASE( main_Surface );
	RELEASE( g_lpBackBuffer );
//	delete []chara;
}


// 描画の初期設定等
// 引数、戻値なし。
void CScreenStage::InitRender(void)
{
	if (DRAW_MODE == 0){
	}
}


// 解放処理
// 引数、戻値なし。
void CScreenStage::Release(void)
{
}


//テストモード
void CScreenStage::Testmode(void)
{
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hr = main_Surface->GetDC(&hdcDirectX);
	}
	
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
	if (xPush == 1) sounds[0]->play(10.0, 0.0, 0.0, 0.0, 0.0, 0.0, false);
	else if (xPush == -1) sounds[0]->play(-10.0, 0.0, 0.0, 0.0, 0.0, 0.0, false);
	if (yPush == 1) sounds[0]->play(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false);
	else if (yPush == -1) sounds[0]->play(0.0, -1.0, 0.0, 0.0, 0.0, 0.0, false);
	if (punchPush == 1) sounds[0]->play(0.0, 0.0, 1.0, 0.0, 0.0, 0.0, false);
	else if (kickPush == 1) sounds[0]->play(0.0, 0.0, -1.0, 0.0, 0.0, 0.0, false);
	if (selectPush == 1) sounds[0]->play(1.0, 0.0, -1.0, 0.0, 0.0, 0.0, false);
	else if (startPush == 1) sounds[0]->play(-1.0, 0.0, -1.0, 0.0, 0.0, 0.0, false);

	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(0, 0, 0));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
//	BitBlt(hdcSurface, 0, -1200, fclt2Boss->facebmp.bmWidth, fclt2Boss->facebmp.bmHeight, fclt2Boss->hdcColoredFace, 0, 0, SRCCOPY);
	BitBlt(hdcSurface, 0, -400, faceleftturn2bmp.bmWidth, faceleftturn2bmp.bmHeight, hdcFaceLeftturn2, 0, 0, SRCCOPY);
	BitBlt(hdcSurface, 0, 0, we->weaponbmp.bmWidth * 4, we->weaponbmp.bmHeight * 8, hdcWeaponBlack, 0, 0, SRCCOPY);
	BitBlt(hdcSurface, 0, 100, 600, 500, hdcMap, 0, 0, SRCCOPY);
	TransparentBlt(
		hdcSurface, 0, 0, 200, 200,
		hdcTechTei, 0, 0, 200, 200,
		RGB(0, 200, 200)
	);
//	BitBlt(hdcSurface, 0, 200, 200, 200, hdcBodyMask, 0, 0, SRCPAINT);
//	BitBlt(hdcSurface, 0, 200, 200, 200, hdcBody, 0, 0, SRCAND);
	BitBlt(hdcSurface, 0, 200, 200, 200, hdcString, 0, 0, SRCCOPY);
	BitBlt(hdcSurface, 200, 0, 200, 200, hdcStringMask, 0, 0, SRCCOPY);
//	BitBlt(hdcSurface, 200, 200, 200, 200, hdcMapBody, 0, 0, SRCCOPY);
	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
	
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
	}
	// テキストを描画する前に呼び出す。
	m_Text.Begin();

	if (DRAW_MODE == 0){
		m_Text.Draw(20, 20, 0xffffffff, "TEST MODE");
	//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());
	}else{
		str = "TEST MODE";
//		string strr;
//		char numcha[100];
//		sprintf(numcha, "%d", FPS);
//		strr = numcha;
//		str.append(strr);		//文字を保存
		TextOut(hdcSurface, 20, 20, (LPCTSTR)str.c_str(), str.size());
	}
}

//タイトルメニュー
void CScreenStage::TitleMenu(void)
{
	if (guidanceOn){
		for (int i = 0;i < 8;i++){
			//セーブデータ読み込み
			sprintf(fileChar, "Datas/Save%d.txt", i);
			fi.open(fileChar);
			if (fi){
				menuCursorY = 1;
				fi.close();
			}
		}
		guidanceOn = false;
	}
	//キー入力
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
	if (stg){
		delete stg;
		stg = NULL;
	}
	if (BattleOutStg){
		delete BattleOutStg;
		BattleOutStg = NULL;
	}
	//オープニングへ
	if (menuCursorY == 0 && (startPush > 0 || punchPush > 0)){
		Menu = -5;
		cursorCount = 0;
		playerNumOn = false;
		COMNumOn = false;
		charaSelectOn = false;
		partyHitOn = false;
		menuCursorX = 0;
		menuCursorY = 0;
		charaInitOn = true;
		thisChaNum.clear();
		tradeFlow = 0;
		for (int i = 0;i < partyComa.size();i++){
			if (partyComa[i]) delete partyComa[i];
		}
		partyComa.clear();
		for (int i = 0;i < outComa.size();i++){
			if (outComa[i]) delete outComa[i];
		}
		outComa.clear();
		for (int i = 0;i < partyChara.size();i++){
			if (partyChara[i]){
				for (int j = 0;j < partyStatus.size();j++){
					if (partyStatus[j] == partyChara[i]->status->partyStatus) partyStatus[j] = NULL;
				}
				delete partyChara[i];
			}
		}
		partyChara.clear();
		for (int i = 0;i < outChara.size();i++){
			if (outChara[i]) delete outChara[i];
		}
		outChara.clear();
		for (int i = 0;i < partyStatus.size();i++){
			if (partyStatus[i]) delete partyStatus[i];
		}
		partyStatus.clear();
		specialEfficacy.clear();
		stg = new Stage(countryNum, areaNum, false, false);
		//３Ｄサウンドリスナー配置
		listenerX = 320.0;
		listenerY = (406.0 - (double)(stg->topographyDepth - 1) * 4.0 / 2.0);
		listenerZ = 0.0;
		pDSListener->SetPosition(listenerX / 40.0, listenerZ / 40.0, -listenerY / 40.0, DS3D_IMMEDIATE);	// 位置(0,0,0)
		pDSListener->SetVelocity(0, 0, 0, DS3D_IMMEDIATE);	// 速度(0,0,0)
	//コンティニューへ
	}else if (menuCursorY == 1 && (startPush > 0 || punchPush > 0)){
		Menu = -4;
		cursorCount = 0;
		playerNumOn = false;
		COMNumOn = false;
		charaSelectOn = false;
		partyHitOn = false;
		menuCursorX = 0;
		menuCursorY = 0;
		charaInitOn = true;
		tradeFlow = 0;
		menuCursorY = 1;
		guidanceOn = true;
		thisChaNum.clear();
		nowChara.clear();
		for (int i = 0;i < partyComa.size();i++){
			if (partyComa[i]) delete partyComa[i];
		}
		partyComa.clear();
		for (int i = 0;i < outComa.size();i++){
			if (outComa[i]) delete outComa[i];
		}
		outComa.clear();
		for (int i = 0;i < partyChara.size();i++){
			if (partyChara[i]){
				for (int j = 0;j < partyStatus.size();j++){
					if (partyStatus[j] == partyChara[i]->status->partyStatus) partyStatus[j] = NULL;
				}
				delete partyChara[i];
			}
		}
		partyChara.clear();
		for (int i = 0;i < outChara.size();i++){
			if (outChara[i]) delete outChara[i];
		}
		outChara.clear();
		for (int i = 0;i < partyStatus.size();i++){
			if (partyStatus[i]) delete partyStatus[i];
		}
		partyStatus.clear();
		SaveDataOn.clear();
		nameSaveData.clear();
		totalSaveData.clear();
		useSaveData.clear();
		CharaSaveData.clear();
		CharaSaveDataName.clear();
		SpecialSaveDataSet.clear();
		SpecialSaveData.clear();
		UnuseSaveDataSet.clear();
		UnuseSaveData.clear();
		OutCharaSaveData.clear();
		OutCharaSaveDataName.clear();
		OutSpecialSaveDataSet.clear();
		OutSpecialSaveData.clear();
		OutUnuseSaveDataSet.clear();
		OutUnuseSaveData.clear();
		EfficacySaveDataSet = "";
		EfficacySaveData.clear();
		UnuseEfficacySaveDataSet = "";
		UnuseEfficacySaveData.clear();
		PlayerSaveData.clear();
		PlayerItemSaveDataSet.clear();
		PlayerItemSaveData.clear();
		PlayerEquipmentSaveDataSet.clear();
		PlayerEquipmentSaveData.clear();
		PlayerPutItemSaveDataSet.clear();
		PlayerPutItemSaveData.clear();
		EstablishSaveData.clear();
		AreaSaveData.clear();
		EventSaveDataSet.clear();
		EventSwitchSaveData.clear();
		EventOnSaveData.clear();
		FamilyNumSaveData.clear();
		TimeEventSaveData.clear();
		specialEfficacy.clear();
		EventSaveData.clear();
		ChangeCountrySaveData.clear();
		ChangeAreaSaveData.clear();
		MapPropertySaveData.clear();
		CharaChangeSaveData.clear();
		ExpandEventSaveData.clear();
		sprintf(fileChar, "Bgms/Menu.wav");
		sprintf(fileIntroChar, "Bgms/Menu.txt");
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		bgms[0]->play(true);
	//勝ち抜き果し合いへ
	}else if (menuCursorY == 2 && (startPush > 0 || punchPush > 0)){
		Menu = -7;
		cursorCount = 0;
		menuCursorX = 0;
		menuCursorY = 0;
		tradeFlow = 0;
		charaInitOn = true;
		guidanceOn = true;
		sprintf(fileChar, "Bgms/Opening.wav");
		sprintf(fileIntroChar, "Bgms/Opening.txt");
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		bgms[0]->play(true);
	//エディットへ
	}else if (menuCursorY == 3 && (startPush > 0 || punchPush > 0)){
		Menu = -9;
		cursorCount = 0;
		playerNumOn = false;
		COMNumOn = false;
		charaSelectOn = false;
		partyHitOn = false;
		menuCursorX = 0;
		menuCursorY = 0;
		charaInitOn = true;
		tradeFlow = 0;
		menuCursorY = 0;
		thisChaNum.clear();
		sprintf(fileChar, "Bgms/Menu.wav");
		sprintf(fileIntroChar, "Bgms/Menu.txt");
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		bgms[0]->play(true);
	//コンフィグへ
	}else if (menuCursorY == 4 && (startPush > 0 || punchPush > 0)){
		Menu = -3;
		cursorCount = 0;
		playerOn = false;
		menuCursorX = 0;
		menuCursorY = 0;
		JoystickPlaceCopy = JoystickPlace;
		KeyPlaceCopy = KeyPlace;
		sprintf(fileChar, "Bgms/Menu.wav");
		sprintf(fileIntroChar, "Bgms/Menu.txt");
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		bgms[0]->play(true);
	}

	if (yPush != 0) sound[23]->play(false);
	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;
	if (yPush > 0) menuCursorY++;
	else if (yPush < 0) menuCursorY--;
	if (menuCursorY < 0) menuCursorY = 0;
	else if (menuCursorY > 4) menuCursorY = 4;
	
	
	if (DRAW_MODE == 0){
		// 画面クリア
		hr = g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(0, 0, 0), 1.0, 0);
		if (FAILED(hr)){
			char chaa[20];
			char chaaa[20];
			sprintf(chaa, "画面の解放に失敗");
			sprintf(chaaa, "警告");
			MessageBox(NULL,chaa,chaaa,MB_OK);
		}
	
		// 描画開始
		hr = g_pD3DDevice->BeginScene();
		if (FAILED(hr)){
			char chaa[20];
			char chaaa[20];
			sprintf(chaa, "シーンの開始に失敗");
			sprintf(chaaa, "警告");
			MessageBox(NULL,chaa,chaaa,MB_OK);
		}
	
		//サーフェス表示
		hr = main_Surface->GetDC(&hdcDirectX);
		if (FAILED(hr)){
			char chaa[20];
			char chaaa[20];
			sprintf(chaa, "デバイスの取得に失敗");
			sprintf(chaaa, "警告");
			MessageBox(NULL,chaa,chaaa,MB_OK);
		}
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
	str = "はじめから";
	stcha[0]->Draw(hdcSurface, str, 288, 176);
	str = "つづきから";
	stcha[0]->Draw(hdcSurface, str, 288, 208);
	str = "かちぬきはたしあい";
	stcha[0]->Draw(hdcSurface, str, 288, 240);
	str = "えでぃっと";
	stcha[0]->Draw(hdcSurface, str, 288, 272);
	str = "こんふぃぐ";
	stcha[0]->Draw(hdcSurface, str, 288, 304);
	str = "２０１０　ＪＩＤＡＩＧＥＫＩ　ＲＥＭＡＫＥ．";
	stcha[0]->Draw(hdcSurface, str, 144, 368);
	if (cursorCount >= 16){
		str = "＞";
		stcha[0]->Draw(hdcSurface, str, 272, 176 + menuCursorY * 32);
	}
	

	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		if (FAILED(hr)){
			char chaa[20];
			char chaaa[20];
			sprintf(chaa, "サーフェスの解放に失敗");
			sprintf(chaaa, "警告");
			MessageBox(NULL,chaa,chaaa,MB_OK);
		}
		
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


//オープニング
void CScreenStage::Opening(void)
{
//	if (bgms[0] && !bgms[0]->isPlaying()) bgms[0]->play(true);
	//キー入力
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
	if (charaInitOn){
		//水流
		accelType = 2;
		accelCount = 0;
		influence = 1;
		//難易度
		difficulty = 3;
		//ステージ
		countryNum = 0;
		areaNum = 0;
		//台詞速度
		speakSpeed = 2;
		enemyAppear = 4;
		secondFollower = 1;
		partyHit = false;
		enemyHit = false;
		enemyStatusOn = false;
		for (int i = 2;i < 10;i++){
			char spcChar[100];
			WCHAR spcWChar[100];
			memset(spcChar, 0, sizeof spcChar);
			memset(spcWChar, 0, sizeof spcWChar);
			sprintf(spcChar, "Sounds/techtei%d.wav", i);
//			MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
			techteiSound[i] = new EffectSound((LPSTR)spcChar, false);
		}
		for (int i = 0;i < 17;i++){
			char spcChar[100];
			WCHAR spcWChar[100];
			memset(spcChar, 0, sizeof spcChar);
			memset(spcWChar, 0, sizeof spcWChar);
			sprintf(spcChar, "Sounds/event%d.wav", i);
//			MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
			eventSound[i] = new EffectSound((LPSTR)spcChar, false);
		}
		thisChaNum.push_back(0);
		thisChaNum.push_back(1);
		thisChaNum.push_back(2);
		thisChaNum.push_back(3);
		vector<int> initChaNum;		//初期キャラ
		for (int i = 0;i < leadingCharaNum.size();i++){
			initChaNum.push_back(leadingCharaNum[i]);
		}
		//画像読み込み
		for (int i = 0;i < 4;i++){
			partyStatus.push_back(new Party());
			mainCharaMove.push_back(0);
			mainCharaCount.push_back(0);
			mainCharaX.push_back(i * 80);
		}
		for (int i = 0;i < partyStatus.size();i++){
			partyStatus[i]->money = 200;
			partyStatus[i]->outMoney = 0;
			partyStatus[i]->putMoney = 0;
			partyStatus[i]->tip = 0;
		}
		for (int i = 0;i < initChaNum.size();i++){
			int chaNum = initChaNum[i];
			int chaNumBase;
			if (i == 0) chaNumBase = 0;
			else if (i == 1) chaNumBase = 2;
			else if (i == 2) chaNumBase = 4;
			else if (i == 3) chaNumBase = 5;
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
			for (int i = 144;i < partyChara.back()->status->special.size();i++){
				partyChara.back()->status->special[i] = 0;
				partyChara.back()->status->specialdefault[i] = 0;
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
		specialEfficacy.resize(18);
		for (int i = 0;i < specialEfficacy.size();i++){
			specialEfficacy[i] = 0;
		}
		//脇役キャラ
		for (int i = 0;i < 3;i++){
			supportingChara.push_back(new NeutralHuman(
				hdcSurface,
				fcBoss->hdcColoredFace,
				hdcFaceMask,
				fcGirl->hdcColoredFace,
				hdcGirlFaceMask,
				hdcBody,
				hdcBodyMask,
				fcBoss->facebmp,
				fcGirl->facebmp,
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
				NeutralDataName[i],		//キャラの名前
				NeutralData[i][1],	 			//顔の識別
				NeutralData[i][0],  		//キャラタイプ
				0,	 			//キャラ番号
				charX[0],					//キャラのx座標
				charY[0],					//キャラのy座標
				0.0,					//キャラのz座標
				topographyZ,		//地形情報
				ClothesColor[NeutralData[i][2]],
				SkinColor[NeutralData[i][3]],
				LineColor[NeutralData[i][4]],
				EyeColor[NeutralData[i][5]],
				1				//キャラの向き 0:左、1:右
			));
		}
		SpeechEnd = 0;
		charaInitOn = false;
		subcharaMove = 0;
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

	for (int i = 0;i < supportingChara.size();i++){
		supportingChara[i]->Count();
	}

	if (tradeFlow > 0 && tradeFlow < 4 && startPush > 0){
		tradeFlow = 4;
		subcharaCount = 320;
		subcharaMove = (int)(rand() * 3 / (1.0 + RAND_MAX));
		for (int i = 0;i < spchal.size();i++){
			delete spchal[i];
		}
		spchal.clear();
		if (bgms[0]) delete bgms[0];
		sprintf(fileChar, "Bgms/Opening.wav");
		sprintf(fileIntroChar, "Bgms/Opening.txt");
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		bgms[0]->play(true);
	}else if (tradeFlow == 4 && startPush > 0){
		subcharaCount = 0;
		for (int i = 0;i < spchal.size();i++){
			delete spchal[i];
		}
		spchal.clear();
	}


	//主役キャラと一致した場合
	int chaNum = 3;
	for (int k = 0;k < leadingCharaNum.size();k++){
		if (chaNum == leadingCharaNum[k]){
			if (k == 0) chaNum = 0;
			else if (k == 1) chaNum = 2;
			else if (k == 2) chaNum = 4;
			else if (k == 3) chaNum = 5;
		}
	}
	//てくのす亭口上
	if (tradeFlow == 0){
		for (int i = 0;i < playerNum;i++){
			if ((inpc[i]->x != 0 || inpc[i]->y != 0 || inpc[i]->punch != 0 || inpc[i]->kick != 0 || inpc[i]->select != 0 || inpc[i]->start != 0)
			 && TechteiCount > 22) TechteiSwitchOff = true;
			else if (TechteiCount <= 22) TechteiSwitchOff = false;
		}
		
		//てくのす亭アクション
		if (TechteiCount <= 22){
			TechteiFinishCount = 0;
			TechteiSpeakOn = false;
			BitBlt(hdcSurface, 472, 480 - TechteiCount * 4, 39 * 2, 37 * 2, hdcTechTeiMask, 39 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, 472, 480 - TechteiCount * 4, 39 * 2, 37 * 2, hdcTechTei, 39 * 2, 0, SRCAND);
		}else if (TechteiCount > 300 || TechteiSwitchOff){
			if (SpeechEnd < 7 && !TechteiSwitchOff){
				SpeechEnd++;
				TechteiCount = 22;
				TechteiSpeakOn = false;
			}else{
				TechteiSwitchOff = true;
				TechteiFinishCount++;
			}
			BitBlt(hdcSurface, 472, 392 + TechteiFinishCount * 4, 39 * 2, 37 * 2, hdcTechTeiMask, 0, 0, SRCPAINT);
			BitBlt(hdcSurface, 472, 392 + TechteiFinishCount * 4, 39 * 2, 37 * 2, hdcTechTei, 0, 0, SRCAND);
		}else if ((TechteiCount > 22 && TechteiCount <= 32) || (TechteiCount > 42 && TechteiCount <= 52)){
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTeiMask, 78 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTei, 78 * 2, 0, SRCAND);
		}else if ((TechteiCount > 32 && TechteiCount <= 42) || (TechteiCount > 52 && TechteiCount <= 62)){
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTeiMask, 0, 0, SRCPAINT);
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTei, 0, 0, SRCAND);
		}else if (TechteiCount > 62 && TechteiCount <= 70){
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTeiMask, 39 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTei, 39 * 2, 0, SRCAND);
		}else if ((TechteiCount - 70) % 12 < 6){
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTeiMask, 0, 0, SRCPAINT);
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTei, 0, 0, SRCAND);
		}else if ((TechteiCount - 70) % 12 >= 6){
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTeiMask, 39 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTei, 39 * 2, 0, SRCAND);
		}
		
		string str = spc[0]->speechString[SpeechEnd + 2];
		string strr = "";
		int point = str.find("-", 0);
		if (point != string::npos){
			strr = str.substr(point + 1, str.size());
			str = str.substr(0, point);
		}else{
			strr = "";
		}
		if (TechteiCount > 22 && !TechteiSwitchOff && !TechteiSpeakOn){
			for (int i = 0;i < spchal.size();i++){
				delete spchal[i];
			}
			spchal.clear();
			spchal.push_back(new SpeakChara(stcha[0], str, strr));
			techteiSound[SpeechEnd + 2]->play(false);
			TechteiSpeakOn = true;	
		}
		//台詞描画
		vector<SpeakChara*>::iterator it = spchal.begin();
		int i = 0;
		while (it != spchal.end())  // 末尾要素まで
		{
			spchal[i]->LongSpeakDraw(hdcSurface, speakSpeed, menuX);
			if (TechteiSwitchOff){
				delete spchal[i];
				spchal.erase(it);
			}else{
				++it;                 // イテレータを１つ進める
				++i;
			}
		}
	//くにまさ接近
	}else if (tradeFlow == 1){
		if (SpeechEnd < 4){
			if (spchal.empty()){
				string str;
				string strr;
				byte partyCharaNum;
				if (SpeechEnd == 0) partyCharaNum = 1;
				else if (SpeechEnd == 1) partyCharaNum = 2;
				else if (SpeechEnd == 2) partyCharaNum = 0;
				else if (SpeechEnd == 3) partyCharaNum = 3;
				str = partyChara[partyCharaNum]->status->charaName;
				strr = "「";
				str.append(strr);		//文字を保存
				strr = spc[2]->speechString[SpeechEnd];
				str.append(strr);		//文字を保存
				int point = str.find("○○○○○", 0);
				if (point != string::npos) str.replace(point, 10, partyChara[partyCharaNum]->status->charaName);
				point = 0;
				while (point != string::npos){
					point = str.find("△△△△△", point);
					if (point != string::npos) str.replace(point, 10, CharaDataName[leadingCharaNum[0]]);
				}
				point = 0;
				while (point != string::npos){
					point = str.find("□□□□□", point);
					if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
				}
				point = str.find("-", 0);
				if (point != string::npos){
					strr = "　";
					for (int h = 0;h < partyChara[partyCharaNum]->status->charaName.size();h += 2){
						strr.append("　");
					}
					strr.append(str.substr(point + 1, str.size()));
					str = str.substr(0, point);
				}else{
					strr = "";
				}
				spchal.push_back(new SpeakChara(ststcha[0], str, strr));
				eventSound[SpeechEnd]->play(false);
				speakCount[0] = 560 / (speakSpeed + 1);
				SpeechEnd++;
			}
		}else if (spchal.empty()){
			SpeechEnd = 0;
			tradeFlow = 2;
			if (stg){
				delete stg;
				stg = NULL;
			}
			stg = new Stage(0, 0, false, false);
			//３Ｄサウンドリスナー配置
			listenerX = 320.0;
			listenerY = (406.0 - (double)(stg->topographyDepth - 1) * 4.0 / 2.0);
			listenerZ = 0.0;
			pDSListener->SetPosition(listenerX / 40.0, listenerZ / 40.0, -listenerY / 40.0, DS3D_IMMEDIATE);	// 位置(0,0,0)
			pDSListener->SetVelocity(0, 0, 0, DS3D_IMMEDIATE);	// 速度(0,0,0)
			for (int i = 0;i < chara.size();i++){
				delete chara[i];
			}
			chara.clear();
	
			DeleteDC(hdcBack);
			DeleteDC(hdcObject);
			ZeroMemory(&backbmp, sizeof(BITMAP));
			ZeroMemory(&objectbmp, sizeof(BITMAP));
			DeleteObject(hBackbmp);
			DeleteObject(hObjectbmp);
			DeleteDC(hdcDefault);
			DeleteObject(hDefaultbmp);
			DeleteDC(hdcObjectMask);
			DeleteObject(hObjectMaskbmp);
			ZeroMemory(&defaultbmp, sizeof(BITMAP));
			//背景画像読み込み							
			sprintf(fileChar, "Stages/Stage%d-%d.bmp", 0, 0);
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
			sprintf(fileChar, "Stages/Stage%d-%d_Object.bmp", 0, 0);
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
			bk->GraphicGet(hdcBack, backbmp);
			bk->status->objectType = stg->aniType;
			bk->aniCount = 0;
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
			}
			for (int i = 0;i < thisChaNum.size();i++){
				mainCharaCount[i] = 0;
			}
			for (int i = 0;i < supportingChara.size();i++){
				supportingChara[i]->status->count = 0;
				supportingChara[i]->status->movestate = 0;
				if (i == 0){
					supportingChara[i]->status->screenX = 208;
					supportingChara[i]->status->y = 306;
				}else if (i == 2){
					supportingChara[i]->status->screenX = 270;
					supportingChara[i]->status->y = 274;
				}
			}
		}
		if (!spchal.empty()){
			bk->status->screenX = 0.0;
			bk->Draw(hdcSurface);
			for (int i = 0;i < chara.size();i++){
				chara[i]->status->screenX = 0.0 + chara[i]->status->x;
				chara[i]->Draw(hdcSurface);
			}
			for (int i = 0;i < thisChaNum.size();i++){
				partyChara[thisChaNum[i]]->PaletteChange();
				if (mainCharaCount[i] < 8 || (mainCharaCount[i] >= 16 && mainCharaCount[i] < 24)){
					BitBlt(hdcSurface, 536 + mainCharaX[i], 242, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcSurface, 536 + mainCharaX[i], 242, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcSurface, 536 + mainCharaX[i], 258, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, 0, 0, SRCPAINT);
					BitBlt(hdcSurface, 536 + mainCharaX[i], 258, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, 0, 0, SRCAND);
				}else if (mainCharaCount[i] >= 8 && mainCharaCount[i] < 16){
					BitBlt(hdcSurface, 536 + mainCharaX[i], 240, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcSurface, 536 + mainCharaX[i], 240, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcSurface, 536 + mainCharaX[i], 256, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, 17 * 2, 0, SRCPAINT);
					BitBlt(hdcSurface, 536 + mainCharaX[i], 256, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, 17 * 2, 0, SRCAND);
				}else if (mainCharaCount[i] >= 24 && mainCharaCount[i] < 32){
					BitBlt(hdcSurface, 536 + mainCharaX[i], 240, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcSurface, 536 + mainCharaX[i], 240, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcSurface, 536 + mainCharaX[i], 256, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, 34 * 2, 0, SRCPAINT);
					BitBlt(hdcSurface, 536 + mainCharaX[i], 256, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, 34 * 2, 0, SRCAND);
				}
				mainCharaX[i]--;
				if (mainCharaCount[i] == 0) mainCharaCount[i] = 32;
			}
		}
	//文蔵家前
	}else if (tradeFlow == 2){
		if (SpeechEnd < 6){
			if (spchal.empty()){
				string str;
				string strr;
				byte partyCharaNum;
				for (int i = 0;i < thisChaNum.size();i++){
					mainCharaCount[i] = 0;
					mainCharaMove[i] = 0;
				}
				for (int i = 0;i < supportingChara.size();i++){
					supportingChara[i]->status->count = 0;
					supportingChara[i]->status->movestate = 0;
				}
				if (SpeechEnd == 1 || SpeechEnd == 4){
					partyCharaNum = 0;
					str = partyChara[partyCharaNum]->status->charaName;
					strr = "「";
					str.append(strr);		//文字を保存
					strr = spc[2]->speechString[SpeechEnd + 4];
					str.append(strr);		//文字を保存
					int point = str.find("○○○○○", 0);
					if (point != string::npos) str.replace(point, 10, partyChara[partyCharaNum]->status->charaName);
					point = 0;
					while (point != string::npos){
						point = str.find("△△△△△", point);
						if (point != string::npos) str.replace(point, 10, CharaDataName[leadingCharaNum[0]]);
					}
					point = 0;
					while (point != string::npos){
						point = str.find("□□□□□", point);
						if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
					}
					point = str.find("-", 0);
					if (point != string::npos){
						strr = "　";
						for (int h = 0;h < partyChara[partyCharaNum]->status->charaName.size();h += 2){
							strr.append("　");
						}
						strr.append(str.substr(point + 1, str.size()));
						str = str.substr(0, point);
					}else{
						strr = "";
					}
					if (SpeechEnd == 1) mainCharaMove[partyCharaNum] = 1;
				}else{
					if (SpeechEnd == 0 || SpeechEnd == 2) partyCharaNum = 0;
					else if (SpeechEnd == 3 || SpeechEnd == 5) partyCharaNum = 2;
					str = supportingChara[partyCharaNum]->status->charaName;
					strr = "「";
					str.append(strr);		//文字を保存
					strr = spc[2]->speechString[SpeechEnd + 4];
					str.append(strr);		//文字を保存
					int point = str.find("○○○○○", 0);
					if (point != string::npos) str.replace(point, 10, supportingChara[partyCharaNum]->status->charaName);
					point = 0;
					while (point != string::npos){
						point = str.find("△△△△△", point);
						if (point != string::npos) str.replace(point, 10, CharaDataName[leadingCharaNum[0]]);
					}
					point = 0;
					while (point != string::npos){
						point = str.find("□□□□□", point);
						if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
					}
					point = str.find("-", 0);
					if (point != string::npos){
						strr = "　";
						for (int h = 0;h < supportingChara[partyCharaNum]->status->charaName.size();h += 2){
							strr.append("　");
						}
						strr.append(str.substr(point + 1, str.size()));
						str = str.substr(0, point);
					}else{
						strr = "";
					}
					supportingChara[partyCharaNum]->status->movestate = 9;
				}
				spchal.push_back(new SpeakChara(ststcha[0], str, strr));
				eventSound[SpeechEnd + 4]->play(false);
				speakCount[0] = 560 / (speakSpeed + 1);
				SpeechEnd++;
			}
		}else if (spchal.empty()){
			SpeechEnd = 0;
			tradeFlow = 3;
			if (stg){
				delete stg;
				stg = NULL;
			}
			for (int i = 0;i < chara.size();i++){
				delete chara[i];
			}
			chara.clear();
			for (int i = 0;i < thisChaNum.size();i++){
				mainCharaCount[i] = 0;
				mainCharaMove[i] = 0;
			}
			for (int i = 0;i < supportingChara.size();i++){
				supportingChara[i]->status->count = 0;
				supportingChara[i]->status->movestate = 0;
				if (i == 0){
					supportingChara[i]->status->screenX = 128;
					supportingChara[i]->status->y = 226;
				}
			}
			subcharaMove = 0;
			subcharaCount = 0;
		}
		if (!spchal.empty()){
			bk->status->screenX = 320 - (backbmp.bmWidth / 2) + 128;
			bk->Draw(hdcSurface);
			for (int i = 0;i < chara.size();i++){
				chara[i]->status->screenX = 320 - (backbmp.bmWidth / 2) + 128 + chara[i]->status->x;
				chara[i]->Draw(hdcSurface);
			}
			for (int i = 0;i < supportingChara.size();i++){
				supportingChara[i]->State();
				if (i == 0){
					supportingChara[i]->SelectGraphic();
					supportingChara[i]->Draw(hdcSurface);
				}else if (i == 2 && SpeechEnd >= 3){
					supportingChara[i]->SelectGraphic();
					supportingChara[i]->Draw(hdcSurface);
				}
			}
	
			for (int i = 0;i < thisChaNum.size();i++){
				partyChara[thisChaNum[i]]->PaletteChange();
				if (mainCharaCount[i] == 0) mainCharaCount[i] = 14;
				//静止
				if (mainCharaMove[i] == 0){
					BitBlt(hdcSurface, 432 + i * 32, 242 + i * 32, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcSurface, 432 + i * 32, 242 + i * 32, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcSurface, 432 + i * 32, 258 + i * 32, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, 0, 0, SRCPAINT);
					BitBlt(hdcSurface, 432 + i * 32, 258 + i * 32, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, 0, 0, SRCAND);
				//会話
				}else if (mainCharaMove[i] == 1){
					if (mainCharaCount[i] >= 8){
						BitBlt(hdcSurface, 432 + i * 32, 242 + i * 32, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcSurface, 432 + i * 32, 242 + i * 32, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcSurface, 432 + i * 32, 258 + i * 32, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, 0, 0, SRCPAINT);
						BitBlt(hdcSurface, 432 + i * 32, 258 + i * 32, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, 0, 0, SRCAND);
					}else{
						BitBlt(hdcSurface, 432 + i * 32, 242 + i * 32, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcSurface, 432 + i * 32, 242 + i * 32, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcSurface, 432 + i * 32, 258 + i * 32, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, 111 * 2, 0, SRCPAINT);
						BitBlt(hdcSurface, 432 + i * 32, 258 + i * 32, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, 111 * 2, 0, SRCAND);
					}
				}
//				mainCharaX[i]--;
			}
		}
	//文蔵家中
	}else if (tradeFlow == 3){
		if (SpeechEnd < 7){
			if (spchal.empty()){
				string str;
				string strr;
				byte partyCharaNum;
				for (int i = 0;i < thisChaNum.size();i++){
					mainCharaCount[i] = 0;
					mainCharaMove[i] = 0;
				}
				for (int i = 0;i < supportingChara.size();i++){
					supportingChara[i]->status->count = 0;
					supportingChara[i]->status->movestate = 0;
				}
				subcharaMove = 0;
				if (SpeechEnd == 0 || SpeechEnd == 5){
					partyCharaNum = 0;
					str = partyChara[partyCharaNum]->status->charaName;
					strr = "「";
					str.append(strr);		//文字を保存
					strr = spc[2]->speechString[SpeechEnd + 10];
					str.append(strr);		//文字を保存
					int point = str.find("○○○○○", 0);
					if (point != string::npos) str.replace(point, 10, partyChara[partyCharaNum]->status->charaName);
					point = 0;
					while (point != string::npos){
						point = str.find("△△△△△", point);
						if (point != string::npos) str.replace(point, 10, CharaDataName[leadingCharaNum[0]]);
					}
					point = 0;
					while (point != string::npos){
						point = str.find("□□□□□", point);
						if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
					}
					point = str.find("-", 0);
					if (point != string::npos){
						strr = "　";
						for (int h = 0;h < partyChara[partyCharaNum]->status->charaName.size();h += 2){
							strr.append("　");
						}
						strr.append(str.substr(point + 1, str.size()));
						str = str.substr(0, point);
					}else{
						strr = "";
					}
					mainCharaMove[partyCharaNum] = 1;
					subcharaCount = 0;
				}else{
					str = CharaDataName[chaNum];
					strr = "「";
					str.append(strr);		//文字を保存
					strr = spc[2]->speechString[SpeechEnd + 10];
					str.append(strr);		//文字を保存
					int point = str.find("○○○○○", 0);
					if (point != string::npos) str.replace(point, 8, CharaDataName[chaNum]);
					point = 0;
					while (point != string::npos){
						point = str.find("△△△△△", point);
						if (point != string::npos) str.replace(point, 10, CharaDataName[leadingCharaNum[0]]);
					}
					point = 0;
					while (point != string::npos){
						point = str.find("□□□□□", point);
						if (point != string::npos) str.replace(point, 10, CharaDataName[chaNum]);
					}
					point = str.find("-", 0);
					if (point != string::npos){
						strr = "　";
						for (int h = 0;h < 8;h += 2){
							strr.append("　");
						}
						strr.append(str.substr(point + 1, str.size()));
						str = str.substr(0, point);
					}else{
						strr = "";
					}
					subcharaMove = 1;
				}
				spchal.push_back(new SpeakChara(ststcha[0], str, strr));
				eventSound[SpeechEnd + 10]->play(false);
				speakCount[0] = 560 / (speakSpeed + 1);
				SpeechEnd++;
			}
		}else if (spchal.empty()){
			SpeechEnd = 0;
			tradeFlow = 4;
			if (stg){
				delete stg;
				stg = NULL;
			}
			for (int i = 0;i < chara.size();i++){
				delete chara[i];
			}
			chara.clear();
			for (int i = 0;i < thisChaNum.size();i++){
				mainCharaCount[i] = 0;
				mainCharaMove[i] = 0;
			}
			for (int i = 0;i < supportingChara.size();i++){
				supportingChara[i]->status->count = 0;
				supportingChara[i]->status->movestate = 0;
				if (i == 0){
					supportingChara[i]->status->screenX = 128;
					supportingChara[i]->status->y = 226;
				}
			}
			subcharaMove = (int)(rand() * 3 / (1.0 + RAND_MAX));
			mainCharaX.clear();
			mainCharaCount.clear();
			mainCharaMove.clear();
			if (bgms[0]) delete bgms[0];
			sprintf(fileChar, "Bgms/Opening.wav");
			sprintf(fileIntroChar, "Bgms/Opening.txt");
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			bgms[0]->play(true);
			subcharaCount = 320;
		}
		if (!spchal.empty()){
			DeleteObject(hbrush);
			hbrush = CreateSolidBrush(RGB(27, 63, 95));
			SelectObject(hdcSurface, hbrush);
			SelectObject(hdcSurface, GetStockObject(NULL_PEN));
			Rectangle(hdcSurface, 0, 80, 641, 401);
			StretchBlt(
				hdcSurface, 96, 144, 64 * 2, indoorbmp.bmHeight,
				hdcIndoor, 64 * 0, 0, 64 * 2, indoorbmp.bmHeight,
				SRCCOPY
			);
			//文蔵描画
			int subcharaPosx, subcharaPosy;			//使用するサブキャラ画像の開始点
			int subcharaWidth, subcharaHeight;		//使用するサブキャラ画像の幅、高さ
			int subcharaX, subcharaY;			//使用するサブキャラ画像の座標
		
			if (subcharaMove == 0){		//通常
				subcharaPosx = 0;subcharaPosy = 0;
				subcharaWidth = 20;subcharaHeight = 36;
				subcharaX = 35;subcharaY = 5;
			}else if (subcharaMove == 1){	//会話
				if (subcharaCount == 0) subcharaCount = 14;
				if (subcharaCount > 8){
					subcharaPosx = 0;subcharaPosy = 0;
					subcharaWidth = 20;subcharaHeight = 36;
					subcharaX = 35;subcharaY = 5;
				}else{
					subcharaPosx = 20;subcharaPosy = 0;
					subcharaWidth = 20;subcharaHeight = 36;
					subcharaX = 35;subcharaY = 5;
				}
			}
			BitBlt(hdcSurface, 96 + subcharaX * 2, 144 + subcharaY * 2, subcharaWidth * 2, subcharaHeight * 2, hdcSubcharaMask, subcharaPosx * 2, subcharaPosy * 2, SRCPAINT);
			BitBlt(hdcSurface, 96 + subcharaX * 2, 144 + subcharaY * 2, subcharaWidth * 2, subcharaHeight * 2, hdcSubchara, subcharaPosx * 2, subcharaPosy * 2, SRCAND);
			supportingChara[0]->SelectGraphic();
			supportingChara[0]->Draw(hdcSurface);
			if (!mainCharaCount.empty()){
				for (int i = 0;i < thisChaNum.size();i++){
					if (mainCharaCount[i] == 0) mainCharaCount[i] = 14;
					int x, y;
					if (i % 2 == 0){
						x = 110; y = 226;
					}else{
						x = 176; y = 226;
					}
					partyChara[thisChaNum[i]]->PaletteChange();
					//静止
					if (mainCharaMove[i] == 0){
						if (i % 2 == 0){
							BitBlt(hdcSurface, x + 2, y + i * 20, 16 * 2, 8 * 2, hdcFaceMask, partyChara[thisChaNum[i]]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcSurface, x + 2, y + i * 20, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, partyChara[thisChaNum[i]]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
							BitBlt(hdcSurface, x, y + 16 + i * 20, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, partyChara[thisChaNum[i]]->bodybmp.bmWidth - 17 * 2, 0, SRCPAINT);
							BitBlt(hdcSurface, x, y + 16 + i * 20, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, partyChara[thisChaNum[i]]->bodybmp.bmWidth - 17 * 2, 0, SRCAND);
						}else{
							BitBlt(hdcSurface, x, y + (i - 1) * 20, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcSurface, x, y + (i - 1) * 20, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
							BitBlt(hdcSurface, x, y + 16 + (i - 1) * 20, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, 0, 0, SRCPAINT);
							BitBlt(hdcSurface, x, y + 16 + (i - 1) * 20, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, 0, 0, SRCAND);
						}
					//会話
					}else if (mainCharaMove[i] == 1){
						if (mainCharaCount[i] >= 8){
							if (i % 2 == 0){
								BitBlt(hdcSurface, x + 2, y + i * 20, 16 * 2, 8 * 2, hdcFaceMask, partyChara[thisChaNum[i]]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
								BitBlt(hdcSurface, x + 2, y + i * 20, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, partyChara[thisChaNum[i]]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
								BitBlt(hdcSurface, x, y + 16 + i * 20, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, partyChara[thisChaNum[i]]->bodybmp.bmWidth - 17 * 2, 0, SRCPAINT);
								BitBlt(hdcSurface, x, y + 16 + i * 20, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, partyChara[thisChaNum[i]]->bodybmp.bmWidth - 17 * 2, 0, SRCAND);
							}else{
								BitBlt(hdcSurface, x, y + (i - 1) * 20, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
								BitBlt(hdcSurface, x, y + (i - 1) * 20, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
								BitBlt(hdcSurface, x, y + 16 + (i - 1) * 20, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, 0, 0, SRCPAINT);
								BitBlt(hdcSurface, x, y + 16 + (i - 1) * 20, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, 0, 0, SRCAND);
							}
						}else{
							if (i % 2 == 0){
								BitBlt(hdcSurface, x + 2, y + i * 20, 16 * 2, 8 * 2, hdcFaceMask, partyChara[thisChaNum[i]]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
								BitBlt(hdcSurface, x + 2, y + i * 20, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, partyChara[thisChaNum[i]]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
								BitBlt(hdcSurface, x, y + 16 + i * 20, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, partyChara[thisChaNum[i]]->bodybmp.bmWidth - 17 * 2 - 111 * 2, 0, SRCPAINT);
								BitBlt(hdcSurface, x, y + 16 + i * 20, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, partyChara[thisChaNum[i]]->bodybmp.bmWidth - 17 * 2 - 111 * 2, 0, SRCAND);
							}else{
								BitBlt(hdcSurface, x, y + (i - 1) * 20, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
								BitBlt(hdcSurface, x, y + (i - 1) * 20, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
								BitBlt(hdcSurface, x, y + 16 + (i - 1) * 20, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, 111 * 2, 0, SRCPAINT);
								BitBlt(hdcSurface, x, y + 16 + (i - 1) * 20, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, 111 * 2, 0, SRCAND);
							}
						}
					}
				}
			}
		}
	//タイトル表示
	}else if (tradeFlow == 4){
		if (subcharaCount > 0){
			StretchBlt(
				hdcSurface, 0, 80, titlebmp.bmWidth, titlebmp.bmHeight,
				hdcTitle, 0, 0, titlebmp.bmWidth, titlebmp.bmHeight,
				SRCCOPY
			);
			if (subcharaMove == 2){
				StretchBlt(
					hdcTitleSpecialWork, 0, 0, titlespecialbmp.bmWidth, titlespecialbmp.bmHeight,
					hdcSurface, 182 * 2, 73 * 2, titlespecialbmp.bmWidth, titlespecialbmp.bmHeight,
					SRCCOPY
				);
				for (int i = 0;i < 6;i++){
					BitBlt(hdcTitleSpecialWork, 14 * 2 * i, 0 * 2, 15 * 2, titlespecialbmp.bmHeight, hdcTitleSpecialMask, 15 * 2 * i, 0, SRCPAINT);
					BitBlt(hdcTitleSpecialWork, 14 * 2 * i, 0 * 2, 15 * 2, titlespecialbmp.bmHeight, hdcTitleSpecial, 15 * 2 * i, 0, SRCAND);
				}
				if (subcharaCount <= 312 && subcharaCount > 308){
				}else if (subcharaCount <= 304){
					int alphaOK;
					if ((304 - subcharaCount) * 2 <= 255){
						BLENDFUNCTION blendF = {AC_SRC_OVER, 0, (304 - subcharaCount) * 2};
						alphaOK = AlphaBlend(
							hdcSurface, 182 * 2, 73 * 2, titlespecialbmp.bmWidth, titlespecialbmp.bmHeight,
							hdcTitleSpecialWork, 0, 0, titlespecialbmp.bmWidth, titlespecialbmp.bmHeight,
							blendF
						);
					}else{
						BLENDFUNCTION blendF = {AC_SRC_OVER, 0, 255};
						alphaOK = AlphaBlend(
							hdcSurface, 182 * 2, 73 * 2, titlespecialbmp.bmWidth, titlespecialbmp.bmHeight,
							hdcTitleSpecialWork, 0, 0, titlespecialbmp.bmWidth, titlespecialbmp.bmHeight,
							blendF
						);
					}
					if (!alphaOK){
						StretchBlt(
							hdcSurface, 182 * 2, 73 * 2, titlespecialbmp.bmWidth, titlespecialbmp.bmHeight,
							hdcTitleSpecialWork, 0, 0, titlespecialbmp.bmWidth, titlespecialbmp.bmHeight,
							SRCCOPY
						);
					}
				}
			}else if (subcharaMove == 1){
				int y;
				for (int i = 0;i < 6;i++){
					if (-subcharaCount * 8 + 2400 - titlespecialbmp.bmHeight - i * 80 > 73 * 2) y = 73 * 2;
					else y = -subcharaCount * 8 + 2400 - titlespecialbmp.bmHeight - i * 80;
					if (subcharaCount < 277 - i * 10) y += -16 + pow(267 - i * 10 - subcharaCount, 2.0) / 8;
					if (y > 73 * 2) y = 73 * 2;
					BitBlt(hdcSurface, 182 * 2 + 14 * 2 * i, y, 15 * 2, titlespecialbmp.bmHeight, hdcTitleSpecialMask, 15 * 2 * i, 0, SRCPAINT);
					BitBlt(hdcSurface, 182 * 2 + 14 * 2 * i, y, 15 * 2, titlespecialbmp.bmHeight, hdcTitleSpecial, 15 * 2 * i, 0, SRCAND);
				}
			}else if (subcharaMove == 0){
				int x;
				for (int i = 0;i < 6;i++){
					if (subcharaCount * 16 - 4080 + i * 480 < 182 * 2 + 14 * 2 * i) x = 182 * 2 + 14 * 2 * i;
					else x = subcharaCount * 16 - 4080 + i * 480;
					BitBlt(hdcSurface, x, 73 * 2, 15 * 2, titlespecialbmp.bmHeight, hdcTitleSpecialMask, 15 * 2 * i, 0, SRCPAINT);
					BitBlt(hdcSurface, x, 73 * 2, 15 * 2, titlespecialbmp.bmHeight, hdcTitleSpecial, 15 * 2 * i, 0, SRCAND);
				}
			}
		}else{
			SpeechEnd = 0;
			TechteiCount = 0;
			TechteiSwitchOff = false;
			for (int i = 2;i < 10;i++){
				if (techteiSound[i]) delete techteiSound[i];
				techteiSound[i] = NULL;
			}
			for (int i = 0;i < 17;i++){
				if (eventSound[i]) delete eventSound[i];
				eventSound[i] = NULL;
			}
			if (stg){
				delete stg;
				stg = NULL;
			}
			for (int i = 0;i < chara.size();i++){
				delete chara[i];
			}
			chara.clear();
			for (int i = 0;i < thisChaNum.size();i++){
				mainCharaCount[i] = 0;
				mainCharaMove[i] = 0;
			}
			for (int i = 0;i < supportingChara.size();i++){
				supportingChara[i]->status->count = 0;
				supportingChara[i]->status->movestate = 0;
				if (i == 0){
					supportingChara[i]->status->screenX = 128;
					supportingChara[i]->status->y = 226;
				}
			}
			subcharaMove = 0;
			mainCharaX.clear();
			mainCharaCount.clear();
			mainCharaMove.clear();
			Menu = -2;
			charaInitOn = true;
			if (bgms[0]) delete bgms[0];
			sprintf(fileChar, "Bgms/Menu.wav");
			sprintf(fileIntroChar, "Bgms/Menu.txt");
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			bgms[0]->play(true);
			stg = new Stage(countryNum, areaNum, false, false);
			//３Ｄサウンドリスナー配置
			listenerX = 320.0;
			listenerY = (406.0 - (double)(stg->topographyDepth - 1) * 4.0 / 2.0);
			listenerZ = 0.0;
			pDSListener->SetPosition(listenerX / 40.0, listenerZ / 40.0, -listenerY / 40.0, DS3D_IMMEDIATE);	// 位置(0,0,0)
			pDSListener->SetVelocity(0, 0, 0, DS3D_IMMEDIATE);	// 速度(0,0,0)
			for (int i = 0;i < partyComa.size();i++){
				partyComa[i]->stg = stg;
			}
			for (int i = 0;i < bdNeutral.size();i++){
				delete bdNeutral[i];
			}
			bdNeutral.clear();
		}
	}else{
		DeleteObject(hbrush);
		hbrush = CreateSolidBrush(RGB(27, 63, 95));
		SelectObject(hdcSurface, hbrush);
		SelectObject(hdcSurface, GetStockObject(NULL_PEN));
		Rectangle(hdcSurface, 0, 80, 641, 401);
	}
	
	if (tradeFlow > 0){
		//台詞描画
		vector<SpeakChara*>::iterator it = spchal.begin();
		int i = 0;
		while (it != spchal.end())  // 末尾要素まで
		{
			spchal[i]->LongSpeakDraw(hdcSurface, speakSpeed, menuX);
			if (speakCount[0] == 0){
				delete spchal[i];
				spchal.erase(it);
			}else{
				++it;                 // イテレータを１つ進める
				++i;
			}
		}
	}

	string str;
	int followerNum = 0;
	int transfer = 0;
	if (spchas[0]){
		spchas[0]->ShortSpeakDraw(hdcSurface, speakSpeed, 0, 0);
		if (speakCount[0] == 0){
			delete spchas[0];
			spchas[0] = NULL;
		}
	}

	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;
	TechteiCount++;
	if (tradeFlow == 0 && TechteiFinishCount > 22){
		tradeFlow = 1;
		TechteiCount = 0;
		SpeechEnd = 0;
		TechteiSwitchOff = false;
		for (int i = 0;i < 4;i++){
			mainCharaCount[i] = i * 8;
		}
		if (stg){
			delete stg;
			stg = NULL;
		}
		stg = new Stage(0, 2, false, false);
		//３Ｄサウンドリスナー配置
		listenerX = 320.0;
		listenerY = (406.0 - (double)(stg->topographyDepth - 1) * 4.0 / 2.0);
		listenerZ = 0.0;
		pDSListener->SetPosition(listenerX / 40.0, listenerZ / 40.0, -listenerY / 40.0, DS3D_IMMEDIATE);	// 位置(0,0,0)
		pDSListener->SetVelocity(0, 0, 0, DS3D_IMMEDIATE);	// 速度(0,0,0)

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
		sprintf(fileChar, "Stages/Stage%d-%d.bmp", 0, 2);
		hDefaultbmp = (HBITMAP)LoadImage(
			NULL, fileChar, IMAGE_BITMAP,
			0, 0, LR_LOADFROMFILE
		);
		GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
		hdcDefault = CreateCompatibleDC(NULL);
		SelectObject(hdcDefault, hDefaultbmp);
		//拡大画像作成
//		bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//		bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//		hBackbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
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
		sprintf(fileChar, "Stages/Stage%d-%d_Object.bmp", 0, 2);
		hDefaultbmp = (HBITMAP)LoadImage(
			NULL, fileChar, IMAGE_BITMAP,
			0, 0, LR_LOADFROMFILE
		);
		GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
		hdcDefault = CreateCompatibleDC(NULL);
		SelectObject(hdcDefault, hDefaultbmp);
		//拡大画像作成
//		bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//		bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//		hObjectbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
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
//		bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//		bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//		hObjectMaskbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
		hObjectMaskbmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
		hdcObjectMask = CreateCompatibleDC(NULL);
		SelectObject(hdcObjectMask, hObjectMaskbmp);
		BitBlt(hdcObjectMask, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcMono, 0, 0, NOTSRCCOPY);
		BitBlt(hdcObject, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcObjectMask, 0, 0, MERGEPAINT);
		DeleteDC(hdcMono);
		DeleteObject(hMonobmp);
		DeleteDC(hdcDefault);
		DeleteObject(hDefaultbmp);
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
			0.0,					//キャラのx座標
			0.0,					//キャラのy座標
			0.0,					//キャラのz座標
			0.0,					//キャラの幅
			0.0,					//キャラの奥行き
			0.0						//キャラの高さ
		);
		bk->aniCount = 0;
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
		}
		if (bgms[0]) delete bgms[0];
		sprintf(fileChar, "Bgms/Opening.wav");
		sprintf(fileIntroChar, "Bgms/Opening.txt");
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		bgms[0]->play(true);
		for (int i = 0;i < spchal.size();i++){
			delete spchal[i];
		}
		spchal.clear();
		//３Ｄサウンドリスナー配置
		listenerX = 320.0;
		listenerY = (406.0 - (double)(stg->topographyDepth - 1) * 4.0 / 2.0);
		listenerZ = 0.0;
		pDSListener->SetPosition(listenerX / 40.0, listenerZ / 40.0, -listenerY / 40.0, DS3D_IMMEDIATE);	// 位置(0,0,0)
		pDSListener->SetVelocity(0, 0, 0, DS3D_IMMEDIATE);	// 速度(0,0,0)
	}

	for (int i = 0;i < mainCharaCount.size();i++){
		if (mainCharaCount[i] > 0) mainCharaCount[i]--;
	}
	if (subcharaCount > 0) subcharaCount--;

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

//エンディング
void CScreenStage::Ending(void)
{
//	if (bgms[0] && !bgms[0]->isPlaying() && tradeFlow != 11) bgms[0]->play(true);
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
	if (charaInitOn){
		endingExperience = true;
		tempDifEndMax = difficultyEndMax;
		tempSolEndMax = solitaryEndMax;
		if (consistentDifficulty > difficultyEndMax) difficultyEndMax = consistentDifficulty;
		if (consistentDifficulty > solitaryEndMax && solitaryOn) solitaryEndMax = consistentDifficulty;
		mesNum = partyChara.size();
		while (mesNum >= 14) mesNum -= 14;
		bmpInfo.bmiHeader.biWidth = 640;
		bmpInfo.bmiHeader.biHeight = 480;
		hThisScreenbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
		GetObject(hThisScreenbmp, sizeof(BITMAP), &thisScreenbmp);
		hdcThisScreen = CreateCompatibleDC(NULL);
		SelectObject(hdcThisScreen, hThisScreenbmp);
		vector<int> endingChaNum;
		for (int i = 0;i < partyChara.size();i++){
			if (partyChara[i]->status->chaNum != leadingCharaNum[0] && partyChara[i]->status->chaNum != 1 && partyChara[i]->status->chaNum != leadingCharaNum[1] && partyChara[i]->status->chaNum != 3 && partyChara[i]->status->chaNum != leadingCharaNum[2] && partyChara[i]->status->chaNum != leadingCharaNum[3] && partyChara[i]->status->chaNum != 44 && partyChara[i]->status->chaNum != 59){
				endingChaNum.push_back(partyChara[i]->status->chaNum);
			}
		}
		cursorCount = 0;
		menuCursorX = 0;
		menuCursorY = 0;
		if (bgms[0]){
			bgms[0]->stop();
			delete bgms[0];
			bgms[0] = NULL;
		}
		if (bgms[1]){
			bgms[1]->stop();
			delete bgms[1];
			bgms[1] = NULL;
		}
		for (int i = 0;i < fm.size();i++){
			delete fm[i];
		}
		fm.clear();
		for (int i = 0;i < coma.size();i++){
			delete coma[i];
			for (int j = 0;j < partyComa.size();j++){
				if (partyComa[j] == coma[i]) partyComa[j] = NULL;
			}
		}
		coma.clear();
		for (int i = 0;i < partyComa.size();i++){
			if (partyComa[i]) delete partyComa[i];
		}
		partyComa.clear();
		for (int i = 0;i < outComa.size();i++){
			if (outComa[i]) delete outComa[i];
		}
		outComa.clear();
		for (int i = 0;i < chara.size();i++){
			delete chara[i];
			for (int j = 0;j < partyChara.size();j++){
				if (partyChara[j] == chara[i]){
					for (int k = 0;k < partyStatus.size();k++){
						if (partyStatus[k] == partyChara[j]->status->partyStatus) partyStatus[k] = NULL;
					}
					partyChara[j] = NULL;
				}
			}
		}
		chara.clear();
		for (int i = 0;i < partyChara.size();i++){
			if (partyChara[i]){
				for (int j = 0;j < partyStatus.size();j++){
					if (partyStatus[j] == partyChara[i]->status->partyStatus) partyStatus[j] = NULL;
				}
				delete partyChara[i];
			}
		}
		partyChara.clear();
		for (int i = 0;i < outChara.size();i++){
			if (outChara[i]) delete outChara[i];
		}
		outChara.clear();
		for (int i = 0;i < partyStatus.size();i++){
			if (partyStatus[i]) delete partyStatus[i];
		}
		partyStatus.clear();
		for (int i = 0;i < supportingChara.size();i++){
			delete supportingChara[i];
		}
		supportingChara.clear();
		playerNum = 1;
		COMNum = 0;
		playerNumOn = false;
		COMNumOn = false;
		charaSelectOn = false;
		partyHitOn = false;
		nowChara.clear();
		menuX = 0;
		menuScreenX = 0;
		backX = 0.0;
		//水流
		accelType = 2;
		accelCount = 0;
		influence = 1;
		difficulty = 3;
		//ステージ
		countryNum = 0;
		areaNum = 0;
		//台詞速度
		speakSpeed = 2;
		weaponMaxNum = 6;
		enemyAppear = 4;
		secondFollower = 1;
		partyHit = false;
		enemyHit = false;
		enemyStatusOn = false;
		for (int i = 10;i < 14;i++){
			char spcChar[100];
			WCHAR spcWChar[100];
			memset(spcChar, 0, sizeof spcChar);
			memset(spcWChar, 0, sizeof spcWChar);
			sprintf(spcChar, "Sounds/techtei%d.wav", i);
//			MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
			techteiSound[i] = new EffectSound((LPSTR)spcChar, false);
		}
		for (int i = 17;i < 35;i++){
			char spcChar[100];
			WCHAR spcWChar[100];
			memset(spcChar, 0, sizeof spcChar);
			memset(spcWChar, 0, sizeof spcWChar);
			sprintf(spcChar, "Sounds/event%d.wav", i);
//			MultiByteToWideChar(CP_UTF8, 0, spcChar, strlen(spcChar)+1, spcWChar, (int)sizeof(spcWChar));
			eventSound[i] = new EffectSound((LPSTR)spcChar, false);
		}
		
		topographyZ = 0.0;

		nextCountry = 0;
		nextArea = 0;
		nextPoint = 0;
		
		TechteiCount = 0;
		latterAreaChangePoint = 0;
		cursorPoint = 0;
		cursorLevel = false;
		cursorCount = 0;
		showChara = 0;
		flashCount = 0;
		mineCount = 0;
		pageNumX = 0;
		pageNumY = 0;
		menuCursorX = 0;
		menuCursorY = 0;
		for (int i = 0;i < 8;i++){
			//セーブデータ読み込み
			sprintf(fileChar, "Datas/Save%d.txt", i);
			fi.open(fileChar);
			if (fi){
				menuCursorY = 1;
				fi.close();
			}
		}
		mapcharaCount = 0;
		playerOn = false;
		mainCharaCursor.clear();
		defaultCharaCursor.clear();
		mainCharaX.clear();
		mainCharaMove.clear();
		mainCharaDirec.clear();
		mainTakeWeaponType.clear();
		mainSelectWeapon.clear();
		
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
		indicationX = 0;
		indicationPage = 0;
		guidanceOn = true;
		saveCursor = 0;
		saveOn = false;
		enemyMapX.clear(), enemyMapY.clear();
		moveEnemyMapX.clear(), moveEnemyMapY.clear();
		enemyGapMapX.clear();
		mapRnd.clear();
		areachangeInitOn = false;
		targetOperations.clear();
		styleOperations.clear();
		speedOperations.clear();
		weaponOperations.clear();
		namePoint = 0;
		nowCharaNum = 0;
		nextChara = 0;
		nowCharaX = 0;
		nowCharaState = 0;
		nowCharaCount = 0;
		eventSwitch.clear();
		eventOn.clear();
		bossAlive.clear();
		scenarioNum = 0;
		eventSpeechNum = 0;
		eventTime = 0;
		timeEvent.clear();
		eventEscape = false;
		gambleOn = false;
		sankichileaveOn = false;
		endingOn = false;
		endingCount = 0;
		telopCount = 0;
		wonderfulCount = 0;
		joinGamble.clear();
		inputTipNum.clear();
		betOn.clear();
		betNum.clear();
		oddeven.clear();
		selectCard.clear();
		specialCountry.clear();
		specialArea.clear();
/*		if (nowststcha){
			delete nowststcha;
			nowststcha = NULL;
		}
*/
		for (int i = 0;i < spchas.size();i++){
			if (spchas[i]){
				delete spchas[i];
				spchas[i] = NULL;
			}
		}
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
		
		for (int i = 0;i < bdParty.size();i++){
			delete bdParty[i];
		}
		bdParty.clear();
		for (int i = 0;i < bdNeutral.size();i++){
			delete bdNeutral[i];
		}
		bdNeutral.clear();
		for (int i = 0;i < bdBoss.size();i++){
			delete bdBoss[i];
		}
		bdBoss.clear();
		for (int i = 0;i < bdFollower.size();i++){
			delete bdFollower[i];
		}
		bdFollower.clear();

		thisChaNum.push_back(0);
		thisChaNum.push_back(1);
		thisChaNum.push_back(2);
		thisChaNum.push_back(3);
		vector<int> initChaNum;		//初期キャラ
		initChaNum.push_back(leadingCharaNum[0]);
		initChaNum.push_back(leadingCharaNum[1]);
		initChaNum.push_back(leadingCharaNum[2]);
		initChaNum.push_back(leadingCharaNum[3]);
		//主役キャラと一致した場合
		for (int i = 0;i < 3;i++){
			int chaNum;
			if (i == 0) chaNum = 3;
			else if (i == 1) chaNum = 1;
			else if (i == 2) chaNum = 44;
			for (int k = 0;k < leadingCharaNum.size();k++){
				if (chaNum == leadingCharaNum[k]){
					if (k == 0) chaNum = 0;
					else if (k == 1) chaNum = 2;
					else if (k == 2) chaNum = 4;
					else if (k == 3) chaNum = 5;
				}
			}
			initChaNum.push_back(chaNum);
		}
		vector<int> rndChaNum;		//ランダムキャラ
		if (endingChaNum.empty()){
		}else if (endingChaNum.size() < 3){
			for (int i = 0;i < endingChaNum.size();i++){
				do {
					rnd = (int)(rand() * endingChaNum.size() / (1.0 + RAND_MAX));
					bool rndOn = false;
					for (int j = 0;j < rndChaNum.size();j++){
						if (rndChaNum[j] == endingChaNum[rnd]) rndOn = true;
					}
					if (!rndOn) rndChaNum.push_back(endingChaNum[rnd]);
				}while (rndChaNum.size() < endingChaNum.size());
			}
		}else{
			do {
				rnd = (int)(rand() * endingChaNum.size() / (1.0 + RAND_MAX));
				bool rndOn = false;
				for (int j = 0;j < rndChaNum.size();j++){
					if (rndChaNum[j] == endingChaNum[rnd]) rndOn = true;
				}
				if (!rndOn) rndChaNum.push_back(endingChaNum[rnd]);
			}while (rndChaNum.size() < 3);
		}
		for (int i = 0;i < rndChaNum.size();i++){
			initChaNum.push_back(rndChaNum[i]);
		}
		//画像読み込み
/*		if (DRAW_MODE == 0) hrs = main_Surface->GetDC(&hdcSurface);
		for (int i = 0;i < bdParty.size();i++){
			delete bdParty[i];
		}
		bdParty.clear();
		for (int i = 0;i < initChaNum.size();i++){
			bdParty.push_back(new BodyGraphic(hdcSurface,
				RGB(ClothesColor[CharaData[initChaNum[i]][7]][0], ClothesColor[CharaData[initChaNum[i]][7]][1], ClothesColor[CharaData[initChaNum[i]][7]][2]),
				RGB(SkinColor[CharaData[initChaNum[i]][8]][0], SkinColor[CharaData[initChaNum[i]][8]][1], SkinColor[CharaData[initChaNum[i]][8]][2]),
				RGB(LineColor[CharaData[initChaNum[i]][9]][0], LineColor[CharaData[initChaNum[i]][9]][1], LineColor[CharaData[initChaNum[i]][9]][2]),
				RGB(EyeColor[CharaData[initChaNum[i]][10]][0], EyeColor[CharaData[initChaNum[i]][10]][1], EyeColor[CharaData[initChaNum[i]][10]][2]),
				hdcBody, bodybmp)
			);
			BitBlt(bdParty.back()->hdcColoredBody, 0, 0, bdParty.back()->bodybmp.bmWidth, bdParty.back()->bodybmp.bmHeight, hdcBodyMask, 0, 0, MERGEPAINT);
		}
		for (int i = 0;i < bdNeutral.size();i++){
			delete bdNeutral[i];
		}
		bdNeutral.clear();
		for (int i = 0;i < 3;i++){
			bdNeutral.push_back(new BodyGraphic(hdcSurface,
				RGB(NeutralData[i][2], NeutralData[i][3], NeutralData[i][4]),
				RGB(255,119, 99),
				RGB(  5,  5,  5),
				RGB(255,255,255),
				hdcBody, bodybmp)
			);
			BitBlt(bdNeutral.back()->hdcColoredBody, 0, 0, bdNeutral.back()->bodybmp.bmWidth, bdNeutral.back()->bodybmp.bmHeight, hdcBodyMask, 0, 0, MERGEPAINT);
		}
		if (DRAW_MODE == 0) main_Surface->ReleaseDC(hdcSurface);
*/		for (int i = 0;i < initChaNum.size();i++){
//			partyStatus.push_back(new Party());
			mainCharaMove.push_back(0);
			mainCharaCount.push_back(0);
			mainCharaX.push_back(0);
			if (i < 4) mainCharaDirec.push_back(0);
			else mainCharaDirec.push_back(1);
		}
		for (int i = 0;i < partyStatus.size();i++){
			partyStatus[i]->money = 200;
			partyStatus[i]->outMoney = 0;
			partyStatus[i]->putMoney = 0;
			partyStatus[i]->tip = 0;
		}
		for (int i = 0;i < initChaNum.size();i++){
			int chaNum = initChaNum[i];
			partyChara.push_back(new Human(
				hdcSurface,
				fcBoss->hdcColoredFace,
				hdcFaceMask,
				fcFollower->hdcColoredFace,
				hdcFollowerFaceMask,
//				bdBoss[chaNum]->hdcColoredBody,
//				bdParty[i]->hdcColoredBody,
				hdcBody,
				hdcBodyMask,
				fcBoss->facebmp,
				fcFollower->facebmp,
//				bdBoss[chaNum]->bodybmp,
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
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 0),			//キャラのパンチ力
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 1),			//キャラのキック力
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 2),			//キャラの武器力
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 3),			//キャラの投げ
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 4),			//キャラの素早さ
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 5),			//キャラのばね
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 6),			//キャラの防御力
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 7),			//キャラの打たれ強さ
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力上限
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力上限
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
		specialEfficacy.resize(18);
		for (int i = 0;i < specialEfficacy.size();i++){
			specialEfficacy[i] = 0;
		}
		//脇役キャラ
		for (int i = 0;i < 3;i++){
			supportingChara.push_back(new NeutralHuman(
				hdcSurface,
				fcBoss->hdcColoredFace,
				hdcFaceMask,
				fcGirl->hdcColoredFace,
				hdcGirlFaceMask,
//				bdNeutral[i]->hdcColoredBody,
				hdcBody,
				hdcBodyMask,
				fcBoss->facebmp,
				fcGirl->facebmp,
//				bdNeutral[i]->bodybmp,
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
				NeutralDataName[i],		//キャラの名前
				NeutralData[i][1],	 			//顔の識別
				NeutralData[i][0],  		//キャラタイプ
				0,	 			//キャラ番号
				charX[0],					//キャラのx座標
				charY[0],					//キャラのy座標
				0.0,					//キャラのz座標
				topographyZ,		//地形情報
				ClothesColor[NeutralData[i][2]],
				SkinColor[NeutralData[i][3]],
				LineColor[NeutralData[i][4]],
				EyeColor[NeutralData[i][5]],
				1				//キャラの向き 0:左、1:右
			));
		}
		SpeechEnd = 0;
		charaInitOn = false;
		subcharaMove = 0;
		if (consistentDifficulty >= 3) trueEndingOn = true;
		
		TotalSave();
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

	for (int i = 0;i < supportingChara.size();i++){
		supportingChara[i]->Count();
	}



	//てくのす亭口上
	if (tradeFlow == 0){
		for (int i = 0;i < playerNum;i++){
			if (TechteiCount <= 22) TechteiSwitchOff = false;
		}
		
		//てくのす亭アクション
		if (TechteiCount <= 22){
			TechteiFinishCount = 0;
			TechteiSpeakOn = false;
			BitBlt(hdcSurface, 472, 480 - TechteiCount * 4, 39 * 2, 37 * 2, hdcTechTeiMask, 39 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, 472, 480 - TechteiCount * 4, 39 * 2, 37 * 2, hdcTechTei, 39 * 2, 0, SRCAND);
		}else if (TechteiCount > 300 || TechteiSwitchOff){
			if (SpeechEnd < 3 && !TechteiSwitchOff){
				SpeechEnd++;
				TechteiCount = 22;
				TechteiSpeakOn = false;
			}else{
				TechteiSwitchOff = true;
				TechteiFinishCount++;
			}
			BitBlt(hdcSurface, 472, 392 + TechteiFinishCount * 4, 39 * 2, 37 * 2, hdcTechTeiMask, 0, 0, SRCPAINT);
			BitBlt(hdcSurface, 472, 392 + TechteiFinishCount * 4, 39 * 2, 37 * 2, hdcTechTei, 0, 0, SRCAND);
		}else if ((TechteiCount > 22 && TechteiCount <= 32) || (TechteiCount > 42 && TechteiCount <= 52)){
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTeiMask, 78 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTei, 78 * 2, 0, SRCAND);
		}else if ((TechteiCount > 32 && TechteiCount <= 42) || (TechteiCount > 52 && TechteiCount <= 62)){
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTeiMask, 0, 0, SRCPAINT);
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTei, 0, 0, SRCAND);
		}else if (TechteiCount > 62 && TechteiCount <= 70){
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTeiMask, 39 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTei, 39 * 2, 0, SRCAND);
		}else if ((TechteiCount - 70) % 12 < 6){
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTeiMask, 0, 0, SRCPAINT);
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTei, 0, 0, SRCAND);
		}else if ((TechteiCount - 70) % 12 >= 6){
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTeiMask, 39 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTei, 39 * 2, 0, SRCAND);
		}
		
		string str = spc[0]->speechString[SpeechEnd + 10];
		string strr = "";
		int point = str.find("-", 0);
		if (point != string::npos){
			strr = str.substr(point + 1, str.size());
			str = str.substr(0, point);
		}else{
			strr = "";
		}
		if (TechteiCount > 22 && !TechteiSwitchOff && !TechteiSpeakOn){
	//		stcha[0]->Draw(hdcSurface, str, 96, 416);	
	//		stcha[0]->Draw(hdcSurface, spc[0]->speechString[1], 96, 448);
			for (int i = 0;i < spchal.size();i++){
				delete spchal[i];
			}
			spchal.clear();
			spchal.push_back(new SpeakChara(stcha[0], str, strr));
			techteiSound[SpeechEnd + 10]->play(false);
			TechteiSpeakOn = true;	
		}
		//台詞描画
		vector<SpeakChara*>::iterator it = spchal.begin();
		int i = 0;
		while (it != spchal.end())  // 末尾要素まで
		{
			spchal[i]->LongSpeakDraw(hdcSurface, speakSpeed, menuX);
			if (TechteiSwitchOff){
				delete spchal[i];
				spchal.erase(it);
			}else{
				++it;                 // イテレータを１つ進める
				++i;
			}
		}
	//文蔵家前
	}else if (tradeFlow == 1){
		if (SpeechEnd < 6){
			if (spchal.empty()){
				string str;
				string strr;
				byte partyCharaNum;
				for (int i = 0;i < thisChaNum.size();i++){
					mainCharaCount[i] = 0;
					mainCharaMove[i] = 0;
				}
				for (int i = 0;i < supportingChara.size();i++){
					supportingChara[i]->status->count = 0;
					supportingChara[i]->status->movestate = 0;
				}
				if (SpeechEnd <= 4){
					partyCharaNum = 4;
					str = partyChara[partyCharaNum]->status->charaName;
					strr = "「";
					str.append(strr);		//文字を保存
					strr = spc[2]->speechString[SpeechEnd + 17];
					str.append(strr);		//文字を保存
					int point = str.find("○○○○○", 0);
					if (point != string::npos) str.replace(point, 10, partyChara[partyCharaNum]->status->charaName);
					point = 0;
					while (point != string::npos){
						point = str.find("△△△△△", point);
						if (point != string::npos) str.replace(point, 10, CharaDataName[leadingCharaNum[0]]);
					}
					point = str.find("-", 0);
					if (point != string::npos){
						strr = "　";
						for (int h = 0;h < partyChara[partyCharaNum]->status->charaName.size();h += 2){
							strr.append("　");
						}
						strr.append(str.substr(point + 1, str.size()));
						str = str.substr(0, point);
					}else{
						strr = "";
					}
					mainCharaMove[partyCharaNum] = 1;
					supportingChara[0]->status->movestate = 11;
				}else{
					if (SpeechEnd == 5) partyCharaNum = 0;
					str = supportingChara[partyCharaNum]->status->charaName;
					strr = "「";
					str.append(strr);		//文字を保存
					strr = spc[2]->speechString[SpeechEnd + 17];
					str.append(strr);		//文字を保存
					int point = str.find("○○○○○", 0);
					if (point != string::npos) str.replace(point, 10, supportingChara[partyCharaNum]->status->charaName);
					point = 0;
					while (point != string::npos){
						point = str.find("△△△△△", point);
						if (point != string::npos) str.replace(point, 10, CharaDataName[leadingCharaNum[0]]);
					}
					point = str.find("-", 0);
					if (point != string::npos){
						strr = "　";
						for (int h = 0;h < supportingChara[partyCharaNum]->status->charaName.size();h += 2){
							strr.append("　");
						}
						strr.append(str.substr(point + 1, str.size()));
						str = str.substr(0, point);
					}else{
						strr = "";
					}
					supportingChara[partyCharaNum]->status->movestate = 9;
					mainCharaMove[4] = 0;
				}
				spchal.push_back(new SpeakChara(ststcha[0], str, strr));
				eventSound[SpeechEnd + 17]->play(false);
				speakCount[0] = 560 / (speakSpeed + 1);
				SpeechEnd++;
			}
		}else if (spchal.empty()){
			SpeechEnd = 0;
			tradeFlow = 2;
		}
	//文蔵選択
	}else if (tradeFlow == 2){
		if (SpeechEnd < 1){
			if (spchaq.empty()){
				string str;
				string strr;
				byte partyCharaNum;
				for (int i = 0;i < thisChaNum.size();i++){
					mainCharaCount[i] = 0;
					mainCharaMove[i] = 0;
				}
				for (int i = 0;i < supportingChara.size();i++){
					supportingChara[i]->status->count = 0;
					supportingChara[i]->status->movestate = 0;
				}
				if (SpeechEnd <= 1){
					partyCharaNum = 4;
					str = partyChara[partyCharaNum]->status->charaName;
					strr = "「";
					str.append(strr);		//文字を保存
					strr = spc[2]->speechString[SpeechEnd + 23];
					str.append(strr);		//文字を保存
					int point = str.find("○○○○○", 0);
					if (point != string::npos) str.replace(point, 10, partyChara[partyCharaNum]->status->charaName);
					point = 0;
					while (point != string::npos){
						point = str.find("△△△△△", point);
						if (point != string::npos) str.replace(point, 10, CharaDataName[leadingCharaNum[0]]);
					}
					point = str.find("-", 0);
					if (point != string::npos){
						strr = "　";
						for (int h = 0;h < partyChara[partyCharaNum]->status->charaName.size();h += 2){
							strr.append("　");
						}
						strr.append(str.substr(point + 1, str.size()));
						str = str.substr(0, point);
					}else{
						strr = "";
					}
					strr = "　　　　　　　はい　　　　　　　　　　いいえ";
					mainCharaMove[partyCharaNum] = 1;
				}
				spchaq.push_back(new SpeakChara(ststcha[0], str, strr));
				eventSound[SpeechEnd + 23]->play(false);
				speakCount[0] = 560 / (speakSpeed + 1);
				SpeechEnd++;
			}
		}
		if (xPush > 0) menuCursorX++;
		else if (xPush < 0) menuCursorX--;
		if (menuCursorX > 1) menuCursorX--;
		else if (menuCursorX < 0) menuCursorX++;
		if (kickPush > 0){
			SpeechEnd = 0;
			tradeFlow = 5;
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
		}else if (punchPush > 0){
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
			if (menuCursorX == 0){
				SpeechEnd = 0;
				tradeFlow = 3;
			}else{
				SpeechEnd = 0;
				tradeFlow = 5;
			}
		}
	//承諾
	}else if (tradeFlow == 3){
		if (SpeechEnd < 2){
			if (spchal.empty()){
				string str;
				string strr;
				byte partyCharaNum;
				for (int i = 0;i < thisChaNum.size();i++){
					mainCharaCount[i] = 0;
					mainCharaMove[i] = 0;
				}
				for (int i = 0;i < supportingChara.size();i++){
					supportingChara[i]->status->count = 0;
					supportingChara[i]->status->movestate = 0;
				}
				if (SpeechEnd <= 4){
					partyCharaNum = 4;
					str = partyChara[partyCharaNum]->status->charaName;
					strr = "「";
					str.append(strr);		//文字を保存
					strr = spc[2]->speechString[SpeechEnd + 24];
					str.append(strr);		//文字を保存
					int point = str.find("○○○○○", 0);
					if (point != string::npos) str.replace(point, 10, partyChara[partyCharaNum]->status->charaName);
					point = 0;
					while (point != string::npos){
						point = str.find("△△△△△", point);
						if (point != string::npos) str.replace(point, 10, CharaDataName[leadingCharaNum[0]]);
					}
					point = str.find("-", 0);
					if (point != string::npos){
						strr = "　";
						for (int h = 0;h < partyChara[partyCharaNum]->status->charaName.size();h += 2){
							strr.append("　");
						}
						strr.append(str.substr(point + 1, str.size()));
						str = str.substr(0, point);
					}else{
						strr = "";
					}
					mainCharaMove[partyCharaNum] = 1;
				}
				spchal.push_back(new SpeakChara(ststcha[0], str, strr));
				eventSound[SpeechEnd + 24]->play(false);
				speakCount[0] = 560 / (speakSpeed + 1);
				SpeechEnd++;
			}
		}else if (spchal.empty()){
			SpeechEnd = 0;
			tradeFlow = 4;
			waitCount = 293;
			telopCount = 0;
			for (int i = 0;i < mainCharaMove.size();i++){
				mainCharaMove[i] = 0;
			}
			for (int i = 0;i < supportingChara.size();i++){
				supportingChara[i]->status->count = 0;
				supportingChara[i]->status->movestate = 0;
			}
		}
	//承諾エンドロール
	}else if (tradeFlow == 4){
		if (waitCount == 1){
			if (bgms[0]) delete bgms[0];
			sprintf(fileChar, "Bgms/Ending.wav");
			sprintf(fileIntroChar, "Bgms/Ending.txt");
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			bgms[0]->play(true);
		}
		if (waitCount <= 1){
		}
	//文蔵拒否
	}else if (tradeFlow == 5){
		if (SpeechEnd < 6){
			if (spchal.empty()){
				string str;
				string strr;
				byte partyCharaNum;
				for (int i = 0;i < thisChaNum.size();i++){
					mainCharaCount[i] = 0;
					mainCharaMove[i] = 0;
				}
				for (int i = 0;i < supportingChara.size();i++){
					supportingChara[i]->status->count = 0;
					supportingChara[i]->status->movestate = 0;
				}
				for (int i = 0;i < mainCharaMove.size();i++){
					mainCharaMove[i] = 0;
				}
				if (SpeechEnd <= 5){
					if (SpeechEnd == 0 || SpeechEnd == 1 || SpeechEnd == 5) partyCharaNum = 0;
					else partyCharaNum = 4;
					str = partyChara[partyCharaNum]->status->charaName;
					strr = "「";
					str.append(strr);		//文字を保存
					strr = spc[2]->speechString[SpeechEnd + 26];
					str.append(strr);		//文字を保存
					int point = str.find("○○○○○", 0);
					if (point != string::npos) str.replace(point, 10, partyChara[partyCharaNum]->status->charaName);
					point = 0;
					while (point != string::npos){
						point = str.find("△△△△△", point);
						if (point != string::npos) str.replace(point, 10, CharaDataName[leadingCharaNum[0]]);
					}
					point = str.find("-", 0);
					if (point != string::npos){
						strr = "　";
						for (int h = 0;h < partyChara[partyCharaNum]->status->charaName.size();h += 2){
							strr.append("　");
						}
						strr.append(str.substr(point + 1, str.size()));
						str = str.substr(0, point);
					}else{
						strr = "";
					}
					mainCharaMove[partyCharaNum] = 1;
				}
				spchal.push_back(new SpeakChara(ststcha[0], str, strr));
				eventSound[SpeechEnd + 26]->play(false);
				speakCount[0] = 560 / (speakSpeed + 1);
				SpeechEnd++;
			}
		}else if (spchal.empty()){
			SpeechEnd = 0;
			tradeFlow = 6;
			for (int i = 0;i < mainCharaDirec.size();i++){
				mainCharaDirec[i] = 1;
				mainCharaCount[i] = 0;
				if (i < 4) mainCharaMove[i] = 2;
			}
		}
	//文蔵退去
	}else if (tradeFlow == 6){
		if (SpeechEnd < 1){
			if (spchal.empty()){
				string str;
				string strr;
				byte partyCharaNum;
				for (int i = 0;i < thisChaNum.size();i++){
					mainCharaCount[i] = 0;
				}
				for (int i = 0;i < supportingChara.size();i++){
					supportingChara[i]->status->count = 0;
					supportingChara[i]->status->movestate = 0;
				}
				if (SpeechEnd <= 5){
					partyCharaNum = 4;
					str = partyChara[partyCharaNum]->status->charaName;
					strr = "「";
					str.append(strr);		//文字を保存
					strr = spc[2]->speechString[SpeechEnd + 32];
					str.append(strr);		//文字を保存
					int point = str.find("○○○○○", 0);
					if (point != string::npos) str.replace(point, 10, partyChara[partyCharaNum]->status->charaName);
					point = 0;
					while (point != string::npos){
						point = str.find("△△△△△", point);
						if (point != string::npos) str.replace(point, 10, CharaDataName[leadingCharaNum[0]]);
					}
					point = str.find("-", 0);
					if (point != string::npos){
						strr = "　";
						for (int h = 0;h < partyChara[partyCharaNum]->status->charaName.size();h += 2){
							strr.append("　");
						}
						strr.append(str.substr(point + 1, str.size()));
						str = str.substr(0, point);
					}else{
						strr = "";
					}
					mainCharaMove[partyCharaNum] = 1;
				}
				spchal.push_back(new SpeakChara(ststcha[0], str, strr));
				eventSound[SpeechEnd + 32]->play(false);
				speakCount[0] = 560 / (speakSpeed + 1);
				SpeechEnd++;
			}
		}else if (spchal.empty()){
			SpeechEnd = 0;
			tradeFlow = 7;
			if (bgms[0]) delete bgms[0];
			bgms[0] = NULL;
			if (stg){
				delete stg;
				stg = NULL;
			}
			stg = new Stage(0, 2, false, false);
			//３Ｄサウンドリスナー配置
			listenerX = 320.0;
			listenerY = (406.0 - (double)(stg->topographyDepth - 1) * 4.0 / 2.0);
			listenerZ = 0.0;
			pDSListener->SetPosition(listenerX / 40.0, listenerZ / 40.0, -listenerY / 40.0, DS3D_IMMEDIATE);	// 位置(0,0,0)
			pDSListener->SetVelocity(0, 0, 0, DS3D_IMMEDIATE);	// 速度(0,0,0)
			for (int i = 0;i < chara.size();i++){
				delete chara[i];
			}
			chara.clear();
	
			DeleteDC(hdcBack);
			DeleteDC(hdcObject);
			ZeroMemory(&backbmp, sizeof(BITMAP));
			ZeroMemory(&objectbmp, sizeof(BITMAP));
			DeleteObject(hBackbmp);
			DeleteObject(hObjectbmp);
			DeleteDC(hdcDefault);
			DeleteObject(hDefaultbmp);
			DeleteDC(hdcObjectMask);
			DeleteObject(hObjectMaskbmp);
			ZeroMemory(&defaultbmp, sizeof(BITMAP));
			//背景画像読み込み							
			sprintf(fileChar, "Stages/Stage%d-%d.bmp", 0, 2);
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
			sprintf(fileChar, "Stages/Stage%d-%d_Object.bmp", 0, 2);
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
			bk->GraphicGet(hdcBack, backbmp);
			bk->status->objectType = stg->aniType;
			bk->aniCount = 0;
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
			}
			for (int i = 0;i < supportingChara.size();i++){
				supportingChara[i]->status->count = 0;
				supportingChara[i]->status->movestate = 0;
				if (i == 0){
					supportingChara[i]->status->screenX = 208;
					supportingChara[i]->status->y = 306;
				}else if (i == 2){
					supportingChara[i]->status->screenX = 270;
					supportingChara[i]->status->y = 274;
				}
			}
			for (int i = 0;i < mainCharaDirec.size();i++){
				mainCharaCount[i] = 0;
				mainCharaDirec[i] = 1;
				mainCharaMove[i] = 2;
				mainCharaX[i] = 0;
			}
			telopCount = -1;
		}
	//くに政退去
	}else if (tradeFlow == 7){
		if (telopCount < 304){
		}else{
			for (int i = 0;i < mainCharaDirec.size();i++){
				mainCharaCount[i] = 0;
				mainCharaMove[i] = 0;
			}
			mainCharaDirec[0] = 0;
			telopCount = 0;
			if (trueEndingOn){
				SpeechEnd = 0;
				tradeFlow = 9;
				supportingChara[0]->status->screenX = 0;
				supportingChara[0]->status->y = 306;
			}else{
				SpeechEnd = 0;
				tradeFlow = 8;
				waitCount = 293;
			}
		}
	//お琴無しエンドロール
	}else if (tradeFlow == 8){
		if (waitCount == 1){
			if (bgms[0]) delete bgms[0];
			sprintf(fileChar, "Bgms/Ending.wav");
			sprintf(fileIntroChar, "Bgms/Ending.txt");
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			bgms[0]->play(true);
		}
		if (waitCount <= 1){
		}
	//お琴出現
	}else if (tradeFlow == 9){
		if (SpeechEnd < 1){
			if (spchal.empty()){
				string str;
				string strr;
				byte partyCharaNum;
				for (int i = 0;i < thisChaNum.size();i++){
					mainCharaCount[i] = 0;
					mainCharaMove[i] = 0;
				}
				for (int i = 0;i < supportingChara.size();i++){
					supportingChara[i]->status->count = 0;
					supportingChara[i]->status->movestate = 0;
				}
				if (SpeechEnd <= 4){
					partyCharaNum = 0;
					str = supportingChara[partyCharaNum]->status->charaName;
					strr = "「";
					str.append(strr);		//文字を保存
					strr = spc[2]->speechString[SpeechEnd + 33];
					str.append(strr);		//文字を保存
					int point = str.find("○○○○○", 0);
					if (point != string::npos) str.replace(point, 10, supportingChara[partyCharaNum]->status->charaName);
					point = 0;
					while (point != string::npos){
						point = str.find("△△△△△", point);
						if (point != string::npos) str.replace(point, 10, CharaDataName[leadingCharaNum[0]]);
					}
					point = str.find("-", 0);
					if (point != string::npos){
						strr = "　";
						for (int h = 0;h < supportingChara[partyCharaNum]->status->charaName.size();h += 2){
							strr.append("　");
						}
						strr.append(str.substr(point + 1, str.size()));
						str = str.substr(0, point);
					}else{
						strr = "";
					}
					supportingChara[partyCharaNum]->status->movestate = 9;
				}
				spchal.push_back(new SpeakChara(ststcha[0], str, strr));
				eventSound[SpeechEnd + 33]->play(false);
				speakCount[0] = 560 / (speakSpeed + 1);
				SpeechEnd++;
			}
		}else if (spchal.empty()){
			SpeechEnd = 0;
			tradeFlow = 10;
			telopCount = 0;
			for (int i = 0;i < mainCharaDirec.size();i++){
				mainCharaCount[i] = 0;
				mainCharaDirec[i] = 0;
			}
		}
	//お琴追走
	}else if (tradeFlow == 10){
		if (telopCount < 272){
			if (SpeechEnd < 1){
				if (spchal.empty()){
					string str;
					string strr;
					byte partyCharaNum;
					for (int i = 0;i < thisChaNum.size();i++){
						mainCharaCount[i] = 0;
						mainCharaMove[i] = 0;
					}
					for (int i = 0;i < supportingChara.size();i++){
						supportingChara[i]->status->count = 0;
						supportingChara[i]->status->movestate = 0;
					}
					if (SpeechEnd <= 4){
						partyCharaNum = 0;
						str = supportingChara[partyCharaNum]->status->charaName;
						strr = "「";
						str.append(strr);		//文字を保存
						strr = spc[2]->speechString[SpeechEnd + 34];
						str.append(strr);		//文字を保存
						int point = str.find("○○○○○", 0);
						if (point != string::npos) str.replace(point, 10, supportingChara[partyCharaNum]->status->charaName);
						point = 0;
						while (point != string::npos){
							point = str.find("△△△△△", point);
							if (point != string::npos) str.replace(point, 10, CharaDataName[leadingCharaNum[0]]);
						}
						point = str.find("-", 0);
						if (point != string::npos){
							strr = "　";
							for (int h = 0;h < supportingChara[partyCharaNum]->status->charaName.size();h += 2){
								strr.append("　");
							}
							strr.append(str.substr(point + 1, str.size()));
							str = str.substr(0, point);
						}else{
							strr = "";
						}
						supportingChara[partyCharaNum]->status->movestate = 2;
					}
					spchal.push_back(new SpeakChara(ststcha[0], str, strr));
					eventSound[SpeechEnd + 34]->play(false);
					speakCount[0] = 560 / (speakSpeed + 1);
					SpeechEnd++;
				}
			}
		}else if (spchal.empty()){
			SpeechEnd = 0;
			tradeFlow = 11;
			telopCount = 0;
			supportingChara[0]->status->count = 0;
			supportingChara[0]->status->movestate = 0;
			if (bgms[0]) delete bgms[0];
			sprintf(fileChar, "Bgms/Lose.wav");
			bgms[0] = new Sound(fileChar, pDSDatas, true, arc);
			bgms[0]->play(false);
		}
	//お琴口付け
	}else if (tradeFlow == 11){
		if (telopCount < 290){
			if (telopCount == 160){
				supportingChara[0]->status->movestate = -1;
			}else if (telopCount == 162){
				supportingChara[0]->status->movestate = 12;
				supportingChara[0]->status->screenX += 14;
				mainCharaMove[0] = 3;
			}else if (telopCount == 166){
				supportingChara[0]->status->movestate = 13;
				supportingChara[0]->status->screenX += 8;
				mainCharaMove[0] = 0;
			}else if (telopCount == 289){
				mainCharaMove[1] = 4;
				mainCharaMove[2] = 5;
				mainCharaMove[3] = 6;
			}
		}else{
			SpeechEnd = 0;
			tradeFlow = 12;
			telopCount = 0;
			waitCount = 293;
			if (bgms[0]) delete bgms[0];
			bgms[0] = NULL;
		}
	//お琴有りエンドロール
	}else if (tradeFlow == 12){
		if (waitCount == 1){
			sprintf(fileChar, "Bgms/Ending.wav");
			sprintf(fileIntroChar, "Bgms/Ending.txt");
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			bgms[0]->play(true);
		}
		if (punchPush > 0 && kickPush > 0 && consistentDifficulty == 6){
			mainCharaMove[0] = 7;
			mainCharaCount[0] = 128;
			supportingChara[0]->status->movestate = 14;
			supportingChara[0]->status->count = 128;
		}
		if (mainCharaCount[0] <= 0) mainCharaMove[0] = 0;
		if (supportingChara[0]->status->count <= 0) supportingChara[0]->status->movestate = 13;
	}else{
		DeleteObject(hbrush);
		hbrush = CreateSolidBrush(RGB(27, 63, 95));
		SelectObject(hdcThisScreen, hbrush);
		SelectObject(hdcThisScreen, GetStockObject(NULL_PEN));
		Rectangle(hdcThisScreen, 0, 80, 641, 401);
	}
	
	//描画
	if (tradeFlow >= 1 && tradeFlow < 7){
		bk->status->screenX = 320 - (backbmp.bmWidth / 2) + 128;
		bk->Draw(hdcThisScreen);
		for (int i = 0;i < chara.size();i++){
			chara[i]->status->screenX = 320 - (backbmp.bmWidth / 2) + 128 + chara[i]->status->x;
			chara[i]->Draw(hdcThisScreen);
		}
		for (int i = 0;i < supportingChara.size();i++){
			supportingChara[i]->State();
			supportingChara[i]->PaletteChange();
			if (i == 0){
				supportingChara[i]->SelectGraphic();
				supportingChara[i]->Draw(hdcThisScreen);
			}else if (i == 1){
				supportingChara[i]->SelectGraphic();
				supportingChara[i]->Draw(hdcThisScreen);
			}
		}
	
		for (int i = 0;i < partyChara.size();i++){
			int x, y;
			if (i < 4){
				x = 432 + i * 32 + mainCharaX[i];
				if (i % 2 == 0){
					y = 274 - i * 16;
				}else{
					y = 338 - i * 16;
				}
			}else if (i == 4){
				x = 304;
				y = 226;
			}else if (i == 5){
				x = 208;
				y = 306;
			}else if (i == 6){
				x = 272;
				y = 290;
			}else if (i == 7){
				x = 144;
				y = 322;
			}else if (i == 8){
				x = 80;
				y = 274;
			}else if (i == 9){
				x = 112;
				y = 226;
			}
			//静止
			if (mainCharaMove[i] == 0){
				partyChara[i]->PaletteChange();
				if (mainCharaDirec[i] == 0){		//左向き
					BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[i]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[i]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcBodyMask, 0, 0, SRCPAINT);
					BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcColoredBody, 0, 0, SRCAND);
				}else{		//右向き
					BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[i]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[i]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcThisScreen, x - 2, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcBodyMask, partyChara[i]->bodybmp.bmWidth - 17 * 2, 0, SRCPAINT);
					BitBlt(hdcThisScreen, x - 2, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcColoredBody, partyChara[i]->bodybmp.bmWidth - 17 * 2, 0, SRCAND);
				}
			//会話
			}else if (mainCharaMove[i] == 1){
				partyChara[i]->PaletteChange();
				if (mainCharaCount[i] == 0) mainCharaCount[i] = 14;
				if (mainCharaCount[i] >= 8){
					if (mainCharaDirec[i] == 0){		//左向き
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[i]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[i]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcBodyMask, 0, 0, SRCPAINT);
						BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcColoredBody, 0, 0, SRCAND);
					}else{		//右向き
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[i]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[i]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcThisScreen, x - 2, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcBodyMask, partyChara[i]->bodybmp.bmWidth - 17 * 2, 0, SRCPAINT);
						BitBlt(hdcThisScreen, x - 2, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcColoredBody, partyChara[i]->bodybmp.bmWidth - 17 * 2, 0, SRCAND);
					}
				}else{
					if (mainCharaDirec[i] == 0){		//左向き
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[i]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[i]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcBodyMask, 111 * 2, 0, SRCPAINT);
						BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcColoredBody, 111 * 2, 0, SRCAND);
					}else{		//右向き
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[i]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[i]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcThisScreen, x - 2, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcBodyMask, partyChara[i]->bodybmp.bmWidth - 128 * 2, 0, SRCPAINT);
						BitBlt(hdcThisScreen, x - 2, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcColoredBody, partyChara[i]->bodybmp.bmWidth - 128 * 2, 0, SRCAND);
					}
				}
			//歩行
			}else if (mainCharaMove[i] == 2){
				partyChara[thisChaNum[i]]->PaletteChange();
				if (mainCharaCount[i] < 8 || (mainCharaCount[i] >= 16 && mainCharaCount[i] < 24)){
					BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcThisScreen, x - 2, y + 16, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, partyChara[i]->bodybmp.bmWidth - 17 * 2, 0, SRCPAINT);
					BitBlt(hdcThisScreen, x - 2, y + 16, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, partyChara[i]->bodybmp.bmWidth - 17 * 2, 0, SRCAND);
				}else if (mainCharaCount[i] >= 8 && mainCharaCount[i] < 16){
					BitBlt(hdcThisScreen, x, y - 2, 16 * 2, 8 * 2, hdcFaceMask, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcThisScreen, x, y - 2, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcThisScreen, x - 2, y + 14, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, partyChara[i]->bodybmp.bmWidth - 34 * 2, 0, SRCPAINT);
					BitBlt(hdcThisScreen, x - 2, y + 14, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, partyChara[i]->bodybmp.bmWidth - 34 * 2, 0, SRCAND);
				}else if (mainCharaCount[i] >= 24 && mainCharaCount[i] < 32){
					BitBlt(hdcThisScreen, x, y - 2, 16 * 2, 8 * 2, hdcFaceMask, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcThisScreen, x, y - 2, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcThisScreen, x - 2, y + 14, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, partyChara[i]->bodybmp.bmWidth - 51 * 2, 0, SRCPAINT);
					BitBlt(hdcThisScreen, x - 2, y + 14, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, partyChara[i]->bodybmp.bmWidth - 51 * 2, 0, SRCAND);
				}
				if (mainCharaCount[i] == 0) mainCharaCount[i] = 32;
			}
			if (tradeFlow == 6) mainCharaX[i]++;
		}
		if (speechFinishOn){
			str = "＞";
			stcha[0]->Draw(hdcThisScreen, str, 192 + 192 * menuCursorX, 448);
		}
	}else if (tradeFlow >= 7){
		if (telopCount >= 0){
			bk->status->screenX = 0.0;
			bk->Draw(hdcThisScreen);
			for (int i = 0;i < chara.size();i++){
				chara[i]->status->screenX = 0.0 + chara[i]->status->x;
				chara[i]->Draw(hdcThisScreen);
			}
			for (int i = 0;i < 4;i++){
				int x, y;
				if (i < 4){
					x = 0 + i * 64 + mainCharaX[i];
				}
				if (i % 2 == 0){
					y = 242;
				}else{
					y = 226;
				}
				//静止
				if (mainCharaMove[i] == 0){
					partyChara[i]->PaletteChange();
					if (mainCharaDirec[i] == 0){		//左向き
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[i]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[i]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcBodyMask, 0, 0, SRCPAINT);
						BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcColoredBody, 0, 0, SRCAND);
					}else{		//右向き
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[i]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[i]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcThisScreen, x - 2, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcBodyMask, partyChara[i]->bodybmp.bmWidth - 17 * 2, 0, SRCPAINT);
						BitBlt(hdcThisScreen, x - 2, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcColoredBody, partyChara[i]->bodybmp.bmWidth - 17 * 2, 0, SRCAND);
					}
				//会話
				}else if (mainCharaMove[i] == 1){
					partyChara[i]->PaletteChange();
					if (mainCharaCount[i] == 0) mainCharaCount[i] = 14;
					if (mainCharaCount[i] >= 8){
						if (mainCharaDirec[i] == 0){		//左向き
							BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[i]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[i]->status->face * 2 * 8, SRCAND);
							BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcBodyMask, 0, 0, SRCPAINT);
							BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcColoredBody, 0, 0, SRCAND);
						}else{		//右向き
							BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[i]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[i]->status->face * 2 * 8, SRCAND);
							BitBlt(hdcThisScreen, x - 2, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcBodyMask, partyChara[i]->bodybmp.bmWidth - 17 * 2, 0, SRCPAINT);
							BitBlt(hdcThisScreen, x - 2, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcColoredBody, partyChara[i]->bodybmp.bmWidth - 17 * 2, 0, SRCAND);
						}
					}else{
						if (mainCharaDirec[i] == 0){		//左向き
							BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[i]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[i]->status->face * 2 * 8, SRCAND);
							BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcBodyMask, 111 * 2, 0, SRCPAINT);
							BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcColoredBody, 111 * 2, 0, SRCAND);
						}else{		//右向き
							BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[i]->status->face * 2 * 8, SRCPAINT);
							BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[i]->status->face * 2 * 8, SRCAND);
							BitBlt(hdcThisScreen, x - 2, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcBodyMask, partyChara[i]->bodybmp.bmWidth - 128 * 2, 0, SRCPAINT);
							BitBlt(hdcThisScreen, x - 2, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcColoredBody, partyChara[i]->bodybmp.bmWidth - 128 * 2, 0, SRCAND);
						}
					}
				//歩行
				}else if (mainCharaMove[i] == 2){
					partyChara[thisChaNum[i]]->PaletteChange();
					if (mainCharaCount[i] < 8 || (mainCharaCount[i] >= 16 && mainCharaCount[i] < 24)){
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcThisScreen, x - 2, y + 16, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, partyChara[i]->bodybmp.bmWidth - 17 * 2, 0, SRCPAINT);
						BitBlt(hdcThisScreen, x - 2, y + 16, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, partyChara[i]->bodybmp.bmWidth - 17 * 2, 0, SRCAND);
					}else if (mainCharaCount[i] >= 8 && mainCharaCount[i] < 16){
						BitBlt(hdcThisScreen, x, y - 2, 16 * 2, 8 * 2, hdcFaceMask, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcThisScreen, x, y - 2, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcThisScreen, x - 2, y + 14, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, partyChara[i]->bodybmp.bmWidth - 34 * 2, 0, SRCPAINT);
						BitBlt(hdcThisScreen, x - 2, y + 14, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, partyChara[i]->bodybmp.bmWidth - 34 * 2, 0, SRCAND);
					}else if (mainCharaCount[i] >= 24 && mainCharaCount[i] < 32){
						BitBlt(hdcThisScreen, x, y - 2, 16 * 2, 8 * 2, hdcFaceMask, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcThisScreen, x, y - 2, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, partyChara[i]->facebmp.bmWidth - 16 * 2, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcThisScreen, x - 2, y + 14, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, partyChara[i]->bodybmp.bmWidth - 51 * 2, 0, SRCPAINT);
						BitBlt(hdcThisScreen, x - 2, y + 14, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, partyChara[i]->bodybmp.bmWidth - 51 * 2, 0, SRCAND);
					}
					if (mainCharaCount[i] == 0) mainCharaCount[i] = 32;
				//目閉じ
				}else if (mainCharaMove[i] == 3){
					partyChara[i]->PaletteChange();
					BitBlt(hdcThisScreen, x, y, 17 * 2, 32 * 2, partyChara[i]->hdcBodyMask, 94 * 2, 960 * 2, SRCPAINT);
					BitBlt(hdcThisScreen, x, y, 17 * 2, 32 * 2, partyChara[i]->hdcColoredBody, 94 * 2, 960 * 2, SRCAND);
				//鼻血
				}else if (mainCharaMove[i] == 4){
					partyChara[i]->PaletteChange();
					BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[i]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[i]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcBodyMask, 111 * 2, 942 * 2, SRCPAINT);
					BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcColoredBody, 111 * 2, 942 * 2, SRCAND);
				//口開け
				}else if (mainCharaMove[i] == 5){
					partyChara[i]->PaletteChange();
					BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[i]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[i]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcBodyMask, 111 * 2, 966 * 2, SRCPAINT);
					BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcColoredBody, 111 * 2, 966 * 2, SRCAND);
				//ダウン
				}else if (mainCharaMove[i] == 6){
					partyChara[i]->PaletteChange();
					BitBlt(hdcThisScreen, x + 48, y + 32, 8 * 2, 8 * 2, hdcFaceMask, 56 * 2, partyChara[i]->status->face * 2 * 8, SRCPAINT);
					BitBlt(hdcThisScreen, x + 48, y + 32, 8 * 2, 8 * 2, fcBoss->hdcColoredFace, 56 * 2, partyChara[i]->status->face * 2 * 8, SRCAND);
					BitBlt(hdcThisScreen, x, y + 32, 32 * 2, 16 * 2, partyChara[i]->hdcBodyMask, 0, 208 * 2, SRCPAINT);
					BitBlt(hdcThisScreen, x, y + 32, 32 * 2, 16 * 2, partyChara[i]->hdcColoredBody, 0, 208 * 2, SRCAND);
				//バイブレーション
				}else if (mainCharaMove[i] == 7){
					partyChara[i]->PaletteChange();
					if (mainCharaCount[i] % 8 == 0 || mainCharaCount[i] % 8 == 7 || mainCharaCount[i] % 8 == 6 || mainCharaCount[i] % 8 == 5){
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[i]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[i]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcBodyMask, 111 * 2, 1126 * 2, SRCPAINT);
						BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcColoredBody, 111 * 2, 1126 * 2, SRCAND);
					}else{
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[i]->status->face * 2 * 8, SRCPAINT);
						BitBlt(hdcThisScreen, x, y, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[i]->status->face * 2 * 8, SRCAND);
						BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcBodyMask, 0, 0, SRCPAINT);
						BitBlt(hdcThisScreen, x, y + 16, 17 * 2, 24 * 2, partyChara[i]->hdcColoredBody, 0, 0, SRCAND);
					}
				}
				if (tradeFlow == 7) mainCharaX[i]++;
			}
		}
		if (tradeFlow == 10) supportingChara[0]->status->screenX++;
		if (tradeFlow > 8){
			supportingChara[0]->State();
			supportingChara[0]->SelectGraphic();
			supportingChara[0]->Draw(hdcThisScreen);
		}
		if (tradeFlow == 7 || tradeFlow == 10 || tradeFlow == 11) telopCount++;
	}
	//エンディングテロップ中は背景を暗く
	if (telopCount >= 0 && tradeFlow > 0){
		int alphaOK = 0;
		if (tradeFlow == 4 || tradeFlow == 8 || tradeFlow == 12){
			if (waitCount > 64 && waitCount <= 128 && telopCount < 192 * 42){
				BLENDFUNCTION blendF = {AC_SRC_OVER, 0, 191 + (waitCount - 64)};
				alphaOK = AlphaBlend(
					hdcSurface, 0, 0, 640, 480,
					hdcThisScreen, 0, 0, 640, 480,
					blendF
				);
			}else if (waitCount <= 64 && telopCount < 192 * 42){
				BLENDFUNCTION blendF = {AC_SRC_OVER, 0, 191};
				alphaOK = AlphaBlend(
					hdcSurface, 0, 0, 640, 480,
					hdcThisScreen, 0, 0, 640, 480,
					blendF
				);
			}else if (waitCount <= 64 && telopCount < 192 * 42 + 63){
				BLENDFUNCTION blendF = {AC_SRC_OVER, 0, 191 + telopCount - 192 * 42};
				alphaOK = AlphaBlend(
					hdcSurface, 0, 0, 640, 480,
					hdcThisScreen, 0, 0, 640, 480,
					blendF
				);
			}
		}
		if (!alphaOK){
			BitBlt(hdcSurface, 0, 0, 640, 480, hdcThisScreen, 0, 0, SRCCOPY);
		}
	}
	//エンディングテロップ
	if (tradeFlow == 4 || tradeFlow == 8 || tradeFlow == 12){
		if (waitCount <= 1){
			//中文字
			DeleteObject(hFont);
			lfFont.lfHeight = 30;
			lfFont.lfWidth = 15;
			lfFont.lfEscapement = 2700;
			lfFont.lfOrientation = 0;
			lfFont.lfWeight = FW_BOLD;
			lfFont.lfItalic = FALSE;
			lfFont.lfUnderline = FALSE;
			lfFont.lfStrikeOut = FALSE; 
			lfFont.lfCharSet = SHIFTJIS_CHARSET;
			lfFont.lfOutPrecision = OUT_DEFAULT_PRECIS;
			lfFont.lfClipPrecision = CLIP_DEFAULT_PRECIS;
			lfFont.lfQuality = DEFAULT_QUALITY;
			lfFont.lfPitchAndFamily = 0;
			strcpy(lfFont.lfFaceName, "@ＭＳ 明朝");
			hFont = CreateFontIndirect(&lfFont);
			SelectObject(hdcSurface, hFont);
			SetBkMode(hdcSurface, TRANSPARENT);
			SetTextColor(hdcSurface, RGB(255, 255, 255));
			if (telopCount >= 192 * 1 && telopCount < 192 * 2){
				str = "くに政";
				TextOut(hdcSurface, 370, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 2 && telopCount < 192 * 3){
				str = "りき五郎";
				TextOut(hdcSurface, 370, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 3 && telopCount < 192 * 4){
				str = "お琴";
				TextOut(hdcSurface, 370, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 4 && telopCount < 192 * 5){
				str = "つる松";
				TextOut(hdcSurface, 370, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 5 && telopCount < 192 * 6){
				str = "三次郎";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "伊之吉";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 6 && telopCount < 192 * 7){
				str = "辰一";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "辰二";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 7 && telopCount < 192 * 8){
				str = "弥五郎";
				TextOut(hdcSurface, 370, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 8 && telopCount < 192 * 9){
				str = "甚六";
				TextOut(hdcSurface, 370, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 9 && telopCount < 192 * 10){
				str = "平七";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "金助";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 10 && telopCount < 192 * 11){
				str = "ため吉";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "藤次郎";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 11 && telopCount < 192 * 12){
				str = "勘四郎";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "斎兵衛";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 12 && telopCount < 192 * 13){
				str = "槙之助";
				TextOut(hdcSurface, 498, 128, (LPCTSTR)str.c_str(), str.size());
				str = "玄蔵";
				TextOut(hdcSurface, 370, 128, (LPCTSTR)str.c_str(), str.size());
				str = "裕七";
				TextOut(hdcSurface, 242, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 13 && telopCount < 192 * 14){
				str = "雁次";
				TextOut(hdcSurface, 498, 128, (LPCTSTR)str.c_str(), str.size());
				str = "半作";
				TextOut(hdcSurface, 370, 128, (LPCTSTR)str.c_str(), str.size());
				str = "与之助";
				TextOut(hdcSurface, 242, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 14 && telopCount < 192 * 15){
				str = "権作";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "銀八";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 15 && telopCount < 192 * 16){
				str = "吉衛門";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "定助";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 16 && telopCount < 192 * 17){
				str = "仁左衛門";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "半四郎";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 17 && telopCount < 192 * 18){
				str = "一兵衛";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "六兵衛";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 18 && telopCount < 192 * 19){
				str = "じょにー";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "らふぁえる";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 19 && telopCount < 192 * 20){
				str = "磯衛門";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "仙衛門";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 20 && telopCount < 192 * 21){
				str = "庄作";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "郷兵衛";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 21 && telopCount < 192 * 22){
				str = "寅太郎";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "寅次郎";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 22 && telopCount < 192 * 23){
				str = "朝宗";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "陽順";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 23 && telopCount < 192 * 24){
				str = "鎌助";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "牟平";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 24 && telopCount < 192 * 25){
				str = "田吾八";
				TextOut(hdcSurface, 498, 128, (LPCTSTR)str.c_str(), str.size());
				str = "ねず政";
				TextOut(hdcSurface, 370, 128, (LPCTSTR)str.c_str(), str.size());
				str = "かるろす";
				TextOut(hdcSurface, 242, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 25 && telopCount < 192 * 26){
				str = "友情出演";
				TextOut(hdcSurface, 528, 128, (LPCTSTR)str.c_str(), str.size());
				str = "へいるまん";
				TextOut(hdcSurface, 498, 128, (LPCTSTR)str.c_str(), str.size());
				str = "らおちぇん";
				TextOut(hdcSurface, 370, 128, (LPCTSTR)str.c_str(), str.size());
				str = "もるどふ";
				TextOut(hdcSurface, 242, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 26 && telopCount < 192 * 27){
				str = "まいける";
				TextOut(hdcSurface, 498, 128, (LPCTSTR)str.c_str(), str.size());
				str = "ぶれいく";
				TextOut(hdcSurface, 370, 128, (LPCTSTR)str.c_str(), str.size());
				str = "じゃがー";
				TextOut(hdcSurface, 242, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 27 && telopCount < 192 * 28){
				str = "きらうえ";
				TextOut(hdcSurface, 498, 128, (LPCTSTR)str.c_str(), str.size());
				str = "へっど";
				TextOut(hdcSurface, 370, 128, (LPCTSTR)str.c_str(), str.size());
				str = "ほふまん";
				TextOut(hdcSurface, 242, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 28 && telopCount < 192 * 29){
				str = "お美津";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "お紋";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 30 && telopCount < 192 * 31){
				str = "虎蔵";
				TextOut(hdcSurface, 370, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 31 && telopCount < 192 * 32){
				str = "浅次郎";
				TextOut(hdcSurface, 370, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 32 && telopCount < 192 * 33){
				str = "重吉";
				TextOut(hdcSurface, 370, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 33 && telopCount < 192 * 34){
				str = "時平";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "三吉";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 34 && telopCount < 192 * 35){
				str = "小二郎";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "仇六";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 35 && telopCount < 192 * 36){
				str = "杉猿";
				TextOut(hdcSurface, 434, 128, (LPCTSTR)str.c_str(), str.size());
				str = "富吉";
				TextOut(hdcSurface, 306, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 36 && telopCount < 192 * 37){
				str = "お彩";
				TextOut(hdcSurface, 498, 128, (LPCTSTR)str.c_str(), str.size());
				str = "柚子音";
				TextOut(hdcSurface, 370, 128, (LPCTSTR)str.c_str(), str.size());
				str = "善兵衛";
				TextOut(hdcSurface, 242, 128, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 38 && telopCount < 192 * 40){
				int height;
				if (telopCount < 192 * 38 + 40) height = 1 + (telopCount - 192 * 38) * 3 / 8;
				else height = 15;
				DeleteObject(hFont);
				lfFont.lfHeight = 30;
				lfFont.lfWidth = height;
				lfFont.lfEscapement = 2700;
				lfFont.lfOrientation = 0;
				lfFont.lfWeight = FW_BOLD;
				lfFont.lfItalic = FALSE;
				lfFont.lfUnderline = FALSE;
				lfFont.lfStrikeOut = FALSE; 
				lfFont.lfCharSet = SHIFTJIS_CHARSET;
				lfFont.lfOutPrecision = OUT_DEFAULT_PRECIS;
				lfFont.lfClipPrecision = CLIP_DEFAULT_PRECIS;
				lfFont.lfQuality = DEFAULT_QUALITY;
				lfFont.lfPitchAndFamily = 0;
				strcpy(lfFont.lfFaceName, "@ＭＳ 明朝");
				hFont = CreateFontIndirect(&lfFont);
				SelectObject(hdcSurface, hFont);
				str = "文蔵";
				TextOut(hdcSurface, 370, 320 - height * 192 / 15, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 40 && telopCount < 192 * 42){
				int height;
				int width;
				if (telopCount < 192 * 40 + 120) height = 1 + (telopCount - 192 * 40) * 3 / 24;
				else height = 15;
				width = height * 2;
				DeleteObject(hFont);
				lfFont.lfHeight = width;
				lfFont.lfWidth = height;
				lfFont.lfEscapement = 2700;
				lfFont.lfOrientation = 0;
				lfFont.lfWeight = FW_BOLD;
				lfFont.lfItalic = FALSE;
				lfFont.lfUnderline = FALSE;
				lfFont.lfStrikeOut = FALSE; 
				lfFont.lfCharSet = SHIFTJIS_CHARSET;
				lfFont.lfOutPrecision = OUT_DEFAULT_PRECIS;
				lfFont.lfClipPrecision = CLIP_DEFAULT_PRECIS;
				lfFont.lfQuality = DEFAULT_QUALITY;
				lfFont.lfPitchAndFamily = 0;
				strcpy(lfFont.lfFaceName, "@ＭＳ 明朝");
				hFont = CreateFontIndirect(&lfFont);
				SelectObject(hdcSurface, hFont);
				str = "特別出演";
				TextOut(hdcSurface, 332 + width * 68 / 30, 224 - height * 192 / 30, (LPCTSTR)str.c_str(), str.size());
				str = "晃之介";
				TextOut(hdcSurface, 326 + width * 44 / 30, 224 - height * 192 / 30, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 43 && telopCount < 192 * 44){
				str = "ＳＴＡＦＦ";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 280 + menuX, 432);
			}else if (telopCount >= 192 * 44 + 224 * 0 + 32 && telopCount < 192 * 44 + 224 * 1){
				str = "ＰＲＯＧＲＡＭＭＥＤ　ＢＹ";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 216 + menuX, 416);
			}else if (telopCount >= 192 * 44 + 224 * 1 + 32 && telopCount < 192 * 44 + 224 * 2){
				str = "ＤＥＳＩＧＮ　ＡＲＲＡＮＧＥＤ　ＢＹ";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 176 + menuX, 416);
			}else if (telopCount >= 192 * 44 + 224 * 2 + 32 && telopCount < 192 * 44 + 224 * 3){
				str = "ＭＵＳＩＣ　ＡＲＲＡＮＧＥＤ　ＢＹ";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 184 + menuX, 416);
			}else if (telopCount >= 192 * 44 + 224 * 3 + 32 && telopCount < 192 * 44 + 224 * 4){
				str = "Ｓ．Ｅ．　ＡＲＲＡＮＧＥＤ　ＢＹ";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 192 + menuX, 416);
			}else if (telopCount >= 192 * 44 + 224 * 4 + 32 && telopCount < 192 * 44 + 224 * 5){
				str = "ＳＰＥＣＩＡＬ　ＴＨＡＮＫＳ";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 208 + menuX, 416);
			}else if (telopCount >= 192 * 44 + 224 * 5 + 32 && telopCount < 192 * 44 + 224 * 6){
				str = "ＳＰＥＣＩＡＬ　ＴＨＡＮＫＳ";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 208 + menuX, 416);
			}else if (telopCount >= 192 * 44 + 224 * 6 + 32 && telopCount < 192 * 44 + 224 * 7){
				str = "ＳＰＥＣＩＡＬ　ＴＨＡＮＫＳ";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 208 + menuX, 416);
			}else if (telopCount >= 192 * 44 + 224 * 7 + 32 && telopCount < 192 * 44 + 224 * 8){
				str = "ＳＰＥＣＩＡＬ　ＴＨＡＮＫＳ";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 208 + menuX, 416);
			}else if (telopCount >= 192 * 44 + 224 * 8 + 32 && telopCount < 192 * 44 + 224 * 9){
				str = "ＳＰＥＣＩＡＬ　ＴＨＡＮＫＳ";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 208 + menuX, 416);
			}else if (telopCount >= 192 * 44 + 224 * 9 + 32 && telopCount < 192 * 44 + 224 * 10){
				str = "ＴＯＴＡＬ　ＭＡＮＡＧＥＤ　ＢＹ";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 192 + menuX, 416);
			}else if (telopCount >= 192 * 44 + 224 * 10 + 32 && telopCount < 192 * 44 + 224 * 11){
				str = "ＡＬＬ　ＲＥＳＰＥＣＴ　ＦＯＲ　ＴＥＣＨＮＯＳ　ＳＴＡＦＦ";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 88 + menuX, 432);
			}else if (telopCount >= 192 * 44 + 224 * 11 + 32 && telopCount < 192 * 44 + 224 * 15){
				str = "おわり心";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 288 + menuX, 432);
			}else if (telopCount >= 192 * 44 + 224 * 16){
				if (solitaryOn && consistentDifficulty == 6){
					if (mesNum == 0) str = "まっはきっくで　れんぞく３０にんたおせ！";
					else if (mesNum == 1) str = "まっはぱんちで　１ぷんいないに１０にんたおせ！";
					else if (mesNum == 2) str = "せんぷうきゃくを　１ぷんいないに２０ぱつあてろ！";
					else if (mesNum == 3) str = "どすすぺしゃるで　５０にんたおせ！";
					else if (mesNum == 4) str = "ずつきすぺしゃるを　ぼうぎょされずに３０ぱつあてろ！";
					else if (mesNum == 5) str = "１ぷんいないに　ぶきなしで　やまだのじゅつ５０かい！";
					else if (mesNum == 6) str = "ばくだんぱんちを　とぎれず１０ぱつあてろ！";
					else if (mesNum == 7) str = "おーらぱんちを　ＭＡＸでどうじに４にんにあてろ！";
					else if (mesNum == 8) str = "だぶるちょっぷを　おきあがるまでに５はつあてろ！";
					else if (mesNum == 9) str = "まっはたたきで　すべてのぶきをつかっててきをたおせ！";
					else if (mesNum == 10) str = "びっぐばんぐで　とーたる３０００だめーじ！";
					else if (mesNum == 11) str = "にんげんどりるで　１ぷんいないに５００だめーじ！";
					else if (mesNum == 12) str = "はいぱーがーどを　くうちゅうで　れんぞく２０かい！";
					else if (mesNum == 13) str = "だぶるぎょらいを　ちじょうで　１ぷんいないに５かい！";
				}else if (solitaryOn && consistentDifficulty == 5){
					str = "おみごと！　このいきおいでちょむずもひとりでくりあだ！";
				}else if (solitaryOn && consistentDifficulty == 4){
					str = "さすが…！　だがまだうえがある…きみならきっとやれる！";
				}else if (solitaryOn && consistentDifficulty >= 3){
					str = "よくぞひとりで！　つぎはもっとむずかしくしてみよう！";
				}else if (consistentDifficulty == 6){
					str = "すばらしい…！　さらにもっとうえをめざしてみてくれ！";
				}else if (consistentDifficulty >= 5){
					str = "なかまをつれずに　ひとりだけでくりあしてみよう！";
				}else if (consistentDifficulty == 4){
					str = "なかなかやるね！";
				}else if (consistentDifficulty >= 3){
					str = "なまえに　こがねむし　といれてみよう！";
				}else{
					str = "なまえに　いいかんじ　といれてみよう！";
				}
				ststcha[stg->colorType]->Draw(hdcSurface, str, 96 + menuX, 416);
			}
			//大文字
			DeleteObject(hFont);
			lfFont.lfHeight = 40;
			lfFont.lfWidth = 20;
			lfFont.lfEscapement = 2700;
			lfFont.lfOrientation = 0;
			lfFont.lfWeight = FW_BOLD;
			lfFont.lfItalic = FALSE;
			lfFont.lfUnderline = FALSE;
			lfFont.lfStrikeOut = FALSE; 
			lfFont.lfCharSet = SHIFTJIS_CHARSET;
			lfFont.lfOutPrecision = OUT_DEFAULT_PRECIS;
			lfFont.lfClipPrecision = CLIP_DEFAULT_PRECIS;
			lfFont.lfQuality = DEFAULT_QUALITY;
			lfFont.lfPitchAndFamily = 0;
			strcpy(lfFont.lfFaceName, "@ＭＳ 明朝");
			hFont = CreateFontIndirect(&lfFont);
			SelectObject(hdcSurface, hFont);
			if (telopCount < 192){
				str = "出演";
				TextOut(hdcSurface, 340, 192, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 1 + 1 && telopCount < 192 * 2){
				str = "くにお";
				TextOut(hdcSurface, 340, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 2 + 1 && telopCount < 192 * 3){
				str = "鮫島　力";
				TextOut(hdcSurface, 340, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 3 + 1 && telopCount < 192 * 4){
				str = "長谷部和美";
				TextOut(hdcSurface, 340, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 4 + 1 && telopCount < 192 * 5){
				str = "園川　薫";
				TextOut(hdcSurface, 340, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 5 + 1 && telopCount < 192 * 6){
				str = "姿三十朗";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "七瀬　遥";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 6 + 1 && telopCount < 192 * 7){
				str = "服部竜一";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "服部竜二";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 7 + 1 && telopCount < 192 * 8){
				str = "五代　奨";
				TextOut(hdcSurface, 340, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 8 + 1 && telopCount < 192 * 9){
				str = "鬼塚　崇";
				TextOut(hdcSurface, 340, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 9 + 1 && telopCount < 192 * 10){
				str = "小林政男";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "望月　駿";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 10 + 1 && telopCount < 192 * 11){
				str = "平　清文";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "木下　忠";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 11 + 1 && telopCount < 192 * 12){
				str = "五月女光";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "鷲尾修二";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 12 + 1 && telopCount < 192 * 13){
				str = "鷹峰　昇";
				TextOut(hdcSurface, 468, 160, (LPCTSTR)str.c_str(), str.size());
				str = "森本健一";
				TextOut(hdcSurface, 340, 160, (LPCTSTR)str.c_str(), str.size());
				str = "一条隼人";
				TextOut(hdcSurface, 212, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 13 + 1 && telopCount < 192 * 14){
				str = "前田　享";
				TextOut(hdcSurface, 468, 160, (LPCTSTR)str.c_str(), str.size());
				str = "清水浩一";
				TextOut(hdcSurface, 340, 160, (LPCTSTR)str.c_str(), str.size());
				str = "吉野光明";
				TextOut(hdcSurface, 212, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 14 + 1 && telopCount < 192 * 15){
				str = "西村成孝";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "沢口靖夫";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 15 + 1 && telopCount < 192 * 16){
				str = "早坂良麻";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "音無京助";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 16 + 1 && telopCount < 192 * 17){
				str = "松戸恭介";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "根立勝通";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 17 + 1 && telopCount < 192 * 18){
				str = "上条恒男";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "山本憲之";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 18 + 1 && telopCount < 192 * 19){
				str = "ジョニー";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "ラファエル";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 19 + 1 && telopCount < 192 * 20){
				str = "姫山草一朗";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "海老原正樹";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 20 + 1 && telopCount < 192 * 21){
				str = "水沢　葵";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "大熊大三郎";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 21 + 1 && telopCount < 192 * 22){
				str = "牙虎会虎一";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "牙虎会虎二";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 22 + 1 && telopCount < 192 * 23){
				str = "仲村渠恒遠";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "頼経貴之";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 23 + 1 && telopCount < 192 * 24){
				str = "宇賀神輝昭";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "海付良二";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 24 + 1 && telopCount < 192 * 25){
				str = "岩壁　誠";
				TextOut(hdcSurface, 468, 160, (LPCTSTR)str.c_str(), str.size());
				str = "佐治将吾";
				TextOut(hdcSurface, 340, 160, (LPCTSTR)str.c_str(), str.size());
				str = "カルロス";
				TextOut(hdcSurface, 212, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 25 + 1 && telopCount < 192 * 26){
				str = "ヘイルマン";
				TextOut(hdcSurface, 468, 160, (LPCTSTR)str.c_str(), str.size());
				str = "ラオチェン";
				TextOut(hdcSurface, 340, 160, (LPCTSTR)str.c_str(), str.size());
				str = "モルドフ";
				TextOut(hdcSurface, 212, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 26 + 1 && telopCount < 192 * 27){
				str = "マイケル";
				TextOut(hdcSurface, 468, 160, (LPCTSTR)str.c_str(), str.size());
				str = "ブレイク";
				TextOut(hdcSurface, 340, 160, (LPCTSTR)str.c_str(), str.size());
				str = "ジャガー";
				TextOut(hdcSurface, 212, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 27 + 1 && telopCount < 192 * 28){
				str = "きらうえ";
				TextOut(hdcSurface, 468, 160, (LPCTSTR)str.c_str(), str.size());
				str = "へっど";
				TextOut(hdcSurface, 340, 160, (LPCTSTR)str.c_str(), str.size());
				str = "ホフマン";
				TextOut(hdcSurface, 212, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 28 + 1 && telopCount < 192 * 29){
				str = "島田真美";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "藍原　静";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 30 + 1 && telopCount < 192 * 31){
				str = "熊田重蔵";
				TextOut(hdcSurface, 340, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 31 + 1 && telopCount < 192 * 32){
				str = "藤堂　護";
				TextOut(hdcSurface, 340, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 32 + 1 && telopCount < 192 * 33){
				str = "山田大樹";
				TextOut(hdcSurface, 340, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 33 + 1 && telopCount < 192 * 34){
				str = "速水武士";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "海老沼宗希";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 34 + 1 && telopCount < 192 * 35){
				str = "紫小次朗";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "風丘四郎";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 35 + 1 && telopCount < 192 * 36){
				str = "柘植雷二";
				TextOut(hdcSurface, 404, 160, (LPCTSTR)str.c_str(), str.size());
				str = "火間田翔";
				TextOut(hdcSurface, 276, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 36 + 1 && telopCount < 192 * 37){
				str = "桃園里美";
				TextOut(hdcSurface, 468, 160, (LPCTSTR)str.c_str(), str.size());
				str = "霧島裕子";
				TextOut(hdcSurface, 340, 160, (LPCTSTR)str.c_str(), str.size());
				str = "村瀬謙三";
				TextOut(hdcSurface, 212, 160, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 38 && telopCount < 192 * 40){
				int height;
				if (telopCount < 192 * 38 + 40) height = 1 + (telopCount - 192 * 38) / 2;
				else height = 20;
				DeleteObject(hFont);
				lfFont.lfHeight = 40;
				lfFont.lfWidth = height;
				lfFont.lfEscapement = 2700;
				lfFont.lfOrientation = 0;
				lfFont.lfWeight = FW_BOLD;
				lfFont.lfItalic = FALSE;
				lfFont.lfUnderline = FALSE;
				lfFont.lfStrikeOut = FALSE; 
				lfFont.lfCharSet = SHIFTJIS_CHARSET;
				lfFont.lfOutPrecision = OUT_DEFAULT_PRECIS;
				lfFont.lfClipPrecision = CLIP_DEFAULT_PRECIS;
				lfFont.lfQuality = DEFAULT_QUALITY;
				lfFont.lfPitchAndFamily = 0;
				strcpy(lfFont.lfFaceName, "@ＭＳ 明朝");
				hFont = CreateFontIndirect(&lfFont);
				SelectObject(hdcSurface, hFont);
				str = "豪田　剛";
				TextOut(hdcSurface, 340, 320 - height * 8, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 40 && telopCount < 192 * 42){
				int height;
				int width;
				if (telopCount < 192 * 40 + 120) height = 1 + (telopCount - 192 * 40) / 6;
				else height = 20;
				width = height * 2;
				DeleteObject(hFont);
				lfFont.lfHeight = width;
				lfFont.lfWidth = height;
				lfFont.lfEscapement = 2700;
				lfFont.lfOrientation = 0;
				lfFont.lfWeight = FW_BOLD;
				lfFont.lfItalic = FALSE;
				lfFont.lfUnderline = FALSE;
				lfFont.lfStrikeOut = FALSE; 
				lfFont.lfCharSet = SHIFTJIS_CHARSET;
				lfFont.lfOutPrecision = OUT_DEFAULT_PRECIS;
				lfFont.lfClipPrecision = CLIP_DEFAULT_PRECIS;
				lfFont.lfQuality = DEFAULT_QUALITY;
				lfFont.lfPitchAndFamily = 0;
				strcpy(lfFont.lfFaceName, "@ＭＳ 明朝");
				hFont = CreateFontIndirect(&lfFont);
				SelectObject(hdcSurface, hFont);
				str = "藤堂晃之介";
				TextOut(hdcSurface, 320 + height * 1, 240 - height * 4, (LPCTSTR)str.c_str(), str.size());
			}else if (telopCount >= 192 * 44 + 224 * 0 + 32 + 1 && telopCount < 192 * 44 + 224 * 1){
				str = "きょるかん";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 280 + menuX, 448);
			}else if (telopCount >= 192 * 44 + 224 * 1 + 32 + 1 && telopCount < 192 * 44 + 224 * 2){
				str = "きょるかん";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 280 + menuX, 448);
			}else if (telopCount >= 192 * 44 + 224 * 2 + 32 + 1 && telopCount < 192 * 44 + 224 * 3){
				str = "きょるかん";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 280 + menuX, 448);
			}else if (telopCount >= 192 * 44 + 224 * 3 + 32 + 1 && telopCount < 192 * 44 + 224 * 4){
				str = "きょるかん";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 280 + menuX, 448);
			}else if (telopCount >= 192 * 44 + 224 * 4 + 32 + 1 && telopCount < 192 * 44 + 224 * 5){
				str = "いしだふう　さん";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 248 + menuX, 448);
			}else if (telopCount >= 192 * 44 + 224 * 5 + 32 + 1 && telopCount < 192 * 44 + 224 * 6){
				str = "ＭＲ．Ｘ　さん";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 264 + menuX, 448);
			}else if (telopCount >= 192 * 44 + 224 * 6 + 32 + 1 && telopCount < 192 * 44 + 224 * 7){
				str = "ＡＦＲＯ　さん";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 264 + menuX, 448);
			}else if (telopCount >= 192 * 44 + 224 * 7 + 32 + 1 && telopCount < 192 * 44 + 224 * 8){
				str = "すぎのもと　さん";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 248 + menuX, 448);
			}else if (telopCount >= 192 * 44 + 224 * 8 + 32 + 1 && telopCount < 192 * 44 + 224 * 9){
				str = "おうえんしてくれた　みなさん心";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 200 + menuX, 448);
			}else if (telopCount >= 192 * 44 + 224 * 9 + 32 + 1 && telopCount < 192 * 44 + 224 * 10){
				str = "きょるかん";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 280 + menuX, 448);
				rnd = (int)(rand() * 84 / (1.0 + RAND_MAX));
			}
			if (telopCount >= 192 * 44 + 224 * 16){
				if (consistentDifficulty == 6 && tempDifEndMax == 0){
					str = "かくしきゃら　ぜんいんがとうじょうするぞ！";
				}else if (consistentDifficulty == 5 && tempDifEndMax == 0){
					str = "かざおか　ひまだ　むらさき　いわかべ　さじ　がでるぞ！";
				}else if (consistentDifficulty == 4 && tempDifEndMax == 0){
					str = "ひまだ　むらさき　いわかべ　さじ　がでるようになったぞ！";
				}else if (consistentDifficulty == 3 && tempDifEndMax == 0){
					str = "むらさき　いわかべ　さじ　がでるようになったぞ！";
				}else if (consistentDifficulty == 2 && tempDifEndMax == 0){
					str = "いわかべ　さじ　がとうじょうするようになったぞ！";
				}else if (consistentDifficulty == 1 && tempDifEndMax == 0){
					str = "さじ　がとうじょうするようになったぞ！";
				}else if (consistentDifficulty == 6 && tempDifEndMax == 1){
					str = "つげ　かざおか　ひまだ　むらさき　いわかべ　がでるぞ！";
				}else if (consistentDifficulty == 5 && tempDifEndMax == 1){
					str = "かざおか　ひまだ　むらさき　いわかべ　がでるようになったぞ！";
				}else if (consistentDifficulty == 4 && tempDifEndMax == 1){
					str = "ひまだ　むらさき　いわかべ　がでるようになったぞ！";
				}else if (consistentDifficulty == 3 && tempDifEndMax == 1){
					str = "むらさき　いわかべ　がでるようになったぞ！";
				}else if (consistentDifficulty == 2 && tempDifEndMax == 1){
					str = "いわかべ　がとうじょうするようになったぞ！";
				}else if (consistentDifficulty == 6 && tempDifEndMax == 2){
					str = "つげ　かざおか　ひまだ　むらさき　がでるようになったぞ！";
				}else if (consistentDifficulty == 5 && tempDifEndMax == 2){
					str = "かざおか　ひまだ　むらさき　がでるようになったぞ！";
				}else if (consistentDifficulty == 4 && tempDifEndMax == 2){
					str = "ひまだ　むらさき　がでるようになったぞ！";
				}else if (consistentDifficulty == 3 && tempDifEndMax == 2){
					str = "むらさき　がとうじょうするようになったぞ！";
				}else if (consistentDifficulty == 6 && tempDifEndMax == 3){
					str = "つげ　かざおか　ひまだ　がでるようになったぞ！";
				}else if (consistentDifficulty == 5 && tempDifEndMax == 3){
					str = "かざおか　ひまだ　がでるようになったぞ！";
				}else if (consistentDifficulty == 4 && tempDifEndMax == 3){
					str = "ひまだ　がとうじょうするようになったぞ！";
				}else if (consistentDifficulty == 6 && tempDifEndMax == 4){
					str = "つげ　かざおか　がとうじょうするようになったぞ！";
				}else if (consistentDifficulty == 5 && tempDifEndMax == 4){
					str = "かざおか　がとうじょうするようになったぞ！";
				}else if (consistentDifficulty == 6 && tempDifEndMax == 5){
					str = "つげ　がとうじょうするようになったぞ！";
				}else{
					if (rnd == 0) str = "ふしぎなくすりのこうか１　すてーたすじょうしょう";
					else if (rnd == 1) str = "ふしぎなくすりのこうか２　きりょくまたはたいりょくかいふく";
					else if (rnd == 2) str = "ふしぎなくすりのこうか３　そうびのらんだむはつどうを１００％に";
					else if (rnd == 3) str = etc->SpecialName(0) + "は　ぱんちわりふりがたかいと　おぼえやすい！";
					else if (rnd == 4) str = etc->SpecialName(27) + "は　ぱんちわりふりがたかいと　おぼえやすい！";
					else if (rnd == 5) str = etc->SpecialName(47) + "は　ぱんちわりふりがたかいと　おぼえやすい！";
					else if (rnd == 6) str = etc->SpecialName(54) + "は　ぱんちわりふりがたかいと　おぼえやすい！";
					else if (rnd == 7) str = etc->SpecialName(60) + "は　ぱんちわりふりがたかいと　おぼえやすい！";
					else if (rnd == 8) str = etc->SpecialName(71) + "は　ぱんちわりふりがたかいと　おぼえやすい！";
					else if (rnd == 9) str = etc->SpecialName(74) + "は　ぱんちわりふりがたかいと　おぼえやすい！";
					else if (rnd == 10) str = etc->SpecialName(81) + "は　ぱんちわりふりがたかいと　おぼえやすい！";
					else if (rnd == 11) str = etc->SpecialName(1) + "は　きっくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 12) str = etc->SpecialName(21) + "は　きっくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 13) str = etc->SpecialName(40) + "は　きっくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 14) str = etc->SpecialName(48) + "は　きっくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 15) str = etc->SpecialName(56) + "は　きっくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 16) str = etc->SpecialName(62) + "は　きっくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 17) str = etc->SpecialName(95) + "は　きっくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 18) str = etc->SpecialName(102) + "は　きっくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 19) str = etc->SpecialName(2) + "は　ぶきわりふりがたかいと　おぼえやすい！";
					else if (rnd == 20) str = etc->SpecialName(19) + "は　ぶきわりふりがたかいと　おぼえやすい！";
					else if (rnd == 21) str = etc->SpecialName(41) + "は　ぶきわりふりがたかいと　おぼえやすい！";
					else if (rnd == 22) str = etc->SpecialName(46) + "は　ぶきわりふりがたかいと　おぼえやすい！";
					else if (rnd == 23) str = etc->SpecialName(58) + "は　ぶきわりふりがたかいと　おぼえやすい！";
					else if (rnd == 24) str = etc->SpecialName(72) + "は　ぶきわりふりがたかいと　おぼえやすい！";
					else if (rnd == 25) str = etc->SpecialName(87) + "は　ぶきわりふりがたかいと　おぼえやすい！";
					else if (rnd == 26) str = etc->SpecialName(106) + "は　ぶきわりふりがたかいと　おぼえやすい！";
					else if (rnd == 27) str = etc->SpecialName(10) + "は　ぶきなげわりふりがたかいと　おぼえやすい！";
					else if (rnd == 28) str = etc->SpecialName(13) + "は　ぶきなげわりふりがたかいと　おぼえやすい！";
					else if (rnd == 29) str = etc->SpecialName(43) + "は　ぶきなげわりふりがたかいと　おぼえやすい！";
					else if (rnd == 30) str = etc->SpecialName(66) + "は　ぶきなげわりふりがたかいと　おぼえやすい！";
					else if (rnd == 31) str = etc->SpecialName(97) + "は　ぶきなげわりふりがたかいと　おぼえやすい！";
					else if (rnd == 32) str = etc->SpecialName(99) + "は　ぶきなげわりふりがたかいと　おぼえやすい！";
					else if (rnd == 33) str = etc->SpecialName(104) + "は　ぶきなげわりふりがたかいと　おぼえやすい！";
					else if (rnd == 34) str = etc->SpecialName(107) + "は　ぶきなげわりふりがたかいと　おぼえやすい！";
					else if (rnd == 35) str = etc->SpecialName(7) + "は　すばやさわりふりがたかいと　おぼえやすい！";
					else if (rnd == 36) str = etc->SpecialName(37) + "は　すばやさわりふりがたかいと　おぼえやすい！";
					else if (rnd == 37) str = etc->SpecialName(55) + "は　すばやさわりふりがたかいと　おぼえやすい！";
					else if (rnd == 38) str = etc->SpecialName(57) + "は　すばやさわりふりがたかいと　おぼえやすい！";
					else if (rnd == 39) str = etc->SpecialName(68) + "は　すばやさわりふりがたかいと　おぼえやすい！";
					else if (rnd == 40) str = etc->SpecialName(78) + "は　すばやさわりふりがたかいと　おぼえやすい！";
					else if (rnd == 41) str = etc->SpecialName(96) + "は　すばやさわりふりがたかいと　おぼえやすい！";
					else if (rnd == 42) str = etc->SpecialName(101) + "は　すばやさわりふりがたかいと　おぼえやすい！";
					else if (rnd == 43) str = etc->SpecialName(5) + "は　ばねわりふりがたかいと　おぼえやすい！";
					else if (rnd == 44) str = etc->SpecialName(9) + "は　ばねわりふりがたかいと　おぼえやすい！";
					else if (rnd == 45) str = etc->SpecialName(49) + "は　ばねわりふりがたかいと　おぼえやすい！";
					else if (rnd == 46) str = etc->SpecialName(53) + "は　ばねわりふりがたかいと　おぼえやすい！";
					else if (rnd == 47) str = etc->SpecialName(59) + "は　ばねわりふりがたかいと　おぼえやすい！";
					else if (rnd == 48) str = etc->SpecialName(63) + "は　ばねわりふりがたかいと　おぼえやすい！";
					else if (rnd == 49) str = etc->SpecialName(86) + "は　ばねわりふりがたかいと　おぼえやすい！";
					else if (rnd == 50) str = etc->SpecialName(105) + "は　ばねわりふりがたかいと　おぼえやすい！";
					else if (rnd == 51) str = etc->SpecialName(8) + "は　ぼうぎょわりふりがたかいと　おぼえやすい！";
					else if (rnd == 52) str = etc->SpecialName(12) + "は　ぼうぎょわりふりがたかいと　おぼえやすい！";
					else if (rnd == 53) str = etc->SpecialName(20) + "は　ぼうぎょわりふりがたかいと　おぼえやすい！";
					else if (rnd == 54) str = etc->SpecialName(44) + "は　ぼうぎょわりふりがたかいと　おぼえやすい！";
					else if (rnd == 55) str = etc->SpecialName(51) + "は　ぼうぎょわりふりがたかいと　おぼえやすい！";
					else if (rnd == 56) str = etc->SpecialName(79) + "は　ぼうぎょわりふりがたかいと　おぼえやすい！";
					else if (rnd == 57) str = etc->SpecialName(90) + "は　ぼうぎょわりふりがたかいと　おぼえやすい！";
					else if (rnd == 58) str = etc->SpecialName(93) + "は　ぼうぎょわりふりがたかいと　おぼえやすい！";
					else if (rnd == 59) str = etc->SpecialName(3) + "は　うたれづよさわりふりがたかいと　おぼえやすい！";
					else if (rnd == 60) str = etc->SpecialName(6) + "は　うたれづよさわりふりがたかいと　おぼえやすい！";
					else if (rnd == 61) str = etc->SpecialName(35) + "は　うたれづよさわりふりがたかいと　おぼえやすい！";
					else if (rnd == 62) str = etc->SpecialName(50) + "は　うたれづよさわりふりがたかいと　おぼえやすい！";
					else if (rnd == 63) str = etc->SpecialName(73) + "は　うたれづよさわりふりがたかいと　おぼえやすい！";
					else if (rnd == 64) str = etc->SpecialName(80) + "は　うたれづよさわりふりがたかいと　おぼえやすい！";
					else if (rnd == 65) str = etc->SpecialName(88) + "は　うたれづよさわりふりがたかいと　おぼえやすい！";
					else if (rnd == 66) str = etc->SpecialName(103) + "は　うたれづよさわりふりがたかいと　おぼえやすい！";
					else if (rnd == 67) str = etc->SpecialName(28) + "は　きりょくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 68) str = etc->SpecialName(38) + "は　きりょくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 69) str = etc->SpecialName(39) + "は　きりょくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 70) str = etc->SpecialName(76) + "は　きりょくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 71) str = etc->SpecialName(77) + "は　きりょくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 72) str = etc->SpecialName(82) + "は　きりょくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 73) str = etc->SpecialName(84) + "は　きりょくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 74) str = etc->SpecialName(92) + "は　きりょくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 75) str = etc->SpecialName(11) + "は　たいりょくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 76) str = etc->SpecialName(18) + "は　たいりょくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 77) str = etc->SpecialName(42) + "は　たいりょくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 78) str = etc->SpecialName(45) + "は　たいりょくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 79) str = etc->SpecialName(61) + "は　たいりょくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 80) str = etc->SpecialName(75) + "は　たいりょくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 81) str = etc->SpecialName(89) + "は　たいりょくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 82) str = etc->SpecialName(94) + "は　たいりょくわりふりがたかいと　おぼえやすい！";
					else if (rnd == 83) str = "わりふりが０のときに　おぼえやすいわざがある！";
				}
				ststcha[stg->colorType]->Draw(hdcSurface, str, 96 + menuX, 448);
			}
			if (telopCount < 200000000) telopCount++;
			DeleteObject(hFont);
			lfFont.lfHeight = 15;
			lfFont.lfWidth = 0;
			lfFont.lfEscapement = 0;
			lfFont.lfOrientation = 0;
			lfFont.lfWeight = FW_REGULAR;
			lfFont.lfItalic = FALSE;
			lfFont.lfUnderline = FALSE;
			lfFont.lfStrikeOut = FALSE; 
			lfFont.lfCharSet = SHIFTJIS_CHARSET;
			lfFont.lfOutPrecision = OUT_DEFAULT_PRECIS;
			lfFont.lfClipPrecision = CLIP_DEFAULT_PRECIS;
			lfFont.lfQuality = DEFAULT_QUALITY;
			lfFont.lfPitchAndFamily = 0;
			lfFont.lfFaceName[0] = '\0';
			hFont = CreateFontIndirect(&lfFont);
			SelectObject(hdcSurface, hFont);
			SetBkMode(hdcSurface, TRANSPARENT);
			SetTextColor(hdcSurface, RGB(255, 255, 255));
		}
	}
	
	if (tradeFlow > 0){
		//台詞描画
		vector<SpeakChara*>::iterator it = spchal.begin();
		int i = 0;
		while (it != spchal.end())  // 末尾要素まで
		{
			spchal[i]->LongSpeakDraw(hdcSurface, speakSpeed, menuX);
			if (speakCount[0] == 0){
				delete spchal[i];
				spchal.erase(it);
			}else{
				++it;                 // イテレータを１つ進める
				++i;
			}
		}
		//質問セリフ描画
		vector<SpeakChara*>::iterator it2 = spchaq.begin();
		i = 0;
		speechFinishOn = false;
		while (it2 != spchaq.end())  // 末尾要素まで
		{
			speechFinishOn = spchaq[i]->LongSpeakDraw(hdcSurface, speakSpeed, 0);
			++it2;                 // イテレータを１つ進める
			++i;
		}
	}

	string str;
	int followerNum = 0;
	int transfer = 0;
	if (spchas[0]){
		spchas[0]->ShortSpeakDraw(hdcSurface, speakSpeed, 0, 0);
		if (speakCount[0] == 0){
			delete spchas[0];
			spchas[0] = NULL;
		}
	}

	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;
	TechteiCount++;
	if (tradeFlow == 0 && TechteiFinishCount > 22){
		tradeFlow = 1;
		TechteiCount = 0;
		SpeechEnd = 0;
		TechteiSwitchOff = false;
		for (int i = 0;i < 4;i++){
			mainCharaCount[i] = i * 8;
		}
		if (stg){
			delete stg;
			stg = NULL;
		}
		stg = new Stage(0, 0, false, false);
		//３Ｄサウンドリスナー配置
		listenerX = 320.0;
		listenerY = (406.0 - (double)(stg->topographyDepth - 1) * 4.0 / 2.0);
		listenerZ = 0.0;
		pDSListener->SetPosition(listenerX / 40.0, listenerZ / 40.0, -listenerY / 40.0, DS3D_IMMEDIATE);	// 位置(0,0,0)
		pDSListener->SetVelocity(0, 0, 0, DS3D_IMMEDIATE);	// 速度(0,0,0)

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
		sprintf(fileChar, "Stages/Stage%d-%d.bmp", 0, 0);
		hDefaultbmp = (HBITMAP)LoadImage(
			NULL, fileChar, IMAGE_BITMAP,
			0, 0, LR_LOADFROMFILE
		);
		GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
		hdcDefault = CreateCompatibleDC(NULL);
		SelectObject(hdcDefault, hDefaultbmp);
		//拡大画像作成
//		bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//		bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//		hBackbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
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
		sprintf(fileChar, "Stages/Stage%d-%d_Object.bmp", 0, 0);
		hDefaultbmp = (HBITMAP)LoadImage(
			NULL, fileChar, IMAGE_BITMAP,
			0, 0, LR_LOADFROMFILE
		);
		GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
		hdcDefault = CreateCompatibleDC(NULL);
		SelectObject(hdcDefault, hDefaultbmp);
		//拡大画像作成
//		bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//		bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//		hObjectbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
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
//		bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//		bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//		hObjectMaskbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
		hObjectMaskbmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
		hdcObjectMask = CreateCompatibleDC(NULL);
		SelectObject(hdcObjectMask, hObjectMaskbmp);
		BitBlt(hdcObjectMask, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcMono, 0, 0, NOTSRCCOPY);
//		GetDIBColorTable(hdcObject, 0, 256, rgb);
//		rgb[transmitPalette].rgbRed = 255;
//		rgb[transmitPalette].rgbGreen = 255;
//		rgb[transmitPalette].rgbBlue = 255;
//		SetDIBColorTable(hdcObject, 0, 256, rgb);
		BitBlt(hdcObject, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcObjectMask, 0, 0, MERGEPAINT);
		DeleteDC(hdcMono);
		DeleteObject(hMonobmp);
		DeleteDC(hdcDefault);
		DeleteObject(hDefaultbmp);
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
			0.0,					//キャラのx座標
			0.0,					//キャラのy座標
			0.0,					//キャラのz座標
			0.0,					//キャラの幅
			0.0,					//キャラの奥行き
			0.0						//キャラの高さ
		);
		bk->aniCount = 0;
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
		}
		if (bgms[0]) delete bgms[0];
		sprintf(fileChar, "Bgms/Opening.wav");
		sprintf(fileIntroChar, "Bgms/Opening.txt");
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		bgms[0]->play(true);
		for (int i = 0;i < spchal.size();i++){
			delete spchal[i];
		}
		spchal.clear();
		for (int i = 0;i < thisChaNum.size();i++){
			mainCharaCount[i] = 0;
		}
		for (int i = 0;i < supportingChara.size();i++){
			supportingChara[i]->status->count = 0;
			supportingChara[i]->status->movestate = 0;
			if (i == 0){
				supportingChara[i]->status->screenX = 240;
				supportingChara[i]->status->y = 274;
			}else if (i == 1){
				supportingChara[i]->status->screenX = 176;
				supportingChara[i]->status->y = 306;
			}
		}
	}

	for (int i = 0;i < mainCharaCount.size();i++){
		if (mainCharaCount[i] > 0) mainCharaCount[i]--;
	}
	if (subcharaCount > 0) subcharaCount--;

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

	waitCount--;
	if (waitCount < 0) waitCount = 0;
//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());
}


//コンティニュー
void CScreenStage::Continue(void)
{
//	if (bgms[0] && !bgms[0]->isPlaying()) bgms[0]->play(true);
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
	
	if (guidanceOn){
		nameSaveData.resize(8);
		totalSaveData.resize(8);
		useSaveData.resize(8);
		thisstr = "";
		passstr = "";
		for (int i = 0;i < 8;i++){
			//セーブデータ読み込み
/*			sprintf(fileChar, "Datas/Save%d.txt", i);
//			fi.open(fileChar, ios::in | ios::binary);
			fi.open(fileChar);
			if (fi){
				SaveDataOn.push_back(true);
				while(fi.getline(chars, 512)){
					strvec.push_back(new string(chars));
				}
*/			sprintf(fileChar, "Datas/Save%d.txt", i);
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
						for (int k = h;k < j;k++){
							strr = strvec[g + start + 1]->at(k);
							str.append(strr);		//文字を保存
						}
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
			if (!bossOn){
				sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
				sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			}else{
				for (int i = 0;i < fm.size();i++){
					if (fm[i]->countryNum == countryNum && fm[i]->areaNum == areaNum){
						sprintf(fileChar, "Bgms/Boss%d.wav", fm[i]->BGMNum);
					}
				}
				bgms[0] = new Sound(fileChar, pDSDatas, true, arc);
			}
		}
*/	if (tradeFlow == 0){
		if (yPush > 0) saveCursor++;
		else if (yPush < 0) saveCursor--;
		
		if (y > 0 && yPushCount < 32) yPushCount++;
		else if (y < 0 && yPushCount > -32) yPushCount--;
		else if (y == 0) yPushCount = 0;
		if (yPushCount == 32){
			saveCursor++;
			yPushCount -= 4;
			sound[23]->play(false);
		}else if (yPushCount == -32){
			saveCursor--;
			yPushCount += 4;
			sound[23]->play(false);
		}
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
			Menu = -1;
			//水流
			accelType = 2;
			influence = 1;
			difficulty = 3;
			//ステージ
			countryNum = 0;
			areaNum = 0;
			//台詞速度
			speakSpeed = 2;
			weaponMaxNum = 6;
			enemyAppear = 4;
			secondFollower = 1;
			partyHit = false;
			enemyHit = false;
			cursorCount = 0;
			saveCursor = 0;
			saveOn = false;
			bgms[0]->stop();
			if (bgms[0]) delete bgms[0];
			bgms[0] = NULL;
			SaveDataOn.clear();
			nameSaveData.clear();
			totalSaveData.clear();
			useSaveData.clear();
			CharaSaveData.clear();
			CharaSaveDataName.clear();
			SpecialSaveDataSet.clear();
			SpecialSaveData.clear();
			UnuseSaveDataSet.clear();
			UnuseSaveData.clear();
			OutCharaSaveData.clear();
			OutCharaSaveDataName.clear();
			OutSpecialSaveDataSet.clear();
			OutSpecialSaveData.clear();
			OutUnuseSaveDataSet.clear();
			OutUnuseSaveData.clear();
			EfficacySaveDataSet = "";
			EfficacySaveData.clear();
			UnuseEfficacySaveDataSet = "";
			UnuseEfficacySaveData.clear();
			PlayerSaveData.clear();
			PlayerItemSaveDataSet.clear();
			PlayerItemSaveData.clear();
			PlayerEquipmentSaveDataSet.clear();
			PlayerEquipmentSaveData.clear();
			PlayerPutItemSaveDataSet.clear();
			PlayerPutItemSaveData.clear();
			EstablishSaveData.clear();
			AreaSaveData.clear();
			EventSaveDataSet.clear();
			EventSwitchSaveData.clear();
			EventOnSaveData.clear();
			FamilyNumSaveData.clear();
			timeEvent.clear();
			EventSaveData.clear();
			ChangeCountrySaveData.clear();
			ChangeAreaSaveData.clear();
			MapPropertySaveData.clear();
			CharaChangeSaveData.clear();
			ExpandEventSaveData.clear();
		}
	}else if (tradeFlow == 1){	//確認
		if (xPush > 0) menuCursorX = 1;
		else if (xPush < 0) menuCursorX = 0;
		if (xPush != 0) sound[23]->play(false);
		if ((punchPush > 0 && menuCursorX == 1) || kickPush > 0){
			tradeFlow = 0;
			menuCursorX = 1;
		}else if (punchPush > 0 && menuCursorX == 0){
			//セーブデータ読み込み
			passstr = "";
			sprintf(fileChar, "Datas/Save%d.txt", saveCursor);
			fi.open(fileChar, ios::in | ios::binary);
//			fi.open(fileChar);
			if (fi){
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
/*				while(fi.getline(chars, 2048)){
					strvec.push_back(new string(chars));
				}
*/				fi.close();
				int i = 0;int j = 0;
				int h = 0;
				str = "";
				string strr;
				thisstr = *strvec[0];
				thisstr.replace(0, 1, "");
				str = "";
				start = 0;
				end = 1;
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#CHARADATASTART#") == 0) start = i;
				}
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#CHARADATAEND#") == 0) end = i;
				}
				CharaSaveData.resize(end - start - 1);
				str = "";
				for (int g = 0;g < end - start - 1;g++){
					string strr;
					int i = 0;int j = 0;
					bool nameOn = false;
					int h = 0;
					while (j != string::npos){
						i = strvec[g + start + 1]->find(",",i) + 1;
						j = strvec[g + start + 1]->find(",",i);
						str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
						if (!nameOn){
							CharaSaveDataName.push_back(str);
							nameOn = true;
						}else if (h == 27){
							SpecialSaveDataSet.push_back(str);
						}else if (h == 28){
							UnuseSaveDataSet.push_back(str);
						}else{
							CharaSaveData[g].push_back(atol(str.c_str()));
						}
						h++;
						str = "";
					}
					CharaSaveData[g].pop_back();
				}
				SpecialSaveData.resize(SpecialSaveDataSet.size());
				for (int g = 0;g < SpecialSaveDataSet.size();g++){
					string strr;
					int i = 0;int j = 0;
					while (j != string::npos){
						i = SpecialSaveDataSet[g].find("-",i) + 1;
						j = SpecialSaveDataSet[g].find("-",i);
						str.append(SpecialSaveDataSet[g].substr(i, j - i));		//文字を保存
						if (str.size() > 0) SpecialSaveData[g].push_back(atol(str.c_str()));
						str = "";
					}
				}
				UnuseSaveData.resize(UnuseSaveDataSet.size());
				for (int g = 0;g < UnuseSaveDataSet.size();g++){
					string strr;
					int i = 0;int j = 0;
					while (j != string::npos){
						i = UnuseSaveDataSet[g].find("-",i) + 1;
						j = UnuseSaveDataSet[g].find("-",i);
						str.append(UnuseSaveDataSet[g].substr(i, j - i));		//文字を保存
						if (str.size() > 0) UnuseSaveData[g].push_back(atol(str.c_str()));
						str = "";
					}
				}
				start = 0;
				end = 1;
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#OUTDATASTART#") == 0) start = i;
				}
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#OUTDATAEND#") == 0) end = i;
				}
				OutCharaSaveData.resize(end - start - 1);
				str = "";
				for (int g = 0;g < end - start - 1;g++){
					string strr;
					int i = 0;int j = 0;
					bool nameOn = false;
					int h = 0;
					while (j != string::npos){
						i = strvec[g + start + 1]->find(",",i) + 1;
						j = strvec[g + start + 1]->find(",",i);
						str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
						if (!nameOn){
							OutCharaSaveDataName.push_back(str);
							nameOn = true;
						}else if (h == 27){
							OutSpecialSaveDataSet.push_back(str);
						}else if (h == 28){
							OutUnuseSaveDataSet.push_back(str);
						}else{
							OutCharaSaveData[g].push_back(atol(str.c_str()));
						}
						h++;
						str = "";
					}
					OutCharaSaveData[g].pop_back();
				}
				OutSpecialSaveData.resize(OutSpecialSaveDataSet.size());
				for (int g = 0;g < OutSpecialSaveDataSet.size();g++){
					string strr;
					int i = 0;int j = 0;
					while (j != string::npos){
						i = OutSpecialSaveDataSet[g].find("-",i) + 1;
						j = OutSpecialSaveDataSet[g].find("-",i);
						str.append(OutSpecialSaveDataSet[g].substr(i, j - i));		//文字を保存
						if (str.size() > 0) OutSpecialSaveData[g].push_back(atol(str.c_str()));
						str = "";
					}
				}
				OutUnuseSaveData.resize(OutUnuseSaveDataSet.size());
				for (int g = 0;g < OutUnuseSaveDataSet.size();g++){
					string strr;
					int i = 0;int j = 0;
					while (j != string::npos){
						i = OutUnuseSaveDataSet[g].find("-",i) + 1;
						j = OutUnuseSaveDataSet[g].find("-",i);
						str.append(OutUnuseSaveDataSet[g].substr(i, j - i));		//文字を保存
						if (str.size() > 0) OutUnuseSaveData[g].push_back(atol(str.c_str()));
						str = "";
					}
				}
				//プレイヤーデータ
				start = 0;
				end = 1;
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PLAYERDATASTART#") == 0) start = i;
				}
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PLAYERDATAEND#") == 0) end = i;
				}
				PlayerSaveData.resize(end - start - 1);
				str = "";
				for (int g = 0;g < end - start - 1;g++){
					string strr;
					int i = 0;int j = 0;
					int h = 0;
					while (j != string::npos){
						i = strvec[g + start + 1]->find(",",i) + 1;
						j = strvec[g + start + 1]->find(",",i);
						str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
						if (h == 2){
							PlayerItemSaveDataSet.push_back(str);
						}else if (h == 3){
							PlayerEquipmentSaveDataSet.push_back(str);
						}else if (h == 5){
							PlayerPutItemSaveDataSet.push_back(str);
						}else{
							PlayerSaveData[g].push_back(atol(str.c_str()));
						}
						h++;
						str = "";
					}
					PlayerSaveData[g].pop_back();
				}
				PlayerItemSaveData.resize(PlayerItemSaveDataSet.size());
				for (int g = 0;g < PlayerItemSaveDataSet.size();g++){
					string strr;
					int i = 0;int j = 0;
					while (j != string::npos){
						i = PlayerItemSaveDataSet[g].find("-",i) + 1;
						j = PlayerItemSaveDataSet[g].find("-",i);
						str.append(PlayerItemSaveDataSet[g].substr(i, j - i));		//文字を保存
						if (str.size() > 0) PlayerItemSaveData[g].push_back(atol(str.c_str()));
						str = "";
					}
				}
				PlayerEquipmentSaveData.resize(PlayerEquipmentSaveDataSet.size());
				for (int g = 0;g < PlayerEquipmentSaveDataSet.size();g++){
					string strr;
					int i = 0;int j = 0;
					while (j != string::npos){
						i = PlayerEquipmentSaveDataSet[g].find("-",i) + 1;
						j = PlayerEquipmentSaveDataSet[g].find("-",i);
						str.append(PlayerEquipmentSaveDataSet[g].substr(i, j - i));		//文字を保存
						if (str.size() > 0) PlayerEquipmentSaveData[g].push_back(atol(str.c_str()));
						str = "";
					}
				}
				if (!PlayerPutItemSaveDataSet.empty()){
					PlayerPutItemSaveData.resize(PlayerPutItemSaveDataSet.size());
					for (int g = 0;g < PlayerPutItemSaveDataSet.size();g++){
						string strr;
						int i = 0;int j = 0;
						while (j != string::npos){
							i = PlayerPutItemSaveDataSet[g].find("-",i) + 1;
							j = PlayerPutItemSaveDataSet[g].find("-",i);
							str.append(PlayerPutItemSaveDataSet[g].substr(i, j - i));		//文字を保存
							if (str.size() > 0) PlayerPutItemSaveData[g].push_back(atol(str.c_str()));
							str = "";
						}
					}
				}
				//特殊効果データ
				start = 0;
				end = 1;
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#EFFICACYDATASTART#") == 0) start = i;
				}
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#EFFICACYDATAEND#") == 0) end = i;
				}
				i = 0;j = 0;
				h = 0;
				str = "";
				strr = "";
				if (end - start - 1 > 0){
					while (j != string::npos){
						i = strvec[start + 1]->find(",",i) + 1;
						j = strvec[start + 1]->find(",",i);
						str.append(strvec[start + 1]->substr(i, j - i));		//文字を保存
						if (h == 0){
							EfficacySaveDataSet = str;
						}else if (h == 1){
							UnuseEfficacySaveDataSet = str;
						}
						h++;
						str = "";
					}
				}
				i = 0;j = 0;
				str = "";
				strr = "";
				while (j != string::npos){
					i = EfficacySaveDataSet.find("-",i) + 1;
					j = EfficacySaveDataSet.find("-",i);
					str.append(EfficacySaveDataSet.substr(i, j - i));		//文字を保存
					if (str.size() > 0) EfficacySaveData.push_back(atol(str.c_str()));
					str = "";
				}
				i = 0;j = 0;
				str = "";
				strr = "";
				while (j != string::npos){
					i = UnuseEfficacySaveDataSet.find("-",i) + 1;
					j = UnuseEfficacySaveDataSet.find("-",i);
					str.append(UnuseEfficacySaveDataSet.substr(i, j - i));		//文字を保存
					if (str.size() > 0) UnuseEfficacySaveData.push_back(atol(str.c_str()));
					str = "";
				}
				//設定データ
				start = 0;
				end = 1;
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#ESTABLISHDATASTART#") == 0) start = i;
				}
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#ESTABLISHDATAEND#") == 0) end = i;
				}
				i = 0;j = 0;
				str = "";
				strr = "";
				if (end - start - 1 > 0){
					while (j != string::npos){
						i = strvec[start + 1]->find(",",i) + 1;
						j = strvec[start + 1]->find(",",i);
						str.append(strvec[start + 1]->substr(i, j - i));		//文字を保存
						EstablishSaveData.push_back(atol(str.c_str()));
						str = "";
					}
					EstablishSaveData.pop_back();
				}
				//主役キャラ変更データ
				start = 0;
				end = 1;
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#CHANGEDATASTART#") == 0) start = i;
				}
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#CHANGEDATAEND#") == 0) end = i;
				}
				str = "";
				strr = "";
				i = 0;j = 0;
				if (end - start - 1 > 0){
					while (j != string::npos){
						i = strvec[start + 1]->find(",",i) + 1;
						j = strvec[start + 1]->find(",",i);
						str.append(strvec[start + 1]->substr(i, j - i));		//文字を保存
						CharaChangeSaveData.push_back(atol(str.c_str()));
						str = "";
					}
					CharaChangeSaveData.pop_back();
				}
				//エリアデータ
				start = 0;
				end = 1;
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#AREADATASTART#") == 0) start = i;
				}
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#AREADATAEND#") == 0) end = i;
				}
				str = "";
				strr = "";
				i = 0;j = 0;
				if (end - start - 1 > 0){
					while (j != string::npos){
						i = strvec[start + 1]->find(",",i) + 1;
						j = strvec[start + 1]->find(",",i);
						str.append(strvec[start + 1]->substr(i, j - i));		//文字を保存
						AreaSaveData.push_back(atol(str.c_str()));
						str = "";
					}
					AreaSaveData.pop_back();
				}
				//イベントデータ
				start = 0;
				end = 1;
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#EVENTDATASTART#") == 0) start = i;
				}
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#EVENTDATAEND#") == 0) end = i;
				}
				i = 0;j = 0;
				h = 0;
				str = "";
				strr = "";
				if (end - start - 1 > 0){
					while (j != string::npos){
						i = strvec[start + 1]->find(",",i) + 1;
						j = strvec[start + 1]->find(",",i);
						str.append(strvec[start + 1]->substr(i, j - i));		//文字を保存
						if (h <= 4){
							EventSaveData.push_back(atol(str.c_str()));
						}else{
							EventSaveDataSet.push_back(str);
						}
						h++;
						str = "";
					}
					EventSaveDataSet.pop_back();
					i = 0;j = 0;
					str = "";
					strr = "";
					while (j != string::npos){
						i = EventSaveDataSet[0].find("-",i) + 1;
						j = EventSaveDataSet[0].find("-",i);
						str.append(EventSaveDataSet[0].substr(i, j - i));		//文字を保存
						if (str.size() > 0) ChangeCountrySaveData.push_back(atol(str.c_str()));
						str = "";
					}
					i = 0;j = 0;
					str = "";
					strr = "";
					while (j != string::npos){
						i = EventSaveDataSet[1].find("-",i) + 1;
						j = EventSaveDataSet[1].find("-",i);
						str.append(EventSaveDataSet[1].substr(i, j - i));		//文字を保存
						if (str.size() > 0) ChangeAreaSaveData.push_back(atol(str.c_str()));
						str = "";
					}
					i = 0;j = 0;
					str = "";
					strr = "";
					while (j != string::npos){
						i = EventSaveDataSet[2].find("-",i) + 1;
						j = EventSaveDataSet[2].find("-",i);
						str.append(EventSaveDataSet[2].substr(i, j - i));		//文字を保存
						if (str.size() > 0) MapPropertySaveData.push_back(atol(str.c_str()));
						str = "";
					}
					i = 0;j = 0;
					str = "";
					strr = "";
					while (j != string::npos){
						i = EventSaveDataSet[3].find("-",i) + 1;
						j = EventSaveDataSet[3].find("-",i);
						str.append(EventSaveDataSet[3].substr(i, j - i));		//文字を保存
						if (str.size() > 0) EventSwitchSaveData.push_back(atol(str.c_str()));
						str = "";
					}
					i = 0;j = 0;
					str = "";
					strr = "";
					while (j != string::npos){
						i = EventSaveDataSet[4].find("-",i) + 1;
						j = EventSaveDataSet[4].find("-",i);
						str.append(EventSaveDataSet[4].substr(i, j - i));		//文字を保存
						if (str.size() > 0) EventOnSaveData.push_back(atol(str.c_str()));
						str = "";
					}
					i = 0;j = 0;
					str = "";
					strr = "";
					while (j != string::npos){
						i = EventSaveDataSet[5].find("-",i) + 1;
						j = EventSaveDataSet[5].find("-",i);
						str.append(EventSaveDataSet[5].substr(i, j - i));		//文字を保存
						if (str.size() > 0) FamilyNumSaveData.push_back(atol(str.c_str()));
						str = "";
					}
					i = 0;j = 0;
					str = "";
					strr = "";
					while (j != string::npos){
						i = EventSaveDataSet[6].find("-",i) + 1;
						j = EventSaveDataSet[6].find("-",i);
						str.append(EventSaveDataSet[6].substr(i, j - i));		//文字を保存
						if (str.size() > 0) TimeEventSaveData.push_back(atol(str.c_str()));
						str = "";
					}
				}
				//拡張イベントデータ
				start = 0;
				end = 1;
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#EXPANDEVENTDATASTART#") == 0) start = i;
				}
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#EXPANDEVENTDATAEND#") == 0) end = i;
				}
				str = "";
				strr = "";
				i = 0;j = 0;
				if (end - start - 1 > 0){
					while (j != string::npos){
						i = strvec[start + 1]->find(",",i) + 1;
						j = strvec[start + 1]->find(",",i);
						str.append(strvec[start + 1]->substr(i, j - i));		//文字を保存
						ExpandEventSaveData.push_back(atol(str.c_str()));
						str = "";
					}
					ExpandEventSaveData.pop_back();
				}

				for (int i = 0;i < strvec.size();i++){
					delete strvec[i];
				}
				strvec.clear();
			}
			sound[22]->play(false);
			
			//パスワードチェック
			int pass1, pass2;
			string strr;
			char charr[512];
			pass1 = 0;
			passstr = "";
			for (int i = 0;i < CharaSaveDataName.size();i++){
				for (int j = 0;j < CharaSaveDataName[i].size();j += 2){
					string thisStr = CharaSaveDataName[i].substr(j, 2);
					etc->StringPass(thisStr, pass1);
				}
				pass1 += CharaSaveData[i][0] * 6;
				pass1 += CharaSaveData[i][1] * 163;
				pass1 += CharaSaveData[i][2] * 41;
				pass1 += CharaSaveData[i][3] * 703;
				pass1 += CharaSaveData[i][4] * 593;
				pass1 *= CharaSaveData[i][5] + 7;
				pass1 += CharaSaveData[i][6] * 3;
				pass1 *= CharaSaveData[i][7] + 71;
				pass1 += CharaSaveData[i][8] * 19;
				pass1 *= CharaSaveData[i][9] + 71;
				pass1 *= CharaSaveData[i][10] + 12;
				pass1 *= CharaSaveData[i][11] + 49;
				pass1 += CharaSaveData[i][12] * 2819;
				pass1 += CharaSaveData[i][13] + 75649;
				pass1 += CharaSaveData[i][14] * 67857 + 4435;
				pass1 += CharaSaveData[i][15] * 5670 + 3456;
				pass1 += CharaSaveData[i][16] * 1765 + 98347;
				pass1 += CharaSaveData[i][17] * 454 + 47679;
				pass1 += CharaSaveData[i][18] * 11189 + 73;
				pass1 += CharaSaveData[i][19] * 874 + 2100064;
				pass1 += CharaSaveData[i][20] * 914 + 62666;
				pass1 += CharaSaveData[i][21] * 5559 + 670;
				pass1 += CharaSaveData[i][22] * 3 + 8032753;
				pass1 += CharaSaveData[i][23] * 453 + 186534;
				pass1 += CharaSaveData[i][24] * 39 + 7346912;
				pass1 += CharaSaveData[i][25] * 448 + 4563;
				pass1 += CharaSaveData[i][26] * 333 + 395;
				pass1 += CharaSaveData[i][27] * 50321 + 111;
				pass1 += CharaSaveData[i][28] * 432 + 64;
				pass1 += CharaSaveData[i][29] * 91 + 1050;
				for (int j = 0;j < SpecialSaveData[i].size();j++){
					pass1 += SpecialSaveData[i][j] * 48 + 133354563;
				}
				for (int j = 0;j < UnuseSaveData[i].size();j++){
					pass1 *= UnuseSaveData[i][j] * 7850 + 6743;
				}
				pass1 *= i + 3;
			}
			for (int i = 0;i < OutCharaSaveDataName.size();i++){
				for (int j = 0;j < OutCharaSaveDataName[i].size();j += 2){
					string thisStr = OutCharaSaveDataName[i].substr(j, 2);
					etc->StringPass(thisStr, pass1);
				}
				pass1 += OutCharaSaveData[i][0] * 6;
				pass1 += OutCharaSaveData[i][1] * 163;
				pass1 += OutCharaSaveData[i][2] * 41;
				pass1 += OutCharaSaveData[i][3] * 703;
				pass1 += OutCharaSaveData[i][4] * 593;
				pass1 *= OutCharaSaveData[i][5] + 7;
				pass1 += OutCharaSaveData[i][6] * 3;
				pass1 *= OutCharaSaveData[i][7] + 71;
				pass1 += OutCharaSaveData[i][8] * 19;
				pass1 *= OutCharaSaveData[i][9] + 71;
				pass1 *= OutCharaSaveData[i][10] + 12;
				pass1 *= OutCharaSaveData[i][11] + 49;
				pass1 += OutCharaSaveData[i][12] * 2819;
				pass1 += OutCharaSaveData[i][13] + 75649;
				pass1 += OutCharaSaveData[i][14] * 67857 + 4435;
				pass1 += OutCharaSaveData[i][15] * 5670 + 3456;
				pass1 += OutCharaSaveData[i][16] * 1765 + 98347;
				pass1 += OutCharaSaveData[i][17] * 454 + 47679;
				pass1 += OutCharaSaveData[i][18] * 11189 + 73;
				pass1 += OutCharaSaveData[i][19] * 874 + 2100064;
				pass1 += OutCharaSaveData[i][20] * 914 + 62666;
				pass1 += OutCharaSaveData[i][21] * 5559 + 670;
				pass1 += OutCharaSaveData[i][22] * 3 + 8032753;
				pass1 += OutCharaSaveData[i][23] * 453 + 186534;
				pass1 += OutCharaSaveData[i][24] * 39 + 7346912;
				pass1 += OutCharaSaveData[i][25] * 448 + 4563;
				pass1 += OutCharaSaveData[i][26] * 333 + 395;
				pass1 += OutCharaSaveData[i][27] * 50321 + 111;
				pass1 += OutCharaSaveData[i][28] * 432 + 64;
				pass1 += OutCharaSaveData[i][29] * 91 + 1050;
				for (int j = 0;j < OutSpecialSaveData[i].size();j++){
					pass1 += OutSpecialSaveData[i][j] * 48 + 133354563;
				}
				for (int j = 0;j < OutUnuseSaveData[i].size();j++){
					pass1 *= OutUnuseSaveData[i][j] * 7850 + 6743;
				}
				pass1 *= i + 3;
			}
			for (int i = 0;i < PlayerSaveData.size();i++){
				pass1 += PlayerSaveData[i][0] * 3446 + 78;
				pass1 += PlayerSaveData[i][1] * 1062 + 4381;
				for (int j = 0;j < PlayerItemSaveData[i].size();j++){
					pass1 *= PlayerItemSaveData[i][j] * 775 + 14636;
				}
				for (int j = 0;j < PlayerEquipmentSaveData[i].size();j++){
					pass1 *= PlayerEquipmentSaveData[i][j] * 61 + 3;
				}
				if (!PlayerPutItemSaveData.empty() && PlayerSaveData[i].size() >= 3){
					pass1 += PlayerSaveData[i][2] * 761 + 19;
					for (int j = 0;j < PlayerPutItemSaveData[i].size();j++){
						pass1 *= PlayerPutItemSaveData[i][j] * 84 + 5289;
					}
				}
				pass1 *= i + 4;
			}
			for (int i = 0;i < EfficacySaveData.size();i++){
				pass1 += EfficacySaveData[i] * 5991 + 753617;
			}
			for (int i = 0;i < UnuseEfficacySaveData.size();i++){
				pass1 += UnuseEfficacySaveData[i] * 701 + 222;
			}
			if (!EstablishSaveData.empty()){
				pass1 *= EstablishSaveData[0] * 539 + 734691201;
				pass1 += EstablishSaveData[1] * 113451 + 478963424;
				pass1 *= EstablishSaveData[2] * 6572 + 907678215;
				pass1 += EstablishSaveData[3] * 98 + 4;
				pass1 *= EstablishSaveData[4] * 213 + 7680;
				pass1 += EstablishSaveData[5] * 859 + 805342316;
				pass1 *= EstablishSaveData[6] * 7654 + 347;
				pass1 += EstablishSaveData[7] * 453 + 146802351643;
				if (EstablishSaveData.size() > 8){
					pass1 *= EstablishSaveData[8] * 4164 + 235767;
					pass1 += EstablishSaveData[9] * 74 + 977580;
					pass1 *= EstablishSaveData[10] * 401 + 60403;
					pass1 += EstablishSaveData[11] * 7770 + 54568;
				}
			}
			if (!CharaChangeSaveData.empty()){
				pass1 *= CharaChangeSaveData[0] * 25 + 4256;
				pass1 += CharaChangeSaveData[1] * 8 + 2382;
				pass1 *= CharaChangeSaveData[2] * 47 + 745;
				pass1 += CharaChangeSaveData[3] * 8331 + 51168;
			}
			if (!AreaSaveData.empty()){
				pass1 *= AreaSaveData[0] * 73 + 875036;
				pass1 += AreaSaveData[1] * 8735 + 757778344555;
			}
			
			if (!EventSaveData.empty()){
				pass1 += EventSaveData[0] * 747 + 234829;
				pass1 += EventSaveData[1] * 832 + 14;
				pass1 += EventSaveData[2] * 32 + 291;
				pass1 += EventSaveData[3] * 128 + 66;
				pass1 += EventSaveData[4] * 906 + 8357;
			}
			for (int i = 0;i < ChangeCountrySaveData.size();i++){
				pass1 += ChangeCountrySaveData[i] * 13 + 518;
			}
			for (int i = 0;i < ChangeAreaSaveData.size();i++){
				pass1 *= ChangeAreaSaveData[i] * 843 + 4544;
			}
			for (int i = 0;i < MapPropertySaveData.size();i++){
				pass1 *= MapPropertySaveData[i] * 547 + 1857;
			}
			for (int i = 0;i < EventSwitchSaveData.size();i++){
				pass1 += EventSwitchSaveData[i] * 1843 + 599;
			}
			for (int i = 0;i < EventOnSaveData.size();i++){
				pass1 += EventOnSaveData[i] * 741 + 907;
			}
			for (int i = 0;i < FamilyNumSaveData.size();i++){
				pass1 += FamilyNumSaveData[i] * 3171 + 61;
			}
			for (int i = 0;i < TimeEventSaveData.size();i++){
				pass1 += TimeEventSaveData[i] * 14 + 7384;
			}
			if (ExpandEventSaveData.size() > 0){
				pass1 *= ExpandEventSaveData[0] * 33 + 562;
			}
			
			sprintf(charr, "%d", pass1);
			passstr = charr;

			pass2 = 0;
			for (int i = 0;i < CharaSaveData.size();i++){
				pass2 += CharaSaveDataName[i].size() + 65754;
				pass2 += CharaSaveData[i][0] * 56765;
				pass2 += CharaSaveData[i][3] * 634456;
				pass2 += CharaSaveData[i][4] * 10763;
				pass2 += CharaSaveData[i][6] * 234;
				pass2 *= CharaSaveData[i][7] + 954;
				pass2 += CharaSaveData[i][8] * 176579;
				pass2 *= CharaSaveData[i][10] + 2436;
				pass2 *= CharaSaveData[i][11] + 7862;
				pass2 += CharaSaveData[i][12] * 456;
				pass2 *= CharaSaveData[i][13] + 18;
				pass2 += CharaSaveData[i][15] * 4332 + 35464576;
				pass2 += CharaSaveData[i][16] * 23425 + 23447;
				pass2 += CharaSaveData[i][19] * 814 + 2346564;
				pass2 += CharaSaveData[i][20] * 43 + 621;
				pass2 *= CharaSaveData[i][21] * 532 + 9874;
				pass2 += CharaSaveData[i][23] * 111 + 222227;
				pass2 *= CharaSaveData[i][24] * 567 + 67274587;
				for (int j = 0;j < SpecialSaveData[i].size();j++){
					pass2 += SpecialSaveData[i][j] * 879456 + 56753;
				}
			}
			for (int i = 0;i < PlayerSaveData.size();i++){
				pass2 += PlayerSaveData[i][0] * 213423 + 678768;
				for (int j = 0;j < PlayerItemSaveData[i].size();j++){
					pass2 *= PlayerItemSaveData[i][j] * 342 + 1543576;
				}
			}
			for (int i = 0;i < EfficacySaveData.size();i++){
				pass2 *= EfficacySaveData[i] * 67330 + 4532;
			}
			if (!EstablishSaveData.empty()){
				pass2 *= EstablishSaveData[0] * 43257 + 435;
				pass2 += EstablishSaveData[1] * 1251 + 7633;
				pass2 *= EstablishSaveData[4] * 935 + 74;
				pass2 += EstablishSaveData[5] * 3443 + 575689;
				pass2 += EstablishSaveData[7] * 23425432 + 56858;
			}
			if (!AreaSaveData.empty()){
				pass2 += AreaSaveData[1] * 2345 + 789567464;
			}
			pass2 *= pass1;
			sprintf(charr, "%d", pass2);
			strr = charr;
			passstr.append(strr);		//文字を保存

			if (!EstablishSaveData.empty()){
				pass2 += EstablishSaveData[6] * 7564876 + 789567464;
			}
			for (int i = 0;i < CharaSaveData.size();i++){
				pass2 *= CharaSaveData[i][9] * 435 + 76547;
				pass2 *= CharaSaveData[i][10] * 877864 + 54612;
			}
			pass2 += pass1 * 564566457 + 5492582425;
			sprintf(charr, "%d", pass2);
			strr = charr;
			passstr.append(strr);		//文字を保存
			
			
			if (passstr.compare(thisstr) == 0){
	//		if (1){
	
				//セーブデータ反映
				difficulty = EstablishSaveData[0];
				speakSpeed = EstablishSaveData[1];
				accelType = EstablishSaveData[2];
				influence = EstablishSaveData[3];
				weaponMaxNum = EstablishSaveData[4];
				enemyAppear = EstablishSaveData[5];
				if (EstablishSaveData.size() <= 8){
					secondFollower = EstablishSaveData[6] + 1;
					enemyHit = EstablishSaveData[7];
				}else{
					secondFollower = EstablishSaveData[6];
					specialLearning = EstablishSaveData[7];
					attackBalance = EstablishSaveData[8];
					guardBalance = EstablishSaveData[9];
					hardnessBalance = EstablishSaveData[10];
					enemyHit = EstablishSaveData[11];
				}
				if (!CharaChangeSaveData.empty()){
					for (int i = 0;i < leadingCharaNum.size();i++){
						leadingCharaNum[i] = CharaChangeSaveData[i];
					}
				}
				countryNum = AreaSaveData[0];
				areaNum = AreaSaveData[1];
				specialEfficacy.resize(18);
				for (int i = 0;i < specialEfficacy.size();i++){
					specialEfficacy[i] = 0;
				}
				for (int i = 0;i < EfficacySaveData.size();i++){
					specialEfficacy[EfficacySaveData[i]] = 2;
				}
				for (int i = 0;i < UnuseEfficacySaveData.size();i++){
					specialEfficacy[UnuseEfficacySaveData[i]] = 1;
				}
				stg = new Stage(countryNum, areaNum, false, false);
				for (int i = 0;i < 4;i++){
					bool chaNumOn = false;
					for (int j = 0;j < CharaSaveData.size();j++){
						if (CharaSaveData[j][1] == i + 1){
							thisChaNum.push_back(j);
							chaNumOn = true;
						}
					}
					if (!chaNumOn){
						for (int j = 0;j < CharaSaveData.size();j++){
							if (CharaSaveData[j][1] == 0){
								bool thisChaNumOn = false;
								for (int h = 0;h < thisChaNum.size();h++){
									if (thisChaNum[h] == j) thisChaNumOn = true;
								}
								if (!thisChaNumOn){
									thisChaNum.push_back(j);
									break;
								}
							}
						}
					}
				}
				for (int i = 0;i < 4;i++){
					partyStatus.push_back(new Party());
				}
				for (int i = 0;i < partyStatus.size();i++){
					partyStatus[i]->money = PlayerSaveData[i][0];
					partyStatus[i]->outMoney = 0;
					partyStatus[i]->putMoney = 0;
					partyStatus[i]->tip = PlayerSaveData[i][1];
					for (int j = 0;j < PlayerItemSaveData[i].size();j++){
						partyStatus[i]->item.push_back(PlayerItemSaveData[i][j]);
						partyStatus[i]->equipment.push_back(false);
					}
					for (int j = 0;j < PlayerEquipmentSaveData[i].size();j++){
						partyStatus[i]->equipment[PlayerEquipmentSaveData[i][j]] = true;
					}
					if (!PlayerPutItemSaveData.empty() && PlayerSaveData[i].size() >= 3){
						partyStatus[i]->putMoney = PlayerSaveData[i][2];
						for (int j = 0;j < PlayerPutItemSaveData[i].size();j++){
							partyStatus[i]->putItem.push_back(PlayerPutItemSaveData[i][j]);
						}
					}
				}
				//画像読み込み
/*				if (DRAW_MODE == 0) hrs = main_Surface->GetDC(&hdcSurface);
				for (int i = 0;i < bdParty.size();i++){
					delete bdParty[i];
				}
				bdParty.clear();
				for (int i = 0;i < CharaSaveData.size();i++){
					bdParty.push_back(new BodyGraphic(hdcSurface,
						RGB(ClothesColor[CharaData[CharaSaveData[i][0]][7]][0], ClothesColor[CharaData[CharaSaveData[i][0]][7]][1], ClothesColor[CharaData[CharaSaveData[i][0]][7]][2]),
						RGB(SkinColor[CharaData[CharaSaveData[i][0]][8]][0], SkinColor[CharaData[CharaSaveData[i][0]][8]][1], SkinColor[CharaData[CharaSaveData[i][0]][8]][2]),
						RGB(LineColor[CharaData[CharaSaveData[i][0]][9]][0], LineColor[CharaData[CharaSaveData[i][0]][9]][1], LineColor[CharaData[CharaSaveData[i][0]][9]][2]),
						RGB(EyeColor[CharaData[CharaSaveData[i][0]][10]][0], EyeColor[CharaData[CharaSaveData[i][0]][10]][1], EyeColor[CharaData[CharaSaveData[i][0]][10]][2]),
						hdcBody, bodybmp)
					);
					BitBlt(bdParty.back()->hdcColoredBody, 0, 0, bdParty.back()->bodybmp.bmWidth, bdParty.back()->bodybmp.bmHeight, hdcBodyMask, 0, 0, MERGEPAINT);
				}
				for (int i = 0;i < OutCharaSaveData.size();i++){
					bdParty.push_back(new BodyGraphic(hdcSurface,
						RGB(ClothesColor[CharaData[OutCharaSaveData[i][0]][7]][0], ClothesColor[CharaData[OutCharaSaveData[i][0]][7]][1], ClothesColor[CharaData[OutCharaSaveData[i][0]][7]][2]),
						RGB(SkinColor[CharaData[OutCharaSaveData[i][0]][8]][0], SkinColor[CharaData[OutCharaSaveData[i][0]][8]][1], SkinColor[CharaData[OutCharaSaveData[i][0]][8]][2]),
						RGB(LineColor[CharaData[OutCharaSaveData[i][0]][9]][0], LineColor[CharaData[OutCharaSaveData[i][0]][9]][1], LineColor[CharaData[OutCharaSaveData[i][0]][9]][2]),
						RGB(EyeColor[CharaData[OutCharaSaveData[i][0]][10]][0], EyeColor[CharaData[OutCharaSaveData[i][0]][10]][1], EyeColor[CharaData[OutCharaSaveData[i][0]][10]][2]),
						hdcBody, bodybmp)
					);
					BitBlt(bdParty.back()->hdcColoredBody, 0, 0, bdParty.back()->bodybmp.bmWidth, bdParty.back()->bodybmp.bmHeight, hdcBodyMask, 0, 0, MERGEPAINT);
				}
				if (DRAW_MODE == 0) main_Surface->ReleaseDC(hdcSurface);
*/				for (int i = 0;i < CharaSaveData.size();i++){
					int chaNum = CharaSaveData[i][0];
					partyChara.push_back(new Human(
						hdcSurface,
						fcBoss->hdcColoredFace,
						hdcFaceMask,
						fcFollower->hdcColoredFace,
						hdcFollowerFaceMask,
//						bdBoss[chaNum]->hdcColoredBody,
//						bdParty[i]->hdcColoredBody,
						hdcBody,
						hdcBodyMask,
						fcBoss->facebmp,
						fcFollower->facebmp,
//						bdBoss[chaNum]->bodybmp,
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
						CharaSaveDataName[i],		//キャラの名前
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
						CharaSaveData[i][2],			//キャラのパンチ力
						CharaSaveData[i][3],			//キャラのキック力
						CharaSaveData[i][4],			//キャラの武器力
						CharaSaveData[i][5],			//キャラの投げ
						CharaSaveData[i][6],			//キャラの素早さ
						CharaSaveData[i][7],			//キャラのばね
						CharaSaveData[i][8],			//キャラの防御力
						CharaSaveData[i][9],			//キャラの打たれ強さ
						CharaSaveData[i][10],			//キャラの気力
						CharaSaveData[i][10],			//キャラの気力上限
						CharaSaveData[i][11],			//キャラの体力
						CharaSaveData[i][11],			//キャラの体力上限
						SpecialSaveData[i],		//使える必殺技
						ClothesColor[CharaData[chaNum][7]],
						SkinColor[CharaData[chaNum][8]],
						LineColor[CharaData[chaNum][9]],
						EyeColor[CharaData[chaNum][10]],
						0			//バーの位置
					));
					partyChara.back()->status->eStatus = CharaSaveData[i][12];
					partyChara.back()->status->sStatus = CharaSaveData[i][13];
					partyChara.back()->status->pDivide = CharaSaveData[i][14];
					partyChara.back()->status->kDivide = CharaSaveData[i][15];
					partyChara.back()->status->wDivide = CharaSaveData[i][16];
					partyChara.back()->status->tDivide = CharaSaveData[i][17];
					partyChara.back()->status->aDivide = CharaSaveData[i][18];
					partyChara.back()->status->jDivide = CharaSaveData[i][19];
					partyChara.back()->status->gDivide = CharaSaveData[i][20];
					partyChara.back()->status->hDivide = CharaSaveData[i][21];
					partyChara.back()->status->eDivide = CharaSaveData[i][22];
					partyChara.back()->status->sDivide = CharaSaveData[i][23];
					partyChara.back()->status->experience = CharaSaveData[i][24];
					for (int j = 0;j < UnuseSaveData[i].size();j++){
						partyChara.back()->status->special[UnuseSaveData[i][j]] = 1;
						partyChara.back()->status->specialdefault[UnuseSaveData[i][j]] = 1;
					}
					partyComa.push_back(new COMAction(
						partyChara.back(),
						stg,			//地形
						ststcha[stg->colorType],		//文字
						spc[1],			//台詞データ
						COMDataName[partyChara.back()->status->COMdata],		//思考情報
						COMData[partyChara.back()->status->COMdata]		//思考情報
					));
					partyComa.back()->targetOperations = CharaSaveData[i][26];
					partyComa.back()->styleOperations = CharaSaveData[i][27];
					partyComa.back()->speedOperations = CharaSaveData[i][28];
					partyComa.back()->weaponOperations = CharaSaveData[i][29];
				}
				for (int i = 0;i < OutCharaSaveData.size();i++){
					int chaNum = OutCharaSaveData[i][0];
					outChara.push_back(new Human(
						hdcSurface,
						fcBoss->hdcColoredFace,
						hdcFaceMask,
						fcFollower->hdcColoredFace,
						hdcFollowerFaceMask,
//						bdBoss[chaNum]->hdcColoredBody,
//						bdParty[i + CharaSaveData.size()]->hdcColoredBody,
						hdcBody,
						hdcBodyMask,
						fcBoss->facebmp,
						fcFollower->facebmp,
//						bdBoss[chaNum]->bodybmp,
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
						OutCharaSaveDataName[i],		//キャラの名前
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
						OutCharaSaveData[i][2],			//キャラのパンチ力
						OutCharaSaveData[i][3],			//キャラのキック力
						OutCharaSaveData[i][4],			//キャラの武器力
						OutCharaSaveData[i][5],			//キャラの投げ
						OutCharaSaveData[i][6],			//キャラの素早さ
						OutCharaSaveData[i][7],			//キャラのばね
						OutCharaSaveData[i][8],			//キャラの防御力
						OutCharaSaveData[i][9],			//キャラの打たれ強さ
						OutCharaSaveData[i][10],			//キャラの気力
						OutCharaSaveData[i][10],			//キャラの気力上限
						OutCharaSaveData[i][11],			//キャラの体力
						OutCharaSaveData[i][11],			//キャラの体力上限
						OutSpecialSaveData[i],		//使える必殺技
						ClothesColor[CharaData[chaNum][7]],
						SkinColor[CharaData[chaNum][8]],
						LineColor[CharaData[chaNum][9]],
						EyeColor[CharaData[chaNum][10]],
						0			//バーの位置
					));
					outChara.back()->status->eStatus = OutCharaSaveData[i][12];
					outChara.back()->status->sStatus = OutCharaSaveData[i][13];
					outChara.back()->status->pDivide = OutCharaSaveData[i][14];
					outChara.back()->status->kDivide = OutCharaSaveData[i][15];
					outChara.back()->status->wDivide = OutCharaSaveData[i][16];
					outChara.back()->status->tDivide = OutCharaSaveData[i][17];
					outChara.back()->status->aDivide = OutCharaSaveData[i][18];
					outChara.back()->status->jDivide = OutCharaSaveData[i][19];
					outChara.back()->status->gDivide = OutCharaSaveData[i][20];
					outChara.back()->status->hDivide = OutCharaSaveData[i][21];
					outChara.back()->status->eDivide = OutCharaSaveData[i][22];
					outChara.back()->status->sDivide = OutCharaSaveData[i][23];
					outChara.back()->status->experience = OutCharaSaveData[i][24];
					for (int j = 0;j < OutUnuseSaveData[i].size();j++){
						outChara.back()->status->special[OutUnuseSaveData[i][j]] = 1;
						outChara.back()->status->specialdefault[UnuseSaveData[i][j]] = 1;
					}
					outComa.push_back(new COMAction(
						outChara.back(),
						stg,			//地形
						ststcha[stg->colorType],		//文字
						spc[1],			//台詞データ
						COMDataName[outChara.back()->status->COMdata],		//思考情報
						COMData[outChara.back()->status->COMdata]		//思考情報
					));
					outComa.back()->targetOperations = OutCharaSaveData[i][26];
					outComa.back()->styleOperations = OutCharaSaveData[i][27];
					outComa.back()->speedOperations = OutCharaSaveData[i][28];
					outComa.back()->weaponOperations = OutCharaSaveData[i][29];
				}
				//イベント反映
				ChangeCountry.clear();
				ChangeArea.clear();
				MapProperty.clear();
				gambleOn = EventSaveData[0];
				sankichileaveOn = EventSaveData[1];
				endingOn = EventSaveData[2];
				consistentDifficulty = EventSaveData[3];
				solitaryOn = EventSaveData[4];
				for (int i = 0;i < InputSwitch.size();i++){
					eventOn.push_back(false);
				}
				for (int i = 0;i < EventSwitchSaveData.size();i++){
					if (EventSwitchSaveData[i] >= eventSwitch.size()){
						for (int j = eventSwitch.size();j <= EventSwitchSaveData[i];j++){
							eventSwitch.push_back(false);
						}
					}
					eventSwitch[EventSwitchSaveData[i]] = true;
				}
				for (int i = 0;i < EventOnSaveData.size();i++){
					eventOn[EventOnSaveData[i]] = true;
				}
				for (int i = 0;i < ChangeCountrySaveData.size();i++){
					specialCountry.push_back(ChangeCountrySaveData[i]);
				}
				for (int i = 0;i < ChangeAreaSaveData.size();i++){
					specialArea.push_back(ChangeAreaSaveData[i]);
				}
				for (int i = 0;i < MapPropertySaveData.size();i++){
					mapProperty.push_back(MapPropertySaveData[i]);
				}
				for (int i = 0;i < FamilyNumSaveData.size();i++){
					//一家出現
					int fmEventNum = EventNum[FamilyNumSaveData[i]];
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
							FamilyNumSaveData[i]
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
							FamilyNumSaveData[i]
						));
					}
				}
				for (int i = 0;i < TimeEventSaveData.size();i++){
					timeEvent.push_back(TimeEventSaveData[i]);
				}
				if (ExpandEventSaveData.size() > 0){
					battleOkotoOn = ExpandEventSaveData[0];
				}
				
				saveOn = true;
				Menu = -2;
				cursorCount = 0;
				playerNumOn = false;
				COMNumOn = false;
				charaSelectOn = false;
				partyHitOn = false;
				menuCursorX = 0;
				menuCursorY = 0;
				charaInitOn = false;
				SaveDataOn.clear();
				nameSaveData.clear();
				totalSaveData.clear();
				useSaveData.clear();
				CharaSaveData.clear();
				CharaSaveDataName.clear();
				SpecialSaveDataSet.clear();
				SpecialSaveData.clear();
				UnuseSaveDataSet.clear();
				UnuseSaveData.clear();
				OutCharaSaveData.clear();
				OutCharaSaveDataName.clear();
				OutSpecialSaveDataSet.clear();
				OutSpecialSaveData.clear();
				OutUnuseSaveDataSet.clear();
				OutUnuseSaveData.clear();
				EfficacySaveDataSet = "";
				EfficacySaveData.clear();
				UnuseEfficacySaveDataSet = "";
				UnuseEfficacySaveData.clear();
				PlayerSaveData.clear();
				PlayerItemSaveDataSet.clear();
				PlayerItemSaveData.clear();
				PlayerEquipmentSaveDataSet.clear();
				PlayerEquipmentSaveData.clear();
				PlayerPutItemSaveDataSet.clear();
				PlayerPutItemSaveData.clear();
				EstablishSaveData.clear();
				AreaSaveData.clear();
				EventSaveDataSet.clear();
				EventSwitchSaveData.clear();
				EventOnSaveData.clear();
				FamilyNumSaveData.clear();
				TimeEventSaveData.clear();
				EventSaveData.clear();
				ChangeCountrySaveData.clear();
				ChangeAreaSaveData.clear();
				MapPropertySaveData.clear();
				CharaChangeSaveData.clear();
				ExpandEventSaveData.clear();
				thisstr = "";
				passstr = "";
			}else{
				tradeFlow = 0;
				menuCursorX = 1;
				CharaSaveData.clear();
				CharaSaveDataName.clear();
				SpecialSaveDataSet.clear();
				SpecialSaveData.clear();
				UnuseSaveDataSet.clear();
				UnuseSaveData.clear();
				OutCharaSaveData.clear();
				OutCharaSaveDataName.clear();
				OutSpecialSaveDataSet.clear();
				OutSpecialSaveData.clear();
				OutUnuseSaveDataSet.clear();
				OutUnuseSaveData.clear();
				EfficacySaveDataSet = "";
				EfficacySaveData.clear();
				UnuseEfficacySaveDataSet = "";
				UnuseEfficacySaveData.clear();
				PlayerSaveData.clear();
				PlayerItemSaveDataSet.clear();
				PlayerItemSaveData.clear();
				PlayerEquipmentSaveDataSet.clear();
				PlayerEquipmentSaveData.clear();
				PlayerPutItemSaveDataSet.clear();
				PlayerPutItemSaveData.clear();
				EstablishSaveData.clear();
				AreaSaveData.clear();
				EventSaveDataSet.clear();
				EventSwitchSaveData.clear();
				EventOnSaveData.clear();
				FamilyNumSaveData.clear();
				TimeEventSaveData.clear();
				EventSaveData.clear();
				ChangeCountrySaveData.clear();
				ChangeAreaSaveData.clear();
				MapPropertySaveData.clear();
				CharaChangeSaveData.clear();
				ExpandEventSaveData.clear();
				str = "でーたを　ろーどできません";
				delete spchas[0];
				spchas[0] = new SpeakChara(stcha[0], str);
				speakCount[0] = 500 / (speakSpeed + 1);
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
	str = "心　げーむないようの　つづき　心";
	stcha[0]->Draw(hdcSurface, str, 192, 96);
/*	if (tradeFlow == 0){
		if (rnd == 0){
			str = "しゅうりょうは　ＥＳＣぼたんを　おしましょう！";
			stcha[0]->Draw(hdcSurface, str, 144, 368);
		}else if (rnd == 1){
			str = "りせっとは　Ｆ１ぼたんを　おしましょう！";
			stcha[0]->Draw(hdcSurface, str, 160, 368);
		}else if (rnd == 2){
			str = "Ｆ２ぼたんは　きゃらの　りょういきひょうじ";
			stcha[0]->Draw(hdcSurface, str, 160, 368);
		}else if (rnd == 3){
			str = "Ｆ３ぼたんは　あたりはんていを　ひょうじするぞ！";
			stcha[0]->Draw(hdcSurface, str, 128, 368);
		}else if (rnd == 4){
			str = "Ｆ４ぼたんは　ぼうぎょはんていを　ひょうじ";
			stcha[0]->Draw(hdcSurface, str, 160, 368);
		}else if (rnd == 5){
			str = "Ｆ５ぼたんは　ふぃにっしゅこうげきの　はんていをひょうじだ！";
			stcha[0]->Draw(hdcSurface, str, 80, 368);
		}else if (rnd == 6){
			str = "Ｆ６ぼたんは　もちあげはんていを　ひょうじします";
			stcha[0]->Draw(hdcSurface, str, 128, 368);
		}else if (rnd == 7){
			str = "Ｆ１２ぼたんで　ＦＰＳを　ひょうじできるぞ！";
			stcha[0]->Draw(hdcSurface, str, 144, 368);
		}
		str = "きろくする";
		stcha[0]->Draw(hdcSurface, str, 272, 192);
		str = "きろくしない";
		stcha[0]->Draw(hdcSurface, str, 272, 224);
		if (cursorCount < 16){
			str = "＞";
			if (menuCursorY == 0){
				stcha[0]->Draw(hdcSurface, str, 256, 192);
			}else if (menuCursorY == 1){
				stcha[0]->Draw(hdcSurface, str, 256, 224);
			}
		}
*/	for (int i = 0;i < SaveDataOn.size();i++){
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
		str = "ろーどしますか？";
		stcha[0]->Draw(hdcSurface, str, 96, 416);
		str = "ろーどする　　　やっぱりやめる";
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

/*	for (int i = 0;i < nameSaveData.size();i++){
		for (int j = 0;j < nameSaveData[i].size();j++){
			m_Text.Draw(10 + j * 150, i * 20, 0xff00ffff, "nameSD[%d] = %s", i, (LPCTSTR)nameSaveData[i][j].c_str());
		}
	}
*/	
	for (int i = 0;i < strvec.size();i++){
		m_Text.Draw(0, -200 + i * 15, 0xffff0000, "strvec[%d] = %s", i, (LPCTSTR)strvec[i]->c_str());
	}
//	m_Text.Draw(250, 20, 0xffffffff, "strs = %s", (LPCTSTR)strs.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "str = %s", (LPCTSTR)str.c_str());
//	m_Text.Draw(250, 40, 0xffffffff, "thisstr = %s", (LPCTSTR)thisstr.c_str());
//	m_Text.Draw(250, 60, 0xffffffff, "passstr = %s", (LPCTSTR)passstr.c_str());
//	m_Text.Draw(250, 60, 0xffffffff, "EfficacySaveDataSet = %s", (LPCTSTR)EfficacySaveDataSet.c_str());
//	if (!CharaSaveData.empty()) m_Text.Draw(250, 100, 0xffffffff, "CharaSaveData[0][26] = %d", CharaSaveData[3][26]);
//	if (!CharaSaveData.empty()) m_Text.Draw(250, 120, 0xffffffff, "CharaSaveData[0][27] = %d", CharaSaveData[3][27]);
//	if (!CharaSaveData.empty()) m_Text.Draw(250, 140, 0xffffffff, "CharaSaveData[0][28] = %d", CharaSaveData[3][28]);
//	if (!CharaSaveData.empty()) m_Text.Draw(250, 160, 0xffffffff, "CharaSaveData[0][29] = %d", CharaSaveData[3][29]);
}


//キャラ選択
void CScreenStage::CharaSelect(void)
{
/*	if (inpc[0]->startPush > 0 || inpc[0]->punchPush > 0){
		Menu = 0;
		cursorCount = 0;
		bgms[0]->stop();
		if (bgms[0]) delete bgms[0];
		bgms[0] = NULL;
		//サウンド読み込み
		sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
		sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		bgms[0]->play(true);
	}
*/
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
	
//	if (bgms[0] && !bgms[0]->isPlaying()) bgms[0]->play(true);
	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;
	if (xPush != 0) sound[23]->play(false);
/*	if (charaInitOn){
		thisChaNum.push_back(0);
		thisChaNum.push_back(1);
		thisChaNum.push_back(2);
		thisChaNum.push_back(3);
		vector<int> initChaNum;		//初期キャラ
		initChaNum.push_back(0);
		initChaNum.push_back(2);
		initChaNum.push_back(4);
		initChaNum.push_back(5);
		//画像読み込み
		if (DRAW_MODE == 0) hrs = main_Surface->GetDC(&hdcSurface);
		for (int i = 0;i < bdParty.size();i++){
			delete bdParty[i];
		}
		bdParty.clear();
		for (int i = 0;i < initChaNum.size();i++){
			bdParty.push_back(new BodyGraphic(hdcSurface, RGB(CharaData[initChaNum[i]][7], CharaData[initChaNum[i]][8], CharaData[initChaNum[i]][9]), hdcBody, bodybmp));
			BitBlt(bdParty.back()->hdcColoredBody, 0, 0, bdParty.back()->bodybmp.bmWidth, bdParty.back()->bodybmp.bmHeight, hdcBodyMask, 0, 0, MERGEPAINT);
		}
		if (DRAW_MODE == 0) main_Surface->ReleaseDC(hdcSurface);
		for (int i = 0;i < 4;i++){
			partyStatus.push_back(new Party());
		}
		for (int i = 0;i < partyStatus.size();i++){
			partyStatus[i]->money = 200;
		}
		for (int i = 0;i < initChaNum.size();i++){
			int chaNum = initChaNum[i];
			partyChara.push_back(new Human(
				hdcSurface,
				fcBoss->hdcColoredFace,
				hdcFaceMask,
//				bdBoss[chaNum]->hdcColoredBody,
				bdParty[i]->hdcColoredBody,
				hdcBodyMask,
				fcBoss->facebmp,
//				bdBoss[chaNum]->bodybmp,
				bdParty[i]->bodybmp,
				CharaDataName[chaNum],		//キャラの名前
				NULL,		//入力値クラス
				0,  			//プレイヤーの識別
				0,  			//味方の識別
				CharaData[chaNum][4],  			//ＣＰＵ思考の識別
				CharaData[chaNum][0],	 			//顔の識別
				chaNum,	 			//キャラ番号
				true,			//ボス判定
				CharaData[chaNum][6],  			//所持金
				charX[0],					//キャラのx座標
				charY[0],					//キャラのy座標
				0.0,					//キャラのz座標
				topographyZ,		//地形情報
				1,				//キャラの向き 0:左、1:右
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 0),			//キャラのパンチ力
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 1),			//キャラのキック力
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 2),			//キャラの武器力
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 3),			//キャラの投げ
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 4),			//キャラの素早さ
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 5),			//キャラのばね
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 6),			//キャラの防御力
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 7),			//キャラの打たれ強さ
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力上限
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力
				cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力上限
				SpecialData[chaNum],		//使える必殺技
				0			//バーの位置
			));
			partyComa.push_back(new COMAction(
				partyChara.back(),
				stg,			//地形
				ststcha[stg->colorType],		//文字
				spc[1],			//台詞データ
				COMDataName[chaNum],		//思考情報
				COMData[chaNum]		//思考情報
			));
		}
		specialEfficacy.resize(16);
		for (int i = 0;i < specialEfficacy.size();i++){
			specialEfficacy[i] = 0;
		}
		charaInitOn = false;
	}
*/	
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
			stcha[0]->Draw(hdcSurface, str, 176 + menuCursorX * 64, 160);
		}
		//カーソル表示位置
		if (xPush > 0) menuCursorX++;
		else if (xPush < 0) menuCursorX--;
		if (menuCursorX < 0) menuCursorX = 0;
		else if (menuCursorX >= 4) menuCursorX = 3;
		str = "１Ｐ　　２Ｐ　　３Ｐ　　４Ｐ";
		stcha[0]->Draw(hdcSurface, str, 192, 160);
		if (punchPush > 0){
			sound[23]->play(false);
			playerNumOn = true;
			playerNum = menuCursorX + 1;
			if (specialEfficacy[2] < 2 || playerNum == 3) menuCursorX = 1;
			else if (specialEfficacy[2] == 2 && specialEfficacy[3] != 2) menuCursorX = 2;
			else if (specialEfficacy[2] == 2 && specialEfficacy[3] == 2 && playerNum == 2) menuCursorX = 2;
			else if (specialEfficacy[2] == 2 && specialEfficacy[3] == 2) menuCursorX = 3;
			if (playerNum == 4){
				COMNumOn = true;
				COMNum = 0;
				menuCursorX = 0;
			}
		}else if (kickPush > 0){
			if (saveOn){
				Menu = -4;
				cursorCount = 0;
				playerNumOn = false;
				COMNumOn = false;
				charaSelectOn = false;
				partyHitOn = false;
				menuCursorX = 0;
				menuCursorY = 0;
				charaInitOn = true;
				tradeFlow = 0;
				menuCursorY = 1;
				guidanceOn = true;
				leadingCharaNum[0] = 0;
				leadingCharaNum[1] = 2;
				leadingCharaNum[2] = 4;
				leadingCharaNum[3] = 5;
				thisChaNum.clear();
				for (int i = 0;i < partyStatus.size();i++){
					delete partyStatus[i];
				}
				partyStatus.clear();
				for (int i = 0;i < partyComa.size();i++){
					if (partyComa[i]) delete partyComa[i];
				}
				partyComa.clear();
				for (int i = 0;i < outComa.size();i++){
					if (outComa[i]) delete outComa[i];
				}
				outComa.clear();
				for (int i = 0;i < partyChara.size();i++){
					if (partyChara[i]) delete partyChara[i];
				}
				partyChara.clear();
				for (int i = 0;i < outChara.size();i++){
					if (outChara[i]) delete outChara[i];
				}
				outChara.clear();
				eventSwitch.clear();
				eventOn.clear();
				for (int i = 0;i < fm.size();i++){
					delete fm[i];
				}
				fm.clear();
				SaveDataOn.clear();
				nameSaveData.clear();
				totalSaveData.clear();
				useSaveData.clear();
				CharaSaveData.clear();
				CharaSaveDataName.clear();
				SpecialSaveDataSet.clear();
				SpecialSaveData.clear();
				UnuseSaveDataSet.clear();
				UnuseSaveData.clear();
				OutCharaSaveData.clear();
				OutCharaSaveDataName.clear();
				OutSpecialSaveDataSet.clear();
				OutSpecialSaveData.clear();
				OutUnuseSaveDataSet.clear();
				OutUnuseSaveData.clear();
				EfficacySaveDataSet = "";
				EfficacySaveData.clear();
				UnuseEfficacySaveDataSet = "";
				UnuseEfficacySaveData.clear();
				PlayerSaveData.clear();
				PlayerItemSaveDataSet.clear();
				PlayerItemSaveData.clear();
				PlayerEquipmentSaveDataSet.clear();
				PlayerEquipmentSaveData.clear();
				PlayerPutItemSaveDataSet.clear();
				PlayerPutItemSaveData.clear();
				EstablishSaveData.clear();
				AreaSaveData.clear();
				EventSaveDataSet.clear();
				EventSwitchSaveData.clear();
				EventOnSaveData.clear();
				FamilyNumSaveData.clear();
				TimeEventSaveData.clear();
				specialEfficacy.clear();
				EventSaveData.clear();
				ChangeCountrySaveData.clear();
				ChangeAreaSaveData.clear();
				MapPropertySaveData.clear();
				CharaChangeSaveData.clear();
				ExpandEventSaveData.clear();
				if (stg){
					delete stg;
					stg = NULL;
				}
			}else{
				Menu = -1;
				cursorCount = 0;
				bgms[0]->stop();
				if (bgms[0]) delete bgms[0];
				bgms[0] = NULL;
				for (int i = 2;i < techteiSound.size();i++){
					if (techteiSound[i]) delete techteiSound[i];
					techteiSound[i] = NULL;
				}
				for (int i = 36;i < speechSound.size();i++){
					if (speechSound[i]) delete speechSound[i];
					speechSound[i] = NULL;
				}
				for (int i = 0;i < eventSound.size();i++){
					if (eventSound[i]) delete eventSound[i];
					eventSound[i] = NULL;
				}
				for (int i = 0;i < bdNeutral.size();i++){
					delete bdNeutral[i];
				}
				bdNeutral.clear();
				for (int i = 0;i < supportingChara.size();i++){
					delete supportingChara[i];
				}
				supportingChara.clear();
			}
		}
	}else{
		if (playerNum == 1){
			str = "１Ｐ";
			stcha[0]->Draw(hdcSurface, str, 192, 160);
			str = "２Ｐ　　３Ｐ　　４Ｐ";
			stcha[1]->Draw(hdcSurface, str, 256, 160);
		}else if (playerNum == 2){
			str = "２Ｐ";
			stcha[0]->Draw(hdcSurface, str, 256, 160);
			str = "１Ｐ　　　　　　３Ｐ　　４Ｐ";
			stcha[1]->Draw(hdcSurface, str, 192, 160);
		}else if (playerNum == 3){
			str = "３Ｐ";
			stcha[0]->Draw(hdcSurface, str, 320, 160);
			str = "１Ｐ　　２Ｐ　　　　　　４Ｐ";
			stcha[1]->Draw(hdcSurface, str, 192, 160);
		}else if (playerNum == 4){
			str = "４Ｐ";
			stcha[0]->Draw(hdcSurface, str, 384, 160);
			str = "１Ｐ　　２Ｐ　　３Ｐ";
			stcha[1]->Draw(hdcSurface, str, 192, 160);
		}
		//ＣＯＭ人数選択
		if (!COMNumOn){
			if (cursorCount < 16){
				str = "＞";
				stcha[0]->Draw(hdcSurface, str, 176 + menuCursorX * 64, 224);
			}
			//カーソル表示位置
			if (xPush > 0) menuCursorX++;
			else if (xPush < 0) menuCursorX--;
			if (menuCursorX < 0) menuCursorX = 0;
			else if (menuCursorX >= 2 && (specialEfficacy[2] < 2 || playerNum == 3)) menuCursorX = 1;
			else if (menuCursorX >= 3 && specialEfficacy[2] == 2 && specialEfficacy[3] != 2) menuCursorX = 2;
			else if (menuCursorX >= 3 && specialEfficacy[2] == 2 && specialEfficacy[3] == 2 && playerNum == 2) menuCursorX = 2;
			else if (menuCursorX >= 4 && specialEfficacy[2] == 2 && specialEfficacy[3] == 2) menuCursorX = 3;
			if (punchPush > 0){
				sound[23]->play(false);
				COMNumOn = true;
				COMNum = menuCursorX;
				menuCursorX = 0;
			}else if (kickPush > 0){
				playerNumOn = false;
				menuCursorX = playerNum - 1;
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
				if (COMNum == 0){
					str = "０Ｃ";
					stcha[0]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[1]->Draw(hdcSurface, str, 256, 224);
				}else if (COMNum == 1){
					str = "０Ｃ";
					stcha[1]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[0]->Draw(hdcSurface, str, 256, 224);
				}
			}else if (specialEfficacy[2] == 2 && specialEfficacy[3] != 2){
				if (COMNum == 0){
					str = "０Ｃ";
					stcha[0]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[1]->Draw(hdcSurface, str, 256, 224);
					str = "２Ｃ";
					stcha[1]->Draw(hdcSurface, str, 320, 224);
				}else if (COMNum == 1){
					str = "０Ｃ";
					stcha[1]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[0]->Draw(hdcSurface, str, 256, 224);
					str = "２Ｃ";
					stcha[1]->Draw(hdcSurface, str, 320, 224);
				}else if (COMNum == 2){
					str = "０Ｃ";
					stcha[1]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[1]->Draw(hdcSurface, str, 256, 224);
					str = "２Ｃ";
					stcha[0]->Draw(hdcSurface, str, 320, 224);
				}
			}else{
				if (COMNum == 0){
					str = "０Ｃ";
					stcha[0]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[1]->Draw(hdcSurface, str, 256, 224);
					str = "２Ｃ";
					stcha[1]->Draw(hdcSurface, str, 320, 224);
					str = "３Ｃ";
					stcha[1]->Draw(hdcSurface, str, 384, 224);
				}else if (COMNum == 1){
					str = "０Ｃ";
					stcha[1]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[0]->Draw(hdcSurface, str, 256, 224);
					str = "２Ｃ";
					stcha[1]->Draw(hdcSurface, str, 320, 224);
					str = "３Ｃ";
					stcha[1]->Draw(hdcSurface, str, 384, 224);
				}else if (COMNum == 2){
					str = "０Ｃ";
					stcha[1]->Draw(hdcSurface, str, 192, 224);
					str = "１Ｃ";
					stcha[1]->Draw(hdcSurface, str, 256, 224);
					str = "２Ｃ";
					stcha[0]->Draw(hdcSurface, str, 320, 224);
					str = "３Ｃ";
					stcha[1]->Draw(hdcSurface, str, 384, 224);
				}else if (COMNum == 3){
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
//					int chaNum = thisChaNum[menuCursorX];
					if (nowChara.size() < playerNum){
						chara.push_back(partyChara[thisChaNum[menuCursorX]]);
						delete chara.back()->inpc;
						chara.back()->inpc = inpc[nowChara.size()];
						chara.back()->status->partyStatus = partyStatus[nowChara.size()];
						chara.back()->status->player = nowChara.size() + 1;
						chara.back()->status->party = nowChara.size() + 1;
						chara.back()->status->barPos = nowChara.size();
/*						chara.push_back(new Human(
							hdcSurface,
							fcBoss->hdcColoredFace, 
							bdBoss[chaNum]->hdcColoredBody,
							fcBoss->facebmp,
							bdBoss[chaNum]->bodybmp,
							CharaDataName[chaNum],		//キャラの名前
							inpc[nowChara.size()],		//入力値クラス
							nowChara.size() + 1,  			//プレイヤーの識別
							nowChara.size() + 1,  			//味方の識別
							CharaData[chaNum][4],  			//ＣＰＵ思考の識別
							CharaData[chaNum][0],	 			//顔の識別
							0,	 			//一家の識別
							true,			//ボス判定
							CharaData[chaNum][6],  			//所持金
							charX[0],					//キャラのx座標
							charY[0],					//キャラのy座標
							0.0,					//キャラのz座標
							topographyZ,		//地形情報
							1,				//キャラの向き 0:左、1:右
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 0),			//キャラのパンチ力
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 1),			//キャラのキック力
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 2),			//キャラの武器力
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 3),			//キャラの投げ
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 4),			//キャラの素早さ
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 5),			//キャラのばね
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 6),			//キャラの防御力
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 7),			//キャラの打たれ強さ
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力上限
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力上限
							SpecialData[chaNum],		//使える必殺技
							nowChara.size()			//バーの位置
						));
*/					}else{
						chara.push_back(partyChara[thisChaNum[menuCursorX]]);
						chara.back()->status->partyStatus = partyStatus[nowChara.size()];
						chara.back()->status->party = nowChara.size() + 1;
						chara.back()->status->barPos = nowChara.size();
						coma.push_back(partyComa[thisChaNum[menuCursorX]]);
/*						chara.push_back(new Human(
							hdcSurface,
							fcBoss->hdcColoredFace, 
							bdBoss[chaNum]->hdcColoredBody,
							fcBoss->facebmp,
							bdBoss[chaNum]->bodybmp,
							CharaDataName[chaNum],		//キャラの名前
							NULL,		//入力値クラス
							0,  			//プレイヤーの識別
							nowChara.size() + 1,  			//味方の識別
							CharaData[chaNum][4],  			//ＣＰＵ思考の識別
							CharaData[chaNum][0],	 			//顔の識別
							0,	 			//一家の識別
							true,			//ボス判定
							CharaData[chaNum][6],  			//所持金
							charX[0],					//キャラのx座標
							charY[0],					//キャラのy座標
							0.0,					//キャラのz座標
							topographyZ,		//地形情報
							1,				//キャラの向き 0:左、1:右
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 0),			//キャラのパンチ力
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 1),			//キャラのキック力
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 2),			//キャラの武器力
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 3),			//キャラの投げ
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 4),			//キャラの素早さ
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 5),			//キャラのばね
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 6),			//キャラの防御力
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 7),			//キャラの打たれ強さ
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 8),			//キャラの気力上限
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力
							cas->StatusVal(CharaData[chaNum][1], CharaData[chaNum][2], CharaData[chaNum][3], 9),			//キャラの体力上限
							SpecialData[chaNum],		//使える必殺技
							nowChara.size()			//バーの位置
						));
						coma.push_back(new COMAction(
							chara.back(),
							stg,			//地形
							stcha[0],		//文字
							spc[1],			//台詞データ
							COMDataName[chaNum],		//思考情報
							COMData[chaNum]		//思考情報
						));
*/					}
					nowChara.push_back(menuCursorX);
					menuCursorX = 0;
				}
				if (nowChara.size() == playerNum + COMNum){
					menuCursorX = partyHit;
					charaSelectOn = true;
				}else{
					if (cursorCount < 16){
						if (nowChara.size() < playerNum){
							if (nowChara.size() == 0) str = "1P";
							else if (nowChara.size() == 1) str = "2P";
							else if (nowChara.size() == 2) str = "3P";
							else if (nowChara.size() == 3) str = "4P";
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
							for (int i = 0;i < nowChara.size();i++){
								if (nowChara[i] == menuCursorX){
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
							for (int i = 0;i < nowChara.size();i++){
								if (nowChara[i] == menuCursorX){
									menuCursorX--;
									CursorOn = true;
								}
							}
						}while (CursorOn);
					}else if (xPush == 0){
						bool CursorOn;
						do {
							CursorOn = false;
							for (int i = 0;i < nowChara.size();i++){
								if (nowChara[i] == menuCursorX){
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
							for (int i = 0;i < nowChara.size();i++){
								if (nowChara[i] == menuCursorX){
									menuCursorX++;
									CursorOn = true;
								}
							}
						}while (CursorOn);
					}else if (menuCursorX >= 4){
						menuCursorX--;
						bool CursorOn;
						do {
							CursorOn = false;
							for (int i = 0;i < nowChara.size();i++){
								if (nowChara[i] == menuCursorX){
									menuCursorX--;
									CursorOn = true;
								}
							}
						}while (CursorOn);
					}
				}
				//キャンセル
				if (kickPush > 0){
					if (nowChara.size() > 0){
						menuCursorX = nowChara.back();
						nowChara.pop_back();
						if (!coma.empty()){
//							delete coma.back();
							coma.pop_back();
						}
//						delete chara.back();
						chara.back()->inpc = new Inputconvert();
						chara.back()->status->partyStatus = NULL;
						chara.back()->status->player = 0;
						chara.back()->status->party = 0;
						chara.back()->status->barPos = 0;
						chara.pop_back();
					}else{
						COMNumOn = false;
						menuCursorX = COMNum;
						nowChara.clear();
/*						for (int i = 0;i < coma.size();i++){
							delete coma[i];
						}
*/						coma.clear();
						for (int i = 0;i < chara.size();i++){
							chara[i]->inpc = new Inputconvert();
							chara.back()->status->partyStatus = NULL;
							chara[i]->status->player = 0;
							chara[i]->status->party = 0;
							chara[i]->status->barPos = 0;
//							delete chara[i];
						}
						chara.clear();
						if (playerNum == 4){
							playerNumOn = false;
							menuCursorX = playerNum - 1;
						}
					}
				}
				for (int i = 0;i < nowChara.size();i++){
					if (i < playerNum){
						if (i == 0) str = "1P";
						else if (i == 1) str = "2P";
						else if (i == 2) str = "3P";
						else if (i == 3) str = "4P";
					}else{
						str = "Co";
					}
					stcha[0]->Draw(hdcSurface, str, 160 + nowChara[i] * 80, 280);
				}
			}else{
				//味方同士の当たり判定
				if (!partyHitOn){
					if (cursorCount < 16){
						str = "＞";
						stcha[0]->Draw(hdcSurface, str, 160 + menuCursorX * 224, 336);
					}
					//カーソル表示位置
					if (xPush > 0) menuCursorX++;
					else if (xPush < 0) menuCursorX--;
					if (menuCursorX < 0) menuCursorX = 0;
					else if (menuCursorX >= 2) menuCursorX = 1;
					if (menuCursorX == 0) partyHit = false;
					else partyHit = true;
					if (punchPush > 0){
						sound[23]->play(false);
						partyHitOn = true;
						menuCursorX = 0;
					}else if (kickPush > 0){
						charaSelectOn = false;
						menuCursorX = 0;
						nowChara.clear();
	/*					for (int i = 0;i < coma.size();i++){
							delete coma[i];
						}
						coma.clear();
						for (int i = 0;i < chara.size();i++){
							delete chara[i];
						}
						chara.clear();
	*/					coma.clear();
						for (int i = 0;i < chara.size();i++){
							chara[i]->inpc = new Inputconvert();
							chara.back()->status->partyStatus = NULL;
							chara[i]->status->player = 0;
							chara[i]->status->party = 0;
							chara[i]->status->barPos = 0;
						}
						chara.clear();
					}
					for (int i = 0;i < nowChara.size();i++){
						if (i < playerNum){
							if (i == 0) str = "1P";
							else if (i == 1) str = "2P";
							else if (i == 2) str = "3P";
							else if (i == 3) str = "4P";
						}else{
							str = "Co";
						}
						stcha[0]->Draw(hdcSurface, str, 160 + nowChara[i] * 80, 280);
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
						sprintf(fileChar, "Stages/Stage%d-%d.bmp", countryNum, areaNum);
						hDefaultbmp = (HBITMAP)LoadImage(
							NULL, fileChar, IMAGE_BITMAP,
							0, 0, LR_LOADFROMFILE
						);
						GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
						hdcDefault = CreateCompatibleDC(NULL);
						SelectObject(hdcDefault, hDefaultbmp);
						//拡大画像作成
//						bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//						bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//						hBackbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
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
						sprintf(fileChar, "Stages/Stage%d-%d_Object.bmp", countryNum, areaNum);
						hDefaultbmp = (HBITMAP)LoadImage(
							NULL, fileChar, IMAGE_BITMAP,
							0, 0, LR_LOADFROMFILE
						);
						GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
						hdcDefault = CreateCompatibleDC(NULL);
						SelectObject(hdcDefault, hDefaultbmp);
						//拡大画像作成
//						bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//						bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//						hObjectbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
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
//						bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//						bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//						hObjectMaskbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
						hObjectMaskbmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
						hdcObjectMask = CreateCompatibleDC(NULL);
						SelectObject(hdcObjectMask, hObjectMaskbmp);
						BitBlt(hdcObjectMask, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcMono, 0, 0, NOTSRCCOPY);
/*						GetDIBColorTable(hdcObject, 0, 256, rgb);
						rgb[transmitPalette].rgbRed = 255;
						rgb[transmitPalette].rgbGreen = 255;
						rgb[transmitPalette].rgbBlue = 255;
						SetDIBColorTable(hdcObject, 0, 256, rgb);
*/						BitBlt(hdcObject, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcObjectMask, 0, 0, MERGEPAINT);
						DeleteDC(hdcMono);
						DeleteObject(hMonobmp);
						DeleteDC(hdcDefault);
						DeleteObject(hDefaultbmp);
						//バー情報受け渡し
//						BitBlt(hdcNowConsum, 0, 0, nowconsumbmp.bmWidth, nowconsumbmp.bmHeight, cs[stg->colorType]->hdcColoredConsum, 0, 0, SRCCOPY);
						for (int i = 0;i < chara.size();i++){
//							chara[i]->Recieve(hdcNowConsum, consumbmp, dm->hdcDamage, dm->hdcDamageMask, dm->damagebmp);
							chara[i]->Recieve(cs[stg->colorType]->hdcColoredConsum, cs.back()->hdcColoredConsum, consumbmp, dm->hdcDamage, dm->hdcDamageMask, dm->damagebmp);
						}
						for (int i = 0;i < partyChara.size();i++){
//							partyChara[i]->Recieve(hdcNowConsum, consumbmp, dm->hdcDamage, dm->hdcDamageMask, dm->damagebmp);
							partyChara[i]->Recieve(cs[stg->colorType]->hdcColoredConsum, cs.back()->hdcColoredConsum, consumbmp, dm->hdcDamage, dm->hdcDamageMask, dm->damagebmp);
						}
//						BitBlt(hdcNowString, 0, 0, nowbodybmp.bmWidth, nowbodybmp.bmHeight, ststcha[stg->colorType]->hdcColoredString, 0, 0, SRCCOPY);
//						if (nowststcha) delete nowststcha;
//						nowststcha = new StringChara(hdcNowString, hdcStringMask, ststcha[stg->colorType]->stringbmp);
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
						}
						//配置
						for (int i = 0;i < chara.size();i++){
							if (chara[i]->status->party >= 1){
								chara[i]->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
								stg->StandPointReset(chara[i]->status, 0);
							}
						}
						//即時メモリ画像受け渡し
/*						for (int i = 0;i < chara.size();i++){
							if (chara[i]->status->party >= 1){
								BitBlt(hdcNowBossBody[chara[i]->status->party - 1], 0, 0, nowbodybmp.bmWidth, nowbodybmp.bmHeight, bdBoss[chara[i]->status->chaNum]->hdcColoredBody, 0, 0, SRCCOPY);
								chara[i]->hdcColoredBody = hdcNowBossBody[chara[i]->status->party - 1];
							}
						}
*/						//ステージ武器配置
						for (int i = 0;i < stg->WeaponType.size();i++){
	/*						weapon.clear();
							int weaponType = stg->WeaponType[i];
							if (weaponType / 32){		//石ころ
								weapon.push_back(11);
								weaponType = weaponType % 32;
							}
							if (weaponType / 16){		//大八車
								weapon.push_back(6);
								weaponType = weaponType % 16;
							}
							if (weaponType / 8){		//岩
								weapon.push_back(5);
								weaponType = weaponType % 8;
							}
							if (weaponType / 4){		//切り株
								weapon.push_back(4);
								weaponType = weaponType % 4;
							}
							if (weaponType / 2){		//桶
								weapon.push_back(3);
								weaponType = weaponType % 2;
							}
							if (weaponType){			//戸板
								weapon.push_back(2);
							}
	*/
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
							if (chara[i]->status->player > 0) chara[i]->status->screenX = 304.0;
						}
						//イベント初期化
						if (charaInitOn){
							for (int i = 0;i < InputSwitch.size();i++){
								eventOn.push_back(false);
							}
							for (int i = 0;i < InputSwitch.size();i++){
								if (i < InputSwitch.size() - ExtraEndNum.size() || (endingExperience && difficultyEndMax >= ExtraEndNum[i - InputSwitch.size() + ExtraEndNum.size()])){
								//一家出現
								if (InputSwitch[i].size() == 1 && InputSwitch[i][0] == 0){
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
									}
									eventOn[i] = true;
								}
								}
							}
							eventSwitch.push_back(false);
							eventSwitch[0] = true;
							charaInitOn = false;
						}
						//一家処理
/*						int fmEventNum;
						fm.push_back(new Family(
							BossNum[0],
							CharaData[BossNum[0][0]][5],
							FamilyEvent[0][0],
							FamilyData[FamilyEvent[0][0]],
							FamilyDataName[FamilyEvent[0][0]],
							FollowerDataName[FamilyEvent[0][0]],
							FamilyEvent[0][1],	//移動タイプ
							FirstMeetSpeech[0],	//初対面セリフ格納
							AfterMeetSpeech[0],	//２回目以降セリフ格納
							WinSpeech[0],			//勝利時セリフ格納
							LoseSpeech[0],		//敗北時セリフ格納
							SelectSpeech[0],		//選択セリフ格納
							ConfirmSpeech[0],		//選択確認セリフ格納
							ConfirmOnSpeech[0],	//選択確認セリフ条件格納
							YesSpeech[0],			//承諾セリフ格納
							NoSpeech[0],			//拒否セリフ格納
//							nowststcha,		//文字
							ststcha[stg->colorType],		//文字
							spc[1],			//台詞データ
							0,		//ＢＧＭ番号
							0
						));
						fm.push_back(new Family(
							BossNum[1],
							CharaData[BossNum[1][0]][5],
							FamilyEvent[1][0],
							FamilyData[FamilyEvent[1][0]],
							FamilyDataName[FamilyEvent[1][0]],
							FollowerDataName[FamilyEvent[1][0]],
							FamilyEvent[1][1],	//移動タイプ
							FirstMeetSpeech[1],	//初対面セリフ格納
							AfterMeetSpeech[1],	//２回目以降セリフ格納
							WinSpeech[1],			//勝利時セリフ格納
							LoseSpeech[1],		//敗北時セリフ格納
							SelectSpeech[1],		//選択セリフ格納
							ConfirmSpeech[1],		//選択確認セリフ格納
							ConfirmOnSpeech[1],	//選択確認セリフ条件格納
							YesSpeech[1],			//承諾セリフ格納
							NoSpeech[1],			//拒否セリフ格納
//							nowststcha,		//文字
							ststcha[stg->colorType],		//文字
							spc[1],			//台詞データ
							0,		//ＢＧＭ番号
							0
						));
						fmEventNum = 2;
						fm.push_back(new Family(
							BossNum[fmEventNum],
							CharaData[BossNum[fmEventNum][0]][5],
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
							YesSpeech[fmEventNum],			//承諾セリフ格納
							NoSpeech[fmEventNum],			//拒否セリフ格納
//							nowststcha,		//文字
							ststcha[stg->colorType],		//文字
							spc[1],			//台詞データ
							0,		//ＢＧＭ番号
							0
						));
						fmEventNum = 3;
						if (FamilyEvent[fmEventNum][0] >= 0){
							fm.push_back(new Family(
								BossNum[fmEventNum],
								CharaData[BossNum[fmEventNum][0]][5],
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
								YesSpeech[fmEventNum],			//承諾セリフ格納
								NoSpeech[fmEventNum],			//拒否セリフ格納
	//							nowststcha,		//文字
								ststcha[stg->colorType],		//文字
								spc[1],			//台詞データ
								0,		//ＢＧＭ番号
								0
							));
						}else{
							vector<int> FamilyData;	//一家データ格納
							string FamilyDataName;		//一家の名前データ
							vector<string> FollowerDataName;	//雑魚の名前データ格納
							fm.push_back(new Family(
								BossNum[fmEventNum],
								CharaData[BossNum[fmEventNum][0]][5],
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
								YesSpeech[fmEventNum],			//承諾セリフ格納
								NoSpeech[fmEventNum],			//拒否セリフ格納
	//							nowststcha,		//文字
								ststcha[stg->colorType],		//文字
								spc[1],			//台詞データ
								0,		//ＢＧＭ番号
								0
							));
						}
						fmEventNum = 4;
						if (FamilyEvent[fmEventNum][0] >= 0){
							fm.push_back(new Family(
								BossNum[fmEventNum],
								CharaData[BossNum[fmEventNum][0]][5],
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
								YesSpeech[fmEventNum],			//承諾セリフ格納
								NoSpeech[fmEventNum],			//拒否セリフ格納
	//							nowststcha,		//文字
								ststcha[stg->colorType],		//文字
								spc[1],			//台詞データ
								0,		//ＢＧＭ番号
								0
							));
						}else{
							vector<int> FamilyData;	//一家データ格納
							string FamilyDataName;		//一家の名前データ
							vector<string> FollowerDataName;	//雑魚の名前データ格納
							fm.push_back(new Family(
								BossNum[fmEventNum],
								CharaData[BossNum[fmEventNum][0]][5],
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
								YesSpeech[fmEventNum],			//承諾セリフ格納
								NoSpeech[fmEventNum],			//拒否セリフ格納
	//							nowststcha,		//文字
								ststcha[stg->colorType],		//文字
								spc[1],			//台詞データ
								0,		//ＢＧＭ番号
								0
							));
						}
						fmEventNum = 5;
						if (FamilyEvent[fmEventNum][0] >= 0){
							fm.push_back(new Family(
								BossNum[fmEventNum],
								CharaData[BossNum[fmEventNum][0]][5],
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
								YesSpeech[fmEventNum],			//承諾セリフ格納
								NoSpeech[fmEventNum],			//拒否セリフ格納
	//							nowststcha,		//文字
								ststcha[stg->colorType],		//文字
								spc[1],			//台詞データ
								0,		//ＢＧＭ番号
								0
							));
						}else{
							vector<int> FamilyData;	//一家データ格納
							string FamilyDataName;		//一家の名前データ
							vector<string> FollowerDataName;	//雑魚の名前データ格納
							fm.push_back(new Family(
								BossNum[fmEventNum],
								CharaData[BossNum[fmEventNum][0]][5],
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
								YesSpeech[fmEventNum],			//承諾セリフ格納
								NoSpeech[fmEventNum],			//拒否セリフ格納
	//							nowststcha,		//文字
								ststcha[stg->colorType],		//文字
								spc[1],			//台詞データ
								0,		//ＢＧＭ番号
								0
							));
						}
						fmEventNum = 6;
						if (FamilyEvent[fmEventNum][0] >= 0){
							fm.push_back(new Family(
								BossNum[fmEventNum],
								CharaData[BossNum[fmEventNum][0]][5],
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
								YesSpeech[fmEventNum],			//承諾セリフ格納
								NoSpeech[fmEventNum],			//拒否セリフ格納
	//							nowststcha,		//文字
								ststcha[stg->colorType],		//文字
								spc[1],			//台詞データ
								0,		//ＢＧＭ番号
								0
							));
						}else{
							vector<int> FamilyData;	//一家データ格納
							string FamilyDataName;		//一家の名前データ
							vector<string> FollowerDataName;	//雑魚の名前データ格納
							fm.push_back(new Family(
								BossNum[fmEventNum],
								CharaData[BossNum[fmEventNum][0]][5],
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
								YesSpeech[fmEventNum],			//承諾セリフ格納
								NoSpeech[fmEventNum],			//拒否セリフ格納
	//							nowststcha,		//文字
								ststcha[stg->colorType],		//文字
								spc[1],			//台詞データ
								0,		//ＢＧＭ番号
								0
							));
						}
*/						//一家初期配置
						for (int i = 0;i < fm.size();i++){
							bool duplication;
							do {
								duplication = false;
								fm[i]->countryNum = (int)(rand() * countryFileNum.size() / (1.0 + RAND_MAX));
								fm[i]->areaNum = (int)(rand() * countryFileNum[fm[i]->countryNum] / (1.0 + RAND_MAX));
								for (int j = 0;j < fm.size();j++){
									if (i != j){
										if (fm[i]->countryNum == fm[j]->countryNum && fm[i]->areaNum == fm[j]->areaNum) duplication = true;
									}
								}
								if (fm[i]->countryNum == countryNum && fm[i]->areaNum == areaNum) duplication = true;
							}while (duplication);
						}
					//	fm[0]->countryNum = 0;fm[0]->areaNum = 0;
					//	fm[1]->countryNum = 2;fm[1]->areaNum = 2;
						if (!saveOn){
							//ステージ
							countryNum = 0;
							areaNum = 0;
							//難易度
							difficulty = 3;
							//台詞速度
							speakSpeed = 2;
							//水流
							accelType = 2;
							influence = 1;
							weaponMaxNum = 6;
							enemyAppear = 4;
							secondFollower = 1;
							enemyHit = false;
							attackBalance = 2;
							guardBalance = 2;
							hardnessBalance = 2;
							specialLearning = true;
						}
						Menu = 0;
						if (playerNum + COMNum > 1) solitaryOn = false;
						thisChaNum.clear();
						cursorCount = 0;
						tradeFlow = 0;
						playerNumOn = false;
						COMNumOn = false;
						charaSelectOn = false;
						partyHitOn = false;
						nowChara.clear();
						areachangeInitOn = true;
						eventTime = 54000;
						for (int i = 0;i < specialEfficacy.size();i++){
							if (specialEfficacy[1] == 1) enemyStatusOn = false;
							else if (specialEfficacy[1] == 2) enemyStatusOn = true;
						}
						if (specialEfficacy[7] == 2) statusLimit = true;
						//中立キャラ読み込み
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
						countryNumTemp = countryNum;
						bgms[0]->stop();
						if (bgms[0]) delete bgms[0];
						bgms[0] = NULL;
						//サウンド読み込み
						sprintf(fileChar, "Bgms/Stage%d.wav", countryNum);
						sprintf(fileIntroChar, "Bgms/Stage%d.txt", countryNum);
						bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
						bgms[0]->play(true);
						//３Ｄサウンドリスナー配置
						listenerX = 320.0;
						listenerY = (406.0 - (double)(stg->topographyDepth - 1) * 4.0 / 2.0) ;
						listenerZ = 0.0;
						pDSListener->SetPosition(listenerX / 40.0, listenerZ / 40.0, -listenerY / 40.0, DS3D_IMMEDIATE);	// 位置(0,0,0)
						pDSListener->SetVelocity(0, 0, 0, DS3D_IMMEDIATE);	// 速度(0,0,0)
					}else if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
						partyHitOn = false;
						menuCursorX = partyHit;
					}
					for (int i = 0;i < nowChara.size();i++){
						if (i < playerNum){
							if (i == 0) str = "1P";
							else if (i == 1) str = "2P";
							else if (i == 2) str = "3P";
							else if (i == 3) str = "4P";
						}else{
							str = "Co";
						}
						stcha[0]->Draw(hdcSurface, str, 160 + nowChara[i] * 80, 280);
					}
					str = "＞";
					stcha[0]->Draw(hdcSurface, str, 160 + partyHit * 224, 336);
					str = "ＯＫ　　やりなおし";
					stcha[0]->Draw(hdcSurface, str, 256, 368);
				}
			}
		}
	}
	
	for (int i = 0;i < thisChaNum.size();i++){
		partyChara[thisChaNum[i]]->PaletteChange();
		if (cursorCount < 8 || (cursorCount >= 16 && cursorCount < 24)){
			BitBlt(hdcSurface, 176 + 80 * i, 256, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
			BitBlt(hdcSurface, 176 + 80 * i, 256, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
			BitBlt(hdcSurface, 176 + 80 * i, 272, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, 0, 0, SRCPAINT);
			BitBlt(hdcSurface, 176 + 80 * i, 272, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, 0, 0, SRCAND);
		}else if (cursorCount >= 8 && cursorCount < 16){
			BitBlt(hdcSurface, 176 + 80 * i, 254, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
			BitBlt(hdcSurface, 176 + 80 * i, 254, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
			BitBlt(hdcSurface, 176 + 80 * i, 270, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, 17 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, 176 + 80 * i, 270, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, 17 * 2, 0, SRCAND);
		}else if (cursorCount >= 24 && cursorCount < 32){
			BitBlt(hdcSurface, 176 + 80 * i, 254, 16 * 2, 8 * 2, hdcFaceMask, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCPAINT);
			BitBlt(hdcSurface, 176 + 80 * i, 254, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, partyChara[thisChaNum[i]]->status->face * 2 * 8, SRCAND);
			BitBlt(hdcSurface, 176 + 80 * i, 270, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcBodyMask, 34 * 2, 0, SRCPAINT);
			BitBlt(hdcSurface, 176 + 80 * i, 270, 17 * 2, 24 * 2, partyChara[thisChaNum[i]]->hdcColoredBody, 34 * 2, 0, SRCAND);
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
//	m_Text.Draw(250, 60, 0xffffffff, "introLength = %d", bgms[0]->introLength);
}


//エディット
void CScreenStage::Edit(void)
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
	
	string str;
	string strr;
	string str1;
	string str2;
	if (charaInitOn){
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
		str1 = "もーどを　えらんでください心";
		str2 = "";
		spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		speakCount[0] = 500 / (speakSpeed + 1);
		charaInitOn = false;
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

	//モード選択
	if (tradeFlow == 0){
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
		else if (menuCursorY >= 2) menuCursorY--;
		else if (yPush != 0) sound[23]->play(false);
		if (kickPush > 0){
			Menu = -1;
			saveCursor = 0;
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
			menuCursorY = 3;
			bgms[0]->stop();
			if (bgms[0]) delete bgms[0];
			bgms[0] = NULL;
		}else if (punchPush > 0){
			if (menuCursorY == 0 && endingExperience){
				tradeFlow = 1;
				pageNumY = 0;
				tradeTurn = 0;
				menuCursorY = 0;
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				str1 = "すとーりーもーどの　めいんきゃらを";
				str2 = "へんこうします心";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				speakCount[0] = 500 / (speakSpeed + 1);
				sound[23]->play(false);
			}else if (menuCursorY == 1 && endingExperience){
				tradeFlow = 2;
				pageNumY = 0;
				tradeTurn = 0;
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				str1 = "すてーたすの　けいこうを";
				str2 = "へんこうします心";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				speakCount[0] = 500 / (speakSpeed + 1);
				sound[23]->play(false);
			}
		}
	//キャラチェンジ
	}else if (tradeFlow == 1){
		if (xPush > 0) menuCursorX++;
		else if (xPush < 0) menuCursorX--;
		if (yPush > 0) leadingCharaNum[menuCursorX]++;
		else if (yPush < 0) leadingCharaNum[menuCursorX]--;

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
			leadingCharaNum[menuCursorX]++;
			yPushCount -= 4;
			sound[23]->play(false);
		}else if (yPushCount == -32){
			leadingCharaNum[menuCursorX]--;
			yPushCount += 4;
			sound[23]->play(false);
		}
		if (menuCursorX < 0) menuCursorX++;
		else if (menuCursorX >= 4) menuCursorX--;
		else if (xPush != 0) sound[23]->play(false);
		if (leadingCharaNum[menuCursorX] < 0) leadingCharaNum[menuCursorX] = CharaDataName.size() - 1;
		else if (leadingCharaNum[menuCursorX] >= CharaDataName.size()) leadingCharaNum[menuCursorX] = 0;
		if (yPush != 0) sound[23]->play(false);
		if (kickPush > 0 || startPush > 0 || punchPush > 0){
			DeleteDC(hdcDuelChara);
			ZeroMemory(&duelcharabmp, sizeof(BITMAP));
			DeleteObject(hDuelCharabmp);
			menuCursorX = 0;
			tradeFlow = 0;
			if (kickPush > 0){
				tradeFlow = 0;
				menuCursorY = 0;
			}else if (startPush > 0 || punchPush > 0){
				Menu = -1;
				saveCursor = 0;
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				menuCursorY = 0;
				bgms[0]->stop();
				if (bgms[0]) delete bgms[0];
				bgms[0] = NULL;
			}
		}
	//ステータス傾向
	}else if (tradeFlow == 2){
		if (xPush > 0) essential = true;
		else if (xPush < 0) essential = false;

		if (xPush != 0) sound[23]->play(false);
		if (kickPush > 0 || startPush > 0 || punchPush > 0){
			tradeFlow = 0;
		}
	}

	str = "心　かくしゅ　えでぃっと　心";
	stcha[0]->Draw(hdcSurface, str, 216, 96);
	
	//モード選択
	if (tradeFlow == 0){
		str = "きゃらちぇんじ";
		stcha[0]->Draw(hdcSurface, str, 272, 208);
		str = "すてーたすけいこう";
		stcha[0]->Draw(hdcSurface, str, 272, 240);
		if (cursorCount >= 16){
			str = "＞";
			stcha[0]->Draw(hdcSurface, str, 256, 208 + menuCursorY * 32);
		}

	//キャラチェンジ
	}else if (tradeFlow == 1){
		str = "１Ｐ　　　　２Ｐ　　　　３Ｐ　　　　４Ｐ";
		stcha[0]->Draw(hdcSurface, str, 152, 160);
		if (cursorCount >= 16){
			str = "＞";
			stcha[0]->Draw(hdcSurface, str, 136 + menuCursorX * 96, 192);
		}
		for (int i = 0;i < leadingCharaNum.size();i++){
			str = CharaDataName[leadingCharaNum[i]];
			stcha[0]->Draw(hdcSurface, str, 152 + 96 * i, 192);
			int clothesNum = CharaData[leadingCharaNum[i]][7];
			int skinNum = CharaData[leadingCharaNum[i]][8];
			int lineNum = CharaData[leadingCharaNum[i]][9];
			int eyeNum = CharaData[leadingCharaNum[i]][10];
			GetDIBColorTable(hdcBody, 0, 256, rgb);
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
			rgb[teamPalette].rgbRed = LineColor[lineNum][0];
			rgb[teamPalette].rgbGreen = LineColor[lineNum][1];
			rgb[teamPalette].rgbBlue = LineColor[lineNum][2];
			SetDIBColorTable(hdcBody, 0, 256, rgb);
			GetDIBColorTable(fcBoss->hdcColoredFace, 0, 256, rgb);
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
			SetDIBColorTable(fcBoss->hdcColoredFace, 0, 256, rgb);
			if (cursorCount < 8 || (cursorCount >= 16 && cursorCount < 24)){
				BitBlt(hdcSurface, 152 + 96 * i, 256, 16 * 2, 8 * 2, hdcFaceMask, 0, CharaData[leadingCharaNum[i]][0] * 2 * 8, SRCPAINT);
				BitBlt(hdcSurface, 152 + 96 * i, 256, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, CharaData[leadingCharaNum[i]][0] * 2 * 8, SRCAND);
				BitBlt(hdcSurface, 152 + 96 * i, 272, 17 * 2, 24 * 2, hdcBodyMask, 0, 0, SRCPAINT);
				BitBlt(hdcSurface, 152 + 96 * i, 272, 17 * 2, 24 * 2, hdcBody, 0, 0, SRCAND);
			}else if (cursorCount >= 8 && cursorCount < 16){
				BitBlt(hdcSurface, 152 + 96 * i, 254, 16 * 2, 8 * 2, hdcFaceMask, 0, CharaData[leadingCharaNum[i]][0] * 2 * 8, SRCPAINT);
				BitBlt(hdcSurface, 152 + 96 * i, 254, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, CharaData[leadingCharaNum[i]][0] * 2 * 8, SRCAND);
				BitBlt(hdcSurface, 152 + 96 * i, 270, 17 * 2, 24 * 2, hdcBodyMask, 17 * 2, 0, SRCPAINT);
				BitBlt(hdcSurface, 152 + 96 * i, 270, 17 * 2, 24 * 2, hdcBody, 17 * 2, 0, SRCAND);
			}else if (cursorCount >= 24 && cursorCount < 32){
				BitBlt(hdcSurface, 152 + 96 * i, 254, 16 * 2, 8 * 2, hdcFaceMask, 0, CharaData[leadingCharaNum[i]][0] * 2 * 8, SRCPAINT);
				BitBlt(hdcSurface, 152 + 96 * i, 254, 16 * 2, 8 * 2, fcBoss->hdcColoredFace, 0, CharaData[leadingCharaNum[i]][0] * 2 * 8, SRCAND);
				BitBlt(hdcSurface, 152 + 96 * i, 270, 17 * 2, 24 * 2, hdcBodyMask, 34 * 2, 0, SRCPAINT);
				BitBlt(hdcSurface, 152 + 96 * i, 270, 17 * 2, 24 * 2, hdcBody, 34 * 2, 0, SRCAND);
			}
		}
	//ステータス傾向
	}else if (tradeFlow == 2){
		str = "こじんたいぷのえいきょう↑　　いっかたいぷのえいきょう↑";
		stcha[0]->Draw(hdcSurface, str, 104, 192);
		if (cursorCount >= 16){
			str = "＞";
			stcha[0]->Draw(hdcSurface, str, 88 + essential * 240, 192);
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


//勝ち抜き果し合い
void CScreenStage::DuelMode(void)
{
//	if (bgms[0] && !bgms[0]->isPlaying()) bgms[0]->play(true);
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
	string str;
	string strr;
	string str1;
	string str2;
	if (charaInitOn){
		difficulty = 3;
		saveCursor = 0;
		duelOn = true;
		duelMainChaNum.clear();
		duelMainChaOn.clear();
		duelFamilyNum.clear();
		duelFamilyOn.clear();
		duelImportChaOn.clear();
		for (int i = 0;i < DuelCharaDataName.size();i++){
			bool duelOn = true;
			for (int j = 0;j < DuelSwitchData[i].size();j++){
				bool switchOn = false;
				for (int k = 0;k < totalSwitch.size();k++){
					if (DuelSwitchData[i][j] == totalSwitch[k]) switchOn = true;
				}
				if (!switchOn) duelOn = false;
			}
			if (duelOn){
				duelMainChaNum.push_back(i);
				duelMainChaOn.push_back(true);
			}
		}
		for (int i = 0;i < DuelCharaDataName2.size();i++){
			duelMainChaNum.push_back(i);
			duelMainChaOn.push_back(true);
		}
		for (int i = 0;i < FamilyDataName.size();i++){
			bool duelOn = true;
			for (int j = 0;j < FollowerDataDuelSwitch[i].size();j++){
				bool switchOn = false;
				for (int k = 0;k < totalSwitch.size();k++){
					if (FollowerDataDuelSwitch[i][j] == totalSwitch[k]) switchOn = true;
				}
				if (!switchOn) duelOn = false;
			}
			if (duelOn){
				duelFamilyNum.push_back(i);
				duelFamilyOn.push_back(false);
			}
		}
		nameSaveData.resize(8);
		totalSaveData.resize(8);
		useSaveData.resize(8);
		duelImportChaOn.resize(8);
		tempEquipStatus = new Status();
		thisstr = "";
		passstr = "";
		for (int i = 0;i < 8;i++){
			//セーブデータ読み込み
/*			sprintf(fileChar, "Datas/Save%d.txt", i);
//			fi.open(fileChar, ios::in | ios::binary);
			fi.open(fileChar);
			if (fi){
				SaveDataOn.push_back(true);
				while(fi.getline(chars, 512)){
					strvec.push_back(new string(chars));
				}
*/			sprintf(fileChar, "Datas/Save%d.txt", i);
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
		charaInitOn = false;
	}
	
	
	//モード選択
	if (tradeFlow == 0){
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
#ifdef	_DEBUG
#else
#endif	// _DEBUG
		else if (menuCursorY >= 2) menuCursorY--;
		else if (yPush != 0){
			sound[23]->play(false);
			guidanceOn = true;
		}
		if (guidanceOn){
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
			if (menuCursorY == 0){
				str1 = "ひたすらたたかいあう　もーどです心";
				str2 = "";
			}else if (menuCursorY == 1){
				str1 = "てしたを　たくさんたおして";
				str2 = "とくてんをかせぐ　もーどです心";
			}
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			speakCount[0] = 500 / (speakSpeed + 1);
			guidanceOn = false;
		}
		if (kickPush > 0){
			Menu = -1;
			saveCursor = 0;
			duelType = 0;
			duelNum = 0;
			playerNum = 0;
			duelFrequency = 0;
			duelMainChaNum.clear();
			duelMainChaOn.clear();
			duelFamilyNum.clear();
			duelFamilyOn.clear();
			duelImportChaOn.clear();
			duelOn = false;
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
			menuCursorY = 2;
			cursorCount = 0;
			SaveDataOn.clear();
			nameSaveData.clear();
			totalSaveData.clear();
			useSaveData.clear();
			delete tempEquipStatus;
			tempEquipStatus = NULL;
			bgms[0]->stop();
			if (bgms[0]) delete bgms[0];
			bgms[0] = NULL;
		}else if (punchPush > 0){
			if (menuCursorY == 0){	//バトルモード
				tradeFlow = 1;
				duelType = 0;
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				str1 = "さんかするきゃらを　えらびます心";
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				speakCount[0] = 500 / (speakSpeed + 1);
			}else if (menuCursorY == 1){	//連続撃破モード
				tradeFlow = 6;
				duelType = 1;
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				str1 = "たいせんにんずうを　えらんでください心";
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				speakCount[0] = 500 / (speakSpeed + 1);
				duelNum = 1;
				playerNum = 1;
				duelFrequency = 1;
			}
			duelType = menuCursorY;
			menuCursorY = 0;
			sound[23]->play(false);
		}
	//参加キャラ選択
	}else if (tradeFlow == 1){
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
		if (kickPush > 0){
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
			menuCursorY = 0;
			tradeFlow = 0;
			guidanceOn = true;
		}else if (punchPush > 0){
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
			if (menuCursorY == 0){	//メインキャラ
				tradeFlow = 2;
				str1 = "Ａで　さんかせんたく";
				str2 = "せれくとで　すべてせんたく";
				spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if (menuCursorY == 1){	//手下キャラ
				tradeFlow = 3;
				str1 = "Ａで　さんかせんたく";
				str2 = "せれくとで　すべてせんたく";
				spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
			}else if (menuCursorY == 2){	//インポート
				tradeFlow = 4;
				saveCursor = 0;
				str1 = "いんぽーとする　せーぶでーたを　えらんでください心";
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				speakCount[0] = 500 / (speakSpeed + 1);
			}else if (menuCursorY == 3){	//人数選択
				tradeFlow = 6;
				duelCharaImportData.resize(duelImportChaOn.size());
				duelCharaImportDataName.resize(duelImportChaOn.size());
				duelSpecialImportData.resize(duelImportChaOn.size());
				duelPlayerImportData.resize(duelImportChaOn.size());
				duelPlayerItemImportData.resize(duelImportChaOn.size());
				duelPlayerEquipmentImportData.resize(duelImportChaOn.size());
				for (int s = 0;s < duelImportChaOn.size();s++){
					//セーブデータ読み込み
					passstr = "";
					sprintf(fileChar, "Datas/Save%d.txt", s);
					fi.open(fileChar, ios::in | ios::binary);
		//			fi.open(fileChar);
					if (fi){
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
		/*				while(fi.getline(chars, 2048)){
							strvec.push_back(new string(chars));
						}
		*/				fi.close();
						int i = 0;int j = 0;
						int h = 0;
						str = "";
						string strr;
						thisstr = *strvec[0];
						str = "";
						start = 0;
						end = 1;
						if (!duelImportChaOn[s].empty()){
							for (int i = 0;i < strvec.size();i++){
								if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#CHARADATASTART#") == 0) start = i;
							}
							for (int i = 0;i < strvec.size();i++){
								if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#CHARADATAEND#") == 0) end = i;
							}
							vector<string> SpecialSaveDataSet;		//使用中必殺技一覧の名前セーブデータ
							str = "";
							for (int g = 0;g < end - start - 1;g++){
								string strr;
								int i = 0;int j = 0;
								bool nameOn = false;
								int h = 0;
								if (duelImportChaOn[s][g]){
									duelCharaImportData[s].resize(duelCharaImportData[s].size() + 1);
									while (j != string::npos){
										i = strvec[g + start + 1]->find(",",i) + 1;
										j = strvec[g + start + 1]->find(",",i);
										str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
										if (!nameOn){
											duelCharaImportDataName[s].push_back(str);
											nameOn = true;
										}else if (h == 27){
											SpecialSaveDataSet.push_back(str);
										}else if (h != 28){
											duelCharaImportData[s].back().push_back(atol(str.c_str()));
										}
										h++;
										str = "";
									}
									duelCharaImportData[s].back().pop_back();
								}
							}
							duelSpecialImportData[s].resize(SpecialSaveDataSet.size());
							for (int g = 0;g < SpecialSaveDataSet.size();g++){
								string strr;
								int i = 0;int j = 0;
								while (j != string::npos){
									i = SpecialSaveDataSet[g].find("-",i) + 1;
									j = SpecialSaveDataSet[g].find("-",i);
									str.append(SpecialSaveDataSet[g].substr(i, j - i));		//文字を保存
									if (str.size() > 0) duelSpecialImportData[s][g].push_back(atol(str.c_str()));
									str = "";
								}
							}
						}
						//プレイヤーデータ
						start = 0;
						end = 1;
						for (int i = 0;i < strvec.size();i++){
							if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PLAYERDATASTART#") == 0) start = i;
						}
						for (int i = 0;i < strvec.size();i++){
							if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PLAYERDATAEND#") == 0) end = i;
						}
						vector<string> PlayerEquipmentSaveDataSet;		//プレイヤー装備セーブデータ一覧
						vector<string> PlayerItemSaveDataSet;		//プレイヤーアイテムセーブデータ一覧
						duelPlayerImportData[s].resize(end - start - 1);
						str = "";
						for (int g = 0;g < end - start - 1;g++){
							string strr;
							int i = 0;int j = 0;
							int h = 0;
							while (j != string::npos){
								i = strvec[g + start + 1]->find(",",i) + 1;
								j = strvec[g + start + 1]->find(",",i);
								str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
								if (h == 2){
									PlayerItemSaveDataSet.push_back(str);
								}else if (h == 3){
									PlayerEquipmentSaveDataSet.push_back(str);
								}else if (h == 5){
								}else{
									duelPlayerImportData[s][g].push_back(atol(str.c_str()));
								}
								h++;
								str = "";
							}
							duelPlayerImportData[s][g].pop_back();
						}
						duelPlayerItemImportData[s].resize(PlayerItemSaveDataSet.size());
						for (int g = 0;g < PlayerItemSaveDataSet.size();g++){
							string strr;
							int i = 0;int j = 0;
							while (j != string::npos){
								i = PlayerItemSaveDataSet[g].find("-",i) + 1;
								j = PlayerItemSaveDataSet[g].find("-",i);
								str.append(PlayerItemSaveDataSet[g].substr(i, j - i));		//文字を保存
								if (str.size() > 0) duelPlayerItemImportData[s][g].push_back(atol(str.c_str()));
								str = "";
							}
						}
						duelPlayerEquipmentImportData[s].resize(PlayerEquipmentSaveDataSet.size());
						for (int g = 0;g < PlayerEquipmentSaveDataSet.size();g++){
							string strr;
							int i = 0;int j = 0;
							while (j != string::npos){
								i = PlayerEquipmentSaveDataSet[g].find("-",i) + 1;
								j = PlayerEquipmentSaveDataSet[g].find("-",i);
								str.append(PlayerEquipmentSaveDataSet[g].substr(i, j - i));		//文字を保存
								if (str.size() > 0) duelPlayerEquipmentImportData[s][g].push_back(atol(str.c_str()));
								str = "";
							}
						}
		
						for (int i = 0;i < strvec.size();i++){
							delete strvec[i];
						}
						strvec.clear();
					}
				}
				str1 = "たいせんにんずうを　えらんでください心";
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				speakCount[0] = 500 / (speakSpeed + 1);
			}
			duelNum = 2;
			playerNum = 1;
			menuCursorY = 0;
			sound[23]->play(false);
		}
	//メインキャラ選択
	}else if (tradeFlow == 2){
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
		else if (menuCursorY >= duelMainChaNum.size()) menuCursorY--;
		else if (yPush != 0) sound[23]->play(false);
		if (xPush > 0) menuCursorY += 9;
		else if (xPush < 0) menuCursorY -= 9;
		
		if (x > 0 && xPushCount < 32) xPushCount++;
		else if (x < 0 && xPushCount > -32) xPushCount--;
		else if (x == 0) xPushCount = 0;
		if (xPushCount == 32){
			menuCursorY += 9;
			xPushCount -= 4;
			sound[23]->play(false);
		}else if (xPushCount == -32){
			menuCursorY -= 9;
			xPushCount += 4;
			sound[23]->play(false);
		}
		if (menuCursorY < 0) menuCursorY += 9;
		else if (menuCursorY >= duelMainChaNum.size()) menuCursorY -= 9;
		else if (xPush != 0) sound[23]->play(false);
		if (kickPush > 0 || startPush > 0){
			vector<SpeakChara*>::iterator it2 = spchaq.begin();
			int i = 0;
			while (it2 != spchaq.end())  // 末尾要素まで
			{
				delete spchaq[i];
				spchaq.erase(it2);
			}
			menuCursorY = 0;
			tradeFlow = 1;
			sound[23]->play(false);
		}else if (punchPush > 0){
			if (duelMainChaOn[menuCursorY]) duelMainChaOn[menuCursorY] = false;
			else duelMainChaOn[menuCursorY] = true;
			sound[23]->play(false);
		}else if (selectPush > 0){
			bool allOn = true;
			for (int i = 0;i < duelMainChaOn.size();i++){
				if (!duelMainChaOn[i]) allOn = false;
			}
			if (allOn){
				for (int i = 0;i < duelMainChaOn.size();i++){
					duelMainChaOn[i] = false;
				}
			}else{
				for (int i = 0;i < duelMainChaOn.size();i++){
					duelMainChaOn[i] = true;
				}
			}
			sound[23]->play(false);
		}
	//手下キャラ選択
	}else if (tradeFlow == 3){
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
		else if (menuCursorY >= duelFamilyNum.size()) menuCursorY--;
		else if (yPush != 0) sound[23]->play(false);
		if (xPush > 0) menuCursorY += 9;
		else if (xPush < 0) menuCursorY -= 9;
		
		if (x > 0 && xPushCount < 32) xPushCount++;
		else if (x < 0 && xPushCount > -32) xPushCount--;
		else if (x == 0) xPushCount = 0;
		if (xPushCount == 32){
			menuCursorY += 9;
			xPushCount -= 4;
			sound[23]->play(false);
		}else if (xPushCount == -32){
			menuCursorY -= 9;
			xPushCount += 4;
			sound[23]->play(false);
		}
		if (menuCursorY < 0) menuCursorY += 9;
		else if (menuCursorY >= duelFamilyNum.size()) menuCursorY -= 9;
		else if (xPush != 0) sound[23]->play(false);
		if (kickPush > 0 || startPush > 0){
			vector<SpeakChara*>::iterator it2 = spchaq.begin();
			int i = 0;
			while (it2 != spchaq.end())  // 末尾要素まで
			{
				delete spchaq[i];
				spchaq.erase(it2);
			}
			menuCursorY = 1;
			tradeFlow = 1;
			sound[23]->play(false);
		}else if (punchPush > 0){
			if (duelFamilyOn[menuCursorY]) duelFamilyOn[menuCursorY] = false;
			else duelFamilyOn[menuCursorY] = true;
			sound[23]->play(false);
		}else if (selectPush > 0){
			bool allOn = true;
			for (int i = 0;i < duelFamilyOn.size();i++){
				if (!duelFamilyOn[i]) allOn = false;
			}
			if (allOn){
				for (int i = 0;i < duelFamilyOn.size();i++){
					duelFamilyOn[i] = false;
				}
			}else{
				for (int i = 0;i < duelFamilyOn.size();i++){
					duelFamilyOn[i] = true;
				}
			}
			sound[23]->play(false);
		}
	//インポートセーブデータ選択
	}else if (tradeFlow == 4){
		if (yPush > 0) saveCursor++;
		else if (yPush < 0) saveCursor--;
		
		if (y > 0 && yPushCount < 32) yPushCount++;
		else if (y < 0 && yPushCount > -32) yPushCount--;
		else if (y == 0) yPushCount = 0;
		if (yPushCount == 32){
			saveCursor++;
			yPushCount -= 4;
			sound[23]->play(false);
		}else if (yPushCount == -32){
			saveCursor--;
			yPushCount += 4;
			sound[23]->play(false);
		}
		if (saveCursor < 0) saveCursor++;
		else if (saveCursor >= 8) saveCursor--;
		else if (yPush != 0) sound[23]->play(false);
		if (xPush > 0) saveCursor += 4;
		else if (xPush < 0) saveCursor -= 4;
		if (saveCursor < 0) saveCursor += 4;
		else if (saveCursor >= 8) saveCursor -= 4;
		else if (xPush != 0) sound[23]->play(false);
		if (kickPush > 0){
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
			menuCursorY = 2;
			saveCursor = 0;
			tradeFlow = 1;
			sound[23]->play(false);
		}else if (SaveDataOn[saveCursor] && (punchPush > 0 || startPush > 0)){
			tradeFlow = 5;
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
			//セーブデータ読み込み
			passstr = "";
			sprintf(fileChar, "Datas/Save%d.txt", saveCursor);
			fi.open(fileChar, ios::in | ios::binary);
//			fi.open(fileChar);
			if (fi){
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
/*				while(fi.getline(chars, 2048)){
					strvec.push_back(new string(chars));
				}
*/				fi.close();
				int i = 0;int j = 0;
				int h = 0;
				str = "";
				string strr;
				thisstr = *strvec[0];
				str = "";
				start = 0;
				end = 1;
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#CHARADATASTART#") == 0) start = i;
				}
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#CHARADATAEND#") == 0) end = i;
				}
				CharaSaveData.resize(end - start - 1);
				str = "";
				for (int g = 0;g < end - start - 1;g++){
					string strr;
					int i = 0;int j = 0;
					bool nameOn = false;
					int h = 0;
					while (j != string::npos){
						i = strvec[g + start + 1]->find(",",i) + 1;
						j = strvec[g + start + 1]->find(",",i);
						str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
						if (!nameOn){
							CharaSaveDataName.push_back(str);
							nameOn = true;
						}else if (h == 27){
							SpecialSaveDataSet.push_back(str);
						}else if (h == 28){
							UnuseSaveDataSet.push_back(str);
						}else{
							CharaSaveData[g].push_back(atol(str.c_str()));
						}
						h++;
						str = "";
					}
					CharaSaveData[g].pop_back();
				}
				SpecialSaveData.resize(SpecialSaveDataSet.size());
				for (int g = 0;g < SpecialSaveDataSet.size();g++){
					string strr;
					int i = 0;int j = 0;
					while (j != string::npos){
						i = SpecialSaveDataSet[g].find("-",i) + 1;
						j = SpecialSaveDataSet[g].find("-",i);
						str.append(SpecialSaveDataSet[g].substr(i, j - i));		//文字を保存
						if (str.size() > 0) SpecialSaveData[g].push_back(atol(str.c_str()));
						str = "";
					}
				}
				UnuseSaveData.resize(UnuseSaveDataSet.size());
				for (int g = 0;g < UnuseSaveDataSet.size();g++){
					string strr;
					int i = 0;int j = 0;
					while (j != string::npos){
						i = UnuseSaveDataSet[g].find("-",i) + 1;
						j = UnuseSaveDataSet[g].find("-",i);
						str.append(UnuseSaveDataSet[g].substr(i, j - i));		//文字を保存
						if (str.size() > 0) UnuseSaveData[g].push_back(atol(str.c_str()));
						str = "";
					}
				}
				//プレイヤーデータ
				start = 0;
				end = 1;
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PLAYERDATASTART#") == 0) start = i;
				}
				for (int i = 0;i < strvec.size();i++){
					if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#PLAYERDATAEND#") == 0) end = i;
				}
				PlayerSaveData.resize(end - start - 1);
				str = "";
				for (int g = 0;g < end - start - 1;g++){
					string strr;
					int i = 0;int j = 0;
					int h = 0;
					while (j != string::npos){
						i = strvec[g + start + 1]->find(",",i) + 1;
						j = strvec[g + start + 1]->find(",",i);
						str.append(strvec[g + start + 1]->substr(i, j - i));		//文字を保存
						if (h == 2){
							PlayerItemSaveDataSet.push_back(str);
						}else if (h == 3){
							PlayerEquipmentSaveDataSet.push_back(str);
						}else if (h == 5){
						}else{
							PlayerSaveData[g].push_back(atol(str.c_str()));
						}
						h++;
						str = "";
					}
					PlayerSaveData[g].pop_back();
				}
				PlayerItemSaveData.resize(PlayerItemSaveDataSet.size());
				for (int g = 0;g < PlayerItemSaveDataSet.size();g++){
					string strr;
					int i = 0;int j = 0;
					while (j != string::npos){
						i = PlayerItemSaveDataSet[g].find("-",i) + 1;
						j = PlayerItemSaveDataSet[g].find("-",i);
						str.append(PlayerItemSaveDataSet[g].substr(i, j - i));		//文字を保存
						if (str.size() > 0) PlayerItemSaveData[g].push_back(atol(str.c_str()));
						str = "";
					}
				}
				PlayerEquipmentSaveData.resize(PlayerEquipmentSaveDataSet.size());
				for (int g = 0;g < PlayerEquipmentSaveDataSet.size();g++){
					string strr;
					int i = 0;int j = 0;
					while (j != string::npos){
						i = PlayerEquipmentSaveDataSet[g].find("-",i) + 1;
						j = PlayerEquipmentSaveDataSet[g].find("-",i);
						str.append(PlayerEquipmentSaveDataSet[g].substr(i, j - i));		//文字を保存
						if (str.size() > 0) PlayerEquipmentSaveData[g].push_back(atol(str.c_str()));
						str = "";
					}
				}
				
				if (duelImportChaOn[saveCursor].empty()){
					for (int i = 0;i < CharaSaveDataName.size();i++){
						duelImportChaOn[saveCursor].push_back(false);
					}
				}

				for (int i = 0;i < strvec.size();i++){
					delete strvec[i];
				}
				strvec.clear();
			}
			menuCursorY = 0;
			sound[23]->play(false);
			str1 = "Ａで　さんかせんたく";
			str2 = "せれくとで　すべてせんたく";
			spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
		}
	//インポートキャラ選択
	}else if (tradeFlow == 5){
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
		else if (menuCursorY >= duelImportChaOn[saveCursor].size()) menuCursorY--;
		else if (yPush != 0) sound[23]->play(false);
		if (xPush > 0) menuCursorY += 9;
		else if (xPush < 0) menuCursorY -= 9;
		
		if (x > 0 && xPushCount < 32) xPushCount++;
		else if (x < 0 && xPushCount > -32) xPushCount--;
		else if (x == 0) xPushCount = 0;
		if (xPushCount == 32){
			menuCursorY += 9;
			xPushCount -= 4;
			sound[23]->play(false);
		}else if (xPushCount == -32){
			menuCursorY -= 9;
			xPushCount += 4;
			sound[23]->play(false);
		}
		if (menuCursorY < 0) menuCursorY += 9;
		else if (menuCursorY >= duelImportChaOn[saveCursor].size()) menuCursorY -= 9;
		else if (xPush != 0) sound[23]->play(false);
		if (kickPush > 0 || startPush > 0){
			tradeFlow = 4;
			CharaSaveData.clear();
			CharaSaveDataName.clear();
			SpecialSaveDataSet.clear();
			SpecialSaveData.clear();
			UnuseSaveDataSet.clear();
			UnuseSaveData.clear();
			PlayerSaveData.clear();
			PlayerItemSaveDataSet.clear();
			PlayerItemSaveData.clear();
			PlayerEquipmentSaveDataSet.clear();
			PlayerEquipmentSaveData.clear();
			PlayerPutItemSaveDataSet.clear();
			PlayerPutItemSaveData.clear();
			vector<SpeakChara*>::iterator it2 = spchaq.begin();
			int i = 0;
			while (it2 != spchaq.end())  // 末尾要素まで
			{
				delete spchaq[i];
				spchaq.erase(it2);
			}
		}else if (punchPush > 0){
			if (duelImportChaOn[saveCursor][menuCursorY]) duelImportChaOn[saveCursor][menuCursorY] = false;
			else duelImportChaOn[saveCursor][menuCursorY] = true;
			sound[23]->play(false);
		}else if (selectPush > 0){
			bool allOn = true;
			for (int i = 0;i < duelImportChaOn[saveCursor].size();i++){
				if (!duelImportChaOn[saveCursor][i]) allOn = false;
			}
			if (allOn){
				for (int i = 0;i < duelImportChaOn[saveCursor].size();i++){
					duelImportChaOn[saveCursor][i] = false;
				}
			}else{
				for (int i = 0;i < duelImportChaOn[saveCursor].size();i++){
					duelImportChaOn[saveCursor][i] = true;
				}
			}
			sound[23]->play(false);
		}
	//バトル人数選択
	}else if (tradeFlow == 6){
		if (duelType == 0){		//バトルモード
			if (yPush > 0) duelNum++;
			else if (yPush < 0) duelNum--;
			if (duelNum < 2) duelNum++;
			else if (duelNum > 8) duelNum--;
			else if (yPush != 0) sound[23]->play(false);
			if (xPush > 0) duelNum = 8;
			else if (xPush < 0) duelNum = 2;
			if (xPush != 0) sound[23]->play(false);
			if (kickPush > 0){
				tradeFlow = 1;
				menuCursorY = 3;
				duelCharaImportData.clear();
				duelCharaImportDataName.clear();
				duelSpecialImportData.clear();
				duelPlayerImportData.clear();
				duelPlayerItemImportData.clear();
				duelPlayerEquipmentImportData.clear();
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
			}else if (punchPush > 0 || startPush > 0){		//プレイヤー人数選択
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				tradeFlow = 7;
				str1 = "ぷれいやーのにんずうを　えらんでください心";
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				speakCount[0] = 500 / (speakSpeed + 1);
				sound[23]->play(false);
			}
		}else if (duelType == 1){		//連続撃破モード
			if (yPush > 0) duelNum++;
			else if (yPush < 0) duelNum--;
			if (duelNum < 1) duelNum++;
			else if (duelNum > 8) duelNum--;
			else if (yPush != 0) sound[23]->play(false);
			if (xPush > 0) duelNum = 8;
			else if (xPush < 0) duelNum = 1;
			if (xPush != 0) sound[23]->play(false);
			if (kickPush > 0){
				tradeFlow = 0;
				guidanceOn = true;
				menuCursorY = 1;
				duelFrequency = 0;
				duelFamily = 0;
				duelPoint.clear();
				duelNowFrequency = 0;
				duelFrame = 0;
				duelSecond = 0;
				duelMinute = 0;
				duelTotalFrame = 0;
				duelTotalSecond = 0;
				duelTotalMinute = 0;
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
			}else if (punchPush > 0 || startPush > 0){		//プレイヤー人数選択
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				tradeFlow = 7;
				str1 = "ぷれいやーのにんずうを　えらんでください心";
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				speakCount[0] = 500 / (speakSpeed + 1);
				sound[23]->play(false);
			}
		}
	//プレイヤー人数選択
	}else if (tradeFlow == 7){
		if (yPush > 0) playerNum++;
		else if (yPush < 0) playerNum--;
		if (playerNum < 0) playerNum++;
		else if (playerNum > duelNum) playerNum--;
		else if (yPush != 0) sound[23]->play(false);
		if (xPush > 0) playerNum = duelNum;
		else if (xPush < 0) playerNum = 0;
		if (xPush != 0) sound[23]->play(false);
		if (kickPush > 0){
			tradeFlow = 6;
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
		}else if (punchPush > 0 || startPush > 0){		//チーム数選択
			tradeFlow = 8;
			for (int i = 0;i < duelNum;i++){
				duelTeam.push_back(1);
				duelPlayer.push_back(0);
			}
			for (int i = 0;i < playerNum;i++){
				duelPlayer[i] = i + 1;
			}
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
			str1 = "ちーむすうを　えらんでください心";
			str2 = "";
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			speakCount[0] = 500 / (speakSpeed + 1);
			sound[23]->play(false);
		}
	//チーム数選択
	}else if (tradeFlow == 8){
		if (duelType == 0){		//バトルモード
			if (yPush > 0 && duelTeam.size() < duelNum) duelTeam.push_back(1);
			else if (yPush < 0 && duelTeam.size() > 2) duelTeam.pop_back();
			if (yPush != 0) sound[23]->play(false);
			for (int i = 0;i < duelTeam.size();i++){
				duelTeam[i] = 1;
			}
			int duelTeamNum = 0;
			for (int i = 0;i < duelTeam.size();i++){
				duelTeamNum += duelTeam[i];
			}
			int duelTurn = 0;
			while (duelTeamNum < duelNum){
				duelTeam[duelTurn] += 1;
				duelTurn++;
				if (duelTurn >= duelTeam.size()) duelTurn = 0;
				duelTeamNum++;
			}
		}else if (duelType == 1){		//連続撃破モード
			if (yPush > 0 && duelTeam.size() < duelNum) duelTeam.push_back(1);
			else if (yPush < 0 && duelTeam.size() > 1) duelTeam.pop_back();
			if (yPush != 0) sound[23]->play(false);
			for (int i = 0;i < duelTeam.size();i++){
				duelTeam[i] = 1;
			}
			int duelTeamNum = 0;
			for (int i = 0;i < duelTeam.size();i++){
				duelTeamNum += duelTeam[i];
			}
			int duelTurn = 0;
			while (duelTeamNum < duelNum){
				duelTeam[duelTurn] += 1;
				duelTurn++;
				if (duelTurn >= duelTeam.size()) duelTurn = 0;
				duelTeamNum++;
			}
		}
		if (kickPush > 0){
			tradeFlow = 7;
			duelTeam.clear();
			duelPlayer.clear();
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
		}else if (punchPush > 0 || startPush > 0){		//チーム割り振り選択
			tradeFlow = 9;
			menuCursorX = 0;
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
			str1 = "ちーむのわりふりを　きめてください心";
			str2 = "";
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			speakCount[0] = 500 / (speakSpeed + 1);
			sound[23]->play(false);
		}
	//チーム割り振り選択
	}else if (tradeFlow == 9){
		if (xPush > 0) menuCursorX++;
		else if (xPush < 0) menuCursorX--;
		if (menuCursorX < 0) menuCursorX++;
		else if (menuCursorX >= duelTeam.size()) menuCursorX--;
		else if (xPush != 0) sound[23]->play(false);
		if (yPush > 0) duelTeam[menuCursorX]++;
		else if (yPush < 0) duelTeam[menuCursorX]--;
		if (duelTeam[menuCursorX] < 1) duelTeam[menuCursorX]++;
		else if (yPush != 0) sound[23]->play(false);
		int duelTeamNum = 0;
		for (int i = 0;i < duelTeam.size();i++){
			duelTeamNum += duelTeam[i];
		}
		if (duelTeamNum > duelNum) duelTeam[menuCursorX]--;
		if (duelTeamNum == duelNum){
			if (kickPush > 0){
				tradeFlow = 8;
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
			}else if (punchPush > 0 || startPush > 0){		//各種設定選択
				tradeFlow = 16;
				menuCursorX = 0;
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				str1 = "ぷれいやーを　わりふってください心";
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				speakCount[0] = 500 / (speakSpeed + 1);
				sound[23]->play(false);
			}
		}else{
			if (punchPush > 0 || startPush > 0 || kickPush > 0){
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				str1 = "わりふりにんずうが　あまっています心";
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				speakCount[0] = 500 / (speakSpeed + 1);
				sound[23]->play(false);
			}
		}
	//各種設定選択
	}else if (tradeFlow == 10){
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
		else if (menuCursorY >= 3) menuCursorY--;
		else if (yPush != 0) sound[23]->play(false);
		if (kickPush > 0){
			if (duelType == 0){		//バトルモード
				tradeFlow = 16;
			}else if (duelType == 1){		//連続撃破モード
				tradeFlow = 15;
			}
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
		}else if (punchPush > 0 || startPush > 0){
			menuCursorX = 0;
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
			if (menuCursorY == 0){	//キャラ選択へ
				int duelTotalImportChaNum = 0;
				int duelTotalMainChaNum = 0;
				int duelTotalFamilyNum = 0;
				for (int i = 0;i < duelCharaImportData.size();i++){
					duelTotalImportChaNum += duelCharaImportData[i].size();
				}
				for (int i = 0;i < duelMainChaOn.size();i++){
					if (duelMainChaOn[i]) duelTotalMainChaNum++;
				}
				for (int i = 0;i < duelFamilyOn.size();i++){
					if (duelFamilyOn[i]) duelTotalFamilyNum++;
				}
				if (duelType == 0){		//バトルモード
				}else if (duelType == 1){		//連続撃破モード
					for (int i = 0;i < duelTeam.size();i++) duelPoint.push_back(0);
					duelTotalFrame = 0;
					duelTotalSecond = 0;
					duelTotalMinute = 0;
				}
				if ((duelTotalImportChaNum + duelTotalMainChaNum + duelTotalFamilyNum * 20 < duelNum && !duelSameChara) || 
				(duelTotalImportChaNum + duelTotalMainChaNum + duelTotalFamilyNum * 20 == 0 && duelSameChara)){
					str1 = "さんかにんずうが　たりません心";
					str2 = "";
					spchal.push_back(new SpeakChara(stcha[0], str1, str2));
					speakCount[0] = 500 / (speakSpeed + 1);
				}else{
					tradeFlow = 12;
					pageNumY = 0;
					tradeTurn = 0;
					duelRndOn = false;
					weaponMaxNum = duelWeaponMaxNum;
					accelType = duelAccelType;
					influence = duelInfluence;
					speakSpeed = duelSpeakSpeed;
					menuCursorY = 0;
					for (int i = 0;i < duelNum;i++){
						if (i >= duelTotalImportChaNum + duelTotalMainChaNum + duelTotalFamilyNum * 20){
							duelSelectChaNum.push_back(duelTotalImportChaNum + duelTotalMainChaNum + duelTotalFamilyNum * 20 - 1);
						}else{
							duelSelectChaNum.push_back(i);
						}
						duelBringWeapon.push_back(0);
					}
					//ＢＧＭ再読み込み
					if (bgms[0]) delete bgms[0];
					sprintf(fileChar, "Bgms/Menu.wav");
					sprintf(fileIntroChar, "Bgms/Menu.txt");
					bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
					bgms[0]->play(true);
					str1 = "←→できゃら　↑↓でぶき　Ａ＋Ｂできりかえ";
					str2 = "せれくとでらんだむ　すたーとでらんだむけってい";
					spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				}
				attackBalance = duelAttackBalance;
				guardBalance = duelGuardBalance;
				hardnessBalance = duelHardnessBalance;
			}else if (menuCursorY == 1){	//各種設定へ
				tradeFlow = 11;
				pageNumX = 0;
				menuScreenX = 0;
				menuCursorY = 0;
				str1 = "かくしゅせっていを　おこなってください心";
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				speakCount[0] = 500 / (speakSpeed + 1);
			}else if (menuCursorY == 2){	//ハンデ設定へ
				tradeFlow = 14;
				pageNumX = 0;
				menuScreenX = 0;
				menuCursorY = 0;
				str1 = "はんでのせっていを　おこなってください心";
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				speakCount[0] = 500 / (speakSpeed + 1);
			}
			sound[23]->play(false);
		}
	//各種設定
	}else if (tradeFlow == 11){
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
		pageNumX = menuCursorY / 4;
		//難易度
		if (menuCursorY == 0){
			if (xPush > 0) duelDifficulty++;
			else if (xPush < 0) duelDifficulty--;
			if (duelDifficulty > 6) duelDifficulty--;
			else if (duelDifficulty < 0) duelDifficulty++;
			else if (xPush != 0) sound[23]->play(false);
		//メッセージスピード
		}else if (menuCursorY == 1){
			if (xPush > 0) duelSpeakSpeed++;
			else if (xPush < 0) duelSpeakSpeed--;
			if (duelSpeakSpeed > 4) duelSpeakSpeed--;
			else if (duelSpeakSpeed < 0) duelSpeakSpeed++;
			else if (xPush != 0) sound[23]->play(false);
		//水流
		}else if (menuCursorY == 2){
			if (xPush > 0) duelAccelType++;
			else if (xPush < 0) duelAccelType--;
			if (duelAccelType > 4) duelAccelType--;
			else if (duelAccelType < 0) duelAccelType++;
			else if (xPush != 0) sound[23]->play(false);
		//水流の影響
		}else if (menuCursorY == 3){
			if (xPush > 0) duelInfluence++;
			else if (xPush < 0) duelInfluence--;
			if (duelInfluence > 2) duelInfluence--;
			else if (duelInfluence < 0) duelInfluence++;
			else if (xPush != 0) sound[23]->play(false);
		//武器の上限
		}else if (menuCursorY == 4){
			if (xPush > 0) duelWeaponMaxNum++;
			else if (xPush < 0) duelWeaponMaxNum--;
			if (duelWeaponMaxNum > 8) duelWeaponMaxNum--;
			else if (duelWeaponMaxNum < 0) duelWeaponMaxNum++;
			else if (xPush != 0) sound[23]->play(false);
		//第二雑魚の出現
		}else if (menuCursorY == 5){
			if (xPush > 0 && !duelSecondFollower){
				duelSecondFollower = true;
				sound[23]->play(false);
			}else if (xPush < 0 && duelSecondFollower){
				duelSecondFollower = false;
				sound[23]->play(false);
			}
		//味方同士の当たり判定
		}else if (menuCursorY == 6){
			if (xPush > 0 && !duelPartyHit){
				duelPartyHit = true;
				sound[23]->play(false);
			}else if (xPush < 0 && duelPartyHit){
				duelPartyHit = false;
				sound[23]->play(false);
			}
		//同キャラ対戦
		}else if (menuCursorY == 7){
			if (xPush > 0 && !duelSameChara){
				duelSameChara = true;
				sound[23]->play(false);
			}else if (xPush < 0 && duelSameChara){
				duelSameChara = false;
				sound[23]->play(false);
			}
		//攻撃力の全体バランス
		}else if (menuCursorY == 8){
			if (xPush > 0) duelAttackBalance++;
			else if (xPush < 0) duelAttackBalance--;
			if (duelAttackBalance > 4) duelAttackBalance--;
			else if (duelAttackBalance < 0) duelAttackBalance++;
			else if (xPush != 0) sound[23]->play(false);
		//守備力の全体バランス
		}else if (menuCursorY == 9){
			if (xPush > 0) duelGuardBalance++;
			else if (xPush < 0) duelGuardBalance--;
			if (duelGuardBalance > 4) duelGuardBalance--;
			else if (duelGuardBalance < 0) duelGuardBalance++;
			else if (xPush != 0) sound[23]->play(false);
		//堅さの全体バランス
		}else if (menuCursorY == 10){
			if (xPush > 0) duelHardnessBalance++;
			else if (xPush < 0) duelHardnessBalance--;
			if (duelHardnessBalance > 4) duelHardnessBalance--;
			else if (duelHardnessBalance < 0) duelHardnessBalance++;
			else if (xPush != 0) sound[23]->play(false);
		//穴落ちの負け判定
		}else if (menuCursorY == 11){
			if (xPush > 0 && !fallLose){
				fallLose = true;
				sound[23]->play(false);
			}else if (xPush < 0 && fallLose){
				fallLose = false;
				sound[23]->play(false);
			}
		}
		if (kickPush > 0 || punchPush > 0 || startPush > 0){
			tradeFlow = 10;
			menuCursorY = 1;
			strs = "/Difficulty/SpeakSpeed/AccelType/Influence/WeaponMaxNum/PartyHit\n\n#SETTINGDATASTART#\n";
			int pass1, pass2;
			string strr;
			char charr[512];
			//果し合い難易度
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", duelDifficulty);
			strr = charr;
			strs.append(strr);		//文字を保存
			//果し合い台詞表示速度
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", duelSpeakSpeed);
			strr = charr;
			strs.append(strr);		//文字を保存
			//果し合い水流の加速
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", duelAccelType);
			strr = charr;
			strs.append(strr);		//文字を保存
			//果し合い水流の影響
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", duelInfluence);
			strr = charr;
			strs.append(strr);		//文字を保存
			//果し合い最大武器数
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", duelWeaponMaxNum);
			strr = charr;
			strs.append(strr);		//文字を保存
			//果し合い第二雑魚の出現
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", duelSecondFollower);
			strr = charr;
			strs.append(strr);		//文字を保存
			//果し合い味方同士の当たり判定
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", duelPartyHit);
			strr = charr;
			strs.append(strr);		//文字を保存
			//果し合い同キャラ対戦
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", duelSameChara);
			strr = charr;
			strs.append(strr);		//文字を保存
			//果し合い攻撃バランス
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", duelAttackBalance);
			strr = charr;
			strs.append(strr);		//文字を保存
			//果し合い防御バランス
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", duelGuardBalance);
			strr = charr;
			strs.append(strr);		//文字を保存
			//果し合い堅さバランス
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", duelHardnessBalance);
			strr = charr;
			strs.append(strr);		//文字を保存
			//穴落ちの負け判定
			strr = ", ";
			strs.append(strr);		//文字を保存
			sprintf(charr, "%d", fallLose);
			strr = charr;
			strs.append(strr);		//文字を保存

			strr = ",\n#SETTINGDATAEND#\n";
			strs.append(strr);		//文字を保存
			sprintf(fileChar, "Datas/duelsetting.txt");
			fo.open(fileChar);
			fo.write(strs.c_str(), strs.size());
			fo.close();
			strs.clear();
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
			sound[23]->play(false);
		}
	//キャラ選択
	}else if (tradeFlow == 12){
		int duelTotalImportChaNum = 0;
		int duelTotalMainChaNum = 0;
		int duelTotalFamilyNum = 0;
		for (int i = 0;i < duelCharaImportData.size();i++){
			duelTotalImportChaNum += duelCharaImportData[i].size();
		}
		for (int i = 0;i < duelMainChaOn.size();i++){
			if (duelMainChaOn[i]) duelTotalMainChaNum++;
		}
		for (int i = 0;i < duelFamilyOn.size();i++){
			if (duelFamilyOn[i]) duelTotalFamilyNum++;
		}
		if (duelPlayer[tradeTurn] > 0){
			xPush = inpc[duelPlayer[tradeTurn] - 1]->xPush;
			yPush = inpc[duelPlayer[tradeTurn] - 1]->yPush;
			x = inpc[duelPlayer[tradeTurn] - 1]->x;
			y = inpc[duelPlayer[tradeTurn] - 1]->y;
			punchPush = inpc[duelPlayer[tradeTurn] - 1]->punchPush;
			kickPush = inpc[duelPlayer[tradeTurn] - 1]->kickPush;
			selectPush = inpc[duelPlayer[tradeTurn] - 1]->selectPush;
			startPush = inpc[duelPlayer[tradeTurn] - 1]->startPush;
		}
		if (xPush > 0){
			duelSelectChaNum[tradeTurn]++;
			if (duelSelectChaNum[tradeTurn] >= duelTotalImportChaNum + duelTotalMainChaNum + duelTotalFamilyNum * (10 + 10 * duelSecondFollower)) duelSelectChaNum[tradeTurn] = 0;
			if (!duelSameChara){
				bool sameOn;
				do {
					sameOn = false;
					for (int i = 0;i < tradeTurn;i++){
						if (duelSelectChaNum[i] == duelSelectChaNum[tradeTurn]) sameOn = true;
					}
					if (sameOn){
						duelSelectChaNum[tradeTurn]++;
						if (duelSelectChaNum[tradeTurn] >= duelTotalImportChaNum + duelTotalMainChaNum + duelTotalFamilyNum * (10 + 10 * duelSecondFollower)) duelSelectChaNum[tradeTurn] = 0;
					}
				}while (sameOn);
			}
		}else if (xPush < 0){
			duelSelectChaNum[tradeTurn]--;
			if (duelSelectChaNum[tradeTurn] < 0) duelSelectChaNum[tradeTurn] = duelTotalImportChaNum + duelTotalMainChaNum + duelTotalFamilyNum * (10 + 10 * duelSecondFollower) - 1;
			if (!duelSameChara){
				bool sameOn;
				do {
					sameOn = false;
					for (int i = 0;i < tradeTurn;i++){
						if (duelSelectChaNum[i] == duelSelectChaNum[tradeTurn]) sameOn = true;
					}
					if (sameOn){
						duelSelectChaNum[tradeTurn]--;
						if (duelSelectChaNum[tradeTurn] < 0) duelSelectChaNum[tradeTurn] = duelTotalImportChaNum + duelTotalMainChaNum + duelTotalFamilyNum * (10 + 10 * duelSecondFollower) - 1;
					}
				}while (sameOn);
			}
		}
		if (xPush != 0) sound[23]->play(false);
		if (x > 0 && x < 32) xPushCount++;
		else if (x < 0 && x > -32) xPushCount--;
		else if (x == 0) xPushCount = 0;
		if (xPushCount == 32){
			duelSelectChaNum[tradeTurn]++;
			if (duelSelectChaNum[tradeTurn] >= duelTotalImportChaNum + duelTotalMainChaNum + duelTotalFamilyNum * (10 + 10 * duelSecondFollower)) duelSelectChaNum[tradeTurn] = 0;
			if (!duelSameChara){
				bool sameOn;
				do {
					sameOn = false;
					for (int i = 0;i < tradeTurn;i++){
						if (duelSelectChaNum[i] == duelSelectChaNum[tradeTurn]) sameOn = true;
					}
					if (sameOn){
						duelSelectChaNum[tradeTurn]++;
						if (duelSelectChaNum[tradeTurn] >= duelTotalImportChaNum + duelTotalMainChaNum + duelTotalFamilyNum * (10 + 10 * duelSecondFollower)) duelSelectChaNum[tradeTurn] = 0;
					}
				}while (sameOn);
			}
			xPushCount -= 4;
			sound[23]->play(false);
		}else if (xPushCount == -32){
			duelSelectChaNum[tradeTurn]--;
			if (duelSelectChaNum[tradeTurn] < 0) duelSelectChaNum[tradeTurn] = duelTotalImportChaNum + duelTotalMainChaNum + duelTotalFamilyNum * (10 + 10 * duelSecondFollower) - 1;
			if (!duelSameChara){
				bool sameOn;
				do {
					sameOn = false;
					for (int i = 0;i < tradeTurn;i++){
						if (duelSelectChaNum[i] == duelSelectChaNum[tradeTurn]) sameOn = true;
					}
					if (sameOn){
						duelSelectChaNum[tradeTurn]--;
						if (duelSelectChaNum[tradeTurn] < 0) duelSelectChaNum[tradeTurn] = duelTotalImportChaNum + duelTotalMainChaNum + duelTotalFamilyNum * (10 + 10 * duelSecondFollower) - 1;
					}
				}while (sameOn);
			}
			xPushCount += 4;
			sound[23]->play(false);
		}
		if (duelPlayer[tradeTurn] > 0){
			if (yPush > 0) duelBringWeapon[tradeTurn]++;
			else if (yPush < 0) duelBringWeapon[tradeTurn]--;
			if (duelBringWeapon[tradeTurn] < 0) duelBringWeapon[tradeTurn] = 6;
			else if (duelBringWeapon[tradeTurn] >= 7) duelBringWeapon[tradeTurn] = 0;
			if (yPush != 0) sound[23]->play(false);
		}
		if (punchPush > 0 && kickPush > 0){
			pageNumY++;
			if (pageNumY >= 4) pageNumY = 0;
			sound[23]->play(false);
		}else if (kickPush > 0){
			if (tradeTurn > 0){
				tradeTurn--;
				sound[23]->play(false);
			}
			duelRndOn = false;
		}else if (punchPush > 0){
			if (!duelSameChara){
				bool sameOn = false;
				for (int i = 0;i < tradeTurn;i++){
					if (duelSelectChaNum[i] == duelSelectChaNum[tradeTurn]) sameOn = true;
				}
				if (!sameOn){
					tradeTurn++;
					sound[23]->play(false);
				}
			}else{
				tradeTurn++;
				sound[23]->play(false);
			}
			duelRndOn = false;
		}else if (selectPush > 0){
			if (!duelRndOn) duelRndOn = true;
			else duelRndOn = false;
			sound[23]->play(false);
		}else if (startPush > 0){
			for (int i = tradeTurn;i < duelSelectChaNum.size();i++){
				bool sameOn;
				do {
					duelSelectChaNum[i] = (int)(rand() * (duelTotalImportChaNum + duelTotalMainChaNum + duelTotalFamilyNum * (10 + 10 * duelSecondFollower)) / (1.0 + RAND_MAX));
					sameOn = false;
					if (!duelSameChara){
						for (int j = 0;j < i;j++){
							if (duelSelectChaNum[j] == duelSelectChaNum[i]) sameOn = true;
						}
					}
				}while (sameOn);
				//武器ランダム取得
				int chaNum;
				int take;
				int bring;
				//インポートキャラ
				if (duelSelectChaNum[i] < duelTotalImportChaNum){
					int importSaveNum = 0;
					int importChaNum = 0;
					for (int j = -1;j < duelSelectChaNum[i];j++){
						if (importChaNum >= duelCharaImportData[importSaveNum].size()){
							importSaveNum++;
							importChaNum = 0;
						}
						while (duelCharaImportData[importSaveNum].empty()){
							importSaveNum++;
						}
						importChaNum++;
					}
					importChaNum--;
					chaNum = duelCharaImportData[importSaveNum][importChaNum][0];
					take = COMData[CharaData[chaNum][4]][11];
					bring = COMData[CharaData[chaNum][4]][12];
				//メインキャラ
				}else if (duelSelectChaNum[i] < duelTotalImportChaNum + duelTotalMainChaNum){
					int duelMainNum = -1;
					for (int j = 0;j < duelMainChaOn.size();j++){
						if (duelMainChaOn[j]){
							duelMainNum++;
							if (duelSelectChaNum[i] - duelTotalImportChaNum == duelMainNum){
								duelMainNum = j;
								break;
							}
						}
					}
					if (duelMainNum < duelMainChaNum.size() - DuelCharaData2.size()){
						chaNum = duelMainChaNum[duelMainNum];
						take = COMData[DuelCharaData[chaNum][4]][11];
						bring = COMData[DuelCharaData[chaNum][4]][12];
					}else{
						chaNum = duelMainChaNum[duelMainNum];
						take = COMData[DuelCharaData2[chaNum][11]][11];
						bring = COMData[DuelCharaData2[chaNum][11]][12];
					}
				//手下キャラ
				}else{
					int duelFamNum = -1;
					for (int j = 0;j < duelFamilyOn.size();j++){
						if (duelFamilyOn[j]){
							duelFamNum++;
							if ((duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) / (10 + 10 * duelSecondFollower) == duelFamNum){
								duelFamNum = j;
								break;
							}
						}
					}
					take = COMData[FamilyData[duelFamilyNum[duelFamNum]][2]][11];
					bring = COMData[FamilyData[duelFamilyNum[duelFamNum]][2]][12];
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
					duelBringWeapon[i] = weapon[rnd];
				}
			}
			tradeTurn = duelSelectChaNum.size();
			duelRndOn = false;
			sound[23]->play(false);
		}
		if (duelRndOn){
			bool sameOn;
			do {
				duelSelectChaNum[tradeTurn] = (int)(rand() * (duelTotalImportChaNum + duelTotalMainChaNum + duelTotalFamilyNum * (10 + 10 * duelSecondFollower)) / (1.0 + RAND_MAX));
				sameOn = false;
				if (!duelSameChara){
					for (int i = 0;i < tradeTurn;i++){
						if (duelSelectChaNum[i] == duelSelectChaNum[tradeTurn]) sameOn = true;
					}
				}
			}while (sameOn);
		}
		//ステージ選択へ
		if (tradeTurn >= duelSelectChaNum.size()){
			vector<SpeakChara*>::iterator it2 = spchaq.begin();
			int i = 0;
			while (it2 != spchaq.end())  // 末尾要素まで
			{
				delete spchaq[i];
				spchaq.erase(it2);
			}
			tradeFlow = 13;
			pageNumY = 0;
			tradeTurn = 0;
			duelRndOn = false;
			duelStage = 0;
			str1 = "すてーじを　えらんでください心";
			str2 = "";
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			speakCount[0] = 500 / (speakSpeed + 1);
		}
	//ステージ選択
	}else if (tradeFlow == 13){
		if (yPush > 0) duelStage++;
		else if (yPush < 0) duelStage--;
		
		if (y > 0 && yPushCount < 32) yPushCount++;
		else if (y < 0 && yPushCount > -32) yPushCount--;
		else if (y == 0) yPushCount = 0;
		if (yPushCount == 32){
			duelStage++;
			yPushCount -= 4;
			sound[23]->play(false);
		}else if (yPushCount == -32){
			duelStage--;
			yPushCount += 4;
			sound[23]->play(false);
		}
		if (yPush != 0) sound[23]->play(false);
		if (xPush > 0) duelStage += 9;
		else if (xPush < 0) duelStage -= 9;
		
		if (x > 0 && xPushCount < 32) xPushCount++;
		else if (x < 0 && xPushCount > -32) xPushCount--;
		else if (x == 0) xPushCount = 0;
		if (xPushCount == 32){
			duelStage += 9;
			xPushCount -= 4;
			sound[23]->play(false);
		}else if (xPushCount == -32){
			duelStage -= 9;
			xPushCount += 4;
			sound[23]->play(false);
		}
		if (xPush != 0) sound[23]->play(false);
		if (duelStage < 0) duelStage = duelStageName.size();
		else if (duelStage >= duelStageName.size() + 1) duelStage = 0;
		//果し合い開始
		if (punchPush > 0 || startPush > 0){
			int duelTotalImportChaNum = 0;
			int duelTotalMainChaNum = 0;
			int duelTotalFamilyNum = 0;
			for (int i = 0;i < duelCharaImportData.size();i++){
				duelTotalImportChaNum += duelCharaImportData[i].size();
			}
			for (int i = 0;i < duelMainChaOn.size();i++){
				if (duelMainChaOn[i]) duelTotalMainChaNum++;
			}
			for (int i = 0;i < duelFamilyOn.size();i++){
				if (duelFamilyOn[i]) duelTotalFamilyNum++;
			}
			if (duelStage == 0){
				duelStage = (int)(rand() * duelStageName.size() / (1.0 + RAND_MAX));
			}else{
				duelStage--;
			}
			int stageNum = 0;
			for (int j = 0;j < countryFileNum.size();j++){
				stageNum += countryFileNum[j];
			}
			if (duelStage >= stageNum) duelStageOn = true;
			else duelStageOn = false;
			if (!duelStageOn){
				countryNum = 0;
				areaNum = 0;
				for (int j = 0;j <= duelStage;j++){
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
				countryNum = duelStage - stageNum;
			}
			stg = new Stage(countryNum, areaNum, duelStageOn, false);
			if (DRAW_MODE == 0) main_Surface->ReleaseDC(hdcDirectX);
//			for (int i = 0;i < CharaSaveData.size();i++){
			for (int i = 0;i < duelSelectChaNum.size();i++){
				int teamNum;
				int teamSize = i;
				for (int j = 0;j < duelTeam.size();j++){
					teamSize -= duelTeam[j];
					if (teamSize < 0){
						teamNum = j;
						break;
					}
				}
				//インポートキャラ作成
				if (duelSelectChaNum[i] < duelTotalImportChaNum){
					int importSaveNum = 0;
					int importChaNum = 0;
					for (int j = -1;j < duelSelectChaNum[i];j++){
						if (importChaNum >= duelCharaImportData[importSaveNum].size()){
							importSaveNum++;
							importChaNum = 0;
						}
						while (duelCharaImportData[importSaveNum].empty()){
							importSaveNum++;
						}
						importChaNum++;
					}
					importChaNum--;
					int chaNum = duelCharaImportData[importSaveNum][importChaNum][0];
					chara.push_back(new Human(
						hdcSurface,
						fcBoss->hdcColoredFace,
						hdcFaceMask,
						fcFollower->hdcColoredFace,
						hdcFollowerFaceMask,
//						bdBoss[chaNum]->hdcColoredBody,
//						bdParty[i]->hdcColoredBody,
						hdcBody,
						hdcBodyMask,
						fcBoss->facebmp,
						fcFollower->facebmp,
//						bdBoss[chaNum]->bodybmp,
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
						duelCharaImportDataName[importSaveNum][importChaNum],		//キャラの名前
						NULL,		//入力値クラス
						0,  			//プレイヤーの識別
						teamNum + 1,  			//味方の識別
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
						duelCharaImportData[importSaveNum][importChaNum][2],			//キャラのパンチ力
						duelCharaImportData[importSaveNum][importChaNum][3],			//キャラのキック力
						duelCharaImportData[importSaveNum][importChaNum][4],			//キャラの武器力
						duelCharaImportData[importSaveNum][importChaNum][5],			//キャラの投げ
						duelCharaImportData[importSaveNum][importChaNum][6],			//キャラの素早さ
						duelCharaImportData[importSaveNum][importChaNum][7],			//キャラのばね
						duelCharaImportData[importSaveNum][importChaNum][8],			//キャラの防御力
						duelCharaImportData[importSaveNum][importChaNum][9],			//キャラの打たれ強さ
						duelCharaImportData[importSaveNum][importChaNum][10],			//キャラの気力
						duelCharaImportData[importSaveNum][importChaNum][10],			//キャラの気力上限
						duelCharaImportData[importSaveNum][importChaNum][11],			//キャラの体力
						duelCharaImportData[importSaveNum][importChaNum][11],			//キャラの体力上限
						duelSpecialImportData[importSaveNum][importChaNum],		//使える必殺技
						ClothesColor[CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][7]],
						SkinColor[CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][8]],
						LineColor[CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][9]],
						EyeColor[CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][10]],
						i			//バーの位置
					));
//					if (i < playerNum){
					if (duelPlayer[i] > 0){
						chara.back()->status->player = duelPlayer[i];
						chara.back()->inpc = inpc[duelPlayer[i] - 1];
						if (duelBringWeapon[i] == 1) chara.back()->status->weaponCall = 12;
						else if (duelBringWeapon[i] == 2) chara.back()->status->weaponCall = 13;
						else if (duelBringWeapon[i] == 3) chara.back()->status->weaponCall = 14;
						else if (duelBringWeapon[i] == 4) chara.back()->status->weaponCall = 15;
						else if (duelBringWeapon[i] == 5) chara.back()->status->weaponCall = 16;
						else if (duelBringWeapon[i] == 6) chara.back()->status->weaponCall = 17;
					}else{
						coma.push_back(new COMAction(
							chara.back(),
							stg,			//地形
							ststcha[stg->colorType],		//文字
							spc[1],			//台詞データ
							COMDataName[chara.back()->status->COMdata],		//思考情報
							COMData[chara.back()->status->COMdata]		//思考情報
						));
						coma.back()->WeaponBring();
						coma.back()->targetOperations = duelCharaImportData[importSaveNum][importChaNum][26];
						coma.back()->styleOperations = duelCharaImportData[importSaveNum][importChaNum][27];
						coma.back()->speedOperations = duelCharaImportData[importSaveNum][importChaNum][28];
						coma.back()->weaponOperations = duelCharaImportData[importSaveNum][importChaNum][29];
					}
					if (duelCharaImportData[importSaveNum][importChaNum][1] > 0){
						//装備アイテム反映
						specialEfficacyEmpty.clear();		//特殊効果一覧
						for (int j = 0;j < duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1].size();j++){
							bool equipOn = false;
							for (int k = 0;k < duelPlayerEquipmentImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1].size();k++){
								if (duelPlayerEquipmentImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][k] == j) equipOn = true;
							}
							if (equipOn){
								if (duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][j] == 151){
									il->Efficacy(enemyStatusOn, duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][j], chara.back()->status, specialEfficacyEmpty);
								}
							}
						}
						for (int j = 0;j < duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1].size();j++){
							bool equipOn = false;
							for (int k = 0;k < duelPlayerEquipmentImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1].size();k++){
								if (duelPlayerEquipmentImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][k] == j) equipOn = true;
							}
							if (equipOn){
								il->Efficacy(enemyStatusOn, duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][j], chara.back()->status, specialEfficacyEmpty);
							}
						}
						il->efficacyNarration.clear();
					}
					chara.back()->status->eStatus = chara.back()->status->eMStatus;
					chara.back()->status->sStatus = chara.back()->status->sMStatus;
				//メインキャラ作成
				}else if (duelSelectChaNum[i] < duelTotalImportChaNum + duelTotalMainChaNum){
					int duelMainNum = -1;
					for (int j = 0;j < duelMainChaOn.size();j++){
						if (duelMainChaOn[j]){
							duelMainNum++;
							if (duelSelectChaNum[i] - duelTotalImportChaNum == duelMainNum){
								duelMainNum = j;
								break;
							}
						}
					}
					if (duelMainNum < duelMainChaNum.size() - DuelCharaData2.size()){
						int chaNum = duelMainChaNum[duelMainNum];
						chara.push_back(new Human(
							hdcSurface,
							fcBoss->hdcColoredFace,
							hdcFaceMask,
							fcFollower->hdcColoredFace,
							hdcFollowerFaceMask,
			//				bdBoss[chaNum]->hdcColoredBody,
			//				bdParty[i]->hdcColoredBody,
							hdcBody,
							hdcBodyMask,
							fcBoss->facebmp,
							fcFollower->facebmp,
			//				bdBoss[chaNum]->bodybmp,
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
							DuelCharaDataName[chaNum],		//キャラの名前
							NULL,		//入力値クラス
							0,  			//プレイヤーの識別
							teamNum + 1,  			//味方の識別
							DuelCharaData[chaNum][4],  			//ＣＰＵ思考の識別
							DuelCharaData[chaNum][0],	 			//顔の識別
							true,			//顔タイプ判定
							chaNum,	 			//キャラ番号
							true,			//ボス判定
							DuelCharaData[chaNum][6],  			//所持金
							charX[0],					//キャラのx座標
							charY[0],					//キャラのy座標
							0.0,					//キャラのz座標
							topographyZ,		//地形情報
							(i + 1) % 2,				//キャラの向き 0:左、1:右
							cas->StatusVal(DuelCharaData[chaNum][1], DuelCharaData[chaNum][2], DuelCharaData[chaNum][3], 0),			//キャラのパンチ力
							cas->StatusVal(DuelCharaData[chaNum][1], DuelCharaData[chaNum][2], DuelCharaData[chaNum][3], 1),			//キャラのキック力
							cas->StatusVal(DuelCharaData[chaNum][1], DuelCharaData[chaNum][2], DuelCharaData[chaNum][3], 2),			//キャラの武器力
							cas->StatusVal(DuelCharaData[chaNum][1], DuelCharaData[chaNum][2], DuelCharaData[chaNum][3], 3),			//キャラの投げ
							cas->StatusVal(DuelCharaData[chaNum][1], DuelCharaData[chaNum][2], DuelCharaData[chaNum][3], 4),			//キャラの素早さ
							cas->StatusVal(DuelCharaData[chaNum][1], DuelCharaData[chaNum][2], DuelCharaData[chaNum][3], 5),			//キャラのばね
							cas->StatusVal(DuelCharaData[chaNum][1], DuelCharaData[chaNum][2], DuelCharaData[chaNum][3], 6),			//キャラの防御力
							cas->StatusVal(DuelCharaData[chaNum][1], DuelCharaData[chaNum][2], DuelCharaData[chaNum][3], 7),			//キャラの打たれ強さ
							cas->StatusVal(DuelCharaData[chaNum][1], DuelCharaData[chaNum][2], DuelCharaData[chaNum][3], 8),			//キャラの気力
							cas->StatusVal(DuelCharaData[chaNum][1], DuelCharaData[chaNum][2], DuelCharaData[chaNum][3], 8),			//キャラの気力上限
							cas->StatusVal(DuelCharaData[chaNum][1], DuelCharaData[chaNum][2], DuelCharaData[chaNum][3], 9),			//キャラの体力
							cas->StatusVal(DuelCharaData[chaNum][1], DuelCharaData[chaNum][2], DuelCharaData[chaNum][3], 9),			//キャラの体力上限
							DuelSpecialData[chaNum],		//使える必殺技
							ClothesColor[DuelCharaData[duelMainChaNum[duelMainNum]][7]],
							SkinColor[DuelCharaData[duelMainChaNum[duelMainNum]][8]],
							LineColor[DuelCharaData[duelMainChaNum[duelMainNum]][9]],
							EyeColor[DuelCharaData[duelMainChaNum[duelMainNum]][10]],
							i			//バーの位置
						));
					}else{
						int chaNum = duelMainChaNum[duelMainNum];
						chara.push_back(new Human(
							hdcSurface,
							fcBoss->hdcColoredFace,
							hdcFaceMask,
							fcFollower->hdcColoredFace,
							hdcFollowerFaceMask,
			//				bdBoss[chaNum]->hdcColoredBody,
			//				bdParty[i]->hdcColoredBody,
							hdcBody,
							hdcBodyMask,
							fcBoss->facebmp,
							fcFollower->facebmp,
			//				bdBoss[chaNum]->bodybmp,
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
							DuelCharaDataName2[chaNum],		//キャラの名前
							NULL,		//入力値クラス
							0,  			//プレイヤーの識別
							teamNum + 1,  			//味方の識別
							DuelCharaData2[chaNum][11],  			//ＣＰＵ思考の識別
							DuelCharaData2[chaNum][0],	 			//顔の識別
							true,			//顔タイプ判定
							chaNum,	 			//キャラ番号
							true,			//ボス判定
							0,  			//所持金
							charX[0],					//キャラのx座標
							charY[0],					//キャラのy座標
							0.0,					//キャラのz座標
							topographyZ,		//地形情報
							(i + 1) % 2,				//キャラの向き 0:左、1:右
							DuelCharaData2[chaNum][1],			//キャラのパンチ力
							DuelCharaData2[chaNum][2],			//キャラのキック力
							DuelCharaData2[chaNum][3],			//キャラの武器力
							DuelCharaData2[chaNum][4],			//キャラの投げ
							DuelCharaData2[chaNum][5],			//キャラの素早さ
							DuelCharaData2[chaNum][6],			//キャラのばね
							DuelCharaData2[chaNum][7],			//キャラの防御力
							DuelCharaData2[chaNum][8],			//キャラの打たれ強さ
							DuelCharaData2[chaNum][9],			//キャラの気力
							DuelCharaData2[chaNum][9],			//キャラの気力上限
							DuelCharaData2[chaNum][10],			//キャラの体力
							DuelCharaData2[chaNum][10],			//キャラの体力上限
							DuelSpecialData2[chaNum],		//使える必殺技
							ClothesColor[DuelCharaData2[duelMainChaNum[duelMainNum]][12]],
							SkinColor[DuelCharaData2[duelMainChaNum[duelMainNum]][13]],
							LineColor[DuelCharaData2[duelMainChaNum[duelMainNum]][14]],
							EyeColor[DuelCharaData2[duelMainChaNum[duelMainNum]][15]],
							i			//バーの位置
						));
					}
					if (duelPlayer[i] > 0){
						chara.back()->status->player = duelPlayer[i];
						chara.back()->inpc = inpc[duelPlayer[i] - 1];
						if (duelBringWeapon[i] == 1) chara.back()->status->weaponCall = 12;
						else if (duelBringWeapon[i] == 2) chara.back()->status->weaponCall = 13;
						else if (duelBringWeapon[i] == 3) chara.back()->status->weaponCall = 14;
						else if (duelBringWeapon[i] == 4) chara.back()->status->weaponCall = 15;
						else if (duelBringWeapon[i] == 5) chara.back()->status->weaponCall = 16;
						else if (duelBringWeapon[i] == 6) chara.back()->status->weaponCall = 17;
					}else{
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
						coma.back()->WeaponBring();
					}
					chara.back()->status->eStatus = chara.back()->status->eMStatus;
					chara.back()->status->sStatus = chara.back()->status->sMStatus;
					
					if (duelMainNum < duelMainChaNum.size() - DuelCharaData2.size()){
						chara.back()->status->snowCleatOn = duelHandicap[0];
						chara.back()->status->spikeCleatOn = duelHandicap[1];
						chara.back()->status->camelCleatOn = duelHandicap[2];
						chara.back()->status->kappaCleatOn = duelHandicap[3];
						chara.back()->status->airFreeOn = duelHandicap[4];
						chara.back()->status->magicRecoverOn = duelHandicap[5];
						chara.back()->status->merikenOn = duelHandicap[6];
						chara.back()->status->stickOn = duelHandicap[7];
						chara.back()->status->yawaraOn = duelHandicap[8];
						chara.back()->status->coolerOn = duelHandicap[9];
						chara.back()->status->drainOn = duelHandicap[10];
						chara.back()->status->thornOn = duelHandicap[11];
						chara.back()->status->criticalOn = duelHandicap[12];
						chara.back()->status->kungfuOn = duelHandicap[13];
						chara.back()->status->paralyzeOn = duelHandicap[14];
						chara.back()->status->tenguOn = duelHandicap[15];
						chara.back()->status->goddessOn = duelHandicap[16];
						chara.back()->status->tumbleOn = duelHandicap[17];
						chara.back()->status->slipperyOn = duelHandicap[18];
						chara.back()->status->specialMasterOn = duelHandicap[19];
						chara.back()->status->yamadaScrollOn = duelHandicap[20];
						chara.back()->status->carelessOn = duelHandicap[21];
						chara.back()->status->ironOn = duelHandicap[22];
						chara.back()->status->sankichiOn = duelHandicap[23];
						chara.back()->status->blowOn = duelHandicap[24];
						chara.back()->status->bomberOn = duelHandicap[25];
						chara.back()->status->malevolentOn = duelHandicap[26];
						chara.back()->status->wrathOn = duelHandicap[27];
						chara.back()->status->reverseOn = duelHandicap[28];
						chara.back()->status->staggerOn = duelHandicap[29];
						chara.back()->status->reduceOn = duelHandicap[30];
						chara.back()->status->firepowerOn = duelHandicap[31];
						chara.back()->status->lightOn = duelHandicap[32];
						chara.back()->status->patienceOn = duelHandicap[33];
						chara.back()->status->zantetsuOn = duelHandicap[34];
						chara.back()->status->firefightOn = duelHandicap[35];
						chara.back()->status->medusaOn = duelHandicap[36];
						chara.back()->status->elbowOn = duelHandicap[37];
						chara.back()->status->venomOn = duelHandicap[38];
						chara.back()->status->cancelOn = duelHandicap[39];
					}else{
						int chaNum = duelMainChaNum[duelMainNum];
						for (int j = 0;j < DuelEquipData2[chaNum].size();j++){
							if (DuelEquipData2[chaNum][j] == 0) chara.back()->status->snowCleatOn = true;
							else if (DuelEquipData2[chaNum][j] == 1) chara.back()->status->spikeCleatOn = true;
							else if (DuelEquipData2[chaNum][j] == 2) chara.back()->status->camelCleatOn = true;
							else if (DuelEquipData2[chaNum][j] == 3) chara.back()->status->kappaCleatOn = true;
							else if (DuelEquipData2[chaNum][j] == 4) chara.back()->status->airFreeOn = true;
							else if (DuelEquipData2[chaNum][j] == 5) chara.back()->status->magicRecoverOn = true;
							else if (DuelEquipData2[chaNum][j] == 6) chara.back()->status->merikenOn = true;
							else if (DuelEquipData2[chaNum][j] == 7) chara.back()->status->stickOn = true;
							else if (DuelEquipData2[chaNum][j] == 8) chara.back()->status->yawaraOn = true;
							else if (DuelEquipData2[chaNum][j] == 9) chara.back()->status->coolerOn = true;
							else if (DuelEquipData2[chaNum][j] == 10) chara.back()->status->drainOn = true;
							else if (DuelEquipData2[chaNum][j] == 11) chara.back()->status->thornOn = true;
							else if (DuelEquipData2[chaNum][j] == 12) chara.back()->status->criticalOn = true;
							else if (DuelEquipData2[chaNum][j] == 13) chara.back()->status->kungfuOn = true;
							else if (DuelEquipData2[chaNum][j] == 14) chara.back()->status->paralyzeOn = true;
							else if (DuelEquipData2[chaNum][j] == 15) chara.back()->status->tenguOn = true;
							else if (DuelEquipData2[chaNum][j] == 16) chara.back()->status->goddessOn = true;
							else if (DuelEquipData2[chaNum][j] == 17) chara.back()->status->tumbleOn = true;
							else if (DuelEquipData2[chaNum][j] == 18) chara.back()->status->slipperyOn = true;
							else if (DuelEquipData2[chaNum][j] == 19) chara.back()->status->specialMasterOn = true;
							else if (DuelEquipData2[chaNum][j] == 20) chara.back()->status->yamadaScrollOn = true;
							else if (DuelEquipData2[chaNum][j] == 21) chara.back()->status->carelessOn = true;
							else if (DuelEquipData2[chaNum][j] == 22) chara.back()->status->ironOn = true;
							else if (DuelEquipData2[chaNum][j] == 23) chara.back()->status->sankichiOn = true;
							else if (DuelEquipData2[chaNum][j] == 24) chara.back()->status->blowOn = true;
							else if (DuelEquipData2[chaNum][j] == 25) chara.back()->status->bomberOn = true;
							else if (DuelEquipData2[chaNum][j] == 26) chara.back()->status->malevolentOn = true;
							else if (DuelEquipData2[chaNum][j] == 27) chara.back()->status->wrathOn = true;
							else if (DuelEquipData2[chaNum][j] == 28) chara.back()->status->reverseOn = true;
							else if (DuelEquipData2[chaNum][j] == 29) chara.back()->status->staggerOn = true;
							else if (DuelEquipData2[chaNum][j] == 30) chara.back()->status->reduceOn = true;
							else if (DuelEquipData2[chaNum][j] == 31) chara.back()->status->firepowerOn = true;
							else if (DuelEquipData2[chaNum][j] == 32) chara.back()->status->lightOn = true;
							else if (DuelEquipData2[chaNum][j] == 33) chara.back()->status->patienceOn = true;
							else if (DuelEquipData2[chaNum][j] == 34) chara.back()->status->zantetsuOn = true;
							else if (DuelEquipData2[chaNum][j] == 35) chara.back()->status->firefightOn = true;
							else if (DuelEquipData2[chaNum][j] == 36) chara.back()->status->medusaOn = true;
							else if (DuelEquipData2[chaNum][j] == 37) chara.back()->status->elbowOn = true;
							else if (DuelEquipData2[chaNum][j] == 38) chara.back()->status->venomOn = true;
							else if (DuelEquipData2[chaNum][j] == 39) chara.back()->status->cancelOn = true;
						}
					}
				//手下キャラ作成
				}else{
					int duelFamNum = -1;
					for (int j = 0;j < duelFamilyOn.size();j++){
						if (duelFamilyOn[j]){
							duelFamNum++;
							if ((duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) / (10 + 10 * duelSecondFollower) == duelFamNum){
								duelFamNum = j;
								break;
							}
						}
					}
					vector<byte> SpecialDataEmpty;
					chara.push_back(new Human(
						hdcSurface,
						fcBoss->hdcColoredFace,
						hdcFaceMask,
						fcFollower->hdcColoredFace,
						hdcFollowerFaceMask,
//						bdFollower[fm[i]->familyNum]->hdcColoredBody,
//						bdParty[i]->hdcColoredBody,
						hdcBody,
//						hdcNowFollowerBody,
						hdcBodyMask,
						fcBoss->facebmp,
						fcFollower->facebmp,
//						bdFollower[fm[i]->familyNum]->bodybmp,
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
						FollowerDataName[duelFamilyNum[duelFamNum]][(duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower)],		//キャラの名前
						NULL,		//入力値クラス
						0,  			//プレイヤーの識別
						teamNum + 1,  			//味方の識別
						FamilyData[duelFamilyNum[duelFamNum]][2],  			//ＣＰＵ思考の識別
						(duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower),	 			//顔の識別
						false,			//顔タイプ判定
						duelFamilyNum[duelFamNum],	 			//キャラ番号
						true,			//ボス判定
						FamilyData[duelFamilyNum[duelFamNum]][3],  			//所持金
						charX[0],					//キャラのx座標
						charY[0],					//キャラのy座標
						0.0,					//キャラのz座標
						topographyZ,		//地形情報
						(i + 1) % 2,				//キャラの向き 0:左、1:右
						cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 0),			//キャラのパンチ力
						cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 1),			//キャラのキック力
						cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 2),			//キャラの武器力
						cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 3),			//キャラの投げ
						cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 4),			//キャラの素早さ
						cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 5),			//キャラのばね
						cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 6),			//キャラの防御力
						cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 7),			//キャラの打たれ強さ
						cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 8),			//キャラの気力
						cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 8),			//キャラの気力上限
						cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 9),			//キャラの体力
						cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 9),			//キャラの体力上限
						SpecialDataEmpty,		//使える必殺技
						ClothesColor[FamilyData[duelFamilyNum[duelFamNum]][4]],
						SkinColor[FamilyData[duelFamilyNum[duelFamNum]][5]],
						LineColor[FamilyData[duelFamilyNum[duelFamNum]][6]],
						EyeColor[FamilyData[duelFamilyNum[duelFamNum]][7]],
						i			//バーの位置
					));
					if (duelPlayer[i] > 0){
						chara.back()->status->player = duelPlayer[i];
						chara.back()->inpc = inpc[duelPlayer[i] - 1];
						if (duelBringWeapon[i] == 1) chara.back()->status->weaponCall = 12;
						else if (duelBringWeapon[i] == 2) chara.back()->status->weaponCall = 13;
						else if (duelBringWeapon[i] == 3) chara.back()->status->weaponCall = 14;
						else if (duelBringWeapon[i] == 4) chara.back()->status->weaponCall = 15;
						else if (duelBringWeapon[i] == 5) chara.back()->status->weaponCall = 16;
						else if (duelBringWeapon[i] == 6) chara.back()->status->weaponCall = 17;
					}else{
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
						coma.back()->WeaponBring();
					}
					chara.back()->status->eStatus = chara.back()->status->eMStatus;
					chara.back()->status->sStatus = chara.back()->status->sMStatus;
					
					chara.back()->status->snowCleatOn = duelHandicap[0];
					chara.back()->status->spikeCleatOn = duelHandicap[1];
					chara.back()->status->camelCleatOn = duelHandicap[2];
					chara.back()->status->kappaCleatOn = duelHandicap[3];
					chara.back()->status->airFreeOn = duelHandicap[4];
					chara.back()->status->magicRecoverOn = duelHandicap[5];
					chara.back()->status->merikenOn = duelHandicap[6];
					chara.back()->status->stickOn = duelHandicap[7];
					chara.back()->status->yawaraOn = duelHandicap[8];
					chara.back()->status->coolerOn = duelHandicap[9];
					chara.back()->status->drainOn = duelHandicap[10];
					chara.back()->status->thornOn = duelHandicap[11];
					chara.back()->status->criticalOn = duelHandicap[12];
					chara.back()->status->kungfuOn = duelHandicap[13];
					chara.back()->status->paralyzeOn = duelHandicap[14];
					chara.back()->status->tenguOn = duelHandicap[15];
					chara.back()->status->goddessOn = duelHandicap[16];
					chara.back()->status->tumbleOn = duelHandicap[17];
					chara.back()->status->slipperyOn = duelHandicap[18];
					chara.back()->status->specialMasterOn = duelHandicap[19];
					chara.back()->status->yamadaScrollOn = duelHandicap[20];
					chara.back()->status->carelessOn = duelHandicap[21];
					chara.back()->status->ironOn = duelHandicap[22];
					chara.back()->status->sankichiOn = duelHandicap[23];
					chara.back()->status->blowOn = duelHandicap[24];
					chara.back()->status->bomberOn = duelHandicap[25];
					chara.back()->status->malevolentOn = duelHandicap[26];
					chara.back()->status->wrathOn = duelHandicap[27];
					chara.back()->status->reverseOn = duelHandicap[28];
					chara.back()->status->staggerOn = duelHandicap[29];
					chara.back()->status->reduceOn = duelHandicap[30];
					chara.back()->status->firepowerOn = duelHandicap[31];
					chara.back()->status->lightOn = duelHandicap[32];
					chara.back()->status->patienceOn = duelHandicap[33];
					chara.back()->status->zantetsuOn = duelHandicap[34];
					chara.back()->status->firefightOn = duelHandicap[35];
					chara.back()->status->medusaOn = duelHandicap[36];
					chara.back()->status->elbowOn = duelHandicap[37];
					chara.back()->status->venomOn = duelHandicap[38];
					chara.back()->status->cancelOn = duelHandicap[39];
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
			if (duelWeaponMaxNum <= stg->WeaponType.size()) weapNum = duelWeaponMaxNum;
			else weapNum = stg->WeaponType.size();
			for (int i = 0;i < weapNum;i++){
				weapOn = true;
				if (duelWeaponMaxNum <= stg->WeaponType.size()) weapOn = (int)(rand() * 2 / (1.0 + RAND_MAX));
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
			
			//連続撃破モード雑魚選択
			if (duelType == 1){
				rnd = (int)(rand() * (duelFamilyNum.size() * duelNowFrequency / duelFrequency - duelFamilyNum.size() * (duelNowFrequency - 1) / duelFrequency) / (1.0 + RAND_MAX));
				duelFamily = duelFamilyNum[rnd + duelFamilyNum.size() * (duelNowFrequency - 1) / duelFrequency];
				followerYetNum.clear();
				followerEndNum.clear();
				duelFrame = 0;
				duelSecond = 0;
				duelMinute = 0;
				str = FamilyDataName[duelFamily];
				str.append("いっかの　とせいにんだ！");
				if (spchas[0]) delete spchas[0];
				spchas[0] = new SpeakChara(ststcha[stg->colorType], str);
				speakCount[0] = 500 / (speakSpeed + 1);
			}
			
			Menu = 0;
			thisChaNum.clear();
			cursorCount = 0;
			areachangeInitOn = true;
			rank = duelNum;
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
			if (!bgms[0]->pDSData){
				rnd = (int)(rand() * duelSelectChaNum.size() / (1.0 + RAND_MAX));
				//インポートキャラ
				if (duelSelectChaNum[rnd] < duelTotalImportChaNum){
					if (bgms[0]) delete bgms[0];
					int importSaveNum = 0;
					int importChaNum = 0;
					for (int j = -1;j < duelSelectChaNum[rnd];j++){
						if (importChaNum >= duelCharaImportData[importSaveNum].size()){
							importSaveNum++;
							importChaNum = 0;
						}
						while (duelCharaImportData[importSaveNum].empty()){
							importSaveNum++;
						}
						importChaNum++;
					}
					importChaNum--;
					int chaNum = duelCharaImportData[importSaveNum][importChaNum][0];
					sprintf(fileChar, "Bgms/Boss%d.wav", CharaData[chaNum][11]);
					sprintf(fileIntroChar, "Bgms/Boss%d.txt", CharaData[chaNum][11]);
					bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				//メインキャラ
				}else if (duelSelectChaNum[rnd] < duelTotalImportChaNum + duelTotalMainChaNum){
					if (bgms[0]) delete bgms[0];
					int duelMainNum = -1;
					for (int j = 0;j < duelMainChaOn.size();j++){
						if (duelMainChaOn[j]){
							duelMainNum++;
							if (duelSelectChaNum[rnd] - duelTotalImportChaNum == duelMainNum){
								duelMainNum = j;
								break;
							}
						}
					}
					int chaNum = duelMainChaNum[duelMainNum];
					if (duelMainNum < duelMainChaNum.size() - DuelCharaData2.size()){
						sprintf(fileChar, "Bgms/Boss%d.wav", DuelCharaData[chaNum][11]);
						sprintf(fileIntroChar, "Bgms/Boss%d.txt", DuelCharaData[chaNum][11]);
					}else{
						sprintf(fileChar, "Bgms/Boss%d.wav", DuelCharaData2[chaNum][16]);
						sprintf(fileIntroChar, "Bgms/Boss%d.txt", DuelCharaData2[chaNum][16]);
					}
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
	//ハンデ設定
	}else if (tradeFlow == 14){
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
		else if (menuCursorY > 39) menuCursorY--;
		else if (yPush != 0) sound[23]->play(false);
		if (xPush > 0) menuCursorY += 9;
		else if (xPush < 0) menuCursorY -= 9;
		if (menuCursorY < 0) menuCursorY += 9;
		else if (menuCursorY > 39) menuCursorY -= 9;
		else if (xPush != 0) sound[23]->play(false);
		pageNumX = menuCursorY / 27;
		if (punchPush > 0){
			if (!duelHandicap[menuCursorY]) duelHandicap[menuCursorY] = true;
			else duelHandicap[menuCursorY] = false;
			sound[23]->play(false);
		}
		if (kickPush > 0 || startPush > 0){
			tradeFlow = 10;
			menuCursorY = 2;
			pageNumX = 0;
			menuScreenX = 0;
			sound[23]->play(false);
			strs = "#HANDIDATASTART#\n";
			int pass1, pass2;
			string strr;
			char charr[512];
			
			//ハンデデータ
			for (int i = 0;i < duelHandicap.size();i++){
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", (byte)(duelHandicap[i]));
				strr = charr;
				strs.append(strr);		//文字を保存
			}

			strr = ",\n#HANDIDATAEND#\n";
			strs.append(strr);		//文字を保存
			sprintf(fileChar, "Datas/duelhandi.txt");
			fo.open(fileChar);
			fo.write(strs.c_str(), strs.size());
			fo.close();
			strs.clear();
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
		}
	//対戦回数設定
	}else if (tradeFlow == 15){
		if (yPush > 0) duelFrequency++;
		else if (yPush < 0) duelFrequency--;
		if (y > 0 && yPushCount < 32) yPushCount++;
		else if (y < 0 && yPushCount > -32) yPushCount--;
		else if (y == 0) yPushCount = 0;
		if (yPushCount == 32){
			duelFrequency++;
			yPushCount -= 4;
			sound[23]->play(false);
		}else if (yPushCount == -32){
			duelFrequency--;
			yPushCount += 4;
			sound[23]->play(false);
		}
		if (duelFrequency < 1) duelFrequency++;
		else if (duelFrequency > 9) duelFrequency--;
		else if (yPush != 0) sound[23]->play(false);
		if (xPush > 0) duelFrequency = 9;
		else if (xPush < 0) duelFrequency = 1;
		if (xPush != 0) sound[23]->play(false);
		if (kickPush > 0){
			tradeFlow = 16;
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
		}else if (punchPush > 0 || startPush > 0){		//各種設定選択
			tradeFlow = 10;
			menuCursorX = 0;
			menuCursorY = 0;
			duelNowFrequency = 1;
			vector<SpeakChara*>::iterator it2 = spchal.begin();
			int i = 0;
			while (it2 != spchal.end())  // 末尾要素まで
			{
				delete spchal[i];
				spchal.erase(it2);
			}
			str1 = "そのほかの　せっていを　おこないますか？";
			str2 = "";
			spchal.push_back(new SpeakChara(stcha[0], str1, str2));
			speakCount[0] = 500 / (speakSpeed + 1);
			sound[23]->play(false);
		}
	//プレイヤー割り振り選択
	}else if (tradeFlow == 16){
		if (xPush > 0) menuCursorX++;
		else if (xPush < 0) menuCursorX--;
		if (menuCursorX < 0) menuCursorX++;
		else if (menuCursorX >= duelPlayer.size()) menuCursorX--;
		else if (xPush != 0) sound[23]->play(false);
		if (yPush > 0) duelPlayer[menuCursorX]++;
		else if (yPush < 0) duelPlayer[menuCursorX]--;
		if (duelPlayer[menuCursorX] < 0) duelPlayer[menuCursorX]++;
		else if (duelPlayer[menuCursorX] > playerNum) duelPlayer[menuCursorX]--;
		else if (yPush != 0) sound[23]->play(false);
		if (duelType == 0){		//バトルモード
			if (kickPush > 0){
				tradeFlow = 9;
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
			}else if (punchPush > 0 || startPush > 0){		//各種設定選択
				tradeFlow = 10;
				menuCursorX = 0;
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				str1 = "そのほかの　せっていを　おこないますか？";
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				speakCount[0] = 500 / (speakSpeed + 1);
				sound[23]->play(false);
			}
		}else if (duelType == 1){		//連続撃破モード
			if (kickPush > 0){
				tradeFlow = 9;
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
			}else if (punchPush > 0 || startPush > 0){		//対戦回数選択
				tradeFlow = 15;
				menuCursorX = 0;
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				str1 = "たいせんかいすうを　えらんでください心";
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				speakCount[0] = 500 / (speakSpeed + 1);
				sound[23]->play(false);
			}
		}else{
			if (punchPush > 0 || startPush > 0 || kickPush > 0){
				vector<SpeakChara*>::iterator it2 = spchal.begin();
				int i = 0;
				while (it2 != spchal.end())  // 末尾要素まで
				{
					delete spchal[i];
					spchal.erase(it2);
				}
				str1 = "わりふりにんずうが　あまっています心";
				str2 = "";
				spchal.push_back(new SpeakChara(stcha[0], str1, str2));
				speakCount[0] = 500 / (speakSpeed + 1);
				sound[23]->play(false);
			}
		}
	}


	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->party == pageNumX + 1) thisChara = chara[i];
	}
	
	

	if (menuScreenX > -640 * pageNumX) menuScreenX -= 16;
	else if (menuScreenX < -640 * pageNumX) menuScreenX += 16;
	
if (0){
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
	if (tradeFlow == 12){
		Rectangle(hdcSurface, 0, 0, 641, 401);
	}else{
		Rectangle(hdcSurface, 0, 80, 641, 401);
	}

	if (tradeFlow != 11 && tradeFlow != 12){
		str = "心　かちぬきはたしあい　心";
		stcha[0]->Draw(hdcSurface, str, 216, 96);
	}
	
	//モード選択
	if (tradeFlow == 0){
		str = "ばとるもーど";
		stcha[0]->Draw(hdcSurface, str, 272, 208);
		str = "れんぞくげきはもーど";
		stcha[0]->Draw(hdcSurface, str, 272, 240);
#ifdef	_DEBUG
#endif
		if (cursorCount >= 16){
			str = "＞";
			stcha[0]->Draw(hdcSurface, str, 256, 208 + menuCursorY * 32);
		}
	//参加キャラ選択
	}else if (tradeFlow == 1){
		str = "めいんきゃら";
		stcha[0]->Draw(hdcSurface, str, 272, 176);
		str = "てしたいっか";
		stcha[0]->Draw(hdcSurface, str, 272, 208);
		str = "いんぽーと";
		stcha[0]->Draw(hdcSurface, str, 272, 240);
		str = "つぎへ";
		stcha[0]->Draw(hdcSurface, str, 272, 272);
		if (cursorCount >= 16){
			str = "＞";
			stcha[0]->Draw(hdcSurface, str, 256, 176 + menuCursorY * 32);
		}
	//メインキャラ選択
	}else if (tradeFlow == 2){
		int duelSize;
		if (duelMainChaNum.size() < 36 + (menuCursorY / 36) * 36) duelSize = duelMainChaNum.size();
		else duelSize = 36 + (menuCursorY / 36) * 36;
		for (int i = (menuCursorY / 36) * 36;i < duelSize;i++){
			if (i < duelMainChaNum.size() - DuelCharaData2.size()){
				str = DuelCharaDataName[duelMainChaNum[i]];
			}else{
				str = DuelCharaDataName2[duelMainChaNum[i]];
			}
			for (int j = str.size() / 2;j < 5;j++){
				str.append("　");
			}
			int h;
			string thisString;
			if (i < duelMainChaNum.size() - DuelCharaData2.size()){
				h = DuelCharaData[duelMainChaNum[i]][1];
			}else{
				h = DuelCharaData2[duelMainChaNum[i]][1];
				h += DuelCharaData2[duelMainChaNum[i]][2];
				h += DuelCharaData2[duelMainChaNum[i]][3];
				h += DuelCharaData2[duelMainChaNum[i]][4];
				h += DuelCharaData2[duelMainChaNum[i]][5];
				h += DuelCharaData2[duelMainChaNum[i]][6];
				h += DuelCharaData2[duelMainChaNum[i]][7];
				h += DuelCharaData2[duelMainChaNum[i]][8];
				h += DuelCharaData2[duelMainChaNum[i]][9];
				h += DuelCharaData2[duelMainChaNum[i]][10];
				h /= 10;
			}
			sprintf(statuschar, "%d0", h % 10);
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
			if (i < 9 + (menuCursorY / 36) * 36){
				if (duelMainChaOn[i]) stcha[0]->Draw(hdcSurface, str, 16, 128 + 32 * (i - (menuCursorY / 36) * 36));
				else stcha[1]->Draw(hdcSurface, str, 16, 128 + 32 * (i - (menuCursorY / 36) * 36));
			}else if (i < 18 + (menuCursorY / 36) * 36){
				if (duelMainChaOn[i]) stcha[0]->Draw(hdcSurface, str, 176, 128 + 32 * (i - 9 - (menuCursorY / 36) * 36));
				else stcha[1]->Draw(hdcSurface, str, 176, 128 + 32 * (i - 9 - (menuCursorY / 36) * 36));
			}else if (i < 27 + (menuCursorY / 36) * 36){
				if (duelMainChaOn[i]) stcha[0]->Draw(hdcSurface, str, 336, 128 + 32 * (i - 18 - (menuCursorY / 36) * 36));
					else stcha[1]->Draw(hdcSurface, str, 336, 128 + 32 * (i - 18 - (menuCursorY / 36) * 36));
			}else{
				if (duelMainChaOn[i]) stcha[0]->Draw(hdcSurface, str, 496, 128 + 32 * (i - 27 - (menuCursorY / 36) * 36));
				else stcha[1]->Draw(hdcSurface, str, 496, 128 + 32 * (i - 27 - (menuCursorY / 36) * 36));
			}
		}
		if (cursorCount >= 16){
			str = "＞";
			if (menuCursorY % 36 < 9){
				stcha[0]->Draw(hdcSurface, str, 0, 128 + (menuCursorY % 36) * 32);
			}else if (menuCursorY % 36 < 18){
				stcha[0]->Draw(hdcSurface, str, 160, 128 + (-9 + (menuCursorY % 36)) * 32);
			}else if (menuCursorY % 36 < 27){
				stcha[0]->Draw(hdcSurface, str, 320, 128 + (-18 + (menuCursorY % 36)) * 32);
			}else{
				stcha[0]->Draw(hdcSurface, str, 480, 128 + (-27 + (menuCursorY % 36)) * 32);
			}
		}
	//手下キャラ選択
	}else if (tradeFlow == 3){
		int duelSize;
		if (duelFamilyNum.size() < 18 + (menuCursorY / 18) * 18) duelSize = duelFamilyNum.size();
		else duelSize = 18 + (menuCursorY / 18) * 18;
		for (int i = (menuCursorY / 18) * 18;i < duelSize;i++){
			str = FamilyDataName[duelFamilyNum[i]];
			for (int j = str.size() / 2;j < 5;j++){
				str.append("　");
			}
			str.append("いっか");
			int h;
			string thisString;
			h = FamilyData[duelFamilyNum[i]][0];
			sprintf(statuschar, "%d0", h % 10);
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
			if (i < 9 + (menuCursorY / 18) * 18){
				if (duelFamilyOn[i]) stcha[0]->Draw(hdcSurface, str, 32, 128 + 32 * (i - (menuCursorY / 18) * 18));
				else stcha[1]->Draw(hdcSurface, str, 32, 128 + 32 * (i - (menuCursorY / 18) * 18));
			}else{
				if (duelFamilyOn[i]) stcha[0]->Draw(hdcSurface, str, 352, 128 + 32 * (i - 9 - (menuCursorY / 18) * 18));
				else stcha[1]->Draw(hdcSurface, str, 352, 128 + 32 * (i - 9 - (menuCursorY / 18) * 18));
			}
		}
		if (cursorCount >= 16){
			str = "＞";
			if (menuCursorY % 18 < 9){
				stcha[0]->Draw(hdcSurface, str, 16, 128 + (menuCursorY % 18) * 32);
			}else{
				stcha[0]->Draw(hdcSurface, str, 336, 128 + (-9 + (menuCursorY % 18)) * 32);
			}
		}
	//インポートセーブデータ選択
	}else if (tradeFlow == 4){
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
		if (cursorCount >= 16){
			str = "＞";
			if (saveCursor < 4){
				stcha[0]->Draw(hdcSurface, str, 16, 144 + 64 * saveCursor);
			}else{
				stcha[0]->Draw(hdcSurface, str, 336, 144 + 64 * (saveCursor - 4));
			}
		}
	//インポートキャラ選択
	}else if (tradeFlow == 5){
		int duelSize;
		if (duelImportChaOn[saveCursor].size() < 18 + (menuCursorY / 18) * 18) duelSize = duelImportChaOn[saveCursor].size();
		else duelSize = 18 + (menuCursorY / 18) * 18;
		for (int i = (menuCursorY / 18) * 18;i < duelSize;i++){
			str = CharaSaveDataName[i];
			for (int j = str.size() / 2;j < 5;j++){
				str.append("　");
			}
			if (CharaSaveData[i][1] == 1){
				str.append("　１Ｐ　");
			}else if (CharaSaveData[i][1] == 2){
				str.append("　２Ｐ　");
			}else if (CharaSaveData[i][1] == 3){
				str.append("　３Ｐ　");
			}else if (CharaSaveData[i][1] == 4){
				str.append("　４Ｐ　");
			}else{
				str.append("　ー　　");
			}
			int h = 0;
			string thisString;
			for (int j = 0;j < 10;j++){
				h += CharaSaveData[i][j + 2];
			}
			sprintf(statuschar, "%d0", h % 10);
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
			if (i < 9 + (menuCursorY / 18) * 18){
				if (duelImportChaOn[saveCursor][i]) stcha[0]->Draw(hdcSurface, str, 32, 128 + 32 * (i - (menuCursorY / 18) * 18));
				else stcha[1]->Draw(hdcSurface, str, 32, 128 + 32 * (i - (menuCursorY / 18) * 18));
			}else{
				if (duelImportChaOn[saveCursor][i]) stcha[0]->Draw(hdcSurface, str, 352, 128 + 32 * (i - 9 - (menuCursorY / 18) * 18));
				else stcha[1]->Draw(hdcSurface, str, 352, 128 + 32 * (i - 9 - (menuCursorY / 18) * 18));
			}
		}
		if (cursorCount >= 16){
			str = "＞";
			if (menuCursorY % 18 < 9){
				stcha[0]->Draw(hdcSurface, str, 16, 128 + (menuCursorY % 18) * 32);
			}else{
				stcha[0]->Draw(hdcSurface, str, 336, 128 + (-9 + (menuCursorY % 18)) * 32);
			}
		}
	//人数選択
	}else if (tradeFlow >= 6 && tradeFlow <= 9 || tradeFlow == 15 || tradeFlow == 16){
		str = "にんずう　　ぷれいやー　　ＣＯＭ";
		stcha[0]->Draw(hdcSurface, str, 192, 144);
		int h;
		string thisString;
		stcha[0]->NumberDraw(hdcSurface, duelNum, 224, 176);
		stcha[0]->NumberDraw(hdcSurface, playerNum, 320, 176);
		stcha[0]->NumberDraw(hdcSurface, duelNum - playerNum, 432, 176);
		str = "ちーむすう　ちーむわりふり";
		stcha[0]->Draw(hdcSurface, str, 192, 208);
		str = "ぷれいやー　わりふり";
		stcha[0]->Draw(hdcSurface, str, 208, 272);
		if (tradeFlow == 8 || tradeFlow == 9 || tradeFlow == 15 || tradeFlow == 16){
			stcha[0]->NumberDraw(hdcSurface, duelTeam.size(), 224, 240);
			for (int i = 0;i < duelTeam.size();i++){
				stcha[0]->NumberDraw(hdcSurface, duelTeam[i], 304 + 32 * i, 240);
			}
			for (int i = 0;i < duelPlayer.size();i++){
				if (duelPlayer[i] == 0) str = "ＣＯ";
				else if (duelPlayer[i] == 1) str = "１Ｐ";
				else if (duelPlayer[i] == 2) str = "２Ｐ";
				else if (duelPlayer[i] == 3) str = "３Ｐ";
				else if (duelPlayer[i] == 4) str = "４Ｐ";
				else if (duelPlayer[i] == 5) str = "５Ｐ";
				else if (duelPlayer[i] == 6) str = "６Ｐ";
				else if (duelPlayer[i] == 7) str = "７Ｐ";
				else if (duelPlayer[i] == 8) str = "８Ｐ";
				stcha[0]->Draw(hdcSurface, str, 160 + 48 * i, 304);
			}
		}
		if (duelType == 1){		//連続撃破モード
			str = "たいせんかいすう";
			stcha[0]->Draw(hdcSurface, str, 192, 336);
			stcha[0]->NumberDraw(hdcSurface, duelFrequency, 320, 368);
		}
		if (cursorCount >= 16){
			str = "＞";
			if (tradeFlow == 6) stcha[0]->Draw(hdcSurface, str, 192, 176);
			else if (tradeFlow == 7) stcha[0]->Draw(hdcSurface, str, 288, 176);
			else if (tradeFlow == 8) stcha[0]->Draw(hdcSurface, str, 192, 240);
			else if (tradeFlow == 15) stcha[0]->Draw(hdcSurface, str, 288, 368);
			str = "∨";
			if (tradeFlow == 9) stcha[0]->Draw(hdcSurface, str, 288 + 32 * menuCursorX, 224);
			if (tradeFlow == 16) stcha[0]->Draw(hdcSurface, str, 160 + 48 * menuCursorX, 288);
		}
	//各種設定選択
	}else if (tradeFlow == 10){
		str = "きゃらせんたくへ";
		stcha[0]->Draw(hdcSurface, str, 272, 208);
		str = "かくしゅ　せってい";
		stcha[0]->Draw(hdcSurface, str, 272, 240);
		str = "はんで";
		stcha[0]->Draw(hdcSurface, str, 272, 272);
		if (cursorCount >= 16){
			str = "＞";
			stcha[0]->Draw(hdcSurface, str, 256, 208 + menuCursorY * 32);
		}
	//各種設定
	}else if (tradeFlow == 11){
		str = "心　なんいど　心";
		stcha[0]->Draw(hdcSurface, str, 256 + menuScreenX, 96);
		str = "ちょやさ　　やさしい　　やややさ　　ふつう　　　ややむず　　むずい　　　ちょむず";
		stcha[1]->Draw(hdcSurface, str, 0 + menuScreenX, 128);
		if (duelDifficulty == 0){
			str = "ちょやさ";
			stcha[0]->Draw(hdcSurface, str, 0 + menuScreenX, 128);
		}else if (duelDifficulty == 1){
			str = "やさしい";
			stcha[0]->Draw(hdcSurface, str, 96 + menuScreenX, 128);
		}else if (duelDifficulty == 2){
			str = "やややさ";
			stcha[0]->Draw(hdcSurface, str, 192 + menuScreenX, 128);
		}else if (duelDifficulty == 3){
			str = "ふつう";
			stcha[0]->Draw(hdcSurface, str, 288 + menuScreenX, 128);
		}else if (duelDifficulty == 4){
			str = "ややむず";
			stcha[0]->Draw(hdcSurface, str, 384 + menuScreenX, 128);
		}else if (duelDifficulty == 5){
			str = "むずい";
			stcha[0]->Draw(hdcSurface, str, 480 + menuScreenX, 128);
		}else if (duelDifficulty == 6){
			str = "ちょむず";
			stcha[0]->Draw(hdcSurface, str, 576 + menuScreenX, 128);
		}
		str = "心　めっせーじ　すぴーど　心";
		stcha[0]->Draw(hdcSurface, str, 208 + menuScreenX, 176);
		str = "ちょおそ　　おそい　　　ふつう　　　はやい　　　ちょはや";
		stcha[1]->Draw(hdcSurface, str, 96 + menuScreenX, 208);
		if (duelSpeakSpeed == 0){
			str = "ちょおそ";
			stcha[0]->Draw(hdcSurface, str, 96 + menuScreenX, 208);
		}else if (duelSpeakSpeed == 1){
			str = "おそい";
			stcha[0]->Draw(hdcSurface, str, 192 + menuScreenX, 208);
		}else if (duelSpeakSpeed == 2){
			str = "ふつう";
			stcha[0]->Draw(hdcSurface, str, 288 + menuScreenX, 208);
		}else if (duelSpeakSpeed == 3){
			str = "はやい";
			stcha[0]->Draw(hdcSurface, str, 384 + menuScreenX, 208);
		}else if (duelSpeakSpeed == 4){
			str = "ちょはや";
			stcha[0]->Draw(hdcSurface, str, 480 + menuScreenX, 208);
		}
		str = "心　すいりゅう　心";
		stcha[0]->Draw(hdcSurface, str, 240 + menuScreenX, 256);
		str = "なし　　　　おそい　　　ふつう　　　はやい　　　ちょはや";
		stcha[1]->Draw(hdcSurface, str, 96 + menuScreenX, 288);
		if (duelAccelType == 0){
			str = "なし";
			stcha[0]->Draw(hdcSurface, str, 96 + menuScreenX, 288);
		}else if (duelAccelType == 1){
			str = "おそい";
			stcha[0]->Draw(hdcSurface, str, 192 + menuScreenX, 288);
		}else if (duelAccelType == 2){
			str = "ふつう";
			stcha[0]->Draw(hdcSurface, str, 288 + menuScreenX, 288);
		}else if (duelAccelType == 3){
			str = "はやい";
			stcha[0]->Draw(hdcSurface, str, 384 + menuScreenX, 288);
		}else if (duelAccelType == 4){
			str = "ちょはや";
			stcha[0]->Draw(hdcSurface, str, 480 + menuScreenX, 288);
		}
		str = "心　すいりゅうの　えいきょう　心";
		stcha[0]->Draw(hdcSurface, str, 192 + menuScreenX, 336);
		str = "なし　　　　ややあり　　あり";
		stcha[1]->Draw(hdcSurface, str, 192 + menuScreenX, 368);
		if (duelInfluence == 0){
			str = "なし";
			stcha[0]->Draw(hdcSurface, str, 192 + menuScreenX, 368);
		}else if (duelInfluence == 1){
			str = "ややあり";
			stcha[0]->Draw(hdcSurface, str, 288 + menuScreenX, 368);
		}else if (duelInfluence == 2){
			str = "あり";
			stcha[0]->Draw(hdcSurface, str, 384 + menuScreenX, 368);
		}
		str = "心　ぶきの　じょうげん　心";
		stcha[0]->Draw(hdcSurface, str, 848 + menuScreenX, 96);
		str = "０　　１　　２　　３　　４　　５　　６　　７　　８";
		stcha[1]->Draw(hdcSurface, str, 752 + menuScreenX, 128);
		sprintf(statuschar, "%d0", duelWeaponMaxNum);
		str = statuschar;
		stcha[0]->Draw(hdcSurface, str, 752 + 48 * duelWeaponMaxNum + menuScreenX, 128);
		str = "心　てしたきゃらの　さんかすう　心";
		stcha[0]->Draw(hdcSurface, str, 816 + menuScreenX, 176);
		str = "１０　　　　　　　　　　２０";
		stcha[1]->Draw(hdcSurface, str, 832 + menuScreenX, 208);
		if (!duelSecondFollower){
			str = "１０";
			stcha[0]->Draw(hdcSurface, str, 832 + menuScreenX, 208);
		}else{
			str = "２０";
			stcha[0]->Draw(hdcSurface, str, 1024 + menuScreenX, 208);
		}
		str = "心　みかたどうしの　あたりはんてい　心";
		stcha[0]->Draw(hdcSurface, str, 800 + menuScreenX, 256);
		str = "ない　　　　　　　　　　ある";
		stcha[1]->Draw(hdcSurface, str, 832 + menuScreenX, 288);
		if (!duelPartyHit){
			str = "ない";
			stcha[0]->Draw(hdcSurface, str, 832 + menuScreenX, 288);
		}else{
			str = "ある";
			stcha[0]->Draw(hdcSurface, str, 1024 + menuScreenX, 288);
		}
		str = "心　どうきゃらたいせん　心";
		stcha[0]->Draw(hdcSurface, str, 848 + menuScreenX, 336);
		str = "ない　　　　　　　　　　ある";
		stcha[1]->Draw(hdcSurface, str, 832 + menuScreenX, 368);
		if (!duelSameChara){
			str = "ない";
			stcha[0]->Draw(hdcSurface, str, 832 + menuScreenX, 368);
		}else{
			str = "ある";
			stcha[0]->Draw(hdcSurface, str, 1024 + menuScreenX, 368);
		}
		str = "心　こうげきりょくの　ぜんたいばらんす　心";
		stcha[0]->Draw(hdcSurface, str, 1440 + menuScreenX, 96);
		str = "うんと↓　　すこし↓　　そのまま　　すこし↑　　うんと↑";
		stcha[1]->Draw(hdcSurface, str, 1376 + menuScreenX, 128);
		if (duelAttackBalance == 0){
			str = "うんと↓";
			stcha[0]->Draw(hdcSurface, str, 1376 + menuScreenX, 128);
		}else if (duelAttackBalance == 1){
			str = "すこし↓";
			stcha[0]->Draw(hdcSurface, str, 1472 + menuScreenX, 128);
		}else if (duelAttackBalance == 2){
			str = "そのまま";
			stcha[0]->Draw(hdcSurface, str, 1568 + menuScreenX, 128);
		}else if (duelAttackBalance == 3){
			str = "すこし↑";
			stcha[0]->Draw(hdcSurface, str, 1664 + menuScreenX, 128);
		}else if (duelAttackBalance == 4){
			str = "うんと↑";
			stcha[0]->Draw(hdcSurface, str, 1760 + menuScreenX, 128);
		}
		str = "心　しゅびりょくの　ぜんたいばらんす　心";
		stcha[0]->Draw(hdcSurface, str, 1440 + menuScreenX, 176);
		str = "うんと↓　　すこし↓　　そのまま　　すこし↑　　うんと↑";
		stcha[1]->Draw(hdcSurface, str, 1376 + menuScreenX, 208);
		if (duelGuardBalance == 0){
			str = "うんと↓";
			stcha[0]->Draw(hdcSurface, str, 1376 + menuScreenX, 208);
		}else if (duelGuardBalance == 1){
			str = "すこし↓";
			stcha[0]->Draw(hdcSurface, str, 1472 + menuScreenX, 208);
		}else if (duelGuardBalance == 2){
			str = "そのまま";
			stcha[0]->Draw(hdcSurface, str, 1568 + menuScreenX, 208);
		}else if (duelGuardBalance == 3){
			str = "すこし↑";
			stcha[0]->Draw(hdcSurface, str, 1664 + menuScreenX, 208);
		}else if (duelGuardBalance == 4){
			str = "うんと↑";
			stcha[0]->Draw(hdcSurface, str, 1760 + menuScreenX, 208);
		}
		str = "心　かたさの　ぜんたいばらんす　心";
		stcha[0]->Draw(hdcSurface, str, 1456 + menuScreenX, 256);
		str = "うんと↓　　すこし↓　　そのまま　　すこし↑　　うんと↑";
		stcha[1]->Draw(hdcSurface, str, 1376 + menuScreenX, 288);
		if (duelHardnessBalance == 0){
			str = "うんと↓";
			stcha[0]->Draw(hdcSurface, str, 1376 + menuScreenX, 288);
		}else if (duelHardnessBalance == 1){
			str = "すこし↓";
			stcha[0]->Draw(hdcSurface, str, 1472 + menuScreenX, 288);
		}else if (duelHardnessBalance == 2){
			str = "そのまま";
			stcha[0]->Draw(hdcSurface, str, 1568 + menuScreenX, 288);
		}else if (duelHardnessBalance == 3){
			str = "すこし↑";
			stcha[0]->Draw(hdcSurface, str, 1664 + menuScreenX, 288);
		}else if (duelHardnessBalance == 4){
			str = "うんと↑";
			stcha[0]->Draw(hdcSurface, str, 1760 + menuScreenX, 288);
		}
		str = "心　あなおちの　まけはんてい　心";
		stcha[0]->Draw(hdcSurface, str, 1456 + menuScreenX, 336);
		str = "なし　　　　　　　　　　あり";
		stcha[1]->Draw(hdcSurface, str, 1472 + menuScreenX, 368);
		if (!fallLose){
			str = "なし";
			stcha[0]->Draw(hdcSurface, str, 1472 + menuScreenX, 368);
		}else{
			str = "あり";
			stcha[0]->Draw(hdcSurface, str, 1664 + menuScreenX, 368);
		}
		if (cursorCount < 16){
			str = "＞";
			//難易度
			if (menuCursorY == 0){
				stcha[0]->Draw(hdcSurface, str, -16 + 96 * duelDifficulty + menuScreenX, 128);
			//メッセージスピード
			}else if (menuCursorY == 1){
				stcha[0]->Draw(hdcSurface, str, 80 + 96 * duelSpeakSpeed + menuScreenX, 208);
			//水流
			}else if (menuCursorY == 2){
				stcha[0]->Draw(hdcSurface, str, 80 + 96 * duelAccelType + menuScreenX, 288);
			//水流の影響
			}else if (menuCursorY == 3){
				stcha[0]->Draw(hdcSurface, str, 176 + 96 * duelInfluence + menuScreenX, 368);
			//武器の上限
			}else if (menuCursorY == 4){
				stcha[0]->Draw(hdcSurface, str, 736 + 48 * duelWeaponMaxNum + menuScreenX, 128);
			//第二雑魚の出現
			}else if (menuCursorY == 5){
				if (!duelSecondFollower) stcha[0]->Draw(hdcSurface, str, 816 + menuScreenX, 208);
				else stcha[0]->Draw(hdcSurface, str, 1008 + menuScreenX, 208);
			//味方同士の当たり判定
			}else if (menuCursorY == 6){
				if (!duelPartyHit) stcha[0]->Draw(hdcSurface, str, 816 + menuScreenX, 288);
				else stcha[0]->Draw(hdcSurface, str, 1008 + menuScreenX, 288);
			//同キャラ対戦
			}else if (menuCursorY == 7){
				if (!duelSameChara) stcha[0]->Draw(hdcSurface, str, 816 + menuScreenX, 368);
				else stcha[0]->Draw(hdcSurface, str, 1008 + menuScreenX, 368);
			//攻撃力の全体バランス
			}else if (menuCursorY == 8){
				stcha[0]->Draw(hdcSurface, str, 1360 + 96 * duelAttackBalance + menuScreenX, 128);
			//守備力の全体バランス
			}else if (menuCursorY == 9){
				stcha[0]->Draw(hdcSurface, str, 1360 + 96 * duelGuardBalance + menuScreenX, 208);
			//堅さの全体バランス
			}else if (menuCursorY == 10){
				stcha[0]->Draw(hdcSurface, str, 1360 + 96 * duelHardnessBalance + menuScreenX, 288);
			//穴落ちの負け判定
			}else if (menuCursorY == 11){
				if (!fallLose) stcha[0]->Draw(hdcSurface, str, 1456 + menuScreenX, 368);
				else stcha[0]->Draw(hdcSurface, str, 1648 + menuScreenX, 368);
			}
		}
	//キャラ選択
	}else if (tradeFlow == 12){
		int duelTotalImportChaNum = 0;
		int duelTotalMainChaNum = 0;
		int duelTotalFamilyNum = 0;
/*		for (int i = 0;i < 8;i++){
			BitBlt(hdcSurface, 132, 0 + i * 32 * 2, 17 * 2, 24 * 2, hdcBodyMask, 0 * 2, 0 * 2, SRCPAINT);
			BitBlt(hdcSurface, 132, 0 + i * 32 * 2, 17 * 2, 24 * 2, hdcDuelChara, 0 * 2, i * 24 * 2, SRCAND);
		}
*/		for (int i = 0;i < duelCharaImportData.size();i++){
			duelTotalImportChaNum += duelCharaImportData[i].size();
		}
		for (int i = 0;i < duelMainChaOn.size();i++){
			if (duelMainChaOn[i]) duelTotalMainChaNum++;
		}
		for (int i = 0;i < duelFamilyOn.size();i++){
			if (duelFamilyOn[i]) duelTotalFamilyNum++;
		}
		if (pageNumY == 0){
			str = "心　すてーたす　心";
			stcha[0]->Draw(hdcSurface, str, 240, 32);
			str = "ぱんち";
			stcha[0]->Draw(hdcSurface, str, 240, 96);
			str = "きっく";
			stcha[0]->Draw(hdcSurface, str, 240, 128);
			str = "ぶき";
			stcha[0]->Draw(hdcSurface, str, 240, 160);
			str = "ぶきなげ";
			stcha[0]->Draw(hdcSurface, str, 240, 192);
			str = "すばやさ";
			stcha[0]->Draw(hdcSurface, str, 240, 224);
			str = "ばね";
			stcha[0]->Draw(hdcSurface, str, 240, 256);
			str = "ぼうぎょ";
			stcha[0]->Draw(hdcSurface, str, 240, 288);
			str = "うたれづよさ";
			stcha[0]->Draw(hdcSurface, str, 240, 320);
			str = "きりょく";
			stcha[0]->Draw(hdcSurface, str, 240, 352);
			str = "たいりょく";
			stcha[0]->Draw(hdcSurface, str, 240, 384);
		}else if (pageNumY == 1){
			str = "心　ひっさつわざ　心";
			stcha[0]->Draw(hdcSurface, str, 240, 32);
		}else if (pageNumY == 2){
			str = "心　そうび　心";
			stcha[0]->Draw(hdcSurface, str, 256, 32);
		}else if (pageNumY == 3){
			str = "心　りゅうは　心";
			stcha[0]->Draw(hdcSurface, str, 256, 32);
			str = "りゅう";
			stcha[0]->Draw(hdcSurface, str, 336, 64);
			str = "心　せいかく　心";
			stcha[0]->Draw(hdcSurface, str, 256, 96);
			str = "心　しんらいど　心";
			stcha[0]->Draw(hdcSurface, str, 256, 160);
		}
		for (int i = 0;i < duelSelectChaNum.size();i++){
			int teamNum;
			int teamSize = i;
			for (int j = 0;j < duelTeam.size();j++){
				teamSize -= duelTeam[j];
				if (teamSize < 0){
					teamNum = j;
					break;
				}
			}
			if (i == tradeTurn && cursorCount >= 16){
				str = "＞";
				if (i < 4){
					stcha[0]->Draw(hdcSurface, str, 16, 48 + i * 48 * 2);
				}else{
					stcha[0]->Draw(hdcSurface, str, 416, -336 + i * 48 * 2);
				}
			}
			if (duelPlayer[i] > 0){
				if (duelPlayer[i] == 1) str = "１Ｐ　　";
				else if (duelPlayer[i] == 2) str = "２Ｐ　　";
				else if (duelPlayer[i] == 3) str = "３Ｐ　　";
				else if (duelPlayer[i] == 4) str = "４Ｐ　　";
				else if (duelPlayer[i] == 5) str = "５Ｐ　　";
				else if (duelPlayer[i] == 6) str = "６Ｐ　　";
				else if (duelPlayer[i] == 7) str = "７Ｐ　　";
				else if (duelPlayer[i] == 8) str = "８Ｐ　　";
			}else{
				str = "ＣＯＭ　";
			}
			int chaX, chaY;
			int posX, posY;
			int width, height;
			if (i <= tradeTurn){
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
			}else{
				posX = 0 * 2; posY = 0 * 2;
				width = 17 * 2; height = 24 * 2;
				if (i < 4){
					chaX = 32; chaY = 48 + i * 48 * 2;
				}else{
					chaX = 432; chaY = -336 + i * 48 * 2;
				}
			}
			//体描画
			BitBlt(hdcSurface, chaX, chaY, width, height, hdcBodyMask, posX, posY, SRCPAINT);
			int chaNum;
			int clothesNum;
			int skinNum;
			int lineNum;
			int eyeNum;
			//インポートキャラ
			if (duelSelectChaNum[i] < duelTotalImportChaNum){
				int importSaveNum = 0;
				int importChaNum = 0;
				for (int j = -1;j < duelSelectChaNum[i];j++){
					if (importChaNum >= duelCharaImportData[importSaveNum].size()){
						importSaveNum++;
						importChaNum = 0;
					}
					while (duelCharaImportData[importSaveNum].empty()){
						importSaveNum++;
					}
					importChaNum++;
				}
				importChaNum--;
				chaNum = duelCharaImportData[importSaveNum][importChaNum][0];
				clothesNum = CharaData[chaNum][7];
				skinNum = CharaData[chaNum][8];
				lineNum = CharaData[chaNum][9];
				eyeNum = CharaData[chaNum][10];
			//メインキャラ
			}else if (duelSelectChaNum[i] < duelTotalImportChaNum + duelTotalMainChaNum){
				int duelMainNum = -1;
				for (int j = 0;j < duelMainChaOn.size();j++){
					if (duelMainChaOn[j]){
						duelMainNum++;
						if (duelSelectChaNum[i] - duelTotalImportChaNum == duelMainNum){
							duelMainNum = j;
							break;
						}
					}
				}
				if (duelMainNum < duelMainChaNum.size() - DuelCharaData2.size()){
					chaNum = duelMainChaNum[duelMainNum];
					clothesNum = DuelCharaData[chaNum][7];
					skinNum = DuelCharaData[chaNum][8];
					lineNum = DuelCharaData[chaNum][9];
					eyeNum = DuelCharaData[chaNum][10];
				}else{
					chaNum = duelMainChaNum[duelMainNum];
					clothesNum = DuelCharaData2[chaNum][12];
					skinNum = DuelCharaData2[chaNum][13];
					lineNum = DuelCharaData2[chaNum][14];
					eyeNum = DuelCharaData2[chaNum][15];
				}
			//手下キャラ
			}else{
				int duelFamNum = -1;
				for (int j = 0;j < duelFamilyOn.size();j++){
					if (duelFamilyOn[j]){
						duelFamNum++;
						if ((duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) / (10 + 10 * duelSecondFollower) == duelFamNum){
							duelFamNum = j;
							break;
						}
					}
				}
				clothesNum = FamilyData[duelFamilyNum[duelFamNum]][4];
				skinNum = FamilyData[duelFamilyNum[duelFamNum]][5];
				lineNum = FamilyData[duelFamilyNum[duelFamNum]][6];
				eyeNum = FamilyData[duelFamilyNum[duelFamNum]][7];
			}
			GetDIBColorTable(hdcBody, 0, 256, rgb);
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
#ifdef	_DEBUG
#else
#endif	// _DEBUG
			if (teamNum + 1 == 1){
				rgb[teamPalette].rgbRed = 255;
				rgb[teamPalette].rgbGreen = 255;
				rgb[teamPalette].rgbBlue = 255;
			}else if (teamNum + 1 == 2){
				rgb[teamPalette].rgbRed = 35;
				rgb[teamPalette].rgbGreen = 59;
				rgb[teamPalette].rgbBlue = 239;
			}else if (teamNum + 1 == 3){
				rgb[teamPalette].rgbRed = 219;
				rgb[teamPalette].rgbGreen = 43;
				rgb[teamPalette].rgbBlue = 0;
			}else if (teamNum + 1 == 4){
				rgb[teamPalette].rgbRed = 0;
				rgb[teamPalette].rgbGreen = 147;
				rgb[teamPalette].rgbBlue = 59;
			}else if (teamNum + 1 == 5){
				rgb[teamPalette].rgbRed = 102;
				rgb[teamPalette].rgbGreen = 102;
				rgb[teamPalette].rgbBlue = 102;
			}else if (teamNum + 1 == 6){
				rgb[teamPalette].rgbRed = 0;
				rgb[teamPalette].rgbGreen = 131;
				rgb[teamPalette].rgbBlue = 139;
			}else if (teamNum + 1 == 7){
				rgb[teamPalette].rgbRed = 143;
				rgb[teamPalette].rgbGreen = 0;
				rgb[teamPalette].rgbBlue = 119;
			}else if (teamNum + 1 == 8){
				rgb[teamPalette].rgbRed = 139;
				rgb[teamPalette].rgbGreen = 115;
				rgb[teamPalette].rgbBlue = 0;
			}
//			if (teamNum + 1 == 1){
//				rgb[teamPalette].rgbRed = 255;
//				rgb[teamPalette].rgbGreen = 255;
//				rgb[teamPalette].rgbBlue = 255;
//			}else if (teamNum + 1 == 2){
//				rgb[teamPalette].rgbRed = 35;
//				rgb[teamPalette].rgbGreen = 59;
//				rgb[teamPalette].rgbBlue = 239;
//			}else if (teamNum + 1 == 3){
//				rgb[teamPalette].rgbRed = 219;
//				rgb[teamPalette].rgbGreen = 43;
//				rgb[teamPalette].rgbBlue = 0;
//			}else if (teamNum + 1 == 4){
//				rgb[teamPalette].rgbRed = 0;
//				rgb[teamPalette].rgbGreen = 147;
//				rgb[teamPalette].rgbBlue = 59;
//			}else if (teamNum + 1 == 5){
//				rgb[teamPalette].rgbRed = 0;
//				rgb[teamPalette].rgbGreen = 235;
//				rgb[teamPalette].rgbBlue = 219;
//			}else if (teamNum + 1 == 6){
//				rgb[teamPalette].rgbRed = 255;
//				rgb[teamPalette].rgbGreen = 119;
//				rgb[teamPalette].rgbBlue = 183;
//			}else if (teamNum + 1 == 7){
//				rgb[teamPalette].rgbRed = 255;
//				rgb[teamPalette].rgbGreen = 231;
//				rgb[teamPalette].rgbBlue = 163;
//			}else if (teamNum + 1 == 8){
//				rgb[teamPalette].rgbRed = 188;
//				rgb[teamPalette].rgbGreen = 188;
//				rgb[teamPalette].rgbBlue = 188;
//			}
			SetDIBColorTable(hdcBody, 0, 256, rgb);
			GetDIBColorTable(fcBoss->hdcColoredFace, 0, 256, rgb);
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
			SetDIBColorTable(fcBoss->hdcColoredFace, 0, 256, rgb);
			GetDIBColorTable(fcFollower->hdcColoredFace, 0, 256, rgb);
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
			SetDIBColorTable(fcFollower->hdcColoredFace, 0, 256, rgb);
			BitBlt(hdcSurface, chaX, chaY, width, height, hdcBody, posX, posY, SRCAND);
/*			if (duelSelectChaNum[i] < duelTotalImportChaNum + duelTotalMainChaNum){
				BitBlt(hdcSurface, chaX, chaY, width, height, hdcBody, posX, duelSelectChaNum[i] * 24 * 2 + posY, SRCAND);
			}else{
				BitBlt(hdcSurface, chaX, chaY, width, height, hdcBody, posX, (duelTotalImportChaNum + duelTotalMainChaNum + (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) / (10 + 10 * duelSecondFollower)) * 24 * 2 + posY, SRCAND);
			}
*/			int facechaX, facechaY;
			int faceposX, faceposY;
			int facewidth, faceheight;
			if (i <= tradeTurn){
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
			//インポートキャラ描画
			if (duelSelectChaNum[i] < duelTotalImportChaNum){
				int importSaveNum = 0;
				int importChaNum = 0;
				for (int j = -1;j < duelSelectChaNum[i];j++){
					if (importChaNum >= duelCharaImportData[importSaveNum].size()){
						importSaveNum++;
						importChaNum = 0;
					}
					while (duelCharaImportData[importSaveNum].empty()){
						importSaveNum++;
					}
					importChaNum++;
				}
				importChaNum--;
				str.append(duelCharaImportDataName[importSaveNum][importChaNum]);
				BitBlt(hdcSurface, facechaX, facechaY, facewidth, faceheight, hdcFaceMask, faceposX, CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][0] * 8 * 2 + faceposY, SRCPAINT);
				BitBlt(hdcSurface, facechaX, facechaY, facewidth, faceheight, fcBoss->hdcColoredFace, faceposX, CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][0] * 8 * 2 + faceposY, SRCAND);
				if (i < 4){
					stcha[0]->Draw(hdcSurface, str, 80, 48 + i * 48 * 2);
				}else{
					stcha[0]->Draw(hdcSurface, str, 480, -336 + i * 48 * 2);
				}
				str = "つよさ";
				for (int j = 0;j < 10;j++){
					totalStatus += duelCharaImportData[importSaveNum][importChaNum][j + 2];
				}
				int itemStatus = 0;
				bool efficacyDoubleOn = false;
				if (duelCharaImportData[importSaveNum][importChaNum][1] > 0){
					for (int j = 0;j < duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1].size();j++){
						bool equipOn = false;
						for (int k = 0;k < duelPlayerEquipmentImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1].size();k++){
							if (duelPlayerEquipmentImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][k] == j) equipOn = true;
						}
						if (equipOn){
							if (il->itemEfficacy[duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][j]] >= 0 && il->itemEfficacy[duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][j]] < 10){
								if (il->itemPrice[duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][j]] == 150) itemStatus += 10;
								else itemStatus += 30;
							}else if (il->itemEfficacy[duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][j]] >= 10 && il->itemEfficacy[duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][j]] < 100){
								itemStatus += 20;
							}else if (il->itemEfficacy[duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][j]] == 101){
								efficacyDoubleOn = true;
							}
						}
					}
				}
				if (efficacyDoubleOn) itemStatus *= 2;
				totalStatus += itemStatus;
				int h;
				string thisString;
				h = totalStatus;
				sprintf(statuschar, "%d0", h % 10);
				strr = statuschar;
				thisString = statuschar;
				h = h / 10;
				for (int k = 0;k < 5;k++){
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
					stcha[0]->Draw(hdcSurface, str, 80, 80 + i * 48 * 2);
				}else{
					stcha[0]->Draw(hdcSurface, str, 480, -304 + i * 48 * 2);
				}
				if (i == tradeTurn){
					//ステータス表示
					if (pageNumY == 0){
						str = "いんぽーと";
						int h;
						h = importSaveNum;
						sprintf(statuschar, "%d0", h);
						strr = statuschar;
						str.append(strr);
						stcha[0]->Draw(hdcSurface, str, 240, 64);
						tempEquipStatus->pStatus = 0;
						tempEquipStatus->kStatus = 0;
						tempEquipStatus->wStatus = 0;
						tempEquipStatus->tStatus = 0;
						tempEquipStatus->aStatus = 0;
						tempEquipStatus->jStatus = 0;
						tempEquipStatus->gStatus = 0;
						tempEquipStatus->hStatus = 0;
						tempEquipStatus->eMStatus = 0;
						tempEquipStatus->sMStatus = 0;
						tempEquipStatus->efficacyDoubleOn = false;
						if (duelCharaImportData[importSaveNum][importChaNum][1] > 0){
							//装備アイテム反映
							specialEfficacyEmpty.clear();		//特殊効果一覧
							for (int j = 0;j < duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1].size();j++){
								bool equipOn = false;
								for (int k = 0;k < duelPlayerEquipmentImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1].size();k++){
									if (duelPlayerEquipmentImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][k] == j) equipOn = true;
								}
								if (equipOn){
									if (duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][j] == 151){
										il->Efficacy(enemyStatusOn, duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][j], tempEquipStatus, specialEfficacyEmpty);
									}
								}
							}
							for (int j = 0;j < duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1].size();j++){
								bool equipOn = false;
								for (int k = 0;k < duelPlayerEquipmentImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1].size();k++){
									if (duelPlayerEquipmentImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][k] == j) equipOn = true;
								}
								if (equipOn){
									il->Efficacy(enemyStatusOn, duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][j], tempEquipStatus, specialEfficacyEmpty);
								}
							}
							il->efficacyNarration.clear();
						}
						for (int j = 0;j < 10;j++){
							str = "";
							int h;
							string thisString;
							h = duelCharaImportData[importSaveNum][importChaNum][j + 2];
							if (j == 8 || j == 9) h *= 2;
							if (j == 0) h += tempEquipStatus->pStatus;
							else if (j == 1) h += tempEquipStatus->kStatus;
							else if (j == 2) h += tempEquipStatus->wStatus;
							else if (j == 3) h += tempEquipStatus->tStatus;
							else if (j == 4) h += tempEquipStatus->aStatus;
							else if (j == 5) h += tempEquipStatus->jStatus;
							else if (j == 6) h += tempEquipStatus->gStatus;
							else if (j == 7) h += tempEquipStatus->hStatus;
							else if (j == 8) h += tempEquipStatus->eMStatus;
							else if (j == 9) h += tempEquipStatus->sMStatus;
							sprintf(statuschar, "%d0", h % 10);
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
							stcha[0]->Draw(hdcSurface, str, 320, 96 + 32 * j);
						}
					//必殺技表示
					}else if (pageNumY == 1){
						if (duelSpecialImportData[importSaveNum][importChaNum].size() < 11){
							for (int j = 0;j < duelSpecialImportData[importSaveNum][importChaNum].size();j++){
								str = etc->SpecialName(duelSpecialImportData[importSaveNum][importChaNum][j]);
								stcha[0]->Draw(hdcSurface, str, 256, 64 + 32 * j);
							}
						}else{
							for (int j = 0;j < 11;j++){
								str = etc->SpecialName(duelSpecialImportData[importSaveNum][importChaNum][j]);
								stcha[0]->Draw(hdcSurface, str, 256, 64 + 32 * j);
							}
						}
					//装備表示
					}else if (pageNumY == 2){
						if (duelCharaImportData[importSaveNum][importChaNum][1] > 0){
							if (duelPlayerEquipmentImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1].size() < 11){
								for (int k = 0;k < duelPlayerEquipmentImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1].size();k++){
									str = il->itemName[duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][duelPlayerEquipmentImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][k]]];
									stcha[0]->Draw(hdcSurface, str, 256, 64 + 32 * k);
								}
							}else{
								for (int k = 0;k < 11;k++){
									str = il->itemName[duelPlayerItemImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][duelPlayerEquipmentImportData[importSaveNum][duelCharaImportData[importSaveNum][importChaNum][1] - 1][k]]];
									stcha[0]->Draw(hdcSurface, str, 256, 64 + 32 * k);
								}
							}
						}
					//流派表示
					}else if (pageNumY == 3){
						//流派
						str = COMDataName[CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][4]];
						stcha[0]->Draw(hdcSurface, str, 256, 64);
						//性格
						if (COMData[CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][4]][PERSONALITY] == 0){
							str = "じぶんかって";
						}else if (COMData[CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][4]][PERSONALITY] == 1){
							str = "わがまま";
						}else if (COMData[CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][4]][PERSONALITY] == 2){
							str = "きぶんや";
						}else if (COMData[CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][4]][PERSONALITY] == 3){
							str = "やるときはやる";
						}else if (COMData[CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][4]][PERSONALITY] == 4){
							str = "がらすのはーと";
						}else if (COMData[CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][4]][PERSONALITY] == 5){
							str = "よくわからない";
						}else if (COMData[CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][4]][PERSONALITY] == 6){
							str = "おこるときけん";
						}else if (COMData[CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][4]][PERSONALITY] == 7){
							str = "きょうりょくてき";
						}
						stcha[0]->Draw(hdcSurface, str, 256, 128);
						//信頼度
						if (COMData[CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][4]][RELATIONSHIP] == 0){
							str = "にんげんふしん";
						}else if (COMData[CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][4]][RELATIONSHIP] == 1){
							str = "つかずはなれず";
						}else if (COMData[CharaData[duelCharaImportData[importSaveNum][importChaNum][0]][4]][RELATIONSHIP] == 2){
							str = "べったり";
						}
						stcha[0]->Draw(hdcSurface, str, 256, 196);
					}
				}
			//メインキャラ描画
			}else if (duelSelectChaNum[i] < duelTotalImportChaNum + duelTotalMainChaNum){
				int duelMainNum = -1;
				for (int j = 0;j < duelMainChaOn.size();j++){
					if (duelMainChaOn[j]){
						duelMainNum++;
						if (duelSelectChaNum[i] - duelTotalImportChaNum == duelMainNum){
							duelMainNum = j;
							break;
						}
					}
				}
				if (duelMainNum < duelMainChaNum.size() - DuelCharaData2.size()){
					str.append(DuelCharaDataName[duelMainChaNum[duelMainNum]]);
					BitBlt(hdcSurface, facechaX, facechaY, facewidth, faceheight, hdcFaceMask, faceposX, DuelCharaData[duelMainChaNum[duelMainNum]][0] * 8 * 2 + faceposY, SRCPAINT);
					BitBlt(hdcSurface, facechaX, facechaY, facewidth, faceheight, fcBoss->hdcColoredFace, faceposX, DuelCharaData[duelMainChaNum[duelMainNum]][0] * 8 * 2 + faceposY, SRCAND);
					if (i < 4){
						stcha[0]->Draw(hdcSurface, str, 80, 48 + i * 48 * 2);
					}else{
						stcha[0]->Draw(hdcSurface, str, 480, -336 + i * 48 * 2);
					}
					str = "つよさ";
					totalStatus += cas->StatusVal(DuelCharaData[duelMainChaNum[duelMainNum]][1], DuelCharaData[duelMainChaNum[duelMainNum]][2], DuelCharaData[duelMainChaNum[duelMainNum]][3], 0);			//キャラのパンチ力
					totalStatus += cas->StatusVal(DuelCharaData[duelMainChaNum[duelMainNum]][1], DuelCharaData[duelMainChaNum[duelMainNum]][2], DuelCharaData[duelMainChaNum[duelMainNum]][3], 1);			//キャラのキック力
					totalStatus += cas->StatusVal(DuelCharaData[duelMainChaNum[duelMainNum]][1], DuelCharaData[duelMainChaNum[duelMainNum]][2], DuelCharaData[duelMainChaNum[duelMainNum]][3], 2);			//キャラの武器力
					totalStatus += cas->StatusVal(DuelCharaData[duelMainChaNum[duelMainNum]][1], DuelCharaData[duelMainChaNum[duelMainNum]][2], DuelCharaData[duelMainChaNum[duelMainNum]][3], 3);			//キャラの投げ
					totalStatus += cas->StatusVal(DuelCharaData[duelMainChaNum[duelMainNum]][1], DuelCharaData[duelMainChaNum[duelMainNum]][2], DuelCharaData[duelMainChaNum[duelMainNum]][3], 4);			//キャラの素早さ
					totalStatus += cas->StatusVal(DuelCharaData[duelMainChaNum[duelMainNum]][1], DuelCharaData[duelMainChaNum[duelMainNum]][2], DuelCharaData[duelMainChaNum[duelMainNum]][3], 5);			//キャラのばね
					totalStatus += cas->StatusVal(DuelCharaData[duelMainChaNum[duelMainNum]][1], DuelCharaData[duelMainChaNum[duelMainNum]][2], DuelCharaData[duelMainChaNum[duelMainNum]][3], 6);			//キャラの防御力
					totalStatus += cas->StatusVal(DuelCharaData[duelMainChaNum[duelMainNum]][1], DuelCharaData[duelMainChaNum[duelMainNum]][2], DuelCharaData[duelMainChaNum[duelMainNum]][3], 7);			//キャラの打たれ強さ
					totalStatus += cas->StatusVal(DuelCharaData[duelMainChaNum[duelMainNum]][1], DuelCharaData[duelMainChaNum[duelMainNum]][2], DuelCharaData[duelMainChaNum[duelMainNum]][3], 8);			//キャラの気力
					totalStatus += cas->StatusVal(DuelCharaData[duelMainChaNum[duelMainNum]][1], DuelCharaData[duelMainChaNum[duelMainNum]][2], DuelCharaData[duelMainChaNum[duelMainNum]][3], 9);			//キャラの体力
					int h;
					string thisString;
					h = totalStatus;
					sprintf(statuschar, "%d0", h % 10);
					strr = statuschar;
					thisString = statuschar;
					h = h / 10;
					for (int k = 0;k < 5;k++){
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
						stcha[0]->Draw(hdcSurface, str, 80, 80 + i * 48 * 2);
					}else{
						stcha[0]->Draw(hdcSurface, str, 480, -304 + i * 48 * 2);
					}
					if (i == tradeTurn){
						//ステータス表示
						if (pageNumY == 0){
							str = "めいん";
							stcha[0]->Draw(hdcSurface, str, 240, 64);
							for (int j = 0;j < 10;j++){
								str = "";
								int h;
								string thisString;
								h = cas->StatusVal(DuelCharaData[duelMainChaNum[duelMainNum]][1], DuelCharaData[duelMainChaNum[duelMainNum]][2], DuelCharaData[duelMainChaNum[duelMainNum]][3], j);
								if (j == 8 || j == 9) h *= 2;
								sprintf(statuschar, "%d0", h % 10);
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
								stcha[0]->Draw(hdcSurface, str, 320, 96 + 32 * j);
							}
						//必殺技表示
						}else if (pageNumY == 1){
							if (DuelSpecialData[duelMainChaNum[duelMainNum]].size() < 11){
								for (int j = 0;j < DuelSpecialData[duelMainChaNum[duelMainNum]].size();j++){
									str = etc->SpecialName(DuelSpecialData[duelMainChaNum[duelMainNum]][j]);
									stcha[0]->Draw(hdcSurface, str, 256, 64 + 32 * j);
								}
							}else{
								for (int j = 0;j < 11;j++){
									str = etc->SpecialName(DuelSpecialData[duelMainChaNum[duelMainNum]][j]);
									stcha[0]->Draw(hdcSurface, str, 256, 64 + 32 * j);
								}
							}
						//流派表示
						}else if (pageNumY == 3){
							//流派
							str = COMDataName[DuelCharaData[duelMainChaNum[duelMainNum]][4]];
							stcha[0]->Draw(hdcSurface, str, 256, 64);
							//性格
							if (COMData[DuelCharaData[duelMainChaNum[duelMainNum]][4]][PERSONALITY] == 0){
								str = "じぶんかって";
							}else if (COMData[DuelCharaData[duelMainChaNum[duelMainNum]][4]][PERSONALITY] == 1){
								str = "わがまま";
							}else if (COMData[DuelCharaData[duelMainChaNum[duelMainNum]][4]][PERSONALITY] == 2){
								str = "きぶんや";
							}else if (COMData[DuelCharaData[duelMainChaNum[duelMainNum]][4]][PERSONALITY] == 3){
								str = "やるときはやる";
							}else if (COMData[DuelCharaData[duelMainChaNum[duelMainNum]][4]][PERSONALITY] == 4){
								str = "がらすのはーと";
							}else if (COMData[DuelCharaData[duelMainChaNum[duelMainNum]][4]][PERSONALITY] == 5){
								str = "よくわからない";
							}else if (COMData[DuelCharaData[duelMainChaNum[duelMainNum]][4]][PERSONALITY] == 6){
								str = "おこるときけん";
							}else if (COMData[DuelCharaData[duelMainChaNum[duelMainNum]][4]][PERSONALITY] == 7){
								str = "きょうりょくてき";
							}
							stcha[0]->Draw(hdcSurface, str, 256, 128);
							//信頼度
							if (COMData[DuelCharaData[duelMainChaNum[duelMainNum]][4]][RELATIONSHIP] == 0){
								str = "にんげんふしん";
							}else if (COMData[DuelCharaData[duelMainChaNum[duelMainNum]][4]][RELATIONSHIP] == 1){
								str = "つかずはなれず";
							}else if (COMData[DuelCharaData[duelMainChaNum[duelMainNum]][4]][RELATIONSHIP] == 2){
								str = "べったり";
							}
							stcha[0]->Draw(hdcSurface, str, 256, 196);
						}
					}
				}else{
					str.append(DuelCharaDataName2[duelMainChaNum[duelMainNum]]);
					BitBlt(hdcSurface, facechaX, facechaY, facewidth, faceheight, hdcFaceMask, faceposX, DuelCharaData2[duelMainChaNum[duelMainNum]][0] * 8 * 2 + faceposY, SRCPAINT);
					BitBlt(hdcSurface, facechaX, facechaY, facewidth, faceheight, fcBoss->hdcColoredFace, faceposX, DuelCharaData2[duelMainChaNum[duelMainNum]][0] * 8 * 2 + faceposY, SRCAND);
					if (i < 4){
						stcha[0]->Draw(hdcSurface, str, 80, 48 + i * 48 * 2);
					}else{
						stcha[0]->Draw(hdcSurface, str, 480, -336 + i * 48 * 2);
					}
					str = "つよさ";
					totalStatus += DuelCharaData2[duelMainChaNum[duelMainNum]][1];			//キャラのパンチ力
					totalStatus += DuelCharaData2[duelMainChaNum[duelMainNum]][2];			//キャラのキック力
					totalStatus += DuelCharaData2[duelMainChaNum[duelMainNum]][3];			//キャラの武器力
					totalStatus += DuelCharaData2[duelMainChaNum[duelMainNum]][4];			//キャラの投げ
					totalStatus += DuelCharaData2[duelMainChaNum[duelMainNum]][5];			//キャラの素早さ
					totalStatus += DuelCharaData2[duelMainChaNum[duelMainNum]][6];			//キャラのばね
					totalStatus += DuelCharaData2[duelMainChaNum[duelMainNum]][7];			//キャラの防御力
					totalStatus += DuelCharaData2[duelMainChaNum[duelMainNum]][8];			//キャラの打たれ強さ
					totalStatus += DuelCharaData2[duelMainChaNum[duelMainNum]][9];			//キャラの気力
					totalStatus += DuelCharaData2[duelMainChaNum[duelMainNum]][10];			//キャラの体力
					int h;
					string thisString;
					h = totalStatus;
					sprintf(statuschar, "%d0", h % 10);
					strr = statuschar;
					thisString = statuschar;
					h = h / 10;
					for (int k = 0;k < 5;k++){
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
						stcha[0]->Draw(hdcSurface, str, 80, 80 + i * 48 * 2);
					}else{
						stcha[0]->Draw(hdcSurface, str, 480, -304 + i * 48 * 2);
					}
					if (i == tradeTurn){
						//ステータス表示
						if (pageNumY == 0){
							str = "めいん";
							stcha[0]->Draw(hdcSurface, str, 240, 64);
							for (int j = 0;j < 10;j++){
								str = "";
								int h;
								string thisString;
								h = DuelCharaData2[duelMainChaNum[duelMainNum]][j + 1];
								if (j == 8 || j == 9) h *= 2;
								sprintf(statuschar, "%d0", h % 10);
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
								stcha[0]->Draw(hdcSurface, str, 320, 96 + 32 * j);
							}
						//必殺技表示
						}else if (pageNumY == 1){
							if (DuelSpecialData2[duelMainChaNum[duelMainNum]].size() < 11){
								for (int j = 0;j < DuelSpecialData2[duelMainChaNum[duelMainNum]].size();j++){
									str = etc->SpecialName(DuelSpecialData2[duelMainChaNum[duelMainNum]][j]);
									stcha[0]->Draw(hdcSurface, str, 256, 64 + 32 * j);
								}
							}else{
								for (int j = 0;j < 11;j++){
									str = etc->SpecialName(DuelSpecialData2[duelMainChaNum[duelMainNum]][j]);
									stcha[0]->Draw(hdcSurface, str, 256, 64 + 32 * j);
								}
							}
						//装備表示
						}else if (pageNumY == 2){
							//アイテム名変換
							ItemNum.clear();
							ItemNum.push_back(70);
							ItemNum.push_back(71);
							ItemNum.push_back(72);
							ItemNum.push_back(73);
							ItemNum.push_back(74);
							ItemNum.push_back(75);
							ItemNum.push_back(77);
							ItemNum.push_back(78);
							ItemNum.push_back(79);
							ItemNum.push_back(80);
							ItemNum.push_back(81);
							ItemNum.push_back(82);
							ItemNum.push_back(83);
							ItemNum.push_back(84);
							ItemNum.push_back(85);
							ItemNum.push_back(86);
							ItemNum.push_back(88);
							ItemNum.push_back(90);
							ItemNum.push_back(91);
							ItemNum.push_back(152);
							ItemNum.push_back(153);
							ItemNum.push_back(93);
							ItemNum.push_back(94);
							ItemNum.push_back(76);
							ItemNum.push_back(96);
							ItemNum.push_back(97);
							ItemNum.push_back(87);
							ItemNum.push_back(98);
							ItemNum.push_back(99);
							ItemNum.push_back(100);
							ItemNum.push_back(101);
							ItemNum.push_back(89);
							ItemNum.push_back(102);
							ItemNum.push_back(103);
							ItemNum.push_back(104);
							ItemNum.push_back(105);
							ItemNum.push_back(106);
							ItemNum.push_back(92);
							ItemNum.push_back(108);
							ItemNum.push_back(109);
							if (DuelEquipData2[duelMainChaNum[duelMainNum]].size() > 0){
								if (DuelEquipData2[duelMainChaNum[duelMainNum]].size() < 11){
									for (int k = 0;k < DuelEquipData2[duelMainChaNum[duelMainNum]].size();k++){
										str = il->itemName[ItemNum[DuelEquipData2[duelMainChaNum[duelMainNum]][k]]];
										stcha[0]->Draw(hdcSurface, str, 256, 64 + 32 * k);
									}
								}else{
									for (int k = 0;k < 11;k++){
										str = il->itemName[ItemNum[DuelEquipData2[duelMainChaNum[duelMainNum]][k]]];
										stcha[0]->Draw(hdcSurface, str, 256, 64 + 32 * k);
									}
								}
							}
						//流派表示
						}else if (pageNumY == 3){
							//流派
							str = COMDataName[DuelCharaData2[duelMainChaNum[duelMainNum]][11]];
							stcha[0]->Draw(hdcSurface, str, 256, 64);
							//性格
							if (COMData[DuelCharaData2[duelMainChaNum[duelMainNum]][11]][PERSONALITY] == 0){
								str = "じぶんかって";
							}else if (COMData[DuelCharaData2[duelMainChaNum[duelMainNum]][11]][PERSONALITY] == 1){
								str = "わがまま";
							}else if (COMData[DuelCharaData2[duelMainChaNum[duelMainNum]][11]][PERSONALITY] == 2){
								str = "きぶんや";
							}else if (COMData[DuelCharaData2[duelMainChaNum[duelMainNum]][11]][PERSONALITY] == 3){
								str = "やるときはやる";
							}else if (COMData[DuelCharaData2[duelMainChaNum[duelMainNum]][11]][PERSONALITY] == 4){
								str = "がらすのはーと";
							}else if (COMData[DuelCharaData2[duelMainChaNum[duelMainNum]][11]][PERSONALITY] == 5){
								str = "よくわからない";
							}else if (COMData[DuelCharaData2[duelMainChaNum[duelMainNum]][11]][PERSONALITY] == 6){
								str = "おこるときけん";
							}else if (COMData[DuelCharaData2[duelMainChaNum[duelMainNum]][11]][PERSONALITY] == 7){
								str = "きょうりょくてき";
							}
							stcha[0]->Draw(hdcSurface, str, 256, 128);
							//信頼度
							if (COMData[DuelCharaData2[duelMainChaNum[duelMainNum]][11]][RELATIONSHIP] == 0){
								str = "にんげんふしん";
							}else if (COMData[DuelCharaData2[duelMainChaNum[duelMainNum]][11]][RELATIONSHIP] == 1){
								str = "つかずはなれず";
							}else if (COMData[DuelCharaData2[duelMainChaNum[duelMainNum]][11]][RELATIONSHIP] == 2){
								str = "べったり";
							}
							stcha[0]->Draw(hdcSurface, str, 256, 196);
						}
					}
				}
			//手下キャラ描画
			}else{
				int duelFamNum = -1;
				for (int j = 0;j < duelFamilyOn.size();j++){
					if (duelFamilyOn[j]){
						duelFamNum++;
						if ((duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) / (10 + 10 * duelSecondFollower) == duelFamNum){
							duelFamNum = j;
							break;
						}
					}
				}
				str.append(FollowerDataName[duelFamilyNum[duelFamNum]][(duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower)]);
				BitBlt(hdcSurface, facechaX, facechaY, facewidth, faceheight, hdcFollowerFaceMask, faceposX, ((duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower)) * 8 * 2 + faceposY, SRCPAINT);
				BitBlt(hdcSurface, facechaX, facechaY, facewidth, faceheight, fcFollower->hdcColoredFace, faceposX, ((duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower)) * 8 * 2 + faceposY, SRCAND);
				if (i < 4){
					stcha[0]->Draw(hdcSurface, str, 80, 48 + i * 48 * 2);
				}else{
					stcha[0]->Draw(hdcSurface, str, 480, -336 + i * 48 * 2);
				}
				str = "つよさ";
				totalStatus += cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 0);			//キャラのパンチ力
				totalStatus += cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 1);			//キャラのキック力
				totalStatus += cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 2);			//キャラの武器力
				totalStatus += cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 3);			//キャラの投げ
				totalStatus += cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 4);			//キャラの素早さ
				totalStatus += cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 5);			//キャラのばね
				totalStatus += cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 6);			//キャラの防御力
				totalStatus += cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 7);			//キャラの打たれ強さ
				totalStatus += cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 8);			//キャラの気力
				totalStatus += cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], 9);			//キャラの体力
				int h;
				string thisString;
				h = totalStatus;
				sprintf(statuschar, "%d0", h % 10);
				strr = statuschar;
				thisString = statuschar;
				h = h / 10;
				for (int k = 0;k < 5;k++){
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
					stcha[0]->Draw(hdcSurface, str, 80, 80 + i * 48 * 2);
				}else{
					stcha[0]->Draw(hdcSurface, str, 480, -304 + i * 48 * 2);
				}
				if (i == tradeTurn){
					//ステータス表示
					if (pageNumY == 0){
						str = "てした";
						stcha[0]->Draw(hdcSurface, str, 240, 64);
						for (int j = 0;j < 10;j++){
							str = "";
							int h;
							string thisString;
							h = cas->StatusVal(FamilyData[duelFamilyNum[duelFamNum]][0], (duelSelectChaNum[i] - duelTotalImportChaNum - duelTotalMainChaNum) % (10 + 10 * duelSecondFollower), FamilyData[duelFamilyNum[duelFamNum]][1], j);
							if (j == 8 || j == 9) h *= 2;
							sprintf(statuschar, "%d0", h % 10);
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
							stcha[0]->Draw(hdcSurface, str, 320, 96 + 32 * j);
						}
					//流派表示
					}else if (pageNumY == 3){
						//流派
						str = COMDataName[FamilyData[duelFamilyNum[duelFamNum]][2]];
						stcha[0]->Draw(hdcSurface, str, 256, 64);
						//性格
						if (COMData[FamilyData[duelFamilyNum[duelFamNum]][2]][PERSONALITY] == 0){
							str = "じぶんかって";
						}else if (COMData[FamilyData[duelFamilyNum[duelFamNum]][2]][PERSONALITY] == 1){
							str = "わがまま";
						}else if (COMData[FamilyData[duelFamilyNum[duelFamNum]][2]][PERSONALITY] == 2){
							str = "きぶんや";
						}else if (COMData[FamilyData[duelFamilyNum[duelFamNum]][2]][PERSONALITY] == 3){
							str = "やるときはやる";
						}else if (COMData[FamilyData[duelFamilyNum[duelFamNum]][2]][PERSONALITY] == 4){
							str = "がらすのはーと";
						}else if (COMData[FamilyData[duelFamilyNum[duelFamNum]][2]][PERSONALITY] == 5){
							str = "よくわからない";
						}else if (COMData[FamilyData[duelFamilyNum[duelFamNum]][2]][PERSONALITY] == 6){
							str = "おこるときけん";
						}else if (COMData[FamilyData[duelFamilyNum[duelFamNum]][2]][PERSONALITY] == 7){
							str = "きょうりょくてき";
						}
						stcha[0]->Draw(hdcSurface, str, 256, 128);
						//信頼度
						if (COMData[FamilyData[duelFamilyNum[duelFamNum]][2]][RELATIONSHIP] == 0){
							str = "にんげんふしん";
						}else if (COMData[FamilyData[duelFamilyNum[duelFamNum]][2]][RELATIONSHIP] == 1){
							str = "つかずはなれず";
						}else if (COMData[FamilyData[duelFamilyNum[duelFamNum]][2]][RELATIONSHIP] == 2){
							str = "べったり";
						}
						stcha[0]->Draw(hdcSurface, str, 256, 196);
					}
				}
			}
			if (duelBringWeapon[i] == 0){
			}else if (duelBringWeapon[i] == 1){		//長ドス
				BitBlt(hdcSurface, chaX + 9 * 2, chaY - 16, 9 * 2, 16 * 2, hdcWeaponMask, (weaponbmp.bmWidth * 2 - 9 - 0) * 2, 16 * 2, SRCPAINT);
				BitBlt(hdcSurface, chaX + 9 * 2, chaY - 16, 9 * 2, 16 * 2, we->hdcCompleteWeapon, (weaponbmp.bmWidth * 2 - 9 - 0) * 2, 16 * 2, SRCAND);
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
		}
//		BitBlt(hdcSurface, 320, 100, 73, 24, hdcSkin, 0, 0, SRCCOPY);
	//ステージ選択
	}else if (tradeFlow == 13){
		int StageSize;
		if (duelStageName.size() + 1 < 9 + (duelStage / 9) * 9) StageSize = duelStageName.size() + 1;
		else StageSize = 9 + (duelStage / 9) * 9;
		for (int i = (duelStage / 9) * 9;i < StageSize;i++){
			if (i == 0) str = "らんだむ";
			else str = duelStageName[i - 1];
			stcha[0]->Draw(hdcSurface, str, 32, 128 + (i - (duelStage / 9) * 9) * 32);
			if (i == 0) str = "すてーじを　らんだむでけっていします心";
			else str = duelStageIntroduce[i - 1];
			stcha[0]->Draw(hdcSurface, str, 176, 128 + (i - (duelStage / 9) * 9) * 32);
		}
		if (cursorCount >= 16){
			str = "＞";
			stcha[0]->Draw(hdcSurface, str, 16, 128 + (duelStage % 9) * 32);
		}
	//ハンデ設定
	}else if (tradeFlow == 14){
		str = "すのーすきる";
		if (duelHandicap[0]) stcha[0]->Draw(hdcSurface, str, 80 + menuScreenX, 128);
		else stcha[1]->Draw(hdcSurface, str, 80 + menuScreenX, 128);
		str = "すぱいくすきる";
		if (duelHandicap[1]) stcha[0]->Draw(hdcSurface, str, 80 + menuScreenX, 160);
		else stcha[1]->Draw(hdcSurface, str, 80 + menuScreenX, 160);
		str = "らくだすきる";
		if (duelHandicap[2]) stcha[0]->Draw(hdcSurface, str, 80 + menuScreenX, 192);
		else stcha[1]->Draw(hdcSurface, str, 80 + menuScreenX, 192);
		str = "かっぱすきる";
		if (duelHandicap[3]) stcha[0]->Draw(hdcSurface, str, 80, 224);
		else stcha[1]->Draw(hdcSurface, str, 80 + menuScreenX, 224);
		str = "すけすけすきる";
		if (duelHandicap[4]) stcha[0]->Draw(hdcSurface, str, 80 + menuScreenX, 256);
		else stcha[1]->Draw(hdcSurface, str, 80 + menuScreenX, 256);
		str = "まほうすきる";
		if (duelHandicap[5]) stcha[0]->Draw(hdcSurface, str, 80 + menuScreenX, 288);
		else stcha[1]->Draw(hdcSurface, str, 80 + menuScreenX, 288);
		str = "めりけんすきる";
		if (duelHandicap[6]) stcha[0]->Draw(hdcSurface, str, 80 + menuScreenX, 320);
		else stcha[1]->Draw(hdcSurface, str, 80 + menuScreenX, 320);
		str = "くっつきすきる";
		if (duelHandicap[7]) stcha[0]->Draw(hdcSurface, str, 80 + menuScreenX, 352);
		else stcha[1]->Draw(hdcSurface, str, 80 + menuScreenX, 352);
		str = "やわらすきる";
		if (duelHandicap[8]) stcha[0]->Draw(hdcSurface, str, 80 + menuScreenX, 384);
		else stcha[1]->Draw(hdcSurface, str, 80 + menuScreenX, 384);
		str = "くーらーすきる";
		if (duelHandicap[9]) stcha[0]->Draw(hdcSurface, str, 272 + menuScreenX, 128);
		else stcha[1]->Draw(hdcSurface, str, 272 + menuScreenX, 128);
		str = "どれいんすきる";
		if (duelHandicap[10]) stcha[0]->Draw(hdcSurface, str, 272 + menuScreenX, 160);
		else stcha[1]->Draw(hdcSurface, str, 272 + menuScreenX, 160);
		str = "とげとげすきる";
		if (duelHandicap[11]) stcha[0]->Draw(hdcSurface, str, 272 + menuScreenX, 192);
		else stcha[1]->Draw(hdcSurface, str, 272 + menuScreenX, 192);
		str = "かいしんすきる";
		if (duelHandicap[12]) stcha[0]->Draw(hdcSurface, str, 272 + menuScreenX, 224);
		else stcha[1]->Draw(hdcSurface, str, 272 + menuScreenX, 224);
		str = "かんふーすきる";
		if (duelHandicap[13]) stcha[0]->Draw(hdcSurface, str, 272 + menuScreenX, 256);
		else stcha[1]->Draw(hdcSurface, str, 272 + menuScreenX, 256);
		str = "しびれすきる";
		if (duelHandicap[14]) stcha[0]->Draw(hdcSurface, str, 272 + menuScreenX, 288);
		else stcha[1]->Draw(hdcSurface, str, 272 + menuScreenX, 288);
		str = "てんぐすきる";
		if (duelHandicap[15]) stcha[0]->Draw(hdcSurface, str, 272 + menuScreenX, 320);
		else stcha[1]->Draw(hdcSurface, str, 272 + menuScreenX, 320);
		str = "めがみすきる";
		if (duelHandicap[16]) stcha[0]->Draw(hdcSurface, str, 272 + menuScreenX, 352);
		else stcha[1]->Draw(hdcSurface, str, 272 + menuScreenX, 352);
		str = "ころびすきる";
		if (duelHandicap[17]) stcha[0]->Draw(hdcSurface, str, 272 + menuScreenX, 384);
		else stcha[1]->Draw(hdcSurface, str, 272 + menuScreenX, 384);
		str = "ぬめぬめすきる";
		if (duelHandicap[18]) stcha[0]->Draw(hdcSurface, str, 464 + menuScreenX, 128);
		else stcha[1]->Draw(hdcSurface, str, 464 + menuScreenX, 128);
		str = "たつじんすきる";
		if (duelHandicap[19]) stcha[0]->Draw(hdcSurface, str, 464 + menuScreenX, 160);
		else stcha[1]->Draw(hdcSurface, str, 464 + menuScreenX, 160);
		str = "やまだすきる";
		if (duelHandicap[20]) stcha[0]->Draw(hdcSurface, str, 464 + menuScreenX, 192);
		else stcha[1]->Draw(hdcSurface, str, 464 + menuScreenX, 192);
		str = "うっかりすきる";
		if (duelHandicap[21]) stcha[0]->Draw(hdcSurface, str, 464 + menuScreenX, 224);
		else stcha[1]->Draw(hdcSurface, str, 464 + menuScreenX, 224);
		str = "てつすきる";
		if (duelHandicap[22]) stcha[0]->Draw(hdcSurface, str, 464 + menuScreenX, 256);
		else stcha[1]->Draw(hdcSurface, str, 464 + menuScreenX, 256);
		str = "さんきちすきる";
		if (duelHandicap[23]) stcha[0]->Draw(hdcSurface, str, 464 + menuScreenX, 288);
		else stcha[1]->Draw(hdcSurface, str, 464 + menuScreenX, 288);
		str = "ぶっとびすきる";
		if (duelHandicap[24]) stcha[0]->Draw(hdcSurface, str, 464 + menuScreenX, 320);
		else stcha[1]->Draw(hdcSurface, str, 464 + menuScreenX, 320);
		str = "ぼまーすきる";
		if (duelHandicap[25]) stcha[0]->Draw(hdcSurface, str, 464 + menuScreenX, 352);
		else stcha[1]->Draw(hdcSurface, str, 464 + menuScreenX, 352);
		str = "まじんすきる";
		if (duelHandicap[26]) stcha[0]->Draw(hdcSurface, str, 464 + menuScreenX, 384);
		else stcha[1]->Draw(hdcSurface, str, 464 + menuScreenX, 384);
		str = "げきりんすきる";
		if (duelHandicap[27]) stcha[0]->Draw(hdcSurface, str, 720 + menuScreenX, 128);
		else stcha[1]->Draw(hdcSurface, str, 720 + menuScreenX, 128);
		str = "はんてんすきる";
		if (duelHandicap[28]) stcha[0]->Draw(hdcSurface, str, 720 + menuScreenX, 160);
		else stcha[1]->Draw(hdcSurface, str, 720 + menuScreenX, 160);
		str = "よろよろすきる";
		if (duelHandicap[29]) stcha[0]->Draw(hdcSurface, str, 720 + menuScreenX, 192);
		else stcha[1]->Draw(hdcSurface, str, 720 + menuScreenX, 192);
		str = "けずりすきる";
		if (duelHandicap[30]) stcha[0]->Draw(hdcSurface, str, 720 + menuScreenX, 224);
		else stcha[1]->Draw(hdcSurface, str, 720 + menuScreenX, 224);
		str = "かじばすきる";
		if (duelHandicap[31]) stcha[0]->Draw(hdcSurface, str, 720 + menuScreenX, 256);
		else stcha[1]->Draw(hdcSurface, str, 720 + menuScreenX, 256);
		str = "ふんわりすきる";
		if (duelHandicap[32]) stcha[0]->Draw(hdcSurface, str, 720 + menuScreenX, 288);
		else stcha[1]->Draw(hdcSurface, str, 720 + menuScreenX, 288);
		str = "がまんすきる";
		if (duelHandicap[33]) stcha[0]->Draw(hdcSurface, str, 720 + menuScreenX, 320);
		else stcha[1]->Draw(hdcSurface, str, 720 + menuScreenX, 320);
		str = "ざんてつすきる";
		if (duelHandicap[34]) stcha[0]->Draw(hdcSurface, str, 720 + menuScreenX, 352);
		else stcha[1]->Draw(hdcSurface, str, 720 + menuScreenX, 352);
		str = "ひけしすきる";
		if (duelHandicap[35]) stcha[0]->Draw(hdcSurface, str, 720 + menuScreenX, 384);
		else stcha[1]->Draw(hdcSurface, str, 720 + menuScreenX, 384);
		str = "めどぅさすきる";
		if (duelHandicap[36]) stcha[0]->Draw(hdcSurface, str, 912 + menuScreenX, 128);
		else stcha[1]->Draw(hdcSurface, str, 912 + menuScreenX, 128);
		str = "えるぼーすきる";
		if (duelHandicap[37]) stcha[0]->Draw(hdcSurface, str, 912 + menuScreenX, 160);
		else stcha[1]->Draw(hdcSurface, str, 912 + menuScreenX, 160);
		str = "もうどくすきる";
		if (duelHandicap[38]) stcha[0]->Draw(hdcSurface, str, 912 + menuScreenX, 192);
		else stcha[1]->Draw(hdcSurface, str, 912 + menuScreenX, 192);
		str = "とりけしすきる";
		if (duelHandicap[39]) stcha[0]->Draw(hdcSurface, str, 912 + menuScreenX, 224);
		else stcha[1]->Draw(hdcSurface, str, 912 + menuScreenX, 224);
		if (cursorCount >= 16){
			str = "＞";
			if (menuCursorY < 9) stcha[0]->Draw(hdcSurface, str, 64 + menuScreenX, 128 + 32 * menuCursorY);
			else if (menuCursorY < 18) stcha[0]->Draw(hdcSurface, str, 256 + menuScreenX, 128 + 32 * (menuCursorY - 9));
			else if (menuCursorY < 27) stcha[0]->Draw(hdcSurface, str, 448 + menuScreenX, 128 + 32 * (menuCursorY - 18));
			else if (menuCursorY < 36) stcha[0]->Draw(hdcSurface, str, 704 + menuScreenX, 128 + 32 * (menuCursorY - 27));
			else stcha[0]->Draw(hdcSurface, str, 896 + menuScreenX, 128 + 32 * (menuCursorY - 36));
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
/*	for (int h = 0;h < duelImportChaOn.size();h++){
		for (int i = 0;i < duelImportChaOn[h].size();i++){
			m_Text.Draw(20 + 20 * i, h * 30, 0xffff0000, "%d", (int)(duelImportChaOn[h][i]));
		}
	}
	for (int h = 0;h < duelCharaImportData.size();h++){
		for (int i = 0;i < duelCharaImportData[h].size();i++){
			m_Text.Draw(20 + 20 * i, h * 30, 0xffff0000, "%d", duelCharaImportData[h][i].size());
		}
	}
	for (int h = 0;h < duelSpecialImportData.size();h++){
		for (int i = 0;i < duelSpecialImportData[h].size();i++){
			m_Text.Draw(20 + 20 * i, h * 30, 0xffff0000, "%d", duelSpecialImportData[h][i].size());
		}
	}
	for (int i = 0;i < duelMainChaOn.size();i++){
		m_Text.Draw(20 + 20 * i, 30, 0xffff0000, "%d", (int)(duelMainChaOn[i]));
	}
	if (!duelCharaImportData.empty() && !duelCharaImportData[0].empty()){
		m_Text.Draw(250, 30, 0xffff0000, "%d", (int)(duelCharaImportData[0][0][10]));
	}
	for (int i = 0;i < duelMainChaNum.size();i++){
		m_Text.Draw(20 + 20 * i, 30, 0xffff0000, "%d", (int)(duelMainChaNum[i]));
	}
*/
		
}


//果し合い再選択
void CScreenStage::DuelReselect(void)
{
	//キー入力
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
	if (duelType == 0 && !battleOn){		//バトルモード
		if (yPush > 0) menuCursorY++;
		else if (yPush < 0) menuCursorY--;
		if (menuCursorY < 0) menuCursorY = 3;
		else if (menuCursorY >= 4) menuCursorY = 0;
		if (yPush != 0) sound[23]->play(false);
		if (punchPush > 0 || startPush){
			//台詞削除
			for (int i = 0;i < spchas.size();i++){
				if (spchas[i]){
					delete spchas[i];
					spchas[i] = NULL;
				}
			}
			//続ける
			if (menuCursorY == 0){
				//キャラ情報初期化
				for (int i = 0;i < chara.size();i++){
					if (chara[i]->status->weaponType == 1) chara[i]->status->loseOn = true;
					chara[i]->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
					chara[i]->status->takeStatus = NULL;
					chara[i]->status->takeWeaponType = 0;
					chara[i]->status->takeType = 0;
					if (chara[i]->status->party >= 1){
						if (chara[i]->status->barPos % 2 == 0) chara[i]->status->direc = 1;
						else chara[i]->status->direc = 0;
						stg->DuelStandPointReset(chara[i]->status);
						if (chara[i]->status->player > 0){
							short duelnum = 0;
							for (int j = 0;j < duelPlayer.size();j++){
								if (duelPlayer[j] == chara[i]->status->player) duelnum = j;
							}
							if (duelBringWeapon[duelnum] == 1) chara[i]->status->weaponCall = 12;
							else if (duelBringWeapon[duelnum] == 2) chara[i]->status->weaponCall = 13;
							else if (duelBringWeapon[duelnum] == 3) chara[i]->status->weaponCall = 14;
							else if (duelBringWeapon[duelnum] == 4) chara[i]->status->weaponCall = 15;
							else if (duelBringWeapon[duelnum] == 5) chara[i]->status->weaponCall = 16;
							else if (duelBringWeapon[duelnum] == 6) chara[i]->status->weaponCall = 17;
						}
					}
				}
				//ＣＰＵの思考情報初期化
				for (int i = 0;i < coma.size();i++){
					coma[i]->AreachangeReset(stg);
				}
				vector<Chara*>::iterator it = chara.begin();
				int i = 0;
				while (it != chara.end()){
					if (chara[i]->status->weaponType >= 2){
						delete chara[i];
						chara.erase(it);
					}else{
						++it;                 // イテレータを１つ進める
						++i;
					}
				}
				//ステージ武器再配置
				bool weapOn;
				int weapNum;
				if (duelWeaponMaxNum <= stg->WeaponType.size()) weapNum = duelWeaponMaxNum;
				else weapNum = stg->WeaponType.size();
				for (int i = 0;i < weapNum;i++){
					weapOn = true;
					if (duelWeaponMaxNum <= stg->WeaponType.size()) weapOn = (int)(rand() * 2 / (1.0 + RAND_MAX));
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
			
				for (int i = 0;i < chara.size();i++){
					chara[i]->status->areachangeOn = false;
					if (chara[i]->status->player > 0) chara[i]->status->screenX = 304.0;
				}
				backX = 0.0;
				short chasize = 0;
				for (int i = 0;i < chara.size();i++){
					if (chara[i]->status->weaponType == 1){
						backX += chara[i]->status->x;
						chasize++;
					}
				}
				backX /= chasize;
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
			
				for (int i = 0;i < coma.size();i++){
					coma[i]->WeaponBring();
				}
				Menu = 0;
				thisChaNum.clear();
				cursorCount = 0;
				areachangeInitOn = true;
				rank = duelNum;
				duelWait = 64;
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
				int duelTotalImportChaNum = 0;
				int duelTotalMainChaNum = 0;
				int duelTotalFamilyNum = 0;
				for (int i = 0;i < duelCharaImportData.size();i++){
					duelTotalImportChaNum += duelCharaImportData[i].size();
				}
				for (int i = 0;i < duelMainChaOn.size();i++){
					if (duelMainChaOn[i]) duelTotalMainChaNum++;
				}
				for (int i = 0;i < duelFamilyOn.size();i++){
					if (duelFamilyOn[i]) duelTotalFamilyNum++;
				}
				//ＢＧＭランダム再生
				if (!bgms[0]->pDSData){
					rnd = (int)(rand() * duelSelectChaNum.size() / (1.0 + RAND_MAX));
					//インポートキャラ
					if (duelSelectChaNum[rnd] < duelTotalImportChaNum){
						if (bgms[0]) delete bgms[0];
						int importSaveNum = 0;
						int importChaNum = 0;
						for (int j = -1;j < duelSelectChaNum[rnd];j++){
							if (importChaNum >= duelCharaImportData[importSaveNum].size()){
								importSaveNum++;
								importChaNum = 0;
							}
							while (duelCharaImportData[importSaveNum].empty()){
								importSaveNum++;
							}
							importChaNum++;
						}
						importChaNum--;
						int chaNum = duelCharaImportData[importSaveNum][importChaNum][0];
						sprintf(fileChar, "Bgms/Boss%d.wav", CharaData[chaNum][11]);
						sprintf(fileIntroChar, "Bgms/Boss%d.txt", CharaData[chaNum][11]);
						bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
					//メインキャラ
					}else if (duelSelectChaNum[rnd] < duelTotalImportChaNum + duelTotalMainChaNum){
						if (bgms[0]) delete bgms[0];
						int duelMainNum = -1;
						for (int j = 0;j < duelMainChaOn.size();j++){
							if (duelMainChaOn[j]){
								duelMainNum++;
								if (duelSelectChaNum[rnd] - duelTotalImportChaNum == duelMainNum){
									duelMainNum = j;
									break;
								}
							}
						}
						int chaNum = duelMainChaNum[duelMainNum];
						if (duelMainNum < duelMainChaNum.size() - DuelCharaData2.size()){
							sprintf(fileChar, "Bgms/Boss%d.wav", DuelCharaData[chaNum][11]);
							sprintf(fileIntroChar, "Bgms/Boss%d.txt", DuelCharaData[chaNum][11]);
						}else{
							sprintf(fileChar, "Bgms/Boss%d.wav", DuelCharaData2[chaNum][16]);
							sprintf(fileIntroChar, "Bgms/Boss%d.txt", DuelCharaData2[chaNum][16]);
						}
						bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
					}
				}
			}else if (menuCursorY >= 1){
				Menu = -7;
				pageNumY = 0;
				tradeTurn = 0;
				duelRndOn = false;
				duelStage = 0;
				duelStageOn = false;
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
				//ステージ選択
				if (menuCursorY == 1){
					tradeFlow = 13;
					//ＢＧＭ再読み込み
					if (bgms[0]) delete bgms[0];
					sprintf(fileChar, "Bgms/Menu.wav");
					sprintf(fileIntroChar, "Bgms/Menu.txt");
				//キャラ選択
				}else if (menuCursorY == 2){
					tradeFlow = 12;
					int duelTotalImportChaNum = 0;
					int duelTotalMainChaNum = 0;
					int duelTotalFamilyNum = 0;
					for (int i = 0;i < duelCharaImportData.size();i++){
						duelTotalImportChaNum += duelCharaImportData[i].size();
					}
					for (int i = 0;i < duelMainChaOn.size();i++){
						if (duelMainChaOn[i]) duelTotalMainChaNum++;
					}
					for (int i = 0;i < duelFamilyOn.size();i++){
						if (duelFamilyOn[i]) duelTotalFamilyNum++;
					}
					duelSelectChaNum.clear();
					duelBringWeapon.clear();
					for (int i = 0;i < duelNum;i++){
						if (i >= duelTotalImportChaNum + duelTotalMainChaNum + duelTotalFamilyNum * 20){
							duelSelectChaNum.push_back(duelTotalImportChaNum + duelTotalMainChaNum + duelTotalFamilyNum * 20 - 1);
						}else{
							duelSelectChaNum.push_back(i);
						}
						duelBringWeapon.push_back(0);
					}
					for (int i = 0;i < bdParty.size();i++){
						delete bdParty[i];
					}
					bdParty.clear();
					//ＢＧＭ再読み込み
					if (bgms[0]) delete bgms[0];
					sprintf(fileChar, "Bgms/Menu.wav");
					sprintf(fileIntroChar, "Bgms/Menu.txt");
					str1 = "←→できゃら　↑↓でぶき　Ａ＋Ｂできりかえ";
					str2 = "せれくとでらんだむ　すたーとでらんだむけってい";
					spchaq.push_back(new SpeakChara(stcha[0], str1, str2));
				//始めから
				}else if (menuCursorY == 3){
					tradeFlow = 0;
					for (int i = 0;i < bdParty.size();i++){
						delete bdParty[i];
					}
					bdParty.clear();
					duelNum = 0;
					playerNum = 1;
					menuX = 0;
					menuScreenX = 0;
					backX = 0.0;
					//水流
					accelType = 2;
					accelCount = 0;
					influence = 1;
					difficulty = 3;
					//ステージ
					countryNum = 0;
					areaNum = 0;
					//台詞速度
					speakSpeed = 2;
					weaponMaxNum = 6;
					enemyAppear = 4;
					secondFollower = 1;
					partyHit = false;
					enemyHit = false;
					enemyStatusOn = false;
					menuCursorY = 0;
					duelWait = 0;
					duelStageOn = false;
					attackBalance = 2;
					guardBalance = 2;
					hardnessBalance = 2;
					duelCharaImportData.clear();
					duelCharaImportDataName.clear();
					duelSpecialImportData.clear();
					duelPlayerImportData.clear();
					duelPlayerItemImportData.clear();
					duelPlayerEquipmentImportData.clear();
					duelTeam.clear();
					duelSelectChaNum.clear();
					duelBringWeapon.clear();
					duelPlayer.clear();
					DeleteDC(hdcBack);
					DeleteDC(hdcObject);
					DeleteDC(hdcThisScreen);
					ZeroMemory(&backbmp, sizeof(BITMAP));
					ZeroMemory(&objectbmp, sizeof(BITMAP));
					ZeroMemory(&thisScreenbmp, sizeof(BITMAP));
					DeleteObject(hBackbmp);
					DeleteObject(hObjectbmp);
					DeleteObject(hThisScreenbmp);
					DeleteDC(hdcObjectMask);
					DeleteObject(hObjectMaskbmp);
					DeleteDC(hdcMapFam);
					ZeroMemory(&mapfambmp, sizeof(BITMAP));
					DeleteObject(hMapFambmp);
					DeleteDC(hdcDuelChara);
					ZeroMemory(&duelcharabmp, sizeof(BITMAP));
					DeleteObject(hDuelCharabmp);
					//ＢＧＭ再読み込み
					if (bgms[0]) delete bgms[0];
					sprintf(fileChar, "Bgms/Opening.wav");
					sprintf(fileIntroChar, "Bgms/Opening.txt");
				}
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				bgms[0]->play(true);
			}
		}
	}else if (duelType == 1 && !battleOn){		//連続撃破モード
		if (punchPush > 0 || startPush){
			//台詞削除
			for (int i = 0;i < spchas.size();i++){
				if (spchas[i]){
					delete spchas[i];
					spchas[i] = NULL;
				}
			}
			Menu = -7;
			pageNumY = 0;
			tradeTurn = 0;
			duelRndOn = false;
			duelStage = 0;
			duelStageOn = false;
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
			//ステージ選択
			if (duelNowFrequency < duelFrequency){
				tradeFlow = 13;
				duelNowFrequency++;
				//ＢＧＭ再読み込み
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Menu.wav");
				sprintf(fileIntroChar, "Bgms/Menu.txt");
			//始めから
			}else{	
				tradeFlow = 0;
				for (int i = 0;i < bdParty.size();i++){
					delete bdParty[i];
				}
				bdParty.clear();
				duelNum = 0;
				playerNum = 1;
				menuX = 0;
				menuScreenX = 0;
				backX = 0.0;
				//水流
				accelType = 2;
				accelCount = 0;
				influence = 1;
				difficulty = 3;
				//ステージ
				countryNum = 0;
				areaNum = 0;
				//台詞速度
				speakSpeed = 2;
				weaponMaxNum = 6;
				enemyAppear = 4;
				secondFollower = 1;
				partyHit = false;
				enemyHit = false;
				enemyStatusOn = false;
				menuCursorY = 0;
				duelWait = 0;
				duelStageOn = false;
				attackBalance = 2;
				guardBalance = 2;
				hardnessBalance = 2;
				duelCharaImportData.clear();
				duelCharaImportDataName.clear();
				duelSpecialImportData.clear();
				duelPlayerImportData.clear();
				duelPlayerItemImportData.clear();
				duelPlayerEquipmentImportData.clear();
				duelTeam.clear();
				duelSelectChaNum.clear();
				duelBringWeapon.clear();
				duelPlayer.clear();
				DeleteDC(hdcBack);
				DeleteDC(hdcObject);
				DeleteDC(hdcThisScreen);
				ZeroMemory(&backbmp, sizeof(BITMAP));
				ZeroMemory(&objectbmp, sizeof(BITMAP));
				ZeroMemory(&thisScreenbmp, sizeof(BITMAP));
				DeleteObject(hBackbmp);
				DeleteObject(hObjectbmp);
				DeleteObject(hThisScreenbmp);
				DeleteDC(hdcObjectMask);
				DeleteObject(hObjectMaskbmp);
				DeleteDC(hdcMapFam);
				ZeroMemory(&mapfambmp, sizeof(BITMAP));
				DeleteObject(hMapFambmp);
				DeleteDC(hdcDuelChara);
				ZeroMemory(&duelcharabmp, sizeof(BITMAP));
				DeleteObject(hDuelCharabmp);
//				duelType = 0;
				duelFrequency = 0;
				duelFamily = 0;
				duelPoint.clear();
				duelNowFrequency = 0;
				//ＢＧＭ再読み込み
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Opening.wav");
				sprintf(fileIntroChar, "Bgms/Opening.txt");
			}
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			bgms[0]->play(true);
		}
	}else if (battleOn){		//格闘場
		if (punchPush > 0 || startPush){
			Menu = 53;
			tradeFlow = 19;
			guidanceOn = true;
			if (bgms[0]) delete bgms[0];
			sprintf(fileChar, "Bgms/Opening.wav");
			sprintf(fileIntroChar, "Bgms/Opening.txt");
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			if (bgms[1]) bgms[1]->resetstop();
			bgms[0]->play(true);
			menuX = 0;
			subcharaMove = 0;
			subcharaCount = 0;
			menuCursorX = 0;
			menuCursorY = 0;
			tradeTurn = 0;
			while (!joinGamble[tradeTurn]){
				tradeTurn++;
			}
		}
	}
	

	if (menuScreenX > -640 * pageNumX) menuScreenX -= 16;
	else if (menuScreenX < -640 * pageNumX) menuScreenX += 64;
	
	
	if (DRAW_MODE == 0){
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}

	if (duelType == 0 && !battleOn){		//バトルモード
		DeleteObject(hbrush);
		hbrush = CreateSolidBrush(RGB(27, 63, 95));
		SelectObject(hdcSurface, hbrush);
		HPEN hpen;
		hpen = CreatePen(PS_SOLID, 2, RGB(5, 5, 5));
		SelectObject(hdcSurface, hpen);
		Rectangle(hdcSurface, 160, 160, 481, 321);
		DeleteObject(hpen);
	
		string str;
		
		str = "つづける";
		stcha[0]->Draw(hdcSurface, str, 224, 192);
		str = "すてーじせんたく";
		stcha[0]->Draw(hdcSurface, str, 224, 224);
		str = "きゃらせんたく";
		stcha[0]->Draw(hdcSurface, str, 224, 256);
		str = "はじめから";
		stcha[0]->Draw(hdcSurface, str, 224, 288);
		if (cursorCount >= 16){
			str = "＞";
			stcha[0]->Draw(hdcSurface, str, 208, 192 + menuCursorY * 32);
		}
	}else if (duelType == 1 && !battleOn){		//連続撃破モード
		DeleteObject(hbrush);
		hbrush = CreateSolidBrush(RGB(27, 63, 95));
		SelectObject(hdcSurface, hbrush);
		HPEN hpen;
		hpen = CreatePen(PS_SOLID, 2, RGB(5, 5, 5));
		SelectObject(hdcSurface, hpen);
		Rectangle(hdcSurface, 160, 80, 481, 433);
		DeleteObject(hpen);
	
		string str;
		
		if (duelNowFrequency < duelFrequency){
			str = "心　とちゅうじゅんい　心";
			stcha[0]->Draw(hdcSurface, str, 208, 112);
		}else{
			str = "心　けっかはっぴょう　心";
			stcha[0]->Draw(hdcSurface, str, 208, 112);
		}
		stcha[0]->NumberDraw(hdcSurface, duelNowFrequency, 432, 112);
		str = "／";
		stcha[0]->Draw(hdcSurface, str, 432, 112);
		stcha[0]->NumberDraw(hdcSurface, duelFrequency, 464, 112);
		NowPoint.clear();
		for (int i = 0;i < duelPoint.size();i++) NowPoint.insert(duelPoint[i]);
		short ranking = 0;
		set<short>::reverse_iterator it1 = NowPoint.rbegin();
		short stcolor = 0;
		while(it1 != NowPoint.rend()){
			for (int i = 0;i < duelPoint.size();i++){
				if (*it1 == duelPoint[i]){
					for (int j = 0;j < chara.size();j++){
						if (chara[j]->status->weaponType == 1 && chara[j]->status->party == i + 1){
							ranking++;
							if (duelNowFrequency == duelFrequency && cursorCount < 16){
								if (it1 == NowPoint.rbegin()) stcolor = 2;
								else stcolor = 0;
							}else{
								stcolor = 0;
							}
							stcha[stcolor]->NumberDraw(hdcSurface, chara[j]->status->party, 192, 112 + ranking * 32);
							str = "Ｐ";
							stcha[stcolor]->Draw(hdcSurface, str, 192, 112 + ranking * 32);
							stcha[stcolor]->Draw(hdcSurface, chara[j]->status->charaName, 224, 112 + ranking * 32);
						}
					}
					stcha[stcolor]->NumberDraw(hdcSurface, duelPoint[i], 400, 112 + ranking * 32);
					str = "てん";
					stcha[stcolor]->Draw(hdcSurface, str, 416, 112 + ranking * 32);
				}
			}
			it1++;
		}
		str = "ＴＯＴＡＬ　ＴＩＭＥ";
		stcha[0]->Draw(hdcSurface, str, 176, 400);
		str = "：";
		ststcha[0]->Draw(hdcSurface, str, 400, 400);
		ststcha[0]->NumberDraw(hdcSurface, duelTotalMinute, 400, 400);
		if (duelTotalSecond < 10) ststcha[0]->NumberDraw(hdcSurface, 0, 432, 400);
		ststcha[0]->NumberDraw(hdcSurface, duelTotalSecond, 448, 400);
	}else if (battleOn){		//格闘場
		DeleteObject(hbrush);
		hbrush = CreateSolidBrush(RGB(27, 63, 95));
		SelectObject(hdcSurface, hbrush);
		HPEN hpen;
		hpen = CreatePen(PS_SOLID, 2, RGB(5, 5, 5));
		SelectObject(hdcSurface, hpen);
		Rectangle(hdcSurface, 160, 80, 481, 401);
		DeleteObject(hpen);
	
		string str;
		string strr;
		str = "心　じゅんい　心";
		stcha[0]->Draw(hdcSurface, str, 256, 112);
		str = "心　れんぷく　心";
		stcha[0]->Draw(hdcSurface, str, 256, 336);
		
		if (!battleDrawOn){
			short stcolor;
			byte rankOne = 0;
			byte rankTwo = 0;
			for (int i = 1;i <= 5;i++){
				if (i == 1) stcolor = 2;
				else stcolor = 0;
				for (int j = 0;j < chara.size();j++){
					if (chara[j]->status->weaponType == 1 && chara[j]->status->rank == i){
						stcha[stcolor]->NumberDraw(hdcSurface, chara[j]->status->party, 224, 112 + i * 32);
						stcha[stcolor]->Draw(hdcSurface, chara[j]->status->charaName, 240, 112 + i * 32);
						if (i == 1) rankOne = chara[j]->status->party;
						else if (i == 2) rankTwo = chara[j]->status->party;
						if (i == 1){
							int h;
							string thisString;
							str = "";
							h = BattleMagnification[chara[j]->status->party - 1];
							sprintf(statuschar, "．%d0", h % 10);
							strr = statuschar;
							thisString = statuschar;
							h = h / 10;
							for (int k = 0;k < 6;k++){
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
							stcha[stcolor]->Draw(hdcSurface, str, 320, 112 + i * 32);
						}else{
							str = "：";
							ststcha[stcolor]->Draw(hdcSurface, str, 400, 112 + i * 32);
							ststcha[stcolor]->NumberDraw(hdcSurface, chara[j]->status->duelMinute, 400, 112 + i * 32);
							if (chara[j]->status->duelSecond < 10) ststcha[stcolor]->NumberDraw(hdcSurface, 0, 432, 112 + i * 32);
							ststcha[stcolor]->NumberDraw(hdcSurface, chara[j]->status->duelSecond, 448, 112 + i * 32);
						}
					}
				}
			}
			if (rankTwo < rankOne){
				byte swap = rankOne;
				rankOne = rankTwo;
				rankTwo = swap;
			}
			stcha[2]->NumberDraw(hdcSurface, rankOne, 224, 368);
			stcha[2]->NumberDraw(hdcSurface, rankTwo, 256, 368);
			str = "ー";
			stcha[2]->Draw(hdcSurface, str, 224, 368);
			int thisMCY = 0;
			for (int i = 0;i < BattleCharaNum.size();i++){
				for (int j = i + 1;j < BattleCharaNum.size();j++){
					if (i + 1 == rankOne && j + 1 == rankTwo){
						int h;
						string thisString;
						str = "";
						h = BattleQuinella[thisMCY];
						sprintf(statuschar, "．%d0", h % 10);
						strr = statuschar;
						thisString = statuschar;
						h = h / 10;
						for (int k = 0;k < 7;k++){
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
						stcha[2]->Draw(hdcSurface, str, 304, 368);
					}
					thisMCY++;
				}
			}
		}else{
			str = "ＤＲＡＷ　ＧＡＭＥ";
			stcha[0]->Draw(hdcSurface, str, 240, 144);
			str = "ＤＲＡＷ　ＧＡＭＥ";
			stcha[0]->Draw(hdcSurface, str, 240, 368);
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

//キーコンフィグ
void CScreenStage::KeyConfig(void)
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
		str1 = "";
		str2 = "わりふりたい　こんとろーらの　ぼたんを　おしてください心";
		spchal.push_back(new SpeakChara(stcha[0], str1, str2));
		speakCount[0] = 500 / (speakSpeed + 1);
		guidanceOn = false;
	}
//	if (bgms[0] && !bgms[0]->isPlaying()) bgms[0]->play(true);
	cursorCount++;
	if (cursorCount >= 32) cursorCount = 0;
	for (int i = 0;i < inpc.size();i++){
		if (inpc[i]->xPush != 0 || inpc[i]->yPush != 0 || inpc[i]->selectPush > 0 || inpc[i]->startPush > 0 || inpc[i]->kickPush > 0 || inpc[i]->punchPush > 0) sound[23]->play(false);
	}
	//カーソル表示位置
	if (!playerOn){
		bool inputEnd = false;
		for (int i = 0;i < inpc.size();i++){
			if (inpc[i]->xPush > 0){
				menuCursorX++;
				inputEnd = true;
			}else if (inpc[i]->xPush < 0){
				menuCursorX--;
				inputEnd = true;
			}
			if (menuCursorX < 0) menuCursorX = 0;
			else if (menuCursorX >= 8) menuCursorX = 7;
			if (inpc[i]->punchPush > 0){
				playerOn = true;
				inputEnd = true;
				guidanceOn = true;
			}else if (inpc[i]->kickPush > 0 || inpc[i]->startPush > 0){
				Menu = -1;
				cursorCount = 0;
				menuCursorX = 0;
				menuCursorY = 4;
				if (bgms[0]){
					bgms[0]->stop();
					delete bgms[0];
					bgms[0] = NULL;
				}
				inputEnd = true;
			}
			if (inputEnd) break; 
		}
	}else{
		if (menuCursorY == 0){
/*			if (inpc[menuCursorX]->xPush > 0) JoystickPlaceCopy[menuCursorX]++;
			else if (inpc[menuCursorX]->xPush < 0) JoystickPlaceCopy[menuCursorX]--;
			if (JoystickPlaceCopy[menuCursorX] < -1) JoystickPlaceCopy[menuCursorX] = JoystickCount - 1;
			else if (JoystickPlaceCopy[menuCursorX] >= JoystickCount) JoystickPlaceCopy[menuCursorX] = -1;
			if (inpc[menuCursorX]->punchPush > 0) menuCursorY++;
			else if (inpc[menuCursorX]->kickPush > 0) playerOn = false;
*/
			for (int i = 0;i < keyinp->kbPush.size();i++){
				if (keyinp->kbPush[i]){
					JoystickPlaceCopy[menuCursorX] = -1;
					menuCursorY++;
				}
			}
			for (int i = 0;i < JoystickCount;i++){
				if (keyinp->jbLeftPush[i] || keyinp->jbRightPush[i] || keyinp->jbUpPush[i] || keyinp->jbDownPush[i] || 
				keyinp->jbB0Push[i] || keyinp->jbB1Push[i] || keyinp->jbB2Push[i] || keyinp->jbB3Push[i] || keyinp->jbB4Push[i] || keyinp->jbB5Push[i] || keyinp->jbB6Push[i] || keyinp->jbB7Push[i] || keyinp->jbB8Push[i] || keyinp->jbB9Push[i] || keyinp->jbB10Push[i] || keyinp->jbB11Push[i] || keyinp->jbB12Push[i] || keyinp->jbB13Push[i] || keyinp->jbB14Push[i] || keyinp->jbB15Push[i]){
					JoystickPlaceCopy[menuCursorX] = i;
					menuCursorY++;
				}
			}
		}else{
			if (JoystickPlaceCopy[menuCursorX] == -1){
				for (int i = 0;i < 256;i++){
					if (keyinp->kbPush[i] > 0){
						KeyPlaceCopy[menuCursorX][menuCursorY - 1] = i;
						menuCursorY++;
					}
				}
			}else{
				if (keyinp->jbUpPush[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = -1; menuCursorY++;
				}else if (keyinp->jbDownPush[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = -2; menuCursorY++;
				}else if (keyinp->jbLeftPush[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = -3; menuCursorY++;
				}else if (keyinp->jbRightPush[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = -4; menuCursorY++;
				}else if (keyinp->jbB0Push[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = 0; menuCursorY++;
				}else if (keyinp->jbB1Push[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = 1; menuCursorY++;
				}else if (keyinp->jbB2Push[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = 2; menuCursorY++;
				}else if (keyinp->jbB3Push[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = 3; menuCursorY++;
				}else if (keyinp->jbB4Push[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = 4; menuCursorY++;
				}else if (keyinp->jbB5Push[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = 5; menuCursorY++;
				}else if (keyinp->jbB6Push[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = 6; menuCursorY++;
				}else if (keyinp->jbB7Push[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = 7; menuCursorY++;
				}else if (keyinp->jbB8Push[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = 8; menuCursorY++;
				}else if (keyinp->jbB9Push[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = 9; menuCursorY++;
				}else if (keyinp->jbB10Push[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = 10; menuCursorY++;
				}else if (keyinp->jbB11Push[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = 11; menuCursorY++;
				}else if (keyinp->jbB12Push[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = 12; menuCursorY++;
				}else if (keyinp->jbB13Push[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = 13; menuCursorY++;
				}else if (keyinp->jbB14Push[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = 14; menuCursorY++;
				}else if (keyinp->jbB15Push[JoystickPlaceCopy[menuCursorX]] > 0){
					KeyPlaceCopy[menuCursorX][menuCursorY - 1] = 15; menuCursorY++;
				}
			}
		}
		if (menuCursorY > 9){
			playerOn = false;
			menuCursorY = 0;
			JoystickPlace = JoystickPlaceCopy;
			KeyPlace = KeyPlaceCopy;
			strs = "#JOYSTICKPLACESTART#\n";
			string strr;
			char keycha[10];
			for (int i = 0;i < JoystickPlace.size();i++){
				strr = ", ";
				strs.append(strr);		//文字を保存
				sprintf(keycha, "%d", JoystickPlace[i]);
				strr = keycha;
				strs.append(strr);		//文字を保存
			}
			strr = ",\n#JOYSTICKPLACEEND#\n\n/Up/Down/Left/Right/Select/Start/Kick/Punch\n\n#KEYPLACESTART#\n";
			strs.append(strr);		//文字を保存
			for (int i = 0;i < KeyPlace.size();i++){
				for (int j = 0;j < KeyPlace[i].size();j++){
					strr = ", ";
					strs.append(strr);		//文字を保存
					sprintf(keycha, "%d", KeyPlace[i][j]);
					strr = keycha;
					strs.append(strr);		//文字を保存
				}
				strr = ",\n";
				strs.append(strr);		//文字を保存
			}
			strr = "#KEYPLACEEND#";
			strs.append(strr);		//文字を保存
	
			fo.open("Datas/config.txt");
			fo.write(strs.c_str(), strs.size());
			fo.close();
			strs.clear();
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
	Rectangle(hdcSurface, 0, 80, 641, 433);

	//タイトルメニュー描画
	string str;
	str = "心　きーこんふぃぐ　心";
	stcha[0]->Draw(hdcSurface, str, 224, 96);
	str = "１Ｐ　　２Ｐ　　３Ｐ　　４Ｐ　　５Ｐ　　６Ｐ　　７Ｐ　　８Ｐ";
	stcha[0]->Draw(hdcSurface, str, 112, 128);
	if (menuCursorY < 9){
		str = "でばいす";
		stcha[0]->Draw(hdcSurface, str, 16, 160);
		str = "うえ";
		stcha[0]->Draw(hdcSurface, str, 16, 192);
		str = "した";
		stcha[0]->Draw(hdcSurface, str, 16, 224);
		str = "ひだり";
		stcha[0]->Draw(hdcSurface, str, 16, 256);
		str = "みぎ";
		stcha[0]->Draw(hdcSurface, str, 16, 288);
		str = "せれくと";
		stcha[0]->Draw(hdcSurface, str, 16, 320);
		str = "すたーと";
		stcha[0]->Draw(hdcSurface, str, 16, 352);
		str = "Ｂ";
		stcha[0]->Draw(hdcSurface, str, 16, 384);
		str = "Ａ";
		stcha[0]->Draw(hdcSurface, str, 16, 416);
	}else{
		str = "Ａ＋Ｂ";
		stcha[0]->Draw(hdcSurface, str, 16, 160);
	}

	if (!playerOn){
		if (cursorCount >= 16){
			str = "＞";
			stcha[0]->Draw(hdcSurface, str, 96 + menuCursorX * 64, 128);
		}
	}else{
		if (cursorCount >= 16){
			str = "＞";
			if (menuCursorY < 9){
				stcha[0]->Draw(hdcSurface, str, 96 + menuCursorX * 64, 160 + menuCursorY * 32);
			}else{
				stcha[0]->Draw(hdcSurface, str, 96 + menuCursorX * 64, 128 + (menuCursorY - 8) * 32);
			}
		}
	}



	if (menuCursorY < 9){
		for (int i = 0;i < 8;i++){
			str = etc->KeyString(JoystickPlaceCopy[i], 0);
			stcha[0]->Draw(hdcSurface, str, 112 + i * 64, 160);
		}
	}
	for (int i = 0;i < 8;i++){
		if (menuCursorY < 9){
			if (JoystickPlaceCopy[i] >= 0){
				for (int j = 0;j < 8;j++){
					str = etc->KeyString(KeyPlaceCopy[i][j], 1);
					stcha[0]->Draw(hdcSurface, str, 112 + i * 64, 192 + j * 32);
				}
			}else{
				for (int j = 0;j < 8;j++){
					str = etc->KeyString(KeyPlaceCopy[i][j], 2);
					stcha[0]->Draw(hdcSurface, str, 112 + i * 64, 192 + j * 32);
				}
			}
		}else{
			if (JoystickPlaceCopy[i] >= 0){
				for (int j = 8;j < KeyPlaceCopy[i].size();j++){
					str = etc->KeyString(KeyPlaceCopy[i][j], 1);
					stcha[0]->Draw(hdcSurface, str, 112 + i * 64, -96 + j * 32);
				}
			}else{
				for (int j = 8;j < KeyPlaceCopy[i].size();j++){
					str = etc->KeyString(KeyPlaceCopy[i][j], 2);
					stcha[0]->Draw(hdcSurface, str, 112 + i * 64, -96 + j * 32);
				}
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

//エリアチェンジ処理
void CScreenStage::AreaChange(int next)
{
	//エリアチェンジ先を決定するキャラの決定
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->player == next) nextCharaNum = i;
	}
	//ＢＧＭ停止
	arc = true;
	bgms[0]->stop();
	//エリアチェンジ先を取得
	if (nextCharaNum < chara.size()){
		nextCountry = chara[nextCharaNum]->status->areachangeCountry;
		nextArea = chara[nextCharaNum]->status->areachangeArea;
		nextPoint = chara[nextCharaNum]->status->areachangePoint;
		shopType = chara[nextCharaNum]->status->shopType;
		shopList = chara[nextCharaNum]->status->shopList;
	}else{
		nextCountry = 0;
		nextArea = 0;
		nextPoint = 0;
		shopType = 0;
		shopList = 0;
	}
	if (loseStart){
		if (bgms[0]) delete bgms[0];
		sprintf(fileChar, "Bgms/Stage%d.wav", nextCountry);
		sprintf(fileIntroChar, "Bgms/Stage%d.txt", nextCountry);
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		if (bgms[1]){
			delete bgms[1];
			bgms[1] = NULL;
		}
		latterAreaChangePoint = 2;
	//ショップ入店
	}else if (shopType >= 0){
		if (bgms[0]) delete bgms[0];
		if (shopType == 9 || shopType == 11){
			sprintf(fileChar, "Bgms/Opening.wav");
			sprintf(fileIntroChar, "Bgms/Opening.txt");
		}else{
			sprintf(fileChar, "Bgms/Map.wav");
			sprintf(fileIntroChar, "Bgms/Map.txt");
		}
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		if (bgms[1]) bgms[1]->resetstop();
		Menu = 50;
		menuX = 0;
		subcharaMove = 0;
		subcharaCount = 0;
		for (int i = 0;i < playerNum + COMNum;i++){
			mainCharaMove.push_back(0);
			mainCharaCount.push_back(0);
		}
		menuCursorX = 0;
		menuCursorY = 0;
		tradeFlow = 0;
		guidanceOn = true;
		tradeTurn = 0;
		indicationPage = 0;
		indicationX = 0;
		speechFinishOn = false;
		thisChara = NULL;
		joinGamble.clear();
		if (shopType != 0 || !endingOn){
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
		}
		scenarioNum = 0;
		eventSpeechNum = 0;
		//文蔵家イベント処理
		if (shopType == 0){
			if (endingOn){
				Menu = -6;
				endingCount = 14;
				charaInitOn = true;
			}else{
				bgms[0]->play(true);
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
							//会話イベント
							if (EventType[i] == 4){
								if (HomeTalkBossNum[EventNum[i]] >= 0){
									//キャラ読み込み
									int chaNum = HomeTalkBossNum[EventNum[i]];
									//主役キャラと一致した場合
									for (int k = 0;k < leadingCharaNum.size();k++){
										if (chaNum == leadingCharaNum[k]){
											if (k == 0) chaNum = 0;
											else if (k == 1) chaNum = 2;
											else if (k == 2) chaNum = 4;
											else if (k == 3) chaNum = 5;
										}
									}
									ShopClothesColor = ClothesColor[CharaData[chaNum][7]];
									ShopSkinColor = SkinColor[CharaData[chaNum][8]];
									ShopLineColor = LineColor[CharaData[chaNum][9]];
									ShopEyeColor = EyeColor[CharaData[chaNum][10]];
								}
								SpeechEnd = 0;
								eventSpeechNum = EventNum[i];
								scenarioNum = i;
								break;
							}
						}
					}
					}
				}
			}
		}else{
			bgms[0]->play(true);
		}
	//別の国へ移動した場合
	}else if (stg->countryNum != nextCountry){
		//ＢＧＭ再読み込み
		if (bgms[0]) delete bgms[0];
		sprintf(fileChar, "Bgms/Stage%d.wav", nextCountry);
		sprintf(fileIntroChar, "Bgms/Stage%d.txt", nextCountry);
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		if (bgms[1]){
			delete bgms[1];
			bgms[1] = NULL;
		}
		latterAreaChangePoint = 1;		//てくのす亭あり
	}else if (bossOn && stg->countryNum == nextCountry){
		if (bgms[0]) delete bgms[0];
		sprintf(fileChar, "Bgms/Stage%d.wav", nextCountry);
		sprintf(fileIntroChar, "Bgms/Stage%d.txt", nextCountry);
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		if (bgms[1]){
			delete bgms[1];
			bgms[1] = NULL;
		}
		latterAreaChangePoint = 2;
	}else if (bossOn && stg->countryNum != nextCountry){
		if (bgms[0]) delete bgms[0];
		sprintf(fileChar, "Bgms/Stage%d.wav", nextCountry);
		sprintf(fileIntroChar, "Bgms/Stage%d.txt", nextCountry);
		bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
		if (bgms[1]){
			delete bgms[1];
			bgms[1] = NULL;
		}
		latterAreaChangePoint = 1;		//てくのす亭あり
	}else{
		latterAreaChangePoint = 2;
	}
	//台詞削除
	for (int i = 0;i < spchas.size();i++){
		if (spchas[i]){
			delete spchas[i];
			spchas[i] = NULL;
		}
	}
	for (int i = 0;i < spchal.size();i++){
		if (spchal[i]) delete spchal[i];
	}
	spchal.clear();
	if (nextCountry >= 0){
		//ステージデータの更新
		delete stg;
		bool specialOn = false;
		for (int i = 0;i < specialCountry.size();i++){
			if (specialCountry[i] == nextCountry && specialArea[i] == nextArea){
				if (mapProperty[i] == 0){
					specialOn = true;
				}else if (mapProperty[i] == 2){
					mapRndd = (int)(rand() * 2 / (1.0 + RAND_MAX));
					if (mapRndd == 0) specialOn = true;
				}
			}
		}
		stg = new Stage(nextCountry, nextArea, false, specialOn);
		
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
		menuX = 0;
		areachangeInitOn = true;
//		eventSwitch.clear();
//		eventOn.clear();
		bossAlive.clear();
		eventEscape = false;
	
		arc = true;
	}
}

void CScreenStage::latterAreaChange()
{
	//ステージ画像の更新
	//サーフェス表示
	if (DRAW_MODE == 0) hrs = main_Surface->GetDC(&hdcDirectX);

	DeleteDC(hdcBack);
	DeleteDC(hdcObject);
	DeleteDC(hdcObjectMask);
	ZeroMemory(&backbmp, sizeof(BITMAP));
	ZeroMemory(&objectbmp, sizeof(BITMAP));
	DeleteObject(hBackbmp);
	DeleteObject(hObjectbmp);
	DeleteObject(hObjectMaskbmp);
	//背景画像読み込み							
	if (!stg->specialOn) sprintf(fileChar, "Stages/Stage%d-%d.bmp", nextCountry, nextArea);
	else sprintf(fileChar, "Stages/Stage%d-%ds.bmp", nextCountry, nextArea);
	hDefaultbmp = (HBITMAP)LoadImage(
		NULL, fileChar, IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
	hdcDefault = CreateCompatibleDC(NULL);
	SelectObject(hdcDefault, hDefaultbmp);

	//拡大画像作成
//	bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//	bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//	hBackbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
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
	if (!stg->specialOn) sprintf(fileChar, "Stages/Stage%d-%d_Object.bmp", nextCountry, nextArea);
	else sprintf(fileChar, "Stages/Stage%d-%ds_Object.bmp", nextCountry, nextArea);
	hDefaultbmp = (HBITMAP)LoadImage(
		NULL, fileChar, IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);
	hdcDefault = CreateCompatibleDC(NULL);
	SelectObject(hdcDefault, hDefaultbmp);
	//拡大画像作成
//	bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//	bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//	hObjectbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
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
//	bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
//	bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
//	hObjectMaskbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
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
	
	//敵画像読み込み
	for (int i = 0;i < bdBoss.size();i++){
		delete bdBoss[i];
	}
	bdBoss.clear();
	for (int i = 0;i < bdFollower.size();i++){
		delete bdFollower[i];
	}
	bdFollower.clear();
	for (int i = 0;i < fm.size();i++){
		if (fm[i]->countryNum == nextCountry && fm[i]->areaNum == nextArea){
		}
	}

	if (DRAW_MODE == 0) main_Surface->ReleaseDC(hdcDirectX);

	//キャラの再配置
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->party <= 0 && chara[i]->status->weaponType < 2){
	//		chara[i]->status->takeStatus->holdStatus = NULL;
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
	vector<Chara*>::iterator it = chara.begin();
	int i = 0;
	while (it != chara.end()){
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
			chara.erase(it);
		}else{
			++it;                 // イテレータを１つ進める
			++i;
		}
	}
	//バー情報受け渡し
	for (int i = 0;i < chara.size();i++){
		chara[i]->Recieve(cs[stg->colorType]->hdcColoredConsum, cs.back()->hdcColoredConsum, consumbmp, dm->hdcDamage, dm->hdcDamageMask, dm->damagebmp);
	}
	//キャラ情報初期化
	for (int i = 0;i < chara.size();i++){
		chara[i]->AreachangeReset(stg->topographyWidth, stg->topographyDepth);
		if (chara[i]->status->party >= 1){
			stg->StandPointReset(chara[i]->status, nextPoint);
		}
	}
	//ＣＰＵの思考情報初期化
	for (int i = 0;i < coma.size();i++){
		coma[i]->AreachangeReset(stg);
		coma[i]->stcha = ststcha[stg->colorType];
	}
	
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
	
	Menu = 0;
	//ストーリーイベント処理
	if (stg->talkOn){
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
					//会話イベント
					if (EventType[i] == 2){
						for (int i = 0;i < chara.size();i++){
							if (chara[i]->status->party != 1){
								chara[i]->status->areachangeHide = true;
							}
						}
						if (bgms[0]) delete bgms[0];
						sprintf(fileChar, "Bgms/Boss%d.wav", EventTalk[EventNum[i]][1]);
						sprintf(fileIntroChar, "Bgms/Boss%d.txt", EventTalk[EventNum[i]][1]);
						bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
						Menu = 32;
						eventSpeechNum = EventNum[i];
						scenarioNum = i;
						guidanceOn = true;
						eventOn[i] = true;
						break;
					}
				}
			}
			}
		}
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

	countryNum = nextCountry;
	areaNum = nextArea;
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
	//３Ｄサウンドリスナー配置
	listenerX = 320.0;
	listenerY = (406.0 - (double)(stg->topographyDepth - 1) * 4.0 / 2.0) ;
	listenerZ = 0.0;
	pDSListener->SetPosition(listenerX / 40.0, listenerZ / 40.0, -listenerY / 40.0, DS3D_IMMEDIATE);	// 位置(0,0,0)
	pDSListener->SetVelocity(0, 0, 0, DS3D_IMMEDIATE);	// 速度(0,0,0)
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
	

	//ＢＧＭ再開
	bgms[0]->play(true);
	
	latterAreaChangePoint = 0;
	
}


//てくのす亭案内
void CScreenStage::TechteiGuide()
{
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
		// 描画開始
		g_pD3DDevice->BeginScene();
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}
	HBRUSH hbrush;
	hbrush = CreateSolidBrush(RGB(5, 5, 5));
	SelectObject(hdcSurface, hbrush);
	SelectObject(hdcSurface, GetStockObject(NULL_PEN));
	Rectangle(hdcSurface, 0, 0, 641, 481);
	DeleteObject(hbrush);

	for (int i = 0;i < playerNum;i++){
		if ((inpc[i]->x != 0 || inpc[i]->y != 0 || inpc[i]->punch != 0 || inpc[i]->kick != 0)
		 && TechteiCount > 22) TechteiSwitchOff = true;
		else if (TechteiCount <= 22) TechteiSwitchOff = false;
	}
	
	//てくのす亭アクション
	if (TechteiCount <= 22){
		TechteiFinishCount = 0;
		TechteiSpeakOn = false;
		BitBlt(hdcSurface, 472, 480 - TechteiCount * 4, 39 * 2, 37 * 2, hdcTechTeiMask, 39 * 2, 0, SRCPAINT);
		BitBlt(hdcSurface, 472, 480 - TechteiCount * 4, 39 * 2, 37 * 2, hdcTechTei, 39 * 2, 0, SRCAND);
	}else if (TechteiCount > 420 || TechteiSwitchOff){
		TechteiSwitchOff = true;
		BitBlt(hdcSurface, 472, 392 + TechteiFinishCount * 4, 39 * 2, 37 * 2, hdcTechTeiMask, 0, 0, SRCPAINT);
		BitBlt(hdcSurface, 472, 392 + TechteiFinishCount * 4, 39 * 2, 37 * 2, hdcTechTei, 0, 0, SRCAND);
		TechteiFinishCount++;
	}else if ((TechteiCount > 22 && TechteiCount <= 32) || (TechteiCount > 42 && TechteiCount <= 52)){
		BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTeiMask, 78 * 2, 0, SRCPAINT);
		BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTei, 78 * 2, 0, SRCAND);
	}else if ((TechteiCount > 32 && TechteiCount <= 42) || (TechteiCount > 52 && TechteiCount <= 62)){
		BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTeiMask, 0, 0, SRCPAINT);
		BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTei, 0, 0, SRCAND);
	}else if (TechteiCount > 62 && TechteiCount <= 70){
		BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTeiMask, 39 * 2, 0, SRCPAINT);
		BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTei, 39 * 2, 0, SRCAND);
	}else if ((TechteiCount - 70) % 12 < 6){
		BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTeiMask, 0, 0, SRCPAINT);
		BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTei, 0, 0, SRCAND);
	}else if ((TechteiCount - 70) % 12 >= 6){
		BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTeiMask, 39 * 2, 0, SRCPAINT);
		BitBlt(hdcSurface, 472, 392, 39 * 2, 37 * 2, hdcTechTei, 39 * 2, 0, SRCAND);
	}
	
	string str = spc[0]->speechString[0];
	int point = str.find("△△△△△△", 0);
	str.replace(point, 12, stg->CountryName);
	if (TechteiCount > 22 && !TechteiSwitchOff && !TechteiSpeakOn){
//		stcha[0]->Draw(hdcSurface, str, 96, 416);	
//		stcha[0]->Draw(hdcSurface, spc[0]->speechString[1], 96, 448);
		spchal.push_back(new SpeakChara(stcha[0], str, spc[0]->speechString[1]));
		techteiSound[0]->play(false);
		TechteiSpeakOn = true;	
	}
	
	//台詞描画
	vector<SpeakChara*>::iterator it = spchal.begin();
	int i = 0;
	while (it != spchal.end())  // 末尾要素まで
	{
		spchal[i]->LongSpeakDraw(hdcSurface, speakSpeed, menuX);
		if (TechteiSwitchOff){
			delete spchal[i];
			spchal.erase(it);
		}else{
			++it;                 // イテレータを１つ進める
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
	TechteiCount++;
	if (TechteiFinishCount > 22){
		latterAreaChangePoint = 2;
		TechteiCount = 0;
	}
}



// メイン
// 引数、戻値なし。
void CScreenStage::Main(void)
{
/*	if (aria[10]){
		strs = "\ST\AR\ss\3T\a\d\k\f\x\n\r\b";
		fo.open("Datas/log.txt", ios::binary);
		fo.write(strs.c_str(), strs.size());
		fo.close();
	}
*/	rand();
#ifdef	_DEBUG
	// E キーでスタート/ストップの切り替え
	// Q キーで 1 フレームずつ進ませる
	static bool b = true;
	if(::GetAsyncKeyState('E') & 0x0001)
		b ^= 1;
	if(b || ::GetAsyncKeyState('Q') & 0x0001)
#endif	// _DEBUG
	{
	if(g_pFormat->IsActive()){
	for (int i = 0;i < inpc.size();i++){
		if (JoystickPlace[i] >= 0){
			inpc[i]->x = JoystickButton(KeyPlace[i][3], 0, JoystickPlace[i]) - JoystickButton(KeyPlace[i][2], 0, JoystickPlace[i]);			// 左右の位置情報を取得
			inpc[i]->xPush = JoystickButton(KeyPlace[i][3], 1, JoystickPlace[i]) - JoystickButton(KeyPlace[i][2], 1, JoystickPlace[i]);			// 左右の位置情報を取得
			inpc[i]->xPull = JoystickButton(KeyPlace[i][3], 2, JoystickPlace[i]) - JoystickButton(KeyPlace[i][2], 2, JoystickPlace[i]);			// 左右の位置情報を取得
			inpc[i]->y = JoystickButton(KeyPlace[i][1], 0, JoystickPlace[i]) - JoystickButton(KeyPlace[i][0], 0, JoystickPlace[i]);			// 上下の位置情報を取得
			inpc[i]->yPush = JoystickButton(KeyPlace[i][1], 1, JoystickPlace[i]) - JoystickButton(KeyPlace[i][0], 1, JoystickPlace[i]);			// 上下の位置情報を取得
			inpc[i]->yPull = JoystickButton(KeyPlace[i][1], 2, JoystickPlace[i]) - JoystickButton(KeyPlace[i][0], 2, JoystickPlace[i]);			// 上下の位置情報を取得
			inpc[i]->select = JoystickButton(KeyPlace[i][4], 0, JoystickPlace[i]);									// セレクト情報を取得
			inpc[i]->selectPush = JoystickButton(KeyPlace[i][4], 1, JoystickPlace[i]);									// セレクト情報を取得
			inpc[i]->selectPull = JoystickButton(KeyPlace[i][4], 2, JoystickPlace[i]);									// セレクト情報を取得
			inpc[i]->start = JoystickButton(KeyPlace[i][5], 0, JoystickPlace[i]);									// スタート情報を取得
			inpc[i]->startPush = JoystickButton(KeyPlace[i][5], 1, JoystickPlace[i]);									// スタート情報を取得
			inpc[i]->startPull = JoystickButton(KeyPlace[i][5], 2, JoystickPlace[i]);									// スタート情報を取得
			inpc[i]->kick = JoystickButton(KeyPlace[i][6], 0, JoystickPlace[i]) + JoystickButton(KeyPlace[i][8], 0, JoystickPlace[i]);								// キック情報を取得
			inpc[i]->kickPush = JoystickButton(KeyPlace[i][6], 1, JoystickPlace[i]) + JoystickButton(KeyPlace[i][8], 1, JoystickPlace[i]);								// キック情報を取得
			inpc[i]->kickPull = JoystickButton(KeyPlace[i][6], 2, JoystickPlace[i]) + JoystickButton(KeyPlace[i][8], 2, JoystickPlace[i]);								// キック情報を取得
			inpc[i]->punch = JoystickButton(KeyPlace[i][7], 0, JoystickPlace[i]) + JoystickButton(KeyPlace[i][8], 0, JoystickPlace[i]);									// パンチ情報を取得
			inpc[i]->punchPush = JoystickButton(KeyPlace[i][7], 1, JoystickPlace[i]) + JoystickButton(KeyPlace[i][8], 1, JoystickPlace[i]);									// パンチ情報を取得
			inpc[i]->punchPull = JoystickButton(KeyPlace[i][7], 2, JoystickPlace[i]) + JoystickButton(KeyPlace[i][8], 2, JoystickPlace[i]);									// パンチ情報を取得
		}else{
			inpc[i]->x = KeyboardButton(KeyPlace[i][3], 0) - KeyboardButton(KeyPlace[i][2], 0);			// 左右の位置情報を取得
			inpc[i]->xPush = KeyboardButton(KeyPlace[i][3], 1) - KeyboardButton(KeyPlace[i][2], 1);			// 左右の位置情報を取得
			inpc[i]->xPull = KeyboardButton(KeyPlace[i][3], 2) - KeyboardButton(KeyPlace[i][2], 2);			// 左右の位置情報を取得
			inpc[i]->y = KeyboardButton(KeyPlace[i][1], 0) - KeyboardButton(KeyPlace[i][0], 0);			// 上下の位置情報を取得
			inpc[i]->yPush = KeyboardButton(KeyPlace[i][1], 1) - KeyboardButton(KeyPlace[i][0], 1);			// 上下の位置情報を取得
			inpc[i]->yPull = KeyboardButton(KeyPlace[i][1], 2) - KeyboardButton(KeyPlace[i][0], 2);			// 上下の位置情報を取得
			inpc[i]->select = KeyboardButton(KeyPlace[i][4], 0);									// セレクト情報を取得
			inpc[i]->selectPush = KeyboardButton(KeyPlace[i][4], 1);									// セレクト情報を取得
			inpc[i]->selectPull = KeyboardButton(KeyPlace[i][4], 2);									// セレクト情報を取得
			inpc[i]->start = KeyboardButton(KeyPlace[i][5], 0);									// スタート情報を取得
			inpc[i]->startPush = KeyboardButton(KeyPlace[i][5], 1);									// スタート情報を取得
			inpc[i]->startPull = KeyboardButton(KeyPlace[i][5], 2);									// スタート情報を取得
			inpc[i]->kick = KeyboardButton(KeyPlace[i][6], 0) + KeyboardButton(KeyPlace[i][8], 0);								// キック情報を取得
			inpc[i]->kickPush = KeyboardButton(KeyPlace[i][6], 1) + KeyboardButton(KeyPlace[i][8], 1);								// キック情報を取得
			inpc[i]->kickPull = KeyboardButton(KeyPlace[i][6], 2) + KeyboardButton(KeyPlace[i][8], 2);								// キック情報を取得
			inpc[i]->punch = KeyboardButton(KeyPlace[i][7], 0) + KeyboardButton(KeyPlace[i][8], 0);									// パンチ情報を取得
			inpc[i]->punchPush = KeyboardButton(KeyPlace[i][7], 1) + KeyboardButton(KeyPlace[i][8], 1);									// パンチ情報を取得
			inpc[i]->punchPull = KeyboardButton(KeyPlace[i][7], 2) + KeyboardButton(KeyPlace[i][8], 2);
		}
	}



	for (int i = 0;i < 12;i++){
		if (!aria[i] && keyinp->kbPush[59 + i]) aria[i] = true;
		else if (aria[i] && keyinp->kbPush[59 + i]) aria[i] = false;
	}
	for (int i = 10;i < 12;i++){
		if (!aria[i] && keyinp->kbPush[77 + i]) aria[i] = true;
		else if (aria[i] && keyinp->kbPush[77 + i]) aria[i] = false;
	}
#ifdef	_DEBUG
	if (keyinp->kbPush[14] && !fm.empty()){
		Menu = 1;
		rnd = (int)(rand() * fm.size() / (1.0 + RAND_MAX));
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->party > 0){
				chara[i]->status->areachangeOn = true;
				chara[i]->status->areachangeCountry = fm[rnd]->countryNum;
				chara[i]->status->areachangeArea = fm[rnd]->areaNum;
				chara[i]->status->areachangePoint = 0;
			}
		}
	}
	if (keyinp->kbPush[157] && !fm.empty()){
		rnd = (int)(rand() * fm.size() / (1.0 + RAND_MAX));
		fm[rnd]->countryNum = countryNum;
		fm[rnd]->areaNum = areaNum;
		//敵画像読み込み
		if (DRAW_MODE == 0) hrs = main_Surface->GetDC(&hdcDirectX);
		if (DRAW_MODE == 0) main_Surface->ReleaseDC(hdcDirectX);
	}
#endif	// _DEBUG
/*		if (aria[11]){
			inpc[0]->kickPush = 1;
		}
*/
//	if (aria[10]) enemyStatusOn = true;
	if (aria[10]){
#ifdef	_DEBUG
		Testmode();
#endif	// _DEBUG
	}else{

	for (int i = 0;i < speakCount.size();i++){
		if (speakCount[i] > 0) speakCount[i]--;
	}
	int selectPush = 0;
	int startPush = 0;
	if (Menu == 0 || Menu == 2){
		if (!duelOn || battleOn){
			for (int i = 0;i < playerNum;i++){
				if (inpc[i]->selectPush > 0){
					selectPush = 1;
				}
				if (inpc[i]->startPush > 0){
					startPush = 1;
				}
			}
		}else{
			for (int i = 0;i < inpc.size();i++){
				if (inpc[i]->selectPush > 0){
					selectPush = 1;
				}
				if (inpc[i]->startPush > 0){
					startPush = 1;
				}
			}
		}
	}
	if (startPush){
		if (Menu == 0){
			Menu = 2;
			cursorPoint = 0;
			cursorLevel = false;
			cursorCount = 0;
			tradeFlow = 0;
			sound[22]->play(false);
			bgms[0]->stop();
			if (spchas[0]) delete spchas[0];
			spchas[0] = NULL;
			if (bgms[1]) bgms[1]->stop();
		}else if (Menu == 2){
			Menu = 0;
			if (!bossOn) bgms[0]->play(true);
			else bgms[1]->play(true);
		}
	}
	
	//リセット
	if (keyinp->kbPush[59]){
		Menu = -1;
		cursorCount = 0;
		menuCursorX = 0;
		menuCursorY = 0;
		if (bgms[0]){
			bgms[0]->stop();
			delete bgms[0];
			bgms[0] = NULL;
		}
		if (bgms[1]){
			bgms[1]->stop();
			delete bgms[1];
			bgms[1] = NULL;
		}
		for (int i = 0;i < fm.size();i++){
			delete fm[i];
		}
		fm.clear();
		for (int i = 0;i < coma.size();i++){
			delete coma[i];
			for (int j = 0;j < partyComa.size();j++){
				if (partyComa[j] == coma[i]) partyComa[j] = NULL;
			}
		}
		coma.clear();
		for (int i = 0;i < BattleOutComa.size();i++){
			delete BattleOutComa[i];
			for (int j = 0;j < partyComa.size();j++){
				if (partyComa[j] == BattleOutComa[i]) partyComa[j] = NULL;
			}
		}
		BattleOutComa.clear();
		for (int i = 0;i < partyComa.size();i++){
			if (partyComa[i]) delete partyComa[i];
		}
		partyComa.clear();
		for (int i = 0;i < outComa.size();i++){
			if (outComa[i]) delete outComa[i];
		}
		outComa.clear();
		for (int i = 0;i < chara.size();i++){
			delete chara[i];
			for (int j = 0;j < partyChara.size();j++){
				if (partyChara[j] == chara[i]){
					for (int k = 0;k < partyStatus.size();k++){
						if (partyStatus[k] == partyChara[j]->status->partyStatus) partyStatus[k] = NULL;
					}
					partyChara[j] = NULL;
				}
			}
		}
		chara.clear();
		for (int i = 0;i < BattleOutChara.size();i++){
			delete BattleOutChara[i];
			for (int j = 0;j < partyChara.size();j++){
				if (partyChara[j] == BattleOutChara[i]){
					for (int k = 0;k < partyStatus.size();k++){
						if (partyStatus[k] == partyChara[j]->status->partyStatus) partyStatus[k] = NULL;
					}
					partyChara[j] = NULL;
				}
			}
		}
		BattleOutChara.clear();
		for (int i = 0;i < partyChara.size();i++){
			if (partyChara[i]){
				for (int j = 0;j < partyStatus.size();j++){
					if (partyStatus[j] == partyChara[i]->status->partyStatus) partyStatus[j] = NULL;
				}
				delete partyChara[i];
			}
		}
		partyChara.clear();
		for (int i = 0;i < outChara.size();i++){
			if (outChara[i]) delete outChara[i];
		}
		outChara.clear();
		for (int i = 0;i < partyStatus.size();i++){
			if (partyStatus[i]) delete partyStatus[i];
		}
		partyStatus.clear();
		for (int i = 0;i < supportingChara.size();i++){
			delete supportingChara[i];
		}
		supportingChara.clear();
		delete bk;
		bk = NULL;
		if (BattleOutBk){
			delete BattleOutBk;
			BattleOutBk = NULL;
		}

		playerNum = 1;
		COMNum = 0;
		playerNumOn = false;
		COMNumOn = false;
		charaSelectOn = false;
		partyHitOn = false;
		nowChara.clear();
		menuX = 0;
		menuScreenX = 0;
		backX = 0.0;
		//水流
		accelType = 2;
		accelCount = 0;
		influence = 1;
		difficulty = 3;
		//ステージ
		countryNum = 0;
		areaNum = 0;
		//台詞速度
		speakSpeed = 2;
		weaponMaxNum = 6;
		enemyAppear = 4;
		secondFollower = 1;
		partyHit = false;
		enemyHit = false;
		enemyStatusOn = false;
		
		leadingCharaNum[0] = 0;
		leadingCharaNum[1] = 2;
		leadingCharaNum[2] = 4;
		leadingCharaNum[3] = 5;
		
		topographyZ = 0.0;

		nextCountry = 0;
		nextArea = 0;
		nextPoint = 0;
		
		TechteiCount = 0;
		latterAreaChangePoint = 0;
		cursorPoint = 0;
		cursorLevel = false;
		cursorCount = 0;
		showChara = 0;
		flashCount = 0;
		mineCount = 0;
		pageNumX = 0;
		pageNumY = 0;
		menuCursorX = 0;
		menuCursorY = 0;
		for (int i = 0;i < 8;i++){
			//セーブデータ読み込み
			sprintf(fileChar, "Datas/Save%d.txt", i);
			fi.open(fileChar);
			if (fi){
				menuCursorY = 1;
				fi.close();
			}
		}
		mapcharaCount = 0;
		playerOn = false;
		mainCharaCursor.clear();
		defaultCharaCursor.clear();
		mainCharaX.clear();
		mainCharaMove.clear();
		mainCharaDirec.clear();
		mainTakeWeaponType.clear();
		mainSelectWeapon.clear();
		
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
		indicationX = 0;
		indicationPage = 0;
		guidanceOn = true;
		saveCursor = 0;
		saveOn = false;
		enemyMapX.clear(), enemyMapY.clear();
		moveEnemyMapX.clear(), moveEnemyMapY.clear();
		enemyGapMapX.clear();
		mapRnd.clear();
		areachangeInitOn = false;
		targetOperations.clear();
		styleOperations.clear();
		speedOperations.clear();
		weaponOperations.clear();
		namePoint = 0;
		nowCharaNum = 0;
		nextChara = 0;
		nowCharaX = 0;
		nowCharaState = 0;
		nowCharaCount = 0;
		eventSwitch.clear();
		eventOn.clear();
		bossAlive.clear();
		scenarioNum = 0;
		eventSpeechNum = 0;
		eventTime = 0;
		timeEvent.clear();
		eventEscape = false;
		gambleOn = false;
		sankichileaveOn = false;
		endingOn = false;
		endingCount = 0;
		telopCount = 0;
		trueEndingOn = false;
		consistentDifficulty = 6;
		solitaryOn = true;
		statusLimit = false;
		wonderfulCount = 0;
		xPushCount = 0;
		yPushCount = 0;
		duelNum = 0;
		if (tempEquipStatus){
			delete tempEquipStatus;
			tempEquipStatus = NULL;
		}
		duelRndOn = false;
		duelStage = 0;
		duelOn = false;
		duelWait = 0;
		duelStageOn = false;
		duelType = 0;
		duelFrequency = 0;
		duelFamily = 0;
		duelPoint.clear();
		duelNowFrequency = 0;
		duelFrame = 0;
		duelSecond = 0;
		duelMinute = 0;
		duelTotalFrame = 0;
		duelTotalSecond = 0;
		duelTotalMinute = 0;
		duelPlayer.clear();
		systemTime = 0;
		attackBalance = 2;
		guardBalance = 2;
		hardnessBalance = 2;
		specialLearning = true;
		girlChaNum = 0;
		
		joinGamble.clear();
		inputTipNum.clear();
		betOn.clear();
		betNum.clear();
		oddeven.clear();
		selectCard.clear();
		specialCountry.clear();
		specialArea.clear();
		mapProperty.clear();
		pastFamily.clear();
		SaveDataOn.clear();
		nameSaveData.clear();
		totalSaveData.clear();
		useSaveData.clear();
		duelMainChaNum.clear();
		duelMainChaOn.clear();
		duelFamilyNum.clear();
		duelFamilyOn.clear();
		duelImportChaOn.clear();
		duelCharaImportData.clear();
		duelCharaImportDataName.clear();
		duelSpecialImportData.clear();
		duelPlayerImportData.clear();
		duelPlayerItemImportData.clear();
		duelPlayerEquipmentImportData.clear();
		duelTeam.clear();
		duelSelectChaNum.clear();
		duelBringWeapon.clear();
		CharaSaveData.clear();
		CharaSaveDataName.clear();
		SpecialSaveDataSet.clear();
		SpecialSaveData.clear();
		UnuseSaveDataSet.clear();
		UnuseSaveData.clear();
		OutCharaSaveData.clear();
		OutCharaSaveDataName.clear();
		OutSpecialSaveDataSet.clear();
		OutSpecialSaveData.clear();
		OutUnuseSaveDataSet.clear();
		OutUnuseSaveData.clear();
		EfficacySaveDataSet = "";
		EfficacySaveData.clear();
		UnuseEfficacySaveDataSet = "";
		UnuseEfficacySaveData.clear();
		PlayerSaveData.clear();
		PlayerItemSaveDataSet.clear();
		PlayerItemSaveData.clear();
		PlayerEquipmentSaveDataSet.clear();
		PlayerEquipmentSaveData.clear();
		PlayerPutItemSaveDataSet.clear();
		PlayerPutItemSaveData.clear();
		EstablishSaveData.clear();
		AreaSaveData.clear();
		EventSaveDataSet.clear();
		EventSwitchSaveData.clear();
		EventOnSaveData.clear();
		FamilyNumSaveData.clear();
		EventSaveData.clear();
		ChangeCountrySaveData.clear();
		ChangeAreaSaveData.clear();
		MapPropertySaveData.clear();
		CharaChangeSaveData.clear();
		ExpandEventSaveData.clear();
		BattleCharaNum.clear();
		BattleBossOn.clear();
		BattleMagnification.clear();
		battleBossMaxNum = 0;
		battleBetList.clear();
		battleBetMoney.clear();
		battleStageNum = 0;
		battleHallOn = false;
		BattleQuinella.clear();
		battleTipsterNum = 4;
		battleNowTipster = 0;
		battleOkotoOn = false;
		BattleExpectType.clear();
		BattleFavoriteNum.clear();
		battleOn = false;
		battleDrawOn = false;
		BattleCorrectOn.clear();

		for (int i = 2;i < techteiSound.size();i++){
			if (techteiSound[i]) delete techteiSound[i];
			techteiSound[i] = NULL;
		}
		for (int i = 36;i < speechSound.size();i++){
			if (speechSound[i]) delete speechSound[i];
			speechSound[i] = NULL;
		}
		for (int i = 0;i < eventSound.size();i++){
			if (eventSound[i]) delete eventSound[i];
			eventSound[i] = NULL;
		}
		for (int i = 0;i < spchas.size();i++){
			if (spchas[i]){
				delete spchas[i];
				spchas[i] = NULL;
			}
		}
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
		
		for (int i = 0;i < bdParty.size();i++){
			delete bdParty[i];
		}
		bdParty.clear();
		for (int i = 0;i < bdNeutral.size();i++){
			delete bdNeutral[i];
		}
		bdNeutral.clear();
		for (int i = 0;i < bdBoss.size();i++){
			delete bdBoss[i];
		}
		bdBoss.clear();
		for (int i = 0;i < bdFollower.size();i++){
			delete bdFollower[i];
		}
		bdFollower.clear();

		DeleteObject(hFont);
		hFont = CreateFont(
			0,    //フォント高さ
			0,                    //文字幅
			0,                    //テキストの角度
			0,                    //ベースラインとｘ軸との角度
			FW_REGULAR,            //フォントの重さ（太さ）
			FALSE,                //イタリック体
			FALSE,                //アンダーライン
			FALSE,                //打ち消し線
			SHIFTJIS_CHARSET,    //文字セット
			OUT_DEFAULT_PRECIS,    //出力精度
			CLIP_DEFAULT_PRECIS,//クリッピング精度
			PROOF_QUALITY,        //出力品質
			FIXED_PITCH | FF_MODERN,//ピッチとファミリー
			NULL
		);    //書体名
		SelectObject(hdcSurface, hFont);
		SetBkMode(hdcSurface, TRANSPARENT);
		
		//ステージ画像の更新
		//サーフェス表示
//		hrs = main_Surface->GetDC(&hdcSurface);
		DeleteDC(hdcBack);
		DeleteDC(hdcObject);
		DeleteDC(hdcThisScreen);
		ZeroMemory(&backbmp, sizeof(BITMAP));
		ZeroMemory(&objectbmp, sizeof(BITMAP));
		ZeroMemory(&thisScreenbmp, sizeof(BITMAP));
		DeleteObject(hBackbmp);
		DeleteObject(hObjectbmp);
		DeleteObject(hThisScreenbmp);
		DeleteDC(hdcObjectMask);
		DeleteObject(hObjectMaskbmp);
		DeleteDC(hdcMapFam);
		ZeroMemory(&mapfambmp, sizeof(BITMAP));
		DeleteObject(hMapFambmp);
		DeleteDC(hdcDuelChara);
		ZeroMemory(&duelcharabmp, sizeof(BITMAP));
		DeleteObject(hDuelCharabmp);
		DeleteDC(hdcBattleBack);
		DeleteDC(hdcBattleObject);
		ZeroMemory(&battleBackbmp, sizeof(BITMAP));
		ZeroMemory(&battleObjectbmp, sizeof(BITMAP));
		DeleteObject(hBattleBackbmp);
		DeleteObject(hBattleObjectbmp);
		DeleteDC(hdcBattleObjectMask);
		DeleteObject(hBattleObjectMaskbmp);
		DeleteDC(hdcDefault);
		DeleteObject(hDefaultbmp);
		ZeroMemory(&defaultbmp, sizeof(BITMAP));
		listenerX = 0.0;
		listenerY = 0.0;
		listenerZ = 0.0;
		pDSListener->SetPosition(listenerX / 40.0, listenerZ / 40.0, -listenerY / 40.0, DS3D_IMMEDIATE);	// 位置(0,0,0)
		pDSListener->SetVelocity(0, 0, 0, DS3D_IMMEDIATE);	// 速度(0,0,0)
	}


	nowwallsearch = false;	//重いので同時には処理しない
	//通常アクション処理
	if (Menu == 0){
		if (duelOn){
			if (duelWait == 63){
				if (bgms[0]) bgms[0]->play(true);
				Move();
			}else if (duelWait == 32){
				sound[65]->play(false);
			}else if (duelWait <= 0){
				Move();
			}
		}else{
			Move();
		}
		if (menuX < 0) menuX += 16;
		MainDraw();
	//タイトルメニュー処理
	}else if (Menu == -1){
		TitleMenu();
	//キャラ選択処理
	}else if (Menu == -2){
		CharaSelect();
	//キーコンフィグ処理
	}else if (Menu == -3){
		KeyConfig();
	//コンティニュー処理
	}else if (Menu == -4){
		Continue();
	//オープニング処理
	}else if (Menu == -5){
		Opening();
	//エンディング処理
	}else if (Menu == -6){
		if (endingCount > 6) NoDraw();
		else if (endingCount > 0) MainDraw();
		else Ending();
	//勝ち抜き果し合い処理
	}else if (Menu == -7){
		DuelMode();
	//果し合い再選択処理
	}else if (Menu == -8){
		MainDraw();
		if (duelWait <= 0) DuelReselect();
	//エディット
	}else if (Menu == -9){
		Edit();
	//エリアチェンジ処理
	}else if (Menu == 1){
		if (latterAreaChangePoint == 0){
			if (!mainCharaNum.empty()){
				rnd = (int)(rand() * mainCharaNum.size() / (1.0 + RAND_MAX));
			//	status->turn = (int)(status->rnd * 4.0 / (1.0 + RAND_MAX));
				AreaChange(mainCharaNum[rnd]);
			}else{
				AreaChange(1);
			}
			NoDraw();
		}else if (latterAreaChangePoint == 1){
			TechteiGuide();
		}else if (latterAreaChangePoint == 2){
			latterAreaChange();
//			Menu = 0;
			NoDraw();
		}
	//スタートメニュー処理
	}else if (Menu == 2){
		showChara = 0;
		menuScreenX = 0;
		pageNumX = 0;
		pageNumY = 0;
		if (!duelOn){
			menuCursorX = 0;
			menuCursorY = 0;
		}
//		tradeFlow = 0;
		if (menuX > -640) menuX -= 16;
		if (!duelOn || battleOn) StartMenu();
		MainDraw();
	//持ち物表示
	}else if (Menu == 3){
		if (menuX > -640) menuX -= 16;
		ItemShow();
	//ステータス表示
	}else if (Menu == 4){
		if (menuX > -640) menuX -= 16;
		StatusShow();
	//割り振り表示
	}else if (Menu == 5){
		if (menuX > -640) menuX -= 16;
		DivideShow();
	//必殺技表示
	}else if (Menu == 6){
		if (menuX > -640) menuX -= 16;
		SpecialShow();
	//設定表示
	}else if (Menu == 7){
		if (menuX > -640) menuX -= 16;
		EfficacyShow();
	//記録表示
	}else if (Menu == 8){
		if (menuX > -640) menuX -= 16;
		SaveShow();
	//作戦表示
	}else if (Menu == 9){
		if (menuX > -640) menuX -= 16;
		OperationsShow();
	//設定表示
	}else if (Menu == 10){
		if (menuX > -640) menuX -= 16;
		EstablishShow();
	//ゲームモード表示
	}else if (Menu == 11){
		if (menuX > -640) menuX -= 16;
		GamemodeShow();
	//敵復活表示
	}else if (Menu == 12){
		if (menuX > -640) menuX -= 16;
		EnemyRevivalShow();
	//マップ表示
	}else if (Menu == 20){
		if (menuX > -640) menuX -= 16;
		MapShow();
	//名前入力表示
	}else if (Menu == 21){
		NamingShow();
	//ボスセリフ処理
	}else if (Menu == 30){
		BossSpeech();
		if (menuX < 0) menuX += 16;
		MainDraw();
	//質問セリフ処理
	}else if (Menu == 31){
		QuestionSpeech();
		if (menuX < 0) menuX += 16;
		MainDraw();
	//会話イベント処理
	}else if (Menu == 32){
		EventSpeech();
		if (menuX < 0) menuX += 16;
		MainDraw();
	//ショップ処理
	}else if (Menu == 50){
		Shop();
	//仲間入れ替え
	}else if (Menu == 51){
		CharaChange();
	//武器持ち出し
	}else if (Menu == 52){
		WeaponTake();
	//格闘場
	}else if (Menu == 53){
		BattleGamble();
	}
	if (endingCount > 0) endingCount--;
	if (duelWait > 0) duelWait--;
	if (bossOn && !duelOn && (Menu == 0 || Menu == 30 || Menu == 31 || Menu == 32)){
		if (bgms[1]) bgms[1]->loop();
	}else if (Menu != 2){
		if (bgms[0]) bgms[0]->loop();
	}
	
	}
	}
	}
	Draw();
}

//スタートメニュー処理
void CScreenStage::StartMenu(void)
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
		if (battleOn){
			//格闘終了確認
			if (tradeFlow == 1){
				str1 = "ゆずね「";
				str2 = "";
				str1.append(spc[3]->speechString[132]);
				SpeechMake(str1, str2, "ゆずね", str);
				str2 = "　　　　　　　はい　　　　　　　　　　いいえ";
				spchaq.push_back(new SpeakChara(ststcha[stg->colorType], str1, str2));
			}
		}
		speakCount[0] = 500 / (speakSpeed + 1);
		guidanceOn = false;
	}
	//キー入力
	bool inputEnd = false;
	int xPush = 0;
	int yPush = 0;
	int punchPush = 0;
	int kickPush = 0;
	int selectPush = 0;
	int startPush = 0;
	if (menuX < -320){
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
	}
	if (cursorCount >= 32) cursorCount = 0;
	else if (menuX == -640) cursorCount++;
	if (!battleOn){
		if (xPush > 0){
			cursorPoint++;
		}else if (xPush < 0){
			cursorPoint--;
		}else if (yPush > 0){
			cursorLevel = true;
		}else if (yPush < 0){
			cursorLevel = false;
		}
		if (cursorPoint < 0) cursorPoint = 0;
		else if (cursorPoint > 4) cursorPoint = 4;
		if (xPush != 0 || yPush != 0) sound[23]->play(false);
		if (punchPush > 0){
			if (bgms[1]) bgms[1]->resetstop();
			cursorCount = 0;
			if (spchal.empty()){
				for (int i = 0;i < spchas.size();i++){
					if (spchas[i]){
						delete spchas[i];
						spchas[i] = NULL;
					}
				}
			}
			if (cursorPoint == 0 && !cursorLevel){	//持ち物表示
				Menu = 3;
				guidanceOn = true;
				for (int i = 0;i < spchas.size();i++){
					if (spchas[i]){
						delete spchas[i];
						spchas[i] = NULL;
					}
				}
				for (int i = 0;i < playerNum;i++){
					if (inpc[i]->punchPush > 0) pageNumX = i;
				}
				//ＢＧＭ再読み込み
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Menu.wav");
				sprintf(fileIntroChar, "Bgms/Menu.txt");
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				bgms[0]->play(true);
			}else if (cursorPoint == 1 && !cursorLevel){	//ステータス表示
				Menu = 4;
				statusDown.resize(playerNum + COMNum);
				for (int i = 0;i < statusDown.size();i++){
					for (int j = 0;j < 10;j++){
						statusDown[i].push_back(0);
					}
				}
				for (int i = 0;i < playerNum;i++){
					if (inpc[i]->punchPush > 0) pageNumX = i;
				}
				//ＢＧＭ再読み込み
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Menu.wav");
				sprintf(fileIntroChar, "Bgms/Menu.txt");
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				bgms[0]->play(true);
			}else if (cursorPoint == 2 && !cursorLevel){	//割り振り表示
				Menu = 5;
				for (int i = 0;i < playerNum;i++){
					if (inpc[i]->punchPush > 0) pageNumX = i;
				}
				//ＢＧＭ再読み込み
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Menu.wav");
				sprintf(fileIntroChar, "Bgms/Menu.txt");
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				bgms[0]->play(true);
			}else if (cursorPoint == 3 && !cursorLevel){	//必殺技表示
				Menu = 6;
				for (int i = 0;i < playerNum;i++){
					if (inpc[i]->punchPush > 0) pageNumX = i;
				}
				//ＢＧＭ再読み込み
				delete bgms[0];
				sprintf(fileChar, "Bgms/Menu.wav");
				sprintf(fileIntroChar, "Bgms/Menu.txt");
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				bgms[0]->play(true);
			}else if (cursorPoint == 4 && !cursorLevel){	//効果表示
				Menu = 7;
				//ＢＧＭ再読み込み
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Menu.wav");
				sprintf(fileIntroChar, "Bgms/Menu.txt");
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				bgms[0]->play(true);
			}else if (cursorPoint == 0 && cursorLevel){	//記録表示
				Menu = 8;
				tradeFlow = 0;
				menuCursorY = 1;
				guidanceOn = true;
				rnd = (int)(rand() * 8 / (1.0 + RAND_MAX));
				//ＢＧＭ再読み込み
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Menu.wav");
				sprintf(fileIntroChar, "Bgms/Menu.txt");
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				bgms[0]->play(true);
			}else if (cursorPoint == 1 && cursorLevel){	//作戦表示
				Menu = 9;
				menuCursorY = 0;
				guidanceOn = true;
				for (int i = 0;i < playerNum;i++){
					if (inpc[i]->punchPush > 0) pageNumX = i;
				}
				//ＢＧＭ再読み込み
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Menu.wav");
				sprintf(fileIntroChar, "Bgms/Menu.txt");
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				bgms[0]->play(true);
			}else if (cursorPoint == 2 && cursorLevel){	//設定表示
				Menu = 10;
				//ＢＧＭ再読み込み
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Menu.wav");
				sprintf(fileIntroChar, "Bgms/Menu.txt");
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				bgms[0]->play(true);
			}else if (cursorPoint == 3 && cursorLevel){	//ゲームモード表示
				Menu = 11;
				charaInitOn = true;
				//ＢＧＭ再読み込み
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Menu.wav");
				sprintf(fileIntroChar, "Bgms/Menu.txt");
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				bgms[0]->play(true);
			}else if (cursorPoint == 4 && cursorLevel && specialEfficacy[4] == 2){	//敵一家表示
				Menu = 12;
				charaInitOn = true;
				//ＢＧＭ再読み込み
				if (bgms[0]) delete bgms[0];
				sprintf(fileChar, "Bgms/Menu.wav");
				sprintf(fileIntroChar, "Bgms/Menu.txt");
				bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
				bgms[0]->play(true);
			}
		}else if (kickPush > 0){	//マップ表示
			if (bgms[1]) bgms[1]->resetstop();
			mapcharaCount = 0;
			enemyMapX.clear(), enemyMapY.clear();
			moveEnemyMapX.clear(), moveEnemyMapY.clear();
			enemyGapMapX.clear();
			Menu = 20;
			guidanceOn = true;
			//ＢＧＭ再読み込み
			if (bgms[0]) delete bgms[0];
			sprintf(fileChar, "Bgms/Map.wav");
			sprintf(fileIntroChar, "Bgms/Map.txt");
			bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
			bgms[0]->play(true);
		}
		if (specialEfficacy[7] == 2) statusLimit = true;
	}else{
		if (cursorPoint == 0 && !cursorLevel){	//格闘終了
			if (tradeFlow == 0){	//格闘終了
				for (int i = 0;i < playerNum;i++){
					if (inpc[i]->punchPush > 0) tradeTurn = i;
				}
				if (punchPush > 0){
					guidanceOn = true;
					tradeFlow = 1;
					sound[23]->play(false);
				}
			}else if (tradeFlow == 1){	//格闘終了確認
				if (xPush > 0) menuCursorX++;
				else if (xPush < 0) menuCursorX--;
				if (menuCursorX > 1) menuCursorX--;
				else if (menuCursorX < 0) menuCursorX++;
				if (kickPush > 0 || (punchPush > 0 && menuCursorX == 1)){
					guidanceOn = true;
					tradeFlow = 0;
					menuCursorX = 0;
				}else if (punchPush > 0 && menuCursorX == 0){
					Menu = 53;
					tradeFlow = 20;
					guidanceOn = true;
					if (bgms[0]) delete bgms[0];
					sprintf(fileChar, "Bgms/Opening.wav");
					sprintf(fileIntroChar, "Bgms/Opening.txt");
					bgms[0] = new Sound(fileChar, fileIntroChar, pDSDatas, true, arc);
					if (bgms[1]) bgms[1]->resetstop();
					bgms[0]->play(true);
					menuX = 0;
					subcharaMove = 0;
					subcharaCount = 0;
					menuCursorX = 0;
					menuCursorY = 0;
					tradeTurn = 0;
				}
			}
		}
	}
}

// 描画
// 引数、戻値なし。
void CScreenStage::MainDraw(void)
{
	
	orderY.clear();
//	interiorY.clear();
	orderYChara.clear();
	holdYChara.clear();
//	interiorYChara.clear();
//	thisY.clear();
	thisYChara.clear();
	restYChara.clear();
//	orderZ.clear();
//	orderZChara.clear();
//	orderZY.clear();
//	orderZYChara.clear();
	check.clear();
	
	if (DRAW_MODE == 0){
		// 画面クリア
		g_pD3DDevice->Clear(0, NULL, g_pFormat->GetFlags(), D3DCOLOR_XRGB(200, 0, 0), 1.0, 0);
	
		// 描画開始
		g_pD3DDevice->BeginScene();
	
		//サーフェス表示
		hrs = main_Surface->GetDC(&hdcDirectX);
	}
	
	//閃光描画判定
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->flashOn){
			flashCount = 19;
		}else if (chara[i]->status->mineOn){
			mineCount = 10;
			chara[i]->status->mineOn = false;
		}
	}

	//背景描画
	if (flashCount > 0){
		DeleteObject(hbrush);
		hbrush = CreateSolidBrush(RGB(5, 5, 5));
		SelectObject(hdcSurface, hbrush);
		SelectObject(hdcSurface, GetStockObject(NULL_PEN));
		Rectangle(hdcSurface, 0, 0, 641, 481);
		DeleteObject(hbrush);
		hbrush = CreateSolidBrush(RGB(255, 255, 255));
		SelectObject(hdcSurface, hbrush);
		SelectObject(hdcSurface, GetStockObject(NULL_PEN));
		Rectangle(hdcSurface, 0, 80, 641, 401);
	}else if (mineCount > 0){
		DeleteObject(hbrush);
		hbrush = CreateSolidBrush(RGB(5, 5, 5));
		SelectObject(hdcSurface, hbrush);
		SelectObject(hdcSurface, GetStockObject(NULL_PEN));
		Rectangle(hdcSurface, 0, 0, 641, 481);
		DeleteObject(hbrush);
		if (mineCount > 7 || (mineCount > 2 && mineCount <= 5)) hbrush = CreateSolidBrush(RGB(5, 5, 5));
		else hbrush = CreateSolidBrush(RGB(255, 255, 255));
		SelectObject(hdcSurface, hbrush);
		SelectObject(hdcSurface, GetStockObject(NULL_PEN));
		Rectangle(hdcSurface, 0, 80, 641, 401);
	}else{
		bk->Draw(hdcSurface);
	}
	
	bool inputEnd = false;
	int selectPush = 0;
	if (!duelOn){
		for (int i = 0;i < playerNum;i++){
			if (inpc[i]->selectPush > 0){
				selectPush = 1;
				inputEnd = true;
			}
			if (inputEnd) break; 
		}
	}else{
		for (int i = 0;i < inpc.size();i++){
			if (inpc[i]->selectPush > 0){
				selectPush = 1;
				inputEnd = true;
			}
			if (inputEnd) break; 
		}
	}
	if (selectPush > 0) indicationPage++;
	if (indicationPage > 1) indicationPage = 0;
		 
	if (indicationX > -640 * indicationPage) indicationX -= 16;
	else if (indicationX < -640 * indicationPage) indicationX += 16;
	
	//体力気力バー描画
	for (int i = 0;i < chara.size();i++){
		if (!duelOn || !chara[i]->status->loseOn){
			if (Menu == -8 && !battleDrawOn && chara[i]->status->weaponType == 1 && duelType == 0){
				chara[i]->status->rank = 1;
				if (battleOn) str = "ちゃく";
				else str = "とう";
				if (chara[i]->status->barPos % 2 == 0){
					stcha[1]->NumberDraw(hdcSurface, chara[i]->status->rank, 116 + 160 * (chara[i]->status->barPos / 2) + indicationX, 16);
					stcha[1]->Draw(hdcSurface, str, 116 + 160 * (chara[i]->status->barPos / 2) + indicationX, 16);
				}else if (chara[i]->status->barPos % 2 == 1){
					stcha[1]->NumberDraw(hdcSurface, chara[i]->status->rank, 116 + 160 * (chara[i]->status->barPos / 2) + indicationX, 56);
					stcha[1]->Draw(hdcSurface, str, 116 + 160 * (chara[i]->status->barPos / 2) + indicationX, 56);
				}
			}else{
				if (enemyStatusOn){
					chara[i]->BarDraw(hdcSurface, indicationX);
				}else{
					if (chara[i]->status->party >= 0){
						chara[i]->BarDraw(hdcSurface, indicationX);
					}
				}
			}
		}else if (duelType == 0){
			if (chara[i]->status->weaponType == 1){
				if (battleOn) str = "ちゃく";
				else str = "とう";
				if (chara[i]->status->barPos % 2 == 0){
					stcha[1]->NumberDraw(hdcSurface, chara[i]->status->rank, 116 + 160 * (chara[i]->status->barPos / 2) + indicationX, 16);
					stcha[1]->Draw(hdcSurface, str, 116 + 160 * (chara[i]->status->barPos / 2) + indicationX, 16);
				}else if (chara[i]->status->barPos % 2 == 1){
					stcha[1]->NumberDraw(hdcSurface, chara[i]->status->rank, 116 + 160 * (chara[i]->status->barPos / 2) + indicationX, 56);
					stcha[1]->Draw(hdcSurface, str, 116 + 160 * (chara[i]->status->barPos / 2) + indicationX, 56);
				}
			}
		}
	}
	
	//名前描画
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->weaponType == 1){
			str = "文";
			if (enemyStatusOn){
				if (chara[i]->status->party >= 0){
					if (chara[i]->status->barPos % 2 == 0){
						ststcha[stg->colorType]->Draw(hdcSurface, chara[i]->status->charaName, 8 + 160 * (chara[i]->status->barPos / 2) + indicationX, 16);
						if (!duelOn){
							ststcha[stg->colorType]->Draw(hdcSurface, chara[i]->status->charaName, 648 + 320 * (chara[i]->status->barPos / 2) + indicationX, 16);
		//					ststcha[stg->colorType]->Draw(hdcSurface, str, 728 + 320 * (chara[i]->status->barPos / 2) + indicationX, 16);
							if (chara[i]->status->partyStatus) ststcha[stg->colorType]->NumberDraw(hdcSurface, chara[i]->status->partyStatus->money, 856 + 320 * (chara[i]->status->barPos / 2) + indicationX, 16);
							ststcha[stg->colorType]->Draw(hdcSurface, str, 856 + 320 * (chara[i]->status->barPos / 2) + indicationX, 16);
						}
					}else if (chara[i]->status->barPos % 2 == 1){
						ststcha[stg->colorType]->Draw(hdcSurface, chara[i]->status->charaName, 8 + 160 * (chara[i]->status->barPos / 2) + indicationX, 56);
						if (!duelOn){
							ststcha[stg->colorType]->Draw(hdcSurface, chara[i]->status->charaName, 648 + 320 * (chara[i]->status->barPos / 2) + indicationX, 56);
							if (chara[i]->status->partyStatus) ststcha[stg->colorType]->NumberDraw(hdcSurface, chara[i]->status->partyStatus->money, 856 + 320 * (chara[i]->status->barPos / 2) + indicationX, 56);
							ststcha[stg->colorType]->Draw(hdcSurface, str, 856 + 320 * (chara[i]->status->barPos / 2) + indicationX, 56);
						}
					}
				}else{
					if (chara[i]->status->barPos % 2 == 0){
						ststcha[stg->colorType]->Draw(hdcSurface, chara[i]->status->charaName, 8 + 160 * (chara[i]->status->barPos / 2) + indicationX, 16);
					}else if (chara[i]->status->barPos % 2 == 1){
						ststcha[stg->colorType]->Draw(hdcSurface, chara[i]->status->charaName, 8 + 160 * (chara[i]->status->barPos / 2) + indicationX, 56);
					}
				}
			}else{
				if (chara[i]->status->party >= 0){
					if (chara[i]->status->barPos % 2 == 0){
						ststcha[stg->colorType]->Draw(hdcSurface, chara[i]->status->charaName, 8 + 160 * (chara[i]->status->barPos / 2) + indicationX, 16);
						if (!duelOn){
							ststcha[stg->colorType]->Draw(hdcSurface, chara[i]->status->charaName, 648 + 320 * (chara[i]->status->barPos / 2) + indicationX, 16);
							if (chara[i]->status->partyStatus) ststcha[stg->colorType]->NumberDraw(hdcSurface, chara[i]->status->partyStatus->money, 856 + 320 * (chara[i]->status->barPos / 2) + indicationX, 16);
							ststcha[stg->colorType]->Draw(hdcSurface, str, 856 + 320 * (chara[i]->status->barPos / 2) + indicationX, 16);
						}else if (duelType == 1){
							str = "てん";
							ststcha[stg->colorType]->Draw(hdcSurface, chara[i]->status->charaName, 648 + 160 * (chara[i]->status->barPos / 2) + indicationX, 16);
							if (chara[i]->status->duelPointCount > 0) ststcha[stg->colorType]->NumberDraw(hdcSurface, chara[i]->status->duelGetPoint, 760 + 160 * (chara[i]->status->barPos / 2) + indicationX, 16);
							ststcha[stg->colorType]->Draw(hdcSurface, str, 760 + 160 * (chara[i]->status->barPos / 2) + indicationX, 16);
						}
					}else if (chara[i]->status->barPos % 2 == 1){
						ststcha[stg->colorType]->Draw(hdcSurface, chara[i]->status->charaName, 8 + 160 * (chara[i]->status->barPos / 2) + indicationX, 56);
						if (!duelOn){
							ststcha[stg->colorType]->Draw(hdcSurface, chara[i]->status->charaName, 648 + 320 * (chara[i]->status->barPos / 2) + indicationX, 56);
							if (chara[i]->status->partyStatus) ststcha[stg->colorType]->NumberDraw(hdcSurface, chara[i]->status->partyStatus->money, 856 + 320 * (chara[i]->status->barPos / 2) + indicationX, 56);
							ststcha[stg->colorType]->Draw(hdcSurface, str, 856 + 320 * (chara[i]->status->barPos / 2) + indicationX, 56);
						}else if (duelType == 1){
							str = "てん";
							ststcha[stg->colorType]->Draw(hdcSurface, chara[i]->status->charaName, 648 + 160 * (chara[i]->status->barPos / 2) + indicationX, 56);
							if (chara[i]->status->duelPointCount > 0) ststcha[stg->colorType]->NumberDraw(hdcSurface, chara[i]->status->duelGetPoint, 760 + 160 * (chara[i]->status->barPos / 2) + indicationX, 56);
							ststcha[stg->colorType]->Draw(hdcSurface, str, 760 + 160 * (chara[i]->status->barPos / 2) + indicationX, 56);
						}
					}
				}
			}
			//果し合いチームカラー描画
			if (duelOn){
				DeleteObject(hbrush);
#ifdef	_DEBUG
#else
#endif	// _DEBUG
				if (chara[i]->status->party == 1) hbrush = CreateSolidBrush(RGB(255, 255, 255));
				else if (chara[i]->status->party == 2) hbrush = CreateSolidBrush(RGB( 35,  59, 239));
				else if (chara[i]->status->party == 3) hbrush = CreateSolidBrush(RGB(219,  43,   0));
				else if (chara[i]->status->party == 4) hbrush = CreateSolidBrush(RGB(  0, 147,  59));
				else if (chara[i]->status->party == 5) hbrush = CreateSolidBrush(RGB(102, 102, 102));
				else if (chara[i]->status->party == 6) hbrush = CreateSolidBrush(RGB(  0, 131, 139));
				else if (chara[i]->status->party == 7) hbrush = CreateSolidBrush(RGB(143,   0, 119));
				else if (chara[i]->status->party == 8) hbrush = CreateSolidBrush(RGB(139, 115,   0));
//				if (chara[i]->status->party == 1) hbrush = CreateSolidBrush(RGB(255, 255, 255));
//				else if (chara[i]->status->party == 2) hbrush = CreateSolidBrush(RGB( 35,  59, 239));
//				else if (chara[i]->status->party == 3) hbrush = CreateSolidBrush(RGB(219,  43,   0));
//				else if (chara[i]->status->party == 4) hbrush = CreateSolidBrush(RGB(  0, 147,  59));
//				else if (chara[i]->status->party == 5) hbrush = CreateSolidBrush(RGB(  0, 235, 219));
//				else if (chara[i]->status->party == 6) hbrush = CreateSolidBrush(RGB(255, 119, 183));
//				else if (chara[i]->status->party == 7) hbrush = CreateSolidBrush(RGB(255, 231, 163));
//				else if (chara[i]->status->party == 8) hbrush = CreateSolidBrush(RGB(188, 188, 188));
				SelectObject(hdcSurface, hbrush);
				SelectObject(hdcSurface, GetStockObject(NULL_PEN));
				if (chara[i]->status->barPos % 2 == 0){
					Rectangle(hdcSurface, 8 + 160 * (chara[i]->status->barPos / 2) + indicationX, 32, 89 + 160 * (chara[i]->status->barPos / 2) + indicationX, 35);
				}else if (chara[i]->status->barPos % 2 == 1){
					Rectangle(hdcSurface, 8 + 160 * (chara[i]->status->barPos / 2) + indicationX, 72, 89 + 160 * (chara[i]->status->barPos / 2) + indicationX, 75);
				}
			}
		}
	}

	//キャラの前後関係処理


	//前面平面タイプごとに取得
	thisZOn = false;
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->solidType == 0){
			if (chara[i]->dsp && chara[i]->dsp->holdStatus) holdYChara.push_back(i);	//持ち上げられ状態の前面表示タイプ取得
			else orderY.insert(chara[i]->status->y);	//前面表示タイプ取得
		}else if (chara[i]->status->solidType == 1){	//平面表示タイプ取得
			thisZOn = false;
			vector<int>::iterator it2 = thisYChara.begin();
			while (it2 != thisYChara.end()){
				//平面下に潜り込む場合
				if (chara[i]->status->y - chara[i]->status->depth * 2.0 <= chara[*it2]->status->y && chara[i]->status->y > chara[*it2]->status->y - chara[*it2]->status->depth * 2.0){
					if (chara[i]->status->z + chara[i]->status->height * 2.0 <= chara[*it2]->status->z + chara[*it2]->status->height * 2.0
					){
						thisYChara.insert(it2, i);
						thisZOn = true;
						break;
					}
				//奥に隠れる場合
				}else if (chara[i]->status->y <= chara[*it2]->status->y - chara[*it2]->status->depth * 2.0){
					thisYChara.insert(it2, i);
					thisZOn = true;
					break;
				}
				it2++;
			}
			if (!thisZOn){
				thisYChara.push_back(i);
				thisZOn = true;
			}
		}
	}
	//前面表示タイプのキャラ並び替え
	set<double>::iterator it = orderY.begin();
	while (it != orderY.end()){
		for (int i = 0;i < chara.size();i++){	//武器なし
			if (*it == chara[i]->status->y && chara[i]->status->solidType == 0 && (!chara[i]->dsp || (chara[i]->dsp && !chara[i]->dsp->holdStatus))) orderYChara.push_back(i);
		}
		it++;
	}
	//前面表示タイプを挿入
	for (int i = 0;i < orderYChara.size();i++){
		if (thisZOn){
			thisYType = 0;
			vector<int>::iterator it2 = thisYChara.begin();
			while (it2 != thisYChara.end()){
				if (chara[*it2]->status->solidType == 1){
					//平面の下に潜り込む場合
					if ((chara[orderYChara[i]]->status->y <= chara[*it2]->status->y && chara[orderYChara[i]]->status->y > chara[*it2]->status->y - chara[*it2]->status->depth * 2.0 && 
					chara[orderYChara[i]]->status->x - chara[orderYChara[i]]->status->gapX * 2.0 < chara[*it2]->status->x - chara[*it2]->status->gapX * 2.0 + chara[*it2]->status->width * 2.0 && chara[orderYChara[i]]->status->x - chara[orderYChara[i]]->status->gapX * 2.0 + chara[orderYChara[i]]->status->width * 2.0 > chara[*it2]->status->x - chara[*it2]->status->gapX * 2.0) || 
					(chara[orderYChara[i]]->status->takeStatus && 
					chara[orderYChara[i]]->status->takeStatus->y <= chara[*it2]->status->y && chara[orderYChara[i]]->status->takeStatus->y > chara[*it2]->status->y - chara[*it2]->status->depth * 2.0 && 
					chara[orderYChara[i]]->status->takeStatus->x - chara[orderYChara[i]]->status->takeStatus->gapX * 2.0 < chara[*it2]->status->x - chara[*it2]->status->gapX * 2.0 + chara[*it2]->status->width * 2.0 && chara[orderYChara[i]]->status->takeStatus->x - chara[orderYChara[i]]->status->takeStatus->gapX * 2.0 + chara[orderYChara[i]]->status->takeStatus->width * 2.0 > chara[*it2]->status->x - chara[*it2]->status->gapX * 2.0)){
						thisYType = 1;
						if (chara[orderYChara[i]]->status->z + chara[orderYChara[i]]->status->height * 2.0 <= chara[*it2]->status->z + chara[*it2]->status->height * 2.0){
							thisYChara.insert(it2, orderYChara[i]);
							check.push_back(1);
							thisYType = 2;
							break;
						}
					}
				}
				it2++;
			}
			if (thisYType == 0){
				vector<int>::iterator it2 = thisYChara.begin();
				while (it2 != thisYChara.end()){
					if (chara[*it2]->status->solidType == 1){
						//平面の背後に回り込む場合
						if ((chara[orderYChara[i]]->status->y <= chara[*it2]->status->y - chara[*it2]->status->depth * 2.0 && 
						chara[orderYChara[i]]->status->x - chara[orderYChara[i]]->status->gapX * 2.0 < chara[*it2]->status->x - chara[*it2]->status->gapX * 2.0 + chara[*it2]->status->width * 2.0 && chara[orderYChara[i]]->status->x - chara[orderYChara[i]]->status->gapX * 2.0 + chara[orderYChara[i]]->status->width * 2.0 > chara[*it2]->status->x - chara[*it2]->status->gapX * 2.0) || 
						(chara[orderYChara[i]]->status->takeStatus && 
						chara[orderYChara[i]]->status->takeStatus->y <= chara[*it2]->status->y - chara[*it2]->status->depth * 2.0 && 
						chara[orderYChara[i]]->status->takeStatus->x - chara[orderYChara[i]]->status->takeStatus->gapX * 2.0 < chara[*it2]->status->x - chara[*it2]->status->gapX * 2.0 + chara[*it2]->status->width * 2.0 && chara[orderYChara[i]]->status->takeStatus->x - chara[orderYChara[i]]->status->takeStatus->gapX * 2.0 + chara[orderYChara[i]]->status->takeStatus->width * 2.0 > chara[*it2]->status->x - chara[*it2]->status->gapX * 2.0)){ 
							if (chara[orderYChara[i]]->status->z < chara[*it2]->status->z + chara[*it2]->status->height * 2.0){
								thisYChara.insert(it2, orderYChara[i]);
								check.push_back(2);
								thisYType = 2;
								break;
							}
						}
					}
					it2++;
				}
			}
			if (thisYType == 1){
				thisYChara.push_back(orderYChara[i]);
				check.push_back(3);
			}else if (thisYType != 2){
				restYChara.push_back(orderYChara[i]);
			}
		}else{
			thisYChara.push_back(orderYChara[i]);
		}
	}
	
	//残った前面表示タイプを挿入
	int thisYNum = thisYChara.size();
	int restYNum = restYChara.size() - 1;
	for (int i = restYNum;i >= 0;i--){
		if (thisZOn){
			thisYOn = false;
			int j = 0;
			vector<int>::iterator it2 = thisYChara.begin();
			while (it2 != thisYChara.end()){
				if (chara[*it2]->status->solidType == 0){
					if ((chara[restYChara[i]]->status->y < chara[*it2]->status->y && 
					chara[restYChara[i]]->status->x - chara[restYChara[i]]->status->gapX * 2.0 < chara[*it2]->status->x - chara[*it2]->status->gapX * 2.0 + chara[*it2]->status->width * 2.0 && chara[restYChara[i]]->status->x - chara[restYChara[i]]->status->gapX * 2.0 + chara[restYChara[i]]->status->width * 2.0 > chara[*it2]->status->x - chara[*it2]->status->gapX * 2.0 && 
					chara[restYChara[i]]->status->z < chara[*it2]->status->z + chara[*it2]->status->height * 2.0) || 
					(chara[restYChara[i]]->status->takeStatus && 
					chara[restYChara[i]]->status->takeStatus->y < chara[*it2]->status->y && 
					chara[restYChara[i]]->status->takeStatus->x - chara[restYChara[i]]->status->takeStatus->gapX * 2.0 < chara[*it2]->status->x - chara[*it2]->status->gapX * 2.0 + chara[*it2]->status->width * 2.0 && chara[restYChara[i]]->status->takeStatus->x - chara[restYChara[i]]->status->takeStatus->gapX * 2.0 + chara[restYChara[i]]->status->takeStatus->width * 2.0 > chara[*it2]->status->x - chara[*it2]->status->gapX * 2.0 && 
					chara[restYChara[i]]->status->takeStatus->z < chara[*it2]->status->z + chara[*it2]->status->height * 2.0) || 
					(chara[*it2]->status->takeStatus && 
					chara[restYChara[i]]->status->y < chara[*it2]->status->takeStatus->y && 
					chara[restYChara[i]]->status->x - chara[restYChara[i]]->status->gapX * 2.0 < chara[*it2]->status->takeStatus->x - chara[*it2]->status->takeStatus->gapX * 2.0 + chara[*it2]->status->takeStatus->width * 2.0 && chara[restYChara[i]]->status->x - chara[restYChara[i]]->status->gapX * 2.0 + chara[restYChara[i]]->status->width * 2.0 > chara[*it2]->status->takeStatus->x - chara[*it2]->status->takeStatus->gapX * 2.0 && 
					chara[restYChara[i]]->status->z < chara[*it2]->status->takeStatus->z + chara[*it2]->status->takeStatus->height * 2.0) || 
					(chara[restYChara[i]]->status->takeStatus && chara[*it2]->status->takeStatus && 
					chara[restYChara[i]]->status->takeStatus->y < chara[*it2]->status->takeStatus->y && 
					chara[restYChara[i]]->status->takeStatus->x - chara[restYChara[i]]->status->takeStatus->gapX * 2.0 < chara[*it2]->status->takeStatus->x - chara[*it2]->status->takeStatus->gapX * 2.0 + chara[*it2]->status->takeStatus->width * 2.0 && chara[restYChara[i]]->status->takeStatus->x - chara[restYChara[i]]->status->takeStatus->gapX * 2.0 + chara[restYChara[i]]->status->takeStatus->width * 2.0 > chara[*it2]->status->takeStatus->x - chara[*it2]->status->takeStatus->gapX * 2.0 && 
					chara[restYChara[i]]->status->takeStatus->z < chara[*it2]->status->takeStatus->z + chara[*it2]->status->takeStatus->height * 2.0)){
						thisYChara.insert(it2, restYChara[i]);
						thisYNum = j;
						j++;
						check.push_back(4);
						thisYOn = true;
						break;
					}
				}
				it2++;
				j++;
			}
			if (!thisYOn){
				if (thisYNum == thisYChara.size()){
					thisYChara.push_back(restYChara[i]);
				}else{
					j = 0;
					it2 = thisYChara.begin();
					while (it2 != thisYChara.end()){
						if (j == thisYNum){
							thisYChara.insert(it2, restYChara[i]);
							thisYNum = j;
							j++;
							check.push_back(4);
							thisYOn = true;
							break;
						}
						it2++;
						j++;
					}
				}
			}
		}
	}
	//持ち上げられ前面表示タイプのキャラ挿入
	while (!holdYChara.empty()){
		hold.clear();
		for (int i = 0;i < holdYChara.size();i++){
			vector<int>::iterator it2 = thisYChara.begin();
			bool insertOn = false;
			while (it2 != thisYChara.end()){
				if (chara[*it2]->status == chara[holdYChara[i]]->dsp->holdStatus){
					//武器が奥に隠れる場合
					if ((chara[holdYChara[i]]->status->weaponType == 1 && 
					(chara[holdYChara[i]]->status->holdType == 4 || chara[holdYChara[i]]->status->holdType == 6 || chara[holdYChara[i]]->status->holdType == 7 || chara[holdYChara[i]]->status->holdType == 12 || chara[holdYChara[i]]->status->holdType == 58 || chara[holdYChara[i]]->status->holdType == 59 || chara[holdYChara[i]]->status->holdType == 60)) || 
					(chara[holdYChara[i]]->status->holdType == 50 || chara[holdYChara[i]]->status->holdType == 57 || chara[holdYChara[i]]->status->holdType == 69 || chara[holdYChara[i]]->status->holdType == 73 || chara[holdYChara[i]]->status->holdType == 74 || chara[holdYChara[i]]->status->holdType == 75 || chara[holdYChara[i]]->status->holdType == 76 || chara[holdYChara[i]]->status->holdType == 80 || 
					chara[holdYChara[i]]->status->holdType == 81 || chara[holdYChara[i]]->status->holdType == 83 || chara[holdYChara[i]]->status->holdType == 91 || chara[holdYChara[i]]->status->holdType == 94 || chara[holdYChara[i]]->status->holdType == 95 || chara[holdYChara[i]]->status->holdType == 96 || (chara[holdYChara[i]]->status->holdType >= 99 && 
					chara[holdYChara[i]]->status->holdType <= 102) || chara[holdYChara[i]]->status->holdType == 107 || chara[holdYChara[i]]->status->holdType == 108 || chara[holdYChara[i]]->status->holdType == 136 || chara[holdYChara[i]]->status->holdType == 137 || (chara[holdYChara[i]]->status->holdType >= 142 && chara[holdYChara[i]]->status->holdType <= 148) || 
					chara[holdYChara[i]]->status->holdType == 156 || chara[holdYChara[i]]->status->holdType == 157 || chara[holdYChara[i]]->status->holdType == 158 || chara[holdYChara[i]]->status->holdType == 164 || chara[holdYChara[i]]->status->holdType == 167 || chara[holdYChara[i]]->status->holdType == 168 || chara[holdYChara[i]]->status->holdType == 170 || chara[holdYChara[i]]->status->holdType == 171 || chara[holdYChara[i]]->status->holdType == 172 || chara[holdYChara[i]]->status->holdType == 184 || chara[holdYChara[i]]->status->holdType == 185 || chara[holdYChara[i]]->status->holdType == 188)){
						thisYChara.insert(it2, holdYChara[i]);
						insertOn = true;
						break;
					//武器が手前に表示
					}else{
						it2++;
						thisYChara.insert(it2, holdYChara[i]);
						insertOn = true;
						break;
					}
				}
				it2++;
			}
			if (!insertOn) hold.push_back(i);
		}
		vector<int>::iterator it2 = holdYChara.begin();
		int i = 0;
		int h = 0;
		while (it2 != holdYChara.end()){
			bool eraseOn = true;
			if (!hold.empty() && i == hold[h]) eraseOn = false;
			if (eraseOn){ 
				holdYChara.erase(it2);
				for (int j = h;j < hold.size();j++){
					--hold[j];
				}
			}else{
				++it2;                 // イテレータを１つ進める
				++i;
				++h;
			}
		}
	}


	//描画
	for (int i = 0;i < thisYChara.size();i++){
		if (!(chara[thisYChara[i]]->status->objectOn && (flashCount > 0 || mineCount > 0)) && !chara[thisYChara[i]]->status->freezeOn && !chara[thisYChara[i]]->status->loseOn && 
		!chara[thisYChara[i]]->status->areachangeHide) chara[thisYChara[i]]->Draw(hdcSurface);
		if (aria[1]) chara[thisYChara[i]]->DrawAria(hdcSurface);
	}

	
	//経過時間表示
	if (duelType == 1 || battleOn){		//連続撃破モード、格闘場
		str = "：";
		ststcha[stg->colorType]->Draw(hdcSurface, str, 304, 80);
		ststcha[stg->colorType]->NumberDraw(hdcSurface, duelMinute, 304, 80);
		if (duelSecond < 10) ststcha[stg->colorType]->NumberDraw(hdcSurface, 0, 336, 80);
		ststcha[stg->colorType]->NumberDraw(hdcSurface, duelSecond, 352, 80);
	}
	
	//台詞描画
	//キャラの台詞取得
	if (spchal.empty()){
		for (int i = 0;i < coma.size();i++){
			if (coma[i]->spchas){
				if (!spchas[0]){
					spchas[0] = coma[i]->spchas;
					speakCount[0] = 500 / (speakSpeed + 1);
				}else if (!spchas[1]){
					spchas[1] = coma[i]->spchas;
					speakCount[1] = 500 / (speakSpeed + 1);
				}else if (speakCount[0] <= speakCount[1]){
					delete spchas[0];
					spchas[0] = coma[i]->spchas;
					speakCount[0] = 500 / (speakSpeed + 1);
				}else{
					delete spchas[1];
					spchas[1] = coma[i]->spchas;
					speakCount[1] = 500 / (speakSpeed + 1);
				}
	//			spchas.push_back(coma[i]->spchas);
				coma[i]->spchas = NULL;
			}
		}
		//やられメッセージ発生
		for (int i = 0;i < chara.size();i++){
			if (chara[i]->status->loseMessageOn && spchal.empty()){
				string str;
				string strr;
				str = "";
				strr = chara[i]->status->charaName;
				str.append(strr);		//文字を保存
				strr = "は　ちからつきた…";
				str.append(strr);		//文字を保存
				strr = "";
				delete spchas[0];
				spchas[0] = new SpeakChara(ststcha[stg->colorType], str);
				speakCount[0] = 500 / (speakSpeed + 1);
				chara[i]->status->loseMessageOn = false;
			}else if (chara[i]->status->mysteriousCount == 1){
				string str;
				string strr;
				str = "ふしぎなくすりの　こうかがきれた…";
				delete spchas[0];
				spchas[0] = new SpeakChara(ststcha[stg->colorType], str);
				speakCount[0] = 500 / (speakSpeed + 1);
			}
		}
	}
	//必殺技習得メッセージ
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->status->learnedNum >= 0){
			string str;
			string strr;
			str = chara[i]->status->charaName;
			strr = "は　";
			str.append(strr);		//文字を保存
			strr = etc->SpecialName(chara[i]->status->learnedNum);
			str.append(strr);		//文字を保存
			strr = "を　おぼえた！！";
			str.append(strr);		//文字を保存
			strr = "";
			chara[i]->status->learnedNum = -1;
			spchal.push_back(new SpeakChara(ststcha[stg->colorType], str, strr));
			speakCount[0] = 500 / (speakSpeed + 1);
		}
	}
	//短台詞描画
	if (spchal.empty()){
		for (int i = 0;i < spchas.size();i++){
			if (spchas[i]){
				spchas[i]->ShortSpeakDraw(hdcSurface, speakSpeed, i, menuX);
				if (speakCount[i] == 0){
					delete spchas[i];
					spchas[i] = NULL;
				}
			}
		}
	}
	//長台詞描画
	vector<SpeakChara*>::iterator it2 = spchal.begin();
	int i = 0;
	while (it2 != spchal.end())  // 末尾要素まで
	{
		spchal[i]->LongSpeakDraw(hdcSurface, speakSpeed, menuX);
		if (speakCount[0] == 0){
			delete spchal[i];
			spchal.erase(it2);
		}else{
			++it2;                 // イテレータを１つ進める
			++i;
		}
	}
	//質問セリフ描画
	it2 = spchaq.begin();
	i = 0;
	speechFinishOn = false;
	while (it2 != spchaq.end())  // 末尾要素まで
	{
		speechFinishOn = spchaq[i]->LongSpeakDraw(hdcSurface, speakSpeed, 0);
		++it2;                 // イテレータを１つ進める
		++i;
	}

	if (!duelOn){
		//スタートメニュー描画
		string str = "もちもの";
		ststcha[stg->colorType]->Draw(hdcSurface, str, 672 + menuX, 416);
		str = "すてーたす";
		ststcha[stg->colorType]->Draw(hdcSurface, str, 784 + menuX, 416);
		str = "わりふり";
		ststcha[stg->colorType]->Draw(hdcSurface, str, 896 + menuX, 416);
		str = "ひっさつわざ";
		ststcha[stg->colorType]->Draw(hdcSurface, str, 1008 + menuX, 416);
		str = "こうか";
		ststcha[stg->colorType]->Draw(hdcSurface, str, 1120 + menuX, 416);
		str = "きろく";
		ststcha[stg->colorType]->Draw(hdcSurface, str, 672 + menuX, 448);
		str = "さくせん";
		ststcha[stg->colorType]->Draw(hdcSurface, str, 784 + menuX, 448);
		str = "せってい";
		ststcha[stg->colorType]->Draw(hdcSurface, str, 896 + menuX, 448);
		str = "げーむもーど";
		ststcha[stg->colorType]->Draw(hdcSurface, str, 1008 + menuX, 448);
		if (specialEfficacy[4] == 2){
			str = "てきふっかつ";
			ststcha[stg->colorType]->Draw(hdcSurface, str, 1120 + menuX, 448);
		}
		if (Menu == 2 && cursorCount < 16){
			str = "＞";
			if (!cursorLevel) ststcha[stg->colorType]->Draw(hdcSurface, str, 656 + cursorPoint * 112 + menuX, 416);
			else ststcha[stg->colorType]->Draw(hdcSurface, str, 656 + cursorPoint * 112 + menuX, 448);
		}
		if (Menu == 31 && speechFinishOn){
			str = "＞";
			ststcha[stg->colorType]->Draw(hdcSurface, str, 192 + menuCursorX * 192, 448);
		}
	}else if (battleOn){
		string str;
		if (tradeFlow == 0){	//格闘終了
			str = "しゅうりょう";
			ststcha[stg->colorType]->Draw(hdcSurface, str, 672 + menuX, 416);
			if (Menu == 2 && cursorCount < 16){
				str = "＞";
				if (!cursorLevel) ststcha[stg->colorType]->Draw(hdcSurface, str, 656 + cursorPoint * 112 + menuX, 416);
				else ststcha[stg->colorType]->Draw(hdcSurface, str, 656 + cursorPoint * 112 + menuX, 448);
			}
		}else if (tradeFlow == 1){
			if (speechFinishOn){
				str = "＞";
				ststcha[stg->colorType]->Draw(hdcSurface, str, 192 + 192 * menuCursorX, 448);
			}
		}
	}


	//当たり判定領域描画
	for (int i = 0;i < chara.size();i++){
		for (int j = 0;j < chara[i]->sph.size();j++){
			if (aria[2]) chara[i]->sph[j]->Draw(hdcSurface);
		}
	}
	//ガード判定領域描画
	for (int i = 0;i < chara.size();i++){
		for (int j = 0;j < chara[i]->gsp.size();j++){
			if (aria[3]) chara[i]->gsp[j]->Draw(hdcSurface);
		}
	}
	//ダメージ表示描画
	for (int i = 0;i < chara.size();i++){
		for (int j = 0;j < chara[i]->dac.size();j++){
			chara[i]->dac[j]->Draw(hdcSurface);
		}
	}
	//フィニッシュ攻撃判定領域描画
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->fsp && aria[4]) chara[i]->fsp->Draw(hdcSurface);
	}
	//持ち上げ判定領域描画
	for (int i = 0;i < chara.size();i++){
		if (chara[i]->dsp && aria[5]) chara[i]->dsp->Draw(hdcSurface);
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
		
		m_Text.Begin();
	}

#ifdef	_DEBUG
if (aria[7]){
/*	m_Text.Draw(250, 60, 0xffffffff, "introLength = %d", bgms[0]->introLength);
	// テキストを描画する。
	for (int i = 0;i < coma.size();i++){
		m_Text.Draw(0, 180 + i * 20, 0xff7777ff, "targetTime[%d] = %d", i, coma[i]->targetTime);
	}
	for (int i = 0;i < chara.size();i++){
		m_Text.Draw(0, i * 20, 0xff00ffff, "charaName.size()[%d] = %d", i, chara[i]->status->charaName.size());
	}
	for (int i = 0;i < speakCount.size();i++){
		m_Text.Draw(0, 360 + i * 20, 0xff7777ff, "speakCount[%d] = %d", i, speakCount[i]);
	}
	m_Text.Draw(200, 400, 0xffff00ff, "BossPointX[0] = %d", stg->BossPointX[0][0] - stg->outsideLeft - (int)((-bk->status->screenX + 304.0) / 16.0));
	m_Text.Draw(200, 420, 0xffff00ff, "BossPointX[1] = %d", stg->BossPointX[1][0] - stg->outsideLeft - (int)((-bk->status->screenX + 304.0) / 16.0));
	for (int i = 0;i < fm[2]->LoseSpeech.size();i++){
		m_Text.Draw(150, i * 20, 0xff00ffff, "fm[2]->LoseSpeech = %d", fm[2]->LoseSpeech[i]);
	}
	m_Text.Draw(200, 440, 0xffff00ff, "SpeechEnd = %d", SpeechEnd);
	for (int i = 0;i < orderYChara.size();i++){
		m_Text.Draw(0, i * 20, 0xff00ffff, "orderYChara = %d", orderYChara[i]);
	}
	for (int i = 0;i < chara.size();i++){
		m_Text.Draw(260, i * 20, 0xff00ffff, "solidType = %d", chara[i]->status->solidType);
	}
	for (int i = 0;i < thisYChara.size();i++){
		m_Text.Draw(130, i * 20, 0xff00ffff, "thisYChara = %d", thisYChara[i]);
	}
	for (int i = 0;i < restYChara.size();i++){
		m_Text.Draw(390, i * 20, 0xff00ffff, "restYChara = %d", restYChara[i]);
	}
*///	for (int i = 0;i < holdYChara.size();i++){
//		m_Text.Draw(510, i * 20, 0xff00ffff, "holdYChara = %d", holdYChara[i]);
//	}
//	for (int i = 0;i < eventSwitch.size();i++){
//		m_Text.Draw(370, i * 20, 0xff00ffff, "eventSwitch[%d] = %d", i, (int)(eventSwitch[i]));
//	}
/*	for (int i = 0;i < Palette.size();i++){
		m_Text.Draw(0, i * 20 - 800, 0xff00ffff, "Palette[%d][0] = %d", i, (int)(Palette[i][0]));
		m_Text.Draw(180, i * 20 - 800, 0xff00ffff, "Palette[%d][1] = %d", i, (int)(Palette[i][1]));
		m_Text.Draw(360, i * 20 - 800, 0xff00ffff, "Palette[%d][2] = %d", i, (int)(Palette[i][2]));
	}
	m_Text.Draw(490, i * 20, 0xff00ffff, "eventSwitch = %d", (int)(eventSwitch.size()));
	for (int i = 0;i < check.size();i++){
		m_Text.Draw(510, i * 20, 0xff00ffff, "check = %d", check[i]);
	}
	m_Text.Draw(490, 20, 0xff00ffff, "InputSwitch = %d", (int)(InputSwitch.size()));
	m_Text.Draw(450, 40, 0xff00ffff, "difficultyEndMax = %d", difficultyEndMax);
	m_Text.Draw(450, 40, 0xff00ffff, "speechSound = %d", speechSound.size());
	m_Text.Draw(0, 00, 0xff00ffff, "DuelCharaData2 = %d", DuelCharaData2.size());
	m_Text.Draw(0, 20, 0xff00ffff, "DuelCharaDataName2 = %d", DuelCharaDataName2.size());
	m_Text.Draw(0, 40, 0xff00ffff, "DuelSpecialData2 = %d", DuelSpecialData2.size());
	m_Text.Draw(0, 60, 0xff00ffff, "DuelEquipData2 = %d", DuelEquipData2.size());
	m_Text.Draw(0, 80, 0xff00ffff, "DuelCharaData2[0] = %d", DuelCharaData2[0].size());
	m_Text.Draw(0,100, 0xff00ffff, "DuelSpecialData2[0] = %d", DuelSpecialData2[0].size());
	m_Text.Draw(0,120, 0xff00ffff, "DuelEquipData2[0] = %d", DuelEquipData2[0].size());
	for (int i = 0;i < stg->strvec.size();i++){
		m_Text.Draw(0, i * 20, 0xff00ffff, "strvec[%d] = %s", i, (LPCTSTR)stg->strvec[i].c_str());
	}
	GetDIBColorTable(hdcTechTei, 0, 256, rgb);
	for (int i = 0;i < 256;i++){
		m_Text.Draw(0, 5100 - i * 20, 0xffff0000, "rgb[%d] = %d, %d, %d", i, rgb[i].rgbRed, rgb[i].rgbGreen, rgb[i].rgbBlue);
	}
*/	m_Text.Draw(450, 40, 0xff00ffff, "systemTime = %d", systemTime);
	m_Text.Draw(0, 450, 0xff00ffff, "loopNum = %d", loopNum);
	m_Text.Draw(0, 480, 0xff00ffff, "SENum = %d", SENum);
//	vector<bool> unit;
//	for (int i = 0;i < 8;i++) unit.push_back(true);
//	short attack = 99;
//	for (int i = 0;i < unit.size();i++){
//		int rnd = (int)(rand() * 100 / (1.0 + RAND_MAX));
//		if (rnd < attack) unit[i] = false;
//	}
//	int uniNum = 0;
//	for (int i = 0;i < unit.size();i++){
//		if (unit[i]) uniNum++;
//	}
//	m_Text.Draw(100, 420, 0xff00ffff, "uniNum = %d", uniNum);
}
if (aria[8]){
//	m_Text.Draw(80,120, 0xff00ffff, "outsideLeft = %d", stg->outsideLeft);
		
	
	// 座標(10, 20) から、色 0xffffffff で、
	// "０からのゲームプログラミング" と描画する。
//	m_Text.Draw(0, 400, 0xffff00ff, "screenX[0] = %fd", screenX[0]);
//	int RND = (int)(rand() * 6 / (1.0 + RAND_MAX)) + (int)(rand() * 6 / (1.0 + RAND_MAX));
//	m_Text.Draw(0, 400, 0xffff00ff, "RND = %d", RND);
//	m_Text.Draw(0, 420, 0xffff00ff, "XAVE = %fd", XAVE);
//	m_Text.Draw(0, 440, 0xffff00ff, "backX = %fd", backX);
//	m_Text.Draw(0, 460, 0xffff00ff, "moveX[0] = %fd", moveX[0]);
//	m_Text.Draw(200, 400, 0xffff00ff, "screencheck = %d", (int)(backX));
//	m_Text.Draw(200, 420, 0xffff00ff, "spchas.size() = %d", spchas.size());
//	m_Text.Draw(40, 20, 0xffff0000, "personalType = %d", cas->personalType[0][0]);
//	m_Text.Draw(100, 400, 0xff00ffff, "defaultbackX = %fd", defaultbackX);
//	m_Text.Draw(100, 420, 0xff00ffff, "defaultscreenX = %fd", defaultscreenX);
//	m_Text.Draw(100, 440, 0xff00ffff, "defaultbackgap = %fd", defaultbackgap);
//	m_Text.Draw(100, 460, 0xff00ffff, "defaultbackgapint = %d", defaultbackgapint);
	/*
	for (int i = 0;i < 10;i++){
		m_Text.Draw(420, i * 20, 0xffff0000, "status[%d] = %d", i, cas->status[i]);
	}
	for (int h = 0;h < cas->familyType.size();h++){
		for (int i = 0;i < 10;i++){
			m_Text.Draw(120 + 20 * i, h * 20, 0xffff0000, "%d", cas->familyType[h][i]);
		}
	}
	for (int i = 0;i < cas->strvec.size();i++){
		m_Text.Draw(120, i * 20, 0xffff0000, "strvec[%d] = %s", i, (LPCTSTR)cas->strvec[i]->c_str());
	}
	*/
	/*
	m_Text.Draw(120, 200, 0xff00ffff, "spc->strvec.size() = %d", (LPCTSTR)spc[0]->strvec.size());
	for (int i = 0;i < spc[0]->speechString.size();i++){
		m_Text.Draw(120, i * 20, 0xff00ffff, "strvec[%d] = %s", i, (LPCTSTR)spc[0]->speechString[i].c_str());
	}
	*/
	//m_Text.Draw(50, 20, 0xffffffff, "strs = %s", (LPCTSTR)stg->strs.c_str());
/*	m_Text.Draw(90, 120, 0xffffffff, "chara = %d", chara.size());
	m_Text.Draw(90, 140, 0xffffffff, "strvec.size() = %d", stg->strvec.size());
	m_Text.Draw(90, 160, 0xffffffff, "topographyDepth = %d", stg->topographyWidth);
	//m_Text.Draw(290, 160, 0xffffffff, "orderY.size() = %d", orderY.size());
	//m_Text.Draw(90, 180, 0xffffffff, "outsideLeft = %d", stg->outsideLeft);
	//m_Text.Draw(90, 200, 0xffffffff, "start = %d", stg->start);
	//m_Text.Draw(90, 220, 0xffffffff, "end = %d", stg->end);
	m_Text.Draw(90, 220, 0xffffffff, "end = %d", stg->ObjectGX.size());
	m_Text.Draw(190, 220, 0xffffffff, "nextCharaNum = %d", nextCharaNum);
	m_Text.Draw(190, 240, 0xffffffff, "nextCountry = %d", nextCountry);
	m_Text.Draw(190, 260, 0xffffffff, "nextArea = %d", nextArea);
	m_Text.Draw(190, 280, 0xffffffff, "nextPoint = %d", nextPoint);
	m_Text.Draw(0, 280, 0xffffffff, "thisYChara.size() = %d", thisYChara.size());
	for (int i = 0;i < stg->time.size();i++){
		m_Text.Draw(0, i * 20, 0xff00ffff, "time[%d] = %d", i, stg->time[i]);
	}
//	m_Text.Draw(190, 300, 0xffffffff, "eventTime = %d", eventTime);

	for (int i = 0;i < stg->topogAirObjectHeight[0].size();i++){
		for (int j = 0;j < stg->topogAirObjectHeight[0][i].size();j++){
			m_Text.Draw(0 + j * 15, i * 20, 0xff00ffff, "%d", stg->topogAirObjectHeight[0][i][j]);
		}
	}
	for (int i = 0;i < stg->topographyDepth;i++){
		for (int j = 0;j < stg->topogHeight[i].size();j++){
			m_Text.Draw(0 + j * 15, i * 20, 0xff00ffff, "%d", stg->topogHeight[i][j]);
		}
	}
	for (int i = 0;i < stg->topogSlope.size();i++){
		for (int j = 0;j < stg->topogSlope[i].size();j++){
			m_Text.Draw(0 + j * 15, i * 20, 0xff00ffff, "%d", stg->topogSlope[i][j]);
		}
	}
	m_Text.Draw(90, 140, 0xff00ffff, "topogHeight[5][30] = %d", stg->topogHeight[5][30]);
	m_Text.Draw(90, 160, 0xff00ffff, "topogHeight[5][31] = %d", stg->topogHeight[5][31]);
	m_Text.Draw(90, 180, 0xff00ffff, "topogHeight[5][32] = %d", stg->topogHeight[5][32]);
	m_Text.Draw(90, 200, 0xff00ffff, "topogHeight[5][33] = %d", stg->topogHeight[5][33]);
	m_Text.Draw(90, 220, 0xff00ffff, "topogHeight[5][34] = %d", stg->topogHeight[5][34]);
	m_Text.Draw(90, 240, 0xff00ffff, "topogHeight[5][35] = %d", stg->topogHeight[5][35]);
	m_Text.Draw(90, 260, 0xff00ffff, "topogHeight[5][36] = %d", stg->topogHeight[5][36]);
	m_Text.Draw(90, 280, 0xff00ffff, "topogHeight[5][37] = %d", stg->topogHeight[5][37]);
	m_Text.Draw(90, 300, 0xff00ffff, "topogHeight[5][38] = %d", stg->topogHeight[5][38]);
	m_Text.Draw(90, 320, 0xff00ffff, "topogHeight[5][39] = %d", stg->topogHeight[5][39]);
	for (int i = 0;i < stg->StandPointX.size();i++){
		for (int j = 0;j < stg->StandPointX[i].size();j++){
			m_Text.Draw(0 + j * 20, i * 20, 0xff00ffff, "%d", stg->StandPointX[i][j]);
		}
	}
*/
	
/*	for (int i = 0;i < COMDataName.size();i++){
		m_Text.Draw(20, i * 20, 0xff00ffff, "COMDataName[%d] = %s", i, (LPCTSTR)COMDataName[i].c_str());
	}
	for (int i = 0;i < strvec.size();i++){
		m_Text.Draw(120, i * 20, 0xff00ffff, "strvec[%d] = %s", i, (LPCTSTR)strvec[i]->c_str());
	}
	m_Text.Draw(0, 300, 0xffff77ff, "COMData.size() = %d", COMData.size());
	m_Text.Draw(300, 300, 0xffff77ff, "start = %d", start);
	m_Text.Draw(300, 320, 0xffff77ff, "end = %d", end);
	for (int i = 0;i < COMData.size();i++){
		for (int j = 0;j < COMData[i].size();j++){
			m_Text.Draw(0 + j * 15, i * 20, 0xff00ffff, "%d", COMData[i][j]);
		}
	}
	for (int i = 0;i < stg->WeaponType.size();i++){
		m_Text.Draw(150, i * 20, 0xff00ffff, "WeaponType[%d] = %d", i, stg->WeaponType[i]);
	}
	for (int i = 0;i < stg->FollowerAreaX.size();i++){
		m_Text.Draw(150, i * 20, 0xff00ffff, "FollowerAreaX[%d] = %d", i, stg->FollowerAreaX[i]);
	}
	for (int i = 0;i < stg->FollowerAreaWidth.size();i++){
		m_Text.Draw(350, i * 20, 0xff00ffff, "FollowerAreaWidth[%d] = %d", i, stg->FollowerAreaWidth[i]);
	}
	for (int i = 0;i < chara.size();i++){
		m_Text.Draw(260, i * 20, 0xff00ffff, "weaponType = %d", chara[i]->status->weaponType);
	}
	for (int i = 0;i < CharaData.size();i++){
		for (int j = 0;j < CharaData[i].size();j++){
			m_Text.Draw(0 + j * 30, i * 20, 0xff00ffff, "%d", CharaData[i][j]);
		}
	}
	for (int i = 0;i < CharaDataName.size();i++){
		m_Text.Draw(120, i * 20, 0xff00ffff, "CharaDataName[%d] = %s", i, (LPCTSTR)CharaDataName[i].c_str());
	}
	for (int i = 0;i < SpecialDataSet.size();i++){
		m_Text.Draw(120, i * 20, 0xff00ffff, "SpecialDataSet[%d] = %s", i, (LPCTSTR)SpecialDataSet[i].c_str());
	}
	for (int i = 0;i < SpecialData.size();i++){
		for (int j = 0;j < SpecialData[i].size();j++){
			m_Text.Draw(0 + j * 30, i * 20, 0xff00ffff, "%d", SpecialData[i][j]);
		}
	}
	for (int i = 0;i < FamilyData.size();i++){
		for (int j = 0;j < FamilyData[i].size();j++){
			m_Text.Draw(0 + j * 30, i * 20, 0xff00ffff, "%d", FamilyData[i][j]);
		}
	}
	for (int i = 0;i < FamilyDataName.size();i++){
		m_Text.Draw(120, i * 20, 0xff00ffff, "FamilyDataName[%d] = %s", i, (LPCTSTR)FamilyDataName[i].c_str());
	}
	for (int i = 0;i < FollowerDataNameSet.size();i++){
		m_Text.Draw(0, i * 20, 0xff00ffff, "FollowerDataNameSet[%d] = %s", i, (LPCTSTR)FollowerDataNameSet[i].c_str());
	}
	for (int i = 0;i < FollowerDataName.size();i++){
		for (int j = 0;j < FollowerDataName[i].size();j++){
			m_Text.Draw(0 + j * 60, i * 20, 0xff00ffff, "%s", (LPCTSTR)FollowerDataName[i][j].c_str());
		}
	}
	for (int i = 0;i < followerEndNum.size();i++){
		m_Text.Draw(0, i * 20, 0xff00ffff, "followerEndNum[%d] = %d", i, followerEndNum[i]);
	}
	for (int i = 0;i < followerYetNum.size();i++){
		m_Text.Draw(180, i * 20, 0xff00ffff, "followerYetNum[%d] = %d", i, followerYetNum[i]);
	}
	for (int i = 0;i < chara.size();i++){
		m_Text.Draw(0, i * 20, 0xff00ffff, "party = %d", chara[i]->status->party);
	}
	for (int i = 0;i < FamilyEvent.size();i++){
		for (int j = 0;j < FamilyEvent[i].size();j++){
			m_Text.Draw(0 + j * 60, i * 20, 0xff00ffff, "%d", FamilyEvent[i][j]);
		}
	}
	for (int i = 0;i < FamilyEventStringSet.size();i++){
		for (int j = 0;j < FamilyEventStringSet[i].size();j++){
			m_Text.Draw(0 + j * 60, i * 20, 0xff00ffff, "%s", (LPCTSTR)FamilyEventStringSet[i][j].c_str());
		}
	}
	for (int i = 0;i < BossNum.size();i++){
		for (int j = 0;j < BossNum[i].size();j++){
			m_Text.Draw(0 + j * 60, i * 20, 0xff00ffff, "%d", BossNum[i][j]);
		}
	}
	for (int i = 0;i < FirstMeetSpeech.size();i++){
		for (int j = 0;j < FirstMeetSpeech[i].size();j++){
			m_Text.Draw(0 + j * 60, i * 20, 0xff00ffff, "%d", FirstMeetSpeech[i][j]);
		}
	}
	for (int i = 0;i < AfterMeetSpeech.size();i++){
		for (int j = 0;j < AfterMeetSpeech[i].size();j++){
			m_Text.Draw(0 + j * 60, i * 20, 0xff00ffff, "%d", AfterMeetSpeech[i][j]);
		}
	}
	for (int i = 0;i < WinSpeech.size();i++){
		for (int j = 0;j < WinSpeech[i].size();j++){
			m_Text.Draw(0 + j * 60, i * 20, 0xff00ffff, "%d", WinSpeech[i][j]);
		}
	}
	for (int i = 0;i < LoseSpeech.size();i++){
		for (int j = 0;j < LoseSpeech[i].size();j++){
			m_Text.Draw(0 + j * 60, i * 20, 0xff00ffff, "%d", LoseSpeech[i][j]);
		}
	}
	for (int i = 0;i < SelectSpeech.size();i++){
		for (int j = 0;j < SelectSpeech[i].size();j++){
			m_Text.Draw(0 + j * 60, i * 20, 0xff00ffff, "%d", SelectSpeech[i][j]);
		}
	}
	for (int i = 0;i < ConfirmSpeech.size();i++){
		for (int j = 0;j < ConfirmSpeech[i].size();j++){
			m_Text.Draw(0 + j * 60, i * 20, 0xff00ffff, "%d", ConfirmSpeech[i][j]);
		}
	}
	for (int i = 0;i < ConfirmOnSpeech.size();i++){
		m_Text.Draw(180, i * 20, 0xff00ffff, "ConfirmOnSpeech[%d] = %d", i, ConfirmOnSpeech[i]);
	}
	for (int i = 0;i < YesSpeech.size();i++){
		for (int j = 0;j < YesSpeech[i].size();j++){
			m_Text.Draw(0 + j * 60, i * 20, 0xff00ffff, "%d", YesSpeech[i][j]);
		}
	}
	for (int i = 0;i < NoSpeech.size();i++){
		for (int j = 0;j < NoSpeech[i].size();j++){
			m_Text.Draw(0 + j * 60, i * 20, 0xff00ffff, "%d", NoSpeech[i][j]);
		}
	}
	for (int i = 0;i < countryFileNum.size();i++){
		m_Text.Draw(180, i * 20, 0xff00ffff, "countryFileNum[%d] = %d", i, countryFileNum[i]);
	}
	for (int i = 0;i < fm.size();i++){
		m_Text.Draw(180, i * 20, 0xff00ffff, "fm[%d]->countryNum = %d", i, fm[i]->countryNum);
	}
	m_Text.Draw(300, 420, 0xffff77ff, "bgms[0]->fileChar = %s", bgms[0]->fileChar);
//	m_Text.Draw(300, 440, 0xffff77ff, "jjj = %d", jjj);
	for (int i = 0;i < JoystickPlace.size();i++){
		m_Text.Draw(180, i * 20, 0xff00ffff, "JoystickPlace = %d", JoystickPlace[i]);
	}
	for (int i = 0;i < KeyPlace.size();i++){
		for (int j = 0;j < KeyPlace[i].size();j++){
			m_Text.Draw(0 + j * 60, i * 20, 0xff00ffff, "%d", KeyPlace[i][j]);
		}
	}
	for (int i = 0;i < JoystickPlaceCopy.size();i++){
		m_Text.Draw(180, i * 20, 0xff00ffff, "JoystickPlaceCopy = %d", JoystickPlaceCopy[i]);
	}
	for (int i = 0;i < KeyPlaceCopy.size();i++){
		for (int j = 0;j < KeyPlaceCopy[i].size();j++){
			m_Text.Draw(0 + j * 60, i * 20, 0xff00ffff, "%d", KeyPlaceCopy[i][j]);
		}
	}
	for (int i = 0;i < partyComa.size();i++){
		m_Text.Draw(120, i * 20, 0xff00ffff, "partyComa[%d] = %s", i, (LPCTSTR)partyComa[i]->COMDataName.c_str());
	}
	for (int i = 0;i < outComa.size();i++){
		m_Text.Draw(320, i * 20, 0xff00ffff, "outComa[%d] = %s", i, (LPCTSTR)outComa[i]->COMDataName.c_str());
	}
	for (int i = 0;i < PartyDirectSpeechNum.size();i++){
		m_Text.Draw(180, i * 20, 0xff00ffff, "PartyDirectSpeechNum[%d] = %d", i, PartyDirectSpeechNum[i]);
	}
	for (int i = 0;i < totalSwitch.size();i++){
		m_Text.Draw(180, i * 20, 0xff00ffff, "totalSwitch[%d] = %d", i, totalSwitch[i]);
	}
	for (int i = 0;i < mapProperty.size();i++){
		m_Text.Draw(180, i * 20, 0xff00ffff, "mapProperty[%d] = %d", i, mapProperty[i]);
	}
	for (int i = 0;i < ExtraEndNum.size();i++){
		m_Text.Draw(180, i * 20, 0xff00ffff, "ExtraEndNum[%d] = %d", i, ExtraEndNum[i]);
	}
*/

	
	//キャラテキスト描画
	for (int i = 0;i < chara.size();i++){
		chara[i]->Text(m_Text);
	}
		bk->Text(m_Text);
	//ＣＰＵ思考テキスト描画
	for (int i = 0;i < coma.size();i++){
		coma[i]->Text(m_Text);
	}
	//当たり判定領域テキスト
	for (int i = 0;i < chara.size();i++){
		for (int j = 0;j < chara[i]->sph.size();j++){
			chara[i]->sph[j]->Text(m_Text);
		}
	}
	//ガード領域テキスト
	for (int i = 0;i < chara.size();i++){
		for (int j = 0;j < chara[i]->gsp.size();j++){
			chara[i]->gsp[j]->Text(m_Text);
		}
	}
	//土台判定テキスト
	for (int i = 0;i < chara.size();i++){
		if (!chara[i]->status->objectOn) chara[i]->bsp->Text(m_Text);
	}
}
#endif	// _DEBUG

}

void CScreenStage::NoDraw()
{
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


	if (DRAW_MODE == 0){
		StretchBlt(hdcDirectX, (surfaceWIDTH - surfacebmp.bmWidth * surfaceMAG / 2) / 2, (surfaceHEIGHT - surfacebmp.bmHeight * surfaceMAG / 2) / 2, surfacebmp.bmWidth * surfaceMAG / 2, surfacebmp.bmHeight * surfaceMAG / 2, hdcSurface, 0, 0, surfacebmp.bmWidth, surfacebmp.bmHeight, SRCCOPY);
		main_Surface->ReleaseDC(hdcDirectX);
		
		//サーフェスへ転送
		hr = g_pD3DDevice->StretchRect( main_Surface, NULL, g_lpBackBuffer,
	                            NULL, D3DTEXF_NONE );
		if (FAILED(hr)){
			hr = g_pD3DDevice->GetRenderTargetData(main_Surface, g_lpBackBuffer);
		}
	}
}

void CScreenStage::Draw()
{
	//ＦＰＳ計測
	DWORD nowTime, progress, idealTime;
	
	nowTime = timeGetTime();
	progress = nowTime - beforeTime;
//	idealTime = (DWORD)(frames * 1000.0F / g
	if (progress >= 1000){
		FPS = frames;
		beforeTime = nowTime;
		frames = 0;
	}
	frames++;
	if (aria[11]){
		if (DRAW_MODE == 0){
			if (WINDOWED == 0){
				m_Text.Draw(0, 460 * GetSystemMetrics(SM_CYSCREEN) / 480, 0xffffffff, "FPS = %d", FPS);
			}else{
				m_Text.Draw(0, surfacebmp.bmHeight - 20, 0xffffffff, "FPS = %d", FPS);
			}
		}else{
			str = "FPS = ";
			string strr;
			char numcha[100];
			sprintf(numcha, "%d", FPS);
			strr = numcha;
			str.append(strr);		//文字を保存
			TextOut(hdcSurface, 0, surfacebmp.bmHeight - 20, (LPCTSTR)str.c_str(), str.size());
		}
	}

	if (DRAW_MODE == 0){
		// テキストを描画した後に呼び出す。
		m_Text.End();
		// 描画終了
		g_pD3DDevice->EndScene();
	
		// 画面更新
		g_pD3DDevice->Present(NULL, NULL, NULL, NULL);
	}
}

int CScreenStage::KeyboardButton(int Num, byte state)
{
	if (state == 0) return keyinp->kb[Num];
	else if (state == 1) return keyinp->kbPush[Num];
	else if (state == 2) return keyinp->kbPull[Num];
}

int CScreenStage::JoystickButton(int Num, byte state, int JoystickNum)
{
	if (Num == -1){
		if (state == 0) return keyinp->jbUp[JoystickNum];
		else if (state == 1) return keyinp->jbUpPush[JoystickNum];
		else if (state == 2) return keyinp->jbUpPull[JoystickNum];
	}else if (Num == -2){
		if (state == 0) return keyinp->jbDown[JoystickNum];
		else if (state == 1) return keyinp->jbDownPush[JoystickNum];
		else if (state == 2) return keyinp->jbDownPull[JoystickNum];
	}else if (Num == -3){
		if (state == 0) return keyinp->jbLeft[JoystickNum];
		else if (state == 1) return keyinp->jbLeftPush[JoystickNum];
		else if (state == 2) return keyinp->jbLeftPull[JoystickNum];
	}else if (Num == -4){
		if (state == 0) return keyinp->jbRight[JoystickNum];
		else if (state == 1) return keyinp->jbRightPush[JoystickNum];
		else if (state == 2) return keyinp->jbRightPull[JoystickNum];
	}else if (Num == 0){
		if (state == 0) return keyinp->jbB0[JoystickNum];
		else if (state == 1) return keyinp->jbB0Push[JoystickNum];
		else if (state == 2) return keyinp->jbB0Pull[JoystickNum];
	}else if (Num == 1){
		if (state == 0) return keyinp->jbB1[JoystickNum];
		else if (state == 1) return keyinp->jbB1Push[JoystickNum];
		else if (state == 2) return keyinp->jbB1Pull[JoystickNum];
	}else if (Num == 2){
		if (state == 0) return keyinp->jbB2[JoystickNum];
		else if (state == 1) return keyinp->jbB2Push[JoystickNum];
		else if (state == 2) return keyinp->jbB2Pull[JoystickNum];
	}else if (Num == 3){
		if (state == 0) return keyinp->jbB3[JoystickNum];
		else if (state == 1) return keyinp->jbB3Push[JoystickNum];
		else if (state == 2) return keyinp->jbB3Pull[JoystickNum];
	}else if (Num == 4){
		if (state == 0) return keyinp->jbB4[JoystickNum];
		else if (state == 1) return keyinp->jbB4Push[JoystickNum];
		else if (state == 2) return keyinp->jbB4Pull[JoystickNum];
	}else if (Num == 5){
		if (state == 0) return keyinp->jbB5[JoystickNum];
		else if (state == 1) return keyinp->jbB5Push[JoystickNum];
		else if (state == 2) return keyinp->jbB5Pull[JoystickNum];
	}else if (Num == 6){
		if (state == 0) return keyinp->jbB6[JoystickNum];
		else if (state == 1) return keyinp->jbB6Push[JoystickNum];
		else if (state == 2) return keyinp->jbB6Pull[JoystickNum];
	}else if (Num == 7){
		if (state == 0) return keyinp->jbB7[JoystickNum];
		else if (state == 1) return keyinp->jbB7Push[JoystickNum];
		else if (state == 2) return keyinp->jbB7Pull[JoystickNum];
	}else if (Num == 8){
		if (state == 0) return keyinp->jbB8[JoystickNum];
		else if (state == 1) return keyinp->jbB8Push[JoystickNum];
		else if (state == 2) return keyinp->jbB8Pull[JoystickNum];
	}else if (Num == 9){
		if (state == 0) return keyinp->jbB9[JoystickNum];
		else if (state == 1) return keyinp->jbB9Push[JoystickNum];
		else if (state == 2) return keyinp->jbB9Pull[JoystickNum];
	}else if (Num == 10){
		if (state == 0) return keyinp->jbB10[JoystickNum];
		else if (state == 1) return keyinp->jbB10Push[JoystickNum];
		else if (state == 2) return keyinp->jbB10Pull[JoystickNum];
	}else if (Num == 11){
		if (state == 0) return keyinp->jbB11[JoystickNum];
		else if (state == 1) return keyinp->jbB11Push[JoystickNum];
		else if (state == 2) return keyinp->jbB11Pull[JoystickNum];
	}else if (Num == 12){
		if (state == 0) return keyinp->jbB12[JoystickNum];
		else if (state == 1) return keyinp->jbB12Push[JoystickNum];
		else if (state == 2) return keyinp->jbB12Pull[JoystickNum];
	}else if (Num == 13){
		if (state == 0) return keyinp->jbB13[JoystickNum];
		else if (state == 1) return keyinp->jbB13Push[JoystickNum];
		else if (state == 2) return keyinp->jbB13Pull[JoystickNum];
	}else if (Num == 14){
		if (state == 0) return keyinp->jbB14[JoystickNum];
		else if (state == 1) return keyinp->jbB14Push[JoystickNum];
		else if (state == 2) return keyinp->jbB14Pull[JoystickNum];
	}else if (Num == 15){
		if (state == 0) return keyinp->jbB15[JoystickNum];
		else if (state == 1) return keyinp->jbB15Push[JoystickNum];
		else if (state == 2) return keyinp->jbB15Pull[JoystickNum];
	}
}



// 終了(ESCキーが押されたとき)
// 引数、戻値なし。
void CScreenStage::Exit(void)
{
	// 終了(WM_CLOSE)メッセージ送信
	::PostMessage(g_hWnd, WM_CLOSE, 0, 0);
}



//====================================================================
