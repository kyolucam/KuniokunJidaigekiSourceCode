//====================================================================
//			CScreen クラス
//--------------------------------------------------------------------
//	処理内容 : 画面を操作するクラスの定義
//	ﾌｧｲﾙ名	 : Screen.h
//	作成者	 : Copyright(C) 2003 ※※ ※※
//====================================================================


#pragma	once

//#include	"..\Header\Charactor.h"
//#include	"..\Header\COMAction.h"
//#include	"..\Header\Music.h"
#include	"..\Header\Etc.h"

#ifndef	__SCREEN_H__
#define	__SCREEN_H__


//====================================================================
//			ヘッダファイルのインクルード
//====================================================================
#pragma warning(disable:4786)  // VisualC++6.0の警告対策
#include <set>
#include <vector>        // クラス vector を利用
#include <valarray>
#include <mbstring.h>
using namespace std;

//====================================================================
//			CScreen クラスの定義
//====================================================================
class CScreen{
public:
	HDC hdcSurface;
	int surfaceWIDTH;
	int surfaceHEIGHT;
	short surfaceMAG;
	HDC hdcDirectX;
	HBITMAP hSurfacebmp;
	BITMAP surfacebmp;
	D3DSURFACE_DESC s_desc;
	LPDIRECT3DSURFACE9 main_Surface;
	LPDIRECT3DSURFACE9 g_lpBackBuffer;
	// デストラクタ
	virtual ~CScreen(){}

	// 描画の初期設定等
	// 引数、戻値なし。
	virtual void InitRender(void){}

	// 解放処理
	// 引数、戻値なし。
	virtual void Release(void){}

	// メイン
	// 引数、戻値なし。
	virtual void Main(void){}

	// 動作
	// 引数、戻値なし。
	virtual void Move(void){}

	// 描画
	// 引数、戻値なし。
	virtual void Draw(void){}

	// 終了(ESCキーが押されたとき)
	// 引数、戻値なし。
	virtual void Exit(void);
};


//====================================================================
//			CScreenInit クラスの定義
//====================================================================
class CScreenInit : public CScreen{
public:
	void Main(void);
};


//====================================================================
//			CScreenStage クラスの定義
//====================================================================
class CScreenStage : public CScreen{
public:
	
	HRESULT hrs; 

	// CText2D クラスのオブジェクトを宣言
	CText2D		m_Text;
	HFONT hFont;
	LOGFONT lfFont;

	
	LPDIRECT3DTEXTURE9	body_Texture;
	LPDIRECT3DTEXTURE9	body_Texture2;
	LPD3DXSPRITE pSprite;

//サーフェス
	HDC hdcDefault;
	HBITMAP hDefaultbmp;
	BITMAP defaultbmp;
	HDC hdcDefault2;
	HBITMAP hDefaultbmp2;
	BITMAP defaultbmp2;
	HDC hdcBody, hdcFace, hdcFollowerFace, hdcBack, hdcObject, hdcConsum, hdcWeapon, hdcString;
	HBITMAP hBodybmp, hBackbmp, hObjectbmp, hFacebmp, hFollowerFacebmp, hConsumbmp, hWeaponbmp, hStringbmp;
	BITMAP bodybmp, backbmp, objectbmp, facebmp, followerfacebmp, consumbmp, weaponbmp, stringbmp;
	HDC hdcBackMask, hdcObjectMask, hdcFaceMask, hdcFollowerFaceMask, hdcWeaponMask;
	HBITMAP hBackMaskbmp, hObjectMaskbmp, hFaceMaskbmp, hFollowerFaceMaskbmp, hWeaponMaskbmp;
	HDC hdcMono;
	HBITMAP hMonobmp;
	HDC hdcBodyMask;
	HBITMAP hBodyMaskbmp;
	HDC hdcStringMask;
	HBITMAP hStringMaskbmp;
	HDC hdcTechTei;
	HBITMAP hTechTeibmp;
	BITMAP techteibmp;
	HDC hdcTechTeiMask;
	HBITMAP hTechTeiMaskbmp;
	HDC hdcMap;
	HBITMAP hMapbmp;
	BITMAP mapbmp;
	HDC hdcMapFam;
	HBITMAP hMapFambmp;
	BITMAP mapfambmp;
	HDC hdcIndoor;
	HBITMAP hIndoorbmp;
	BITMAP indoorbmp;
	HDC hdcSubchara;
	HBITMAP hSubcharabmp;
	BITMAP subcharabmp;
	HDC hdcSubcharaMask;
	HBITMAP hSubcharaMaskbmp;
	HDC hdcNaming;
	HBITMAP hNamingbmp;
	BITMAP namingbmp;
	HDC hdcGirlFace;
	HBITMAP hGirlFacebmp;
	BITMAP girlfacebmp;
	HDC hdcGirlFaceMask;
	HBITMAP hGirlFacebmpMask;
	HDC hdcGeneralGirlFace;
	HBITMAP hGeneralGirlFacebmp;
	BITMAP generalgirlfacebmp;
	HDC hdcGeneralGirlFaceMask;
	HBITMAP hGeneralGirlFacebmpMask;
	HDC hdcTitle;
	HBITMAP hTitlebmp;
	BITMAP titlebmp;
	HDC hdcTitleSpecial;
	HBITMAP hTitleSpecialbmp;
	BITMAP titlespecialbmp;
	HDC hdcTitleSpecialMask;
	HBITMAP hTitleSpecialMaskbmp;
	HDC hdcTitleSpecialWork;
	HBITMAP hTitleSpecialWorkbmp;
	HDC hdcFaceLeftturn1;
	HBITMAP hFaceLeftturn1bmp;
	BITMAP faceleftturn1bmp;
	HDC hdcFaceLeftturn1Mask;
	HBITMAP hFaceLeftturn1bmpMask;
	HDC hdcFaceLeftturn2;
	HBITMAP hFaceLeftturn2bmp;
	BITMAP faceleftturn2bmp;
	HDC hdcFaceLeftturn2Mask;
	HBITMAP hFaceLeftturn2bmpMask;
	HDC hdcFaceLeftturn3;
	HBITMAP hFaceLeftturn3bmp;
	BITMAP faceleftturn3bmp;
	HDC hdcFaceLeftturn3Mask;
	HBITMAP hFaceLeftturn3bmpMask;
	HDC hdcFollowerFaceLeftturn1;
	HBITMAP hFollowerFaceLeftturn1bmp;
	BITMAP followerfaceleftturn1bmp;
	HDC hdcFollowerFaceLeftturn1Mask;
	HBITMAP hFollowerFaceLeftturn1bmpMask;
	HDC hdcFollowerFaceLeftturn2;
	HBITMAP hFollowerFaceLeftturn2bmp;
	BITMAP followerfaceleftturn2bmp;
	HDC hdcFollowerFaceLeftturn2Mask;
	HBITMAP hFollowerFaceLeftturn2bmpMask;
	HDC hdcFollowerFaceLeftturn3;
	HBITMAP hFollowerFaceLeftturn3bmp;
	BITMAP followerfaceleftturn3bmp;
	HDC hdcFollowerFaceLeftturn3Mask;
	HBITMAP hFollowerFaceLeftturn3bmpMask;
	HBITMAP hMonoFaceMaskbmp;
	HBITMAP hMonoFollowerFaceMaskbmp;
	HDC hdcThisScreen;
	HBITMAP hThisScreenbmp;
	BITMAP thisScreenbmp;
	HDC hdcDuelChara;
	HBITMAP hDuelCharabmp;
	BITMAP duelcharabmp;
	HDC hdcWeaponBlack;
	HBITMAP hWeaponBlackbmp;
	HDC hdcBattleBack;
	HBITMAP hBattleBackbmp;
	BITMAP battleBackbmp;
	HDC hdcBattleObject;
	HBITMAP hBattleObjectbmp;
	BITMAP battleObjectbmp;
	HDC hdcBattleObjectMask;
	HBITMAP hBattleObjectMaskbmp;
/*	vector<HDC> hdcNowBossBody;
	vector<HBITMAP> hNowBossBodybmp;
	HDC hdcNowFollowerBody;
	HBITMAP hNowFollowerBodybmp;
	BITMAP nowbodybmp;
	HDC hdcNowConsum;
	HBITMAP hNowConsumbmp;
	BITMAP nowconsumbmp;
	HDC hdcNowString;
	HBITMAP hNowStringbmp;
	BITMAP nowstringbmp;
*/	HBRUSH hbrush;
	RECT SrcRect,DestRect;
	LPDWORD lpPixel;
	COLORREF bkcolor;

//キャラクタクラス
	vector<BodyGraphic*> bdParty;
	vector<BodyGraphic*> bdBoss;
	vector<BodyGraphic*> bdFollower;
	vector<BodyGraphic*> bdNeutral;
	FaceGraphic *fcBoss;
	FaceGraphic *fclt1Boss;
	FaceGraphic *fclt2Boss;
	FaceGraphic *fclt3Boss;
	FaceGraphic *fcFollower;
	FaceGraphic *fclt1Follower;
	FaceGraphic *fclt2Follower;
	FaceGraphic *fclt3Follower;
	FaceGraphic *fcGirl;
	FaceGraphic *fcGeneralGirl;
//	ConsumptionGraphic *cs;
	vector<ConsumptionGraphic*> cs;
	DamageGraphic *dm;
	WeaponGraphic *we;
	vector<StringChara*> stcha;		//文字
	vector<StringChara*> ststcha;		//文字
//	StringChara *nowststcha;		//文字
	vector<Speech*> spc;			//台詞
	vector<SpeakChara*> spchal;	//長台詞表示
	vector<SpeakChara*> spchas;	//短台詞表示
	vector<SpeakChara*> spchaq;	//質問台詞表示
	vector<Chara*> chara;		//キャラ
	vector<Chara*> partyChara;		//仲間キャラ
	vector<Chara*> supportingChara;		//脇役キャラ
	vector<Chara*> outChara;		//離脱キャラ
	vector<COMAction*> coma;	//ＣＰＵの動作
	vector<COMAction*> partyComa;	//仲間ＣＰＵの動作
	vector<COMAction*> outComa;	//離脱ＣＰＵの動作
	Back *bk;				//背景
	vector<Family*> fm;			//一家処理
	ItemList *il;				//アイテム一覧
	ShopList *sl;				//ショップ一覧
	Etc *etc;				//その他関数
	RGBQUAD rgb[256];
	

	D3DXIMAGE_INFO body_Info;

	HRESULT hr;	
	RECT		rectSurface;

	int playerNum;			//プレイヤーの数
	int COMNum;			//引き連れるＣＰＵキャラの数
	vector<double> moveX;			//プレイヤーのx座標移動距離
	vector<int> mainXChara;			//中心となるキャラ番号
	double backX;				//背景のx座標
	double charX[255];			//キャラのx座標
	double charY[255];			//キャラのy座標
	double gosa;				//誤差
	
	DWORD beforeTime;
	DWORD frames;
	int FPS;
	
	//ステータス計算
	CalculateStatus *cas;
	//ステージ処理
	Stage *stg;

	//入力値クラス
	vector<Inputconvert*> inpc;
	vector<Party*> partyStatus;			//操作しているプレイヤー
	
	// キー入力受け取り
/*	int x[8], xPush[8], xPull[8];
	int y[8], yPush[8], yPull[8];
	int punch[8], punchPush[8], punchPull[8];
	int kick[8], kickPush[8], kickPull[8];
*/
	//領域表示
	bool aria[12];
	//水流の加速
	int accelType;
	int accelCount;
	//水流の影響
	int influence;
	//国数
	vector<int> countryFileNum;
	//国接続
	vector<int> countryUp, countryDown, countryLeft, countryRight;
	//国番号
	int countryNum;
	//エリア番号
	int areaNum;
	//汎用ファイルネーム
	char fileChar[100];
	char fileIntroChar[100];
	WCHAR fileWchar[100];
	//台詞表示速度
	int speakSpeed;
	//セリフ表示時間
	vector<int> speakCount;
	//敵の出現数
	byte enemyAppear;
	//雑魚の出現数
	int secondFollower;
	//主役キャラ番号
	vector<int> leadingCharaNum;

	//エリアチェンジ情報
	int nextCharaNum;
	int nextCountry;
	int nextArea;
	int nextPoint;
	int shopType;
	int shopList;
	
	//画面上の座標
//	double screenX[255];
	double screenY[255];
	double screenXAVE;				//プレイヤーのｘ座標平均
	double XAVE;					//平均点のｘ座標
	int screencheck;

	double topographyZ;		//地形上のz座標
	
	int flashCount;		//閃光カウント
	int mineCount;		//地雷カウント
	
//	vector<Sphere*> sph;		//当たり判定

	//y座標の並び
	set<double> orderY;
	vector<int> holdYChara;
//	set<double> interiorY;
	vector<int> orderYChara;
//	vector<int> interiorYChara;
//	vector<double> thisY;
	vector<int> thisYChara;
	vector<int> restYChara;
//	set<double> orderZ;
//	vector<double> orderZY;
//	vector<int> orderZChara;
//	vector<int> orderZYChara;
	vector<int> check;
	int thisYType;
	bool thisYOn;
	bool thisZOn;
	int charaNum;			 //キャラの数、配列orderYの要素数になる
	int sameYNum;			 //y座標が同じキャラの数

	//サウンド
	Music *bgm[255];
	Sound *bgms[255];
	
	//ファイル入出力
	int iii;
	int jjj;
	FILE *fp;
	string strs;
	vector<string*> strvec;
	vector<string> strvec2;
	char charss[1];
	char chars[512];
	char statuschar[10];
	char statuscharr;
	ifstream fi;
	ofstream fo;
	string str;					//一文字読み込み
	int start;				//データの始端
	int end;				//データの終端
	int rnd;				//乱数
	
	vector<vector<short> > COMData;	//ＣＰＵデータ格納
	vector<string> COMDataName;		//ＣＰＵの名前データ
	vector<vector<short> > CharaData;	//キャラデータ格納
	vector<string> CharaDataName;		//キャラの名前データ
	vector<vector<byte> > SpecialData;	//必殺技データ格納
	vector<vector<byte> > EquipData;	//通常装備データ格納
	vector<vector<byte> > HardEquipData;	//高難度装備データ格納
	vector<vector<byte> > FamilyData;	//一家データ格納
	vector<string> FamilyDataName;		//一家の名前データ
	vector<vector<short> > FollowerDataDuelSwitch;	//果し合い一家使用スイッチ
	vector<vector<string> > FollowerDataName;	//雑魚の名前データ格納
	vector<vector<int> > FamilyEvent;	//一家イベント格納
	vector<vector<string> > FamilyEventStringSet;	//一家イベント文字型一覧格納
	vector<vector<short> > BossNum;	//ボス番号格納
	vector<vector<byte> > BattleNum;	//戦闘有無番号格納
	vector<vector<int> > FirstMeetSpeech;	//初対面セリフ格納
	vector<vector<int> > AfterMeetSpeech;	//２回目以降セリフ格納
	vector<vector<int> > WinSpeech;			//勝利時セリフ格納
	vector<vector<int> > LoseSpeech;		//敗北時セリフ格納
	vector<vector<int> > SelectSpeech;		//選択セリフ格納
	vector<vector<int> > ConfirmSpeech;		//選択確認セリフ格納
	vector<int> ConfirmOnSpeech;	//選択確認セリフ条件格納
	vector<vector<int> > SelectOnceSpeech;		//再選択セリフ格納
	vector<vector<int> > YesSpeech;			//承諾セリフ格納
	vector<vector<int> > NoSpeech;			//拒否セリフ格納
	vector<string> PartyJoinStringSet;		//仲間増加イベント文字型一覧格納
	vector<vector<short> > PartyBossNum;	//仲間ボス番号格納
	vector<short> PartyDirectBossNum;	//仲間直接ボス番号格納
	vector<int> PartyDirectSpeechNum;	//仲間直接ボスセリフ番号格納
	vector<string> EventTalkStringSet;		//会話イベント文字型一覧格納
	vector<vector<short> > EventTalk;	//会話イベント格納
	vector<vector<int> > TalkSpeech;	//会話イベント内容格納
	vector<string> HomeTalkSpeechStringSet;		//文蔵家会話イベント文字型一覧格納
	vector<short> HomeTalkBossNum;	//文蔵家会話イベントボス番号格納
	vector<vector<int> > HomeTalkSpeech;	//文蔵家会話イベント内容格納
	vector<short> LeaveBossNum;	//離脱仲間番号格納
	vector<short> ComebackBossNum;	//復帰仲間番号格納
	vector<short> ChangeNum;	//ショップ変化番号格納
	vector<short> ChangeCountry;		//特殊変化国番号
	vector<short> ChangeArea;		//特殊変化エリア番号
	vector<byte> MapProperty;		//特殊変化マップ特性
	vector<byte> ShopEventType;		//ショップイベントタイプ
	vector<byte> ShopEventList;		//ショップイベントリスト
	vector<short> ShopEventMap;		//ショップイベントマップ
	vector<short> ItemEvent;		//アイテム入手
	vector<byte> SpecialEvent;		//必殺技習得
	vector<vector<string> > StoryProcessStringSet;	//ストーリープロセス文字型一覧格納
	vector<vector<short> > InputSwitch;			//入力スイッチ格納
	vector<short> EventType;			//発生イベントの種類格納
	vector<short> EventNum;			//発生イベント番号格納
	vector<vector<short> > OutputYesSwitch;			//出力受諾スイッチ格納
	vector<vector<short> > OutputNoSwitch;			//出力拒否スイッチ格納
	vector<byte> ExtraEndNum;			//特殊イベントエンディング難度番号格納
	vector<vector<byte> > ClothesColor;			//服の色格納
	vector<vector<byte> > SkinColor;				//肌の色格納
	vector<vector<byte> > LineColor;				//輪郭の色格納
	vector<vector<byte> > EyeColor;			//歯の色格納

	vector<vector<short> > NeutralData;	//中立キャラデータ格納
	vector<string> NeutralDataName;		//中立キャラの名前データ

	vector<vector<short> > DuelCharaData;	//果し合いキャラデータ格納
	vector<string> DuelCharaDataName;		//果し合いキャラの名前データ
	vector<vector<byte> > DuelSpecialData;	//果し合い必殺技データ格納
	vector<vector<short> > DuelSwitchData;	//果し合いスイッチデータ格納
	vector<vector<short> > DuelCharaData2;	//果し合い直接設定キャラデータ格納
	vector<string> DuelCharaDataName2;		//果し合い直接設定キャラの名前データ
	vector<vector<byte> > DuelSpecialData2;	//果し合い直接設定必殺技データ格納
	vector<vector<byte> > DuelEquipData2;	//果し合い直接設定装備データ格納

	vector<short> BattleCharaNum;		//格闘参加キャラ番号格納
	vector<bool> BattleBossOn;			//格闘参加キャラボス判定
	vector<int> BattleMagnification;		//格闘倍率
	int battleBossMaxNum;						//格闘ボス最大数
	vector<vector<byte> > battleBetList;	//格闘賭け対象
	vector<vector<int> > battleBetMoney;	//格闘賭け額
	int battleStageNum;						//格闘ステージ番号
	bool battleHallOn;						//格闘ステージ穴の有無
	vector<int> BattleQuinella;		//格闘連勝複式倍率
	byte battleTipsterNum;						//格闘予想屋数
	byte battleNowTipster;						//格闘現予想屋
	bool battleOkotoOn;						//格闘お琴予想参加
	vector<byte> BattleExpectType;		//格闘予想タイプ格納
	vector<vector<byte> > BattleFavoriteNum;		//格闘本命番号格納
	Stage *BattleOutStg;				//格闘退避ステージ処理
	vector<Chara*> BattleOutChara;		//格闘退避キャラ
	vector<COMAction*> BattleOutComa;	//格闘退避ＣＰＵの動作
	Back *BattleOutBk;				//格闘退避背景
	bool battleDrawOn;						//格闘引き分け
	vector<bool> BattleCorrectOn;			//格闘予想的中

	vector<short> JoystickPlace;				//ジョイスティックの使用の有無
	vector<vector<short> > KeyPlace;			//キーの配置
	vector<short> JoystickPlaceCopy;				//ジョイスティックの使用の有無
	vector<vector<short> > KeyPlaceCopy;			//キーの配置

	
	//すでに出現した雑魚キャラ数
	vector<short> followerEndNum;
	//未出の雑魚キャラ数
	vector<short> followerYetNum;
	//ボス出現
	bool bossOn;
	int SpeechEnd;		//セリフ発声数
	bool advertisementOn; //ボス能書き開始
	vector<int> bossSpeechFlow;		//セリフ流れ
	vector<int> bossLoseSpeech;		//やられセリフ
	vector<int> bossSelectSpeech;		//選択セリフ
	vector<int> bossConfirmSpeech;		//確認セリフ
	vector<int> bossSelectOnceSpeech;		//再選択セリフ
	vector<int> bossYesSpeech;		//肯定時セリフ
	vector<int> bossNoSpeech;		//否定時セリフ
	vector<int> bossWinSpeech;		//勝利セリフ
	bool bossYesNo;		//質問回答
	int nowSelectSpeech;		//質問キャラ
	int eventSpeechNum;		//会話イベント番号
	int scenarioNum;		//シナリオ番号
	int eventTime;		//特定時間後発生イベント時間
	vector<int> timeEvent;		//特定時間後発生イベント
	vector<bool> mapRnd;		//ランダム向き
	bool loseStart;		//やられ処理開始
	int loseCount;		//やられ状態カウント
	bool bossWinOn;		//ボス勝利判定
	bool enemyStatusOn;				//敵のステータス表示
	vector<byte> specialEfficacy;		//特殊効果一覧


	int TechteiCount;		//てくのす亭カウント
	byte latterAreaChangePoint;		//エリアチェンジ後半処理
	bool TechteiSwitchOff;
	bool TechteiSpeakOn;
	int TechteiFinishCount;
	int Menu;					//メニュー、0:アクション、1:エリアチェンジ、2:スタートメニュー
	int menuX;			//メニュー表示位置
	int cursorPoint;			//カーソル位置
	bool cursorLevel;			//カーソル段
	int cursorCount;			//カーソルカウント
	bool areachangeOn;			//エリアチェンジ判定
	byte showChara;				//表示キャラ
	int menuScreenX;			//メニュー画面表示位置
	int pageNumX;			//ページ番号ｘ位置
	int pageNumY;			//ページ番号ｙ位置
	int menuCursorX;			//メニュー内カーソルｘ位置
	int menuCursorY;			//メニュー内カーソルｙ位置
	int mapcharaCount;			//マップ上キャラカウント
	bool playerNumOn;			//プレイヤーの数決定
	bool COMNumOn;			//引き連れるＣＰＵキャラの数決定
	bool charaSelectOn;			//キャラの決定
	bool partyHitOn;			//味方同士の当たり判定決定
	bool playerOn;			//プレイヤー選択決定
	vector<int> nowChara;		//現状登録キャラ
	vector<int> mainCharaNum;
	int indicationX;		//体力気力、所持金表示位置
	byte indicationPage;	//体力気力、所持金表示ページ
	int subcharaMove;			//サブキャラの行動
	int subcharaCount;			//サブキャラのカウント
	vector<int> mainCharaMove;			//メインキャラの行動
	vector<int> mainCharaCount;			//メインキャラのカウント
	vector<byte> mainCharaDirec;			//メインキャラの向き
	int tradeFlow;			//取引の流れ
	bool guidanceOn;			//案内
	int tradeTurn;			//取引の順番
	bool speechFinishOn;			//セリフ完了
	Chara* thisChara;		//実行中キャラ
	bool charaInitOn;			//キャラ初期化
	vector<int> thisChaNum;		//使用可能キャラ
	vector<int> mainCharaX;			//メインキャラの座標
	vector<int> mainCharaCursor;			//メインキャラの選択キャラカーソル
	vector<int> defaultCharaCursor;			//決定前キャラの選択キャラカーソル
	vector<int> mainTakeWeaponType;			//メインキャラの所持武器
	vector<int> mainSelectWeapon;			//メインキャラの選択武器
	int playerNumTemp;			//仮のプレイヤーの数
	int COMNumTemp;			//仮の引き連れるＣＰＵキャラの数
	bool partyHitTemp;			//仮の味方同士の当たり判定決定
	vector<int> chaNumTemp;		//仮の表示キャラ
	vector<int> chaSelectTemp;		//仮の選択キャラ
	short saveCursor;			//セーブカーソル位置
	vector<bool> SaveDataOn;		//セーブデータの有無
	vector<vector<string> > nameSaveData;	//名前のセーブデータ
	vector<vector<int> > totalSaveData;			//総合力のセーブデータ
	vector<vector<int> > useSaveData;			//表示に使用するセーブデータ
	bool areachangeInitOn;			//エリアチェンジ時の初期化
	bool equipmentOn;			//装備判定

	vector<vector<int> > CharaSaveData;	//キャラセーブデータ格納
	vector<string> CharaSaveDataName;		//キャラの名前セーブデータ
	vector<string> SpecialSaveDataSet;		//使用中必殺技一覧の名前セーブデータ
	vector<vector<byte> > SpecialSaveData;	//使用中必殺技セーブデータ格納
	vector<string> UnuseSaveDataSet;		//非使用必殺技一覧の名前セーブデータ
	vector<vector<byte> > UnuseSaveData;	//非使用必殺技セーブデータ格納
	vector<vector<int> > OutCharaSaveData;	//離脱キャラセーブデータ格納
	vector<string> OutCharaSaveDataName;		//離脱キャラの名前セーブデータ
	vector<string> OutSpecialSaveDataSet;		//離脱使用中必殺技一覧の名前セーブデータ
	vector<vector<byte> > OutSpecialSaveData;	//離脱使用中必殺技セーブデータ格納
	vector<string> OutUnuseSaveDataSet;		//離脱非使用必殺技一覧の名前セーブデータ
	vector<vector<byte> > OutUnuseSaveData;	//離脱非使用必殺技セーブデータ格納
	vector<vector<int> > PlayerSaveData;	//プレイヤーセーブデータ格納
	vector<string> PlayerItemSaveDataSet;		//プレイヤーアイテムセーブデータ一覧
	vector<vector<int> > PlayerItemSaveData;	//プレイヤーアイテムセーブデータ格納
	vector<string> PlayerEquipmentSaveDataSet;		//プレイヤー装備セーブデータ一覧
	vector<vector<int> > PlayerEquipmentSaveData;	//プレイヤー装備セーブデータ格納
	vector<string> PlayerPutItemSaveDataSet;		//プレイヤー預けアイテムセーブデータ一覧
	vector<vector<int> > PlayerPutItemSaveData;	//プレイヤー預けアイテムセーブデータ格納
	string EfficacySaveDataSet;			//特殊効果セーブデータ一覧
	vector<int> EfficacySaveData;		//特殊効果セーブデータ格納
	string UnuseEfficacySaveDataSet;			//特殊効果セーブデータ一覧
	vector<int> UnuseEfficacySaveData;		//特殊効果セーブデータ格納
	vector<int> EstablishSaveData;		//設定セーブデータ格納
	vector<int> AreaSaveData;		//エリアセーブデータ格納
	vector<string> EventSaveDataSet;			//イベントセーブデータ一覧
	vector<int> EventSwitchSaveData;		//イベントスイッチセーブデータ格納
	vector<int> EventOnSaveData;		//発動済みイベントセーブデータ格納
	vector<int> FamilyNumSaveData;		//出現済み一家セーブデータ格納
	vector<int> TimeEventSaveData;		//一定時間後発生イベントセーブデータ格納
	vector<int> EventSaveData;		//イベントセーブデータ格納
	vector<int> ChangeCountrySaveData;		//特殊変化国番号セーブデータ格納
	vector<int> ChangeAreaSaveData;		//特殊変化エリア番号セーブデータ格納
	vector<int> MapPropertySaveData;		//特殊変化マップ特性セーブデータ格納
	vector<int> CharaChangeSaveData;		//キャラ変更セーブデータ格納
	vector<short> ExpandEventSaveData;		//拡張イベントセーブデータ格納
	bool saveOn;							//セーブデータ使用
	string thisstr;			//セーブ照合
	string passstr;			//セーブパスワード
	
	vector<int> MapX, MapCursorX, MapY;	//マップ位置
	//マップキャラ位置
	double playerMapX, playerMapY;
	double movePlayerMapX, movePlayerMapY;
	//敵位置
	vector<double> enemyMapX, enemyMapY;
	vector<double> moveEnemyMapX, moveEnemyMapY;
	vector<double> enemyGapMapX;
	int countryNumTemp;		//仮の移動先

	int namePoint;		//名前入力位置
	int nowCharaNum;		//現在の選択中のキャラ
	int nextChara;		//次のキャラ
	int nowCharaX;		//現在の選択中のキャラの位置
	byte nowCharaState;		//現在の選択中のキャラの状態
	int nowCharaCount;		//現在の選択中のキャラのカウント

	vector<bool> eventSwitch;		//イベントスイッチ
	vector<bool> eventOn;			//発生済みイベント
	vector<bool> bossAlive;			//ボスの生存
	bool eventEscape;			//イベント逃亡発生
	vector<int> totalSwitch;		//通算スイッチ
	int girlChaNum;		//女の子番号
	vector<byte> ShopClothesColor;			//店イベントでの服の色格納
	vector<byte> ShopSkinColor;				//店イベントでの肌の色格納
	vector<byte> ShopLineColor;				//店イベントでの輪郭の色格納
	vector<byte> ShopEyeColor;			//店イベントでの歯の色格納

	bool gambleOn;			//賭場の許可
	vector<byte> inputTipNum;		//入力札枚数
	byte inputTipFigure;		//入力札桁数
	int waitCount;		//待ち状態
	byte dice1;			//サイコロ１
	byte dice2;			//サイコロ２
	vector<bool> joinGamble;			//勝負参加有無
	vector<bool> betOn;			//賭け有無
	vector<int> betNum;			//賭け枚数
	vector<bool> oddeven;			//丁半
	vector<int> defaultDeck;		//おいちょかぶ標準山札
	vector<byte> deck;		//おいちょかぶ山札
	vector<byte> dealerCard;			//親の札
	vector<vector<byte> > playerCard;		//子の札
	byte betOrder;			//賭け順
	vector<byte> selectCard;		//選択札
	vector<int> specialCountry;		//特殊変化国番号
	vector<int> specialArea;		//特殊変化エリア番号
	vector<byte> mapProperty;		//特殊変化マップ特性
	byte mapRndd;	//マップ乱数
	bool sankichileaveOn;			//さんきち離脱
	bool endingOn;			//エンディング許可
	byte endingCount;	//エンディングカウント
	int telopCount;		//テロップのカウント
	bool trueEndingOn;			//真のエンディング許可
	byte tempDifEndMax;		//クリアした最高難易度仮
	byte tempSolEndMax;		//独りプレイクリア最高難易度仮
	vector<vector<int> > statusDown;		//ステータスダウン
	int xPushCount;
	int yPushCount;
	vector<int> pastFamily;		//過去に倒した敵一家
	byte mesNum;	//エンディングメッセージ番号
	
	vector<int> duelMainChaNum;		//果し合いメインキャラ番号
	vector<bool> duelMainChaOn;		//果し合いメインキャラ参加有無
	vector<int> duelFamilyNum;		//果し合い手下一家番号
	vector<bool> duelFamilyOn;		//果し合い手下一家参加有無
	vector<vector<bool> > duelImportChaOn;		//果し合いインポートキャラ参加有無
	vector<vector<vector<int> > > duelCharaImportData;	//果し合いインポートキャラデータ格納
	vector<vector<string> > duelCharaImportDataName;		//果し合いインポートキャラの名前データ
	vector<vector<vector<byte> > > duelSpecialImportData;	//果し合いインポート使用中必殺技データ格納
	vector<vector<vector<int> > > duelPlayerImportData;	//果し合いインポートプレイヤーデータ格納
	vector<vector<vector<int> > > duelPlayerItemImportData;	//果し合いインポートプレイヤーアイテムデータ格納
	vector<vector<vector<int> > > duelPlayerEquipmentImportData;	//果し合いインポートプレイヤー装備データ格納
	int duelNum;		//果し合い人数
	vector<int> duelTeam;		//果し合いチーム割り振り
	//果し合い台詞表示速度
	int duelSpeakSpeed;
	//果し合い水流の加速
	int duelAccelType;
	//果し合い水流の影響
	int duelInfluence;
	//果し合い同キャラ対戦
	bool duelSameChara;
	//果し合いランダム選択
	bool duelRndOn;
	//果し合い第二雑魚の出現
	bool duelSecondFollower;
	vector<int> duelSelectChaNum;		//果し合い選択キャラ番号
	Status *tempEquipStatus;		//装備用一時ステータス
	int duelStageNum;		//果し合い専用ステージ数
	int duelStage;		//果し合いステージ
	vector<string> duelStageName;		//果し合いステージ名
	vector<string> duelStageIntroduce;		//果し合いステージ紹介
	byte rank;	//果し合い順位
	vector<int> duelBringWeapon;		//果し合い持ち込み武器
	int duelWait;	//果し合いウェイト
	bool duelStageOn;		//果し合い専用ステージ使用有無
	vector<bool> duelHandicap;		//果し合いハンデ
	short duelFrequency;				//果し合い回数
	short duelFamily;				//果し合い出現一家
	vector<short> duelPoint;		//果し合い獲得点数
	short duelNowFrequency;				//果し合い現在回数
	byte duelFrame;				//果し合い経過フレーム
	byte duelSecond;				//果し合い経過秒
	short duelMinute;				//果し合い経過分
	byte duelTotalFrame;				//果し合い総経過フレーム
	byte duelTotalSecond;				//果し合い総経過秒
	short duelTotalMinute;				//果し合い総経過分
	vector<short> duelPlayer;		//果し合いプレイヤー割り振り
	
	vector<int> weapon;
	vector<byte> specialEfficacyEmpty;		//特殊効果一覧
	vector<int> ItemNum;
	vector<int> hold;
	vector<int> alreadyPoint;	//既定位置
	vector<int> MapNumX;
	vector<int> MapNumY;
	vector<int> MapNumXY;
	vector<byte> SpecialDataEmpty;
	vector<int> FollowerPointX;
	vector<int> SpeechNum;
	vector<int> TalkSpeechNum;
	vector<int> aliveNum;
	set<short> NowPoint;

	vector<byte> targetOperations, styleOperations, speedOperations, weaponOperations;		//仮の作戦項目

	double defaultbackX, defaultscreenX;
	double defaultbackgap;
	int defaultbackgapint;

	bool testt;
	int sphchanum;


	CScreenStage();
	~CScreenStage();
	void InitRender(void);
	void Release(void);
	void Main(void);
	void Testmode(void);
	void TitleMenu(void);
	void Opening(void);
	void Ending(void);
	void Continue(void);
	void CharaSelect(void);
	void Edit(void);
	void DuelMode(void);
	void DuelReselect(void);
	void KeyConfig(void);
	void AreaChange(int next);
	void latterAreaChange();
	void TechteiGuide();
	void StartMenu(void);
	void ItemShow(void);
	void StatusShow(void);
	void DivideShow(void);
	void SpecialShow(void);
	void EfficacyShow(void);
	void SaveShow(void);
	void OperationsShow(void);
	void EstablishShow(void);
	void GamemodeShow(void);
	void NamingShow(void);
	void EnemyRevivalShow(void);
	void MapShow(void);
	void TotalSave(void);
	void BossSpeech(void);
	void QuestionSpeech(void);
	void EventSpeech(void);
	void Shop(void);
	void BattleGamble(void);
	void CharaChange(void);
	void WeaponTake(void);
	void PaletteFile(void);
	void Temple(void);
	void SpeechMake(string &str, string &strr, string &partyCharaName, string &leadingCharaName);
	void Move(void);
	void MainDraw(void);
	void NoDraw();
	void Draw();
	int KeyboardButton(int Num, byte state);
	int JoystickButton(int Num, byte state, int JoystickNum);
	int int_cmp(const int *a, const int *b);
	void Exit(void);
};
//====================================================================
//			実体なし(外部で宣言されている)
//====================================================================
extern CScreen				*g_pScreen;
extern Keyinput				*keyinp;
extern EffectSound				*sound[255];
extern vector<EffectSound*>		speechSound;
extern vector<EffectSound*>		eventSound;
extern vector<EffectSound*>		techteiSound;
extern Chara *chara;						//発生させたキャラのクラス
extern Sound				*sounds[255];
extern LPDIRECTSOUNDBUFFER8	pDSDatas;
extern int JoystickCount;
extern int WAIT_V_SYNC;		// 1:V-Syncを待つ, 0;待たない
extern HDC hdc;
extern byte DRAW_MODE;
extern int WINDOWED;
extern byte BackBuffer;
extern bool BUFFERMEMORY;
extern int loopNum;
extern int SENum;
extern bool nowwallsearch;
extern int totalSENum;
extern bool essential;
extern BITMAPINFO bmpInfo;
extern BITMAPINFO *bmpInfo2;
extern BITMAPINFO *bmpInfo3;
extern int WIDTH;
extern int HEIGHT;


#endif


//====================================================================
