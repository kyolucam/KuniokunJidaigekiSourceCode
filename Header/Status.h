#include	<dmusici.h>
#include	<fstream.h>
#include	<stdlib.h>
#include	<math.h>

#ifndef	__STATUS_H__
#define	__STATUS_H__
//素敵な一時カウント
extern int wonderfulCount;
//====================================================================
//			Party クラスの定義
//====================================================================
class Party{
public:
//	byte partyNum;				//プレイヤー番号
//	Status *status;			//操作している相手
	int money;				//所持金
	int outMoney;				//所持金退避
	int tip;				//所持札
	vector<short> item;			//所持アイテム
	vector<bool> equipment;		//装備アイテム
	int putMoney;				//預金
	vector<short> putItem;			//預けたアイテム
};

//====================================================================
//			Status クラスの定義
//====================================================================
class Status{
public:
	HDC hdcSurface;
	short player;  			//プレイヤーの識別、1～4:プレイヤー、0:その他
	short party;				//ＮＰＣ含めた敵味方全員、正:味方、負:敵、0:バトルロイヤル
	short COMdata;  			//ＣＰＵの思考の識別
	int chara;  			//キャラの識別
	int face;	 			//顔の識別
	int facedefault;	 	//顔の識別標準値
	bool facetype;			//顔タイプ判定
	bool facetypedefault;	//顔タイプ判定標準値
	int chaNum;	 			//キャラ番号
	bool boss;			//ボスキャラ判定
	double x;				//キャラのx座標
	double y;				//キャラのy座標
	double z;				//キャラのz座標
	short gapX;				//キャラのx座標からのズレ
	short width;				//キャラの幅
	short widthdefault;		//キャラのオリジナルの幅
	short depth;				//キャラの奥行き
	short height;				//キャラの高さ
	double moveX, moveY, moveZ;			//キャラの移動距離
	double moveReflecX, moveReflecY, moveReflecZ;			//キャラの反射移動距離
	double zBefore;			//過去のキャラの座標
	double moveZMax;			//キャラの最大速度
//	double moveX2, moveY2, moveZ2;			//キャラの移動距離２
	short direc;				//キャラの向き 0:左、1:右
	double gravAcc;		//重力加速度
	short state;					//キャラの状態
	int count;					//カウント
	short movestate;	//移動状態、0:静止、1:歩行、2:ダッシュ、3:ジャンプ、4:ダッシュジャンプ、5:ジャンプ着地、6:ダッシュジャンプ着地、7:後ずさり、8:足踏み、9:会話、10:会話無言
	int dashCount;				//ダッシュカウント
	int dashStopCount;			//ダッシュ停止カウント
	int dashjumpCount;			//ダッシュジャンプカウント
	bool jumpStart;				//ジャンプした瞬間
	short jumpDirec;				//ジャンプした向き
//	int jumpCount;				//ジャンプカウント
	short attackType;				//攻撃状態と攻撃の種類、1:パンチ2:キック
	short hitType;				//当たり種類
	short hitDirec;				//当たった方向き 0:左、1:右
	double topographyZ;		//地形情報
	short barPos;				//体力気力バーの位置
	short downCount;				//ダウンカウント
	short pStatus;			//キャラのパンチ力
	short kStatus;			//キャラのキック力
	short wStatus;			//キャラの武器力
	short tStatus;			//キャラの投げ
	short aStatus;			//キャラの素早さ
	short jStatus;			//キャラのばね
	short gStatus;			//キャラの防御力
	short hStatus;			//キャラの打たれ強さ
	short eStatus;			//キャラの気力
	short eMStatus;			//キャラの気力上限
	short sStatus;			//キャラの体力
	short sMStatus;			//キャラの体力上限
	short pBaseStatus;			//キャラのパンチ力基準値
	short kBaseStatus;			//キャラのキック力基準値
	short wBaseStatus;			//キャラの武器力基準値
	short tBaseStatus;			//キャラの投げ基準値
	short aBaseStatus;			//キャラの素早さ基準値
	short jBaseStatus;			//キャラのばね基準値
	short gBaseStatus;			//キャラの防御力基準値
	short hBaseStatus;			//キャラの打たれ強さ基準値
	short eBaseStatus;			//キャラの気力上限基準値
	short sBaseStatus;			//キャラの体力上限基準値
	byte pDivide;			//キャラのパンチ力割り振り
	byte kDivide;			//キャラのキック力割り振り
	byte wDivide;			//キャラの武器力割り振り
	byte tDivide;			//キャラの投げ割り振り
	byte aDivide;			//キャラの素早さ割り振り
	byte jDivide;			//キャラのばね割り振り
	byte gDivide;			//キャラの防御力割り振り
	byte hDivide;			//キャラの打たれ強さ割り振り
	byte eDivide;			//キャラの気力割り振り
	byte sDivide;			//キャラの体力割り振り
	int experience;			//経験値
	double damagePoint;		//受けたダメージ
	int stoopPoint;			//かがみポイント
	int stoop;			//かがみポイント
	int stoopCount;			//かがみカウント
	bool deleteCall;		//削除コール
	short weaponCall;		//武器発生コール
	bool finishOn;			//フィニッシュ攻撃オン
	bool guardOn;			//防御可能状態オン
	byte guardRangeOn;		//防御領域状態オン
	byte takeTopType;		//上段持ち可能状態、1:持ち上げ、2:足つかみ、3:馬乗り、4:武器持ち上げ
	byte takeMiddleType;		//中断持ち可能状態
	byte takeBottomType;		//下段持ち可能状態
	short holdType;			//持ち上げられ状態
	short takeType;			//持ち上げ状態
	int takeWait;			//持ち上げ状態までの一時待ち、途中キャンセルのため
	short fgapY;			//使用する体画像のずれ
	short bgapY;			//使用する体画像のずれ
	short weaponType;		//武器としての性能タイプ、2以上は武器
	short takeWeaponType;		//所持している武器のタイプ
	short takeChara;			//自分を所持している相手のキャラ
	short holdChara;			//自分が所持している相手のキャラ
	short movestateGet;		//投げられ時の投げ相手の移動状態
	int pStatusGet;			//投げられ時の投げ相手のパンチ力
	int kStatusGet;			//投げられ時の投げ相手のキック力
	int wStatusGet;			//投げられ時の投げ相手の武器力
	int tStatusGet;			//投げられ時の投げ相手の武器投げ力
	int aStatusGet;			//投げられ時の投げ相手の素早さ
	int jStatusGet;			//投げられ時の投げ相手のばね
	int gStatusGet;			//投げられ時の投げ相手の防御
	int hStatusGet;			//投げられ時の投げ相手の防御
	int eMStatusGet;		//投げられ時の投げ相手の気力
	int sMStatusGet;		//投げられ時の投げ相手の体力
	bool downfreezeOn;		//持ち上げられ状態時のリバース禁止状態オン
	int finishDownCount;	//馬乗り攻撃時のフィニッシュ攻撃までのカウント
	int rnd;	//乱数
	bool rollOn;	//切り株の転がり
	bool boundOn;	//バウンドの発生
	byte turn;				//キャラの回転
	int areaXLB, areaXCB, areaXRB, areaYB, areaXOB, areaXLA, areaXCA, areaXRA, areaYA, areaXOA, areaA;		//座標を配列の添え字に変換
	short wall;
	bool smoothOn;		//平面上判定
//	byte standSmooth;		//立ち位置の平面判定、0:平面、1:左落差、2:右落差
	bool landOn;		//着地判定
	double topographyZB, topographyZAX, topographyZAY, topographyZAXY;
	double zzz;
	short topographySlope;		//地形の傾斜
	short topographyFloor;		//地形の床
	double topographyZW;		//水面の高さ
	bool watershadowOn;			//水面の影
	int splashCount;			//水しぶき
	int waveCount;				//移動時の波
	double floatZ;				//水面に浮く際の高さ
	int floatCount;				//浮かんでいる時の漂い
	bool slideStart;			//床滑り開始
	double topographyResist;	//地面の抵抗値
	double topographySlipX;		//地面の滑り
	double topographySlipY;		//地面の滑り
	bool baseOn;				//土台乗り状態
	int resistCount;			//抵抗カウント
	int resistCountY;			//抵抗カウント
	short resistType;				//抵抗の種類（1～4:水流れ無し、5～8:水右方向、9～12:水左方向、13～16:水下方向、17～20水上方向、21:泥、22:溶岩、23:氷）
	short accelType;				//水流の加速タイプ
	short influence;				//水流の影響
	double accelX;				//水流の加速
	double accelY;				//水流の加速
	Status *takeStatus;			//自身が所持している相手
	Status *holdStatus;			//自身を所持している相手
	short objectType;				//オブジェクトのタイプ
	short objectOn;				//オブジェクトかどうか
	short solidType;				//立体性（0:側面表示型、1:上面表示型）
	bool areachangeOn;			//エリアチェンジ発生
	int areachangeCountry;		//エリアチェンジ先の国番号
	int areachangeArea;			//エリアチェンジ先のエリア番号
	int areachangePoint;		//エリアチェンジ先の立ち位置番号
	double screenX;				//画面上の位置
	string charaName;		//キャラの名前
	int angryCount;			//怒り状態カウント
	int depressiveCount;		//落ち込み状態カウント
	Status *sufferStatus;			//自分を攻撃した相手
	vector<byte> special;	//必殺技
	vector<byte> specialdefault;	//必殺技標準
	bool attackSucceed;			//攻撃成功
	bool attackHit;		//攻撃ヒット
	bool wallXOn;		//壁判定
	bool wallYOn;		//壁判定
	int xPushCount;		//左右入力カウント
	int yPushCount;		//上下入力カウント
	int attackCount;		//攻撃カウント
	bool emancipateOn;		//必殺技解放
	double specialPower;		//必殺技威力
	bool preserveOn;		//必殺技保持
	int preserveCount;		//必殺技保持カウント
	bool punchEndOn;		//パンチ打ち終わり
	int topographyWidth;	//ステージの幅
	int topographyDepth;	//ステージの奥行き
	bool flashOn;		//閃光発生
	bool targetCall;		//対象相手情報取得コール
	double targetX;				//標的キャラのx座標
	double targetY;				//標的キャラのy座標
	double targetZ;				//標的キャラのz座標
	double targetTopographyZ;		//標的キャラの地形情報
	bool battleOff;		//非戦闘状態
	bool freezeOn;		//仮消滅
	bool loseOn;		//やられ判定
	bool loseMessageOn;		//やられメッセージ判定
	int boomerangCount;				//ブーメランカウント
	int money;				//所持金
	bool coinOn;		//コイン発生
	short shopType;		//ショップタイプ
	short shopList;		//エリアチェンジ先のエリア番号
//	vector<short> item;			//所持アイテム
	Party *partyStatus;			//操作しているプレイヤー
	bool areachangeHide;			//エリアチェンジ地点で隠れる
	bool bringResetOn;		//持ち込み再配置
	short carryWeight;		//乗せている重量
	short carryWeightGet;		//持っているアイテムの乗せている重量
	vector<bool> mysteriousOn;			//不思議な薬
	int mysteriousCount;				//不思議な薬カウント
	bool snowCleatOn;		//雪滑り止め
	bool spikeCleatOn;		//泥滑り止め
	bool camelCleatOn;		//砂滑り止め
	bool kappaCleatOn;		//水滑り止め
	bool airFreeOn;			//ジャンプフリー
	bool magicRecoverOn;	//オート回復
	int magicCount;		//マジックカウント、爆発カウント
	bool merikenOn;			//メリケン効果、爆発発生
	bool coolerOn;			//クーラー効果
	bool drainOn;		//気力漏出
	bool upDoubleOn;		//ＵＰが２倍
	bool efficacyDoubleOn;	//効果が２倍
	bool specialMasterOn;	//必殺自動習得
	bool yamadaScrollOn;	//山田の巻物
	bool moneyDoubleOn;	//お金が２倍
	bool criticalOn;		//会心効果
	bool kungfuOn;		//カンフー効果
	bool yawaraOn;		//柔効果
	bool thornOn;		//棘棘効果
	bool stickOn;		//くっつき効果
	bool paralyzeOn;		//しびれ効果
	bool paralyzeOnGet;		//しびれ効果取得
	bool paralyzed;		//しびれ状態
	bool tumbleOn;		//転び効果
	bool goddessOn;		//女神効果
	bool tenguOn;		//天狗効果
	bool slipperyOn;		//ぬめぬめ効果
	bool carelessOn;		//うっかり効果
	bool ironOn;		//鉄の効果
	bool stuffedOn;		//満腹効果
	bool sankichiOn;		//三吉効果
	bool blowOn;		//ぶっ飛び効果
	bool blowOnGet;		//ぶっ飛び効果取得
	bool bomberOn;		//ボマー効果
	bool bomberOnGet;		//ボマー効果取得
	bool malevolentOn;		//魔神効果
	bool wrathOn;		//逆鱗効果
	bool wrathOnGet;		//逆鱗効果取得
	bool wrathy;		//逆鱗状態
	bool reverseOn;		//反転効果
	bool staggerOn;		//よろよろ効果
	bool reduceOn;		//削り効果
	bool firepowerOn;		//火事場効果
	bool lightOn;		//ふんわり効果
	bool patienceOn;		//我慢効果
	bool patienceOnGet;		//我慢効果取得
	bool zantetsuOn;		//斬鉄効果
	bool firefightOn;		//火消し効果
	bool medusaOn;		//メドゥサ効果
	bool taxOn;		//増税効果
	bool elbowOn;		//エルボー効果
	bool venomOn;		//猛毒効果
	bool venomOnGet;		//猛毒効果取得
	bool envenomed;		//猛毒状態
	bool cancelOn;		//取り消し効果
	short attackWait;				//攻撃発生待ち状態
	short attackWaitCount;				//攻撃発生待ちカウント
	bool nextAttackOn;		//連続攻撃可能状態
	int jumpCount;				//ジャンプカウント
	bool breathOn;		//息切れ発生
	double gapHoldx, gapHoldy, gapHoldz;		//持ち上げられ状態の座標のズレ
	bool attackSucceedOn;		//攻撃成功瞬間
	bool attackOnceSucceedOn;		//攻撃一回成功
	bool talkOn;		//会話状態
	bool dashStop;		//ダッシュ停止状態
	bool weaponEndOn;		//武器打ち終わり
	byte groundDirec;				//馬乗り縦方向
	byte groundBeforeDirec;				//馬乗り以前の縦方向
	bool teleportCall;		//テレポート対象相手情報取得コール
	bool transformCall;		//変身技対象相手情報取得コール
	bool transformOn;		//変身技状態
	bool transformReset;		//変身技初期化コール
	bool homingCall;		//追尾対象相手情報取得コール
	bool explosionOn;		//爆発状態
	bool yamadaCall;		//山田の術発生コール
	bool yamadaLaunchCall;		//山田の術発射発生コール
	bool yamadaStart;		//山田の術開始
	bool hitCall;		//攻撃成功相手情報取得コール
	byte torpedo;				//人間魚雷タイプ
	byte torpedoGet;				//人間魚雷タイプ取得
	bool revengeOn;		//返し技状態
	bool holdCall;		//持ち上げられ判定コール
	bool criticalHit;		//会心判定
	byte effectCount;				//エフェクトのカウント
	bool girlOn;		//女の子判定
	byte rank;	//果し合い順位
	short outsideLeft;			//左側の画面外領域
	bool counterOn;		//逆襲状態
	byte blinkCount;		//必殺点滅
	bool stoneGuardOn;		//ストーンガード判定
	byte inputX;	//入力値
	byte inputY;	//入力値
	bool kickEndOn;		//キック打ち終わり
	vector<short> specialPoint;	//必殺技ポイント
	bool airAttackEnd;		//空中攻撃終了状態
	bool comebackOn;		//再復帰
	bool shadowOn;		//影描画
	bool deleteFloorOn;		//強制消滅判定
	short learnedNum;				//覚えた必殺技番号
	bool onceJumpOn;		//ジャンプ回数
	bool yamadaShootCall;		//山田のシュート発生コール
	bool yamadaShootLaunchCall;		//山田のシュート発射発生コール
	int targetChaNum;				//標的キャラ番号
//	double topographyZEBY;
//	double topographyZEAY;
	short moveObject;				//移動オブジェクト
	short moveObjectGraphic;				//使用画像
	bool mineOn;		//地雷爆発
	vector<short> attribute;		//キャラの属性
	bool highDamageOn;		//大ダメージ
	bool compulsoryGuard;		//強制ガード
	bool reflecXOn;		//ｘ方向壁反射
	bool trapCall;		//罠対象相手情報取得コール
	short duelPoint;				//果し合い取得総合得点
	short duelGetPoint;				//果し合い取得現得点
	Status *hitStatus;			//自身を攻撃した相手
	byte duelPointCount;		//果し合い点数表示時間
	byte duelFrame;				//果し合い経過フレーム
	byte duelSecond;				//果し合い経過秒
	short duelMinute;				//果し合い経過分
	bool boomerangCall;		//ブーメラン対象相手情報取得コール
	bool floatOn;		//浮遊状態
	bool revengeDJOn;		//ダッシュジャンプ返し技状態
};

//====================================================================
//			Inputconvert クラスの定義
//====================================================================
class Inputconvert{
public:
	short x;									// 左右の移動入力中情報を取得
	short xPush;								// 左右の移動入力開始情報を取得
	short xPull;								// 左右の移動入力終了情報を取得
	short y;									// 上下の移動入力中情報を取得
	short yPush;								// 上下の移動入力開始情報を取得
	short yPull;								// 上下の移動入力終了情報を取得
	short xBack;								// 左右の後退入力中情報を取得
	short xBackPush;							// 左右の後退入力開始情報を取得
	short xBackPull;							// 左右の後退入力終了情報を取得
	short yBack;								// 左右の後退入力中情報を取得
	short yBackPush;							// 左右の後退入力開始情報を取得
	short yBackPull;							// 左右の後退入力終了情報を取得
	short punch;								// パンチ入力中情報を取得
	short punchPush;							// パンチ入力開始情報を取得
	short punchPull;							// パンチ入力終了情報を取得
	short kick;								// キック入力中情報を取得
	short kickPush;							// キック入力開始情報を取得
	short kickPull;							// キック入力終了情報を取得
	short start;								// スタート入力中情報を取得
	short startPush;							// スタート入力開始情報を取得
	short startPull;							// スタート入力終了情報を取得
	short select;								// スタート入力中情報を取得
	short selectPush;							// スタート入力開始情報を取得
	short selectPull;							// スタート入力終了情報を取得
	vector<short> special;					// 必殺技入力中情報を取得
	vector<short> specialPush;				// 必殺技入力開始情報を取得
	vector<short> specialPull;				// 必殺技入力終了情報を取得
	Inputconvert(
	);
	~Inputconvert();
};

//====================================================================
//			CalculateStatus クラス
//--------------------------------------------------------------------
//	処理内容 : ステータスの値をはじき出すクラス
//	ﾌｧｲﾙ名	 : Check.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================
class CalculateStatus{
public:
	//ファイル入出力
	vector<string*> strvec;		//ファイル内容行ごとに格納
	string str;					//一文字読み込み
	char chars[255];
	ifstream fi;				//ファイル入力
	ofstream fo;				//ファイル出力
	int personalType[20][10];			//個人タイプ
	vector<int*> familyType;			//一家タイプ
	vector<string> familyTypeName;		//一家の名前データ
	int averaget;			//ステータス平均値
	int personalTypet;			//ステータスタイプ
	int familyTypet;			//一家タイプ
	int status[10];			//ステータス
	CalculateStatus(
	);
	int CalculatePersonalT(
		int status,
		int personalType
	);
	int CalculateFamilyT(
		int status,
		int familyType
	);
	double CalculateEssentialStatus(
		int average,
		int personalType,
		int familyType
	);
	double CalculateEssentialStatus2(
		int average,
		int personalType,
		int familyType
	);
	int StatusVal(
		int average,
		int personaltype,
		int familytype,
		int status
	);
	~CalculateStatus();
};

//====================================================================
//			AttackStatus クラス
//--------------------------------------------------------------------
//	処理内容 : 各攻撃パターンの性能クラス
//	ﾌｧｲﾙ名	 : Check.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================
class AttackStatus{
public:
	double gapx, gapy, gapz;			//基点座標へのズレ
	double x, y, z;						//基点座標、順ヒット逆ヒット
	int width, depth, height;			//幅、奥行き、高さ、順ヒット逆ヒット
	double xord, xopp;					//基点座標、順ヒット逆ヒット
	int widthord, widthopp;				//幅、奥行き、高さ、順ヒット逆ヒット
	bool particularOn;					//特定相手のみにダメージ
	Status *status;
	int attackType;
	int hitType;
	int weaponType;			//投げられ
	int attackNum;			//複数判定の識別
	AttackStatus(
		Status *status,
		int attackType,
		int hitType,
		int weaponType			//投げられ
	);
	State(
	);
};

//====================================================================
//			WeaponStatus クラス
//--------------------------------------------------------------------
//	処理内容 : 武器の性能クラス
//	ﾌｧｲﾙ名	 : Check.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================
class WeaponStatus{
public:
	double weaponwPower;		//叩き威力
	double weapontPower;		//投げ威力
	double gapx, gapy, gapz;			//基点座標へのズレ
	double width, depth, height;			//幅、奥行き、高さ、順ヒット逆ヒット
	WeaponStatus(
		int weaponType,			//投げられ
		int takeWeaponType		//叩き
	);
};

//====================================================================
//			ItemList クラス
//--------------------------------------------------------------------
//	処理内容 : アイテムの性能クラス
//	ﾌｧｲﾙ名	 : Check.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================
class ItemList{
public:
	vector<string> itemName;		//アイテム名前
	vector<int> itemEfficacy;		//アイテム効果、0～9:能力値上昇、10:気力回復、11:体力回復
	vector<int> itemPrice;			//アイテム価格
	vector<int> itemProperty;		//アイテム性質、0:直接発動、1:携帯型
	vector<string> itemNarration;		//アイテムナレーション
	vector<string> efficacyNarration;		//使用効果ナレーション
	ItemList(
	);
	bool Efficacy(		//アイテム効果
		bool &enemyStatusOn,
		int itemNum,
		Status *status,
		vector<byte> &specialEfficacy		//特殊効果一覧
	);
	void Remove(		//アイテム外し
		int itemNum,
		Status *status,
		vector<byte> &specialEfficacy		//特殊効果一覧
	);
	string Explanation(		//アイテム解説
		int itemNum
	);
	int Price(		//アイテム価格
		int itemNum
	);
	int Property(		//アイテム性質
		int itemNum
	);
};

//====================================================================
//			ShopList クラス
//--------------------------------------------------------------------
//	処理内容 : 店一覧クラス
//	ﾌｧｲﾙ名	 : Check.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================
class ShopList{
public:
//	vector<vector<int> > Udonya;	//うどん屋品揃えリスト
	vector<vector<vector<int> > > shop;		//店リスト、0:文蔵の家、1:饂飩屋、2:蕎麦屋、3:飯屋、4:団子屋、5:薬屋、6:万屋、7:宿屋
	vector<string> shopName;		//店の名前
	ShopList(
	);
};


//====================================================================
//			実体なし(外部で宣言されている)
//====================================================================
extern bool essential;
//====================================================================

#endif
