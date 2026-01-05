#include	"..\Header\StdAfx.h"
#include	"..\Header\Stage.h"
#include	"..\Header\InitialSetting.h"
//====================================================================
//			Stage クラスの実装
//====================================================================
Stage::Stage(
		int countryNum,
		int areaNum,
		bool duelStageOn,
		bool specialOn
	)
{
	this->countryNum = countryNum;
	this->areaNum = areaNum;
	this->specialOn = specialOn;
	sprintf(cha1, "");
	sprintf(cha2, "");
	charaNum = 0;
	//ステージデータ読み込み
	if (!duelStageOn){
		if (!specialOn) sprintf(fileChar, "Stages/Stage%d-%d.txt", countryNum, areaNum);
		else sprintf(fileChar, "Stages/Stage%d-%ds.txt", countryNum, areaNum);
	}else{
		sprintf(fileChar, "Stages/DuelStage%d.txt", countryNum);
	}
//	do {
	fi.open(fileChar, ios::in | ios::binary);
	if (fi){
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
				strvec.push_back(strs);
				strs = "";
			}else{
				strs.append(cha1);		//文字を保存
			}
		}
		fi.close();
		fi.clear();
		
		//地形の高さデータを取得
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#HEIGHTSTART#") == 0) start = i;
//			if (strvec[i] == "#HEIGHT#") charaNum = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#HEIGHTEND#") == 0) end = i;
//			if (strvec[i] == "#HEIGHT#") charaNum = i;
		}
		topogHeight.resize(end - start - 1);
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			while (j != string::npos){
				i = strvec[g + start + 1].find(",",i) + 1;
				j = strvec[g + start + 1].find(",",i);
				str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
				char *stop;
				long l;
				l = strtol(str.c_str(), &stop, 16);
				topogHeight[g].push_back(l);
				str = "";
			}
			topogHeight[g].pop_back();
		}
	//	strvec.clear();
		topographyWidth = topogHeight[0].size();	//ステージの幅
		topographyDepth = topogHeight.size();	//ステージの奥行き


		//地形の傾斜データを取得
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#SLOPESTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#SLOPEEND#") == 0) end = i;
		}
		topogSlope.resize(end - start - 1);
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			while (j != string::npos){
				i = strvec[g + start + 1].find(",",i) + 1;
				j = strvec[g + start + 1].find(",",i);
				str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
				char *stop;
				long l;
				l = strtol(str.c_str(), &stop, 16);
				topogSlope[g].push_back(l);
				str = "";
			}
			topogSlope[g].pop_back();
		}

		//地形の床データを取得
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#FLOORSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#FLOOREND#") == 0) end = i;
		}
		topogFloor.resize(end - start - 1);
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			while (j != string::npos){
				i = strvec[g + start + 1].find(",",i) + 1;
				j = strvec[g + start + 1].find(",",i);
				str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
				char *stop;
				long l;
				l = strtol(str.c_str(), &stop, 16);
				topogFloor[g].push_back(l);
				str = "";
			}
			topogFloor[g].pop_back();
		}


		//左端の画面外領域取得
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#OUTSIDELEFTSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#OUTSIDELEFTEND#") == 0) end = i;
		}
		int i = 0;int j = 0;
		long l;
		str = "";
		i = strvec[start + 1].find(",",i) + 1;
		j = strvec[start + 1].find(",",i);
		str.append(strvec[start + 1].substr(i, j - i));		//文字を保存
		char *stop;
		outsideLeft = strtol(str.c_str(), &stop, 16);
		str = "";
		
		//アニメーションタイプ取得
		aniType = -1;
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#ANITYPESTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#ANITYPEEND#") == 0) end = i;
		}
		i = 0;j = 0;
		str = "";
		i = strvec[start + 1].find(",",i) + 1;
		j = strvec[start + 1].find(",",i);
		str.append(strvec[start + 1].substr(i, j - i));		//文字を保存
		if (end - start - 1 > 0) aniType = strtol(str.c_str(), &stop, 16);
		str = "";
		
		//空中地形の数と座標を取得
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#AIROBJECTCOORDINATESTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#AIROBJECTCOORDINATEEND#") == 0) end = i;
		}
		topogAirObjectHeight.resize(end - start - 1);
		topogAirObjectSlope.resize(end - start - 1);
		topogAirObjectFloor.resize(end - start - 1);
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			AirObjectX.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			AirObjectY.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			AirObjectZ.push_back(l);
			str = "";
		}
		
		//空中地形の高さデータを取得
		start = 0;
		end = 1;
		nextStart = 0;
		int thisSize = 0;
		for (int h = 0;h < topogAirObjectHeight.size();h++){
			for (int i = nextStart;i < strvec.size();i++){
				if ((LPCTSTR)strcmp(strvec[i].c_str(), "#AIROBJECTHEIGHTSTART#") == 0){
					start = i;
					break;
				}
			}
			for (int i = nextStart;i < strvec.size();i++){
				if ((LPCTSTR)strcmp(strvec[i].c_str(), "#AIROBJECTHEIGHTEND#") == 0){
					end = i;
					break;
				}
			}
			areaXTAV.push_back(end - start - 1);
			nextStart = end + 1;
//			if (end - start - 1 >= thisSize){
				topogAirObjectHeight[h].resize(end - start - 1);
//				thisSize = end - start - 1;
//			}
			for (int g = 0;g < end - start - 1;g++){
				int i = 0;int j = 0;
				while (j != string::npos){
					i = strvec[g + start + 1].find(",",i) + 1;
					j = strvec[g + start + 1].find(",",i);
					str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
					char *stop;
					long l;
					l = strtol(str.c_str(), &stop, 16);
					topogAirObjectHeight[h][g].push_back(l);
					str = "";
				}
				topogAirObjectHeight[h][g].pop_back();
			}
		}
		
		
		//空中地形の傾斜データを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int h = 0;h < topogAirObjectSlope.size();h++){
			for (int i = nextStart;i < strvec.size();i++){
				if ((LPCTSTR)strcmp(strvec[i].c_str(), "#AIROBJECTSLOPESTART#") == 0){
					start = i;
					break;
				}
			}
			for (int i = nextStart;i < strvec.size();i++){
				if ((LPCTSTR)strcmp(strvec[i].c_str(), "#AIROBJECTSLOPEEND#") == 0){
					end = i;
					break;
				}
			}
			nextStart = end + 1;
//			if (end - start - 1 > thisSize){
				topogAirObjectSlope[h].resize(end - start - 1);
//				thisSize = end - start - 1;
//			}
			for (int g = 0;g < end - start - 1;g++){
				int i = 0;int j = 0;
				while (j != string::npos){
					i = strvec[g + start + 1].find(",",i) + 1;
					j = strvec[g + start + 1].find(",",i);
					str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
					char *stop;
					long l;
					l = strtol(str.c_str(), &stop, 16);
					topogAirObjectSlope[h][g].push_back(l);
					str = "";
				}
				topogAirObjectSlope[h][g].pop_back();
			}
		}
		
		
		//空中地形の床データを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int h = 0;h < topogAirObjectFloor.size();h++){
			for (int i = nextStart;i < strvec.size();i++){
				if ((LPCTSTR)strcmp(strvec[i].c_str(), "#AIROBJECTFLOORSTART#") == 0){
					start = i;
					break;
				}
			}
			for (int i = nextStart;i < strvec.size();i++){
				if ((LPCTSTR)strcmp(strvec[i].c_str(), "#AIROBJECTFLOOREND#") == 0){
					end = i;
					break;
				}
			}
			nextStart = end + 1;
//			if (end - start - 1 > thisSize){
				topogAirObjectFloor[h].resize(end - start - 1);
//				thisSize = end - start - 1;
//			}
			for (int g = 0;g < end - start - 1;g++){
				int i = 0;int j = 0;
				while (j != string::npos){
					i = strvec[g + start + 1].find(",",i) + 1;
					j = strvec[g + start + 1].find(",",i);
					str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
					char *stop;
					long l;
					l = strtol(str.c_str(), &stop, 16);
					topogAirObjectFloor[h][g].push_back(l);
					str = "";
				}
				topogAirObjectFloor[h][g].pop_back();
			}
		}
		
		//オブジェクトグラフィックの取得
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#OBJECTDATASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#OBJECTDATAEND#") == 0) end = i;
		}
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			double d;
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			ObjectGX.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			ObjectGY.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			ObjectGWidth.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			ObjectGHeight.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			ObjectType.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			d = (double)(l - outsideLeft) * 16.0;
			ObjectSX.push_back(d);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			d = 406.0 - (double)(topographyDepth - l - 1) * 4.0;
			ObjectSY.push_back(d);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			d = (double)(l) * 2.0;
			ObjectSZ.push_back(d);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			d = (double)(l) * 16.0;
			ObjectSWidth.push_back(d);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			d = (double)(l) * 4.0;
			ObjectSDepth.push_back(d);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			d = (double)(l) * 2.0;
			ObjectSHeight.push_back(d);
			str = "";
		}
		
		
		//エリアチェンジデータを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#AREACHANGESTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#AREACHANGEEND#") == 0) end = i;
		}
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			double d;
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			AreachangeX.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			AreachangeY.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			AreachangeZ.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			AreachangeWidth.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			AreachangeDepth.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			AreachangeHeight.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			AreachangeCountry.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			AreachangeArea.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			AreachangePoint.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			AreachangeWall.push_back(l);
			str = "";
		}
		
		
		//立ち位置データを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#STANDPOINTSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#STANDPOINTEND#") == 0) end = i;
		}
		StandPointX.resize(end - start - 1);
		StandPointY.resize(end - start - 1);
		StandPointZ.resize(end - start - 1);
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			double d;
			for (int h = 0;h < playMaxNum;h++){
				i = strvec[g + start + 1].find(",",i) + 1;
				j = strvec[g + start + 1].find(",",i);
				str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
				l = strtol(str.c_str(), &stop, 16);
				StandPointX[g].push_back(l);
				str = "";
				i = strvec[g + start + 1].find(",",i) + 1;
				j = strvec[g + start + 1].find(",",i);
				str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
				l = strtol(str.c_str(), &stop, 16);
				StandPointY[g].push_back(l);
				str = "";
				i = strvec[g + start + 1].find(",",i) + 1;
				j = strvec[g + start + 1].find(",",i);
				str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
				l = strtol(str.c_str(), &stop, 16);
				StandPointZ[g].push_back(l);
				str = "";
			}
		}
		
		//エリア名を取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#COUNTRYNAMESTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#COUNTRYNAMEEND#") == 0) end = i;
		}
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			double d;
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			CountryName.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			str = "";
		}


		//フィールドタイプ取得
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#FIELDTYPESTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#FIELDTYPEEND#") == 0) end = i;
		}
		i = 0;j = 0;
		str = "";
		i = strvec[start + 1].find(",",i) + 1;
		j = strvec[start + 1].find(",",i);
		str.append(strvec[start + 1].substr(i, j - i));		//文字を保存
		fieldType = strtol(str.c_str(), &stop, 16);
		str = "";
		i = strvec[start + 1].find(",",i) + 1;
		j = strvec[start + 1].find(",",i);
		str.append(strvec[start + 1].substr(i, j - i));		//文字を保存
		colorType = strtol(str.c_str(), &stop, 16);
		str = "";
		i = strvec[start + 1].find(",",i) + 1;
		j = strvec[start + 1].find(",",i);
		str.append(strvec[start + 1].substr(i, j - i));		//文字を保存
		talkOn = strtol(str.c_str(), &stop, 16);
		str = "";
		i = strvec[start + 1].find(",",i) + 1;
		j = strvec[start + 1].find(",",i);
		str.append(strvec[start + 1].substr(i, j - i));		//文字を保存
		girlOn = strtol(str.c_str(), &stop, 16);
		str = "";

		//武器種類データを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#WEAPONTYPESTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#WEAPONTYPEEND#") == 0) end = i;
		}
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			double d;
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			WeaponType.push_back(l);
			str = "";
		}

		//武器位置データを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#WEAPONPOINTSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#WEAPONPOINTEND#") == 0) end = i;
		}
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			double d;
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			WeaponPointX.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			WeaponPointY.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			WeaponPointZ.push_back(l);
			str = "";
		}
		
		//雑魚出現領域データを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#FOLLOWERAREASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#FOLLOWERAREAEND#") == 0) end = i;
		}
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			double d;
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			FollowerAreaX.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			FollowerAreaY.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			FollowerAreaZ.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			FollowerAreaWidth.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			FollowerAreaDepth.push_back(l);
			str = "";
		}
		
		
		//敵等削除判定エリアを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#DELETEAREASTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#DELETEAREAEND#") == 0) end = i;
		}
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			double d;
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			DeleteAreaX.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			DeleteAreaY.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			DeleteAreaZ.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			DeleteAreaWidth.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			DeleteAreaDepth.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			DeleteAreaHeight.push_back(l);
			str = "";
		}
		
		
		//ボス出現位置データを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#BOSSPOINTSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#BOSSPOINTEND#") == 0) end = i;
		}
		BossPointX.resize(end - start - 1);
		BossPointY.resize(end - start - 1);
		BossPointZ.resize(end - start - 1);
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			double d;
			for (int h = 0;h < playMaxNum;h++){
				i = strvec[g + start + 1].find(",",i) + 1;
				j = strvec[g + start + 1].find(",",i);
				str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
				l = strtol(str.c_str(), &stop, 16);
				BossPointX[g].push_back(l);
				str = "";
				i = strvec[g + start + 1].find(",",i) + 1;
				j = strvec[g + start + 1].find(",",i);
				str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
				l = strtol(str.c_str(), &stop, 16);
				BossPointY[g].push_back(l);
				str = "";
				i = strvec[g + start + 1].find(",",i) + 1;
				j = strvec[g + start + 1].find(",",i);
				str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
				l = strtol(str.c_str(), &stop, 16);
				BossPointZ[g].push_back(l);
				str = "";
			}
		}
		
		
		//ショップデータを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#SHOPSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#SHOPEND#") == 0) end = i;
		}
		ShopPointX.resize(end - start - 1);
		ShopPointY.resize(end - start - 1);
		ShopPointZ.resize(end - start - 1);
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			double d;
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			ShopX.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			ShopY.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			ShopZ.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			ShopWidth.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			ShopDepth.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			ShopHeight.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			ShopType.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			ShopList.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			ShopWall.push_back(l);
			str = "";
			for (int h = 0;h < playMaxNum;h++){
				i = strvec[g + start + 1].find(",",i) + 1;
				j = strvec[g + start + 1].find(",",i);
				str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
				l = strtol(str.c_str(), &stop, 16);
				ShopPointX[g].push_back(l);
				str = "";
				i = strvec[g + start + 1].find(",",i) + 1;
				j = strvec[g + start + 1].find(",",i);
				str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
				l = strtol(str.c_str(), &stop, 16);
				ShopPointY[g].push_back(l);
				str = "";
				i = strvec[g + start + 1].find(",",i) + 1;
				j = strvec[g + start + 1].find(",",i);
				str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
				l = strtol(str.c_str(), &stop, 16);
				ShopPointZ[g].push_back(l);
				str = "";
			}
		}
		
		
		//ワープポイントデータを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#WARPSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#WARPEND#") == 0) end = i;
		}
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			double d;
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			WarpX.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			WarpY.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			WarpZ.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			WarpWidth.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			WarpDepth.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			WarpHeight.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			WarpWall.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			WarpSX.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			WarpSY.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			WarpSZ.push_back(l);
			str = "";
		}
		
		//果し合い立ち位置データを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#DUELSTANDPOINTSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#DUELSTANDPOINTEND#") == 0) end = i;
		}
		i = 0;j = 0;
		for (int h = 0;h < 8;h++){
			i = strvec[start + 1].find(",",i) + 1;
			j = strvec[start + 1].find(",",i);
			str.append(strvec[start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			DuelStandPointX.push_back(l);
			str = "";
			i = strvec[start + 1].find(",",i) + 1;
			j = strvec[start + 1].find(",",i);
			str.append(strvec[start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			DuelStandPointY.push_back(l);
			str = "";
			i = strvec[start + 1].find(",",i) + 1;
			j = strvec[start + 1].find(",",i);
			str.append(strvec[start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			DuelStandPointZ.push_back(l);
			str = "";
		}
		
		//ステージ時間データを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#TIMESTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#TIMEEND#") == 0) end = i;
		}
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			double d;
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 10);
			timeLength.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 10);
			if (l == -1) l = (int)(rand() * timeLength.back() / (1.0 + RAND_MAX));
			timeStart.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			timeLoop.push_back(l);
			str = "";
			time.push_back(timeStart.back());		//ステージの時間生成
		}
		
		
		//移動オブジェクト絵データを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#MOVEGRAPHICSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#MOVEGRAPHICEND#") == 0) end = i;
		}
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			double d;
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			moveGraphicGX.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			moveGraphicGY.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			moveGraphicGWidth.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			moveGraphicGHeight.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			d = (double)(l) * 16.0;
			moveGraphicX.push_back(d);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			d = (double)(l) * 4.0;
			moveGraphicY.push_back(d);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			d = (double)(l) * 2.0;
			moveGraphicZ.push_back(d);
			str = "";
		}
		
		//移動サウンドデータを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#MOVESOUNDSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#MOVESOUNDEND#") == 0) end = i;
		}
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			double d;
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
//			WCHAR spcWChar[200];
//			memset(spcWChar, 0, sizeof spcWChar);
//			MultiByteToWideChar(CP_UTF8, 0, str.c_str(), strlen(str.c_str())+1, spcWChar, (int)sizeof(spcWChar));
			stageSound.push_back(new EffectSound((LPSTR)str.c_str(), false));
			str = "";
		}
		
		//移動オブジェクトデータを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#MOVEOBJECTSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#MOVEOBJECTEND#") == 0) end = i;
		}
		moveObjectAttribute.resize(end - start - 1);
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			double d;
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			moveObjectType.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			moveObjectGraphic.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			d = (double)(l - outsideLeft) * 16.0;
			moveObjectX.push_back(d);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			d = 406.0 - (double)(topographyDepth - l - 1) * 4.0;
			moveObjectY.push_back(d);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			d = (double)(l) * 2.0;
			moveObjectZ.push_back(d);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			d = (double)(l) * 16.0;
			moveObjectWidth.push_back(d);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			d = (double)(l) * 4.0;
			moveObjectDepth.push_back(d);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			d = (double)(l) * 2.0;
			moveObjectHeight.push_back(d);
			for (int f = 0;f < 8;f++){
				str = "";
				i = strvec[g + start + 1].find(",",i) + 1;
				j = strvec[g + start + 1].find(",",i);
				str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
				l = strtol(str.c_str(), &stop, 16);
				moveObjectAttribute[g].push_back(l);
			}
			str = "";
		}
		
		//移動データを取得
		start = 0;
		end = 1;
		nextStart = 0;
		thisSize = 0;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#MOVESTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i].c_str(), "#MOVEEND#") == 0) end = i;
		}
		for (int g = 0;g < end - start - 1;g++){
			int i = 0;int j = 0;
			char *stop;
			long l;
			double d;
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			objectMoveTime.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 10);
			objectMovePassage.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			objectMoveObject.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 16);
			objectMoveAction.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 10);
			objectMove0.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 10);
			objectMove1.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 10);
			objectMove2.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 10);
			objectMove3.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 10);
			objectMove4.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 10);
			objectMove5.push_back(l);
			str = "";
			i = strvec[g + start + 1].find(",",i) + 1;
			j = strvec[g + start + 1].find(",",i);
			str.append(strvec[g + start + 1].substr(i, j - i));		//文字を保存
			l = strtol(str.c_str(), &stop, 10);
			objectMove6.push_back(l);
			str = "";
		}
		strvec.clear();
	}else{
		charaNum = 1000;
		char chaa[20];
		char chaaa[20];
		sprintf(chaa, "手前　%d", 7552);
		sprintf(chaaa, "枠　%d", 163);
		MessageBox(NULL,chaa,chaaa,MB_OK);
	}
//	}while(strvec.size() <= 0);
}

Stage::~Stage()
{
	while (!stageSound.empty()){
		delete stageSound.back();
		stageSound.pop_back();
	}
}

//キャラ情報取得
void Stage::StatusGet(
		Status *status
	)
{
	this->status.push_back(status);
}

//地形移動判定
void Stage::TopographyMove(
	)
{
	//ステージ移動
	for (int i = 0;i < objectMoveTime.size();i++){
		if (objectMovePassage[i] == time[objectMoveTime[i]]){
			if (objectMoveAction[i] == 0){		//オブジェクト移動
				status[objectMoveObject[i]]->moveX = (double)(objectMove0[i]) / 100.0;
				status[objectMoveObject[i]]->moveY = (double)(objectMove1[i]) / 100.0;
				status[objectMoveObject[i]]->moveZ = (double)(objectMove2[i]) / 100.0;
			}else if (objectMoveAction[i] == 1){		//グラフィック変更
				status[objectMoveObject[i]]->moveObjectGraphic = objectMove0[i];
			}else if (objectMoveAction[i] == 2){		//サウンド
				stageSound[objectMove0[i]]->play(status[objectMoveObject[i]]->x, status[objectMoveObject[i]]->y, status[objectMoveObject[i]]->z, status[objectMoveObject[i]]->moveX, status[objectMoveObject[i]]->moveY, status[objectMoveObject[i]]->moveZ, false);
			}else if (objectMoveAction[i] == 3){		//オブジェクトを初期位置に
				status[objectMoveObject[i]]->moveX = 0.0;
				status[objectMoveObject[i]]->moveY = 0.0;
				status[objectMoveObject[i]]->moveZ = 0.0;
				status[objectMoveObject[i]]->moveObjectGraphic = moveObjectGraphic[objectMoveObject[i]];
				status[objectMoveObject[i]]->x = moveObjectX[objectMoveObject[i]];
				status[objectMoveObject[i]]->y = moveObjectY[objectMoveObject[i]];
				status[objectMoveObject[i]]->z = moveObjectZ[objectMoveObject[i]];
				status[objectMoveObject[i]]->width = moveObjectWidth[objectMoveObject[i]];
				status[objectMoveObject[i]]->widthdefault = moveObjectWidth[objectMoveObject[i]];
				status[objectMoveObject[i]]->depth = moveObjectDepth[objectMoveObject[i]];
				status[objectMoveObject[i]]->height = moveObjectHeight[objectMoveObject[i]];
			}else if (objectMoveAction[i] == 4){		//地形変化
				if (objectMoveObject[i] < 0){
					for (int j = objectMove1[i];j <= objectMove3[i];j++){		//ｙ座標
						for (int h = objectMove0[i];h <= objectMove2[i];h++){		//ｘ座標
							topogHeight[j][h] = objectMove4[i];
							if (objectMove5[i] >= 0) topogSlope[j][h] = objectMove5[i];
							if (objectMove6[i] >= 0) topogFloor[j][h] = objectMove6[i];
						}
					}
				}else{	//空中地形
					for (int j = objectMove1[i];j <= objectMove3[i];j++){		//ｙ座標
						for (int h = objectMove0[i];h <= objectMove2[i];h++){		//ｘ座標
							topogAirObjectHeight[objectMoveObject[i]][j][h] = objectMove4[i];
							if (objectMove5[i] >= 0) topogAirObjectSlope[objectMoveObject[i]][j][h] = objectMove5[i];
							if (objectMove6[i] >= 0) topogAirObjectFloor[objectMoveObject[i]][j][h] = objectMove6[i];
						}
					}
				}
//				for (int j = 0;j <= status.size();j++){
//					TopographyMoveCheck(status[j], 0);
//					if () status[j]->topographyZ = TopographyHeightNow(status[j]->areaXOA, status[j]->areaYA, status[j]);
//				}
			}else if (objectMoveAction[i] == 5){		//空中地形移動
				AirObjectX[objectMoveObject[i]] += (double)(objectMove0[i]);
				AirObjectY[objectMoveObject[i]] += (double)(objectMove1[i]);
				AirObjectZ[objectMoveObject[i]] += (double)(objectMove2[i]);
			}
		}
	}
	
	
	
	//ステージ時間処理
	for (int i = 0;i < time.size();i++){
		if (time[i] < timeLength[i]) time[i]++;
		if (time[i] >= timeLength[i] && timeLoop[i]) time[i] = 0;
	}
}


//地形衝突状態判定
void Stage::TopographyHitCheck(
		Status *status
	)
{
	int areaXLB, areaXCB, areaXRB, areaYB, areaXLA, areaXCA, areaXRA, areaXOA, areaYA, areaXLC, areaXRC;		//座標を配列の添え字に変換
	double moveXdefault, moveYdefault;
	double topographyZB, topographyZAX, topographyZAY;
	moveXdefault = status->moveX;
	moveYdefault = status->moveY;
	//移動前
	if (status->x >= 0) areaXLB = (int)(status->x / 16.0) + outsideLeft;
	else areaXLB = (int)(status->x / 16.0) + outsideLeft - 1;
	if (status->x + status->width >= 0.0) areaXCB = (int)((status->x + status->width) / 16.0) + outsideLeft;
	else areaXCB = (int)((status->x + status->width) / 16.0) + outsideLeft - 1;
	if (status->x + status->width * 2.0 >= 0.0) areaXRB = (int)((status->x + status->width * 2.0) / 16.0) + outsideLeft;
	else areaXRB = (int)((status->x + status->width * 2.0) / 16.0) + outsideLeft - 1;
	areaYB = topographyDepth - (int)((406.0 - status->y) / 4.0) - 1;
	areaXOA = status->areaXOA;
	//移動後
	if ((status->weaponType == 1 && status->direc == 0) || (status->weaponType > 1 && status->direc == 1)){
//	if (status->moveX <= 0.0){
		areaXLA = areaXLB - 1;
		areaXCA = areaXCB - 1;
		areaXRA = areaXRB - 1;
	}else{
		areaXLA = areaXLB + 1;
		areaXCA = areaXCB + 1;
		areaXRA = areaXRB + 1;
	}
	if (status->moveY >= 0.0){
		areaYA = areaYB + 1;
	}else{
		areaYA = areaYB - 1;
	}
	moveZ = 0.0;
	//接触面
	if (status->x - 0.01 >= 0) areaXLC = (int)((status->x - 0.01) / 16.0) + outsideLeft;
	else areaXLC = (int)((status->x - 0.01) / 16.0) + outsideLeft - 1;
	if (status->x + 0.01 + status->width * 2.0 >= 0.0) areaXRC = (int)((status->x + 0.01 + status->width * 2.0) / 16.0) + outsideLeft;
	else areaXRC = (int)((status->x + 0.01 + status->width * 2.0) / 16.0) + outsideLeft - 1;
status->areaA = areaXLC;
	//移動前地形
	if (TopographyHeightNow(areaXLB, areaYB, status) >= TopographyHeightNow(areaXRB, areaYB, status) && TopographyHeightNow(areaXLB, areaYB, status) >= TopographyHeightNow(areaXCB, areaYB, status)) topographyZB = (double)(TopographyHeightNow(areaXLB, areaYB, status) * 2);
	else if (TopographyHeightNow(areaXCB, areaYB, status) >= TopographyHeightNow(areaXLB, areaYB, status) && TopographyHeightNow(areaXCB, areaYB, status) >= TopographyHeightNow(areaXRB, areaYB, status)) topographyZB = (double)(TopographyHeightNow(areaXCB, areaYB, status) * 2);
	else topographyZB = (double)(TopographyHeightNow(areaXRB, areaYB, status) * 2);
	//ｘ座標のみ移動した地形
	if (areaXRA >= topographyWidth || areaXLA < 0){
		topographyZAX = 2000.0;
	}else{
		if (TopographyHeightNow(areaXLA, areaYB, status) >= TopographyHeightNow(areaXRA, areaYB, status) && TopographyHeightNow(areaXLA, areaYB, status) >= TopographyHeightNow(areaXCA, areaYB, status)) topographyZAX = (double)(TopographyHeightNow(areaXLA, areaYB, status) * 2);
		else if (TopographyHeightNow(areaXCA, areaYB, status) >= TopographyHeightNow(areaXLA, areaYB, status) && TopographyHeightNow(areaXCA, areaYB, status) >= TopographyHeightNow(areaXRA, areaYB, status)) topographyZAX = (double)(TopographyHeightNow(areaXCA, areaYB, status) * 2);
		else topographyZAX = (double)(TopographyHeightNow(areaXRA, areaYB, status) * 2);
	}
	//ｙ座標のみ移動した地形
	if (areaYA >= topographyDepth || areaYA < 0){
		topographyZAY = 2000.0;
	}else{
		topographyZAY = (double)(TopographyHeightNow(areaXCB, areaYA, status) * 2);
	}
	
	//壁衝突判定
	if (status->wallXOn && topographyZAX != 2000.0 && !status->loseOn && !status->freezeOn && !status->coinOn){
		//電気壁
		if ((TopographyFloorNow(areaXRC + 1, areaYB, status) == 27 && TopographyHeightNow(areaXRC + 1, areaYB, status) * 2 > status->moveZ) || 
		(TopographyFloorNow(areaXLC - 1, areaYB, status) == 27 && TopographyHeightNow(areaXLC - 1, areaYB, status) * 2 > status->moveZ)){
			//吹っ飛び状態
			status->holdChara = -1;
			status->gravAcc = 0.5;
			status->takeType = 0;
			status->holdType = 0;
			status->reflecXOn = false;
			if (TopographyFloorNow(areaXRC + 1, areaYB, status) == 27) status->hitDirec = 1;
			else status->hitDirec = 0;
			status->takeWeaponType = 0;
			status->moveZ = 0.0;
			if (status->weaponType == 1){
				if (status->hitType != 64) status->jumpStart = true;
				status->hitType = 64;
				status->attackType = 0;
				status->count = 8;
				double damagePoint = 7.0 + (int)(rand() * 6 / (1.0 + RAND_MAX));
				status->damagePoint += damagePoint;
				status->sStatus -= damagePoint;		//ダメージ
				//体力が０を下回ると気力を消費して復活
				if (status->sStatus <= 0){
					int staminaMinus;
					staminaMinus = -status->sStatus;
					if (staminaMinus == 0) staminaMinus = 1;
					if (status->eStatus - staminaMinus * 4 <= 0 && status->eStatus - staminaMinus * 2 > 0){
						status->sStatus = (status->eStatus / 2 - staminaMinus) / 2;
						status->eStatus = 0;
					}else if (status->eStatus - staminaMinus * 4 > 0){
						status->sStatus = staminaMinus;
						status->eStatus -= staminaMinus * 4;
					}else{
						status->sStatus = 0;
						status->eStatus = 0;
					}
				}
			}else{
				status->hitType = 31;
				if (status->hitDirec == 0) status->moveX = 2.0;
				else status->moveX = -2.0;
			}
			status->movestate = 0;
			status->attackSucceed = false;
			status->attackHit = false;
			status->attackOnceSucceedOn = false;
			status->criticalHit = false;
			status->counterOn = false;
			status->takeStatus = NULL;
			status->holdStatus = NULL;
			sound[10]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		//針壁
		}else if ((TopographyFloorNow(areaXRC + 1, areaYB, status) == 26 && TopographyHeightNow(areaXRC + 1, areaYB, status) * 2 > status->moveZ) || 
		(TopographyFloorNow(areaXLC - 1, areaYB, status) == 26 && TopographyHeightNow(areaXLC - 1, areaYB, status) * 2 > status->moveZ) || 
		(TopographyFloorNow(areaXRC + 1, areaYB, status) == 28 && TopographyHeightNow(areaXRC + 1, areaYB, status) * 2 > status->moveZ) || 
		(TopographyFloorNow(areaXLC - 1, areaYB, status) == 28 && TopographyHeightNow(areaXLC - 1, areaYB, status) * 2 > status->moveZ)){
			//吹っ飛び状態
			status->holdChara = -1;
			status->gravAcc = 0.5;
			status->takeType = 0;
			status->holdType = 0;
			status->reflecXOn = false;
			if (TopographyFloorNow(areaXRC + 1, areaYB, status) == 26 || TopographyFloorNow(areaXRC + 1, areaYB, status) == 28) status->hitDirec = 1;
			else status->hitDirec = 0;
			status->takeWeaponType = 0;
			status->jumpStart = true;
			if (status->weaponType == 1){
				if (TopographyFloorNow(areaXRC + 1, areaYB, status) == 26 || 
				TopographyFloorNow(areaXLC - 1, areaYB, status) == 26){
					status->hitType = 61;
				}else{
					status->hitType = 2;
				}
				status->attackType = 0;
				status->moveZ = 0.0;
				double damagePoint = 5.0 + (int)(rand() * 6 / (1.0 + RAND_MAX));
				status->damagePoint += damagePoint;
				status->sStatus -= damagePoint;		//ダメージ
				//体力が０を下回ると気力を消費して復活
				if (status->sStatus <= 0){
					int staminaMinus;
					staminaMinus = -status->sStatus;
					if (staminaMinus == 0) staminaMinus = 1;
					if (status->eStatus - staminaMinus * 4 <= 0 && status->eStatus - staminaMinus * 2 > 0){
						status->sStatus = (status->eStatus / 2 - staminaMinus) / 2;
						status->eStatus = 0;
					}else if (status->eStatus - staminaMinus * 4 > 0){
						status->sStatus = staminaMinus;
						status->eStatus -= staminaMinus * 4;
					}else{
						status->sStatus = 0;
						status->eStatus = 0;
					}
				}
			}else{
				status->hitType = 31;
				if (status->hitDirec == 0) status->moveX += 0.5;
				else status->moveX -= 0.5;
			}
			status->movestate = 0;
			status->attackSucceed = false;
			status->attackHit = false;
			status->attackOnceSucceedOn = false;
			status->criticalHit = false;
			status->counterOn = false;
			status->takeStatus = NULL;
			status->holdStatus = NULL;
			sound[10]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
		}else if (status->movestate == 2 || ((status->hitType == 44 || status->hitType == 62 || status->attackType == 114 || status->attackType == -114 || status->attackType == 117) && status->z - status->topographyZ - status->floatZ == 0)){
			//マット反射
			status->reflecXOn = false;
			if ((status->direc == 1 && TopographyFloorNow(areaXRA, areaYB, status) == 25 && TopographyHeightNow(areaXRA, areaYB, status) * 2 > status->moveZ) || 
			(status->direc == 0 && TopographyFloorNow(areaXLA, areaYB, status) == 25 && TopographyHeightNow(areaXLA, areaYB, status) * 2 > status->moveZ)){
				status->direc = abs(status->direc - 1);
				status->hitDirec = abs(status->hitDirec - 1);
				status->moveX = -status->moveX;
			}else{
				//吹っ飛び状態
				status->holdChara = -1;
				status->takeType = 0;
				status->hitDirec = status->direc;
				status->takeWeaponType = 0;
				status->hitType = 22;
				status->attackType = 0;
				status->count = 0;
				status->movestate = 0;
				status->jumpStart = true;
				status->moveZ = 0.0;
			}
		//必殺シュートの反射は必ず確認
		}else if (status->weaponType >= 11 && (status->hitType == 13 || status->hitType == 26 || status->hitType == 53 || status->hitType == 56 || status->hitType == 58 || status->hitType == 77 || status->hitType == 78)){
			status->reflecXOn = false;
			status->hitType = 17;
		}else if (status->hitType == 73){
			status->reflecXOn = false;
			status->hitType = 17;
		}
	}
	
	//地形ダメージ判定
	int floorOA = TopographyFloorNow(areaXOA, areaYB, status);
	if (status->holdType == 0 && status->z <= status->topographyZ + status->floatZ && !status->baseOn){
		//溶岩判定
		if (floorOA == 22 && status->movestate != 3 && status->movestate != 4){
			if (status->weaponType == 1 && status->hitType == 0){
				if (status->sStatus > 0 && !status->coolerOn) status->damagePoint = (double)(status->sStatus) / 4.0 + 0.75;
				status->sStatus -= (int)(status->damagePoint);		//ダメージ
				if (status->sStatus > 0){
					//ジャンプ状態
					status->hitType = 0;
					status->attackType = 0;
					status->count = 0;
					status->movestate = 3;
					status->jumpStart = true;
					status->moveZ = 0.0;
					sound[15]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				}else{
					//ダウン状態
					status->gravAcc = 0.5;
					status->takeChara = -1;
					status->movestateGet = 0;		//投げられ時の投げ相手の移動状態
					status->tStatusGet = 0;			//投げられ時の投げ相手の武器投げ力
					status->aStatusGet = 0;			//投げられ時の投げ相手の素早さ
					status->jStatusGet = 0;			//投げられ時の投げ相手のばね
					if (status->downCount == 0) status->downCount = (432 - (status->eStatus + status->sStatus / 4 + status->eMStatus / 4)) / 3;
					if (status->downCount > 432) status->downCount = 0;
					status->count = 15;
					status->holdChara = -1;
					status->takeType = 0;
					status->hitDirec = status->direc;
					status->takeWeaponType = 0;
					status->hitType = 11;
					status->attackType = 0;
					status->count = 0;
					status->movestate = 0;
					sound[10]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				}
				//体力が０を下回ると気力を消費して復活
				if (status->sStatus <= 0){
					status->sStatus = status->eStatus / 8;
					status->eStatus = status->eStatus / 2;
				}
			}else if (status->weaponType == 17){	//花火に着火
				if (!status->merikenOn) status->magicCount = 224;
				status->merikenOn = true;
				status->magicCount--;
			}
		//針床判定
		}else if ((floorOA == 26 || floorOA == 27 || floorOA == 28 || floorOA == 33) && ((status->movestate != 3 && status->movestate != 4) || status->hitType == 0)){
			status->gravAcc = 0.5;
			status->takeChara = -1;
			status->movestateGet = 0;		//投げられ時の投げ相手の移動状態
			status->tStatusGet = 0;			//投げられ時の投げ相手の武器投げ力
			status->aStatusGet = 0;			//投げられ時の投げ相手の素早さ
			status->jStatusGet = 0;			//投げられ時の投げ相手のばね
			status->holdChara = -1;
			status->takeType = 0;
			status->downCount = 0;
			if (status->screenX > 304.0) status->hitDirec = 1;
			else status->hitDirec = 0;
			status->takeWeaponType = 0;
			status->attackType = 0;
			status->count = 0;
			status->movestate = 0;
			status->jumpStart = true;
			sound[10]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
			if (status->weaponType > 1){
				if (floorOA == 33){
					status->hitType = 88;
					status->moveY = 2.0;
				}else{
					status->hitType = 31;
					if (status->hitDirec == 0) status->moveX = 4.0;
					else status->moveX = -4.0;
				}
				status->takeStatus = NULL;
				status->holdStatus = NULL;
				status->takeType = 0;
				status->holdType = 0;
			}else{
				if (floorOA == 26) status->hitType = 61;
				else if (floorOA == 27) status->hitType = 64;
				else if (floorOA == 28) status->hitType = 2;
				else if (floorOA == 33) status->hitType = 71;
				double damagePoint;
				if (floorOA == 27) damagePoint = 7.0 + (int)(rand() * 6 / (1.0 + RAND_MAX));
				else damagePoint = 5.0 + (int)(rand() * 6 / (1.0 + RAND_MAX));
				status->damagePoint += damagePoint;
				status->sStatus -= damagePoint;		//ダメージ
				//体力が０を下回ると気力を消費して復活
				if (status->sStatus <= 0){
					int staminaMinus;
					staminaMinus = -status->sStatus;
					if (staminaMinus == 0) staminaMinus = 1;
					if (status->eStatus - staminaMinus * 4 <= 0 && status->eStatus - staminaMinus * 2 > 0){
						status->sStatus = (status->eStatus / 2 - staminaMinus) / 2;
						status->eStatus = 0;
					}else if (status->eStatus - staminaMinus * 4 > 0){
						status->sStatus = staminaMinus;
						status->eStatus -= staminaMinus * 4;
					}else{
						status->sStatus = 0;
						status->eStatus = 0;
					}
				}
			}
		}
	}
	if ((floorOA == 22) && status->weaponType > 1 && status->z - status->topographyZ - status->floatZ == 0.0 && status->holdType == 0 && status->moveX == 0.0 && status->moveY == 0.0 && status->moveZ == 0.0) status->deleteFloorOn = true;
	else status->deleteFloorOn = false;
	//天井衝突処理
	double mz = status->moveZ;
	for (int i = 0;i < topogAirObjectHeight.size();i++){
		for (int j = areaXLA;j <= areaXRA;j++){
			if (j >= AirObjectX[i] && j < topogAirObjectHeight[i][0].size() + AirObjectX[i] && 
			areaYB >= AirObjectY[i] && areaYB < topogAirObjectHeight[i].size() + AirObjectY[i]){
				int thisfloor = TopographyFloorNow(status->areaXOA, status->areaYA, (double)(AirObjectZ[i] * 2), status->height);
				if (thisfloor == 36){	//針天井
					if ((double)(AirObjectZ[i] * 2) <= status->z + status->height * 2.0 + 2.0002 && (double)(AirObjectZ[i] * 2) >= status->z){
						status->z = (double)(AirObjectZ[i] * 2) - status->height * 2.0 - 2.0003;
						status->moveZ = -2.0;
						if (status->weaponType == 1 && status->hitType != 25 && status->hitType != 26 && status->hitType != 27 && !status->loseOn && !status->freezeOn && !status->coinOn){
							status->hitType = 22;
							status->gravAcc = 0.5;
							status->takeChara = -1;
							status->movestateGet = 0;		//投げられ時の投げ相手の移動状態
							status->tStatusGet = 0;			//投げられ時の投げ相手の武器投げ力
							status->aStatusGet = 0;			//投げられ時の投げ相手の素早さ
							status->jStatusGet = 0;			//投げられ時の投げ相手のばね
							status->holdChara = -1;
							status->takeType = 0;
							status->downCount = 0;
							if (status->screenX > 304.0) status->hitDirec = 1;
							else status->hitDirec = 0;
							status->takeWeaponType = 0;
							status->attackType = 0;
							status->count = 0;
							status->movestate = 0;
							sound[10]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
							double damagePoint = 5.0 + (int)(rand() * 6 / (1.0 + RAND_MAX));
							status->damagePoint += damagePoint;
							status->sStatus -= damagePoint;		//ダメージ
							//体力が０を下回ると気力を消費して復活
							if (status->sStatus <= 0){
								int staminaMinus;
								staminaMinus = -status->sStatus;
								if (staminaMinus == 0) staminaMinus = 1;
								if (status->eStatus - staminaMinus * 4 <= 0 && status->eStatus - staminaMinus * 2 > 0){
									status->sStatus = (status->eStatus / 2 - staminaMinus) / 2;
									status->eStatus = 0;
								}else if (status->eStatus - staminaMinus * 4 > 0){
									status->sStatus = staminaMinus;
									status->eStatus -= staminaMinus * 4;
								}else{
									status->sStatus = 0;
									status->eStatus = 0;
								}
							}
							if (status->holdType > 0 && status->holdStatus){
								status->holdStatus->takeType = 0;
								status->holdStatus->gravAcc = 0.5;
								status->holdStatus->takeStatus = NULL;
								status->holdStatus = NULL;
								status->holdType = 0;
								status->downCount -= 60;	//ダウン状態短縮
							}
						}else if (status->weaponType > 1 && status->holdType == 0){
							status->hitType = 31;
						}
						status->areachangeHide = false;
					}
				}else if (status->weaponType == 1 && status->holdType > 0 && status->holdStatus){
					if ((double)(AirObjectZ[i] * 2) <= status->z + status->height * 2.0 && (double)(AirObjectZ[i] * 2) > status->z){
						status->z = (double)(AirObjectZ[i] * 2) - status->height * 2.0 - 0.1;
	//					status->hitType = 17;
	//					status->holdType = 152;
						status->holdStatus->takeType = 0;
						if (status->weaponType == 1 && (status->hitType == 25 || status->hitType == 26 || status->loseOn)){
						}else{
							status->hitType = 22;
							status->jumpStart = true;
						}
						status->downCount -= 60;	//ダウン状態短縮
						status->holdStatus->gravAcc = 0.5;
						status->holdStatus->takeStatus = NULL;
						status->holdStatus = NULL;
						status->areachangeHide = false;
						status->holdType = 0;
					}else if ((double)(AirObjectZ[i] * 2) < status->z + status->height * 2.0 && (double)(AirObjectZ[i] * 2 + topogAirObjectHeight[i][areaYB - AirObjectY[i]][j - AirObjectX[i]] * 2) > status->z){
						status->holdStatus->takeType = 0;
						if (status->weaponType == 1 && (status->hitType == 25 || status->hitType == 26 || status->loseOn)){
						}else{
							status->hitType = 22;
							status->jumpStart = true;
						}
						status->downCount -= 60;	//ダウン状態短縮
						status->holdStatus->gravAcc = 0.5;
						status->holdStatus->takeStatus = NULL;
						status->holdStatus = NULL;
						status->areachangeHide = false;
						status->holdType = 0;
					}
				}else if ((status->weaponType == 1 && status->hitType != 25 && status->hitType != 26 && status->hitType != 27 && !status->loseOn && !status->freezeOn && !status->coinOn) || 
				status->weaponType > 1){
					if ((double)(AirObjectZ[i] * 2) <= status->z + status->height * 2.0 + 2.0002 && (double)(AirObjectZ[i] * 2) >= status->z){
						if (thisfloor == 35){	//プレス天井
							if (status->weaponType > 1){
								if (status->hitType != 61) status->jumpCount = 64;
								status->hitType = 61;
							}else{
								if (status->hitType != 32) sound[40]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
								status->hitType = 32;
								status->downCount = 120;
								status->count = 48;
							}
							status->takeStatus = NULL;
							status->takeType = 0;
							status->takeWeaponType = 0;
							status->attackWait = 0;
							status->attackWaitCount = 0;
							status->areachangeHide = false;
						}
					}
				}
			}
		}
	}
}


//地形移動状態判定
void Stage::TopographyMoveCheck(
		Status *status,
		short accelType
	)
{
	//持ち上げられ状態は完全に相手に依存
	if (status->holdType){
		status->moveX = 0.0;
		status->moveY = 0.0;
		status->moveZ = 0.0;
//		return;
	}
	//壁反射
	if (status->reflecXOn){
		status->moveX = -status->moveReflecX;
		status->moveReflecX = 0.0;
		//必殺技反射
		if (status->hitType == 27 || status->hitType == 28 || status->hitType == 29 || status->hitType == 30 || status->hitType == 31 || status->hitType == 39 || status->hitType == 42 || status->hitType == 46 || status->hitType == 47 || status->hitType == 79 || status->hitType == 80 || status->hitType == 81 || status->hitType == 82) status->direc = abs(status->direc - 1);
//		else if ((!status->hitType && ((status->moveX > 0.0 && status->direc == 0) || (status->moveX < 0.0 && status->direc == 1))) || status->hitType != 0 || (status->weaponType > 1 && status->weaponType < 11)) status->direc = abs(status->direc - 1);
		else if (!status->hitType || status->weaponType < 11) status->direc = abs(status->direc - 1);
		status->hitDirec = abs(status->hitDirec - 1);
	}
	status->reflecXOn = false;
	int areaXLB, areaXCB, areaXRB, areaYB, areaXLA, areaXCA, areaXRA, areaYA, areaXTB, areaXTAX, areaXTAY, areaXTA, areaXOB, areaXOA, areaXOAX, areaXOAY;		//座標を配列の添え字に変換
	double moveXdefault, moveYdefault, moveZdefault;
	double topographyZB, topographyZAX, topographyZAY, topographyZAXY;
	double topographyZSB, topographyZSAX, topographyZSAY, topographyZSAXY;
	double topographyZEBX, topographyZEAX, topographyZEBY, topographyZEAY, topographyZEBYX, topographyZEAYX, topographyZEBXY, topographyZEAXY, topographyZEBXE, topographyZEAXE;
	double topographyZEL, topographyZER;
	double topographyZEW;
	double topographyZWB, topographyZWAX, topographyZWAY, topographyZWAXY;
	int topographySB, topographySAX, topographySAY, topographySAXY;
	int topographySEB, topographySEA;
	bool wallXOn, wallYOn;
	bool wallXOKOn, wallYOKOn;
	double marginX, marginY;
	int spaceNumX, spaceNumY;
	bool smoothZEOn;
	bool smoothOn;
	bool standSmooth;
	bool standSmoothElse;
	double floatZB;
	int k = 0;
	int start, end;
	moveXdefault = status->moveX;
	moveYdefault = status->moveY;
	moveZdefault = status->moveZ;
	status->wallXOn = false;
	status->wallYOn = false;
	//移動前
	if (status->x >= 0.0) areaXLB = (int)(status->x / 16.0) + outsideLeft;
	else areaXLB = (int)(status->x / 16.0) + outsideLeft - 1;
	if (status->x + status->widthdefault >= 0.0) areaXCB = (int)((status->x + status->widthdefault) / 16.0) + outsideLeft;
	else areaXCB = (int)((status->x + status->widthdefault) / 16.0) + outsideLeft - 1;
	if (status->x + status->widthdefault * 2.0 - 0.0001 >= 0.0) areaXRB = (int)((status->x + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft;
	else areaXRB = (int)((status->x + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft - 1;
	areaYB = topographyDepth - 1 - (int)((406.0 - status->y) / 4.0);
	//移動後
	if (status->x + status->moveX >= 0.0) areaXLA = (int)((status->x + status->moveX) / 16) + outsideLeft;
	else areaXLA = (int)((status->x + status->moveX) / 16.0) + outsideLeft - 1;
	if (status->x + status->moveX + status->widthdefault >= 0.0) areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft;
	else areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft - 1;
	if (status->x + status->moveX + status->widthdefault * 2.0 - 0.0001 >= 0.0) areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft;
	else areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft - 1;
	if (topographyDepth * 4.0 - 0.0 >= 406.0 - status->y - status->moveY) areaYA = topographyDepth - 1 - (int)((406.0 - status->y - status->moveY) / 4.0);
	else areaYA = -1;
//	else areaYA = topographyDepth - (int)((406 - status->y - status->moveY) / 4) - 2;
//	areaYA = topographyDepth - (int)((406 - status->y - status->moveY) / 4) - 1;
	
	moveZ = 0.0;
	
	status->areaXLB = status->areaXLA;
	status->areaXCB = status->areaXCA;
	status->areaXRB = status->areaXRA;
	status->areaXOB = status->areaXOA;
	status->areaYB = status->areaYA;

	//画面外処理
//	if (areaYA >= topographyDepth || areaYA < 0){
//		if (moveYdefault > 0){
		if (areaYA >= topographyDepth){
//			status->moveY = (406.0 - (double)((topographyDepth - areaYA) * 4)) - status->y;
			status->moveY = -(double)((areaYA - topographyDepth) * 4);
			areaYA = topographyDepth - 1;
		}else if (areaYA < 0){
//			status->moveY = (406.0 - (double)((topographyDepth - areaYA) * 4)) - status->y + 0.001;
			status->moveY = -(double)(areaYA * 4);
			areaYA = 0;
		}
//	}
	//画面外処理
	if (areaXRA >= topographyWidth || areaXLA < 0){
//		if (moveXdefault > 0){
		if (areaXRA >= topographyWidth){
			if (areaXRB >= topographyWidth && !status->holdStatus){	//持ち上げられてた等で最初からめり込んでた場合、手放し落としと投げられを分ける
				status->reflecXOn = true;
				status->moveReflecX = 8.0;
			}
			if (areaXRA - outsideLeft >= 0) status->moveX = (double)((topographyWidth - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
			else status->moveX = (double)((topographyWidth - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
			if (status->x + status->moveX >= 0.0) areaXLA = (int)((status->x + status->moveX) / 16) + outsideLeft;
			else areaXLA = (int)((status->x + status->moveX) / 16.0) + outsideLeft - 1;
			if (status->x + status->moveX + status->widthdefault >= 0.0) areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft;
			else areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft - 1;
			if (status->x + status->moveX + status->widthdefault * 2.0 - 0.0001 >= 0.0) areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft;
			else areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft - 1;
		}else{
			if (areaXLB < 0 && !status->holdStatus){	//持ち上げられてた等で最初からめり込んでた場合
				status->reflecXOn = true;
				status->moveReflecX = -8.0;
			}
			if (areaXLB - outsideLeft >= 0) status->moveX = (double)(-outsideLeft * 16) - status->x + 0.0001;
			else status->moveX = (double)(-outsideLeft * 16) - status->x + 0.0001;
			if (status->x + status->moveX >= 0.0) areaXLA = (int)((status->x + status->moveX) / 16) + outsideLeft;
			else areaXLA = (int)((status->x + status->moveX) / 16.0) + outsideLeft - 1;
			if (status->x + status->moveX + status->widthdefault >= 0.0) areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft;
			else areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft - 1;
			if (status->x + status->moveX + status->widthdefault * 2.0 - 0.0001 >= 0.0) areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft;
			else areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft - 1;
		}
		if (status->moveX >= -0.0002 && status->moveX <= 0.0002) status->moveX = 0.0;
//	char chaa[200];
//	char chaaa[200];
//	sprintf(chaaa, "枠　%fd", status->moveX);
//	sprintf(chaa, "手前　%fd　%d　%fd", (double)(((int)(topogHeight[0]).size() - outsideLeft) * 16), status->widthdefault * 2, status->x);
//	MessageBox(NULL,chaa,chaaa,MB_OK);
	}


	
	//移動前地形
	//基本高さ
	ThisTopography(
		0.0,
		0.0,
		areaXTB,
		areaXOB,
		topographySB,
		topographyZB,
		topographyZSB,
		topographyZWB,
		standSmoothElse,
		status
	);
	//土台乗り状態時
	if (status->baseOn){
		topographyZB = status->topographyZ;
		topographyZSB = status->topographyZ;
		topographyZWB = status->topographyZW;
	}
	


	//壁めり込み処理
	if (topographyZB - status->z >= 256.0){
		if (areaYB < 0){
			areaYB = 0;
			status->y = 406.0 - (double)((topographyDepth - 0) * 4);
		}else if (areaYB >= topographyDepth){
			areaYB = topographyDepth - 1;
			status->y = 406.0 - (double)((topographyDepth - (topographyDepth - 1)) * 4);
		}else if (areaXLB < 0){
			status->x = (double)((0 - outsideLeft) * 16);
			if (status->x >= 0.0) areaXLB = (int)(status->x / 16.0) + outsideLeft;
			else areaXLB = (int)(status->x / 16.0) + outsideLeft - 1;
			if (status->x + status->widthdefault >= 0.0) areaXCB = (int)((status->x + status->widthdefault) / 16.0) + outsideLeft;
			else areaXCB = (int)((status->x + status->widthdefault) / 16.0) + outsideLeft - 1;
			if (status->x + status->widthdefault * 2.0 - 0.0001 >= 0.0) areaXRB = (int)((status->x + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft;
			else areaXRB = (int)((status->x + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft - 1;
		}else if (areaXRB >= topographyWidth){
			status->x = (double)((topographyWidth - 1 - outsideLeft) * 16) - status->widthdefault * 2.0;
			if (status->x >= 0.0) areaXLB = (int)(status->x / 16.0) + outsideLeft;
			else areaXLB = (int)(status->x / 16.0) + outsideLeft - 1;
			if (status->x + status->widthdefault >= 0.0) areaXCB = (int)((status->x + status->widthdefault) / 16.0) + outsideLeft;
			else areaXCB = (int)((status->x + status->widthdefault) / 16.0) + outsideLeft - 1;
			if (status->x + status->widthdefault * 2.0 - 0.0001 >= 0.0) areaXRB = (int)((status->x + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft;
			else areaXRB = (int)((status->x + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft - 1;
		}
		int left = 0;
		int right = 0;
		int XCB = areaXCB;
		int XLB = areaXLB;
		int XRB = areaXRB;
		bool xOK = false;
		while (XLB - ++left >= 0){
			bool heightOk = true;
			for (int i = XLB;i < XRB;i++){
				if (topogHeight[areaYB][i - left] * 2.0 > status->z){
					heightOk = false;
					break;
				}
			}
			if (heightOk){
				xOK = true;
				break;
			}
		}
		while (XRB + ++right < topographyWidth){
			bool heightOk = true;
			for (int i = XLB;i < XRB;i++){
				if (topogHeight[areaYB][i + right] * 2.0 > status->z){
					heightOk = false;
					break;
				}
			}
			if (heightOk){
				xOK = true;
				break;
			}
		}
		//ｘ方向スライドで対応できる場合
		if (status->hitType != 32 && status->hitType != 61){		//潰され時はスライドしない
			if (xOK){
				if (left < right){	//左方向へスライド
					status->x = (double)((XLB - left - outsideLeft) * 16);
				}else{	//右方向へスライド
					status->x = (double)((XLB + right - outsideLeft) * 16);
				}
			}else{
				int back = 0;
				int front = 0;
				int YB = areaYB;
				bool yOK = false;
				while (YB - ++back >= 0){
					bool heightOk = true;
					for (int i = XLB;i < XRB;i++){
						if (topogHeight[YB - back][i] * 2.0 > status->z){
							heightOk = false;
							break;
						}
					}
					if (heightOk){
						yOK = true;
						break;
					}
				}
				while (YB + ++front < topographyDepth){
					bool heightOk = true;
					for (int i = XLB;i < XRB;i++){
						if (topogHeight[YB + front][i] * 2.0 > status->z){
							heightOk = false;
							break;
						}
					}
					if (heightOk){
						yOK = true;
						break;
					}
				}
				if (yOK){
					if (back < front){	//奥方向へスライド
						status->y = 406.0 - (double)((topographyDepth - (YB - back)) * 4);
					}else{	//手前方向へスライド
						status->y = 406.0 - (double)((topographyDepth - (YB + front)) * 4);
					}
				}
			}
		}
		//再取得
		//移動前
		if (status->x >= 0.0) areaXLB = (int)(status->x / 16.0) + outsideLeft;
		else areaXLB = (int)(status->x / 16.0) + outsideLeft - 1;
		if (status->x + status->widthdefault >= 0.0) areaXCB = (int)((status->x + status->widthdefault) / 16.0) + outsideLeft;
		else areaXCB = (int)((status->x + status->widthdefault) / 16.0) + outsideLeft - 1;
		if (status->x + status->widthdefault * 2.0 - 0.0001 >= 0.0) areaXRB = (int)((status->x + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft;
		else areaXRB = (int)((status->x + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft - 1;
		areaYB = topographyDepth - 1 - (int)((406.0 - status->y) / 4.0);
		//移動後
		if (status->x + status->moveX >= 0.0) areaXLA = (int)((status->x + status->moveX) / 16) + outsideLeft;
		else areaXLA = (int)((status->x + status->moveX) / 16.0) + outsideLeft - 1;
		if (status->x + status->moveX + status->widthdefault >= 0.0) areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft;
		else areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft - 1;
		if (status->x + status->moveX + status->widthdefault * 2.0 - 0.0001 >= 0.0) areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft;
		else areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft - 1;
		if (topographyDepth * 4.0 - 0.0 >= 406.0 - status->y - status->moveY) areaYA = topographyDepth - 1 - (int)((406.0 - status->y - status->moveY) / 4.0);
		else areaYA = -1;
		status->areaXLB = status->areaXLA;
		status->areaXCB = status->areaXCA;
		status->areaXRB = status->areaXRA;
		status->areaXOB = status->areaXOA;
		status->areaYB = status->areaYA;
	
		//画面外処理、キャストを忘れない！
		if (areaYA >= topographyDepth){
			status->moveY = (406.0 - (double)((topographyDepth - areaYA) * 4)) - status->y;
			areaYA = topographyDepth - 1;
		}else if (areaYA < 0){
			status->moveY = (406.0 - (double)((topographyDepth - areaYB) * 4)) - status->y + 0.001;
			areaYA = 0;
		}
		//画面外処理、キャストを忘れない！
		if (areaXRA >= topographyWidth || areaXLA < 0){
			if (areaXRA >= topographyWidth){
				if (areaXRB >= topographyWidth && !status->holdStatus){	//持ち上げられてた等で最初からめり込んでた場合、手放し落としと投げられを分ける
					status->reflecXOn = true;
					status->moveReflecX = 8.0;
				}
				if (areaXRA - outsideLeft >= 0) status->moveX = (double)((topographyWidth - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
				else status->moveX = (double)((topographyWidth - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
				if (status->x + status->moveX >= 0.0) areaXLA = (int)((status->x + status->moveX) / 16) + outsideLeft;
				else areaXLA = (int)((status->x + status->moveX) / 16.0) + outsideLeft - 1;
				if (status->x + status->moveX + status->widthdefault >= 0.0) areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft;
				else areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft - 1;
				if (status->x + status->moveX + status->widthdefault * 2.0 - 0.0001 >= 0.0) areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft;
				else areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft - 1;
			}else{
				if (areaXLB < 0 && !status->holdStatus){	//持ち上げられてた等で最初からめり込んでた場合
					status->reflecXOn = true;
					status->moveReflecX = -8.0;
				}
				if (areaXLB - outsideLeft >= 0) status->moveX = (double)(-outsideLeft * 16) - status->x + 0.0001;
				else status->moveX = (double)(-outsideLeft * 16) - status->x + 0.0001;
				if (status->x + status->moveX >= 0.0) areaXLA = (int)((status->x + status->moveX) / 16) + outsideLeft;
				else areaXLA = (int)((status->x + status->moveX) / 16.0) + outsideLeft - 1;
				if (status->x + status->moveX + status->widthdefault >= 0.0) areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft;
				else areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft - 1;
				if (status->x + status->moveX + status->widthdefault * 2.0 - 0.0001 >= 0.0) areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft;
				else areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft - 1;
			}
			if (status->moveX >= -0.0002 && status->moveX <= 0.0002) status->moveX = 0.0;
		}
		ThisTopography(
			0.0,
			0.0,
			areaXTB,
			areaXOB,
			topographySB,
			topographyZB,
			topographyZSB,
			topographyZWB,
			standSmoothElse,
			status
		);
	}
	

	//ｘｙ軸移動修正処理
	status->wall = 0;
	status->topographyZB = 8.0;
	status->topographyZAX = 9.0;
	status->areaXLA = 100;
	status->topographyZAY = 4.7;
	status->topographyZAXY = 5.7;
	status->areaXLA = 0;
	status->areaXCA = 0;
	
	wallXOn = false;
	wallYOn = false;
	marginX = 0.0;	
	marginY = 0.0;	
	double moveYresult = status->moveY;
	//ｘ右方向移動
	if (status->moveX > 0.0 && areaXLB <= areaXLA){
		double moveX, moveXWall, moveY;
		double remainMoveX, remainMoveY, thisRemainMoveY;
		double x, y;
		x = status->x;
		y = status->y;
		remainMoveX = status->moveX;
		remainMoveY = status->moveY;
		moveX = 0.0;
		moveY = 0.0;
		int yb = areaYB;
		int ya;
		int xtb = areaXTB;
		int xta;
		int xob = areaXOB;
		int xoa;
		int sb = topographySB;
		int sa;
		double zb = topographyZB;
		double za;
		double zsb = topographyZSB;
		double zsa;
		double zwb = topographyZWB;
		double zwa;
		for (int j = areaXRB;j <= areaXRA;j++){
			if (!wallXOn){
				if (j + 1 - outsideLeft >= 0) moveX = (double)((j + 1 - outsideLeft) * 16) - status->widthdefault * 2.0 - x;
				else moveX = (double)((j + 1 - outsideLeft) * 16) - status->widthdefault * 2.0 - x;
				moveXWall = moveX + 0.00011;
				if (moveX > remainMoveX){
					moveX = remainMoveX;
					moveXWall = remainMoveX;
				}
			}else{
				moveX = 0.0;
				moveXWall = 0.0;
			}
			ya = yb;
			//ｙ下方向移動
//			if (status->moveY > 0.0 && !wallYOn){
			if (status->moveY > 0.0){
//				if ((status->moveX <= -0.0001 || status->moveX >= 0.0001) && (moveX <= -0.0001 || moveX >= 0.0001)){
//					moveY = moveX * status->moveY / status->moveX + 0.001;
//				}else{
//					moveY = remainMoveY;
//				}
				if (status->moveX == 0.0 || moveX == 0.0){
					moveY = remainMoveY;
				}else{
					moveY = moveX * status->moveY / status->moveX + 0.001;
				}
				if (topographyDepth * 4.0 - 0.0 >= 406.0 - y - moveY - 0.01) ya = topographyDepth - (int)((406.0 - y - moveY - 0.01) / 4.0) - 1;
				else ya = topographyDepth;
				if (yb < ya){
					thisRemainMoveY = moveY;
					for (int k = yb;k < ya;k++){
						if (406.0 - (double)((topographyDepth - (k + 1)) * 4) - y < thisRemainMoveY) moveY = 406.0 - (double)((topographyDepth - (k + 1)) * 4) - y;
						else moveY = thisRemainMoveY;
						ThisTopography(
							x - status->x,
							moveY + y - status->y + 0.01,	//大きめの値を補正で加えておかないと越中等の流れが変わった時の緩い瞬間に壁に乗り上げる
							xta,
							xoa,
							sa,
							za,
							zsa,
							zwa,
							standSmoothElse,
							status
						);
						if (sb == 0){
							topographyZEBY = zsb;
						}else if (sb >= 1 && sb <= 10){
							topographyZEBY = zsb;
						}else if (sb >= 11 && sb <= 14){
							topographyZEBY = zb;
						}else if (sb == 15){
							topographyZEBY = zb + 2.0;
						}else if (sb == 16){
							topographyZEBY = zb + 4.0;
						}else if (sb == 17){
							topographyZEBY = zb + 8.0;
						}else if (sb == 18){
							topographyZEBY = zb + 16.0;
						}
						if (sa == 0){
							topographyZEAY = zsa;
						}else if (sa >= 1 && sa <= 10){
							topographyZEAY = zsa;
						}else if (sa == 11){
							topographyZEAY = za + 2.0;
						}else if (sa == 12){
							topographyZEAY = za + 4.0;
						}else if (sa == 13){
							topographyZEAY = za + 8.0;
						}else if (sa == 14){
							topographyZEAY = za + 16.0;
						}else if (sa >= 15 && sa <= 18){
							topographyZEAY = za;
						}
						xtb = xta;
						xob = xoa;
						sb = sa;
						zb = za;
						zsb = zsa;
						zwb = zwa;
						if (topographyZEAY > topographyZEBY && status->z + status->moveZ < topographyZEAY){
					status->wall = 6;
							wallYOn = true;
							status->wallYOn = true;
//							status->moveY = 406.0 - (double)((topographyDepth - (k + 1)) * 4) - status->y - 0.001;
							double thisMoveY = 406.0 - (double)((topographyDepth - (k + 1)) * 4) - y - 0.001;
							moveYresult -= thisRemainMoveY - thisMoveY + 0.01;
							if (topographyDepth * 4.0 - 0.0 >= 406.0 - y - thisMoveY) ya = topographyDepth - (int)((406.0 - y - thisMoveY) / 4.0) - 1;
							else ya = topographyDepth;
							y += thisMoveY;
							remainMoveY -= moveY;
							thisRemainMoveY -= moveY;
							break;
						}else{
							y += moveY;
							remainMoveY -= moveY;
							thisRemainMoveY -= moveY;
						}
					}
					if (!wallYOn){
						y += thisRemainMoveY;
					}
					remainMoveY -= thisRemainMoveY;
				}else{
//					ya = yb;
					y += moveY;
					remainMoveY -= moveY;
				}
			//ｙ上方向移動
//			}else if (status->moveY < 0.0 && !wallYOn){
			}else if (status->moveY < 0.0){
//				if ((status->moveX <= -0.0001 || status->moveX >= 0.0001) && (moveX <= -0.0001 || moveX >= 0.0001)){
//					moveY = moveX * status->moveY / status->moveX - 0.001;
//				}else{
//					moveY = remainMoveY;
//				}
				if (status->moveX == 0.0 || moveX == 0.0){
					moveY = remainMoveY;
				}else{
					moveY = moveX * status->moveY / status->moveX - 0.001;
				}
//				if (topographyDepth * 4.0 - 0.0 >= 406.0 - y - moveY + 0.001) ya = topographyDepth - (int)((406.0 - y - moveY + 0.001) / 4.0) - 1;
//				else ya = topographyDepth;
				if (0.0 < 406.0 - y - moveY + 0.01) ya = topographyDepth - (int)((406.0 - y - moveY + 0.01) / 4.0) - 1;
				else ya = 0;
				if (yb > ya){
//	char chaa[200];
//	char chaaa[200];
//	sprintf(chaaa, "枠　%fd　%fd", 406.0 - topographyDepth * 4.0 - y - moveY + 0.001, topographyDepth - (int)((406.0 - y - moveY + 0.001) / 4.0) - 1);
//	sprintf(chaa, "手前　%fd　%d　%d", moveY, yb, ya);
//	MessageBox(NULL,chaa,chaaa,MB_OK);
					thisRemainMoveY = moveY;
					for (int k = yb;k > ya;k--){
						if (406.0 - (double)((topographyDepth - k) * 4) - y > thisRemainMoveY) moveY = 406.0 - (double)((topographyDepth - k) * 4) - y;
						else moveY = thisRemainMoveY;
						ThisTopography(
							x - status->x,
							moveY + y - status->y - 0.01,
							xta,
							xoa,
							sa,
							za,
							zsa,
							zwa,
							standSmoothElse,
							status
						);
						if (sb == 0){
							topographyZEBY = zsb;
						}else if (sb >= 1 && sb <= 10){
							topographyZEBY = zsb;
						}else if (sb == 11){
							topographyZEBY = zb + 2.0;
						}else if (sb == 12){
							topographyZEBY = zb + 4.0;
						}else if (sb == 13){
							topographyZEBY = zb + 8.0;
						}else if (sb == 14){
							topographyZEBY = zb + 16.0;
						}else if (sb >= 15 && sb <= 18){
							topographyZEBY = zb;
						}
						if (sa == 0){
							topographyZEAY = zsa;
						}else if (sa >= 1 && sa <= 10){
							topographyZEAY = zsa;
						}else if (sa >= 11 && sa <= 14){
							topographyZEAY = za;
						}else if (sa == 15){
							topographyZEAY = za + 2.0;
						}else if (sa == 16){
							topographyZEAY = za + 4.0;
						}else if (sa == 17){
							topographyZEAY = za + 8.0;
						}else if (sa == 18){
							topographyZEAY = za + 16.0;
						}
//						status->topographyZEBY = x;
//						status->topographyZEAY = moveY + y - 0.001;
						xtb = xta;
						xob = xoa;
						sb = sa;
						zb = za;
						zsb = zsa;
						zwb = zwa;
						if (topographyZEAY > topographyZEBY && status->z + status->moveZ < topographyZEAY){
					status->wall = 3;
							wallYOn = true;
							status->wallYOn = true;
//							y += 0.0001;
//							remainMoveY -= 0.0001;
//							status->moveY = 406.0 - (double)((topographyDepth - k) * 4) - status->y + 0.001;
							double thisMoveY = (406.0 - (double)((topographyDepth - k) * 4)) - y + 0.001;
							moveYresult -= thisRemainMoveY - thisMoveY - 0.01;
//							if (topographyDepth * 4.0 - 0.0 >= 406.0 - y - thisMoveY) ya = topographyDepth - (int)((406.0 - y - thisMoveY) / 4.0) - 1;
//							else ya = topographyDepth;
							if (0.0 < 406.0 - y - thisMoveY) ya = topographyDepth - (int)((406.0 - y - thisMoveY) / 4.0) - 1;
							else ya = 0;
							y += thisMoveY;
							remainMoveY -= moveY;
							thisRemainMoveY -= moveY;
							break;
						}else{
							y += moveY;
							remainMoveY -= moveY;
							thisRemainMoveY -= moveY;
						}
					}
					if (!wallYOn){
						y += thisRemainMoveY;
					}
					remainMoveY -= thisRemainMoveY;
				}else{
//					ya = yb;
					y += moveY;
					remainMoveY -= moveY;
				}
			}
			if (wallXOn && wallYOn) break;
			if (j < areaXRA){
				double topographyZEWtemp;
				RightLevel(j, ya, y, status->z, status->height, status->z, topographyZEBX, topographyZEAX, topographyZEW, topographyZEWtemp);
				//歩行時
				if (((status->weaponType == 1 && status->movestate != 3 && status->movestate != 4) || (status->weaponType >= 2 && !status->landOn)) && 
				(topographyZEAX - topographyZEW - topographyZEBX > 0.0 || (status->baseOn && topographyZEAX > topographyZSB)) && 
				topographyZEAX - topographyZWB - topographyZSB > 0.0){
					if (status->movestate != 3 && status->movestate != 4 && status->attackType != 169 && status->hitType != 19 && status->hitType != 27 && status->hitType != 28 && status->hitType != 29 && status->hitType != 30 && status->hitType != 31 && status->hitType != 39 && status->hitType != 42 && status->hitType != 46 && status->hitType != 47 && status->hitType != 79 && status->hitType != 80 && status->hitType != 81 && status->hitType != 82 && (status->weaponType == 1 || status->weaponType >= 11)){
						if (j + 1 - outsideLeft >= 0) status->moveX = (double)((j + 1 - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
						else status->moveX = (double)((j + 1 - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
					}else{	//壁三角跳び
						status->reflecXOn = true;
						status->moveReflecX = status->moveX;
						if (j + 1 - outsideLeft >= 0) status->moveX = (double)((j + 1 - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
						else status->moveX = (double)((j + 1 - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
					}
	//			status->wall = 1;
					wallXOn = true;
					status->wallXOn = true;
					moveX = status->moveX;
					status->wall = 7;
				//ジャンプ時
				}else if (((status->weaponType == 1 && (status->movestate == 3 || status->movestate == 4)) || (status->weaponType >= 2 && status->landOn)) && 
				(topographyZEAX > topographyZEBX || (status->baseOn && topographyZEAX > topographyZSB)) && 
				status->z + status->moveZ < topographyZEAX){
					if (status->movestate != 3 && status->movestate != 4 && status->attackType != 169 && status->hitType != 19 && status->hitType != 27 && status->hitType != 28 && status->hitType != 29 && status->hitType != 30 && status->hitType != 31 && status->hitType != 39 && status->hitType != 41 && status->hitType != 42 && status->hitType != 46 && status->hitType != 47 && status->hitType != 79 && status->hitType != 80 && status->hitType != 81 && status->hitType != 82 && status->hitType < 50 && (status->weaponType == 1 || status->weaponType >= 11)){
						if (j + 1 - outsideLeft >= 0) status->moveX = (double)((j + 1 - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
						else status->moveX = (double)((j + 1 - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
					}else{	//壁三角跳び
						status->reflecXOn = true;
						status->moveReflecX = status->moveX;
						if (j + 1 - outsideLeft >= 0) status->moveX = (double)((j + 1 - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
						else status->moveX = (double)((j + 1 - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
					}
					wallXOn = true;
					status->wallXOn = true;
					moveX = status->moveX;
					status->wall = 7;
				}
			}else if (areaXRB < areaXRA){
				double topographyZEWtemp;
				LeftLevel(j, ya, y, status->z, status->height, status->z, topographyZEBX, topographyZEAX, topographyZEW, topographyZEWtemp);
				//歩行時
				if (((status->weaponType == 1 && status->movestate != 3 && status->movestate != 4) || (status->weaponType >= 2 && !status->landOn)) && 
				(topographyZEAX - topographyZEW - topographyZEBX > 0.0 || (status->baseOn && topographyZEAX > topographyZSB)) && 
				topographyZEAX - topographyZWB - topographyZSB > 0.0){
					if (!wallXOn){
						if (status->movestate != 3 && status->movestate != 4 && status->attackType != 169 && status->hitType != 19 && status->hitType != 27 && status->hitType != 28 && status->hitType != 29 && status->hitType != 30 && status->hitType != 31 && status->hitType != 39 && status->hitType != 42 && status->hitType != 46 && status->hitType != 47 && status->hitType != 79 && status->hitType != 80 && status->hitType != 81 && status->hitType != 82 && (status->weaponType == 1 || status->weaponType >= 11)){
							if (j - outsideLeft >= 0) status->moveX = (double)((j - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
							else status->moveX = (double)((j - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
						}else{	//壁三角跳び
							status->reflecXOn = true;
							status->moveReflecX = status->moveX;
							if (j - outsideLeft >= 0) status->moveX = (double)((j - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
							else status->moveX = (double)((j - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
						}
						wallXOn = true;
						status->wallXOn = true;
						moveX = status->moveX;
					}
				//ジャンプ時
				}else if (((status->weaponType == 1 && (status->movestate == 3 || status->movestate == 4)) || (status->weaponType >= 2 && status->landOn)) && 
				(topographyZEAX > topographyZEBX || (status->baseOn && topographyZEAX > topographyZSB)) && 
				status->z + status->moveZ < topographyZEAX){
					if (!wallXOn){
						if (status->movestate != 3 && status->movestate != 4 && status->attackType != 169 && status->hitType != 19 && status->hitType != 27 && status->hitType != 28 && status->hitType != 29 && status->hitType != 30 && status->hitType != 31 && status->hitType != 39 && status->hitType != 41 && status->hitType != 42 && status->hitType != 46 && status->hitType != 47 && status->hitType != 79 && status->hitType != 80 && status->hitType != 81 && status->hitType != 82 && status->hitType < 50 && (status->weaponType == 1 || status->weaponType >= 11)){
							if (j - outsideLeft >= 0) status->moveX = (double)((j - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
							else status->moveX = (double)((j - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
						}else{	//壁三角跳び
							status->reflecXOn = true;
							status->moveReflecX = status->moveX;
							if (j - outsideLeft >= 0) status->moveX = (double)((j - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
							else status->moveX = (double)((j - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
						}
						wallXOn = true;
						status->wallXOn = true;
						moveX = status->moveX;
					}
				}
			}
			x += moveX;
			remainMoveX -= moveX;
			yb = ya;
			if (x - status->x < 0.0){		//左端で右下or右上で乗りあげてしまうのの応急処置
				ThisTopography(
					0.0,
					y - status->y,
					xtb,
					xob,
					sb,
					zb,
					zsb,
					zwb,
					standSmoothElse,
					status
				);
			}else{
				ThisTopography(
					x - status->x,
					y - status->y,
					xtb,
					xob,
					sb,
					zb,
					zsb,
					zwb,
					standSmoothElse,
					status
				);
			}
		}
	//ｘ左方向移動
	}else if (status->moveX <= 0.0){
		double moveX, moveXWall, moveY;
		double remainMoveX, remainMoveY, thisRemainMoveY;
		double x, y;
		x = status->x;
		y = status->y;
		remainMoveX = status->moveX;
		remainMoveY = status->moveY;
		moveX = 0.0;
		moveY = 0.0;
		int yb = areaYB;
		int ya;
		int xtb = areaXTB;
		int xta;
		int xob = areaXOB;
		int xoa;
		int sb = topographySB;
		int sa;
		double zb = topographyZB;
		double za;
		double zsb = topographyZSB;
		double zsa;
		double zwb = topographyZWB;
		double zwa;
		if (areaXLA > areaXLB) areaXLA = areaXLB;	//ステージ右端での壁乗り上げ対策
		for (int j = areaXLB;j >= areaXLA;j--){
			if (!wallXOn){
//				if (j - outsideLeft >= 0) moveX = (double)((j - outsideLeft) * 16) - x + 0.0001;
				if (j - outsideLeft >= 0) moveX = (double)((j - outsideLeft) * 16) - x;
				else moveX = (double)((j - outsideLeft) * 16) - x;
//				if (moveX < remainMoveX) moveX = remainMoveX + 0.0001;
				if (moveX < remainMoveX) moveX = remainMoveX;
			}else{
				moveX = 0.0;
			}
			ya = yb;
			//ｙ下方向移動
//			if (status->moveY > 0.0 && !wallYOn){
			if (status->moveY > 0.0){
//				if ((status->moveX <= -0.0001 || status->moveX >= 0.0001) && (moveX <= -0.0001 || moveX >= 0.0001)){
//					moveY = moveX * status->moveY / status->moveX + 0.001;
//				}else{
//					moveY = remainMoveY;
//				}
				if (status->moveX == 0.0 || moveX == 0.0){
					moveY = remainMoveY;
				}else{
					moveY = moveX * status->moveY / status->moveX + 0.001;
				}
				if (topographyDepth * 4.0 - 0.0 >= 406.0 - y - moveY - 0.01) ya = topographyDepth - (int)((406.0 - y - moveY - 0.01) / 4.0) - 1;
				else ya = topographyDepth;
				if (yb < ya){
					thisRemainMoveY = moveY;
					for (int k = yb;k < ya;k++){
						if (406.0 - (double)((topographyDepth - (k + 1)) * 4) - y < thisRemainMoveY) moveY = 406.0 - (double)((topographyDepth - (k + 1)) * 4) - y;
						else moveY = thisRemainMoveY;
						ThisTopography(
							x - status->x,
							moveY + y - status->y + 0.01,
							xta,
							xoa,
							sa,
							za,
							zsa,
							zwa,
							standSmoothElse,
							status
						);
						if (sb == 0){
							topographyZEBY = zsb;
						}else if (sb >= 1 && sb <= 10){
							topographyZEBY = zsb;
						}else if (sb >= 11 && sb <= 14){
							topographyZEBY = zb;
						}else if (sb == 15){
							topographyZEBY = zb + 2.0;
						}else if (sb == 16){
							topographyZEBY = zb + 4.0;
						}else if (sb == 17){
							topographyZEBY = zb + 8.0;
						}else if (sb == 18){
							topographyZEBY = zb + 16.0;
						}
						if (sa == 0){
							topographyZEAY = zsa;
						}else if (sa >= 1 && sa <= 10){
							topographyZEAY = zsa;
						}else if (sa == 11){
							topographyZEAY = za + 2.0;
						}else if (sa == 12){
							topographyZEAY = za + 4.0;
						}else if (sa == 13){
							topographyZEAY = za + 8.0;
						}else if (sa == 14){
							topographyZEAY = za + 16.0;
						}else if (sa >= 15 && sa <= 18){
							topographyZEAY = za;
						}
						xtb = xta;
						xob = xoa;
						sb = sa;
						zb = za;
						zsb = zsa;
						zwb = zwa;
						if (topographyZEAY > topographyZEBY && status->z + status->moveZ < topographyZEAY){
							wallYOn = true;
							status->wallYOn = true;
//							status->moveY = 406.0 - (double)(topographyDepth - (k + 1)) * 4.0 - status->y - 0.001;
							double thisMoveY = 406.0 - (double)((topographyDepth - (k + 1)) * 4) - y - 0.001;
							moveYresult -= thisRemainMoveY - thisMoveY + 0.01;
							if (topographyDepth * 4.0 - 0.0 >= 406.0 - y - thisMoveY) ya = topographyDepth - (int)((406.0 - y - thisMoveY) / 4.0) - 1;
							else ya = topographyDepth;
							y += thisMoveY;
							remainMoveY -= moveY;
							thisRemainMoveY -= moveY;
							break;
						}else{
							y += moveY;
							remainMoveY -= moveY;
							thisRemainMoveY -= moveY;
						}
					}
					if (!wallYOn){
						y += thisRemainMoveY;
					}
					remainMoveY -= thisRemainMoveY;
				}else{
//					ya = yb;
					y += moveY;
					remainMoveY -= moveY;
				}
			//ｙ上方向移動
//			}else if (status->moveY < 0.0 && !wallYOn){
			}else if (status->moveY < 0.0){
				status->wall = 5;
//				if ((status->moveX <= -0.0001 || status->moveX >= 0.0001) && (moveX <= -0.0001 || moveX >= 0.0001)){
//					moveY = moveX * status->moveY / status->moveX - 0.001;
//				}else{
//					moveY = remainMoveY;
//				}
				if (status->moveX == 0.0 || moveX == 0.0){
					moveY = remainMoveY;
				}else{
					moveY = moveX * status->moveY / status->moveX - 0.001;
				}
//				if (topographyDepth * 4.0 - 0.0 >= 406.0 - y - moveY + 0.001) ya = topographyDepth - (int)((406.0 - y - moveY + 0.001) / 4.0) - 1;
//				else ya = topographyDepth;
				if (0.0 < 406.0 - y - moveY + 0.01) ya = topographyDepth - (int)((406.0 - y - moveY + 0.01) / 4.0) - 1;
				else ya = 0;
				if (yb > ya){
					thisRemainMoveY = moveY;
					for (int k = yb;k > ya;k--){
						if (406.0 - (double)((topographyDepth - k) * 4) - y > thisRemainMoveY) moveY = 406.0 - (double)((topographyDepth - k) * 4) - y;
						else moveY = thisRemainMoveY;
						ThisTopography(
							x - status->x,
							moveY + y - status->y - 0.01,
							xta,
							xoa,
							sa,
							za,
							zsa,
							zwa,
							standSmoothElse,
							status
						);
						if (sb == 0){
							topographyZEBY = zsb;
						}else if (sb >= 1 && sb <= 10){
							topographyZEBY = zsb;
						}else if (sb == 11){
							topographyZEBY = zb + 2.0;
						}else if (sb == 12){
							topographyZEBY = zb + 4.0;
						}else if (sb == 13){
							topographyZEBY = zb + 8.0;
						}else if (sb == 14){
							topographyZEBY = zb + 16.0;
						}else if (sb >= 15 && sb <= 18){
							topographyZEBY = zb;
						}
						if (sa == 0){
							topographyZEAY = zsa;
						}else if (sa >= 1 && sa <= 10){
							topographyZEAY = zsa;
						}else if (sa >= 11 && sa <= 14){
							topographyZEAY = za;
						}else if (sa == 15){
							topographyZEAY = za + 2.0;
						}else if (sa == 16){
							topographyZEAY = za + 4.0;
						}else if (sa == 17){
							topographyZEAY = za + 8.0;
						}else if (sa == 18){
							topographyZEAY = za + 16.0;
						}
						xtb = xta;
						xob = xoa;
						sb = sa;
						zb = za;
						zsb = zsa;
						zwb = zwa;
						if (topographyZEAY > topographyZEBY && status->z + status->moveZ < topographyZEAY){
					status->wall = 4;
							wallYOn = true;
							status->wallYOn = true;
//							y += 0.0001;
//							remainMoveY -= 0.0001;
//							status->moveY = (406.0 - (double)((topographyDepth - k) * 4)) - status->y + 0.001;
							double thisMoveY = (406.0 - (double)((topographyDepth - k) * 4)) - y + 0.001;
							moveYresult -= thisRemainMoveY - thisMoveY - 0.01;
//							if (topographyDepth * 4.0 - 0.0 >= 406.0 - y - thisMoveY) ya = topographyDepth - (int)((406.0 - y - thisMoveY) / 4.0) - 1;
//							else ya = topographyDepth;
							if (0.0 < 406.0 - y - thisMoveY) ya = topographyDepth - (int)((406.0 - y - thisMoveY) / 4.0) - 1;
							else ya = 0;
							y += thisMoveY;
							remainMoveY -= moveY;
							thisRemainMoveY -= moveY;
							break;
						}else{
							y += moveY;
							remainMoveY -= moveY;
							thisRemainMoveY -= moveY;
						}
					}
					if (!wallYOn){
						y += thisRemainMoveY;
					}
					remainMoveY -= thisRemainMoveY;
				}else{
//					ya = yb;
					y += moveY;
					remainMoveY -= moveY;
				}
			}
			if (wallXOn && wallYOn) break;
			if (j > areaXLA){
				double topographyZEWtemp;
				LeftLevel(j, ya, y, status->z, status->height, status->z, topographyZEAX, topographyZEBX, topographyZEWtemp, topographyZEW);
				//歩行時
				if (((status->weaponType == 1 && status->movestate != 3 && status->movestate != 4) || (status->weaponType >= 2 && !status->landOn)) && 
				(topographyZEAX - topographyZEW - topographyZEBX > 0.0 || (status->baseOn && topographyZEAX > topographyZSB)) && 
				topographyZEAX - topographyZWB - topographyZSB > 0.0){
				status->wall = 6;
					status->wall = 8;
					if (status->movestate != 3 && status->movestate != 4 && status->attackType != 169 && status->hitType != 19 && status->hitType != 27 && status->hitType != 28 && status->hitType != 29 && status->hitType != 30 && status->hitType != 31 && status->hitType != 39 && status->hitType != 42 && status->hitType != 46 && status->hitType != 47 && status->hitType != 79 && status->hitType != 80 && status->hitType != 81 && status->hitType != 82 && (status->weaponType == 1 || status->weaponType >= 11)){
						if (j - outsideLeft >= 0) status->moveX = (double)((j - outsideLeft) * 16) - status->x;
						else status->moveX = (double)((j - outsideLeft) * 16) - status->x;
		//		status->wall = 2;
					}else{	//壁三角跳び
						status->reflecXOn = true;
						status->moveReflecX = status->moveX;
						if (j - outsideLeft >= 0) status->moveX = (double)((j - outsideLeft) * 16) - status->x;
						else status->moveX = (double)((j - outsideLeft) * 16) - status->x;
					}
					wallXOn = true;
					status->wallXOn = true;
					moveX = status->moveX;
				//ジャンプ時
				}else if (((status->weaponType == 1 && (status->movestate == 3 || status->movestate == 4)) || (status->weaponType >= 2 && status->landOn)) && 
				(topographyZEAX > topographyZEBX || (status->baseOn && topographyZEAX > topographyZSB)) && 
				status->z + status->moveZ < topographyZEAX){
					if (status->movestate != 3 && status->movestate != 4 && status->attackType != 169 && status->hitType != 19 && status->hitType != 27 && status->hitType != 28 && status->hitType != 29 && status->hitType != 30 && status->hitType != 31 && status->hitType != 39 && status->hitType != 41 && status->hitType != 42 && status->hitType != 46 && status->hitType != 47 && status->hitType != 79 && status->hitType != 80 && status->hitType != 81 && status->hitType != 82 && status->hitType < 50 && (status->weaponType == 1 || status->weaponType >= 11)){
						if (j - outsideLeft >= 0) status->moveX = (double)((j - outsideLeft) * 16) - status->x;
						else status->moveX = (double)((j - outsideLeft) * 16) - status->x;
					}else{	//壁三角跳び
						status->reflecXOn = true;
						status->moveReflecX = status->moveX;
						if (j - outsideLeft >= 0) status->moveX = (double)((j - outsideLeft) * 16) - status->x;
						else status->moveX = (double)((j - outsideLeft) * 16) - status->x;
					}
					wallXOn = true;
					status->wallXOn = true;
					moveX = status->moveX;
				}
			}else if (areaXLB > areaXLA){
				double topographyZEWtemp;
				RightLevel(j, ya, y, status->z, status->height, status->z, topographyZEAX, topographyZEBX, topographyZEWtemp, topographyZEW);
				//歩行時
				if (((status->weaponType == 1 && status->movestate != 3 && status->movestate != 4) || (status->weaponType >= 2 && !status->landOn)) && 
				(topographyZEAX - topographyZEW - topographyZEBX > 0.0 || (status->baseOn && topographyZEAX > topographyZSB)) && 
				topographyZEAX - topographyZWB - topographyZSB > 0.0){
					if (!wallXOn){
						if (status->movestate != 3 && status->movestate != 4 && status->attackType != 169 && status->hitType != 19 && status->hitType != 27 && status->hitType != 28 && status->hitType != 29 && status->hitType != 30 && status->hitType != 31 && status->hitType != 39 && status->hitType != 42 && status->hitType != 46 && status->hitType != 47 && status->hitType != 79 && status->hitType != 80 && status->hitType != 81 && status->hitType != 82 && (status->weaponType == 1 || status->weaponType >= 11)){
							if (j + 1 - outsideLeft >= 0) status->moveX = (double)((j + 1 - outsideLeft) * 16) - status->x;
							else status->moveX = (double)((j + 1 - outsideLeft) * 16) - status->x;
						}else{	//壁三角跳び
							status->reflecXOn = true;
							status->moveReflecX = status->moveX;
							if (j + 1 - outsideLeft >= 0) status->moveX = (double)((j + 1 - outsideLeft) * 16) - status->x;
							else status->moveX = (double)((j + 1 - outsideLeft) * 16) - status->x;
						}
						wallXOn = true;
						status->wallXOn = true;
						moveX = status->moveX;
					}
				//ジャンプ時
				}else if (((status->weaponType == 1 && (status->movestate == 3 || status->movestate == 4)) || (status->weaponType >= 2 && status->landOn)) && 
				(topographyZEAX > topographyZEBX || (status->baseOn && topographyZEAX > topographyZSB)) && 
				status->z + status->moveZ < topographyZEAX){
					if (!wallXOn){
						if (status->movestate != 3 && status->movestate != 4 && status->attackType != 169 && status->hitType != 19 && status->hitType != 27 && status->hitType != 28 && status->hitType != 29 && status->hitType != 30 && status->hitType != 31 && status->hitType != 39 && status->hitType != 41 && status->hitType != 42 && status->hitType != 46 && status->hitType != 47 && status->hitType != 79 && status->hitType != 80 && status->hitType != 81 && status->hitType != 82 && status->hitType < 50 && (status->weaponType == 1 || status->weaponType >= 11)){
							if (j + 1 - outsideLeft >= 0) status->moveX = (double)((j + 1 - outsideLeft) * 16) - status->x;
							else status->moveX = (double)((j + 1 - outsideLeft) * 16) - status->x;
						}else{	//壁三角跳び
							status->reflecXOn = true;
							status->moveReflecX = status->moveX;
							if (j + 1 - outsideLeft >= 0) status->moveX = (double)((j + 1 - outsideLeft) * 16) - status->x;
							else status->moveX = (double)((j + 1 - outsideLeft) * 16) - status->x;
						}
						wallXOn = true;
						status->wallXOn = true;
						moveX = status->moveX;
					}
				}
			}
			x += moveX;
			remainMoveX -= moveX;
			yb = ya;
			ThisTopography(
				x - status->x,
				y - status->y,
				xtb,
				xob,
				sb,
				zb,
				zsb,
				zwb,
				standSmoothElse,
				status
			);
		}
	}
	if (fabs(moveYresult) < 0.02) moveYresult = 0.0;
	status->moveY = moveYresult;


	//ｚ軸移動修正処理

	if (status->x + status->moveX >= 0.0) areaXLA = (int)((status->x + status->moveX) / 16.0) + outsideLeft;
	else areaXLA = (int)((status->x + status->moveX) / 16.0) + outsideLeft - 1;
	if (status->x + status->moveX + status->widthdefault >= 0.0) areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft;
	else areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft - 1;
	if (status->x + status->moveX + status->widthdefault * 2.0 - 0.0001 >= 0.0) areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft;
	else areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft - 1;
	areaYA = topographyDepth - (int)((406.0 - status->y - status->moveY) / 4.0) - 1;

	//画面外処理
	if (areaYA >= topographyDepth || areaYA < 0){
		if (status->moveY > 0){
			status->moveY = (406.0 - (double)((topographyDepth - areaYA) * 4)) - status->y;
			areaYA = topographyDepth - 1;
		}else{
			status->moveY = (406.0 - (double)((topographyDepth - areaYB) * 4)) - status->y + 0.0001;
			areaYA = 0;
		}
	}
	
	//画面外処理
	if (areaXRA >= topographyWidth || areaXLA < 0){
		if (status->moveX > 0){
			if (areaXRA - outsideLeft >= 0) status->moveX = (double)((areaXRA - outsideLeft) * 16) - status->widthdefault * 2 - status->x - 0.0001;
			else status->moveX = (double)((areaXRA - outsideLeft) * 16) - status->widthdefault * 2 - status->x;
			if (status->x + status->moveX >= 0.0) areaXLA = (int)((status->x + status->moveX) / 16) + outsideLeft;
			else areaXLA = (int)((status->x + status->moveX) / 16.0) + outsideLeft - 1;
			if (status->x + status->moveX + status->widthdefault >= 0.0) areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft;
			else areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft - 1;
			if (status->x + status->moveX + status->widthdefault * 2.0 - 0.0001 >= 0.0) areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft;
			else areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft - 1;
		}else{
			if (areaXLB - outsideLeft >= 0) status->moveX = (double)((areaXLB - outsideLeft) * 16) - status->x;
			else status->moveX = (double)((areaXLB - outsideLeft) * 16) - status->x + 0.0001;
			if (status->x + status->moveX >= 0.0) areaXLA = (int)((status->x + status->moveX) / 16) + outsideLeft;
			else areaXLA = (int)((status->x + status->moveX) / 16.0) + outsideLeft - 1;
			if (status->x + status->moveX + status->widthdefault >= 0.0) areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft;
			else areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft - 1;
			if (status->x + status->moveX + status->widthdefault * 2.0 - 0.0001 >= 0.0) areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft;
			else areaXRA = (int)((status->x + status->moveX + status->widthdefault * 2.0 - 0.0001) / 16.0) + outsideLeft - 1;
		}
		if (status->moveX >= -0.0001 && status->moveX <= 0.0001) status->moveX = 0.0;
	}

	//天井衝突処理
	double mz = status->moveZ;
	for (int i = 0;i < topogAirObjectHeight.size();i++){
		for (int j = areaXLA;j <= areaXRA;j++){
			if (j >= AirObjectX[i] && j < topogAirObjectHeight[i][0].size() + AirObjectX[i] && 
			areaYA >= AirObjectY[i] && areaYA < topogAirObjectHeight[i].size() + AirObjectY[i]){
				if (status->z <= (double)(AirObjectZ[i] * 2) && 
				status->z + status->height * 2.0 + mz > (double)(AirObjectZ[i] * 2) && status->z + status->height * 2.0 <= (double)(AirObjectZ[i] * 2 + topogAirObjectHeight[i][areaYA - AirObjectY[i]][j - AirObjectX[i]] * 2)){
					mz = (double)(AirObjectZ[i] * 2) - status->z - status->height * 2.0 - 2.0001;
					smoothOn = false;
				}
			}
		}
	}
	if (status->moveZ != mz){
		status->z += mz;
		status->moveZ = 0.0;
	}
	moveZ = status->moveZ;
	
	areaXOA = 667889;

	ThisTopography(
		status->moveX,
		0.0,
		areaXTAX,
		areaXOAX,
		topographySAX,
		topographyZAX,
		topographyZSAX,
		topographyZWAX,
		standSmoothElse,
		status
	);
	ThisTopography(
		0.0,
		status->moveY,
		areaXTAY,
		areaXOAY,
		topographySAY,
		topographyZAY,
		topographyZSAY,
		topographyZWAY,
		standSmoothElse,
		status
	);
	ThisTopography(
		status->moveX,
		status->moveY,
		areaXTA,
		areaXOA,
		topographySAXY,
		topographyZAXY,
		topographyZSAXY,
		topographyZWAXY,
		standSmooth,
		status
	);

	//ｘ座標移動先

	//ｘ右方向平面判定	
	if (areaXOA > areaXOB){
		//移動前平面
		topographySEB = TopographySlopeNow(areaXOB, areaYB, status);	
		//ｘ座標のみ移動した平面
		topographySEA = TopographySlopeNow(areaXOAX, areaYB, status);
		//平面の高さ
		if (topographySEB == 0){
			topographyZEBX = topographyZB;
		}else if (topographySEB == 1){
			topographyZEBX = topographyZB + 2.0;
		}else if (topographySEB == 2){
			topographyZEBX = topographyZB + 4.0;
		}else if (topographySEB == 3){
			topographyZEBX = topographyZB + 8.0;
		}else if (topographySEB == 4){
			topographyZEBX = topographyZB + 16.0;
		}else if (topographySEB == 5){
			topographyZEBX = topographyZB + 32.0;
		}else if (topographySEB >= 6 && topographySEB <= 10){
			topographyZEBX = topographyZB;
		}else if (topographySEB >= 11 && topographySEB <= 18){
			topographyZEBX = topographyZSB;
		}
		if (topographySEA == 0){
			topographyZEAX = topographyZAX;
		}else if (topographySEA >= 1 && topographySEA <= 5){
			topographyZEAX = topographyZAX;
		}else if (topographySEA == 6){
			topographyZEAX = topographyZAX + 2.0;
		}else if (topographySEA == 7){
			topographyZEAX = topographyZAX + 4.0;
		}else if (topographySEA == 8){
			topographyZEAX = topographyZAX + 8.0;
		}else if (topographySEA == 9){
			topographyZEAX = topographyZAX + 16.0;
		}else if (topographySEA == 10){
			topographyZEAX = topographyZAX + 32.0;
		}else if (topographySEA >= 11 && topographySEA <= 18){
			topographyZEAX = topographyZSAX;
		}
	//ｘ左方向平面判定	
	}else if (areaXOA < areaXOB){
		//移動前平面
		topographySEB = TopographySlopeNow(areaXOB, areaYB, status);	
		//ｘ座標のみ移動した平面
		topographySEA = TopographySlopeNow(areaXOAX, areaYB, status);
		//平面の高さ
		if (topographySEB == 0){
			topographyZEBX = topographyZB;
		}else if (topographySEB >= 1 && topographySEB <= 5){
			topographyZEBX = topographyZB;
		}else if (topographySEB == 6){
			topographyZEBX = topographyZB + 2.0;
		}else if (topographySEB == 7){
			topographyZEBX = topographyZB + 4.0;
		}else if (topographySEB == 8){
			topographyZEBX = topographyZB + 8.0;
		}else if (topographySEB == 9){
			topographyZEBX = topographyZB + 16.0;
		}else if (topographySEB == 10){
			topographyZEBX = topographyZB + 32.0;
		}else if (topographySEB >= 11 && topographySEB <= 18){
			topographyZEBX = topographyZSB;
		}
		if (topographySEA == 0){
			topographyZEAX = topographyZAX;
		}else if (topographySEA == 1){
			topographyZEAX = topographyZAX + 2.0;
		}else if (topographySEA == 2){
			topographyZEAX = topographyZAX + 4.0;
		}else if (topographySEA == 3){
			topographyZEAX = topographyZAX + 8.0;
		}else if (topographySEA == 4){
			topographyZEAX = topographyZAX + 16.0;
		}else if (topographySEA == 5){
			topographyZEAX = topographyZAX + 32.0;
		}else if (topographySEA >= 6 && topographySEA <= 10){
			topographyZEAX = topographyZAX;
		}else if (topographySEA >= 11 && topographySEA <= 18){
			topographyZEAX = topographyZSAX;
		}
	}else{
		topographyZEBX = topographyZEAX = (double)(TopographyHeightNow(areaXOA, areaYB, status) * 2);
	}
	//ｙ下方向平面判定	
	if (areaYA > areaYB){
		//移動前平面
		topographySEB = TopographySlopeNow(areaXOB, areaYB, status);	
		//ｙ座標のみ移動した平面
		topographySEA = TopographySlopeNow(areaXOAY, areaYA, status);
		//平面の高さ
		if (topographySEB == 0){
			topographyZEBY = topographyZSB;
		}else if (topographySEB >= 1 && topographySEB <= 10){
			topographyZEBY = topographyZSB;
		}else if (topographySEB >= 11 && topographySEB <= 14){
			topographyZEBY = topographyZB;
		}else if (topographySEB == 15){
			topographyZEBY = topographyZB + 2.0;
		}else if (topographySEB == 16){
			topographyZEBY = topographyZB + 4.0;
		}else if (topographySEB == 17){
			topographyZEBY = topographyZB + 8.0;
		}else if (topographySEB == 18){
			topographyZEBY = topographyZB + 16.0;
		}
		if (topographySEA == 0){
			topographyZEAY = topographyZSAY;
		}else if (topographySEA >= 1 && topographySEA <= 10){
			topographyZEAY = topographyZSAY;
		}else if (topographySEA == 11){
			topographyZEAY = topographyZAY + 2.0;
		}else if (topographySEA == 12){
			topographyZEAY = topographyZAY + 4.0;
		}else if (topographySEA == 13){
			topographyZEAY = topographyZAY + 8.0;
		}else if (topographySEA == 14){
			topographyZEAY = topographyZAY + 16.0;
		}else if (topographySEA >= 15 && topographySEA <= 18){
			topographyZEAY = topographyZAY;
		}
	//ｙ上方向平面判定	
	}else if (areaYA < areaYB){
		//移動前平面
		topographySEB = TopographySlopeNow(areaXOB, areaYB, status);	
		//ｙ座標のみ移動した平面
		topographySEA = TopographySlopeNow(areaXOAY, areaYA, status);
		//平面の高さ
		if (topographySEB == 0){
			topographyZEBY = topographyZSB;
		}else if (topographySEB >= 1 && topographySEB <= 10){
			topographyZEBY = topographyZSB;
		}else if (topographySEB == 11){
			topographyZEBY = topographyZB + 2.0;
		}else if (topographySEB == 12){
			topographyZEBY = topographyZB + 4.0;
		}else if (topographySEB == 13){
			topographyZEBY = topographyZB + 8.0;
		}else if (topographySEB == 14){
			topographyZEBY = topographyZB + 16.0;
		}else if (topographySEB >= 15 && topographySEB <= 18){
			topographyZEBY = topographyZB;
		}
		if (topographySEA == 0){
			topographyZEAY = topographyZSAY;
		}else if (topographySEA >= 1 && topographySEA <= 10){
			topographyZEAY = topographyZSAY;
		}else if (topographySEA >= 11 && topographySEA <= 14){
			topographyZEAY = topographyZAY;
		}else if (topographySEA == 15){
			topographyZEAY = topographyZAY + 2.0;
		}else if (topographySEA == 16){
			topographyZEAY = topographyZAY + 4.0;
		}else if (topographySEA == 17){
			topographyZEAY = topographyZAY + 8.0;
		}else if (topographySEA == 18){
			topographyZEAY = topographyZAY + 16.0;
		}
	}else{
		topographyZEBY = topographyZEAY = (double)(TopographyHeightNow(areaXOB, areaYA, status) * 2);
	}
	//ｙ移動後ｘ右方向平面判定	
	if (areaXOA > areaXOB){
		//移動前平面
		topographySEB = TopographySlopeNow(areaXOAY, areaYA, status);	
		//ｘ座標のみ移動した平面
		topographySEA = TopographySlopeNow(areaXOA, areaYA, status);
		//平面の高さ
		if (topographySEB == 0){
			topographyZEBYX = topographyZAY;
		}else if (topographySEB == 1){
			topographyZEBYX = topographyZAY + 2.0;
		}else if (topographySEB == 2){
			topographyZEBYX = topographyZAY + 4.0;
		}else if (topographySEB == 3){
			topographyZEBYX = topographyZAY + 8.0;
		}else if (topographySEB == 4){
			topographyZEBYX = topographyZAY + 16.0;
		}else if (topographySEB == 5){
			topographyZEBYX = topographyZAY + 32.0;
		}else if (topographySEB >= 6 && topographySEB <= 10){
			topographyZEBYX = topographyZAY;
		}else if (topographySEB >= 11 && topographySEB <= 18){
			topographyZEBYX = topographyZSAY;
		}
		if (topographySEA == 0){
			topographyZEAYX = topographyZAXY;
		}else if (topographySEA >= 1 && topographySEA <= 5){
			topographyZEAYX = topographyZAXY;
		}else if (topographySEA == 6){
			topographyZEAYX = topographyZAXY + 2.0;
		}else if (topographySEA == 7){
			topographyZEAYX = topographyZAXY + 4.0;
		}else if (topographySEA == 8){
			topographyZEAYX = topographyZAXY + 8.0;
		}else if (topographySEA == 9){
			topographyZEAYX = topographyZAXY + 16.0;
		}else if (topographySEA == 10){
			topographyZEAYX = topographyZAXY + 32.0;
		}else if (topographySEA >= 11 && topographySEA <= 18){
			topographyZEAYX = topographyZSAXY;
		}
	//ｙ移動後ｘ左方向平面判定	
	}else if (areaXOA < areaXOB){
		//移動前平面
		topographySEB = TopographySlopeNow(areaXOAY, areaYA, status);	
		//ｘ座標のみ移動した平面
		topographySEA = TopographySlopeNow(areaXOA, areaYA, status);
		//平面の高さ
		if (topographySEB == 0){
			topographyZEBYX = topographyZAY;
		}else if (topographySEB >= 1 && topographySEB <= 5){
			topographyZEBYX = topographyZAY;
		}else if (topographySEB == 6){
			topographyZEBYX = topographyZAY + 2.0;
		}else if (topographySEB == 7){
			topographyZEBYX = topographyZAY + 4.0;
		}else if (topographySEB == 8){
			topographyZEBYX = topographyZAY + 8.0;
		}else if (topographySEB == 9){
			topographyZEBYX = topographyZAY + 16.0;
		}else if (topographySEB == 10){
			topographyZEBYX = topographyZAY + 32.0;
		}else if (topographySEB >= 11 && topographySEB <= 18){
			topographyZEBYX = topographyZSAY;
		}
		if (topographySEA == 0){
			topographyZEAYX = topographyZAXY;
		}else if (topographySEA == 1){
			topographyZEAYX = topographyZAXY + 2.0;
		}else if (topographySEA == 2){
			topographyZEAYX = topographyZAXY + 4.0;
		}else if (topographySEA == 3){
			topographyZEAYX = topographyZAXY + 8.0;
		}else if (topographySEA == 4){
			topographyZEAYX = topographyZAXY + 16.0;
		}else if (topographySEA == 5){
			topographyZEAYX = topographyZAXY + 32.0;
		}else if (topographySEA >= 6 && topographySEA <= 10){
			topographyZEAYX = topographyZAXY;
		}else if (topographySEA >= 11 && topographySEA <= 18){
			topographyZEAYX = topographyZSAXY;
		}
	}else{
		topographyZEBYX = topographyZEAYX = (double)(TopographyHeightNow(areaXOA, areaYA, status) * 2);
	}
	//ｘ移動後ｙ下方向平面判定	
	if (areaYA > areaYB){
		//移動前平面
		topographySEB = TopographySlopeNow(areaXOAX, areaYB, status);	
		//ｙ座標のみ移動した平面
		topographySEA = TopographySlopeNow(areaXOA, areaYA, status);
		//平面の高さ
		if (topographySEB == 0){
			topographyZEBXY = topographyZSAX;
		}else if (topographySEB >= 1 && topographySEB <= 10){
			topographyZEBXY = topographyZSAX;
		}else if (topographySEB >= 11 && topographySEB <= 14){
			topographyZEBXY = topographyZAX;
		}else if (topographySEB == 15){
			topographyZEBXY = topographyZAX + 2.0;
		}else if (topographySEB == 16){
			topographyZEBXY = topographyZAX + 4.0;
		}else if (topographySEB == 17){
			topographyZEBXY = topographyZAX + 8.0;
		}else if (topographySEB == 18){
			topographyZEBXY = topographyZAX + 16.0;
		}
		if (topographySEA == 0){
			topographyZEAXY = topographyZSAXY;
		}else if (topographySEA >= 1 && topographySEA <= 10){
			topographyZEAXY = topographyZSAXY;
		}else if (topographySEA == 11){
			topographyZEAXY = topographyZAXY + 2.0;
		}else if (topographySEA == 12){
			topographyZEAXY = topographyZAXY + 4.0;
		}else if (topographySEA == 13){
			topographyZEAXY = topographyZAXY + 8.0;
		}else if (topographySEA == 14){
			topographyZEAXY = topographyZAXY + 16.0;
		}else if (topographySEA >= 15 && topographySEA <= 18){
			topographyZEAXY = topographyZAXY;
		}
	//ｘ移動後ｙ上方向平面判定	
	}else if (areaYA < areaYB){
		//移動前平面
		topographySEB = TopographySlopeNow(areaXOAX, areaYB, status);	
		//ｙ座標のみ移動した平面
		topographySEA = TopographySlopeNow(areaXOA, areaYA, status);
		//平面の高さ
		if (topographySEB == 0){
			topographyZEBXY = topographyZSAX;
		}else if (topographySEB >= 1 && topographySEB <= 10){
			topographyZEBXY = topographyZSAX;
		}else if (topographySEB == 11){
			topographyZEBXY = topographyZAX + 2.0;
		}else if (topographySEB == 12){
			topographyZEBXY = topographyZAX + 4.0;
		}else if (topographySEB == 13){
			topographyZEBXY = topographyZAX + 8.0;
		}else if (topographySEB == 14){
			topographyZEBXY = topographyZAX + 16.0;
		}else if (topographySEB >= 15 && topographySEB <= 18){
			topographyZEBXY = topographyZAX;
		}
		if (topographySEA == 0){
			topographyZEAXY = topographyZSAXY;
		}else if (topographySEA >= 1 && topographySEA <= 10){
			topographyZEAXY = topographyZSAXY;
		}else if (topographySEA >= 11 && topographySEA <= 14){
			topographyZEAXY = topographyZAXY;
		}else if (topographySEA == 15){
			topographyZEAXY = topographyZAXY + 2.0;
		}else if (topographySEA == 16){
			topographyZEAXY = topographyZAXY + 4.0;
		}else if (topographySEA == 17){
			topographyZEAXY = topographyZAXY + 8.0;
		}else if (topographySEA == 18){
			topographyZEAXY = topographyZAXY + 16.0;
		}
	}else{
		topographyZEBXY = topographyZEAXY = (double)(TopographyHeightNow(areaXOA, areaYA, status) * 2);
	}
	//ｘ右方向落差判定	
	if (areaXLA > areaXLB){
		//移動前落差
		topographySEB = TopographySlopeNow(areaXLB, areaYB, status);	
		//ｘ座標のみ移動した落差
		topographySEA = TopographySlopeNow(areaXLA, areaYB, status);
		//落差の高さ
		if (topographySEB == 0){
			topographyZEBXE = (double)(TopographyHeightNow(areaXLB, areaYB, status) * 2);
		}else if (topographySEB == 1){
			topographyZEBXE = (double)(TopographyHeightNow(areaXLB, areaYB, status) * 2) + 2.0;
		}else if (topographySEB == 2){
			topographyZEBXE = (double)(TopographyHeightNow(areaXLB, areaYB, status) * 2) + 4.0;
		}else if (topographySEB == 3){
			topographyZEBXE = (double)(TopographyHeightNow(areaXLB, areaYB, status) * 2) + 8.0;
		}else if (topographySEB == 4){
			topographyZEBXE = (double)(TopographyHeightNow(areaXLB, areaYB, status) * 2) + 16.0;
		}else if (topographySEB == 5){
			topographyZEBXE = (double)(TopographyHeightNow(areaXLB, areaYB, status) * 2) + 32.0;
		}else if (topographySEB >= 6 && topographySEB <= 10){
			topographyZEBXE = (double)(TopographyHeightNow(areaXLB, areaYB, status) * 2);
		}else if (topographySEB == 11){
			topographyZEBXE = (double)(TopographyHeightNow(areaXLB, areaYB, status) * 2) + (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) / 2.0;
		}else if (topographySEB == 12){
			topographyZEBXE = (double)(TopographyHeightNow(areaXLB, areaYB, status) * 2) + 406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0;
		}else if (topographySEB == 13){
			topographyZEBXE = (double)(TopographyHeightNow(areaXLB, areaYB, status) * 2) + (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) * 2.0;
		}else if (topographySEB == 14){
			topographyZEBXE = (double)(TopographyHeightNow(areaXLB, areaYB, status) * 2) + (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) * 4.0;
		}else if (topographySEB == 15){
			topographyZEBXE = (double)(TopographyHeightNow(areaXLB, areaYB, status) * 2) + 2.0 - (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) / 2.0;
		}else if (topographySEB == 16){
			topographyZEBXE = (double)(TopographyHeightNow(areaXLB, areaYB, status) * 2) + 4.0 - (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0);
		}else if (topographySEB == 17){
			topographyZEBXE = (double)(TopographyHeightNow(areaXLB, areaYB, status) * 2) + 8.0 - (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) * 2.0;
		}else if (topographySEB == 18){
			topographyZEBXE = (double)(TopographyHeightNow(areaXLB, areaYB, status) * 2) + 16.0 - (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) * 4.0;
		}
		if (topographySEA == 0){
			topographyZEAXE = (double)(TopographyHeightNow(areaXLA, areaYB, status) * 2);
		}else if (topographySEA >= 1 && topographySEA <= 5){
			topographyZEAXE = (double)(TopographyHeightNow(areaXLA, areaYB, status) * 2);
		}else if (topographySEA == 6){
			topographyZEAXE = (double)(TopographyHeightNow(areaXLA, areaYB, status) * 2) + 2.0;
		}else if (topographySEA == 7){
			topographyZEAXE = (double)(TopographyHeightNow(areaXLA, areaYB, status) * 2) + 4.0;
		}else if (topographySEA == 8){
			topographyZEAXE = (double)(TopographyHeightNow(areaXLA, areaYB, status) * 2) + 8.0;
		}else if (topographySEA == 9){
			topographyZEAXE = (double)(TopographyHeightNow(areaXLA, areaYB, status) * 2) + 16.0;
		}else if (topographySEA == 10){
			topographyZEAXE = (double)(TopographyHeightNow(areaXLA, areaYB, status) * 2) + 32.0;
		}else if (topographySEA == 11){
			topographyZEAXE = (double)(TopographyHeightNow(areaXLA, areaYB, status) * 2) + (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) / 2.0;
		}else if (topographySEA == 12){
			topographyZEAXE = (double)(TopographyHeightNow(areaXLA, areaYB, status) * 2) + 406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0;
		}else if (topographySEA == 13){
			topographyZEAXE = (double)(TopographyHeightNow(areaXLA, areaYB, status) * 2) + (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) * 2.0;
		}else if (topographySEA == 14){
			topographyZEAXE = (double)(TopographyHeightNow(areaXLA, areaYB, status) * 2) + (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) * 4.0;
		}else if (topographySEA == 15){
			topographyZEAXE = (double)(TopographyHeightNow(areaXLA, areaYB, status) * 2) + 2.0 - (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) / 2.0;
		}else if (topographySEA == 16){
			topographyZEAXE = (double)(TopographyHeightNow(areaXLA, areaYB, status) * 2) + 4.0 - (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0);
		}else if (topographySEA == 17){
			topographyZEAXE = (double)(TopographyHeightNow(areaXLA, areaYB, status) * 2) + 8.0 - (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) * 2.0;
		}else if (topographySEA == 18){
			topographyZEAXE = (double)(TopographyHeightNow(areaXLA, areaYB, status) * 2) + 16.0 - (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) * 4.0;
		}
	//ｘ左方向落差判定	
	}else if (areaXRA < areaXRB){
		//移動前落差
		topographySEB = TopographySlopeNow(areaXRB, areaYB, status);	
		//ｘ座標のみ移動した落差
		topographySEA = TopographySlopeNow(areaXRA, areaYB, status);
		//落差の高さ
		if (topographySEB == 0){
			topographyZEBXE = (double)(TopographyHeightNow(areaXRB, areaYB, status) * 2);
		}else if (topographySEB >= 1 && topographySEB <= 5){
			topographyZEBXE = (double)(TopographyHeightNow(areaXRB, areaYB, status) * 2);
		}else if (topographySEB == 6){
			topographyZEBXE = (double)(TopographyHeightNow(areaXRB, areaYB, status) * 2) + 2.0;
		}else if (topographySEB == 7){
			topographyZEBXE = (double)(TopographyHeightNow(areaXRB, areaYB, status) * 2) + 4.0;
		}else if (topographySEB == 8){
			topographyZEBXE = (double)(TopographyHeightNow(areaXRB, areaYB, status) * 2) + 8.0;
		}else if (topographySEB == 9){
			topographyZEBXE = (double)(TopographyHeightNow(areaXRB, areaYB, status) * 2) + 16.0;
		}else if (topographySEB == 10){
			topographyZEBXE = (double)(TopographyHeightNow(areaXRB, areaYB, status) * 2) + 32.0;
		}else if (topographySEB == 11){
			topographyZEBXE = (double)(TopographyHeightNow(areaXRB, areaYB, status) * 2) + (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) / 2.0;
		}else if (topographySEB == 12){
			topographyZEBXE = (double)(TopographyHeightNow(areaXRB, areaYB, status) * 2) + 406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0;
		}else if (topographySEB == 13){
			topographyZEBXE = (double)(TopographyHeightNow(areaXRB, areaYB, status) * 2) + (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) * 2.0;
		}else if (topographySEB == 14){
			topographyZEBXE = (double)(TopographyHeightNow(areaXRB, areaYB, status) * 2) + (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) * 4.0;
		}else if (topographySEB == 15){
			topographyZEBXE = (double)(TopographyHeightNow(areaXRB, areaYB, status) * 2) + 2.0 - (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) / 2.0;
		}else if (topographySEB == 16){
			topographyZEBXE = (double)(TopographyHeightNow(areaXRB, areaYB, status) * 2) + 4.0 - (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0);
		}else if (topographySEB == 17){
			topographyZEBXE = (double)(TopographyHeightNow(areaXRB, areaYB, status) * 2) + 8.0 - (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) * 2.0;
		}else if (topographySEB == 18){
			topographyZEBXE = (double)(TopographyHeightNow(areaXRB, areaYB, status) * 2) + 16.0 - (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) * 4.0;
		}
		if (topographySEA == 0){
			topographyZEAXE = (double)(TopographyHeightNow(areaXRA, areaYB, status) * 2);
		}else if (topographySEA == 1){
			topographyZEAXE = (double)(TopographyHeightNow(areaXRA, areaYB, status) * 2) + 2.0;
		}else if (topographySEA == 2){
			topographyZEAXE = (double)(TopographyHeightNow(areaXRA, areaYB, status) * 2) + 4.0;
		}else if (topographySEA == 3){
			topographyZEAXE = (double)(TopographyHeightNow(areaXRA, areaYB, status) * 2) + 8.0;
		}else if (topographySEA == 4){
			topographyZEAXE = (double)(TopographyHeightNow(areaXRA, areaYB, status) * 2) + 16.0;
		}else if (topographySEA == 5){
			topographyZEAXE = (double)(TopographyHeightNow(areaXRA, areaYB, status) * 2) + 32.0;
		}else if (topographySEA >= 6 && topographySEA <= 10){
			topographyZEAXE = (double)(TopographyHeightNow(areaXRA, areaYB, status) * 2);
		}else if (topographySEA == 11){
			topographyZEAXE = (double)(TopographyHeightNow(areaXRA, areaYB, status) * 2) + (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) / 2.0;
		}else if (topographySEA == 12){
			topographyZEAXE = (double)(TopographyHeightNow(areaXRA, areaYB, status) * 2) + 406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0;
		}else if (topographySEA == 13){
			topographyZEAXE = (double)(TopographyHeightNow(areaXRA, areaYB, status) * 2) + (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) * 2.0;
		}else if (topographySEA == 14){
			topographyZEAXE = (double)(TopographyHeightNow(areaXRA, areaYB, status) * 2) + (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) * 4.0;
		}else if (topographySEA == 15){
			topographyZEAXE = (double)(TopographyHeightNow(areaXRA, areaYB, status) * 2) + 2.0 - (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) / 2.0;
		}else if (topographySEA == 16){
			topographyZEAXE = (double)(TopographyHeightNow(areaXRA, areaYB, status) * 2) + 4.0 - (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0);
		}else if (topographySEA == 17){
			topographyZEAXE = (double)(TopographyHeightNow(areaXRA, areaYB, status) * 2) + 8.0 - (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) * 2.0;
		}else if (topographySEA == 18){
			topographyZEAXE = (double)(TopographyHeightNow(areaXRA, areaYB, status) * 2) + 16.0 - (406.0 - status->y - (double)(topographyDepth - areaYB - 1) * 4.0) * 4.0;
		}
	}else{
		topographyZEBXE = topographyZEAXE = topographyZB;
	}

	status->zzz = status->z + status->moveZ - topographyZSB;
	floatZB = status->floatZ;
	//平面判定処理	
	if (((topographyZEAX == topographyZEBX && topographyZEAY == topographyZEBY && topographyZEAYX == topographyZEBYX && topographyZEAXY == topographyZEBXY && topographyZEAXE >= topographyZEBXE) || 
	(status->topographyZW > 0.0 && topographyZSB + status->topographyZW == topographyZSAXY + topographyZWAXY)) && 
//	fabs(status->z + status->moveZ - topographyZSB - floatZB) <= 0.001 && !status->baseOn) smoothOn = true;
	(status->z + status->moveZ - topographyZSB - floatZB <= 0.001 || (status->moveZ > 0.0 && status->z - topographyZSB - floatZB <= 0.001)) && !status->baseOn) smoothOn = true;
	else if (((status->weaponType == 1 && (status->hitType == 11 || status->hitType == 44 || status->takeType == 33)) || status->weaponType == 2 || status->weaponType == 3 || status->weaponType == 4 || status->weaponType == 6 || status->weaponType == 13)
	 && topographyZWB > 0.0 && topographyZSB + status->topographyZW == topographyZSAXY + topographyZWAXY) smoothOn = true;
	else smoothOn = false;

	if (status->x + status->moveX + status->widthdefault >= 0.0) areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft;
	else areaXCA = (int)((status->x + status->moveX + status->widthdefault) / 16.0) + outsideLeft - 1;

	//立ち位置情報取得
	status->areaXOA = areaXOA;
	status->areaXLA = areaXLA;
	status->areaXCA = areaXCA;
	status->areaXRA = areaXRA;
	//水面浮揚時の高さ取得
	status->floatOn = true;
	if (status->weaponType == 3 || status->weaponType == 6){
		if (topographyZWAXY - 14.0 >= 0.0 && status->floatCount >= 8) status->floatZ = topographyZWAXY - 14.0;
		else if (topographyZWAXY - 16.0 >= 0.0 && status->floatCount >= 0) status->floatZ = topographyZWAXY - 16.0;
		else{
			status->floatZ = 0.0;
			status->floatOn = false;
		}
	}else if (status->weaponType == 2 || status->weaponType == 4 || status->weaponType == 13 || status->weaponType == 17){
		if (topographyZWAXY - 2.0 >= 0.0 && status->floatCount >= 8) status->floatZ = topographyZWAXY - 2.0;
		else if (topographyZWAXY - 4.0 >= 0.0 && status->floatCount >= 0) status->floatZ = topographyZWAXY - 4.0;
		else{
			status->floatZ = 0.0;
			status->floatOn = false;
		}
	}else if ((status->weaponType == 1 && status->takeType == 33) || (status->weaponType == 3 && status->holdType == 33)){	//桶入り
		if (topographyZWAXY - 14.0 >= 0.0 && status->floatCount >= 8) status->floatZ = topographyZWAXY - 14.0;
		else if (topographyZWAXY - 16.0 >= 0.0 && status->floatCount >= 0) status->floatZ = topographyZWAXY - 16.0;
		else{
			status->floatZ = 0.0;
			status->floatOn = false;
		}
	}else if (status->weaponType == 1 && (status->hitType == 11 || status->hitType == 25 || status->hitType == 26 || status->hitType == 44)){
		if (topographyZWAXY - 14.0 >= 0.0 && status->floatCount >= 8) status->floatZ = topographyZWAXY - 14.0;
		else if (topographyZWAXY - 16.0 >= 0.0 && status->floatCount >= 0) status->floatZ = topographyZWAXY - 16.0;
		else{
			status->floatZ = 0.0;
			status->floatOn = false;
		}
	}else{
		status->floatZ = 0.0;
		status->floatOn = false;
	}
	//地形の抵抗値取得
	status->accelType = accelType;
	status->resistType = TopographyFloorNow(areaXOA, areaYA, status);
	if (status->floatOn){
		status->topographyResist = 0.6;
	}else if (TopographyFloorNow(areaXOA, areaYA, status) >= 1 && TopographyFloorNow(areaXOA, areaYA, status) <= 20){
	}else{
//		status->topographyResist = 1.0;
	}

	status->topographyZB = 0.0;
	status->topographyZAX = 0.0;
	status->topographyZAY = topographyZEBY;
	status->topographyZAXY = topographyZEAY;
	status->areaYA = areaYA;
	status->smoothOn = smoothOn;
/*	char chaa[200];
	char chaaa[200];
	sprintf(chaaa, "枠　%d", 46);
	sprintf(chaa, "手前　%d", 75);
	MessageBox(NULL,chaa,chaaa,MB_OK);
*/

	//平面に沿って沈み込む
	if (status->floatZ <= 0.0 && status->z + status->moveZ - topographyZSB <= 0.001 && topographyZSAXY <= topographyZSB && smoothOn){
		status->moveZ = status->moveZ + topographyZSAXY - topographyZSB - 0.5;
	}else if (status->floatZ >= 0.0 && status->moveZ <= 0.0 && topographyZWAXY > 0.0 && fabs(status->z - topographyZSB - floatZB) < 0.01 && topographyZWB == topographyZWAXY){
		if (status->floatZ > 0.0 && topographyZSAXY <= topographyZSB && smoothOn) status->moveZ = status->moveZ + topographyZSAXY - topographyZSB - 0.5;	//傾斜水面
		if (status->floatZ <= floatZB) status->moveZ = status->moveZ + status->floatZ - floatZB;
	}

	status->topographyZW = topographyZWAXY;
	status->topographyZ = topographyZSAXY;
	status->topographySlope = TopographySlopeNow(status->areaXOA, status->areaYA, status);
	status->topographyFloor = TopographyFloorNow(status->areaXOA, status->areaYA, status);
	
	//高すぎ処理
	if (status->z >= 1022.0){
		if (status->areaXOA * 2 < topographyWidth){
			status->moveX = 1.0;
		}else if (status->areaXOA * 2 >= topographyWidth){
			status->moveX = -1.0;
		}
		if (status->areaYA < topographyDepth / 2){
			status->moveY = 1.0;
		}else if (status->areaYA >= topographyDepth / 2){
			status->moveY = -1.0;
		}
		int rnd = (int)(rand() * 21 / (1.0 + RAND_MAX));
		if (status->areaXRA >= topographyWidth - 1) rnd = 9;
		else if (status->areaXLA < 1) rnd = 11;
		status->moveX += (rnd - 10.0) * 0.5;
		rnd = (int)(rand() * 21 / (1.0 + RAND_MAX));
		if (status->areaYA >= topographyDepth - 1 - 2) rnd = 9;
		else if (status->areaYA <= 2) rnd = 11;
		status->moveY += (rnd - 10.0) * 0.5;
	}
	if (status->areaXLA < 0) status->moveX = 1.0;
	else if (status->areaXRA >= topographyWidth) status->moveX = -1.0;
	if (status->areaYA < 0) status->moveY = 1.0;
	else if (status->areaYA >= topographyDepth) status->moveY = -1.0;
	//壁めり込み処理
	if (status->z + status->moveZ < status->topographyZ + status->floatZ){
		if (status->moveZ <= 0.0) status->moveZ = 0.0;
		if (status->z >= status->topographyZ + status->floatZ || standSmooth || smoothOn){
			status->z = status->topographyZ + status->floatZ;
		}else{
			if (TopographyHeightNow(areaXLA, areaYA, status) < TopographyHeightNow(areaXRA, areaYA, status)) status->moveX = -2.0;
			else status->moveX = 2.0;
			status->moveZ = -1.0;
		}
	}
	//持ち上げられ状態は完全に相手に依存
	if (status->holdType){
		status->moveX = 0.0;
		status->moveY = 0.0;
		status->moveZ = 0.0;
		if (status->areaXLA < 0) status->moveX = 1.0;
		else if (status->areaXRA >= topographyWidth) status->moveX = -1.0;
		if (status->areaYA < 0) status->moveY = 1.0;
		else if (status->areaYA >= topographyDepth) status->moveY = -1.0;
	}
}

//地形情報取得
void Stage::ThisTopography(
		double moveX,
		double moveY,
		int &areaXT,
		int &areaXO,
		int &topographyS,
		double &topographyZ,
		double &topographyZS,
		double &topographyZW,
		bool &standSmooth,
		Status *status
	)
{
	int areaXL, areaXC, areaXR;
	int areaY;
	double topographyZEL, topographyZER;
	bool smoothZEOn = true;
	if (status->x + moveX >= 0) areaXL = (int)((status->x + moveX) / 16) + outsideLeft;
	else areaXL = (int)((status->x + moveX) / 16) + outsideLeft - 1;
	if (status->x + moveX + status->widthdefault >= 0) areaXC = (int)((status->x + moveX + status->widthdefault) / 16) + outsideLeft;
	else areaXC = (int)((status->x + moveX + status->widthdefault) / 16) + outsideLeft - 1;
	if (status->x + moveX + status->widthdefault * 2 - 0.0001 >= 0) areaXR = (int)((status->x + moveX + status->widthdefault * 2 - 0.0001) / 16) + outsideLeft;
	else areaXR = (int)((status->x + moveX + status->widthdefault * 2 - 0.0001) / 16) + outsideLeft - 1;
	if (topographyDepth * 4.0 - 0.0 >= 406.0 - status->y - moveY) areaY = topographyDepth - (int)((406.0 - status->y - moveY) / 4.0) - 1;
	else areaY = -1;
	if (areaXR >= topographyWidth){
		topographyZ = 2000.0;
		topographyZS = 2000.0;
		areaXT = areaXR;
		areaXO = areaXR;
		topographyS = 0;
		topographyZW = 0.0;
	}else if (areaXL < 0){
		topographyZ = 2000.0;
		topographyZS = 2000.0;
		areaXT = areaXL;
		areaXO = areaXL;
		topographyS = 0;
		topographyZW = 0.0;
	}else if (areaY >= topographyDepth || areaY < 0){
		topographyZ = 2000.0;
		topographyZS = 2000.0;
		areaXT = areaXC;
		areaXO = areaXC;
		topographyS = 0;
		topographyZW = 0.0;
	}else{
		smoothZEOn = true;
		topographyZ = (double)(TopographyHeightNow(areaXL, areaY, status) * 2);
		areaXT = areaXL;
		for (int i = areaXL;i < areaXR;i++){
			double topographyZELWtemp, topographyZERWtemp;
			RightLevel(i, areaY, status->y + moveY, status->z, status->height, status->z, topographyZEL, topographyZER, topographyZELWtemp, topographyZERWtemp);
			if (topographyZEL != topographyZER){
				smoothZEOn = false;
				level.push_back(i);
			}
			if (topographyZEL > topographyZ){
				areaXT = i;
				topographyZ = topographyZEL;
			}
			if (topographyZER > topographyZ){
				areaXT = i + 1;
				topographyZ = topographyZER;
			}
		}
		if (areaXT == areaXL){	//端が自身の中心に向かって下るように傾斜する場合、傾斜の最下端を最高点に
			for (int i = areaXL;i < areaXC;i++){
				int topographySNow = TopographySlopeNow(i, areaY, status);
				int topographySAfter = TopographySlopeNow(i + 1, areaY, status);
				if (topographySNow >= 6 && topographySNow <= 10 && 
				topographySAfter >= 6 && topographySAfter <= 10){
					bool stop = false;
					for (int j = 0;j < level.size();j++){
						if (level[j] == i) stop = true;
					}
					if (!stop) areaXT++;
				}else{
					break;
				}
			}
		}else if (areaXT == areaXR){
			for (int i = areaXR;i > areaXC;i--){
				int topographySNow = TopographySlopeNow(i, areaY, status);
				int topographySBefore = TopographySlopeNow(i - 1, areaY, status);
				if (topographySNow >= 1 && topographySNow <= 5 && 
				topographySBefore >= 1 && topographySBefore <= 5){
					bool stop = false;
					for (int j = 0;j < level.size();j++){
						if (level[j] == i - 1) stop = true;
					}
					if (!stop) areaXT--;
				}else{
					break;
				}
			}
		}
		standSmooth = smoothZEOn;
		if (smoothZEOn){
			areaXO = areaXC;
		}else{
			for (int i = 0;i < level.size();i++){
				if ((areaXC < areaXT && level[i] >= areaXC && level[i] < areaXT)
				 || (areaXC > areaXT && level[i] >= areaXT && level[i] < areaXC)){
					areaXO = areaXT;
					break;
				}
				areaXO = areaXC;
			}
		}
		level.clear();
		topographyZ = (double)(TopographyHeightNow(areaXO, areaY, status) * 2);
		topographyS = TopographySlopeNow(areaXO, areaY, status);
		if (topographyS == 0){
			topographyZS = topographyZ;
		}else if (topographyS == 11){
			topographyZS = topographyZ + (406.0 - status->y - moveY - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
		}else if (topographyS == 12){
			topographyZS = topographyZ + 406.0 - status->y - moveY - (double)(topographyDepth - areaY - 1) * 4.0;
		}else if (topographyS == 13){
			topographyZS = topographyZ + (406.0 - status->y - moveY - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
		}else if (topographyS == 14){
			topographyZS = topographyZ + (406.0 - status->y - moveY - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
		}else if (topographyS == 15){
			topographyZS = topographyZ + 2.0 - (406.0 - status->y - moveY - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
		}else if (topographyS == 16){
			topographyZS = topographyZ + 4.0 - (406.0 - status->y - moveY - (double)(topographyDepth - areaY - 1) * 4.0);
		}else if (topographyS == 17){
			topographyZS = topographyZ + 8.0 - (406.0 - status->y - moveY - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
		}else if (topographyS == 18){
			topographyZS = topographyZ + 16.0 - (406.0 - status->y - moveY - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
		}
		if (areaXO == areaXC){
			if (topographyS == 1){
				topographyZS = topographyZ + (status->x + status->widthdefault + moveX - (double)(areaXC - outsideLeft) * 16.0) / 8.0;
			}else if (topographyS == 2){
				topographyZS = topographyZ + (status->x + status->widthdefault + moveX - (double)(areaXC - outsideLeft) * 16.0) / 4.0;
			}else if (topographyS == 3){
				topographyZS = topographyZ + (status->x + status->widthdefault + moveX - (double)(areaXC - outsideLeft) * 16.0) / 2.0;
			}else if (topographyS == 4){
				topographyZS = topographyZ + status->x + status->widthdefault + moveX - (double)(areaXC - outsideLeft) * 16.0;
			}else if (topographyS == 5){
				topographyZS = topographyZ + (status->x + status->widthdefault + moveX - (double)(areaXC - outsideLeft) * 16.0) * 2.0;
			}else if (topographyS == 6){
				topographyZS = topographyZ + 2.0 - (status->x + status->widthdefault + moveX - (double)(areaXC - outsideLeft) * 16.0) / 8.0;
			}else if (topographyS == 7){
				topographyZS = topographyZ + 4.0 - (status->x + status->widthdefault + moveX - (double)(areaXC - outsideLeft) * 16.0) / 4.0;
			}else if (topographyS == 8){
				topographyZS = topographyZ + 8.0 - (status->x + status->widthdefault + moveX - (double)(areaXC - outsideLeft) * 16.0) / 2.0;
			}else if (topographyS == 9){
				topographyZS = topographyZ + 16.0 - (status->x + status->widthdefault + moveX - (double)(areaXC - outsideLeft) * 16.0);
			}else if (topographyS == 10){
				topographyZS = topographyZ + 32.0 - (status->x + status->widthdefault + moveX - (double)(areaXC - outsideLeft) * 16.0) * 2.0;
			}
		}else if (areaXO == areaXL){
			if (topographyS == 1){
				topographyZS = topographyZ + 2.0;
			}else if (topographyS == 2){
				topographyZS = topographyZ + 4.0;
			}else if (topographyS == 3){
				topographyZS = topographyZ + 8.0;
			}else if (topographyS == 4){
				topographyZS = topographyZ + 16.0;
			}else if (topographyS == 5){
				topographyZS = topographyZ + 32.0;
			}else if (topographyS >= 6 && topographyS <= 10){
				topographyZS = topographyZ;
			}
		}else if (areaXO == areaXR){
			if (topographyS >= 1 && topographyS <= 5){
				topographyZS = topographyZ;
			}else if (topographyS == 6){
				topographyZS = topographyZ + 2.0;
			}else if (topographyS == 7){
				topographyZS = topographyZ + 4.0;
			}else if (topographyS == 8){
				topographyZS = topographyZ + 8.0;
			}else if (topographyS == 9){
				topographyZS = topographyZ + 16.0;
			}else if (topographyS == 10){
				topographyZS = topographyZ + 32.0;
			}
		}else if (areaXO < areaXC){
			for (int i = areaXL;i < areaXO;i++){
				int topographySNow = TopographySlopeNow(i, areaY, status);
				int topographySAfter = TopographySlopeNow(i + 1, areaY, status);
				if (topographySNow >= 6 && topographySNow <= 10 && 
				topographySAfter >= 6 && topographySAfter <= 10){	//立ち位置が中心に向かって下る傾斜が連続してる場合
					topographyZS = topographyZ;
				}else{
					if (topographyS == 1){
						topographyZS = topographyZ + 2.0;
					}else if (topographyS == 2){
						topographyZS = topographyZ + 4.0;
					}else if (topographyS == 3){
						topographyZS = topographyZ + 8.0;
					}else if (topographyS == 4){
						topographyZS = topographyZ + 16.0;
					}else if (topographyS == 5){
						topographyZS = topographyZ + 32.0;
					}else if (topographyS == 6){
						topographyZS = topographyZ + 2.0;
					}else if (topographyS == 7){
						topographyZS = topographyZ + 4.0;
					}else if (topographyS == 8){
						topographyZS = topographyZ + 8.0;
					}else if (topographyS == 9){
						topographyZS = topographyZ + 16.0;
					}else if (topographyS == 10){
						topographyZS = topographyZ + 32.0;
					}
					break;
				}
			}
		}else if (areaXO > areaXC){
			for (int i = areaXR;i > areaXO;i--){
				int topographySNow = TopographySlopeNow(i, areaY, status);
				int topographySBefore = TopographySlopeNow(i - 1, areaY, status);
				if (topographySNow >= 1 && topographySNow <= 5 && 
				topographySBefore >= 1 && topographySBefore <= 5){	//立ち位置が中心に向かって下る傾斜が連続してる場合
					topographyZS = topographyZ;
				}else{
					if (topographyS == 1){
						topographyZS = topographyZ + 2.0;
					}else if (topographyS == 2){
						topographyZS = topographyZ + 4.0;
					}else if (topographyS == 3){
						topographyZS = topographyZ + 8.0;
					}else if (topographyS == 4){
						topographyZS = topographyZ + 16.0;
					}else if (topographyS == 5){
						topographyZS = topographyZ + 32.0;
					}else if (topographyS == 6){
						topographyZS = topographyZ + 2.0;
					}else if (topographyS == 7){
						topographyZS = topographyZ + 4.0;
					}else if (topographyS == 8){
						topographyZS = topographyZ + 8.0;
					}else if (topographyS == 9){
						topographyZS = topographyZ + 16.0;
					}else if (topographyS == 10){
						topographyZS = topographyZ + 32.0;
					}
					break;
				}
			}
		}
		//水中処理
		//水面の高さ取得
		int topographyFNow = TopographyFloorNow(areaXO, areaY, status);
		if (topographyFNow == 1 || topographyFNow == 5 || topographyFNow == 9 || topographyFNow == 13 || topographyFNow == 17){
			topographyZW = 16.0;
		}else if (topographyFNow == 2 || topographyFNow == 6 || topographyFNow == 10 || topographyFNow == 14 || topographyFNow == 18){
			topographyZW = 32.0;
		}else if (topographyFNow == 3 || topographyFNow == 7 || topographyFNow == 11 || topographyFNow == 15 || topographyFNow == 19){
			topographyZW = 48.0;
		}else if (topographyFNow == 4 || topographyFNow == 8 || topographyFNow == 12 || topographyFNow == 16 || topographyFNow == 20){
			topographyZW = 64.0;
		}else if (topographyFNow == 22){
			topographyZW = 16.0;	//溶岩
		}else{
			topographyZW = 0.0;
		}
	}
}


//空中地形を含めた高さ取得
int Stage::TopographyHeightNow(
		int areaX,
		int areaY,
		Status *status
	)
{
	int Height;
	if (areaY >= 0 && areaY < topographyDepth && areaX >= 0 && areaX < topographyWidth){
		Height = topogHeight[areaY][areaX];
	}else{
		Height = 512;
	}
	for (int i = 0;i < topogAirObjectHeight.size();i++){
		if (areaX >= AirObjectX[i] && areaX < topogAirObjectHeight[i][0].size() + AirObjectX[i] && 
		areaY >= AirObjectY[i] && areaY < topogAirObjectHeight[i].size() + AirObjectY[i] && 
		status->z + status->height * 2.0 + moveZ > (double)(AirObjectZ[i] * 2)){
			if (topogAirObjectHeight[i][areaY - AirObjectY[i]][areaX - AirObjectX[i]] + AirObjectZ[i] > Height) Height = topogAirObjectHeight[i][areaY - AirObjectY[i]][areaX - AirObjectX[i]] + AirObjectZ[i];
		}
	}
	return Height;
}
int Stage::TopographyHeightNow(
		int areaX,
		int areaY,
		double z,
		int height
	)
{
	int Height;
	if (areaY >= 0 && areaY < topographyDepth && areaX >= 0 && areaX < topographyWidth){
		Height = topogHeight[areaY][areaX];
	}else{
		Height = 512;
	}
	for (int i = 0;i < topogAirObjectHeight.size();i++){
		if (areaX >= AirObjectX[i] && areaX < topogAirObjectHeight[i][0].size() + AirObjectX[i] && 
		areaY >= AirObjectY[i] && areaY < topogAirObjectHeight[i].size() + AirObjectY[i] && 
		z + height * 2.0 + moveZ > (double)(AirObjectZ[i] * 2)){
			if (topogAirObjectHeight[i][areaY - AirObjectY[i]][areaX - AirObjectX[i]] + AirObjectZ[i] > Height) Height = topogAirObjectHeight[i][areaY - AirObjectY[i]][areaX - AirObjectX[i]] + AirObjectZ[i];
		}
	}
	return Height;
}

//空中地形を含めた傾斜取得
int Stage::TopographySlopeNow(
		int areaX,
		int areaY,
		Status *status
	)
{
	int Slope;
	int Height;
	if (areaY >= 0 && areaY < topographyDepth && areaX >= 0 && areaX < topographyWidth){
		Height = topogHeight[areaY][areaX];
		Slope = topogSlope[areaY][areaX];
	}else{
		Height = 512;
		Slope = 0;
	}
	for (int i = 0;i < topogAirObjectSlope.size();i++){
		if (areaX >= AirObjectX[i] && areaX < topogAirObjectSlope[i][0].size() + AirObjectX[i] && 
		areaY >= AirObjectY[i] && areaY < topogAirObjectSlope[i].size() + AirObjectY[i] && 
		status->z + status->height * 2.0 + moveZ > (double)(AirObjectZ[i] * 2)){
			if (topogAirObjectHeight[i][areaY - AirObjectY[i]][areaX - AirObjectX[i]] + AirObjectZ[i] > Height){
				Height = topogAirObjectHeight[i][areaY - AirObjectY[i]][areaX - AirObjectX[i]] + AirObjectZ[i];
				Slope = topogAirObjectSlope[i][areaY - AirObjectY[i]][areaX - AirObjectX[i]];
			}
		}
	}
	return Slope;
}
int Stage::TopographySlopeNow(
		int areaX,
		int areaY,
		double z,
		int height
	)
{
	int Slope;
	int Height;
	if (areaY >= 0 && areaY < topographyDepth && areaX >= 0 && areaX < topographyWidth){
		Height = topogHeight[areaY][areaX];
		Slope = topogSlope[areaY][areaX];
	}else{
		Height = 512;
		Slope = 0;
	}
	for (int i = 0;i < topogAirObjectSlope.size();i++){
		if (areaX >= AirObjectX[i] && areaX < topogAirObjectSlope[i][0].size() + AirObjectX[i] && 
		areaY >= AirObjectY[i] && areaY < topogAirObjectSlope[i].size() + AirObjectY[i] && 
		z + height * 2.0 + moveZ > (double)(AirObjectZ[i] * 2)){
			if (topogAirObjectHeight[i][areaY - AirObjectY[i]][areaX - AirObjectX[i]] + AirObjectZ[i] > Height){
				Height = topogAirObjectHeight[i][areaY - AirObjectY[i]][areaX - AirObjectX[i]] + AirObjectZ[i];
				Slope = topogAirObjectSlope[i][areaY - AirObjectY[i]][areaX - AirObjectX[i]];
			}
		}
	}
	return Slope;
}

//空中地形を含めた床情報取得
int Stage::TopographyFloorNow(
		int areaX,
		int areaY,
		Status *status
	)
{
	int Floor;
	int Height;
	if (areaY >= 0 && areaY < topographyDepth && areaX >= 0 && areaX < topographyWidth){
		Height = topogHeight[areaY][areaX];
		Floor = topogFloor[areaY][areaX];
	}else{
		Height = 512;
		Floor = 0;
	}
	for (int i = 0;i < topogAirObjectFloor.size();i++){
		if (areaX >= AirObjectX[i] && areaX < topogAirObjectFloor[i][0].size() + AirObjectX[i] && 
		areaY >= AirObjectY[i] && areaY < topogAirObjectFloor[i].size() + AirObjectY[i] && 
		status->z + status->height * 2.0 + moveZ > (double)(AirObjectZ[i] * 2)){
			if (topogAirObjectHeight[i][areaY - AirObjectY[i]][areaX - AirObjectX[i]] + AirObjectZ[i] > Height){
				Height = topogAirObjectHeight[i][areaY - AirObjectY[i]][areaX - AirObjectX[i]] + AirObjectZ[i];
				Floor = topogAirObjectFloor[i][areaY - AirObjectY[i]][areaX - AirObjectX[i]];
			}
		}
	}
	return Floor;
}
int Stage::TopographyFloorNow(
		int areaX,
		int areaY,
		double z,
		int height
	)
{
	int Floor;
	int Height;
	if (areaY >= 0 && areaY < topographyDepth && areaX >= 0 && areaX < topographyWidth){
		Height = topogHeight[areaY][areaX];
		Floor = topogFloor[areaY][areaX];
	}else{
		Height = 512;
		Floor = 0;
	}
	for (int i = 0;i < topogAirObjectFloor.size();i++){
		if (areaX >= AirObjectX[i] && areaX < topogAirObjectFloor[i][0].size() + AirObjectX[i] && 
		areaY >= AirObjectY[i] && areaY < topogAirObjectFloor[i].size() + AirObjectY[i] && 
		z + height * 2.0 + moveZ > (double)(AirObjectZ[i] * 2)){
			if (topogAirObjectHeight[i][areaY - AirObjectY[i]][areaX - AirObjectX[i]] + AirObjectZ[i] > Height){
				Height = topogAirObjectHeight[i][areaY - AirObjectY[i]][areaX - AirObjectX[i]] + AirObjectZ[i];
				Floor = topogAirObjectFloor[i][areaY - AirObjectY[i]][areaX - AirObjectX[i]];
			}
		}
	}
	return Floor;
}

//空中地形の天井情報取得
int Stage::TopographyCeilingNow(
		int areaX,
		int areaY,
		double z,
		int height
	)
{
	int Ceiling = 1024;
	for (int i = 0;i < topogAirObjectHeight.size();i++){
		if (areaX >= AirObjectX[i] && areaX < topogAirObjectHeight[i][0].size() + AirObjectX[i] && 
		areaY >= AirObjectY[i] && areaY < topogAirObjectHeight[i].size() + AirObjectY[i] && 
		z + height * 2.0 + moveZ <= (double)(AirObjectZ[i] * 2)){
			if (AirObjectZ[i] < Ceiling) Ceiling = AirObjectZ[i];
		}
	}
	return Ceiling;
}

//エリアチェンジのチェック
void Stage::AreaChangeCheck(
		Status *status,
		Inputconvert *inpc
	)
{
	status->areachangeOn = false;
	status->areaA = AreachangeX[1];
	//エリアチェンジ位置で隠れる
	if (status->areachangeHide){
		status->areachangeHide = false;
		if (status->takeStatus) status->takeStatus->areachangeHide = false;
		for (int i = 0;i < AreachangeX.size();i++){
			if (AreachangeWall[i] == 0){
				if (status->areaXLA >= AreachangeX[i] && status->areaXRA <= AreachangeWidth[i]
				 && status->areaYA >= AreachangeY[i] && status->areaYA <= AreachangeDepth[i]
				 && status->z >= AreachangeZ[i] * 2.0 && status->z <= AreachangeHeight[i] * 2.0){
					status->areachangeOn = true;
					status->areachangeCountry = AreachangeCountry[i];
					status->areachangeArea = AreachangeArea[i];
					status->areachangePoint = AreachangePoint[i];
					status->areachangeHide = true;
					if (status->takeStatus) status->takeStatus->areachangeHide = true;
				}
			}else if (AreachangeWall[i] == 1){
				if (((status->x + status->widthdefault * 2.0 >= (AreachangeX[i] - outsideLeft) * 16.0 - 0.1 && status->x <= (AreachangeX[i] - outsideLeft) * 16.0 - 0.1)
				 || (status->x + status->widthdefault * 2.0 >= (AreachangeWidth[i] + 1 - outsideLeft) * 16.0 + 0.1 && status->x <= (AreachangeWidth[i] + 1 - outsideLeft) * 16.0 + 0.1))
				 && status->areaYA >= AreachangeY[i] && status->areaYA <= AreachangeDepth[i]
				 && status->z >= AreachangeZ[i] * 2.0 && status->z <= AreachangeHeight[i] * 2.0){
					status->areachangeOn = true;
					status->areachangeCountry = AreachangeCountry[i];
					status->areachangeArea = AreachangeArea[i];
					status->areachangePoint = AreachangePoint[i];
					status->areachangeHide = true;
					if (status->takeStatus) status->takeStatus->areachangeHide = true;
				}else if (status->areaXCA >= AreachangeX[i] && status->areaXCA <= AreachangeWidth[i]
				 && ((status->y >= 410.0 - (topographyDepth - AreachangeY[i] + 1) * 4.0 - 0.1 && status->y <= 410.0 - (topographyDepth - AreachangeY[i] + 1) * 4.0)
				 || (status->y <= 410.0 - (topographyDepth - AreachangeDepth[i]) * 4.0 + 0.1 && status->y >= 410.0 - (topographyDepth - AreachangeDepth[i]) * 4.0))
				 && status->z >= AreachangeZ[i] * 2.0 && status->z <= AreachangeHeight[i] * 2.0){
					status->areachangeOn = true;
					status->areachangeCountry = AreachangeCountry[i];
					status->areachangeArea = AreachangeArea[i];
					status->areachangePoint = AreachangePoint[i];
					status->areachangeHide = true;
					if (status->takeStatus) status->takeStatus->areachangeHide = true;
				}
			}
		}
		for (int i = 0;i < ShopX.size();i++){
			if (ShopWall[i] == 0){
				if (status->areaXLA >= ShopX[i] && status->areaXRA <= ShopWidth[i]
				 && status->areaYA >= ShopY[i] && status->areaYA <= ShopDepth[i]
				 && status->z >= ShopZ[i] * 2.0 && status->z <= ShopHeight[i] * 2.0){
					status->areachangeOn = true;
					status->shopType = ShopType[i];
					status->shopList = ShopList[i];
					status->areachangePoint = i;
					status->areachangeHide = true;
					if (status->takeStatus) status->takeStatus->areachangeHide = true;
				}
			}else if (ShopWall[i] == 2){
				if (((status->x + status->widthdefault * 2.0 >= (ShopX[i] - outsideLeft) * 16.0 - 0.1 && status->x <= (ShopX[i] - outsideLeft) * 16.0 - 0.1)
				 || (status->x + status->widthdefault * 2.0 >= (ShopWidth[i] + 1 - outsideLeft) * 16.0 + 0.1 && status->x <= (ShopWidth[i] + 1 - outsideLeft) * 16.0 + 0.1))
				 && status->areaYA >= ShopY[i] && status->areaYA <= ShopDepth[i]
				 && status->z >= ShopZ[i] * 2.0 && status->z <= ShopHeight[i] * 2.0){
					status->areachangeOn = true;
					status->shopType = ShopType[i];
					status->shopList = ShopList[i];
					status->areachangePoint = i;
					status->areachangeHide = true;
					if (status->takeStatus) status->takeStatus->areachangeHide = true;
				}
			}else if (ShopWall[i] == 1){
				if (status->areaXCA >= ShopX[i] && status->areaXCA <= ShopWidth[i]
				 && ((status->y >= 410.0 - (topographyDepth - ShopY[i] + 1) * 4.0 - 0.1 && status->y <= 410.0 - (topographyDepth - ShopY[i] + 1) * 4.0)
				 || (status->y <= 410.0 - (topographyDepth - ShopDepth[i]) * 4.0 + 0.1 && status->y >= 410.0 - (topographyDepth - ShopDepth[i]) * 4.0))
				 && status->z >= ShopZ[i] * 2.0 && status->z <= ShopHeight[i] * 2.0){
					status->areachangeOn = true;
					status->shopType = ShopType[i];
					status->shopList = ShopList[i];
					status->areachangePoint = i;
					status->areachangeHide = true;
					if (status->takeStatus) status->takeStatus->areachangeHide = true;
				}
			}else if (ShopWall[i] == 0){
				if (status->areaXLA >= ShopX[i] && status->areaXRA <= ShopWidth[i]
				 && status->areaYA >= ShopY[i] && status->areaYA <= ShopDepth[i]
				 && status->z >= ShopZ[i] * 2.0 && status->z <= ShopHeight[i] * 2.0){
					status->areachangeOn = true;
					status->shopType = ShopType[i];
					status->shopList = ShopList[i];
					status->areachangePoint = i;
					status->areachangeHide = true;
					if (status->takeStatus) status->takeStatus->areachangeHide = true;
				}
			}
		}
	}else{
		for (int i = 0;i < AreachangeX.size();i++){
			//空間で自動チェンジ
			if (AreachangeWall[i] == 0){
				if (status->areaXLA >= AreachangeX[i] && status->areaXRA <= AreachangeWidth[i]
				 && status->areaYA >= AreachangeY[i] && status->areaYA <= AreachangeDepth[i]
				 && status->z >= AreachangeZ[i] * 2.0 && status->z <= AreachangeHeight[i] * 2.0){
					status->areachangeOn = true;
					status->areachangeCountry = AreachangeCountry[i];
					status->areachangeArea = AreachangeArea[i];
					status->areachangePoint = AreachangePoint[i];
					status->areachangeHide = true;
					if (status->takeStatus) status->takeStatus->areachangeHide = true;
				}
			//壁で入力したらチェンジ
			}else if (AreachangeWall[i] == 1){
				if (((status->x + status->widthdefault * 2.0 >= (AreachangeX[i] - outsideLeft) * 16.0 - 0.1 && status->x <= (AreachangeX[i] - outsideLeft) * 16.0 - 0.1 && inpc->x > 0)
				 || (status->x + status->widthdefault * 2.0 >= (AreachangeWidth[i] + 1 - outsideLeft) * 16.0 + 0.1 && status->x <= (AreachangeWidth[i] + 1 - outsideLeft) * 16.0 + 0.1 && inpc->x < 0))
				 && status->areaYA >= AreachangeY[i] && status->areaYA <= AreachangeDepth[i]
				 && status->z >= AreachangeZ[i] * 2.0 && status->z <= AreachangeHeight[i] * 2.0){
					status->areachangeOn = true;
					status->areachangeCountry = AreachangeCountry[i];
					status->areachangeArea = AreachangeArea[i];
					status->areachangePoint = AreachangePoint[i];
					status->areachangeHide = true;
					if (status->takeStatus) status->takeStatus->areachangeHide = true;
				}else if (status->areaXLA >= AreachangeX[i] && status->areaXRA <= AreachangeWidth[i]
				 && ((status->y >= 410.0 - (topographyDepth - AreachangeY[i] + 1) * 4.0 - 0.1 && status->y <= 410.0 - (topographyDepth - AreachangeY[i] + 1) * 4.0 && inpc->y > 0)
				 || (status->y <= 410.0 - (topographyDepth - AreachangeDepth[i]) * 4.0 + 0.1 && status->y >= 410.0 - (topographyDepth - AreachangeDepth[i]) * 4.0 && inpc->y < 0))
				 && status->z >= AreachangeZ[i] * 2.0 && status->z <= AreachangeHeight[i] * 2.0){
					status->areachangeOn = true;
					status->areachangeCountry = AreachangeCountry[i];
					status->areachangeArea = AreachangeArea[i];
					status->areachangePoint = AreachangePoint[i];
					status->areachangeHide = true;
					if (status->takeStatus) status->takeStatus->areachangeHide = true;
				}
			}
		}
		//ショップ入店
		for (int i = 0;i < ShopX.size();i++){
			//空間で自動チェンジ
			if (ShopWall[i] == 0){
				if (status->areaXLA >= ShopX[i] && status->areaXRA <= ShopWidth[i]
				 && status->areaYA >= ShopY[i] && status->areaYA <= ShopDepth[i]
				 && status->z >= ShopZ[i] * 2.0 && status->z <= ShopHeight[i] * 2.0){
					status->areachangeOn = true;
					status->shopType = ShopType[i];
					status->shopList = ShopList[i];
					status->areachangePoint = i;
					status->areachangeHide = true;
					if (status->takeStatus) status->takeStatus->areachangeHide = true;
				}
			//横壁で入力したらチェンジ
			}else if (ShopWall[i] == 1){
				if (status->areaXCA >= ShopX[i] && status->areaXCA <= ShopWidth[i]
				 && ((status->y >= 410.0 - (topographyDepth - ShopY[i] + 1) * 4.0 - 0.1 && status->y <= 410.0 - (topographyDepth - ShopY[i] + 1) * 4.0 && inpc->y > 0)
				 || (status->y <= 410.0 - (topographyDepth - ShopDepth[i]) * 4.0 + 0.1 && status->y >= 410.0 - (topographyDepth - ShopDepth[i]) * 4.0 && inpc->y < 0))
				 && status->z >= ShopZ[i] * 2.0 && status->z <= ShopHeight[i] * 2.0){
					status->areachangeOn = true;
					status->shopType = ShopType[i];
					status->shopList = ShopList[i];
					status->areachangePoint = i;
					status->areachangeHide = true;
					if (status->takeStatus) status->takeStatus->areachangeHide = true;
				}
			//縦壁で入力したらチェンジ
			}else if (ShopWall[i] == 2){
				if (((status->x + status->widthdefault * 2.0 >= (ShopX[i] - outsideLeft) * 16.0 - 0.1 && status->x <= (ShopX[i] - outsideLeft) * 16.0 - 0.1 && inpc->x > 0)
				 || (status->x + status->widthdefault * 2.0 >= (ShopWidth[i] + 1 - outsideLeft) * 16.0 + 0.1 && status->x <= (ShopWidth[i] + 1 - outsideLeft) * 16.0 + 0.1 && inpc->x < 0))
				 && status->areaYA >= ShopY[i] && status->areaYA <= ShopDepth[i]
				 && status->z >= ShopZ[i] * 2.0 && status->z <= ShopHeight[i] * 2.0){
					status->areachangeOn = true;
					status->shopType = ShopType[i];
					status->shopList = ShopList[i];
					status->areachangePoint = i;
					status->areachangeHide = true;
					if (status->takeStatus) status->takeStatus->areachangeHide = true;
				}
			}
		}
	}
}

//立ち位置の再配置
void Stage::StandPointReset(
		Status *status,
		int StandPoint
	)
{
	status->areaXOA = StandPointX[StandPoint][status->party - 1];
	status->areaYA = StandPointY[StandPoint][status->party - 1];
	if (StandPointX[StandPoint][status->party - 1] - outsideLeft < 0) status->x = (StandPointX[StandPoint][status->party - 1] - outsideLeft) * 16.0 + 0.001;
	else status->x = (StandPointX[StandPoint][status->party - 1] - outsideLeft) * 16.0;
	status->y = 410.0 - (topographyDepth - StandPointY[StandPoint][status->party - 1]) * 4.0;
	status->z = StandPointZ[StandPoint][status->party - 1] * 2.0;
	status->topographyZ = status->z;
	status->screenX = 304.0;
}

//武器位置の再配置
void Stage::WeaponPointReset(
		Status *status,
		int WeaponPoint
	)
{
	status->areaXOA = WeaponPointX[WeaponPoint];
	status->areaYA = WeaponPointY[WeaponPoint];
	if (WeaponPointX[WeaponPoint] - outsideLeft < 0) status->x = (WeaponPointX[WeaponPoint] - outsideLeft) * 16.0 + 0.001;
	else status->x = (WeaponPointX[WeaponPoint] - outsideLeft) * 16.0;
	status->y = 410.0 - (topographyDepth - WeaponPointY[WeaponPoint]) * 4.0;
	status->z = WeaponPointZ[WeaponPoint] * 2.0;
	status->topographyZ = status->z;
	status->topographyWidth = topographyWidth;
	status->topographyDepth = topographyDepth;
}

//雑魚位置の再配置
void Stage::FollowerPointReset(
		Status *status,
		int FollowerArea
	)
{
	int rnd;
	rnd = (int)(rand() * (FollowerAreaWidth[FollowerArea] - FollowerAreaX[FollowerArea] - 2) / (1.0 + RAND_MAX));
	status->areaXOA = FollowerAreaX[FollowerArea] + rnd;
	if (FollowerAreaX[FollowerArea] + rnd - outsideLeft >= 0) status->x = (FollowerAreaX[FollowerArea] + rnd - outsideLeft) * 16.0;
	else status->x = (FollowerAreaX[FollowerArea] + rnd - outsideLeft) * 16.0 + 0.001;
	status->areaXLB = FollowerAreaX[FollowerArea] + rnd;
	status->areaXCB = FollowerAreaX[FollowerArea] + rnd;
	status->areaXRB = FollowerAreaX[FollowerArea] + rnd;
	status->areaXOB = FollowerAreaX[FollowerArea] + rnd;
	status->areaXLA = FollowerAreaX[FollowerArea] + rnd;
	status->areaXCA = FollowerAreaX[FollowerArea] + rnd;
	status->areaXRA = FollowerAreaX[FollowerArea] + rnd;
	rnd = (int)(rand() * (FollowerAreaDepth[FollowerArea] - FollowerAreaY[FollowerArea] + 1) / (1.0 + RAND_MAX));
	status->areaYA = FollowerAreaY[FollowerArea] + rnd;
	status->y = 410.0 - (topographyDepth - FollowerAreaY[FollowerArea] - rnd) * 4.0;
	status->z = FollowerAreaZ[FollowerArea] * 2.0;
	status->topographyZ = status->z;
	status->areaYB = FollowerAreaY[FollowerArea] + rnd;
}

//果し合い立ち位置の再配置
void Stage::DuelStandPointReset(
		Status *status
	)
{
	status->areaXOA = DuelStandPointX[status->barPos];
	status->areaYA = DuelStandPointY[status->barPos];
	status->x = (DuelStandPointX[status->barPos] - outsideLeft) * 16.0;
	status->y = 410.0 - (topographyDepth - DuelStandPointY[status->barPos]) * 4.0;
	status->z = DuelStandPointZ[status->barPos] * 2.0;
	status->topographyZ = status->z;
}

//削除判定のチェック
void Stage::DeleteAreaCheck(
		Status *status
	)
{
	status->shadowOn = true;
	for (int i = 0;i < DeleteAreaX.size();i++){
		if (status->areaXLA >= DeleteAreaX[i] && status->areaXRA <= DeleteAreaWidth[i] && 
		status->areaYA >= DeleteAreaY[i] && status->areaYA <= DeleteAreaDepth[i]){
			status->shadowOn = false;
			if (status->z >= DeleteAreaZ[i] * 2.0 && status->z <= DeleteAreaHeight[i] * 2.0){
				if (status->weaponType > 1 || 
				(status->weaponType == 1 && status->party <= 0 && !duelOn && !status->deleteCall)){
					status->deleteCall = true;
					if (status->takeStatus && status->takeStatus->weaponType >= 2) status->takeStatus->deleteCall = true;
					sound[34]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
				}else if (status->weaponType == 1 && status->party > 0 && !duelOn){
					status->freezeOn = true;
					if (status->takeStatus && status->takeStatus->weaponType >= 2) status->takeStatus->freezeOn = true;
				}else if (status->weaponType == 1 && duelOn){
					if (fallLose || battleOn){
						status->loseOn = true;
						if (status->party <= 0){
							status->deleteCall = true;
							sound[34]->play(status->screenX + status->width, status->y, status->z, status->moveX, status->moveY, status->moveZ, false);
						}
						if (status->takeStatus && status->takeStatus->weaponType >= 2) status->takeStatus->deleteCall = true;
					}else{
						status->comebackOn = true;
					}
				}
			}
		}
	}
}

//ボス出現位置の再配置
void Stage::BossPointReset(
		Status *status,
		int BossPoint
	)
{
	status->areaXOA = BossPointX[BossPoint][-(status->party + 1)];
	status->areaYA = BossPointY[BossPoint][-(status->party + 1)];
	if (BossPointX[BossPoint][-(status->party + 1)] - outsideLeft < 0) status->x = (BossPointX[BossPoint][-(status->party + 1)] - outsideLeft) * 16.0 - 0.0001;
	else status->x = (BossPointX[BossPoint][-(status->party + 1)] - outsideLeft) * 16.0;
	status->y = 410.0 - (topographyDepth - BossPointY[BossPoint][-(status->party + 1)]) * 4.0;
	status->z = BossPointZ[BossPoint][-(status->party + 1)] * 2.0;
	status->topographyZ = status->z;
	status->areaXLB = BossPointX[BossPoint][-(status->party + 1)];
	status->areaXCB = BossPointX[BossPoint][-(status->party + 1)];
	status->areaXRB = BossPointX[BossPoint][-(status->party + 1)];
	status->areaYB = BossPointY[BossPoint][-(status->party + 1)];
	status->areaXOB = BossPointX[BossPoint][-(status->party + 1)];
	status->areaXLA = BossPointX[BossPoint][-(status->party + 1)];
	status->areaXCA = BossPointX[BossPoint][-(status->party + 1)];
	status->areaXRA = BossPointX[BossPoint][-(status->party + 1)];
}

//ショップ立ち位置の再配置
void Stage::ShopPointReset(
		Status *status,
		int StandPoint
	)
{
	status->areaXOA = ShopPointX[StandPoint][status->party - 1];
	status->areaYA = ShopPointY[StandPoint][status->party - 1];
	if (ShopPointX[StandPoint][status->party - 1] - outsideLeft < 0) status->x = (ShopPointX[StandPoint][status->party - 1] - outsideLeft) * 16.0 - 0.0001;
	else status->x = (ShopPointX[StandPoint][status->party - 1] - outsideLeft) * 16.0;
	status->y = 410.0 - (topographyDepth - ShopPointY[StandPoint][status->party - 1]) * 4.0;
	status->z = ShopPointZ[StandPoint][status->party - 1] * 2.0;
	status->topographyZ = status->z;
	status->areaXLB = ShopPointX[StandPoint][status->party - 1];
	status->areaXCB = ShopPointX[StandPoint][status->party - 1];
	status->areaXRB = ShopPointX[StandPoint][status->party - 1];
	status->areaYB = ShopPointY[StandPoint][status->party - 1];
	status->areaXOB = ShopPointX[StandPoint][status->party - 1];
	status->areaXLA = ShopPointX[StandPoint][status->party - 1];
	status->areaXCA = ShopPointX[StandPoint][status->party - 1];
	status->areaXRA = ShopPointX[StandPoint][status->party - 1];
//	status->areaA = chara[i]->status->areaA;
}


//ワープポイント処理
void Stage::WarpCheck(
		Status *status,
		Inputconvert *inpc
	)
{
	warpOn = false;
	int warpPoint;
	for (int i = 0;i < WarpX.size();i++){
		//空間で自動チェンジ
		if (WarpWall[i] == 0){
			if (status->areaXLA >= WarpX[i] && status->areaXRA <= WarpWidth[i]
			 && status->areaYA >= WarpY[i] && status->areaYA <= WarpDepth[i]
			 && status->z >= WarpZ[i] * 2.0 && status->z <= WarpHeight[i] * 2.0){
				warpOn = true;
				warpPoint = i;
			}
		//縦壁で入力したらチェンジ
		}else if (WarpWall[i] == 2){
			if (((status->x + status->widthdefault * 2.0 >= (WarpX[i] - outsideLeft) * 16.0 - 0.1 && status->x <= (WarpX[i] - outsideLeft) * 16.0 - 0.1 && inpc->x > 0)
			 || (status->x + status->widthdefault * 2.0 >= (WarpWidth[i] + 1 - outsideLeft) * 16.0 + 0.1 && status->x <= (WarpWidth[i] + 1 - outsideLeft) * 16.0 + 0.1 && inpc->x < 0))
			 && status->areaYA >= WarpY[i] && status->areaYA <= WarpDepth[i]
			 && status->z >= WarpZ[i] * 2.0 && status->z <= WarpHeight[i] * 2.0){
				warpOn = true;
				warpPoint = i;
			}
		//横壁で入力したらチェンジ
		}else if (WarpWall[i] == 1){
			if (status->areaXCA >= WarpX[i] && status->areaXCA <= WarpWidth[i]
			 && ((status->y >= 410.0 - (topographyDepth - WarpY[i] + 1) * 4.0 - 0.1 && status->y <= 410.0 - (topographyDepth - WarpY[i] + 1) * 4.0 && inpc->y > 0)
			 || (status->y <= 410.0 - (topographyDepth - WarpDepth[i]) * 4.0 + 0.1 && status->y >= 410.0 - (topographyDepth - WarpDepth[i]) * 4.0 && inpc->y < 0))
			 && status->z >= WarpZ[i] * 2.0 && status->z <= WarpHeight[i] * 2.0){
				warpOn = true;
				warpPoint = i;
			}
		}
	}
	if (warpOn){
		if (status->weaponType == 1){
			status->areaXOA = WarpSX[warpPoint];
			status->areaYA = WarpSY[warpPoint];
			if (WarpSX[warpPoint] - outsideLeft < 0) status->x = (WarpSX[warpPoint] - outsideLeft) * 16.0 + 0.0001;
			else status->x = (WarpSX[warpPoint] - outsideLeft) * 16.0;
			status->screenX = 304.0;
			status->y = 410.0 - (topographyDepth - WarpSY[warpPoint]) * 4.0;
			status->z = WarpSZ[warpPoint] * 2.0;
			status->topographyZ = status->z;
			status->areaXLB = WarpSX[warpPoint];
			status->areaXCB = WarpSX[warpPoint];
			status->areaXRB = WarpSX[warpPoint];
			status->areaYB = WarpSY[warpPoint];
			status->areaXOB = WarpSX[warpPoint];
			status->areaXLA = WarpSX[warpPoint];
			status->areaXCA = WarpSX[warpPoint];
			status->areaXRA = WarpSX[warpPoint];
		}else{
			status->deleteFloorOn = true;
		}
	}
}


//プレイヤーの画面外吹っ飛び抑止
void Stage::AreaOutStop(
		Status *status,
		Inputconvert *inpc
	)
{
	if (status->attackType != 0 || status->hitType != 0 || status->movestate == 5 || status->movestate == 6){
		int areaXL, areaXC, areaXR;
		int areaY;
		if (status->x + status->moveX >= 0) areaXL = (int)((status->x + status->moveX) / 16) + outsideLeft;
		else areaXL = (int)((status->x + status->moveX) / 16) + outsideLeft - 1;
		if (status->x + status->moveX + status->widthdefault >= 0) areaXC = (int)((status->x + status->moveX + status->widthdefault) / 16) + outsideLeft;
		else areaXC = (int)((status->x + status->moveX + status->widthdefault) / 16) + outsideLeft - 1;
		if (status->x + status->moveX + status->widthdefault * 2 >= 0) areaXR = (int)((status->x + status->moveX + status->widthdefault * 2) / 16) + outsideLeft;
		else areaXR = (int)((status->x + status->moveX + status->widthdefault * 2) / 16) + outsideLeft - 1;
		if (topographyDepth * 4.0 - 0.0 >= 406.0 - status->y - status->moveY) areaY = topographyDepth - (int)((406.0 - status->y - status->moveY) / 4.0) - 1;
		else areaY = -1;
		if (inpc->x <= 0){		//右方向停止
			if (areaXR >= topographyWidth - outsideLeft){
				status->moveX = 0.0;
			}
		}
		if (inpc->x >= 0){		//左方向停止
			if (areaXL < outsideLeft){
				status->moveX = 0.0;
			}
		}
	}
}

//段差値
int Stage::LevelNow(
		int areaXB,
		int areaYB,
		int areaXA,
		int areaYA,
		double x,
		double y,
		double z,
		double topographyZ,
		int height
	)
{
	double topographyZEB;
	double topographyZEA;
	int topographySEB;
	int topographySEA;
	int areaXL;
	int areaXR;
	int areaYI;
	int areaYF;
	if (areaXB != areaXA){
		if (areaXB < areaXA){
			areaXL = areaXB;
			areaXR = areaXA;
		}else if (areaXB > areaXA){
			areaXL = areaXA;
			areaXR = areaXB;
		}
		topographySEB = TopographySlopeNow(areaXL, areaYB, z, height);
		topographySEA = TopographySlopeNow(areaXR, areaYB, z, height);
		if (topographySEB == 0){
			topographyZEB = (double)(TopographyHeightNow(areaXL, areaYB, z, height) * 2);
		}else if (topographySEB == 1){
			topographyZEB = (double)(TopographyHeightNow(areaXL, areaYB, z, height) * 2) + 2.0;
		}else if (topographySEB == 2){
			topographyZEB = (double)(TopographyHeightNow(areaXL, areaYB, z, height) * 2) + 4.0;
		}else if (topographySEB == 3){
			topographyZEB = (double)(TopographyHeightNow(areaXL, areaYB, z, height) * 2) + 8.0;
		}else if (topographySEB == 4){
			topographyZEB = (double)(TopographyHeightNow(areaXL, areaYB, z, height) * 2) + 16.0;
		}else if (topographySEB == 5){
			topographyZEB = (double)(TopographyHeightNow(areaXL, areaYB, z, height) * 2) + 32.0;
		}else if (topographySEB >= 6 && topographySEB <= 10){
			topographyZEB = (double)(TopographyHeightNow(areaXL, areaYB, z, height) * 2);
		}else if (topographySEB == 11){
			topographyZEB = (double)(TopographyHeightNow(areaXL, areaYB, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaYB - 1) * 4.0) / 2.0;
		}else if (topographySEB == 12){
			topographyZEB = (double)(TopographyHeightNow(areaXL, areaYB, z, height) * 2) + 406.0 - y - (double)(topographyDepth - areaYB - 1) * 4.0;
		}else if (topographySEB == 13){
			topographyZEB = (double)(TopographyHeightNow(areaXL, areaYB, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaYB - 1) * 4.0) * 2.0;
		}else if (topographySEB == 14){
			topographyZEB = (double)(TopographyHeightNow(areaXL, areaYB, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaYB - 1) * 4.0) * 4.0;
		}else if (topographySEB == 15){
			topographyZEB = (double)(TopographyHeightNow(areaXL, areaYB, z, height) * 2) + 2.0 - (406.0 - y - (double)(topographyDepth - areaYB - 1) * 4.0) / 2.0;
		}else if (topographySEB == 16){
			topographyZEB = (double)(TopographyHeightNow(areaXL, areaYB, z, height) * 2) + 4.0 - (406.0 - y - (double)(topographyDepth - areaYB - 1) * 4.0);
		}else if (topographySEB == 17){
			topographyZEB = (double)(TopographyHeightNow(areaXL, areaYB, z, height) * 2) + 8.0 - (406.0 - y - (double)(topographyDepth - areaYB - 1) * 4.0) * 2.0;
		}else if (topographySEB == 18){
			topographyZEB = (double)(TopographyHeightNow(areaXL, areaYB, z, height) * 2) + 16.0 - (406.0 - y - (double)(topographyDepth - areaYB - 1) * 4.0) * 4.0;
		}
		if (topographySEA == 0){
			topographyZEA = (double)(TopographyHeightNow(areaXR, areaYB, z, height) * 2);
		}else if (topographySEA >= 1 && topographySEA <= 5){
			topographyZEA = (double)(TopographyHeightNow(areaXR, areaYB, z, height) * 2);
		}else if (topographySEA == 6){
			topographyZEA = (double)(TopographyHeightNow(areaXR, areaYB, z, height) * 2) + 2.0;
		}else if (topographySEA == 7){
			topographyZEA = (double)(TopographyHeightNow(areaXR, areaYB, z, height) * 2) + 4.0;
		}else if (topographySEA == 8){
			topographyZEA = (double)(TopographyHeightNow(areaXR, areaYB, z, height) * 2) + 8.0;
		}else if (topographySEA == 9){
			topographyZEA = (double)(TopographyHeightNow(areaXR, areaYB, z, height) * 2) + 16.0;
		}else if (topographySEA == 10){
			topographyZEA = (double)(TopographyHeightNow(areaXR, areaYB, z, height) * 2) + 32.0;
		}else if (topographySEA == 11){
			topographyZEA = (double)(TopographyHeightNow(areaXR, areaYB, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaYB - 1) * 4.0) / 2.0;
		}else if (topographySEA == 12){
			topographyZEA = (double)(TopographyHeightNow(areaXR, areaYB, z, height) * 2) + 406.0 - y - (double)(topographyDepth - areaYB - 1) * 4.0;
		}else if (topographySEA == 13){
			topographyZEA = (double)(TopographyHeightNow(areaXR, areaYB, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaYB - 1) * 4.0) * 2.0;
		}else if (topographySEA == 14){
			topographyZEA = (double)(TopographyHeightNow(areaXR, areaYB, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaYB - 1) * 4.0) * 4.0;
		}else if (topographySEA == 15){
			topographyZEA = (double)(TopographyHeightNow(areaXR, areaYB, z, height) * 2) + 2.0 - (406.0 - y - (double)(topographyDepth - areaYB - 1) * 4.0) / 2.0;
		}else if (topographySEA == 16){
			topographyZEA = (double)(TopographyHeightNow(areaXR, areaYB, z, height) * 2) + 4.0 - (406.0 - y - (double)(topographyDepth - areaYB - 1) * 4.0);
		}else if (topographySEA == 17){
			topographyZEA = (double)(TopographyHeightNow(areaXR, areaYB, z, height) * 2) + 8.0 - (406.0 - y - (double)(topographyDepth - areaYB - 1) * 4.0) * 2.0;
		}else if (topographySEA == 18){
			topographyZEA = (double)(TopographyHeightNow(areaXR, areaYB, z, height) * 2) + 16.0 - (406.0 - y - (double)(topographyDepth - areaYB - 1) * 4.0) * 4.0;
		}
	}
	if (areaYB != areaYA){
		if (areaYB < areaYA){
			areaYI = areaYB;
			areaYF = areaYA;
		}else if (areaYB > areaYA){
			areaYI = areaYA;
			areaYF = areaYB;
		}
		int topographySEB = TopographySlopeNow(areaXB, areaYI, z, height);	
		int topographySEA = TopographySlopeNow(areaXB, areaYF, z, height);
		if (topographySEB == 0){
			topographyZEB = topographyZ;
		}else if (topographySEB >= 1 && topographySEB <= 10){
			topographyZEB = topographyZ;
		}else if (topographySEB >= 11 && topographySEB <= 14){
			topographyZEB = (double)(TopographyHeightNow(areaXB, areaYI, z, height) * 2);
		}else if (topographySEB == 15){
			topographyZEB = (double)(TopographyHeightNow(areaXB, areaYI, z, height) * 2) + 2.0;
		}else if (topographySEB == 16){
			topographyZEB = (double)(TopographyHeightNow(areaXB, areaYI, z, height) * 2) + 4.0;
		}else if (topographySEB == 17){
			topographyZEB = (double)(TopographyHeightNow(areaXB, areaYI, z, height) * 2) + 8.0;
		}else if (topographySEB == 18){
			topographyZEB = (double)(TopographyHeightNow(areaXB, areaYI, z, height) * 2) + 16.0;
		}
		if (topographySEA == 0){
			topographyZEA = topographyZ;
		}else if (topographySEA >= 1 && topographySEA <= 10){
			topographyZEA = topographyZ;
		}else if (topographySEA == 11){
			topographyZEA = (double)(TopographyHeightNow(areaXB, areaYF, z, height) * 2) + 2.0;
		}else if (topographySEA == 12){
			topographyZEA = (double)(TopographyHeightNow(areaXB, areaYF, z, height) * 2) + 4.0;
		}else if (topographySEA == 13){
			topographyZEA = (double)(TopographyHeightNow(areaXB, areaYF, z, height) * 2) + 8.0;
		}else if (topographySEA == 14){
			topographyZEA = (double)(TopographyHeightNow(areaXB, areaYF, z, height) * 2) + 16.0;
		}else if (topographySEA >= 15 && topographySEA <= 18){
			topographyZEA = (double)(TopographyHeightNow(areaXB, areaYF, z, height) * 2);
		}
	}
	return topographyZEA - topographyZEB;
}

void Stage::RightLevel(		//右段差
		int areaX,
		int areaY,
		double y,
		double z,
		double height,
		double nextZ,
		double &topographyZEL,
		double &topographyZER,
		double &topographyZELW,
		double &topographyZERW
	)
{
	int topographySEB, topographySEA, topographySEBW, topographySEAW;
	//移動前平面
	topographySEB = TopographySlopeNow(areaX, areaY, z, height);	
	//ｘ座標のみ移動した平面
	topographySEA = TopographySlopeNow(areaX + 1, areaY, nextZ, height);
	//移動前水面
	topographySEBW = TopographyFloorNow(areaX, areaY, z, height);	
	//ｘ座標のみ移動した水面
	topographySEAW = TopographyFloorNow(areaX + 1, areaY, nextZ, height);
	
	if (topographySEB == 0){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2);
	}else if (topographySEB == 1){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 2.0;
	}else if (topographySEB == 2){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 4.0;
	}else if (topographySEB == 3){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 8.0;
	}else if (topographySEB == 4){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 16.0;
	}else if (topographySEB == 5){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 32.0;
	}else if (topographySEB >= 6 && topographySEB <= 10){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2);
	}else if (topographySEB == 11){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
	}else if (topographySEB == 12){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0;
	}else if (topographySEB == 13){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
	}else if (topographySEB == 14){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
	}else if (topographySEB == 15){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 2.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
	}else if (topographySEB == 16){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 4.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0);
	}else if (topographySEB == 17){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 8.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
	}else if (topographySEB == 18){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 16.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
	}
	if (topographySEBW == 1 || topographySEBW == 5 || topographySEBW == 9 || topographySEBW == 13 || topographySEBW == 17){
		topographyZELW = 16.0;
	}else if (topographySEBW == 2 || topographySEBW == 6 || topographySEBW == 10 || topographySEBW == 14 || topographySEBW == 18){
		topographyZELW = 32.0;
	}else if (topographySEBW == 3 || topographySEBW == 7 || topographySEBW == 11 || topographySEBW == 15 || topographySEBW == 19){
		topographyZELW = 48.0;
	}else if (topographySEBW == 4 || topographySEBW == 8 || topographySEBW == 12 || topographySEBW == 16 || topographySEBW == 20){
		topographyZELW = 64.0;
	}else if (topographySEBW == 22){
		topographyZELW = 16.0;	//溶岩
	}else{
		topographyZELW = 0.0;
	}
	if (topographySEA == 0){
		topographyZER = (double)(TopographyHeightNow(areaX + 1, areaY, nextZ, height) * 2);
	}else if (topographySEA >= 1 && topographySEA <= 5){
		topographyZER = (double)(TopographyHeightNow(areaX + 1, areaY, nextZ, height) * 2);
	}else if (topographySEA == 6){
		topographyZER = (double)(TopographyHeightNow(areaX + 1, areaY, nextZ, height) * 2) + 2.0;
	}else if (topographySEA == 7){
		topographyZER = (double)(TopographyHeightNow(areaX + 1, areaY, nextZ, height) * 2) + 4.0;
	}else if (topographySEA == 8){
		topographyZER = (double)(TopographyHeightNow(areaX + 1, areaY, nextZ, height) * 2) + 8.0;
	}else if (topographySEA == 9){
		topographyZER = (double)(TopographyHeightNow(areaX + 1, areaY, nextZ, height) * 2) + 16.0;
	}else if (topographySEA == 10){
		topographyZER = (double)(TopographyHeightNow(areaX + 1, areaY, nextZ, height) * 2) + 32.0;
	}else if (topographySEA == 11){
		topographyZER = (double)(TopographyHeightNow(areaX + 1, areaY, nextZ, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
	}else if (topographySEA == 12){
		topographyZER = (double)(TopographyHeightNow(areaX + 1, areaY, nextZ, height) * 2) + 406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0;
	}else if (topographySEA == 13){
		topographyZER = (double)(TopographyHeightNow(areaX + 1, areaY, nextZ, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
	}else if (topographySEA == 14){
		topographyZER = (double)(TopographyHeightNow(areaX + 1, areaY, nextZ, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
	}else if (topographySEA == 15){
		topographyZER = (double)(TopographyHeightNow(areaX + 1, areaY, nextZ, height) * 2) + 2.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
	}else if (topographySEA == 16){
		topographyZER = (double)(TopographyHeightNow(areaX + 1, areaY, nextZ, height) * 2) + 4.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0);
	}else if (topographySEA == 17){
		topographyZER = (double)(TopographyHeightNow(areaX + 1, areaY, nextZ, height) * 2) + 8.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
	}else if (topographySEA == 18){
		topographyZER = (double)(TopographyHeightNow(areaX + 1, areaY, nextZ, height) * 2) + 16.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
	}
	if (topographySEAW == 1 || topographySEAW == 5 || topographySEAW == 9 || topographySEAW == 13 || topographySEAW == 17){
		topographyZERW = 16.0;
	}else if (topographySEAW == 2 || topographySEAW == 6 || topographySEAW == 10 || topographySEAW == 14 || topographySEAW == 18){
		topographyZERW = 32.0;
	}else if (topographySEAW == 3 || topographySEAW == 7 || topographySEAW == 11 || topographySEAW == 15 || topographySEAW == 19){
		topographyZERW = 48.0;
	}else if (topographySEAW == 4 || topographySEAW == 8 || topographySEAW == 12 || topographySEAW == 16 || topographySEAW == 20){
		topographyZERW = 64.0;
	}else if (topographySEAW == 22){
		topographyZERW = 16.0;	//溶岩
	}else{
		topographyZERW = 0.0;
	}
}

void Stage::LeftLevel(		//左段差
		int areaX,
		int areaY,
		double y,
		double z,
		double height,
		double nextZ,
		double &topographyZEL,
		double &topographyZER,
		double &topographyZELW,
		double &topographyZERW
	)
{
	int topographySEB, topographySEA, topographySEBW, topographySEAW;
	//ｘ座標のみ移動した平面
	topographySEB = TopographySlopeNow(areaX - 1, areaY, nextZ, height);	
	//移動前平面
	topographySEA = TopographySlopeNow(areaX, areaY, z, height);
	//ｘ座標のみ移動した水面
	topographySEBW = TopographyFloorNow(areaX - 1, areaY, nextZ, height);	
	//移動前水面
	topographySEAW = TopographyFloorNow(areaX, areaY, z, height);
	
	if (topographySEB == 0){
		topographyZEL = (double)(TopographyHeightNow(areaX - 1, areaY, nextZ, height) * 2);
	}else if (topographySEB == 1){
		topographyZEL = (double)(TopographyHeightNow(areaX - 1, areaY, nextZ, height) * 2) + 2.0;
	}else if (topographySEB == 2){
		topographyZEL = (double)(TopographyHeightNow(areaX - 1, areaY, nextZ, height) * 2) + 4.0;
	}else if (topographySEB == 3){
		topographyZEL = (double)(TopographyHeightNow(areaX - 1, areaY, nextZ, height) * 2) + 8.0;
	}else if (topographySEB == 4){
		topographyZEL = (double)(TopographyHeightNow(areaX - 1, areaY, nextZ, height) * 2) + 16.0;
	}else if (topographySEB == 5){
		topographyZEL = (double)(TopographyHeightNow(areaX - 1, areaY, nextZ, height) * 2) + 32.0;
	}else if (topographySEB >= 6 && topographySEB <= 10){
		topographyZEL = (double)(TopographyHeightNow(areaX - 1, areaY, nextZ, height) * 2);
	}else if (topographySEB == 11){
		topographyZEL = (double)(TopographyHeightNow(areaX - 1, areaY, nextZ, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
	}else if (topographySEB == 12){
		topographyZEL = (double)(TopographyHeightNow(areaX - 1, areaY, nextZ, height) * 2) + 406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0;
	}else if (topographySEB == 13){
		topographyZEL = (double)(TopographyHeightNow(areaX - 1, areaY, nextZ, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
	}else if (topographySEB == 14){
		topographyZEL = (double)(TopographyHeightNow(areaX - 1, areaY, nextZ, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
	}else if (topographySEB == 15){
		topographyZEL = (double)(TopographyHeightNow(areaX - 1, areaY, nextZ, height) * 2) + 2.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
	}else if (topographySEB == 16){
		topographyZEL = (double)(TopographyHeightNow(areaX - 1, areaY, nextZ, height) * 2) + 4.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0);
	}else if (topographySEB == 17){
		topographyZEL = (double)(TopographyHeightNow(areaX - 1, areaY, nextZ, height) * 2) + 8.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
	}else if (topographySEB == 18){
		topographyZEL = (double)(TopographyHeightNow(areaX - 1, areaY, nextZ, height) * 2) + 16.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
	}
	if (topographySEBW == 1 || topographySEBW == 5 || topographySEBW == 9 || topographySEBW == 13 || topographySEBW == 17){
		topographyZELW = 16.0;
	}else if (topographySEBW == 2 || topographySEBW == 6 || topographySEBW == 10 || topographySEBW == 14 || topographySEBW == 18){
		topographyZELW = 32.0;
	}else if (topographySEBW == 3 || topographySEBW == 7 || topographySEBW == 11 || topographySEBW == 15 || topographySEBW == 19){
		topographyZELW = 48.0;
	}else if (topographySEBW == 4 || topographySEBW == 8 || topographySEBW == 12 || topographySEBW == 16 || topographySEBW == 20){
		topographyZELW = 64.0;
	}else if (topographySEBW == 22){
		topographyZELW = 16.0;	//溶岩
	}else{
		topographyZELW = 0.0;
	}
	if (topographySEA == 0){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2);
	}else if (topographySEA >= 1 && topographySEA <= 5){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2);
	}else if (topographySEA == 6){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 2.0;
	}else if (topographySEA == 7){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 4.0;
	}else if (topographySEA == 8){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 8.0;
	}else if (topographySEA == 9){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 16.0;
	}else if (topographySEA == 10){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 32.0;
	}else if (topographySEA == 11){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
	}else if (topographySEA == 12){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0;
	}else if (topographySEA == 13){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
	}else if (topographySEA == 14){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
	}else if (topographySEA == 15){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 2.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
	}else if (topographySEA == 16){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 4.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0);
	}else if (topographySEA == 17){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 8.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
	}else if (topographySEA == 18){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 16.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
	}
	if (topographySEAW == 1 || topographySEAW == 5 || topographySEAW == 9 || topographySEAW == 13 || topographySEAW == 17){
		topographyZERW = 16.0;
	}else if (topographySEAW == 2 || topographySEAW == 6 || topographySEAW == 10 || topographySEAW == 14 || topographySEAW == 18){
		topographyZERW = 32.0;
	}else if (topographySEAW == 3 || topographySEAW == 7 || topographySEAW == 11 || topographySEAW == 15 || topographySEAW == 19){
		topographyZERW = 48.0;
	}else if (topographySEAW == 4 || topographySEAW == 8 || topographySEAW == 12 || topographySEAW == 16 || topographySEAW == 20){
		topographyZERW = 64.0;
	}else if (topographySEAW == 22){
		topographyZERW = 16.0;	//溶岩
	}else{
		topographyZERW = 0.0;
	}
}

void Stage::FrontLevel(		//手前段差
		int areaX,
		int areaY,
		double x,
		double z,
		double width,
		double height,
		double nextZ,
		double &topographyZEB,
		double &topographyZEF
	)
{
	int topographySEB, topographySEA;
	//移動前平面
	topographySEB = TopographySlopeNow(areaX, areaY, z, height);	
	//ｙ座標のみ移動した平面
	topographySEA = TopographySlopeNow(areaX, areaY + 1, nextZ, height);
	//平面の高さ
	if (topographySEB == 0){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2);
	}else if (topographySEB == 1){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 8.0;
	}else if (topographySEB == 2){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 4.0;
	}else if (topographySEB == 3){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 2.0;
	}else if (topographySEB == 4){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0);
	}else if (topographySEB == 5){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) * 2.0;
	}else if (topographySEB == 6){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 2.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 8.0;
	}else if (topographySEB == 7){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 4.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 4.0;
	}else if (topographySEB == 8){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 8.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 2.0;
	}else if (topographySEB == 9){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 16.0 - (x + width - (double)(areaX - outsideLeft) * 16.0);
	}else if (topographySEB == 10){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 32.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) * 2.0;
	}else if (topographySEB >= 11 && topographySEB <= 14){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2);
	}else if (topographySEB == 15){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 2.0;
	}else if (topographySEB == 16){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 4.0;
	}else if (topographySEB == 17){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 8.0;
	}else if (topographySEB == 18){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 16.0;
	}
	if (topographySEA == 0){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + 1, nextZ, height) * 2);
	}else if (topographySEA == 1){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + 1, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 8.0;
	}else if (topographySEA == 2){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + 1, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 4.0;
	}else if (topographySEA == 3){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + 1, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 2.0;
	}else if (topographySEA == 4){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + 1, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0);
	}else if (topographySEA == 5){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + 1, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) * 2.0;
	}else if (topographySEA == 6){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + 1, nextZ, height) * 2) + 2.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 8.0;
	}else if (topographySEA == 7){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + 1, nextZ, height) * 2) + 4.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 4.0;
	}else if (topographySEA == 8){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + 1, nextZ, height) * 2) + 8.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 2.0;
	}else if (topographySEA == 9){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + 1, nextZ, height) * 2) + 16.0 - (x + width - (double)(areaX - outsideLeft) * 16.0);
	}else if (topographySEA == 10){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + 1, nextZ, height) * 2) + 32.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) * 2.0;
	}else if (topographySEA == 11){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + 1, nextZ, height) * 2) + 2.0;
	}else if (topographySEA == 12){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + 1, nextZ, height) * 2) + 4.0;
	}else if (topographySEA == 13){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + 1, nextZ, height) * 2) + 8.0;
	}else if (topographySEA == 14){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + 1, nextZ, height) * 2) + 16.0;
	}else if (topographySEA >= 15 && topographySEA <= 18){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + 1, nextZ, height) * 2);
	}
}

void Stage::BackLevel(		//奥段差
		int areaX,
		int areaY,
		double x,
		double z,
		double width,
		double height,
		double nextZ,
		double &topographyZEB,
		double &topographyZEF
	)
{
	int topographySEB, topographySEA;
	//移動前平面
	topographySEB = TopographySlopeNow(areaX, areaY, z, height);	
	//ｙ座標のみ移動した平面
	topographySEA = TopographySlopeNow(areaX, areaY - 1, nextZ, height);
	//平面の高さ
	if (topographySEB == 0){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2);
	}else if (topographySEB == 1){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 8.0;
	}else if (topographySEB == 2){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 4.0;
	}else if (topographySEB == 3){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 2.0;
	}else if (topographySEB == 4){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0);
	}else if (topographySEB == 5){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) * 2.0;
	}else if (topographySEB == 6){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 2.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 8.0;
	}else if (topographySEB == 7){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 4.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 4.0;
	}else if (topographySEB == 8){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 8.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 2.0;
	}else if (topographySEB == 9){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 16.0 - (x + width - (double)(areaX - outsideLeft) * 16.0);
	}else if (topographySEB == 10){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 32.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) * 2.0;
	}else if (topographySEB == 11){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 2.0;
	}else if (topographySEB == 12){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 4.0;
	}else if (topographySEB == 13){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 8.0;
	}else if (topographySEB == 14){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 16.0;
	}else if (topographySEB >= 15 && topographySEB <= 18){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2);
	}
	if (topographySEA == 0){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - 1, nextZ, height) * 2);
	}else if (topographySEA == 1){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - 1, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 8.0;
	}else if (topographySEA == 2){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - 1, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 4.0;
	}else if (topographySEA == 3){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - 1, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 2.0;
	}else if (topographySEA == 4){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - 1, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0);
	}else if (topographySEA == 5){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - 1, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) * 2.0;
	}else if (topographySEA == 6){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - 1, nextZ, height) * 2) + 2.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 8.0;
	}else if (topographySEA == 7){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - 1, nextZ, height) * 2) + 4.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 4.0;
	}else if (topographySEA == 8){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - 1, nextZ, height) * 2) + 8.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 2.0;
	}else if (topographySEA == 9){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - 1, nextZ, height) * 2) + 16.0 - (x + width - (double)(areaX - outsideLeft) * 16.0);
	}else if (topographySEA == 10){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - 1, nextZ, height) * 2) + 32.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) * 2.0;
	}else if (topographySEA >= 11 && topographySEA <= 14){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - 1, nextZ, height) * 2);
	}else if (topographySEA == 15){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - 1, nextZ, height) * 2) + 2.0;
	}else if (topographySEA == 16){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - 1, nextZ, height) * 2) + 4.0;
	}else if (topographySEA == 17){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - 1, nextZ, height) * 2) + 8.0;
	}else if (topographySEA == 18){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - 1, nextZ, height) * 2) + 16.0;
	}
}


void Stage::Right2Level(		//右２段差
		int areaX,
		int areaY,
		double y,
		double z,
		double height,
		double nextZ,
		double &topographyZEL,
		double &topographyZER,
		double &topographyZELW,
		double &topographyZERW,
		int space
	)
{
	int topographySEB, topographySEA, topographySEBW, topographySEAW;
	//移動前平面
	topographySEB = TopographySlopeNow(areaX, areaY, z, height);	
	//ｘ座標のみ移動した平面
	topographySEA = TopographySlopeNow(areaX + space, areaY, nextZ, height);
	//移動前水面
	topographySEBW = TopographyFloorNow(areaX, areaY, z, height);	
	//ｘ座標のみ移動した水面
	topographySEAW = TopographyFloorNow(areaX + space, areaY, nextZ, height);
	
	if (topographySEB == 0){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2);
	}else if (topographySEB == 1){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 2.0;
	}else if (topographySEB == 2){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 4.0;
	}else if (topographySEB == 3){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 8.0;
	}else if (topographySEB == 4){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 16.0;
	}else if (topographySEB == 5){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 32.0;
	}else if (topographySEB >= 6 && topographySEB <= 10){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2);
	}else if (topographySEB == 11){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
	}else if (topographySEB == 12){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0;
	}else if (topographySEB == 13){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
	}else if (topographySEB == 14){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
	}else if (topographySEB == 15){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 2.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
	}else if (topographySEB == 16){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 4.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0);
	}else if (topographySEB == 17){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 8.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
	}else if (topographySEB == 18){
		topographyZEL = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 16.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
	}
	if (topographySEBW == 1 || topographySEBW == 5 || topographySEBW == 9 || topographySEBW == 13 || topographySEBW == 17){
		topographyZELW = 16.0;
	}else if (topographySEBW == 2 || topographySEBW == 6 || topographySEBW == 10 || topographySEBW == 14 || topographySEBW == 18){
		topographyZELW = 32.0;
	}else if (topographySEBW == 3 || topographySEBW == 7 || topographySEBW == 11 || topographySEBW == 15 || topographySEBW == 19){
		topographyZELW = 48.0;
	}else if (topographySEBW == 4 || topographySEBW == 8 || topographySEBW == 12 || topographySEBW == 16 || topographySEBW == 20){
		topographyZELW = 64.0;
	}else if (topographySEBW == 22){
		topographyZELW = 16.0;	//溶岩
	}else{
		topographyZELW = 0.0;
	}
	if (topographySEA == 0){
		topographyZER = (double)(TopographyHeightNow(areaX + space, areaY, nextZ, height) * 2);
	}else if (topographySEA >= 1 && topographySEA <= 5){
		topographyZER = (double)(TopographyHeightNow(areaX + space, areaY, nextZ, height) * 2);
	}else if (topographySEA == 6){
		topographyZER = (double)(TopographyHeightNow(areaX + space, areaY, nextZ, height) * 2) + 2.0;
	}else if (topographySEA == 7){
		topographyZER = (double)(TopographyHeightNow(areaX + space, areaY, nextZ, height) * 2) + 4.0;
	}else if (topographySEA == 8){
		topographyZER = (double)(TopographyHeightNow(areaX + space, areaY, nextZ, height) * 2) + 8.0;
	}else if (topographySEA == 9){
		topographyZER = (double)(TopographyHeightNow(areaX + space, areaY, nextZ, height) * 2) + 16.0;
	}else if (topographySEA == 10){
		topographyZER = (double)(TopographyHeightNow(areaX + space, areaY, nextZ, height) * 2) + 32.0;
	}else if (topographySEA == 11){
		topographyZER = (double)(TopographyHeightNow(areaX + space, areaY, nextZ, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
	}else if (topographySEA == 12){
		topographyZER = (double)(TopographyHeightNow(areaX + space, areaY, nextZ, height) * 2) + 406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0;
	}else if (topographySEA == 13){
		topographyZER = (double)(TopographyHeightNow(areaX + space, areaY, nextZ, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
	}else if (topographySEA == 14){
		topographyZER = (double)(TopographyHeightNow(areaX + space, areaY, nextZ, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
	}else if (topographySEA == 15){
		topographyZER = (double)(TopographyHeightNow(areaX + space, areaY, nextZ, height) * 2) + 2.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
	}else if (topographySEA == 16){
		topographyZER = (double)(TopographyHeightNow(areaX + space, areaY, nextZ, height) * 2) + 4.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0);
	}else if (topographySEA == 17){
		topographyZER = (double)(TopographyHeightNow(areaX + space, areaY, nextZ, height) * 2) + 8.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
	}else if (topographySEA == 18){
		topographyZER = (double)(TopographyHeightNow(areaX + space, areaY, nextZ, height) * 2) + 16.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
	}
	if (topographySEAW == 1 || topographySEAW == 5 || topographySEAW == 9 || topographySEAW == 13 || topographySEAW == 17){
		topographyZERW = 16.0;
	}else if (topographySEAW == 2 || topographySEAW == 6 || topographySEAW == 10 || topographySEAW == 14 || topographySEAW == 18){
		topographyZERW = 32.0;
	}else if (topographySEAW == 3 || topographySEAW == 7 || topographySEAW == 11 || topographySEAW == 15 || topographySEAW == 19){
		topographyZERW = 48.0;
	}else if (topographySEAW == 4 || topographySEAW == 8 || topographySEAW == 12 || topographySEAW == 16 || topographySEAW == 20){
		topographyZERW = 64.0;
	}else if (topographySEAW == 22){
		topographyZERW = 16.0;	//溶岩
	}else{
		topographyZERW = 0.0;
	}
}

void Stage::Left2Level(		//左２段差
		int areaX,
		int areaY,
		double y,
		double z,
		double height,
		double nextZ,
		double &topographyZEL,
		double &topographyZER,
		double &topographyZELW,
		double &topographyZERW,
		int space
	)
{
	int topographySEB, topographySEA, topographySEBW, topographySEAW;
	//ｘ座標のみ移動した平面
	topographySEB = TopographySlopeNow(areaX - space, areaY, nextZ, height);	
	//移動前平面
	topographySEA = TopographySlopeNow(areaX, areaY, z, height);
	//ｘ座標のみ移動した水面
	topographySEBW = TopographyFloorNow(areaX - space, areaY, nextZ, height);	
	//移動前水面
	topographySEAW = TopographyFloorNow(areaX, areaY, z, height);
	
	if (topographySEB == 0){
		topographyZEL = (double)(TopographyHeightNow(areaX - space, areaY, nextZ, height) * 2);
	}else if (topographySEB == 1){
		topographyZEL = (double)(TopographyHeightNow(areaX - space, areaY, nextZ, height) * 2) + 2.0;
	}else if (topographySEB == 2){
		topographyZEL = (double)(TopographyHeightNow(areaX - space, areaY, nextZ, height) * 2) + 4.0;
	}else if (topographySEB == 3){
		topographyZEL = (double)(TopographyHeightNow(areaX - space, areaY, nextZ, height) * 2) + 8.0;
	}else if (topographySEB == 4){
		topographyZEL = (double)(TopographyHeightNow(areaX - space, areaY, nextZ, height) * 2) + 16.0;
	}else if (topographySEB == 5){
		topographyZEL = (double)(TopographyHeightNow(areaX - space, areaY, nextZ, height) * 2) + 32.0;
	}else if (topographySEB >= 6 && topographySEB <= 10){
		topographyZEL = (double)(TopographyHeightNow(areaX - space, areaY, nextZ, height) * 2);
	}else if (topographySEB == 11){
		topographyZEL = (double)(TopographyHeightNow(areaX - space, areaY, nextZ, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
	}else if (topographySEB == 12){
		topographyZEL = (double)(TopographyHeightNow(areaX - space, areaY, nextZ, height) * 2) + 406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0;
	}else if (topographySEB == 13){
		topographyZEL = (double)(TopographyHeightNow(areaX - space, areaY, nextZ, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
	}else if (topographySEB == 14){
		topographyZEL = (double)(TopographyHeightNow(areaX - space, areaY, nextZ, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
	}else if (topographySEB == 15){
		topographyZEL = (double)(TopographyHeightNow(areaX - space, areaY, nextZ, height) * 2) + 2.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
	}else if (topographySEB == 16){
		topographyZEL = (double)(TopographyHeightNow(areaX - space, areaY, nextZ, height) * 2) + 4.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0);
	}else if (topographySEB == 17){
		topographyZEL = (double)(TopographyHeightNow(areaX - space, areaY, nextZ, height) * 2) + 8.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
	}else if (topographySEB == 18){
		topographyZEL = (double)(TopographyHeightNow(areaX - space, areaY, nextZ, height) * 2) + 16.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
	}
	if (topographySEBW == 1 || topographySEBW == 5 || topographySEBW == 9 || topographySEBW == 13 || topographySEBW == 17){
		topographyZELW = 16.0;
	}else if (topographySEBW == 2 || topographySEBW == 6 || topographySEBW == 10 || topographySEBW == 14 || topographySEBW == 18){
		topographyZELW = 32.0;
	}else if (topographySEBW == 3 || topographySEBW == 7 || topographySEBW == 11 || topographySEBW == 15 || topographySEBW == 19){
		topographyZELW = 48.0;
	}else if (topographySEBW == 4 || topographySEBW == 8 || topographySEBW == 12 || topographySEBW == 16 || topographySEBW == 20){
		topographyZELW = 64.0;
	}else if (topographySEBW == 22){
		topographyZELW = 16.0;	//溶岩
	}else{
		topographyZELW = 0.0;
	}
	if (topographySEA == 0){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2);
	}else if (topographySEA >= 1 && topographySEA <= 5){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2);
	}else if (topographySEA == 6){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 2.0;
	}else if (topographySEA == 7){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 4.0;
	}else if (topographySEA == 8){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 8.0;
	}else if (topographySEA == 9){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 16.0;
	}else if (topographySEA == 10){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 32.0;
	}else if (topographySEA == 11){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
	}else if (topographySEA == 12){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0;
	}else if (topographySEA == 13){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
	}else if (topographySEA == 14){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
	}else if (topographySEA == 15){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 2.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) / 2.0;
	}else if (topographySEA == 16){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 4.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0);
	}else if (topographySEA == 17){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 8.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 2.0;
	}else if (topographySEA == 18){
		topographyZER = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 16.0 - (406.0 - y - (double)(topographyDepth - areaY - 1) * 4.0) * 4.0;
	}
	if (topographySEAW == 1 || topographySEAW == 5 || topographySEAW == 9 || topographySEAW == 13 || topographySEAW == 17){
		topographyZERW = 16.0;
	}else if (topographySEAW == 2 || topographySEAW == 6 || topographySEAW == 10 || topographySEAW == 14 || topographySEAW == 18){
		topographyZERW = 32.0;
	}else if (topographySEAW == 3 || topographySEAW == 7 || topographySEAW == 11 || topographySEAW == 15 || topographySEAW == 19){
		topographyZERW = 48.0;
	}else if (topographySEAW == 4 || topographySEAW == 8 || topographySEAW == 12 || topographySEAW == 16 || topographySEAW == 20){
		topographyZERW = 64.0;
	}else if (topographySEAW == 22){
		topographyZERW = 16.0;	//溶岩
	}else{
		topographyZERW = 0.0;
	}
}

void Stage::Front2Level(		//手前２段差
		int areaX,
		int areaY,
		double x,
		double z,
		double width,
		double height,
		double nextZ,
		double &topographyZEB,
		double &topographyZEF,
		int space
	)
{
	int topographySEB, topographySEA;
	//移動前平面
	topographySEB = TopographySlopeNow(areaX, areaY, z, height);	
	//ｙ座標のみ移動した平面
	topographySEA = TopographySlopeNow(areaX, areaY + space, nextZ, height);
	//平面の高さ
	if (topographySEB == 0){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2);
	}else if (topographySEB == 1){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 8.0;
	}else if (topographySEB == 2){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 4.0;
	}else if (topographySEB == 3){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 2.0;
	}else if (topographySEB == 4){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0);
	}else if (topographySEB == 5){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) * 2.0;
	}else if (topographySEB == 6){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 2.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 8.0;
	}else if (topographySEB == 7){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 4.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 4.0;
	}else if (topographySEB == 8){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 8.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 2.0;
	}else if (topographySEB == 9){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 16.0 - (x + width - (double)(areaX - outsideLeft) * 16.0);
	}else if (topographySEB == 10){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 32.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) * 2.0;
	}else if (topographySEB >= 11 && topographySEB <= 14){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2);
	}else if (topographySEB == 15){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 2.0;
	}else if (topographySEB == 16){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 4.0;
	}else if (topographySEB == 17){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 8.0;
	}else if (topographySEB == 18){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 16.0;
	}
	if (topographySEA == 0){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + space, nextZ, height) * 2);
	}else if (topographySEA == 1){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + space, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 8.0;
	}else if (topographySEA == 2){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + space, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 4.0;
	}else if (topographySEA == 3){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + space, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 2.0;
	}else if (topographySEA == 4){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + space, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0);
	}else if (topographySEA == 5){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + space, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) * 2.0;
	}else if (topographySEA == 6){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + space, nextZ, height) * 2) + 2.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 8.0;
	}else if (topographySEA == 7){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + space, nextZ, height) * 2) + 4.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 4.0;
	}else if (topographySEA == 8){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + space, nextZ, height) * 2) + 8.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 2.0;
	}else if (topographySEA == 9){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + space, nextZ, height) * 2) + 16.0 - (x + width - (double)(areaX - outsideLeft) * 16.0);
	}else if (topographySEA == 10){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + space, nextZ, height) * 2) + 32.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) * 2.0;
	}else if (topographySEA == 11){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + space, nextZ, height) * 2) + 2.0;
	}else if (topographySEA == 12){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + space, nextZ, height) * 2) + 4.0;
	}else if (topographySEA == 13){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + space, nextZ, height) * 2) + 8.0;
	}else if (topographySEA == 14){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + space, nextZ, height) * 2) + 16.0;
	}else if (topographySEA >= 15 && topographySEA <= 18){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY + space, nextZ, height) * 2);
	}
}

void Stage::Back2Level(		//奥２段差
		int areaX,
		int areaY,
		double x,
		double z,
		double width,
		double height,
		double nextZ,
		double &topographyZEB,
		double &topographyZEF,
		int space
	)
{
	int topographySEB, topographySEA;
	//移動前平面
	topographySEB = TopographySlopeNow(areaX, areaY, z, height);	
	//ｙ座標のみ移動した平面
	topographySEA = TopographySlopeNow(areaX, areaY - space, nextZ, height);
	//平面の高さ
	if (topographySEB == 0){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2);
	}else if (topographySEB == 1){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 8.0;
	}else if (topographySEB == 2){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 4.0;
	}else if (topographySEB == 3){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 2.0;
	}else if (topographySEB == 4){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0);
	}else if (topographySEB == 5){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) * 2.0;
	}else if (topographySEB == 6){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 2.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 8.0;
	}else if (topographySEB == 7){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 4.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 4.0;
	}else if (topographySEB == 8){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 8.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 2.0;
	}else if (topographySEB == 9){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 16.0 - (x + width - (double)(areaX - outsideLeft) * 16.0);
	}else if (topographySEB == 10){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 32.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) * 2.0;
	}else if (topographySEB == 11){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 2.0;
	}else if (topographySEB == 12){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 4.0;
	}else if (topographySEB == 13){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 8.0;
	}else if (topographySEB == 14){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2) + 16.0;
	}else if (topographySEB >= 15 && topographySEB <= 18){
		topographyZEF = (double)(TopographyHeightNow(areaX, areaY, z, height) * 2);
	}
	if (topographySEA == 0){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - space, nextZ, height) * 2);
	}else if (topographySEA == 1){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - space, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 8.0;
	}else if (topographySEA == 2){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - space, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 4.0;
	}else if (topographySEA == 3){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - space, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) / 2.0;
	}else if (topographySEA == 4){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - space, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0);
	}else if (topographySEA == 5){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - space, nextZ, height) * 2) + (x + width - (double)(areaX - outsideLeft) * 16.0) * 2.0;
	}else if (topographySEA == 6){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - space, nextZ, height) * 2) + 2.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 8.0;
	}else if (topographySEA == 7){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - space, nextZ, height) * 2) + 4.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 4.0;
	}else if (topographySEA == 8){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - space, nextZ, height) * 2) + 8.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) / 2.0;
	}else if (topographySEA == 9){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - space, nextZ, height) * 2) + 16.0 - (x + width - (double)(areaX - outsideLeft) * 16.0);
	}else if (topographySEA == 10){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - space, nextZ, height) * 2) + 32.0 - (x + width - (double)(areaX - outsideLeft) * 16.0) * 2.0;
	}else if (topographySEA >= 11 && topographySEA <= 14){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - space, nextZ, height) * 2);
	}else if (topographySEA == 15){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - space, nextZ, height) * 2) + 2.0;
	}else if (topographySEA == 16){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - space, nextZ, height) * 2) + 4.0;
	}else if (topographySEA == 17){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - space, nextZ, height) * 2) + 8.0;
	}else if (topographySEA == 18){
		topographyZEB = (double)(TopographyHeightNow(areaX, areaY - space, nextZ, height) * 2) + 16.0;
	}
}

//====================================================================
//			Speech クラスの実装
//====================================================================
Speech::Speech(
		string fileString
	)
{
	sprintf(cha1, "");
	sprintf(cha2, "");
	fi.open((LPCTSTR)fileString.c_str(), ios::in | ios::binary);
	if (fi){
/*		while(!fi.eof()) //ファイルの最後にきたら終了
		{
			sprintf(cha2, "%s", cha1);
			fi.read(cha1, 1);
			cha1[1] = '\0';
			sprintf(chan, "%s%s", cha2, cha1);
			if (strcmp(chan, "le") == 0){	//改行
				strs.erase(strs.end() - 1);
				strvec.push_back(new string(strs, 0, strs.size()));
				strs = "";
				fi.seekg(2, ios::cur);
			}else{
				strs.append(cha1);		//文字を保存
			}
		}
*/		while(fi.getline(chars, 512)){
			strvec.push_back(chars);
		}
		fi.close();
		for (int h = 0;h < strvec.size();h++){
			int i = 0;int j = 0;
			char *stop;
			i = strvec[h].find(",",i) + 1;
			j = strvec[h].find(",",i);
			for (int k = i;k < j;k++){
				str = str + strvec[h].at(k);
			}
			speechString.push_back(str);
			str = "";
			i = strvec[h].find(",",i) + 1;
			j = strvec[h].find(",",i);
			if (j != string::npos){
				for (int k = i;k < j;k++){
					str = str + strvec[h].at(k);
				}
				if (atol(str.c_str()) == 1) nameOff.push_back(h);
				str = "";
			}
		}
		strvec.clear();
	}
}
