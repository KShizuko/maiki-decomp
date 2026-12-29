#define	MAPGROUP_KERNEL
#include "MessagePort.h"
#pragma warning(disable:4786)
#include "AllMsg.h"
#include "MapGroup.h"
#pragma warning(disable:4786)
#include "protocol.h"
#include "itemtype.h"
#include "MapManager.h"
#include "ActionDefine.h"
#include "WantedList.h"
#include "DeadLoop.h"
#include "MercenaryTask.h"
#include "DropRuleMap.h"
#include "UserManager.h"
#include "NpcManager.h"
#include "SynManager.h"
#include "RecordCacheItem.h"
#include "AuthCoder.h"
#include "CastleMgr.h"
#include "LevExp.h"
#include "LotteryData.h"
#include "EudAuxRbnRqrData.h"
#include "BusinessBankData.h"
#include "CharmSort.h"
#include "DropRuleData.h"
#include "CastleLandPointMgr.h"
#include "EudemonRbnRqrSet.h"
#include "EudemonPrizeDataSet.h"
#include "LeaveWord.h"
#include "EudTrainDmgDataSet.h"
#include "TutorDataSet.h"
#include "SkillTypeSet.h"
#include "GameAction.h"
#include "BegTradeMgr.h"
#include "FamilyMgr.h"
#include "BeautyBeastManager.h"
#include "Merge.h"
#include "TotemTypeDataSet.h"
#include "VariableSet.h"
#include "QuizData.h"
#include "EmoneyTrace.h"
#include "CastleBuildType.h"
#include "CastleLevReq.h"
#include "DynaSort.h"
#include "TutorexpManager.h"
#include "OfficialType.h"
#include "LostItemMgr.h"
#include "CounterMgr.h"
#include "PKBonusData.h"
#include "SoulValueLevSet.h"
#include "NewTrainMgr.h"
#include "VirtualTime.h"
#include "AdNpcSet.h"
#include "IpAddressSet.h"
#include "SquareDealSub.h"
#include "SuspicionPunishSet.h"
#include "SusPunishTypeSet.h"
#include "PKItemData.h"
#include "VarData.h"
#include "Announce.h"
char	szGeneratorTable[]		= "cq_generator";
char	szTalentGainTable[]		= "cq_talentgain";
char	szTalentTypeTable[]		= "cq_talenttype";
char	szBonusPointTypeTable[]	= "cq_bonus_points_type";
char	szEudExchgTable[]		= "cq_eudemon_exchg_egg";
char	szEudTrainDmgTable[]	= "cq_eudemon_trainskill_dmg_type";
char	szEudemonGradeTable[]	= "cq_grade";	char	szEudemonRbnTypeTable[]	= "cq_eudemon_rbn_type";
CMapGroup::MAPGROUP_SET		CMapGroup::m_setMapGroup;
CItemType*		g_pItemType		= NULL;
CAuthCoder*		g_pAuthCoder	= NULL;
#include "Bout.h"
CDropRuleMap*	g_pDropRuleMap	= NULL;
#include "PKGameMgr.h"
IStaticMapSet*	g_setStaticMap	= NULL;
ITaskSet*		g_setTask		= NULL;
IActionSet*		g_setAction		= NULL;
IMagicTypeSet*	g_setMagicType	= NULL;
IMagicTrackSet*	g_setMagicTrack	= NULL;
IMagicTypeSet*	g_setAutoMagicType	= NULL;
IAddPointSet*	g_setAddPoint	= NULL;
ITrapTypeSet*	g_setTrapType	= NULL;
IMonsterTypeSet*	g_setMonsterType	= NULL;
IRebirthSet*	g_setRebirth	= NULL;
CItemAddition*	g_pItemAddition	= NULL;
CConfigSet*				g_pConfigSet			= NULL;			CLevExpSet*				g_pLevExpSet			= NULL;
CLotteryDataSet*		g_pLotteryDataSet		= NULL;			CEudAuxRbnRqrDataSet*	g_pEudAuxRbnRqrDataSet	= NULL;
CShopPriceDataSet*		g_pShopPriceDataSet		= NULL;			CBusinessBankDataSet*	g_pBusinessBankDataSet	= NULL;
CBusinessDataSet*		g_pBusinessDataSet		= NULL;			CDropRuleDataSet*		g_pDropRuleDataSet		= NULL;
IEudemonGradeDataSet*	g_pEudemonGradeDataSet	= NULL;			CDisdainDataSet*		g_pDisdainDataSet		= NULL;
CEudemonRbnRqrSet*		g_pEudemonRbnRqrSet		= NULL;			IEudemonRbnTypeSet*		g_pEudemonRbnTypeSet	= NULL;
IGeneratorDataSet*		g_pGeneratorDataSet		= NULL;			CTalentGainSet*			g_pTalentGainSet		= NULL;
ITalentTypeSet*			g_pTalentTypeSet		= NULL;			CBonusPointTypeSet*		g_pBonusPointTypeSet	= NULL;
CEudemonPrizeSet*		g_pEudemonPrizeSet		= NULL;			CEudExchgDataSet*		g_pEudExchgDataSet		= NULL;
CEudDmgDataSet*			g_pEudDmgDataSet		= NULL;
CEudTrainDmgDataSet*	g_pEudTrainDmgDataSet	= NULL;
CBattleLimitSet*		g_pBattleLimitSet		= NULL;			CTutorTypeSet*			g_pTutorTypeSet			= NULL;
CStudentTypeSet*		g_pStudentTypeSet		= NULL;			CCharmSortMgr*			g_pCharmSortMgr			= NULL;
CSkillType*				g_pSkillType			= NULL;			CCollectRuleSet*		g_pCollectRuleSet		= NULL;
CBegTradeMgr*			g_pBegTradeMgr			= NULL;			CFamilyMgr*				g_pFamilyMgr			= NULL;
CBeautyBeastManager*	g_pBeautyBeastMgr		= NULL;			CMerge*					g_pMerge				= NULL;
CTotemTypeDataSet*		g_pTotemTypeDataSet		= NULL;
CQuizManager*			g_pQuizManager			= NULL;
CQuizDataSet*			g_pQuizDataSet			= NULL;			CEmoneyTrace*			g_pEmoneyTrace			= NULL;
CCastleBuildTypeSet*	g_pCastleBuildTypeSet	= NULL;			CCastleLevReqSet*		g_pCastleLevReqSet		= NULL;
CPKBonusDataSet*		g_pPKBonusDataSet		= NULL;
CNewTrainMgr*			g_pNewTrainMgr			= NULL;
IIntraMsg*				g_pMapGroupMsg			= NULL;
static IIntraMsg*&		g_pMapGroup				= g_pMapGroupMsg;
IRoleManager*			g_pRoleManager			= NULL;			IUserManager*			g_pUserManager			= NULL;
IMapManager*			g_pMapManager			= NULL;			I_MemDb*				g_pMemDb				= NULL;
IDatabase*				g_pDb					= NULL;
IRecordCache*			g_pItemCache			= NULL;
CGameAction*			g_pGameAction			= NULL;			CSynManager*			g_pSynManager			= NULL;
CLeaveWord*				g_pLeaveWord			= NULL;			CCastleMgr*				g_pCastleMgr			= NULL;
CCastleLandPointMgr*	g_pCastleLandPointMgr	= NULL;
CVariableSet*			g_pVariableSet			= NULL;
CMessagePublish*		g_pMessagePublish		= NULL;			CMagicFieldMgr*			g_pMgcFieldMgr			= NULL;
CDynaSortMgr*			g_pDynaSortMgr			= NULL;			CTutorexpManager*		g_pTutorexpManager		= NULL;
CPresentExpBall*		g_pPresentExpBall		= NULL;
CDataInterim*			g_pDataInterim			= NULL;			COfficialType*			g_pOfficialType			= NULL;
CLostItemMgr*			g_pLostItemMgr			= NULL;			CStatis*				g_pStatis				= NULL;
CCounterMgr*			g_pCounterMgr			= NULL;			CSoulValueLevSet*		g_pSoulValueLevSet		= NULL;
CVirtualTime*			g_pVirtualTime			= NULL;			CAdNpcSet*				g_pAdNpcSet				= NULL;
CIPAddrSet*				g_pIPAddrSet			= NULL;			CSquareDealSub*			g_pSquareDealSub		= NULL;
CSusPunishSet*			g_pSusPunishSet			= NULL;			CSusPunishTypeSet*		g_pSusPunishTypeSet		= NULL;
CSuspicionMgr*			g_pSuspicionMgr			= NULL;			CPkItemDataSet*			g_pPkItemDataSet		= NULL;
CPKItemDataDetail*		g_pPKItemDataDetail		= NULL;			CPKItemMgr*				g_pPKItemMgr			= NULL;
CVarDataSet*			g_pVarDataSet			= NULL;
CStrChecker*			g_pStrChecker			= NULL;
#include "QuizManager.h"
CMapGroup::CMapGroup()
{
	m_idProcess		= NULL;
	m_pSocket		= NULL;
	m_pDb			= NULL;
	m_pMsgPort		= NULL;

	m_pRoleManager	= NULL;
	m_pUserManager	= NULL;
	m_pNpcManager	= NULL;
	m_pSynManager	= NULL;
	m_pLeaveWord	= NULL;
	m_pGameAction	= NULL;
	m_pMercenaryTask= NULL;
	m_pAnnounce     = NULL;
	m_pMessagePublish	= NULL;
	m_pAdvertManager	= NULL;
	m_pBout				= NULL;
	m_pPKGameMgr		= NULL;
	m_pFamilyFightMgr	= NULL;
	m_pDonationSortMgr	= NULL;
	m_pOnlineEudemonMgr	= NULL;
	m_pRemoteBoothMgr	= NULL;
	m_pBoothMgr			= NULL;
	m_pSynWarMgr		= NULL;

	g_pPresentExpBall	= NULL;
	g_pQuizManager		= NULL;
	g_pPKBonusDataSet	= NULL;
}
#include "MessagePublish.h"
#include "AdvertManager.h"
#include "SynWarMgr.h"
#include "FamilyFightMgr.h"
#include "DonationDynaSortMgr.h"
#include "OnlineEudemonMgr.h"
#include "RemoteBoothMgr.h"
#include "MagicFieldMgr.h"
#include "PresentExpBall.h"
#include "DataInterim.h"
#include "SuspicionMgr.h"
#include "PKItemMgr.h"
#include "WorldKernel/StrChecker.h"
bool CMapGroup::Create(PROCESS_ID idProcess, ISocket* pSocket, IDatabase* pDb, I_MemDb* pMemDb, IMessagePort* pMsgPort)
{
	CHECKF(g_pMemDb == NULL);
	CHECKF(g_pDb == NULL);
	CHECKF(g_pMapGroup == NULL);
	m_idProcess	= idProcess;
	m_pSocket	= pSocket;
	m_pDb		= pDb;
	g_pDb		= pDb;
	g_pMemDb	= pMemDb;
	g_pMapGroupMsg	= this;
	m_pMsgPort	= pMsgPort;

	char szSQL[11][1024];

	sprintf(szSQL[0], "SELECT * FROM %s WHERE id=0 LIMIT 1", _TBL_ITEM);
	sprintf(szSQL[1], "SELECT * FROM %s WHERE id=0 LIMIT 1", _TBL_USER);
	sprintf(szSQL[2], "SELECT * FROM %s WHERE id=0 LIMIT 1", _TBL_MAP);
	sprintf(szSQL[3], "SELECT * FROM %s WHERE id=0 LIMIT 1", _TBL_WEAPONSKILL);
	sprintf(szSQL[4], "SELECT * FROM %s WHERE id=0 LIMIT 1", _TBL_MAGIC);
	sprintf(szSQL[5], "SELECT * FROM %s WHERE id=0 LIMIT 1", _TBL_SYNDICATE);
	sprintf(szSQL[6], "SELECT * FROM %s WHERE id=0 LIMIT 1", _TBL_SYNATTR);
	sprintf(szSQL[7], "SELECT * FROM %s WHERE id=0 LIMIT 1", _TBL_PET);
	sprintf(szSQL[8], "SELECT * FROM %s WHERE id=0 LIMIT 1", _TBL_DYNANPC);
	sprintf(szSQL[9], "SELECT * FROM %s WHERE id=0 LIMIT 1", _TBL_DYNAMAP);
	sprintf(szSQL[10], "SELECT * FROM %s WHERE id=0 LIMIT 1", _TBL_EUDEMON);

	if(!( 
			(m_pGameItemDataDefault			= Database()->CreateNewRecordset(szSQL[0], false))
			&& (m_pUserDataDefault			= Database()->CreateNewRecordset(szSQL[1], false))
			&& (m_pGameMapDataDefault		= Database()->CreateNewRecordset(szSQL[2], false))
			&& (m_pUserWeaponSkillDefault	= Database()->CreateNewRecordset(szSQL[3], false))
			&& (m_pMagicDataDefault			= Database()->CreateNewRecordset(szSQL[4], false))
			&& (m_pSynDataDefault			= Database()->CreateNewRecordset(szSQL[5], false))
			&& (m_pSynAttrDataDefault		= Database()->CreateNewRecordset(szSQL[6], false))
			&& (m_pPetDataDefault			= Database()->CreateNewRecordset(szSQL[7], false))
			&& (m_pDynaNpcDataDefault		= Database()->CreateNewRecordset(szSQL[8], false))
			&& (m_pDynaMapDataDefault		= Database()->CreateNewRecordset(szSQL[9], false))
		))
		return false;

	if(m_idProcess == MSGPORT_MAPGROUP_FIRST)
	{
		g_pDisdainDataSet = new CDisdainDataSet;
		IF_NOT(g_pDisdainDataSet && g_pDisdainDataSet->Create(pDb))
			return false;

		g_pConfigSet = new CConfigSet;
		IF_NOT(g_pConfigSet && g_pConfigSet->Create(pDb))
			return false;

		g_pLevExpSet = new CLevExpSet;
		IF_NOT(g_pLevExpSet && g_pLevExpSet->Create(pDb))
			return false;

		g_pLotteryDataSet = new CLotteryDataSet;
		IF_NOT(g_pLotteryDataSet && g_pLotteryDataSet->Create(pDb))
			return false;

		g_pEudAuxRbnRqrDataSet = CEudAuxRbnRqrDataSet::CreateNew();
		IF_NOT(g_pEudAuxRbnRqrDataSet && g_pEudAuxRbnRqrDataSet->Create(pDb))
			return false;

		g_pShopPriceDataSet = new CShopPriceDataSet;
		IF_NOT(g_pShopPriceDataSet && g_pShopPriceDataSet->Create(pDb))
			return false;

		g_pBusinessBankDataSet = new CBusinessBankDataSet;
		IF_NOT(g_pBusinessBankDataSet && g_pBusinessBankDataSet->Create(pDb))
			return false;

		g_pBusinessDataSet = new CBusinessDataSet;
		IF_NOT(g_pBusinessDataSet && g_pBusinessDataSet->Create(pDb))
			return false;

		g_pCharmSortMgr = new CCharmSortMgr;
		IF_NOT(g_pCharmSortMgr && g_pCharmSortMgr->Create(pDb))
			return false;

		g_pDropRuleDataSet = new CDropRuleDataSet;
		IF_NOT(g_pDropRuleDataSet && g_pDropRuleDataSet->Create(pDb))
			return false;

		g_pItemType = CItemType::CreateNew();
		IF_NOT(g_pItemType && g_pItemType->Create(pDb))
			return false;

		g_pAuthCoder = new CAuthCoder;
		IF_NOT(g_pAuthCoder->Init())
			return false;

		g_pDropRuleMap = CDropRuleMap::CreateNew();
		IF_NOT(g_pDropRuleMap && g_pDropRuleMap->Create(pDb))
			return false;

		char	szSQL[1024];
		sprintf(szSQL, "SELECT * FROM %s", _TBL_MAP);
		g_setStaticMap = CStaticMapSet::CreateNew(true);
		IF_NOT_(g_setStaticMap && g_setStaticMap->Create(szSQL, pDb))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", _TBL_TASK);
		g_setTask	= CTaskSet::CreateNew(true);
		IF_NOT_(g_setTask && g_setTask->Create(szSQL, Database()))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", _TBL_ACTION);
		g_setAction	= CActionSet::CreateNew(true);
		IF_NOT_(g_setAction && g_setAction->Create(szSQL, Database()))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", "cq_grade");
		g_pEudemonGradeDataSet = CEudemonGradeDataSet::CreateNew(true);
		IF_NOT(g_pEudemonGradeDataSet && g_pEudemonGradeDataSet->Create(szSQL, Database()))
			return false;

		g_pEudemonRbnRqrSet = new CEudemonRbnRqrSet;
		IF_NOT(g_pEudemonRbnRqrSet && g_pEudemonRbnRqrSet->Create())
			return false;

		sprintf(szSQL, "SELECT * FROM %s", "cq_eudemon_rbn_type");
		g_pEudemonRbnTypeSet = CEudemonRbnTypeSet::CreateNew(true);
		IF_NOT(g_pEudemonRbnTypeSet && g_pEudemonRbnTypeSet->Create(szSQL, Database()))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", _TBL_POINTALLOT);
		g_setAddPoint	= CAddPointSet::CreateNew(true);
		IF_NOT_(g_setAddPoint && g_setAddPoint->Create(szSQL, Database()))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", _TBL_TRACK);
		g_setMagicTrack	= CMagicTrackSet::CreateNew(true);
		IF_NOT (g_setMagicTrack && g_setMagicTrack->Create(szSQL, Database()))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", _TBL_MAGICTYPE);
		g_setMagicType	= CMagicTypeSet::CreateNew(true);
		IF_NOT_(g_setMagicType && g_setMagicType->Create(szSQL, Database()))
			return false;

		CTeam::InitTeamXP(m_idProcess);

		sprintf(szSQL, "SELECT * FROM %s WHERE auto_learn!=0", _TBL_MAGICTYPE);
		g_setAutoMagicType	= CMagicTypeSet::CreateNew(true);
		IF_NOT_(g_setAutoMagicType && g_setAutoMagicType->Create(szSQL, Database()))
			return false;

		IF_NOT(CWantedList::s_WantedList.Create(Database()))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", _TBL_TRAPTYPE);
		g_setTrapType	= CTrapTypeSet::CreateNew(true);
		IF_NOT_(g_setTrapType && g_setTrapType->Create(szSQL, Database()))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", _TBL_MONSTERTYPE);
		g_setMonsterType	= CMonsterTypeSet::CreateNew(true);
		IF_NOT_(g_setMonsterType && g_setMonsterType->Create(szSQL, Database()))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", _TBL_REBIRTH);
		g_setRebirth	= CRebirthSet::CreateNew(true);
		IF_NOT_(g_setRebirth && g_setRebirth->Create(szSQL, Database()))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", _TBL_GENERATOR);
		g_pGeneratorDataSet = CGeneratorDataSet::CreateNew(true);
		IF_NOT_(g_pGeneratorDataSet && g_pGeneratorDataSet->Create(szSQL, Database()))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", "cq_talentgain");
		g_pTalentGainSet = new CTalentGainSet;
		IF_NOT_(g_pTalentGainSet && g_pTalentGainSet->Create(szSQL, Database(), TGDATA_EUDEMON_TYPE))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", "cq_talenttype");
		g_pTalentTypeSet = CTalentTypeSet::CreateNew(true);
		IF_NOT_(g_pTalentTypeSet && g_pTalentTypeSet->Create(szSQL, Database()))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", "cq_bonus_points_type");
		g_pBonusPointTypeSet = new CBonusPointTypeSet;
		IF_NOT_(g_pBonusPointTypeSet && g_pBonusPointTypeSet->Create(szSQL, Database(), BPDATA_ITEMTYPE_ID))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", "cq_eudemon_prize_list");
		g_pEudemonPrizeSet = new CEudemonPrizeSet;
		IF_NOT_(g_pEudemonPrizeSet && g_pEudemonPrizeSet->Create(Database()))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", "cq_eudemon_exchg_egg");
		g_pEudExchgDataSet = new CEudExchgDataSet;
		IF_NOT_(g_pEudExchgDataSet && g_pEudExchgDataSet->Create(szSQL, Database(), EUDEXCHGDATA_ITEMTYPE_ID))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", "cq_collect_rule");
		g_pCollectRuleSet = new CCollectRuleSet;
		IF_NOT_(g_pCollectRuleSet && g_pCollectRuleSet->Create(szSQL, Database(), CRULE_MonsterId))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", "cq_eudemon_pk_type");
		g_pEudDmgDataSet = new CEudDmgDataSet;
		IF_NOT_(g_pEudDmgDataSet && g_pEudDmgDataSet->Create(Database()))
			return false;

		sprintf(szSQL, "SELECT * FROM %s", "cq_eudemon_trainskill_dmg_type");
		g_pEudTrainDmgDataSet = new CEudTrainDmgDataSet;
		IF_NOT_(g_pEudTrainDmgDataSet && g_pEudTrainDmgDataSet->Create(szSQL, Database(), EUDTRAINDMG_DeltaLevel))
			return false;

		g_pBattleLimitSet = new CBattleLimitSet;
		IF_NOT_(g_pBattleLimitSet && g_pBattleLimitSet->Create())
			return false;

		g_pTutorTypeSet = new CTutorTypeSet;
		IF_NOT_(g_pTutorTypeSet && g_pTutorTypeSet->Create())
			return false;

		g_pStudentTypeSet = new CStudentTypeSet;
		IF_NOT_(g_pStudentTypeSet && g_pStudentTypeSet->Create())
			return false;

		g_pSkillType = new CSkillType;
		IF_NOT_(g_pSkillType && g_pSkillType->Create(Database()))
			return false;

		g_pItemAddition	= CItemAddition::CreateNew();
		IF_NOT(g_pItemAddition && g_pItemAddition->Create(pDb))
			return false;

		g_pBegTradeMgr = new CBegTradeMgr;
		IF_NOT(g_pBegTradeMgr && g_pBegTradeMgr->Create(pDb))
			return false;
		g_pBegTradeMgr->m_idProcess = m_idProcess;

		g_pFamilyMgr = CFamilyMgr::CreateNew(m_idProcess);
		IF_NOT(g_pFamilyMgr && g_pFamilyMgr->Create())
			return false;

		g_pBeautyBeastMgr = new CBeautyBeastManager;
		IF_NOT(g_pBeautyBeastMgr)
			return false;

		g_pMerge = new CMerge;
		IF_NOT(g_pMerge && g_pMerge->Create())
			return false;

		g_pTotemTypeDataSet = CTotemTypeDataSet::CreateNew();
		IF_NOT(g_pTotemTypeDataSet && g_pTotemTypeDataSet->Create(pDb))
			return false;

		g_pVariableSet = new CVariableSet;
		IF_NOT(g_pVariableSet)
			return false;

		g_pQuizDataSet = new CQuizDataSet;
		IF_NOT(g_pQuizDataSet && g_pQuizDataSet->Create(pDb))
			return false;

		g_pEmoneyTrace = new CEmoneyTrace;
		IF_NOT(g_pEmoneyTrace)
			return false;

		g_pCastleBuildTypeSet = new CCastleBuildTypeSet;
		IF_NOT(g_pCastleBuildTypeSet && g_pCastleBuildTypeSet->Create(pDb))
			return false;

		g_pCastleLevReqSet = new CCastleLevReqSet;
		IF_NOT(g_pCastleLevReqSet && g_pCastleLevReqSet->Create(pDb))
			return false;

		g_pDynaSortMgr = new CDynaSortMgr;
		IF_NOT(g_pDynaSortMgr && g_pDynaSortMgr->Create())
			return false;

		g_pTutorexpManager = new CTutorexpManager;
		IF_NOT(g_pTutorexpManager)
			return false;

		g_pOfficialType = new COfficialType;
		IF_NOT(g_pOfficialType && g_pOfficialType->Create(Database()))
			return false;

		g_pLostItemMgr = new CLostItemMgr;
		IF_NOT(g_pLostItemMgr && g_pLostItemMgr->Create())
			return false;

		g_pCounterMgr = new CCounterMgr;
		IF_NOT(g_pCounterMgr && g_pCounterMgr->Create())
			return false;

		g_pPKBonusDataSet = new CPKBonusDataSet;
		IF_NOT(g_pPKBonusDataSet && g_pPKBonusDataSet->Create(Database()))
			return false;

		g_pSoulValueLevSet = new CSoulValueLevSet;
		IF_NOT(g_pSoulValueLevSet && g_pSoulValueLevSet->Create())
			return false;

		g_pNewTrainMgr = new CNewTrainMgr;
		IF_NOT(g_pNewTrainMgr && g_pNewTrainMgr->Create())
			return false;

		g_pVirtualTime = new CVirtualTime;
		IF_NOT(g_pVirtualTime && g_pVirtualTime->Create())
			return false;

		g_pAdNpcSet = new CAdNpcSet;
		IF_NOT(g_pAdNpcSet)
			return false;

		g_pIPAddrSet = new CIPAddrSet;
		IF_NOT(g_pIPAddrSet && g_pIPAddrSet->Create())
			return false;

		g_pSquareDealSub = new CSquareDealSub;
		IF_NOT(g_pSquareDealSub && g_pSquareDealSub->Create())
			return false;

		g_pSusPunishSet = new CSusPunishSet;
		IF_NOT(g_pSusPunishSet && g_pSusPunishSet->Create())
			return false;

		g_pSusPunishTypeSet = new CSusPunishTypeSet;
		IF_NOT(g_pSusPunishTypeSet && g_pSusPunishTypeSet->Create())
			return false;

		g_pPkItemDataSet = new CPkItemDataSet;
		IF_NOT(g_pPkItemDataSet && g_pPkItemDataSet->Create(pDb))
			return false;

		g_pPKItemDataDetail = CPKItemDataDetail::CreateNew();
		IF_NOT(g_pPKItemDataDetail && g_pPKItemDataDetail->Create(pDb))
			return false;

		g_pVarDataSet = CVarDataSet::CreateNew();
		IF_NOT(g_pVarDataSet && g_pVarDataSet->Create(pDb))
			return false;
	}
	CMapManager* pMapManager = new CMapManager(m_idProcess);
	if (!pMapManager || !pMapManager->Create())
	{
		ASSERT(!"pMapManager->Create");
		return false;
	}
	g_pMapManager = pMapManager->GetInterface();

	CRoleManager* pRoleManager = new CRoleManager(m_idProcess);
	if (!pRoleManager || !pRoleManager->Create())
	{
		ASSERT(!"pRoleManager->Create");
		return false;
	}
	m_pRoleManager = pRoleManager->GetInterface();
	CHECKF(g_pRoleManager == NULL);
	g_pRoleManager = m_pRoleManager;

	CUserManager* pUserManager = new CUserManager(m_idProcess);
	if (!pUserManager || !pUserManager->Create())
	{
		ASSERT(!"pUserManager->Create");
		return false;
	}
	m_pUserManager = pUserManager->GetInterface();
	CHECKF(g_pUserManager == NULL);
	g_pUserManager = m_pUserManager;

	m_pSynManager = new CSynManager(m_idProcess);
	CHECKF(m_pSynManager && g_pSynManager == NULL);
	g_pSynManager = m_pSynManager;
	if (!m_pSynManager || !m_pSynManager->Create())
	{
		ASSERT(!"m_pSynManager->Create");
		return false;
	}

	CBoothMgr* pBoothMgr = CBoothMgr::CreateNew();
	if(!pBoothMgr)
	{
		ASSERT(!"CBoothMgr::CreateNew()");
		return false;
	}
	m_pBoothMgr = pBoothMgr;

	m_pSynWarMgr = new CSynWarMgr;
	IF_NOT(m_pSynWarMgr && m_pSynWarMgr->Create(m_idProcess))
	{
		ASSERT(!"m_pSynWarMgr->Create");
		return false;
	}

	g_pCastleMgr = CCastleMgr::CreateNew();
	IF_NOT(g_pCastleMgr && g_pCastleMgr->Create())
	{
		ASSERT(!"CCastleMgr::CreateNew()");
		return false;
	}

	g_pCastleLandPointMgr = new CCastleLandPointMgr;
	IF_NOT(g_pCastleLandPointMgr)
	{
		ASSERT(!"CCastleLandPointMgr->Create");
		return false;
	}

	CNpcManager* pNpcManager = new CNpcManager(m_idProcess);
	if (!pNpcManager || !pNpcManager->Create())
	{
		ASSERT(!"pNpcManager->Create");
		return false;
	}
	m_pNpcManager = pNpcManager->GetInterface();

	m_pLeaveWord = new CLeaveWord();
	CHECKF(m_pLeaveWord && g_pLeaveWord == NULL);
	g_pLeaveWord = m_pLeaveWord;
	if (!m_pLeaveWord || !m_pLeaveWord->Create(m_idProcess))
	{
		ASSERT(!"m_pLeaveWord->Create");
		return false;
	}

	m_pGameAction = CGameAction::CreateNew(m_idProcess);
	if (!m_pGameAction )
	{
		ASSERT(!"m_pGameAction->Create");
		return false;
	}
	CHECKF(g_pGameAction == NULL);
	g_pGameAction = m_pGameAction;

	m_pMercenaryTask = CMercenaryTask::CreateNew();
	IF_NOT(m_pMercenaryTask && m_pMercenaryTask->Create(m_idProcess))
		return false;

    m_pAnnounce = CAnnounce::CreateNew(m_idProcess);
	if(!m_pAnnounce)
	{
		ASSERT(!"CAnnounce::CreateNew()");
		return false;
	}

	m_pBout = new CBout;
	IF_NOT(m_pBout && m_pBout->Create(m_idProcess))
		return false;

	m_pPKGameMgr = new CPKGameMgr;
	IF_NOT(m_pPKGameMgr && m_pPKGameMgr->Create(m_idProcess))
		return false;

	g_pQuizManager = new CQuizManager;
	IF_NOT(g_pQuizManager && g_pQuizManager->Create())
		return false;

	m_pMessagePublish = new CMessagePublish;
	IF_NOT(m_pMessagePublish && m_pMessagePublish->Create(Database(), m_idProcess))
		return false;
	g_pMessagePublish = m_pMessagePublish;

	m_pAdvertManager = new CAdvertManager;
	IF_NOT(m_pAdvertManager && m_pAdvertManager->Create(Database(), m_idProcess))
		return false;

	const int INTERVAL_EVENT = 60;
	m_tmEvent.Startup(INTERVAL_EVENT);
	m_tmHourly.Startup(3600);
	g_pItemCache = new CRecordCacheItem;
	IF_NOT(g_pItemCache && g_pItemCache->Create(Database()))
		return false;

	m_pFamilyFightMgr = CFamilyFightMgr::CreateNew(m_idProcess);
	IF_NOT(m_pFamilyFightMgr && m_pFamilyFightMgr->Create())
		return false;

	m_pDonationSortMgr = new CDonationDynaSortMgr;
	IF_NOT(m_pDonationSortMgr && m_pDonationSortMgr->Create(m_idProcess))
		return false;

	m_pOnlineEudemonMgr = new COnlineEudemonMgr;
	IF_NOT(m_pOnlineEudemonMgr && m_pOnlineEudemonMgr->Create(m_idProcess))
		return false;

	m_pRemoteBoothMgr = new CRemoteBoothMgr;
	IF_NOT(m_pRemoteBoothMgr)
		return false;

	g_pMgcFieldMgr = new CMagicFieldMgr;
	IF_NOT(g_pMgcFieldMgr && g_pMgcFieldMgr->Create())
		return false;

	g_pPresentExpBall = new CPresentExpBall;
	IF_NOT(g_pPresentExpBall)
		return false;

	g_pDataInterim = new CDataInterim;
	IF_NOT(g_pDataInterim)
		return false;

	g_pStatis = (CStatis*)calloc(1, sizeof(CStatis));
	IF_NOT(g_pStatis)
		return false;

	g_pSuspicionMgr = new CSuspicionMgr;
	IF_NOT(g_pSuspicionMgr && g_pSuspicionMgr->Create())
		return false;

	g_pPKItemMgr = new CPKItemMgr;
	IF_NOT(g_pPKItemMgr && g_pPKItemMgr->Create())
		return false;
	g_pStrChecker = new CStrChecker;
	IF_NOT(g_pStrChecker && g_pStrChecker->Create(Database()))
		return false;

	return true;
}
#include "AINpc.h"
bool CMapGroup::Startup()
{
	SynManager()->CheckSynRelation();
	EmoneyTrace()->Startup();
	return true;
}

void	ClearFlowerTable();		static void	PrintStatis();
void CMapGroup::Destroy()
{
	ClearFlowerTable();
	if(m_idProcess == MSGPORT_MAPGROUP_FIRST)
	{
		SAFE_RELEASE (g_pBeautyBeastMgr);
		SAFE_DELETE (g_pMerge);
		if(g_pEmoneyTrace)	g_pEmoneyTrace->Finish();
		PrintStatis();
	}
	SAFE_RELEASE (m_pMercenaryTask);
	SAFE_RELEASE (m_pGameAction);
	SAFE_RELEASE (m_pLeaveWord);
	SAFE_RELEASE (m_pNpcManager);
	SAFE_RELEASE (m_pUserManager);
	SAFE_RELEASE (m_pRoleManager);
	SAFE_RELEASE (m_pSynManager);
	SAFE_RELEASE (g_pMapManager);
	SAFE_RELEASE (m_pAnnounce);
	SAFE_RELEASE (m_pMessagePublish);
	SAFE_RELEASE (m_pAdvertManager);
	SAFE_RELEASE (m_pBout);
	SAFE_RELEASE (m_pPKGameMgr);
	SAFE_RELEASE (m_pFamilyFightMgr);
	SAFE_RELEASE (m_pDonationSortMgr);
	SAFE_RELEASE (m_pOnlineEudemonMgr);
	SAFE_RELEASE (m_pRemoteBoothMgr);
	SAFE_RELEASE (m_pBoothMgr);
	SAFE_RELEASE (m_pSynWarMgr);

	if(m_idProcess == MSGPORT_MAPGROUP_FIRST)
	{
		CMonster::PoolDestroy();
		CWantedList::s_WantedList.Release();

		SAFE_RELEASE (g_pDynaSortMgr);
		SAFE_RELEASE (g_pTutorexpManager);
		SAFE_RELEASE (g_pCastleLandPointMgr);
		SAFE_RELEASE (g_pCastleMgr);

		SAFE_RELEASE (g_setRebirth);
		SAFE_RELEASE (g_setMonsterType);
		SAFE_RELEASE (g_setTrapType);
		SAFE_RELEASE (g_setMagicTrack);
		SAFE_RELEASE (g_setAutoMagicType);
		SAFE_RELEASE (g_setMagicType);
		SAFE_RELEASE (g_setAddPoint);
		SAFE_RELEASE(g_setAction);
		SAFE_RELEASE(g_setTask);
		SAFE_RELEASE (g_setStaticMap);
		SAFE_RELEASE (g_pItemType);
		SAFE_RELEASE (g_pAuthCoder);
		SAFE_RELEASE (g_pDropRuleMap);
		SAFE_RELEASE (g_pItemAddition);
		SAFE_RELEASE (g_pLevExpSet);
		SAFE_RELEASE (g_pLotteryDataSet);
		SAFE_RELEASE (g_pEudAuxRbnRqrDataSet);
		SAFE_RELEASE (g_pShopPriceDataSet);
		SAFE_RELEASE (g_pBusinessBankDataSet);
		SAFE_RELEASE (g_pBusinessDataSet);
		SAFE_RELEASE (g_pDropRuleDataSet);
		SAFE_RELEASE (g_pConfigSet);
		SAFE_RELEASE (g_pEudemonGradeDataSet);
		SAFE_RELEASE (g_pEudemonRbnRqrSet);
		SAFE_RELEASE (g_pEudemonRbnTypeSet);
		SAFE_RELEASE (g_pDisdainDataSet);
		SAFE_RELEASE (g_pGeneratorDataSet);
		SAFE_RELEASE (g_pTalentGainSet);
		SAFE_RELEASE (g_pTalentTypeSet);
		SAFE_RELEASE (g_pBonusPointTypeSet);
		SAFE_RELEASE (g_pEudemonPrizeSet);
		SAFE_RELEASE (g_pEudExchgDataSet);
		SAFE_RELEASE (g_pCollectRuleSet);
		SAFE_RELEASE (g_pEudDmgDataSet);
		SAFE_RELEASE (g_pEudTrainDmgDataSet);
		SAFE_RELEASE (g_pBattleLimitSet);
		SAFE_RELEASE (g_pTutorTypeSet);
		SAFE_RELEASE (g_pStudentTypeSet);
		SAFE_RELEASE (g_pCharmSortMgr);
		SAFE_RELEASE (g_pSkillType);
		SAFE_RELEASE (g_pBegTradeMgr);
		SAFE_RELEASE (g_pFamilyMgr);
		SAFE_RELEASE (g_pItemCache);
		SAFE_RELEASE (g_pTotemTypeDataSet);
		SAFE_RELEASE (g_pVariableSet);
		SAFE_RELEASE (g_pQuizDataSet);
		SAFE_RELEASE (g_pQuizManager);
		SAFE_RELEASE (g_pEmoneyTrace);
		SAFE_RELEASE (g_pCastleBuildTypeSet);
		SAFE_RELEASE (g_pCastleLevReqSet);
		SAFE_RELEASE (g_pMgcFieldMgr);
		SAFE_RELEASE (g_pPresentExpBall);
		SAFE_RELEASE (g_pDataInterim);
		SAFE_RELEASE (g_pOfficialType);
		SAFE_RELEASE (g_pLostItemMgr);
		SAFE_RELEASE (g_pCounterMgr);
		SAFE_RELEASE (g_pPKBonusDataSet);
		SAFE_RELEASE (g_pSoulValueLevSet);
		SAFE_RELEASE (g_pNewTrainMgr);
		SAFE_RELEASE (g_pVirtualTime);
		SAFE_RELEASE (g_pAdNpcSet);
		SAFE_RELEASE (g_pIPAddrSet);
		SAFE_RELEASE (g_pSquareDealSub);

		SAFE_RELEASE (g_pSuspicionMgr);
		SAFE_RELEASE (g_pSusPunishSet);
		SAFE_RELEASE (g_pSusPunishTypeSet);

		SAFE_RELEASE (g_pPKItemMgr);
		SAFE_RELEASE (g_pPKItemDataDetail);
		SAFE_RELEASE (g_pPkItemDataSet);

		SAFE_RELEASE (g_pVarDataSet);

		SAFE_RELEASE (g_pStrChecker);
		free(g_pStatis);
		g_pStatis = NULL;
	}
	SAFE_RELEASE (m_pDynaMapDataDefault);
	SAFE_RELEASE (m_pDynaNpcDataDefault);
	SAFE_RELEASE (m_pPetDataDefault);
	SAFE_RELEASE (m_pSynAttrDataDefault);
	SAFE_RELEASE (m_pSynDataDefault);
	SAFE_RELEASE (m_pMagicDataDefault);
	SAFE_RELEASE (m_pUserWeaponSkillDefault);
	SAFE_RELEASE (m_pGameItemDataDefault);
	SAFE_RELEASE (m_pUserDataDefault);
	SAFE_RELEASE (m_pGameMapDataDefault);
}
static void PrintStatis()
{	if(g_pStatis) {	::SysLogSave("GStatis", "status to aisrv times:%u.", g_pStatis->m_dwPart1);	::SysLogSave("GStatis", "UpEquipmentLevel times:%u.", g_pStatis->m_dwPart2);	::SysLogSave("GStatis", "SetEudemonChkSum times:%u.", g_pStatis->m_dwPart11);	}	}
int	g_timerTrigger[3]	= { 3, 22, 0 };
void CMapGroup::OnTimer(time_t tCurr)
{
	DWORD	dwTime	= ::TimeGet(TIME_MINUTE);
	int		nHour	= (dwTime / 100) % 100;
	int		nMinute	= dwTime % 100;
	if(g_timerTrigger[0] == nHour && g_timerTrigger[1] == nMinute)
		g_timerTrigger[2]	= 0;
	else
	{
		g_timerTrigger[0]	= nHour;
		g_timerTrigger[1]	= nMinute;
		g_timerTrigger[2]	= 1;
	}

	DEBUG_TRY
	VarDataSet()->OnTimer(g_timerTrigger);
	DEBUG_CATCH("VarDataSet()->OnTimer();")

	DEBUG_TRY
	DEADLOOP_CHECK(PID, "RoleManager()->OnTimer")
	RoleManager()->OnTimer(tCurr, g_timerTrigger);
	DEBUG_CATCH("RoleManager()->OnTimer(tCurr);")

	DEBUG_TRY
	DEADLOOP_CHECK(PID, "MapManager()->OnTimer")
	MapManager()->OnTimer(tCurr);
	DEBUG_CATCH("MapManager()->OnTimer(tCurr);")

	DEBUG_TRY
	DEADLOOP_CHECK(PID, "UserManager()->OnTimer")
	UserManager()->OnTimer(tCurr);
	DEBUG_CATCH("UserManager()->OnTimer(tCurr);")

	DEBUG_TRY
	DEADLOOP_CHECK(PID, "LeaveWord()->OnTimer")
	LeaveWord()->OnTimer(tCurr);
	DEBUG_CATCH("LeaveWord()->OnTimer(tCurr);")

	DEBUG_TRY
	DEADLOOP_CHECK(PID, "ProcessEvent")
	clock_t	tStart = clock();

	if (m_tmEvent.ToNextTime())
		this->ProcessEvent();

	clock_t tUsed = clock()-tStart;
	if(tUsed > 1000)
		ASSERT(!"EVENT定时任务超时!");
	DEBUG_CATCH("ProcessEvent();")

	DEBUG_TRY
	DEADLOOP_CHECK(PID, "MercenaryTask()->OnTimer")
	MercenaryTask()->OnTimer(tCurr);
	DEBUG_CATCH("MercenaryTask()->Ontimer(tCurr);")

	DEBUG_TRY
	MessagePublish()->OnTimer();
	DEBUG_CATCH("MessagePublish()->Ontimer(tCurr);")

	DEBUG_TRY
	::MapGroup(PID)->GetAdvertManager()->OnTimer();
	DEBUG_CATCH("AdvertManager()->OnTimer(tCurr);")

	DEBUG_TRY
	if(m_tmHourly.ToNextTime())
		BusinessBankDataSet()->SaveAll();
	DEBUG_CATCH("SaveBankData")

	DEBUG_TRY
	::MapGroup(PID)->GetPKGameMgr()->OnTimer(tCurr);
	DEBUG_CATCH("PKGameMgr()->OnTimer(tCurr);")

	DEBUG_TRY
	BegTradeManager()->OnTimer();
	DEBUG_CATCH("BegTradeManager()->OnTimer(tCurr);")

	DEBUG_TRY
	QuizManager()->OnTimer(tCurr);
	DEBUG_CATCH("QuizMgr()->OnTimer(tCurr);")

	DEBUG_TRY
	SynManager()->OnTimer();
	DEBUG_CATCH("SynManager()->OnTimer();")

	DEBUG_TRY
	::MapGroup(PID)->GetFamilyFightMgr()->OnTimer(g_timerTrigger);
	DEBUG_CATCH("FamilyFightMgr()->OnTimer(&g_timerTrigger);")

	DEBUG_TRY
	::MapGroup(PID)->GetRemoteBoothMgr()->OnTimer();
	DEBUG_CATCH("RemoteBoothMgr()->OnTimer();")

	DEBUG_TRY
	::MapGroup(PID)->GetSynWarMgr()->OnTimer(tCurr);
	DEBUG_CATCH("SynWarMgr()->OnTimer();")

	DEBUG_TRY
	MgcFieldMgr()->OnTimer();
	DEBUG_CATCH("MagicFieldMgr()->OnTimer();")

	DEBUG_TRY
	PresentExpBall()->OnTimer(tCurr);
	DEBUG_CATCH("PresentExpBall()->OnTimer();")

	DEBUG_TRY
	DataInterim()->OnTimer(tCurr);
	DEBUG_CATCH("DataInterim()->OnTimer();")

	DEBUG_TRY
	LostItemMgr()->OnTimer();
	DEBUG_CATCH("LostItemMgr()->OnTimer();")

	DEBUG_TRY
	CounterMgr()->OnTimer();
	DEBUG_CATCH("CounterMgr()->OnTimer();")

	DEBUG_TRY
	NewTrainMgr()->OnTimer(tCurr);
	DEBUG_CATCH("NewTrainMgr()->OnTimer();")

	DEBUG_TRY
	VirtualTime()->OnTimer();
	DEBUG_CATCH("VirtualTime()->OnTimer();")

	DEBUG_TRY
	SuspicionMgr()->OnTimer();
	DEBUG_CATCH("SuspicionMgr()->OnTimer();")

}

BOOL CMapGroup::CheckTime(const DWORD dwType, const char* pszParam)
{
	if (!pszParam)
		return false;

	time_t ltime;
	time( &ltime );

	struct tm *pTime;
	pTime = localtime( &ltime );

	int nCurYear, nCurMonth, nCurDay, nCurWeekDay, nCurYearDay, nCurHour, nCurMinute;
	nCurYear	=pTime->tm_year+1900;
	nCurMonth	=pTime->tm_mon+1;
	nCurDay		=pTime->tm_mday;
	nCurWeekDay	=pTime->tm_wday;
	nCurYearDay	=pTime->tm_yday;
	nCurHour	=pTime->tm_hour;
	nCurMinute	=pTime->tm_min;

	int nYear0=0, nMonth0=0, nDay0=0, nHour0=0, nMinute0=0;
	int nYear1=0, nMonth1=0, nDay1=0, nHour1=0, nMinute1=0;

	if (dwType == 0)
	{
		if (10 == sscanf(pszParam, "%d-%d-%d %d:%d %d-%d-%d %d:%d",
			&nYear0, &nMonth0, &nDay0, &nHour0, &nMinute0,
			&nYear1, &nMonth1, &nDay1, &nHour1, &nMinute1))
		{
			struct tm time0, time1;
			memset(&time0, 0L, sizeof(tm));
			memset(&time1, 0L, sizeof(tm));

			time0.tm_year	=nYear0-1900;
			time0.tm_mon	=nMonth0-1;
			time0.tm_mday	=nDay0;
			time0.tm_hour	=nHour0;
			time0.tm_min	=nMinute0;
			time0.tm_isdst	=pTime->tm_isdst;

			time1.tm_year	=nYear1-1900;
			time1.tm_mon	=nMonth1-1;
			time1.tm_mday	=nDay1;
			time1.tm_hour	=nHour1;
			time1.tm_min	=nMinute1;
			time1.tm_sec	=59;
			time1.tm_isdst	=pTime->tm_isdst;

			time_t t0	=mktime(&time0);
			time_t t1	=mktime(&time1);

			if (ltime >= t0 && ltime<= t1)
				return true;
		}
	}
	else if (dwType == 1)
	{
		if (8 == sscanf(pszParam, "%d-%d %d:%d %d-%d %d:%d",
			&nMonth0, &nDay0, &nHour0, &nMinute0,
			&nMonth1, &nDay1, &nHour1, &nMinute1))
		{
			struct tm time0, time1;
			memset(&time0, 0L, sizeof(tm));
			memset(&time1, 0L, sizeof(tm));

			time0.tm_year	=pTime->tm_year;
			time0.tm_mon	=nMonth0-1;
			time0.tm_mday	=nDay0;
			time0.tm_hour	=nHour0;
			time0.tm_min	=nMinute0;
			time0.tm_isdst	=pTime->tm_isdst;

			time1.tm_year	=pTime->tm_year;
			time1.tm_mon	=nMonth1-1;
			time1.tm_mday	=nDay1;
			time1.tm_hour	=nHour1;
			time1.tm_min	=nMinute1;
			time1.tm_sec	=59;
			time1.tm_isdst	=pTime->tm_isdst;

			time_t t0	=mktime(&time0);
			time_t t1	=mktime(&time1);

			if (ltime >= t0 && ltime<= t1)
				return true;
		}
	}
	else if (dwType == 2)
	{
		if (6 == sscanf(pszParam, "%d %d:%d %d %d:%d",
			&nDay0, &nHour0, &nMinute0,
			&nDay1, &nHour1, &nMinute1))
		{
			struct tm time0, time1;
			memset(&time0, 0L, sizeof(tm));
			memset(&time1, 0L, sizeof(tm));

			time0.tm_year	=pTime->tm_year;
			time0.tm_mon	=pTime->tm_mon;
			time0.tm_mday	=nDay0;
			time0.tm_hour	=nHour0;
			time0.tm_min	=nMinute0;
			time0.tm_isdst	=pTime->tm_isdst;

			time1.tm_year	=pTime->tm_year;
			time1.tm_mon	=pTime->tm_mon;
			time1.tm_mday	=nDay1;
			time1.tm_hour	=nHour1;
			time1.tm_min	=nMinute1;
			time1.tm_sec	=59;
			time1.tm_isdst	=pTime->tm_isdst;

			time_t t0	=mktime(&time0);
			time_t t1	=mktime(&time1);

			if (ltime >= t0 && ltime<= t1)
				return true;
		}
	}
	else if (dwType == 3)
	{
		if (6 == sscanf(pszParam, "%d %d:%d %d %d:%d",
			&nDay0, &nHour0, &nMinute0,
			&nDay1, &nHour1, &nMinute1))
		{
			DWORD timeNow	=nCurWeekDay*24*60+nCurHour*60+nCurMinute;
			if (timeNow >= nDay0*24*60+nHour0*60+nMinute0 &&
					timeNow <= nDay1*24*60+nHour1*60+nMinute1)
			{
				return true;
			}
		}
	}
	else if (dwType == 4)
	{
		if (4 == sscanf(pszParam, "%d:%d %d:%d",
			&nHour0, &nMinute0,
			&nHour1, &nMinute1))
		{
			DWORD timeNow	=nCurHour*60+nCurMinute;
			if (timeNow >= nHour0*60+nMinute0 &&
					timeNow <= nHour1*60+nMinute1)
			{
				return true;
			}
		}
	}
	else if (dwType == 5)
	{
		if (2 == sscanf(pszParam, "%d %d",
			&nMinute0,
			&nMinute1))
		{
			if (nCurMinute >= nMinute0 && nCurMinute <= nMinute1)
			{
				return true;
			}
		}
	}

	return false;
}

void CMapGroup::ProcessEvent(void)
{
	CONST OBJID ID_EVENT_BEGIN	= 2000000;
	CONST DWORD MAX_EVENT		= 100;

	OBJID idBegin = ID_EVENT_BEGIN;
	for (OBJID id=idBegin; id<idBegin+MAX_EVENT; id++)
	{
		if (ActionSet()->GetObj(id))
			GameAction()->ProcessAction(id);
	}
}

bool CMapGroup::SendClientMsg(SOCKET_ID idSocket, CNetMsg* pMsg)
{
	pMsg->AppendInfo(m_idProcess, idSocket, ID_NONE);
	return m_pSocket->SendMsg(pMsg);
}

bool CMapGroup::SendNpcMsg(OBJID idNpc, CNetMsg* pMsg)
{
	pMsg->AppendInfo(m_idProcess, SOCKET_NONE, idNpc);
	return m_pSocket->SendMsg(pMsg);
}

#include "ClusterMsg.h"
bool CMapGroup::SendClientMsgList(void* pInfo)
{
	ClusterMsg_t* pMsg = *(ClusterMsg_t**)pInfo;
	return m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_SENDCLIENTMSG_LIST, BUFFER_TYPE(sizeof(ClusterMsg_t)-1 + pMsg->msgSize + pMsg->numSockets*sizeof(SOCKET_ID)), (char*)pInfo + 8);
}

bool CMapGroup::SendAllClientMsg(void* pInfo)
{
	ClusterMsg_t* pMsg = *(ClusterMsg_t**)pInfo;
	return m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_SENDALLCLIENTMSG, BUFFER_TYPE(sizeof(ClusterMsg_t)-1 + pMsg->msgSize + pMsg->numSockets*sizeof(SOCKET_ID)), (char*)pInfo + 8);
}

bool CMapGroup::SendBroadcastMsg(CNetMsg* pMsg)
{
	for(int i = MSGPORT_MAPGROUP_FIRST; i < m_pMsgPort->GetSize(); i++)
	{
		if(i != m_idProcess)
		{
			MESSAGESTR	buf;
			CLIENTMSG_PACKET0* pPacket = (CLIENTMSG_PACKET0*)buf;
			pPacket->idSocket	= pMsg->GetSocketID();
			pPacket->idPacket	= pMsg->GetType();
			memcpy(pPacket->buf, pMsg->GetBuf(), pMsg->GetSize());
			pPacket->nSize		= pMsg->GetSize();
			m_pMsgPort->Send(i, MAPGROUP_BROADCASTMSG, STRUCT_TYPE(buf), pPacket);
		}
	}
	return true;
}

bool CMapGroup::TransmitMsg(CNetMsg* pMsg, SOCKET_ID idSocket, OBJID idNpc)
{
	ASSERT(idSocket != SOCKET_NONE || idNpc != ID_NONE);

	MESSAGESTR	buf;
	TRANSMSG_PACKET0* pPacket = (TRANSMSG_PACKET0*)buf;
	pPacket->idSocket	= idSocket;
	pPacket->idNpc		= idNpc;
	pPacket->idPacket	= pMsg->GetType();
	memcpy(pPacket->buf, pMsg->GetBuf(), pMsg->GetSize());
	pPacket->nSize		= pMsg->GetSize();
	pPacket->nTrans		= pMsg->GetTransData();
	for(int i = MSGPORT_MAPGROUP_FIRST; i < m_pMsgPort->GetSize(); i++)
	{
		if(i != m_idProcess)
			m_pMsgPort->Send(i, MAPGROUP_TRANSMITMSG, STRUCT_TYPE(buf), pPacket);
	}
	return true;
}

void CMapGroup::RemoteCall(REMOTE_CALL0* pInfo,bool bSendToLocal)
{
	for(int i = MSGPORT_MAPGROUP_FIRST; i < m_pMsgPort->GetSize(); i++)
	{
		if (i != m_idProcess || bSendToLocal)
			m_pMsgPort->Send(i, MAPGROUP_REMOTECALL, BUFFER_TYPE(pInfo->nSize), pInfo);
	}
}

bool CMapGroup::TransmitWorldMsg(CNetMsg* pMsg)
{
	MESSAGESTR	buf;
	TRANSMSG_PACKET0* pPacket = (TRANSMSG_PACKET0*)buf;
	pPacket->idSocket	= pMsg->GetSocketID();
	pPacket->idNpc		= pMsg->GetNpcID();
	pPacket->idPacket	= pMsg->GetType();
	memcpy(pPacket->buf, pMsg->GetBuf(), pMsg->GetSize());
	pPacket->nSize		= pMsg->GetSize();
	pPacket->nTrans		= pMsg->GetTransData();

	m_pMsgPort->Send(MSGPORT_WORLD, WORLD_TRANSMITMSG, STRUCT_TYPE(buf), pPacket);
	return true;
}

bool CMapGroup::TransmitWorldMsg(CNetMsg* pMsg, LPCTSTR szName)
{
	MESSAGESTR	buf;
	USERNAMEMSG_PACKET0* pPacket = (USERNAMEMSG_PACKET0*)buf;
	pPacket->idSocket	= pMsg->GetSocketID();
	pPacket->idPacket	= pMsg->GetType();
	memcpy(pPacket->buf, pMsg->GetBuf(), pMsg->GetSize());
	pPacket->nSize		= pMsg->GetSize();
	SafeCopy(pPacket->szName, szName, _MAX_NAMESIZE);
	m_pMsgPort->Send(MSGPORT_WORLD, WORLD_USERNAMEMSG, STRUCT_TYPE(buf), pPacket);

	return true;
}

bool CMapGroup::TransmitWorldMsg(CNetMsg* pMsg, OBJID idUser)
{
	MESSAGESTR	buf;
	USERIDMSG_PACKET0* pPacket = (USERIDMSG_PACKET0*)buf;
	pPacket->idSocket	= pMsg->GetSocketID();
	pPacket->idPacket	= pMsg->GetType();
	memcpy(pPacket->buf, pMsg->GetBuf(), pMsg->GetSize());
	pPacket->nSize		= pMsg->GetSize();
	pPacket->idUser		= idUser;
	m_pMsgPort->Send(MSGPORT_WORLD, WORLD_USERIDMSG, STRUCT_TYPE(buf), pPacket);

	return true;
}

bool CMapGroup::SendSocketUserInfo(PROCESS_ID idProcess, SOCKET_ID idSocket, UserInfoStruct* pInfo)
{
	MESSAGESTR	buf;
	ST_USERCHANGEMAPGORUP* pPacket = (ST_USERCHANGEMAPGORUP*)buf;
	pPacket->idSocket	= idSocket;
	memcpy(&pPacket->info, pInfo, sizeof(UserInfoStruct));
	return m_pMsgPort->Send(idProcess, MAPGROUP_SOCKETUSERINFO, STRUCT_TYPE(ST_USERCHANGEMAPGORUP), &buf);
}

bool CMapGroup::SendObjInfo(PROCESS_ID idProcess, OBJID idUser, INFO_ID nInfoID, void* pInfo, int nSize)
{
	CHECKF(nInfoID > INFO_NONE && nInfoID < 20);
	MESSAGESTR	buf;
	CHANGEMAPGORUP_INFO0* pPacket		= (CHANGEMAPGORUP_INFO0*)buf;
	pPacket->idUser		= idUser;
	pPacket->nInfoType	= nInfoID;
	memcpy(&pPacket->info, pInfo, nSize);
	return m_pMsgPort->Send(idProcess, MAPGROUP_SENDOBJINFO, STRUCT_TYPE(buf), pPacket);
}

bool CMapGroup::SetNpcProcessID(OBJID idNpc, bool bAddNew)
{
	ASSERT(!"SetNpcProcessID");
	return false;
}

bool CMapGroup::ChangeMapGroup(PROCESS_ID idProcess, OBJID idUser, OBJID idMap, int nPosX, int nPosY)
{
	ST_CHANGEMAPGROUP	st;
	st.idUser	= idUser;
	st.idMap	= idMap;
	st.nPosX	= nPosX;
	st.nPosY	= nPosY;
	return m_pMsgPort->Send(idProcess, MAPGROUP_CHANGEMAPGROUP, STRUCT_TYPE(ST_CHANGEMAPGROUP), &st);
}

bool CMapGroup::PrintText			(LPCTSTR szText)
{
	return m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(szText), szText);
}

bool CMapGroup::CloseSocket(SOCKET_ID idSocket, DWORD nType, const char* pszDesc)
{
	return m_pSocket->CloseSocket(idSocket, nType, pszDesc);
}

bool CMapGroup::SendCloseKernel(int nPort, SOCKET_ID idSocket, int nReason, const char* pszText)
{
	CLOSEKERNEL_PACKET0	buf;
	buf.idSocket	= idSocket;
	buf.nReason		= nReason;
	buf.szText[0]	= 0;
	if(pszText && *pszText)
		SafeCopy(buf.szText, pszText, sizeof(buf.szText));
	m_pMsgPort->Send(nPort, KERNEL_CLOSEKERNEL, STRUCT_TYPE(buf), &buf);
	return true;
}

bool CMapGroup::CloseMapGroup(SOCKET_ID idGmSocket)
{
	return m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_BREAKALLCONNECT, VARTYPE_INT, &idGmSocket);

	RoleManager()->SaveAll();
}

bool CMapGroup::ChangeTeam(int nAction, OBJID idTeam, OBJID idUser, int nData)
{
	ST_CHANGETEAM	st;
	st.nAction	= nAction;
	st.idTeam	= idTeam;
	st.idUser	= idUser;
	st.nData	= nData;
	for(int i = MSGPORT_MAPGROUP_FIRST; i < m_pMsgPort->GetSize(); i++)
	{
		if(i != m_idProcess)
			m_pMsgPort->Send(i, MAPGROUP_CHANGETEAM, STRUCT_TYPE(st), &st);
	}
	return true;
}

void CMapGroup::ModifyNpc(OBJID idNpc, LPCTSTR szField, LPCTSTR szData)
{
	char	buf[1024];
	char*	ptr = buf;
	*(int*)ptr	= idNpc;
	ptr	+= sizeof(int);
	strcpy(ptr, szField);
	ptr	= ptr + strlen(szField) + 1;
	strcpy(ptr, szData);
	ptr = ptr + strlen(szData) + 1;

	for(int i = MSGPORT_MAPGROUP_FIRST; i < m_pMsgPort->GetSize(); i++)
	{
		if(i != m_idProcess)
			m_pMsgPort->Send(i, MAPGROUP_CHANGENPC, BUFFER_TYPE(ptr - buf), buf);
	}
}

void CMapGroup::DelTransNpc(OBJID idMasterNpc, bool bBroadcast)
{
	ASSERT(!"Disable DelTransNpc");
}

void CMapGroup::ChangeCode (SOCKET_ID idSocket, DWORD dwData)
{
	CHANGE_USERDATA	st;
	st.idSocket		= idSocket;
	st.nData		= dwData;
	m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_CHANGECODE, STRUCT_TYPE(CHANGE_USERDATA), &st);
}

void CMapGroup::SendRpc(const CEventPack& pack)
{
	for(int i = MSGPORT_MAPGROUP_FIRST; i < m_pMsgPort->GetSize(); i++)
	{
		if(i != m_idProcess)
			m_pMsgPort->Send(i, MAPGROUP_RPC, BUFFER_TYPE(pack.GetSize()), pack.GetBuf());
	}
}

bool CMapGroup::CreateSyndicate		(const CreateSyndicateInfo* pInfo)
{
	return m_pMsgPort->Send(MSGPORT_WORLD, KERNEL_CREATESYNDICATE, STRUCT_TYPE(CreateSyndicateInfo), pInfo);
}

bool CMapGroup::DestroySyndicate(OBJID idSyn, OBJID idTarget)
{
	OBJID	setID[2];
	setID[0]	= idSyn;
	setID[1]	= idTarget;
	return m_pMsgPort->Send(MSGPORT_WORLD, KERNEL_DESTROYSYNDICATE,	STRUCT_TYPE(setID), &setID);
}

bool CMapGroup::CombineSyndicate(OBJID idSyn, OBJID idTarget)
{
	OBJID	setID[2];
	setID[0]	= idSyn;
	setID[1]	= idTarget;
	return m_pMsgPort->Send(MSGPORT_WORLD, KERNEL_COMBINESYNDICATE, STRUCT_TYPE(setID), &setID);
}

bool CMapGroup::ChangeSyndicate		(const SynFuncInfo0* pFuncInfo)
{
	return m_pMsgPort->Send(MSGPORT_WORLD, KERNEL_CHANGESYNDICATE, BUFFER_TYPE(pFuncInfo->nSize), pFuncInfo);
}

void CMapGroup::SetMapSynID(OBJID idMap, OBJID idSyn)
{
	OBJID	setID[2];
	setID[0]	= idMap;
	setID[1]	= idSyn;
	for(int i = MSGPORT_MAPGROUP_FIRST; i < m_pMsgPort->GetSize(); i++)
	{
		if(i != m_idProcess)
			m_pMsgPort->Send(i, MAPGROUP_SETMAPSYNID, STRUCT_TYPE(setID), &setID);
	}
}

int CMapGroup::GetMapGroupAmount()
{
	CHECKF(m_pMsgPort);
	return m_pMsgPort->GetSize() - MSGPORT_MAPGROUP_FIRST + 1;
}

void CMapGroup::LevelUp		(OBJID idUser, int nLevel)
{
	OBJID	setID[2];
	setID[0]	= idUser;
	setID[1]	= nLevel;
	m_pMsgPort->Send(MSGPORT_WORLD, WORLD_LEVELUP, STRUCT_TYPE(setID), &setID);
}

void CMapGroup::QueryFee		(OBJID idAccount, int nType)
{
	OBJID	setID[2];
	setID[0]	= idAccount;
	setID[1]	= nType;
	m_pMsgPort->Send(MSGPORT_WORLD, WORLD_QUERYFEE, STRUCT_TYPE(setID), &setID);
}

void CMapGroup::LoginBan		(OBJID idAccount, int nSecs)
{
	OBJID	setID[2];
	setID[0]	= idAccount;
	setID[1]	= nSecs;
	m_pMsgPort->Send(MSGPORT_WORLD, WORLD_LOGINBAN, STRUCT_TYPE(setID), &setID);
}

void CMapGroup::UserCreated		(OBJID idUser)
{
	m_pMsgPort->Send(MSGPORT_DBSERVICE, DB_USERCREATED, VARTYPE_INT, &idUser);
}

bool CMapGroup::TransmitWorldMsg(SOCKET_ID idSocket,CNetMsg *pMsg)
{
	MESSAGESTR	buf;
	TRANSMSG_PACKET0* pPacket = (TRANSMSG_PACKET0*)buf;
	pPacket->idSocket	= idSocket;
	pPacket->idNpc		= pMsg->GetNpcID();
	pPacket->idPacket	= pMsg->GetType();
	memcpy(pPacket->buf, pMsg->GetBuf(), pMsg->GetSize());
	pPacket->nSize		= pMsg->GetSize();
	pPacket->nTrans		= pMsg->GetTransData();

	m_pMsgPort->Send(MSGPORT_WORLD, WORLD_TRANSMITMSG, STRUCT_TYPE(buf), pPacket);

	return true;
}

void ClearFlowerTable()
{
	char szSQL[1024];
	sprintf(szSQL, "DELETE from %s WHERE id>=0", "cq_flower");
	Database()->ExecuteSQL(szSQL, false);
}

static CAutoLink<CUser>	s_linkAdWatchUser;

void SetAdWatchUser(CUser* pUser)
{
	if(pUser == NULL)
		s_linkAdWatchUser.Clear();
	s_linkAdWatchUser = pUser;
}

CUser* QueryAdWatchUser()
{
	return s_linkAdWatchUser;
}
