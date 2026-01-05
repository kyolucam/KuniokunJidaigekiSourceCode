#include	"..\Header\Status.h"
#include	"..\Header\Music.h"
//====================================================================
//			Stage クラス
//--------------------------------------------------------------------
//	処理内容 : ステージの動作
//	ﾌｧｲﾙ名	 : Stage.h
//	作成者	 : Copyright(C) 2005 ※※ ※※
//====================================================================

#ifndef	__STAGE_H__
#define	__STAGE_H__
//====================================================================
//			Stage クラスの定義
//====================================================================
class Stage{
public:
	//ファイル入出力
	vector<string> strvec;		//ファイル内容行ごとに格納
	vector<vector<short> > topogHeight;	//高さデータ格納
	vector<vector<short> > topogSlope;	//傾斜データ格納
	vector<vector<short> > topogFloor;	//床データ格納
	vector<short> AirObjectX;			//空中地形のｘ座標
	vector<short> AirObjectY;			//空中地形のｙ座標
	vector<short> AirObjectZ;			//空中地形のｚ座標
	vector<vector<vector<short> > > topogAirObjectHeight;	//空中地形高さデータ格納
	vector<vector<vector<short> > > topogAirObjectSlope;	//空中地形傾斜データ格納
	vector<vector<vector<short> > > topogAirObjectFloor;	//空中地形床データ格納
	vector<short> ObjectGX;			//オブジェクトグラフィックの始点ｘ座標
	vector<short> ObjectGY;			//オブジェクトグラフィックの始点ｙ座標
	vector<short> ObjectGWidth;		//オブジェクトグラフィックの幅
	vector<short> ObjectGHeight;		//オブジェクトグラフィックの高さ
	vector<short> ObjectType;		//オブジェクトグラフィックの固有仕様識別
	vector<double> ObjectSX;			//オブジェクトグラフィックのｘ座標
	vector<double> ObjectSY;			//オブジェクトグラフィックのｙ座標
	vector<double> ObjectSZ;			//オブジェクトグラフィックのｚ座標
	vector<double> ObjectSWidth;		//オブジェクトグラフィックの幅
	vector<double> ObjectSDepth;		//オブジェクトグラフィックの奥行き
	vector<double> ObjectSHeight;		//オブジェクトグラフィックの高さ
	vector<short> AreachangeX;			//エリアチェンジｘ座標
	vector<short> AreachangeY;			//エリアチェンジｙ座標
	vector<short> AreachangeZ;			//エリアチェンジｙ座標
	vector<short> AreachangeWidth;			//エリアチェンジ幅
	vector<short> AreachangeDepth;			//エリアチェンジ奥行き
	vector<short> AreachangeHeight;			//エリアチェンジ高さ
	vector<short> AreachangeCountry;			//エリアチェンジ国番号
	vector<short> AreachangeArea;			//エリアチェンジエリア番号
	vector<short> AreachangePoint;			//エリアチェンジ移動先立ち位置
	vector<byte> AreachangeWall;			//エリアチェンジポイントの壁判定
	vector<vector<short> > StandPointX;	//立ち位置ｘ座標データ格納
	vector<vector<short> > StandPointY;	//立ち位置ｙ座標データ格納
	vector<vector<short> > StandPointZ;	//立ち位置ｚ座標データ格納
	string CountryName;					//国名
	vector<short> WeaponType;				//武器種類データ格納
	vector<short> WeaponPointX;			//武器位置ｘ座標データ格納
	vector<short> WeaponPointY;			//武器位置ｙ座標データ格納
	vector<short> WeaponPointZ;			//武器位置ｚ座標データ格納
	vector<short> FollowerAreaX;			//雑魚出現領域ｘ座標データ格納
	vector<short> FollowerAreaY;			//雑魚出現領域ｙ座標データ格納
	vector<short> FollowerAreaZ;			//雑魚出現領域ｚ座標データ格納
	vector<short> FollowerAreaWidth;		//雑魚出現領域幅
	vector<short> FollowerAreaDepth;		//雑魚出現領域奥行き
	vector<short> DeleteAreaX;			//削除判定ｘ座標
	vector<short> DeleteAreaY;			//削除判定ｙ座標
	vector<short> DeleteAreaZ;			//削除判定ｙ座標
	vector<short> DeleteAreaWidth;			//削除判定幅
	vector<short> DeleteAreaDepth;			//削除判定奥行き
	vector<short> DeleteAreaHeight;			//削除判定高さ
	vector<vector<short> > BossPointX;	//ボス出現位置ｘ座標データ格納
	vector<vector<short> > BossPointY;	//ボス出現位置ｙ座標データ格納
	vector<vector<short> > BossPointZ;	//ボス出現位置ｚ座標データ格納
	vector<short> ShopX;			//ショップｘ座標
	vector<short> ShopY;			//ショップｙ座標
	vector<short> ShopZ;			//ショップｙ座標
	vector<short> ShopWidth;			//ショップ幅
	vector<short> ShopDepth;			//ショップ奥行き
	vector<short> ShopHeight;			//ショップ高さ
	vector<short> ShopType;			//ショップタイプ
	vector<short> ShopList;			//ショップリスト
	vector<byte> ShopWall;			//ショップポイントの壁判定
	vector<vector<short> > ShopPointX;	//立ち位置ｘ座標データ格納
	vector<vector<short> > ShopPointY;	//立ち位置ｙ座標データ格納
	vector<vector<short> > ShopPointZ;	//立ち位置ｚ座標データ格納
	vector<short> WarpX;			//ワープポイントｘ座標
	vector<short> WarpY;			//ワープポイントｙ座標
	vector<short> WarpZ;			//ワープポイントｙ座標
	vector<short> WarpWidth;			//ワープポイント幅
	vector<short> WarpDepth;			//ワープポイント奥行き
	vector<short> WarpHeight;			//ワープポイント高さ
	vector<byte> WarpWall;			//ワープポイントの壁判定
	vector<short> WarpSX;			//ワープ後立ち位置ｘ座標
	vector<short> WarpSY;			//ワープ後立ち位置ｙ座標
	vector<short> WarpSZ;			//ワープ後立ち位置ｙ座標
	vector<short> DuelStandPointX;	//果し合い立ち位置ｘ座標データ格納
	vector<short> DuelStandPointY;	//果し合い立ち位置ｙ座標データ格納
	vector<short> DuelStandPointZ;	//果し合い立ち位置ｚ座標データ格納
	int topographyWidth;	//ステージの幅
	int topographyDepth;	//ステージの奥行き
	double moveZ;
	string str;					//一文字読み込み
	string strr;
	int charaNum;				//文字数
//	char chars[255];
	char cha;
	char cha1[2];
	char cha2[2];
	char chan[4];
	char fileChar[100];
	short outsideLeft;			//左側の画面外領域
	byte fieldType;			//フィールドのタイプ、0:街、1:自然
	short aniType;			//アニメーションのタイプ
	int start;				//データの始端
	int end;				//データの終端
	int nextStart;				//次のデータの始端
	string strs;				//一行読み込み
	ifstream fi;				//ファイル入力
	ofstream fo;				//ファイル出力
//	CText2D m_Text;			//テキスト
	vector<double> topographyZAXV;
	vector<double> topographyZSAXV;
	vector<short> areaXTAXV;
	vector<short> areaXOAXV;
	vector<short> topographySAXV;
	vector<double> topographyZAYV;
	vector<double> topographyZSAYV;
	vector<short> areaXTAYV;
	vector<short> areaXOAYV;
	vector<short> topographySAYV;
	vector<double> topographyZAXYV;
	vector<double> topographyZSAXYV;
	vector<short> areaXTAV;
	vector<short> areaXOAV;
	vector<short> topographySAXYV;
	vector<short> level;
	int countryNum;
	int areaNum;
	bool warpOn;
	byte colorType;			//文字やバーの色タイプ
	bool talkOn;			//会話イベント発生の有無
	bool girlOn;			//女の子発生の有無
	bool specialOn;		//特殊マップ
	vector<short> timeLength;		//ステージの時間長
	vector<short> timeStart;		//ステージの開始時間
	vector<bool> timeLoop;		//ステージの時間ループの有無
	vector<short> time;		//ステージの時間
	vector<short> moveGraphicGX;		//移動オブジェクト絵の切り取りｘ座標
	vector<short> moveGraphicGY;		//移動オブジェクト絵の切り取りｙ座標
	vector<short> moveGraphicGWidth;		//移動オブジェクト絵の切り取り幅
	vector<short> moveGraphicGHeight;		//移動オブジェクト絵の切り取り高さ
	vector<double> moveGraphicX;		//移動オブジェクト絵の配置ｘ座標
	vector<double> moveGraphicY;		//移動オブジェクト絵の配置ｙ座標
	vector<double> moveGraphicZ;		//移動オブジェクト絵の配置ｚ座標
	vector<byte> moveObjectType;		//移動オブジェクトの種類
	vector<short> moveObjectGraphic;		//移動オブジェクトの使用グラフィック
	vector<double> moveObjectX;		//移動オブジェクトの初期配置ｘ座標
	vector<double> moveObjectY;		//移動オブジェクトの初期配置ｙ座標
	vector<double> moveObjectZ;		//移動オブジェクトの初期配置ｚ座標
	vector<double> moveObjectWidth;		//移動オブジェクトの初期配置幅
	vector<double> moveObjectDepth;		//移動オブジェクトの初期配置奥行き
	vector<double> moveObjectHeight;		//移動オブジェクトの初期配置高さ
	vector<vector<short> > moveObjectAttribute;		//移動オブジェクトの属性
	vector<short> objectMoveTime;		//オブジェクト移動発生の使用時間
	vector<short> objectMovePassage;		//オブジェクト移動発生の経過時間
	vector<short> objectMoveObject;		//オブジェクト移動発生のオブジェクト
	vector<byte> objectMoveAction;		//オブジェクト移動発生の変化タイプ
	vector<short> objectMove0;		//オブジェクト移動
	vector<short> objectMove1;		//オブジェクト移動
	vector<short> objectMove2;		//オブジェクト移動
	vector<short> objectMove3;		//オブジェクト移動
	vector<short> objectMove4;		//オブジェクト移動
	vector<short> objectMove5;		//オブジェクト移動
	vector<short> objectMove6;		//オブジェクト移動
	vector<Status*> status;			//他のキャラ
	Stage(
		int countryNum,
		int areaNum,
		bool duelStageOn,
		bool specialOn
	);
	void StatusGet(
		Status *status
	);
	void TopographyMove(
	);
	void TopographyHitCheck(
		Status *status
	);
	void TopographyMoveCheck(
		Status *status,
		short accelType
	);
	void ThisTopography(
		double moveX,
		double moveY,
		int &areaXT,
		int &areaXO,
		int &topographyS,
		double &topographyZ,
		double &topographyZS,
		double &topographyZW,
		bool &standSmooth,
		Status *status
	);
	int TopographyHeightNow(
		int areaX,
		int areaY,
		Status *status
	);
	int TopographyHeightNow(
		int areaX,
		int areaY,
		double z,
		int height
	);
	int TopographySlopeNow(
		int areaX,
		int areaY,
		Status *status
	);
	int TopographySlopeNow(
		int areaX,
		int areaY,
		double z,
		int height
	);
	int TopographyFloorNow(
		int areaX,
		int areaY,
		Status *status
	);
	int TopographyFloorNow(
		int areaX,
		int areaY,
		double z,
		int height
	);
	int TopographyCeilingNow(
		int areaX,
		int areaY,
		double z,
		int height
	);
	void AreaChangeCheck(
		Status *status,
		Inputconvert *inpc
	);
	void StandPointCheck(
		Status *status
	);
	void StandPointReset(
		Status *status,
		int StandPoint
	);
	void WeaponPointReset(
		Status *status,
		int WeaponPoint
	);
	void FollowerPointReset(
		Status *status,
		int FollowerArea
	);
	void DuelStandPointReset(
		Status *status
	);
	void DeleteAreaCheck(
		Status *status
	);
	void BossPointReset(
		Status *status,
		int BossPoint
	);
	void ShopPointReset(
		Status *status,
		int StandPoint
	);
	void WarpCheck(
		Status *status,
		Inputconvert *inpc
	);
	void AreaOutStop(
		Status *status,
		Inputconvert *inpc
	);
	int LevelNow(
		int areaXB,
		int areaYB,
		int areaXA,
		int areaYA,
		double x,
		double y,
		double z,
		double topographyZ,
		int height
	);
	void RightLevel(		//右段差
		int areaX,
		int areaY,
		double y,
		double z,
		double height,
		double nextZ,
		double &topographyZEL,
		double &topographyZER,
		double &topographyZELW,
		double &topographyZERW
	);
	void LeftLevel(		//左段差
		int areaX,
		int areaY,
		double y,
		double z,
		double height,
		double nextZ,
		double &topographyZEL,
		double &topographyZER,
		double &topographyZELW,
		double &topographyZERW
	);
	void FrontLevel(		//手前段差
		int areaX,
		int areaY,
		double x,
		double z,
		double width,
		double height,
		double nextZ,
		double &topographyZEB,
		double &topographyZEF
	);
	void BackLevel(		//奥段差
		int areaX,
		int areaY,
		double x,
		double z,
		double width,
		double height,
		double nextZ,
		double &topographyZEB,
		double &topographyZEF
	);
	void Right2Level(		//右２段差
		int areaX,
		int areaY,
		double y,
		double z,
		double height,
		double nextZ,
		double &topographyZEL,
		double &topographyZER,
		double &topographyZELW,
		double &topographyZERW,
		int space
	);
	void Left2Level(		//左２段差
		int areaX,
		int areaY,
		double y,
		double z,
		double height,
		double nextZ,
		double &topographyZEL,
		double &topographyZER,
		double &topographyZELW,
		double &topographyZERW,
		int space
	);
	void Front2Level(		//手前２段差
		int areaX,
		int areaY,
		double x,
		double z,
		double width,
		double height,
		double nextZ,
		double &topographyZEB,
		double &topographyZEF,
		int space
	);
	void Back2Level(		//奥２段差
		int areaX,
		int areaY,
		double x,
		double z,
		double width,
		double height,
		double nextZ,
		double &topographyZEB,
		double &topographyZEF,
		int space
	);
	void Text(
		Status *status
	);
	~Stage();
};

//====================================================================
//			Speech クラスの定義
//--------------------------------------------------------------------
//	処理内容 : 台詞ファイルを格納
//====================================================================
class Speech{
public:
	//ファイル入出力
	vector<string> strvec;		//ファイル内容行ごとに格納
	char cha;
	char cha1[2];
	char cha2[2];
	char chan[4];
	char fileChar[200];
	char chars[512];
	int start;				//データの始端
	int end;				//データの終端
	int nextStart;				//次のデータの始端
	string str;					//一文字読み込み
	string strs;				//一行読み込み
	ifstream fi;				//ファイル入力
	ofstream fo;				//ファイル出力
	vector<string> speechString;		//一行ごとにセリフ格納
	vector<short> nameOff;		//名前表示なし
	Speech(
		string fileString
	);
};

//====================================================================
//			実体なし(外部で宣言されている)
//====================================================================
extern EffectSound				*sound[255];
extern vector<EffectSound*>		speechSound;
extern vector<EffectSound*>		eventSound;
extern vector<EffectSound*>		techteiSound;
extern vector<EffectSound*>		stageSound;
extern Sound				*sounds[255];
extern LPDIRECTSOUNDBUFFER8	pDSDatas;
extern int playMaxNum;
extern bool duelOn;
extern bool battleOn;
//転落敗北判定
extern bool fallLose;
//====================================================================
	

#endif
