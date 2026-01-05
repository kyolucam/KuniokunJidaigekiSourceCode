#include	"..\Header\StdAfx.h"
#include	"..\Header\Music.h"
#include	"..\Header\InitialSetting.h"
//====================================================================
//			Music クラスの実装
//====================================================================

Music::Music(WCHAR wstrFileName[MAX_PATH], bool loop)
{
	g_pSegment = NULL;
	this->wstrFileName[MAX_PATH] = wstrFileName[MAX_PATH];

	hr = g_pLoader->LoadObjectFromFile(CLSID_DirectMusicSegment,
										IID_IDirectMusicSegment8,
										wstrFileName,
										(LPVOID*)&g_pSegment);
	if (SUCCEEDED(hr)){
		hr = g_pSegment->GetLength(&g_SegLength);
		hr = g_pSegment->Download(g_pPerformance);
		if (loop){
	/*		MUSIC_TIME start_time;
			start_time = 1000;
		//	g_pSegment->GetLength(&start_time);
			g_pSegment->SetLength(1500);
			hr = g_pSegment->SetStartPoint(start_time);
			if (FAILED(hr)){
				char chaa[20];
				char chaaa[20];
				sprintf(chaa, "手前　%d", start_time);
				sprintf(chaaa, "枠　%d", 46);
				MessageBox(NULL,chaa,chaaa,MB_OK);
			}
	*/
			hr = g_pSegment->SetLength(7000);
			hr = g_pSegment->SetRepeats(DMUS_SEG_REPEAT_INFINITE);
			hr = g_pSegment->SetLoopPoints(60, 66);
			if (FAILED(hr)){
				char chaa[20];
				char chaaa[20];
				sprintf(chaa, "手前　%d", 10);
				sprintf(chaaa, "枠　%d", 46);
				MessageBox(NULL,chaa,chaaa,MB_OK);
			}
		}
	}
}

void Music::play(bool bgm)
{
	if (g_pSegment){
		if (bgm){				//BGMとしてメインで流す
			hr = g_pPerformance->PlaySegmentEx(g_pSegment, NULL, NULL,
												0,
												0,
												&pss,
												NULL,
												NULL);
		}else{					//一時的効果音
			hr = g_pPerformance->PlaySegmentEx(g_pSegment, NULL, NULL,
												DMUS_SEGF_SECONDARY,
												0,
												&pss,
												NULL,
												NULL);
		}
		hr = pss->QueryInterface(IID_IDirectMusicSegmentState8,
											(LPVOID*)&g_pSegmentState);
		RELEASE(pss);
		hr = g_pPerformance->IsPlaying(g_pSegment, NULL);
	}
}



void Music::play(int intro)
{
}

void Music::stop()
{
	if (g_pSegment) hr = g_pPerformance->StopEx(g_pSegment, 0, 0);
}

bool Music::isPlaying()		//再生中の判定
{
//	hr = g_pPerformance->IsPlaying(g_pSegment, NULL);
	if (hr == S_OK){
		return true;
	}else{
		return false;
	}
}


Music::~Music()
{
	if (g_pSegment){
//		hr = g_pPerformance->Stop(NULL, NULL, 0, 0);
//		RELEASE(g_pSegmentState);
		RELEASE(g_pSegment);
	}
}

//HANDLE hThreadHandle = NULL;	// スレッド・ハンドル
//DWORD dwThreadID = 0;	// スレッドID
//DWORD pdwCurrentPlayCursor = -100;
HANDLE hEvent[3] = { NULL, NULL, NULL };	// イベント・ハンドル
DWORD dwBlockSize = 0;						// サウンド・バッファの大きさ
DWORD dataSize = 0;							// サウンド・ファイルの大きさ
LPDIRECTSOUNDNOTIFY8 pDSNotify = NULL;


bool playOn;
bool threadExit;
DWORD WINAPI MyThreadFunc(LPVOID pParam)
{
	LPDIRECTSOUNDBUFFER8 pDSD = (LPDIRECTSOUNDBUFFER8) pParam;
	HRESULT hr;
	if (threadExit) ExitThread(TRUE);
//	bool introOn = true;
//	long pastCPC;
//	char chaara[200000];
//	sprintf(chaara, "", chaara);
//	pdwCurrentPlayCursor = -100;
	while(playOn){
//		pastCPC = pdwCurrentPlayCursor;
//		pDSDatas->GetCurrentPosition(&pdwCurrentPlayCursor, NULL);
//					char chaar[20];
//					HDC hdc;
//					hdc = GetDC(g_hWnd);
//					sprintf(chaar, "%ld", introLength);
//					TextOut(hdc, 350, 410, chaar, lstrlen(chaar));
		//	if (pastCPC > pdwCurrentPlayCursor && iii > 10){
		DWORD pdwStatus;
		if (pDSD){
			hr = pDSD->GetStatus(&pdwStatus);
			if (pdwStatus != DSBSTATUS_PLAYING + DSBSTATUS_LOCHARDWARE && pdwStatus != DSBSTATUS_PLAYING + DSBSTATUS_LOCSOFTWARE && SUCCEEDED(hr)){
//				ofstream fo;
//				sprintf(chaara, "%ld", pdwCurrentPlayCursor);
//				fo.open("nanjaino.txt");
//				fo.write(chaara, lstrlen(chaara));
//				fo.close();
//				sprintf(chaara, "%ld", pastCPC);
//				fo.open("nanjainon.txt");
//				fo.write(chaara, lstrlen(chaara));
//				fo.close();
//				sprintf(chaara, "%d", iii);
//				fo.open("nanjainonyo.txt");
//				fo.write(chaara, lstrlen(chaara));
//				fo.close();
//				pDSD->SetCurrentPosition(introLength);
//				pDSD->Play(0, 0, 0);
			//	pDSDatas->Stop();
			}
		}
//		if (iii < 10000) iii++;
//		introOn = false;
		Sleep(5);
	}
}

//====================================================================
//			Sound クラスの実装
//====================================================================
Sound::Sound(LPSTR pName, LPDIRECTSOUNDBUFFER8 &pDSData, bool loop, bool arc)
{
	this->pDSData = NULL;
	playOn = false;
	// WAVEファイルを開く
	sprintf(fileChar, "%s", pName);
	hr = WaveFile.Open(fileChar, NULL, WAVEFILE_READ);
	dataSize = WaveFile.GetSize();
	introLength = 0;
	if (FAILED(hr))
	{
//	    MessageBox(NULL, "Waveファイルのオープンに失敗", "Error", MB_OK);
	}else{
		buffer();

	}
	nowPoint = 0;
}

Sound::Sound(LPSTR pName, LPSTR pIntroName, LPDIRECTSOUNDBUFFER8 &pDSData, bool loop, bool arc)
{
	this->pDSData = NULL;
	playOn = false;
	// WAVEファイルを開く
	sprintf(fileChar, "%s", pName);
	hr = WaveFile.Open(fileChar, NULL, WAVEFILE_READ);
	dataSize = WaveFile.GetSize();
	sprintf(fileChar, "%s", pIntroName);
	fi.open(fileChar);
	if (fi){
		char chars[255];
		fi.getline(chars, 255);
		introLength = atol(chars) * 2.205;
		fi.close();
	}else{
		introLength = 0;
	}
	if (FAILED(hr))
	{
//	    MessageBox(NULL, "Waveファイルのオープンに失敗", "Error", MB_OK);
	}else{
		buffer();

	}
	nowPoint = 0;
}

//バッファ作成
void Sound::buffer()
{
	// セカンダリ・バッファを作成する
	// DSBUFFERDESC構造体を設定
	DSBUFFERDESC dsbdesc; 
	ZeroMemory(&dsbdesc, sizeof(DSBUFFERDESC));
	dsbdesc.dwSize = sizeof(DSBUFFERDESC); 
	if (false) dsbdesc.dwFlags = DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_GLOBALFOCUS | DSBCAPS_LOCDEFER | DSBCAPS_CTRL3D;
	else dsbdesc.dwFlags = DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_GLOBALFOCUS |
						DSBCAPS_LOCDEFER | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPAN | DSBCAPS_CTRLFREQUENCY;
	dsbdesc.dwBufferBytes = WaveFile.GetSize();
	dsbdesc.lpwfxFormat = WaveFile.GetFormat();
	if (false) dsbdesc.guid3DAlgorithm = DS3DALG_HRTF_FULL;	// とりあえず高音質のアルゴリズムを要求しておく
	
	// バッファを作る
	LPDIRECTSOUNDBUFFER pDSB;
	hr = pDirectSound->CreateSoundBuffer(&dsbdesc, &pDSB, NULL); 
	if (FAILED(hr))
	{ 
	    MessageBox(NULL, "バッファの作成に失敗", "Error", MB_OK);
	}
	hr = pDSB->QueryInterface(IID_IDirectSoundBuffer8, (LPVOID*)&pDSData);
	RELEASE(pDSB);
	if (FAILED(hr))
	{
	    MessageBox(NULL, "IDirectSoundBuffer8インターフェイスの取得に失敗", "Error", MB_OK);
	}
	if (false){
		hr = pDSData->QueryInterface(IID_IDirectSound3DBuffer8, (void**)&pDS3DData);
		if (FAILED(hr))
		{ 
		    MessageBox(NULL, "3Dバッファの作成に失敗", "Error", MB_OK);
		}
	}

	// セカンダリ・バッファにWaveデータを書き込む
	LPVOID lpvPtr1; 	// 最初のブロックのポインタ
	DWORD dwBytes1; 	// 最初のブロックのサイズ
	LPVOID lpvPtr2; 	// ２番目のブロックのポインタ
	DWORD dwBytes2; 	// ２番目のブロックのサイズ

	hr = pDSData->Lock(0, WaveFile.GetSize(), &lpvPtr1, &dwBytes1, &lpvPtr2, &dwBytes2, 0); 

	// DSERR_BUFFERLOSTが返された場合，Restoreメソッドを使ってバッファを復元する
	if(DSERR_BUFFERLOST == hr)
	{
		pDSData->Restore();
		hr = pDSData->Lock(0, WaveFile.GetSize(), &lpvPtr1, &dwBytes1, &lpvPtr2, &dwBytes2, 0);
	} 
	if (SUCCEEDED(hr))
	{
	    // ロック成功

	    // ここで，バッファに書き込む
		// バッファにデータをコピーする
		DWORD rsize;
		WaveFile.Read((LPBYTE)lpvPtr1, dwBytes1, &rsize);
		if ( 0 != dwBytes2 )
			WaveFile.Read((LPBYTE)lpvPtr2, dwBytes2, &rsize);

	   // 書き込みが終わったらすぐにUnlockする．
	    hr = pDSData->Unlock(lpvPtr1, dwBytes1, lpvPtr2, dwBytes2); 
	}
	// ボリュームなどの値を取得する
	pDSData->GetVolume(&dataVolume);
	pDSData->GetPan(&dataPan);
	pDSData->GetFrequency((DWORD*)&dataFrequency);
/*	hEvent[0] = CreateEvent(NULL, FALSE, FALSE, NULL);
	hEvent[1] = CreateEvent(NULL, FALSE, FALSE, NULL);
	hEvent[2] = CreateEvent(NULL, FALSE, FALSE, NULL);
	hr = pDSData->QueryInterface(IID_IDirectSoundNotify8, (LPVOID*)&pDSNotify);
	DSBPOSITIONNOTIFY  pn[3];
	pn[0].dwOffset = 0;	// ０秒目
	pn[0].hEventNotify = hEvent[0];
	pn[1].dwOffset = 1 * (220500 * 2 * 2);	// １秒目
	pn[1].hEventNotify = hEvent[1];
	pn[2].dwOffset = DSBPN_OFFSETSTOP;	// 再生停止
	pn[2].hEventNotify = hEvent[2];	// ２つ目のイベント・ハンドルを停止時のハンドルとして使う
*/
	// 停止位置設定
//	hr = pDSNotify->SetNotificationPositions(3, pn);
	if(hr != DS_OK)
	{
//		MessageBox(NULL, "停止位置設定に失敗", "Error", MB_OK);
	}
	this->pDSData = pDSData;
}

void Sound::play(bool bgm)
{
	if (pDSData){
		if (false){
			pDS3DData->SetPosition(listenerX / 40.0, listenerZ / 40.0, -listenerY / 40.0, DS3D_IMMEDIATE);	// 位置(Sound_X, 0, Sound_P)
			pDS3DData->SetVelocity(0.0, 0.0, 0.0, DS3D_IMMEDIATE);	// 速度(Sound_V, 0, 0)
		}
		if (bgm){
			pDSData->SetCurrentPosition(nowPoint);
			pDSData->Play(0, 3, DSBPLAY_TERMINATEBY_TIME | DSBPLAY_TERMINATEBY_PRIORITY);
			playOn = true;
	//		string strss;
	//		strss = "CreateThread";
	//		fo.open("Datas/logBGM.txt");
	//		fo.write(strss.c_str(), strss.size());
	//		fo.close();
	//		hThreadHandle = CreateThread(NULL, 0, MyThreadFunc, pDSData, 0, &dwThreadID);
	//		strss = "CreateThreadEnd";
	//		fo.open("Datas/logBGM.txt");
	//		fo.write(strss.c_str(), strss.size());
	//		fo.close();
		//	pDSData->SetCurrentPosition(172387);
		}else{
			pDSData->SetCurrentPosition(nowPoint);
			pDSData->Play(0, 2, DSBPLAY_TERMINATEBY_TIME | DSBPLAY_TERMINATEBY_PRIORITY);
		}
	}
}

//3Dサウンド
void Sound::play(double x, double y, double z, double moveX, double moveY, double moveZ, bool bgm)
{
	if (pDSData){
		if (false){
			pDS3DData->SetPosition(x / 40.0, z / 40.0, -y / 40.0, DS3D_IMMEDIATE);	// 位置(Sound_X, 0, Sound_P)
			pDS3DData->SetVelocity(moveX / 40.0, moveZ / 40.0, -moveY / 40.0, DS3D_IMMEDIATE);	// 速度(Sound_V, 0, 0)
		}
		if (bgm){
			pDSData->SetCurrentPosition(nowPoint);
			pDSData->Play(0, 3, DSBPLAY_TERMINATEBY_TIME | DSBPLAY_TERMINATEBY_PRIORITY);
			playOn = true;
	//		string strss;
	//		strss = "CreateThread";
	//		fo.open("Datas/logBGM.txt");
	//		fo.write(strss.c_str(), strss.size());
	//		fo.close();
	//		hThreadHandle = CreateThread(NULL, 0, MyThreadFunc, pDSData, 0, &dwThreadID);
	//		strss = "CreateThreadEnd";
	//		fo.open("Datas/logBGM.txt");
	//		fo.write(strss.c_str(), strss.size());
	//		fo.close();
		//	pDSData->SetCurrentPosition(172387);
		}else{
			pDSData->SetCurrentPosition(nowPoint);
			pDSData->Play(0, 2, DSBPLAY_TERMINATEBY_TIME | DSBPLAY_TERMINATEBY_PRIORITY);
		}
	}
}

bool Sound::isPlaying()		//再生中の判定
{
	if (pDSData){
		DWORD pdwStatus;
		hr = pDSData->GetStatus(&pdwStatus);
		if (pdwStatus != DSBSTATUS_PLAYING + DSBSTATUS_LOCHARDWARE && pdwStatus != DSBSTATUS_PLAYING + DSBSTATUS_LOCSOFTWARE && SUCCEEDED(hr)){
			return false;
		}else{
			return true;
		}
	}
}

void Sound::loop()		//ループ処理
{
	if (pDSData){
		if (false){
			pDS3DData->SetPosition(listenerX / 40.0, listenerZ / 40.0, -listenerY / 40.0, DS3D_IMMEDIATE);	// 位置(Sound_X, 0, Sound_P)
			pDS3DData->SetVelocity(0.0, 0.0, 0.0, DS3D_IMMEDIATE);	// 速度(Sound_V, 0, 0)
		}
		if (playOn){
			DWORD pdwStatus;
			hr = pDSData->GetStatus(&pdwStatus);
			if (pdwStatus != DSBSTATUS_PLAYING + DSBSTATUS_LOCHARDWARE && pdwStatus != DSBSTATUS_PLAYING + DSBSTATUS_LOCSOFTWARE && SUCCEEDED(hr)){
				pDSData->SetCurrentPosition(introLength);
				pDSData->Play(0, 3, DSBPLAY_TERMINATEBY_TIME | DSBPLAY_TERMINATEBY_PRIORITY);
			}
		}
	}
}

void Sound::stop()
{
	if (pDSData){
/*		string strss;
		strss = "StopStart";
		fo.open("Datas/logBGM.txt");
		fo.write(strss.c_str(), strss.size());
		fo.close();
*/	pDSData->GetCurrentPosition(&nowPoint, NULL);
	pDSData->Stop();
	playOn = false;
/*		strss = "StopEnd";
		fo.open("Datas/logBGM.txt");
		fo.write(strss.c_str(), strss.size());
		fo.close();
*/	}
}

void Sound::resetstop()
{
	if (pDSData){
		nowPoint = 0;
		pDSData->Stop();
		playOn = false;
	}
}

Sound::~Sound()
{
/*		string strss;
		strss = "~SoundStart";
		fo.open("Datas/logBGM.txt");
		fo.write(strss.c_str(), strss.size());
		fo.close();
*/	// サウンド・バッファ開放
//	RELEASE(pDSData);
	playOn = false;
//	pDSData->Stop();
	if (pDSData){
		pDSData->Stop();
		pDSData->Release();
	}
/*		strss = "~SoundEnd";
		fo.open("Datas/logBGM.txt");
		fo.write(strss.c_str(), strss.size());
		fo.close();
*/	// DirectSoundのオブジェクト開放
//	RELEASE(pDirectSoundBuffer);
//	RELEASE(pDirectSound);
}


const byte buffsize = 8;
//====================================================================
//			EffectSound クラスの実装
//====================================================================
EffectSound::EffectSound(LPSTR pName, bool loop)
{
	pDSData[0] = NULL;
	sprintf(fileChar, "%s", pName);
	hr = WaveFile.Open(fileChar, NULL, WAVEFILE_READ);
	if (FAILED(hr))
	{
//	    MessageBox(NULL, "Waveファイルのオープンに失敗", "Error", MB_OK);
	}else{
		// DSBUFFERDESC構造体を設定
		ZeroMemory(&dsbdesc, sizeof(DSBUFFERDESC));
		dsbdesc.dwSize = sizeof(DSBUFFERDESC); 
		if (DSOUND) dsbdesc.dwFlags = DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_GLOBALFOCUS | DSBCAPS_LOCDEFER | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRL3D;
		else dsbdesc.dwFlags = DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_GLOBALFOCUS |
							DSBCAPS_LOCDEFER | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPAN | DSBCAPS_CTRLFREQUENCY;
		dsbdesc.dwBufferBytes = WaveFile.GetSize();
		dsbdesc.lpwfxFormat = WaveFile.GetFormat();
		if (DSOUND) dsbdesc.guid3DAlgorithm = DS3DALG_DEFAULT;	// とりあえず高音質のアルゴリズムを要求しておく
	
		// バッファを作る
		LPDIRECTSOUNDBUFFER pDSB[buffsize];
		hr = pDirectSound->CreateSoundBuffer(&dsbdesc, &pDSB[0], NULL); 
		if (FAILED(hr))
		{ 
			char chaa[200];
			sprintf(chaa, "%s\nのバッファの作成に失敗\n\n３Ｄサウンドはモノラル音声しか使えません", fileChar);
		    MessageBox(NULL, chaa, "Error", MB_OK);
		}
		hr = pDSB[0]->QueryInterface(IID_IDirectSoundBuffer8, (LPVOID*)&pDSData[0]);
		if (FAILED(hr))
		{
		    MessageBox(NULL, "IDirectSoundBuffer8インターフェイスの取得に失敗", "Error", MB_OK);
		}
		//複数バッファ作成
		for (int i = 1;i < buffsize;i++){
			hr = pDirectSound->DuplicateSoundBuffer(pDSB[0], &pDSB[i]); 
			if (FAILED(hr))
			{
			    MessageBox(NULL, "複数バッファに失敗", "Error", MB_OK);
			}
			hr = pDSB[i]->QueryInterface(IID_IDirectSoundBuffer8, (LPVOID*)&pDSData[i]);
		}
		for (int i = 0;i < buffsize;i++) RELEASE(pDSB[i]);
		if (DSOUND){
			for (int i = 0;i < buffsize;i++){
				hr = pDSData[i]->QueryInterface(IID_IDirectSound3DBuffer8, (void**)&pDS3DData[i]);
				hr = pDS3DData[i]->SetMinDistance(4.0, DS3D_IMMEDIATE);
				hr = pDS3DData[i]->SetMode(DS3DMODE_NORMAL, DS3D_IMMEDIATE);
				hr = pDS3DData[i]->SetConeOutsideVolume(DS3D_DEFAULTCONEOUTSIDEVOLUME, DS3D_IMMEDIATE);
			}
			if (FAILED(hr))
			{ 
			    MessageBox(NULL, "3Dバッファの作成に失敗", "Error", MB_OK);
			}
		}
	
		// セカンダリ・バッファにWaveデータを書き込む
		LPVOID lpvPtr1; 	// 最初のブロックのポインタ
		DWORD dwBytes1; 	// 最初のブロックのサイズ
		LPVOID lpvPtr2; 	// ２番目のブロックのポインタ
		DWORD dwBytes2; 	// ２番目のブロックのサイズ
	
		hr = pDSData[0]->Lock(0, WaveFile.GetSize(), &lpvPtr1, &dwBytes1, &lpvPtr2, &dwBytes2, 0); 
	
		// DSERR_BUFFERLOSTが返された場合，Restoreメソッドを使ってバッファを復元する
		if(DSERR_BUFFERLOST == hr)
		{
			pDSData[0]->Restore();
			hr = pDSData[0]->Lock(0, WaveFile.GetSize(), &lpvPtr1, &dwBytes1, &lpvPtr2, &dwBytes2, 0);
		} 
		if (SUCCEEDED(hr))
		{
		    // ロック成功
	
		    // ここで，バッファに書き込む
			// バッファにデータをコピーする
			DWORD rsize;
			WaveFile.Read((LPBYTE)lpvPtr1, dwBytes1, &rsize);
			if ( 0 != dwBytes2 )
				WaveFile.Read((LPBYTE)lpvPtr2, dwBytes2, &rsize);
	
		   // 書き込みが終わったらすぐにUnlockする．
		    hr = pDSData[0]->Unlock(lpvPtr1, dwBytes1, lpvPtr2, dwBytes2); 
		}
		// ボリュームなどの値を取得する
		pDSData[0]->GetVolume(&dataVolume);
		pDSData[0]->GetPan(&dataPan);
		pDSData[0]->GetFrequency((DWORD*)&dataFrequency);
		// 停止位置設定
	//	hr = pDSNotify->SetNotificationPositions(3, pn);
	}
	playOn = false;
	nowPoint = 0;
}

void EffectSound::play(bool bgm)
{
	if (pDSData[0]){
		if (bgm){
			for (int i = 0;i < buffsize;i++){
				if (!isPlaying(pDSData[i])){
					if (DSOUND){
						pDS3DData[i]->SetPosition(listenerX / 40.0, listenerZ / 40.0, -listenerY / 40.0, DS3D_IMMEDIATE);	// 位置(Sound_X, 0, Sound_P)
						pDS3DData[i]->SetVelocity(0.0, 0.0, 0.0, DS3D_IMMEDIATE);	// 速度(Sound_V, 0, 0)
					}
					pDSData[i]->SetCurrentPosition(nowPoint);
					pDSData[i]->Play(0, 1, DSBPLAY_TERMINATEBY_TIME | DSBPLAY_TERMINATEBY_PRIORITY);
					break;
				}
			}
			playOn = true;
	//		string strss;
	//		strss = "CreateThread";
	//		fo.open("Datas/logBGM.txt");
	//		fo.write(strss.c_str(), strss.size());
	//		fo.close();
	//		hThreadHandle = CreateThread(NULL, 0, MyThreadFunc, pDSData, 0, &dwThreadID);
	//		strss = "CreateThreadEnd";
	//		fo.open("Datas/logBGM.txt");
	//		fo.write(strss.c_str(), strss.size());
	//		fo.close();
		//	pDSData->SetCurrentPosition(172387);
		}else{
			for (int i = 0;i < buffsize;i++){
				if (!isPlaying(pDSData[i])){
					if (DSOUND){
						pDS3DData[i]->SetPosition(listenerX / 40.0, listenerZ / 40.0, -listenerY / 40.0, DS3D_IMMEDIATE);	// 位置(Sound_X, 0, Sound_P)
						pDS3DData[i]->SetVelocity(0.0, 0.0, 0.0, DS3D_IMMEDIATE);	// 速度(Sound_V, 0, 0)
					}
/*		if (ttt == 22){
	char chaa[20];
	char chaaa[20];
	sprintf(chaa, "%fd", pos.x);
	sprintf(chaaa, "枠　%d　%fd", i, vel.x);
	MessageBox(NULL,chaa,chaaa,MB_OK);
	sprintf(chaa, "%fd", pos.y);
	sprintf(chaaa, "枠　%fd", i, vel.y);
	MessageBox(NULL,chaa,chaaa,MB_OK);
	sprintf(chaa, "%fd", pos.z);
	sprintf(chaaa, "枠　%fd", i, vel.z);
	MessageBox(NULL,chaa,chaaa,MB_OK);

//			DS3DBUFFER pal;
//			ZeroMemory(&pal, sizeof(DS3DBUFFER));
//			hr = pDS3DData[i]->GetAllParameters(&pal);
			D3DVECTOR pos;
			D3DVECTOR vel;
			D3DVECTOR con;
			LPDWORD ins;
			LPDWORD out;
			long cvol;
			D3DVALUE min;
			D3DVALUE max;
			unsigned long mod;
			hr = pDS3DData[i]->GetPosition(&pos);
			if (FAILED(hr)) MessageBox(NULL, "ポジ取得に失敗", "Error", MB_OK);
			hr = pDS3DData[i]->GetVelocity(&vel);
			if (FAILED(hr)) MessageBox(NULL, "ヴェロ取得に失敗", "Error", MB_OK);
//			hr = pDS3DData[i]->GetConeOrientation(&con);
//			if (FAILED(hr)) MessageBox(NULL, "コンオリ取得に失敗", "Error", MB_OK);
//			hr = pDS3DData[i]->GetConeAngles(ins, out);
//			if (FAILED(hr)) MessageBox(NULL, "アングル取得に失敗", "Error", MB_OK);
			hr = pDS3DData[i]->GetConeOutsideVolume(&cvol);
			if (FAILED(hr)) MessageBox(NULL, "コンボリ取得に失敗", "Error", MB_OK);
			hr = pDS3DData[i]->GetMinDistance(&min);
			if (FAILED(hr)) MessageBox(NULL, "ミニマム取得に失敗", "Error", MB_OK);
			hr = pDS3DData[i]->GetMaxDistance(&max);
			if (FAILED(hr)) MessageBox(NULL, "マックス取得に失敗", "Error", MB_OK);
			hr = pDS3DData[i]->GetMode(&mod);
			if (FAILED(hr)) MessageBox(NULL, "モード取得に失敗", "Error", MB_OK);
		string strs;
		string strr;
			char charr[512];
				strr = "vPosition.x = ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%fd", pos.x);
				strr = charr;
				strs.append(strr);		//文字を保存
				strr = "\nvPosition.y = ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%fd", pos.z);
				strr = charr;
				strs.append(strr);		//文字を保存
				strr = "\nvPosition.y = ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%fd", pos.z);
				strr = charr;
				strs.append(strr);		//文字を保存
				strr = "\nvVelocity.x = ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%fd", vel.x);
				strr = charr;
				strs.append(strr);		//文字を保存
				strr = "\nvVelocity.y = ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%fd", vel.y);
				strr = charr;
				strs.append(strr);		//文字を保存
				strr = "\nvVelocity.z = ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%fd", vel.z);
				strr = charr;
				strs.append(strr);		//文字を保存
				strr = "\ndwInsideConeAngle = ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", ins);
				strr = charr;
				strs.append(strr);		//文字を保存
				strr = "\ndwOutsideConeAngle = ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", out);
				strr = charr;
				strs.append(strr);		//文字を保存
				strr = "\nvConeOrientation.x = ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%fd", con.x);
				strr = charr;
				strs.append(strr);		//文字を保存
				strr = "\nvConeOrientation.y = ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%fd", con.y);
				strr = charr;
				strs.append(strr);		//文字を保存
				strr = "\nvConeOrientation.z = ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%fd", con.z);
				strr = charr;
				strs.append(strr);		//文字を保存
				strr = "\nlConeOutsideVolume = ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", cvol);
				strr = charr;
				strs.append(strr);		//文字を保存
				strr = "\nflMinDistance = ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%fd", min);
				strr = charr;
				strs.append(strr);		//文字を保存
				strr = "\nflMaxDistance = ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%fd", max);
				strr = charr;
				strs.append(strr);		//文字を保存
				strr = "\ndwMode = ";
				strs.append(strr);		//文字を保存
				sprintf(charr, "%d", mod);
				strr = charr;
				strs.append(strr);		//文字を保存
		fo.open("Datas/soundlogsound.txt");
		fo.write(strs.c_str(), strs.size());
		fo.close();
}
*/					pDSData[i]->SetCurrentPosition(nowPoint);
//					hr = pDSData[i]->Play(0, 0, DSBPLAY_LOCHARDWARE);
					hr = pDSData[i]->Play(0, 0, DSBPLAY_TERMINATEBY_TIME | DSBPLAY_TERMINATEBY_PRIORITY);
					if (FAILED(hr))
					{ 
					    MessageBox(NULL, "サウンド再生に失敗", "Error", MB_OK);
					}
					break;
				}
			}
		}
	}
}

//3Dサウンド
void EffectSound::play(double x, double y, double z, double moveX, double moveY, double moveZ, bool bgm)
{
//	DWORD beforeTime = timeGetTime();
//	byte thisnum = 255;
	if (pDSData[0]){
		if (bgm){
			for (int i = 0;i < buffsize;i++){
				if (!isPlaying(pDSData[i])){
//					thisnum = i;
//					totalSENum++;
					if (DSOUND){
						pDS3DData[i]->SetPosition(x / 40.0, z / 40.0, -y / 40.0, DS3D_IMMEDIATE);	// 位置
						pDS3DData[i]->SetVelocity(moveX / 40.0, moveZ / 40.0, -moveY / 40.0, DS3D_IMMEDIATE);	// 速度
					}
					pDSData[i]->SetCurrentPosition(nowPoint);
					pDSData[i]->Play(0, 1, DSBPLAY_TERMINATEBY_TIME | DSBPLAY_TERMINATEBY_PRIORITY);
					break;
				}
			}
			playOn = true;
	//		string strss;
	//		strss = "CreateThread";
	//		fo.open("Datas/logBGM.txt");
	//		fo.write(strss.c_str(), strss.size());
	//		fo.close();
	//		hThreadHandle = CreateThread(NULL, 0, MyThreadFunc, pDSData, 0, &dwThreadID);
	//		strss = "CreateThreadEnd";
	//		fo.open("Datas/logBGM.txt");
	//		fo.write(strss.c_str(), strss.size());
	//		fo.close();
		//	pDSData->SetCurrentPosition(172387);
		}else{
			for (int i = 0;i < buffsize;i++){
				if (!isPlaying(pDSData[i])){
//					thisnum = i;
//					totalSENum++;
					if (DSOUND){
						pDS3DData[i]->SetPosition(x / 40.0, z / 40.0, -y / 40.0, DS3D_IMMEDIATE);	// 位置
						pDS3DData[i]->SetVelocity(moveX / 40.0, moveZ / 40.0, -moveY / 40.0, DS3D_IMMEDIATE);	// 速度
					}
					pDSData[i]->SetCurrentPosition(nowPoint);
					pDSData[i]->Play(0, 0, DSBPLAY_TERMINATEBY_TIME | DSBPLAY_TERMINATEBY_PRIORITY);
					break;
				}
			}
		}
	}
//	DWORD nowTime = timeGetTime();
//	if (nowTime - beforeTime > loopNum){
//		loopNum = nowTime - beforeTime;
//		SENum = totalSENum;
//	}
}

bool EffectSound::isPlaying()		//再生中の判定
{
	if (pDSData[0]){
		DWORD pdwStatus;
		hr = pDSData[0]->GetStatus(&pdwStatus);
		if (pdwStatus != DSBSTATUS_PLAYING + DSBSTATUS_LOCHARDWARE && pdwStatus != DSBSTATUS_PLAYING + DSBSTATUS_LOCSOFTWARE && SUCCEEDED(hr)){
			return false;
		}else{
			return true;
		}
	}
}

bool EffectSound::isPlaying(LPDIRECTSOUNDBUFFER8 &pDSData)		//再生中の判定
{
	if (pDSData){
		DWORD pdwStatus;
		hr = pDSData->GetStatus(&pdwStatus);
		if (pdwStatus != DSBSTATUS_PLAYING + DSBSTATUS_LOCHARDWARE && pdwStatus != DSBSTATUS_PLAYING + DSBSTATUS_LOCSOFTWARE && SUCCEEDED(hr)){
			return false;
		}else{
			return true;
		}
	}
}

void EffectSound::stop()
{
	if (pDSData[0]){
/*		string strss;
		strss = "StopStart";
		fo.open("Datas/logBGM.txt");
		fo.write(strss.c_str(), strss.size());
		fo.close();
*/	pDSData[0]->GetCurrentPosition(&nowPoint, NULL);
	pDSData[0]->Stop();
	playOn = false;
/*		strss = "StopEnd";
		fo.open("Datas/logBGM.txt");
		fo.write(strss.c_str(), strss.size());
		fo.close();
*/	}
}

void EffectSound::resetstop()
{
	if (pDSData[0]){
		nowPoint = 0;
		pDSData[0]->Stop();
		playOn = false;
	}
}

EffectSound::~EffectSound()
{
/*		string strss;
		strss = "~SoundStart";
		fo.open("Datas/logBGM.txt");
		fo.write(strss.c_str(), strss.size());
		fo.close();
*/	// サウンド・バッファ開放
//	RELEASE(pDSData);
	playOn = false;
//	pDSData->Stop();
	if (pDSData[0]){
//		pDSData[0]->Stop();
		if (DSOUND) pDS3DData[0]->Release();
		pDSData[0]->Release();
	}
/*		strss = "~SoundEnd";
		fo.open("Datas/logBGM.txt");
		fo.write(strss.c_str(), strss.size());
		fo.close();
*/	// DirectSoundのオブジェクト開放
//	RELEASE(pDirectSoundBuffer);
//	RELEASE(pDirectSound);
}
