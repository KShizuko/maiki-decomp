#if !defined(AFX_DLGMAIN_H__7BCFAE77_739A_4B63_8203_299C48F01BF0__INCLUDED_)
#define AFX_DLGMAIN_H__7BCFAE77_739A_4B63_8203_299C48F01BF0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyList.h"
#include "MyProgress.h"
#include "MySlider.h"
#include "MyStatic.h"
#include "MyGrid.h"
#include "MyCheck.h"
#include "MyImage.h"
#include "MyDialog.h"
#include <deque>

#include "DlgEidolonRank.h"
#include "DlgMonsterNewTalent.h"
#include "DlgMonsterNewLife.h"
#include "DlgEmotion.h"
#include "DlgAct.h"
#include "DlgMonsterHeads.h"
#include "DlgMonsterTalent.h"
#include "DlgAddAuction.h"
#include "DlgAucPackage.h"
#include "DlgBidAuction.h"
#include "DlgIdentify.h"
#include "DlgNpcEquip.h"
#include "DlgMonsterImprove.h"
#include "DlgMonsterEvolve.h"
#include "DlgMonsterHatch.h"
#include "DlgTboardDetial.h"
#include "DlgTboardList.h"
#include "DlgTeacherBoard.h"
#include "DlgTaskUpItem.h"
#include "DlgPlayerTaskView.h"
#include "DlgPlayerTaskGet.h"
#include "DlgPlayerTaskList.h"
#include "DlgBigmap.h"
#include "DlgKnightage.h"
#include "DlgMonster.h"
#include "DlgXp.h"
#include "DlgQuery.h"
#include "DlgEnemy.h"
#include "DlgMpcGoods.h"
#include "DlgTrade.h"
#include "DlgSetup.h"
#include "DlgGroup.h"
#include "DlgTalk.h"
#include "DlgNpcBuy.h"
#include "DlgDepot.h"
#include "DlgAffinity.h"
#include "DlgGodBless.h"
#include "DlgImprove.h"
#include "DlgEmbed.h"
#include "DlgGemInlay.h"
#include "DlgMsgSend.h"
#include "DlgMsgReceive.h"
#include "DlgMpcBooth.h"
#include "DlgNpcBooth.h"
#include "DlgNpcFace.h"
#include "DlgHawk.h"
#include "DlgOther.h"
#include "DlgDice.h"
#include "DlgDiceList.h"
#include "DlgInsHelp.h"
#include "DlgMipmap.h"
#include "DlgMsg.h"
#include "DlgHead.h"
#include "DlgNorMsg.h"
#include "DlgTaskLog.h"
#include "DlgTaskInfo.h"
#include "DlgNpcHair.h"
#include "DlgGroupInfo.h"
#include "DlgTeamInvite.h"
#include "DlgTeamSearch.h"
#include "DlgCastleUpgrade.h"
#include "DlgTaskNotice.h"
#include "DlgToDoList.h"
#include "DlgToDoSummary.h"
#include "DlgCastleTaskBar.h"
#include "DlgCorpsWar.h"
#include "DlgReviveChoice.h"
#include "DlgGetMagicStone.h"
#include "DlgNobilityTop.h"
#include "DlgNobilityList.h"
#include "DlgNobilityDonate.h"
#include "DlgCastleBuild.h"
#include "DlgLay.h"
#include "DlgCorpsNotice.h"
#include "DlgCastleBuildingList.h"
#include "DlgCastleManage.h"
#include "DlgBattleHint.h"
#include "DlgCorpsAffiche.h"
#include "DlgCastleScene.h"
#include "DlgRoseRank.h"
#include "DlgCorpsMemberList.h"
#include "DlgContribute.h"
#include "DlgCorpsDiplomacy.h"
#include "DlgCorpsDonate.h"
#include "DlgCorpsRankChart.h"
#include "DlgCorpsTotem.h"
#include "DlgCorpsTotemDetail.h"
#include "DlgBoothAdBar.h"
#include "DlgPetHuanSheng.h"
#include "DlgBoothTarget.h"
#include "DlgSynAppoint.h"
#include "DlgAdEdit.h"
#include "DlgJanissary.h"
#include "DlgAdItem.h"
#include "DlgHuanSheng.h"
#include "DlgIPlandin.h"
#include "DlgItemLockList.h"
#include "DlgItemLockTip.h"
#include "DlgStarBreed.h"
#include "DlgStarOffer.h"
#include "DlgTraderApply.h"
#include "DlgPotencyTips.h"
#include "DlgEggExchange.h"
#include "DlgEudemonOrb.h"
#include "DlgCardShow.h"
#include "DlgCardList.h"
#include "DlgFamilyPrize.h"
#include "DlgVipShop.h"
#include "DlgVipLottery.h"
#include "DlgSeizeEntry.h"
#include "DlgSeizeEquip.h"
#include "DlgSeizeAward.h"
#include "DlgCorpsAd.h"
#include "DlgCorpsAdBid.h"
#include "DlgCorpsAdAmend.h"
#include "DlgCorpsAdIncome.h"
#include "DlgExePeople.h"
#include "DlgExeSkillBook.h"
#include "DlgCandidate.h"
#include "DlgRetrieveNotice.h"
#include "DlgCounsellor.h"
#include "DlgPetAnima.h"
#include "DlgEPClaim.h"
#include "DlgCodeSubmit.h"
#include "DlgLostStore.h"
#include "DlgReturnClaim.h"
#include "DlgPortalRequire.h"
#include "DlgFriendShare.h"
#include "DlgTeleport.h"
#include "DlgTeleportList.h"
#include "DlgTeleportTimer.h"
#include "DlgCastleEnter.h"
#include "DlgTeamPrompt.h"
#include "DlgTeamList.h"
#include "DlgEudemonRebirth.h"
#include "DlgCoachConfirm.h"
#include "DlgCoachTip.h"
#include "DlgTutor.h"
#include "DlgSynOfficer.h"
#include "DlgBoothReckon.h"
#include "DlgNewsChannel.h"
#include "DlgCodeProAward.h"
#include "DlgInduct.h"
#include "DlgCoatTrade.h"
#include "DlgNewsList.h"
#include "DlgOfficerDatum.h"
#include "DlgSynColonel.h"
#include "DlgSynName.h"
#include "DlgFamilyMaps.h"
#include "DlgFamilyMaps2.h"
#include "DlgFamilyWarPrize.h"
#include "DlgOfferTaxis.h"
#include "DlgEudCheckIn.h"
#include "DlgVip.h"
#include "DlgTotemRegister.h"
#include "DlgTotemTips.h"
#include "DlgPotencyOther.h"
#include "DlgPotencyRank.h"
#include "DlgEudBook.h"
#include "DlgContributeRank.h"
#include "DlgEudWanted.h"
#include "DlgStoneShop.h"
#include "DlgEudPurchaseAsk.h"
#include "DlgPathFind.h"
#include "DlgEudemonRank.h"
#include "DlgHatchBatch.h"
#include "DlgTrusteeship.h"
#include "DlgTrusteeMorph.h"
#include "DlgEudPurchaseEdit.h"
#include "DlgFamilyNotice.h"
#include "DlgEudSell.h"
#include "DlgEudPurchaseList.h"
#include "DlgFamilyWar.h"
#include "DlgEudPurchase.h"
#include "DlgEudPurchasePost.h"
#include "DlgEudPurchaseType.h"
#include "DlgSynPrompt.h"
#include "DlgShopChoose.h"
#include "DlgEidolonRequest.h"
#include "DlgMercenary.h"
#include "DlgMercenaryMission.h"
#include "DlgChannel.h"
#include "DlgSpecialRepair.h"
#include "DlgMarketRepair.h"
#include "DlgMonsterMorph.h"
#include "DlgMonsterMorphResult.h"
#include "DlgExpBall.h"
#include "DlgMonsterScore.h"
#include "DlgMonsterScoreQuality.h"
#include "DlgQuery_RolePotency.h"
#include "DlgMonsterDrop.h"
#include "DlgMonsterDropStar.h"
#include "DlgMonsterExpCrystal.h"
#include "DlgMonsterStorage.h"
#include "DlgOfflineExercise.h"
#include "DlgMonsterLuck.h"
#include "DlgSellToken.h"
#include "DlgPigeonQueue.h"
#include "DlgInvest.h"
#include "DlgInvestMoney.h"
#include "DlgBoothInfo.h"
#include "DlgBoothPurchase.h"
#include "DlgBoothMoney.h"
#include "DlgMonsterBook.h"
#include "DlgTyroHelp.h"
#include "DlgTyroHelpGuide.h"
#include "DlgGetAward.h"
#include "DlgBillboardAdd.h"
#include "DlgBillboardList.h"

extern int g_nQUseAmount ;
extern int g_nQUseXpCell ;

typedef struct
{
	int		nPos;
	DWORD	dwType;
	DWORD	dwData;
	int		nCell;
	int		nPageCell;
} QUseInfo;

typedef struct
{
	OBJID	idMonster;
	int		nHead;
} MonsterTalentRec;

class CDlgMain : public CMyDialog
{
public:
	virtual BOOL Show ();
	void ShowGameMsg ();
	void ShowGainIcon ();
	void ShowQuickBar ();
	void OpenMonsterTalent ( MonsterTalentRec* pRec );
	void OpenMsgDlg ();
	void OpenDlg504 ();
	void ApplyTrade ( OBJID idPlayer );
	void CloseCurDlg ( int nPos, int nExcept = 0 );
	void ClearQuickBar ();
	void OpenNpcShop ( int nNpcType, OBJID idNpc );
	void OpenMonsterMorph ( int nMode, int nParam );
	void OpenRolePotency ( int nOpen, DWORD dwData );
	void OpenDlg601 ( int nData );
	void OpenDlg465 ( BOOL bOpen, DWORD dwData );
	void OpenEidolonRequest ();
	void OpenDlg462 ( int nIndex );
	void OpenDlg467 ();
	void OpenDlg476 ();
	void OpenDlg600 ( DWORD dwData );
	void OpenDlg475 ( DWORD dwData );
	void OpenDlg486 ( DWORD dwData );
	void OpenDlg474 ();
	void SetDlg481Amount ( int nAmount );
	void OpenDlg481 ( int nAmount );
	void OpenDlg469 ( DWORD dwData );
	void OpenDlg472 ( DWORD dwData );
	void OpenDlg468 ();
	void OpenDlg473 ( DWORD dwData );
	void OpenPigeonQueue ();
	void OpenAffinity ();
	void OpenGodBless ( BYTE btType );
	void OpenMorphResult ( DWORD dwData, BOOL bSuccess );
	void OpenMorphResult482 ( BOOL bSuccess );
	void OpenExpBall ( int nMode, int nData );
	void OpenMonsterExpCrystal ();
	void OpenDepot ( int nNpcType, OBJID idNpc );
	void OnShellEnter ();
	void WriteRecord ();
	void SetRecord ( const char* strIniFile );
	void SetDefaultRecord ();
	void OnXpFull ();
	void HeroDie ();
	void HeroReborn ();
	void OpenImprove ( int nType );
	void OpenEmbed ();
	void OpenGemInlay ();
	void OpenBooth ( BOOL bOwner );
	void ClearItemAction73 ( DWORD dwData );
	void OpenDice ( BOOL bOpen );
	void ReSetDlgRgn ( BOOL bUpHide );
	void OpenMonsterList1 ( int nList );
	void OpenTaskList ( int nKind );
	void OpenTaskUpDlg ();
	void OpenTaskUpItem ( UCHAR idTask );
	void OpenAnnounceList ();
	void OpenAnnounceUp ();
	void OpenAnnounceInfo ();
	void OpenDlg466 ( DWORD dwData );
	void CloseNpcDlg ();
	void OpenHatchDlg ( OBJID idNpc, int nType );
	void OpenMonsterDepot ( OBJID idNpc, int nDepot );
	void OpenMonsterEvolve ( int nMode, OBJID idNpc );
	void OpenMonsterNewLife ( OBJID idNpc );
	void OpenMonsterNewTalent ( OBJID idNpc );
	void OpenEidolonRank ( int nIndex, int nList );
	void OpenMonsterImpDlg ( int nMode );
	void OpenAddAucItemDlg ( OBJID idNpc );
	void OpenBidAuctionDlg ( OBJID idNpc );
	void OpenAucPackage ( OBJID idNpc, BOOL bForce );
	void OpenIdentifyDlg ( int nType );
	void OnMainEquip ();
	void OpenNpcHair ( OBJID idNpc );
	void SetData14777C ( DWORD dwData ) { m_dwData14777C = dwData ; }
	void OpenSpecialRepair ( DWORD dwData, OBJID idNpc );
	void OpenMarketRepair ( DWORD dwData, DWORD dwRepair );
	void OpenMonsterScore ( BOOL bFree );
	void OpenMonsterScoreQuality ( OBJID idMonster );
	void OpenMonsterDetail ( int nIndex );
	void OpenOfflineExercise ( int nExeTime, int nBlessTime, BOOL bFlag );
	void OpenSetupMonster ();
	void OpenSetupBlackName ( const char* pszName );
	void OpenInvest ( int nType );
	void OpenInvestMoney ( int nType );
	void OpenBoothInfo ();
	void OpenDlg510 ();
	void OpenDlg513 ();
	void OpenDlg512 ();
	void OpenBoothPurchase ();
	void OpenBoothMoney ( DWORD dwData );
	void OpenSellToken ();
	void OpenGetAward ();
	void OpenPigeonQueue2 ( BYTE btAdNo, int nMode );
	void ShowPigeonQueue3 ();
	void OpenDlg470 ( DWORD dwData );
	void ShowQuickBarCoolDown ();
	void ShowQuickBarSortCoolDown ( DWORD dwActionSort, BOOL bClear );
	void ShowTalentCoolDown ( OBJID idPet, DWORD idTalent );
	void ToggleDlg477 ();
	void ToggleDlg606 ();
	void OpenDlg483 ( OBJID idNpc, int nType );
	void OpenDlg485 ( DWORD dwData );
	void OpenDlg501 ( DWORD dwData1, DWORD dwData2 );
	void OpenDlg599 ();
	void OpenDlg598 ();
	void OpenDlg597 ( DWORD dwData );
	void OpenMonsterDlg486 ();
	void ShowDlg640 ();
	void OpenDlg644 ();
	void OpenDlg646 ( DWORD dwData );
	void SaveQuickBarRight ();
	void SaveQuickBarLeft ();
	void LoadQuickBar ();
	void SaveQuickBarTimed ();
	void SaveQuickBar ();
	void ClearQuickBarCoolDown () { m_RightBox0.ClearCoolDown () ; }
	void ShowBattlePower ( int nPower );
	void SetPowerChange ( BYTE btUp, int nValue );
	void ShowPowerChange ();
	void ShowEffect37A454 ();
	void AddLotteryEffect ();
	void SetHotKeyTips ( int nIndex );
	void FlashGoodBtn ( BOOL bFlash );
	void ShowGoodEffect ();

	CDlgMain(CWnd* pParent = NULL);

	BOOL		m_bNoMana;
	BOOL		m_bLevRead;
	DWORD		m_dwLevReadTime;
	int			m_nXpShow;
	int			m_nXpWidth;
	BOOL		m_bFactionRead;
	BOOL		m_bReacord;
	BYTE		m_btPetFlash;
	BYTE		m_btTyroHelp;
	DWORD		m_dwData100;
	BOOL		m_bBagFlash;
	BYTE		m_btData104;
	DWORD		m_dwData108;
	DWORD		m_dwData80;
	POINT		m_DlgPnt;
	BOOL		m_bItemAct;
	int			m_nActAmount;
	DWORD		m_dwLastActTime;
	BOOL		m_bXpAct;
	DWORD		m_dwLastXpTime;
	char		m_strOwnerIni[128];
	BOOL		m_bUpHide;
	BOOL		m_bLeftHide;
	BYTE		m_btLeftPage;
	BYTE		m_btRightPage;
	std::deque<QUseInfo*>	m_deqQUse;
	QUseInfo	m_infoXpQUse;
	UINT		m_uCurLDlgID;
	UINT		m_uCurRDlgID;
	UINT		m_uCurMDlgID;
	BOOL		m_bCreate;
	CRect		m_rcMsg;

	CDlgEidolonRank	m_DlgEidolonRank;
	CDlgMonsterNewTalent	m_DlgMonsterNewTalent;
	CDlgMonsterNewLife	m_DlgMonsterNewLife;
	CDlgEmotion	m_DlgEmotion;
	CDlgAct	m_DlgAct;
	CDlgMonsterHeads	m_DlgMonsterHeads;
	CDlgCastleTaskBar	m_DlgCastleTaskBar;
	CDlgMonsterTalent	m_DlgMonsterTalent;
	CDlgAddAuction	m_DlgAddAucItem;
	CDlgAucPackage	m_DlgAucPackage;
	CDlgBidAuction	m_DlgBidAuction;
	CDlgIdentify	m_DlgIdentify;
	CDlgNpcEquip	m_DlgNpcEquip;
	CDlgMonsterImprove	m_DlgMonsterImprove;
	CDlgMonsterEvolve	m_DlgMonsterEvolve;
	CDlgMonsterHatch	m_DlgMonsterHatch;
	CDlgTboardDetial	m_DlgAnnounceInfo;
	CDlgTboardList	m_DlgAnnounceList;
	CDlgTeacherBoard	m_DlgAnnounceUp;
	CDlgTaskUpItem	m_DlgTaskUpItem;
	CDlgPlayerTaskView	m_DlgPlayerTaskView;
	CDlgPlayerTaskGet	m_DlgPlayerTaskUp;
	CDlgPlayerTaskList	m_DlgPlayerTaskList;
	CDlgBigmap	m_DlgBigmap;
	CDlgKnightage	m_DlgKnightage;
	CDlgMonster	m_DlgMonster;
	CDlgXp	m_DlgXp;
	CDlgQuery	m_DlgQuery;
	CDlgEnemy	m_DlgEnemyFriend;
	CDlgMpcGoods	m_DlgMpcGoods;
	CDlgTrade	m_DlgTrade;
	CDlgSetup	m_DlgSetup;
	CDlgGroup	m_DlgGroup;
	CDlgTalk	m_DlgTalk;
	CDlgNpcBuy	m_DlgNpcBuy;
	CDlgDepot	m_DlgDepot;
	CDlgAffinity	m_DlgAffinity;
	CDlgGodBless	m_DlgGodBless;
	CDlgImprove	m_DlgImprove;
	CDlgEmbed	m_DlgEmbed;
	CDlgGemInlay	m_DlgGemInlay;
	CDlgMsgSend	m_DlgMsgSend;
	CDlgMsgReceive	m_DlgMsgReceive;
	CDlgMpcBooth	m_DlgMpcBooth;
	CDlgNpcBooth	m_DlgNpcBooth;
	CDlgBoothAdBar	m_DlgBoothAdBar;
	CDlgNpcFace	m_DlgNpcFace;
	CDlgHawk	m_DlgHawk;
	CDlgOther	m_DlgOther;
	CDlgDice	m_DlgDice;
	CDlgDiceList	m_DlgDiceList;
	CDlgInsHelp	m_DlgInsHelp;
	CDlgMipmap	m_DlgMipmap;
	CDlgMsg	m_DlgMsg;
	CDlgHead	m_DlgHead;
	CDlgNorMsg	m_DlgNorMsg;
	CDlgTaskLog	m_DlgTaskLog;
	CDlgTaskInfo	m_DlgTaskInfo;
	CDlgNpcHair	m_DlgNpcHair;
	CDlgGroupInfo	m_DlgGroupInfo;
	CDlgTeamInvite	m_DlgTeamInvite;
	CDlgEidolonRequest	m_DlgEidolonRequest;
	CDlgEudPurchaseAsk	m_DlgEudPurchaseAsk;
	CDlgEidolonRequest	m_DlgEidolonRequest2;
	CDlgMercenary	m_DlgMercenary;
	CDlgMercenaryMission	m_DlgMercenaryMission;
	CDlgChannel	m_DlgChannel;
	CDlgSpecialRepair	m_DlgSpecialRepair;
	CDlgMarketRepair	m_DlgMarketRepair;
	CDlgMonsterMorph	m_DlgMonsterMorph;
	CDlgMonsterMorphResult	m_DlgMonsterMorphResult;
	CDlgExpBall	m_DlgExpBall;
	CDlgMonsterScore	m_DlgMonsterScore;
	CDlgMonsterScoreQuality	m_DlgMonsterScoreQuality;
	CDlgQuery_RolePotency	m_DlgQueryRolePotency;
	CDlgMonsterDrop	m_DlgMonsterDrop;
	CDlgMonsterDropStar	m_DlgMonsterDropStar;
	CDlgMonsterExpCrystal	m_DlgMonsterExpCrystal;
	CDlgMonsterStorage	m_DlgMonsterStorage;
	CDlgOfflineExercise	m_DlgOfflineExercise;
	CDlgMonsterLuck	m_DlgMonsterLuck;
	CDlgSellToken	m_DlgSellToken;
	CDlgPigeonQueue	m_DlgPigeonQueue;
	CDlgEudSell	m_DlgEudSell;
	CDlgEudPurchaseType	m_DlgEudPurchaseType;
	CDlgHatchBatch	m_DlgHatchBatch;
	CDlgEudPurchaseList	m_DlgEudPurchaseList;
	CDlgEudPurchaseEdit	m_DlgEudPurchaseEdit;
	CDlgEudPurchase	m_DlgEudPurchase;
	CDlgEudPurchasePost	m_DlgEudPurchasePost;
	CDlgInvest	m_DlgInvest;
	CDlgInvestMoney	m_DlgInvestMoney;
	CDlgBoothInfo	m_DlgBoothInfo;
	CDlgBoothPurchase	m_DlgBoothPurchase;
	CDlgBoothMoney	m_DlgBoothMoney;
	CDlgMonsterDropStar	m_DlgMonsterDropStar2;
	CDlgMonsterBook	m_DlgMonsterBook;
	CDlgTyroHelpMgr	m_TyroHelpMgr;
	CDlgTyroHelpGuide	m_DlgTyroHelpGuide;
	CDlgGetAward	m_DlgGetAward;
	CDlgBillboardAdd	m_DlgBillboardAdd;
	CDlgBillboardList	m_DlgBillboardList;
	CDlgPigeonQueue	m_DlgPigeonQueue2;
	CDlgPigeonQueue	m_DlgPigeonQueue3;
	CDlgFamilyNotice	m_DlgFamilyNotice;
	CDlgEudBook	m_DlgEudBook;
	CDlgPotencyOther	m_DlgPotencyOther;
	CDlgPotencyRank	m_DlgPotencyRank;
	CDlgVip		m_DlgVip;
	CDlgPathFind	m_DlgPathFind;
	CDlgStoneShop	m_DlgStoneShop;
	CDlgEudWanted	m_DlgEudWanted;
	CDlgTrusteeship	m_DlgTrusteeship;
	CDlgTrusteeMorph	m_DlgTrusteeMorph;
	CDlgEudemonRank	m_DlgEudemonRank;
	CDlgPetAnima	m_DlgPetAnima;
	CDlgTotemRegister	m_DlgTotemRegister;
	CDlgFamilyWar	m_DlgFamilyWar;
	CDlgSynAppoint	m_DlgSynAppoint;
	CDlgFamilyMaps	m_DlgFamilyMaps;
	CDlgFamilyMaps2	m_DlgFamilyMaps2;
	CDlgFamilyWarPrize	m_DlgFamilyWarPrize;
	CDlgOfferTaxis	m_DlgOfferTaxis;
	CDlgContributeRank	m_DlgContributeRank;
	CDlgCodeProAward	m_DlgCodeProAward;
	CDlgNewsChannel	m_DlgNewsChannel;
	CDlgNewsList	m_DlgNewsList;
	CDlgBoothReckon	m_DlgBoothReckon;
	CDlgNobilityDonate	m_DlgNobilityDonate;
	CDlgShopChoose	m_DlgShopChoose;
	CDlgNobilityList	m_DlgNobilityList;
	CDlgInduct	m_DlgInduct;
	CDlgSynColonel	m_DlgSynColonel;
	CDlgSynName	m_DlgSynName;
	CDlgSynOfficer	m_DlgSynOfficer;
	CDlgOfficerDatum	m_DlgOfficerDatum;
	CDlgSynPrompt	m_DlgSynPrompt;
	CDlgCorpsDonate	m_DlgCorpsDonate;
	CDlgContribute	m_DlgContribute;
	CDlgCastleScene	m_DlgCastleScene;
	CDlgTotemTips	m_DlgTotemTips;
	CDlgCorpsDiplomacy	m_DlgCorpsDiplomacy;
	CDlgCorpsTotem	m_DlgCorpsTotem;
	CDlgEudCheckIn	m_DlgEudCheckIn;
	CDlgCorpsTotemDetail	m_DlgCorpsTotemDetail;
	CDlgCorpsMemberList	m_DlgCorpsMemberList;
	CDlgCorpsRankChart	m_DlgCorpsRankChart;
	CDlgRoseRank	m_DlgRoseRank;
	CDlgVipInfo	m_DlgVipInfo;
	CDlgPetHuanSheng	m_DlgPetHuanSheng;
	CDlgCorpsAffiche	m_DlgCorpsAffiche;
	CDlgBoothTarget	m_DlgBoothTarget;
	CDlgReviveChoice	m_DlgReviveChoice;
	CDlgCastleBuild	m_DlgCastleBuild;
	CDlgCoatTrade	m_DlgCoatTrade;
	CDlgCastleManage	m_DlgCastleManage;
	CDlgCastleBuildingList	m_DlgCastleBuildingList;
	CDlgLay		m_DlgLay;
	CDlgCastleEnter	m_DlgCastleEnter;
	CDlgCastleUpgrade	m_DlgCastleUpgrade;
	CDlgToDoList	m_DlgToDoList;
	CDlgToDoSummary	m_DlgToDoSummary;
	CDlgBattleHint	m_DlgBattleHint;
	CDlgGetMagicStone	m_DlgGetMagicStone;
	CDlgTaskNotice	m_DlgTaskNotice;
	CDlgCorpsWar	m_DlgCorpsWar;
	CDlgNobilityTop	m_DlgNobilityTop;
	CDlgCorpsNotice	m_DlgCorpsNotice;
	CDlgFriendShare	m_DlgFriendShare;
	CDlgTeleport	m_DlgTeleport;
	CDlgTeleportList	m_DlgTeleportList;
	CDlgTeleportTimer	m_DlgTeleportTimer;
	CDlgTeamPrompt	m_DlgTeamPrompt;
	CDlgTeamList	m_DlgTeamList;
	CDlgTeamSearch	m_DlgTeamSearch;
	CDlgTutor	m_DlgTutor;
	CDlgTutor	m_DlgTutor2;
	CDlgEudemonRebirth	m_DlgEudemonRebirth;
	CDlgCoachConfirm	m_DlgCoachConfirm;
	CDlgCoachTip	m_DlgCoachTip;
	CDlgEPClaim	m_DlgEPClaim;
	CDlgCounsellorTutor	m_DlgCounsellorTutor;
	CDlgCounsellor	m_DlgCounsellor;
	CDlgCandidate	m_DlgCandidate;
	CDlgCodeSubmit	m_DlgCodeSubmit;
	CDlgLostStore	m_DlgLostStore;
	CDlgReturnClaim	m_DlgReturnClaim;
	CDlgRetrieveNotice	m_DlgRetrieveNotice;
	CDlgPotencyTips	m_DlgPotencyTips;
	CDlgPortalRequire	m_DlgPortalRequire;
	CDlgHuanSheng	m_DlgHuanSheng;
	CDlgStarBreed	m_DlgStarBreed;
	CDlgStarOffer	m_DlgStarOffer;
	CDlgIPlandin	m_DlgIPlandin;
	CDlgAdEdit	m_DlgAdEdit;
	CDlgJanissary	m_DlgJanissary;
	CDlgEggExchange	m_DlgEggExchange;
	CDlgAdItem	m_DlgAdItem;
	CDlgItemLockTip	m_DlgItemLockTip;
	CDlgTraderApply	m_DlgTraderApply;
	CDlgItemLockList	m_DlgItemLockList;
	CDlgFamilyPrize	m_DlgFamilyPrize;
	CDlgCardShow	m_DlgCardShow;
	CDlgCardList	m_DlgCardList;
	CDlgExePeople	m_DlgExePeople;
	CDlgExeSkillBook	m_DlgExeSkillBook;
	CDlgCorpsAdBid	m_DlgCorpsAdBid;
	CDlgCorpsAdAmend	m_DlgCorpsAdAmend;
	CDlgCorpsAdIncome	m_DlgCorpsAdIncome;
	CDlgEudemonOrb	m_DlgEudemonOrb;
	CDlgCorpsAd	m_DlgCorpsAd;
	CDlgVipShop	m_DlgVipShop;
	CDlgVipLottery	m_DlgVipLottery;
	CDlgSeizeEntry	m_DlgSeizeEntry;
	CDlgSeizeEquip	m_DlgSeizeEquip;
	CDlgSeizeAward	m_DlgSeizeAward;

	DWORD		m_dwData14777C;
	CRect		m_rcExpTip;
	BOOL		m_bExpTip;
	BYTE		m_btWhisperFlash;
	DWORD		m_dwWhisperTime;
	DWORD		m_dwData36DF58;
	DWORD		m_dwData36DF5C;
	DWORD		m_dwData36DF60;
	DWORD		m_dwData36DF64;

	enum { IDD = IDD_MAIN_DIALOG };
	CMyButton	m_BtnData36DF68;
	CMyButton	m_BtnData36E20C;
	CMyButton	m_BtnData36E4B0;
	CMyButton	m_BtnData36E754;
	CMyProgress	m_ExpGreenPrg;
	CMyProgress	m_XpPrg;
	CMyButton	m_TaskBtn;
	CMyProgress	m_ExpPrg;
	CMyGrid		m_RightBox0;
	CMyGrid		m_LeftBox0;
	CMyButton	m_BookBtn;
	CMyButton	m_MagicBtn;
	CMyButton	m_FactionBtn;
	CMyButton	m_MonsterBtn;
	CMyButton	m_QueryBtn;
	CMyButton	m_GoodBtn;
	CMyButton	m_SetupBtn;
	CMyButton	m_ChatBtn;
	CMyButton	m_GroupBtn;
	CMyButton	m_FriendBtn;
	CRoleEffect	m_objEffect37A3D0;
	CRoleEffect	m_objEffect37A3E4[5];
	DWORD		m_dwData37A448;
	DWORD		m_dwData37A44C;
	DWORD		m_dwData37A450;
	CRoleEffect	m_objEffect37A454;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnMainBook();
	afx_msg void OnMainQuery();
	afx_msg void OnMainGood();
	afx_msg void OnMainSetup();
	afx_msg void OnMainChat();
	afx_msg void OnMainGroup();
	afx_msg void OnMainMagic();
	afx_msg void OnMainFriend();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnBtnUpHide();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMainMonster();
	afx_msg void OnMainFaction();
	afx_msg void OnMainTask();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBtnSale();
	afx_msg void OnBtnBooth();
	afx_msg void OnBtnTeacherWin();
	afx_msg void OnBtnBattle();
	DECLARE_MESSAGE_MAP()
};

class CDlgMainProxy : public IDlgProxy
{
public:
	typedef void ( CDlgMain::*PFN_OPEN ) () ;
	CDlgMainProxy ( CDlgMain* pOwner, PFN_OPEN pfnOpen, CMyDialog* pDlg )
		: m_pfnOpen ( pfnOpen ), m_pOwner ( pOwner ), m_pDlg ( pDlg ) {}
	virtual void Open ()
	{
		if ( !m_pDlg->IsWindowEnabled () )
		{
			( m_pOwner->*m_pfnOpen ) () ;
			m_pDlg->AfterOpen () ;
		}
	}
	virtual void Close ()
	{
		if ( m_pDlg->IsWindowEnabled () )
		{
			m_pDlg->BeforeClose () ;
			m_pDlg->EnableWindow ( FALSE ) ;
		}
	}
	virtual CMyDialog* GetDialog () { return m_pDlg ; }
	PFN_OPEN	m_pfnOpen ;
	CDlgMain*	m_pOwner ;
	CMyDialog*	m_pDlg ;
};

template <class T> class CDlgProxy : public IDlgProxy
{
public:
	CDlgProxy ( T* pOwner, int nReserved, T* pDlg )
		: m_dwReserved ( 0 ), m_pOwner ( pOwner ), m_pDlg ( pDlg ) {}
	virtual void Open ()
	{
		if ( !m_pDlg->IsWindowEnabled () )
		{
			m_pDlg->EnableWindow ( TRUE ) ;
			m_pDlg->AfterOpen () ;
		}
	}
	virtual void Close ()
	{
		if ( m_pDlg->IsWindowEnabled () )
		{
			m_pDlg->BeforeClose () ;
			m_pDlg->EnableWindow ( FALSE ) ;
		}
	}
	virtual CMyDialog* GetDialog () { return m_pDlg ; }
	DWORD	m_dwReserved ;
	T*		m_pOwner ;
	T*		m_pDlg ;
};

#endif
