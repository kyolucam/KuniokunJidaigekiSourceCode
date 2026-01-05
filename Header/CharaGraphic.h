//描画種類判定
extern bool transOK;
//====================================================================
//			CharaGraphic クラス
//--------------------------------------------------------------------
//	処理内容 : 背景・キャラクター等の画像読み込み
//	ﾌｧｲﾙ名	 : CharaGraphic.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================

#ifndef	__CHARAGRAPHIC_H__
#define	__CHARAGRAPHIC_H__

class CharaGraphic{
protected:
	HBRUSH hbrush;
	HBITMAP hBitmap;
	BITMAP bitmap;
	HDC hdcMask;
	HBITMAP hMaskbmp;
	LPDWORD lpPixel;
	COLORREF bkcolor;
	CharaGraphic();
	CharaGraphic(LPCTSTR lpszName);
	~CharaGraphic();
};

//====================================================================
//			BodyGraphic クラス
//--------------------------------------------------------------------
//	処理内容 : キャラクターの体画像作成
//====================================================================
class BodyGraphic : public CharaGraphic{
public:
	HDC hdcColoredBody;						//色加工された完成品体画像のデバイス
	HBITMAP hBmpColoredBody;				//服装色のベース画像
	BITMAP bodybmp;			//体画像構造体受け取り
	UINT clothes;						//一家色の識別
	UINT skin;						//一家色の識別
	UINT line;						//一家色の識別
	UINT eye;						//一家色の識別
	BodyGraphic(
		HDC &hdcSurface,			//サーフェスのデバイス
		UINT clothes,						//服色の識別
		UINT skin,							//肌色の識別
		UINT line,							//輪郭色の識別
		UINT eye,							//歯色の識別
		HDC &hdcBody,						//体画像のデバイス
		BITMAP &bodybmp						//体画像構造体受け取り
	);
	COLORREF bodyColorType(int family);
	~BodyGraphic();
};

//====================================================================
//			FaceGraphic クラス
//--------------------------------------------------------------------
//	処理内容 : キャラクターの顔画像作成
//====================================================================
class FaceGraphic : public CharaGraphic{
public:
	HDC hdcColoredFace;						//色加工された完成品顔画像のデバイス
	HBITMAP hBmpColoredFace;				//顔画像のベース
	BITMAP facebmp;			//顔画像構造体受け取り
	FaceGraphic(
		HDC &hdcSurface,			//サーフェスのデバイス
		HDC &hdcFace,  		  				//顔画像のデバイス
		BITMAP &facebmp						//顔画像構造体受け取り
	);
	~FaceGraphic();
};

//====================================================================
//			ConsumptionGraphic クラス
//--------------------------------------------------------------------
//	処理内容 : キャラクターの体力・気力バー
//====================================================================
class ConsumptionGraphic : public CharaGraphic{
public:
	HDC hdcColoredConsum;					//色加工された完成品バー画像のデバイス
	HBITMAP hBmpColoredConsum;				//バー画像のベース
	HDC hdcMiddleConsum;					//色加工された中間点バー画像のデバイス
	HBITMAP hBmpMiddleConsum;				//中間点バー画像のベース
	BITMAP consumbmp;						//バー画像構造体受け取り
	ConsumptionGraphic(
		HDC &hdcSurface,			//サーフェスのデバイス
		COLORREF frame,				//周囲の色
		COLORREF center,			//中心部の色
		HDC &hdcConsum,  		  				//顔画像のデバイス
		BITMAP &consumbmp						//顔画像構造体受け取り
	);
 	~ConsumptionGraphic();
};

//====================================================================
//			DamageGraphic クラス
//--------------------------------------------------------------------
//	処理内容 : キャラクターの体力・気力バー
//====================================================================
class DamageGraphic : public CharaGraphic{
public:
	HDC hdcDamage;
	HDC hdcDamageMask;
	HBITMAP hDamagebmp;
	HBITMAP hDamageMaskbmp;
	BITMAP damagebmp;
	DamageGraphic(
		HDC &hdcSurface			//サーフェスのデバイス
	);
	~DamageGraphic();
};

//====================================================================
//			WeaponGraphic クラス
//--------------------------------------------------------------------
//	処理内容 : 武器画像作成
//====================================================================
class WeaponGraphic : public CharaGraphic{
public:
	HDC hdcCompleteWeapon;						//完成品武器画像のデバイス
	HBITMAP hBmpCompleteWeapon;				//武器画像のベース
	BITMAP weaponbmp;			//武器画像構造体受け取り
	WeaponGraphic(
		HDC &hdcSurface,			//サーフェスのデバイス
		HDC &hdcWeapon,  		  				//武器画像のデバイス
		BITMAP &weaponbmp						//武器画像構造体受け取り
	);
	~WeaponGraphic();
};

//====================================================================
//			実体なし(外部で宣言されている)
//====================================================================
extern HDC hdc;
extern byte DRAW_MODE;
extern vector<vector<int> > Palette;			//パレット格納
extern byte transmitPalette;
extern byte clothesPalette;
extern byte skinPalette;
extern byte linePalette;
extern byte eyePalette;
extern byte teamPalette;
extern BITMAPINFO bmpInfo;
extern BITMAPINFO *bmpInfo2;
extern BITMAPINFO *bmpInfo3;



#endif
