//====================================================================
//	処理内容 : プリコンパイル済みヘッダ作成用の
//			 : ヘッダファイルのインクルード
//	ﾌｧｲﾙ名	 : StdAfx.h
//	作成者	 : Copyright(C) 2002-2003 Takechiyo
//====================================================================


#ifndef	__STD_AFX_H__
#define	__STD_AFX_H__


// スタティックライブラリを使用する場合、コメントを外す
//#define	STATIC_LIBRARY


//====================================================================
//			マクロ定義
//====================================================================

// Borland C++ Compiler 5.5 の MATH.H ヘッダファイルに *f 関数が定義されていない
#ifndef		_MSC_VER
#define		acosf	acos
#define		asinf	asin
#define		atanf	atan
#define		atan2f	atan2
#define		ceilf	ceil
#define		cosf	cos
#define		coshf	cosh
#define		expf	exp
#define		fabsf	fabs
#define		floorf	floor
#define		fmodf	fmod
#define		frexpf	frexp
#define		hypotf	hypot
#define		ldexpf	ldexp
#define		logf	log
#define		log10f	log10
#define		modff	modf
#define		powf	pow
#define		sinf	sin
#define		sinhf	sinh
#define		sqrtf	sqrt
#define		tanf	tan
#define		tanhf	tanh
#endif


//====================================================================
//			ヘッダファイルのインクルード
//====================================================================
#include	"..\Skeleton\Header\Skeleton.h"


#include	"..\Skeleton\Header\DllMain.h"
#include	"Application.h"
extern CApplication		g_Application;	//	実体なし(外部で宣言されている)


//-----------------------------------
#ifdef		STATIC_LIBRARY
// - - - - - - - - - - - - - - - - - 
using namespace Skeleton;
// - - - - - - - - - - - - - - - - - 
#else		// STATIC_LIBRARY
// - - - - - - - - - - - - - - - - - 

#include	"SkeletonDll.h"
using namespace SkeletonDll;

#ifdef		_MSC_VER
using Skeleton::CCamera;
#endif		// _MSC_VER

//using Skeleton::CAnimation;
using Skeleton::CLight;
//using Skeleton::CList;
using Skeleton::CMaterial;
using Skeleton::CMath;
using Skeleton::XRECT;
using Skeleton::D3DXRECT;

// - - - - - - - - - - - - - - - - - 
#endif		// STATIC_LIBRARY
//-----------------------------------


//====================================================================
//			実体なし(外部で宣言されている)
//====================================================================
#ifdef		STATIC_LIBRARY
extern Skeleton::CInput::CMouse		*g_pMouse;
#else
extern CError						*g_pError;
extern CFilePack					*g_pFilePack;
extern SkeletonDll::CInput::CMouse	*g_pMouse;
#endif

extern CFormat						*g_pFormat;
extern CInput						*g_pInput;
extern CMusic						*g_pMusic;
extern COggVorbis					*g_pOggVorbis;
extern CChar						*g_pChar;
extern CMath						*g_pMath;

extern HWND							g_hWnd;
extern LPDIRECT3D9					g_pD3D;	//IDirect3D9インターフェイス取得
extern LPDIRECT3DDEVICE9			g_pD3DDevice;
extern D3DPRESENT_PARAMETERS		g_D3DPP;	//デバイスの動作の構造体
extern LPD3DXSPRITE					g_pSprite;

extern struct keyinput		*key;		//押されているキー
extern struct keyinput		*keyPush;	//キーが押された瞬間
extern struct keyinput		*keyPull;	//キーが離された瞬間
extern struct keyinput		keyzero;	//キーが離された瞬間


#endif		// __STD_AFX_H__


//====================================================================