//====================================================================
//			CScreenStage ÉNÉâÉX
//--------------------------------------------------------------------
//	èàóùì‡óe : ÉXÉeÅ[ÉWÇÃèàóù
//	Ãß≤Ÿñº	 : ScreenStage.cpp
//	çÏê¨é“	 : Copyright(C) 2003 Å¶Å¶ Å¶Å¶
//====================================================================

#pragma	once

//====================================================================
//			ÉvÉäÉRÉìÉpÉCÉãçœÇ›ÉwÉbÉ_ÇÃégóp
//====================================================================
#include	"..\Header\StdAfx.h"


//====================================================================
//			ÉwÉbÉ_ÉtÉ@ÉCÉãÇÃÉCÉìÉNÉãÅ[Éh
//====================================================================
#pragma warning(disable:4786)  // VisualC++6.0ÇÃåxçêëŒçÙ
#include <set>
using namespace std;
#include	"..\Header\Etc.h"
/*#include	<d3dx9.h>
#include	<dxerr9.h> 
#include	<dinput.h>
#include	<dmusici.h>
*/
//====================================================================
//			Etc ÉNÉâÉXÇÃé¿ëï
//====================================================================

// ÉRÉìÉXÉgÉâÉNÉ^

//ï∂éöÉpÉXÉèÅ[Éh
void Etc::StringPass(
		string &thisStr,
		int &pass1
	)
{
	if (thisStr.find("Ç†") != string::npos){
		pass1 += 4564;
	}else if (thisStr.find("Ç¢") != string::npos){
		pass1 *= 342;
	}else if (thisStr.find("Ç§") != string::npos){
		pass1 += 11;
	}else if (thisStr.find("Ç¶") != string::npos){
		pass1 *= 675;
	}else if (thisStr.find("Ç®") != string::npos){
		pass1 += 32;
	}else if (thisStr.find("Ç©") != string::npos){
		pass1 += 8753;
	}else if (thisStr.find("Ç´") != string::npos){
		pass1 *= 347;
	}else if (thisStr.find("Ç≠") != string::npos){
		pass1 *= 180;
	}else if (thisStr.find("ÇØ") != string::npos){
		pass1 += 70;
	}else if (thisStr.find("Ç±") != string::npos){
		pass1 *= 117;
	}else if (thisStr.find("Ç≥") != string::npos){
		pass1 *= 98;
	}else if (thisStr.find("Çµ") != string::npos){
		pass1 += 4546;
	}else if (thisStr.find("Ç∑") != string::npos){
		pass1 += 188;
	}else if (thisStr.find("Çπ") != string::npos){
		pass1 += 1;
	}else if (thisStr.find("Çª") != string::npos){
		pass1 += 563;
	}else if (thisStr.find("ÇΩ") != string::npos){
		pass1 *= 3257;
	}else if (thisStr.find("Çø") != string::npos){
		pass1 *= 786;
	}else if (thisStr.find("Ç¬") != string::npos){
		pass1 *= 1634;
	}else if (thisStr.find("Çƒ") != string::npos){
		pass1 += 7853;
	}else if (thisStr.find("Ç∆") != string::npos){
		pass1 += 23466;
	}else if (thisStr.find("Ç»") != string::npos){
		pass1 *= 865;
	}else if (thisStr.find("Ç…") != string::npos){
		pass1 *= 20;
	}else if (thisStr.find("Ç ") != string::npos){
		pass1 *= 8;
	}else if (thisStr.find("ÇÀ") != string::npos){
		pass1 *= 485;
	}else if (thisStr.find("ÇÃ") != string::npos){
		pass1 += 9;
	}else if (thisStr.find("ÇÕ") != string::npos){
		pass1 *= 7659;
	}else if (thisStr.find("Ç–") != string::npos){
		pass1 += 43;
	}else if (thisStr.find("Ç”") != string::npos){
		pass1 *= 4;
	}else if (thisStr.find("Ç÷") != string::npos){
		pass1 += 16;
	}else if (thisStr.find("ÇŸ") != string::npos){
		pass1 += 3452;
	}else if (thisStr.find("Ç‹") != string::npos){
		pass1 *= 71;
	}else if (thisStr.find("Ç›") != string::npos){
		pass1 += 235;
	}else if (thisStr.find("Çﬁ") != string::npos){
		pass1 += 1235;
	}else if (thisStr.find("Çﬂ") != string::npos){
		pass1 += 45;
	}else if (thisStr.find("Ç‡") != string::npos){
		pass1 *= 523;
	}else if (thisStr.find("Ç‚") != string::npos){
		pass1 += 745;
	}else if (thisStr.find("Ç‰") != string::npos){
		pass1 += 36;
	}else if (thisStr.find("ÇÊ") != string::npos){
		pass1 *= 8;
	}else if (thisStr.find("ÇÁ") != string::npos){
		pass1 *= 112;
	}else if (thisStr.find("ÇË") != string::npos){
		pass1 += 65;
	}else if (thisStr.find("ÇÈ") != string::npos){
		pass1 += 82;
	}else if (thisStr.find("ÇÍ") != string::npos){
		pass1 *= 91;
	}else if (thisStr.find("ÇÎ") != string::npos){
		pass1 += 6;
	}else if (thisStr.find("ÇÌ") != string::npos){
		pass1 *= 53;
	}else if (thisStr.find("Ç") != string::npos){
		pass1 *= 68;
	}else if (thisStr.find("ÇÒ") != string::npos){
		pass1 += 4393;
	}else if (thisStr.find("Çü") != string::npos){
		pass1 += 1175;
	}else if (thisStr.find("Ç°") != string::npos){
		pass1 *= 33;
	}else if (thisStr.find("Ç£") != string::npos){
		pass1 *= 333;
	}else if (thisStr.find("Ç•") != string::npos){
		pass1 *= 56;
	}else if (thisStr.find("Çß") != string::npos){
		pass1 += 993;
	}else if (thisStr.find("Ç¡") != string::npos){
		pass1 += 8780;
	}else if (thisStr.find("Ç·") != string::npos){
		pass1 *= 854;
	}else if (thisStr.find("Ç„") != string::npos){
		pass1 += 56733;
	}else if (thisStr.find("ÇÂ") != string::npos){
		pass1 += 901;
	}else if (thisStr.find("Ç™") != string::npos){
		pass1 *= 3578;
	}else if (thisStr.find("Ç¨") != string::npos){
		pass1 += 499;
	}else if (thisStr.find("ÇÆ") != string::npos){
		pass1 *= 763;
	}else if (thisStr.find("Ç∞") != string::npos){
		pass1 += 8454;
	}else if (thisStr.find("Ç≤") != string::npos){
		pass1 += 7577;
	}else if (thisStr.find("Ç¥") != string::npos){
		pass1 += 8120;
	}else if (thisStr.find("Ç∂") != string::npos){
		pass1 *= 991;
	}else if (thisStr.find("Ç∏") != string::npos){
		pass1 += 4564;
	}else if (thisStr.find("Ç∫") != string::npos){
		pass1 *= 16;
	}else if (thisStr.find("Çº") != string::npos){
		pass1 += 350;
	}else if (thisStr.find("Çæ") != string::npos){
		pass1 *= 163;
	}else if (thisStr.find("Ç¿") != string::npos){
		pass1 *= 864;
	}else if (thisStr.find("Ç√") != string::npos){
		pass1 += 8999;
	}else if (thisStr.find("Ç≈") != string::npos){
		pass1 += 35533;
	}else if (thisStr.find("Ç«") != string::npos){
		pass1 += 75;
	}else if (thisStr.find("ÇŒ") != string::npos){
		pass1 += 864;
	}else if (thisStr.find("Ç—") != string::npos){
		pass1 *= 568;
	}else if (thisStr.find("Ç‘") != string::npos){
		pass1 *= 343;
	}else if (thisStr.find("Ç◊") != string::npos){
		pass1 += 2278;
	}else if (thisStr.find("Ç⁄") != string::npos){
		pass1 *= 62;
	}else if (thisStr.find("Çœ") != string::npos){
		pass1 += 4442;
	}else if (thisStr.find("Ç“") != string::npos){
		pass1 *= 10;
	}else if (thisStr.find("Ç’") != string::npos){
		pass1 *= 34;
	}else if (thisStr.find("Çÿ") != string::npos){
		pass1 += 4114;
	}else if (thisStr.find("Ç€") != string::npos){
		pass1 += 424;
	}else if (thisStr.find("Å[") != string::npos){
		pass1 *= 78;
	}else if (thisStr.find("Åu") != string::npos){
		pass1 += 7555;
	}else if (thisStr.find("áU") != string::npos){
		pass1 *= 98;
	}else if (thisStr.find("Å^") != string::npos){
		pass1 += 5788;
	}else if (thisStr.find("ÇO") != string::npos || thisStr.find("00") != string::npos){
		pass1 *= 990;
	}else if (thisStr.find("ÇP") != string::npos || thisStr.find("10") != string::npos){
		pass1 += 9866;
	}else if (thisStr.find("ÇQ") != string::npos || thisStr.find("20") != string::npos){
		pass1 += 11000;
	}else if (thisStr.find("ÇR") != string::npos || thisStr.find("30") != string::npos){
		pass1 *= 172;
	}else if (thisStr.find("ÇS") != string::npos || thisStr.find("40") != string::npos){
		pass1 *= 226;
	}else if (thisStr.find("ÇT") != string::npos || thisStr.find("50") != string::npos){
		pass1 += 3754;
	}else if (thisStr.find("ÇU") != string::npos || thisStr.find("60") != string::npos){
		pass1 *= 622;
	}else if (thisStr.find("ÇV") != string::npos || thisStr.find("70") != string::npos){
		pass1 += 78665;
	}else if (thisStr.find("ÇW") != string::npos || thisStr.find("80") != string::npos){
		pass1 *= 474;
	}else if (thisStr.find("ÇX") != string::npos || thisStr.find("90") != string::npos){
		pass1 += 4367;
	}else if (thisStr.find("ÅI") != string::npos){
		pass1 *= 910;
	}else if (thisStr.find("Åc") != string::npos){
		pass1 += 8665;
	}else if (thisStr.find("ÅH") != string::npos){
		pass1 += 4564;
	}else if (thisStr.find("êS") != string::npos){
		pass1 *= 550;
	}else if (thisStr.find("^2") != string::npos){
		pass1 += 9119;
	}else if (thisStr.find("ï∂") != string::npos){
		pass1 *= 297;
	}else if (thisStr.find("Ç`") != string::npos){
		pass1 *= 779;
	}else if (thisStr.find("Ça") != string::npos){
		pass1 += 6015;
	}else if (thisStr.find("Çb") != string::npos){
		pass1 *= 832;
	}else if (thisStr.find("Çc") != string::npos){
		pass1 += 3030;
	}else if (thisStr.find("Çd") != string::npos){
		pass1 += 67344;
	}else if (thisStr.find("Çe") != string::npos){
		pass1 += 8004;
	}else if (thisStr.find("Çf") != string::npos){
		pass1 += 3000;
	}else if (thisStr.find("Çg") != string::npos){
		pass1 += 348;
	}else if (thisStr.find("Çh") != string::npos){
		pass1 *= 478;
	}else if (thisStr.find("Çi") != string::npos){
		pass1 *= 82;
	}else if (thisStr.find("Çj") != string::npos){
		pass1 += 7451;
	}else if (thisStr.find("Çk") != string::npos){
		pass1 *= 80;
	}else if (thisStr.find("Çl") != string::npos){
		pass1 *= 39;
	}else if (thisStr.find("Çm") != string::npos){
		pass1 *= 792;
	}else if (thisStr.find("Çn") != string::npos){
		pass1 += 11170;
	}else if (thisStr.find("Ço") != string::npos){
		pass1 *= 630;
	}else if (thisStr.find("Çp") != string::npos){
		pass1 += 9045;
	}else if (thisStr.find("Çq") != string::npos){
		pass1 *= 100;
	}else if (thisStr.find("Çr") != string::npos){
		pass1 += 666;
	}else if (thisStr.find("Çs") != string::npos){
		pass1 += 1337;
	}else if (thisStr.find("Çt") != string::npos){
		pass1 *= 921;
	}else if (thisStr.find("Çu") != string::npos){
		pass1 += 278;
	}else if (thisStr.find("Çv") != string::npos){
		pass1 *= 939;
	}else if (thisStr.find("Çw") != string::npos){
		pass1 += 37431;
	}else if (thisStr.find("Çx") != string::npos){
		pass1 += 689;
	}else if (thisStr.find("Çy") != string::npos){
		pass1 += 2461;
	}else if (thisStr.find("Åi") != string::npos){
		pass1 *= 606;
	}else if (thisStr.find("Åj") != string::npos){
		pass1 += 9131;
	}else if (thisStr.find("Åì") != string::npos){
		pass1 *= 482;
	}else if (thisStr.find("ÅC") != string::npos){
		pass1 += 6578;
	}else if (thisStr.find("ÅD") != string::npos){
		pass1 *= 558;
	}else if (thisStr.find("1P") != string::npos){
		pass1 *= 711;
	}else if (thisStr.find("2P") != string::npos){
		pass1 += 1445;
	}else if (thisStr.find("3P") != string::npos){
		pass1 += 1754;
	}else if (thisStr.find("4P") != string::npos){
		pass1 *= 402;
	}else if (thisStr.find("Co") != string::npos){
		pass1 += 4573;
	}else if (thisStr.find("co") != string::npos){
		pass1 *= 51;
	}else if (thisStr.find("ÅÑ") != string::npos){
		pass1 += 5553;
	}else if (thisStr.find("Å…") != string::npos){
		pass1 *= 676;
	}else if (thisStr.find("Å™") != string::npos){
		pass1 += 6776;
	}else if (thisStr.find("Å´") != string::npos){
		pass1 += 812;
	}else if (thisStr.find("Å©") != string::npos){
		pass1 += 229;
	}else if (thisStr.find("Å®") != string::npos){
		pass1 *= 888;
	}else if (thisStr.find("LV") != string::npos){
		pass1 *= 230;
	}else if (thisStr.find("Åb") != string::npos){
		pass1 += 16;
	}else if (thisStr.find("ÅP") != string::npos){
		pass1 += 52;
	}else if (thisStr.find("Å{") != string::npos){
		pass1 += 7680;
	}else{
		pass1 += 5389;
	}
}

//ïKéEãZñºëO
string Etc::SpecialName(
		int specialNum
	)
{
	string str;
	if (specialNum == 0) str = "Ç‹Ç¡ÇÕÇœÇÒÇø";
	else if (specialNum == 1) str = "Ç‹Ç¡ÇÕÇ´Ç¡Ç≠";
	else if (specialNum == 2) str = "Ç‹Ç¡ÇÕÇΩÇΩÇ´";
	else if (specialNum == 3) str = "Ç‹Ç¡ÇÕÇ´Ç§Ç´Ç§";
	else if (specialNum == 4) str = "Ç‹Ç¡ÇÕÇ∑Ç¢ÇÒÇÆ";
	else if (specialNum == 5) str = "Ç‹Ç¡ÇÕÇ”Ç›Ç”Ç›";
	else if (specialNum == 6) str = "Ç∑Ç≠ÇËÇ„Ç§";
	else if (specialNum == 7) str = "Ç…Ç∆ÇÎÇ†ÇΩÇ¡Ç≠";
	else if (specialNum == 8) str = "ÇÕÇ¢ÇœÅ[Ç™Å[Ç«";
	else if (specialNum == 9) str = "ÇπÇÒÇ’Ç§Ç´Ç·Ç≠";
	else if (specialNum == 10) str = "ÇÌÅ[Ç’ÇµÇ„Å[Ç∆";
	else if (specialNum == 11) str = "Ç…ÇÒÇ∞ÇÒÇ«ÇËÇÈ";
	else if (specialNum == 12) str = "Ç…ÇÒÇ∞ÇÒÇ÷ÇË";
	else if (specialNum == 13) str = "Ç…ÇÒÇ∞ÇÒÇ¨ÇÂÇÁÇ¢";
	else if (specialNum == 14) str = "Ç∂Ç‘ÇÒÇ¨ÇÂÇÁÇ¢";
	else if (specialNum == 15) str = "Ç‹Ç¡ÇÕÇœÇÒÇøáU";
	else if (specialNum == 16) str = "Ç‹Ç¡ÇÕÇ´Ç¡Ç≠áU";
	else if (specialNum == 17) str = "Ç∑Ç≠ÇËÇ„Ç§áU";
	else if (specialNum == 18) str = "ÇÕÇËÇƒÇ∑ÇÿÇµÇ·ÇÈ";
	else if (specialNum == 19) str = "Ç«Ç∑Ç∑ÇÿÇµÇ·ÇÈ";
	else if (specialNum == 20) str = "Ç∏Ç¬Ç´Ç∑ÇÿÇµÇ·ÇÈ";
	else if (specialNum == 21) str = "Ç†ÇÒÇ‹Ç∑ÇÿÇµÇ·ÇÈ";
	else if (specialNum == 22) str = "Ç÷ÇÒÇµÇÒÇÌÇ¥";
	else if (specialNum == 23) str = "Ç—Ç¡ÇÆÇŒÇÒÇÆ";
	else if (specialNum == 24) str = "Ç‚Ç‹ÇæÇÃÇ∂Ç„Ç¬";
	else if (specialNum == 25) str = "Ç∑Ç“ÇÒÇ†ÇΩÇ¡Ç≠";
	else if (specialNum == 26) str = "ÇŒÇ≠ÇÍÇ¬Ç´Ç¡Ç≠";
	else if (specialNum == 27) str = "ÇŒÇ≠ÇæÇÒÇœÇÒÇø";
	else if (specialNum == 28) str = "ÇæÇ‘ÇÈÇøÇÂÇ¡Ç’";
	else if (specialNum == 29) str = "ÇŒÇ≠Ç‹Ç´Ç·Ç≠";
	else if (specialNum == 30) str = "ÇƒÇÒÇ≥Ç¬ÇØÇÒ";
	else if (specialNum == 31) str = "Ç≤ÇæÇ¢Ç∑ÇÿÇµÇ·ÇÈ";
	else if (specialNum == 32) str = "Ç÷Ç¡Ç«Ç⁄Çﬁ";
	else if (specialNum == 33) str = "ÇæÇ¢ÇµÇ·ÇËÇÒÇ»Ç∞";
	else if (specialNum == 34) str = "Ç‹Ç¡ÇÕÇøÇÂÇ¡Ç’";
	else if (specialNum == 35) str = "Ç≈Ç—ÇÈÇøÇ•Å[ÇÒ";
	else if (specialNum == 36) str = "ÇΩÇﬂÇœÇÒÇø";
	else if (specialNum == 37) str = "Ç‘Å[ÇﬂÇÁÇÒÇ»Ç∞";
	else if (specialNum == 38) str = "Ç∂Ç‘ÇÒÇµÇ„ÇËÇØÇÒ";
	else if (specialNum == 39) str = "Ç®Å[ÇÁÇœÇÒÇø";
	else if (specialNum == 40) str = "Ç‹Ç¶ÇæÇÃÇ∆Ç—Ç∞ÇË";
	else if (specialNum == 41) str = "Ç«Ç∑Ç≠ÇÁÇ¡ÇµÇ„";
	else if (specialNum == 42) str = "Ç´Ç†Ç¢Çæ";
	else if (specialNum == 43) str = "ÇøÇ¡ÇªÇ≠Ç∆ÇŒÇµ";
	else if (specialNum == 44) str = "Ç§Ç‹Ç¢ÇŒÇÒÇ∆";
	else if (specialNum == 45) str = "Ç©ÇªÇ≠Ç®Ç∆Çµ";
	else if (specialNum == 46) str = "ÇÃÅ[ÇƒÇÒÇøÇÂÇ¡Ç’";
	else if (specialNum == 47) str = "Ç∂Ç·ÇÒÇ’Ç¶ÇÈÇ⁄Å[";
	else if (specialNum == 48) str = "Ç∂Ç·ÇÒÇ’Ç¨ÇÎÇøÇÒ";
	else if (specialNum == 49) str = "Ç∆ÇÈÇÀÇ«Ç†ÇΩÇ¡Ç≠";
	else if (specialNum == 50) str = "ÇÕÇ¢Ç∑Ç“ÇÒÇ´Ç¡Ç≠";
	else if (specialNum == 51) str = "Ç∑Ç∆Å[ÇÒÇ™Å[Ç«";
	else if (specialNum == 52) str = "ÇæÇ‘ÇÈÇÁÇËÇ†Ç¡Ç∆";
	else if (specialNum == 53) str = "Ç∑Ç≠ÇËÇ„Å[ÇœÇ¢ÇÈ";
	else if (specialNum == 54) str = "Ç∂Ç·ÇÒÇ’Ç†Ç¡ÇœÅ[";
	else if (specialNum == 55) str = "Ç¬ÇŒÇﬂÇ™Ç¶Çµ";
	else if (specialNum == 56) str = "Ç∆ÇÈÇÀÅ[Ç«Ç´Ç¡Ç≠";
	else if (specialNum == 57) str = "Ç«ÇËÇÈÇ†ÇΩÇ¡Ç≠";
	else if (specialNum == 58) str = "Ç–Ç¡Ç≥Ç¬Ç«ÇËÇ‘ÇÈ";
	else if (specialNum == 59) str = "Ç∆ÇËÇ’ÇÈÇ†Ç≠ÇπÇÈ";
	else if (specialNum == 60) str = "Ç∆ÇÈÇÀÅ[Ç«ÇœÇÒÇø";
	else if (specialNum == 61) str = "ÇﬂÇ™Ç«ÇÁÇ¢Ç‘";
	else if (specialNum == 62) str = "Ç∆Ç≥Ç™Ç¬Ç";
	else if (specialNum == 63) str = "Ç…ÇÒÇ∂Ç·ÇµÇ„Å[Ç∆";
	else if (specialNum == 64) str = "ÇŒÇ»Ç»ÇÌÇ…";
	else if (specialNum == 65) str = "Ç–ÇµÇÂÇ§Ç¨ÇË";
	else if (specialNum == 66) str = "Ç‘ÇÍÅ[Ç«ÇµÇ„Å[Ç∆";
	else if (specialNum == 67) str = "ÇµÇÒÇ≠Ç§Ç¨ÇË";
	else if (specialNum == 68) str = "ÇiÅEÇ∑ÇÈÅ[";
	else if (specialNum == 69) str = "Ç∂Ç≤Ç≠ÇÆÇÈÇ‹";
	else if (specialNum == 70) str = "Ç©Ç¢ÇƒÇÒÇ†ÇΩÇ¡Ç≠";
	else if (specialNum == 71) str = "Ç∑Å[ÇœÅ[Ç∞ÇÒÇ±Ç¬";
	else if (specialNum == 72) str = "Ç”ÇÒÇ«Ç§ÇrÇo";
	else if (specialNum == 73) str = "ÇæÇ¢ÇµÇ·ÇËÇÒ";
	else if (specialNum == 74) str = "ÇmÇxÇ´Ç¡Ç≠";
	else if (specialNum == 75) str = "Ç∆Ç—Ç§Ç®ÇrÇo";
	else if (specialNum == 76) str = "ÇƒÇÍÇ€Å[Ç∆";
	else if (specialNum == 77) str = "Ç´Ç±Ç§ÇÕ";
	else if (specialNum == 78) str = "ÇÁÇËÇ†Ç¡Ç∆";
	else if (specialNum == 79) str = "ÇeÅEÇµÇ„ÇΩÇ¢Ç»Å[";
	else if (specialNum == 80) str = "Ç≠Ç≥ÇËÇ∑Ç≠ÇËÇ„Å[";
	else if (specialNum == 81) str = "Ç›ÇØÇÒÇ√Ç´";
	else if (specialNum == 82) str = "Ç–Å[Ç∆ÇΩÇ¡Ç≠ÇÈ";
	else if (specialNum == 83) str = "Ç∂Ç·Ç¢Ç†ÇÒÇ∆";
	else if (specialNum == 84) str = "ÇﬂÇƒÇ®Ç†Ç¡ÇœÅ[";
	else if (specialNum == 85) str = "ÇøÇ·Ç‘ÇæÇ¢Ç™Ç¶Çµ";
	else if (specialNum == 86) str = "ÇÕÇÌÇ¢ÇrÇo";
	else if (specialNum == 87) str = "ÇΩÇØÇ‚ÇËÇ¬Ç´";
	else if (specialNum == 88) str = "Ç©Ç¢ÇƒÇÒÇ√Ç´";
	else if (specialNum == 89) str = "Ç‘ÇÊÇ‘ÇÊÇµÇ„Å[Ç∆";
	else if (specialNum == 90) str = "Ç©Ç¡Ç≠ÇÒÇµÇ„Å[Ç∆";
	else if (specialNum == 91) str = "Ç†Ç¡ÇµÇ„Ç≠Ç»Ç∞";
	else if (specialNum == 92) str = "Ç‡Ç∏Ç®Ç∆Çµ";
	else if (specialNum == 93) str = "Ç†Ç∆Ç›Ç¡Ç≠Ç®Ç∆Çµ";
	else if (specialNum == 94) str = "Ç…ÇÒÇ∞ÇÒÇ∑ÇΩÇÒÇ’";
	else if (specialNum == 95) str = "Ç∑ÇÁÇ¢Ç≈Ç°ÇÒÇÆ";
	else if (specialNum == 96) str = "Ç©ÇÒÇ¬Ç§ÇµÇ„Å[Ç∆";
	else if (specialNum == 97) str = "ÇŸÇ¶ÇŸÇ¶ÇµÇ„Å[Ç∆";
	else if (specialNum == 98) str = "ÇÕÇËÇØÅ[ÇÒ";
	else if (specialNum == 99) str = "ÇÁÇ¢Ç∞Ç´Ç©Å[Ç‘";
	else if (specialNum == 100) str = "Ç”ÇüÇÒÇ´Å[Ç´Ç¡Ç≠";
	else if (specialNum == 101) str = "ÇµÇÃÇ—Ç§Çø";
	else if (specialNum == 102) str = "Ç‡ÇÒÇ≤ÇÈÇµÇ„Å[Ç∆";
	else if (specialNum == 103) str = "Ç©Ç»ÇËÇ†ÇµÇ„Å[Ç∆";
	else if (specialNum == 104) str = "Ç“ÇÁÇ…Ç†ÇµÇ„Å[Ç∆";
	else if (specialNum == 105) str = "Ç®Å[ÇªÇÍÇµÇ„Å[Ç∆";
	else if (specialNum == 106) str = "Ç±Ç§Çæ";
	else if (specialNum == 107) str = "ÇŸÇ¡Ç’";
	else if (specialNum == 108) str = "Ç®ÇÒÇªÇ≠Ç»Ç∞";
	else if (specialNum == 109) str = "Ç⁄Ç≈Ç°Ç’ÇÍÇ∑";
	else if (specialNum == 144) str = "Ç»Ç¡Ç¬ÇµÇ„Å[Ç∆";
	else if (specialNum == 145) str = "Ç†Ç¡ÇœÅ[ÇµÇ„Å[Ç∆";
	else if (specialNum == 146) str = "ÇŒÇ≠Ç”Å[ÇµÇ„Å[Ç∆";
	else if (specialNum == 147) str = "ÇµÇÒÇ≠Ç§ÇµÇ„Å[Ç∆";
	else if (specialNum == 148) str = "Ç∫Ç¡Ç∆ÇµÇ„Å[Ç∆";
	else if (specialNum == 149) str = "Ç‚Ç‹ÇæÇÃÇµÇ„Å[Ç∆";
	else if (specialNum == 150) str = "Ç´Ç†Ç¢ÇæÇ‹";
	else if (specialNum == 151) str = "ÇŒÇ≠ÇƒÇÒÇ≠Ç—Ç»Ç∞";
	else if (specialNum == 152) str = "Ç≠Ç—Ç¬Ç©Ç›Ç®Ç∆Çµ";
	else if (specialNum == 153) str = "ÇøÇÂÇ§ÇªÇ¡Ç´Ç„Ç§";
	else if (specialNum == 154) str = "Ç≠ÇµÇ¥ÇµÇµÇ„Å[Ç∆";
	else if (specialNum == 155) str = "Ç´ÇÂÇ§Çæ";
	else if (specialNum == 156) str = "ÇÆÇÁÇ¢Ç«ÇøÇÂÇ¡Ç’";
	else if (specialNum == 157) str = "ÇπÇ®Ç¢Ç∑ÇÿÇµÇ·ÇÈ";
	else if (specialNum == 255) str = "Ç–Ç¡Ç≥Ç¬Ç‹Ç∑ÇΩÅ[";
	else str = "";
	return str;
}


//ïKéEãZÉRÉ}ÉìÉh
string Etc::SpecialCommand(
		int specialNum
	)
{
	string str;
	if (specialNum == 0) str = "Ç`";
	else if (specialNum == 1) str = "Ça";
	else if (specialNum == 2) str = "Ç‘Ç´Ç‡ÇøÅ{Ç`";
	else if (specialNum == 3) str = "Ç±ÇµÇ©ÇØÅ{Ça";
	else if (specialNum == 4) str = "Ç†ÇµÇ¬Ç©Ç›Å{Ç`Ç‹ÇΩÇÕÇa";
	else if (specialNum == 5) str = "ÇæÇ§ÇÒÇ†Ç¢ÇƒÇÃÇ§Ç¶Å{Ç`Ça";
	else if (specialNum == 6) str = "ÇæÇ¡ÇµÇ„Å{Ç∂Ç·ÇÒÇ’";
	else if (specialNum == 7) str = "ÇæÇ¡ÇµÇ„Å{ÇæÇ¡ÇµÇ„";
	else if (specialNum == 8) str = "Ç™Å[Ç«";
	else if (specialNum == 9) str = "Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 10) str = "Ç‘Ç´Ç‡ÇøÅ{ÇæÇ¡ÇµÇ„Å{Ça";
	else if (specialNum == 11) str = "Å´Å´";
	else if (specialNum == 12) str = "Ç–Ç∆Ç‡ÇøÅ{Å´Å´";
	else if (specialNum == 13) str = "Ç–Ç∆Ç‡ÇøÅ{Ça";
	else if (specialNum == 14) str = "Ç∂Ç·ÇÒÇ’Å{Ç`";
	else if (specialNum == 15) str = "Ç`";
	else if (specialNum == 16) str = "Ça";
	else if (specialNum == 17) str = "ÇæÇ¡ÇµÇ„Å{Ç∂Ç·ÇÒÇ’";
	else if (specialNum == 18) str = "ÇæÇ¡ÇµÇ„Å{Ç`";
	else if (specialNum == 19) str = "Ç«Ç∑Ç‡ÇøÅ{Å´Å´";
	else if (specialNum == 20) str = "ÇæÇ¡ÇµÇ„Å{Ça";
	else if (specialNum == 21) str = "Ç†ÇµÇ¬Ç©Ç›Å{Å™Å™";
	else if (specialNum == 22) str = "Ç∂Ç·ÇÒÇ’Å{Ç`ÇaÅ´";
	else if (specialNum == 23) str = "Ç©Ç™Ç›Å{Å™Å™";
	else if (specialNum == 24) str = "Å™Å™";
	else if (specialNum == 25) str = "ÇøÇ·Ç≠ÇøÅ{Ç`";
	else if (specialNum == 26) str = "ÇøÇ·Ç≠ÇøÅ{Ça";
	else if (specialNum == 27) str = "ÇøÇ·Ç≠ÇøÅ{Ç`";
	else if (specialNum == 28) str = "Ç»Ç»ÇﬂÇ∂Ç·ÇÒÇ’Å{Ç`";
	else if (specialNum == 29) str = "ÇøÇ·Ç≠ÇøÅ{Ça";
	else if (specialNum == 30) str = "ÇøÇ·Ç≠ÇøÅ{Ç`";
	else if (specialNum == 31) str = "Ç«Ç∑Ç‡ÇøÅ{Å™Å™";
	else if (specialNum == 32) str = "ÇøÇ·Ç≠ÇøÅ{Ça";
	else if (specialNum == 33) str = "Ç†ÇµÇ¬Ç©Ç›Å{Ça";
	else if (specialNum == 34) str = "Ç`";
	else if (specialNum == 35) str = "Ç≠Ç≥ÇËÇ‡ÇøÅ{Å´Å´";
	else if (specialNum == 36) str = "Ç»Ç™Ç`";
	else if (specialNum == 37) str = "Ç‘Ç´Ç‡ÇøÅ{ÇæÇ¡ÇµÇ„Å{Ça";
	else if (specialNum == 38) str = "ÇæÇ¡ÇµÇ„Å{Å´Å´";
	else if (specialNum == 39) str = "Ç»Ç™Ç`";
	else if (specialNum == 40) str = "ÇøÇ·Ç≠ÇøÅ{Ça";
	else if (specialNum == 41) str = "Ç«Ç∑Ç‡ÇøÅ{Ç`";
	else if (specialNum == 42) str = "Ç‘Ç´Ç‡ÇøÅ{Ç»Ç™Ç`";
	else if (specialNum == 43) str = "Ç–Ç∆Ç‡ÇøÅ{Å™Å™";
	else if (specialNum == 44) str = "Ç‘Ç´Ç‡ÇøÅ{Ç™Å[Ç«";
	else if (specialNum == 45) str = "Ç–Ç∆Ç‡ÇøÅ{Ç∂Ç·ÇÒÇ’Å{Å™Å™";
	else if (specialNum == 46) str = "Ç∑Ç¢ÇøÇÂÇ≠Ç∂Ç·ÇÒÇ’Å{Ç`";
	else if (specialNum == 47) str = "Ç∂Ç·ÇÒÇ’Å{Ç`";
	else if (specialNum == 48) str = "Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 49) str = "ÇæÇ¡ÇµÇ„Ç∂Ç·ÇÒÇ’Å{Å©Ç‹ÇΩÇÕÅ®Å{Ça";
	else if (specialNum == 50) str = "ÇæÇ¡ÇµÇ„Ç∂Ç·ÇÒÇ’Å{Å´";
	else if (specialNum == 51) str = "Ç™Å[Ç«";
	else if (specialNum == 52) str = "ÇæÇ¡ÇµÇ„Å{Ç`";
	else if (specialNum == 53) str = "Ç†ÇµÇ¬Ç©Ç›Å{Ç`";
	else if (specialNum == 54) str = "Ç∂Ç·ÇÒÇ’Å{Ç`";
	else if (specialNum == 55) str = "Ç∂Ç·ÇÒÇ’";
	else if (specialNum == 56) str = "ÇæÇ¡ÇµÇ„Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 57) str = "ÇæÇ¡ÇµÇ„Å{Ça";
	else if (specialNum == 58) str = "Ç‘Ç´Ç‡ÇøÅ{ÇæÇ¡ÇµÇ„Å{Å´Å´";
	else if (specialNum == 59) str = "Ç∂Ç·ÇÒÇ’";
	else if (specialNum == 60) str = "Å©Ç‹ÇΩÇÕÅ®Å{Ç`";
	else if (specialNum == 61) str = "Ç‘Ç´Ç‡ÇøÅ{ÇæÇ¡ÇµÇ„Å{Ça";
	else if (specialNum == 62) str = "Ç‘Ç´Ç‡ÇøÅ{Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 63) str = "Ç‘Ç´Ç‡ÇøÅ{Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 64) str = "Ç‘Ç´Ç‡ÇøÅ{ÇæÇ¡ÇµÇ„Å{Ça";
	else if (specialNum == 65) str = "Ç«Ç∑Ç‡ÇøÅ{ÇæÇ¡ÇµÇ„Å{Ç`";
	else if (specialNum == 66) str = "Ç‘Ç´Ç‡ÇøÅ{ÇøÇ·Ç≠ÇøÅ{Ça";
	else if (specialNum == 67) str = "Ç«Ç∑Ç‡ÇøÅ{Ç∂Ç·ÇÒÇ’Å{Ç`";
	else if (specialNum == 68) str = "ÇæÇ¡ÇµÇ„Å{Ç`";
	else if (specialNum == 69) str = "Ç–Ç∆Ç‡ÇøÅ{Ça";
	else if (specialNum == 70) str = "Ç∂Ç·ÇÒÇ’Å{Å´Å´";
	else if (specialNum == 71) str = "Ç∂Ç·ÇÒÇ’Å{Ç`";
	else if (specialNum == 72) str = "Ç≠Ç≥ÇËÇ‡ÇøÅ{ÇæÇ¡ÇµÇ„Å{Ç`";
	else if (specialNum == 73) str = "Ç∂Ç·ÇÒÇ’Å{Ç`";
	else if (specialNum == 74) str = "ÇøÇ·Ç≠ÇøÅ{Ç`";
	else if (specialNum == 75) str = "Ç∂Ç·ÇÒÇ’Å{Ç`";
	else if (specialNum == 76) str = "ÇøÇ·Ç≠ÇøÅ{Ça";
	else if (specialNum == 77) str = "ÇæÇ¡ÇµÇ„Å{Ç`";
	else if (specialNum == 78) str = "ÇæÇ¡ÇµÇ„Å{Ç`";
	else if (specialNum == 79) str = "ÇæÇ¡ÇµÇ„Å{Ça";
	else if (specialNum == 80) str = "Ç≠Ç≥ÇËÇ‡ÇøÅ{Ç∂Ç·ÇÒÇ’Å{Ç`";
	else if (specialNum == 81) str = "Ç`";
	else if (specialNum == 82) str = "ÇæÇ¡ÇµÇ„Å{Ç`";
	else if (specialNum == 83) str = "Ç‘Ç´Ç‡ÇøÅ{ÇæÇ¡ÇµÇ„Å{Ça";
	else if (specialNum == 84) str = "ÇøÇ·Ç≠ÇøÅ{Ça";
	else if (specialNum == 85) str = "Ç`";
	else if (specialNum == 86) str = "ÇøÇ·Ç≠ÇøÅ{Ça";
	else if (specialNum == 87) str = "Ç‚ÇËÇ‡ÇøÅ{Ç∂Ç·ÇÒÇ’Å{Ç`";
	else if (specialNum == 88) str = "Ç‘Ç´Ç‡ÇøÅ{ÇøÇ·Ç≠ÇøÅ{Ç`";
	else if (specialNum == 89) str = "Ç‘Ç´Ç‡ÇøÅ{Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 90) str = "Ç‘Ç´Ç‡ÇøÅ{ÇæÇ¡ÇµÇ„Å{Ça";
	else if (specialNum == 91) str = "Ç‘Ç´Ç‡ÇøÅ{Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 92) str = "Ç‘Ç´Ç‡ÇøÅ{Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 93) str = "Ç–Ç∆Ç‡ÇøÅ{Ç∂Ç·ÇÒÇ’Å{Ç`";
	else if (specialNum == 94) str = "Ç†ÇµÇ¬Ç©Ç›Å{Ç∂Ç·ÇÒÇ’Å{Ç`";
	else if (specialNum == 95) str = "Ça";
	else if (specialNum == 96) str = "Ç‘Ç´Ç‡ÇøÅ{ÇæÇ¡ÇµÇ„Å{Ça";
	else if (specialNum == 97) str = "Ç‘Ç´Ç‡ÇøÅ{Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 98) str = "ÇæÇ¡ÇµÇ„Å{Å™Å™";
	else if (specialNum == 99) str = "Ç‘Ç´Ç‡ÇøÅ{Ça";
	else if (specialNum == 100) str = "Ç»Ç™Ça";
	else if (specialNum == 101) str = "Ç‘Ç´Ç‡ÇøÅ{ÇæÇ¡ÇµÇ„Å{Ç`";
	else if (specialNum == 102) str = "Ç‘Ç´Ç‡ÇøÅ{Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 103) str = "Ç‘Ç´Ç‡ÇøÅ{Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 104) str = "Ç‘Ç´Ç‡ÇøÅ{Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 105) str = "Ç‘Ç´Ç‡ÇøÅ{Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 106) str = "Ç‘Ç´Ç‡ÇøÅ{Å©Ç‹ÇΩÇÕÅ®Å{Ç`";
	else if (specialNum == 107) str = "Ç‘Ç´Ç‡ÇøÅ{Å©Ç‹ÇΩÇÕÅ®Å{Ça";
	else if (specialNum == 108) str = "ÇæÇ¡ÇµÇ„Ç±Ç§Ç∞Ç´ÇÇ™Å[Ç«";
	else if (specialNum == 109) str = "Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 144) str = "Ç‘Ç´Ç‡ÇøÅ{Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 145) str = "Ç‘Ç´Ç‡ÇøÅ{ÇæÇ¡ÇµÇ„Å{Ça";
	else if (specialNum == 146) str = "Ç‘Ç´Ç‡ÇøÅ{ÇæÇ¡ÇµÇ„Å{Ça";
	else if (specialNum == 147) str = "Ç‘Ç´Ç‡ÇøÅ{Ç∂Ç·ÇÒÇ’Ç‹ÇΩÇÕÇæÇ¡ÇµÇ„Å{Ça";
	else if (specialNum == 148) str = "Ç‘Ç´Ç‡ÇøÅ{ÇæÇ¡ÇµÇ„Å{Ça";
	else if (specialNum == 149) str = "Ç‘Ç´Ç‡ÇøÅ{ÇæÇ¡ÇµÇ„Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 150) str = "Ç‘Ç´Ç‡ÇøÅ{Ç»Ç™Ça";
	else if (specialNum == 151) str = "Ç±ÇµÇ©ÇØÅ{Ç∂Ç·ÇÒÇ’Å{Ça";
	else if (specialNum == 152) str = "Ç–Ç∆Ç‡ÇøÅ{ÇæÇ¡ÇµÇ„Å{Ç`";
	else if (specialNum == 153) str = "Ç‘Ç´Ç‡ÇøÅ{ÇΩÇøÇ«Ç‹ÇËÅ{Ça";
	else if (specialNum == 154) str = "Ç‘Ç´Ç‡ÇøÅ{ÇæÇ¡ÇµÇ„Å{Ça";
	else if (specialNum == 155) str = "Ç‘Ç´Ç‡ÇøÅ{Ç`Ç`";
	else if (specialNum == 156) str = "Ç∂Ç·ÇÒÇ’Å{Å™Å™";
	else if (specialNum == 157) str = "ÇaÇa";
	else str = "";
	return str;
}

//ÉLÅ[ÇÃï∂éöïœä∑
string Etc::KeyString(int keyNum, byte state)
{
	if (state == 0){		//ÉfÉoÉCÉX
		if (keyNum == -1) return "ÇjÇa";
		else if (keyNum == 0) return "ÇiÇP";
		else if (keyNum == 1) return "ÇiÇQ";
		else if (keyNum == 2) return "ÇiÇR";
		else if (keyNum == 3) return "ÇiÇS";
		else if (keyNum == 4) return "ÇiÇT";
		else if (keyNum == 5) return "ÇiÇU";
		else if (keyNum == 6) return "ÇiÇV";
		else if (keyNum == 7) return "ÇiÇW";
	}else if (state == 1){		//ÉWÉáÉCÉXÉeÉBÉbÉN
		if (keyNum == -1) return "Å@Å™";
		else if (keyNum == -2) return "Å@Å´";
		else if (keyNum == -3) return "Å@Å©";
		else if (keyNum == -4) return "Å@Å®";
		else if (keyNum == 0) return "Å@ÇO";
		else if (keyNum == 1) return "Å@ÇP";
		else if (keyNum == 2) return "Å@ÇQ";
		else if (keyNum == 3) return "Å@ÇR";
		else if (keyNum == 4) return "Å@ÇS";
		else if (keyNum == 5) return "Å@ÇT";
		else if (keyNum == 6) return "Å@ÇU";
		else if (keyNum == 7) return "Å@ÇV";
		else if (keyNum == 8) return "Å@ÇW";
		else if (keyNum == 9) return "Å@ÇX";
		else if (keyNum == 10) return "ÇPÇO";
		else if (keyNum == 11) return "ÇPÇP";
		else if (keyNum == 12) return "ÇPÇQ";
		else if (keyNum == 13) return "ÇPÇR";
		else if (keyNum == 14) return "ÇPÇS";
	}else if (state == 2){		//ÉLÅ[É{Å[Éh
		if (keyNum == 1) return "ÇdÇr";
		else if (keyNum == 2) return "Å@ÇP";
		else if (keyNum == 3) return "Å@ÇQ";
		else if (keyNum == 4) return "Å@ÇR";
		else if (keyNum == 5) return "Å@ÇS";
		else if (keyNum == 6) return "Å@ÇT";
		else if (keyNum == 7) return "Å@ÇU";
		else if (keyNum == 8) return "Å@ÇV";
		else if (keyNum == 9) return "Å@ÇW";
		else if (keyNum == 10) return "Å@ÇX";
		else if (keyNum == 11) return "Å@ÇO";
		else if (keyNum == 14) return "ÇaÇr";
		else if (keyNum == 16) return "Å@Çp";
		else if (keyNum == 17) return "Å@Çv";
		else if (keyNum == 18) return "Å@Çd";
		else if (keyNum == 19) return "Å@Çq";
		else if (keyNum == 20) return "Å@Çs";
		else if (keyNum == 21) return "Å@Çx";
		else if (keyNum == 22) return "Å@Çt";
		else if (keyNum == 23) return "Å@Çh";
		else if (keyNum == 24) return "Å@Çn";
		else if (keyNum == 25) return "Å@Ço";
		else if (keyNum == 28) return "ÇdÇm";
		else if (keyNum == 29) return "ÇkÇb";
		else if (keyNum == 30) return "Å@Ç`";
		else if (keyNum == 31) return "Å@Çr";
		else if (keyNum == 32) return "Å@Çc";
		else if (keyNum == 33) return "Å@Çe";
		else if (keyNum == 34) return "Å@Çf";
		else if (keyNum == 35) return "Å@Çg";
		else if (keyNum == 36) return "Å@Çi";
		else if (keyNum == 37) return "Å@Çj";
		else if (keyNum == 38) return "Å@Çk";
		else if (keyNum == 42) return "ÇkÇr";
		else if (keyNum == 44) return "Å@Çy";
		else if (keyNum == 45) return "Å@Çw";
		else if (keyNum == 46) return "Å@Çb";
		else if (keyNum == 47) return "Å@Çu";
		else if (keyNum == 48) return "Å@Ça";
		else if (keyNum == 49) return "Å@Çm";
		else if (keyNum == 50) return "Å@Çl";
		else if (keyNum == 51) return "Å@ÅC";
		else if (keyNum == 52) return "Å@ÅD";
		else if (keyNum == 53) return "Å@Å^";
		else if (keyNum == 54) return "ÇqÇr";
		else if (keyNum == 57) return "ÇrÇo";
		else if (keyNum == 58) return "ÇbÇ`";
		else if (keyNum == 59) return "ÇeÇP";
		else if (keyNum == 60) return "ÇeÇQ";
		else if (keyNum == 61) return "ÇeÇR";
		else if (keyNum == 62) return "ÇeÇS";
		else if (keyNum == 63) return "ÇeÇT";
		else if (keyNum == 64) return "ÇeÇU";
		else if (keyNum == 65) return "ÇeÇV";
		else if (keyNum == 66) return "ÇeÇW";
		else if (keyNum == 67) return "ÇeÇX";
		else if (keyNum == 68) return "ÇPÇO";
		else if (keyNum == 69) return "ÇmÇk";
		else if (keyNum == 70) return "ÇrÇk";
		else if (keyNum == 71) return "ÇmÇV";
		else if (keyNum == 72) return "ÇmÇW";
		else if (keyNum == 73) return "ÇmÇX";
		else if (keyNum == 74) return "ÇmÅ[";
		else if (keyNum == 75) return "ÇmÇS";
		else if (keyNum == 76) return "ÇmÇT";
		else if (keyNum == 77) return "ÇmÇU";
		else if (keyNum == 78) return "ÇmÅ{";
		else if (keyNum == 79) return "ÇmÇP";
		else if (keyNum == 80) return "ÇmÇQ";
		else if (keyNum == 81) return "ÇmÇR";
		else if (keyNum == 82) return "ÇmÇO";
		else if (keyNum == 83) return "ÇmÅD";
		else if (keyNum == 87) return "ÇPÇP";
		else if (keyNum == 88) return "ÇPÇQ";
		else if (keyNum == 112) return "Ç©Ç»";
		else if (keyNum == 121) return "ÇbÇn";
		else if (keyNum == 123) return "ÇmÇb";
		else if (keyNum == 125) return "ÇxÇd";
		else if (keyNum == 145) return "Å@co";
		else if (keyNum == 156) return "ÇmÇd";
		else if (keyNum == 157) return "ÇqÇb";
		else if (keyNum == 199) return "ÇgÇl";
		else if (keyNum == 200) return "Å@Å™";
		else if (keyNum == 201) return "ÇoÇt";
		else if (keyNum == 203) return "Å@Å©";
		else if (keyNum == 205) return "Å@Å®";
		else if (keyNum == 207) return "ÇdÇc";
		else if (keyNum == 208) return "Å@Å´";
		else if (keyNum == 209) return "ÇoÇc";
		else if (keyNum == 210) return "ÇhÇr";
		else if (keyNum == 211) return "ÇcÇk";
		else if (keyNum == 219) return "ÇkÇv";
		else if (keyNum == 220) return "ÇqÇv";
		else if (keyNum == 221) return "Ç`Ço";
	}
	return "";
}


//====================================================================
//			Keyinput ÉNÉâÉXÇÃé¿ëï
//====================================================================
Keyinput::Keyinput(int JoystickCount)
{
	this->JoystickCount = JoystickCount;
/*	kbLeft = 0;		kbLeftPush = false;		kbLeftPull = false;
	kbRight = 0;	kbRightPush = false;	kbRightPull = false;
	kbUp = 0;		kbUpPush = false;		kbUpPull = false;
	kbDown = 0;		kbDownPush = false;		kbDownPull = false;
	kbA = 0;		kbAPush = false;		kbAPull = false;
	kbS = 0;		kbSPush = false;		kbSPull = false;
	kbW = 0;		kbWPush = false;		kbWPull = false;
	kbZ = 0;		kbZPush = false;		kbZPull = false;
	kbF = 0;		kbFPush = false;		kbFPull = false;
	kbG = 0;		kbGPush = false;		kbGPull = false;
	kbK = 0;		kbKPush = false;		kbKPull = false;
	kbL = 0;		kbLPush = false;		kbLPull = false;
	kbF1 = 0;		kbF1Push = false;		kbF1Pull = false;
	kbF2 = 0;		kbF2Push = false;		kbF2Pull = false;
	kbF3 = 0;		kbF3Push = false;		kbF3Pull = false;
	kbF4 = 0;		kbF4Push = false;		kbF4Pull = false;
	kbF5 = 0;		kbF5Push = false;		kbF5Pull = false;
	kbF6 = 0;		kbF6Push = false;		kbF6Pull = false;
	kbF7 = 0;		kbF7Push = false;		kbF7Pull = false;
*/	for (int i = 0;i < 256;i++){
		kb.push_back(0);
	}
	for (int i = 0;i < 256;i++){
		kbPush.push_back(0);
	}
	for (int i = 0;i < 256;i++){
		kbPull.push_back(0);
	}
	jbLeft = new int[JoystickCount];		jbLeftPush = new bool[JoystickCount];		jbLeftPull = new bool[JoystickCount];
	jbRight = new int[JoystickCount];		jbRightPush = new bool[JoystickCount];		jbRightPull = new bool[JoystickCount];
	jbUp = new int[JoystickCount];			jbUpPush = new bool[JoystickCount];		jbUpPull = new bool[JoystickCount];
	jbDown = new int[JoystickCount];		jbDownPush = new bool[JoystickCount];		jbDownPull = new bool[JoystickCount];
	jbB0 = new int[JoystickCount];		jbB0Push = new bool[JoystickCount];		jbB0Pull = new bool[JoystickCount];
	jbB1 = new int[JoystickCount];		jbB1Push = new bool[JoystickCount];		jbB1Pull = new bool[JoystickCount];
	jbB2 = new int[JoystickCount];		jbB2Push = new bool[JoystickCount];		jbB2Pull = new bool[JoystickCount];
	jbB3 = new int[JoystickCount];		jbB3Push = new bool[JoystickCount];		jbB3Pull = new bool[JoystickCount];
	jbB4 = new int[JoystickCount];		jbB4Push = new bool[JoystickCount];		jbB4Pull = new bool[JoystickCount];
	jbB5 = new int[JoystickCount];		jbB5Push = new bool[JoystickCount];		jbB5Pull = new bool[JoystickCount];
	jbB6 = new int[JoystickCount];		jbB6Push = new bool[JoystickCount];		jbB6Pull = new bool[JoystickCount];
	jbB7 = new int[JoystickCount];		jbB7Push = new bool[JoystickCount];		jbB7Pull = new bool[JoystickCount];
	jbB8 = new int[JoystickCount];		jbB8Push = new bool[JoystickCount];		jbB8Pull = new bool[JoystickCount];
	jbB9 = new int[JoystickCount];		jbB9Push = new bool[JoystickCount];		jbB9Pull = new bool[JoystickCount];
	jbB10 = new int[JoystickCount];		jbB10Push = new bool[JoystickCount];	jbB10Pull = new bool[JoystickCount];
	jbB11 = new int[JoystickCount];		jbB11Push = new bool[JoystickCount];	jbB11Pull = new bool[JoystickCount];
	jbB12 = new int[JoystickCount];		jbB12Push = new bool[JoystickCount];	jbB12Pull = new bool[JoystickCount];
	jbB13 = new int[JoystickCount];		jbB13Push = new bool[JoystickCount];	jbB13Pull = new bool[JoystickCount];
	jbB14 = new int[JoystickCount];		jbB14Push = new bool[JoystickCount];	jbB14Pull = new bool[JoystickCount];
	jbB15 = new int[JoystickCount];		jbB15Push = new bool[JoystickCount];	jbB15Pull = new bool[JoystickCount];
	for (int i = 0;i < JoystickCount;i++){
		jbLeft[i] = 0;		jbLeftPush[i] = false;		jbLeftPull[i] = false;
		jbRight[i] = 0;		jbRightPush[i] = false;		jbRightPull[i] = false;
		jbUp[i] = 0;		jbUpPush[i] = false;		jbUpPull[i] = false;
		jbDown[i] = 0;		jbDownPush[i] = false;		jbDownPull[i] = false;
		jbB0[i] = 0;		jbB0Push[i] = false;		jbB0Pull[i] = false;
		jbB1[i] = 0;		jbB1Push[i] = false;		jbB1Pull[i] = false;
		jbB2[i] = 0;		jbB2Push[i] = false;		jbB2Pull[i] = false;
		jbB3[i] = 0;		jbB3Push[i] = false;		jbB3Pull[i] = false;
		jbB4[i] = 0;		jbB4Push[i] = false;		jbB4Pull[i] = false;
		jbB5[i] = 0;		jbB5Push[i] = false;		jbB5Pull[i] = false;
		jbB6[i] = 0;		jbB6Push[i] = false;		jbB6Pull[i] = false;
		jbB7[i] = 0;		jbB7Push[i] = false;		jbB7Pull[i] = false;
		jbB8[i] = 0;		jbB8Push[i] = false;		jbB8Pull[i] = false;
		jbB9[i] = 0;		jbB9Push[i] = false;		jbB9Pull[i] = false;
		jbB10[i] = 0;		jbB10Push[i] = false;		jbB10Pull[i] = false;
		jbB11[i] = 0;		jbB11Push[i] = false;		jbB11Pull[i] = false;
		jbB12[i] = 0;		jbB12Push[i] = false;		jbB12Pull[i] = false;
		jbB13[i] = 0;		jbB13Push[i] = false;		jbB13Pull[i] = false;
		jbB14[i] = 0;		jbB14Push[i] = false;		jbB14Pull[i] = false;
		jbB15[i] = 0;		jbB15Push[i] = false;		jbB15Pull[i] = false;
	}
}

void Keyinput::keyCheck(string keyName, int i)
{
	int *key;
	bool *keyPush;
	bool *keyPull;
	if (keyName.compare("J_LEFT") == 0){
		key = jbLeft + i;
		keyPush = jbLeftPush + i;
		keyPull = jbLeftPull + i;
	}else if (keyName.compare("J_RIGHT") == 0){
		key = jbRight + i;
		keyPush = jbRightPush + i;
		keyPull = jbRightPull + i;
	}else if (keyName.compare("J_UP") == 0){
		key = jbUp + i;
		keyPush = jbUpPush + i;
		keyPull = jbUpPull + i;
	}else if (keyName.compare("J_DOWN") == 0){
		key = jbDown + i;
		keyPush = jbDownPush + i;
		keyPull = jbDownPull + i;
	}else if (keyName.compare("J_B0") == 0){
		key = jbB0 + i;
		keyPush = jbB0Push + i;
		keyPull = jbB0Pull + i;
	}else if (keyName.compare("J_B1") == 0){
		key = jbB1 + i;
		keyPush = jbB1Push + i;
		keyPull = jbB1Pull + i;
	}else if (keyName.compare("J_B2") == 0){
		key = jbB2 + i;
		keyPush = jbB2Push + i;
		keyPull = jbB2Pull + i;
	}else if (keyName.compare("J_B3") == 0){
		key = jbB3 + i;
		keyPush = jbB3Push + i;
		keyPull = jbB3Pull + i;
	}else if (keyName.compare("J_B4") == 0){
		key = jbB4 + i;
		keyPush = jbB4Push + i;
		keyPull = jbB4Pull + i;
	}else if (keyName.compare("J_B5") == 0){
		key = jbB5 + i;
		keyPush = jbB5Push + i;
		keyPull = jbB5Pull + i;
	}else if (keyName.compare("J_B6") == 0){
		key = jbB6 + i;
		keyPush = jbB6Push + i;
		keyPull = jbB6Pull + i;
	}else if (keyName.compare("J_B7") == 0){
		key = jbB7 + i;
		keyPush = jbB7Push + i;
		keyPull = jbB7Pull + i;
	}else if (keyName.compare("J_B8") == 0){
		key = jbB8 + i;
		keyPush = jbB8Push + i;
		keyPull = jbB8Pull + i;
	}else if (keyName.compare("J_B9") == 0){
		key = jbB9 + i;
		keyPush = jbB9Push + i;
		keyPull = jbB9Pull + i;
	}else if (keyName.compare("J_B10") == 0){
		key = jbB10 + i;
		keyPush = jbB10Push + i;
		keyPull = jbB10Pull + i;
	}else if (keyName.compare("J_B11") == 0){
		key = jbB11 + i;
		keyPush = jbB11Push + i;
		keyPull = jbB11Pull + i;
	}else if (keyName.compare("J_B12") == 0){
		key = jbB12 + i;
		keyPush = jbB12Push + i;
		keyPull = jbB12Pull + i;
	}else if (keyName.compare("J_B13") == 0){
		key = jbB13 + i;
		keyPush = jbB13Push + i;
		keyPull = jbB13Pull + i;
	}else if (keyName.compare("J_B14") == 0){
		key = jbB14 + i;
		keyPush = jbB14Push + i;
		keyPull = jbB14Pull + i;
	}else if (keyName.compare("J_B15") == 0){
		key = jbB15 + i;
		keyPush = jbB15Push + i;
		keyPull = jbB15Pull + i;
	}
	if (!*key){
		*key = 1;
		*keyPush = true;
	}else{
		*key = 0;
		*keyPull = true;
	}
}
void Keyinput::keyCheck(string keyName)
{
	keyCheck(keyName, 0);
}
void Keyinput::keyCheck(int keyNum)
{
	if (kb[keyNum] == 0){
		kb[keyNum] = 1;
		kbPush[keyNum] = true;
	}else{
		kb[keyNum] = 0;
		kbPull[keyNum] = true;
	}
}

void Keyinput::keyClear()
{
/*	kbLeftPush = false;		kbLeftPull = false;
	kbRightPush = false;	kbRightPull = false;
	kbUpPush = false;		kbUpPull = false;
	kbDownPush = false;		kbDownPull = false;
	kbAPush = false;		kbAPull = false;
	kbSPush = false;		kbSPull = false;
	kbWPush = false;		kbWPull = false;
	kbZPush = false;		kbZPull = false;
	kbFPush = false;		kbFPull = false;
	kbGPush = false;		kbGPull = false;
	kbKPush = false;		kbKPull = false;
	kbLPush = false;		kbLPull = false;
	kbF1Push = false;		kbF1Pull = false;
	kbF2Push = false;		kbF2Pull = false;
	kbF3Push = false;		kbF3Pull = false;
	kbF4Push = false;		kbF4Pull = false;
	kbF5Push = false;		kbF5Pull = false;
	kbF6Push = false;		kbF6Pull = false;
	kbF7Push = false;		kbF7Pull = false;
	kbF8Push = false;		kbF8Pull = false;
	kbF9Push = false;		kbF9Pull = false;
	kbF10Push = false;		kbF10Pull = false;
	kbF11Push = false;		kbF11Pull = false;
	kbF12Push = false;		kbF12Pull = false;
*/	for (int i = 0;i < kbPush.size();i++){
		kbPush[i] = false;
	}
	for (int i = 0;i < kbPull.size();i++){
		kbPull[i] = false;
	}
	for (int i = 0;i < JoystickCount;i++){
		jbLeftPush[i] = false;		jbLeftPull[i] = false;
		jbRightPush[i] = false;		jbRightPull[i] = false;
		jbUpPush[i] = false;		jbUpPull[i] = false;
		jbDownPush[i] = false;		jbDownPull[i] = false;
		jbB0Push[i] = false;		jbB0Pull[i] = false;
		jbB1Push[i] = false;		jbB1Pull[i] = false;
		jbB2Push[i] = false;		jbB2Pull[i] = false;
		jbB3Push[i] = false;		jbB3Pull[i] = false;
		jbB4Push[i] = false;		jbB4Pull[i] = false;
		jbB5Push[i] = false;		jbB5Pull[i] = false;
		jbB6Push[i] = false;		jbB6Pull[i] = false;
		jbB7Push[i] = false;		jbB7Pull[i] = false;
		jbB8Push[i] = false;		jbB8Pull[i] = false;
		jbB9Push[i] = false;		jbB9Pull[i] = false;
		jbB10Push[i] = false;		jbB10Pull[i] = false;
		jbB11Push[i] = false;		jbB11Pull[i] = false;
		jbB12Push[i] = false;		jbB12Pull[i] = false;
		jbB13Push[i] = false;		jbB13Pull[i] = false;
		jbB14Push[i] = false;		jbB14Pull[i] = false;
		jbB15Push[i] = false;		jbB15Pull[i] = false;
	}
}

//====================================================================
