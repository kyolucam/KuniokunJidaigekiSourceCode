#include	"..\Header\StdAfx.h"

#include	"..\Header\CharaGraphic.h"
#include	"..\Header\InitialSetting.h"

//====================================================================
//			CharaGraphic クラスの実装
//====================================================================

CharaGraphic::CharaGraphic(LPCTSTR lpszName){
	hBitmap = (HBITMAP)LoadImage(
		NULL, lpszName, IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hBitmap, sizeof(BITMAP), &bitmap);
}

CharaGraphic::CharaGraphic(){
}

CharaGraphic::~CharaGraphic(){
	DeleteObject(hBitmap);
}

//====================================================================
//			BodyGraphic クラスの実装
//====================================================================

//コンストラクタ
BodyGraphic::BodyGraphic(
		HDC &hdcSurface,			//サーフェスのデバイス
		UINT clothes,						//服色の識別
		UINT skin,							//肌色の識別
		UINT line,							//輪郭色の識別
		UINT eye,							//歯色の識別
		HDC &hdcBody,			//体画像のデバイス
		BITMAP &bodybmp			//体画像構造体受け取り
	)
{
	this->clothes = clothes;
	this->skin = skin;
	this->line = line;
	this->eye = eye;

	//服装色拡大完成先作成
//	hBmpColoredBody = CreateCompatibleBitmap(hdc, bodybmp.bmWidth, bodybmp.bmHeight);
	bmpInfo.bmiHeader.biWidth = bodybmp.bmWidth * 2;
	bmpInfo.bmiHeader.biHeight = bodybmp.bmHeight * 2;
	hBmpColoredBody = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	hdcColoredBody = CreateCompatibleDC(NULL);
	GetObject(hBmpColoredBody, sizeof(BITMAP), &this->bodybmp);
	SelectObject(hdcColoredBody, hBmpColoredBody);

	//服装色ベース作成
	HBITMAP hBmpTempBody = CreateCompatibleBitmap(hdc, bodybmp.bmWidth, bodybmp.bmHeight);
//	bmpInfo.bmiHeader.biWidth = bodybmp.bmWidth;
//	bmpInfo.bmiHeader.biHeight = bodybmp.bmHeight;
//	HBITMAP hBmpTempBody = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	HDC hdcTempBody = CreateCompatibleDC(NULL);
	SelectObject(hdcTempBody, hBmpTempBody);
	BitBlt(hdcTempBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcBody, 0, 0, SRCPAINT);

	//拡大画像作成
//	bmpInfo.bmiHeader.biWidth = bodybmp.bmWidth;
//	bmpInfo.bmiHeader.biHeight = bodybmp.bmHeight;
//	HBITMAP hBmpEnlargedBody = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	HBITMAP hBmpEnlargedBody = CreateCompatibleBitmap(hdc, bodybmp.bmWidth, bodybmp.bmHeight);
	HDC hdcEnlargedBody = CreateCompatibleDC(NULL);
	SelectObject(hdcEnlargedBody, hBmpEnlargedBody);
	hbrush = CreateSolidBrush(eye);
	SelectObject(hdcEnlargedBody, hbrush);
	SelectObject(hdcEnlargedBody, GetStockObject(NULL_PEN));
	Rectangle(hdcEnlargedBody, 0, 0, bodybmp.bmWidth + 1, bodybmp.bmHeight + 1);
	DeleteObject(hbrush);
/*	StretchBlt(
		hdcEnlargedBody, 0, 0, bodybmp.bmWidth * 2, bodybmp.bmHeight * 2,
		hdcBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight,
		SRCCOPY
	);
*/	

	//マスク作成
	HBITMAP hMonobmp = CreateBitmap(bodybmp.bmWidth, bodybmp.bmHeight, 1, 1, NULL);
	HDC hdcMono = CreateCompatibleDC(NULL);
	SelectObject(hdcMono, hMonobmp);
	bkcolor = SetBkColor(hdcTempBody, RGB(250, 250, 250));
	BitBlt(hdcMono, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcTempBody, 0, 0, SRCCOPY);
	SetBkColor(hdcTempBody, bkcolor);
	
//	bmpInfo.bmiHeader.biWidth = bodybmp.bmWidth;
//	bmpInfo.bmiHeader.biHeight = bodybmp.bmHeight;
//	hMaskbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	hMaskbmp = CreateCompatibleBitmap(hdc, bodybmp.bmWidth, bodybmp.bmHeight);
	hdcMask = CreateCompatibleDC(NULL);
	SelectObject(hdcMask, hMaskbmp);
	BitBlt(hdcMask, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcMono, 0, 0, NOTSRCCOPY);
	BitBlt(hdcTempBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcMask, 0, 0, MERGEPAINT);
	
	//目色付左右体画像作成
	BitBlt(hdcEnlargedBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcMask, 0, 0, SRCPAINT);
	BitBlt(hdcEnlargedBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcTempBody, 0, 0, SRCAND);

	//輪郭画像作成
	hbrush = CreateSolidBrush(line);
	SelectObject(hdcTempBody, hbrush);
	SelectObject(hdcTempBody, GetStockObject(NULL_PEN));
	Rectangle(hdcTempBody, 0, 0, bodybmp.bmWidth + 1, bodybmp.bmHeight + 1);
	DeleteObject(hbrush);

	//マスク作成
	bkcolor = SetBkColor(hdcEnlargedBody, RGB(  4,  4,  4));
	BitBlt(hdcMono, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcEnlargedBody, 0, 0, SRCCOPY);
	SetBkColor(hdcEnlargedBody, bkcolor);
	
	BitBlt(hdcMask, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcMono, 0, 0, NOTSRCCOPY);
	BitBlt(hdcEnlargedBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcMask, 0, 0, MERGEPAINT);
	
	//輪郭色付左右体画像作成
	BitBlt(hdcTempBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcMask, 0, 0, SRCPAINT);
	BitBlt(hdcTempBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcEnlargedBody, 0, 0, SRCAND);

	//肌画像作成
	hbrush = CreateSolidBrush(skin);
	SelectObject(hdcEnlargedBody, hbrush);
	SelectObject(hdcEnlargedBody, GetStockObject(NULL_PEN));
	Rectangle(hdcEnlargedBody, 0, 0, bodybmp.bmWidth + 1, bodybmp.bmHeight + 1);
	DeleteObject(hbrush);

	//マスク作成
	bkcolor = SetBkColor(hdcTempBody, RGB(250,120,100));
	BitBlt(hdcMono, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcTempBody, 0, 0, SRCCOPY);
	SetBkColor(hdcTempBody, bkcolor);
	
	BitBlt(hdcMask, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcMono, 0, 0, NOTSRCCOPY);
	BitBlt(hdcTempBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcMask, 0, 0, MERGEPAINT);
	
	//肌色付左右体画像作成
	BitBlt(hdcEnlargedBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcMask, 0, 0, SRCPAINT);
	BitBlt(hdcEnlargedBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcTempBody, 0, 0, SRCAND);

	//服画像作成
	hbrush = CreateSolidBrush(clothes);
	SelectObject(hdcTempBody, hbrush);
	SelectObject(hdcTempBody, GetStockObject(NULL_PEN));
	Rectangle(hdcTempBody, 0, 0, bodybmp.bmWidth + 1, bodybmp.bmHeight + 1);
	DeleteObject(hbrush);

	//マスク作成
	bkcolor = SetBkColor(hdcEnlargedBody, RGB(200,200,200));
	BitBlt(hdcMono, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcEnlargedBody, 0, 0, SRCCOPY);
	SetBkColor(hdcEnlargedBody, bkcolor);
	
	BitBlt(hdcMask, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcMono, 0, 0, NOTSRCCOPY);
	DeleteDC(hdcMono);
	DeleteObject(hMonobmp);
	BitBlt(hdcEnlargedBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcMask, 0, 0, MERGEPAINT);
	
	//服装色付左右体画像作成
	BitBlt(hdcTempBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcMask, 0, 0, SRCPAINT);
	BitBlt(hdcTempBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcEnlargedBody, 0, 0, SRCAND);
//	BitBlt(hdcColoredBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight, hdcTempBody, 0, 0, SRCCOPY);
	StretchBlt(
		hdcColoredBody, 0, 0, bodybmp.bmWidth * 2, bodybmp.bmHeight * 2,
		hdcTempBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight,
		SRCCOPY
	);
	DeleteDC(hdcTempBody);
	DeleteObject(hBmpTempBody);
	DeleteDC(hdcEnlargedBody);
	DeleteObject(hBmpEnlargedBody);
/*	TransparentBlt(
		hdcColoredBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight,
		hdcBody, 0, 0, bodybmp.bmWidth, bodybmp.bmHeight,
		RGB(200, 200, 200)
	);
	StretchBlt(
		hdcColoredBody, bodybmp.bmWidth * 2, 0, bodybmp.bmWidth * 2, bodybmp.bmHeight * 2,
		hdcColoredBody, bodybmp.bmWidth * 2 - 1, 0, -bodybmp.bmWidth * 2, bodybmp.bmHeight * 2,
		SRCCOPY
	);
*/	DeleteDC(hdcMask);
	DeleteObject(hMaskbmp);
}

COLORREF BodyGraphic::bodyColorType(int family){
	if (family == 0){
		return RGB(255, 255, 255);
	}else if (family == 1){
		return RGB(0, 0, 255);
	}else if (family == 2){
		return RGB(63, 255, 63);
	}else if (family == 3){
		return RGB(0, 255, 0);
	}
}

BodyGraphic::~BodyGraphic(){
	DeleteDC(hdcColoredBody);
	DeleteObject(hBmpColoredBody);
}


//====================================================================
//			FaceGraphic クラスの実装
//====================================================================

//コンストラクタ
FaceGraphic::FaceGraphic(
		HDC &hdcSurface,			//サーフェスのデバイス
		HDC &hdcFace,  		  	//顔画像のデバイス
		BITMAP &facebmp			//顔画像構造体受け取り
	)
{
	//左右顔画像作成
	hdcColoredFace = CreateCompatibleDC(NULL);
//	hBmpColoredFace = CreateCompatibleBitmap(hdc, facebmp.bmWidth * 4, facebmp.bmHeight * 2);
	bmpInfo2->bmiHeader.biWidth = facebmp.bmWidth * 4;
	bmpInfo2->bmiHeader.biHeight = facebmp.bmHeight * 2;
	hBmpColoredFace = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hBmpColoredFace, sizeof(BITMAP), &this->facebmp);
	SelectObject(hdcColoredFace, hBmpColoredFace);
	StretchBlt(
		hdcColoredFace, 0, 0, facebmp.bmWidth * 2, facebmp.bmHeight * 2,
		hdcFace, 0, 0, facebmp.bmWidth, facebmp.bmHeight,
		SRCCOPY
	);
/*	hbrush = CreateSolidBrush(RGB(255, 119, 99));
	SelectObject(hdcColoredFace, hbrush);
	SelectObject(hdcColoredFace, GetStockObject(NULL_PEN));
	Rectangle(hdcColoredFace, 0, 0, facebmp.bmWidth * 4 + 1, facebmp.bmHeight * 2 + 1);
	DeleteObject(hbrush);

	if (!transOK){
		//拡大画像作成
		bmpInfo.bmiHeader.biWidth = facebmp.bmWidth * 2;
		bmpInfo.bmiHeader.biHeight = facebmp.bmHeight * 2;
		HBITMAP hBmpEnlargedFace = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
//		HBITMAP hBmpEnlargedFace = CreateCompatibleBitmap(hdc, facebmp.bmWidth * 2, facebmp.bmHeight * 2);
		HDC hdcEnlargedFace = CreateCompatibleDC(NULL);
		SelectObject(hdcEnlargedFace, hBmpEnlargedFace);
		StretchBlt(
			hdcEnlargedFace, 0, 0, facebmp.bmWidth * 2, facebmp.bmHeight * 2,
			hdcFace, 0, 0, facebmp.bmWidth, facebmp.bmHeight,
			SRCCOPY
		);
	
		//マスク作成
		HBITMAP hMonobmp = CreateBitmap(facebmp.bmWidth * 2, facebmp.bmHeight * 2, 1, 1, NULL);
		HDC hdcMono = CreateCompatibleDC(NULL);
		SelectObject(hdcMono, hMonobmp);
		bkcolor = SetBkColor(hdcEnlargedFace, RGB(200, 200, 200));
		BitBlt(hdcMono, 0, 0, facebmp.bmWidth * 2, facebmp.bmHeight * 2, hdcEnlargedFace, 0, 0, SRCCOPY);
		SetBkColor(hdcEnlargedFace, bkcolor);
	
		bmpInfo.bmiHeader.biWidth = facebmp.bmWidth * 2;
		bmpInfo.bmiHeader.biHeight = facebmp.bmHeight * 2;
		hMaskbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
//		hMaskbmp = CreateCompatibleBitmap(hdc, facebmp.bmWidth * 2, facebmp.bmHeight * 2);
		hdcMask = CreateCompatibleDC(NULL);
		SelectObject(hdcMask, hMaskbmp);
		BitBlt(hdcMask, 0, 0, facebmp.bmWidth * 2, facebmp.bmHeight * 2, hdcMono, 0, 0, NOTSRCCOPY);
		DeleteDC(hdcMono);
		DeleteObject(hMonobmp);
		BitBlt(hdcEnlargedFace, 0, 0, facebmp.bmWidth * 2, facebmp.bmHeight * 2, hdcMask, 0, 0, MERGEPAINT);
	
		BitBlt(hdcColoredFace, 0, 0, facebmp.bmWidth * 2, facebmp.bmHeight * 2, hdcMask, 0, 0, SRCPAINT);
		BitBlt(hdcColoredFace, 0, 0, facebmp.bmWidth * 2, facebmp.bmHeight * 2, hdcEnlargedFace, 0, 0, SRCAND);
		DeleteDC(hdcEnlargedFace);
		DeleteObject(hBmpEnlargedFace);
	}else{
		TransparentBlt(
			hdcColoredFace, 0, 0, facebmp.bmWidth * 2, facebmp.bmHeight * 2,
			hdcFace, 0, 0, facebmp.bmWidth, facebmp.bmHeight,
			RGB(255, 119, 99)
		);
	}
*/	StretchBlt(
		hdcColoredFace, facebmp.bmWidth * 2, 0, facebmp.bmWidth * 2, facebmp.bmHeight * 2,
		hdcColoredFace, facebmp.bmWidth * 2 - 1, 0, -facebmp.bmWidth * 2, facebmp.bmHeight * 2,
		SRCCOPY
	);
	DeleteDC(hdcMask);
	DeleteObject(hMaskbmp);
}

FaceGraphic::~FaceGraphic(){
	DeleteDC(hdcColoredFace);
	DeleteObject(hBmpColoredFace);
}

//====================================================================
//			ConsumptionGraphic クラスの実装
//====================================================================
//コンストラクタ
ConsumptionGraphic::ConsumptionGraphic(
		HDC &hdcSurface,			//サーフェスのデバイス
		COLORREF frame,				//周囲の色
		COLORREF center,			//中心部の色
		HDC &hdcConsum,  		  				//バー画像のデバイス
		BITMAP &consumbmp						//バー画像構造体受け取り
	)
{
	hdcMiddleConsum = CreateCompatibleDC(NULL);
	hBmpMiddleConsum = CreateCompatibleBitmap(hdc, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2);
//	bmpInfo.bmiHeader.biWidth = consumbmp.bmWidth * 2;
//	bmpInfo.bmiHeader.biHeight = consumbmp.bmHeight * 2;
//	hBmpMiddleConsum = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hBmpMiddleConsum, sizeof(BITMAP), &this->consumbmp);
	hbrush = CreateSolidBrush(frame);
	SelectObject(hdcMiddleConsum, hBmpMiddleConsum);
	SelectObject(hdcMiddleConsum, hbrush);
	SelectObject(hdcMiddleConsum, GetStockObject(NULL_PEN));
	Rectangle(hdcMiddleConsum, 0, 0, consumbmp.bmWidth * 2 + 1, consumbmp.bmHeight * 2 + 1);
	DeleteObject(hbrush);

	if (!transOK){
		//拡大画像作成
//		bmpInfo.bmiHeader.biWidth = consumbmp.bmWidth * 2;
//		bmpInfo.bmiHeader.biHeight = consumbmp.bmHeight * 2;
//		HBITMAP hBmpEnlargedConsum = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
		HBITMAP hBmpEnlargedConsum = CreateCompatibleBitmap(hdc, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2);
		HDC hdcEnlargedConsum = CreateCompatibleDC(NULL);
		SelectObject(hdcEnlargedConsum, hBmpEnlargedConsum);
		StretchBlt(
			hdcEnlargedConsum, 0, 0, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2,
			hdcConsum, 0, 0, consumbmp.bmWidth, consumbmp.bmHeight,
			SRCCOPY
		);
	
		//マスク作成
		HBITMAP hMonobmp = CreateBitmap(consumbmp.bmWidth * 2, consumbmp.bmHeight * 2, 1, 1, NULL);
		HDC hdcMono = CreateCompatibleDC(NULL);
		SelectObject(hdcMono, hMonobmp);
		bkcolor = SetBkColor(hdcEnlargedConsum, RGB(200, 200, 200));
		BitBlt(hdcMono, 0, 0, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2, hdcEnlargedConsum, 0, 0, SRCCOPY);
		SetBkColor(hdcEnlargedConsum, bkcolor);
	
//		bmpInfo.bmiHeader.biWidth = consumbmp.bmWidth * 2;
//		bmpInfo.bmiHeader.biHeight = consumbmp.bmHeight * 2;
//		hMaskbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
		hMaskbmp = CreateCompatibleBitmap(hdc, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2);
		hdcMask = CreateCompatibleDC(NULL);
		SelectObject(hdcMask, hMaskbmp);
		BitBlt(hdcMask, 0, 0, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2, hdcMono, 0, 0, NOTSRCCOPY);
		DeleteDC(hdcMono);
		DeleteObject(hMonobmp);
		BitBlt(hdcEnlargedConsum, 0, 0, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2, hdcMask, 0, 0, MERGEPAINT);
	
		BitBlt(hdcMiddleConsum, 0, 0, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2, hdcMask, 0, 0, SRCPAINT);
		BitBlt(hdcMiddleConsum, 0, 0, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2, hdcEnlargedConsum, 0, 0, SRCAND);
		DeleteDC(hdcEnlargedConsum);
		DeleteObject(hBmpEnlargedConsum);
	}else{
		TransparentBlt(
			hdcMiddleConsum, 0, 0, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2,
			hdcConsum, 0, 0, consumbmp.bmWidth, consumbmp.bmHeight,
			RGB(200, 200, 200)
		);
	}
	DeleteObject(hMaskbmp);


	HDC hdcTempConsum = CreateCompatibleDC(NULL);
	HBITMAP hBmpTempConsum = CreateCompatibleBitmap(hdc, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2);
//	bmpInfo.bmiHeader.biWidth = consumbmp.bmWidth * 2;
//	bmpInfo.bmiHeader.biHeight = consumbmp.bmHeight * 2;
//	hBmpTempConsum = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	SelectObject(hdcTempConsum, hBmpTempConsum);
	hbrush = CreateSolidBrush(center);
	SelectObject(hdcTempConsum, hbrush);
	SelectObject(hdcTempConsum, GetStockObject(NULL_PEN));
	Rectangle(hdcTempConsum, 0, 0, consumbmp.bmWidth * 2 + 1, consumbmp.bmHeight * 2 + 1);
	DeleteObject(hbrush);

	if (!transOK){
		//マスク作成
		HBITMAP hMonobmp = CreateBitmap(consumbmp.bmWidth * 2, consumbmp.bmHeight * 2, 1, 1, NULL);
		HDC hdcMono = CreateCompatibleDC(NULL);
		SelectObject(hdcMono, hMonobmp);
		bkcolor = SetBkColor(hdcMiddleConsum, RGB(0, 200, 200));
		BitBlt(hdcMono, 0, 0, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2, hdcMiddleConsum, 0, 0, SRCCOPY);
		SetBkColor(hdcMiddleConsum, bkcolor);
	
//		bmpInfo.bmiHeader.biWidth = consumbmp.bmWidth * 2;
//		bmpInfo.bmiHeader.biHeight = consumbmp.bmHeight * 2;
//		hMaskbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
		hMaskbmp = CreateCompatibleBitmap(hdc, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2);
		hdcMask = CreateCompatibleDC(NULL);
		SelectObject(hdcMask, hMaskbmp);
		BitBlt(hdcMask, 0, 0, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2, hdcMono, 0, 0, NOTSRCCOPY);
		DeleteDC(hdcMono);
		DeleteObject(hMonobmp);
		BitBlt(hdcMiddleConsum, 0, 0, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2, hdcMask, 0, 0, MERGEPAINT);
	
		BitBlt(hdcTempConsum, 0, 0, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2, hdcMask, 0, 0, SRCPAINT);
		BitBlt(hdcTempConsum, 0, 0, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2, hdcMiddleConsum, 0, 0, SRCAND);
	}else{
		TransparentBlt(
			hdcTempConsum, 0, 0, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2,
			hdcMiddleConsum, 0, 0, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2,
			RGB(0, 200, 200)
		);
	}
	hdcColoredConsum = CreateCompatibleDC(NULL);
//	hBmpColoredConsum = CreateCompatibleBitmap(hdc, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2);
	bmpInfo.bmiHeader.biWidth = consumbmp.bmWidth * 2;
	bmpInfo.bmiHeader.biHeight = consumbmp.bmHeight * 2;
	hBmpColoredConsum = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	SelectObject(hdcColoredConsum, hBmpColoredConsum);

	BitBlt(hdcColoredConsum, 0, 0, consumbmp.bmWidth * 2, consumbmp.bmHeight * 2, hdcTempConsum, 0, 0, SRCCOPY);

	DeleteDC(hdcTempConsum);
	DeleteObject(hBmpTempConsum);
	DeleteDC(hdcMiddleConsum);
	DeleteObject(hBmpMiddleConsum);
	DeleteDC(hdcMask);
	DeleteObject(hMaskbmp);
}

ConsumptionGraphic::~ConsumptionGraphic(){
	DeleteDC(hdcColoredConsum);
	DeleteObject(hBmpColoredConsum);
}

//====================================================================
//			DamageGraphic クラスの実装
//====================================================================
//コンストラクタ
DamageGraphic::DamageGraphic(
		HDC &hdcSurface			//サーフェスのデバイス
	)
{
	HDC hdcDefault;
	HBITMAP hDefaultbmp;
	BITMAP defaultbmp;
	//グラフィック読み込み グラフィックは固定なのでここで読み込む
	hDefaultbmp = (HBITMAP)LoadImage(
		NULL, "Graphics/damagepoint.bmp", IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE
	);
	GetObject(hDefaultbmp, sizeof(BITMAP), &defaultbmp);		//画像のサイズを格納
	hdcDefault = CreateCompatibleDC(NULL);					//デバイス生成
	SelectObject(hdcDefault, hDefaultbmp); 					//デバイスに格納
	//拡大画像作成
	bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
	bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
	hDamagebmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
//	hDamagebmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
	GetObject(hDamagebmp, sizeof(BITMAP), &damagebmp);
	hdcDamage = CreateCompatibleDC(NULL);
	SelectObject(hdcDamage, hDamagebmp);
	StretchBlt(
		hdcDamage, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2,
		hdcDefault, 0, 0, defaultbmp.bmWidth, defaultbmp.bmHeight,
		SRCCOPY
	);

	if (!transOK){
	//マスク作成
		HBITMAP hMonobmp = CreateBitmap(defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, 1, 1, NULL);
		HDC hdcMono = CreateCompatibleDC(NULL);
		SelectObject(hdcMono, hMonobmp);
		bkcolor = SetBkColor(hdcDamage, RGB(0, 200, 200));
		BitBlt(hdcMono, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcDamage, 0, 0, SRCCOPY);
		SetBkColor(hdcDamage, bkcolor);
	
		bmpInfo.bmiHeader.biWidth = defaultbmp.bmWidth * 2;
		bmpInfo.bmiHeader.biHeight = defaultbmp.bmHeight * 2;
		hDamageMaskbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
//		hDamageMaskbmp = CreateCompatibleBitmap(hdc, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2);
		hdcDamageMask = CreateCompatibleDC(NULL);
		SelectObject(hdcDamageMask, hDamageMaskbmp);
		BitBlt(hdcDamageMask, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcMono, 0, 0, NOTSRCCOPY);
		DeleteDC(hdcMono);
		DeleteObject(hMonobmp);
		BitBlt(hdcDamage, 0, 0, defaultbmp.bmWidth * 2, defaultbmp.bmHeight * 2, hdcDamageMask, 0, 0, MERGEPAINT);
	}
	DeleteDC(hdcDefault);
	DeleteObject(hDefaultbmp);
}


DamageGraphic::~DamageGraphic()
{
	DeleteDC(hdcDamage);
	DeleteObject(hDamagebmp);
}

//====================================================================
//			WeaponGraphic クラスの実装
//====================================================================

//コンストラクタ
WeaponGraphic::WeaponGraphic(
		HDC &hdcSurface,			//サーフェスのデバイス
		HDC &hdcWeapon,  		  	//武器画像のデバイス
		BITMAP &weaponbmp			//武器画像構造体受け取り
	)
{
	//左右武器画像作成
	hdcCompleteWeapon = CreateCompatibleDC(NULL);
//	hBmpCompleteWeapon = CreateCompatibleBitmap(hdc, weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2);
	bmpInfo.bmiHeader.biWidth = weaponbmp.bmWidth * 2;
	bmpInfo.bmiHeader.biHeight = weaponbmp.bmHeight * 2;
	hBmpCompleteWeapon = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	GetObject(hBmpCompleteWeapon, sizeof(BITMAP), &this->weaponbmp);
	DeleteObject(hBmpCompleteWeapon);
//	hBmpCompleteWeapon = CreateCompatibleBitmap(hdc, weaponbmp.bmWidth * 4, weaponbmp.bmHeight * 8);
	bmpInfo2->bmiHeader.biWidth = weaponbmp.bmWidth * 4;
	bmpInfo2->bmiHeader.biHeight = weaponbmp.bmHeight * 8;
	hBmpCompleteWeapon = CreateDIBSection(hdc, bmpInfo2, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
	SelectObject(hdcCompleteWeapon, hBmpCompleteWeapon);
/*	hbrush = CreateSolidBrush(RGB(255, 119, 99));
	SelectObject(hdcCompleteWeapon, hbrush);
	SelectObject(hdcCompleteWeapon, GetStockObject(NULL_PEN));
	Rectangle(hdcCompleteWeapon, 0, 0, weaponbmp.bmWidth * 4, weaponbmp.bmHeight * 8);
	DeleteObject(hbrush);
*/
	if (!transOK){
		//拡大画像作成
/*		bmpInfo.bmiHeader.biWidth = weaponbmp.bmWidth * 2;
		bmpInfo.bmiHeader.biHeight = weaponbmp.bmHeight * 2;
		HBITMAP hBmpEnlargedWeapon = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
//		HBITMAP hBmpEnlargedWeapon = CreateCompatibleBitmap(hdc, weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2);
		HDC hdcEnlargedWeapon = CreateCompatibleDC(NULL);
		SelectObject(hdcEnlargedWeapon, hBmpEnlargedWeapon);
		StretchBlt(
			hdcEnlargedWeapon, 0, 0, weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2,
			hdcWeapon, 0, 0, weaponbmp.bmWidth, weaponbmp.bmHeight,
			SRCCOPY
		);
	
		//マスク作成
		HBITMAP hMonobmp = CreateBitmap(weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2, 1, 1, NULL);
		HDC hdcMono = CreateCompatibleDC(NULL);
		SelectObject(hdcMono, hMonobmp);
		bkcolor = SetBkColor(hdcEnlargedWeapon, RGB(200, 200, 200));
		BitBlt(hdcMono, 0, 0, weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2, hdcEnlargedWeapon, 0, 0, SRCCOPY);
		SetBkColor(hdcEnlargedWeapon, bkcolor);
	
		bmpInfo.bmiHeader.biWidth = weaponbmp.bmWidth * 2;
		bmpInfo.bmiHeader.biHeight = weaponbmp.bmHeight * 2;
		hMaskbmp = CreateDIBSection(hdc, &bmpInfo, DIB_RGB_COLORS, (void**)&lpPixel, NULL, 0);
//		hMaskbmp = CreateCompatibleBitmap(hdc, weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2);
		hdcMask = CreateCompatibleDC(NULL);
		SelectObject(hdcMask, hMaskbmp);
		BitBlt(hdcMask, 0, 0, weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2, hdcMono, 0, 0, NOTSRCCOPY);
		DeleteDC(hdcMono);
		DeleteObject(hMonobmp);
		BitBlt(hdcEnlargedWeapon, 0, 0, weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2, hdcMask, 0, 0, MERGEPAINT);
	
		BitBlt(hdcCompleteWeapon, 0, 0, weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2, hdcMask, 0, 0, SRCPAINT);
		BitBlt(hdcCompleteWeapon, 0, 0, weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2, hdcEnlargedWeapon, 0, 0, SRCAND);

		DeleteDC(hdcEnlargedWeapon);
		DeleteObject(hBmpEnlargedWeapon);
*/		StretchBlt(
			hdcCompleteWeapon, 0, 0, weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2,
			hdcWeapon, 0, 0, weaponbmp.bmWidth, weaponbmp.bmHeight,
			SRCCOPY
		);
	}else{
		TransparentBlt(
			hdcCompleteWeapon, 0, 0, weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2,
			hdcWeapon, 0, 0, weaponbmp.bmWidth, weaponbmp.bmHeight,
			RGB(255, 119, 99)
		);
	}
	POINT point[3] = {{0, weaponbmp.bmHeight * 4}, {0, weaponbmp.bmHeight * 2}, {weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 4}};
	PlgBlt(
		hdcCompleteWeapon, point, hdcCompleteWeapon, 0, 0,
		weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2, NULL, 0, 0
	);
	ZeroMemory(point, sizeof(point));
	point[0].x = weaponbmp.bmWidth * 2 - 1;	point[0].y = weaponbmp.bmHeight * 2 * 3 - 1;
	point[1].x = -1;					point[1].y = weaponbmp.bmHeight * 2 * 3 - 1;
	point[2].x = weaponbmp.bmWidth * 2 - 1;	point[2].y = weaponbmp.bmHeight * 2 * 2 - 1;
	PlgBlt(
		hdcCompleteWeapon, point, hdcCompleteWeapon, 0, 0,
		weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2, NULL, 0, 0
	);
	point[0].x = weaponbmp.bmWidth * 2;	point[0].y = weaponbmp.bmHeight * 2 * 3;
	point[1].x = weaponbmp.bmWidth * 2;	point[1].y = weaponbmp.bmHeight * 2 * 4;
	point[2].x = 0;	point[2].y = weaponbmp.bmHeight * 2 * 3;
	PlgBlt(
		hdcCompleteWeapon, point, hdcCompleteWeapon, 0, 0,
		weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2, NULL, 0, 0
	);
	StretchBlt(
		hdcCompleteWeapon, weaponbmp.bmWidth * 2, 0, weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2 * 4,
		hdcCompleteWeapon, weaponbmp.bmWidth * 2 - 1, 0, -weaponbmp.bmWidth * 2, weaponbmp.bmHeight * 2 * 4,
		SRCCOPY
	);
	DeleteDC(hdcMask);
	DeleteObject(hMaskbmp);
}

WeaponGraphic::~WeaponGraphic(){
	DeleteDC(hdcCompleteWeapon);
	DeleteObject(hBmpCompleteWeapon);
}


