#pragma	once

#include	"..\Header\Stage.h"
#include	"..\Header\CharaGraphic.h"

#ifndef	__SPHERE_H__
#define	__SPHERE_H__
//難易度
extern int difficulty;
//一貫した難易度
extern byte consistentDifficulty;
//独りプレイ
extern bool solitaryOn;
//ステータス上限
extern bool statusLimit;
//エンディングの経験
extern bool endingExperience;
//クリアした最高難易度
extern byte difficultyEndMax;
//独りプレイクリア最高難易度
extern byte solitaryEndMax;
//果し合い難易度
extern int duelDifficulty;
//果し合い状態
extern bool duelOn;
//システム時間
extern int systemTime;
//攻撃バランス
extern int attackBalance;
//防御バランス
extern int guardBalance;
//堅さバランス
extern int hardnessBalance;
//必殺技習得
extern bool specialLearning;
//攻撃バランス
extern int duelAttackBalance;
//防御バランス
extern int duelGuardBalance;
//堅さバランス
extern int duelHardnessBalance;
//====================================================================
//			Sphere クラス
//--------------------------------------------------------------------
//	処理内容 : 様々な効果範囲を表す基本クラス
//	ﾌｧｲﾙ名	 : Check.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================

class Sphere{
public:
	HBRUSH hbrush;
	HPEN hpen;
	Status *status;						//発生させたキャラのステータスクラス
	AttackStatus *ats;					//攻撃情報取得
	WeaponStatus *wes;					//武器情報取得
	int size;							//キャラ配列の大きさ
	int rnd;							//乱数
	ofstream fo;				//ファイル出力
	double gapx, gapy, gapz;			//基点座標へのズレ
	double x, y, z;						//基点座標、順ヒット逆ヒット
	double width, depth, height;			//幅、奥行き、高さ、順ヒット逆ヒット
//	CText2D m_Text;			//テキスト
	Sphere(
	);
	bool virtual Check(
		Status *status
	) = 0;
	bool virtual Move(
	) = 0;
	bool virtual Draw(
		HDC hdcSurface
	) = 0;
	bool virtual TransDraw(
		HDC hdcSurface
	) = 0;
	~Sphere();
//	int test;
};

//====================================================================
//			HitSphere クラス
//--------------------------------------------------------------------
//	処理内容 : 当たり判定
//	ﾌｧｲﾙ名	 : Check.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================
class HitSphere : public Sphere{
public:
	double xord, xopp;						//基点座標、順ヒット逆ヒット
	double widthord, widthopp;			//幅、奥行き、高さ、順ヒット逆ヒット
	int hitType;
	int attackType;
	int direc;				//キャラの向き 0:左、1:右
	int count;					//カウント
	double damagePoint;		//ダメージの値
	vector<Status*> hitToStatus;	//誰への当たりか
	HitSphere(
		Status *status
	);
	bool Check(
		Status *status
	);
	bool Move(
	);
	void Damage(
		Status *status
	);
	void HitInit(		//当たり状態初期化
		Status *status
	);
	void BlastInit(		//爆風状態初期化
		Status *status
	);
	bool Draw(
		HDC hdcSurface
	);
	bool TransDraw(
		HDC hdcSurface
	);
	void Text(
		CText2D &m_Text			//テキスト
	);
	~HitSphere();
};

//====================================================================
//			DamageChara クラス
//--------------------------------------------------------------------
//	処理内容 : ダメージの値を表示
//	ﾌｧｲﾙ名	 : Check.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================
class DamageChara : public Sphere{
public:
	int damagePoint;	//ダメージの値
	HDC hdcDamage;				//画像のデバイス
	HDC hdcDamageMask;				//マスク画像のデバイス
	BITMAP damagebmp;			//画像データ構造体
	int rize;				//表示の上昇
	bool deleteCall;		//削除要求
	DamageChara(
		Status *status,
		HDC &hdcDamage,				//画像のデバイス
		HDC &hdcDamageMask,				//マスク画像のデバイス
		BITMAP &damagebmp			//画像データ構造体
	);
	bool Check(
		Status *status
	);
	bool Move(			//領域移動
	);
	bool Draw(
		HDC hdcSurface
	);
	bool TransDraw(
		HDC hdcSurface
	);
	void Text(
		CText2D &m_Text			//テキスト
	);
	~DamageChara();
};

//====================================================================
//			FinishSphere クラス
//--------------------------------------------------------------------
//	処理内容 : フィニッシュ攻撃出現領域
//	ﾌｧｲﾙ名	 : Check.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================
class FinishSphere : public Sphere{
public:
	FinishSphere(
		Status *status
	);
	bool Check(
		Status *status
	);
	bool Move(
	);
	bool Draw(
		HDC hdcSurface
	);
	bool TransDraw(
		HDC hdcSurface
	);
};

//====================================================================
//			GuardSphere クラス
//--------------------------------------------------------------------
//	処理内容 : 防御出現領域
//	ﾌｧｲﾙ名	 : Check.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================
class GuardSphere : public Sphere{
public:
	double xord, xopp;						//基点座標、順ヒット逆ヒット
	double widthord, widthopp;			//幅、奥行き、高さ、順ヒット逆ヒット
	double guardPoint;		//ガードの値
	double guardMax;		//ガードの最大値
	double guardDecrease;	//ガード減少値
	double guard;
	int attackType;
	int direc;				//キャラの向き 0:左、1:右
	int count;					//カウント
	GuardSphere(
		Status *status,		//自身の情報
		int guardCount
	);
	bool Check(
		Status *status		//相手の情報
	);
	void Guard(			//ガード可能かどうかの計算
		Status *status		//相手の情報
	);
	void StoneGuard(			//ストーンガード可能かどうかの計算
		Status *status		//相手の情報
	);
	bool Move(
	);
	bool Draw(
		HDC hdcSurface
	);
	bool TransDraw(
		HDC hdcSurface
	);
	void Text(
		CText2D &m_Text			//テキスト
	);
};

//====================================================================
//			BaseSphere クラス
//--------------------------------------------------------------------
//	処理内容 : 土台として乗れる状態領域
//	ﾌｧｲﾙ名	 : Check.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================
class BaseSphere : public Sphere{
public:
	vector<Status*> holdStatus;		//乗り上げ相手情報
	double gapHoldx, gapHoldy, gapHoldz;		//持ち上げられ状態の座標のズレ
	BaseSphere(
		Status *status
	);
	bool Check(
		Status *status
	);
	bool Move(
	);
	bool Draw(
		HDC hdcSurface
	);
	bool TransDraw(
		HDC hdcSurface
	);
	void Text(
		CText2D &m_Text			//テキスト
	);
	~BaseSphere(
	);
};


//====================================================================
//			HoldSphere クラス
//--------------------------------------------------------------------
//	処理内容 : 持ち上げ状態領域
//	ﾌｧｲﾙ名	 : Check.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================
class HoldSphere : public Sphere{
public:
	Status *holdStatus;		//持ち上げ相手情報
	double gapzTop, gapzMiddle, gapzBottom, gapzCup;			//基点座標へのズレ
	double x, y, zTop, zMiddle, zBottom, zCup;						//基点座標、順ヒット逆ヒット
	double heightTop, heightMiddle, heightBottom, heightCup;			//幅、奥行き、高さ、順ヒット逆ヒット
	double gapHoldx, gapHoldy, gapHoldz;		//持ち上げられ状態の座標のズレ
//	BaseSphere *holdBsp;
	bool initOn;			//初期化命令
	bool bspOn;				//土台乗り判定
	HoldSphere(
		Status *status
	);
	bool Check(
		Status *status
	);
	bool Check(
		Status *status,
		HoldSphere *dsp,			//持ち上げられ判定
		vector<HitSphere*> sph,
		BaseSphere *bsp
	);
/*	bool MoveCheck(
		Status *status,
		BaseSphere *bsp
	);
*/	void State(
	);
	bool Move(
	);
	bool Draw(
		HDC hdcSurface
	);
	bool TransDraw(
		HDC hdcSurface
	);
	void Text(
		CText2D &m_Text			//テキスト
	);
	~HoldSphere(
	);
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
//味方同士の当たり判定
extern bool partyHit;
//敵同士の当たり判定
extern bool enemyHit;
//難易度
extern int difficulty;
//果し合い味方同士の当たり判定
extern bool duelPartyHit;
extern int loopNum;
//====================================================================
	
#endif
