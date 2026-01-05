//====================================================================
//			DirectX9 ゲームプログラム
//--------------------------------------------------------------------
//	ﾌｧｲﾙ名	 : WinMain.cpp
//	作成者	 : Copyright(C) 2003 ※※ ※※
//====================================================================


//#define	STRICT
//#define	WIN32_LEAN_AND_MEAN



//====================================================================
//			プリコンパイル済みヘッダの使用
//====================================================================

#include	"..\Header\StdAfx.h"


//====================================================================
//			ライブラリファイルをリンクする
//====================================================================

// DirectX, etc.
#ifdef	_MSC_VER
#pragma comment(lib, "d3dx9.lib")
#pragma comment(lib, "winmm.lib")
#endif
#pragma comment(lib, "msimg32.lib")


//====================================================================
//	コメント(著作権情報やバーション情報などを埋め込むのに便利) -- Visual C++ のみ
//====================================================================
#pragma comment(linker, "/comment:\" Copyright(C) 2003 ※※ ※※. All rights reserved. \"")


//====================================================================
//			ヘッダファイルのインクルード
//====================================================================
#include	"..\Header\Application.h"
#include	"..\Header\Screen.h"
#include	"..\Header\InitialSetting.h"
#include	"..\Skeleton\Header\FormatMenuID.h"
#include <sstream>
#include <winnls32.h>

//====================================================================
//			グローバルオブジェクト ＆ 変数 ＆ ポインタ
//====================================================================
CApplication				g_Application;

#ifdef		STATIC_LIBRARY
Skeleton::CInput::CMouse	*g_pMouse = NULL;
#else
CError						*g_pError = NULL;
CFilePack					*g_pFilePack = NULL;
SkeletonDll::CInput::CMouse	*g_pMouse = NULL;
#endif

CFormat						*g_pFormat = NULL;
CInput						*g_pInput = NULL;
CMusic						*g_pMusic = NULL;
COggVorbis					*g_pOggVorbis = NULL;
CChar						*g_pChar = NULL;
CMath						*g_pMath = NULL;

HWND						g_hWnd = NULL;
LPDIRECT3D9					g_pD3D = Direct3DCreate9(D3D_SDK_VERSION);	//IDirect3D9インターフェイス取得

D3DPRESENT_PARAMETERS		g_D3DPP;	//デバイスの動作の構造体
LPDIRECT3DDEVICE9			g_pD3DDevice = NULL;	//デバイスのインターフェイスのポインタ

static MCI_OPEN_PARMS mop;

LPD3DXSPRITE				g_pSprite = NULL;

//サウンド再生
IDirectMusicPerformance8*	g_pPerformance = NULL;
IDirectMusicAudioPath8*		g_pDefAudioPath = NULL;
IDirectMusicLoader8*		g_pLoader = NULL;
CHAR						strPath[MAX_PATH];
WCHAR						wstrSearchPath[MAX_PATH];
EffectSound						*sound[255];
vector<EffectSound*>				speechSound;
vector<EffectSound*>				eventSound;
vector<EffectSound*>				techteiSound;
vector<EffectSound*>				stageSound;
LPDIRECTSOUND8				pDirectSound;
LPDIRECTSOUNDBUFFER			pDirectSoundBuffer; // プライマリ・バッファはIDirectSoundBufferインターフェイスを使う
Sound						*sounds[255];
LPDIRECTSOUNDBUFFER8		pDSData[255];
LPDIRECTSOUNDBUFFER8		pDSDatas;
LPDIRECTSOUND3DLISTENER8	pDSListener;
double listenerX = 0.0;	//リスナーｘ座標
double listenerY = 0.0;	//リスナーｙ座標
double listenerZ = 0.0;	//リスナーｚ座標
	bool arc;

//キー入力
LPDIRECTINPUT8			g_pDInput = NULL;
LPDIRECTINPUT8			g_pDInputJS = NULL;
DIDEVCAPS			g_diDevCaps;

BOOL CALLBACK EnumJoyCallback(const DIDEVICEINSTANCE* pdidInstance, VOID* pContext);

LPDIRECTINPUTDEVICE8		g_pDIDevice = NULL;
LPDIRECTINPUTDEVICE8		g_pDIDeviceJS[16];
bool activeOn;
bool fullScreenOn;
int WINDOWED;
int WIDTH;
int HEIGHT;
int WAIT_V_SYNC;
int FRAME_PER_SECOND;
byte DRAW_MODE;
bool DSOUND = false;
byte BackBuffer = 0;
bool BUFFERMEMORY = true;
BITMAPINFO bmpInfo;
BITMAPINFO *bmpInfo2;
BITMAPINFO *bmpInfo3;
HBRUSH hbrush;
vector<int> WindowSize;
void SystemInit()
{
	string strs;
	vector<string*> strvec;
	char charss[1];
	char chars[512];
	ifstream fi;
	ofstream fo;
	string str;					//一文字読み込み
	int start;				//データの始端
	int end;				//データの終端
	byte DrawMode = 0;
	byte ScreenMode = 0;
	//一家情報読み込み
	fi.open("system.txt");
	if (fi){
		while (fi.getline(chars, 512)){
			strvec.push_back(new string(chars));
		}
		fi.close();
		//スクリーンモード
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#SCREENMODESTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#SCREENMODEEND#") == 0) end = i;
		}
		str = "";
		int i = 0;int j = 0;
		int h = 0;
		while (j != string::npos){
			i = strvec[start + 1]->find(",",i) + 1;
			j = strvec[start + 1]->find(",",i);
			for (int k = i;k < j;k++){
				str = str + strvec[start + 1]->at(k);
			}
			if (str.size() > 0) ScreenMode = atol(str.c_str());
			str = "";
		}
		//ウィンドウサイズ
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#WINDOWSIZESTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#WINDOWSIZEEND#") == 0) end = i;
		}
		str = "";
		i = 0;j = 0;
		h = 0;
		while (j != string::npos){
			i = strvec[start + 1]->find(",",i) + 1;
			j = strvec[start + 1]->find(",",i);
			for (int k = i;k < j;k++){
				str = str + strvec[start + 1]->at(k);
			}
			if (str.size() > 0) WindowSize.push_back(atol(str.c_str()));
			str = "";
		}
		//描画モード
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#DRAWSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#DRAWEND#") == 0) end = i;
		}
		str = "";
		i = 0;j = 0;
		h = 0;
		while (j != string::npos){
			i = strvec[start + 1]->find(",",i) + 1;
			j = strvec[start + 1]->find(",",i);
			for (int k = i;k < j;k++){
				str = str + strvec[start + 1]->at(k);
			}
			if (str.size() > 0){
				if (h == 0) DRAW_MODE = atol(str.c_str());
				else if (h == 1) BackBuffer = atol(str.c_str());
			}
			str = "";
			h++;
		}
		//ＦＰＳ
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#FPSSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#FPSEND#") == 0) end = i;
		}
		str = "";
		i = 0;j = 0;
		h = 0;
		while (j != string::npos){
			i = strvec[start + 1]->find(",",i) + 1;
			j = strvec[start + 1]->find(",",i);
			for (int k = i;k < j;k++){
				str = str + strvec[start + 1]->at(k);
			}
			if (str.size() > 0){
				if (h == 0) WAIT_V_SYNC = atol(str.c_str());
				else FRAME_PER_SECOND = atol(str.c_str());
			}
			str = "";
			h++;
		}
		//３Ｄサウンド
		start = 0;
		end = 1;
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#3DSOUNDSTART#") == 0) start = i;
		}
		for (int i = 0;i < strvec.size();i++){
			if ((LPCTSTR)strcmp(strvec[i]->c_str(), "#3DSOUNDEND#") == 0) end = i;
		}
		str = "";
		i = 0;j = 0;
		h = 0;
		while (j != string::npos){
			i = strvec[start + 1]->find(",",i) + 1;
			j = strvec[start + 1]->find(",",i);
			for (int k = i;k < j;k++){
				str = str + strvec[start + 1]->at(k);
			}
			if (str.size() > 0){
				if (h == 0) DSOUND = atol(str.c_str());
			}
			str = "";
			h++;
		}
		for (int i = 0;i < strvec.size();i++){
			delete strvec[i];
		}
		strvec.clear();
		WINDOWED = ScreenMode;		// 1:ウィンドウ・モード, 0:フルスクリーン・モード
		if (WINDOWED == 0 && BackBuffer == 0){
			WIDTH = GetSystemMetrics(SM_CXSCREEN);		// ウィンドウの幅
			HEIGHT = GetSystemMetrics(SM_CYSCREEN);		// ウィンドウの高さ
		}else if (WINDOWED == 0 && BackBuffer == 2){
			WIDTH = GetSystemMetrics(SM_CXSCREEN);		// ウィンドウの幅
			HEIGHT = GetSystemMetrics(SM_CYSCREEN);		// ウィンドウの高さ
		}else{
			WIDTH = WindowSize[0];		// ウィンドウの幅
			HEIGHT = WindowSize[1];		// ウィンドウの高さ
		}
	}else{
		WINDOWED = 0;		// 1:ウィンドウ・モード, 0:フルスクリーン・モード
		WIDTH = 640;		// ウィンドウの幅
		HEIGHT = 480;		// ウィンドウの高さ
		WAIT_V_SYNC = 1;
		FRAME_PER_SECOND = 60;
		DRAW_MODE = 0;
	}
}
//描画種類判定
bool transOK;
//最大プレイ人数
int playMaxNum = 4;
//最大武器数
int weaponMaxNum = 8;
//味方同士の当たり判定
bool partyHit;
//敵同士の当たり判定
bool enemyHit;
//難易度
int difficulty;
//一貫した難易度
byte consistentDifficulty;
//独りプレイ
bool solitaryOn;
//ステータス上限
bool statusLimit;
//素敵な一時カウント
int wonderfulCount;
//エンディングの経験
bool endingExperience;
//クリアした最高難易度
byte difficultyEndMax;
//独りプレイクリア最高難易度
byte solitaryEndMax;
//果し合い難易度
int duelDifficulty;
//果し合い最大武器数
int duelWeaponMaxNum;
//果し合い味方同士の当たり判定
bool duelPartyHit;
//果し合い状態
bool duelOn;
//果し合いタイプ
byte duelType;
//システム時間
int systemTime;
//攻撃バランス
int attackBalance;
//防御バランス
int guardBalance;
//堅さバランス
int hardnessBalance;
//必殺技習得
bool specialLearning;
//攻撃バランス
int duelAttackBalance;
//防御バランス
int duelGuardBalance;
//堅さバランス
int duelHardnessBalance;
//転落敗北判定
bool fallLose;
vector<vector<int> > Palette;			//パレット格納
//色番号
byte transmitPalette;
byte clothesPalette;
byte skinPalette;
byte linePalette;
byte eyePalette;
byte teamPalette;
int JoystickMax;
int JoystickCount;
bool bPolling[16];
bool duelloseon = false;
//格闘場状態
bool battleOn;
int loopNum;
bool nowwallsearch;
int SENum;
int totalSENum;
//ステータス傾向
bool essential;
OSVERSIONINFO osInfo;
BOOL CALLBACK EnumJoyCallback(const DIDEVICEINSTANCE* pdidInstance, VOID* pContext)
{
	HRESULT hr;
	
	//ジョイスティックのインターフェイス取得
	hr = g_pDInputJS->CreateDevice(pdidInstance->guidInstance, &g_pDIDeviceJS[JoystickCount], NULL);
	if (FAILED(hr)) return DIENUM_CONTINUE; 	//列挙の継続
	//ジョイスティックの能力を調べる
	g_diDevCaps.dwSize = sizeof(DIDEVCAPS);
	hr = g_pDIDeviceJS[JoystickCount]->GetCapabilities(&g_diDevCaps);
	if (FAILED(hr)){
		g_pDIDeviceJS[JoystickCount]->Release();
		g_pDIDeviceJS[JoystickCount] = NULL;
		return DIENUM_CONTINUE;
	}
//	return DIENUM_CONTINUE; 	//他のジョイスティックも探す
	return DIENUM_STOP;
}
BOOL CALLBACK EnumJoysticksCallback( const DIDEVICEINSTANCE* pdidInstance, VOID* pContext )
{
	// 列挙されたジョイスティックへのインターフェイスを取得する。
	HRESULT hr = g_pDInputJS->CreateDevice( pdidInstance->guidInstance, &g_pDIDeviceJS[JoystickCount], NULL );
	if SUCCEEDED( hr )
	{
		return ( ++JoystickCount == JoystickMax )?( DIENUM_STOP ):( DIENUM_CONTINUE );
	}
//	return DIENUM_CONTINUE; 	//他のジョイスティックも探す
	return DIENUM_STOP;
}

DIPROPDWORD					diprop;
DIPROPDWORD					dipropJS;
BOOL CALLBACK EnumAxesCallback(LPCDIDEVICEOBJECTINSTANCE lpddoi, LPVOID pvRef)
{
	HRESULT hr;
	
	DIPROPRANGE diprg;
	ZeroMemory(&diprg, sizeof(diprg));
	diprg.diph.dwSize		= sizeof(diprg);
	diprg.diph.dwHeaderSize	= sizeof(diprg.diph);
	diprg.diph.dwObj		= lpddoi->dwType;
	diprg.diph.dwHow		= DIPH_BYID;
	diprg.lMin			= -1000;
	diprg.lMax			= +1000;
	hr = g_pDIDevice->SetProperty(DIPROP_RANGE, &diprop.diph);
	if (FAILED(hr))
		return DIENUM_STOP;
	
	return DIENUM_CONTINUE;
}
BOOL CALLBACK EnumAxesCallbackJS( const DIDEVICEOBJECTINSTANCE* pdidoi, void *pContext )
{
	// 軸の範囲設定
	DIPROPRANGE diprg = { sizeof(DIPROPRANGE), sizeof(DIPROPHEADER) };
	diprg.diph.dwHow = DIPH_BYID; 
	diprg.diph.dwObj = pdidoi->dwType; // Specify the enumerated axis
	diprg.lMin = -1000; 
	diprg.lMax = +1000; 
	
	LPDIRECTINPUTDEVICE8 lpJoy = (LPDIRECTINPUTDEVICE8)pContext;
	
	if FAILED( lpJoy->SetProperty( DIPROP_RANGE, &diprg.diph ) ) return DIENUM_STOP;
	
	return DIENUM_CONTINUE;
}

bool InitJoystick( void )
{
	DWORD i;
	HRESULT hr;
	//===========================================================
	// 使用可能なジョイスティック数
	//===========================================================
	JoystickMax = joyGetNumDevs();
	if ( JoystickMax >= 16 ) JoystickMax = 16;
	
	//===========================================================
	// ジョイスティックの列挙
	//===========================================================
	JoystickCount = 0;
	hr = g_pDInputJS->EnumDevices( DI8DEVCLASS_GAMECTRL, EnumJoysticksCallback, NULL, DIEDFL_ATTACHEDONLY );
	if FAILED( hr )
	{
		for ( i = 0; i < 16; i++ )
		{
			if ( g_pDIDeviceJS[i] != NULL )
			{
				g_pDIDeviceJS[i]->Release();
				g_pDIDeviceJS[i] = NULL;
			}
		}
		return false;
	}
	
	//===========================================================
	// 接続されている全ジョイスティックを初期化する
	//===========================================================
	for ( i = 0; i < JoystickCount; i++ )
	{
	//==========================================
	// データフォーマットの設定
	//==========================================
	hr = g_pDIDeviceJS[i]->SetDataFormat(&c_dfDIJoystick2);
	if FAILED( hr )
	{
		g_pDIDeviceJS[i]->Release();
		g_pDIDeviceJS[i] = NULL;
		continue;
	}
	
	//==========================================
	// 協調レベルの設定
	//==========================================
	hr = g_pDIDeviceJS[i]->SetCooperativeLevel(g_hWnd, DISCL_EXCLUSIVE | DISCL_BACKGROUND );
	if FAILED( hr )
	{
		g_pDIDeviceJS[i]->Release();
		g_pDIDeviceJS[i] = NULL;
		continue;
	}
	dipropJS.diph.dwSize			= sizeof(dipropJS);
	dipropJS.diph.dwHeaderSize	= sizeof(dipropJS.diph);
	dipropJS.diph.dwObj			= 0;
	dipropJS.diph.dwHow			= DIPROPAXISMODE_ABS;
	hr = g_pDIDeviceJS[i]->SetProperty(DIPROP_AXISMODE, &dipropJS.diph);
	

	dipropJS.diph.dwSize			= sizeof(dipropJS);
	dipropJS.diph.dwHeaderSize	= sizeof(dipropJS.diph);
	dipropJS.diph.dwObj			= 0;
	dipropJS.diph.dwHow			= DIPH_DEVICE;
	dipropJS.dwData				= 1000;
	hr = g_pDIDeviceJS[i]->SetProperty(DIPROP_BUFFERSIZE, &dipropJS.diph);
	
	//==========================================
	// 軸モード設定
	//==========================================
	hr = g_pDIDeviceJS[i]->EnumObjects( EnumAxesCallbackJS, (void *)g_pDIDeviceJS[i], DIDFT_AXIS );
	if FAILED( hr )
	{
		g_pDIDeviceJS[i]->Release();
		g_pDIDeviceJS[i] = NULL;
		continue;
	}
	
	//==========================================
	// デバイス情報取得
	//==========================================
	DIDEVCAPS caps = { sizeof(DIDEVCAPS) };
	g_pDIDeviceJS[i]->GetCapabilities( &caps );
	
	// ポーリングが必要か調べる
	if ( caps.dwFlags & (DIDC_POLLEDDATAFORMAT & DIDC_POLLEDDEVICE) )
	{
		bPolling[i] = true;
	}
	else
	{
		bPolling[i] = false;
	}
	
	//==========================================
	// 入力制御開始
	//==========================================
		g_pDIDeviceJS[i]->Acquire();
	}
	
	return true;
}

/*-------------------------------------------
	D3Dに管理されないオブジェクトの初期化
--------------------------------------------*/
HRESULT InitD3DObject(void)
{
	// スプライトの処理
	if (g_pSprite)
		g_pSprite->OnResetDevice();

	return S_OK;
}

/*-------------------------------------------
	D3Dに管理されないオブジェクトの終了処理
--------------------------------------------*/
HRESULT CleanupD3DObject(void)
{
	// スプライトの処理
	if (g_pSprite)
		g_pSprite->OnLostDevice();

	return S_OK;
}
BYTE						diKeyState[256];
Keyinput					*keyinp;

CScreen						*g_pScreen = NULL;
	HDC hdc;


//====================================================================
//			関数のプロトタイプ宣言
//====================================================================
LRESULT CALLBACK MainWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK MainWndProc2(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

//-----------------------------------------------------------------------------
// 関数名　：　InitRender()
// 機能概要：　描画の設定など
//-----------------------------------------------------------------------------
void InitRender(void)
{
	if (DRAW_MODE == 0){
	    // アルファ・ブレンディングを行う
	    g_pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	    // 透過処理を行う
	    g_pD3DDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	}
}


//====================================================================
//			メインルーチン(エントリポイント)
//====================================================================
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	activeOn = true;
SystemInit();
	DeleteObject(hbrush);
	hbrush = CreateSolidBrush(RGB(0, 0, 0));
//DRAW_MODE = 1;
	HRESULT hr;
	
string str = "ここ違います。";
string str2;
stringstream jNum;
bool but = false;
char cha[100];
	int trr = 54;
	int counts = 0;
	double keyy = 3.0;
	osInfo.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	// OS Version 取得
	GetVersionEx(&osInfo);	
	ZeroMemory(&g_D3DPP, sizeof(g_D3DPP));
	g_D3DPP.Windowed				= FALSE;				//ウィンドウモード指定
	g_D3DPP.SwapEffect			= D3DSWAPEFFECT_DISCARD;	//スワップエフェクト
	g_D3DPP.BackBufferFormat		= D3DFMT_UNKNOWN;		//バックバッファのフォーマット
	
	
	if(!g_pFormat)
		return -1;

	// アプリケーション に関する初期化
	if (DRAW_MODE == 1){
/*		switch(g_pFormat->Init(MainWndProc, hInstance, nCmdShow, WINDOW_NAME, MENU_SETTING, SAVE_CONFIG, CONFIG_FILE_PATH,
							WAIT_V_SYNC, WINDOWED, WIDTH, HEIGHT, FILTERING_ON, ACTIVE_SOUND, &g_pSprite))
		{
		case -1:	// エラーが発生したので終了
			SET_ERR_MSG(TEXT("g_pFormat->Init FAILED"));
			return -1;
		case -2:	// 二重起動されたので終了
			::MessageBox(g_pFormat->GetHWND(), TEXT("すでに同じプログラムが実行されています。"), TEXT("エラー"), MB_OK | MB_ICONERROR);
			return -2;
		}
*/		WNDCLASS wc;
		MSG msg;
	
		wc.style		= CS_HREDRAW | CS_VREDRAW;
		wc.lpfnWndProc	= MainWndProc;
		wc.cbClsExtra	= 0;
		wc.cbWndExtra	= 0;
		wc.hInstance	= hInstance;
		wc.hIcon		= LoadIcon(hInstance , "IDI_ICON1");
		wc.hCursor	= LoadCursor(NULL , IDC_ARROW);
		wc.hbrBackground	= (HBRUSH)(GetStockObject(WHITE_BRUSH));
		wc.lpszMenuName	= NULL;
		wc.lpszClassName	= WINDOW_NAME;
	
		if (!RegisterClass(&wc)) return 0;
		if (FindWindow(WINDOW_NAME , TEXT("jidaigeki")) != NULL){ /* 二重起動防止 */
			MessageBox(NULL, "すでに同じプログラムが実行されています。", "エラー", MB_OK | MB_ICONERROR);
			return FALSE;
		}
		
		int windowMode;
		if (WINDOWED == 0) windowMode = WS_POPUP | WS_VISIBLE;
		else windowMode = WS_OVERLAPPEDWINDOW ^ WS_THICKFRAME ^ WS_MAXIMIZEBOX | WS_VISIBLE;
		g_hWnd = CreateWindow(
			WINDOW_NAME , TEXT("jidaigeki") ,
			windowMode,
			(GetSystemMetrics(SM_CXSCREEN) / 2) - (WIDTH / 2) , (GetSystemMetrics(SM_CYSCREEN) / 2) - (HEIGHT / 2),
			WIDTH  , HEIGHT, 
			NULL , NULL , hInstance , NULL
		);
	}else{
		switch(g_pFormat->Init(MainWndProc2, hInstance, nCmdShow, WINDOW_NAME, MENU_SETTING, SAVE_CONFIG, CONFIG_FILE_PATH,
							WAIT_V_SYNC, WINDOWED, WIDTH, HEIGHT, FILTERING_ON, ACTIVE_SOUND, &g_pSprite))
		{
		case 1:		// グラフィックボードが、ハードウェアＴ＆Ｌに対応していない
			if(HARDWARE_TL_MSG){
				string strss;
				ofstream fo;				//ファイル出力
				strss = "グラフィックボードが、ハードウェアＴ＆Ｌに対応していません。\n処理落ちするようでしたら、\n描画方式をGDIに変更することをおすすめします。";
				fo.open("注意.txt");
				fo.write(strss.c_str(), strss.size());
				fo.close();
			}
//				::MessageBox(g_pFormat->GetHWND(), TEXT("グラフィックボードが、ハードウェアＴ＆Ｌに対応していません。\n")
//						TEXT("続行することは出来ますが、処理落ちするかもしれません。\n描画方式をGDIに変更することをおすすめします。"), TEXT("注意"), MB_OK | MB_ICONWARNING);
			break;
		case 2:		// グラフィックボードが、３Ｄハードウェア・アクセラレーションに対応していない
			if(HARDWARE_TL_MSG){
				string strss;
				ofstream fo;				//ファイル出力
				strss = "グラフィックボードが、３Ｄハードウェア・アクセラレーションに対応していません。\n処理落ちするようでしたら、\n描画方式をGDIに変更することをおすすめします。";
				fo.open("注意.txt");
				fo.write(strss.c_str(), strss.size());
				fo.close();
			}
//				::MessageBox(g_pFormat->GetHWND(), TEXT("グラフィックボードが、３Ｄハードウェア・アクセラレーションに対応していません。\n")
//						TEXT("続行することは出来ますが、処理落ちする可能性が高いと思われます。\n描画方式をGDIに変更することをおすすめします。"), TEXT("注意"), MB_OK | MB_ICONWARNING);
			break;
		case -1:	// エラーが発生したので終了
			char chaa[200];
			char chaaa[200];
			sprintf(chaaa, "ゲームを始められません");
			sprintf(chaa, "解像度の変更が出来ない可能性があります。\nsystem.txtでバックバッファのサイズをモニタの解像度サイズに合わせる設定にするかウィンドウモードに設定すると起動できるようになります。");
			MessageBox(NULL,chaa,chaaa,MB_OK);
			SET_ERR_MSG(TEXT("g_pFormat->Init FAILED"));
			return -1;
		case -2:	// 二重起動されたので終了
			::MessageBox(g_pFormat->GetHWND(), TEXT("すでに同じプログラムが実行されています。"), TEXT("エラー"), MB_OK | MB_ICONERROR);
			return -2;
		}
	}
	g_D3DPP.PresentationInterval = D3DPRESENT_INTERVAL_DEFAULT;
	g_D3DPP.FullScreen_RefreshRateInHz = D3DPRESENT_RATE_DEFAULT;
//	g_D3DPP.BackBufferWidth = 640;
//	g_D3DPP.BackBufferHeight = 480;

	// ＦＰＳ(１秒間のフレーム数)をセット
	g_pFormat->SetFPS(FRAME_PER_SECOND);


/*	// DirectMusic に関する初期化
	if(FAILED(g_pMusic->Init(g_pFormat->GetHWND(), 0, WAV_MAX))){
		SET_ERR_MSG(TEXT("g_pMusic->Init FAILED"));
		return -1;
	}
*/	
	
	
/*
	// DirectInput に関する初期化
	if(FAILED(g_pInput->Init(hInstance, g_pFormat->GetHWND(), INPUT_DEVICE, PLAYER_MAX, g_pFormat->Get_pWindowed()))){
		SET_ERR_MSG(TEXT("g_pInput->Init FAILED"));
		return -1;
	}

	// キー情報を設定する
	if(g_pFormat->IsReadConfigFile())	// コンフィグ・ファイルから読み込んでいる場合
		g_pInput->SetConfig(KEY_MAX, g_pFormat->Get_pConfig()->GetKeyboard(), g_pFormat->Get_pConfig()->GetJoystick());
	else	// コンフィグ・ファイルから読み込んでいない場合
		g_pInput->SetConfig(KEY_MAX, KEY0, KEY1, KEY2, KEY3, KEY4, KEY5, KEY6, KEY7, KEY8, KEY9,
									JOY0, JOY1, JOY2, JOY3, JOY4, JOY5, JOY6, JOY7, JOY8, JOY9);
*/
	// ウィンドウハンドル・ポインタのゲット
	if (DRAW_MODE == 0) g_hWnd = g_pFormat->GetHWND();
	if (DRAW_MODE == 0) g_pD3DDevice = g_pFormat->GetLPDIRECT3DDEVICE9();
	g_pMouse = g_pInput->Get_pMouse();
	
//	if (WINDOWED == 0) SetWindowLong(g_hWnd, GWL_STYLE, WS_POPUP | WS_VISIBLE);


//サウンド再生
	hr = CoInitialize(NULL);
	if (FAILED(hr)) str = "ここです！";
	//インターフェイス取得
	hr = CoCreateInstance(CLSID_DirectMusicPerformance, NULL, CLSCTX_INPROC,
			IID_IDirectMusicPerformance8, (void**)&g_pPerformance);
	//シンセサイザー初期化
	hr = g_pPerformance->InitAudio(
			NULL,
			NULL,
			g_hWnd,
	//		DMUS_APATH_SHARED_STEREOPLUSREVERB,		//音響あり
			DMUS_APATH_DYNAMIC_STEREO,				//音響なし
			64,
			DMUS_AUDIOF_ALL,
			NULL);
	hr = g_pPerformance->GetDefaultAudioPath(&g_pDefAudioPath);
	//ボリューム設定
	long nVolume = 1000;
	hr = g_pPerformance->SetGlobalParam(GUID_PerfMasterVolume, (void*)&nVolume, sizeof(long));
	hr = CoCreateInstance(CLSID_DirectMusicLoader, NULL,
			CLSCTX_INPROC, IID_IDirectMusicLoader8, (void**)&g_pLoader);
	DWORD i = GetCurrentDirectory(MAX_PATH, strPath);
	if (i == 0 || MAX_PATH < i){
		return 0;
	}
	//マルチバイト文字をUNICODEに
	MultiByteToWideChar(CP_ACP, 0, strPath, -1, wstrSearchPath, MAX_PATH);
	//ローダーに検索パス設定
	hr = g_pLoader->SetSearchDirectory(GUID_DirectMusicAllTypes,
										wstrSearchPath, FALSE);

	// IDirectSound8インターフェイスの取得
	hr = DirectSoundCreate8(NULL, &pDirectSound, NULL);
	if (FAILED(hr))
	{
	    MessageBox(NULL, "IDirectSound8インターフェイスの取得に失敗", "Error", MB_OK);
		return false;
	}
	//ここで協調レベルを設定
	hr = pDirectSound->SetCooperativeLevel(g_hWnd, DSSCL_PRIORITY);
	if (FAILED(hr))
	{
	    // 協調レベルの設定に失敗
		MessageBox(NULL, "協調レベルの設定に失敗", "Error", MB_OK);
		return false;
	}
	
	//3Dサウンド
	// プライマリ・バッファの作成
	// DSBUFFERDESC構造体を設定
	DSBUFFERDESC dsbdesc; 
	ZeroMemory(&dsbdesc, sizeof(DSBUFFERDESC));
	dsbdesc.dwSize = sizeof(DSBUFFERDESC); 
	// プライマリ・バッファを指定
	dsbdesc.dwFlags = DSBCAPS_CTRL3D | DSBCAPS_PRIMARYBUFFER;
	dsbdesc.dwBufferBytes = 0;
	dsbdesc.lpwfxFormat = NULL;
	
	// バッファを作る
	LPDIRECTSOUNDBUFFER pDSPrimary = NULL;
	hr = pDirectSound->CreateSoundBuffer(&dsbdesc, &pDSPrimary, NULL); 
	if (FAILED(hr))
	{
	    // バッファの作成に失敗
		MessageBox(NULL, "プライマリ・バッファの作成に失敗", "Error", MB_OK);
	}
	
	// リスナーの作成
	hr = pDSPrimary->QueryInterface(IID_IDirectSound3DListener8, (LPVOID*)&pDSListener);
	if (FAILED(hr))
	{
		MessageBox(NULL, "リスナーの作成に失敗", "Error", MB_OK);
	}
	
	// リスナーのパラメータ設定
	pDSListener->SetPosition(0, 0, 0, DS3D_IMMEDIATE);	// 位置(0,0,0)
	pDSListener->SetVelocity(0, 0, 0, DS3D_IMMEDIATE);	// 速度(0,0,0)
	pDSListener->SetOrientation(0, 0, 1.0f, 0, 1.0f, 0, DS3D_IMMEDIATE);	// 前(0,0,1)上(0,1,0)
	pDSListener->SetRolloffFactor(0.2f, DS3D_IMMEDIATE);	// ロールオフ標準
	pDSListener->SetDopplerFactor(DS3D_MAXDOPPLERFACTOR, DS3D_IMMEDIATE);	// ドップラー効果最大

	sound[0] = new EffectSound("Sounds/punch.wav", false);
	sound[1] = new EffectSound("Sounds/kick.wav", false);
	sound[2] = new EffectSound("Sounds/hit1.wav", false);
	sound[3] = new EffectSound("Sounds/hit2.wav", false);
	sound[4] = new EffectSound("Sounds/hit3.wav", false);
	sound[5] = new EffectSound("Sounds/guard.wav", false);
	sound[6] = new EffectSound("Sounds/weapon01.wav", false);
	sound[7] = new EffectSound("Sounds/weapon02.wav", false);
	sound[8] = new EffectSound("Sounds/weapon03.wav", false);
	sound[9] = new EffectSound("Sounds/catch0.wav", false);
	sound[10] = new EffectSound("Sounds/down0.wav", false);
	sound[11] = new EffectSound("Sounds/weapon04.wav", false);
	sound[12] = new EffectSound("Sounds/weapon05.wav", false);
	sound[13] = new EffectSound("Sounds/weapon06.wav", false);
	sound[14] = new EffectSound("Sounds/weapon07.wav", false);
	sound[15] = new EffectSound("Sounds/jump.wav", false);
	sound[16] = new EffectSound("Sounds/weapon08.wav", false);
	sound[17] = new EffectSound("Sounds/weapon09.wav", false);
	sound[18] = new EffectSound("Sounds/weapon10.wav", false);
	sound[19] = new EffectSound("Sounds/weapon11.wav", false);
	sound[20] = new EffectSound("Sounds/weapon12.wav", false);
	sound[21] = new EffectSound("Sounds/water.wav", false);
	sound[22] = new EffectSound("Sounds/start.wav", false);
	sound[23] = new EffectSound("Sounds/select.wav", false);

	sound[25] = new EffectSound("Sounds/special00.wav", false);
	sound[26] = new EffectSound("Sounds/special01.wav", false);
	sound[27] = new EffectSound("Sounds/hit4.wav", false);
	sound[28] = new EffectSound("Sounds/special02.wav", false);
	sound[29] = new EffectSound("Sounds/special03.wav", false);
	sound[30] = new EffectSound("Sounds/special04.wav", false);
	sound[31] = new EffectSound("Sounds/special05.wav", false);
	sound[32] = new EffectSound("Sounds/special06.wav", false);
	sound[33] = new EffectSound("Sounds/remove.wav", false);
	sound[34] = new EffectSound("Sounds/out.wav", false);
	sound[35] = new EffectSound("Sounds/special07.wav", false);
	sound[36] = new EffectSound("Sounds/coin0.wav", false);
	sound[37] = new EffectSound("Sounds/coin1.wav", false);
	sound[38] = new EffectSound("Sounds/up.wav", false);
	sound[39] = new EffectSound("Sounds/transfer.wav", false);
	sound[40] = new EffectSound("Sounds/weapon13.wav", false);
	sound[41] = new EffectSound("Sounds/special08.wav", false);
	sound[42] = new EffectSound("Sounds/special09.wav", false);
	sound[43] = new EffectSound("Sounds/special10.wav", false);
	sound[44] = new EffectSound("Sounds/hit5.wav", false);
	sound[45] = new EffectSound("Sounds/special11.wav", false);
	sound[46] = new EffectSound("Sounds/bet.wav", false);
	sound[47] = new EffectSound("Sounds/special12.wav", false);
	sound[48] = new EffectSound("Sounds/special13.wav", false);
	sound[49] = new EffectSound("Sounds/down1.wav", false);
	sound[50] = new EffectSound("Sounds/special14.wav", false);
	sound[51] = new EffectSound("Sounds/special15.wav", false);
	sound[52] = new EffectSound("Sounds/special16.wav", false);
	sound[53] = new EffectSound("Sounds/special17.wav", false);
	sound[54] = new EffectSound("Sounds/special18.wav", false);
	sound[55] = new EffectSound("Sounds/special19.wav", false);
	sound[56] = new EffectSound("Sounds/hit6.wav", false);
	sound[57] = new EffectSound("Sounds/explosion.wav", false);
	sound[58] = new EffectSound("Sounds/special20.wav", false);
	sound[59] = new EffectSound("Sounds/special21.wav", false);
	sound[60] = new EffectSound("Sounds/special22.wav", false);
	sound[61] = new EffectSound("Sounds/special23.wav", false);
	sound[62] = new EffectSound("Sounds/special24.wav", false);
	sound[63] = new EffectSound("Sounds/special25.wav", false);
	sound[64] = new EffectSound("Sounds/hit7.wav", false);
	sound[65] = new EffectSound("Sounds/gong.wav", false);
	sound[66] = new EffectSound("Sounds/catch1.wav", false);
	sound[67] = new EffectSound("Sounds/hit8.wav", false);
	sound[68] = new EffectSound("Sounds/launcher.wav", false);
	sound[69] = new EffectSound("Sounds/trap0.wav", false);
	sound[70] = new EffectSound("Sounds/hit9.wav", false);
	sound[71] = new EffectSound("Sounds/count.wav", false);
	sound[72] = new EffectSound("Sounds/timeout.wav", false);
	sound[73] = new EffectSound("Sounds/special26.wav", false);
	sound[74] = new EffectSound("Sounds/weapon14.wav", false);
	sound[75] = new EffectSound("Sounds/weapon15.wav", false);
	sound[76] = new EffectSound("Sounds/special27.wav", false);
	sound[77] = new EffectSound("Sounds/weapon16.wav", false);



	
	
//キー入力
	hr = DirectInput8Create(hInstance, DIRECTINPUT_VERSION, IID_IDirectInput8, (void**)&g_pDInput, NULL);
	if (FAILED(hr)) str = "ここです！";
	hr = g_pDInput->CreateDevice(GUID_SysKeyboard, &g_pDIDevice, NULL);
	hr = g_pDIDevice->SetDataFormat(&c_dfDIKeyboard);
	hr = g_pDIDevice->SetCooperativeLevel(g_hWnd, DISCL_NONEXCLUSIVE | DISCL_BACKGROUND);

	diprop.diph.dwSize			= sizeof(diprop);
	diprop.diph.dwHeaderSize	= sizeof(diprop.diph);
	diprop.diph.dwObj			= 0;
	diprop.diph.dwHow			= DIPROPAXISMODE_ABS;
	hr = g_pDIDevice->SetProperty(DIPROP_AXISMODE, &diprop.diph);
	
	hr = g_pDIDevice->EnumObjects(EnumAxesCallback, NULL, DIDFT_AXIS);

	diprop.diph.dwSize			= sizeof(diprop);
	diprop.diph.dwHeaderSize	= sizeof(diprop.diph);
	diprop.diph.dwObj			= 0;
	diprop.diph.dwHow			= DIPH_DEVICE;
	diprop.dwData				= 1000;
	hr = g_pDIDevice->SetProperty(DIPROP_BUFFERSIZE, &diprop.diph);
	g_pDIDevice->Acquire();

//ジョイスティック入力

	//インターフェイス取得
	hr = DirectInput8Create(hInstance, DIRECTINPUT_VERSION, IID_IDirectInput8, (void**)&g_pDInputJS, NULL);
	InitJoystick();
	int *keyX = new int[JoystickCount];
	int *keyY = new int[JoystickCount];
	for (int i = 0;i < JoystickCount;i++){
		keyX[i] = 0;
		keyY[i] = 0;
	}
	keyinp = new Keyinput(JoystickCount);

	// 最初の画面処理クラスを作成
	hdc = GetDC(g_hWnd);
//	g_pScreen = new CScreenInit();
	g_pScreen = new CScreenStage();
	ReleaseDC(g_hWnd, hdc);


	MSG				msg;
	DWORD			dwNowTime;					// 現在時刻
	DWORD			dwOldTime = 0;				// 前回描画時刻

	// 描画の設定
	InitRender();
	HACCEL hAccelTable;
	//意味はない
	hAccelTable = LoadAccelerators(hInstance, TEXT("JIDAIGEKI"));
	
//	while (GetMessage(&msg, NULL, 0, 0) > 0) DispatchMessage(&msg);
	
	// メッセージループ(初期設定では、1/60秒毎に処理する)
	while(1)
//	while (GetMessage(&msg, NULL, 0, 0) > 0)
	{
		if(::PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE))
//		if(false)
		{
//			if(!::TranslateAccelerator(g_pFormat->GetHWND(), g_pFormat->GetHACCEL(), &msg))
//			if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg)) 
			if (!GetMessage(&msg, NULL, 0, 0)) 
			{
				if(msg.message == WM_QUIT)
					break;
			}
			::TranslateMessage(&msg);		// 仮想キーメッセージを文字メッセージへ変換
			::DispatchMessage(&msg);		// ウィンドウプロシージャへメッセージをディスパッチ(送出)
		}
		else
		{
			if (DRAW_MODE == 0){
				if (!g_pFormat->IsActive() && ::GetMessage(&msg, NULL, 0, 0))
				{
	//				if(!::TranslateAccelerator(g_pFormat->GetHWND(), g_pFormat->GetHACCEL(), &msg))
					if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg)) 
					{
						if(msg.message == WM_QUIT)
							break;
						::TranslateMessage(&msg);	// 仮想キーメッセージを文字メッセージへ変換
						::DispatchMessage(&msg);	// ウィンドウプロシージャへメッセージをディスパッチ(送出)
						if(msg.message != WM_PAINT)
							continue;
					}
				}
			}else{
				if (!activeOn && ::GetMessage(&msg, NULL, 0, 0))
				{
	//				if(!::TranslateAccelerator(g_pFormat->GetHWND(), g_pFormat->GetHACCEL(), &msg))
					if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg)) 
					{
						if(msg.message == WM_QUIT)
							break;
						::TranslateMessage(&msg);	// 仮想キーメッセージを文字メッセージへ変換
						::DispatchMessage(&msg);	// ウィンドウプロシージャへメッセージをディスパッチ(送出)
						if(msg.message != WM_PAINT)
							continue;
					}
				}
			}

			dwNowTime = ::timeGetTime();		// 現在時刻獲得
			if(dwNowTime - dwOldTime >= (DWORD)g_pFormat->GetFlameTime())	// FPSの制御
			{
#ifdef	DRAW_CAPTION
				if(g_pFormat->IsWindowed())
					// キャプションバーへの描画(ＦＰＳ計測、メモリ容量表示など)
					g_pFormat->DrawCaption(dwNowTime);
#endif

				dwOldTime = dwNowTime;


				// 協調レベル ステータスの報告
//				switch(g_pFormat->GetLPDIRECT3DDEVICE9()->TestCooperativeLevel())
				switch(-1)
				{
				case D3DERR_DEVICELOST:
					break;

				case D3DERR_DEVICENOTRESET:
					g_pScreen->Release();		// 解放処理(各画面)
					g_pFormat->Release();		// 解放処理(アプリケーション)
					if(FAILED(g_pFormat->GetLPDIRECT3DDEVICE9()->Reset(g_pFormat->Get_pPresentParams())))
					{
						// バックバッファのフォーマットを切り替える
	/*					if(FAILED(g_pFormat->ChangeBackBufferFormat()))
						{
							SET_ERR_MSG(TEXT("D3DERR_DEVICENOTRESET ChangeBackBufferFormat Error"));
							break;
						}
	*/				}
	//				g_pFormat->InitRender();	// 描画の初期設定等(アプリケーション)
					g_pScreen->InitRender();	// 描画の初期設定等(各画面)
					break;

				default:
#ifdef	_DEBUG
					if (DRAW_MODE == 0){
						if(!g_pFormat->GetLPDIRECT3D9()){
							SET_ERR_MSG(TEXT("LPDIRECT3D9 FAILED"));
							break;
						}
						if(!g_pFormat->GetLPDIRECT3DDEVICE9()){
							SET_ERR_MSG(TEXT("LPDIRECT3DDEVICE9 FAILED"));
							break;
						}
						
						hr = g_pD3DDevice->TestCooperativeLevel();
						if (FAILED(hr)){
//							if (hr == D3DERR_DEVICELOST) return true;
//							if (hr != D3DERR_DEVICENOTRESET) return false;
//							CleanupD3DObject();
//							hr = g_pD3DDevice->Reset(&g_D3DPP);
							if (FAILED(hr)){
//								if (hr == D3DERR_DEVICELOST) return true;
//								return false;
							}
//							InitD3DObject();
						}
					}
#endif

					//g_pInput->Detect();			// キーボード入力等の検出
					
					keyinp->keyClear();
					while (true)
					{
						DIDEVICEOBJECTDATA			od;
						DWORD		dwItems = 1;			//一度に一つのデータを取得
						hr = g_pDIDevice->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), &od, &dwItems, 0);
						if (hr == DIERR_INPUTLOST)
							g_pDIDevice->Acquire();
						else if (FAILED(hr) || dwItems == 0)
							break;		//データが読めないか存在しない
						else
						{
							//取得したデータ別に処理を行う
							if (activeOn) keyinp->keyCheck(od.dwOfs);
						}
					}
					//ジョイパッド
					for(int i = 0;i < JoystickCount;i++){
						jNum << i;
						while (true)
						{
							DIDEVICEOBJECTDATA			od;
							DWORD		dwItems = 1;			//一度に一つのデータを取得
							hr = g_pDIDeviceJS[i]->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), &od, &dwItems, 0);
							if (hr == DIERR_INPUTLOST)
								g_pDIDeviceJS[i]->Acquire();
							else if (FAILED(hr) || dwItems == 0)
								break;		//データが読めないか存在しない
							else
							{
								if (activeOn){
									//取得したデータ別に処理を行う
									switch (od.dwOfs)
									{
										case DIJOFS_X:
		/*				if (i == 1){
							sprintf(cha, "%d", (int)(od.dwData));
							TextOut(hdc, 340, 210, cha, lstrlen(cha));
							sprintf(cha, "%fd", (int)(od.dwData));
							TextOut(hdc, 340, 230, cha, lstrlen(cha));
							sprintf(cha, "%d", DIJOFS_X);
							TextOut(hdc, 340, 310, cha, lstrlen(cha));
							sprintf(cha, "%fd", DIJOFS_X);
							TextOut(hdc, 340, 330, cha, lstrlen(cha));
							wsprintf(cha, "%d", od.dwData);
							TextOut(hdc, 340, 410, cha, lstrlen(cha));
							wsprintf(cha, "%fd", od.dwData);
							TextOut(hdc, 340, 430, cha, lstrlen(cha));
						}
		*/										if ((int)(od.dwData) >= 500 && keyX[i] == 0){
												keyinp->keyCheck("J_RIGHT", i);
												keyX[i] = 1;
											}else if ((int)(od.dwData) <= -500 && keyX[i] == 0){
												keyinp->keyCheck("J_LEFT", i);
												keyX[i] = -1;
											}else if ((int)(od.dwData) >= 500 && keyX[i] == -1){
												keyinp->keyCheck("J_RIGHT", i);
												keyinp->keyCheck("J_LEFT", i);
												keyX[i] = 1;
											}else if ((int)(od.dwData) <= -500 && keyX[i] == 1){
												keyinp->keyCheck("J_RIGHT", i);
												keyinp->keyCheck("J_LEFT", i);
												keyX[i] = -1;
											}else if (keyX[i] == 1){
												keyinp->keyCheck("J_RIGHT", i);
												keyX[i] = 0;
											}else if (keyX[i] == -1){
												keyinp->keyCheck("J_LEFT", i);
												keyX[i] = 0;
											}
											break;
										case DIJOFS_Y:
											if ((int)(od.dwData) >= 500 && keyY[i] == 0){
												keyinp->keyCheck("J_DOWN", i);
												keyY[i] = 1;
											}else if ((int)(od.dwData) <= -500 && keyY[i] == 0){
												keyinp->keyCheck("J_UP", i);
												keyY[i] = -1;
											}else if ((int)(od.dwData) >= 500 && keyY[i] == -1){
												keyinp->keyCheck("J_DOWN", i);
												keyinp->keyCheck("J_UP", i);
												keyY[i] = 1;
											}else if ((int)(od.dwData) <= -500 && keyY[i] == 1){
												keyinp->keyCheck("J_DOWN", i);
												keyinp->keyCheck("J_UP", i);
												keyY[i] = -1;
											}else if (keyY[i] == 1){
												keyinp->keyCheck("J_DOWN", i);
												keyY[i] = 0;
											}else if (keyY[i] == -1){
												keyinp->keyCheck("J_UP", i);
												keyY[i] = 0;
											}
											break;
										case DIJOFS_BUTTON0:
											keyinp->keyCheck("J_B0", i);
											break;
										case DIJOFS_BUTTON1:
											keyinp->keyCheck("J_B1", i);
											break;
										case DIJOFS_BUTTON2:
											keyinp->keyCheck("J_B2", i);
											break;
										case DIJOFS_BUTTON3:
											keyinp->keyCheck("J_B3", i);
											break;
										case DIJOFS_BUTTON4:
											keyinp->keyCheck("J_B4", i);
											break;
										case DIJOFS_BUTTON5:
											keyinp->keyCheck("J_B5", i);
											break;
										case DIJOFS_BUTTON6:
											keyinp->keyCheck("J_B6", i);
											break;
										case DIJOFS_BUTTON7:
											keyinp->keyCheck("J_B7", i);
											break;
										case DIJOFS_BUTTON8:
											keyinp->keyCheck("J_B8", i);
											break;
										case DIJOFS_BUTTON9:
											keyinp->keyCheck("J_B9", i);
											break;
										case DIJOFS_BUTTON10:
											keyinp->keyCheck("J_B10", i);
											break;
										case DIJOFS_BUTTON11:
											keyinp->keyCheck("J_B11", i);
											break;
										case DIJOFS_BUTTON12:
											keyinp->keyCheck("J_B12", i);
											break;
										case DIJOFS_BUTTON13:
											keyinp->keyCheck("J_B13", i);
											break;
										case DIJOFS_BUTTON14:
											keyinp->keyCheck("J_B14", i);
											break;
										case DIJOFS_BUTTON15:
											keyinp->keyCheck("J_B15", i);
											break;
									}
								}
							}
						}
					}
					
					

//					g_pOggVorbis->Move();		// BGM の処理(Fade 関係)

					hdc = GetDC(g_hWnd);
					totalSENum = 0;
					g_pScreen->Main();			// 各画面へ
					if (DRAW_MODE == 1) InvalidateRect(g_hWnd, NULL, FALSE);
					
//					hdc = GetDC(g_hWnd);
					
	//				TextOut(hdc, 120, 30, DXGetErrorDescription9(hr), lstrlen(DXGetErrorDescription9(hr)));
	//				TextOut(hdc, 120, 50, (LPCTSTR)str.c_str(), str.size());
					ReleaseDC(g_hWnd, hdc);
					break;
				}
			}
			else if(dwNowTime < dwOldTime)
				dwOldTime = 0;
			else
//#if	WAIT_V_SYNC == 1
if (WAIT_V_SYNC == 1){
				// CPU に負担を掛けないように余分な時間は眠らす
				::Sleep(g_pFormat->GetFlameTime() - (dwNowTime - dwOldTime));
//#else
}else{
				g_pFormat->Sleep(g_pFormat->GetFlameTime() - (dwNowTime - dwOldTime));
//#endif
}

			if(g_pError->IsString())
				break;
		}
//		TranslateMessage(&msg);
//		DispatchMessage(&msg);
	}

	delete g_pScreen;	// 現在の画面処理クラスを削除
	g_pScreen = NULL;

	// エラーがある場合、メッセージボックスを表示する
	g_pError->MessageBox(g_pFormat->GetHWND());

	return msg.wParam;
}

	int ii = 20;

//====================================================================
//			ウィンドウプロシージャ(メッセージを処理する関数)
//====================================================================
//GDIモード
LRESULT CALLBACK MainWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
//	HDC hdc;
	PAINTSTRUCT ps;
	RECT rect;
	DWORD dwID;
//	char cha[100];
//	sprintf(cha, "ためし%d", VER_PLATFORM_WIN32_NT);
	DEVMODE devMode;
	LONG lResult;
	switch(msg)
	{
//	case WM_DESTROY:
//		PostQuitMessage(0);
//		break;
	case WM_CREATE:
		g_hWnd = hWnd;
		devMode.dmSize = sizeof(DEVMODE);
		devMode.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
		devMode.dmPelsWidth = WIDTH;
		devMode.dmPelsHeight = HEIGHT;
		if (WINDOWED == 0){
			ShowCursor(FALSE);		//カーソルを隠す
			fullScreenOn = true;
//			SetWindowLongPtr(hWnd, GWL_STYLE, WS_POPUP);		//枠なしに設定
			lResult = ChangeDisplaySettings(&devMode , CDS_FULLSCREEN);
			if (lResult != DISP_CHANGE_SUCCESSFUL)
				MessageBox(hWnd , TEXT("ディスプレイの設定を変更できません") , NULL , MB_OK);
			SetWindowLongPtr(hWnd, GWL_STYLE, WS_POPUP);		//枠なしに設定
			MoveWindow(hWnd, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), FALSE);		//左上に移動
		}else if (WINDOWED == 1){
			fullScreenOn = false;
			MoveWindow(hWnd, (GetSystemMetrics(SM_CXSCREEN) / 2) - (WIDTH / 2) - GetSystemMetrics(SM_CXFIXEDFRAME), (GetSystemMetrics(SM_CYSCREEN) / 2) - (HEIGHT / 2) - GetSystemMetrics(SM_CYCAPTION), WIDTH + (GetSystemMetrics(SM_CXFIXEDFRAME) * 2), HEIGHT + GetSystemMetrics(SM_CYCAPTION) + (GetSystemMetrics(SM_CYFIXEDFRAME) * 2), FALSE);
		}
		break;
	case WM_PAINT:
		if (DRAW_MODE == 1){
			if (g_pScreen){
				GetClientRect(hWnd, &rect);
				hdc = BeginPaint(hWnd, &ps);
				StretchBlt(hdc, (WIDTH - g_pScreen->surfacebmp.bmWidth * HEIGHT / g_pScreen->surfacebmp.bmHeight) / 2, 0, g_pScreen->surfacebmp.bmWidth * HEIGHT / g_pScreen->surfacebmp.bmHeight, HEIGHT, g_pScreen->hdcSurface, 0, 0, g_pScreen->surfacebmp.bmWidth, g_pScreen->surfacebmp.bmHeight, SRCCOPY);
	//			if (ii > 640) ii = 0;
	//			TextOut(hdc, 0, 0, cha, lstrlen(cha));
				EndPaint(hWnd, &ps);
			}
			break;
		}
	case WM_SYSCOMMAND:	//スクリーンセーバー、待機状態阻止
		if (wParam == SC_SCREENSAVE){
	    	return 1;
		}else if (wParam == SC_MONITORPOWER && (lParam == 1 || lParam == 2)){
//			SetCursorPos(1, 1);
	    	return 1;
	    }
		return ::DefWindowProc(hWnd, msg, wParam, lParam);
	case WM_CHAR:								// 文字入力
		g_pChar->EventChar(wParam, lParam);
		break;
	case WM_IME_ENDCOMPOSITION:					// IMEの変換終了
		g_pChar->EventImeEndComposition(hWnd);
		break;
	case WM_IME_NOTIFY:							// IME通知
		g_pChar->EventImeNotify();
		break;
#if		MENU_BAR != 0
	case WM_MENUSELECT:							// メニュー項目を選択
/*		if(SUCCEEDED(g_pFormat->GetLPDIRECT3DDEVICE9()->TestCooperativeLevel()))
			if(g_pScreen)
				g_pScreen->Draw();
		if(!g_pFormat->IsWindowed())
			::DrawMenuBar(hWnd);
*/		break;
#endif	// MENU_BAR
#if		POPUP_MENU != 0
	case WM_RBUTTONUP:							// 右クリックされた
//		if(g_pFormat->IsWindowed())
//			g_pFormat->TrackPopupMenu(hWnd, lParam);// ポップアップメニューを表示
		break;
#endif	// POPUP_MENU
	case WM_COMMAND:							// メニュー、コントロール、またはアクセラレータから
		switch(LOWORD(wParam))
		{
		case IDM_EXIT:							// ESCキーが押された
			if(g_pScreen)
				g_pScreen->Exit();
			break;
		case IDM_CLOSE:
			::PostMessage(hWnd, WM_CLOSE, 0, 0);// クローズ メッセージ送信
			break;
		case IDM_CLIPBOARD:
			g_pFormat->CaptureScreen();			// 画面をクリップボードにコピー
			break;
		case IDM_CHANGE_MODE:
			if(!g_pScreen)
				break;
			g_pScreen->Release();				// 解放処理(各画面)
			g_pFormat->Release();				// 解放処理(アプリケーション)

			// ウィンドウモード・フルスクリーンモードの切り替え、または、解像度を切り替える
/*			if(FAILED(g_pFormat->ChangeModeOrResolution()))
			{
				SET_ERR_MSG(TEXT("ウィンドウモード・フルスクリーンモードの切り替え、\n")
							TEXT("または、解像度の切り替えに失敗しました。"));
				break;
			}

			g_pFormat->InitRender();			// 描画の初期設定等(アプリケーション)
*/			g_pScreen->InitRender();			// 描画の初期設定等(各画面)

			break;
		default:
			// 解像度切り替えの前処理 と その他の処理
			g_pFormat->EventResolution(hWnd, msg, wParam, lParam);
			break;
		}
		break;
	case WM_ACTIVATE:							// ウィンドウのアクティブ状態が変化
	case WM_ACTIVATEAPP:
		switch(wParam)
		{
		case WA_ACTIVE:
		case WA_CLICKACTIVE:
			if (!activeOn){
				HRESULT hr;
				while (true){
					DIDEVICEOBJECTDATA			od;
					DWORD		dwItems = 1;			//一度に一つのデータを取得
					hr = g_pDIDevice->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), &od, &dwItems, 0);
					if (hr == DIERR_INPUTLOST)
						g_pDIDevice->Acquire();
					else if (FAILED(hr) || dwItems == 0)
						break;		//データが読めないか存在しない
				}
				stringstream jNum;
				for(int i = 0;i < JoystickCount;i++){
					jNum << i;
					while (true){
						DIDEVICEOBJECTDATA			od;
						DWORD		dwItems = 1;			//一度に一つのデータを取得
						hr = g_pDIDeviceJS[i]->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), &od, &dwItems, 0);
						if (hr == DIERR_INPUTLOST)
							g_pDIDeviceJS[i]->Acquire();
						else if (FAILED(hr) || dwItems == 0)
							break;		//データが読めないか存在しない
					}
				}
			}
			activeOn = true;
			if (fullScreenOn){
//				ShowCursor(FALSE);		//カーソルを隠す
				devMode.dmSize = sizeof(DEVMODE);
				devMode.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
				devMode.dmPelsWidth = WIDTH;
				devMode.dmPelsHeight = HEIGHT;
				lResult = ChangeDisplaySettings(&devMode , CDS_FULLSCREEN);
				if (lResult != DISP_CHANGE_SUCCESSFUL){
					MessageBox(hWnd , TEXT("ディスプレイの設定を変更できません\n\nsystem.txtでバックバッファのサイズをモニタの解像度サイズに合わせる設定にするかウィンドウモードに設定すると起動できるようになります。") , NULL , MB_OK);
					SendMessage(hWnd , WM_CLOSE , 0 , 0);
				}
			}
			hdc = BeginPaint(hWnd, &ps);
			SelectObject(hdc, hbrush);
			SelectObject(hdc, GetStockObject(NULL_PEN));
			Rectangle(hdc, 0, 0, WIDTH + 1, HEIGHT + 1);
			EndPaint(hWnd, &ps);
/*			if(g_pFormat->EventIsActive(true))
			{
				// アクティブになった
				g_pInput->EventActive(true);
				g_pDIDevice->Acquire();
				if(g_pFormat->IsActiveSound())
				{
					g_pMusic->EventActive(true);
					g_pOggVorbis->EventActive(true);
				}

				// ウィンドウが最小化されていて、外部のフルスクリーン・アプリが終了されたときにも正常に表示させる。
				if(g_pScreen)
				{
					g_pFormat->InitRender();	// 描画の初期設定等(アプリケーション)
					g_pScreen->InitRender();	// 描画の初期設定等(各画面)
				}
			}
*/			break;
		case WA_INACTIVE:
			activeOn = false;
			lResult = ChangeDisplaySettings(NULL, 0);
			break;
/*		default:
			if(g_pFormat->EventIsActive(false))
			{
				// 非アクティブになった
				g_pInput->EventActive(false);
				if(g_pFormat->IsActiveSound())
				{
					g_pMusic->EventActive(false);
					g_pOggVorbis->EventActive(false);
				}
			}
			break;
*/		}
		break;
	case WM_DISPLAYCHANGE:						// 画面解像度が変わったとき
		g_pFormat->SetDesktopRect();			// 画面上のすべてのウィンドウ位置を元に戻す
		break;
	case WM_KEYUP:
		if (wParam == VK_ESCAPE)
			SendMessage(hWnd , WM_CLOSE , 0 , 0);
//		else if (wParam == VK_TAB)
		else if (wParam == VK_TAB){
			if (fullScreenOn){
				fullScreenOn = false;
				ShowCursor(TRUE);		//カーソルを表示
				WIDTH = WindowSize[0];		// ウィンドウの幅
				HEIGHT = WindowSize[1];		// ウィンドウの高さ
				lResult = ChangeDisplaySettings(NULL, 0);
				SetWindowLongPtr(hWnd, GWL_STYLE, WS_OVERLAPPEDWINDOW ^ WS_THICKFRAME ^ WS_MAXIMIZEBOX | WS_VISIBLE);
				MoveWindow(hWnd, (GetSystemMetrics(SM_CXSCREEN) / 2) - (WIDTH / 2) - GetSystemMetrics(SM_CXFIXEDFRAME), (GetSystemMetrics(SM_CYSCREEN) / 2) - (HEIGHT / 2) - GetSystemMetrics(SM_CYCAPTION), WIDTH + (GetSystemMetrics(SM_CXFIXEDFRAME) * 2), HEIGHT + GetSystemMetrics(SM_CYCAPTION) + (GetSystemMetrics(SM_CYFIXEDFRAME) * 2), FALSE);
			}else{
				fullScreenOn = true;
				ShowCursor(FALSE);		//カーソルを隠す
				WIDTH = GetSystemMetrics(SM_CXSCREEN);		// ウィンドウの幅
				HEIGHT = GetSystemMetrics(SM_CYSCREEN);		// ウィンドウの高さ
				devMode.dmSize = sizeof(DEVMODE);
				devMode.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
				devMode.dmPelsWidth = WIDTH;
				devMode.dmPelsHeight = HEIGHT;
				lResult = ChangeDisplaySettings(&devMode , CDS_FULLSCREEN);
				if (lResult != DISP_CHANGE_SUCCESSFUL)
					MessageBox(hWnd , TEXT("ディスプレイの設定を変更できません") , NULL , MB_OK);
				SetWindowLongPtr(hWnd, GWL_STYLE, WS_POPUP | WS_VISIBLE);		//枠なしに設定
				MoveWindow(hWnd, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), FALSE);		//左上に移動
//				SetWindowPos(hWnd, HWND_TOPMOST, 0, 0, WIDTH, HEIGHT, SWP_SHOWWINDOW);		//左上に移動
//				ImmAssociateContext( hWnd, 0 );
//			    WINNLSEnableIME( NULL, FALSE );
			}
			hdc = BeginPaint(hWnd, &ps);
			SelectObject(hdc, hbrush);
			SelectObject(hdc, GetStockObject(NULL_PEN));
			Rectangle(hdc, 0, 0, WIDTH + 1, HEIGHT + 1);
			EndPaint(hWnd, &ps);
		}
//			SetWindowLongPtr(hWnd, GWL_STYLE, g_dwWindowStyle);
//			SetWindowPos(hWnd, HWND_NOTOPMOST, g_rcWindow.left, g_rcWindow.top, g_rcWindow.right - g_rcWindow.left, g_rcWindow.bottom - g_rcWindow.top, 0);	
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
/*	case WM_CLOSE:								// アプリケーション終了
//		g_pFormat->EventClose();
		
//サウンド終了
//		g_pPerformance->Stop(NULL, NULL, 0, 0);
		
//		g_pPerformance->CloseDown();
//		RELEASE(g_pSegmentState);
//		RELEASE(g_pSegment);
		RELEASE(g_pDefAudioPath);
		RELEASE(g_pPerformance);
		RELEASE(g_pLoader);
		
		CoUninitialize();
		
		
//		break;
*/	case MM_MCINOTIFY:							// MCIメッセージ
		g_pMusic->EventPlayMCI(hWnd, wParam);	// MCIを使った連続再生
		break;
	default:
		return ::DefWindowProc(hWnd, msg, wParam, lParam);
	}

	return 0L;
}

//====================================================================
//			ウィンドウプロシージャ(メッセージを処理する関数)
//====================================================================
LRESULT CALLBACK MainWndProc2(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
//	HDC hdc;
	PAINTSTRUCT ps;
	RECT rect;
	DWORD dwID;
	DEVMODE devMode;
	LONG lResult;
	switch(msg)
	{
//	case WM_DESTROY:
//		PostQuitMessage(0);
//		break;
	case WM_CREATE:
//		ShowCursor(FALSE);		//カーソルを隠す
		if (DRAW_MODE == 1 && WINDOWED == 0){
			devMode.dmSize = sizeof(DEVMODE);
			devMode.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
			devMode.dmPelsWidth = 640;
			devMode.dmPelsHeight = 480;
	
			lResult = ChangeDisplaySettings(&devMode , CDS_FULLSCREEN);
			if (lResult != DISP_CHANGE_SUCCESSFUL)
				MessageBox(hWnd , TEXT("ディスプレイの設定を変更できません") , NULL , MB_OK);
		}
		break;
	case WM_CHAR:								// 文字入力
		g_pChar->EventChar(wParam, lParam);
		break;
	case WM_IME_ENDCOMPOSITION:					// IMEの変換終了
		g_pChar->EventImeEndComposition(hWnd);
		break;
	case WM_IME_NOTIFY:							// IME通知
		g_pChar->EventImeNotify();
		break;
#if		MENU_BAR != 0
	case WM_MENUSELECT:							// メニュー項目を選択
		if(SUCCEEDED(g_pFormat->GetLPDIRECT3DDEVICE9()->TestCooperativeLevel()))
			if(g_pScreen)
				g_pScreen->Draw();
		if(!g_pFormat->IsWindowed())
			::DrawMenuBar(hWnd);
		break;
#endif	// MENU_BAR
#if		POPUP_MENU != 0
	case WM_RBUTTONUP:							// 右クリックされた
		if(g_pFormat->IsWindowed())
			g_pFormat->TrackPopupMenu(hWnd, lParam);// ポップアップメニューを表示
		break;
#endif	// POPUP_MENU
	case WM_COMMAND:							// メニュー、コントロール、またはアクセラレータから
		switch(LOWORD(wParam))
		{
		case IDM_EXIT:							// ESCキーが押された
			if(g_pScreen)
				g_pScreen->Exit();
			break;
		case IDM_CLOSE:
			::PostMessage(hWnd, WM_CLOSE, 0, 0);// クローズ メッセージ送信
			break;
		case IDM_CLIPBOARD:
			g_pFormat->CaptureScreen();			// 画面をクリップボードにコピー
			break;
		case IDM_CHANGE_MODE:
			if(!g_pScreen)
				break;
			g_pScreen->Release();				// 解放処理(各画面)
			g_pFormat->Release();				// 解放処理(アプリケーション)

			// ウィンドウモード・フルスクリーンモードの切り替え、または、解像度を切り替える
/*			if(FAILED(g_pFormat->ChangeModeOrResolution()))
			{
				SET_ERR_MSG(TEXT("ウィンドウモード・フルスクリーンモードの切り替え、\n")
							TEXT("または、解像度の切り替えに失敗しました。"));
				break;
			}

			g_pFormat->InitRender();			// 描画の初期設定等(アプリケーション)
*/			g_pScreen->InitRender();			// 描画の初期設定等(各画面)
			break;
		default:
			// 解像度切り替えの前処理 と その他の処理
			g_pFormat->EventResolution(hWnd, msg, wParam, lParam);
			break;
		}
		break;
	case WM_ACTIVATE:							// ウィンドウのアクティブ状態が変化
	case WM_ACTIVATEAPP:
		switch(wParam)
		{
		case WA_ACTIVE:
		case WA_CLICKACTIVE:
			if(g_pScreen)
			{
			}
			if(g_pFormat->EventIsActive(true))
			{
/*				// アクティブになった
				g_pInput->EventActive(true);
				g_pDIDevice->Acquire();
				if(g_pFormat->IsActiveSound())
				{
					g_pMusic->EventActive(true);
					g_pOggVorbis->EventActive(true);
				}

				// ウィンドウが最小化されていて、外部のフルスクリーン・アプリが終了されたときにも正常に表示させる。
				if(g_pScreen)
				{
					g_pFormat->InitRender();	// 描画の初期設定等(アプリケーション)
					g_pScreen->InitRender();	// 描画の初期設定等(各画面)
				}
*/			}
			break;
		default:
			if(g_pFormat->EventIsActive(false))
			{
/*				// 非アクティブになった
				g_pInput->EventActive(false);
				if(g_pFormat->IsActiveSound())
				{
					g_pMusic->EventActive(false);
					g_pOggVorbis->EventActive(false);
				}
*/			}
			break;
		}
		break;
	case WM_DISPLAYCHANGE:						// 画面解像度が変わったとき
		g_pFormat->SetDesktopRect();			// 画面上のすべてのウィンドウ位置を元に戻す
		break;
	case WM_KEYUP:
		if (wParam == VK_ESCAPE)
			SendMessage(hWnd , WM_CLOSE , 0 , 0);
		break;
	case WM_CLOSE:								// アプリケーション終了
		g_pFormat->EventClose();
		
//サウンド終了
		g_pPerformance->Stop(NULL, NULL, 0, 0);
		
		g_pPerformance->CloseDown();
//		RELEASE(g_pSegmentState);
//		RELEASE(g_pSegment);
		RELEASE(g_pDefAudioPath);
		RELEASE(g_pPerformance);
		RELEASE(g_pLoader);
		
		CoUninitialize();
		
		
		break;
	case MM_MCINOTIFY:							// MCIメッセージ
		g_pMusic->EventPlayMCI(hWnd, wParam);	// MCIを使った連続再生
		break;
	default:
		return ::DefWindowProc(hWnd, msg, wParam, lParam);
	}

	return 0L;
}

//====================================================================
