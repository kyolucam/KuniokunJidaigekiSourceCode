//====================================================================
//			CScreen クラス
//--------------------------------------------------------------------
//	処理内容 : 画面を操作するクラスの定義
//	ﾌｧｲﾙ名	 : Screen.h
//	作成者	 : Copyright(C) 2003 ※※ ※※
//====================================================================


#pragma	once

//#include	"..\Header\Charactor.h"
#include	"..\Header\COMAction.h"
//#include	"..\Header\Music.h"

#ifndef	__ETC_H__
#define	__ETC_H__


//====================================================================
//			ヘッダファイルのインクルード
//====================================================================
#include <set>
#include <vector>        // クラス vector を利用
#include <valarray>
#include <mbstring.h>

//====================================================================
//			Etc クラスの定義
//====================================================================
class Etc{
public:
	void StringPass(
		string &thisStr,
		int &pass1
	);
	string SpecialName(
		int specialNum
	);
	string SpecialCommand(
		int specialNum
	);
	string KeyString(int keyNum, byte state);
};



//====================================================================
//			Keyinput クラスの定義
//====================================================================
class Keyinput{
public:
	int JoystickCount;
/*	int kbLeft;		bool kbLeftPush;	bool kbLeftPull;
	int kbRight;	bool kbRightPush;	bool kbRightPull;
	int kbUp;		bool kbUpPush;		bool kbUpPull;
	int kbDown;		bool kbDownPush;	bool kbDownPull;
	int kbA;		bool kbAPush;		bool kbAPull;
	int kbS;		bool kbSPush;		bool kbSPull;
	int kbW;		bool kbWPush;		bool kbWPull;
	int kbZ;		bool kbZPush;		bool kbZPull;
	int kbF;		bool kbFPush;		bool kbFPull;
	int kbG;		bool kbGPush;		bool kbGPull;
	int kbK;		bool kbKPush;		bool kbKPull;
	int kbL;		bool kbLPush;		bool kbLPull;
	int kbF1;		bool kbF1Push;		bool kbF1Pull;
	int kbF2;		bool kbF2Push;		bool kbF2Pull;
	int kbF3;		bool kbF3Push;		bool kbF3Pull;
	int kbF4;		bool kbF4Push;		bool kbF4Pull;
	int kbF5;		bool kbF5Push;		bool kbF5Pull;
	int kbF6;		bool kbF6Push;		bool kbF6Pull;
	int kbF7;		bool kbF7Push;		bool kbF7Pull;
	int kbF8;		bool kbF8Push;		bool kbF8Pull;
	int kbF9;		bool kbF9Push;		bool kbF9Pull;
	int kbF10;		bool kbF10Push;		bool kbF10Pull;
	int kbF11;		bool kbF11Push;		bool kbF11Pull;
	int kbF12;		bool kbF12Push;		bool kbF12Pull;
*/	vector<int> kb;		vector<bool> kbPush;		vector<bool> kbPull;
	int *jbLeft;	bool *jbLeftPush;	bool *jbLeftPull;
	int *jbRight;	bool *jbRightPush;	bool *jbRightPull;
	int *jbUp;		bool *jbUpPush;		bool *jbUpPull;
	int *jbDown;	bool *jbDownPush;	bool *jbDownPull;
	int *jbB0;		bool *jbB0Push;		bool *jbB0Pull;
	int *jbB1;		bool *jbB1Push;		bool *jbB1Pull;
	int *jbB2;		bool *jbB2Push;		bool *jbB2Pull;
	int *jbB3;		bool *jbB3Push;		bool *jbB3Pull;
	int *jbB4;		bool *jbB4Push;		bool *jbB4Pull;
	int *jbB5;		bool *jbB5Push;		bool *jbB5Pull;
	int *jbB6;		bool *jbB6Push;		bool *jbB6Pull;
	int *jbB7;		bool *jbB7Push;		bool *jbB7Pull;
	int *jbB8;		bool *jbB8Push;		bool *jbB8Pull;
	int *jbB9;		bool *jbB9Push;		bool *jbB9Pull;
	int *jbB10;		bool *jbB10Push;	bool *jbB10Pull;
	int *jbB11;		bool *jbB11Push;	bool *jbB11Pull;
	int *jbB12;		bool *jbB12Push;	bool *jbB12Pull;
	int *jbB13;		bool *jbB13Push;	bool *jbB13Pull;
	int *jbB14;		bool *jbB14Push;	bool *jbB14Pull;
	int *jbB15;		bool *jbB15Push;	bool *jbB15Pull;
	Keyinput(int JoystickCount);
	void keyCheck(string keyName, int i);
	void keyCheck(string keyName);
	void keyCheck(int keyNum);
	void keyClear();
};



//====================================================================
//			実体なし(外部で宣言されている)
//====================================================================
extern EffectSound				*sound[255];
extern vector<EffectSound*>		speechSound;
extern vector<EffectSound*>		eventSound;
extern vector<EffectSound*>		techteiSound;
extern Sound				*sounds[255];
extern LPDIRECTSOUNDBUFFER8	pDSDatas;


#endif


//====================================================================
