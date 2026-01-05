//====================================================================
//			CApplication クラス
//--------------------------------------------------------------------
//	ﾌｧｲﾙ名	 : Application.cpp
//	作成者	 : Copyright(C) 2002-2003 Takechiyo
//====================================================================


//====================================================================
//			プリコンパイル済みヘッダの使用
//====================================================================
#include	"..\Header\StdAfx.h"


//====================================================================
//			ヘッダファイルのインクルード
//====================================================================
#include	"..\Header\Application.h"
#include	"..\Skeleton\Header\MathStatic.h"
#include	"..\Header\InitialSetting.h"

#ifdef		_MSC_VER
#include	<crtdbg.h>
#endif


//====================================================================
//			マクロ定義
//====================================================================
#define		GET_PROC_ADDRESS(x)		if(!(m_p ## x = (x)::GetProcAddress(m_hModule, #x)))	return


//====================================================================
//			CApplication クラスの実装
//====================================================================

// コンストラクタ
CApplication::CApplication()
{
#ifdef		_MSC_VER
	//-------------------------- デバッグ時のみ --------------------------
	// 全てのレポート出力をメッセージボックスに表示
	_CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_WNDW);
	_CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_WNDW);
	_CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_WNDW);

	// プログラムの終了時に _CrtDumpMemoryLeaks を呼び出して、自動的にメモリ リークを検出
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	//--------------------------------------------------------------------
#endif

	// COMの初期化(CMusic内で、CoCreateInstanceを使用している為に、先にCOMの初期化が必要)
	m_bCleanupCOM = SUCCEEDED(::CoInitialize(NULL)) ? true : false;
	if(!m_bCleanupCOM)
	{
		::MessageBox(NULL, TEXT("CoInitialize FAILED"), TEXT("エラー"), MB_OK | MB_ICONERROR);
		return;
	}


#ifndef		STATIC_LIBRARY

#if defined	_DEBUG && defined _MSC_VER && _MSC_VER == 1200
	m_hModule = ::LoadLibrary(TEXT("Skeleton\\Skeleton_d.dll"));
#else	// defined	_DEBUG && defined _MSC_VER
	m_hModule = ::LoadLibrary(TEXT("Skeleton\\Skeleton.dll"));
#endif	// defined	_DEBUG && defined _MSC_VER
	if(!m_hModule)
	{
		::MessageBox(NULL, TEXT("LoadLibrary FAILED"), TEXT("エラー"), MB_OK | MB_ICONERROR);
		return;
	}


	GET_PROC_ADDRESS(SkeletonAlpha2DConstructor);
	GET_PROC_ADDRESS(SkeletonAlpha2DConstructor2);
	GET_PROC_ADDRESS(SkeletonAlpha2DDestructor);
	GET_PROC_ADDRESS(SkeletonAlpha2DInit);
	GET_PROC_ADDRESS(SkeletonAlpha2DDraw);

	GET_PROC_ADDRESS(SkeletonAlpha3DConstructor);
	GET_PROC_ADDRESS(SkeletonAlpha3DConstructor2);
	GET_PROC_ADDRESS(SkeletonAlpha3DDestructor);
	GET_PROC_ADDRESS(SkeletonAlpha3DInit);
	GET_PROC_ADDRESS(SkeletonAlpha3DDraw);

	GET_PROC_ADDRESS(SkeletonCameraConstructor);
	GET_PROC_ADDRESS(SkeletonCameraConstructor2);
	GET_PROC_ADDRESS(SkeletonCameraInit);
	GET_PROC_ADDRESS(SkeletonCameraView);
	GET_PROC_ADDRESS(SkeletonCameraProjection);
	GET_PROC_ADDRESS(SkeletonCameraSetViewport);
	GET_PROC_ADDRESS(SkeletonCameraSetViewport2);

	GET_PROC_ADDRESS(SkeletonErrorConstructor);
	GET_PROC_ADDRESS(SkeletonErrorDestructor);
	GET_PROC_ADDRESS(SkeletonErrorMessageBox);
	GET_PROC_ADDRESS(SkeletonErrorSetFileLine);
	GET_PROC_ADDRESS(SkeletonErrorSetMsgVaList);
	GET_PROC_ADDRESS(SkeletonErrorSetErrMsgVaList);
	GET_PROC_ADDRESS(SkeletonErrorSetErrMsg2);
	GET_PROC_ADDRESS(SkeletonErrorSetMsgApiVaList);
	GET_PROC_ADDRESS(SkeletonErrorSetErrMsgApiVaList);
	GET_PROC_ADDRESS(SkeletonErrorSetMsgDXVaList);
	GET_PROC_ADDRESS(SkeletonErrorSetErrMsgDXVaList);
	GET_PROC_ADDRESS(SkeletonErrorIsString);

	GET_PROC_ADDRESS(SkeletonFormatConstructor);
	GET_PROC_ADDRESS(SkeletonFormatDestructor);
	GET_PROC_ADDRESS(SkeletonFormatInit);
	GET_PROC_ADDRESS(SkeletonFormatInitRender);
	GET_PROC_ADDRESS(SkeletonFormatRelease);
	GET_PROC_ADDRESS(SkeletonFormatDrawCaption);
	GET_PROC_ADDRESS(SkeletonFormatSleep);
	GET_PROC_ADDRESS(SkeletonFormatEventClose);
	GET_PROC_ADDRESS(SkeletonFormatEventIsActive);
	GET_PROC_ADDRESS(SkeletonFormatEventResolution);
	GET_PROC_ADDRESS(SkeletonFormatSetDesktopRect);
	GET_PROC_ADDRESS(SkeletonFormatChangeBackBufferFormat);
	GET_PROC_ADDRESS(SkeletonFormatChangeModeOrResolution);
	GET_PROC_ADDRESS(SkeletonFormatPostMessage_ChangeMode);
	GET_PROC_ADDRESS(SkeletonFormatPostMessage_ChangeResolution);
	GET_PROC_ADDRESS(SkeletonFormatPostMessage_ChangeResolution2);
	GET_PROC_ADDRESS(SkeletonFormatGetChangeResolution);
	GET_PROC_ADDRESS(SkeletonFormatGetFlags);
	GET_PROC_ADDRESS(SkeletonFormatIsWindowed);
	GET_PROC_ADDRESS(SkeletonFormatGet_pWindowed);
	GET_PROC_ADDRESS(SkeletonFormatIsActive);
	GET_PROC_ADDRESS(SkeletonFormatGetHINSTANCE);
	GET_PROC_ADDRESS(SkeletonFormatGetHWND);
	GET_PROC_ADDRESS(SkeletonFormatSetFPS);
	GET_PROC_ADDRESS(SkeletonFormatGetFlameTime);
	GET_PROC_ADDRESS(SkeletonFormatGetLPDIRECT3D9);
	GET_PROC_ADDRESS(SkeletonFormatGetLPDIRECT3DDEVICE9);
	GET_PROC_ADDRESS(SkeletonFormatGet_pPresentParams);
	GET_PROC_ADDRESS(SkeletonFormatIsActiveSound);
	GET_PROC_ADDRESS(SkeletonFormatSetActiveSound);
	GET_PROC_ADDRESS(SkeletonFormatGet_pInformation);
	GET_PROC_ADDRESS(SkeletonFormatGet_pConfig);
	GET_PROC_ADDRESS(SkeletonFormatIsReadConfigFile);
	GET_PROC_ADDRESS(SkeletonFormatCaptureScreen);
	GET_PROC_ADDRESS(SkeletonFormatCaptureScreen2);
	GET_PROC_ADDRESS(SkeletonFormatGetHACCEL);
	GET_PROC_ADDRESS(SkeletonFormatTrackPopupMenu);

	GET_PROC_ADDRESS(SkeletonFormatConfigConstructor);
	GET_PROC_ADDRESS(SkeletonFormatConfigDestructor);
	GET_PROC_ADDRESS(SkeletonFormatConfigSetKeyAndJoy);
	GET_PROC_ADDRESS(SkeletonFormatConfigIsWindowed);
	GET_PROC_ADDRESS(SkeletonFormatConfigGetWidth);
	GET_PROC_ADDRESS(SkeletonFormatConfigGetHeight);
	GET_PROC_ADDRESS(SkeletonFormatConfigIsActiveSound);
	GET_PROC_ADDRESS(SkeletonFormatConfigGetKeyboard);
	GET_PROC_ADDRESS(SkeletonFormatConfigGetJoystick);

	GET_PROC_ADDRESS(SkeletonFilePackConstructor);
	GET_PROC_ADDRESS(SkeletonFilePackDestructor);
	GET_PROC_ADDRESS(SkeletonFilePackRead);
	GET_PROC_ADDRESS(SkeletonFilePackBegin);
	GET_PROC_ADDRESS(SkeletonFilePackEnd);
	GET_PROC_ADDRESS(SkeletonFilePackGet_pcData);
	GET_PROC_ADDRESS(SkeletonFilePackGetFileLength);

	GET_PROC_ADDRESS(SkeletonInputMouseGetXValueDirect);
	GET_PROC_ADDRESS(SkeletonInputMouseGetYValueDirect);
	GET_PROC_ADDRESS(SkeletonInputMouseGetZValueDirect);
	GET_PROC_ADDRESS(SkeletonInputMouseIsLeftDirect);
	GET_PROC_ADDRESS(SkeletonInputMouseIsRightDirect);
	GET_PROC_ADDRESS(SkeletonInputMouseIsMiddleDirect);
	GET_PROC_ADDRESS(SkeletonInputMouseGetXValueBuffering);
	GET_PROC_ADDRESS(SkeletonInputMouseGetYValueBuffering);
	GET_PROC_ADDRESS(SkeletonInputMouseGetZValueBuffering);
	GET_PROC_ADDRESS(SkeletonInputMouseIsLeftPush);
	GET_PROC_ADDRESS(SkeletonInputMouseIsRightPush);
	GET_PROC_ADDRESS(SkeletonInputMouseIsMiddlePush);
	GET_PROC_ADDRESS(SkeletonInputMouseIsLeftPull);
	GET_PROC_ADDRESS(SkeletonInputMouseIsRightPull);
	GET_PROC_ADDRESS(SkeletonInputMouseIsMiddlePull);
	GET_PROC_ADDRESS(SkeletonInputMouseGetCursorPos);
	GET_PROC_ADDRESS(SkeletonInputMouseGetCursorPos2);
	GET_PROC_ADDRESS(SkeletonInputMouseSetCursorPos);
	GET_PROC_ADDRESS(SkeletonInputMouseSetCursorPos2);

	GET_PROC_ADDRESS(SkeletonInputConstructor);
	GET_PROC_ADDRESS(SkeletonInputDestructor);
	GET_PROC_ADDRESS(SkeletonInputInit);
	GET_PROC_ADDRESS(SkeletonInputSetConfig);
	GET_PROC_ADDRESS(SkeletonInputSetConfig2);
	GET_PROC_ADDRESS(SkeletonInputDetect);
	GET_PROC_ADDRESS(SkeletonInputEventActive);
	GET_PROC_ADDRESS(SkeletonInputGetJoystickCount);
	GET_PROC_ADDRESS(SkeletonInputGetPlayerCount);
	GET_PROC_ADDRESS(SkeletonInputGetKeyIndex);
	GET_PROC_ADDRESS(SkeletonInputGetJoyIndex);
	GET_PROC_ADDRESS(SkeletonInputGetXPosDirect);
	GET_PROC_ADDRESS(SkeletonInputGetYPosDirect);
	GET_PROC_ADDRESS(SkeletonInputIsKeyDirect);
	GET_PROC_ADDRESS(SkeletonInputIsDownPush);
	GET_PROC_ADDRESS(SkeletonInputIsLeftPush);
	GET_PROC_ADDRESS(SkeletonInputIsRightPush);
	GET_PROC_ADDRESS(SkeletonInputIsUpPush);
	GET_PROC_ADDRESS(SkeletonInputIsKeyPush);
	GET_PROC_ADDRESS(SkeletonInputIsDownPull);
	GET_PROC_ADDRESS(SkeletonInputIsLeftPull);
	GET_PROC_ADDRESS(SkeletonInputIsRightPull);
	GET_PROC_ADDRESS(SkeletonInputIsUpPull);
	GET_PROC_ADDRESS(SkeletonInputIsKeyPull);

	GET_PROC_ADDRESS(SkeletonMusicConstructor);
	GET_PROC_ADDRESS(SkeletonMusicDestructor);
	GET_PROC_ADDRESS(SkeletonMusicInit);
	GET_PROC_ADDRESS(SkeletonMusicRelease);
	GET_PROC_ADDRESS(SkeletonMusicReadMCI);
	GET_PROC_ADDRESS(SkeletonMusicReadWav);
	GET_PROC_ADDRESS(SkeletonMusicSetMasterVolume);
	GET_PROC_ADDRESS(SkeletonMusicGetMasterVolume);
	GET_PROC_ADDRESS(SkeletonMusicEventActive);
	GET_PROC_ADDRESS(SkeletonMusicPlayMCI);
	GET_PROC_ADDRESS(SkeletonMusicEventPlayMCI);
	GET_PROC_ADDRESS(SkeletonMusicStopMCI);
	GET_PROC_ADDRESS(SkeletonMusicPlayWav);
	GET_PROC_ADDRESS(SkeletonMusicStopWav);
	GET_PROC_ADDRESS(SkeletonMusicIsPlayingWav);

	GET_PROC_ADDRESS(SkeletonOggVorbisConstructor);
	GET_PROC_ADDRESS(SkeletonOggVorbisDestructor);
	GET_PROC_ADDRESS(SkeletonOggVorbisInit);
	GET_PROC_ADDRESS(SkeletonOggVorbisRelease);
	GET_PROC_ADDRESS(SkeletonOggVorbisRelease2);
	GET_PROC_ADDRESS(SkeletonOggVorbisLoad);
	GET_PROC_ADDRESS(SkeletonOggVorbisMove);
	GET_PROC_ADDRESS(SkeletonOggVorbisPlay);
	GET_PROC_ADDRESS(SkeletonOggVorbisPause);
	GET_PROC_ADDRESS(SkeletonOggVorbisChange);
	GET_PROC_ADDRESS(SkeletonOggVorbisEventActive);

	GET_PROC_ADDRESS(SkeletonCharConstructor);
	GET_PROC_ADDRESS(SkeletonCharDestructor);
	GET_PROC_ADDRESS(SkeletonCharBegin);
	GET_PROC_ADDRESS(SkeletonCharEnd);
	GET_PROC_ADDRESS(SkeletonCharEventChar);
	GET_PROC_ADDRESS(SkeletonCharEventImeEndComposition);
	GET_PROC_ADDRESS(SkeletonCharEventImeNotify);
	GET_PROC_ADDRESS(SkeletonCharGetString);

	GET_PROC_ADDRESS(SkeletonText2DConstructor);
	GET_PROC_ADDRESS(SkeletonText2DDestructor);
	GET_PROC_ADDRESS(SkeletonText2DInitFont);
	GET_PROC_ADDRESS(SkeletonText2DDraw);
	GET_PROC_ADDRESS(SkeletonText2DDrawVaList);
	GET_PROC_ADDRESS(SkeletonText2DBegin);
	GET_PROC_ADDRESS(SkeletonText2DEnd);
	GET_PROC_ADDRESS(SkeletonText2DLPD3DXFONT);

	GET_PROC_ADDRESS(SkeletonText3DConstructor);
	GET_PROC_ADDRESS(SkeletonText3DDestructor);
	GET_PROC_ADDRESS(SkeletonText3DInitFont);
	GET_PROC_ADDRESS(SkeletonText3DDraw);

	GET_PROC_ADDRESS(SkeletonTextureConstructor);
	GET_PROC_ADDRESS(SkeletonTextureDestructor);
	GET_PROC_ADDRESS(SkeletonTextureRead);
	GET_PROC_ADDRESS(SkeletonTextureReadNonCode);
	GET_PROC_ADDRESS(SkeletonTextureCreateOffscreen);
	GET_PROC_ADDRESS(SkeletonTextureCreateOffscreen2);
	GET_PROC_ADDRESS(SkeletonTextureCreateMipMap);
	GET_PROC_ADDRESS(SkeletonTextureReadMipMap);
	GET_PROC_ADDRESS(SkeletonTextureBeginRenderTexture);
	GET_PROC_ADDRESS(SkeletonTextureBeginRenderTextureDepth);
	GET_PROC_ADDRESS(SkeletonTextureEndRenderTexture);
	GET_PROC_ADDRESS(SkeletonTextureLPDIRECT3DTEXTURE9);
	GET_PROC_ADDRESS(SkeletonTextureLPLPDIRECT3DTEXTURE9);

	GET_PROC_ADDRESS(SkeletonVertexConstructor);
	GET_PROC_ADDRESS(SkeletonVertexConstructor2);
	GET_PROC_ADDRESS(SkeletonVertexDestructor);
	GET_PROC_ADDRESS(SkeletonVertexInit);
	GET_PROC_ADDRESS(SkeletonVertexSet);
	GET_PROC_ADDRESS(SkeletonVertexCreateVertexBuffer);
	GET_PROC_ADDRESS(SkeletonVertexCreateIndexBuffer);
	GET_PROC_ADDRESS(SkeletonVertexDrawPrimitive);
	GET_PROC_ADDRESS(SkeletonVertexLPD3DVERTEX);

	GET_PROC_ADDRESS(SkeletonVertex2Constructor);
	GET_PROC_ADDRESS(SkeletonVertex2Constructor2);
	GET_PROC_ADDRESS(SkeletonVertex2Destructor);
	GET_PROC_ADDRESS(SkeletonVertex2Init);
	GET_PROC_ADDRESS(SkeletonVertex2Set);
	GET_PROC_ADDRESS(SkeletonVertex2CreateVertexBuffer);
	GET_PROC_ADDRESS(SkeletonVertex2CreateIndexBuffer);
	GET_PROC_ADDRESS(SkeletonVertex2DrawPrimitive);
	GET_PROC_ADDRESS(SkeletonVertex2LPD3DVERTEX2);

	GET_PROC_ADDRESS(SkeletonLVertexConstructor);
	GET_PROC_ADDRESS(SkeletonLVertexConstructor2);
	GET_PROC_ADDRESS(SkeletonLVertexDestructor);
	GET_PROC_ADDRESS(SkeletonLVertexInit);
	GET_PROC_ADDRESS(SkeletonLVertexSet);
	GET_PROC_ADDRESS(SkeletonLVertexCreateVertexBuffer);
	GET_PROC_ADDRESS(SkeletonLVertexCreateIndexBuffer);
	GET_PROC_ADDRESS(SkeletonLVertexDrawPrimitive);
	GET_PROC_ADDRESS(SkeletonLVertexLPD3DLVERTEX);

	GET_PROC_ADDRESS(SkeletonLVertex2Constructor);
	GET_PROC_ADDRESS(SkeletonLVertex2Constructor2);
	GET_PROC_ADDRESS(SkeletonLVertex2Destructor);
	GET_PROC_ADDRESS(SkeletonLVertex2Init);
	GET_PROC_ADDRESS(SkeletonLVertex2Set);
	GET_PROC_ADDRESS(SkeletonLVertex2CreateVertexBuffer);
	GET_PROC_ADDRESS(SkeletonLVertex2CreateIndexBuffer);
	GET_PROC_ADDRESS(SkeletonLVertex2DrawPrimitive);
	GET_PROC_ADDRESS(SkeletonLVertex2LPD3DLVERTEX2);

	GET_PROC_ADDRESS(SkeletonTLVertexConstructor);
	GET_PROC_ADDRESS(SkeletonTLVertexConstructor2);
	GET_PROC_ADDRESS(SkeletonTLVertexDestructor);
	GET_PROC_ADDRESS(SkeletonTLVertexInit);
	GET_PROC_ADDRESS(SkeletonTLVertexSet);
	GET_PROC_ADDRESS(SkeletonTLVertexCreateVertexBuffer);
	GET_PROC_ADDRESS(SkeletonTLVertexCreateIndexBuffer);
	GET_PROC_ADDRESS(SkeletonTLVertexDrawPrimitive);
	GET_PROC_ADDRESS(SkeletonTLVertexLPD3DTLVERTEX);

	GET_PROC_ADDRESS(SkeletonPVertexConstructor);
	GET_PROC_ADDRESS(SkeletonPVertexConstructor2);
	GET_PROC_ADDRESS(SkeletonPVertexDestructor);
	GET_PROC_ADDRESS(SkeletonPVertexInit);
	GET_PROC_ADDRESS(SkeletonPVertexSet);
	GET_PROC_ADDRESS(SkeletonPVertexCreateVertexBuffer);
	GET_PROC_ADDRESS(SkeletonPVertexCreateIndexBuffer);
	GET_PROC_ADDRESS(SkeletonPVertexDrawPrimitive);
	GET_PROC_ADDRESS(SkeletonPVertexLPD3DPVERTEX);

	GET_PROC_ADDRESS(SkeletonXFileConstructor);
	GET_PROC_ADDRESS(SkeletonXFileDestructor);
	GET_PROC_ADDRESS(SkeletonXFileLoad);
	GET_PROC_ADDRESS(SkeletonXFileDraw);
	GET_PROC_ADDRESS(SkeletonXFileDraw2);
	GET_PROC_ADDRESS(SkeletonXFileDraw3);
	GET_PROC_ADDRESS(SkeletonXFileDrawAlpha);
	GET_PROC_ADDRESS(SkeletonXFileDrawShadow);
	GET_PROC_ADDRESS(SkeletonXFileGetMeshRadius);
	GET_PROC_ADDRESS(SkeletonXFileSetScaling);
	GET_PROC_ADDRESS(SkeletonXFileSetScaling2);


#ifndef		_MSC_VER
	GET_PROC_ADDRESS(SkeletonD3DXColorAdd);
	GET_PROC_ADDRESS(SkeletonD3DXColorAdjustContrast);
	GET_PROC_ADDRESS(SkeletonD3DXColorAdjustSaturation);
	GET_PROC_ADDRESS(SkeletonD3DXColorLerp);
	GET_PROC_ADDRESS(SkeletonD3DXColorModulate);
	GET_PROC_ADDRESS(SkeletonD3DXColorNegative);
	GET_PROC_ADDRESS(SkeletonD3DXColorScale);
	GET_PROC_ADDRESS(SkeletonD3DXColorSubtract);
	GET_PROC_ADDRESS(SkeletonD3DXCreateMatrixStack);
	GET_PROC_ADDRESS(SkeletonD3DXFloat16To32Array);
	GET_PROC_ADDRESS(SkeletonD3DXFloat32To16Array);
	GET_PROC_ADDRESS(SkeletonD3DXFresnelTerm);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixAffineTransformation);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixAffineTransformation2D);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixDeterminant);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixIdentity);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixInverse);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixIsIdentity);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixLookAtLH);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixLookAtRH);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixMultiply);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixMultiplyTranspose);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixOrthoLH);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixOrthoOffCenterLH);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixOrthoOffCenterRH);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixOrthoRH);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixPerspectiveFovLH);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixPerspectiveFovRH);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixPerspectiveLH);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixPerspectiveOffCenterLH);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixPerspectiveOffCenterRH);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixPerspectiveRH);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixReflect);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixRotationAxis);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixRotationQuaternion);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixRotationX);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixRotationY);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixRotationYawPitchRoll);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixRotationZ);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixScaling);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixShadow);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixTransformation);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixTransformation2D);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixTranslation);
	GET_PROC_ADDRESS(SkeletonD3DXMatrixTranspose);
	GET_PROC_ADDRESS(SkeletonD3DXPlaneDot);
	GET_PROC_ADDRESS(SkeletonD3DXPlaneDotCoord);
	GET_PROC_ADDRESS(SkeletonD3DXPlaneDotNormal);
	GET_PROC_ADDRESS(SkeletonD3DXPlaneFromPointNormal);
	GET_PROC_ADDRESS(SkeletonD3DXPlaneFromPoints);
	GET_PROC_ADDRESS(SkeletonD3DXPlaneIntersectLine);
	GET_PROC_ADDRESS(SkeletonD3DXPlaneNormalize);
	GET_PROC_ADDRESS(SkeletonD3DXPlaneScale);
	GET_PROC_ADDRESS(SkeletonD3DXPlaneTransform);
	GET_PROC_ADDRESS(SkeletonD3DXPlaneTransformArray);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionBaryCentric);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionConjugate);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionDot);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionExp);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionIdentity);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionInverse);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionIsIdentity);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionLength);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionLengthSq);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionLn);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionMultiply);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionNormalize);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionRotationAxis);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionRotationMatrix);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionRotationYawPitchRoll);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionSlerp);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionSquad);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionSquadSetup);
	GET_PROC_ADDRESS(SkeletonD3DXQuaternionToAxisAngle);
	GET_PROC_ADDRESS(SkeletonD3DXSHAdd);
	GET_PROC_ADDRESS(SkeletonD3DXSHDot);
	GET_PROC_ADDRESS(SkeletonD3DXSHEvalConeLight);
	GET_PROC_ADDRESS(SkeletonD3DXSHEvalDirection);
	GET_PROC_ADDRESS(SkeletonD3DXSHEvalDirectionalLight);
	GET_PROC_ADDRESS(SkeletonD3DXSHEvalHemisphereLight);
	GET_PROC_ADDRESS(SkeletonD3DXSHEvalSphericalLight);
	GET_PROC_ADDRESS(SkeletonD3DXSHProjectCubeMap);
	GET_PROC_ADDRESS(SkeletonD3DXSHRotate);
	GET_PROC_ADDRESS(SkeletonD3DXSHRotateZ);
	GET_PROC_ADDRESS(SkeletonD3DXSHScale);
	GET_PROC_ADDRESS(SkeletonD3DXVec2Add);
	GET_PROC_ADDRESS(SkeletonD3DXVec2BaryCentric);
	GET_PROC_ADDRESS(SkeletonD3DXVec2CatmullRom);
	GET_PROC_ADDRESS(SkeletonD3DXVec2CCW);
	GET_PROC_ADDRESS(SkeletonD3DXVec2Dot);
	GET_PROC_ADDRESS(SkeletonD3DXVec2Hermite);
	GET_PROC_ADDRESS(SkeletonD3DXVec2Length);
	GET_PROC_ADDRESS(SkeletonD3DXVec2LengthSq);
	GET_PROC_ADDRESS(SkeletonD3DXVec2Lerp);
	GET_PROC_ADDRESS(SkeletonD3DXVec2Maximize);
	GET_PROC_ADDRESS(SkeletonD3DXVec2Minimize);
	GET_PROC_ADDRESS(SkeletonD3DXVec2Normalize);
	GET_PROC_ADDRESS(SkeletonD3DXVec2Scale);
	GET_PROC_ADDRESS(SkeletonD3DXVec2Subtract);
	GET_PROC_ADDRESS(SkeletonD3DXVec2Transform);
	GET_PROC_ADDRESS(SkeletonD3DXVec2TransformArray);
	GET_PROC_ADDRESS(SkeletonD3DXVec2TransformCoord);
	GET_PROC_ADDRESS(SkeletonD3DXVec2TransformCoordArray);
	GET_PROC_ADDRESS(SkeletonD3DXVec2TransformNormal);
	GET_PROC_ADDRESS(SkeletonD3DXVec2TransformNormalArray);
	GET_PROC_ADDRESS(SkeletonD3DXVec3Add);
	GET_PROC_ADDRESS(SkeletonD3DXVec3BaryCentric);
	GET_PROC_ADDRESS(SkeletonD3DXVec3CatmullRom);
	GET_PROC_ADDRESS(SkeletonD3DXVec3Cross);
	GET_PROC_ADDRESS(SkeletonD3DXVec3Dot);
	GET_PROC_ADDRESS(SkeletonD3DXVec3Hermite);
	GET_PROC_ADDRESS(SkeletonD3DXVec3Length);
	GET_PROC_ADDRESS(SkeletonD3DXVec3LengthSq);
	GET_PROC_ADDRESS(SkeletonD3DXVec3Lerp);
	GET_PROC_ADDRESS(SkeletonD3DXVec3Maximize);
	GET_PROC_ADDRESS(SkeletonD3DXVec3Minimize);
	GET_PROC_ADDRESS(SkeletonD3DXVec3Normalize);
	GET_PROC_ADDRESS(SkeletonD3DXVec3Project);
	GET_PROC_ADDRESS(SkeletonD3DXVec3ProjectArray);
	GET_PROC_ADDRESS(SkeletonD3DXVec3Scale);
	GET_PROC_ADDRESS(SkeletonD3DXVec3Subtract);
	GET_PROC_ADDRESS(SkeletonD3DXVec3Transform);
	GET_PROC_ADDRESS(SkeletonD3DXVec3TransformArray);
	GET_PROC_ADDRESS(SkeletonD3DXVec3TransformCoord);
	GET_PROC_ADDRESS(SkeletonD3DXVec3TransformCoordArray);
	GET_PROC_ADDRESS(SkeletonD3DXVec3TransformNormal);
	GET_PROC_ADDRESS(SkeletonD3DXVec3TransformNormalArray);
	GET_PROC_ADDRESS(SkeletonD3DXVec3Unproject);
	GET_PROC_ADDRESS(SkeletonD3DXVec3UnprojectArray);
	GET_PROC_ADDRESS(SkeletonD3DXVec4Add);
	GET_PROC_ADDRESS(SkeletonD3DXVec4BaryCentric);
	GET_PROC_ADDRESS(SkeletonD3DXVec4CatmullRom);
	GET_PROC_ADDRESS(SkeletonD3DXVec4Cross);
	GET_PROC_ADDRESS(SkeletonD3DXVec4Dot);
	GET_PROC_ADDRESS(SkeletonD3DXVec4Hermite);
	GET_PROC_ADDRESS(SkeletonD3DXVec4Length);
	GET_PROC_ADDRESS(SkeletonD3DXVec4LengthSq);
	GET_PROC_ADDRESS(SkeletonD3DXVec4Lerp);
	GET_PROC_ADDRESS(SkeletonD3DXVec4Maximize);
	GET_PROC_ADDRESS(SkeletonD3DXVec4Minimize);
	GET_PROC_ADDRESS(SkeletonD3DXVec4Normalize);
	GET_PROC_ADDRESS(SkeletonD3DXVec4Scale);
	GET_PROC_ADDRESS(SkeletonD3DXVec4Subtract);
	GET_PROC_ADDRESS(SkeletonD3DXVec4Transform);
	GET_PROC_ADDRESS(SkeletonD3DXVec4TransformArray);
#endif		// _MSC_VER

#endif		// STATIC_LIBRARY

	g_pError = new CError(OUTPUT_ERROR_FILE, ERROR_FILE_PATH, OUTPUT_DEBUG_STRING, TRACE_FILE_PATH, DELETE_ERROR_FILE);
	g_pFormat = new CFormat;
#ifdef	_DEBUG
	g_pFilePack = new CFilePack(true);
#else	// _DEBUG
	g_pFilePack = new CFilePack(false);
#endif	// _DEBUG
	g_pInput = new CInput;
	g_pFormat->Get_pConfig()->SetKeyAndJoy(g_pInput->GetKeyIndex(), g_pInput->GetJoyIndex());
	g_pMusic = new CMusic;
	g_pOggVorbis = new COggVorbis;
	g_pChar = new CChar;
	g_pMath = new CMath;
}


// デストラクタ
CApplication::~CApplication()
{
	SAFE_DELETE(g_pMath);
	SAFE_DELETE(g_pChar);
	SAFE_DELETE(g_pOggVorbis);
	SAFE_DELETE(g_pMusic);
	SAFE_DELETE(g_pInput);
	SAFE_DELETE(g_pFilePack);
	SAFE_DELETE(g_pFormat);
	SAFE_DELETE(g_pError);

#ifndef		STATIC_LIBRARY
	if(m_hModule)
		::FreeLibrary(m_hModule);
#endif

	// COMを解放
	if(m_bCleanupCOM)
		::CoUninitialize();
}


//====================================================================