//====================================================================
//	処理内容 : DLLの関数をクラス化
//	ﾌｧｲﾙ名	 : SkeletonDll.h
//	作成者	 : Copyright(C) 2002-2003 Takechiyo
//====================================================================


#pragma	once
#ifndef	__SKELETONDLL_H__
#define	__SKELETONDLL_H__


//====================================================================
//			マクロ定義
//====================================================================
#define		COPY_CONSTRUCTOR_OPERATOR(class_name)	\
		class_name(const class_name &obj){}			\
		class_name & operator = (const class_name &obj){return *this;}


//====================================================================
//			※注意
//--------------------------------------------------------------------
// オブジェクトのコピーは、行わないでください。
// コピーする必要があるなら、ポインタをコピーしてください。
//====================================================================


namespace SkeletonDll{


//====================================================================
//			CAlpha2D クラスの定義 ＆ 実装
//====================================================================
class CAlpha2D{
	Skeleton::CAlpha2D	*m_pAlpha2D;
	COPY_CONSTRUCTOR_OPERATOR(CAlpha2D);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CAlpha2D(){
		g_Application.m_pSkeletonAlpha2DConstructor(&m_pAlpha2D);
	}
	CAlpha2D(LPDIRECT3DDEVICE9 pD3DDevice, D3DCOLOR Color, float fWidth, float fHeight){
		g_Application.m_pSkeletonAlpha2DConstructor2(&m_pAlpha2D, pD3DDevice, Color, fWidth, fHeight);
	}
	~CAlpha2D(){
		g_Application.m_pSkeletonAlpha2DDestructor(&m_pAlpha2D);
	}
	void Init(LPDIRECT3DDEVICE9 pD3DDevice, D3DCOLOR Color, float fWidth, float fHeight){
		g_Application.m_pSkeletonAlpha2DInit(m_pAlpha2D, pD3DDevice, Color, fWidth, fHeight);
	}
	void Draw(void){
		g_Application.m_pSkeletonAlpha2DDraw(m_pAlpha2D);
	}
};


//====================================================================
//			CAlpha3D クラスの定義 ＆ 実装
//====================================================================
class CAlpha3D{
	Skeleton::CAlpha3D	*m_pAlpha3D;
	COPY_CONSTRUCTOR_OPERATOR(CAlpha3D);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CAlpha3D(){
		g_Application.m_pSkeletonAlpha3DConstructor(&m_pAlpha3D);
	}
	CAlpha3D(HWND hWnd, LPDIRECT3DDEVICE9 pD3DDevice, D3DCOLOR Color){
		g_Application.m_pSkeletonAlpha3DConstructor2(&m_pAlpha3D, hWnd, pD3DDevice, Color);
	}
	~CAlpha3D(){
		g_Application.m_pSkeletonAlpha3DDestructor(&m_pAlpha3D);
	}
	void Init(HWND hWnd, LPDIRECT3DDEVICE9 pD3DDevice, D3DCOLOR Color){
		g_Application.m_pSkeletonAlpha3DInit(m_pAlpha3D, hWnd, pD3DDevice, Color);
	}
	void Draw(void){
		g_Application.m_pSkeletonAlpha3DDraw(m_pAlpha3D);
	}
};


#ifndef		_MSC_VER
//====================================================================
//			CCamera クラスの定義 ＆ 実装
//====================================================================
class CCamera{
	Skeleton::CCameraDummy	*m_pCamera;
	COPY_CONSTRUCTOR_OPERATOR(CCamera);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CCamera(){
		g_Application.m_pSkeletonCameraConstructor(&m_pCamera);
	}
	CCamera(HWND hWnd, LPDIRECT3DDEVICE9 pD3DDevice){
		g_Application.m_pSkeletonCameraConstructor2(&m_pCamera, hWnd, pD3DDevice);
	}
	void Init(HWND hWnd, LPDIRECT3DDEVICE9 pD3DDevice){
		g_Application.m_pSkeletonCameraInit(m_pCamera, hWnd, pD3DDevice);
	}
	void View(const D3DXVECTOR3 *pEye, const D3DXVECTOR3 *pAt, const D3DXVECTOR3 *pUp = &D3DXVECTOR3(0, 1, 0)){
		g_Application.m_pSkeletonCameraView(m_pCamera, pEye, pAt, pUp);
	}
	void Projection(float fDegree, float fNearView, float fFarView){
		g_Application.m_pSkeletonCameraProjection(m_pCamera, fDegree, fNearView, fFarView);
	}
	void SetViewport(D3DVIEWPORT9 *pViewport){
		g_Application.m_pSkeletonCameraSetViewport(m_pCamera, pViewport);
	}
	void SetViewport(DWORD X, DWORD Y, DWORD Width, DWORD Height, float MinZ = 0.0f, float MaxZ = 1.0f){
		g_Application.m_pSkeletonCameraSetViewport2(m_pCamera, X, Y, Width, Height, MinZ, MaxZ);
	}
};
#endif		// _MSC_VER


//====================================================================
//			CError クラスの定義 ＆ 実装
//====================================================================
class CError{
	Skeleton::CError	*m_pError;
	COPY_CONSTRUCTOR_OPERATOR(CError);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CError(bool bWriteFile = true, LPCTSTR c_szErrorFilePath = NULL, bool bDebugString = true, LPCTSTR c_szTraceFilePath = NULL, bool bDeleteErrorFile = true){
		g_Application.m_pSkeletonErrorConstructor(&m_pError, bWriteFile, c_szErrorFilePath, bDebugString, c_szTraceFilePath, bDeleteErrorFile);
	}
	~CError(){
		g_Application.m_pSkeletonErrorDestructor(&m_pError);
	}
	void MessageBox(HWND hWnd){
		g_Application.m_pSkeletonErrorMessageBox(m_pError, hWnd);
	}
	void SetFileLine(LPCTSTR c_szFileName, DWORD dwLine, bool bTraceFile = false){
		g_Application.m_pSkeletonErrorSetFileLine(m_pError, c_szFileName, dwLine, bTraceFile);
	}
	HRESULT SetMsg(LPCTSTR c_szMsg, ...){
		return g_Application.m_pSkeletonErrorSetMsgVaList(m_pError, c_szMsg, (char*)(&c_szMsg + 1));
	}
	HRESULT SetErrMsg(LPCTSTR c_szMsg, ...){
		return g_Application.m_pSkeletonErrorSetErrMsgVaList(m_pError, c_szMsg, (char*)(&c_szMsg + 1));
	}
	HRESULT SetErrMsg(HRESULT hr){
		return g_Application.m_pSkeletonErrorSetErrMsg2(m_pError, hr);
	}
	HRESULT SetMsgApi(LPCTSTR c_szMsg, ...){
		return g_Application.m_pSkeletonErrorSetMsgApiVaList(m_pError, c_szMsg, (char*)(&c_szMsg + 1));
	}
	HRESULT SetErrMsgApi(LPCTSTR c_szMsg, ...){
		return g_Application.m_pSkeletonErrorSetErrMsgApiVaList(m_pError, c_szMsg, (char*)(&c_szMsg + 1));
	}
	HRESULT SetMsgDX(const HRESULT *c_pHr, LPCTSTR c_szMsg, ...){
		return g_Application.m_pSkeletonErrorSetMsgDXVaList(m_pError, c_pHr, c_szMsg, (char*)(&c_szMsg + 1));
	}
	HRESULT SetErrMsgDX(const HRESULT *c_pHr, LPCTSTR c_szMsg, ...){
		return g_Application.m_pSkeletonErrorSetErrMsgDXVaList(m_pError, c_pHr, c_szMsg, (char*)(&c_szMsg + 1));
	}
	bool IsString(void){
		return g_Application.m_pSkeletonErrorIsString(m_pError);
	}
};


//====================================================================
//			CFormatConfig クラスの定義 ＆ 実装
//====================================================================
class CFormatConfig{
	Skeleton::CFormatConfig		*m_pFormatConfig;
	COPY_CONSTRUCTOR_OPERATOR(CFormatConfig);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CFormatConfig(Skeleton::CFormat	*pFormat){
		m_pFormatConfig = g_Application.m_pSkeletonFormatGet_pConfig(pFormat);
	}
	void SetKeyAndJoy(long lKey[], long lJoy[]){
		g_Application.m_pSkeletonFormatConfigSetKeyAndJoy(m_pFormatConfig, lKey, lJoy);
	}
	bool IsWindowed(void){
		return g_Application.m_pSkeletonFormatConfigIsWindowed(m_pFormatConfig);
	}
	long GetWidth(void){
		return g_Application.m_pSkeletonFormatConfigGetWidth(m_pFormatConfig);
	}
	long GetHeight(void){
		return g_Application.m_pSkeletonFormatConfigGetHeight(m_pFormatConfig);
	}
	bool IsActiveSound(void){
		return g_Application.m_pSkeletonFormatConfigIsActiveSound(m_pFormatConfig);
	}
	long * GetKeyboard(void){
		return g_Application.m_pSkeletonFormatConfigGetKeyboard(m_pFormatConfig);
	}
	long * GetJoystick(void){
		return g_Application.m_pSkeletonFormatConfigGetJoystick(m_pFormatConfig);
	}
};


//====================================================================
//			CFormat クラスの定義 ＆ 実装
//====================================================================
class CFormat{
	CFormatConfig		*m_pConfig;
	Skeleton::CFormat	*m_pFormat;
	COPY_CONSTRUCTOR_OPERATOR(CFormat);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CFormat(){
		g_Application.m_pSkeletonFormatConstructor(&m_pFormat);
		m_pConfig = new CFormatConfig(m_pFormat);
	}
	~CFormat(){
		delete m_pConfig;
		g_Application.m_pSkeletonFormatDestructor(&m_pFormat);
	}
	HRESULT Init(LRESULT (CALLBACK *pMainWndProc)(HWND, UINT, WPARAM, LPARAM), HINSTANCE hInstance, long lCmdShow, LPCTSTR c_szWindowName, long lMenuSetting, bool bSaveConfig, LPCTSTR c_szConfigFilePath, bool bWaitVSync, bool bWindowed, long lWidth, long lHeight, bool bFiltering, bool bActiveSound, LPD3DXSPRITE *ppSprite){
		return g_Application.m_pSkeletonFormatInit(m_pFormat, pMainWndProc, hInstance, lCmdShow, c_szWindowName, lMenuSetting, bSaveConfig, c_szConfigFilePath, bWaitVSync, bWindowed, lWidth, lHeight, bFiltering, bActiveSound, ppSprite);
	}
	void InitRender(void){
		g_Application.m_pSkeletonFormatInitRender(m_pFormat);
	}
	void Release(void){
		g_Application.m_pSkeletonFormatRelease(m_pFormat);
	}
	void DrawCaption(DWORD dwNowTime){
		g_Application.m_pSkeletonFormatDrawCaption(m_pFormat, dwNowTime);
	}
	void Sleep(DWORD dwMilliseconds){
		g_Application.m_pSkeletonFormatSleep(m_pFormat, dwMilliseconds);
	}
	void EventClose(void){
		g_Application.m_pSkeletonFormatEventClose(m_pFormat);
	}
	bool EventIsActive(bool bActive){
		return g_Application.m_pSkeletonFormatEventIsActive(m_pFormat, bActive);
	}
	void EventResolution(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam){
		g_Application.m_pSkeletonFormatEventResolution(m_pFormat, hWnd, msg, wParam, lParam);
	}
	void SetDesktopRect(void){
		g_Application.m_pSkeletonFormatSetDesktopRect(m_pFormat);
	}
	HRESULT ChangeBackBufferFormat(void){
		return g_Application.m_pSkeletonFormatChangeBackBufferFormat(m_pFormat);
	}
	HRESULT ChangeModeOrResolution(void){
		return g_Application.m_pSkeletonFormatChangeModeOrResolution(m_pFormat);
	}
	void PostMessage_ChangeMode(void){
		g_Application.m_pSkeletonFormatPostMessage_ChangeMode(m_pFormat);
	}
	void PostMessage_ChangeResolution(long lWidth, long lHeight){
		g_Application.m_pSkeletonFormatPostMessage_ChangeResolution(m_pFormat, lWidth, lHeight);
	}
	void PostMessage_ChangeResolution(long lNumber){
		g_Application.m_pSkeletonFormatPostMessage_ChangeResolution2(m_pFormat, lNumber);
	}
	bool * GetChangeResolution(void){
		return g_Application.m_pSkeletonFormatGetChangeResolution(m_pFormat);
	}


	HRESULT GetFlags(void){
		return g_Application.m_pSkeletonFormatGetFlags(m_pFormat);
	}
	bool IsWindowed(void){
		return g_Application.m_pSkeletonFormatIsWindowed(m_pFormat);
	}
	const BOOL * Get_pWindowed(void){
		return g_Application.m_pSkeletonFormatGet_pWindowed(m_pFormat);
	}
	bool IsActive(void){
		return g_Application.m_pSkeletonFormatIsActive(m_pFormat);
	}
	HINSTANCE GetHINSTANCE(void){
		return g_Application.m_pSkeletonFormatGetHINSTANCE(m_pFormat);
	}
	HWND GetHWND(void){
		return g_Application.m_pSkeletonFormatGetHWND(m_pFormat);
	}
	void SetFPS(DWORD dwFPS){
		g_Application.m_pSkeletonFormatSetFPS(m_pFormat, dwFPS);
	}
	long GetFlameTime(void){
		return g_Application.m_pSkeletonFormatGetFlameTime(m_pFormat);
	}
	LPDIRECT3D9 GetLPDIRECT3D9(void){
		return g_Application.m_pSkeletonFormatGetLPDIRECT3D9(m_pFormat);
	}
	LPDIRECT3DDEVICE9 GetLPDIRECT3DDEVICE9(void){
		return g_Application.m_pSkeletonFormatGetLPDIRECT3DDEVICE9(m_pFormat);
	}
	D3DPRESENT_PARAMETERS* Get_pPresentParams(void){
		return g_Application.m_pSkeletonFormatGet_pPresentParams(m_pFormat);
	}
	bool IsActiveSound(void){
		return g_Application.m_pSkeletonFormatIsActiveSound(m_pFormat);
	}
	void SetActiveSound(bool bActiveSound){
		g_Application.m_pSkeletonFormatSetActiveSound(m_pFormat, bActiveSound);
	}
//	Skeleton::CInformation* Get_pInformation(void){
//		return g_Application.m_pSkeletonFormatGet_pInformation(m_pFormat);
//	}
	CFormatConfig* Get_pConfig(void){
		return m_pConfig;
	}
	bool IsReadConfigFile(void){
		return g_Application.m_pSkeletonFormatIsReadConfigFile(m_pFormat);
	}
	HRESULT CaptureScreen(void){
		return g_Application.m_pSkeletonFormatCaptureScreen(m_pFormat);
	}
	HRESULT CaptureScreen(LPCTSTR c_szFileName){
		return g_Application.m_pSkeletonFormatCaptureScreen2(m_pFormat, c_szFileName);
	}
	HACCEL GetHACCEL(void){
		return g_Application.m_pSkeletonFormatGetHACCEL(m_pFormat);
	}
	void TrackPopupMenu(HWND hWnd, LPARAM lParam){
		g_Application.m_pSkeletonFormatTrackPopupMenu(m_pFormat, hWnd, lParam);
	}
};


//====================================================================
//			CFilePack クラスの定義 ＆ 実装
//====================================================================
class CFilePack{
	Skeleton::CFilePack	*m_pFilePack;
	COPY_CONSTRUCTOR_OPERATOR(CFilePack);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CFilePack(bool bDebug){
		g_Application.m_pSkeletonFilePackConstructor(&m_pFilePack, bDebug);
	}
	~CFilePack(){
		g_Application.m_pSkeletonFilePackDestructor(&m_pFilePack);
	}
	HRESULT Read(LPCTSTR c_szFileName, bool bStaticMemory = false){
		return g_Application.m_pSkeletonFilePackRead(m_pFilePack, c_szFileName, bStaticMemory);
	}
	HRESULT Begin(LPCTSTR c_szFileName){
		return g_Application.m_pSkeletonFilePackBegin(m_pFilePack, c_szFileName);
	}
	HRESULT End(void){
		return g_Application.m_pSkeletonFilePackEnd(m_pFilePack);
	}
	const char* Get_pcData(void){
		return g_Application.m_pSkeletonFilePackGet_pcData(m_pFilePack);
	}
	long GetFileLength(void){
		return g_Application.m_pSkeletonFilePackGetFileLength(m_pFilePack);
	}
};


//====================================================================
//			CInput クラスの定義 ＆ 実装
//====================================================================
class CInput{
public:
	// CInput::CMouse クラスの定義 ＆ 実装
	class CMouse{
		Skeleton::CInput	*m_pInput;
		COPY_CONSTRUCTOR_OPERATOR(CMouse);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
	public:
		CMouse(Skeleton::CInput *pInput){
			m_pInput = pInput;
		}
		long GetXValueDirect(void) const{
			return g_Application.m_pSkeletonInputMouseGetXValueDirect(m_pInput);
		}
		long GetYValueDirect(void) const{
			return g_Application.m_pSkeletonInputMouseGetYValueDirect(m_pInput);
		}
		long GetZValueDirect(void) const{
			return g_Application.m_pSkeletonInputMouseGetZValueDirect(m_pInput);
		}
		bool IsLeftDirect(void) const{
			return g_Application.m_pSkeletonInputMouseIsLeftDirect(m_pInput);
		}
		bool IsRightDirect(void) const{
			return g_Application.m_pSkeletonInputMouseIsRightDirect(m_pInput);
		}
		bool IsMiddleDirect(void) const{
			return g_Application.m_pSkeletonInputMouseIsMiddleDirect(m_pInput);
		}
		long GetXValueBuffering(void) const{
			return g_Application.m_pSkeletonInputMouseGetXValueBuffering(m_pInput);
		}
		long GetYValueBuffering(void) const{
			return g_Application.m_pSkeletonInputMouseGetYValueBuffering(m_pInput);
		}
		long GetZValueBuffering(void) const{
			return g_Application.m_pSkeletonInputMouseGetZValueBuffering(m_pInput);
		}
		bool IsLeftPush(void) const{
			return g_Application.m_pSkeletonInputMouseIsLeftPush(m_pInput);
		}
		bool IsRightPush(void) const{
			return g_Application.m_pSkeletonInputMouseIsRightPush(m_pInput);
		}
		bool IsMiddlePush(void) const{
			return g_Application.m_pSkeletonInputMouseIsMiddlePush(m_pInput);
		}
		bool IsLeftPull(void) const{
			return g_Application.m_pSkeletonInputMouseIsLeftPull(m_pInput);
		}
		bool IsRightPull(void) const{
			return g_Application.m_pSkeletonInputMouseIsRightPull(m_pInput);
		}
		bool IsMiddlePull(void) const{
			return g_Application.m_pSkeletonInputMouseIsMiddlePull(m_pInput);
		}
		LPPOINT GetCursorPos(LPPOINT pPoint){
			return g_Application.m_pSkeletonInputMouseGetCursorPos(m_pInput, pPoint);
		}
		void GetCursorPos(long &X, long &Y){
			g_Application.m_pSkeletonInputMouseGetCursorPos2(m_pInput, X, Y);
		}
		void SetCursorPos(LPPOINT pPoint){
			g_Application.m_pSkeletonInputMouseSetCursorPos(m_pInput, pPoint);
		}
		void SetCursorPos(long X, long Y){
			g_Application.m_pSkeletonInputMouseSetCursorPos2(m_pInput, X, Y);
		}
	};
private:
	CMouse				*m_pMouse;
	Skeleton::CInput	*m_pInput;
	COPY_CONSTRUCTOR_OPERATOR(CInput);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CInput(){
		g_Application.m_pSkeletonInputConstructor(&m_pInput);
		m_pMouse = new CMouse(m_pInput);
	}
	~CInput(){
		delete m_pMouse;
		g_Application.m_pSkeletonInputDestructor(&m_pInput);
	}
	HRESULT Init(HINSTANCE hInstance, HWND hWnd, long lDevice, long lNumber, const BOOL *c_pbWindowed){
		return g_Application.m_pSkeletonInputInit(m_pInput, hInstance, hWnd, lDevice, lNumber, c_pbWindowed);
	}
	void SetConfig(long lKeyMax, long lKey0, long lKey1, long lKey2, long lKey3, long lKey4, long lKey5, long lKey6, long lKey7, long lKey8, long lKey9, long lJoy0, long lJoy1, long lJoy2, long lJoy3, long lJoy4, long lJoy5, long lJoy6, long lJoy7, long lJoy8, long lJoy9){
		g_Application.m_pSkeletonInputSetConfig(m_pInput, lKeyMax, lKey0, lKey1, lKey2, lKey3, lKey4, lKey5, lKey6, lKey7, lKey8, lKey9, lJoy0, lJoy1, lJoy2, lJoy3, lJoy4, lJoy5, lJoy6, lJoy7, lJoy8, lJoy9);
	}
	void SetConfig(long lKeyMax, const long lKey[], const long lJoy[]){
		g_Application.m_pSkeletonInputSetConfig2(m_pInput, lKeyMax, lKey, lJoy);
	}
	void Detect(void){
		g_Application.m_pSkeletonInputDetect(m_pInput);
	}
	void EventActive(bool bActive){
		g_Application.m_pSkeletonInputEventActive(m_pInput, bActive);
	}
	long GetJoystickCount(void){
		return g_Application.m_pSkeletonInputGetJoystickCount(m_pInput);
	}
	long GetPlayerCount(void){
		return g_Application.m_pSkeletonInputGetPlayerCount(m_pInput);
	}
	CMouse* Get_pMouse(void){
		return m_pMouse;
	}
	long* GetKeyIndex(void){
		return g_Application.m_pSkeletonInputGetKeyIndex(m_pInput);
	}
	long* GetJoyIndex(void){
		return g_Application.m_pSkeletonInputGetJoyIndex(m_pInput);
	}
	long GetXPosDirect(long lPlayerNumber = 0){
		return g_Application.m_pSkeletonInputGetXPosDirect(m_pInput, lPlayerNumber);
	}
	long GetYPosDirect(long lPlayerNumber = 0){
		return g_Application.m_pSkeletonInputGetYPosDirect(m_pInput, lPlayerNumber);
	}
	bool IsKeyDirect(long lKeyNumber, long lPlayerNumber = 0){
		return g_Application.m_pSkeletonInputIsKeyDirect(m_pInput, lKeyNumber, lPlayerNumber);
	}
	bool IsDownPush(long lPlayerNumber = 0){
		return g_Application.m_pSkeletonInputIsDownPush(m_pInput, lPlayerNumber);
	}
	bool IsLeftPush(long lPlayerNumber = 0){
		return g_Application.m_pSkeletonInputIsLeftPush(m_pInput, lPlayerNumber);
	}
	bool IsRightPush(long lPlayerNumber = 0){
		return g_Application.m_pSkeletonInputIsRightPush(m_pInput, lPlayerNumber);
	}
	bool IsUpPush(long lPlayerNumber = 0){
		return g_Application.m_pSkeletonInputIsUpPush(m_pInput, lPlayerNumber);
	}
	bool IsKeyPush(long lKeyNumber, long lPlayerNumber = 0){
		return g_Application.m_pSkeletonInputIsKeyPush(m_pInput, lKeyNumber, lPlayerNumber);
	}
	bool IsDownPull(long lPlayerNumber = 0){
		return g_Application.m_pSkeletonInputIsDownPull(m_pInput, lPlayerNumber);
	}
	bool IsLeftPull(long lPlayerNumber = 0){
		return g_Application.m_pSkeletonInputIsLeftPull(m_pInput, lPlayerNumber);
	}
	bool IsRightPull(long lPlayerNumber = 0){
		return g_Application.m_pSkeletonInputIsRightPull(m_pInput, lPlayerNumber);
	}
	bool IsUpPull(long lPlayerNumber = 0){
		return g_Application.m_pSkeletonInputIsUpPull(m_pInput, lPlayerNumber);
	}
	bool IsKeyPull(long lKeyNumber, long lPlayerNumber = 0){
		return g_Application.m_pSkeletonInputIsKeyPull(m_pInput, lKeyNumber, lPlayerNumber);
	}
};


//====================================================================
//			CMusic クラスの定義 ＆ 実装
//====================================================================
class CMusic{
	Skeleton::CMusic	*m_pMusic;
	COPY_CONSTRUCTOR_OPERATOR(CMusic);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CMusic(){
		g_Application.m_pSkeletonMusicConstructor(&m_pMusic);
	}
	~CMusic(){
		g_Application.m_pSkeletonMusicDestructor(&m_pMusic);
	}
	HRESULT Init(HWND hWnd, long lTotalMCI, long lTotalWav){
		return g_Application.m_pSkeletonMusicInit(m_pMusic, hWnd, lTotalMCI, lTotalWav);
	}
	HRESULT Release(void){
		return g_Application.m_pSkeletonMusicRelease(m_pMusic);
	}
	HRESULT ReadMCI(long lNumber, LPCTSTR c_szFileName){
		return g_Application.m_pSkeletonMusicReadMCI(m_pMusic, lNumber, c_szFileName);
	}
	HRESULT ReadWav(long lNumber, LPCTSTR c_szFileName, long lRepeat = 0){
		return g_Application.m_pSkeletonMusicReadWav(m_pMusic, lNumber, c_szFileName, lRepeat);
	}
	HRESULT SetMasterVolume(long lVolume){
		return g_Application.m_pSkeletonMusicSetMasterVolume(m_pMusic, lVolume);
	}
	HRESULT GetMasterVolume(long &lVolume){
		return g_Application.m_pSkeletonMusicGetMasterVolume(m_pMusic, lVolume);
	}
	void EventActive(bool bActive){
		g_Application.m_pSkeletonMusicEventActive(m_pMusic, bActive);
	}
	void PlayMCI(long lNumber){
		g_Application.m_pSkeletonMusicPlayMCI(m_pMusic, lNumber);
	}
	void EventPlayMCI(HWND hWnd, WPARAM wParam){
		g_Application.m_pSkeletonMusicEventPlayMCI(m_pMusic, hWnd, wParam);
	}
	void StopMCI(void){
		g_Application.m_pSkeletonMusicStopMCI(m_pMusic);
	}
	void PlayWav(long lNumber, long lAudioPath = 0){
		g_Application.m_pSkeletonMusicPlayWav(m_pMusic, lNumber, lAudioPath);
	}
	void StopWav(long lNumber){
		g_Application.m_pSkeletonMusicStopWav(m_pMusic, lNumber);
	}
	bool IsPlayingWav(long lNumber){
		return g_Application.m_pSkeletonMusicIsPlayingWav(m_pMusic, lNumber);
	}
};


//====================================================================
//			COggVorbis クラスの定義 ＆ 実装
//====================================================================
class COggVorbis{
	Skeleton::COggVorbis	*m_pOggVorbis;
	COPY_CONSTRUCTOR_OPERATOR(COggVorbis);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	COggVorbis(long lMax = 0){
		g_Application.m_pSkeletonOggVorbisConstructor(&m_pOggVorbis, lMax);
	}
	~COggVorbis(){
		g_Application.m_pSkeletonOggVorbisDestructor(&m_pOggVorbis);
	}
	void Init(long lMax){
		g_Application.m_pSkeletonOggVorbisInit(m_pOggVorbis, lMax);
	}
	void Release(void){
		g_Application.m_pSkeletonOggVorbisRelease(m_pOggVorbis);
	}
	void Release(long lNumber){
		g_Application.m_pSkeletonOggVorbisRelease2(m_pOggVorbis, lNumber);
	}
	HRESULT Load(long lNumber, LPCTSTR c_szFileName, long lCount = -1){
		return g_Application.m_pSkeletonOggVorbisLoad(m_pOggVorbis, lNumber, c_szFileName, lCount);
	}
	void Move(void){
		g_Application.m_pSkeletonOggVorbisMove(m_pOggVorbis);
	}
	HRESULT Play(long lNumber){
		return g_Application.m_pSkeletonOggVorbisPlay(m_pOggVorbis, lNumber);
	}
	HRESULT Pause(long lFadeOutTime = 3000){
		return g_Application.m_pSkeletonOggVorbisPause(m_pOggVorbis, lFadeOutTime);
	}
	HRESULT Change(long lNewNo, long lFadeOutTime = 3000){
		return g_Application.m_pSkeletonOggVorbisChange(m_pOggVorbis, lNewNo, lFadeOutTime);
	}
	void EventActive(bool bActive){
		g_Application.m_pSkeletonOggVorbisEventActive(m_pOggVorbis, bActive);
	}
};


//====================================================================
//			CChar クラスの定義 ＆ 実装
//====================================================================
class CChar{
	Skeleton::CChar	*m_pChar;
	COPY_CONSTRUCTOR_OPERATOR(CChar);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CChar(){
		g_Application.m_pSkeletonCharConstructor(&m_pChar);
	}
	~CChar(){
		g_Application.m_pSkeletonCharDestructor(&m_pChar);
	}
	void Begin(void){
		g_Application.m_pSkeletonCharBegin(m_pChar);
	}
	void End(void){
		g_Application.m_pSkeletonCharEnd(m_pChar);
	}
	void EventChar(WPARAM wParam, WPARAM lParam){
		g_Application.m_pSkeletonCharEventChar(m_pChar, wParam, lParam);
	}
	void EventImeEndComposition(HWND hWnd){
		g_Application.m_pSkeletonCharEventImeEndComposition(m_pChar, hWnd);
	}
	void EventImeNotify(void){
		g_Application.m_pSkeletonCharEventImeNotify(m_pChar);
	}
	TCHAR* GetString(void){
		return g_Application.m_pSkeletonCharGetString(m_pChar);
	}
};


//====================================================================
//			CText2D クラスの定義 ＆ 実装
//====================================================================
class CText2D{
	Skeleton::CText2D	*m_pText2D;
	COPY_CONSTRUCTOR_OPERATOR(CText2D);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CText2D(){
		g_Application.m_pSkeletonText2DConstructor(&m_pText2D);
	}
	~CText2D(){
		g_Application.m_pSkeletonText2DDestructor(&m_pText2D);
	}
	HRESULT InitFont(LPDIRECT3DDEVICE9 pDevice, long lHeight, long lOption = 0, LPCTSTR c_szFontName = TEXT("ＭＳ ゴシック")){
		return g_Application.m_pSkeletonText2DInitFont(m_pText2D, pDevice, lHeight, lOption, c_szFontName);
	}
	void Draw(LPCTSTR c_szString, long lLeft, long lTop, D3DCOLOR Color = 0xffffffff){
		g_Application.m_pSkeletonText2DDraw(m_pText2D, c_szString, lLeft, lTop, Color);
	}
	void Draw(long lLeft, long lTop, D3DCOLOR Color, LPCTSTR c_szString, ...){
		g_Application.m_pSkeletonText2DDrawVaList(m_pText2D, lLeft, lTop, Color, c_szString, (char*)(&c_szString + 1));
	}
	void Begin(DWORD Flags = D3DXSPRITE_ALPHABLEND | D3DXSPRITE_SORT_TEXTURE){
		g_Application.m_pSkeletonText2DBegin(m_pText2D, Flags);
	}
	void End(void){
		g_Application.m_pSkeletonText2DEnd(m_pText2D);
	}
	operator const LPD3DXFONT() const{
		return g_Application.m_pSkeletonText2DLPD3DXFONT(m_pText2D);
	}
};


//====================================================================
//			CText3D クラスの定義 ＆ 実装
//====================================================================
class CText3D{
	Skeleton::CText3D	*m_pText3D;
	COPY_CONSTRUCTOR_OPERATOR(CText3D);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CText3D(){
		g_Application.m_pSkeletonText3DConstructor(&m_pText3D);
	}
	~CText3D(){
		g_Application.m_pSkeletonText3DDestructor(&m_pText3D);
	}
	HRESULT InitFont(LPDIRECT3DDEVICE9 pDevice, LPCTSTR c_szString, float fExtrusion = 0, LPCTSTR c_szFontName = TEXT("ＭＳ ゴシック")){
		return g_Application.m_pSkeletonText3DInitFont(m_pText3D, pDevice, c_szString, fExtrusion, c_szFontName);
	}
	void Draw(void){
		g_Application.m_pSkeletonText3DDraw(m_pText3D);
	}
};


//====================================================================
//			CTexture クラスの定義 ＆ 実装
//====================================================================
class CTexture{
	Skeleton::CTexture	*m_pTexture;
	COPY_CONSTRUCTOR_OPERATOR(CTexture);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CTexture(){
		g_Application.m_pSkeletonTextureConstructor(&m_pTexture);
	}
	~CTexture(){
		g_Application.m_pSkeletonTextureDestructor(&m_pTexture);
	}
	HRESULT Read(LPDIRECT3DDEVICE9 pDevice, LPCTSTR c_szFilePath, bool bMipMap = false){
		return g_Application.m_pSkeletonTextureRead(m_pTexture, pDevice, c_szFilePath, bMipMap);
	}
	HRESULT ReadNonCode(LPDIRECT3DDEVICE9 pDevice, LPCTSTR c_szString, bool bMipMap = false){
		return g_Application.m_pSkeletonTextureReadNonCode(m_pTexture, pDevice, c_szString, bMipMap);
	}
	HRESULT CreateOffscreen(LPDIRECT3DDEVICE9 pDevice, UINT unWidth, UINT unHeight, D3DFORMAT Format, bool bDepthStencil = false){
		return g_Application.m_pSkeletonTextureCreateOffscreen(m_pTexture, pDevice, unWidth, unHeight, Format, bDepthStencil);
	}
	HRESULT CreateOffscreen(LPDIRECT3DDEVICE9 pDevice, LPCTSTR c_szString, UINT unWidth = 0, UINT unHeight = 0, D3DFORMAT Format = D3DFMT_UNKNOWN){
		return g_Application.m_pSkeletonTextureCreateOffscreen2(m_pTexture, pDevice, c_szString, unWidth, unHeight, Format);
	}
	HRESULT CreateMipMap(LPDIRECT3DDEVICE9 pDevice, long lWidth, long lHeight, long lMipLevels){
		return g_Application.m_pSkeletonTextureCreateMipMap(m_pTexture, pDevice, lWidth, lHeight, lMipLevels);
	}
	HRESULT ReadMipMap(long lLevel, LPCTSTR c_szString){
		return g_Application.m_pSkeletonTextureReadMipMap(m_pTexture, lLevel, c_szString);
	}
	HRESULT BeginRenderTexture(void){
		return g_Application.m_pSkeletonTextureBeginRenderTexture(m_pTexture);
	}
	HRESULT BeginRenderTextureDepth(void){
		return g_Application.m_pSkeletonTextureBeginRenderTextureDepth(m_pTexture);
	}
	void EndRenderTexture(void){
		g_Application.m_pSkeletonTextureEndRenderTexture(m_pTexture);
	}
	operator const LPDIRECT3DTEXTURE9() const{
		return g_Application.m_pSkeletonTextureLPDIRECT3DTEXTURE9(m_pTexture);
	}
	operator const LPDIRECT3DTEXTURE9*() const{
		return g_Application.m_pSkeletonTextureLPLPDIRECT3DTEXTURE9(m_pTexture);
	}
};


//====================================================================
//			CVertex クラスの定義 ＆ 実装
//====================================================================
class CVertex{
	Skeleton::CVertex	*m_pVertex;
	COPY_CONSTRUCTOR_OPERATOR(CVertex);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CVertex(){
		g_Application.m_pSkeletonVertexConstructor(&m_pVertex);
	}
	CVertex(long lVertexMax){
		g_Application.m_pSkeletonVertexConstructor2(&m_pVertex, lVertexMax);
	}
	~CVertex(){
		g_Application.m_pSkeletonVertexDestructor(&m_pVertex);
	}
	void Init(long lVertexMax){
		g_Application.m_pSkeletonVertexInit(m_pVertex, lVertexMax);
	}
	void Set(long lNumber, const D3DXVECTOR3 *pVec3Pos, const D3DXVECTOR3 *pVec3Normal = NULL, const D3DXVECTOR2 *pVec2TexPos = NULL){
		g_Application.m_pSkeletonVertexSet(m_pVertex, lNumber, pVec3Pos, pVec3Normal, pVec2TexPos);
	}
	void CreateVertexBuffer(LPDIRECT3DDEVICE9 pD3DDevice){
		g_Application.m_pSkeletonVertexCreateVertexBuffer(m_pVertex, pD3DDevice);
	}
	void CreateIndexBuffer(LPDIRECT3DDEVICE9 pD3DDevice, WORD *pwIndexData, WORD wIndexSize){
		g_Application.m_pSkeletonVertexCreateIndexBuffer(m_pVertex, pD3DDevice, pwIndexData, wIndexSize);
	}
	void DrawPrimitive(LPDIRECT3DDEVICE9 pD3DDevice, D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount){
		g_Application.m_pSkeletonVertexDrawPrimitive(m_pVertex, pD3DDevice, PrimitiveType, PrimitiveCount);
	}
	operator const Skeleton::D3DVERTEX*() const{
		return g_Application.m_pSkeletonVertexLPD3DVERTEX(m_pVertex);
	}
};


//====================================================================
//			CVertex2 クラスの定義 ＆ 実装
//====================================================================
class CVertex2{
	Skeleton::CVertex2	*m_pVertex2;
	COPY_CONSTRUCTOR_OPERATOR(CVertex2);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CVertex2(){
		g_Application.m_pSkeletonVertex2Constructor(&m_pVertex2);
	}
	CVertex2(long lVertexMax){
		g_Application.m_pSkeletonVertex2Constructor2(&m_pVertex2, lVertexMax);
	}
	~CVertex2(){
		g_Application.m_pSkeletonVertex2Destructor(&m_pVertex2);
	}
	void Init(long lVertexMax){
		g_Application.m_pSkeletonVertex2Init(m_pVertex2, lVertexMax);
	}
	void Set(long lNumber, const D3DXVECTOR3 *pVec3Pos, const D3DXVECTOR3 *pVec3Normal = NULL, const D3DXVECTOR2 *pVec2TexPos0 = NULL, const D3DXVECTOR2 *pVec2TexPos1 = NULL){
		g_Application.m_pSkeletonVertex2Set(m_pVertex2, lNumber, pVec3Pos, pVec3Normal, pVec2TexPos0, pVec2TexPos1);
	}
	void CreateVertexBuffer(LPDIRECT3DDEVICE9 pD3DDevice){
		g_Application.m_pSkeletonVertex2CreateVertexBuffer(m_pVertex2, pD3DDevice);
	}
	void CreateIndexBuffer(LPDIRECT3DDEVICE9 pD3DDevice, WORD *pwIndexData, WORD wIndexSize){
		g_Application.m_pSkeletonVertex2CreateIndexBuffer(m_pVertex2, pD3DDevice, pwIndexData, wIndexSize);
	}
	void DrawPrimitive(LPDIRECT3DDEVICE9 pD3DDevice, D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount){
		g_Application.m_pSkeletonVertex2DrawPrimitive(m_pVertex2, pD3DDevice, PrimitiveType, PrimitiveCount);
	}
	operator const Skeleton::D3DVERTEX2*() const{
		return g_Application.m_pSkeletonVertex2LPD3DVERTEX2(m_pVertex2);
	}
};


//====================================================================
//			CLVertex クラスの定義 ＆ 実装
//====================================================================
class CLVertex{
	Skeleton::CLVertex	*m_pLVertex;
	COPY_CONSTRUCTOR_OPERATOR(CLVertex);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CLVertex(){
		g_Application.m_pSkeletonLVertexConstructor(&m_pLVertex);
	}
	CLVertex(long lVertexMax){
		g_Application.m_pSkeletonLVertexConstructor2(&m_pLVertex, lVertexMax);
	}
	~CLVertex(){
		g_Application.m_pSkeletonLVertexDestructor(&m_pLVertex);
	}
	void Init(long lVertexMax){
		g_Application.m_pSkeletonLVertexInit(m_pLVertex, lVertexMax);
	}
	void Set(long lNumber, const D3DXVECTOR3 *pVec3Pos, DWORD diffuse = 0xffffffff, DWORD specular = 0, const D3DXVECTOR2 *pVec2TexPos = NULL){
		g_Application.m_pSkeletonLVertexSet(m_pLVertex, lNumber, pVec3Pos, diffuse, specular, pVec2TexPos);
	}
	void CreateVertexBuffer(LPDIRECT3DDEVICE9 pD3DDevice){
		g_Application.m_pSkeletonLVertexCreateVertexBuffer(m_pLVertex, pD3DDevice);
	}
	void CreateIndexBuffer(LPDIRECT3DDEVICE9 pD3DDevice, WORD *pwIndexData, WORD wIndexSize){
		g_Application.m_pSkeletonLVertexCreateIndexBuffer(m_pLVertex, pD3DDevice, pwIndexData, wIndexSize);
	}
	void DrawPrimitive(LPDIRECT3DDEVICE9 pD3DDevice, D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount){
		g_Application.m_pSkeletonLVertexDrawPrimitive(m_pLVertex, pD3DDevice, PrimitiveType, PrimitiveCount);
	}
	operator const Skeleton::D3DLVERTEX*() const{
		return g_Application.m_pSkeletonLVertexLPD3DLVERTEX(m_pLVertex);
	}
};


//====================================================================
//			CLVertex2 クラスの定義 ＆ 実装
//====================================================================
class CLVertex2{
	Skeleton::CLVertex2	*m_pLVertex2;
	COPY_CONSTRUCTOR_OPERATOR(CLVertex2);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CLVertex2(){
		g_Application.m_pSkeletonLVertex2Constructor(&m_pLVertex2);
	}
	CLVertex2(long lVertexMax){
		g_Application.m_pSkeletonLVertex2Constructor2(&m_pLVertex2, lVertexMax);
	}
	~CLVertex2(){
		g_Application.m_pSkeletonLVertex2Destructor(&m_pLVertex2);
	}
	void Init(long lVertexMax){
		g_Application.m_pSkeletonLVertex2Init(m_pLVertex2, lVertexMax);
	}
	void Set(long lNumber, const D3DXVECTOR3 *pVec3Pos, DWORD diffuse = 0xffffffff, DWORD specular = 0, const D3DXVECTOR2 *pVec2TexPos0 = NULL, const D3DXVECTOR2 *pVec2TexPos1 = NULL){
		g_Application.m_pSkeletonLVertex2Set(m_pLVertex2, lNumber, pVec3Pos, diffuse, specular, pVec2TexPos0, pVec2TexPos1);
	}
	void CreateVertexBuffer(LPDIRECT3DDEVICE9 pD3DDevice){
		g_Application.m_pSkeletonLVertex2CreateVertexBuffer(m_pLVertex2, pD3DDevice);
	}
	void CreateIndexBuffer(LPDIRECT3DDEVICE9 pD3DDevice, WORD *pwIndexData, WORD wIndexSize){
		g_Application.m_pSkeletonLVertex2CreateIndexBuffer(m_pLVertex2, pD3DDevice, pwIndexData, wIndexSize);
	}
	void DrawPrimitive(LPDIRECT3DDEVICE9 pD3DDevice, D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount){
		g_Application.m_pSkeletonLVertex2DrawPrimitive(m_pLVertex2, pD3DDevice, PrimitiveType, PrimitiveCount);
	}
	operator const Skeleton::D3DLVERTEX2*() const{
		return g_Application.m_pSkeletonLVertex2LPD3DLVERTEX2(m_pLVertex2);
	}
};


//====================================================================
//			CTLVertex クラスの定義 ＆ 実装
//====================================================================
class CTLVertex{
	Skeleton::CTLVertex	*m_pTLVertex;
	COPY_CONSTRUCTOR_OPERATOR(CTLVertex);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CTLVertex(){
		g_Application.m_pSkeletonTLVertexConstructor(&m_pTLVertex);
	}
	CTLVertex(long lVertexMax){
		g_Application.m_pSkeletonTLVertexConstructor2(&m_pTLVertex, lVertexMax);
	}
	~CTLVertex(){
		g_Application.m_pSkeletonTLVertexDestructor(&m_pTLVertex);
	}
	void Init(long lVertexMax){
		g_Application.m_pSkeletonTLVertexInit(m_pTLVertex, lVertexMax);
	}
	void Set(long lNumber, const D3DXVECTOR4 *pVec4Pos, DWORD diffuse = 0xffffffff, DWORD specular = 0, const D3DXVECTOR2 *pVec2TexPos = NULL){
		g_Application.m_pSkeletonTLVertexSet(m_pTLVertex, lNumber, pVec4Pos, diffuse, specular, pVec2TexPos);
	}
	void CreateVertexBuffer(LPDIRECT3DDEVICE9 pD3DDevice){
		g_Application.m_pSkeletonTLVertexCreateVertexBuffer(m_pTLVertex, pD3DDevice);
	}
	void CreateIndexBuffer(LPDIRECT3DDEVICE9 pD3DDevice, WORD *pwIndexData, WORD wIndexSize){
		g_Application.m_pSkeletonTLVertexCreateIndexBuffer(m_pTLVertex, pD3DDevice, pwIndexData, wIndexSize);
	}
	void DrawPrimitive(LPDIRECT3DDEVICE9 pD3DDevice, D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount){
		g_Application.m_pSkeletonTLVertexDrawPrimitive(m_pTLVertex, pD3DDevice, PrimitiveType, PrimitiveCount);
	}
	operator const Skeleton::D3DTLVERTEX*() const{
		return g_Application.m_pSkeletonTLVertexLPD3DTLVERTEX(m_pTLVertex);
	}
};


//====================================================================
//			CPVertex クラスの定義 ＆ 実装
//====================================================================
class CPVertex{
	Skeleton::CPVertex	*m_pPVertex;
	COPY_CONSTRUCTOR_OPERATOR(CPVertex);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CPVertex(){
		g_Application.m_pSkeletonPVertexConstructor(&m_pPVertex);
	}
	CPVertex(long lVertexMax){
		g_Application.m_pSkeletonPVertexConstructor2(&m_pPVertex, lVertexMax);
	}
	~CPVertex(){
		g_Application.m_pSkeletonPVertexDestructor(&m_pPVertex);
	}
	void Init(long lVertexMax){
		g_Application.m_pSkeletonPVertexInit(m_pPVertex, lVertexMax);
	}
	void Set(long lNumber, const D3DXVECTOR3 *pVec3Pos, DWORD diffuse = 0xffffffff){
		g_Application.m_pSkeletonPVertexSet(m_pPVertex, lNumber, pVec3Pos, diffuse);
	}
	void CreateVertexBuffer(LPDIRECT3DDEVICE9 pD3DDevice){
		g_Application.m_pSkeletonPVertexCreateVertexBuffer(m_pPVertex, pD3DDevice);
	}
	void CreateIndexBuffer(LPDIRECT3DDEVICE9 pD3DDevice, WORD *pwIndexData, WORD wIndexSize){
		g_Application.m_pSkeletonPVertexCreateIndexBuffer(m_pPVertex, pD3DDevice, pwIndexData, wIndexSize);
	}
	void DrawPrimitive(LPDIRECT3DDEVICE9 pD3DDevice, D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount){
		g_Application.m_pSkeletonPVertexDrawPrimitive(m_pPVertex, pD3DDevice, PrimitiveType, PrimitiveCount);
	}
	operator const Skeleton::D3DPVERTEX*() const{
		return g_Application.m_pSkeletonPVertexLPD3DPVERTEX(m_pPVertex);
	}
};



//====================================================================
//			CXFile クラスの定義 ＆ 実装
//====================================================================
class CXFile{
	Skeleton::CXFile	*m_pXFile;
	COPY_CONSTRUCTOR_OPERATOR(CXFile);	// コピーコンストラクタ、operator = は使えません。↑※注意↑参照
public:
	CXFile(){
		g_Application.m_pSkeletonXFileConstructor(&m_pXFile);
	}
	~CXFile(){
		g_Application.m_pSkeletonXFileDestructor(&m_pXFile);
	}
	HRESULT Load(LPDIRECT3DDEVICE9 pD3DDevice, LPCTSTR c_szFileName){
		return g_Application.m_pSkeletonXFileLoad(m_pXFile, pD3DDevice, c_szFileName);
	}
	void Draw(const LPDIRECT3DDEVICE9 c_pD3DDevice) const{
		g_Application.m_pSkeletonXFileDraw(m_pXFile, c_pD3DDevice);
	}
	void Draw(const LPDIRECT3DDEVICE9 c_pD3DDevice, const LPDIRECT3DTEXTURE9 c_pTexture) const{
		g_Application.m_pSkeletonXFileDraw2(m_pXFile, c_pD3DDevice, c_pTexture);
	}
	void Draw(const LPDIRECT3DDEVICE9 c_pD3DDevice, const D3DMATERIAL9* c_pMaterial, const LPDIRECT3DTEXTURE9 c_pTexture) const{
		g_Application.m_pSkeletonXFileDraw3(m_pXFile, c_pD3DDevice, c_pMaterial, c_pTexture);
	}
	void DrawAlpha(const LPDIRECT3DDEVICE9 c_pD3DDevice, float fAlpha) const{
		g_Application.m_pSkeletonXFileDrawAlpha(m_pXFile, c_pD3DDevice, fAlpha);
	}
	void DrawShadow(const LPDIRECT3DDEVICE9 c_pD3DDevice, const D3DMATERIAL9 *c_pMtrlShadow) const{
		g_Application.m_pSkeletonXFileDrawShadow(m_pXFile, c_pD3DDevice, c_pMtrlShadow);
	}
	float GetMeshRadius(void) const{
		return g_Application.m_pSkeletonXFileGetMeshRadius(m_pXFile);
	}
	void SetScaling(D3DXMATRIX *pMtrxScaling, D3DXVECTOR3 vec3Scaling) const{
		g_Application.m_pSkeletonXFileSetScaling(m_pXFile, pMtrxScaling, vec3Scaling);
	}
	void SetScaling(D3DXMATRIX *pMtrxScaling, float fScaling) const{
		g_Application.m_pSkeletonXFileSetScaling2(m_pXFile, pMtrxScaling, fScaling);
	}
};


}		// SkeletonDll


//====================================================================
//			マクロ定義の除去
//====================================================================
#undef	COPY_CONSTRUCTOR_OPERATOR


#endif	// __SKELETONDLL_H__


//====================================================================