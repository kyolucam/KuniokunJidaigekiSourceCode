#include	"..\Header\Charactor.h"
#ifndef	__COMACTION_H__
#define	__COMACTION_H__
const byte ANGRY = 0;
const byte DEPRESSIVE = 1;
const byte PERSONALITY = 2;
const byte RELATIONSHIP = 3;
const byte TARGET = 4;
const byte CHANGE = 5;
const byte APPROACH = 6;
const byte UNARMED = 7;
const byte ARMED = 8;
const byte SPEED = 9;
const byte USE = 10;
const byte TAKE = 11;
const byte BRING = 12;
const byte WEAPON = 13;
const byte ATTACK = 14;
const byte JUMP = 15;
const byte DASH = 16;
const byte SPECIAL = 17;
const byte THROW = 18;
const byte DODGE = 19;
const byte DOWN = 20;
const byte ESCAPE = 21;
//最大武器数
extern int weaponMaxNum;
//味方同士の当たり判定
extern bool partyHit;
//敵同士の当たり判定
extern bool enemyHit;
//果し合い最大武器数
extern int duelWeaponMaxNum;
//果し合い味方同士の当たり判定
extern bool duelPartyHit;
//転落敗北判定
extern bool fallLose;
//果し合い状態
extern bool duelOn;
//果し合いタイプ
extern byte duelType;

//====================================================================
//			COMAction クラス
//--------------------------------------------------------------------
//	処理内容 : ＣＰＵの動作処理クラス
//	ﾌｧｲﾙ名	 : COMAction.h
//	作成者	 : Copyright(C) 2006 05 05
//====================================================================
class COMAction{
public:
	Chara *chara;						//自身のキャラ
	vector<Chara*> otherChara;			//他のキャラ
	Chara *targetChara;					//ターゲットのキャラ
	Chara *weaponChara;					//ターゲットの武器キャラ
	string COMDataName;		//ＣＰＵの名前データ
	vector<short> COMData;	//ＣＰＵデータ格納
	Stage *stg;
	double mostJumpHeight;				//ジャンプ最高点
	double mostDushJumpHeight; 			//ダッシュジャンプ最高点
	double mostDushHeighJumpHeight; 	//ダッシュハイジャンプ最高点
	double mostJumpLength;				//ジャンプ最高点までの跳躍距離
	double mostDushJumpLength;			//ダッシュジャンプ最高点までの跳躍距離
	double mostDushHeighJumpLength;		//ダッシュハイジャンプ最高点までの跳躍距離
	int rnd, rnd2;							//乱数
	bool closeRangeOn;						//接近範囲判定
	bool nearRangeOn;						//近距離射程範囲判定
	bool middleRangeOn;						//中距離射程範囲判定
	bool farRangeOn;						//遠距離射程範囲判定
	bool enemyRangeOn;						//全敵射程範囲判定
	byte nearEnemyX;						//ｘ方向敵方位、1:左、2:中、3:右
	byte nearEnemyY;						//ｙ方向敵方位、1:奥、2:中、3:手前
	bool jumpRangeOn;						//ジャンプ射程範囲判定
	bool JustjumpRangeOn;						//ジャンプ射程範囲判定
	short activeTime;						//次の思考に移るまでの行動時間
	short attackTime;						//次の攻撃に移るまでの行動時間
	int movePattern;		//移動方法、0:歩く、1:走る
	int actionPattern;		//行動、0:静観、1:接近、2:後退、3:通常攻撃、4:武器入手、5:逃亡、6:武器持ち込み
	int attackPattern;		//攻撃方法、1:パンチ、2:キック、3:武器叩き、4:武器投げ、5:馬乗り
	bool attackSucceed;			//攻撃状態成功判定
	int subPattern;					//その他のパターン
	bool jumpStart;						//ジャンプ開始
	bool wallXOn;						//壁あり
	bool wallYOn;						//壁あり
	short wallXTime;						//壁の前でのｘ方向行動時間
	short wallTime;						//壁の前での行動時間
	short backTime;						//壁の前での後ずさり行動時間
	double topographyZEL, topographyZER;	//左右の地形の高さ
	double topographyZEF, topographyZEB;	//前後の地形の高さ
	double ceiling;			//天井の高さ
	double topographyZELW, topographyZERW;	//前後の水面の高さ
	int weaponNum;							//武器数
	int takeCount;							//拾いカウント
	bool comOn;							//開始時、キャラが現在地情報取得までワンテンポ遅らせる
	StringChara *stcha;		//文字
	vector<SpeakChara*> spcha;	//台詞
	SpeakChara *spchas;			//短台詞
	Speech *spc;			//台詞データ
	string str;				//台詞編集
	int speakCount;					//セリフ表示時間
//	byte weaponRange;		//武器範囲
	int tactics;			//戦術
	int tacticsTime;		//戦術時間
	bool tacticsEndCall;			//戦術終了コール
	int jumpMode;		//ジャンプ状態移行、1:小ジャンプ、2:中ジャンプ、3:大ジャンプ
	bool jumpModeOn;		//ジャンプ状態判定
	int jumpTime;			//ジャンプ時間
	int moveMode;		//移動状態移行、1:右、2:右下、3:下、4:左下、5:左、6:左上、7:上、8:右上
	bool moveModeOn;		//移動状態判定
	int moveTime;		//移動時間
	int GuardType;			//防御動作、1:パンチ・武器叩き、2:キック・武器投げ、3:ジャンプ回避、4:移動回避、5:ジャンプ移動回避
	byte backY;			//後退時の奥行き方向、1:下、-1:上
	byte emotion;		//感情
	int emotionTime;		//感情変化時間
	byte bringWeapon;		//持ち込む武器
	byte favoriteWeapon;		//好きな武器
	int thisRnd;
	int targetTime;			//ターゲット時間
	int closeTime;			//接近時間
	bool speechOff;		//セリフ一時中止
	bool dangerousAreaOn;		//危険エリア判定
	bool cliffJumpOn;		//崖越え判定
	byte targetOperations;		//作戦標的
	byte styleOperations;		//作戦攻撃
	byte speedOperations;		//作戦速さ
	byte weaponOperations;		//作戦武器
	bool obedienceOn;		//作戦追従
	byte rndRange;		//ランダム距離
	int deleteCount;		//削除カウント
	int specialTime;			//必殺技使用中時間
	double backX;				//背景のx座標
	bool walloutOn;			//壁からの脱出判定
	bool anotherwalloutOn;		//もう片方の壁
	bool secondTargetOn;	//第二目標の判定
	int secondTargetAreaX;	//第二目標のｘエリア
	int secondTargetAreaY;	//第二目標のｙエリア
	double secondTargetZ;		//第二目標のｚ座標
	bool secondTargetXdirec;	//第二目標のｘ方向
	bool secondTargetYdirec;	//第二目標のｙ方向
	short searchTime;		//捜査時間
	bool recklesschange;		//暴走方向変更
//	int ttt;
	ifstream fi;
	ofstream fo;
	string strs;
//	CText2D m_Text;			//テキスト
	vector<short> courseX;				//ｘ方向コース
	vector<short> courseY;				//ｙ方向コース
	short ceilingTimeGetTime;
	short wallTimeGetTime;
	bool mostshortCall;		//最短経路再試行呼び出し
	int startExitX;		//天井からの最初の出口ｘ
	int startExitY;		//天井からの最初の出口ｙ
	int endExitX;		//天井からの最後の出口ｘ
	int endExitY;		//天井からの最後の出口ｙ
	bool forbidJump;	//ジャンプ禁止
	vector<int> enemyNum;
	vector<int> partyNum;
	vector<int> charaNum;
	vector<int> weapon;
	vector<int> down;
	vector<int> special;
	vector<int> dodge;
	vector<int> XdirecAreaX;	//ｘ方向ｘエリア
	vector<int> XdirecAreaY;	//ｘ方向ｙエリア
	vector<int> YdirecAreaX;	//ｙ方向ｘエリア
	vector<int> YdirecAreaY;	//ｙ方向ｙエリア
	vector<bool> connect;			//空中地形の接続
	vector<short> searchAirObject;
	vector<bool> searchconnect;			//空中地形の接続
	COMAction(
		Chara *chara,
		Stage *stg,
		StringChara *stcha,		//文字
		Speech *spc,			//台詞データ
		string &COMDataName,		//ＣＰＵの名前データ
		vector<short> &COMData
	);
	TargetGet(
		Chara *targetChara
	);
	OtherCharaGet(
		Chara *otherChara
	);
	BackXGet(
		double backX
	);
	Move(
	);
	WeaponBring(
	);
	ObstacleMoveX(
		Chara *nowTargetChara,
		byte direc,				//向き、0:左、1:右
		double mostHeight,
		double mostLength
	);
	ObstacleMoveY(
		Chara *nowTargetChara,
		byte direc,				//向き、0:上、1:下
		double mostHeight,
		double mostLength
	);
	ObstacleMoveX(
		int targetAreaX,	//第二目標のｘエリア
		int targetAreaY,	//第二目標のｙエリア
		double targetZ,		//第二目標のｚ座標
		byte direc,				//向き、0:左、1:右
		double mostHeight,
		double mostLength
	);
	ObstacleMoveY(
		int targetAreaX,	//第二目標のｘエリア
		int targetAreaY,	//第二目標のｙエリア
		double targetZ,		//第二目標のｚ座標
		byte direc,				//向き、0:上、1:下
		double mostHeight,
		double mostLength
	);
	void AreachangeReset(		//エリアチェンジの再配置時等に状態をリセットする
		Stage *stg
	);
	void MoveStop(		//危険エリアへの進入を阻止する
	);
	void LandingFloat(		//着地点床情報
		byte direc,				//向き、0:左、1:右
		double mostHeight,
		double mostLength
	);
	bool MostShort(		//最短距離進行可能か
		double targetX,
		double targetY,
		double targetZ,
		double targetWidth,
		double targetHeight,
		double mostHeight,
		double mostLength
	);
	bool MostShort(		//最短距離進行可能か
		int targetAreaX,
		int targetAreaY,
		double targetZ,
		double mostHeight,
		double mostLength
	);
	bool CeilingSearch(		//天井捜査
		double targetX,
		double targetY,
		double targetZ,
		double targetWidth,
		double targetHeight,
		double mostHeight,
		double mostLength
	);
	void WallSearch(		//壁捜査
		byte walldirec,		//0:右、1:左、2:手前、3:奥
		int startAreaX,
		int startAreaY,
		double startX,
		double startY,
		double startZ,
		double targetX,
		double targetY,
		double targetZ,
		double targetWidth,
		double targetHeight,
		double mostHeight,
		double mostLength
	);
	void CourseGet(		//ターゲットへのコース取得
		int areaX,
		int areaY,
		double topographyZ,
		int areaXT,
		int areaYT,
		double topographyZT
	);
	void Text(
		CText2D &m_Text			//テキスト
	);
/*	void SpeakDraw(
		HDC hdcSurface,
		int speakSpeed
	);
*/	~COMAction();
};

//====================================================================
//			Family クラス
//--------------------------------------------------------------------
//	処理内容 : 一家クラス
//	ﾌｧｲﾙ名	 : COMAction.h
//	作成者	 : Copyright(C) 2006 05 05
//====================================================================
class Family{
public:
	vector<short> BossNum;	//ボス番号格納
	vector<byte> BattleNum;	//戦闘有無番号格納
	vector<byte> FamilyData;	//一家データ格納
	string FamilyDataName;		//一家の名前データ
	int MovePattern;	//移動タイプ、0:追撃、1:逃走、2:ランダム
	vector<string> FollowerDataName;	//雑魚の名前データ格納
	vector<int> FirstMeetSpeech;	//初対面セリフ格納
	vector<int> AfterMeetSpeech;	//２回目以降セリフ格納
	vector<int> WinSpeech;			//勝利時セリフ格納
	vector<int> LoseSpeech;		//敗北時セリフ格納
	vector<int> SelectSpeech;		//選択セリフ格納
	vector<int> ConfirmSpeech;		//選択確認セリフ格納
	int ConfirmOnSpeech;	//選択確認セリフ条件格納
	vector<int> SelectOnceSpeech;		//再選択セリフ格納
	vector<int> YesSpeech;			//承諾セリフ格納
	vector<int> NoSpeech;			//拒否セリフ格納
	int EventNum;	//イベント番号
	int countryNum;	//国番号
	int areaNum;	//エリア番号
	int speechNum;	//セリフ番号、1:初対面、2:２回目以降、
	bool meetOn;		//初対面判定
	int moveCount;	//移動カウント
	int moveOn;		//移動発生
	int familyNum;	//一家番号格納
	int moveSpeed;		//移動速さ
	int processNum;		//ストーリープロセス番号
	bool deleteCall;		//削除呼び出し

	StringChara *stcha;		//文字
	Speech *spc;			//台詞データ
	int BGMNum;	//ＢＧＭ番号
	Family(
		int EventNum,	//イベント番号
		vector<short> BossNum,	//ボスデータ格納
		vector<byte> BattleNum,	//戦闘有無データ格納
		int moveSpeed,		//移動速さ
		int familyNum,	//一家番号格納
		vector<byte> FamilyData,	//一家データ格納
		string FamilyDataName,		//一家の名前データ
		vector<string> FollowerDataName,	//雑魚の名前データ格納
		int MovePattern,	//移動タイプ、0:追撃、1:逃走、2:ランダム
		vector<int> FirstMeetSpeech,	//初対面セリフ格納
		vector<int> AfterMeetSpeech,	//２回目以降セリフ格納
		vector<int> WinSpeech,			//勝利時セリフ格納
		vector<int> LoseSpeech,		//敗北時セリフ格納
		vector<int> SelectSpeech,		//選択セリフ格納
		vector<int> ConfirmSpeech,		//選択確認セリフ格納
		int ConfirmOnSpeech,	//選択確認セリフ条件格納
		vector<int> SelectOnceSpeech,		//再選択セリフ格納
		vector<int> YesSpeech,			//承諾セリフ格納
		vector<int> NoSpeech,			//拒否セリフ格納
		StringChara *stcha,		//文字
		Speech *spc,			//台詞データ
		int BGMNum,			//ＢＧＭ番号
		int processNum		//ストーリープロセス番号
	);
	void Count( 	//カウント進める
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
extern bool duelloseon;
extern int loopNum;
extern bool nowwallsearch;

#endif
