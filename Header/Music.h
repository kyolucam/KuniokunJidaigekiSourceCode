#pragma	once
#include	<d3dx9.h>
#include	<dxerr9.h> 
#include	<dinput.h>
#include	<dmusici.h>
#include	<dsound.h>
#include	<fstream.h>
#include	<stdlib.h>
#include	<mmsystem.h>
#include	"..\Header\dsutil.h"

#ifndef	__MUSIC_H__
#define	__MUSIC_H__
//====================================================================
//			Music クラス
//--------------------------------------------------------------------
//	処理内容 : 音声処理
//	ﾌｧｲﾙ名	 : Music.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================

class Music{
public:
	HRESULT hr;
	IDirectMusicSegment8*		g_pSegment;
//	WCHAR						wstrBgmFileName[MAX_PATH] = L"Bgms/suruga.wav";
	WCHAR						wstrFileName[MAX_PATH];
	MUSIC_TIME					g_SegLength;
	IDirectMusicSegmentState8*	g_pSegmentState;
	IDirectMusicSegmentState*	pss;
	Music(WCHAR wstrFileName[MAX_PATH], bool loop);
	void play(bool bgm);
	void play(int intro);
	void stop();
	bool isPlaying();		//再生中の判定
	~Music();
};


//====================================================================
//			Sound クラス
//--------------------------------------------------------------------
//	処理内容 : 音声処理
//	ﾌｧｲﾙ名	 : Music.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================

class Sound{
public:
	HRESULT hr;
	LPDIRECTSOUNDBUFFER8 pDSData;
	LPDIRECTSOUND3DBUFFER8 pDS3DData;
	LONG dataVolume;
	LONG dataPan;
	LONG dataFrequency;
	CWaveFile WaveFile;
	DWORD nowPoint;				//演奏位置
	ifstream fi;				//ファイル入力
	ofstream fo;				//ファイル出力
	char fileChar[100];
	bool playOn;
	int introLength;						//イントロ
	Sound(LPSTR pName, LPDIRECTSOUNDBUFFER8 &pDSData, bool loop, bool arc);
	Sound(LPSTR pName, LPSTR pIntroName, LPDIRECTSOUNDBUFFER8 &pDSData, bool loop, bool arc);
	void buffer();
	void play(bool bgm);
	void play(double x, double y, double z, double moveX, double moveY, double moveZ, bool bgm);
	bool isPlaying();		//再生中の判定
	void loop();		//ループ処理
	void stop();
	void resetstop();
	~Sound();
};


//====================================================================
//			EffectSound クラス
//--------------------------------------------------------------------
//	処理内容 : 音声処理
//	ﾌｧｲﾙ名	 : Music.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================

class EffectSound{
public:
	HRESULT hr;
	LPDIRECTSOUNDBUFFER8 pDSData[16];
	LPDIRECTSOUND3DBUFFER8 pDS3DData[16];
	DSBUFFERDESC dsbdesc; 
	LONG dataVolume;
	LONG dataPan;
	LONG dataFrequency;
	CWaveFile WaveFile;
	DWORD nowPoint;				//演奏位置
	ifstream fi;				//ファイル入力
	ofstream fo;				//ファイル出力
	char fileChar[100];
	bool playOn;
	EffectSound(LPSTR pName, bool loop);
	void play(bool bgm);
	void play(double x, double y, double z, double moveX, double moveY, double moveZ, bool bgm);
	bool isPlaying();		//再生中の判定
	bool isPlaying(LPDIRECTSOUNDBUFFER8 &pDSData);		//再生中の判定
	void stop();
	void resetstop();
	~EffectSound();
};


//====================================================================
//			実体なし(外部で宣言されている)
//====================================================================
extern IDirectMusicPerformance8*	g_pPerformance;
extern IDirectMusicAudioPath8*		g_pDefAudioPath;
extern IDirectMusicLoader8*			g_pLoader;
extern CHAR							strPath[MAX_PATH];
extern WCHAR						wstrSearchPath[MAX_PATH];
extern LPDIRECTSOUND8				pDirectSound;
extern LPDIRECTSOUNDBUFFER			pDirectSoundBuffer; // プライマリ・バッファはIDirectSoundBufferインターフェイスを使う
extern LPDIRECTSOUNDBUFFER8			pDSData[255];
extern LPDIRECTSOUNDBUFFER8			pDSDatas;
extern bool arc;
extern bool DSOUND;
extern double listenerX;	//リスナーｘ座標
extern double listenerY;	//リスナーｙ座標
extern double listenerZ;	//リスナーｚ座標
extern LPDIRECTSOUND3DLISTENER8 pDSListener;
extern int loopNum;
extern int SENum;
extern int totalSENum;





#endif

//====================================================================
