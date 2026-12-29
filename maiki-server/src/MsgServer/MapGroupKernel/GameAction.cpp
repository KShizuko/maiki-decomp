#include <ctype.h>
#include "define.h"
#include "windows.h"
#include "I_Role.h"
#include "User.h"
#include "Item.h"
#include "GameAction.h"
#include "MapGroup.h"
#include "AllMsg.h"
#include "ActionDefine.h"
#include "WantedList.h"
#include "PoliceWanted.h"
#include "Npc.h"
#include "NpcLink.h"
#include "MapTrap.h"
#include "DeadLoop.h"
#include "string.h"
#include "EventPack.h"
#include "NpcTable.h"
#include "TaskDetailData.h"
#include "TaskDetail.h"
#include "GameActionUserAttribProc.h"
#include "BattleSystem.h"
#include "AINpc.h"
#include "Syndicate.h"
#include "SynAttr.h"
#include "SynManager.h"
#include "SynWarMgr.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "MapManager.h"
#include "GameMap.h"
#include "MapItem.h"
#include "Magic.h"
#include "PKGameMgr.h"
#include "QuizManager.h"
#include "CastleMgr.h"
#include "FamilyMgr.h"
#include "FamilyAttr.h"
#include "Auction.h"
#include "MsgDialog.h"
#include "MsgItemInfo.h"
#include "MsgAction2.h"
const int	PRESENTMONEY_LIMIT				= 10000;
const int	ENTER_HOME_TEAM_DISTANCE		= 5;
const int	MAX_UNLEARN_NUMBER				= 20;
const int	SUBSYN_NAMESIZE					= 16;
const int	MAX_ACCEPTSTR					= 4;
const int	MAX_VARDATA_SIZE				= 16;
#define		_TBL_LOCKCLEAR					_TBL_PREHEAD "lock_clear"
#define		SynWarMgr()					(MapGroup(PID)->GetSynWarMgr())

char	s_szPkPunishTargetName[16];
char	s_szPkPunishHunterName[16];
int		s_nPkPunishBonusMoney;
int		s_nPkPunishBonusNum;

MYHEAP_IMPLEMENTATION(CGameAction,s_heap)
CGameAction::CGameAction(PROCESS_ID idProcess)
{
	m_idProcess	= idProcess;

	m_pGameActionUserAttribProc	= new CGameActionUserAttribProc;
	CHECK(m_pGameActionUserAttribProc);
	CHECK(m_pGameActionUserAttribProc->Create());
	memset(s_szPkPunishTargetName, 0, sizeof(s_szPkPunishTargetName));
	memset(s_szPkPunishHunterName, 0, sizeof(s_szPkPunishHunterName));
	s_nPkPunishBonusMoney	= 0;
	s_nPkPunishBonusNum		= 0;
}

CGameAction::~CGameAction()
{
	SAFE_RELEASE(m_pGameActionUserAttribProc);
}

#include "Eudemon.h"
#include "UserEudPackage.h"
#include "Team.h"
#include "Tutor.h"
#include "Skill.h"
#include "SkillData.h"
#include "Merge.h"
#include "PKBonusData.h"
#include "PKItemData.h"
#include "ItemType.h"
#include "MsgCallPetInfo.h"
#include "MsgDataArray.h"
#include "VariableSet.h"
#include "CombineRole.h"
#include "Business.h"
#include "PKItemMgr.h"
#include "UserPackage.h"
#include "EudemonFunc.h"
#include "EudemonOfficial.h"
#include "CounterMgr.h"
#include "FlowerMgr.h"
#include "Statistic.h"
#include "WorldKernel/StrChecker.h"
#include "MsgSyndicate.h"
#include "Family.h"
#include "FamilyFightMgr.h"
#include "MsgMagicEffect.h"
#include "NpcManager.h"
static std::string TalkText(LPCTSTR pszText);
void CGameAction::ReplaceAttrStr(char* pszTarget, const char* pszSource, CUser* pUser, IRole* pRole, CItem* pItem, LPCTSTR pszAccept )
{
	if(!pszTarget || !pszSource)
	{
		ASSERT(!"CJobNpc::ReplaceAttrStr");
		return;
	}

	if(strchr(pszSource, '%') == NULL)
	{
		SafeCopy(pszTarget, pszSource);
		return;
	}

	CNpc* pNpc = NULL;
	if(pRole)
		pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc));

	const char*	ptr = pszSource;
	char*	ptr2 = pszTarget;
	while(*ptr)
	{
		if(*ptr == '%')
		{
			ptr++;

			int nWidth	= 0;
			if(isdigit(*ptr))
				nWidth	= nWidth*10 + (*(ptr++))-'0';
			if(isdigit(*ptr))
				nWidth	= nWidth*10 + (*(ptr++))-'0';
			const char* pNext = ptr2 + nWidth;

			if(*(ptr) == '%')
			{
				*ptr2	= '%';

				ptr	+= 2;
				ptr2++;
			}
			if (strnicmp(ptr, PARAM_DATE_STAMP, sizeof(PARAM_DATE_STAMP)-1) == 0)
			{
				char szString[256] = "(err)";
				sprintf(szString, "%d", ::DateStamp());

				strcpy(ptr2, szString);

				ptr += sizeof(PARAM_DATE_STAMP)-1;
				ptr2 += strlen(szString);
			}
			else if (strnicmp(ptr, PARAM_TIME, sizeof(PARAM_TIME)-1) == 0)
			{
				char szString[256] = "(err)";
				sprintf(szString, "%d", time(NULL));

				strcpy(ptr2, szString);

				ptr += sizeof(PARAM_TIME)-1;
				ptr2 += strlen(szString);
			}
			else if(strnicmp(ptr, ACCEPT_STR_, sizeof(ACCEPT_STR_)-1) == 0
						&& *(ptr+sizeof(ACCEPT_STR_)-1) >= '0' && *(ptr+sizeof(ACCEPT_STR_)-1) < '0'+ MAX_ACCEPTSTR)
			{
				char	szNum[256] = "(err)";
				int		nSize = strlen(szNum);
				int		idx = *(ptr+sizeof(ACCEPT_STR_)-1) - '0';
				if(pszAccept && idx >= 0 && idx < MAX_ACCEPTSTR)
				{
					char	szStr[4][256] = {0};
					sscanf(pszAccept, "%s %s %s %s", szStr[0], szStr[1], szStr[2], szStr[3]);
					strcpy(szNum, szStr[idx]);
				}
				strcpy(ptr2, szNum);

				ptr	+= sizeof(ACCEPT_STR_)-1 + 1;
				ptr2		+= strlen(szNum);
			}
			else if (strnicmp(ptr, PARA_ITER_RAND, sizeof(PARA_ITER_RAND)) == 0)
			{
				char szString[256] = "(err)";
				sprintf(szString, "%d", ::RandGet(0x7FFF));
				strcpy(ptr2, szString);
				ptr += sizeof(PARA_ITER_RAND)-1;
				ptr2 += strlen(szString);
			}
			else if (strnicmp(ptr, PARA_ITER_TIME_NUM, sizeof(PARA_ITER_TIME_NUM)-1) == 0)
			{
				char szString[256] = "(err)";
				sprintf(szString, "%010d", ::TimeGet(TIME_MINUTE));
				strcpy(ptr2, szString);
				ptr += sizeof(PARA_ITER_TIME_NUM)-1;
				ptr2 += strlen(szString);
			}
			else if (strnicmp(ptr, PARA_ITER_TIME_STR, sizeof(PARA_ITER_TIME_STR)-1) == 0)
			{
				char szString[256] = "(err)";
				DWORD dwTime = ::TimeGet(TIME_MINUTE);
				sprintf(szString, "%02d-%02d-%02d %02d:%02d", dwTime/100000000, dwTime%100000000/1000000, dwTime%1000000/10000, dwTime%10000/100, dwTime%100);
				strcpy(ptr2, szString);
				ptr += sizeof(PARA_ITER_TIME_STR)-1;
				ptr2 += strlen(szString);
			}
			if(pUser)
			{
				if (strnicmp(ptr, PARA_ITER_EMONEY, sizeof(PARA_ITER_EMONEY)-1) == 0)
				{
					char szString[256] = "--";
					sprintf(szString, "%u", pUser->GetEmoney());
					strcpy(ptr2, szString);
					ptr += sizeof(PARA_ITER_EMONEY)-1;
					ptr2 += strlen(szString);
				}
				else if (strnicmp(ptr, PARA_ITER_GAME_CARD2, sizeof(PARA_ITER_GAME_CARD2)-1) == 0)
				{
					char szString[256] = "--";
					sprintf(szString, "%d", pUser->CountCard2());

					strcpy(ptr2, szString);

					ptr += sizeof(PARA_ITER_GAME_CARD2)-1;
					ptr2 += strlen(szString);
				}
				else if (strnicmp(ptr, PARA_AVAILABLE_FUND, sizeof(PARA_AVAILABLE_FUND)-1) == 0)
				{
					char szString[256] = "--";
					sprintf(szString, "%d", pUser->GetAvailableSynFund());

					strcpy(ptr2, szString);

					ptr += sizeof(PARA_AVAILABLE_FUND)-1;
					ptr2 += strlen(szString);

				}
				else if (strnicmp(ptr, PARA_ITER_GAME_CARD, sizeof(PARA_ITER_GAME_CARD)-1) == 0)
				{
					char szString[256] = "--";
					sprintf(szString, "%d", pUser->CountCard());

					strcpy(ptr2, szString);

					ptr += sizeof(PARA_ITER_GAME_CARD)-1;
					ptr2 += strlen(szString);
				}
				else if (strnicmp(ptr, PARA_ITER_COST_DURRECOVER, sizeof(PARA_ITER_COST_DURRECOVER)-1) == 0)
				{
					char szString[256] = "--";
					if (pUser->TaskIterator() != 0)
					{
						CItem* pItem = pUser->GetEquipItemByPos(pUser->TaskIterator());
						if (pItem)
							sprintf(szString, "%d", pItem->GetRecoverDurCost());
					}
					strcpy(ptr2, szString);

					ptr += sizeof(PARA_ITER_COST_DURRECOVER)-1;
					ptr2 += strlen(szString);
				}
				else if (strnicmp(ptr, PARA_ITER_GEMSUPQUALITY, sizeof(PARA_ITER_GEMSUPQUALITY)-1) == 0)
				{
					char szString[256] = "--";
					if (pUser->TaskIterator() != 0)
					{
						int nChance = pUser->GetChanceUpEpQuality(pUser->TaskIterator());

						int nGemCost = 0;
						if (nChance >= 0)
							nGemCost = 100/__max(1, nChance) + 1;

						sprintf(szString, "%d", nGemCost);
					}
					strcpy(ptr2, szString);

					ptr += sizeof(PARA_ITER_GEMSUPQUALITY)-1;
					ptr2 += strlen(szString);
				}
				else if (strnicmp(ptr, PARA_ITER_GEMSUPLEVEL, sizeof(PARA_ITER_GEMSUPLEVEL)-1) == 0)
				{
					char szString[256] = "--";
					if (pUser->TaskIterator() != 0)
					{
						int nChance = pUser->GetChanceUpEpLevel(pUser->TaskIterator());

						int nGemCost = 0;
						if (nChance >= 0)
							nGemCost = (100/__max(1, nChance) + 1)*12/10;

						sprintf(szString, "%d", nGemCost);
					}
					strcpy(ptr2, szString);

					ptr += sizeof(PARA_ITER_GEMSUPLEVEL)-1;
					ptr2 += strlen(szString);
				}
				else if (strnicmp(ptr, PARA_ITER_POLICEWANTED, sizeof(PARA_ITER_POLICEWANTED)-1) == 0)
				{
					char szString[256] = "--";
					{
						PoliceWantedStruct* pWanted = PoliceWanted().GetWantedByIndex(pUser->TaskIterator());
						if (pWanted)
						{
							sprintf(szString, "%03u %-15s %-15s %03d %d",
									pUser->TaskIterator(),
									pWanted->strName.c_str(),
									pWanted->strSynName.c_str(),
									pWanted->nLev,
									pWanted->nPk);
						}
					}
					strcpy(ptr2, szString);

					ptr += sizeof(PARA_ITER_POLICEWANTED)-1;
					ptr2 += strlen(szString);
				}
				else if (strnicmp(ptr, PARA_ITER_WANTED, sizeof(PARA_ITER_WANTED)-1) == 0)
				{
					char szString[256] = "--";
					{
						CWantedData* pWanted = CWantedList::s_WantedList.GetWantedByIndex(pUser->TaskIterator());
						if (pWanted)
						{
							sprintf(szString, "%06u %-15s %u", pWanted->GetInt(DATA_ID), pWanted->GetStr(DATA_TARGET_NAME), pWanted->GetInt(DATA_BOUNTY));
						}
					}
					strcpy(ptr2, szString);

					ptr += sizeof(PARA_ITER_WANTED)-1;
					ptr2 += strlen(szString);
				}
				else if (strnicmp(ptr, PARA_TUTOREXP_, sizeof(PARA_TUTOREXP_)-1) == 0)
				{
					char	szNum[256] = "0";
					sprintf(szNum, "%d", pUser->GetTutorExp());
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_TUTOREXP_)-1;
					ptr2		+= strlen(szNum);
				}
				else if (strnicmp(ptr, PARA_STUDENT_EXP_, sizeof(PARA_STUDENT_EXP_)-1) == 0)
				{
					char	szNum[256]	= "0";
					CTutorexpData*	pExpData;
					pExpData = CTutorexpData::CreateNew();
					if (pExpData)
					{
						if (pExpData->Create(pUser->GetID(), Database()))
						{
							sprintf(szNum, "%I64u", pExpData->GetInt64(TUTOREXPDATA_EXP));
						}
						SAFE_RELEASE (pExpData);
					}
					strcpy(ptr2, szNum);

					ptr		+= sizeof(PARA_STUDENT_EXP_)-1;
					ptr2	+= strlen(szNum);
				}
				else if (strnicmp(ptr, PARA_STUDENT_GODTIME_, sizeof(PARA_STUDENT_GODTIME_)-1) == 0)
				{
					char	szNum[256]	= "0";
					CTutorexpData*	pExpData;
					pExpData = CTutorexpData::CreateNew();
					if (pExpData)
					{
						if (pExpData->Create(pUser->GetID(), Database()))
						{
							sprintf(szNum, "%u", pExpData->GetInt(TUTOREXPDATA_GODTIME));
						}
						SAFE_RELEASE (pExpData);
					}
					strcpy(ptr2, szNum);

					ptr		+= sizeof(PARA_STUDENT_GODTIME_)-1;
					ptr2	+= strlen(szNum);
				}
				else if (strnicmp(ptr, PARA_EXPLOIT_, sizeof(PARA_EXPLOIT_)-1) == 0)
				{
					char	szNum[256]	= "0";
					sprintf(szNum, "%u", pUser->GetExploit());

					strcpy(ptr2, szNum);

					ptr		+= sizeof(PARA_EXPLOIT_)-1;
					ptr2	+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_ENEMY_SYN_, sizeof(PARA_ENEMY_SYN_)-1) == 0
							&& *(ptr+sizeof(PARA_ENEMY_SYN_)-1) >= '0' && *(ptr+sizeof(PARA_ENEMY_SYN_)-1) < '0'+ MAX_SYNENEMYSIZE)
				{
					char	szNum[256] = "--";
					int		idx = *(ptr+sizeof(PARA_ENEMY_SYN_)-1) - '0';
					if(idx >= 0 && idx < MAX_SYNENEMYSIZE)
					{
						CSynPtr pSyn = SynManager()->QuerySyndicate(pUser->GetSynID());
						if(pSyn)
						{
							CSynPtr pTarget = SynManager()->QuerySyndicate(pSyn->GetInt((SYNDATA)(SYNDATA_ENEMY0+idx)));
							if(pTarget)
								sprintf(szNum, "%s", pTarget->GetStr(SYNDATA_NAME));
						}
					}
					strcpy(ptr2, szNum);

					ptr	+= sizeof(PARA_ENEMY_SYN_)-1 + 1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_ALLY_SYN_, sizeof(PARA_ALLY_SYN_)-1) == 0
							&& *(ptr+sizeof(PARA_ALLY_SYN_)-1) >= '0' && *(ptr+sizeof(PARA_ALLY_SYN_)-1) < '0'+ MAX_SYNALLYSIZE)
				{
					char	szNum[256] = "--";
					int		idx = *(ptr+sizeof(PARA_ALLY_SYN_)-1) - '0';
					if(idx >= 0 && idx < MAX_SYNALLYSIZE)
					{
						CSynPtr pSyn = SynManager()->QuerySyndicate(pUser->GetSynID());
						if(pSyn)
						{
							CSynPtr pTarget = SynManager()->QuerySyndicate(pSyn->GetInt((SYNDATA)(SYNDATA_ALLY0+idx)));
							if(pTarget)
								sprintf(szNum, "%s", pTarget->GetStr(SYNDATA_NAME));
						}
					}
					strcpy(ptr2, szNum);

					ptr	+= sizeof(PARA_ALLY_SYN_)-1 + 1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_ALLY_SYN_ID_, sizeof(PARA_ALLY_SYN_ID_)-1) == 0
							&& *(ptr+sizeof(PARA_ALLY_SYN_ID_)-1) >= '0' && *(ptr+sizeof(PARA_ALLY_SYN_ID_)-1) < '0'+ MAX_SYNALLYSIZE)
				{
					char	szNum[256] = "--";
					int		idx = *(ptr+sizeof(PARA_ALLY_SYN_ID_)-1) - '0';
					if(idx >= 0 && idx < MAX_SYNALLYSIZE)
					{
						CSynPtr pSyn = SynManager()->QuerySyndicate(pUser->GetSynID());
						if(pSyn)
							sprintf(szNum, "%u", pSyn->GetInt((SYNDATA)(SYNDATA_ALLY0+idx)));
					}
					strcpy(ptr2, szNum);

					ptr	+= sizeof(PARA_ALLY_SYN_ID_)-1 + 1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_USER_ID, sizeof(PARA_USER_ID)-1) == 0)
				{
					char	szNum[256] = "";
					sprintf(szNum, "%u", pUser->GetID());
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_USER_ID)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_USER_MAPID, sizeof(PARA_USER_MAPID)-1) == 0)
				{
					char	szNum[256] = "";
					sprintf(szNum, "%u", pUser->GetMapID());
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_USER_MAPID)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_USER_MAPX, sizeof(PARA_USER_MAPX)-1) == 0)
				{
					char	szNum[256] = "";
					sprintf(szNum, "%u", pUser->GetPosX());
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_USER_MAPX)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_USER_MAPY, sizeof(PARA_USER_MAPY)-1) == 0)
				{
					char	szNum[256] = "";
					sprintf(szNum, "%u", pUser->GetPosY());
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_USER_MAPY)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_USER_HOME, sizeof(PARA_USER_HOME)-1) == 0)
				{
					char	szNum[256] = "";
					sprintf(szNum, "%u", pUser->GetHomeID());
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_USER_HOME)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_SYN_ID, sizeof(PARA_SYN_ID)-1) == 0)
				{
					char	szNum[256] = "";
					sprintf(szNum, "%u", pUser->GetMasterSynID());
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_SYN_ID)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_SYN_NAME, sizeof(PARA_SYN_NAME)-1) == 0)
				{
					const char*	pName = SYNNAME_NONE;
					if(pUser->GetSynID() != ID_NONE)
					{
						CSynPtr pSyn = SynManager()->QuerySyndicate(pUser->GetSynID());
						if(pSyn)
							pName = pSyn->GetStr(SYNDATA_NAME);
					}
					strcpy(ptr2, pName);

					ptr += sizeof(PARA_SYN_NAME)-1;
					ptr2		+= strlen(pName);
				}
				else if(strnicmp(ptr, PARA_USER_NAME, sizeof(PARA_USER_NAME)-1) == 0)
				{
					strcpy(ptr2, pUser->GetName());

					ptr += sizeof(PARA_USER_NAME)-1;
					ptr2		+= strlen(pUser->GetName());
				}
				else if(strnicmp(ptr, PARA_PKPUNISH_TARGET_NAME, sizeof(PARA_PKPUNISH_TARGET_NAME)-1) == 0)
				{
					strcpy(ptr2, s_szPkPunishTargetName);
					ptr += sizeof(PARA_PKPUNISH_TARGET_NAME)-1;
					ptr2		+= strlen(s_szPkPunishTargetName);
				}
				else if(strnicmp(ptr, PARA_PKPUNISH_HUNTER_NAME, sizeof(PARA_PKPUNISH_HUNTER_NAME)-1) == 0)
				{
					strcpy(ptr2, s_szPkPunishHunterName);
					ptr += sizeof(PARA_PKPUNISH_HUNTER_NAME)-1;
					ptr2		+= strlen(s_szPkPunishHunterName);
				}
				else if(strnicmp(ptr, PARA_PKPUNISH_BONUS_MONEY, sizeof(PARA_PKPUNISH_BONUS_MONEY)-1) == 0)
				{
					char	szNum[256] = "0";
					sprintf(szNum, "%d", s_nPkPunishBonusMoney);
					strcpy(ptr2, szNum);
					ptr += sizeof(PARA_PKPUNISH_BONUS_MONEY)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_PKPUNISH_BONUS_NUM, sizeof(PARA_PKPUNISH_BONUS_NUM)-1) == 0)
				{
					char	szNum[256] = "0";
					sprintf(szNum, "%d", s_nPkPunishBonusNum);
					strcpy(ptr2, szNum);
					ptr += sizeof(PARA_PKPUNISH_BONUS_NUM)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_PKPUNISH_PK_VALUE, sizeof(PARA_PKPUNISH_PK_VALUE)-1) == 0)
				{
					char	szNum[256] = "0";
					sprintf(szNum, "%d", pUser->GetPk());
					strcpy(ptr2, szNum);
					ptr += sizeof(PARA_PKPUNISH_PK_VALUE)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_TARGET_NAME, sizeof(PARA_TARGET_NAME)-1) == 0)
				{
					if(pRole)
					{
						strcpy(ptr2, pRole->GetName());
						ptr += sizeof(PARA_TARGET_NAME)-1;
						ptr2		+= strlen(pRole->GetName());
					}
				}
				else if(strnicmp(ptr, PARA_MATE_NAME, sizeof(PARA_MATE_NAME)-1) == 0)
				{
					strcpy(ptr2, pUser->GetMate());

					ptr += sizeof(PARA_MATE_NAME)-1;
					ptr2		+= strlen(pUser->GetMate());
				}
				else if(strnicmp(ptr, PARA_MAP_OWNER_ID, sizeof(PARA_MAP_OWNER_ID)-1) == 0)
				{
					char	szNum[256] = "0";
					sprintf(szNum, "%u", pUser->GetMap()->GetOwnerID());
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_MAP_OWNER_ID)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_MAP_OWNER_TYPE, sizeof(PARA_MAP_OWNER_TYPE)-1) == 0)
				{
					char	szNum[256] = "0";
					sprintf(szNum, "%u", pUser->GetMap()->GetOwnerType());
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_MAP_OWNER_TYPE)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_ITER_VALUE, sizeof(PARA_ITER_VALUE)-1) == 0)
				{
					char	szNum[256] = "0";
					sprintf(szNum, "%u", pUser->TaskIterator());
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_ITER_VALUE)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_ITER_SYN_NAME, sizeof(PARA_ITER_SYN_NAME)-1) == 0)
				{
					const char*	pName = "--";
					if(pUser->TaskIterator() != ID_NONE)
					{
						CSynPtr pSyn = SynManager()->QuerySyndicate((OBJID)pUser->TaskIterator());
						if(pSyn)
							pName = pSyn->GetStr(SYNDATA_NAME);
					}
					strcpy(ptr2, pName);

					ptr += sizeof(PARA_ITER_SYN_NAME)-1;
					ptr2		+= strlen(pName);
				}
				else if(strnicmp(ptr, PARA_ITER_SYN_LEADER, sizeof(PARA_ITER_SYN_LEADER)-1) == 0)
				{
					const char*	pName = "--";
					if(pUser->TaskIterator() != ID_NONE)
					{
						CSynPtr pSyn = SynManager()->QuerySyndicate((OBJID)pUser->TaskIterator());
						if(pSyn)
							pName = pSyn->GetStr(SYNDATA_LEADERNAME);
					}
					strcpy(ptr2, pName);

					ptr += sizeof(PARA_ITER_SYN_LEADER)-1;
					ptr2		+= strlen(pName);
				}
				else if(strnicmp(ptr, PARA_ITER_SYN_MONEY, sizeof(PARA_ITER_SYN_MONEY)-1) == 0)
				{
					char	szNum[256] = "--";
					if(pUser->TaskIterator() != ID_NONE)
					{
						CSynPtr pSyn = SynManager()->QuerySyndicate((OBJID)pUser->TaskIterator());
						if(pSyn)
							sprintf(szNum, "%I64d", pSyn->GetInt64(SYNDATA_MONEY));
					}
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_ITER_SYN_MONEY)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_ITER_SYN_AMOUNT, sizeof(PARA_ITER_SYN_AMOUNT)-1) == 0)
				{
					char	szNum[256] = "--";
					if(pUser->TaskIterator() != ID_NONE)
					{
						CSynPtr pSyn = SynManager()->QuerySyndicate((OBJID)pUser->TaskIterator());
						if(pSyn)
							sprintf(szNum, "%u", pSyn->GetMemberAmount());
					}
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_ITER_SYN_AMOUNT)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_ITER_SYN_FEALTY, sizeof(PARA_ITER_SYN_FEALTY)-1) == 0)
				{
					char	szNum[256] = "--";
					if(pUser->TaskIterator() != ID_NONE)
					{
						CSynPtr pSyn = SynManager()->QuerySyndicate((OBJID)pUser->TaskIterator());
						if(pSyn)
							sprintf(szNum, "%u", pSyn->GetFealtyName());
					}
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_ITER_SYN_FEALTY)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_ITER_MEMBER_RANK, sizeof(PARA_ITER_MEMBER_RANK)-1) == 0)
				{
					const char*	pName = "--";
					if(pUser->TaskIterator() != ID_NONE)
					{
						CUser* pTheUser = UserManager()->GetUser((OBJID)pUser->TaskIterator());
						if(pTheUser && pTheUser->GetSynID())
							pName = pTheUser->QuerySynAttr()->GetRankTitle(0);
					}
					strcpy(ptr2, pName);

					ptr += sizeof(PARA_ITER_MEMBER_RANK)-1;
					ptr2		+= strlen(pName);
				}
				else if(strnicmp(ptr, PARA_ITER_MEMBER_NAME, sizeof(PARA_ITER_MEMBER_NAME)-1) == 0)
				{
					const char*	pName = "--";
					if(pUser->TaskIterator() != ID_NONE)
					{
						CUser* pTheUser = UserManager()->GetUser((OBJID)pUser->TaskIterator());
						if(pTheUser)
							pName = pTheUser->GetName();
					}
					strcpy(ptr2, pName);

					ptr += sizeof(PARA_ITER_MEMBER_NAME)-1;
					ptr2		+= strlen(pName);
				}
				else if(strnicmp(ptr, PARA_ITER_MEMBER_PROFFER, sizeof(PARA_ITER_MEMBER_PROFFER)-1) == 0)
				{
					char	szNum[256] = "--";
					if(pUser->TaskIterator() != ID_NONE)
					{
						CUser* pTheUser = UserManager()->GetUser((OBJID)pUser->TaskIterator());
						if(pTheUser && pTheUser->GetSynID() != ID_NONE)
							sprintf(szNum, "%d", pTheUser->QuerySynAttr()->GetInt(SYNATTRDATA_PROFFER));
					}
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_ITER_MEMBER_PROFFER)-1;
					ptr2		+= strlen(szNum);
				}
				else if (strnicmp(ptr, PARA_ITER_TABLE_DATASTR, sizeof(PARA_ITER_TABLE_DATASTR)-1) == 0)
				{
					CHECK(pNpc && pNpc->QueryTable());
					CTableData* pData = pNpc->QueryTable()->QuerySet()->GetObj(pUser->TaskIterator());
					CHECK(pData);
					strcpy(ptr2, pData->GetStr(TABLEDATA_DATASTR));

					ptr += sizeof(PARA_ITER_TABLE_DATASTR)-1;
					ptr2		+= strlen(pData->GetStr(TABLEDATA_DATASTR));
				}
				else if(strnicmp(ptr, PARA_ITER_TABLE_DATA_, sizeof(PARA_ITER_TABLE_DATA_)-1) == 0
							&& *(ptr+sizeof(PARA_ITER_TABLE_DATA_)-1) >= '0' && *(ptr+sizeof(PARA_ITER_TABLE_DATA_)-1) < '0'+ TABLEDATA_SIZE)
				{
					CHECK(pNpc && pNpc->QueryTable());
					CTableData* pData = pNpc->QueryTable()->QuerySet()->GetObj(pUser->TaskIterator());
					CHECK(pData);
					char	szNum[256] = "--";
					int		idx = *(ptr+sizeof(PARA_ITER_TABLE_DATA_)-1) - '0';
					if(idx >= 0 && idx < TABLEDATA_SIZE)
						sprintf(szNum, "%d", pData->GetInt(TABLEDATA(TABLEDATA_DATA0 + idx)));
					strcpy(ptr2, szNum);

					ptr	+= sizeof(PARA_ITER_TABLE_DATA_)-1 + 1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_ITER_ITEM_DATA, sizeof(PARA_ITER_ITEM_DATA)-1) == 0)
				{
					char	szNum[256] = "(err)";
					CItem* pItem = pUser->GetItem(pUser->TaskIterator());
					IF_OK(pItem)
						sprintf(szNum, "%u", pItem->GetInt(ITEMDATA_DATA));
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_ITER_ITEM_DATA)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_ITER_TASK_USERNAME, sizeof(PARA_ITER_TASK_USERNAME)-1) == 0)
				{
					char szName[128];
					CTaskDetail * pTask = pUser->GetTaskDetail();
					CHECK(pTask);
					CTaskDetailData * pTaskData = pTask->QueryData(pUser->TaskIterator());
					CHECK(pTaskData);
					OBJID idUser = pTaskData->GetInt(TASKDETAILDATA_USERID);
					CUser * pUser = UserManager()->GetUser(idUser);
					CHECK(pUser);
					sprintf(szName,"%s",pUser->GetName());
					strcpy(ptr2, szName);

					ptr += sizeof(PARA_ITER_TASK_USERNAME)-1;
					ptr2		+= strlen(szName);
				}
				else if(strnicmp(ptr, PARA_ITER_TASK_COMPLETENUM, sizeof(PARA_ITER_TASK_COMPLETENUM)-1) == 0)
				{
					char szBuff[128];
					CTaskDetail * pTask = pUser->GetTaskDetail();
					CHECK(pTask);
					CTaskDetailData * pTaskData = pTask->QueryData(pUser->TaskIterator());
					CHECK(pTaskData);
					sprintf(szBuff,"%d",pTaskData->GetInt(TASKDETAILDATA_TASKCOMPLETENUM));
					strcpy(ptr2, szBuff);

					ptr += sizeof(PARA_ITER_TASK_COMPLETENUM)-1;
					ptr2		+= strlen(szBuff);
				}
				else if(strnicmp(ptr, PARA_ITER_TASK_BEGINTIME, sizeof(PARA_ITER_TASK_BEGINTIME)-1) == 0)
				{
					char szBuff[128];
					CTaskDetail * pTask =pUser->GetTaskDetail();
					CHECK(pTask);
					CTaskDetailData * pTaskData = pTask->QueryData(pUser->TaskIterator());
					CHECK(pTaskData);
					time_t ltime = pTaskData->GetInt(TASKDETAILDATA_TASKBEGINTIME);
					struct tm *pTime;
					pTime = localtime( &ltime );
					CHECK(pTime);
					int nYear, nMonth, nDay, nHour, nMinute, nSec;
					nYear	=pTime->tm_year+1900;
					nMonth	=pTime->tm_mon+1;
					nDay	=pTime->tm_mday;
					nHour	=pTime->tm_hour;
					nMinute	=pTime->tm_min;
					nSec    = pTime->tm_sec;
					sprintf(szBuff,"%d-%02d-%02d %02d:%02d:%02d",nYear,nMonth,nDay,nHour,nMinute,nSec);
					strcpy(ptr2, szBuff);

					ptr += sizeof(TASKDETAILDATA_TASKBEGINTIME)-1;
					ptr2		+= strlen(szBuff);
				}
				else if(strnicmp(ptr, PARA_ITER_VAR_DATA, sizeof(PARA_ITER_VAR_DATA)-1) == 0
							&& atoi(ptr+sizeof(PARA_ITER_VAR_DATA)-1) >= 0 && atoi(ptr+sizeof(PARA_ITER_VAR_DATA)-1) < MAX_VARDATA_SIZE)
				{
					char	szNum[256] = "(err)";
					int		idx = atoi(ptr+sizeof(PARA_ITER_VAR_DATA)-1);
					int		nData = 0;
					if(pUser->GetVarData(idx, nData))
						sprintf(szNum, "%d", nData);
					strcpy(ptr2, szNum);

					char	szIdx[20] = {0};
					sprintf(szIdx, "%d", idx);
					ptr	+= sizeof(PARA_ITER_VAR_DATA)-1 + strlen(szIdx);
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_ITER_VAR_STR, sizeof(PARA_ITER_VAR_STR)-1) == 0
							&& atoi(ptr+sizeof(PARA_ITER_VAR_STR)-1) >= 0 && atoi(ptr+sizeof(PARA_ITER_VAR_STR)-1) < MAX_VARDATA_SIZE)
				{
					char	szNum[256] = "(err)";
					int		idx = atoi(ptr+sizeof(PARA_ITER_VAR_STR)-1);
					const char* pStr = pUser->GetVarStr(idx);
					if(pStr)
						sprintf(szNum, "%s", pStr);
					strcpy(ptr2, szNum);

					char	szIdx[20] = {0};
					sprintf(szIdx, "%d", idx);
					ptr	+= sizeof(PARA_ITER_VAR_STR)-1 + strlen(szIdx);
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_PKGAME_USER_KILL, sizeof(PARA_PKGAME_USER_KILL)-1) == 0)
				{
					char	szNum[256] = "";
					sprintf(szNum, "%d", pUser->GetPkGameKill());
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_PKGAME_USER_KILL)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_PKGAME_USER_BALANCE_EXP, sizeof(PARA_PKGAME_USER_BALANCE_EXP)-1) == 0)
				{
					char	szNum[256] = "";
					sprintf(szNum, "%I64d", MapGroup(PID)->GetPKGameMgr()->GetGainedExp(pUser));
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_PKGAME_USER_BALANCE_EXP)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_BUSINESS_DAYS, sizeof(PARA_BUSINESS_DAYS)-1) == 0)
				{
					char	szNum[256] = "";
					sprintf(szNum, "%d", pUser->GetBusinessRemainDays());
					strcpy(ptr2, szNum);

					ptr += sizeof(PARA_BUSINESS_DAYS)-1;
					ptr2		+= strlen(szNum);
				}
			}
			if(pNpc)
			{
				if (strnicmp(ptr, PARA_DATASTR, sizeof(PARA_DATASTR)-1) == 0)
				{
					strcpy(ptr2, pNpc->GetStr(NPCDATA_DATASTR));
					ptr += sizeof(PARA_DATASTR)-1;
					ptr2		+= strlen(pNpc->GetStr(NPCDATA_DATASTR));
				}
				else if(strnicmp(ptr, PARA_DATA_, sizeof(PARA_DATA_)-1) == 0
							&& *(ptr+sizeof(PARA_DATA_)-1) >= '0' && *(ptr+sizeof(PARA_DATA_)-1) < '0'+ MAX_NPCDATA)
				{
					char	szNum[256] = "";
					int		idx = *(ptr+sizeof(PARA_DATA_)-1) - '0';
					if(idx >= 0 && idx < MAX_NPCDATA)
						sprintf(szNum, "%d", pNpc->GetData(idx));
					strcpy(ptr2, szNum);
					ptr	+= sizeof(PARA_DATA_)-1 + 1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_NAME, sizeof(PARA_NAME)-1) == 0)
				{
					strcpy(ptr2, pNpc->GetName());
					ptr += sizeof(PARA_NAME)-1;
					ptr2		+= strlen(pNpc->GetStr(NPCDATA_NAME));
				}
				else if(strnicmp(ptr, PARA_NPC_ID, sizeof(PARA_NPC_ID)-1) == 0)
				{
					char	szNum[256] = "0";
					sprintf(szNum, "%u", pNpc->GetRecordID());
					strcpy(ptr2, szNum);
					ptr += sizeof(PARA_NPC_ID)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_NPC_X, sizeof(PARA_NPC_X)-1) == 0)
				{
					char	szNum[256] = "0";
					sprintf(szNum, "%u", pNpc->GetPosX());
					strcpy(ptr2, szNum);
					ptr += sizeof(PARA_NPC_X)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_NPC_Y, sizeof(PARA_NPC_Y)-1) == 0)
				{
					char	szNum[256] = "0";
					sprintf(szNum, "%u", pNpc->GetPosY());
					strcpy(ptr2, szNum);
					ptr += sizeof(PARA_NPC_Y)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_NPC_OWNERID, sizeof(PARA_NPC_OWNERID)-1) == 0)
				{
					char	szNum[256] = "0";
					sprintf(szNum, "%u", pNpc->GetInt(NPCDATA_OWNERID));
					strcpy(ptr2, szNum);
					ptr += sizeof(PARA_NPC_OWNERID)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_NPC_MAXLIFE, sizeof(PARA_NPC_MAXLIFE)-1) == 0)
				{
					char	szNum[256] = "0";
					sprintf(szNum, "%d", pNpc->GetInt(NPCDATA_MAXLIFE));
					strcpy(ptr2, szNum);
					ptr += sizeof(PARA_NPC_MAXLIFE)-1;
					ptr2		+= strlen(szNum);
				}
			}
			if(pItem)
			{
				if(strnicmp(ptr, PARA_ITEM_TYPE, sizeof(PARA_ITEM_TYPE)-1) == 0)
				{
					char	szNum[256] = "";
					sprintf(szNum, "%u", pItem->GetInt(ITEMDATA_TYPE));
					strcpy(ptr2, szNum);
					ptr += sizeof(PARA_ITEM_TYPE)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_ITEM_DATA, sizeof(PARA_ITEM_DATA)-1) == 0)
				{
					char	szNum[256] = "";
					sprintf(szNum, "%u", pItem->GetInt(ITEMDATA_DATA));
					strcpy(ptr2, szNum);
					ptr += sizeof(PARA_ITEM_DATA)-1;
					ptr2		+= strlen(szNum);
				}
				else if(strnicmp(ptr, PARA_ITEM_ID, sizeof(PARA_ITEM_ID)-1) == 0)
				{
					char	szNum[256] = "";
					sprintf(szNum, "%u", pItem->GetID());
					strcpy(ptr2, szNum);
					ptr += sizeof(PARA_ITEM_ID)-1;
					ptr2		+= strlen(szNum);
				}
			}
			if(nWidth)
			{
				while(ptr2 < pNext)
					*(ptr2++)	= ' ';
			}
		}
		else
		{
			*ptr2	= *ptr;
			ptr++;
			ptr2++;
		}
	}
	*ptr2	= 0;
}
static void	ClearActionTrigger(MK_ACTION_TRIGGER* pInfo)
{
	pInfo->dwItemStatus	= 0;
	pInfo->idLastFound	= ID_NONE;
	pInfo->idItem		= ID_NONE;
}

bool CGameAction::ProcessAction(OBJID idAction, CUser* pUser, IRole* pRole, CItem* pItem, LPCTSTR pszAccept, DWORD dwParam)
{
	if (idAction == ID_NONE)
		return false;

	m_pUser	= pUser;
	m_pRole	= pRole;
	m_pItem	= pItem;
	ClearActionTrigger(&m_infoTrigger);
	if(pItem)
	{
		m_infoTrigger.dwItemStatus	= pItem->GetStatus();
		m_infoTrigger.idItem		= pItem->GetID();
	}

	try
	{
		const int _MAX_ACTIONPRC	=32;
		DWORD dwActionCount	=0;
		while (idAction != ID_NONE)
		{
			DEADLOOP_CHECK(PID, "idAction: ")

			CActionData* pAction	= ActionSet()->GetObj(idAction);
			if (!pAction)
			{
				::DataLogSave("Error: game action %u not found.", idAction);
				break;
			}

			char	szParam[1024];
			ReplaceAttrStr(szParam, pAction->GetStr(ACTIONDATA_PARAM), m_pUser, m_pRole, m_pItem, pszAccept);
			szParam[255]	= 0;

			if(m_pUser && m_pUser->IsPM())
			{
				char	szMsg[1024];
				sprintf(szMsg, "%d: [%d,%d]. type[%d], data[%d], param:[%s].",
						pAction->GetID(),
						pAction->GetInt(ACTIONDATA_IDNEXT),
						pAction->GetInt(ACTIONDATA_IDNEXTFAIL),
						pAction->GetInt(ACTIONDATA_TYPE),
						pAction->GetInt(ACTIONDATA_DATA),
						szParam);
				szMsg[255]	= 0;
				CMsgTalk msg;
				if (msg.Create(SYSTEM_NAME, m_pUser->GetName(), szMsg, NULL, 0x00ffff00, _TXTATR_NORMAL))
					m_pUser->SendMsg(&msg);
			}

			bool	bRet = false;
			int nActionType = pAction->GetInt(ACTIONDATA_TYPE);
			if(nActionType > ACTION_SYS_FIRST && nActionType < ACTION_SYS_LIMIT)
				bRet	= ProcessActionSys	(pAction, szParam, m_pUser, m_pRole, m_pItem, pszAccept, 0);
			else if(nActionType > ACTION_NPC_FIRST && nActionType < ACTION_NPC_LIMIT)
				bRet	= ProcessActionNpc	(pAction, szParam, m_pUser, m_pRole, m_pItem, pszAccept);
			else if(nActionType > ACTION_MAP_FIRST && nActionType < ACTION_MAP_LIMIT)
				bRet	= ProcessActionMap	(pAction, szParam, m_pUser, m_pRole, m_pItem, pszAccept);
			else if(nActionType > ACTION_ITEMONLY_FIRST && nActionType < ACTION_ITEMONLY_LIMIT)
				bRet	= ProcessActionItemOnly	(pAction, szParam, m_pUser, m_pRole, m_pItem, pszAccept);
			else if(nActionType > ACTION_ITEM_FIRST && nActionType < ACTION_ITEM_LIMIT)
				bRet	= ProcessActionItem	(pAction, szParam, m_pUser, m_pRole, m_pItem, pszAccept);
			else if(nActionType > ACTION_NPCONLY_FIRST && nActionType < ACTION_NPCONLY_LIMIT)
				bRet	= ProcessActionNpcOnly	(pAction, szParam, m_pUser, m_pRole, m_pItem, pszAccept);
			else if(nActionType > ACTION_SYN_FIRST && nActionType < ACTION_SYN_LIMIT)
				bRet	= ProcessActionSyn	(pAction, szParam, m_pUser, m_pRole, m_pItem, pszAccept);
			else if(nActionType > ACTION_USER_FIRST && nActionType < ACTION_USER_LIMIT)
				bRet	= ProcessActionUser	(pAction, szParam, m_pUser, m_pRole, m_pItem, pszAccept);
			else if(nActionType > ACTION_EVENT_FIRST && nActionType < ACTION_EVENT_LIMIT)
				bRet	= ProcessActionEvent	(pAction, szParam, m_pUser, m_pRole, m_pItem, pszAccept);
			else if(nActionType > ACTION_TRAP_FIRST && nActionType < ACTION_TRAP_LIMIT)
				bRet	= ProcessActionEvent	(pAction, szParam, m_pUser, m_pRole, m_pItem, pszAccept);
			else if(nActionType > ACTION_WANTED_FIRST && nActionType < ACTION_WANTED_LIMIT)
				bRet	= ProcessActionWanted	(pAction, szParam, m_pUser, m_pRole, m_pItem, pszAccept);
			else if(nActionType > ACTION_MST_FIRST && nActionType < ACTION_MST_LIMIT)
				bRet	= ProcessActionMonster (pAction, szParam, m_pUser, m_pRole, m_pItem, pszAccept);
			else if(nActionType > ACTION_MAGIC_FIRST && nActionType < ACTION_MAGIC_LIMIT)
				bRet	= ProcessActionMagic(pAction, szParam, m_pUser, m_pRole, m_pItem, pszAccept);
			else if(nActionType > ACTION_VIP_FIRST && nActionType < ACTION_VIP_LIMIT)
				bRet	= ProcessActionVip(pAction, szParam, m_pUser, m_pRole, m_pItem, pszAccept);
			else if(nActionType > ACTION_ITEMTARGET_FIRST && nActionType < ACTION_ITEMTARGET_LIMIT)
				bRet	= ProcessActionItemTarget(pAction, szParam, m_pUser, m_pRole, m_pItem, pszAccept, (CItem*)dwParam);
			else if(nActionType > ACTION_FAMILY_FIRST && nActionType < ACTION_FAMILY_LIMIT)
				bRet	= ProcessActionFamily(pAction, szParam, m_pUser, m_pRole, m_pItem, pszAccept);
			else
			{
				ASSERT(!"Error action type!");
			}

			if(pUser && m_infoTrigger.idItem != ID_NONE && !pUser->GetItem(m_infoTrigger.idItem))
				m_pItem	= NULL;

			if (bRet)
				idAction	= pAction->GetInt(ACTIONDATA_IDNEXT);
			else
				idAction	= pAction->GetInt(ACTIONDATA_IDNEXTFAIL);

			if (dwActionCount++ >= _MAX_ACTIONPRC)
			{
				::DataLogSave("Error: too many game action, last action:%u.", idAction);
				break;
			}
		}
	}
	catch(_EXCEPTION_POINTERS e)
	{
		::LogSaveException(&e, "CATCH:CGameAction::ProcessAction(%u)!", idAction);
	}
	catch(...)
	{
		char szCatchStack[1024];
		::LogSave("CATCH:CGameAction::ProcessAction(%u)! %s", idAction, ::DumpCallStack(6, szCatchStack, NULL));
	}

	return true;
}

bool CGameAction::ProcessActionItemTarget(CActionData* pAction, LPCTSTR szParam, CUser* pUser, IRole* pRole, CItem* pItem, LPCTSTR pszAccept, CItem* pTargetItem)
{
	IF_NOT(pAction)
		return false;
	if(!pUser || !pItem || !pTargetItem)
		return false;

	switch(pAction->GetInt(ACTIONDATA_TYPE))
	{
	case	ACTION_ITEMTARGET_CHECKTYPE:
		{
			if(strlen(szParam) > 255)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			if(pItem->GetInt(ITEMDATA_TYPE) != pAction->GetInt(ACTIONDATA_DATA))
				return false;

			if(stricmp(szParam, "isweapon") == 0)
				return CItem::IsType(pTargetItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon);
			else if(stricmp(szParam, "isholefinery") == 0)
			{
				if(CItem::IsType(pTargetItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_finery)
						&& !CItem::IsType(pTargetItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_mantle)
						&& !CItem::IsType(pTargetItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind37)
						&& !CItem::IsType(pTargetItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind47))
					return true;
			}
		}
		break;
	case	ACTION_ITEMTARGET_CHECKHOLE:
		{
			char	szCmd[256] = "";
			DWORD	dwHole = 0;
			if(sscanf(szParam, "%s %u", szCmd, &dwHole) == 2 && stricmp(szCmd, "checkhole") == 0)
			{
				if(dwHole == 1 && pTargetItem->GetInt(ITEMDATA_GEM1) == 0)
					return false;
				if(dwHole == 2 && pTargetItem->GetInt(ITEMDATA_GEM2) == 0)
					return false;
			}
			return true;
		}
		break;
	case	ACTION_ITEMTARGET_CHECKAMOUNT:
		return pTargetItem->GetInt(ITEMDATA_AMOUNTLIMIT) > pTargetItem->GetInt(ITEMDATA_AMOUNT);
		break;
	case	ACTION_ITEMTARGET_MAKEHOLE:
		{
			char	szCmd[256] = "";
			DWORD	dwHole = 0;
			if(sscanf(szParam, "%s %u", szCmd, &dwHole) != 2)
				return false;
			if(stricmp(szCmd, "makehole") != 0)
				return false;

			bool	bMade = false;
			if(dwHole == 1 && pTargetItem->GetInt(ITEMDATA_GEM1) == 0)
			{
				bMade	= true;
				pTargetItem->SetInt(ITEMDATA_GEM1, 255, false);
				pTargetItem->SetStr(ITEMDATA_FORGENAME, pUser->GetName(), _MAX_NAMESIZE, true);
			}
			if(dwHole == 2 && pTargetItem->GetInt(ITEMDATA_GEM2) == 0)
			{
				bMade	= true;
				pTargetItem->SetInt(ITEMDATA_GEM2, 255, false);
				pTargetItem->SetStr(ITEMDATA_FORGENAME, pUser->GetName(), _MAX_NAMESIZE, true);
			}
			if(!bMade)
				return false;

			pUser->ItemLog(pTargetItem, false);
			CMsgItemInfo	msg;
			IF_OK(msg.Create(pTargetItem, ITEMINFO_UPDATE))
				pUser->SendMsg(&msg);
			return true;
		}
		break;
	default:
		LOGERROR("Wrong action type", pAction->GetInt(ACTIONDATA_TYPE));
		break;
	}

	return false;
}

bool CGameAction::ProcessActionMonster(CActionData* pAction, LPCTSTR szParam, CUser* pUser, IRole* pRole, CItem* pItem, LPCTSTR pszAccept)
{
	IF_NOT (pAction)
		return false;

	CMonster* pMonster = NULL;
	IF_NOT (pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
		return false;

	switch(pAction->GetInt(ACTIONDATA_TYPE))
	{
	case	ACTION_MST_DROPITEM:
		{
			
			char szCmd[MAX_PARAMSIZE] = "";
			if (1 != sscanf(szParam, "%s", szCmd))
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}
			
			if (0 == stricmp(szCmd, "dropitem"))
			{
				DWORD dwData = 0;
				if (2 == sscanf(szParam, "%s %u", szCmd, &dwData))
				{
					if (0 == stricmp(szCmd, "dropitem"))
					{
						OBJID idUser = ID_NONE;
						if (pUser)
							idUser = pUser->GetID();
						
						if (pMonster->DropItem(dwData, idUser))
							return true;
					}
				}
				else
				{
					LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
					break;
				}
			}
			else if (0 == stricmp(szCmd, "dropmoney"))
			{
				DWORD dwData=0, dwLowPercent=0;
				int rval = sscanf(szParam, "%s %u %u", szCmd, &dwData, &dwLowPercent);
				if (rval == 2)
					dwLowPercent = 100;
				else if (rval == 3)
					dwLowPercent %= 100;
				else
				{
					LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
					break;
				}
				
				DWORD dwMoneyDrop = dwData*(dwLowPercent+::RandGet(100-dwLowPercent))/100;
				if (dwMoneyDrop <= 0)
					return false;
				
				OBJID idUser = ID_NONE;
				if (pUser)
					idUser = pUser->GetID();
				
				if (pMonster->DropMoney(dwMoneyDrop, idUser))
					return true;
			}
			else if (0 == stricmp(szCmd, "droptrap"))
			{
				OBJID idTrapId=NULL;		int nData = 0;

				UINT uiLifePeriod=0;

				if (sscanf(szParam, "%s %u %u %d", szCmd, &idTrapId,&uiLifePeriod, &nData) >= 3)
				{
					if (0 == stricmp(szCmd, "droptrap"))
					{
						TRAP_INFO	info;
						memset(&info, 0, sizeof(TRAP_INFO));
						info.usType = idTrapId;
						
						if (pMonster->DropTrap(info,uiLifePeriod, nData))
							return true;
					}
				}
			}
		}
		break;
	case	ACTION_MST_MAGIC:
		{
			if (!pRole->QueryMagic())
				return false;

			PARAMBUF	szCmd;
			int			nType;
			int			nLevel=0;
			bool		bSave=true;
			int	nNum = 0;
			if((nNum=sscanf(szParam, "%s %u %u %u", szCmd, &nType, &nLevel, &bSave)) < 2)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}
			
			if(stricmp(szCmd, "check") == 0)
			{
				if(nNum == 3)
					return pRole->QueryMagic()->CheckLevel(nType, nLevel);
				else
					return pRole->QueryMagic()->CheckType(nType);
			}
			else if(stricmp(szCmd, "learn") == 0)
			{
				CHECKF(nType != ID_NONE);
				return pRole->MagicTypeAction(nType, nLevel, bSave, true) != ID_NONE;
			}
			else if(stricmp(szCmd, "uplevel") == 0)
			{
				return pRole->QueryMagic()->UpLevelByTask(nType);
			}
			else
			{
				ASSERT(!"ACTION_USER_MAGIC 错误的参数类型!");
			}
			return true;
		}
		break;
		
	default:
		LOGERROR("Wrong action type", pAction->GetInt(ACTIONDATA_TYPE));
		break;
	}

	return false;
}

bool CGameAction::ProcessActionSys(CActionData* pAction, LPCTSTR szParam, CUser* pUser, IRole* pRole, CItem* pItem, LPCTSTR pszAccept, DWORD dwParam)
{
	CHECKF(pAction);

	switch(pAction->GetInt(ACTIONDATA_TYPE))
	{
	case	ACTION_PROMPT_TEXT:
		{
			if(!pUser)
			{
				::DataLogSave("Wrong ACTION call[%d]: ACTION_PROMPT_TEXT works only with a player.", pAction->GetID());
				return false;
			}

			CMsgDialog	msg;
			IF_NOT(msg.Create(MSGDIALOG_PROMPT_TEXT, szParam, INDEX_NONE, pAction->GetInt(ACTIONDATA_DATA)))
				return false;
			pUser->SendMsg(&msg);
			return true;
		}
		break;
	case	ACTION_PROMPT_CREATE:
		{
			CHECKF(pUser);

			OBJID		idTask = ID_NONE;
			sscanf(szParam, "%u", &idTask);

			CMsgDialog	msg;
			CHECKF(msg.Create(MSGDIALOG_PROMPT_CREATE, szParam, pUser->PushTaskID(idTask), pAction->GetInt(ACTIONDATA_DATA)));
			pUser->SendMsg(&msg);
			return true;
		}
		break;
	case	ACTION_BROCASTMSG:
		{
			CMsgTalk msg;
			if (msg.Create(SYSTEM_NAME, ALLUSERS_NAME, TalkText(szParam).c_str(), NULL, _COLOR_WHITE, pAction->GetInt(ACTIONDATA_DATA)))
				RoleManager()->BroadcastMsg(&msg);
		}
		break;

	case	ACTION_POSTCMD:
		{
			if (pUser)
			{
				CMsgAction msg;
				IF_OK (msg.Create(	pUser->GetID(), pUser->GetPosX(), pUser->GetPosY(), pUser->GetDir(), actionPostCmd, pAction->GetInt(ACTIONDATA_DATA) ))
					pUser->SendMsg(&msg);

				return true;
			}
		}
		break;

	case	ACTION_CHKTIME:
		{
			if (CMapGroup::CheckTime(pAction->GetInt(ACTIONDATA_DATA), szParam))
				return true;
		}
		break;

	case	ACTION_QUIZ:
		{
			int		nData1 = 0, nData11 = 0;
			int		setData[9] = { 0 };
			if(sscanf(szParam, "%d %d %d %d %d %d %d %d %d %d %d", &nData1, &setData[0], &setData[1], &setData[2], &setData[3], &setData[4],
						&setData[5], &setData[6], &setData[7], &setData[8], &nData11) < 10)
				return false;

			return QuizManager()->StartQuiz(nData11, pAction->GetInt(ACTIONDATA_DATA), nData1, 9, setData);
		}
		break;
	case	ACTION_MENUTEXT:
		{
			if(!pUser)
			{
				::DataLogSave("Wrong ACTION call[%d]: ACTION_MENUTEXT works only with a player.", pAction->GetID());
				return false;
			}

			CMsgDialog	msg;
			CHECKF(msg.Create(MSGDIALOG_TEXT, szParam, INDEX_NONE, pAction->GetInt(ACTIONDATA_DATA)));
			pUser->SendMsg(&msg);
			return true;
		}
		break;
	case	ACTION_MENULINK:
		{
			CHECKF(pUser);

			PARAMBUF	szText;
			OBJID		idTask;
			int			nAlign = 0;
			if(sscanf(szParam, "%s %u %d", szText, &idTask, &nAlign) < 2)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}

			CMsgDialog	msg;
			CHECKF(msg.Create(MSGDIALOG_LINK, szText, pUser->PushTaskID(idTask), nAlign));
			pUser->SendMsg(&msg);
			return true;
		}
		break;
	case	ACTION_MENUEDIT:
		{
			CHECKF(pUser);

			int			nAcceptLen;
			OBJID		idTask;
			PARAMBUF	szText = "";
			if(sscanf(szParam, "%d %u %s", &nAcceptLen, &idTask, szText) < 2)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}

			CMsgDialog	msg;
			CHECKF(msg.Create(MSGDIALOG_EDIT, szText, pUser->PushTaskID(idTask), nAcceptLen));
			pUser->SendMsg(&msg);
			return true;
		}
		break;
	case	ACTION_MENUPIC:
		{
			CHECKF(pUser);

			int			x;
			int			y;
			OBJID		idPic;
			OBJID		idTask = ID_NONE;
			if(sscanf(szParam, "%d %d %u %u", &x, &y, &idPic, &idTask) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}

			CMsgDialog	msg;
			CHECKF(msg.Create(MSGDIALOG_PIC, x, y, idPic, pUser->PushTaskID(idTask)));
			pUser->SendMsg(&msg);
			return true;
		}
		break;
	case	ACTION_MENUPWDEDIT:
		{
			CHECKF(pUser);

			int			nAcceptLen;
			OBJID		idTask;
			PARAMBUF	szText = "";
			if(sscanf(szParam, "%d %u %s", &nAcceptLen, &idTask, szText) < 2)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}

			CMsgDialog	msg;
			CHECKF(msg.Create(MSGDIALOG_PWD_EDIT, szText, pUser->PushTaskID(idTask), nAcceptLen));
			pUser->SendMsg(&msg);
			return true;
		}
		break;
	case	ACTION_MENUDIGITALEDIT:
		{
			CHECKF(pUser);

			int			nAcceptLen;
			OBJID		idTask;
			PARAMBUF	szText = "";
			if(sscanf(szParam, "%d %u %s", &nAcceptLen, &idTask, szText) < 2)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}

			CMsgDialog	msg;
			CHECKF(msg.Create(MSGDIALOG_DIGITAL_EDIT, szText, pUser->PushTaskID(idTask), nAcceptLen));
			pUser->SendMsg(&msg);
			return true;
		}
		break;
	case	ACTION_MENUCREATE:
		{
			CHECKF(pUser);

			OBJID		idTask = ID_NONE;
			sscanf(szParam, "%u", &idTask);

			CMsgDialog	msg;
			CHECKF(msg.Create(MSGDIALOG_CREATE, pUser->PushTaskID(idTask), pAction->GetInt(ACTIONDATA_DATA)));
			pUser->SendMsg(&msg);
			return true;
		}
		break;
	case	ACTION_RAND:
		{
			int		nData1, nData2;
			if(sscanf(szParam, "%u %u", &nData1, &nData2) < 2)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}

			if(::RandGet(nData2) < nData1)
				return true;
			else
				return false;
		}
		break;

	case ACTION_RANDACTION:
		{
			OBJID idAction[8];
			if (8 == sscanf(szParam, "%u %u %u %u %u %u %u %u",
				&idAction[0], &idAction[1], &idAction[2], &idAction[3],
				&idAction[4], &idAction[5], &idAction[6], &idAction[7]))
			{
				ProcessAction(idAction[::RandGet(8)], pUser, pRole, pItem, pszAccept);
				return true;
			}
			else
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
		}
		break;

	case ACTION_MESSAGEBOX:
		{
			if(pUser)
			{
				int nChannel = _TXTATR_MESSAGEBOX;
				if(pAction->GetInt(ACTIONDATA_DATA) > 0 && pAction->GetInt(ACTIONDATA_DATA) < _TXTATR_DIALOG_END - _TXTATR_DIALOG_BEGIN)
					nChannel = pAction->GetInt(ACTIONDATA_DATA) + _TXTATR_DIALOG_BEGIN;

				CMsgTalk	msg;
				IF_OK(msg.Create(nChannel, TalkText(szParam).c_str()))
					pUser->SendMsg(&msg);

				return true;
			}
		}
		break;

	default:
		::DataLogSave("ACTION[%u]: type[%u] not supported", pAction->GetKey(), pAction->GetInt(ACTIONDATA_TYPE));
	}

	return false;
}

bool CGameAction::ProcessActionNpc(CActionData* pAction, LPCTSTR szParam, CUser* pUser, IRole* pRole, CItem* pItem, LPCTSTR pszAccept)
{
	CHECKF(pAction);

	switch(pAction->GetInt(ACTIONDATA_TYPE))
	{
	case	ACTION_NPC_LOCKCLEAR_CHECK:
		{
			if(!pUser || pUser->GetAccountID() == ID_NONE)
				return false;

			SQLBUF	szSQL;
			sprintf(szSQL, "SELECT account_id FROM %s WHERE account_id=%u LIMIT 1", _TBL_LOCKCLEAR, pUser->GetAccountID());
			IRecordset* pRes = Database()->CreateNewRecordset(szSQL, true);
			if(!pRes)
				return false;
			pRes->Release();
			return true;
		}
		break;
	case	ACTION_NPC_LOCKCLEAR_DEL:
		{
			if(!pUser || pUser->GetAccountID() == ID_NONE)
				return false;

			SQLBUF	szSQL;
			sprintf(szSQL, "DELETE FROM %s WHERE account_id=%u", _TBL_LOCKCLEAR, pUser->GetAccountID());
			Database()->ExecuteSQL(szSQL, false);
			return true;
		}
		break;
	case	ACTION_NPC_SYNWAR_ISWARTIME:
		return SynWarMgr()->IsWarTime();
		break;
	case	ACTION_NPC_CASTLE_USER:
		{
			if(!pUser)
				return false;
			return CastleMgr()->ProcessUserAction(pUser);
		}
		break;
	case	ACTION_NPC_SYNWAR_ENTER:
		return SynWarMgr()->EnterWar(pUser, false);
		break;
	case	ACTION_NPC_REPAIR_SYNFLAG:
		{
			CNpc* pNpc = NULL;
			CHECKF(pRole);
			IF_NOT(pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return false;

			if(!pNpc->GetMap()->IsSynMap())
				return false;
			if(pNpc->GetType() != _ROLE_CITY_GATE_NPC)
				return false;
			CSyndicate* pSyn = pUser->GetSyndicate();
			if(!pSyn)
				return false;
			CGameMap* pMap = pNpc->GetMap();
			if(!pMap)
				return false;
			if(pMap->GetSynID() != pSyn->GetID())
				return false;
			if(SynWarMgr()->IsWarTime())
				return false;
			if(pNpc->GetMaxLife(1) <= 0)
				return false;

			int	nLostLife = pNpc->GetMaxLife(1) - pNpc->GetLife();
			if(nLostLife <= 0)
				return true;
			__int64	i64Cost = (__int64)((double)pNpc->GetData(0) / pNpc->GetMaxLife(1) * nLostLife);
			if(pSyn->GetInt64(SYNDATA_MONEY) < i64Cost)
				return false;
			pSyn->AddMoney(-i64Cost, false);
			pSyn->SynchroInfo(true);
			pNpc->AddAttrib(_USERATTRIB_LIFE, nLostLife, SYNCHRO_BROADCAST);
			return true;
		}
		break;
	case	ACTION_NPC_DISMISS_FAMILY:
		{
			if(pUser->QueryFamilyAttr() && pUser->QueryFamilyAttr()->GetFamilyID() != ID_NONE)
				return FamilyMgr()->DismissFamily(pUser);
		}
		break;
	case	ACTION_NPC_CREATE_FAMILY:
		{
			int		nLevel, nCost, nMoney;
			if(sscanf(szParam, "%d %d %d", &nLevel, &nCost, &nMoney) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}
			if(pUser->QueryFamilyAttr() && pUser->QueryFamilyAttr()->GetFamilyID() != ID_NONE)
				return false;
			if(FamilyMgr()->GetLeaveTimes(pUser->GetID()) > 0)
			{
				pUser->SendSysMsg("You have just left a family and should not create another one so soon. Please wait a day.");
				return false;
			}

			const char* pszName = pszAccept;
			if(!pszName)
				return false;
			if(strlen(pszName) < 2 || strlen(pszName) >= _MAX_NAMESIZE || !::NameStrCheck((char*)pszName))
			{
				pUser->SendSysMsg("Invalid family name!");
				return false;
			}
			if(FamilyMgr()->IsExistFamilyName(pszName))
				return false;
			return FamilyMgr()->CreateFamily(pUser, pszName, nMoney, nLevel, nCost) != NULL;
		}
		break;
	case	ACTION_NPC_ATTR:
		{
			PARAMBUF	szAttr;
			PARAMBUF	szOpt;
			PARAMBUF	szData;
			OBJID		idTargetNpc = ID_NONE;
			if(sscanf(szParam, "%s %s %s %u", szAttr, szOpt, szData, &idTargetNpc) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}
			int		nData = atoi(szData);
			bool	bUpdate = UPDATE_FALSE;

			CNpc* pNpc=NULL;
			if(idTargetNpc != ID_NONE)
			{
				pNpc = RoleManager()->QueryDynNpcByRecordID(idTargetNpc);
			}
			else
			{
				CHECKF(pRole);
				pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc));
			}
			IF_NOT(pNpc)
			{
				LOGERROR("Can't find npc_id[%u] in action[%u].", idTargetNpc, pAction->GetID());
				return false;
			}

			if(stricmp(szAttr, "ownerid") == 0)
			{
				if(strcmp(szOpt, "=") == 0)
				{
					pNpc->SetInt(NPCDATA_OWNERID, nData, bUpdate);
					return true;
				}
				else if(strcmp(szOpt, "==") == 0)
				{
					if(pNpc->GetInt(NPCDATA_OWNERID) == nData)
						return true;
				}
			}
			else if(stricmp(szAttr, "ownertype") == 0)
			{
				if(strcmp(szOpt, "=") == 0)
				{
					pNpc->SetInt(NPCDATA_OWNERTYPE, nData, bUpdate);
					return true;
				}
				else if(strcmp(szOpt, "==") == 0)
				{
					if(pNpc->GetInt(NPCDATA_OWNERTYPE) == nData)
						return true;
				}
			}
			else if(stricmp(szAttr, "lookface") == 0)
			{
				if(strcmp(szOpt, "=") == 0)
				{
					pNpc->SetInt(NPCDATA_LOOKFACE, nData, bUpdate);

					CMsgUserAttrib	msg;
					IF_OK(msg.Create(pNpc->GetID(), _USERATTRIB_LOOKFACE, nData))
						pNpc->BroadcastRoomMsg(&msg);

					return true;
				}
				else if(strcmp(szOpt, "==") == 0)
				{
					if(pNpc->GetInt(NPCDATA_LOOKFACE) == nData)
						return true;
				}
			}
			else if(stricmp(szAttr, "datastr") == 0)
			{
				if(strcmp(szOpt, "=") == 0)
				{
					pNpc->SetInt(NPCDATA_DATASTR, nData, bUpdate);
					return true;
				}
				else if(strcmp(szOpt, "==") == 0)
				{
					if(pNpc->GetInt(NPCDATA_DATASTR) == nData)
						return true;
				}
			}
			else if(strnicmp(szAttr, "data", 4) == 0)
			{
				if(stricmp(szData, "accept") == 0)
				{
					nData	= atol(pszAccept);
				}

				int idx = (*(szAttr+4) - '0');
				if(idx < 0 || idx >= MAX_NPCDATA)
					return false;
				if(strcmp(szOpt, "=") == 0)
				{
					pNpc->SetData(idx, nData, bUpdate);
					return true;
				}
				else if(strcmp(szOpt, "+=") == 0)
				{
					pNpc->SetData(idx, pNpc->GetData(idx) + nData, bUpdate);
					return true;
				}
				else if(strcmp(szOpt, "==") == 0)
				{
					if(pNpc->GetData(idx) == nData)
						return true;
				}
				else if(strcmp(szOpt, "<") == 0)
				{
					if(pNpc->GetData(idx) < nData)
						return true;
				}
				else if(strcmp(szOpt, "<=") == 0)
				{
					if(pNpc->GetData(idx) <= nData)
						return true;
				}
				else if(strcmp(szOpt, ">") == 0)
				{
					if(pNpc->GetData(idx) > nData)
						return true;
				}
				else if(strcmp(szOpt, ">=") == 0)
				{
					if(pNpc->GetData(idx) >= nData)
						return true;
				}
				else if(strcmp(szOpt, "pass") == 0)
				{
					pNpc->SetData(idx, ::DateStampPass(pNpc->GetData(idx), nData), bUpdate);
					return true;
				}
			}
			else if(stricmp(szAttr, "life") == 0)
			{
				if(strcmp(szOpt, "=") == 0)
				{
					pNpc->SetInt(NPCDATA_LIFE, nData, bUpdate);

					CMsgUserAttrib	msg;
					IF_OK(msg.Create(pNpc->GetID(), _USERATTRIB_LIFE, nData))
						pNpc->BroadcastRoomMsg(&msg);

					return true;
				}
				else if(strcmp(szOpt, "==") == 0)
				{
					if(pNpc->GetInt(NPCDATA_LIFE) == nData)
						return true;
				}
			}
			else if(stricmp(szAttr, "maxlife") == 0)
			{
				if(strcmp(szOpt, "=") == 0)
				{
					pNpc->SetInt(NPCDATA_MAXLIFE, nData, bUpdate);

					CMsgUserAttrib	msg;
					IF_OK(msg.Create(pNpc->GetID(), _USERATTRIB_MAXLIFE, nData))
						pNpc->BroadcastRoomMsg(&msg);

					return true;
				}
			}
			else
			{
				::DataLogSave("ACTION[%u]: attribute[%s] not supported", pAction->GetKey(), szAttr);
			}

			return false;
		}
		break;
	case	ACTION_NPC_MODIFY:
		{
			OBJID		idTarget;
			PARAMBUF	szAttr;
			PARAMBUF	szOpt;
			PARAMBUF	szData;
			if(sscanf(szParam, "%u %s %s %s", &idTarget, szAttr, szOpt, szData) < 4)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}
			int		nData = atoi(szData);
			bool	bUpdate = UPDATE_FALSE;

			CNpc*	pTarget = RoleManager()->QueryDynNpcByRecordID(idTarget);
			if(!pTarget)
			{
				MapGroup(PID)->QueryIntraMsg()->ModifyNpc(idTarget, szAttr, szData);
				return true;
			}

			if(stricmp(szAttr, "lookface") == 0)
			{
				if(strcmp(szOpt, "=") == 0)
				{
					pTarget->SetInt(NPCDATA_LOOKFACE, nData, bUpdate);

					CMsgUserAttrib	msg;
					IF_OK(msg.Create(pTarget->GetID(), _USERATTRIB_LOOKFACE, nData))
						pTarget->BroadcastRoomMsg(&msg);

					return true;
				}
			}
			else if(stricmp(szAttr, "datastr") == 0)
			{
				if(strcmp(szOpt, "=") == 0)
				{
					pTarget->SetStr(NPCDATA_DATASTR, szData, _MAX_NAMESIZE, bUpdate);
					return true;
				}
			}
			else if(strnicmp(szAttr, "data", 4) == 0)
			{
				int idx = (*(szAttr+4) - '0');
				if(idx < 0 || idx >= MAX_NPCDATA)
					return false;
				if(strcmp(szOpt, "=") == 0)
				{
					pTarget->SetData(idx, nData, bUpdate);
					return true;
				}
			}
			else
			{
				::DataLogSave("ACTION[%u]: attribute[%s] not supported", pAction->GetKey(), szAttr);
			}

			return false;
		}
		break;
	case	ACTION_NPC_ERASE:
		{
			CHECKF(pAction && pRole);

			CNpc* pNpc;
			IF_NOT(pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return false;

			if(pNpc->IsDeleted())
				return false;

			int	nType = pAction->GetInt(ACTIONDATA_DATA);
			if(nType == 0)
			{
				m_pRole	= NULL;
				return pNpc->DelNpc();
			}
			else
			{
				for(IRoleSet::Iter i = RoleManager()->QuerySet()->Begin(); i != RoleManager()->QuerySet()->End(); )
				{
					IRole* pRole = RoleManager()->QuerySet()->GetObjByIter(i);
					i++;

					CNpc* pNpc;
					if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->GetType() == nType)
					{
						if(!pNpc->DelNpc())
							return false;
					}
				}
				return true;
			}
		}
		break;
	case ACTION_NPC_AUCTIONING:
		{
			CNpc* pNpc;
			IRole* pRole = RoleManager()->QuerySet()->GetObj(pAction->GetInt(ACTIONDATA_DATA));
			if (pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
			{
				CHECKF(pNpc);
				if(pNpc->IsAuctionNpc())
				{
					int nType = 0;
					if(sscanf(szParam, "%d", &nType))
						return(pNpc->QueryAuction()->CheckAuctionState(nType));
				}
			}
		}
		break;
	case ACTION_NPC_SYS_AUCTION:
		{
			CNpc* pNpc;
			IRole* pRole = RoleManager()->QuerySet()->GetObj(pAction->GetInt(ACTIONDATA_DATA));
			if (pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
			{
				CHECKF(pNpc);
				if(pNpc->IsAuctionNpc())
				{
					char szInfo[1024] = "NULL";
					if(sscanf(szParam, "%s", szInfo) < 1 )
					{
						LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
					}
					return(pNpc->QueryAuction()->SysAuctionStart(strcpy(szInfo, TalkText(szInfo).c_str())));
				}
			}
			return false;
		}
		break;
	case	ACTION_NPC_ACCEPT_EQUAL:
		return strcmp(pszAccept, szParam) == 0;
		break;
	default:
		::DataLogSave("ACTION[%u]: type[%u] not supported", pAction->GetKey(), pAction->GetInt(ACTIONDATA_TYPE));
	}

	return false;
}

bool CGameAction::ProcessActionMap(CActionData* pAction, LPCTSTR szParam, CUser* pUser, IRole* pRole, CItem* pItem_no_use, LPCTSTR pszAccept)
{
	CHECKF(pAction);

	switch(pAction->GetInt(ACTIONDATA_TYPE))
	{
	case	ACTION_MAP_MOVEUSER_RECT:
		{
			OBJID	idSrcMap = ID_NONE, idDstMap = ID_NONE;
			int		nSrcX = 0, nSrcCX = 0, nSrcY = 0, nSrcCY = 0;
			int		nDstX = 0, nDstCX = 0, nDstY = 0, nDstCY = 0;
			if(sscanf(szParam, "%u %d %d %d %d %u %d %d %d %d", &idSrcMap, &nSrcX, &nSrcCX, &nSrcY, &nSrcCY, 
						&idDstMap, &nDstX, &nDstCX, &nDstY, &nDstCY) != 10)
				return false;

			CGameMap* pSrcMap = MapManager()->QueryMap(idSrcMap, true);
			CGameMap* pDstMap = MapManager()->QueryMap(idDstMap, true);
			if(!pSrcMap || !pDstMap)
				return false;

			MAPTHING_SET	setTarget;
			pSrcMap->CollectTargetByRect(setTarget, OBJ_USER, nSrcX, nSrcY, nSrcCX, nSrcCY);
			int nAmount = setTarget.size();
			if(nAmount == 0)
				return true;

			bool	bRet = true;
			for(int i = 0; i < nAmount; i++)
			{
				CUser* pTarget = NULL;
				if(setTarget[i] && setTarget[i]->QueryObj(OBJ_USER, IPP_OF(pTarget)))
				{
					if(!pTarget->FlyMapRect(idDstMap, nDstX, nDstY, nDstCX, nDstCY))
						bRet = false;
				}
			}
			return bRet;
		}
		break;
	case ACTION_MAP_DROPITEM:
		{
			OBJID idItemType = ID_NONE, idMap = ID_NONE;
			POINT pos;
			if (4 == sscanf(szParam, "%u %u %d %d", &idItemType, &idMap, &pos.x, &pos.y))
			{
				CGameMap* pMap = MapManager()->QueryMap(idMap);
				if (pMap && pMap->IsLayItemEnable(pos.x, pos.y))
				{
					CMapItem* pMapItem = CMapItem::CreateNew();
					if (pMapItem)
					{
						if(pMapItem->Create(MapManager()->SpawnMapItemID(), pMap, pos, idItemType, ID_NONE))
						{
							MapManager()->QueryMapItemSet()->AddObj(pMapItem);
							return true;
						}
						else
							pMapItem->ReleaseByOwner();
					}
				}
			}
			else
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
		}
		break;

	case	ACTION_MAP_MAPEFFECT:
		{
			OBJID idMap = ID_NONE;
			int nPosX = 0, nPosY = 0;
			char szEffect[256] = "";

			if (4 == sscanf(szParam, "%u %d %d %s", &idMap, &nPosX, &nPosY, szEffect))
			{
				CGameMap* pMap = MapManager()->QueryMap(idMap);
				if (pMap)
				{
					CMsgName msg;
					IF_OK (msg.Create(NAMEACT_MAPEFFECT, szEffect, nPosX, nPosY))
						pMap->BroadcastBlockMsg(nPosX, nPosY, &msg);

					return true;
				}
			}
			else
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
		}
		break;

	case	ACTION_MAP_MOVENPC:
		{
			CNpc* pNpc;
			IRole* pRole = RoleManager()->QuerySet()->GetObj(pAction->GetInt(ACTIONDATA_DATA));
			if (pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
			{
				IF_NOT(!pNpc->IsDynaNpc())
				{
					LOGERROR("ACTION_MAP_MOVENPC works only on a fixed NPC[%d]", pNpc->GetID());
					return false;
				}

				OBJID idMap = ID_NONE;
				int nPosX = 0, nPosY = 0;

				if (3 == sscanf(szParam, "%u %d %d", &idMap, &nPosX, &nPosY))
				{
					if (pNpc->ChangePos(idMap, nPosX, nPosY))
						return true;
				}
				else
					LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
			}
		}
		break;

	case	ACTION_MAP_MAPUSER:
		{
			OBJID idMap = pAction->GetInt(ACTIONDATA_DATA);
			char szCmd[256] = "", szOpt[256] = "";
			int nData = 0;
			if (3 == sscanf(szParam, "%s %s %d", szCmd, szOpt, &nData))
			{
				CGameMap* pMap = MapManager()->QueryMap(idMap, false);
				if (!pMap)
					return false;

				int nAmount = 0;
				if (0 == stricmp("map_user", szCmd))
				{
					nAmount = pMap->GetUserAmount(false);
				}
				else if (0 == stricmp("alive_user", szCmd))
				{
					nAmount = pMap->GetUserAmount(true);
				}
				else
				{
					LOGERROR("ACTION %u: wrong param", pAction->GetID());
					return false;
				}

				if (0 == stricmp(szOpt, "=="))
					return nAmount == nData;
				else if (0 == stricmp(szOpt, "<="))
					return nAmount <= nData;
				else if (0 == stricmp(szOpt, ">="))
					return nAmount >= nData;
			}
			else
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
		}
		break;

	case	ACTION_MAP_BROCASTMSG:
		{
			CMsgTalk msg;
			IF_OK (msg.Create(SYSTEM_NAME, ALLUSERS_NAME, TalkText(szParam).c_str(), NULL, 0x0ffffff, _TXTATR_SYSTEM))
				UserManager()->BroadcastMapMsg(pAction->GetInt(ACTIONDATA_DATA), &msg);

			return true;
		}
		break;

	case	ACTION_MAP_ATTRIB:
		{
			PARAMBUF	szField;
			PARAMBUF	szOpt;
			int			nData;
			OBJID		idMap = ID_NONE;
			if (sscanf(szParam, "%s %s %d %u", szField, szOpt, &nData, &idMap) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}

			CGameMap*	pTaskMap = NULL;
			if(idMap != ID_NONE)
			{
				pTaskMap = MapManager()->QueryMap(idMap);
			}
			else
			{
				CNpc* pNpc = NULL;
				if(pUser)
					pTaskMap = pUser->GetMap();
				else if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
					pTaskMap = pNpc->GetMap();
			}
			CHECKF(pTaskMap);

			if(stricmp(szField, "synid") == 0)
			{
				if(strcmp(szOpt, "==") == 0)
				{
					if(pTaskMap->GetSynID() == nData)
						return true;
				}
				else if(strcmp(szOpt, "=") == 0)
				{
					pTaskMap->SetSynID(nData, true);
					return true;
				}
			}
			else if(stricmp(szField, "status") == 0)
			{
				if(strcmp(szOpt, "test") == 0)
				{
					if((pTaskMap->GetStatus() & nData) != 0)
						return true;
				}
				else if(strcmp(szOpt, "set") == 0)
				{
					pTaskMap->SetStatus(nData, true);
					return true;
				}
				else if(strcmp(szOpt, "reset") == 0)
				{
					pTaskMap->SetStatus(nData, false);
					return true;
				}
			}
			else if(stricmp(szField, "type") == 0)
			{
				if(strcmp(szOpt, "test") == 0)
				{
					if((pTaskMap->GetType() & nData) != 0)
						return true;
				}
			}
			else if(stricmp(szField, "res_lev") == 0)
			{
				if(strcmp(szOpt, "==") == 0)
				{
					if(pTaskMap->GetResLev() == nData)
						return true;
				}
				else if(strcmp(szOpt, "<") == 0)
				{
					if(pTaskMap->GetResLev() < nData)
						return true;
				}
				else if(strcmp(szOpt, "=") == 0)
				{
					pTaskMap->SetResLev(nData, true);
					return true;
				}
			}
			else if(stricmp(szField, "mapdoc") == 0)
			{
				if(strcmp(szOpt, "==") == 0)
				{
					if(pTaskMap->GetDocID() == nData)
						return true;
				}
				else if(strcmp(szOpt, "=") == 0)
				{
					pTaskMap->ChangeMapDoc(nData);
					return true;
				}
			}
			else if(stricmp(szField, "portal0_x") == 0)
			{
				if(strcmp(szOpt, "=") == 0)
				{
					pTaskMap->SetPortal0X(nData, UPDATE_TRUE);
					return true;
				}
			}
			else if(stricmp(szField, "portal0_y") == 0)
			{
				if(strcmp(szOpt, "=") == 0)
				{
					pTaskMap->SetPortal0Y(nData, UPDATE_TRUE);
					return true;
				}
			}
			else if(stricmp(szField,"castle") == 0)
			{
				if(stricmp(szOpt, "==") == 0)
				{
					if(pTaskMap->GetID() == nData)
						return true;
				}
			}
		}
		break;
	default:
		::DataLogSave("ACTION[%u]: type[%u] not supported", pAction->GetKey(), pAction->GetInt(ACTIONDATA_TYPE));
	}

	return false;
}

bool CGameAction::ProcessActionItemOnly(CActionData* pAction, LPCTSTR szParam, CUser* pUser, IRole* pRole, CItem* pItem, LPCTSTR pszAccept)
{
	CHECKF(pAction && pUser && pItem);

	switch(pAction->GetInt(ACTIONDATA_TYPE))
	{
	case	ACTION_ITEM_DELTHIS:
		{
			pUser->SetTaskItemID(ID_NONE);
			pUser->EraseItem(pItem->GetID(), SYNCHRO_TRUE, true);
			pUser->SendSysMsg(STR_USE_ITEM);

			m_pItem	= NULL;

			return true;
		}
		break;
	default:
		::DataLogSave("ACTION[%u]: type[%u] not supported", pAction->GetKey(), pAction->GetInt(ACTIONDATA_TYPE));
	}

	return false;
}

static CItem* FindTaskItem(CUser* pUser, OBJID idType, OBJID idItem1, OBJID idItem2, int nNum);
bool CGameAction::ProcessActionItem(CActionData* pAction, LPCTSTR szParam, CUser* pUser, IRole* pRole, CItem* pItem, LPCTSTR pszAccept)
{
	IF_NOT(pAction && pUser)
	{
		::DataLogSave("ACTION[id=%d,type=%d] called wrongly: no player found, this ACTION needs one.", pAction->GetID(), pAction->GetInt(ACTIONDATA_TYPE));
		return false;
	}

	switch(pAction->GetInt(ACTIONDATA_TYPE))
	{
	case	ACTION_ITEM_EUDEMON_REVIVE:
		{
			CEudemon* pEudemon = NULL;
			if(!pRole || !pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
				return false;

			CGameMap* pMap = pUser->GetMap();
			if(!pMap)
				return false;
			if(!pMap->IsSynMap())
				return false;

			if(pEudemon->IsAlive())
				return false;

			pEudemon->Reborn(true);
			int nLev = pEudemon->GetLev();
			if(nLev < 10)
				return true;

			int nCount = nLev < 15 ? 1 : (nLev >= 20 ? 3 : 2);
			if(pUser->QueryCombineRole()->GetMemberAmount() >= nCount)
				return true;

			pUser->CombineEudemon(pEudemon->GetItemID());
			return true;
		}
		break;
	case	ACTION_ITEM_EUDEMON_TALENT:
		{
			CEudemon* pEudemon = NULL;
			if(!pRole || !pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
				return false;

			char	szAttr[256];
			char	szOpt[256];
			int		nData = 0;
			if(sscanf(szParam, "%s %s %d", szAttr, szOpt, &nData) < 3)
				return false;

			if(strcmp(szAttr, "talent1") == 0)
			{
				if(strcmp(szOpt, "=") == 0)
				{
					if(nData == 191 || nData == 192)
						return false;
					if(pEudemon->GetInt(EUD_TALENT1) != 255)
						return false;
					return pEudemon->SetTalent(nData, 0);
				}
				else if(strcmp(szOpt, "==") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT1) == nData;
				else if(strcmp(szOpt, "<") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT1) < nData;
				else if(strcmp(szOpt, "<=") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT1) <= nData;
				else if(strcmp(szOpt, ">") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT1) > nData;
				else if(strcmp(szOpt, ">=") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT1) >= nData;
			}
			else if(strcmp(szAttr, "talent2") == 0)
			{
				if(strcmp(szOpt, "=") == 0)
				{
					if(nData == 191 || nData == 192)
						return false;
					if(pEudemon->GetInt(EUD_TALENT2) != 255)
						return false;
					return pEudemon->SetTalent(nData, 1);
				}
				else if(strcmp(szOpt, "==") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT2) == nData;
				else if(strcmp(szOpt, "<") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT2) < nData;
				else if(strcmp(szOpt, "<=") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT2) <= nData;
				else if(strcmp(szOpt, ">") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT2) > nData;
				else if(strcmp(szOpt, ">=") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT2) >= nData;
			}
			else if(strcmp(szAttr, "talent3") == 0)
			{
				if(strcmp(szOpt, "=") == 0)
				{
					if(nData == 191 && pEudemon->GetStarLevel() < 40)
						return false;
					if(nData == 192)
						return false;
					if(pEudemon->GetInt(EUD_TALENT3) != 255)
						return false;
					return pEudemon->SetTalent(nData, 2);
				}
				else if(strcmp(szOpt, "==") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT3) == nData;
				else if(strcmp(szOpt, "<") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT3) < nData;
				else if(strcmp(szOpt, "<=") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT3) <= nData;
				else if(strcmp(szOpt, ">") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT3) > nData;
				else if(strcmp(szOpt, ">=") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT3) >= nData;
			}
			else if(strcmp(szAttr, "talent4") == 0)
			{
				if(strcmp(szOpt, "=") == 0)
				{
					if(nData == 191 && pEudemon->GetStarLevel() < 40)
						return false;
					if(nData == 192)
						return false;
					if(pEudemon->GetInt(EUD_TALENT4) != 255)
						return false;
					return pEudemon->SetTalent(nData, 3);
				}
				else if(strcmp(szOpt, "==") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT4) == nData;
				else if(strcmp(szOpt, "<") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT4) < nData;
				else if(strcmp(szOpt, "<=") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT4) <= nData;
				else if(strcmp(szOpt, ">") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT4) > nData;
				else if(strcmp(szOpt, ">=") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT4) >= nData;
			}
			else if(strcmp(szAttr, "talent5") == 0)
			{
				if(strcmp(szOpt, "=") == 0)
				{
					if(nData == 192 && pEudemon->GetStarLevel() < 50)
						return false;
					if(nData == 191)
						return false;
					if(pEudemon->GetInt(EUD_TALENT5) != 255)
						return false;
					return pEudemon->SetTalent(nData, 4);
				}
				else if(strcmp(szOpt, "==") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT5) == nData;
				else if(strcmp(szOpt, "<") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT5) < nData;
				else if(strcmp(szOpt, "<=") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT5) <= nData;
				else if(strcmp(szOpt, ">") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT5) > nData;
				else if(strcmp(szOpt, ">=") == 0)
					return (BYTE)pEudemon->GetInt(EUD_TALENT5) >= nData;
			}
			else if(strcmp(szAttr, "relationship") == 0)
			{
				if(strcmp(szOpt, "set") == 0)
				{
					nData &= 0xFF000000;
					pEudemon->SetRelationBits(nData, true);
					return true;
				}
				else if(strcmp(szOpt, "cls") == 0)
				{
					nData &= 0xFF000000;
					pEudemon->ClearRelationBits(nData, true);
					return true;
				}
				else if(strcmp(szOpt, "==") == 0)
					return (pEudemon->GetInt(EUD_RELATIONSHIP) & nData) != 0;
			}
			return false;
		}
		break;
	case	ACTION_ITEM_EUDEMON_CHK:
		{
			CEudemon* pEudemon = NULL;
			if(!pRole || !pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
				return false;

			char	szAttr[256];
			char	szOpt[256];
			char	szValue[256];
			strcpy(szAttr, "");
			strcpy(szOpt, "");
			strcpy(szValue, "");
			int nLen = strlen(szParam);
			if(nLen > 255)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}

			char	szBuf[256];
			strcpy(szBuf, szParam);
			int nCount = 0;
			int nLoop = 0;
			char* pWord = strtok(szBuf, " ");
			while(pWord)
			{
				DEAD_LOOP_BREAK(nLoop, 1000)
				nCount++;
				pWord = strtok(NULL, " ");
			}
			if(nCount == 0 || nCount % 3 != 0)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			char	szBuf2[256];
			strcpy(szBuf2, szParam);
			pWord = strtok(szBuf2, " ");
			int nTriple = 0;
			bool bResult = true;
			while(pWord)
			{
				DEAD_LOOP_BREAK(nTriple, 1000)
				strcpy(szAttr, pWord);
				pWord = strtok(NULL, " ");
				strcpy(szOpt, pWord);
				pWord = strtok(NULL, " ");
				strcpy(szValue, pWord);
				pWord = strtok(NULL, " ");
				if(strcmp(szAttr, "") == 0 || strcmp(szOpt, "") == 0 || strcmp(szValue, "") == 0)
					continue;

				int nValue = atoi(szValue);
				if(stricmp(szAttr, "ismyselfeudemon") == 0)
				{
					if(strcmp(szOpt, "==") == 0)
						bResult &= ((pUser->QueryEudemonByID(pEudemon->GetID()) != NULL) == nValue);
					else
						bResult = false;
				}
				else if(stricmp(szAttr, "iscallout") == 0)
				{
					if(strcmp(szOpt, "==") == 0)
						bResult &= (pEudemon->IsPart12() == nValue);
					else
						bResult = false;
				}
				else if(stricmp(szAttr, "isalive") == 0)
				{
					if(strcmp(szOpt, "==") == 0)
						bResult &= (pEudemon->IsAlive() == nValue);
					else
						bResult = false;
				}
				else if(stricmp(szAttr, "iscombine") == 0)
				{
					if(strcmp(szOpt, "==") == 0)
						bResult &= (pEudemon->IsShowAsOwner() == nValue);
					else
						bResult = false;
				}
				else if(stricmp(szAttr, "iscancombine") == 0)
				{
					bResult &= ((pEudemon->GetInt(EUD_BASE_ABLE_MASK) & 1) != 0);
				}
				else if(stricmp(szAttr, "booklevel") == 0)
				{
					OBJID idType = pEudemon->GetItemType();
					CSkill* pSkill = pUser->QuerySkill();
					if(!pSkill)
						return false;
					CSkillData* pData = pSkill->QuerySkill((idType / 10) % 100 + 500);
					if(!pData)
						return false;
					int nLevel = pData->GetInt(SKILLDATA_LEVEL);
					if(strcmp(szOpt, "==") == 0)
						bResult &= (nLevel == nValue);
					else if(strcmp(szOpt, ">") == 0)
						bResult &= (nLevel > nValue);
					else if(strcmp(szOpt, ">=") == 0)
						bResult &= (nLevel >= nValue);
					else if(strcmp(szOpt, "<") == 0)
						bResult &= (nLevel < nValue);
					else if(strcmp(szOpt, "<=") == 0)
						bResult &= (nLevel <= nValue);
					else if(strcmp(szOpt, "!=") == 0)
						bResult &= (nLevel != nValue);
					else
						bResult = false;
				}
				else if(stricmp(szAttr, "level") == 0)
				{
					int nLevel = pEudemon->GetLev();
					if(strcmp(szOpt, "==") == 0)
						bResult &= (nLevel == nValue);
					else if(strcmp(szOpt, ">") == 0)
						bResult &= (nLevel > nValue);
					else if(strcmp(szOpt, ">=") == 0)
						bResult &= (nLevel >= nValue);
					else if(strcmp(szOpt, "<") == 0)
						bResult &= (nLevel < nValue);
					else if(strcmp(szOpt, "<=") == 0)
						bResult &= (nLevel <= nValue);
					else if(strcmp(szOpt, "!=") == 0)
						bResult &= (nLevel != nValue);
					else
						bResult = false;
				}
				else if(stricmp(szAttr, "damage") == 0)
				{
					int nDamage = pEudemon->GetInt(EUD_DAMAGE_TYPE);
					if(strcmp(szOpt, "==") == 0)
						bResult &= (nDamage == nValue);
					else if(strcmp(szOpt, ">") == 0)
						bResult &= (nDamage > nValue);
					else if(strcmp(szOpt, ">=") == 0)
						bResult &= (nDamage >= nValue);
					else if(strcmp(szOpt, "<") == 0)
						bResult &= (nDamage < nValue);
					else if(strcmp(szOpt, "<=") == 0)
						bResult &= (nDamage <= nValue);
					else if(strcmp(szOpt, "!=") == 0)
						bResult &= (nDamage != nValue);
					else
						bResult = false;
				}
				else if(stricmp(szAttr, "absorbghost") == 0)
				{
					double fProgress = pEudemon->GetRebornProgress();
					if(strcmp(szOpt, "==") == 0)
						bResult &= (fabs(fProgress - (nValue * 0.01)) <= 0.000001);
					else if(strcmp(szOpt, ">") == 0)
						bResult &= (fProgress > (nValue * 0.01));
					else if(strcmp(szOpt, ">=") == 0)
						bResult &= (fProgress >= (nValue * 0.01));
					else if(strcmp(szOpt, "<") == 0)
						bResult &= (fProgress < (nValue * 0.01));
					else if(strcmp(szOpt, "<=") == 0)
						bResult &= (fProgress <= (nValue * 0.01));
					bResult &= (!(fabs(fProgress - (nValue * 0.01)) <= 0.000001) && fProgress != (nValue * 0.01));
				}

				strcpy(szAttr, "");
				strcpy(szOpt, "");
				strcpy(szValue, "");
				if(!bResult)
					return bResult;
			}
			return bResult;
		}
		break;
	case	ACTION_ITEM_EUDEMON_CHG:
		{
			if(!pRole)
				return false;
			char	szAttr[256] = "";
			int		nData = 0;
			if(sscanf(szParam, "%s %d", szAttr, &nData) != 2)
				return false;
			CEudemon* pEudemon = NULL;
			if(!pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
				return false;

			if(stricmp(szAttr, "damage") == 0)
			{
				if(nData < 1 || nData > 5)
				{
					::DataLogSave("CHGDAMAGE nData[%d] error.", nData);
					return false;
				}
				if(nData == 5)
					pEudemon->Mutate(true);
				else
					pEudemon->SetInt(EUD_DAMAGE_TYPE, nData, true);
				pEudemon->SynchroAttrib(12, nData);
				return true;
			}
			else if(stricmp(szAttr, "realive") == 0)
			{
				pEudemon->AddRebornProgress(nData * 0.01);
				return false;
			}
			return false;
		}
		break;
	case	ACTION_ITEM_HATCH_EGG_A:
		{
			int nMonopoly = 0;
			int nRet = sscanf(szParam, "%d", &nMonopoly);
			ItemInfoStruct	info;
			CHECKF(ItemType()->GetInfo(1081980, &info));
			info.idOwner	= pUser->GetID();
			info.idPlayer	= pUser->GetID();
			info.nPosition	= pUser->QueryPackage()->GetItemPositionByType(info.idType);
			info.nIdent		&= ~1;
			if(nRet > 0)
				info.ucMonopoly	= nMonopoly;
			else
				info.ucMonopoly	= m_infoTrigger.dwItemStatus & 3;
			CItem* pItem = CItem::CreateItemObj(&info);
			CHECKF(pItem);
			if(!CEudemon::Hatch(pUser, pItem, false))
				return false;
			if(!pUser->AddItem(pItem, true, true, false))
			{
				::LogSave("AddItem failed in CUser::AwardItem. XO--1081980");
				pItem->DeleteRecord();
				pItem->ReleaseByOwner();
				return false;
			}
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByItemID(pItem->GetID());
			if(!pEudemon)
				return true;
			pEudemon->SetInt(EUD_LUCK, 50);
			pEudemon->SetInt(EUD_LEVEL, 80);
			pEudemon->SetInt(EUD_REBORN_TIMES, 1);
			pEudemon->SetInt(EUD_PHYATK_GROW_RATE, 0x4408);
			pEudemon->SetInt(EUD_PHYATK_GROW_RATE_MAX, 0x6130);
			pEudemon->SetInt(EUD_MAGICATK_GROW_RATE, 0x3098);
			pEudemon->SetInt(EUD_MAGICATK_GROW_RATE_MAX, 0x4408);
			pEudemon->SetInt(EUD_LIFE, pEudemon->GetMaxLife(1));
			if(pEudemon->GetInitLife() == 0)
				pEudemon->SetInt(EUD_INITIAL_LIFE, 20);
			if(pEudemon->GetInt(EUD_LIFE_GROW_RATE) == 0)
				pEudemon->SetInt(EUD_LIFE_GROW_RATE, 2500);
			if(nMonopoly)
				pEudemon->SetRelationBits(nMonopoly << 24, false);
			pEudemon->SetInt(EUD_STAR_LEV, pEudemon->CalcStarLev(NULL, false));
			pEudemon->AddFidelity(8000, true);
			pEudemon->SendAllAttrib(true);
			pUser->QueryEudemonOfficial()->UpdateEudemon(pEudemon);
			CounterMgr()->EudStarUpAll(pEudemon->GetInt(EUD_ITEM_TYPE), 0, pEudemon->GetStarLevel());
			return true;
		}
		break;
	case	ACTION_ITEM_HATCH_EGG_B:
		{
			int nMonopoly = 0;
			int nRet = sscanf(szParam, "%d", &nMonopoly);
			ItemInfoStruct	info;
			CHECKF(ItemType()->GetInfo(1081980, &info));
			info.idOwner	= pUser->GetID();
			info.idPlayer	= pUser->GetID();
			info.nPosition	= pUser->QueryPackage()->GetItemPositionByType(info.idType);
			info.nIdent		&= ~1;
			if(nRet > 0)
				info.ucMonopoly	= nMonopoly;
			else
				info.ucMonopoly	= m_infoTrigger.dwItemStatus & 3;
			CItem* pItem = CItem::CreateItemObj(&info);
			CHECKF(pItem);
			if(!CEudemon::Hatch(pUser, pItem, false))
				return false;
			if(!pUser->AddItem(pItem, true, true, false))
			{
				::LogSave("AddItem failed in CUser::AwardItem. XO--1081980");
				pItem->DeleteRecord();
				pItem->ReleaseByOwner();
				return false;
			}
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByItemID(pItem->GetID());
			if(!pEudemon)
				return true;
			pEudemon->SetInt(EUD_LUCK, 50);
			pEudemon->SetInt(EUD_LEVEL, 80);
			pEudemon->SetInt(EUD_REBORN_TIMES, 1);
			pEudemon->SetInt(EUD_PHYATK_GROW_RATE, 0x3F98);
			pEudemon->SetInt(EUD_PHYATK_GROW_RATE_MAX, 0x5AD9);
			pEudemon->SetInt(EUD_MAGICATK_GROW_RATE, 0x2D6C);
			pEudemon->SetInt(EUD_MAGICATK_GROW_RATE_MAX, 0x3F98);
			pEudemon->SetInt(EUD_LIFE, pEudemon->GetMaxLife(1));
			if(nMonopoly)
				pEudemon->SetRelationBits(nMonopoly << 24, false);
			pEudemon->SetInt(EUD_STAR_LEV, pEudemon->CalcStarLev(NULL, false));
			pEudemon->AddFidelity(8000, true);
			pEudemon->SendAllAttrib(true);
			pUser->QueryEudemonOfficial()->UpdateEudemon(pEudemon);
			CounterMgr()->EudStarUpAll(pEudemon->GetInt(EUD_ITEM_TYPE), 0, pEudemon->GetStarLevel());
			return true;
		}
		break;
	case	ACTION_ITEM_HATCH_EGG_C:
		{
			int nMonopoly = 0;
			int nRet = sscanf(szParam, "%d", &nMonopoly);
			ItemInfoStruct	info;
			CHECKF(ItemType()->GetInfo(1081980, &info));
			info.idOwner	= pUser->GetID();
			info.idPlayer	= pUser->GetID();
			info.nPosition	= pUser->QueryPackage()->GetItemPositionByType(info.idType);
			info.nIdent		&= ~1;
			if(nRet > 0)
				info.ucMonopoly	= nMonopoly;
			else
				info.ucMonopoly	= m_infoTrigger.dwItemStatus & 3;
			CItem* pItem = CItem::CreateItemObj(&info);
			CHECKF(pItem);
			if(!CEudemon::Hatch(pUser, pItem, false))
				return false;
			if(!pUser->AddItem(pItem, true, true, false))
			{
				::LogSave("AddItem failed in CUser::AwardItem. XO--1081980");
				pItem->DeleteRecord();
				pItem->ReleaseByOwner();
				return false;
			}
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByItemID(pItem->GetID());
			if(!pEudemon)
				return true;
			pEudemon->SetInt(EUD_LUCK, 50);
			pEudemon->SetInt(EUD_LEVEL, 80);
			pEudemon->SetInt(EUD_REBORN_TIMES, 1);
			pEudemon->SetInt(EUD_PHYATK_GROW_RATE, 0x3877);
			pEudemon->SetInt(EUD_PHYATK_GROW_RATE_MAX, 0x50AA);
			pEudemon->SetInt(EUD_MAGICATK_GROW_RATE, 0x2855);
			pEudemon->SetInt(EUD_MAGICATK_GROW_RATE_MAX, 0x3877);
			pEudemon->SetInt(EUD_LIFE, pEudemon->GetMaxLife(1));
			pEudemon->SetInt(EUD_STAR_LEV, pEudemon->CalcStarLev(NULL, false));
			pEudemon->AddFidelity(8000, true);
			pEudemon->SendAllAttrib(true);
			pUser->QueryEudemonOfficial()->UpdateEudemon(pEudemon);
			CounterMgr()->EudStarUpAll(pEudemon->GetInt(EUD_ITEM_TYPE), 0, pEudemon->GetStarLevel());
			return true;
		}
		break;
	case	ACTION_ITEM_HATCH_EGG_D:
		{
			int nMonopoly = 0;
			int nRet = sscanf(szParam, "%d", &nMonopoly);
			ItemInfoStruct	info;
			CHECKF(ItemType()->GetInfo(1081990, &info));
			info.idOwner	= pUser->GetID();
			info.idPlayer	= pUser->GetID();
			info.nPosition	= pUser->QueryPackage()->GetItemPositionByType(info.idType);
			info.nIdent		&= ~1;
			if(nRet > 0)
				info.ucMonopoly	= nMonopoly;
			else
				info.ucMonopoly	= m_infoTrigger.dwItemStatus & 3;
			CItem* pItem = CItem::CreateItemObj(&info);
			CHECKF(pItem);
			if(!CEudemon::Hatch(pUser, pItem, false))
				return false;
			if(!pUser->AddItem(pItem, true, true, false))
			{
				::LogSave("AddItem failed in CUser::AwardItem. O--1081990");
				pItem->DeleteRecord();
				pItem->ReleaseByOwner();
				return false;
			}
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByItemID(pItem->GetID());
			if(!pEudemon)
				return true;
			pEudemon->SetInt(EUD_LUCK, 50);
			pEudemon->SetInt(EUD_LEVEL, 80);
			pEudemon->SetInt(EUD_REBORN_TIMES, 1);
			pEudemon->SetInt(EUD_PHYATK_GROW_RATE, 0x35BF);
			pEudemon->SetInt(EUD_PHYATK_GROW_RATE_MAX, 0x4CC7);
			pEudemon->SetInt(EUD_MAGICATK_GROW_RATE, 0x2664);
			pEudemon->SetInt(EUD_MAGICATK_GROW_RATE_MAX, 0x35BF);
			pEudemon->SetInt(EUD_LIFE, pEudemon->GetMaxLife(1));
			pEudemon->SetInt(EUD_STAR_LEV, pEudemon->CalcStarLev(NULL, false));
			pEudemon->AddFidelity(8000, true);
			pEudemon->SendAllAttrib(true);
			pUser->QueryEudemonOfficial()->UpdateEudemon(pEudemon);
			CounterMgr()->EudStarUpAll(pEudemon->GetInt(EUD_ITEM_TYPE), 0, pEudemon->GetStarLevel());
			return true;
		}
		break;
	case	ACTION_ITEM_HATCH_EGG_E:
		{
			OBJID idType = 1081990;
			int nMonopoly = 0;
			int nRet = sscanf(szParam, "%d", &nMonopoly);
			ItemInfoStruct	info;
			CHECKF(ItemType()->GetInfo(idType, &info));
			info.idOwner	= pUser->GetID();
			info.idPlayer	= pUser->GetID();
			info.nPosition	= pUser->QueryPackage()->GetItemPositionByType(info.idType);
			info.nIdent		&= ~1;
			if(nRet > 0)
				info.ucMonopoly	= nMonopoly;
			else
				info.ucMonopoly	= m_infoTrigger.dwItemStatus & 3;
			CItem* pItem = CItem::CreateItemObj(&info);
			CHECKF(pItem);
			if(!CEudemon::Hatch(pUser, pItem, false))
				return false;
			if(!pUser->AddItem(pItem, true, true, false))
			{
				::LogSave("AddItem failed in CUser::AwardItem. O--1081990");
				pItem->DeleteRecord();
				pItem->ReleaseByOwner();
				return false;
			}
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByItemID(pItem->GetID());
			if(!pEudemon)
				return true;
			pEudemon->SetInt(EUD_LUCK, 50);
			pEudemon->SetInt(EUD_LEVEL, 80);
			pEudemon->SetInt(EUD_REBORN_TIMES, 1);
			pEudemon->SetInt(EUD_PHYATK_GROW_RATE, 0x31EB);
			pEudemon->SetInt(EUD_PHYATK_GROW_RATE_MAX, 0x474F);
			pEudemon->SetInt(EUD_MAGICATK_GROW_RATE, 0x23A8);
			pEudemon->SetInt(EUD_MAGICATK_GROW_RATE_MAX, 0x31EB);
			pEudemon->SetInt(EUD_LIFE, pEudemon->GetMaxLife(1));
			if(nMonopoly)
				pEudemon->SetRelationBits(nMonopoly << 24, false);
			pEudemon->SetInt(EUD_STAR_LEV, pEudemon->CalcStarLev(NULL, false));
			pEudemon->AddFidelity(8000, true);
			pEudemon->SendAllAttrib(true);
			pUser->QueryEudemonOfficial()->UpdateEudemon(pEudemon);
			CounterMgr()->EudStarUpAll(pEudemon->GetInt(EUD_ITEM_TYPE), 0, pEudemon->GetStarLevel());
			return true;
		}
		break;
	case	ACTION_ITEM_FLOWER_QUERY:
		{
			CUser* pTarget = NULL;
			if(!pRole || !pRole->QueryObj(OBJ_USER, IPP_OF(pTarget)))
				return false;
			return pUser->QueryFlowerMgr()->IsCanSendFlower(pTarget, false);
		}
		break;
	case	ACTION_ITEM_FLOWER_SEND:
		{
			CUser* pTarget = NULL;
			if(!pRole || !pRole->QueryObj(OBJ_USER, IPP_OF(pTarget)))
				return false;
			char	szAttr[256];
			char	szOpt[256];
			char	szText[256];
			int		nAmount;
			int		nData2 = 0;
			DWORD	dwData3 = 0;
			int		nData4 = 0;
			int		nData5 = 0;
			DWORD	dwData6 = 0;
			if(sscanf(szParam, "%s %s %d %d %u %d %s %d %u", szAttr, szOpt, &nAmount, &nData2, &dwData3, &nData4, szText, &nData5, &dwData6) < 7)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			OBJID idItemType = ID_NONE;
			if(pItem)
				idItemType = pItem->GetInt(ITEMDATA_TYPE);
			if(stricmp(szAttr, "flower") != 0 || strcmp(szOpt, "+=") != 0)
				return false;
			return pUser->QueryFlowerMgr()->SendFlowerEx(pTarget, nAmount, pAction->GetInt(ACTIONDATA_DATA), idItemType, nData2, dwData3, nData4, TalkText(szText).c_str(), nData5, dwData6);
		}
		break;
	case	ACTION_ITEM_FLOWER_ADD:
		{
			CUser* pTarget = NULL;
			if(!pRole || !pRole->QueryObj(OBJ_USER, IPP_OF(pTarget)))
				return false;
			char	szAttr[256];
			char	szOpt[256];
			int		nAmount;
			if(sscanf(szParam, "%s %s %d", szAttr, szOpt, &nAmount) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			OBJID idItemType = ID_NONE;
			if(pItem)
				idItemType = pItem->GetInt(ITEMDATA_TYPE);
			if(stricmp(szAttr, "flower") != 0 || strcmp(szOpt, "+=") != 0)
				return false;
			return pUser->QueryFlowerMgr()->SendFlower(pTarget->GetID(), nAmount, pAction->GetInt(ACTIONDATA_DATA), idItemType);
		}
		break;
	case	ACTION_ITEM_CALLUP_SPELL:
		{
			if(!pItem)
				return false;
			if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind45))
				return false;
			if(pItem->GetInt(ITEMDATA_TYPE) % 10 != 0)
				return false;
			CTeam* pTeam = pUser->GetTeam();
			if(!pTeam)
				return false;
			if(pTeam->GetMemberAmount() <= 1)
				return false;
			if(pTeam->GetLeader() != pUser->GetID())
				return false;

			CMsgAction	msg;
			IF_OK(msg.CreateA(pUser->GetID(),0,pItem->GetID(),actionCallUpSpellOwner))
				pUser->SendMsg(&msg);
			return true;
		}
		break;
	case	ACTION_ITEM_TRANS_SPELL:
		{
			if(!pItem)
				return false;
			if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind45))
				return false;
			if(pItem->GetInt(ITEMDATA_TYPE) % 10 != 1)
				return false;
			CTeam* pTeam = pUser->GetTeam();
			if(!pTeam)
				return false;
			if(pTeam->GetMemberAmount() <= 1)
				return false;

			CMsgAction	msg;
			IF_OK(msg.CreateA(pUser->GetID(),0,pItem->GetID(),actionTransSpell))
				pUser->SendMsg(&msg);
			return true;
		}
		break;
	case	ACTION_ITEM_IDENTIFY_SPELL:
		{
			if(!pItem)
				return false;
			if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind45))
				return false;
			if(pItem->GetInt(ITEMDATA_TYPE) % 10 != 4)
				return false;
			if(!pUser->IsAlive())
			{
				pUser->SendSysMsg("You must be revived before using an equipment identification scroll.");
				return false;
			}

			CMsgAction	msg;
			IF_OK(msg.CreateA(pUser->GetID(),0,pItem->GetID(),actionIdentifySpell))
				pUser->SendMsg(&msg);
			return true;
		}
		break;
	case	ACTION_ITEM_QUERYEUDSCORE_SPELL:
		{
			if(!pItem)
				return false;
			if(pItem->GetInt(ITEMDATA_TYPE) != 810002)
				return false;
			if(!pUser->IsAlive())
			{
				pUser->SendSysMsg("You must be revived before using a Eudemon rating scroll.");
				return false;
			}

			CMsgAction	msg;
			IF_OK(msg.CreateA(pUser->GetID(),0,pItem->GetID(),actionQueryEudScoreSpell))
				pUser->SendMsg(&msg);
			return true;
		}
		break;
	case	ACTION_ITEM_MULTIDEL:
		{
			OBJID idType0 = ID_NONE, idType1 = ID_NONE;
			int nNum = 0, nMode = 0;
			if(sscanf(szParam, "%u %u %d %d", &idType0, &idType1, &nNum, &nMode) < 3)
				return false;
			return pUser->MultiDelItem(idType0, idType1, nNum, nMode != 1);
		}
		break;
	case ACTION_ITEM_MULTICHK:
		{
			OBJID idType0 = ID_NONE, idType1 = ID_NONE;
			int nNum = 0, nMode = 0;
			if(sscanf(szParam, "%u %u %d %d", &idType0, &idType1, &nNum, &nMode) < 3)
				return false;
			return pUser->MultiCheckItem(idType0, idType1, nNum, nMode != 1);
		}
		break;
	case	ACTION_ITEM_REPAIR:
		{
			CItem* pEquip = pUser->GetEquipItemByPos(pAction->GetInt(ACTIONDATA_DATA));
			if (pEquip)
			{
				pEquip->SetInt(ITEMDATA_AMOUNT, pEquip->GetInt(ITEMDATA_AMOUNTLIMIT), true);
				pEquip->SendInfo(pUser);
				return true;
			}
		}
		break;
	case	ACTION_ITEM_HOLE:
		{
			char szCmd[256] = "";
			int nData = 0;
			if (2 == sscanf(szParam, "%s %u", szCmd, &nData))
			{
				if (0 == stricmp(szCmd, "ChkHole"))
				{
					CItem* pItem = pUser->GetWeaponR();
					if (pItem)
					{
						if (1 == nData && GEM_NONE != pItem->GetInt(ITEMDATA_GEM1))
							return true;
						else if (2 == nData && GEM_NONE != pItem->GetInt(ITEMDATA_GEM2))
							return true;
					}
				}
				else if (0 == stricmp(szCmd, "MakeHole"))
				{
					CItem* pItem = pUser->GetWeaponR();
					if (pItem)
					{
						bool bMake = false;
						if (1 == nData && GEM_NONE == pItem->GetInt(ITEMDATA_GEM1))
						{
							pItem->SetInt(ITEMDATA_GEM1, GEM_HOLE, true);
							bMake = true;
						}

						if (2 == nData 
							&& GEM_NONE != pItem->GetInt(ITEMDATA_GEM1)
							&& GEM_NONE == pItem->GetInt(ITEMDATA_GEM2))
						{
							pItem->SetInt(ITEMDATA_GEM2, GEM_HOLE, true);
							bMake = true;
						}

						if (bMake)
						{
							pUser->ItemLog(pItem, false);

							CMsgItemInfo msg;
							IF_OK (msg.Create(pItem, ITEMINFO_UPDATE))
								pUser->SendMsg(&msg);

							return true;
						}
					}
				}
			}
		}
		break;	
	case	ACTION_ITEM_ADD:
	case	ACTION_ITEM_ADD_TIMELIMIT:
	case	ACTION_ITEM_ADD_KILLCOUNT:
		{
			CItem* pItem = pUser->AwardItem(pAction->GetInt(ACTIONDATA_DATA), false, false, false, 0);
			if(pItem)
			{
				int	nAmount, nAmountLimit, nIdent, nGem1, nGem2, nMagic1, nMagic2, nMagic3, nData, nWarGhostExp, nGemType, nAvailableTime, nMonopoly;
				nAmount = nAmountLimit = nIdent = nGem1 = nGem2 = nMagic1 = nMagic2 = nMagic3 = nData = nWarGhostExp = nGemType = nAvailableTime = nMonopoly = 0;
				int nCount = sscanf(szParam, "%u %u %u %u %u %u %u %u %d %u %u %u %u", 
					&nAmount, &nAmountLimit, &nIdent, &nGem1, &nGem2, &nMagic1, &nMagic2, &nMagic3, &nData, &nWarGhostExp, &nGemType, &nAvailableTime, &nMonopoly);
				if(nCount > 0)
				{
					if(nAmount)
						pItem->SetInt(ITEMDATA_AMOUNT, nAmount);
					if(nAmountLimit)
						pItem->SetInt(ITEMDATA_AMOUNTLIMIT, nAmountLimit);
					if(nGem1)
						pItem->SetInt(ITEMDATA_GEM1, nGem1);
					if(nGem2)
						pItem->SetInt(ITEMDATA_GEM2, nGem2);
					if(nMagic1)
						pItem->SetInt(ITEMDATA_MAGIC1, nMagic1);
					if(nMagic2)
						pItem->SetInt(ITEMDATA_MAGIC2, nMagic2);
					if(nMagic3)
						pItem->SetInt(ITEMDATA_MAGIC3, nMagic3);
					if(nCount >= 13)
						pItem->SetInt(ITEMDATA_ITEM_MONOPOLY, nMonopoly);
					if(pAction->GetInt(ACTIONDATA_TYPE) == ACTION_ITEM_ADD_KILLCOUNT)
					{
						CMonsterTypeData* pType = MonsterType()->GetObj(nWarGhostExp);
						CHECKF(pType);
						OBJID idEvent = pType->GetInt(NPCTYPEDATA_TYPE) + 1000000000;
						CStatistic* pStatistic = pUser->QueryStatistic();
						if(pStatistic)
							pItem->SetInt(ITEMDATA_DATA, pStatistic->GetEventData(idEvent));
					}
					else if(nData)
						pItem->SetInt(ITEMDATA_DATA, nData);
					if(nWarGhostExp)
						pItem->SetInt(ITEMDATA_WARGHOSTEXP, nWarGhostExp);
					if(nGemType)
						pItem->SetInt(ITEMDATA_GEMTYPE, nGemType);
					if(pAction->GetInt(ACTIONDATA_TYPE) == ACTION_ITEM_ADD_TIMELIMIT)
						pItem->SetInt(ITEMDATA_AVAILABLETIME, ::DateStampPass(::DateStamp(), nAvailableTime));
					else if(nAvailableTime)
						pItem->SetInt(ITEMDATA_AVAILABLETIME, nAvailableTime);

					pItem->SetInt(ITEMDATA_IDENT, nIdent, true);
					pUser->ItemLog(pItem, false);
				}
				if(nCount < 13)
					pItem->SetInt(ITEMDATA_ITEM_MONOPOLY, m_infoTrigger.dwItemStatus & 3);

				OBJID idItemType = pItem->GetInt(ITEMDATA_TYPE);
				if((idItemType % 10000000) / 100000 == 10 && CItem::GetItemType(idItemType) == 50000)
				{
					pItem->AdjustOriginalGrowth();
				}

				if(CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_mount))
				{
					int nIntimacy	= pItem->GetInt(ITEMDATA_INTIMACY);
					int nAdjust		= nIntimacy*25/100;
					nIntimacy	+= ::RandGet(nAdjust * 2) - nAdjust;
					pItem->SetInt(ITEMDATA_INTIMACY, nIntimacy);
				}

				CMsgItemInfo msg;
				if(msg.Create(pItem, ITEMINFO_ADDITEM))
					pUser->SendMsg(&msg);
				return true;
			}
		}
		break;
	case	ACTION_ITEM_DEL:
		{
			OBJID idType = pAction->GetInt(ACTIONDATA_DATA);
			OBJID idTrigger = m_infoTrigger.idItem;
			OBJID idFound = m_infoTrigger.idLastFound;
			CItem* pItem = NULL;
			OBJID idItem = ID_NONE;
			int nNum = 0;
			if(idType)
			{
				nNum = atoi(szParam);
				pItem = ::FindTaskItem(pUser, idType, idTrigger, idFound, nNum);
				if(!pItem)
					return false;
				idItem = pItem->GetID();
			}
			else
			{
				if(strlen(szParam) == 0)
					return false;
				pItem = pUser->GetTaskItem(szParam, false);
				::DataLogSave("action %u. don't use this type.", pAction->GetID());
			}
			if(!pItem)
				return false;
			idItem = pItem->GetID();
			OBJID idTriggerNow = m_pItem ? m_pItem->GetID() : ID_NONE;
			if(nNum < 1)
				nNum = 1;
			IUserPackage* pPackage = pUser->QueryPackage();
			if(!pPackage)
				return false;
			if(!pUser->SpendItem(pItem, nNum, pPackage->GetItemPosition(pItem), true))
				return false;
			if(idItem == idTriggerNow && !pUser->GetItem(idItem))
			{
				pUser->SetTaskItemID(ID_NONE);
				m_pItem	= NULL;
			}
			return true;
		}
		break;
	case	ACTION_ITEM_CHECK:
		{
			CItem* pItem = NULL;
			OBJID idType = pAction->GetInt(ACTIONDATA_DATA);
			if(idType)
			{
				int nNum = 0, nMode = 0;
				sscanf(szParam, "%d %d", &nNum, &nMode);
				pItem = pUser->GetTaskItemByType(idType, nNum, nMode != 1);
			}
			else
			{
				if(strlen(szParam) == 0)
					return false;
				char szName[256] = "";
				int nMode = 0;
				if(sscanf(szParam, "%s %d", szName, &nMode) <= 0)
					return false;
				pItem = pUser->GetTaskItem(szParam, nMode != 1);
			}
			if(!pItem)
				return false;
			m_infoTrigger.idLastFound = pItem->GetID();
			return true;
		}
		break;
	case	ACTION_ITEM_ATTR:
		{
			char	szAttr[256];
			char	szOpt[256];
			int		nData = 0;
			if(sscanf(szParam, "%s %s %d", szAttr, szOpt, &nData) < 3)
				return false;
			CItem* pItem = pUser->GetItemByType(pAction->GetInt(ACTIONDATA_DATA));
			if(!pItem)
				return false;

			if(strcmp(szAttr, "amount") == 0)
			{
				if(strcmp(szOpt, "=") == 0)
				{
					nData = __max(nData, 0);
					nData = __min(nData, pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
					pItem->SetInt(ITEMDATA_AMOUNT, nData, true);
					pItem->SendInfo(pUser);
					return true;
				}
				else if(strcmp(szOpt, "==") == 0)
					return pItem->GetInt(ITEMDATA_AMOUNT) == nData;
				else if(strcmp(szOpt, "<") == 0)
					return pItem->GetInt(ITEMDATA_AMOUNT) < nData;
				else if(strcmp(szOpt, "<=") == 0)
					return pItem->GetInt(ITEMDATA_AMOUNT) <= nData;
				else if(strcmp(szOpt, ">") == 0)
					return pItem->GetInt(ITEMDATA_AMOUNT) > nData;
				else if(strcmp(szOpt, ">=") == 0)
					return pItem->GetInt(ITEMDATA_AMOUNT) >= nData;
				else if(strcmp(szOpt, "+=") == 0)
				{
					nData += pItem->GetInt(ITEMDATA_AMOUNT);
					nData = __max(nData, 0);
					nData = __min(nData, pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
					pItem->SetInt(ITEMDATA_AMOUNT, nData, true);
					pItem->SendInfo(pUser);
					return true;
				}
			}
			else if(strcmp(szAttr, "monopoly") == 0)
			{
				if(strcmp(szOpt, "chk") == 0)
					return pItem->TestStatus(nData);
				else if(strcmp(szOpt, "set") == 0)
				{
					pItem->AddStatus(nData, true);
					pItem->SendInfo(pUser);
					return false;
				}
				else if(strcmp(szOpt, "cls") == 0)
				{
					pItem->ClearStatus(nData, true);
					pItem->SendInfo(pUser);
					return false;
				}
			}
			return false;
		}
		break;
	case	ACTION_ITEM_LEAVESPACE:
		{
			int		nSpace, nWeight, nPackType;
			if(sscanf(szParam, "%d %d %d", &nSpace, &nWeight, &nPackType) == 3)
			{
				if(pUser->IsBackPackSpare(nSpace, nPackType, nWeight))
					return true;
			}
			else
			{
				ASSERT(!"ACTION_ITEM_LEAVESPACE no param");
			}
		}
		break;
	case	ACTION_ITEM_CHK_KILLCOUNT:
		{
			int nKey = 0, nAdd = 0;
			if(sscanf(szParam, "%d %d", &nKey, &nAdd) != 2)
			{
				::DataLogSave("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			OBJID idType = pAction->GetInt(ACTIONDATA_DATA);
			if(idType == ID_NONE)
				idType = 500003;
			vector<CItem*>	setItem;
			pUser->GetItemsByType(setItem, idType, ITEMPOSITION_BACKPACK);
			if(setItem.empty())
				return false;
			OBJID idEvent = nKey + 1000000000;
			for(int i = 0; i < setItem.size(); i++)
			{
				CItem* pTaskItem = setItem[i];
				if(!pTaskItem)
					continue;
				CMonsterTypeData* pType = MonsterType()->GetObj(pTaskItem->GetInt(ITEMDATA_WARGHOSTEXP));
				CHECKF(pType);
				if(pType->GetInt(NPCTYPEDATA_TYPE) + 1000000000 == idEvent)
				{
					CStatistic* pStatistic = pUser->QueryStatistic();
					if(pStatistic && pStatistic->GetEventData(idEvent) >= pTaskItem->GetInt(ITEMDATA_DATA) + nAdd)
					{
						pUser->EraseItem(pTaskItem->GetID(), true, true);
						return true;
					}
				}
			}
			return false;
		}
		break;
	case ACTION_ENCASH_CHIP:
		{
			CHECKF(pItem);
			DEBUG_TRY
			int nMoney = pItem->GetInt(ITEMDATA_DATA);
			pUser->GainMoneySaved(nMoney, SYNCHRO_TRUE);
			IF_NOT(pUser->SpendItem(pItem))
		    	return false;
			DEBUG_CATCH("Encash Chip Error!")
			return true;
		}
		break;
	default:
		::DataLogSave("ACTION[%u]: type[%u] not supported", pAction->GetKey(), pAction->GetInt(ACTIONDATA_TYPE));
	}

	return false;
}

static CItem* FindTaskItem(CUser* pUser, OBJID idType, OBJID idItem1, OBJID idItem2, int nNum)
{
	if(idType == ID_NONE)	return NULL;
	CItem* pItem = pUser->GetItem(idItem1);
	if(pItem && pItem->GetInt(ITEMDATA_TYPE) == idType && pItem->GetInt(ITEMDATA_AMOUNT) >= nNum && !pItem->TestStatus(3))	return pItem;
	pItem = pUser->GetItem(idItem2);
	if(pItem && pItem->GetInt(ITEMDATA_TYPE) == idType && pItem->GetInt(ITEMDATA_AMOUNT) >= nNum && !pItem->TestStatus(3))	return pItem;
	pItem = pUser->GetTaskItemByType(idType, nNum, true);
	if(pItem)	return pItem;
	pItem = pUser->GetItem(idItem1);
	if(pItem && pItem->GetInt(ITEMDATA_TYPE) == idType && pItem->GetInt(ITEMDATA_AMOUNT) >= nNum)	return pItem;
	pItem = pUser->GetItem(idItem2);
	if(pItem && pItem->GetInt(ITEMDATA_TYPE) == idType && pItem->GetInt(ITEMDATA_AMOUNT) >= nNum)	return pItem;
	return pUser->GetTaskItemByType(idType, nNum, false);
}
bool CGameAction::ProcessActionNpcOnly(CActionData* pAction, LPCTSTR szParam, CUser* pUser_NoUse, IRole* pRole, CItem* pItem_NoUse, LPCTSTR pszAccept)
{
	CHECKF(pAction);

	CNpc* pNpc;
	IF_NOT(pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return false;

	switch(pAction->GetInt(ACTIONDATA_TYPE))
	{
	default:
		::DataLogSave("ACTION[%u]: type[%u] not supported", pAction->GetKey(), pAction->GetInt(ACTIONDATA_TYPE));
	}

	return false;
}

bool CGameAction::ProcessActionSyn(CActionData* pAction, LPCTSTR szParam, CUser* pUser, IRole* pRole, CItem* pItem, LPCTSTR pszAccept)
{
	IF_NOT(pAction && pUser)
	{
		::DataLogSave("ACTION[id=%d,type=%d] called wrongly: no player found, this ACTION needs one.", pAction->GetID(), pAction->GetInt(ACTIONDATA_TYPE));
		return false;
	}

	switch(pAction->GetInt(ACTIONDATA_TYPE))
	{
	case	ACTION_SYN_PROFFER:
		{
			if(pUser->GetSynID() == ID_NONE)
				return false;
			char	szAttr[256];
			char	szOpt[256];
			DWORD	dwData = 0;
			if(sscanf(szParam, "%s %s %d", szAttr, szOpt, &dwData) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			CSynAttr* pSynAttr = pUser->QuerySynAttr();
			if(pUser->GetSynID() == ID_NONE)
				return false;
			if(!pSynAttr)
				return false;
			int nKind = pAction->GetInt(ACTIONDATA_DATA);
			if(stricmp(szAttr, "proffer") != 0)
				return false;

			if(strcmp(szOpt, "+=") == 0)
			{
				switch(nKind)
				{
				case 1:
					pSynAttr->SetProfferMoney(__max(pUser->QuerySynAttr()->GetProfferMoney() + dwData, 0));
					pSynAttr->SendProfferAttrib(3, NULL);
					return true;
				case 2:
					pSynAttr->SetProfferExploit(pUser->QuerySynAttr()->GetProfferExploit() + dwData);
					pSynAttr->SendProfferAttrib(2, NULL);
					return true;
				case 3:
					pSynAttr->SetProfferTrain(__max(pUser->QuerySynAttr()->GetProfferTrain() + dwData, 0));
					pSynAttr->SendProfferAttrib(4, NULL);
					return true;
				case 4:
					pSynAttr->SetProfferEudemon(__max(pUser->QuerySynAttr()->GetEudProffer() + dwData, 0));
					pSynAttr->SendProfferAttrib(5, NULL);
					return true;
				case 5:
					pSynAttr->SetProfferEMoney(__max(pUser->QuerySynAttr()->GetProfferEMoney() + dwData, 0));
					pSynAttr->SendProfferAttrib(6, NULL);
					return true;
				}
				return false;
			}
			else if(strcmp(szOpt, "=") == 0)
			{
				switch(nKind)
				{
				case 1:
					pSynAttr->SetProfferMoney(dwData);
					pSynAttr->SendProfferAttrib(3, NULL);
					return true;
				case 2:
					pSynAttr->SetProfferExploit(dwData);
					pSynAttr->SendProfferAttrib(2, NULL);
					return true;
				case 3:
					pSynAttr->SetProfferTrain(dwData);
					pSynAttr->SendProfferAttrib(4, NULL);
					return true;
				case 4:
					pSynAttr->SetProfferEudemon(dwData);
					pSynAttr->SendProfferAttrib(5, NULL);
					return true;
				case 5:
					pSynAttr->SetProfferEMoney(dwData);
					pSynAttr->SendProfferAttrib(6, NULL);
					return true;
				}
				return false;
			}

			DWORD dwValue = 0;
			switch(nKind)
			{
			case 1:
				dwValue = pSynAttr->GetProfferMoney();
				break;
			case 2:
				dwValue = pSynAttr->GetProfferExploit();
				break;
			case 3:
				dwValue = pSynAttr->GetProfferTrain();
				break;
			case 4:
				dwValue = pSynAttr->GetProfferTrain();
				break;
			case 5:
				dwValue = pSynAttr->GetProfferEMoney();
				break;
			}
			if(strcmp(szOpt, "==") == 0)
				return dwValue == dwData;
			else if(strcmp(szOpt, "<") == 0)
				return dwValue < dwData;
			else if(strcmp(szOpt, "<=") == 0)
				return dwValue <= dwData;
			else if(strcmp(szOpt, ">") == 0)
				return dwValue > dwData;
			else if(strcmp(szOpt, ">=") == 0)
				return dwValue >= dwData;
			else if(strcmp(szOpt, "!=") == 0)
				return dwValue != dwData;
			return false;
		}
		break;
	case	ACTION_SYN_CREATE:
		{
			int		nLevel, nReqMoney, nMoneyLeave;
			if(sscanf(szParam, "%u %u %u %d", &nLevel, &nReqMoney, &nMoneyLeave) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}

			if(pUser->GetSynID() != ID_NONE)
				return false;

			if(!pszAccept)
				return false;

			if (strlen(pszAccept) < 2 || 
					strlen(pszAccept) >= _MAX_NAMESIZE ||
						!::NameStrCheck((char*)pszAccept))
			{
				pUser->SendSysMsg("Invalid /rank9999 name!");
				return false;
			}
			if(!StrChecker()->IsLegal(pszAccept))
			{
				pUser->SendMessageBox("Error: The name you chose contains sensitive words. Please try another name!");
				return false;
			}
			if(pUser->GetLev() < (DWORD)nLevel)
			{
				pUser->SendSysMsg("Your level is below %d!", nLevel);
				return false;
			}
			if(pUser->GetMoney() < (DWORD)nReqMoney)
			{
				pUser->SendSysMsg("You have less than %d gold!", nReqMoney);
				return false;
			}
			int nAmount = SynManager()->GetSynAmount();
			for(int i = 0; i < nAmount; i++)
			{
				CSyndicate* pSyn = SynManager()->GetSynByIndex(i);
				if(pSyn && strcmp(pszAccept, pSyn->GetStr(SYNDATA_NAME)) == 0)
					return false;
			}

			OBJID idSyn = pUser->QuerySynAttr()->CreateSyndicate(pszAccept, nMoneyLeave);
			if(idSyn == ID_NONE)
				return false;
			CHECKF(pUser->SpendMoney(nReqMoney, SYNCHRO_TRUE));
			{
				CMsgSyndicate	msg;
				OBJID idFealty = ID_NONE;
				IF_OK(msg.Create(NPCMSG_CREATE_SYN, idFealty))
					MapGroup(PID)->QueryIntraMsg()->SendNpcMsg(idSyn, &msg);
			}
			return true;
		}
		break;
	case	ACTION_SYN_DESTROY:
		{
			OBJID idSyn = pUser->GetSynID();
			if(idSyn == ID_NONE)
				return false;

			if(pUser->GetStatusMask() & 6)
			{
				pUser->SendMessageBox("This account is protected and can't do this. Ask customer service to remove protection.");
				return false;
			}

			if(pUser->GetSynRank() != RANK_Leader)
			{
				pUser->SendSysMsg(STR_NOT_AUTHORIZED);
				return false;
			}

			OBJID idFealty = ID_NONE;
			CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
			if (pSyn)
				idFealty = pSyn->GetInt(SYNDATA_FEALTY);

			if(!SynManager()->DestroySyndicate(idSyn, ID_NONE))
				return false;
			{
				CMsgSyndicate	msg;
				IF_OK(msg.Create(NPCMSG_DESTROY_SYN, (OBJID)ID_NONE))
					MapGroup(PID)->QueryIntraMsg()->SendNpcMsg(idSyn, &msg);
			}
			return true;
		}
		break;
	case	ACTION_SYN_ATTR:
		{
			PARAMBUF	szField;
			PARAMBUF	szOpt;
			int 		nData;
			OBJID		idSyn=ID_NONE;
			if(sscanf(szParam, "%s %s %d %u", szField, szOpt, &nData, &idSyn) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}
			
			if(idSyn == ID_NONE)
				idSyn = pUser->GetSynID();
			CHECKF(idSyn);
			
			CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
			CHECKF(pSyn);
			
			if (stricmp(szField, "money") == 0)
			{
				if(strcmp(szOpt, "+=") == 0)
				{
					pSyn->AddMoney(nData, true);
					return true;
				}
				else if(strcmp(szOpt, "<") == 0)
				{
					if(pSyn->GetInt64(SYNDATA_MONEY) < nData)
						return true;
				}
			}
			else if (stricmp(szField, "repute") ==0)
			{
				if(strcmp(szOpt, "+=") == 0)
				{
					pSyn->AddData(SYNDATA_REPUTE, nData, true, true);
					return true;
				}
				else if(strcmp(szOpt, "<") == 0)
				{
					if(pSyn->GetInt(SYNDATA_REPUTE) < nData)
						return true;
				}
			}
			else if (stricmp(szField, "membernum") ==0)
			{
				if(strcmp(szOpt, "<") == 0 && pSyn->GetMemberAmount() < nData)
					return true;
				if(strcmp(szOpt, ">=") == 0 && pSyn->GetMemberAmount() >= nData)
					return true;
			}
			else if (stricmp(szField, "fealty") == 0)
			{
				if(strcmp(szOpt, "==") == 0)
				{
					if(pSyn->GetInt(SYNDATA_FEALTY) == nData)
						return true;
				}
			}
			else if (stricmp(szField, "level") == 0)
			{
				if (pSyn->GetInt(SYNDATA_FEALTY)!=ID_NONE)
					return false;
				if(pSyn->GetInt(SYNDATA_LEADERID) != pUser->GetID())
					return false;

				if (strcmp(szOpt, "=") == 0)
				{
					IF_NOT (nData >= SYNRANK_ONE && nData <= SYNRANK_FOUR)
						return false;
					
					pSyn->SetData(SYNDATA_RANK, nData, true);
					return true;
				}
				else if (strcmp(szOpt, "+=") == 0)
				{
					int nRank = pSyn->GetInt(SYNDATA_RANK);
					nRank += nData;
					nRank = __min(SYNRANK_FOUR, __max(SYNRANK_ONE, nRank));
					
					pSyn->SetData(SYNDATA_RANK, nRank, true);
					return true;
				}
				else if (strcmp(szOpt, "<") == 0)
				{
					if (pSyn->GetInt(SYNDATA_RANK) < nData)
						return true;
				}
				else if (strcmp(szOpt, "==") == 0)
				{
					if (pSyn->GetInt(SYNDATA_RANK) == nData)
						return true;
				}
			}
			else if (stricmp(szField, "belongtoSyndicate") == 0)
				return true;
			else if (stricmp(szField, "member_title") == 0)
			{
				if (strcmp(szOpt, "=") == 0)
				{
					pSyn->ChangeMemberTitle(nData, true, true);
					return true;
				}
			}
			return false;
		}
		break;
	default:
		::DataLogSave("ACTION[%u]: type[%u] not supported", pAction->GetKey(), pAction->GetInt(ACTIONDATA_TYPE));
	}

	return false;
}

bool CGameAction::ProcessActionUser(CActionData* pAction, LPCTSTR szParam, CUser* pUser, IRole* pRole, CItem* pItem, LPCTSTR pszAccept)
{
	if (!pAction || !pUser)
	{
		::DataLogSave("ACTION[id=%d,type=%d] called wrongly: no player found, this ACTION needs one.", pAction->GetID(), pAction->GetInt(ACTIONDATA_TYPE));
		return false;
	}

	switch(pAction->GetInt(ACTIONDATA_TYPE))
	{
	case ACTION_USER_TUTOREXP_GODTIME:
		{
			char szField[128] = "";
			char szOpt[128] = "";
			DWORD dwData = 0;
			if (3 != sscanf(szParam, "%s %s %u", szField, szOpt, &dwData))
				return false;

			CTutorexpData* pExpData = CTutorexpData::CreateNew();
			if (!pExpData)
				return false;
			if (!pExpData->Create(pUser->GetID(), Database()))
				return false;

			if (0 == strcmp(szField, "godtime"))
			{
				if (0 == strcmp(szOpt, ">="))
				{
					if ((DWORD)pExpData->GetInt(TUTOREXPDATA_GODTIME) >= dwData)
					{
						SAFE_RELEASE(pExpData);
						return true;
					}
				}
				else if (0 == strcmp(szOpt, "=="))
				{
					if ((DWORD)pExpData->GetInt(TUTOREXPDATA_GODTIME) == dwData)
					{
						SAFE_RELEASE(pExpData);
						return true;
					}
				}
				else if (0 == strcmp(szOpt, "+="))
				{
					int nData = pExpData->GetInt(TUTOREXPDATA_GODTIME) + dwData;
					if (nData < 0)
					{
						SAFE_RELEASE(pExpData);
						return false;
					}
					pExpData->SetInt(TUTOREXPDATA_GODTIME, nData);
					pExpData->Update();
					SAFE_RELEASE(pExpData);
					return true;
				}
				else if (0 == strcmp(szOpt, "="))
				{
					pExpData->SetInt(TUTOREXPDATA_GODTIME, dwData);
					pExpData->Update();
					SAFE_RELEASE(pExpData);
					return true;
				}
			}
			SAFE_RELEASE(pExpData);
			return false;
		}
		break;
	case ACTION_USER_COOLDOWN8:
		{
			return VariableSet()->SetCoolDown(pUser->GetID(), 8, 0);
		}
		break;
	case ACTION_USER_GHOSTEXCHG_UPLEV:
		{
			if (pAction->GetInt(ACTIONDATA_DATA) != 0)
				return true;
			pUser->GhostExchgUplev();
			return true;
		}
		break;
	case ACTION_USER_BUSINESS:
		{
			if (pUser->GetTaskNpcID() == ID_NONE)
				return false;
			DWORD dwData1 = 0, dwData3 = 0;
			int nData2 = 0;
			if (3 != sscanf(szParam, "%u %d %u", &dwData1, &nData2, &dwData3))
				return false;
			return pUser->QueryBusiness()->StartBusiness(pAction->GetInt(ACTIONDATA_DATA), dwData1, nData2, dwData3);
		}
		break;
	case ACTION_USER_BUSINESS2:
		{
			return pUser->QueryBusiness()->SellGoods();
		}
		break;
	case ACTION_USER_STATUS157:
		{
			return pUser->QueryStatus(157) != NULL;
		}
		break;
	case ACTION_USER_TASK_MANAGER:
		{
			int nData = pAction->GetInt(ACTIONDATA_DATA);
			IF_NOT(nData>0)
				return false;

			char szOpt[128] = "";

			CTaskDetail * pTask = pUser->GetTaskDetail();
			IF_NOT(pTask)
				return false;

			if (1 == sscanf(szParam, "%s", szOpt))
			{
				if(0 == stricmp(szOpt,"new"))
				{
					if (pTask->QueryData(pUser->GetID(), nData))
						return false;

					ST_TASKDETAILDATA stData;
					stData.idTask = nData;
					stData.idUser = pUser->GetID();
					stData.nCompleteNum = 0;
					stData.nTaskPhase = 0;
					return pTask->CreateNewTaskDetailData(&stData);
				}
				else if(0 == stricmp(szOpt,"delete"))
				{
					return pTask->DeleteData(pUser->GetID(), nData);
				}
				else if(0 == stricmp(szOpt,"isexit"))
				{
					return (pTask->QueryData(pUser->GetID(), nData) != NULL);
				}
			}
		}
		break;
	case ACTION_USER_TASK_OPE:
		{
			char szCurOpt[128] = {0}, szOpe[128] = {0};
			int  nCurData = -1;

			if (3 == sscanf(szParam, "%s %s %d",szOpe, szCurOpt, &nCurData))
			{
				int nData = pAction->GetInt(ACTIONDATA_DATA);
				CTaskDetail * pTask = pUser->GetTaskDetail();
				IF_NOT(pTask)
					return false;

				CTaskDetailData * pTaskData = NULL;
				if(nData > 0)
				{
					pTaskData = pTask->QueryData(pUser->GetID(),nData);
				}
				else if(nData == -1)
				{
					pTaskData = pTask->QueryData(pUser->TaskIterator());
				}
				if (!pTaskData)
					return false;

				if(0 == strcmp(szOpe,"phase"))
				{
					int nPhaseLimit = 255;
					if(0 == strcmp(szCurOpt,">="))
					{
						return pTaskData->GetInt(TASKDETAILDATA_TASKPHASE) >= nCurData;
					}
					else if(0 == strcmp(szCurOpt,"=="))
					{
						return pTaskData->GetInt(TASKDETAILDATA_TASKPHASE) == nCurData;
					}
					else if(0 == strcmp(szCurOpt,"+="))
					{
						int nPhase = AddToTop(pTaskData->GetInt(TASKDETAILDATA_TASKPHASE),nCurData,PHASE_LIMIT);
						pTaskData->SetInt(TASKDETAILDATA_TASKPHASE,nPhase,true);
						return true;
					}
					else if(0 == strcmp(szCurOpt,"="))
					{
						CHECKF(nCurData<=PHASE_LIMIT);
						pTaskData->SetInt(TASKDETAILDATA_TASKPHASE,nCurData,true);
						return true;
					}
				}
				else if(0 == strcmp(szOpe,"completenum"))
				{
					if(0 == strcmp(szCurOpt,">="))
					{
						return pTaskData->GetInt(TASKDETAILDATA_TASKCOMPLETENUM) >= nCurData;
					}
					else if(0 == strcmp(szCurOpt,"=="))
					{
						return pTaskData->GetInt(TASKDETAILDATA_TASKCOMPLETENUM) == nCurData;
					}
					else if(0 == strcmp(szCurOpt,"+="))
					{
						int nNum = AddToTop(pTaskData->GetInt(TASKDETAILDATA_TASKCOMPLETENUM),nCurData,COMPLETENUM_LIMIT);
						pTaskData->SetInt(TASKDETAILDATA_TASKCOMPLETENUM,nNum,true);
						return true;
					}
					else if(0 == strcmp(szCurOpt,"="))
					{
						CHECKF(nCurData<=COMPLETENUM_LIMIT);
						pTaskData->SetInt(TASKDETAILDATA_TASKCOMPLETENUM,nCurData,true);
						return true;
					}
				}
			}
			if (1 == sscanf(szParam, "%s",szOpe))
			{
				if(0 == strcmp(szOpe,"begintime"))
				{
					if(2 == sscanf(szParam, "%s %s",szOpe,szCurOpt))
					{
						if(0 == strcmp(szCurOpt,"+="))
						{
							if(3 == sscanf(szParam, "%s %s %d",szOpe,szCurOpt,&nCurData))
							{
								int nData = pAction->GetInt(ACTIONDATA_DATA);
								CTaskDetail * pTask = pUser->GetTaskDetail();
								IF_NOT(pTask)
									return false;

								CTaskDetailData * pTaskData = NULL;
								if(nData > 0)
								{
									 pTaskData = pTask->QueryData(pUser->GetID(),nData);
								}
								else if(nData == -1)
								{
									 pTaskData = pTask->QueryData(pUser->TaskIterator());
								}
								if (!pTaskData)
									return false;

								int nTimeData = nCurData;
								CHECKF(nTimeData > 0);
								time_t ltime = (time_t)pTaskData->GetInt(TASKDETAILDATA_TASKCOMPLETENUM);
								struct tm *pTime;
								pTime = localtime( &ltime );
								CHECKF(pTime);
								pTime->tm_sec = pTime->tm_sec + nTimeData;
								CHECKF(pTime);
								time_t t1 = mktime(pTime);
								pTaskData->SetInt(TASKDETAILDATA_TASKBEGINTIME,(int)t1,true);
								return true;
							}
						}
						else if(0 == strcmp(szCurOpt,">="))
						{
							int nYear = 0, nMonth = 0, nDay = 0, nHour = 0, nMinute = 0, nSec = 0;
							if(8 == sscanf(szParam, "%s %s %d-%d-%d %d:%d:%d",szOpe,szCurOpt,&nYear, &nMonth, &nDay, &nHour, &nMinute, &nSec))
							{
								int nData = pAction->GetInt(ACTIONDATA_DATA);
								CTaskDetail * pTask = pUser->GetTaskDetail();
								IF_NOT(pTask)
									return false;

								CTaskDetailData * pTaskData = NULL;
								if(nData > 0)
								{
									pTaskData = pTask->QueryData(pUser->GetID(),nData);
								}
								else if(nData == -1)
								{
									pTaskData = pTask->QueryData(pUser->TaskIterator());
								}
								if (!pTaskData)
									return false;

								struct tm time0;
								memset(&time0, 0L, sizeof(tm));
								time0.tm_year	=nYear-1900;
								time0.tm_mon	=nMonth-1;
								time0.tm_mday	=nDay;
								time0.tm_hour	=nHour;
								time0.tm_min	=nMinute;
								time0.tm_sec	=nSec;
								time_t t0	=mktime(&time0);
								return pTaskData->GetInt(TASKDETAILDATA_TASKBEGINTIME) >= (int)t0;
							}
						}
						else if(0 == strcmp(szCurOpt,"=="))
						{
							int nYear = 0, nMonth = 0, nDay = 0, nHour = 0, nMinute = 0, nSec = 0;
							if(8 == sscanf(szParam, "%s %s %d-%d-%d %d:%d:%d",szOpe,szCurOpt,&nYear, &nMonth, &nDay, &nHour, &nMinute, &nSec))
							{
								int nData = pAction->GetInt(ACTIONDATA_DATA);
								CTaskDetail * pTask = pUser->GetTaskDetail();
								IF_NOT(pTask)
									return false;

								CTaskDetailData * pTaskData = NULL;
								if(nData > 0)
								{
									pTaskData = pTask->QueryData(pUser->GetID(),nData);
								}
								else if(nData == -1)
								{
									pTaskData = pTask->QueryData(pUser->TaskIterator());
								}
								if (!pTaskData)
									return false;

								struct tm time0;
								memset(&time0, 0L, sizeof(tm));
								time0.tm_year	=nYear-1900;
								time0.tm_mon	=nMonth-1;
								time0.tm_mday	=nDay;
								time0.tm_hour	=nHour;
								time0.tm_min	=nMinute;
								time0.tm_sec	=nSec;
								time_t t0	=mktime(&time0);
								return pTaskData->GetInt(TASKDETAILDATA_TASKBEGINTIME) == (int)t0;
							}
						}
						else if(0 == strcmp(szCurOpt,"="))
						{
							int nYear = 0, nMonth = 0, nDay = 0, nHour = 0, nMinute = 0, nSec = 0;
							if(8 == sscanf(szParam, "%s %s %d-%d-%d %d:%d:%d",szOpe,szCurOpt,&nYear, &nMonth, &nDay, &nHour, &nMinute, &nSec))
							{
								int nData = pAction->GetInt(ACTIONDATA_DATA);
								CTaskDetail * pTask = pUser->GetTaskDetail();
								IF_NOT(pTask)
									return false;

								CTaskDetailData * pTaskData = NULL;
								if(nData > 0)
								{
									pTaskData = pTask->QueryData(pUser->GetID(),nData);
								}
								else if(nData == -1)
								{
									pTaskData = pTask->QueryData(pUser->TaskIterator());
								}
								if (!pTaskData)
									return false;

								struct tm time0;
								memset(&time0, 0L, sizeof(tm));
								time0.tm_year	=nYear-1900;
								time0.tm_mon	=nMonth-1;
								time0.tm_mday	=nDay;
								time0.tm_hour	=nHour;
								time0.tm_min	=nMinute;
								time0.tm_sec	=nSec;
								time_t t0	=mktime(&time0);
								pTaskData->SetInt(TASKDETAILDATA_TASKBEGINTIME, (int)t0,true);
								return true;
							}

						}
						else if(0 == strcmp(szCurOpt,"reset"))
						{
							int nData = pAction->GetInt(ACTIONDATA_DATA);
							CTaskDetail * pTask = pUser->GetTaskDetail();
							IF_NOT(pTask)
								return false;

							CTaskDetailData * pTaskData = NULL;
							if(nData > 0)
							{
								pTaskData = pTask->QueryData(pUser->GetID(),nData);
							}
							else if(nData == -1)
							{
								pTaskData = pTask->QueryData(pUser->TaskIterator());
							}
							if (!pTaskData)
								return false;
							time_t tCur=time(NULL);
							pTaskData->SetInt(TASKDETAILDATA_TASKBEGINTIME, (int)tCur,true);
							return true;
						}
					}
				}
			}
			return false;
		}
		break;
	case ACTION_USER_TASK_LOCALTIME:
		{
			int nData = pAction->GetInt(ACTIONDATA_DATA);
			IF_NOT(nData>0)
				return false;

			CTaskDetail * pTask = pUser->GetTaskDetail();
			IF_NOT(pTask)
				return false;

			int  nCurData =0;

			if (1 == sscanf(szParam, "%d",&nCurData))
			{
				time_t ltime;
				time( &ltime);
				struct tm *pTime;
				pTime = localtime( &ltime );
				CHECKF(pTime);
				pTime->tm_sec = pTime->tm_sec - nCurData;
				CHECKF(pTime);
				time_t tCmp = mktime(pTime);

				CTaskDetailData * pTaskData = pTask->QueryData(pUser->GetID(),nData);
				if(pTaskData && tCmp > pTaskData->GetInt(TASKDETAILDATA_TASKBEGINTIME) )
					return true;
			}
			return false;
		}
		break;
	case ACTION_USER_TASK_DAYS:
		{
			int nData = pAction->GetInt(ACTIONDATA_DATA);
			CHECKF(nData>0);

			CTaskDetail * pTask = pUser->GetTaskDetail();
			CHECKF(pTask);

			int nDays = 0;
			if (1 != sscanf(szParam, "%d", &nDays))
				return false;
			CTaskDetailData * pTaskData = pTask->QueryData(pUser->GetID(), nData);
			if (!pTaskData)
				return false;

			time_t ltime = (time_t)pTaskData->GetInt(TASKDETAILDATA_TASKBEGINTIME);
			struct tm *pTime;
			pTime = localtime( &ltime );
			CHECKF(pTime);
			pTime->tm_hour	= 0;
			pTime->tm_min	= 0;
			pTime->tm_sec	= 0;
			ltime = mktime(pTime);
			time_t tCur;
			time(&tCur);
			return tCur - nDays*86400 >= ltime;
		}
		break;
	case ACTION_USER_CHKOUT_CARD2:	{ if (pUser->CheckOutCard2()) return true; }	break;
	case ACTION_USER_CHKOUT_CARD2_MUL:
		{
			if (pUser->CheckOutCard2Mul())
				return true;
		}
		break;
	case ACTION_USER_CHKOUT_CARD:	{ if (pUser->CheckOutCard()) return true; }	break;
	case	ACTION_USER_MEDIAPLAY:
		{
			char szOpt[256]		= "";
			char szMedia[256]	= "";
			if (2 == sscanf(szParam, "%s %s", szOpt, szMedia))
			{
				if (0 == stricmp(szOpt, "play"))
				{
					CMsgName msg;
					IF_OK(msg.Create(NAMEACT_PLAYER_WAVE, szMedia))
						pUser->SendMsg(&msg);

				}
				else if (0 == stricmp(szOpt, "broacast"))
				{
					CMsgName msg;
					IF_OK(msg.Create(NAMEACT_PLAYER_WAVE, szMedia))
						pUser->BroadcastRoomMsg(&msg, true);
				}
			}
		}
		break;

	case	ACTION_USER_TASKMASK:
		{
			char szOpt[256] = "";
			int idx = 0;

			if (2 == sscanf(szParam, "%s %d", szOpt, &idx))
			{
				if (0 == stricmp(szOpt, "chk"))
				{
					if (pUser->ChkTaskMask(idx))
						return true;
				}
				else if (0 == stricmp(szOpt, "add"))
				{
					pUser->AddTaskMask(idx);
					return true;
				}
				else if (0 == stricmp(szOpt, "clr"))
				{
					pUser->ClrTaskMask(idx);
					return true;
				}
				else
					LOGERROR("ACTION %u: wrong parameter", pAction->GetID());
			}
		}
		break;
	case ACTION_USER_MK1508:
		{
			int nData1 = 0, nData2 = 0;
			if (sscanf(szParam, "%d %d", &nData1, &nData2) < 1)	return false;
			return pUser->ActionPart53(nData1, pAction->GetInt(ACTIONDATA_DATA), nData2 != 0, 0);
		}
		break;
	case ACTION_USER_TASKDATA_C:
		{
			char szOpt[256] = "";
			int idx = 0, nData = 0;
			if (3 != sscanf(szParam, "%s %d %d", szOpt, &idx, &nData))
				return false;
			if (0 == stricmp(szOpt, "chk"))
			{
				if (pUser->ChkTaskNibble(idx, nData))
					return true;
			}
			else if (0 == stricmp(szOpt, "add"))
			{
				pUser->AddTaskNibble(idx, nData);
				pUser->SendTaskDataAttrib(0x3B, true);
				return true;
			}
			else if (0 == stricmp(szOpt, "set"))
			{
				pUser->SetTaskNibble(idx, nData);
				pUser->SendTaskDataAttrib(0x3B, true);
				return true;
			}
			else if (0 == stricmp(szOpt, "clr"))
			{
				pUser->ClrTaskNibble(idx);
				pUser->SendTaskDataAttrib(0x3B, true);
				return true;
			}
			else
				LOGERROR("ACTION %u: wrong parameter", pAction->GetID());
		}
		break;
	case ACTION_USER_TASKDATA_A:
		{
			char szOpt[256] = "";
			int idx = 0;
			if (2 != sscanf(szParam, "%s %d", szOpt, &idx))	return false;
			if (0 == stricmp(szOpt, "chk"))
			{
				if (pUser->ChkTaskBit(idx))
					return true;
			}
			else if (0 == stricmp(szOpt, "set"))
			{
				pUser->SetTaskBit(idx);
				pUser->SendTaskDataAttrib(0x36, true);
				return true;
			}
			else if (0 == stricmp(szOpt, "clr"))
			{
				pUser->ClrTaskBit(idx);
				pUser->SendTaskDataAttrib(0x36, true);
				return true;
			}
			else
				LOGERROR("ACTION %u: wrong parameter", pAction->GetID());
		}
		break;
	case ACTION_USER_TASKDATA_B:
		{
			char szOpt[256] = "";
			int idx = 0, nData = 0;
			if (3 != sscanf(szParam, "%s %d %d", szOpt, &idx, &nData))
				return false;
			if (0 == stricmp(szOpt, "chk"))
			{
				if (pUser->ChkTaskDigit(idx, nData))
					return true;
			}
			else if (0 == stricmp(szOpt, "add"))
			{
				pUser->AddTaskDigit(idx, nData);
				pUser->SendTaskDataAttrib(0x37, true);
				return true;
			}
			else if (0 == stricmp(szOpt, "set"))
			{
				pUser->SetTaskDigit(idx, nData);
				pUser->SendTaskDataAttrib(0x37, true);
				return true;
			}
			else if (0 == stricmp(szOpt, "clr"))
			{
				pUser->ClrTaskDigit(idx);
				pUser->SendTaskDataAttrib(0x37, true);
				return true;
			}
			else
				LOGERROR("ACTION %u: wrong parameter", pAction->GetID());
		}
		break;
	case	ACTION_USER_EFFECT:
		{
			char szOpt[256] = "";
			char szEffect[256] = "";

			if (2 == sscanf(szParam, "%s %s", szOpt, szEffect))
			{
				if (0 == stricmp(szOpt, "self"))
				{
					CMsgName msg;
					IF_OK (msg.Create(NAMEACT_ROLEEFFECT, szEffect, pUser->GetID()))
						pUser->BroadcastRoomMsg(&msg, true);

					return true;
				}
				else if (0 == stricmp(szOpt, "couple"))
				{
					CMsgName msg;
					IF_OK (msg.Create(NAMEACT_ROLEEFFECT, szEffect, pUser->GetID()))
						pUser->BroadcastRoomMsg(&msg, true);

					if (pUser->IsMarried())
					{
						CUser* pMate = UserManager()->GetUser(pUser->GetMate());
						if (pMate)
						{
							IF_OK (msg.Create(NAMEACT_ROLEEFFECT, szEffect, pMate->GetID()))
								pMate->BroadcastRoomMsg(&msg, true);
						}
					}

					return true;
				}
				else if (0 == stricmp(szOpt, "team"))
				{
					CMsgName msg;
					IF_OK (msg.Create(NAMEACT_ROLEEFFECT, szEffect, pUser->GetID()))
						pUser->BroadcastRoomMsg(&msg, true);

					CTeam* pTeam = pUser->GetTeam();
					if (pTeam)
					{
						int nTeamMembers = pTeam->GetMemberAmount();
						for (int i=0; i<nTeamMembers; i++)
						{
							OBJID idMember = pTeam->GetMemberByIndex(i);
							CUser* pMember = UserManager()->GetUser(idMember);
							if (pMember && pMember != pUser)
							{
								CMsgName msg;
								IF_OK (msg.Create(NAMEACT_ROLEEFFECT, szEffect, pMember->GetID()))
									pMember->BroadcastRoomMsg(&msg, true);
							}
						}
					}

					return true;
				}
				else if (0 == stricmp(szOpt, "target"))
				{
					if (pRole)
					{
						CMsgName msg;
						IF_OK (msg.Create(NAMEACT_ROLEEFFECT, szEffect, pRole->GetID()))
							pRole->BroadcastRoomMsg(&msg, true);

						return true;
					}
				}
				else if (0 == stricmp(szOpt, "self_exclude"))
				{
					CMsgName msg;
					IF_OK (msg.Create(NAMEACT_ROLEEFFECT, szEffect, pUser->GetID()))
						pUser->BroadcastRoomMsg(&msg, false);
					return true;
				}
				else if (0 == stricmp(szOpt, "target_exclude"))
				{
					if (pRole)
					{
						CMsgName msg;
						IF_OK (msg.Create(NAMEACT_ROLEEFFECT, szEffect, pRole->GetID()))
							pRole->BroadcastRoomMsg(&msg, false);
						return true;
					}
				}
				else if (0 == stricmp(szOpt, "selflone"))
				{
					CMsgName msg;
					IF_OK (msg.Create(NAMEACT_ROLEEFFECT, szEffect, pUser->GetID()))
						pUser->SendMsg(&msg);
					return true;
				}
				else if (0 == stricmp(szOpt, "targetlone"))
				{
					if (pRole)
					{
						CMsgName msg;
						IF_OK (msg.Create(NAMEACT_ROLEEFFECT, szEffect, pRole->GetID()))
							pRole->SendMsg(&msg);
						return true;
					}
				}
				else
					LOGERROR("ACTION %u: wrong parameter", pAction->GetID());
			}
			else
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
		}
		break;

	case	ACTION_USER_SEX:
		{
			return (pUser->GetSex() == 1);
		}
		break;

	case	ACTION_USER_MARRIAGE:
		{
			return pUser->IsMarried();
		}
		break;

	case	ACTION_USER_DIVORCE:
		{
			return pUser->Divorce();
		}
		break;

	case	ACTION_USER_BONUS:
		{
			return pUser->DoBonus();
		}
		break;

	case ACTION_USER_FILELOG:
		{
			char szFile[256] = "";
			char szText[1024] = "";
			if (0 == sscanf(szParam, "%s %s", szFile, szText))
				return false;
			strcpy(szText, szParam + strlen(szFile) + 1);
			::MyLogSave(szFile, szText);
			return true;
		}
		break;
	case ACTION_USER_TUTOR_BONUS:
		{
			if (pAction->GetInt(ACTIONDATA_DATA) != 0)
				return false;
			CTutor* pTutor = pUser->QueryTutor();
			if (!pTutor)
				return false;

			OBJID idAccount = ID_NONE;
			CUser* pTutorUser = UserManager()->GetUser(pTutor->GetTutorID());
			if (pTutorUser)
				idAccount = pTutorUser->GetAccountID();
			else
			{
				char szSQL[1024];
				sprintf(szSQL, "SELECT account_id FROM %s WHERE id=%u", _TBL_USER, pTutor->GetTutorID());
				CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
				if (pRes)
					idAccount = pRes->GetInt(0);
			}
			CHECKF(idAccount != ID_NONE);

			char szSQL[1024];
			sprintf(szSQL, "INSERT INTO %s SET id_account=%u, action=%u, flag=0", _TBL_BONUS, idAccount, atoi(szParam));
			Database()->ExecuteSQL(szSQL, true);
		}
		break;
	case	ACTION_USER_ATTR:
		{
			PARAMBUF	szAttr;
			PARAMBUF	szOpt;
			PARAMBUF	szData;
			if(sscanf(szParam, "%s %s %s", szAttr, szOpt, szData) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}
			if (!m_pGameActionUserAttribProc)
				return false;
			return m_pGameActionUserAttribProc->Process(pAction, pUser, szAttr, szOpt, szData);
		}
		break;
	case ACTION_EUDEMON_ANY_DEAD:
		{
			bool bRet = false;
			int nAmount = pUser->GetEudemonAmount();
			for (int i = 0; i < nAmount; i++)
			{
				CEudemon* pEudemon = pUser->GetEudemonByIndex(i);
				if (pEudemon && !pEudemon->IsAlive())
				{
					bRet = true;
					break;
				}
			}
			return bRet;
		}
		break;
	case ACTION_EUDEMON_COMBINE:
		{
			int nAmount = pUser->GetEudemonAmount();
			if (nAmount <= 0)
				return true;
			for (int i = 0; i < nAmount; i++)
			{
				CEudemon* pEudemon = pUser->GetEudemonByIndex(i);
				if (!pEudemon || !pEudemon->IsAlive() || !pEudemon->IsPart12())
					continue;
				int nLev = pUser->GetLev();
				if (nLev < 10)
					continue;
				int nNeed = 0;
				if (nLev < 15)
					nNeed = 1;
				else
					nNeed = (nLev >= 20) + 2;
				if (pUser->QueryCombineRole()->GetMemberAmount() < nNeed)
					pUser->CombineEudemon(pEudemon->GetItemID());
			}
			return true;
		}
		break;
	case ACTION_EUDEMON_REVIVE_ALL:
		{
			int nAmount = pUser->GetEudemonAmount();
			if (nAmount <= 0)
				return true;
			for (int i = 0; i < nAmount; i++)
			{
				CEudemon* pEudemon = pUser->GetEudemonByIndex(i);
				if (pEudemon && !pEudemon->IsAlive())
					pEudemon->Reborn(true);
			}
			return true;
		}
		break;
	case ACTION_USER_MAP_POINT:
		{
			int nPosX = 0, nPosY = 0;
			DWORD dwData = 0;
			if (sscanf(szParam, "%d %d %u", &nPosX, &nPosY, &dwData) < 2)
			{
				::DataLogSave("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			CGameMap* pMap = pUser->GetMap();
			CHECKF(pMap);
			if (nPosX < 0 || nPosY < 0 || nPosX >= pMap->GetWidth() || nPosY >= pMap->GetHeight())
			{
				::DataLogSave("ACTION %u: wrong coordinates", pAction->GetID());
				return false;
			}
			{ CMsgAction2 msg; if(msg.Create(action2_MapPoint, pUser->GetID(), nPosX, nPosY, 0, 0, dwData)) pUser->SendMsg(&msg); }
			return true;
		}
		break;
	case ACTION_USER_MERGE_FLY:
		{
			if (!pszAccept || pszAccept[0] == 0)
				return false;
			if (!CMerge::CheckMergeFly(pUser, pszAccept))
				return false;
			pUser->FlyMap(pUser->GetRecordMapID(), pUser->GetRecordPosX(), pUser->GetRecordPosY());
		}
		break;
	case ACTION_USER_REBORN_HERE:
		{
			CGameMap* pMap = pUser->GetMap();
			if (!pMap || !(pMap->GetType() & 0x80) || pUser->IsAlive())
				return false;
			if (pAction->GetInt(ACTIONDATA_DATA) == 1)
				pUser->Reborn(false, false, 1);
			else
				pUser->Reborn(true, false, 1);
			return true;
		}
		break;
	case ACTION_USER_MK1539:
		{
			return pUser->ActionPart54();
		}
		break;
	case ACTION_EUDEMON_CHK_SET:
		{
			char szField[256] = "";
			char szOpt[256] = "";
			char szData[256] = "";
			if (strlen(szParam) > 255)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			char szParamBuf[1024];
			strcpy(szParamBuf, szParam);
			char szParamCopy[1024];
			strcpy(szParamCopy, szParam);

			int nAssignIdx = 0;
			bool bAssign = false;
			int nLoop = 0;
			int nTokens = 0;
			char* pToken = strtok(szParamBuf, " ");
			while (pToken)
			{
				if (++nLoop > 1000)
				{
					ASSERT(!"DEAD_LOCK_BREAK");
					break;
				}
				nTokens++;
				pToken = strtok(NULL, " ");
				if (!pToken)
					break;
				if (0 == strcmp(pToken, "=") || 0 == strcmp(pToken, "+="))
					nAssignIdx = nTokens;
			}
			if (nAssignIdx > 1)	return false;
			if (nAssignIdx == 1)	bAssign = true;
			if (nTokens == 0 || nTokens % 3 != 0)
				{ LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());	return false; }
			if (nTokens == 3)
			{
				if (sscanf(szParam, "%s %s %s", szField, szOpt, szData) < 3)
				{
					LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
					return false;
				}
				atoi(szData);
				if (0 == strcmp(szOpt, "+="))
					return false;
				if (0 != strcmp(szOpt, "="))
					return false;
			}

			int nAmount = pUser->QueryEudemonPackage()->Size();
			for (int i = 0; i < nAmount; i++)
			{
				CEudemon* pEudemon = pUser->GetEudemonByIndex(i);
				if (!pEudemon)
					continue;
				char szAssignField[256] = "";
				char szAssignOpt[4] = "";
				char szAssignData[256] = "";
				strcpy(szParamCopy, szParam);
				char* p = strtok(szParamCopy, " ");
				bool bOk = true;
				bool bFirst = true;
				int nLoop2 = 0;
				while (p)
				{
					if (++nLoop2 > 1000)
					{
						ASSERT(!"DEAD_LOCK_BREAK");
						break;
					}
					strcpy(szField, p);
					p = strtok(NULL, " ");
					strcpy(szOpt, p);
					p = strtok(NULL, " ");
					strcpy(szData, p);
					p = strtok(NULL, " ");
					if (bAssign && bFirst)
					{
						bFirst = false;
						strcpy(szAssignField, szField);
						strcpy(szAssignOpt, szOpt);
						strcpy(szAssignData, szData);
						continue;
					}
					if (0 == strcmp(szField, "") || 0 == strcmp(szOpt, "") || 0 == strcmp(szData, ""))
						goto NEXT_TRIPLE_1503;
					{
					int nData = atoi(szData);
					if (0 == stricmp(szField, "initlife"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitLife() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitLife() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitLife() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitLife() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitLife() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitLife() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initphyminatk"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initphymaxatk"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initphydef"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitDef() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitDef() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitDef() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitDef() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitDef() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitDef() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initmgcdef"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initmgcminatk"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initmgcmaxatk"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "fidelity"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= (pEudemon->GetFidelity() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->GetFidelity() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= (pEudemon->GetFidelity() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= (pEudemon->GetFidelity() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= (pEudemon->GetFidelity() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= (pEudemon->GetFidelity() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "level"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= (pEudemon->GetLev() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->GetLev() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= (pEudemon->GetLev() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= (pEudemon->GetLev() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= (pEudemon->GetLev() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= (pEudemon->GetLev() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "star"))
					{
						if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) == nData);
						else if (0 == strcmp(szOpt, "<"))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) < nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) > nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) >= nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) <= nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) != nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "type"))
					{
						CItem* pEudItem = pUser->GetItem(pEudemon->GetItemID());
						if (!pEudItem)
						{
							bOk = false;
							break;
						}
						int nEudType = (pEudItem->GetInt(ITEMDATA_TYPE) % 1000) / 10;
						if (0 == strcmp(szOpt, "=="))
							bOk &= (nEudType == nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "damagetype"))
					{
						if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) == nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) > nData);
						else if (0 == strcmp(szOpt, "<"))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) < nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) <= nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) >= nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) != nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "luck"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= (pEudemon->GetLuck() < nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->GetLuck() == nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= (pEudemon->GetLuck() > nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= (pEudemon->GetLuck() >= nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= (pEudemon->GetLuck() <= nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= (pEudemon->GetLuck() != nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "callout"))
					{
						if (nData != 0 && nData != 1)
							return false;
						if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->IsPart12() == (nData != 0));
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "specialflag"))
					{
						if (0 == strcmp(szOpt, "=="))
							bOk &= ((pEudemon->GetInt(EUD_RELATIONSHIP) & nData) != 0);
						else
							bOk = false;
					}
					}
NEXT_TRIPLE_1503:
					strcpy(szField, "");
					strcpy(szOpt, "");
					strcpy(szData, "");
					if (!bOk)
						break;
				}
				if (!bOk)
					continue;

				if (!bAssign)
					return bOk;
				int nData = atoi(szAssignData);
				if (0 == stricmp(szAssignField, "initlife"))
				{
					if (0 == strcmp(szAssignOpt, "+="))
					{
						int nValue = pEudemon->GetInitLife() + nData;
						if (nValue < 0)
							return false;
						pEudemon->SetInt(EUD_INITIAL_LIFE, nValue, true);
						pEudemon->SynchroAttrib(0x1C, nValue);
						return true;
					}
					else if (0 == strcmp(szAssignOpt, "="))
					{
						if (nData < 0)
							return false;
						pEudemon->SetInt(EUD_INITIAL_LIFE, nData, true);
						pEudemon->SynchroAttrib(0x1C, nData);
						return true;
					}
				}
				else if (0 == stricmp(szAssignField, "initphyminatk"))
				{
					int nValue = 0;
					if (0 == strcmp(szAssignOpt, "+="))
						nValue = pEudemon->GetInitAtkMin() + nData;
					else if (0 == strcmp(szAssignOpt, "="))
						nValue = nData;
					else
						return false;
					if (nValue < 0 || nValue > 99)
						return false;
					int nPacked = pEudemon->GetInitAtkMax() + nValue*100;
					pEudemon->SetInt(EUD_INITIAL_PHY, nPacked, true);
					pEudemon->SynchroAttrib(0x19, nPacked);
					return true;
				}
				else if (0 == stricmp(szAssignField, "initphymaxatk"))
				{
					int nValue = 0;
					if (0 == strcmp(szAssignOpt, "+="))
						nValue = pEudemon->GetInitAtkMax() + nData;
					else if (0 == strcmp(szAssignOpt, "="))
						nValue = nData;
					else
						return false;
					if (nValue < 0 || nValue > 99)
						return false;
					int nPacked = nValue + pEudemon->GetInitAtkMin()*100;
					pEudemon->SetInt(EUD_INITIAL_PHY, nPacked, true);
					pEudemon->SynchroAttrib(0x19, nPacked);
					return true;
				}
				else if (0 == stricmp(szAssignField, "initphydef"))
				{
					int nValue = 0;
					if (0 == strcmp(szAssignOpt, "+="))
						nValue = pEudemon->GetInitDef() + nData;
					else if (0 == strcmp(szAssignOpt, "="))
						nValue = nData;
					else
						return false;
					if (nValue < 0 || nValue > 99)
						return false;
					int nPacked = pEudemon->GetInitMgcDef() + nValue*100;
					pEudemon->SetInt(EUD_INITIAL_DEF, nPacked, true);
					pEudemon->SynchroAttrib(0x1B, nPacked);
					return true;
				}
				else if (0 == stricmp(szAssignField, "initmgcdef"))
				{
					int nValue = 0;
					if (0 == strcmp(szAssignOpt, "+="))
						nValue = pEudemon->GetInitMgcDef() + nData;
					else if (0 == strcmp(szAssignOpt, "="))
						nValue = nData;
					else
						return false;
					if (nValue < 0 || nValue > 99)
						return false;
					int nPacked = nValue + pEudemon->GetInitDef()*100;
					pEudemon->SetInt(EUD_INITIAL_DEF, nPacked, true);
					pEudemon->SynchroAttrib(0x1B, nPacked);
					return true;
				}
				else if (0 == stricmp(szAssignField, "initmgcminatk"))
				{
					int nValue = 0;
					if (0 == strcmp(szAssignOpt, "+="))
						nValue = pEudemon->GetInitMgcAtkMin() + nData;
					else if (0 == strcmp(szAssignOpt, "="))
						nValue = nData;
					else
						return false;
					if (nValue < 0 || nValue > 99)
						return false;
					int nPacked = pEudemon->GetInitMgcAtkMax() + nValue*100;
					pEudemon->SetInt(EUD_INITIAL_MAGIC, nPacked, true);
					pEudemon->SynchroAttrib(0x1A, nPacked);
					return true;
				}
				else if (0 == stricmp(szAssignField, "initmgcmaxatk"))
				{
					int nValue = 0;
					if (0 == strcmp(szAssignOpt, "+="))
						nValue = pEudemon->GetInitMgcAtkMax() + nData;
					else if (0 == strcmp(szAssignOpt, "="))
						nValue = nData;
					else
						return false;
					if (nValue < 0 || nValue > 99)
						return false;
					int nPacked = nValue + pEudemon->GetInitMgcAtkMin()*100;
					pEudemon->SetInt(EUD_INITIAL_MAGIC, nPacked, true);
					pEudemon->SynchroAttrib(0x1A, nPacked);
					return true;
				}
				else if (0 == stricmp(szAssignField, "fidelity"))
				{
					int nValue = 0;
					if (0 == strcmp(szAssignOpt, "+="))
						nValue = pEudemon->GetFidelity() + nData;
					else if (0 == strcmp(szAssignOpt, "="))
						nValue = nData;
					else
						return false;
					if (nValue < 0)
						return false;
					pEudemon->SetInt(EUD_FIDELITY, nValue*100, true);
					pEudemon->SynchroAttrib(8, nValue);
					return true;
				}
				else if (0 == stricmp(szAssignField, "level"))
				{
					int nValue = 0;
					if (0 == strcmp(szAssignOpt, "+="))
						nValue = pEudemon->GetLev() + nData;
					else if (0 == strcmp(szAssignOpt, "="))
						nValue = nData;
					else
						return false;
					if (nValue < 0)
						return false;
					pEudemon->SetLev(nValue, true, false);
					pEudemon->SynchroAttrib(0x0A, nValue);
					return true;
				}
				else if (0 == stricmp(szAssignField, "type"))
				{
					CItem* pEudItem = pUser->GetItem(pEudemon->GetItemID());
					if (!pEudItem)
						return false;
					int nItemType = pEudItem->GetInt(ITEMDATA_TYPE);
					int nTypeRest = nItemType % 1000;
					int nTypeBase = pEudItem->GetInt(ITEMDATA_TYPE) - nTypeRest;
					int nTypeDigit = nTypeRest % 10;
					if (0 != strcmp(szAssignOpt, "="))
						return false;
					int nNewType = nData*100 + nTypeDigit + nTypeBase;
					if (nNewType < 0 || nNewType > 99)
						return false;
					pEudItem->SetInt(ITEMDATA_TYPE, nNewType, true);
					CMonsterTypeData* pType = MonsterType()->GetObj(pEudItem->GetInt((ITEMDATA)0x86));
					if (pType && pEudemon->IsAlive() && pEudemon->IsPart12())
					{
						CMsgCallPetInfo msg;
						IF_OK(msg.Create(pEudemon->GetID(), pEudemon->GetLookFace(), pType->GetInt(NPCTYPEDATA_AITYPE), pEudemon->GetPosX(), pEudemon->GetPosY(), pEudemon->GetItemID()))
							pUser->SendMsg(&msg);
					}
					CMsgItemInfo msgItem;
					if (msgItem.Create(pEudItem, 3, 0, 0))
						pUser->SendMsg(&msgItem);
					return true;
				}
				else if (0 == stricmp(szAssignField, "damagetype"))
				{
					if (0 != strcmp(szAssignOpt, "="))
						return false;
					if (nData < 0)
						return false;
					pEudemon->SetInt(EUD_DAMAGE_TYPE, nData, true);
					pEudemon->SynchroAttrib(0x0C, nData);
					return true;
				}
				else if (0 == stricmp(szAssignField, "luck"))
				{
					int nValue = 0;
					if (0 == strcmp(szAssignOpt, "+="))
						nValue = pEudemon->GetLuck() + nData;
					else if (0 == strcmp(szAssignOpt, "="))
						nValue = nData;
					else
						return false;
					if (nValue < 0)
						return false;
					pEudemon->SetInt(EUD_LUCK, nValue, true);
					pEudemon->SynchroAttrib(0x0D, nValue);
					return true;
				}
				else if (0 == stricmp(szAssignField, "specialflag"))
				{
					if (0 != strcmp(szAssignOpt, "="))
						return false;
					pEudemon->SetRelationBits(nData, false);
					return true;
				}
				return false;
			}
			return false;
		}
		break;
	case ACTION_EUDEMON_CHK_ERASE:
		{
			char szField[256] = "";
			char szOpt[256] = "";
			char szData[256] = "";
			if (strlen(szParam) > 255)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			char szParamBuf[1024];
			strcpy(szParamBuf, szParam);
			char szParamCopy[1024];
			strcpy(szParamCopy, szParam);

			int nLoop = 0;
			int nTokens = 0;
			char* pToken = strtok(szParamBuf, " ");
			if (!pToken)	{ LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());	return false; }
			while (pToken)
			{
				if (++nLoop > 1000)
				{
					ASSERT(!"DEAD_LOCK_BREAK");
					break;
				}
				nTokens++;
				pToken = strtok(NULL, " ");
			}
			if (nTokens == 0 || nTokens % 3 != 0)
				{ LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());	return false; }

			int nAmount = pUser->QueryEudemonPackage()->Size();
			for (int i = 0; i < nAmount; i++)
			{
				CEudemon* pEudemon = pUser->GetEudemonByIndex(i);
				if (!pEudemon)
					continue;
				strcpy(szParamCopy, szParam);
				char* p = strtok(szParamCopy, " ");
				bool bOk = true;
				int nLoop2 = 0;
				while (p)
				{
					if (++nLoop2 > 1000)
					{
						ASSERT(!"DEAD_LOCK_BREAK");
						break;
					}
					strcpy(szField, p);
					p = strtok(NULL, " ");
					strcpy(szOpt, p);
					p = strtok(NULL, " ");
					strcpy(szData, p);
					p = strtok(NULL, " ");
					if (0 == strcmp(szField, "") || 0 == strcmp(szOpt, "") || 0 == strcmp(szData, ""))
						goto NEXT_TRIPLE_1504;
					{
					int nData = atoi(szData);
					if (0 == stricmp(szField, "initlife"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitLife() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitLife() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitLife() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitLife() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitLife() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitLife() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initphyminatk"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initphymaxatk"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() == (DWORD)nData);
						else if (0 < strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() > (DWORD)nData);
						else if (0 < strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() >= (DWORD)nData);
						else if (0 < strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() <= (DWORD)nData);
						else if (0 < strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initphydef"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitDef() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitDef() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitDef() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitDef() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitDef() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitDef() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initmgcdef"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initmgcminatk"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initmgcmaxatk"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "fidelity"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= (pEudemon->GetFidelity() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->GetFidelity() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= (pEudemon->GetFidelity() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= (pEudemon->GetFidelity() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= (pEudemon->GetFidelity() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= (pEudemon->GetFidelity() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "level"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= (pEudemon->GetLev() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->GetLev() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= (pEudemon->GetLev() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= (pEudemon->GetLev() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= (pEudemon->GetLev() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= (pEudemon->GetLev() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "star"))
					{
						if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) == nData);
						else if (0 == strcmp(szOpt, "<"))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) < nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) > nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) >= nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) <= nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) != nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "type"))
					{
						CItem* pEudItem = pUser->GetItem(pEudemon->GetItemID());
						if (!pEudItem)
						{
							bOk = false;
							break;
						}
						int nEudType = (pEudItem->GetInt(ITEMDATA_TYPE) % 1000) / 10;
						if (0 == strcmp(szOpt, "=="))
							bOk &= (nEudType == nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "damagetype"))
					{
						if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) == nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) > nData);
						else if (0 == strcmp(szOpt, "<"))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) < nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) <= nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) >= nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) != nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "luck"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= (pEudemon->GetLuck() < nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->GetLuck() == nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= (pEudemon->GetLuck() > nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= (pEudemon->GetLuck() >= nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= (pEudemon->GetLuck() <= nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= (pEudemon->GetLuck() != nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "callout"))
					{
						if (nData != 0 && nData != 1)
							return false;
						if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->IsPart12() == (nData != 0));
						else
							bOk = false;
					}
					}
NEXT_TRIPLE_1504:
					strcpy(szField, "");
					strcpy(szOpt, "");
					strcpy(szData, "");
					if (!bOk)
						break;
				}
				if (!bOk)
					continue;
				return pUser->EraseItem(pEudemon->GetItemID(), true, true);
			}
			return false;
		}
		break;
	case ACTION_EUDEMON_CHK_EGG:
		{
			int nEggAmount = 1;
			char szField[256] = "";
			char szOpt[256] = "";
			char szData[256] = "";
			if (strlen(szParam) > 255)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			char szParamBuf[1024];
			strcpy(szParamBuf, szParam);
			char szParamCopy[1024];
			strcpy(szParamCopy, szParam);

			int nLoop = 0;
			int nTokens = 0;
			char* pToken = strtok(szParamBuf, " ");
			if (!pToken)	{ LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());	return false; }
			while (pToken)
			{
				if (++nLoop > 1000)
				{
					ASSERT(!"DEAD_LOCK_BREAK");
					break;
				}
				nTokens++;
				pToken = strtok(NULL, " ");
			}
			if (nTokens == 0 || nTokens % 3 != 0)
				{ LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());	return false; }

			int nAmount = pUser->QueryEudemonPackage()->Size();
			for (int i = 0; i < nAmount; i++)
			{
				CEudemon* pEudemon = pUser->GetEudemonByIndex(i);
				if (!pEudemon)
					continue;
				strcpy(szParamCopy, szParam);
				char* p = strtok(szParamCopy, " ");
				bool bOk = true;
				int nLoop2 = 0;
				while (p)
				{
					if (++nLoop2 > 1000)
					{
						ASSERT(!"DEAD_LOCK_BREAK");
						break;
					}
					strcpy(szField, p);
					p = strtok(NULL, " ");
					strcpy(szOpt, p);
					p = strtok(NULL, " ");
					strcpy(szData, p);
					p = strtok(NULL, " ");
					if (0 == strcmp(szField, "") || 0 == strcmp(szOpt, "") || 0 == strcmp(szData, ""))
						goto NEXT_TRIPLE_1505;
					{
					int nData = atoi(szData);
					if (0 == stricmp(szField, "initlife"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitLife() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitLife() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitLife() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitLife() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitLife() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitLife() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initphyminatk"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMin() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initphymaxatk"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitAtkMax() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initphydef"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitDef() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitDef() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitDef() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitDef() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitDef() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitDef() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initmgcdef"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitMgcDef() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initmgcminatk"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMin() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "initmgcmaxatk"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= ((DWORD)pEudemon->GetInitMgcAtkMax() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "callout"))
					{
						if (nData != 0 && nData != 1)
							return false;
						if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->IsPart12() == (nData != 0));
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "fidelity"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= (pEudemon->GetFidelity() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->GetFidelity() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= (pEudemon->GetFidelity() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= (pEudemon->GetFidelity() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= (pEudemon->GetFidelity() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= (pEudemon->GetFidelity() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "level"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= (pEudemon->GetLev() < (DWORD)nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->GetLev() == (DWORD)nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= (pEudemon->GetLev() > (DWORD)nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= (pEudemon->GetLev() >= (DWORD)nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= (pEudemon->GetLev() <= (DWORD)nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= (pEudemon->GetLev() != (DWORD)nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "star"))
					{
						if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) == nData);
						else if (0 == strcmp(szOpt, "<"))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) < nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) > nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) >= nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) <= nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= (pEudemon->GetInt(EUD_STAR_LEV) != nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "type"))
					{
						CItem* pEudItem = pUser->GetItem(pEudemon->GetItemID());
						if (!pEudItem)
						{
							bOk = false;
							break;
						}
						int nEudType = (pEudItem->GetInt(ITEMDATA_TYPE) % 1000) / 10;
						if (0 == strcmp(szOpt, "=="))
							bOk &= (nEudType == nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "damagetype"))
					{
						if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) == nData);
						else if (0 == strcmp(szOpt, "<"))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) < nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) > nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) >= nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) <= nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= (pEudemon->GetInt(EUD_DAMAGE_TYPE) != nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "luck"))
					{
						if (0 == strcmp(szOpt, "<"))
							bOk &= (pEudemon->GetLuck() < nData);
						else if (0 == strcmp(szOpt, "=="))
							bOk &= (pEudemon->GetLuck() == nData);
						else if (0 == strcmp(szOpt, ">"))
							bOk &= (pEudemon->GetLuck() > nData);
						else if (0 == strcmp(szOpt, ">="))
							bOk &= (pEudemon->GetLuck() >= nData);
						else if (0 == strcmp(szOpt, "<="))
							bOk &= (pEudemon->GetLuck() <= nData);
						else if (0 == strcmp(szOpt, "!="))
							bOk &= (pEudemon->GetLuck() != nData);
						else
							bOk = false;
					}
					else if (0 == stricmp(szField, "egg"))
					{
						if (nData > 0)
							nEggAmount = nData;
					}
					}
NEXT_TRIPLE_1505:
					strcpy(szField, "");
					strcpy(szOpt, "");
					strcpy(szData, "");
					if (!bOk)
						break;
				}
				if (!bOk)
					continue;

				OBJID idType = pEudemon->GetItemType();
				OBJID idEggType = idType % 10000 - idType % 10 + 1080000;
				for (int j = nEggAmount; j > 0; j--)
					pUser->AwardItem(idEggType, true, true, true, false);
				return pUser->EraseItem(pEudemon->GetItemID(), true, true);
			}
			return false;
		}
		break;
	case ACTION_EUDEMON_CALLOUT_NUM:
		{
			char szField[256] = "";
			char szOpt[256] = "";
			char szData[256] = "";
			if (sscanf(szParam, "%s %s %s", szField, szOpt, szData) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			int nData = atoi(szData);
			if (0 != stricmp(szField, "callout_num"))
				return false;
			int nNum = pUser->QueryEudemonPackage()->GetCallOutAmount();
			if (0 == strcmp(szOpt, "=="))
				return nNum == nData;
			else if (0 == strcmp(szOpt, ">"))
				return nNum > nData;
			else if (0 == strcmp(szOpt, ">="))
				return nNum >= nData;
			else if (0 == strcmp(szOpt, "<="))
				return nNum <= nData;
			else if (0 == strcmp(szOpt, "<"))
				return nNum < nData;
			else if (0 == strcmp(szOpt, "!="))
				return nNum != nData;
			return false;
		}
		break;
	case ACTION_EUDEMON_TARGET_ATTR:
		{
			if (!pRole)
				return false;
			CEudemon* pEudemon = NULL;
			pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon));
			if (!pEudemon)
				return false;
			char szField[256] = "";
			char szOpt[256] = "";
			char szData[256] = "";
			if (sscanf(szParam, "%s %s %s", szField, szOpt, szData) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			if (0 == stricmp(szField, "rebornlimitadd"))
			{
				int nData = atoi(szData);
				int nValue = pEudemon->GetInt(EUD_REBORN_LIMIT_ADD);
				pUser->QueryEudemonPackage()->GetCallOutAmount();
				if (0 == strcmp(szOpt, "=="))
					return nValue == nData;
				else if (0 == strcmp(szOpt, ">"))
					return nValue > nData;
				else if (0 == strcmp(szOpt, ">="))
					return nValue >= nData;
				else if (0 == strcmp(szOpt, "<="))
					return nValue <= nData;
				else if (0 == strcmp(szOpt, "<"))
					return nValue < nData;
				else if (0 == strcmp(szOpt, "+="))
				{
					if (!pEudemon->IsAlive())
						return false;
					nValue = nValue + nData;
				}
				else if (0 == strcmp(szOpt, "-="))
				{
					if (!pEudemon->IsAlive())
						return false;
					if (nValue < nData)
						return false;
					nValue = nValue - nData;
				}
				else
					return false;
				pEudemon->SetInt(EUD_REBORN_LIMIT_ADD, nValue, true);
				pEudemon->SynchroAttrib(0x36, nValue);
				return true;
			}
			else if (0 == stricmp(szField, "luck"))
			{
				int nData = atoi(szData);
				int nLuck = pEudemon->GetLuck();
				if (0 == strcmp(szOpt, "=="))
					return nLuck == nData;
				else if (0 == strcmp(szOpt, ">="))
					return nLuck >= nData;
				else if (0 == strcmp(szOpt, "+="))
				{
					if (!pEudemon->IsAlive())
						return false;
					pEudemon->AddLuck(nData);
					return true;
				}
				return false;
			}
			else if (0 == stricmp(szField, "alive"))
			{
				int nData = atoi(szData);
				if (0 == strcmp(szOpt, "=="))
					return (pEudemon->IsAlive() ? 1 : 0) == nData;
				return false;
			}
			else if (0 == stricmp(szField, "star"))
			{
				int nData = atoi(szData);
				int nStar = pEudemon->GetInt(EUD_STAR_LEV);
				if (0 == strcmp(szOpt, "=="))
					return nStar == nData;
				else if (0 == strcmp(szOpt, ">="))
					return nStar >= nData;
				else if (0 == strcmp(szOpt, "<"))
					return nStar < nData;
				return false;
			}
			else if (0 == stricmp(szField, "iscallout"))
			{
				int nData = atoi(szData);
				if (0 == strcmp(szOpt, "=="))
					return (pEudemon->IsPart12() ? 1 : 0) == nData;
				return false;
			}
			else if (0 == stricmp(szField, "uplevtime"))
			{
				if (!pEudemon->IsAlive())
					return false;
				int nData = atoi(szData);
				if (0 == strcmp(szOpt, "+="))
				{
					MK_UPLEV_INFO info;
					if (!pEudemon->FillExp(nData*10, &info, 0, true))
						return false;
					return pEudemon->FillExpByAdjust(&info, 0);
				}
				return false;
			}
			return false;
		}
		break;
	case	ACTION_USER_FULL:
		{
			if (0 == stricmp(szParam, "life"))
			{
				return pUser->AddAttrib(_USERATTRIB_LIFE, pUser->GetMaxLife(1), SYNCHRO_TRUE);
			}
			else if (0 == stricmp(szParam, "mana"))
			{
				return pUser->AddAttrib(_USERATTRIB_MANA, pUser->GetMaxMana(), SYNCHRO_TRUE);
			}
		}
		break;
	case	ACTION_USER_CHGMAP:
		{
			OBJID idMap = ID_NONE;
			int nMapX=0, nMapY=0;
			BOOL bImmediacy = false;

			if (sscanf(szParam, "%u %d %d %d", &idMap, &nMapX, &nMapY, &bImmediacy) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}
			CGameMap* pMap = pUser->GetMap();
			if (bImmediacy || (pMap && !pMap->IsTeleportDisable() && !pMap->IsInRegionType(0x1000, pUser->GetPosX(), pUser->GetPosY())))
			{
				int ret = pUser->FlyMap(idMap, nMapX, nMapY);
				if(ret == FLYMAP_NORMAL)
					return true;
				else if(ret == FLYMAP_MAPGROUP)
				{
					m_pUser	= NULL;
					return true;
				}
				else if(ret == FLYMAP_ERROR)
				{
					pUser->FlyMap(DEFAULT_LOGIN_MAPID, 159, 366);
					UserManager()->KickOutSocket(pUser->GetSocketID(), "Quest map jump: wrong coordinates!");
				}
			}
		}
		break;
	case	ACTION_USER_CHGMAPRECORD:
		{
			DEBUG_TRY
			int ret = pUser->FlyMap(pUser->QueryDataForAction()->GetRecordMap(),
									pUser->QueryDataForAction()->GetRecordX(),
									pUser->QueryDataForAction()->GetRecordY());
			if(ret == FLYMAP_NORMAL)
				return true;
			else if(ret == FLYMAP_MAPGROUP)
			{
				m_pUser	= NULL;
				return true;
			}
			DEBUG_CATCH("ACTION_USER_CHGMAPRECORD")
		}
		break;
	case ACTION_USER_CHGTO_MAINMAP:
		{
			return pUser->FlyToMainMap();
		}
		break;
	case ACTION_USER_CHGTO_RANDOMPOS:
		{
			return pUser->FlyToRandomPos();
		}
		break;
	case ACTION_USER_ELOCK_LOCKED:
		{
			return pUser->IsElockLocked();
		}
		break;
	case ACTION_USER_ELOCK_UNLOCK:
		{
			return pUser->UnlockElock(pszAccept);
		}
		break;
	case ACTION_USER_ELOCK_SET:
		{
			if (pUser->GetStatusMask() & 6)
			{
				pUser->SendMessageBox("This account is protected and can't do this. Ask customer service to remove protection.");
				return false;
			}
			return pUser->SetElock(pszAccept);
		}
		break;
	case ACTION_USER_ELOCK_EXIST:
		{
			return pUser->HasElock();
		}
		break;
	case ACTION_USER_ELOCK_CLEAR:
		{
			pUser->ClearElock();
			return true;
		}
		break;
	case	ACTION_USER_RECORDPOINT:
		{
			OBJID idMap = ID_NONE;
			int nMapX=0, nMapY=0;
			if (3 == sscanf(szParam, "%u %d %d", &idMap, &nMapX, &nMapY))
			{
				pUser->SetRecordPos(idMap, nMapX, nMapY, false);
				return true;
			}
		}
		break;
	case	ACTION_USER_HAIR:
		{
			PARAMBUF szCmd = "";
			DWORD dwData = 0;
			if (2 == sscanf(szParam, "%s %u", szCmd, &dwData))
			{
				int nHair = pUser->GetHair();

				if (0 == stricmp("color", szCmd))
				{
					dwData %= 10;
					nHair = nHair-((nHair%1000)/100)*100+dwData*100;
					pUser->SetAttrib(_USERATTRIB_HAIR, nHair, SYNCHRO_TRUE);

					return true;
				}
				else if (0 == stricmp("style", szCmd))
				{
					dwData %= 100;

					nHair = nHair-(nHair%100)+dwData;
					if (nHair < 100)
					{
						const int DEFAULT_COLOR = 3;
						nHair += DEFAULT_COLOR*100;
					}

					pUser->SetAttrib(_USERATTRIB_HAIR, nHair, SYNCHRO_TRUE);

					return true;
				}
				else if (0 == stricmp("colorChk", szCmd))
				{
					return dwData == (nHair%1000)/100;
				}
				else if (0 == stricmp("styleChk", szCmd))
				{
					return dwData == nHair%100;
				}
			}
		}
		break;
	case ACTION_USER_SETFACE:
		{
			DWORD dwFace = 0;
			if (1 == sscanf(szParam, "%u", &dwFace))
			{
				dwFace %= 1000;
				pUser->SetFace(dwFace);
				CMsgAction msg;
				if (msg.Create(pUser->GetID(), pUser->GetPosX(), pUser->GetPosY(), pUser->GetDir(), actionChangeFace, dwFace))
				{
					pUser->BroadcastRoomMsg(&msg, true);
					CTeam* pTeam = pUser->GetTeam();
					if (pTeam)
						pTeam->BroadcastTeamMsg(&msg, pUser);
				}
			}
		}
		break;
	case ACTION_USER_FACE:
		{
			char szCmd[256] = "";
			DWORD dwFace = 0;
			if (2 != sscanf(szParam, "%s %u", szCmd, &dwFace))
				return false;
			if (0 == stricmp("ChgFace", szCmd))
			{
				dwFace %= 1000;
				pUser->SetFace(dwFace);
				CMsgAction msg;
				if (msg.Create(pUser->GetID(), pUser->GetPosX(), pUser->GetPosY(), pUser->GetDir(), actionChangeFace, dwFace))
				{
					pUser->BroadcastRoomMsg(&msg, true);
					CTeam* pTeam = pUser->GetTeam();
					if (pTeam)
						pTeam->BroadcastTeamMsg(&msg, pUser);
				}
				return true;
			}
			else if (0 == stricmp("ChkFace", szCmd))
			{
				return dwFace == pUser->GetFace();
			}
		}
		break;
	case ACTION_USER_STATUS_CHECK:
		{
			int nStatus = 0, nData = 0;
			char szAttr[256], szOpt[256];
			if (sscanf(szParam, "%d %s %s %d", &nStatus, szAttr, szOpt, &nData) < 4)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			IStatus* pStatus = pUser->QueryStatus(nStatus);
			if (!pStatus)
				return false;
			StatusInfoStruct info;
			if (!pStatus->GetInfo(&info))
				return false;
			if (0 != stricmp(szAttr, "power") && 0 != stricmp(szAttr, "second"))
			{
				ASSERT(!"ACTION_USER_STATUS_CHECK");
				return false;
			}
			int nValue = info.nPower;
			if (0 != stricmp(szAttr, "power"))
				nValue = info.nSecs;
			if (0 == strcmp(szOpt, "=="))
				return nValue == nData;
			else if (0 == strcmp(szOpt, ">"))
				return nValue > nData;
			else if (0 == strcmp(szOpt, ">="))
				return nValue >= nData;
			else if (0 == strcmp(szOpt, "<"))
				return nValue < nData;
			else if (0 == strcmp(szOpt, "<="))
				return nValue <= nData;
			else if (0 == strcmp(szOpt, "!="))
				return nValue != nData;
			return false;
		}
		break;
	case	ACTION_USER_TALK:
		{
			int nChannel = pAction->GetInt(ACTIONDATA_DATA);
			if (nChannel == 0)
				nChannel = _TXTATR_NORMAL;
			pUser->SendSysMsg(nChannel, "%s", TalkText(szParam).c_str());
			return true;
		}
		break;
	case ACTION_USER_CHANNELTALK:
		{
			int nChannel = 0;
			char szText[1024];
			if (2 != sscanf(szParam, "%d %s", &nChannel, szText))
				return true;
			char szMsg[1024];	strcpy(szText, TalkText(szText).c_str());
			sprintf(szMsg, "%s says: %s", pUser->GetName(), szText);
			switch (nChannel)
			{
			case 0:
				{
					CMsgTalk msg;
					if (msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xFF0000, _TXTATR_NORMAL))
						pUser->BroadcastFriendsMsg(&msg);
				}
				break;
			case 1:
				{
					CSyndicate* pSyn = pUser->GetSyndicate();
					if (!pSyn)
						break;
					CMsgTalk msg;
					if (msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xFF0000, _TXTATR_NORMAL))
						pSyn->BroadcastSynMsg(&msg, NULL);
				}
				break;
			case 2:
				{
					CTutor* pTutor = pUser->QueryTutor();
					if (!pTutor)
						break;
					CMsgTalk msg;
					if (msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xFF0000, _TXTATR_NORMAL))
					{
						CUser* pTutorUser = UserManager()->GetUser(pTutor->GetTutorID());
						if (pTutorUser)
							pTutorUser->SendMsg(&msg);
					}
				}
				break;
			case 3:
				pUser->BroadcastMapMsg(szText, true);
				break;
			case 4:
				pUser->BroadcastRoomMsg(szText, true);
				break;
			case 5:
				pUser->BroadcastMapMsg(_TXTATR_SYN_WAR, szText, true);
				break;
			}
			return true;
		}
		break;
	case ACTION_USER_GODSTATUS:
		{
			char szCmd[256];
			DWORD dwType;
			DWORD dwHours = 0;
			if (sscanf(szParam, "%s %u %u", szCmd, &dwType, &dwHours) < 2)
			{
				::DataLogSave("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			if (dwType == 0)
			{
				::DataLogSave("ACTION %u: wrong parameter", pAction->GetID());
				return false;
			}
			if (0 == stricmp(szCmd, "check"))
			{
				DWORD dwStatus = pUser->GetGodStatus();
				if (dwStatus / 100000000 != dwType)
					return false;
				return dwStatus % 100000000 >= ::TimeGet(TIME_MINUTE) / 100;
			}
			else if (0 == stricmp(szCmd, "add"))
			{
				char szSQL[1024];
				sprintf(szSQL, "SELECT god_status FROM cq_user WHERE id=%u", pUser->GetID());
				CAutoPtr<IRecordset> pRes(Database()->CreateNewRecordset(szSQL, true));
				CHECKF(pRes);
				DWORD dwStatus = pRes->GetInt(0);
				DWORD dwOldType = dwStatus / 100000000;
				DWORD dwTime = dwStatus % 100000000;
				if (dwOldType != dwType && dwOldType != 0)
					return false;
				DWORD dwNow = ::TimeGet(TIME_MINUTE) / 100;
				DWORD dwNew = ::TimeAddHour(dwTime > dwNow ? dwTime : dwNow, dwHours);
				if (dwNew != 0)
				{
					pUser->SetGodStatus(dwType*100000000 + dwNew, true);
					if ((int)dwHours > 0)
						pUser->AddGodHours(dwHours);
				}
				return true;
			}
			else if (0 == stricmp(szCmd, "addonly"))
			{
				char szSQL[1024];
				sprintf(szSQL, "select god_status from cq_user where id = %u", pUser->GetID());
				CAutoPtr<IRecordset> pRes(Database()->CreateNewRecordset(szSQL, true));
				CHECKF(pRes);
				DWORD dwStatus = pRes->GetInt(0);
				DWORD dwOldType = dwStatus / 100000000;
				DWORD dwTime = dwStatus % 100000000;
				if (dwOldType != dwType && dwOldType != 0)
					return false;
				DWORD dwNow = ::TimeGet(TIME_MINUTE) / 100;
				DWORD dwNew = ::TimeAddHour(dwTime > dwNow ? dwTime : dwNow, dwHours);
				if (dwNew != 0)
					pUser->SetGodStatus(dwType*100000000 + dwNew, true);
				return true;
			}
		}
		break;
	case ACTION_USER_MONSTER_EXPBONUS:
		{
			if (!pRole || !pRole->IsObjType(OBJ_MONSTER))
				return false;
			DWORD dwPercent = 0;
			if (sscanf(szParam, "%u", &dwPercent) < 1)
			{
				::DataLogSave("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			CMonster* pMonster = NULL;
			if (!pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
				return false;
			if (pMonster->GetLevAddition(0) != 0)
				return false;
			return pUser->SetMonsterExpBonus(pMonster->GetType(), dwPercent);
		}
		break;
	case	ACTION_USER_MAGIC:
		{
			if (!pUser->QueryMagic())
				return false;

			PARAMBUF	szCmd;
			int			nType;
			int			nData=0;
			bool		bSave=true;
			int	nNum = 0;
			DWORD		dwSave = 1;
			if((nNum=sscanf(szParam, "%s %u %u %u", szCmd, &nType, &nData, &dwSave)) < 2)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}
			bSave = (BYTE)dwSave != 0;

			if(stricmp(szCmd, "check") == 0)
			{
				if(nNum == 3)
					return pUser->QueryMagic()->CheckLevel(nType, nData);
				else
					return pUser->QueryMagic()->CheckType(nType);
			}
			else if(stricmp(szCmd, "learn") == 0)
			{
				CHECKF(nType != ID_NONE);
				return pUser->QueryMagic()->LearnMagic(nType, nData, bSave, true) != ID_NONE;
			}
			else if(stricmp(szCmd, "uplevel") == 0)
			{
				return pUser->QueryMagic()->UpLevelByTask(nType);
			}
			else if(stricmp(szCmd, "addexp") == 0)
			{
				return pUser->QueryMagic()->AwardExp(nType, 0, nData);
			}
			else
			{
				ASSERT(!"ACTION_USER_MAGIC 错误的参数类型!");
			}
			return true;
		}
		break;
	case ACTION_USER_SKILL:
		{
			if (!pUser->QuerySkill())
				return false;

			PARAMBUF	szCmd;
			OBJID		nType;
			int			nData = 0;
			PARAMBUF	szOpt;
			int	nNum = sscanf(szParam, "%s %u %u %s", szCmd, &nType, &nData, szOpt);
			if (nNum < 2)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			if (stricmp(szCmd, "check") == 0)
			{
				if (nNum == 3)
					return pUser->QuerySkill()->CheckSkillLevel(nType, nData);
				else
					return pUser->QuerySkill()->QuerySkill(nType) != NULL;
			}
			else if (stricmp(szCmd, "learn") == 0)
			{
				CHECKF(nType != ID_NONE);
				return pUser->SkillTypeAction(nType, nData, true, true) != 0;
			}
			else if (stricmp(szCmd, "unlearn") == 0)
			{
				CHECKF(nType != ID_NONE);
				return pUser->SkillQueryAction(nType, true, true);
			}
			else if (stricmp(szCmd, "uplevel") == 0)
			{
				return pUser->QuerySkill()->UpLevel(nType);
			}
			else if (stricmp(szCmd, "addexp") == 0)
			{
				return pUser->QuerySkill()->AddExp(nType, nData);
			}
			else if (stricmp(szCmd, "TrainReward") == 0)
			{
				if (nNum < 4)
				{
					LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
					return false;
				}
				CSkill* pSkill = pUser->QuerySkill();
				if (!pSkill)
					return false;
				CSkillData* pData = pSkill->QueryTrainSkill(nType, false);
				if (!pData)
					return false;
				pData->GetInt(SKILLDATA_EXP_REWARD);
				if (0 == strcmp(szOpt, "chk"))
					return pSkill->ClaimReward(nType, nData, true);
				else if (0 == strcmp(szOpt, "set"))
					return pSkill->ClaimReward(nType, nData, false);
				return true;
			}
			else
			{
				ASSERT(!"ACTION_USER_MAGIC 错误的参数类型!");
			}
			return true;
		}
		break;
	case ACTION_USER_PROVINCE:
		{
			char szField[256];
			DWORD dwData1 = 0, dwData2 = 0;
			if (3 != sscanf(szParam, "%s %u %u", szField, &dwData1, &dwData2))
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			if (0 != stricmp(szField, "province"))
				return false;
			return pUser->QueryBusiness()->QueryProvinceInfo(dwData1, dwData2);
		}
		break;
	case ACTION_USER_PKGAME_ENTER:
		{
			return MapGroup(m_idProcess)->GetPKGameMgr()->EnterMap(pUser, true);
		}
		break;
	case ACTION_USER_HATCH_BATCH:
		{
			DWORD dwData = 0;
			if (1 != sscanf(szParam, "%u", &dwData))
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			CNpc* pNpc = NULL;
			IF_OK(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return pUser->HatchBatchPart55(pNpc, pAction->GetInt(ACTIONDATA_DATA), dwData);
			return false;
		}
		break;
	case ACTION_USER_PKMODE:
		{
			int nData = 0;
			if (1 != sscanf(szParam, "%d", &nData))
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			int nMode = 0;
			const char* pszText = NULL;
			switch (nData)
			{
			case 0:	nMode = 1;	pszText = "Peace mode: you can only attack monsters and will not hurt any player.";		break;
			case 1:	nMode = 2;	pszText = "Team PK mode: you can attack monsters and others, but not yourself or your teammates.";		break;
			case 2:	nMode = 3;	pszText = "Capture PK mode: you can attack monsters and black or blue name players, but no one else.";		break;
			case 3:	nMode = 0;	pszText = "Free PK mode: you can attack anyone.";		break;
			case 4:	nMode = 4;	pszText = "Legion PK mode: you cannot attack members of your Legion. All others can be attacked, allied Legions' members included.";		break;
			default:
				return false;
			}
			pUser->SetPkMode(nMode);
			pUser->SendSysMsg(pszText);
			return true;
		}
		break;
	case ACTION_USER_PKGAME_MK1543:
		{
			return MapGroup(m_idProcess)->GetPKGameMgr()->RankTopGroup(pUser->GetID());
		}
		break;
	case ACTION_USER_PKGAME_MK1545:
		{
			MapGroup(m_idProcess)->GetPKGameMgr()->RemoveTopGroupUser(pUser->GetID());
			return true;
		}
		break;
	case ACTION_USER_PKITEM_CHK:
		{
			char szField[256], szOpt[256];
			int nData = 0;
			if (sscanf(szParam, "%s %s %d", szField, szOpt, &nData) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			if (!pRole)
				return false;
			if (0 == stricmp(szField, "target_id"))
			{
				if (0 == strcmp(szOpt, "=="))
					return PKItemMgr()->IsTarget(nData);
			}
			else if (0 == stricmp(szField, "hunter_id"))
			{
				if (0 == strcmp(szOpt, "=="))
					return PKItemMgr()->IsHunter(nData);
			}
			return false;
		}
		break;
	case ACTION_TARGET_ATTR:
		{
			char szField[256], szOpt[256];
			int nData;
			if (sscanf(szParam, "%s %s %d", szField, szOpt, &nData) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			if (!pRole)
				return false;
			if (0 == stricmp(szField, "race"))
			{
				if (0 == strcmp(szOpt, "=="))
				{
					switch (nData)
					{
					case 0:	return pRole->IsObjType(OBJ_USER);
					case 1:	return pRole->IsObjType(OBJ_EUDEMON);
					case 2:	return pRole->IsObjType(OBJ_MONSTER);
					}
				}
			}
			else if (0 == stricmp(szField, "sex"))
			{
				if (0 == strcmp(szOpt, "=="))
				{
					if (nData == 0)
						return !pRole->IsObjType(OBJ_USER);
					CUser* pTarget = NULL;
					if (!pRole->QueryObj(OBJ_USER, IPP_OF(pTarget)))
						return false;
					return pTarget->GetSex() == nData;
				}
			}
			else if (0 == stricmp(szField, "level"))
			{
				if (0 == strcmp(szOpt, "=="))
					return pRole->GetLev() == nData;
				else if (0 == strcmp(szOpt, ">"))
					return pRole->GetLev() > nData;
				else if (0 == strcmp(szOpt, ">="))
					return pRole->GetLev() >= nData;
				else if (0 == strcmp(szOpt, "<"))
					return pRole->GetLev() < nData;
				else if (0 == strcmp(szOpt, "<="))
					return pRole->GetLev() <= nData;
			}
			else if (0 == stricmp(szField, "profession"))
			{
				{
					CUser* pTarget = NULL;
					if (!pRole->QueryObj(OBJ_USER, IPP_OF(pTarget)))
						return false;
					return pTarget->GetProfession() == nData;
				}
			}
			return false;
		}
		break;
	case ACTION_USER_PKBONUS_CHK:
		{
			char szField[256], szOpt[256];
			int nData = 0;
			if (sscanf(szParam, "%s %s %d", szField, szOpt, &nData) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			if (0 == stricmp(szField, "target_bonus"))
			{
				if (0 == strcmp(szOpt, "=="))
					return PKBonusDataSet()->IsExist(pUser->GetID(), false, nData, 0);
				else if (0 == strcmp(szOpt, ">"))
					return PKBonusDataSet()->IsExist(pUser->GetID(), false, nData, 1);
			}
			else if (0 == stricmp(szField, "hunter_bonus"))
			{
				if (0 == strcmp(szOpt, "=="))
					return PKBonusDataSet()->IsExist(pUser->GetID(), true, nData, 0);
				else if (0 == strcmp(szOpt, ">"))
					return PKBonusDataSet()->IsExist(pUser->GetID(), true, nData, 1);
			}
			return false;
		}
		break;
	case ACTION_USER_PKBONUS_SET:
		{
			int nBonus = 0;
			if (sscanf(szParam, "%d", &nBonus) < 1)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			CPkBonusData* pBonus = PKBonusDataSet()->QueryByTarget(pUser->GetID(), 0);
			if (!pBonus)
				return true;
			pBonus->SetInt(PKBONUSDATA_BONUS, nBonus);
			pBonus->Update();
			OBJID idHunter = pBonus->GetInt(PKBONUSDATA_HUNTER_ID);
			strcpy(s_szPkPunishTargetName, pBonus->GetStr(PKBONUSDATA_TARGET_NAME));
			strcpy(s_szPkPunishHunterName, pBonus->GetStr(PKBONUSDATA_HUNTER_NAME));
			s_nPkPunishBonusMoney = pBonus->GetInt(PKBONUSDATA_BONUS);
			if (pBonus->GetInt(PKBONUSDATA_HUNTER_ID) == ID_NONE)
				return PKBonusDataSet()->DeleteBonus(pBonus->GetInt(PKBONUSDATA_ID_));
			CUser* pHunter = UserManager()->GetUser(idHunter);
			if (pHunter)
			{
				CMsgName msg;
				IF_OK(msg.CreateHead(NAMEACT_TONPCPLACE_GET_PK_BONUS, 0))
					pHunter->SendMsg(&msg);
			}
			return true;
		}
		break;
	case ACTION_USER_PKBONUS_DEL:
		{
			CPkBonusData* pBonus = PKBonusDataSet()->QueryByTarget(pUser->GetID(), 0);
			if (!pBonus)
				return false;
			return PKBonusDataSet()->DeleteBonus(pBonus->GetInt(PKBONUSDATA_ID_));
		}
		break;
	case ACTION_USER_PKBONUS_ADD:
		{
			PKBONUS_INFO info;
			info.id = ID_NONE;
			info.idTarget = pUser->GetID();
			SafeCopy(info.szTargetName, pUser->GetName(), _MAX_NAMESIZE);
			info.idHunter = ID_NONE;
			SafeCopy(info.szHunterName, "null", _MAX_NAMESIZE);
			info.nBonus = 0;
			return PKBonusDataSet()->AddBonus(&info) != NULL;
		}
		break;
	case ACTION_USER_PKBONUS_CLAIM:
		{
			CPkBonusData* pBonus = PKBonusDataSet()->QueryByHunter(pUser->GetID());
			if (!pBonus)
				return false;
			strcpy(s_szPkPunishTargetName, pBonus->GetStr(PKBONUSDATA_TARGET_NAME));
			s_nPkPunishBonusMoney = pBonus->GetInt(PKBONUSDATA_BONUS);
			if (pUser->GetMoney() + s_nPkPunishBonusMoney > _MAX_MONEYLIMIT)
				return false;
			pUser->AddMoney(s_nPkPunishBonusMoney);
			PKBonusDataSet()->DeleteBonus(pBonus->GetInt(PKBONUSDATA_ID_));
			s_nPkPunishBonusNum = PKBonusDataSet()->CountByHunter(pUser->GetID());
			return true;
		}
		break;
	case ACTION_USER_SPENDMONEY_ALL:
		{
			int nMoney = 0;
			if (sscanf(szParam, "%d", &nMoney) < 1)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			DWORD dwMoney = pUser->GetMoney();
			if ((unsigned __int64)pUser->GetMoneySaved() + dwMoney < (unsigned __int64)(__int64)nMoney)
				return false;
			if (dwMoney >= (DWORD)nMoney)
				return pUser->SpendMoney(nMoney, true) != 0;
			pUser->SpendMoney(dwMoney, true);
			pUser->SpendMoneySaved((__int64)(nMoney - (int)dwMoney), true);
			return true;
		}
		break;
	case ACTION_USER_AWARD_ITEMTYPE:
		{
			OBJID idItemType = pAction->GetInt(ACTIONDATA_DATA);
			if (idItemType == ID_NONE)
				return false;
			if (!ItemType()->QueryItemType(idItemType))
				return false;
			ItemInfoStruct info;
			CHECKF(ItemType()->GetInfo(idItemType, &info));
			info.idOwner	= pUser->GetID();
			info.idPlayer	= pUser->GetID();
			info.nPosition	= pUser->QueryPackage()->GetItemPositionByType(info.idType);
			info.nIdent		&= ~1;
			CItem* pItem = CItem::CreateNew();
			CHECKF(pItem);
			if (!pItem->Create(&info))
			{
				pItem->ReleaseByOwner();
				ASSERT(!"Create");
				pUser->SendSysMsg("Failed to create the item.");
				return false;
			}
			if (CItem::GetWeight(idItemType, 0) + pUser->GetWeight() > pUser->GetWeightLimit() || !pUser->AddItem(pItem, true, true, false))
			{
				pItem->SaveInfo();
				SAFE_RELEASE(pItem);
				return true;
			}
			return true;
		}
		break;
	case ACTION_USER_PKGAME_SORT:
		{
			char szField[256], szOpt[256];
			int nData = 0;
			if (sscanf(szParam, "%s %s %d", szField, szOpt, &nData) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			if (0 != stricmp(szField, "sort"))
				return false;
			if (0 == strcmp(szOpt, "<"))
				return MapGroup(m_idProcess)->GetPKGameMgr()->GetRank(pUser) < nData;
			else if (0 == strcmp(szOpt, "=="))
				return MapGroup(m_idProcess)->GetPKGameMgr()->GetRank(pUser) == nData;
			else if (0 == strcmp(szOpt, ">"))
				return MapGroup(m_idProcess)->GetPKGameMgr()->GetRank(pUser) > nData;
			else if (0 == strcmp(szOpt, ">="))
				return MapGroup(m_idProcess)->GetPKGameMgr()->GetRank(pUser) >= nData;
			else if (0 == strcmp(szOpt, "<="))
				return MapGroup(m_idProcess)->GetPKGameMgr()->GetRank(pUser) <= nData;
			return false;
		}
		break;
	case ACTION_USER_UPLEVTIME:
		{
			char szField[256], szOpt[256];
			int nData = 0;
			if (sscanf(szParam, "%s %s %d", szField, szOpt, &nData) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			if (0 != stricmp(szField, "uplevtime") || 0 != strcmp(szOpt, "+="))
				return false;
			switch (pAction->GetInt(ACTIONDATA_DATA))
			{
			case 1:
				for (int i = 0; i < pUser->GetEudemonAmount(); i++)
				{
					CEudemon* pEudemon = pUser->GetEudemonByIndex(i);
					if (pEudemon && pEudemon->IsPart12())
					{
						MK_UPLEV_INFO info;
						if (pEudemon->FillExp(nData*10, &info, 0, true))
							pEudemon->FillExpByAdjust(&info, 0);
					}
				}
				return true;
			case 2:
				{
					MK_UPLEV_INFO info;
					if (pUser->CalcExpPointAdjust(nData*10, &info, true))
						pUser->ApplyUplevInfo(&info);
				}
				return true;
			case 3:
				for (int i = 0; i < pUser->GetEudemonAmount(); i++)
				{
					CEudemon* pEudemon = pUser->GetEudemonByIndex(i);
					if (pEudemon)
					{
						MK_UPLEV_INFO info;
						if (pEudemon->FillExp(nData*10, &info, 0, true))
							pEudemon->FillExpByAdjust(&info, 0);
					}
				}
				return true;
			case 4:
				{
					CTeam* pTeam = pUser->GetTeam();
					if (!pTeam)
						return false;
					int nAmount = pTeam->GetMemberAmount();
					for (int i = 0; i < nAmount; i++)
					{
						CUser* pMember = UserManager()->GetUser(pTeam->GetMemberByIndex(i));
						if (pMember && pMember->IsAlive())
						{
							MK_UPLEV_INFO info;
							if (pMember->CalcExpPointAdjust(nData*10, &info, true))
								pMember->ApplyUplevInfo(&info);
						}
					}
				}
				return true;
			case 5:
				{
					CTeam* pTeam = pUser->GetTeam();
					if (!pTeam)
						return false;
					int nAmount = pTeam->GetMemberAmount();
					for (int i = 0; i < nAmount; i++)
					{
						CUser* pMember = UserManager()->GetUser(pTeam->GetMemberByIndex(i));
						if (!pMember)
							continue;
						for (int j = 0; j < pMember->GetEudemonAmount(); j++)
						{
							CEudemon* pEudemon = pMember->GetEudemonByIndex(j);
							if (pEudemon && pEudemon->IsPart12())
							{
								MK_UPLEV_INFO info;
								if (pEudemon->FillExp(nData*10, &info, 0, true))
									pEudemon->FillExpByAdjust(&info, 0);
							}
						}
					}
				}
				return true;
			}
			return false;
		}
		break;
	case ACTION_USER_VAR_SET:
		{
			char szVar[256];
			char szOpt[256] = "(none)";
			int nData = 0;
			if (sscanf(szParam, "%s %s %d", szVar, szOpt, &nData) < 3)
				{ LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());	return false; }
			std::string strVar(szVar);
			std::string::size_type nPos1 = strVar.find("var(");
			std::string::size_type nPos2 = strVar.find(")");
			if (nPos1 != 0 || nPos2 == std::string::npos || nPos2 != strVar.size() - 1)
				{ LOGERROR("ACTION %u: wrong parameter format", pAction->GetID());	return false; }
			int nIndex = atoi(szVar + strlen("var("));
			if (!pUser->SetVarData(nIndex, nData))
			{
				LOGERROR("ACTION %u: no register %d", pAction->GetID(), nIndex);
				return false;
			}
			return true;
		}
		break;
	case ACTION_USER_VAR_OPE:
		{
			char szVar[256];
			char szOpt[256] = "(none)";
			int nData = 0;
			if (sscanf(szParam, "%s %s %d", szVar, szOpt, &nData) < 3)
				{ LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());	return false; }
			std::string strVar(szVar);
			std::string::size_type nPos1 = strVar.find("var(");
			std::string::size_type nPos2 = strVar.find(")");
			if (nPos1 != 0 || nPos2 == std::string::npos || nPos2 != strVar.size() - 1)
				{ LOGERROR("ACTION %u: wrong parameter format", pAction->GetID());	return false; }
			int nIndex = atoi(szVar + strlen("var("));
			int nValue = 0;
			if (!pUser->GetVarData(nIndex, nValue))
			{
				LOGERROR("ACTION %u: no register %d", pAction->GetID(), nIndex);
				return false;
			}
			if (0 == strcmp(szOpt, "+="))
				nValue = nValue + nData;
			else if (0 == strcmp(szOpt, "-="))
				nValue = nValue - nData;
			else if (0 == strcmp(szOpt, "*="))
				nValue = nData * nValue;
			else if (0 == strcmp(szOpt, "/=") && nData != 0)
				nValue = nValue / nData;
			else if (0 == strcmp(szOpt, "mod=") && nData != 0)
				nValue = nValue % nData;
			else if (0 == strcmp(szOpt, "|="))
				nValue = nValue | nData;
			else if (0 == strcmp(szOpt, "&="))
				nValue = nValue & nData;
			else if (0 == strcmp(szOpt, "^="))
				nValue = nValue ^ nData;
			else
				return false;
			pUser->SetVarData(nIndex, nValue);
			return true;
		}
		break;
	case ACTION_USER_VARSTR_CHK:
		{
			char szVar[256];
			char szOpt[256] = "(none)";
			char szData[256] = "(err)";
			if (sscanf(szParam, "%s %s %s", szVar, szOpt, szData) < 3)
				{ LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());	return false; }
			std::string strVar(szVar);
			std::string::size_type nPos1 = strVar.find("var(");
			std::string::size_type nPos2 = strVar.find(")");
			if (nPos1 != 0 || nPos2 == std::string::npos || nPos2 != strVar.size() - 1)
				{ LOGERROR("ACTION %u: wrong parameter format", pAction->GetID());	return false; }
			int nIndex = atoi(szVar + strlen("var("));
			LPCTSTR pszStr = pUser->GetVarStr(nIndex);
			if (!pszStr)
			{
				LOGERROR("ACTION %u: no register %d", pAction->GetID(), nIndex);
				return false;
			}
			if (0 != strcmp(szOpt, "=="))
				return false;
			return 0 == strcmp(pszStr, szData);
		}
		break;
	case ACTION_USER_VARSTR_SET:
		{
			char szVar[256];
			char szOpt[256] = "(none)";
			char szData[256] = "(err)";
			if (sscanf(szParam, "%s %s %s", szVar, szOpt, szData) < 3)
				{ LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());	return false; }
			std::string strVar(szVar);
			std::string::size_type nPos1 = strVar.find("var(");
			std::string::size_type nPos2 = strVar.find(")");
			if (nPos1 != 0 || nPos2 == std::string::npos || nPos2 != strVar.size() - 1)
				{ LOGERROR("ACTION %u: wrong parameter format", pAction->GetID());	return false; }
			int nIndex = atoi(szVar + strlen("var("));
			if (!pUser->SetVarStr(nIndex, szData))
			{
				LOGERROR("ACTION %u: no register %d", pAction->GetID(), nIndex);
				return false;
			}
			return true;
		}
		break;
	case ACTION_USER_ENTER_HOME:
		{
			OBJID idHome = pUser->GetHomeID();
			if(idHome == ID_NONE)
				return false;
			CGameMap* pMap = MapManager()->QueryMap(idHome);
			CHECKF(pMap);
			POINT	pos = pMap->GetPortal();
			OBJID idOldMap = pUser->GetMapID();
			int	nOldX = pUser->GetPosX();
			int	nOldY = pUser->GetPosY();
			if (pUser->FlyMap(pMap->GetID(), pos.x, pos.y) == FLYMAP_NORMAL)
			{
				CTeam* pTeam = pUser->GetTeam();
				if(pTeam && pTeam->GetLeader() == pUser->GetID())
				{
					for(int i = pTeam->GetMemberAmount()-1; i >= 0; i--)
					{
						OBJID idTarget = pTeam->GetMemberByIndex(i);
						CUser* pTarget = UserManager()->GetUser(idTarget);
						if(pTarget && pTarget->GetMapID() == idOldMap && pTarget->GetDistance(nOldX, nOldY) <= ENTER_HOME_TEAM_DISTANCE)
						{
							pTarget->FlyMap(pMap->GetID(), pos.x, pos.y);
							pTarget->Synchro();
						}
					}
				}
				return true;
			}
		}
		break;
	case ACTION_USER_WEBPAGE:
		{
			return true;
		}
		break;
	case ACTION_USER_OPEN_DIALOG:
		{
			CMsgAction	msg;
			IF_OK(msg.Create(pUser->GetID(), pUser->GetPosX(), pUser->GetPosY(), pUser->GetDir(), actionOpenDialog, pAction->GetInt(ACTIONDATA_DATA)))
				pUser->SendMsg(&msg);

			char szOpt[16];
			int nRebate=0;
			if(sscanf(szParam, "%s %d",szOpt,&nRebate) == 2)
			{
				if(stricmp(szOpt,"setrebate")==0)
				{
					CNpc * pNpc;
					if(!pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
						return false;

					pNpc->SetInt(NPCDATA_DATA0,nRebate);
					CMsgDataArray msg;
					DWORD dwArray[2];
					dwArray[0] =pRole->GetID();
					dwArray[1] = nRebate;
					if(msg.Create(_DATAARRAY_SETITEMREBATE,2,(unsigned long*)dwArray))
						pUser->SendMsg(&msg);
				}
			}

			const char* pWord	= szParam;
			for(int i = 0; i < MAX_MENUTASKSIZE; i++)
			{
				OBJID	idTask = strtoul(pWord, (char**)&pWord, 10);
				if(idTask != ID_NONE)
					pUser->PushTaskID(idTask);
				else
					break;
			}

			return true;
		}
		break;
	case ACTION_USER_TAKESTUDENTEXP:
		{
			return false;
		}
		break;
	case ACTION_TEAM_BROADCAST:
		{
			CTeam* pTeam = pUser->GetTeam();
			if(!pTeam || pUser->GetID() != pTeam->GetLeader() || pTeam->GetMemberAmount() <= 1)
				return false;

			for(int i = 0; i < pTeam->GetMemberAmount(); i++)
			{
				CUser* pMember = pUser->FindAroundUser(pTeam->GetMemberByIndex(i));
				if(pMember && pMember->GetID() != pUser->GetID())
				{
					pMember->SendSysMsg(_TXTATR_TEAM, szParam);
				}
			}
			return true;
		}
		break;
	case	ACTION_TEAM_ATTR:
		{
			CTeam* pTeam = pUser->GetTeam();
			if(!pTeam || pUser->GetID() != pTeam->GetLeader())
				return false;

			PARAMBUF	szField, szOpt="(none)";
			int		nData=0;
			if (sscanf(szParam, "%s %s %d", szField, szOpt, &nData) < 1)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}

			if(strcmp(szField, "count")==0)
			{
				if(strcmp(szOpt, "<")==0)
				{
					if(!( pTeam->GetMemberAmount() < nData ))
						return false;
				}
				else if(strcmp(szOpt, "==")==0)
				{
					if(!( pTeam->GetMemberAmount() == nData ))
						return false;
				}
				else
				{
					return false;
				}
				return true;
			}
			else if(strcmp(szField, "count_near")==0)
			{
				int nCount = 0;
				for(int i = 0; i < pTeam->GetMemberAmount(); i++)
				{
					CUser* pMember = pUser->FindAroundUser(pTeam->GetMemberByIndex(i));
					if(pMember && pMember->GetMapID() == pUser->GetMapID() && pMember->IsAlive())
						nCount++;
				}
				if(strcmp(szOpt, "<")==0)
					return nCount < nData;
				else if(strcmp(szOpt, "==")==0)
					return nCount == nData;
				else if(strcmp(szOpt, ">")==0)
					return nCount > nData;
				return false;
			}

			for(int i = 0; i < pTeam->GetMemberAmount(); i++)
			{
				CUser* pMember = pUser->FindAroundUser(pTeam->GetMemberByIndex(i));
				if(!pMember)
					return false;
				if(pMember && pMember->GetID() != pUser->GetID())
				{
					if(strcmp(szField, "money")==0)
					{
						if(strcmp(szOpt, "+=")==0)
						{
							pMember->GainMoney(nData, SYNCHRO_TRUE);
						}
						else if(strcmp(szOpt, "<")==0)
						{
							if(!( pMember->GetMoney() < nData ))
								return false;
						}
						else if(strcmp(szOpt, ">")==0)
						{
							if(!( pMember->GetMoney() > nData ))
								return false;
						}
						else if(strcmp(szOpt, "==")==0)
						{
							if(!( pMember->GetMoney() == nData ))
								return false;
						}
						else
							return false;
					}
					else if(strcmp(szField, "level")==0)
					{
						if(strcmp(szOpt, "<")==0)
						{
							if(!( pMember->GetLev() < nData ))
								return false;
						}
						else if(strcmp(szOpt, ">")==0)
						{
							if(!( pMember->GetLev() > nData ))
								return false;
						}
						else if(strcmp(szOpt, "==")==0)
						{
							if(!( pMember->GetLev() == nData ))
								return false;
						}
						else
							return false;
					}
					else if(strcmp(szField, "mate")==0)
					{
						if(!( pMember->IsMate(pUser) && pMember->IsAlive() ))
							return false;
					}
					else if(strcmp(szField, "friend")==0)
					{
						if(!( pMember->GetFriend(pUser->GetID()) && pMember->IsAlive() ))
							return false;
					}
					else
						return false;
				}
			}
			return true;
		}
		break;
	case ACTION_TEAM_ITEM_CHECK:
		{
			CTeam* pTeam = pUser->GetTeam();
			if(!pTeam || pUser->GetID() != pTeam->GetLeader() || pTeam->GetMemberAmount() <= 1)
				return false;

			for(int i = 0; i < pTeam->GetMemberAmount(); i++)
			{
				CUser* pMember = pUser->FindAroundUser(pTeam->GetMemberByIndex(i));
				if(pMember && pMember->GetID() != pUser->GetID())
				{
					if(!( pMember->GetItemByType(pAction->GetInt(ACTIONDATA_DATA)) ))
						return false;
				}
			}
			return true;
		}
		break;
	case ACTION_TEAM_CHGMAP:
		{
			CTeam* pTeam = pUser->GetTeam();
			if(!pTeam || pUser->GetID() != pTeam->GetLeader() || pTeam->GetMemberAmount() <= 1)
				return false;

			OBJID	idMap;
			int		nPosX, nPosY;
			if (sscanf(szParam, "%u %d %d", &idMap, &nPosX, &nPosY) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}

			for(int i = pTeam->GetMemberAmount()-1; i >= 0; i--)
			{
				CUser* pMember = pUser->FindAroundUser(pTeam->GetMemberByIndex(i));
				if(pMember && pMember->GetID() != pUser->GetID() && pMember->IsAlive())
				{
					pMember->FlyMap(idMap, nPosX, nPosY);
					pMember->Synchro();
				}
			}

			ASSERT(pUser->FlyMap(idMap, nPosX, nPosY) == FLYMAP_NORMAL);
			return true;
		}
		break;
	case ACTION_TEAM_CHK_ISLEADER:
		{
			CTeam* pTeam = pUser->GetTeam();
			if (pTeam && pTeam->GetLeader() == pUser->GetID())
				return true;
		}
		break;

	default:
		::DataLogSave("ACTION[%u]: type[%u] not supported", pAction->GetID(), pAction->GetInt(ACTIONDATA_TYPE));
	}

	return false;
}
bool CGameAction::ProcessActionEvent(CActionData* pAction, LPCTSTR szParam, CUser* pUser_NoUse, IRole* pRole_NoUse, CItem* pItem_NoUse, LPCTSTR pszAccept)
{
	CHECKF(pAction);

	switch(pAction->GetInt(ACTIONDATA_TYPE))
	{

	case ACTION_EVENT_COMPARE:
		{
			int			data1, data2;
			PARAMBUF	opt;
			if (3 != sscanf(szParam, "%d %s %d", &data1, opt, &data2))
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}

			if (strcmp(opt, "==") == 0)
			{
				if(data1 == data2)
					return true;
			}
			else if (strcmp(opt, "<") == 0)
			{
				if(data1 < data2)
					return true;
			}

			if (strcmp(opt, "<=") == 0)
			{
				if(data1 <= data2)
					return true;
			}
		}
		break;
	case ACTION_EVENT_COMPARE_UNSIGNED:
		{
				DWORD		data1, data2;
				PARAMBUF	opt;
				if (3 != sscanf(szParam, "%u %s %u", &data1, opt, &data2))
				{
					LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
					return false;
				}

				if (strcmp(opt, "==") == 0)
				{
					if(data1 == data2)
						return true;
				}
				else if (strcmp(opt, "<") == 0)
				{
					if(data1 < data2)
						return true;
				}
				if (strcmp(opt, "<=") == 0)
				{
					if(data1 <= data2)
						return true;
				}
		}
		break;
	case	ACTION_EVENT_CREATEPET:
		{
			OBJID	idOwner, idMap, idGen, idType;
			int		nOwnerType, nPosX, nPosY, nData=0;
			PARAMBUF	szName = "";
			if(sscanf(szParam, "%d %u %u %d %d %u %u %d %s", &nOwnerType, &idOwner, &idMap, &nPosX, &nPosY, &idGen, &idType, &nData, szName) < 7)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}

			const char* pszName = szName;
			if(pszAccept && strlen(pszAccept) > 0)
			{
				if(strlen(pszAccept) >= _MAX_NAMESIZE || !::NameStrCheck((char*)pszAccept))
				{
					return false;
				}
				pszName = pszAccept;
			}

			ST_CREATENEWNPC	info;
			memset(&info, 0, sizeof(ST_CREATENEWNPC));
			info.idMap			= idMap;
			info.idData			= idGen;
			info.idOwner		= idOwner;
			info.usPosX			= nPosX;
			info.usPosY			= nPosY;
			info.usType			= idType;
			info.ucOwnerType	= nOwnerType;
			info.nData			= nData;

			if(strlen(pszName) > 0 && strcmp(pszName, ACTIONSTR_NONE) != 0)
				return NpcManager()->CreateSynPet(&info, pszName);
			else
				return NpcManager()->CreateSynPet(&info);
		}
		break;
	case	ACTION_EVENT_CREATENEW_NPC:
		{
			NPCINFO_ST	info;
			memset(&info, 0, sizeof(NPCINFO_ST));

			NAMESTR	szName;
			ASSERT(_MAX_NPCTASK == 8);
			ASSERT(MAX_NPCDATA == 4);
			IF_NOT_(sscanf(szParam, "%s %d %d %d %d %d " "%d %d %d ""%d %d %d " "%d %d %d %d %d %d %d %d " "%d %d %d %d %s " "%d %d %d %d", szName, &info.nType, &info.nSort, &info.nLookFace, &info.nOwnerType, &info.idOwner, &info.idMap, &info.nPosX, &info.nPosY, &info.nLife, &info.idBase, &info.idLink, &info.setTask[0], &info.setTask[1], &info.setTask[2], &info.setTask[3], &info.setTask[4], &info.setTask[5], &info.setTask[6], &info.setTask[7], &info.setData[0], &info.setData[1], &info.setData[2], &info.setData[3], info.szData, &info.setSize[0], &info.setSize[1], &info.setSize[2], &info.setSize[3]) >= 9)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}

			CNpc* pNpc = CNpc::CreateNew();
			IF_OK(pNpc)
			{
				IF_OK(pNpc->Create(m_idProcess, &info, ID_NONE, szName))
				{
					RoleManager()->QuerySet()->AddObj(pNpc->QueryRole());
					return true;
				}
				else
					pNpc->ReleaseByOwner();
			}

			return false;
		}
		break;
	case	ACTION_EVENT_COUNTMONSTER:
		{
			OBJID		idMap;
			PARAMBUF	szField;
			PARAMBUF	szData;
			PARAMBUF	szOpt;
			int			nNum;
			IF_NOT_(sscanf(szParam, "%u %s %s %s %d", &idMap, szField, szData, szOpt, &nNum) == 5)
				return false;

			int nCount = 0;
			if(stricmp(szField, "name") == 0)
			{
				nCount = RoleManager()->CountMonsterByName(idMap, szData);
			}
			else if(stricmp(szField, "gen_id") == 0)
			{
				OBJID idGen = atol(szData);
				nCount = RoleManager()->CountMonsterByGenID(idMap, idGen);
			}
			else
				return false;

			if(stricmp(szOpt, "<") == 0 && nCount < nNum)
				return true;
			else if(stricmp(szOpt, "==") == 0 && nCount == nNum)
				return true;
			else
				return false;

			return false;
		}
		break;
	case	ACTION_EVENT_DELETEMONSTER:
		{
			OBJID	idMap;
			OBJID	idType;
			int		nData=0;
			PARAMBUF	szName = "";
			if(sscanf(szParam, "%u %u %d %s", &idMap, &idType, &nData, szName) < 2)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}

			bool	ret = false;
			for(IRoleSet::Iter i = RoleManager()->QuerySet()->Begin(); i != RoleManager()->QuerySet()->End(); )
			{
				IRole* pRole = RoleManager()->QuerySet()->GetObjByIter(i);
				i++;
				CMonster* pPet;
				if(pRole && pRole->QueryObj(OBJ_MONSTER, IPP_OF(pPet))
							&& pPet->GetMap()->GetID() == idMap && pPet->GetType() == idType)
				{
					if(!( nData && pPet->GetData() != nData || strlen(szName) && strcmp(szName, pPet->GetName()) != 0 ))
					{
						if(!pPet->IsDeleted())
						{
							pPet->DelMonster(DEL_NOW);
							ret = true;
						}
					}
				}
			}
			return ret;
		}
		break;
	case	ACTION_EVENT_ERASE:
		{
			OBJID	idMap;
			int		nType;
			PARAMBUF	szName = "";
			if(sscanf(szParam, "%u %d", &idMap, &nType) < 2)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}

			CGameMap* pMap = MapManager()->QueryMap(idMap);
			if(pMap)
			{
				pMap->DelNpcByType(nType);
				return true;
			}
			else
			{
				PROCESS_ID idProcess = MapManager()->GetProcessID(idMap);
				if(idProcess != PROCESS_NONE)
				{
					CEventPack	evt(OBJ_MAP, idMap, RPC_MAP_DELNPC);
					evt << nType;
					MapGroup(PID)->QueryIntraMsg()->SendRpc(evt);
					return true;
				}
			}
		}
		break;
	case	ACTION_EVENT_MAPUSER_ACTION:
		{
			OBJID	idMap = ID_NONE;
			OBJID	idAction = ID_NONE;
			int		nAmount = 0;
			if(sscanf(szParam, "%u %u %d", &idMap, &idAction, &nAmount) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				break;
			}

			CGameMap* pMap = MapManager()->QueryMap(idMap);
			if(!pMap)
				break;
			return pMap->ProcessUserAction(idAction, nAmount);
		}
		break;
	case	ACTION_TRAP_CREATE:
		{
			TRAP_INFO	info;
			memset(&info, 0, sizeof(TRAP_INFO));
			int			nData;
			IF_NOT_(sscanf(szParam, "%d %d %u %u %d %d %d", &info.usType, &info.usLook, &info.idOwner, &info.idMap, &info.usPosX, &info.usPosY, &nData) == 7)
				return false;

			CMapTrap*	pTarp = CMapTrap::CreateNew(m_idProcess, &info);
			if(pTarp)
			{
				RoleManager()->QuerySet()->AddObj(pTarp->QueryRole());
				return true;
			}
		}
		break;
	case	ACTION_TRAP_ERASE:
		{
			IRole* pRole = pRole_NoUse;
			CHECKF(pRole);
			CMapTrap* pTrap;
			if(pRole->QueryObj(OBJ_TRAP, IPP_OF(pTrap)))
			{
				pTrap->DelTrap();
				return true;
			}
		}
		break;
	default:
		::DataLogSave("ACTION[%u]: type[%u] not supported", pAction->GetKey(), pAction->GetInt(ACTIONDATA_TYPE));
	}

	return false;
}

bool CGameAction::ProcessActionWanted(CActionData* pAction, LPCTSTR szParam, CUser* pUser, IRole* pRole, CItem* pItem, LPCTSTR pszAccept)
{
	IF_NOT(pAction && pUser)
	{
		::DataLogSave("ACTION[id=%d,type=%d] called wrongly: no player found, this ACTION needs one.", pAction->GetID(), pAction->GetInt(ACTIONDATA_TYPE));
		return false;
	}

	switch(pAction->GetInt(ACTIONDATA_TYPE))
	{
	default:
		break;
	}

	return false;
}

bool CGameAction::ProcessActionMagic(CActionData* pAction, LPCTSTR szParam, CUser* pUser, IRole* pRole, CItem* pItem, LPCTSTR pazAccept)
{
	IF_NOT(pAction && pUser)
	{
		::DataLogSave("ACTION[id=%d,type=%d] called wrongly: no player found, this ACTION needs one.", pAction->GetID(), pAction->GetInt(ACTIONDATA_TYPE));
		return false;
	}

	switch(pAction->GetInt(ACTIONDATA_TYPE))
	{
	case	ACTION_MAGIC_EUDEMON_LEARN:
		{
			CEudemon* pEudemon = NULL;
			if(!pRole)
				return false;
			pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon));
			if(!pEudemon)
				return false;
			if(!pEudemon->IsAlive())
			{
				pUser->SendSysMsg("Your eudemon is dead. Unable to learn.");
				return false;
			}
			pItem = pEudemon->QueryItem();
			IF_NOT(pItem)
				return false;
			int nItemType = pItem->GetInt(ITEMDATA_TYPE);

			char	szKind[256];
			char	szDigit[256];
			char	szLevel[256];
			if(sscanf(szParam, "%s %s %s", szKind, szDigit, szLevel) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			UINT	nLevel = atoi(szLevel);
			int		nKind = atoi(szKind) * 10;
			if(stricmp(szDigit, "*") == 0)
			{
				if(nKind / 10 != nItemType / 10)
				{
					pUser->SendSysMsg("Your eudemon cannot learn this type of skill.");
					return false;
				}
			}
			else if(atoi(szDigit) + nKind != nItemType)
			{
				pUser->SendSysMsg("Your eudemon cannot learn this type of skill.");
				return false;
			}
			if(nLevel > pEudemon->GetLev())
			{
				pUser->SendSysMsg("Your eudemon's level is too low to learn this skill.");
				return false;
			}

			CMagicTypeData* pMagicData = MagicTypeSet()->GetObj(pAction->GetInt(ACTIONDATA_DATA));
			if(!pMagicData)
			{
				ASSERT(!"无此类型技能。");
				return false;
			}
			int nMagicType	= pMagicData->GetInt(MAGICTYPEDATA_TYPE);
			int nMagicLevel	= pMagicData->GetInt(MAGICTYPEDATA_LEVEL);
			if(pEudemon->QueryMagic()->CheckType(nMagicType))
			{
				pUser->SendSysMsg("Your eudemon has already learned this skill.");
				return false;
			}
			int nResult = 0;
			IF_OK(nMagicType != ID_NONE)
				nResult = pEudemon->MagicTypeAction(nMagicType, nMagicLevel, 1, 1);
			return nResult != 0;
		}
		break;
	case	ACTION_MAGIC_ATTACHSTATUS:
		{
			pRole	= pUser->QueryRole();
			IF_OK(pRole)
			{
				int nStatus, nPower, nSecs, nTimes = 0;
				if (4 != sscanf(szParam, "%d %d %d %d", &nStatus, &nPower, &nSecs, &nTimes))
					return false;

				if (pUser->AttachSpecialStatus(nStatus, nSecs, nPower, nTimes))
					return true;
				return pRole->AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0);
			}
		}
		break;
	case	ACTION_MAGIC_ATTACK:
		{
			if (!pRole)
				pRole	= pUser->QueryRole();

			int nType = pAction->GetInt(ACTIONDATA_DATA);
			int nLevel = 0;
			sscanf(szParam, "%u", &nLevel);
			CMagicTypeData* pMagicData = CMagic::FindMagicType(nType, nLevel);
			if (pMagicData)
			{
				switch (pMagicData->GetInt(MAGICTYPEDATA_SORT))
				{
				case MAGICSORT_DETACHSTATUS:
					{
						int nPower	= 0;
						int nSecs	= pMagicData->GetInt(MAGICTYPEDATA_STEP);
						int	nTimes	= pMagicData->GetInt(MAGICTYPEDATA_TIMES);
						int nStatus	= pMagicData->GetInt(MAGICTYPEDATA_STATUS);
						ASSERT(nPower == 0);

						if (!pRole->IsAlive())
						{
							if (STATUS_DIE != nStatus)
								return false;
							void* pTemp;
							if (!pRole->QueryObj(OBJ_USER, IPP_OF(pTemp)))
								return false;
						}
						if (STATUS_DIE == nStatus)
						{
							CGameMap* pMap = pUser->GetMap();
							if (pMap && (pMap->IsPkField() || pMap->IsInRegionType(0x10, pUser->GetPosX(), pUser->GetPosY())))
								return false;
						}

						if(nStatus == STATUS_DETACH_ALL)
						{
							pRole->DetachAllStatus();
						}
						else if(nStatus == STATUS_DETACH_BADLY)
						{
							pRole->DetachBadlyStatus();
						}
						else
						{
							IStatus* pStatus = pRole->QueryStatus(nStatus);
							if(pStatus)
								pStatus->ChangeData(nPower, nSecs, nTimes, 0, 0);
						}

						CMsgMagicEffect	msg;
						IF_OK(msg.Create(pUser->GetID(), pMagicData->GetInt(MAGICTYPEDATA_TYPE), pMagicData->GetInt(MAGICTYPEDATA_LEVEL), pRole->GetID(), nStatus, pUser->GetDir()))
							pUser->BroadcastRoomMsg(&msg, INCLUDE_SELF);

						if (pMagicData->GetInt(MAGICTYPEDATA_CRIME))
							pUser->CheckCrime(pRole);

						pRole->ClsStatus(nStatus, SYNCHRO_TRUE);

						if (STATUS_DIE == nStatus)
						{
							CUser* pTarget = NULL;
							pRole->QueryObj(OBJ_USER, IPP_OF(pTarget));
							if (pTarget)
							{
								bool bChgPos = false;
								pTarget->Reborn(bChgPos, false, 0);
							}
						}
						return true;
					}
					break;
				case MAGICSORT_STEAL:
					{
						if(!pRole || !pRole->IsAlive())
							return false;

						CUser* pTargetUser = NULL;
						if (!pRole->QueryObj(OBJ_USER, IPP_OF(pTargetUser)))
							return false;

						int	nPower = pMagicData->GetInt(MAGICTYPEDATA_POWER);

						CMsgMagicEffect	msg;
						IF_OK(msg.Create(pUser->GetID(), pMagicData->GetInt(MAGICTYPEDATA_TYPE), pMagicData->GetInt(MAGICTYPEDATA_LEVEL), pRole->GetID(), nPower, pUser->GetDir()))
							pUser->BroadcastRoomMsg(&msg, INCLUDE_SELF);

						if (pMagicData->GetInt(MAGICTYPEDATA_CRIME))
							pUser->CheckCrime(pRole);

						if (nPower)
						{
							CItem* pItem = pTargetUser->GetItemByType(GHOST_GEM_AVOID_STEAL);
							if (pItem)
							{
								pTargetUser->SendSysMsg(STR_AUTO_USE_ANTISTEAL, pItem->GetStr(ITEMDATA_NAME));
								pTargetUser->SendSysMsg(STR_AVOID_STEAL, m_pUser->GetName());
								pTargetUser->EraseItem(pItem->GetID(), true, true);
							}
							else
							{
								IUserPackage* pPackage = pTargetUser->QueryPackage();
								if (pPackage)
								{
									int nStealNum = __min(nPower, pPackage->GetAmount());
									for (int i=0; i<nStealNum; i++)
									{
										OBJID idItem = pPackage->RandGetItem();
										CItem* pItem = pTargetUser->PopItem(idItem, true, true);
										if (pItem)
										{
											pTargetUser->SendSysMsg(STR_STOLEN, m_pUser->GetName(), pItem->GetStr(ITEMDATA_NAME));
											if (!pUser->AddItem(pItem, true, true, false))
											{
												pItem->DeleteRecord();
												pItem->ReleaseByOwner();
											}
										}
									}
								}
							}
						}
						return true;
					}
					break;
				default:
					{
						::LogSave("Unsupported item magic type [%d]", nType);
					}
					break;
				}
			}
			else
			{
				::LogSave("Invalid action param: Can not find magic type [%d]", nType);
			}
		}
		break;
	default:
		break;
	}

	return false;
}
bool CGameAction::ProcessActionVip(CActionData* pAction, LPCTSTR szParam, CUser* pUser, IRole* pRole, CItem* pItem, LPCTSTR pszAccept)
{
	CHECKF(pAction);
	CHECKF(pUser);

	if(pAction->GetInt(ACTIONDATA_TYPE) == ACTION_VIP_LEV_CHK)
	{
		char	szOpt[1024];
		int		nData = 0;
		if(sscanf(szParam, "%s %d", szOpt, &nData) != 2)
		{
			::LogSave("ACTION %u: wrong number of parameters", pAction->GetID());
			return true;
		}
		if(strstr(szOpt, "=="))
			return pUser->GetVipLevel() == nData;
		if(strstr(szOpt, ">"))
			return pUser->GetVipLevel() > (DWORD)nData;
		if(strstr(szOpt, "<"))
			return pUser->GetVipLevel() < (DWORD)nData;
		::LogSave("ACTION %u: wrong operator", pAction->GetID());
	}
	return true;
}

bool CGameAction::ProcessActionFamily(CActionData* pAction, LPCTSTR szParam, CUser* pUser, IRole* pRole, CItem* pItem, LPCTSTR pszAccept)
{
	IF_NOT(pAction && pUser)
	{
		::DataLogSave("ACTION[id=%d,type=%d] called wrongly: no player found, this ACTION needs one.", pAction->GetID(), pAction->GetInt(ACTIONDATA_TYPE));
		return false;
	}

	switch(pAction->GetInt(ACTIONDATA_TYPE))
	{
	case	ACTION_FAMILY_ATTR:
		{
			char	szField[256];
			char	szOpt[256];
			int		nData = 0;
			OBJID	idFamily = ID_NONE;
			if(sscanf(szParam, "%s %s %d %u", szField, szOpt, &nData, &idFamily) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			if(idFamily == ID_NONE)
			{
				CFamilyAttr* pAttr = pUser->QueryFamilyAttr();
				if(!pAttr)
					return false;
				idFamily = pAttr->GetFamilyID();
				if(idFamily == ID_NONE)
					return false;
			}
			CFamily* pFamily = FamilyMgr()->QueryFamily(idFamily);
			CHECKF(pFamily);
			if(stricmp(szField, "rank") == 0)
			{
				if(strcmp(szOpt, ">") == 0)
					return pFamily->GetInt(FAMILYDATA_RANK) > nData;
				else if(strcmp(szOpt, "==") == 0)
					return pFamily->GetInt(FAMILYDATA_RANK) == nData;
				else if(strcmp(szOpt, "+=") == 0)
					{ pFamily->AddInt(FAMILYDATA_RANK, nData, true, true); return true; }
				else if(strcmp(szOpt, "-=") == 0)
					{ pFamily->AddInt(FAMILYDATA_RANK, -nData, true, true); return true; }
				else if(strcmp(szOpt, "=") == 0)
					{ pFamily->SetInt(FAMILYDATA_RANK, nData, true, true); return true; }
			}
			else if(stricmp(szField, "star_tower") == 0)
			{
				if(strcmp(szOpt, ">") == 0)
					return pFamily->GetInt(FAMILYDATA_STAR_TOWER) > nData;
				else if(strcmp(szOpt, "==") == 0)
					return pFamily->GetInt(FAMILYDATA_STAR_TOWER) == nData;
				else if(strcmp(szOpt, "+=") == 0)
					{ pFamily->AddInt(FAMILYDATA_STAR_TOWER, nData, true, true); return true; }
				else if(strcmp(szOpt, "-=") == 0)
					{ pFamily->AddInt(FAMILYDATA_STAR_TOWER, -nData, true, true); return true; }
				else if(strcmp(szOpt, "=") == 0)
					{ pFamily->SetInt(FAMILYDATA_STAR_TOWER, nData, true, true); return true; }
			}
			else if(stricmp(szField, "money") == 0)
			{
				__int64		i64Data = 0;
				if(sscanf(szParam, "%s %s %I64d %u", szField, szOpt, &i64Data, &idFamily) < 3)
					return false;
				if(strcmp(szOpt, ">") == 0)
					return (__int64)pFamily->GetInt64(FAMILYDATA_MONEY) > i64Data;
				else if(strcmp(szOpt, "==") == 0)
					return pFamily->GetInt64(FAMILYDATA_MONEY) == i64Data;
				else if(strcmp(szOpt, "+=") == 0)
					{ pFamily->AddInt64(FAMILYDATA_MONEY, i64Data, true, true); return true; }
				else if(strcmp(szOpt, "-=") == 0)
					{ pFamily->AddInt64(FAMILYDATA_MONEY, -i64Data, true, true); return true; }
				else if(strcmp(szOpt, "=") == 0)
					{ pFamily->SetInt64(FAMILYDATA_MONEY, i64Data, true, true); return true; }
			}
			return false;
		}
		break;
	case	ACTION_FAMILY_FIGHT:
		{
			return MapGroup(PID)->GetFamilyFightMgr()->JudgeVictor(pUser);
		}
		break;
	case	ACTION_FAMILY_MEMBER_ATTR:
		{
			char	szField[256];
			char	szOpt[256];
			int		nData = 0;
			if(sscanf(szParam, "%s %s %d", szField, szOpt, &nData) < 3)
			{
				LOGERROR("ACTION %u: wrong number of parameters", pAction->GetID());
				return false;
			}
			CFamilyAttr* pAttr = pUser->QueryFamilyAttr();
			CHECKF(pAttr);
			if(pAttr->GetFamilyID() == ID_NONE)
				return false;
			if(stricmp(szField, "rank") != 0)
				return false;
			if(strcmp(szOpt, "==") == 0)
				return pAttr->GetInt(FAMILYATTRDATA_rank) == nData;
			else if(strcmp(szOpt, ">=") == 0)
				return pAttr->GetInt(FAMILYATTRDATA_rank) >= nData;
			else if(strcmp(szOpt, "+=") == 0)
				{ pAttr->AddInt(FAMILYATTRDATA_rank, nData, true, true); return true; }
			else if(strcmp(szOpt, "=") == 0)
				{ pAttr->SetInt(FAMILYATTRDATA_rank, nData, true, true); return true; }
			return false;
		}
		break;
	default:
		::DataLogSave("ACTION[%u]: type[%u] not supported", pAction->GetKey(), pAction->GetInt(ACTIONDATA_TYPE));
		return false;
	}

	return false;
}

static std::string TalkText(LPCTSTR pszText)
{
	std::string strText(pszText ? pszText : "");
	for (size_t i = 0; i < strText.size(); i++)
	{
		if ((BYTE)strText[i] >= 0x81 && i+1 < strText.size())
			i++;
		else if (strText[i] == '~')
			strText[i] = ' ';
	}
	return strText;
}
