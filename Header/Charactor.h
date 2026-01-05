//====================================================================
//			Chara クラス
//--------------------------------------------------------------------
//	処理内容 : 背景・キャラクター等の処理の抽象クラス
//	ﾌｧｲﾙ名	 : Charactor.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================
#include	"..\Header\CharaGraphic.h"
#include	"..\Header\Check.h"
#include	"..\Header\Music.h"

#ifndef	__CHARACTOR_H__
#define	__CHARACTOR_H__

class Chara{
protected:
//	int chara;  			//キャラの識別
	int family; 			//一家の識別
public:
	HBRUSH hbrush;
	HPEN hpen;
	HDC hdcColoredFace;			//色加工された完成品顔画像のデバイス
	HDC hdcFaceMask;			//色加工された完成品顔マスク画像のデバイス
	HDC hdcColoredFollowerFace;			//色加工された完成品顔画像のデバイス
	HDC hdcFollowerFaceMask;			//色加工された完成品顔マスク画像のデバイス
	HDC hdcColoredBody;			//色加工された完成品体画像のデバイス
	HDC hdcBodyMask;			//色加工された完成品体マスク画像のデバイス
	HDC hdcColoredGirlFace;			//色加工された完成品女子顔画像のデバイス
	HDC hdcGirlFaceMask;			//色加工された完成品女子顔マスク画像のデバイス
	BITMAP bodybmp, facebmp, followerfacebmp, girlfacebmp, consumbmp, damagebmp;	//画像データ構造体
	HDC hdcFaceLeftturn1;
	HDC hdcFaceLeftturn1Mask;
	BITMAP faceleftturn1bmp;
	HDC hdcFaceLeftturn2;
	HDC hdcFaceLeftturn2Mask;
	BITMAP faceleftturn2bmp;
	HDC hdcFaceLeftturn3;
	HDC hdcFaceLeftturn3Mask;
	BITMAP faceleftturn3bmp;
	HDC hdcFollowerFaceLeftturn1;
	HDC hdcFollowerFaceLeftturn1Mask;
	BITMAP followerfaceleftturn1bmp;
	HDC hdcFollowerFaceLeftturn2;
	HDC hdcFollowerFaceLeftturn2Mask;
	BITMAP followerfaceleftturn2bmp;
	HDC hdcFollowerFaceLeftturn3;
	HDC hdcFollowerFaceLeftturn3Mask;
	BITMAP followerfaceleftturn3bmp;
	string str;
	Status *status;
	int faceWidth, faceHeight;		//使用する顔画像の幅、高さ
	int faceWidth2, faceHeight2;		//使用する顔画像の幅、高さ
	int bodyWidth, bodyHeight;		//使用する体画像の幅、高さ
	int bodyWidth2, bodyHeight2;		//使用する体画像の幅、高さ
	int facePosx, facePosy;			//使用する顔画像の開始点
	int facePosx2, facePosy2;			//使用する顔画像の開始点
	int bodyPosx, bodyPosy;			//使用する体画像の開始点
	int bodyPosx2, bodyPosy2;			//使用する体画像の開始点
	int faceGapx, faceGapy, faceGapz;			//使用する顔画像のずれ
	int faceGapx2, faceGapy2;			//使用する顔画像のずれ
	int bodyGapx, bodyGapy, bodyGapz;			//使用する体画像のずれ
	int bodyGapx2, bodyGapy2;			//使用する体画像のずれ
	int waterfh, waterbh;		//水面の高さによる描画カット
	int waterfh2, waterbh2;		//水面の高さによる描画カット
	int defaultBodyPosx;			//使用する体画像の初期開始点
	byte faceNum;			//使用する顔画像
	RGBQUAD rgb[256];
	Inputconvert *inpc;			//入力値クラス
	vector<HitSphere*> sph;		//当たり判定
	vector<DamageChara*> dac;	//ダメージ数値
	vector<GuardSphere*> gsp;	//ガード判定
	FinishSphere *fsp;			//フィニッシュ攻撃発生領域
	HoldSphere *dsp;			//持ち上げられ判定
	BaseSphere *bsp;
//	CText2D m_Text;			//テキスト
	Chara();
	void virtual State(
	) = 0;
	void virtual CoinCheck(
		Status *status
	) = 0;
	void virtual Aria(		//キャラの領域変化
	) = 0;
	void virtual Move(
	) = 0;
	void virtual TopographyRegu(
	) = 0;
	void virtual AreachangeReset(		//エリアチェンジの再配置時等に状態をリセットする
		int topographyWidth,
		int topographyDepth
	) = 0;
	void virtual ShopReset(		//ショップ入店時の再配置時等に状態をリセットする
		int topographyWidth,
		int topographyDepth
	) = 0;
	void virtual GameModeReset(		//ゲームモード時に状態をリセットする
	) = 0;
	int virtual SelectGraphic(
	) = 0;
	void virtual Count( 	//カウント進める
	) = 0;
	void virtual Text(
		CText2D &m_Text			//テキスト
	) = 0;
	void virtual NowAccelType(
		int accelType,
		int accelCount,
		int influence
	) = 0;
	void virtual Draw(
		HDC hdcSurface
	) = 0;
	void virtual TransDraw(
		HDC hdcSurface
	) = 0;
	void virtual DrawAria(
		HDC hdcSurface
	) = 0;
	void virtual BarDraw(
		HDC hdcSurface,
		int indicationX		//体力気力、所持金表示位置
	) = 0;
	void virtual BarTransDraw(
		HDC hdcSurface,
		int indicationX		//体力気力、所持金表示位置
	) = 0;
	void virtual Recieve(
		HDC &hdcColoredConsum,		//画像のデバイス
		HDC &hdcColoredOverConsum,		//画像のデバイス
		BITMAP &consumbmp,			//画像データ構造体
		HDC &hdcDamage,				//画像のデバイス
		HDC &hdcDamageMask,				//画像のデバイス
		BITMAP &damagebmp			//画像データ構造体
	) = 0;
	void virtual PaletteChange(
	) = 0;
	~Chara();
};

//====================================================================
//			Human クラス
//--------------------------------------------------------------------
//	処理内容 : キャラクター処理
//====================================================================

class Human : public Chara{
public:
	HDC hdcColoredConsum;		//色加工された完成品体力気力バー画像のデバイス
	HDC hdcColoredOverConsum;		//色加工された完成品超過体力気力バー画像のデバイス
	HDC hdcDamage;				//ダメージ値グラフィックのデバイス
	HDC hdcDamageMask;				//ダメージ値グラフィックマスクのデバイス
	int scrfX, scrfX2, scrbX, scrbX2;
	int scrfY, scrfY2, scrbY, scrbY2;
	double aStatus;
	double jStatus;
	double topographyZ;		//地形情報
	double coinMoveZ;				//コインのz座標移動
	double coinZ;				//コインのz座標
	double coinMoveZ2;				//コインのz座標移動
	double coinZ2;				//コインのz座標
	double coinMoveZ3;				//コインのz座標移動
	double coinZ3;				//コインのz座標
	int getUpCount;			//起き上がりカウント
	int nextExperience;			//次の経験値
	double screenX;
	vector<int> effectGapX, effectGapY;
	vector<int> effectPosX, effectPosY, effectWidth, effectHeight;
	vector<byte> ClothesColor;			//服色
	vector<byte> SkinColor;			//肌色
	vector<byte> LineColor;			//線色
	vector<byte> EyeColor;			//目色
	vector<byte> specialLearn;
	Human(
		HDC &hdcSurface,
		HDC &hdcColoredFace,		//色加工された完成品顔画像のデバイス
		HDC &hdcFaceMask,		//色加工された完成品顔マスク画像のデバイス
		HDC &hdcColoredFollowerFace,		//色加工された完成品手下顔画像のデバイス
		HDC &hdcFollowerFaceMask,		//色加工された完成品手下顔マスク画像のデバイス
		HDC &hdcColoredBody,		//色加工された完成品体画像のデバイス
		HDC &hdcBodyMask,		//色加工された完成品体マスク画像のデバイス
		BITMAP &facebmp,			//顔画像データ構造体
		BITMAP &followerfacebmp,			//顔画像データ構造体
		BITMAP &bodybmp,			//体画像データ構造体
		HDC &hdcFaceLeftturn1,
		HDC &hdcFaceLeftturn1Mask,
		BITMAP &faceleftturn1bmp,
		HDC &hdcFaceLeftturn2,
		HDC &hdcFaceLeftturn2Mask,
		BITMAP &faceleftturn2bmp,
		HDC &hdcFaceLeftturn3,
		HDC &hdcFaceLeftturn3Mask,
		BITMAP &faceleftturn3bmp,
		HDC &hdcFollowerFaceLeftturn1,
		HDC &hdcFollowerFaceLeftturn1Mask,
		BITMAP &followerfaceleftturn1bmp,
		HDC &hdcFollowerFaceLeftturn2,
		HDC &hdcFollowerFaceLeftturn2Mask,
		BITMAP &followerfaceleftturn2bmp,
		HDC &hdcFollowerFaceLeftturn3,
		HDC &hdcFollowerFaceLeftturn3Mask,
		BITMAP &followerfaceleftturn3bmp,
		string &charaName,		//キャラの名前
		Inputconvert *inpc,		//入力値クラス
		int player,  			//プレイヤーの識別
		int party,				//ＮＰＣ含めた味方全員
		int COMdata,  			//ＣＰＵ思考の識別
		int face,	 			//顔の識別
		bool facetype,			//顔タイプ判定
		int chaNum,	 			//キャラ番号
		bool boss,				//ボスキャラ判定
		int money,				//所持金
		double x,				//キャラのx座標
		double y,				//キャラのy座標
		double z,				//キャラのz座標
		double topographyZ,		//地形情報
		int direc,				//キャラの向き 0:左、1:右
		int pStatus,			//キャラのパンチ力
		int kStatus,			//キャラのキック力
		int wStatus,			//キャラの武器力
		int tStatus,			//キャラの投げ
		int aStatus,			//キャラの素早さ
		int jStatus,			//キャラのばね
		int gStatus,			//キャラの防御力
		int hStatus,			//キャラの打たれ強さ
		int eStatus,			//キャラの気力
		int eMStatus,			//キャラの気力上限
		int sStatus,			//キャラの体力
		int sMStatus,			//キャラの体力上限
		vector<byte> SpecialData,			//使える必殺技
		vector<byte> &ClothesColor,			//服色
		vector<byte> &SkinColor,			//肌色
		vector<byte> &LineColor,			//線色
		vector<byte> &EyeColor,			//目色
		short barPos				//体力気力バーの位置
	);
	void State(		//状態変化
	);
	void HitInit(	//当たり判定初期化
		hitType
	);
	void AttackInit(	//攻撃状態初期化
		attackType
	);
	void MovestateInit(		//移動状態初期化
		movestate
	);
	void CoinCheck(		//コイン処理
		Status *status
	);
	void Aria(		//キャラの領域変化
	);
	void Move(		//座標変化
	);
	void TopographyRegu(
	);
	void AreachangeReset(		//エリアチェンジの再配置時等に状態をリセットする
		int topographyWidth,
		int topographyDepth
	);
	void ShopReset(		//ショップ入店時の再配置時等に状態をリセットする
		int topographyWidth,
		int topographyDepth
	);
	void GameModeReset(		//ゲームモード時に状態をリセットする
	);
	int SelectGraphic( 	//使用画像選択
	);
	void Count( 	//カウント進める
	);
	int GraphicSet( 	//画像セット
		int gType
	);
	void Text(
		CText2D &m_Text			//テキスト
	);
	void Text(
		char &s
	);
	void NowAccelType(
		int accelType,
		int accelCount,
		int influence
	);
	void Draw(
		HDC hdcSurface
	);
	void TransDraw(
		HDC hdcSurface
	);
	void DrawAria(
		HDC hdcSurface
	);
	void BarDraw(
		HDC hdcSurface,
		int indicationX		//体力気力、所持金表示位置
	);
	void BarTransDraw(
		HDC hdcSurface,
		int indicationX		//体力気力、所持金表示位置
	);
	void Recieve(
		HDC &hdcColoredConsum,		//画像のデバイス
		HDC &hdcColoredOverConsum,		//画像のデバイス
		BITMAP &consumbmp,			//画像データ構造体
		HDC &hdcDamage,				//画像のデバイス
		HDC &hdcDamageMask,				//画像のデバイス
		BITMAP &damagebmp			//画像データ構造体
	);
	void PaletteChange(
	);
	~Human();
};

//====================================================================
//			Back クラス
//--------------------------------------------------------------------
//	処理内容 : 背景処理
//====================================================================
class Back : public Chara{
public:
	HDC hdcBack;			//背景画像のデバイス
	HDC hdcBackMask;			//背景マスク画像のデバイス
	BITMAP backbmp;			//背景画像データ構造体
	int screenX;
	int screenY;
	Back(
		HDC &hdcSurface,
		HDC &hdcBack,		//色加工された完成品背景画像のデバイス
		HDC &hdcBackMask,		//色加工された完成品マスク背景画像のデバイス
		BITMAP &backbmp,		//背景画像データ構造体
		int chara,  			//キャラの識別
		short graphicX,			//使用画像のｘ座標
		short graphicY,			//使用画像のｙ座標
		short graphicWidth,		//使用画像の幅
		short graphicHeight,		//使用画像の高さ
		short objectType,			//キャラのタイプ
		double x,				//キャラのx座標
		double y,				//キャラのy座標
		double z,				//キャラのz座標
		double width,			//キャラの幅
		double depth,			//キャラの奥行き
		double height			//キャラの高さ
	);
	Back(
		HDC &hdcSurface,
		HDC &hdcBack,		//色加工された完成品背景画像のデバイス
		HDC &hdcBackMask,		//色加工された完成品マスク背景画像のデバイス
		BITMAP &backbmp,		//背景画像データ構造体
		int chara,  			//キャラの識別
		short moveObject,				//移動オブジェクト
		short moveObjectGraphic,				//使用画像
		double x,				//キャラのx座標
		double y,				//キャラのy座標
		double z,				//キャラのz座標
		short width,				//キャラの幅
		short depth,				//キャラの奥行き
		short height,				//キャラの高さ
		vector<short> attribute		//キャラの属性
	);
	void State(		//状態変化
	);
	void CoinCheck(		//コイン処理
		Status *status
	);
	void Aria(		//キャラの領域変化
	);
	void Move(
	);
	void TopographyRegu(
	);
	void AreachangeReset(		//エリアチェンジの再配置時等に状態をリセットする
		int topographyWidth,
		int topographyDepth
	);
	void ShopReset(		//ショップ入店時の再配置時等に状態をリセットする
		int topographyWidth,
		int topographyDepth
	);
	void GameModeReset(		//ゲームモード時に状態をリセットする
	);
	int SelectGraphic(
	);
	void Count( 	//カウント進める
	);
	void Text(
		CText2D &m_Text			//テキスト
	);
	void NowAccelType(
		int accelType,
		int accelCount,
		int influence
	);
	void Draw(
		HDC hdcSurface
	);
	void TransDraw(
		HDC hdcSurface
	);
	void DrawAria(
		HDC hdcSurface
	);
	void BarDraw(
		HDC hdcSurface,
		int indicationX		//体力気力、所持金表示位置
	);
	void BarTransDraw(
		HDC hdcSurface,
		int indicationX		//体力気力、所持金表示位置
	);
	void GraphicGet(
		HDC hdcBack,		//色加工された完成品背景画像のデバイス
		BITMAP backbmp		//背景画像データ構造体
	);
	void Recieve(
		HDC &hdcColoredConsum,		//画像のデバイス
		HDC &hdcColoredOverConsum,		//画像のデバイス
		BITMAP &consumbmp,			//画像データ構造体
		HDC &hdcDamage,				//画像のデバイス
		HDC &hdcDamageMask,				//画像のデバイス
		BITMAP &damagebmp			//画像データ構造体
	);
	void PaletteChange(
	);
	~Back(
	);
	int graphicX;			//使用画像のｘ座標
	int graphicY;			//使用画像のｙ座標
	int graphicWidth;		//使用画像の幅
	int graphicHeight;		//使用画像の高さ
	int accelCount;			//水流カウント
	int aniCount;			//アニメカウント
	int accelPoint;
};

//====================================================================
//			Weapon クラス
//--------------------------------------------------------------------
//	処理内容 : 武器処理
//====================================================================
class Weapon : public Chara{
public:
	HDC hdcCompleteWeapon;				//武器画像のデバイス
	HDC hdcWeaponMask;				//武器マスク画像のデバイス
	HDC hdcWeaponBlack;				//武器ブラック画像のデバイス
	BITMAP weaponbmp;			//武器画像データ構造体
	int weaponWidth, weaponHeight;		//使用する武器画像の幅、高さ
	int weaponPosx, weaponPosy;			//使用する武器画像の開始点
	int weaponGapx, weaponGapy;			//使用する武器画像のずれ
	int weaponWidth2, weaponHeight2;		//使用する第二武器画像の幅、高さ
	int weaponPosx2, weaponPosy2;			//使用する第二武器画像の開始点
	int weaponGapx2, weaponGapy2;			//使用する第二武器画像のずれ
	int wpx,wpy,wwd,wht;				//回転処理の一時置き
	byte rollCount;				//転がりの回転カウント
	double screenX;
	vector<int> effectGapX, effectGapY;
	vector<int> effectPosX, effectPosY, effectWidth, effectHeight;
	Weapon(
		HDC &hdcSurface,
		HDC &hdcCompleteWeapon,			//色加工された完成品武器画像のデバイス
		HDC &hdcWeaponMask,			//色加工された完成品武器マスク画像のデバイス
		HDC &hdcWeaponBlack,				//武器ブラック画像のデバイス
		BITMAP &weaponbmp,		//武器画像データ構造体
		int chara,  			//キャラの識別
		int weaponType,	 		//武器種類の識別
		double x,				//キャラのx座標
		double y,				//キャラのy座標
		double z,				//キャラのz座標
		double topographyZ,		//地形情報
		int direc				//キャラの向き 0:左、1:右
	);
	void State(		//状態変化
	);
	void HitInit(	//当たり判定初期化
		hitType
	);
	void CoinCheck(		//コイン処理
		Status *status
	);
	void Aria(		//キャラの領域変化
	);
	void Move(
	);
	void TopographyRegu(
	);
	void AreachangeReset(		//エリアチェンジの再配置時等に状態をリセットする
		int topographyWidth,
		int topographyDepth
	);
	void ShopReset(		//ショップ入店時の再配置時等に状態をリセットする
		int topographyWidth,
		int topographyDepth
	);
	void GameModeReset(		//ゲームモード時に状態をリセットする
	);
	int SelectGraphic(
	);
	void Count( 	//カウント進める
	);
	void Text(
		CText2D &m_Text			//テキスト
	);
	void NowAccelType(
		int accelType,
		int accelCount,
		int influence
	);
	void Draw(
		HDC hdcSurface
	);
	void TransDraw(
		HDC hdcSurface
	);
	void DrawAria(
		HDC hdcSurface
	);
	void BarDraw(
		HDC hdcSurface,
		int indicationX		//体力気力、所持金表示位置
	);
	void BarTransDraw(
		HDC hdcSurface,
		int indicationX		//体力気力、所持金表示位置
	);
	void Recieve(
		HDC &hdcColoredConsum,		//画像のデバイス
		HDC &hdcColoredOverConsum,		//画像のデバイス
		BITMAP &consumbmp,			//画像データ構造体
		HDC &hdcDamage,				//画像のデバイス
		HDC &hdcDamageMask,				//画像のデバイス
		BITMAP &damagebmp			//画像データ構造体
	);
	void PaletteChange(
	);
	~Weapon();
};

//====================================================================
//			NeutralHuman クラス
//--------------------------------------------------------------------
//	処理内容 : 中立キャラ
//====================================================================

class NeutralHuman : public Chara{
public:
	int scrfX, scrfX2, scrbX, scrbX2;
	int scrfY, scrfY2, scrbY, scrbY2;
	double waterfh2, waterbh2;		//水面の高さによる描画カット
	double aStatus;
	double jStatus;
	double topographyZ;		//地形情報
	double screenX;
	vector<byte> ClothesColor;			//服色
	vector<byte> SkinColor;			//肌色
	vector<byte> LineColor;			//線色
	vector<byte> EyeColor;			//目色
	NeutralHuman(
		HDC &hdcSurface,
		HDC &hdcColoredFace,		//色加工された完成品顔画像のデバイス
		HDC &hdcFaceMask,		//色加工された完成品顔マスク画像のデバイス
		HDC &hdcColoredGirlFace,	//色加工された完成品女子顔画像のデバイス
		HDC &hdcGirlFaceMask,		//色加工された完成品顔マスク画像のデバイス
		HDC &hdcColoredBody,		//色加工された完成品体画像のデバイス
		HDC &hdcBodyMask,		//色加工された完成品体マスク画像のデバイス
		BITMAP &facebmp,			//顔画像データ構造体
		BITMAP &girlfacebmp,		//女子顔画像データ構造体
		BITMAP &bodybmp,			//体画像データ構造体
		HDC &hdcFaceLeftturn1,
		HDC &hdcFaceLeftturn1Mask,
		BITMAP &faceleftturn1bmp,
		HDC &hdcFaceLeftturn2,
		HDC &hdcFaceLeftturn2Mask,
		BITMAP &faceleftturn2bmp,
		HDC &hdcFaceLeftturn3,
		HDC &hdcFaceLeftturn3Mask,
		BITMAP &faceleftturn3bmp,
		string &charaName,		//キャラの名前
		int face,	 			//顔の識別
		int chara,	 			//キャラタイプ識別
		int chaNum,	 			//キャラ番号
		double x,				//キャラのx座標
		double y,				//キャラのy座標
		double z,				//キャラのz座標
		double topographyZ,		//地形情報
		vector<byte> &ClothesColor,			//服色
		vector<byte> &SkinColor,			//肌色
		vector<byte> &LineColor,			//線色
		vector<byte> &EyeColor,			//目色
		int direc				//キャラの向き 0:左、1:右
	);
	void State(		//状態変化
	);
	void HitInit(	//当たり判定初期化
		hitType
	);
	void AttackInit(	//攻撃状態初期化
		attackType
	);
	void MovestateInit(		//移動状態初期化
		movestate
	);
	void CoinCheck(		//コイン処理
		Status *status
	);
	void Aria(		//キャラの領域変化
	);
	void Move(		//座標変化
	);
	void TopographyRegu(
	);
	void AreachangeReset(		//エリアチェンジの再配置時等に状態をリセットする
		int topographyWidth,
		int topographyDepth
	);
	void ShopReset(		//ショップ入店時の再配置時等に状態をリセットする
		int topographyWidth,
		int topographyDepth
	);
	void GameModeReset(		//ゲームモード時に状態をリセットする
	);
	int SelectGraphic( 	//使用画像選択
	);
	void Count( 	//カウント進める
	);
	int GraphicSet( 	//画像セット
		int gType
	);
	void Text(
		CText2D &m_Text			//テキスト
	);
	void Text(
		char &s
	);
	void NowAccelType(
		int accelType,
		int accelCount,
		int influence
	);
	void Draw(
		HDC hdcSurface
	);
	void TransDraw(
		HDC hdcSurface
	);
	void DrawAria(
		HDC hdcSurface
	);
	void BarDraw(
		HDC hdcSurface,
		int indicationX		//体力気力、所持金表示位置
	);
	void BarTransDraw(
		HDC hdcSurface,
		int indicationX		//体力気力、所持金表示位置
	);
	void Recieve(
		HDC &hdcColoredConsum,		//画像のデバイス
		HDC &hdcColoredOverConsum,		//画像のデバイス
		BITMAP &consumbmp,			//画像データ構造体
		HDC &hdcDamage,				//画像のデバイス
		HDC &hdcDamageMask,				//画像のデバイス
		BITMAP &damagebmp			//画像データ構造体
	);
	void PaletteChange(
	);
	~NeutralHuman();
};

//====================================================================
//			StringChara クラス
//--------------------------------------------------------------------
//	処理内容 : 文字列表示処理
//====================================================================
class StringChara{
public:
	byte red;				//文字の色
	byte green;				//文字の色
	byte blue;				//文字の色
	HDC hdcColoredString;			//色加工された完成品文字列画像のデバイス
	HDC hdcStringMask;			//色加工された完成品文字列マスク画像のデバイス
	BITMAP stringbmp;				//文字列画像データ構造体
	string str;					//受け取る文字列
	int x;					//文字列のx座標
	int y;					//文字列のy座標
	int speakCount;				//会話のカウント
	RGBQUAD rgb[256];
	StringChara(
		byte red,				//文字の色
		byte green,				//文字の色
		byte blue,				//文字の色
		HDC &hdcColoredString,		//色加工された完成品文字列画像のデバイス
		HDC &hdcStringMask,		//色加工された完成品文字列マスク画像のデバイス
		BITMAP &stringbmp			//文字列画像データ構造体
	);
	void Draw(
		HDC hdcSurface,
		string str,					//受け取る文字列
		int x,					//文字列のx座標
		int y					//文字列のy座標
	);
	void NumberDraw(
		HDC hdcSurface,
		int num,					//受け取る数値
		int x,					//文字列のx座標
		int y					//文字列のy座標
	);
	void SpeakDraw(
		HDC hdcSurface,
		string str,					//受け取る文字列
		int speakSpeed,				//表示速度
		int x,					//文字列のx座標
		int y					//文字列のy座標
	);
};

//====================================================================
//			SpeakChara クラス
//--------------------------------------------------------------------
//	処理内容 : 台詞表示処理
//====================================================================
class SpeakChara{
public:
	StringChara *stc;			//受け取る文字列クラス
	string SpeakString;					//受け取る文字列
	string SpeakString1;					//受け取る文字列
	string SpeakString2;					//受け取る文字列
	int x;
	int y;
	int speakCount;				//会話のカウント
	int nowStringPos;				//現在の文字位置
	int nowStringPos1;				//現在の文字位置
	int nowStringPos2;				//現在の文字位置
	SpeakChara(
		StringChara *stc,			//受け取る文字列クラス
		string SpeakString					//受け取る文字列
	);
	SpeakChara(
		StringChara *stc,			//受け取る文字列クラス
		string SpeakString1,					//受け取る文字列
		string SpeakString2					//受け取る文字列
	);
	bool LongSpeakDraw(
		HDC hdcSurface,
		int speakSpeed,				//表示速度
		int menuX			//メニュー表示位置
	);
	bool ShortSpeakDraw(
		HDC hdcSurface,
		int speakSpeed,				//表示速度
		bool level,					//表示位置
		int menuX			//メニュー表示位置
	);
};

//====================================================================
//			MoneyChara クラス
//--------------------------------------------------------------------
//	処理内容 : 落とすお金クラス
//	ﾌｧｲﾙ名	 : Charactor.h
//	作成者	 : Copyright(C) 2006 8 11
//====================================================================
class MoneyChara{
protected:
public:
	HBRUSH hbrush;
	HPEN hpen;
	HDC hdcColoredFace;			//色加工された完成品顔画像のデバイス
	HDC hdcColoredBody;			//色加工された完成品体画像のデバイス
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
