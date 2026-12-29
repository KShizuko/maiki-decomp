#include "stdafx.h"
#include "MyShell.h"
#include "DlgMain.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgMain>::value, "");
static_assert(std::is_polymorphic<CDlgMainProxy>::value && std::is_base_of<IDlgProxy, CDlgMainProxy>::value && std::is_base_of<IDlgProxy, CDlgProxy<CDlgTrade> >::value, "");
static_assert(std::is_polymorphic<CDlgMain>::value, "");
static_assert(CDlgMain::IDD == 130, "");
static_assert(IDC_MAIN_XP == 1018 && IDC_MAIN_MAGIC == 1022 && IDC_MAIN_FACTION == 1024 && IDC_MAIN_MONSTER == 1009 && IDC_MAIN_GOOD == 1007 && IDC_MAIN_SETUP == 1008 && IDC_MAIN_CHAT == 1010 && IDC_MAIN_GROUP == 1011 && IDC_MAIN_FRIEND == 1026, "");
static_assert(MY_PROGRESS_HLEFT == 10 && MY_PROGRESS_HRIGHT == 11, "");
static_assert(sizeof(QUseInfo) == 0x14 && offsetof(QUseInfo, dwType) == 4 && offsetof(QUseInfo, dwData) == 8 && offsetof(QUseInfo, nCell) == 0x0C && offsetof(QUseInfo, nPageCell) == 0x10, "");

static_assert(IDC_MAIN_FORCE == 1025 && IDC_MAIN_FACTION == 1024 && IDC_MAIN_GOODBOX == 1021 && IDC_MAIN_EXP == 1019 && IDC_MAIN_XP == 1018 && IDC_MAIN_MP == 1502 && IDC_MAIN_HP == 1501 && IDC_MAIN_TALK == 1014 && IDC_MAIN_MAP == 1015 && IDC_MAIN_RUN == 1012, "");
static_assert(IDC_MAIN_SCREENMOVE == 1023 && IDC_MAIN_STAND == 1016 && IDC_MAIN_PK == 1013 && IDC_MAIN_QUERY == 1503 && IDC_MAIN_LEVWORD == 1006 && IDC_MAIN_GOOD == 1007 && IDC_MAIN_SETUP == 1008 && IDC_MAIN_ACT == 1009 && IDC_MAIN_CHAT == 1010 && IDC_MAIN_GROUP == 1011 && IDC_MAIN_FRIEND == 1026 && IDC_MAIN_MAGIC == 1022, "");
static_assert(DLG_MAIN == 3 && DLG_QUERY == 4 && DLG_FRIEND == 5 && DLG_QUERY_FACTION == 8 && DLG_QUERY_SKILL == 10 && DLG_NPCBUY == 12 && DLG_TRADE == 14 && DLG_DEPOT == 17 && DLG_IMPROVE == 22 && DLG_NPCFACE == 23 && DLG_EMBED == 24 && DLG_MPCBOOTH == 28 && DLG_NPCBOOTH == 29 && DLG_EFFIGY == 33 && DLG_LAY == 34 && DLG_EXP == 41 && DLG_FUSE == 43, "");
static_assert(ON_MSGDLG_HIDE == 9 && ON_MSGDLG_STATIC == 11 && ON_MAIN_TRADE == 27 && ON_MAIN_SCREENMOVE == 30 && ON_MAIN_NPCEQUIP == 84 && ON_MAIN_EXPDOWN == 90, "");
static_assert(CPlayer::_PLAYER_LIFE == 1 && CPlayer::_PLAYER_CURRENTLIFE == 15, "");
static_assert(MY_PROGRESS_V == 0 && MY_PROGRESS_HLEFT == 10, "");
static_assert(ICON_TYPE_ITEM == 0 && ICON_TYPE_ACTION == 1 && ICON_TYPE_SKILL == 2 && ICON_TYPE_XP == 4 && GRID_ICONQUICK_NUM == 10, "");
static_assert(USERSTATUS_FLY == 0x08000000 && PKMODE_FREE == 0 && PKMODE_MONSTERONLY == 1, "");
static_assert(IDD_DIALOG_LEVWORD == 240 && IDD_DIALOG_MAGIC == 188 && IDD_DIALOG_XP == 189 && IDD_DIALOG_KONGFU == 214 && IDD_DIALOG_TALK == 145 && IDD_DIALOG_QUERY == 131 && IDD_DIALOG_FRIEND == 160 && IDD_DIALOG_INSHELP == 272 && IDD_DIALOG_MPCGOODS == 153 && IDD_DIALOG_TRADE == 137 && IDD_DIALOG_SETUP == 138 && IDD_DIALOG_HOTKEY == 231 && IDD_DIALOG_ACT == 140 && IDD_DIALOG_GROUP == 141 && IDD_DIALOG_BAG == 277 && IDD_DIALOG_NPCBUY == 152 && IDD_DIALOG_DEPOT == 161 && IDD_DIALOG_PK == 191 && IDD_DIALOG_IMPROVE == 211, "");
static_assert(IDD_DIALOG_NPCFACE == 212 && IDD_DIALOG_QUERY_FACTION == 133 && IDD_DIALOG_EMBED == 229 && IDD_DIALOG_EXP == 275 && IDD_DIALOG_FUSE == 278 && IDD_DIALOG_EFFIGY == 241 && IDD_DIALOG_MSGSEND == 232 && IDD_DIALOG_MSGRECEIVE == 238 && IDD_DIALOG_MPCBOOTH == 233 && IDD_DIALOG_NPCBOOTH == 234 && IDD_DIALOG_HAWK == 235 && IDD_DIALOG_CHAT == 139 && IDD_DIALOG_BLACK == 239 && IDD_DIALOG_LAY == 242 && IDD_DIALOG_OTHER == 255 && IDD_DIALOG_NPCEQUIP == 258 && IDD_DIALOG_DICE == 262 && IDD_DIALOG_DICELIST == 267 && IDD_DIALOG_ENEMY == 269, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT_MEMBER(m, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue(offsetof(CDlgMain, m) == o); o += sizeof(T);

TEST_CLASS(ClientDlgMainHeader)
{
public:
    TEST_METHOD(TheHeadSitsWhereTheCtorStoresIt)
    {
        const size_t b = sizeof(CMyDialog);
        Assert::IsTrue(offsetof(CDlgMain, m_bNoMana) == b + 0x00);
        Assert::IsTrue(offsetof(CDlgMain, m_bLevRead) == b + 0x04);
        Assert::IsTrue(offsetof(CDlgMain, m_dwLevReadTime) == b + 0x08);
        Assert::IsTrue(offsetof(CDlgMain, m_nXpShow) == b + 0x0C);
        Assert::IsTrue(offsetof(CDlgMain, m_nXpWidth) == b + 0x10);
        Assert::IsTrue(offsetof(CDlgMain, m_bFactionRead) == b + 0x14);
        Assert::IsTrue(offsetof(CDlgMain, m_bReacord) == b + 0x18);
        Assert::IsTrue(offsetof(CDlgMain, m_btPetFlash) == b + 0x1C);
        Assert::IsTrue(offsetof(CDlgMain, m_btTyroHelp) == b + 0x1D);
        Assert::IsTrue(offsetof(CDlgMain, m_dwData100) == b + 0x20);
        Assert::IsTrue(offsetof(CDlgMain, m_bBagFlash) == b + 0x24);
        Assert::IsTrue(offsetof(CDlgMain, m_btData104) == b + 0x28);
        Assert::IsTrue(offsetof(CDlgMain, m_dwData108) == b + 0x2C);
        Assert::IsTrue(offsetof(CDlgMain, m_dwData80) == b + 0x30);
        Assert::IsTrue(offsetof(CDlgMain, m_DlgPnt) == b + 0x34);
        Assert::IsTrue(offsetof(CDlgMain, m_bItemAct) == b + 0x3C);
        Assert::IsTrue(offsetof(CDlgMain, m_nActAmount) == b + 0x40);
        Assert::IsTrue(offsetof(CDlgMain, m_dwLastActTime) == b + 0x44);
        Assert::IsTrue(offsetof(CDlgMain, m_bXpAct) == b + 0x48);
        Assert::IsTrue(offsetof(CDlgMain, m_dwLastXpTime) == b + 0x4C);
        Assert::IsTrue(offsetof(CDlgMain, m_strOwnerIni) == b + 0x50);
        Assert::IsTrue(sizeof(CDlgMain::m_strOwnerIni) == 0x80);
        Assert::IsTrue(offsetof(CDlgMain, m_bUpHide) == b + 0xD0);
        Assert::IsTrue(offsetof(CDlgMain, m_bLeftHide) == b + 0xD4);
        Assert::IsTrue(offsetof(CDlgMain, m_btLeftPage) == b + 0xD8);
        Assert::IsTrue(offsetof(CDlgMain, m_btRightPage) == b + 0xD9);
        Assert::IsTrue(offsetof(CDlgMain, m_deqQUse) == b + 0xDC);
    }

    TEST_METHOD(TheMembersFollowInTheCtorsOrder)
    {
        size_t o = offsetof(CDlgMain, m_deqQUse) + sizeof(CDlgMain::m_deqQUse);
        MK_NEXT_MEMBER(m_infoXpQUse, QUseInfo)
        MK_NEXT_MEMBER(m_uCurLDlgID, UINT)
        MK_NEXT_MEMBER(m_uCurRDlgID, UINT)
        MK_NEXT_MEMBER(m_uCurMDlgID, UINT)
        MK_NEXT_MEMBER(m_bCreate, BOOL)
        MK_NEXT_MEMBER(m_rcMsg, CRect)
        MK_NEXT_MEMBER(m_DlgEidolonRank, CDlgEidolonRank)
        MK_NEXT_MEMBER(m_DlgMonsterNewTalent, CDlgMonsterNewTalent)
        MK_NEXT_MEMBER(m_DlgMonsterNewLife, CDlgMonsterNewLife)
        MK_NEXT_MEMBER(m_DlgEmotion, CDlgEmotion)
        MK_NEXT_MEMBER(m_DlgAct, CDlgAct)
        MK_NEXT_MEMBER(m_DlgMonsterHeads, CDlgMonsterHeads)
        MK_NEXT_MEMBER(m_DlgCastleTaskBar, CDlgCastleTaskBar)
        MK_NEXT_MEMBER(m_DlgMonsterTalent, CDlgMonsterTalent)
        MK_NEXT_MEMBER(m_DlgAddAucItem, CDlgAddAuction)
        MK_NEXT_MEMBER(m_DlgAucPackage, CDlgAucPackage)
        MK_NEXT_MEMBER(m_DlgBidAuction, CDlgBidAuction)
        MK_NEXT_MEMBER(m_DlgIdentify, CDlgIdentify)
        MK_NEXT_MEMBER(m_DlgNpcEquip, CDlgNpcEquip)
        MK_NEXT_MEMBER(m_DlgMonsterImprove, CDlgMonsterImprove)
        MK_NEXT_MEMBER(m_DlgMonsterEvolve, CDlgMonsterEvolve)
        MK_NEXT_MEMBER(m_DlgMonsterHatch, CDlgMonsterHatch)
        MK_NEXT_MEMBER(m_DlgAnnounceInfo, CDlgTboardDetial)
        MK_NEXT_MEMBER(m_DlgAnnounceList, CDlgTboardList)
        MK_NEXT_MEMBER(m_DlgAnnounceUp, CDlgTeacherBoard)
        MK_NEXT_MEMBER(m_DlgTaskUpItem, CDlgTaskUpItem)
        MK_NEXT_MEMBER(m_DlgPlayerTaskView, CDlgPlayerTaskView)
        MK_NEXT_MEMBER(m_DlgPlayerTaskUp, CDlgPlayerTaskGet)
        MK_NEXT_MEMBER(m_DlgPlayerTaskList, CDlgPlayerTaskList)
        MK_NEXT_MEMBER(m_DlgBigmap, CDlgBigmap)
        MK_NEXT_MEMBER(m_DlgKnightage, CDlgKnightage)
        MK_NEXT_MEMBER(m_DlgMonster, CDlgMonster)
        MK_NEXT_MEMBER(m_DlgXp, CDlgXp)
        MK_NEXT_MEMBER(m_DlgQuery, CDlgQuery)
        MK_NEXT_MEMBER(m_DlgEnemyFriend, CDlgEnemy)
        MK_NEXT_MEMBER(m_DlgMpcGoods, CDlgMpcGoods)
        MK_NEXT_MEMBER(m_DlgTrade, CDlgTrade)
        MK_NEXT_MEMBER(m_DlgSetup, CDlgSetup)
        MK_NEXT_MEMBER(m_DlgGroup, CDlgGroup)
        MK_NEXT_MEMBER(m_DlgTalk, CDlgTalk)
        MK_NEXT_MEMBER(m_DlgNpcBuy, CDlgNpcBuy)
        MK_NEXT_MEMBER(m_DlgDepot, CDlgDepot)
        MK_NEXT_MEMBER(m_DlgAffinity, CDlgAffinity)
        MK_NEXT_MEMBER(m_DlgGodBless, CDlgGodBless)
        MK_NEXT_MEMBER(m_DlgImprove, CDlgImprove)
        MK_NEXT_MEMBER(m_DlgEmbed, CDlgEmbed)
        MK_NEXT_MEMBER(m_DlgGemInlay, CDlgGemInlay)
        MK_NEXT_MEMBER(m_DlgMsgSend, CDlgMsgSend)
        MK_NEXT_MEMBER(m_DlgMsgReceive, CDlgMsgReceive)
        MK_NEXT_MEMBER(m_DlgMpcBooth, CDlgMpcBooth)
        MK_NEXT_MEMBER(m_DlgNpcBooth, CDlgNpcBooth)
        MK_NEXT_MEMBER(m_DlgBoothAdBar, CDlgBoothAdBar)
        MK_NEXT_MEMBER(m_DlgNpcFace, CDlgNpcFace)
        MK_NEXT_MEMBER(m_DlgHawk, CDlgHawk)
        MK_NEXT_MEMBER(m_DlgOther, CDlgOther)
        MK_NEXT_MEMBER(m_DlgDice, CDlgDice)
        MK_NEXT_MEMBER(m_DlgDiceList, CDlgDiceList)
        MK_NEXT_MEMBER(m_DlgInsHelp, CDlgInsHelp)
        MK_NEXT_MEMBER(m_DlgMipmap, CDlgMipmap)
        MK_NEXT_MEMBER(m_DlgMsg, CDlgMsg)
        MK_NEXT_MEMBER(m_DlgHead, CDlgHead)
        MK_NEXT_MEMBER(m_DlgNorMsg, CDlgNorMsg)
        MK_NEXT_MEMBER(m_DlgTaskLog, CDlgTaskLog)
        MK_NEXT_MEMBER(m_DlgTaskInfo, CDlgTaskInfo)
        MK_NEXT_MEMBER(m_DlgNpcHair, CDlgNpcHair)
        MK_NEXT_MEMBER(m_DlgGroupInfo, CDlgGroupInfo)
        MK_NEXT_MEMBER(m_DlgTeamInvite, CDlgTeamInvite)
        MK_NEXT_MEMBER(m_DlgEidolonRequest, CDlgEidolonRequest)
        MK_NEXT_MEMBER(m_DlgEudPurchaseAsk, CDlgEudPurchaseAsk)
        MK_NEXT_MEMBER(m_DlgEidolonRequest2, CDlgEidolonRequest)
        MK_NEXT_MEMBER(m_DlgMercenary, CDlgMercenary)
        MK_NEXT_MEMBER(m_DlgMercenaryMission, CDlgMercenaryMission)
        MK_NEXT_MEMBER(m_DlgChannel, CDlgChannel)
        MK_NEXT_MEMBER(m_DlgSpecialRepair, CDlgSpecialRepair)
        MK_NEXT_MEMBER(m_DlgMarketRepair, CDlgMarketRepair)
        MK_NEXT_MEMBER(m_DlgMonsterMorph, CDlgMonsterMorph)
        MK_NEXT_MEMBER(m_DlgMonsterMorphResult, CDlgMonsterMorphResult)
        MK_NEXT_MEMBER(m_DlgExpBall, CDlgExpBall)
        MK_NEXT_MEMBER(m_DlgMonsterScore, CDlgMonsterScore)
        MK_NEXT_MEMBER(m_DlgMonsterScoreQuality, CDlgMonsterScoreQuality)
        MK_NEXT_MEMBER(m_DlgQueryRolePotency, CDlgQuery_RolePotency)
        MK_NEXT_MEMBER(m_DlgMonsterDrop, CDlgMonsterDrop)
        MK_NEXT_MEMBER(m_DlgMonsterDropStar, CDlgMonsterDropStar)
        MK_NEXT_MEMBER(m_DlgMonsterExpCrystal, CDlgMonsterExpCrystal)
        MK_NEXT_MEMBER(m_DlgMonsterStorage, CDlgMonsterStorage)
        MK_NEXT_MEMBER(m_DlgOfflineExercise, CDlgOfflineExercise)
        MK_NEXT_MEMBER(m_DlgMonsterLuck, CDlgMonsterLuck)
        MK_NEXT_MEMBER(m_DlgSellToken, CDlgSellToken)
        MK_NEXT_MEMBER(m_DlgPigeonQueue, CDlgPigeonQueue)
        MK_NEXT_MEMBER(m_DlgEudSell, CDlgEudSell)
        MK_NEXT_MEMBER(m_DlgEudPurchaseType, CDlgEudPurchaseType)
        MK_NEXT_MEMBER(m_DlgHatchBatch, CDlgHatchBatch)
        MK_NEXT_MEMBER(m_DlgEudPurchaseList, CDlgEudPurchaseList)
        MK_NEXT_MEMBER(m_DlgEudPurchaseEdit, CDlgEudPurchaseEdit)
        MK_NEXT_MEMBER(m_DlgEudPurchase, CDlgEudPurchase)
        MK_NEXT_MEMBER(m_DlgEudPurchasePost, CDlgEudPurchasePost)
        MK_NEXT_MEMBER(m_DlgInvest, CDlgInvest)
        MK_NEXT_MEMBER(m_DlgInvestMoney, CDlgInvestMoney)
        MK_NEXT_MEMBER(m_DlgBoothInfo, CDlgBoothInfo)
        MK_NEXT_MEMBER(m_DlgBoothPurchase, CDlgBoothPurchase)
        MK_NEXT_MEMBER(m_DlgBoothMoney, CDlgBoothMoney)
        MK_NEXT_MEMBER(m_DlgMonsterDropStar2, CDlgMonsterDropStar)
        MK_NEXT_MEMBER(m_DlgMonsterBook, CDlgMonsterBook)
        MK_NEXT_MEMBER(m_TyroHelpMgr, CDlgTyroHelpMgr)
        MK_NEXT_MEMBER(m_DlgTyroHelpGuide, CDlgTyroHelpGuide)
        MK_NEXT_MEMBER(m_DlgGetAward, CDlgGetAward)
        MK_NEXT_MEMBER(m_DlgBillboardAdd, CDlgBillboardAdd)
        MK_NEXT_MEMBER(m_DlgBillboardList, CDlgBillboardList)
        MK_NEXT_MEMBER(m_DlgPigeonQueue2, CDlgPigeonQueue)
        MK_NEXT_MEMBER(m_DlgPigeonQueue3, CDlgPigeonQueue)
        MK_NEXT_MEMBER(m_DlgFamilyNotice, CDlgFamilyNotice)
        MK_NEXT_MEMBER(m_DlgEudBook, CDlgEudBook)
        MK_NEXT_MEMBER(m_DlgPotencyOther, CDlgPotencyOther)
        MK_NEXT_MEMBER(m_DlgPotencyRank, CDlgPotencyRank)
        MK_NEXT_MEMBER(m_DlgVip, CDlgVip)
        MK_NEXT_MEMBER(m_DlgPathFind, CDlgPathFind)
        MK_NEXT_MEMBER(m_DlgStoneShop, CDlgStoneShop)
        MK_NEXT_MEMBER(m_DlgEudWanted, CDlgEudWanted)
        MK_NEXT_MEMBER(m_DlgTrusteeship, CDlgTrusteeship)
        MK_NEXT_MEMBER(m_DlgTrusteeMorph, CDlgTrusteeMorph)
        MK_NEXT_MEMBER(m_DlgEudemonRank, CDlgEudemonRank)
        MK_NEXT_MEMBER(m_DlgPetAnima, CDlgPetAnima)
        MK_NEXT_MEMBER(m_DlgTotemRegister, CDlgTotemRegister)
        MK_NEXT_MEMBER(m_DlgFamilyWar, CDlgFamilyWar)
        MK_NEXT_MEMBER(m_DlgSynAppoint, CDlgSynAppoint)
        MK_NEXT_MEMBER(m_DlgFamilyMaps, CDlgFamilyMaps)
        MK_NEXT_MEMBER(m_DlgFamilyMaps2, CDlgFamilyMaps2)
        MK_NEXT_MEMBER(m_DlgFamilyWarPrize, CDlgFamilyWarPrize)
        MK_NEXT_MEMBER(m_DlgOfferTaxis, CDlgOfferTaxis)
        MK_NEXT_MEMBER(m_DlgContributeRank, CDlgContributeRank)
        MK_NEXT_MEMBER(m_DlgCodeProAward, CDlgCodeProAward)
        MK_NEXT_MEMBER(m_DlgNewsChannel, CDlgNewsChannel)
        MK_NEXT_MEMBER(m_DlgNewsList, CDlgNewsList)
        MK_NEXT_MEMBER(m_DlgBoothReckon, CDlgBoothReckon)
        MK_NEXT_MEMBER(m_DlgNobilityDonate, CDlgNobilityDonate)
        MK_NEXT_MEMBER(m_DlgShopChoose, CDlgShopChoose)
        MK_NEXT_MEMBER(m_DlgNobilityList, CDlgNobilityList)
        MK_NEXT_MEMBER(m_DlgInduct, CDlgInduct)
        MK_NEXT_MEMBER(m_DlgSynColonel, CDlgSynColonel)
        MK_NEXT_MEMBER(m_DlgSynName, CDlgSynName)
        MK_NEXT_MEMBER(m_DlgSynOfficer, CDlgSynOfficer)
        MK_NEXT_MEMBER(m_DlgOfficerDatum, CDlgOfficerDatum)
        MK_NEXT_MEMBER(m_DlgSynPrompt, CDlgSynPrompt)
        MK_NEXT_MEMBER(m_DlgCorpsDonate, CDlgCorpsDonate)
        MK_NEXT_MEMBER(m_DlgContribute, CDlgContribute)
        MK_NEXT_MEMBER(m_DlgCastleScene, CDlgCastleScene)
        MK_NEXT_MEMBER(m_DlgTotemTips, CDlgTotemTips)
        MK_NEXT_MEMBER(m_DlgCorpsDiplomacy, CDlgCorpsDiplomacy)
        MK_NEXT_MEMBER(m_DlgCorpsTotem, CDlgCorpsTotem)
        MK_NEXT_MEMBER(m_DlgEudCheckIn, CDlgEudCheckIn)
        MK_NEXT_MEMBER(m_DlgCorpsTotemDetail, CDlgCorpsTotemDetail)
        MK_NEXT_MEMBER(m_DlgCorpsMemberList, CDlgCorpsMemberList)
        MK_NEXT_MEMBER(m_DlgCorpsRankChart, CDlgCorpsRankChart)
        MK_NEXT_MEMBER(m_DlgRoseRank, CDlgRoseRank)
        MK_NEXT_MEMBER(m_DlgVipInfo, CDlgVipInfo)
        MK_NEXT_MEMBER(m_DlgPetHuanSheng, CDlgPetHuanSheng)
        MK_NEXT_MEMBER(m_DlgCorpsAffiche, CDlgCorpsAffiche)
        MK_NEXT_MEMBER(m_DlgBoothTarget, CDlgBoothTarget)
        MK_NEXT_MEMBER(m_DlgReviveChoice, CDlgReviveChoice)
        MK_NEXT_MEMBER(m_DlgCastleBuild, CDlgCastleBuild)
        MK_NEXT_MEMBER(m_DlgCoatTrade, CDlgCoatTrade)
        MK_NEXT_MEMBER(m_DlgCastleManage, CDlgCastleManage)
        MK_NEXT_MEMBER(m_DlgCastleBuildingList, CDlgCastleBuildingList)
        MK_NEXT_MEMBER(m_DlgLay, CDlgLay)
        MK_NEXT_MEMBER(m_DlgCastleEnter, CDlgCastleEnter)
        MK_NEXT_MEMBER(m_DlgCastleUpgrade, CDlgCastleUpgrade)
        MK_NEXT_MEMBER(m_DlgToDoList, CDlgToDoList)
        MK_NEXT_MEMBER(m_DlgToDoSummary, CDlgToDoSummary)
        MK_NEXT_MEMBER(m_DlgBattleHint, CDlgBattleHint)
        MK_NEXT_MEMBER(m_DlgGetMagicStone, CDlgGetMagicStone)
        MK_NEXT_MEMBER(m_DlgTaskNotice, CDlgTaskNotice)
        MK_NEXT_MEMBER(m_DlgCorpsWar, CDlgCorpsWar)
        MK_NEXT_MEMBER(m_DlgNobilityTop, CDlgNobilityTop)
        MK_NEXT_MEMBER(m_DlgCorpsNotice, CDlgCorpsNotice)
        MK_NEXT_MEMBER(m_DlgFriendShare, CDlgFriendShare)
        MK_NEXT_MEMBER(m_DlgTeleport, CDlgTeleport)
        MK_NEXT_MEMBER(m_DlgTeleportList, CDlgTeleportList)
        MK_NEXT_MEMBER(m_DlgTeleportTimer, CDlgTeleportTimer)
        MK_NEXT_MEMBER(m_DlgTeamPrompt, CDlgTeamPrompt)
        MK_NEXT_MEMBER(m_DlgTeamList, CDlgTeamList)
        MK_NEXT_MEMBER(m_DlgTeamSearch, CDlgTeamSearch)
        MK_NEXT_MEMBER(m_DlgTutor, CDlgTutor)
        MK_NEXT_MEMBER(m_DlgTutor2, CDlgTutor)
        MK_NEXT_MEMBER(m_DlgEudemonRebirth, CDlgEudemonRebirth)
        MK_NEXT_MEMBER(m_DlgCoachConfirm, CDlgCoachConfirm)
        MK_NEXT_MEMBER(m_DlgCoachTip, CDlgCoachTip)
        MK_NEXT_MEMBER(m_DlgEPClaim, CDlgEPClaim)
        MK_NEXT_MEMBER(m_DlgCounsellorTutor, CDlgCounsellorTutor)
        MK_NEXT_MEMBER(m_DlgCounsellor, CDlgCounsellor)
        MK_NEXT_MEMBER(m_DlgCandidate, CDlgCandidate)
        MK_NEXT_MEMBER(m_DlgCodeSubmit, CDlgCodeSubmit)
        MK_NEXT_MEMBER(m_DlgLostStore, CDlgLostStore)
        MK_NEXT_MEMBER(m_DlgReturnClaim, CDlgReturnClaim)
        MK_NEXT_MEMBER(m_DlgRetrieveNotice, CDlgRetrieveNotice)
        MK_NEXT_MEMBER(m_DlgPotencyTips, CDlgPotencyTips)
        MK_NEXT_MEMBER(m_DlgPortalRequire, CDlgPortalRequire)
        MK_NEXT_MEMBER(m_DlgHuanSheng, CDlgHuanSheng)
        MK_NEXT_MEMBER(m_DlgStarBreed, CDlgStarBreed)
        MK_NEXT_MEMBER(m_DlgStarOffer, CDlgStarOffer)
        MK_NEXT_MEMBER(m_DlgIPlandin, CDlgIPlandin)
        MK_NEXT_MEMBER(m_DlgAdEdit, CDlgAdEdit)
        MK_NEXT_MEMBER(m_DlgJanissary, CDlgJanissary)
        MK_NEXT_MEMBER(m_DlgEggExchange, CDlgEggExchange)
        MK_NEXT_MEMBER(m_DlgAdItem, CDlgAdItem)
        MK_NEXT_MEMBER(m_DlgItemLockTip, CDlgItemLockTip)
        MK_NEXT_MEMBER(m_DlgTraderApply, CDlgTraderApply)
        MK_NEXT_MEMBER(m_DlgItemLockList, CDlgItemLockList)
        MK_NEXT_MEMBER(m_DlgFamilyPrize, CDlgFamilyPrize)
        MK_NEXT_MEMBER(m_DlgCardShow, CDlgCardShow)
        MK_NEXT_MEMBER(m_DlgCardList, CDlgCardList)
        MK_NEXT_MEMBER(m_DlgExePeople, CDlgExePeople)
        MK_NEXT_MEMBER(m_DlgExeSkillBook, CDlgExeSkillBook)
        MK_NEXT_MEMBER(m_DlgCorpsAdBid, CDlgCorpsAdBid)
        MK_NEXT_MEMBER(m_DlgCorpsAdAmend, CDlgCorpsAdAmend)
        MK_NEXT_MEMBER(m_DlgCorpsAdIncome, CDlgCorpsAdIncome)
        MK_NEXT_MEMBER(m_DlgEudemonOrb, CDlgEudemonOrb)
        MK_NEXT_MEMBER(m_DlgCorpsAd, CDlgCorpsAd)
        MK_NEXT_MEMBER(m_DlgVipShop, CDlgVipShop)
        MK_NEXT_MEMBER(m_DlgVipLottery, CDlgVipLottery)
        MK_NEXT_MEMBER(m_DlgSeizeEntry, CDlgSeizeEntry)
        MK_NEXT_MEMBER(m_DlgSeizeEquip, CDlgSeizeEquip)
        MK_NEXT_MEMBER(m_DlgSeizeAward, CDlgSeizeAward)
        MK_NEXT_MEMBER(m_dwData14777C, DWORD)
        MK_NEXT_MEMBER(m_rcExpTip, CRect)
        MK_NEXT_MEMBER(m_bExpTip, BOOL)
        MK_NEXT_MEMBER(m_btWhisperFlash, BYTE)
        MK_NEXT_MEMBER(m_dwWhisperTime, DWORD)
        MK_NEXT_MEMBER(m_dwData36DF58, DWORD)
        MK_NEXT_MEMBER(m_dwData36DF5C, DWORD)
        MK_NEXT_MEMBER(m_dwData36DF60, DWORD)
        MK_NEXT_MEMBER(m_dwData36DF64, DWORD)
        MK_NEXT_MEMBER(m_BtnData36DF68, CMyButton)
        MK_NEXT_MEMBER(m_BtnData36E20C, CMyButton)
        MK_NEXT_MEMBER(m_BtnData36E4B0, CMyButton)
        MK_NEXT_MEMBER(m_BtnData36E754, CMyButton)
        MK_NEXT_MEMBER(m_ExpGreenPrg, CMyProgress)
        MK_NEXT_MEMBER(m_XpPrg, CMyProgress)
        MK_NEXT_MEMBER(m_TaskBtn, CMyButton)
        MK_NEXT_MEMBER(m_ExpPrg, CMyProgress)
        MK_NEXT_MEMBER(m_RightBox0, CMyGrid)
        MK_NEXT_MEMBER(m_LeftBox0, CMyGrid)
        MK_NEXT_MEMBER(m_BookBtn, CMyButton)
        MK_NEXT_MEMBER(m_MagicBtn, CMyButton)
        MK_NEXT_MEMBER(m_FactionBtn, CMyButton)
        MK_NEXT_MEMBER(m_MonsterBtn, CMyButton)
        MK_NEXT_MEMBER(m_QueryBtn, CMyButton)
        MK_NEXT_MEMBER(m_GoodBtn, CMyButton)
        MK_NEXT_MEMBER(m_SetupBtn, CMyButton)
        MK_NEXT_MEMBER(m_ChatBtn, CMyButton)
        MK_NEXT_MEMBER(m_GroupBtn, CMyButton)
        MK_NEXT_MEMBER(m_FriendBtn, CMyButton)
        MK_NEXT_MEMBER(m_objEffect37A3D0, CRoleEffect)
        MK_NEXT_MEMBER(m_objEffect37A3E4, decltype(CDlgMain::m_objEffect37A3E4))
        MK_NEXT_MEMBER(m_dwData37A448, DWORD)
        MK_NEXT_MEMBER(m_dwData37A44C, DWORD)
        MK_NEXT_MEMBER(m_dwData37A450, DWORD)
        MK_NEXT_MEMBER(m_objEffect37A454, CRoleEffect)
        Assert::IsTrue(sizeof(CDlgMain) == RoundUp(o, __alignof(CDlgMain)));
    }
};
