#include "AllMsg.h"
#ifdef	WORLD_KERNEL
#include "userlist.h"
#else
#pragma warning(disable:4786)
#include "mapgroup.h"
#endif
#include "LostItemMgr.h"
#include "user.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "MsgItem.h"
#include "Item.h"
#include "Syndicate.h"
#include "SynManager.h"
#include "SynAttr.h"
#include "Team.h"
#include "Booth.h"
#include "Family.h"
#include "FamilyAttr.h"
#include "LeaveWord.h"
#include "VirtualTime.h"
#include "GameConfig.h"
#include "GameMap.h"
#include "MapManager.h"
#include "Magic.h"
#include "AINpc.h"
#include "Eudemon.h"
#include "TalentGainSet.h"
#include "CacheFile.h"

extern CUser*	QueryAdWatchUser();
extern char		g_szTitle[128];
extern void		SaveAllInfo();

CMsgTalk::CMsgTalk()
{
	Init();
	m_pInfo	=(MSG_Info* )m_bufMsg;

	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgTalk::~CMsgTalk()
{

}

BOOL CMsgTalk::Create(LPCTSTR pszSpeaker, LPCTSTR pszHearer, LPCTSTR pszWords,
					  LPCTSTR pszEmotion, DWORD dwColor, unsigned short unAttribute,
					  unsigned short unStyle, DWORD dwData)
{
	if(!pszSpeaker || strlen(pszSpeaker) >= _MAX_NAMESIZE)
		return false;

	if(!pszHearer || strlen(pszHearer) >= _MAX_NAMESIZE)
		return false;

	if(!pszWords || strlen(pszWords) >= _MAX_WORDSSIZE)
		return false;

	if(pszEmotion && strlen(pszEmotion) >= _MAX_NAMESIZE)
		return false;

	this->Init();

	m_pInfo->dwWordsColor	=dwColor;
	m_pInfo->unTxtAttribute	=unAttribute;
	m_pInfo->unTxtStyle		=unStyle;
	m_pInfo->dwTime			=::SysTimeGet();
	m_pInfo->dwData			=dwData;
	m_pInfo->dwItem			=0xFFFFFFFF;

	BOOL bSucMake	=true;
	bSucMake	&=m_StrPacker.AddString(pszSpeaker);
	bSucMake	&=m_StrPacker.AddString(pszHearer);
	bSucMake	&=m_StrPacker.AddString(pszEmotion);
	bSucMake	&=m_StrPacker.AddString(pszWords);

	m_unMsgType	=_MSG_TALK;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	return bSucMake;
}

BOOL CMsgTalk::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}

void CMsgTalk::Process(void *pInfo)
{

#ifdef _MSGDEBUG
	::LogMsg("Process MsgTalk, Sender:%s, Receiver:%s, Words:%s",
						szSender,
						szReceiver,
						szWords);
#endif

	char szSender[_MAX_NAMESIZE];
	char szReceiver[_MAX_NAMESIZE];
	char szEmotion[_MAX_NAMESIZE];
	char szWords[_MAX_WORDSSIZE];

	m_StrPacker.GetString(0, szSender, sizeof(szSender));
	m_StrPacker.GetString(1, szReceiver, sizeof(szReceiver));
	m_StrPacker.GetString(2, szEmotion, sizeof(szEmotion));
	m_StrPacker.GetString(3, szWords, sizeof(szWords));
	m_pInfo->dwData	= 0;
	CHECK(strlen(szWords) <= 255);

	IRole* pRole = RoleManager()->QueryRole(this);
	if(!pRole)
	{
		if(IsNpcMsg())
			return;

		switch(m_pInfo->unTxtAttribute)
		{
		case	_TXTATR_SYNDICATE:
			{
				OBJID idSyn = m_pInfo->idTransmit;
				CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
				if (pSyn)
				{
					pSyn->BroadcastSynMsg(this, NULL);
				}
			}
			break;
		}

		return;
	}
	CUser* pUser = NULL;
	pRole->QueryObj(OBJ_USER, IPP_OF(pUser));
	if(pUser && strcmp(pUser->GetName(), szSender) != 0)
	{
		if (!pUser->IsGM())
		{
			::GmLogSave("Player[%s] tried to send a Talk message in the name of [%s]. Please ban the account.", pUser->GetName(), szSender);
			return ;
		}
	}

	if(!pRole->IsTalkEnable())
	{
		pRole->SendSysMsg(STR_CAN_NOT_TALK);
		return;
	}

	if(pUser && (pUser->GetDisableFlag() & 1))
		return;

	if(pUser && pUser->IsGM())
	{
		::GmLogSave("-TALK %s->%s: %s", szSender, szReceiver, szWords);
	}

	DWORD	dwItem	= m_pInfo->dwItem;
	m_pInfo->dwItem	= 0xFFFFFFFF;
	if(pUser && dwItem != 0)
	{
		if(dwItem == 0xFFFFFFFE)
		{
			if(QueryAdWatchUser())
				QueryAdWatchUser()->SendMsg(this);
			return;
		}
		CItem* pItem = pUser->GetItem(dwItem);
		if(pItem && CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind59))
		{
			if(pItem->GetInt(ITEMDATA_AVAILABLETIME) >= ::DateStamp())
				m_pInfo->dwItem	= pItem->GetInt(ITEMDATA_TYPE) % 100;
			else
				m_pInfo->dwItem	= 0xFFFFFFFF;
		}
	}

	if(pUser && szWords[0] == '/')
	{
		char	szCmd[_MAX_WORDSSIZE]	= "NO_CMD";
		char	szParam[_MAX_WORDSSIZE] = "";
		DEBUG_TRY
		sscanf(szWords+1, "%s %s", szCmd, szParam);
		if(pUser->IsPM())
		{
			if(stricmp(szCmd, "VTime_Speed") == 0)
			{
				DWORD	dwSpeed = 1;
				if(2 == sscanf(szWords+1, "%s %u", szCmd, &dwSpeed))
					VirtualTime()->SetSpeed(dwSpeed);
			}
			else if(stricmp(szCmd, "VTime_AddSec") == 0)
			{
				DWORD	dwSecs = 1;
				if(2 == sscanf(szWords+1, "%s %u", szCmd, &dwSecs))
					VirtualTime()->AddTime(dwSecs);
			}
			else if(stricmp(szCmd, "VTime_Time") == 0)
			{
				VirtualTime()->ShowTime(pUser);
			}
		}
		if(stricmp(szCmd, "pro") == 0)
		{
			if(pUser->IsPM())
			{
				int	nData = atoi(szParam);
				pUser->SetAttrib(_USERATTRIB_PORFESSION, nData, SYNCHRO_TRUE);
			}
		}
		else if (stricmp(szCmd, "焰火") == 0 || stricmp(szCmd, "fireworks") == 0)
		{
			if(pUser->IsGM())
			{
				CMsgItem msg;
				IF_OK (msg.Create(pUser->GetID(), ITEMACT_FIREWORKS))
					pUser->BroadcastRoomMsg(&msg, true);
			}
		}
		else if (stricmp(szCmd, "焰火2") == 0 || stricmp(szCmd, "fireworks2") == 0)
		{
			if(pUser->IsGM())
			{
				int nLen = strlen(szParam);
				if (nLen > 0 && nLen < 9)
				{
					CMsgName msg;
					IF_OK (msg.Create(NAMEACT_FIREWORKS, szParam))
						pUser->BroadcastRoomMsg(&msg, true);
				}
			}
		}
		else if (stricmp(szCmd, "kickoutcheat") == 0)
		{
			if(pUser->IsPM())
			{
				int	nData = 0;
				if (2 == sscanf(szWords+1, "%s %d", szCmd, &nData))
				{
					extern long	g_sKickoutCheat;
					long nOld = InterlockedExchange(&g_sKickoutCheat, nData);
					pUser->SendSysMsg("set kickoutcheat OK! old value is %d", nOld);
				}
			}
		}
		else if (stricmp(szCmd, "giveback") == 0)
		{
			if(pUser->IsGM())
			{
				LostItemMgr()->RequestPwd(pUser);
			}
			else
				pUser->SendSysMsg("This operation needs the special client.");
		}
		else if (stricmp(szCmd, "fileflush") == 0)
		{
			::CacheFile_FlushAll();
		}
		else if(stricmp(szCmd, "sp") == 0)
		{
			if(pUser->IsPM())
			{
				int	nData = atoi(szParam);
				pUser->SetAttrib(_USERATTRIB_ENERGY, nData, SYNCHRO_TRUE);
			}
		}
		else if(stricmp(szCmd, "awardmoney") == 0)
		{
			if(pUser->IsPM())
			{
				int	nMoney = atoi(szParam);
				if(pUser->GainMoney(nMoney, SYNCHRO_TRUE))
					pUser->SendSysMsg("[Your money has increased.]");
			}
		}
		else if(stricmp(szCmd, "awardwood") == 0)
		{
			if(pUser->IsPM())
			{
				int	nWood = atoi(szParam);
				if(pUser->GainWood(nWood, SYNCHRO_TRUE))
					pUser->SendSysMsg("[Your wood has increased.]");
			}
		}
		else if(stricmp(szCmd, "awarditem") == 0)
		{
			if(pUser->IsPM())
			{
				int	nItemType = atoi(szParam);	extern bool MkAwardItemEx(CUser* pUser, const char* pszWords);
				if(!MkAwardItemEx(pUser, szWords) && pUser->AwardItem(nItemType, SYNCHRO_TRUE, true, true, 0))
					pUser->SendSysMsg("[Your items have increased.]");
			}
		}
		else if(stricmp(szCmd, "lotterytest") == 0)
		{
			if(pUser->IsPM())
			{
				int nAmount = 0, nData1 = 0, nData2 = 0;
				if(4 == sscanf(szWords+1, "%s %d %d %d", szCmd, &nAmount, &nData1, &nData2))
				{
					for(int i = 0; i < nAmount; i++)
						pUser->ActionPart53(nData1, nData2, false, true);
				}
			}
		}
		else if(stricmp(szCmd, "__save_all_info_") == 0)
		{
			if(pUser->IsPM())
				::SaveAllInfo();
		}
		else if(stricmp(szCmd, "talent_hole_test") == 0)
		{
			if(pUser->IsPM())
			{
				int nAmount = 0, nPos = 0, nType = 0, nReborn = 0;
				const char* pszFile = "gmlog/talent_hole_test";
				if(5 == sscanf(szWords+1, "%s %d %d %d %d", szCmd, &nAmount, &nPos, &nType, &nReborn))
				{
					if(nPos < 0 || nPos >= 5 || nAmount <= 0)
						return;
					CTalentGainData* pData = TalentGainSet()->GetObj(nType);
					if(!pData)
					{
						pUser->SendSysMsg("Eudemon type mismatch: not found in cq_talentgain");
						return;
					}
					::MyLogSave(pszFile, "test for eudemon_type:%u pos:%u rebornTimes:%u", nType, nPos, nReborn);
					int nSucc = 0;
					for(int i = 0; i < nAmount; )
					{
						int nHole = -1;
						CEudemon::RollTalentHole(&nHole, nPos, nType, nReborn);
						if(nHole != -1)
						{
							nSucc++;
							i++;
							::MyLogSave(pszFile, "%d [success]", i);
						}
						else
						{
							i++;
							::MyLogSave(pszFile, "%d [failure]", i);
						}
					}
					::MyLogSave(pszFile, "===============");
					::MyLogSave(pszFile, "%d tests, %d talent slots gained", nAmount, nSucc);
					::CacheFile_FlushAll();
					pUser->SendSysMsg("Talent slot gain chance test done");
				}
			}
		}
		else if(stricmp(szCmd, "talent_hatch_test") == 0)
		{
			if(pUser->IsPM())
			{
				int nAmount = 0, nType = 0, nDamageType = 0;
				int nMkDummy = 0;
				const char* pszFile = "gmlog/talent_hatch_test";
				if(4 == sscanf(szWords+1, "%s %d %d %d %d", szCmd, &nAmount, &nType, &nDamageType, &nMkDummy))
				{
					if(nAmount <= 0)
						return;
					CTalentGainData* pData = TalentGainSet()->GetObj(nType);
					if(!pData)
					{
						pUser->SendSysMsg("Eudemon type mismatch: not found in cq_talentgain");
						return;
					}
					std::map<int, int>	mapTalent;
					::MyLogSave(pszFile, "Talents from hatching eudemon_type:%u damage_type:%u", nType, nDamageType);
					int nSucc = 0;
					for(int i = 0; i < nAmount; )
					{
						TALENTGAIN_INFO info;
						info.nKind = -1; info.idTalent = -1; info.nPart32 = -1;
						CEudemon::RollTalentGain(&info, nType, nDamageType);
						if(info.idTalent != -1)
						{
							nSucc++;
							i++;
							::MyLogSave(pszFile, "%d [success] talent_id[%u]", i, info.idTalent);
							mapTalent[info.idTalent]++;
						}
						else
						{
							i++;
							::MyLogSave(pszFile, "%d [failure]", i);
						}
					}
					::MyLogSave(pszFile, "===============");
					::MyLogSave(pszFile, "%d tests, %d talents gained", nAmount, nSucc);
					for(std::map<int, int>::iterator iter = mapTalent.begin(); iter != mapTalent.end(); iter++)
						::MyLogSave(pszFile, "talent_id[%i] probability:%f%%", iter->first, (double)iter->second / nAmount * 100.0);
					::MyLogSave(pszFile, "===============");
					::CacheFile_FlushAll();
					pUser->SendSysMsg("Hatch talent gain chance test done");
				}
			}
		}
		else if(stricmp(szCmd, "talent_evolve_test") == 0)
		{
			if(pUser->IsPM())
			{
				int nAmount = 0, nPos = 0, nType = 0, nDamageType = 0;
				const char* pszFile = "gmlog/talent_evolve_test";
				if(5 == sscanf(szWords+1, "%s %d %d %d %d", szCmd, &nAmount, &nPos, &nType, &nDamageType))
				{
					if(nAmount <= 0)
						return;
					CTalentGainData* pData = TalentGainSet()->GetObj(nType);
					if(!pData)
					{
						pUser->SendSysMsg("Eudemon type mismatch: not found in cq_talentgain");
						return;
					}
					std::map<int, int>	mapTalent;
					::MyLogSave(pszFile, "Talents from evolving eudemon_type:%u pos:%d damage_type:%u", nType, nPos, nDamageType);
					int nSucc = 0;
					for(int i = 0; i < nAmount; )
					{
						TALENTGAIN_INFO info;
						info.nKind = -1; info.idTalent = -1; info.nPart32 = -1;
						CEudemon::RollTalentGainByRank(&info, nPos, nType, nDamageType);
						if(info.idTalent != -1)
						{
							nSucc++;
							i++;
							::MyLogSave(pszFile, "%d [success] talent_id[%u]", i, info.idTalent);
							mapTalent[info.idTalent]++;
						}
						else
						{
							i++;
							::MyLogSave(pszFile, "%d [failure]", i);
						}
					}
					::MyLogSave(pszFile, "===============");
					::MyLogSave(pszFile, "%d tests, %d talents gained", nAmount, nSucc);
					for(std::map<int, int>::iterator iter = mapTalent.begin(); iter != mapTalent.end(); iter++)
						::MyLogSave(pszFile, "talent_id[%i] probability:%f%%", iter->first, (double)iter->second / nAmount * 100.0);
					::MyLogSave(pszFile, "===============");
					::CacheFile_FlushAll();
					pUser->SendSysMsg("Evolution talent gain chance test done");
				}
			}
		}
		else if(stricmp(szCmd, "firework") == 0)
		{
			if(pUser->IsGM())
			{
				char szTemp[_MAX_WORDSSIZE];
				strcpy(szTemp, szWords + strlen("/firework "));
				if(strlen(szTemp) <= 14)
				{
					CMsgName msg;
					IF_OK(msg.Create(NAMEACT_ROLEEFFECT, szWords, pUser->GetID()))
						pUser->BroadcastRoomMsg(&msg, true);
				}
			}
		}
		else if(stricmp(szCmd, "weather") == 0)
		{
			if(pUser->IsGM())
			{
				char szNum[_MAX_WORDSSIZE];
				if(2 == sscanf(szWords+1, "%s %s", szCmd, szNum))
				{
					if(stricmp(szNum, "fine") == 0)
						strcpy(szNum, "0x00000000");
					else if(stricmp(szNum, "rainy") == 0)
						strcpy(szNum, "0x00000001");
					else if(stricmp(szNum, "snowy") == 0)
						strcpy(szNum, "0x00000002");
					else if(stricmp(szNum, "sands") == 0)
						strcpy(szNum, "0x00000004");
					else if(stricmp(szNum, "leaf") == 0)
						strcpy(szNum, "0x00000008");
					else if(stricmp(szNum, "bamboo") == 0)
						strcpy(szNum, "0x00000010");
					else if(stricmp(szNum, "flower") == 0)
						strcpy(szNum, "0x00000200");
					else if(stricmp(szNum, "flying") == 0)
						strcpy(szNum, "0x00000040");
					else if(stricmp(szNum, "dandelion") == 0)
						strcpy(szNum, "0x00000020");
					else if(stricmp(szNum, "worm") == 0)
						strcpy(szNum, "0x00000080");
					else if(stricmp(szNum, "cloudy") == 0)
						strcpy(szNum, "0x00000100");
					else
						return;
					CMsgWeather msg;
					IF_OK(msg.Create(szNum))
						RoleManager()->BroadcastMsg(&msg);
				}
			}
		}
		else if(stricmp(szCmd, "kickout") == 0)
		{
			if(pUser->IsGM())
			{
				CUserPtr pTarget = UserManager()->GetUser(szParam);
				if (pTarget)
				{
					UserManager()->KickOutSocket(pTarget->GetSocketID(), "GM /kickout");
				}
			}
		}
		else if(stricmp(szCmd, "DisableTalk") == 0)
		{
			if(pUser->IsGM())
				CUserManager::DisableTalk(szParam);
		}
		else if(stricmp(szCmd, "kickoutall") == 0)
		{
			if(pUser->IsGM())
			{
				LOGMSG("kickoutall process!");
				pUser->SendSysMsg(STR_KICKOUT_ALL);
				MapGroup(PID)->QueryIntraMsg()->PrintText("Server stop by GM, close server please!");
				MapGroup(PID)->QueryIntraMsg()->CloseMapGroup(GetSocketID());
			}
		}
		else if(stricmp(szCmd, "killself") == 0)
		{
			if(pUser->IsGM())
			{
				pUser->SetAttrib(_USERATTRIB_LIFE, 0, SYNCHRO_TRUE);
				pUser->BeKill(pUser->QueryRole());
			}
		}
		else if(stricmp(szCmd, "find") == 0)
		{
			if(pUser->IsGM())
			{
				CUserPtr pTarget = UserManager()->GetUser(szParam);
				if (pTarget)
				{
					int nPosX = pTarget->GetPosX();
					int nPosY = pTarget->GetPosY();

					pUser->FlyMap(pTarget->GetMapID(), nPosX, nPosY);
				}
			}
		}
		else if(stricmp(szCmd, "GetExp") == 0)
		{
			if(pUser->IsGM())
				pUser->SendSysMsg("Current Exp= %u", pUser->GetExp());
		}
		else if(stricmp(szCmd, "SetExp") == 0)
		{
			if(pUser->IsGM())
			{
				pUser->m_data.SetExp(atoi(szParam), false);
				pUser->SendSysMsg("Current Exp= %u", pUser->GetExp());
			}
		}
		else if(stricmp(szCmd, "uplev") == 0)
		{
			if (pUser->IsPM())
			{
				int	nLev = atoi(szParam);
				if (nLev > 0)
				{
					pUser->IncLev(nLev);
					pUser->AllotPoint();
					pUser->UpdateSoulValueLev(true);

					CMsgAction msg;
					if (msg.Create(pUser->GetID(), 0, 0, 0, actionUplev, 1))
						pUser->BroadcastRoomMsg(&msg, INCLUDE_SELF);

					pUser->BroadcastTeamLev();
					pUser->AddAttrib(_USERATTRIB_LEV, 0, SYNCHRO_TRUE);
				}
			}
		}
		else if(stricmp(szCmd, "setlev") == 0)
		{
			if (pUser->IsPM())
			{
				int	nLev = atoi(szParam);
				if (nLev > 0 && nLev < MAX_USERLEV)
				{
					pUser->SetAttrib(_USERATTRIB_EXP, 0, SYNCHRO_TRUE);
					pUser->SetAttrib(_USERATTRIB_LEV, nLev, SYNCHRO_TRUE);
				}
			}
		}
		else if(stricmp(szCmd, "life") == 0)
		{
			if (pUser->IsGM())
			{
				int nData = pUser->GetMaxLife(1);
				int nLife = 0;
				sscanf(szWords+1, "%s %d", szCmd, &nLife);
				if(nLife)
					nData = nLife;
				pUser->SetAttrib(_USERATTRIB_LIFE, nData, SYNCHRO_TRUE);
			}
		}
		else if(stricmp(szCmd, "mana") == 0)
		{
			if (pUser->IsGM())
			{
				int nData = pUser->GetMaxMana();
				pUser->SetAttrib(_USERATTRIB_MANA, nData, SYNCHRO_TRUE);
			}
		}
		else if(stricmp(szCmd, "mapdata") == 0)
		{
			if (pUser->IsGM())
			{
				int x = 0, y = 0;
				if (3 == sscanf(szWords+1, "%s %d %d", szCmd, &x, &y))
				{
					int	nAttr=-1, nMask=-1, nAlt=-1, nAlt2=-1, nCount=999;
					if(pUser->GetMap()->GetDebugData(&nAttr, &nMask, &nAlt, &nAlt2, &nCount, x, y))
						pUser->SendSysMsg("ATTR: %d, MASK: %d, ALT: %d, ALT2: %d, COUNT: %d", nAttr, nMask, nAlt, nAlt2, nCount);
				}
			}
		}
		else if(stricmp(szCmd, "showaction") == 0)
		{
			if (pUser->IsGM())
			{
				if(pUser->DebugShowAction())
					pUser->SendSysMsg("ACTION display on.");
				else
					pUser->SendSysMsg("ACTION display off.");
			}
		}
		else if(stricmp(szCmd, "fullxp") == 0)
		{
			if (pUser->IsGM())
			{
				pUser->SetXp(100);
			}
		}
		else if(stricmp(szCmd, "fullTeamxp") == 0)
		{
			if (pUser->IsPM())
			{
				CTeam* pTeam = pUser->GetTeam();
				if(pTeam)
					pTeam->SetTeamXPPercent(pUser->GetID(), 100);
			}
		}
		else if(stricmp(szCmd, "Teamxp") == 0)
		{
			if (pUser->IsPM())
			{
				int nData = 0;
				if (2 == sscanf(szWords+1, "%s %d", szCmd, &nData))
				{
					CTeam* pTeam = pUser->GetTeam();
					if(pTeam)
						pTeam->SetTeamXPPercent(pUser->GetID(), __min(100, nData));
				}
				else
				{
					CTeam* pTeam = pUser->GetTeam();
					if(pTeam)
						pTeam->SetTeamXPPercent(pUser->GetID(), 100);
				}
			}
		}
		else if(stricmp(szCmd, "xp") == 0)
		{
			if (pUser->IsPM())
			{
				int nData = 0;
				if (2 == sscanf(szWords+1, "%s %d", szCmd, &nData))
				{
					if(nData <= 0)
						pUser->ClsXpVal(SYNCHRO_TRUE);
					else
						pUser->SetXp(__min(100, nData));
				}
				else
					pUser->SetXp(100);
			}
		}
		else if(stricmp(szCmd, "killmonster") == 0)
		{
			if (pUser->IsPM())
			{
				DWORD dwType = 0, dwAmount = 0;
				if (3 == sscanf(szWords+1, "%s %u %u", szCmd, &dwType, &dwAmount))
				{
					CNpcType* pType = MonsterType()->GetObj(dwType);
					if (pType)
					{
						for (DWORD j=0; j<dwAmount; j++)
						{
							ST_CREATENEWNPC info;
							memset(&info, 0L, sizeof(info));

							info.id		= MONSTERID_FIRST+j;
							info.idMap	= pUser->GetMapID();

							bool bDone = false;
							for(int nOffsetX = 0; nOffsetX < 2000 && !bDone; nOffsetX++)
							{
								for(int nOffsetY = 0; nOffsetY < 2000; nOffsetY++)
								{
									POINT pos;
									pos.x	= pUser->GetPosX() + nOffsetX;
									pos.y	= pUser->GetPosY() + nOffsetY;
									if(pUser->GetMap()->IsStandEnable(pos.x, pos.y) && pUser->GetMap()->FindDropItemCell(2, &pos))
									{
										info.usPosX	= (USHORT)pos.x;
										info.usPosY	= (USHORT)pos.y;
										CMonster* pMonster = CMonster::CreateNew();
										if (pMonster->Create(m_idProcess, pType, &info))
										{
											pMonster->BeKill(pUser->QueryRole());
										}
										pMonster->ReleaseByOwner();
										bDone = true;
										break;
									}
								}
							}
						}
					}
				}
			}
		}
		else if(stricmp(szCmd, "OpenForge") == 0)
		{
			if (pUser->IsPM())
			{
				pUser->m_infoForgeTest.Open();
				pUser->SendSysMsg("Forge tester on");
			}
		}
		else if(stricmp(szCmd, "CloseForge") == 0)
		{
			if (pUser->IsPM())
			{
				pUser->m_infoForgeTest.Close();
				pUser->SendSysMsg("Forge tester off");
			}
		}
		else if(stricmp(szCmd, "UpEqLevel") == 0)
		{
			if (pUser->IsPM())
			{
				int nAmount = 0, nEquipType = 0, nGemType = 0;
				if (4 == sscanf(szWords+1, "%s %d %d %d", szCmd, &nAmount, &nEquipType, &nGemType))
				{
					CItem* pGemItem = pUser->AwardItem(nGemType, false, true, true, 0);
					if(!pGemItem)
					{
						pUser->SendSysMsg("[No item of type %d exists.]", nGemType);
						return;
					}
					if(!pGemItem->IsGemForUpLevel())
					{
						pUser->SendSysMsg("The item of type %d is not a gem for upgrading the level.]", nGemType);
						pUser->EraseItem(pGemItem->GetID(), false, false);
						return;
					}
					int nLoop = 0;
					for(int i = 0; i < nAmount; i++)
					{
						DEAD_LOOP_BREAK(nLoop, 2000)
						CItem* pEquipItem = pUser->AwardItem(nEquipType, false, true, true, 0);
						if(!pEquipItem)
						{
							pUser->SendSysMsg("[No item of type %d exists.]", nEquipType);
							pUser->EraseItem(pGemItem->GetID(), false, false);
							return;
						}
						pUser->UpEquipLevel(pEquipItem->GetID(), pGemItem->GetID(), true);
						pUser->EraseItem(pEquipItem->GetID(), false, false);
					}
					pUser->EraseItem(pGemItem->GetID(), false, false);
				}
			}
		}
		else if(stricmp(szCmd, "UpEqQuality") == 0)
		{
			if (pUser->IsPM())
			{
				int nAmount = 0, nEquipType = 0, nGemType = 0;
				if (4 == sscanf(szWords+1, "%s %d %d %d", szCmd, &nAmount, &nEquipType, &nGemType))
				{
					CItem* pGemItem = pUser->AwardItem(nGemType, false, true, true, 0);
					if(!pGemItem)
					{
						pUser->SendSysMsg("[No item of type %d exists.]", nGemType);
						return;
					}
					if(!pGemItem->IsGemForUpQuality())
					{
						pUser->SendSysMsg("The item of type %d is not a gem for upgrading the quality.]", nGemType);
						pUser->EraseItem(pGemItem->GetID(), false, false);
						return;
					}
					int nLoop = 0;
					for(int i = 0; i < nAmount; i++)
					{
						DEAD_LOOP_BREAK(nLoop, 2000)
						CItem* pEquipItem = pUser->AwardItem(nEquipType, false, true, true, 0);
						if(!pEquipItem)
						{
							pUser->SendSysMsg("[No item of type %d exists.]", nEquipType);
							pUser->EraseItem(pGemItem->GetID(), false, false);
							return;
						}
						pUser->UpEquipQuality(pEquipItem->GetID(), pGemItem->GetID(), true);
						pUser->EraseItem(pEquipItem->GetID(), false, false);
					}
					pUser->EraseItem(pGemItem->GetID(), false, false);
				}
			}
		}
		else if(stricmp(szCmd, "UpEqAddition") == 0)
		{
			if (pUser->IsPM())
			{
				int nAmount = 0, nEquipType = 0, nGemType = 0;
				if (4 == sscanf(szWords+1, "%s %d %d %d", szCmd, &nAmount, &nEquipType, &nGemType))
				{
					CItem* pGemItem = pUser->AwardItem(nGemType, false, true, true, 0);
					if(!pGemItem)
					{
						pUser->SendSysMsg("[No item of type %d exists.]", nGemType);
						return;
					}
					if(!pGemItem->IsGemForUpSuperAddition())
					{
						pUser->SendSysMsg("The item of type %d is not a gem for adding a bonus.]", nGemType);
						pUser->EraseItem(pGemItem->GetID(), false, false);
						return;
					}
					int nLoop = 0;
					for(int i = 0; i < nAmount; i++)
					{
						DEAD_LOOP_BREAK(nLoop, 2000)
						CItem* pEquipItem = pUser->AwardItem(nEquipType, false, true, true, 0);
						if(!pEquipItem)
						{
							pUser->SendSysMsg("[No item of type %d exists.]", nEquipType);
							pUser->EraseItem(pGemItem->GetID(), false, false);
							return;
						}
						ASSERT(pGemItem->IsGemForUpSuperAddition());
						pUser->UpEquipSuperAddition(pEquipItem->GetID(), pGemItem->GetID(), true);
						pUser->EraseItem(pEquipItem->GetID(), false, false);
					}
					pUser->EraseItem(pGemItem->GetID(), false, false);
				}
			}
		}
		else if(stricmp(szCmd, "awardwskill") == 0)
		{
			if (pUser->IsPM())
			{
				int nSkillType = 0, nLev = 0;
				if (3 == sscanf(szWords+1, "%s %d %d", szCmd, &nSkillType, &nLev))
				{
					pUser->AwardWeaponSkill(nSkillType, nLev);
				}
			}
		}
		else if(stricmp(szCmd, "awardmagic") == 0)
		{
			if (pUser->IsPM())
			{
				int nSkillType = 0, nLev = 0;
				int nSave = 0;	*(BYTE*)&nSave = true;
				if (3 <= sscanf(szWords+1, "%s %d %d %d", szCmd, &nSkillType, &nLev, &nSave))
				{

					pUser->QueryMagic()->LearnMagic(nSkillType, nLev, (*(BYTE*)&nSave) != 0, true);
					for (int i=0; i<nLev; i++)
						pUser->QueryMagic()->UpLevelByTask(nSkillType);
				}
			}
		}
		else if(stricmp(szCmd, "awardskill") == 0)
		{
			if (pUser->IsPM())
			{
				int nData1 = 0, nData2 = 0;
				int nMkDummy = 0;
				if (3 <= sscanf(szWords+1, "%s %d %d %d", szCmd, &nData1, &nData2, &nMkDummy))
				{
					pUser->SkillTypeAction(nData1, nData2, 1, 1);
				}
			}
		}
		else if(stricmp(szCmd, "superman") == 0)
		{
			if (pUser->IsPM())
			{
				pUser->AddAttrib(_USERATTRIB_SOUL, 500, SYNCHRO_TRUE);
				pUser->AddAttrib(_USERATTRIB_HEALTH, 500, SYNCHRO_TRUE);
				pUser->AddAttrib(_USERATTRIB_FORCE, 500, SYNCHRO_TRUE);
				pUser->AddAttrib(_USERATTRIB_DEX, 500, SYNCHRO_TRUE);
			}
		}
		else if(stricmp(szCmd, "pos") == 0)
		{
			pUser->SendSysMsg("(%3d, %3d)", pUser->GetPosX(), pUser->GetPosY());
		}
		else if (stricmp(szCmd, "player") == 0)
		{
			if (pUser->GetAccountID() <= 1000 || stricmp(pUser->GetName(), "KxjIron") == 0)
			{
				if(stricmp(szParam, "all") == 0)
				{
					pUser->SendSysMsg(STR_SHOW_PLAYERS_uu, UserManager()->GetUserAmount(), UserManager()->GetMaxUser());
				}
				else if(stricmp(szParam, "map") == 0)
				{
					OBJID idMap = pUser->GetMapID();
					pUser->SendSysMsg("total %u player in this map.", UserManager()->GetMapUserAmount(idMap));
				}
			}
		}
		else if (stricmp(szCmd, "server_version") == 0)
		{
			pUser->SendSysMsg(g_szTitle);
		}
		else if (stricmp(szCmd, "setmaxplayer") == 0)
		{
			if (pUser && pUser->IsPM() && strlen(szParam) > 0)
			{
				int nMaxPlayers = atoi(szParam);
				extern DWORD g_dwMaxPlayer;
				InterlockedExchange((long*)&g_dwMaxPlayer, nMaxPlayers);
				{
					pUser->SendSysMsg(STR_SET_MAX_PLAYERS_u, nMaxPlayers);
				}
			}
		}
		else if (stricmp(szCmd, "GetBattleLevAsTutor") == 0)
		{
			if (pUser->IsPM())
				pUser->SendSysMsg("BattleLev as tutor:%u.", pUser->GetBattleLev());
		}
		else if (stricmp(szCmd, "fly") == 0)
		{
			if (pUser && pUser->IsGM())
			{
				MSGBUF	szCmd	= "NO_CMD";
				int nPosX = 0, nPosY = 0;
				if (3 == sscanf(szWords+1, "%s %d %d", szCmd, &nPosX, &nPosY))
				{
					CMapPtr pMap = pUser->GetMap();
					if (pMap)
					{
						if(!pMap->IsStandEnable(nPosX, nPosY))
						{
							pUser->SendSysMsg(STR_CAN_STAND);
							return;
						}

						IMapThing* pMapThing = NULL;

						IThingSet* pSet = pMap->QueryBlock(nPosX, nPosY).QuerySet();
						for(int i = 0; i < pSet->GetAmount(); i++)
						{
							IMapThing* pTheMapThing = pSet->GetObjByIndex(i);
							if (pTheMapThing &&
									pTheMapThing->GetObjType() == OBJ_NPC &&
										pTheMapThing->GetPosX() == nPosX && pTheMapThing->GetPosY() == nPosY)
							{
								pMapThing = pTheMapThing;
								break;
							}
						}

						if (!pMapThing)
							pUser->FlyMap(ID_NONE, nPosX, nPosY);
						else
							pUser->SendSysMsg(STR_CAN_STAND);
					}
				}
			}
		}
		else if (stricmp(szCmd, "chgmap") == 0)
		{
			if (pUser && pUser->IsGM())
			{
				MSGBUF	szCmd	= "NO_CMD";
				OBJID idMap = ID_NONE;
				int nPosX = 0, nPosY = 0;
				if (4 == sscanf(szWords+1, "%s %u %d %d", szCmd, &idMap, &nPosX, &nPosY))
				{
					CMapPtr pMap = MapManager()->QueryMap(idMap);
					if (pMap)
					{
						if(!pMap->IsStandEnable(nPosX, nPosY))
						{
							pUser->SendSysMsg(STR_CAN_STAND);
							return;
						}
						IMapThing* pMapThing = NULL;

						IThingSet* pSet = pMap->QueryBlock(nPosX, nPosY).QuerySet();
						CHECK(pSet);
						for(int i = 0; i < pSet->GetAmount(); i++)
						{
							IMapThing* pTheMapThing = pSet->GetObjByIndex(i);
							if (pTheMapThing &&
									pTheMapThing->GetObjType() == OBJ_NPC &&
										pTheMapThing->GetPosX() == nPosX && pTheMapThing->GetPosY() == nPosY)
							{
								pMapThing = pTheMapThing;
								break;
							}
						}

						if (!pMapThing)
							pUser->FlyMap(idMap, nPosX, nPosY);
						else
							pUser->SendSysMsg(STR_CAN_STAND);
					}
					else
					{
						pUser->FlyMap(idMap, nPosX, nPosY);
					}
				}
			}
		}
		else if (stricmp(szCmd, "千里传音") == 0 || stricmp(szCmd, "broadcast") == 0)
		{
			if (pUser->IsGM())
			{
				char szMsg[256] = "";
				if (2 == sscanf(szWords+1, "%s %s", szCmd, szMsg))
				{
					if(stricmp(szCmd, "broadcast") == 0)	SafeCopy(szMsg, strchr(szWords, ' ') + 1, sizeof(szMsg));	char szBuf[300]	= "";
					sprintf(szBuf, "%s: %s", pUser->GetName(), szMsg);
					UserManager()->BroadcastMsg(szBuf, NULL, NULL, 0xffffff, _TXTATR_GM);
				}
			}
		}
		else if (stricmp(szCmd, "reloadaction") == 0)
		{
			OBJID idAction=0;
			if (2 == sscanf(szWords+1, "%s %u", szCmd, &idAction))
			{
				if(idAction == ID_NONE)
				{
					if (pUser->IsGM())
					{
						pUser->SendSysMsg(STR_WARNING_CRASH);
						extern IActionSet* g_setAction;
						if(g_setAction)
							g_setAction->Release();
						char	szSQL[1024];
						sprintf(szSQL, "SELECT * FROM %s", _TBL_ACTION);
						g_setAction	= CActionSet::CreateNew(true);
						IF_OK_(g_setAction && g_setAction->Create(szSQL, Database()))
							pUser->SendSysMsg("[ACTION UPDATE.]");
						LOGMSG("*process command: %s*", szCmd);
					}
				}
				else
				{
					if (pUser->IsGM())
					{
						extern IActionSet* g_setAction;
						SQLBUF	szSQL;
						sprintf(szSQL, "SELECT * FROM %s WHERE id=%u LIMIT 1", _TBL_ACTION, idAction);
						CAutoPtr<IRecordset>	pRes = Database()->CreateNewRecordset(szSQL);
						if(pRes)
						{
							CActionData* pData = CActionData::CreateNew();
							if(pData)
							{
								IF_OK(pData->Create(pRes))
								{
									DEBUG_TRY
									g_setAction->DelObj(pData->GetKey());
									g_setAction->AddObj(pData);
									pUser->SendSysMsg("[AN ACTION UPDATE.]");
									DEBUG_CATCH("reloadaction")
								}
								else
									pData->Release();
							}
							LOGMSG("%s process command: %s %d", pUser->GetName(), szCmd, idAction);
						}
					}
				}
			}
		}
		else if (stricmp(szCmd, "reloadmagictype") == 0)
		{
			if (pUser->IsPM())
			{
				pUser->SendSysMsg(STR_WARNING_CRASH);

				extern IMagicTypeSet* g_setMagicType;
				if(g_setMagicType)
					g_setMagicType->Release();
				g_setMagicType	= CMagicTypeSet::CreateNew(true);
				char szSQL[1024];
				sprintf(szSQL, "SELECT * FROM %s", _TBL_MAGIC);
				IF_NOT_(g_setMagicType && g_setMagicType->Create(szSQL, Database()))
					pUser->SendSysMsg("[ERROR: MAGICTYPE UPDATE ERROR]");

				extern IMagicTypeSet* g_setAutoMagicType;
				if(g_setAutoMagicType)
					g_setAutoMagicType->Release();
				g_setAutoMagicType	= CMagicTypeSet::CreateNew(true);
				sprintf(szSQL, "SELECT * FROM %s WHERE auto_learn!=0", _TBL_MAGIC);
				IF_NOT_(g_setAutoMagicType && g_setAutoMagicType->Create(szSQL, Database()))
					pUser->SendSysMsg("[ERROR: MAGICTYPE UPDATE ERROR]");
				CUserManager::Iterator pUser = UserManager()->NewEnum();
				while(pUser.Next())
				{
					if(pUser)
						pUser->QueryMagic()->DebugReloadAll();
				}
				LOGMSG("*process command: %s*", szCmd);
			}
		}
		else if (stricmp(szCmd, "查询") == 0 || stricmp(szCmd, "contribution") == 0)
		{
			CUserPtr pTarget = UserManager()->GetUser(szParam);
			if(pTarget)
			{
				OBJID idSyn = pUser->QuerySynAttr()->GetSynID();
				OBJID idTargetSyn = pTarget->QuerySynAttr()->GetSynID();
				if(idSyn != ID_NONE && idTargetSyn == idSyn)
				{
					pUser->SendSysMsg("Contribution: %d.", pTarget->QuerySynAttr()->GetInt(SYNATTRDATA_PROFFER));
				}
			}
		}
		else if (stricmp(szCmd, "奖品") == 0 || stricmp(szCmd, "bonus") == 0)
		{
			if (!pUser->DoBonus())
			{
				pUser->SendSysMsg(STR_NO_BONUS);
			}
		}
		else if (stricmp(szCmd, "attach") == 0)
		{
			if (pUser->IsPM())
			{
				int nStatus, nPower, nSecs, nTimes;
				if (5 == sscanf(szWords+1, "%s %d %d %d %d", szCmd, &nStatus, &nPower, &nSecs, &nTimes))
				{
					pUser->QueryRole()->AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0);
				}
				else
					pUser->SendSysMsg("Invalid arguments.");
			}
		}
		else if (stricmp(szCmd, "statuslist") == 0)
		{
			if (pUser->IsPM())
			{
				OBJID idRole = ID_NONE;
				sscanf(szWords+1, "%s %d", szCmd, &idRole);
				if(idRole == ID_NONE)
					idRole = pUser->GetID();
				IStatusSet* pStatusSet = RoleManager()->QueryRole(idRole)->QueryStatusSet();
				if (pStatusSet)
				{
					pUser->SendSysMsg(_TXTATR_NORMAL, "================ Status info =================");
					for (int i=0; i<pStatusSet->GetAmount(); i++)
					{
						IStatus* pStatus = pStatusSet->GetObjByIndex(i);
						if (pStatus)
						{
							StatusInfoStruct info;
							pStatus->GetInfo(&info);
							pUser->SendSysMsg(_TXTATR_NORMAL, "Status=%d, power=%d, remain secs=%d, times=%d",
								info.nStatus, info.nPower, info.nSecs, info.nTimes);
						}
					}
					pUser->SendSysMsg(_TXTATR_NORMAL, "==============================================");
				}
			}
		}
		else if (stricmp(szCmd, "version") == 0)
		{
			if (pUser->IsGM())
				pUser->SendSysMsg(_TXTATR_NORMAL, "Build time: %s %s", "Jul  6 2008", "16:12:25");
		}
		else if (stricmp(szCmd, "show_syn_info") == 0)
		{
			if (pUser->IsGM())
			{
				CSynAttr* pSynAttr = pUser->QuerySynAttr();
				if(pSynAttr)
				{
					int nExploit	= pSynAttr->GetProfferExploit();
					int nTrain		= pSynAttr->GetProfferTrain();
					int nMoney		= pSynAttr->GetProfferMoney();
					DWORD dwEudProffer	= pSynAttr->GetEudProffer();
					pUser->SendSysMsg("rank:%u fund contribution:%u tutoring contribution:%u PK contribution:%u Eudemon contribution:%u", pSynAttr->GetSynRank(), nMoney, nTrain, nExploit, dwEudProffer);
				}
			}
		}

		this->ProcessGmCmd(pUser, szCmd, szWords);
		DEBUG_CATCH2("CMsgTalk CMD:[%s] error.", szCmd)
		return;
	}

	switch(m_pInfo->unTxtAttribute)
	{
	case	_TXTATR_GLOBAL:
		{
			if(pRole->GetLev() < 30)
			{
				pRole->SendSysMsg(STR_NO_ENOUGH_LEVEL);
				break;
			}

			if(pUser && pUser->GetMana() < 200)
			{
				pRole->SendSysMsg(STR_NO_ENOUGH_POWER);
				break;
			}

			pRole->AddAttrib(_USERATTRIB_MANA, -200, SYNCHRO_TRUE);

			RoleManager()->BroadcastMsg(this);
		}
		break;
	case	_TXTATR_PRIVATE:
		{
			m_pInfo->dwData	= pUser->GetLookFace();
			CUserPtr pTarget = UserManager()->GetUser(szReceiver);
			if(pTarget)
			{
				pUser->GetMap();
				OBJID idMap = pUser->GetMapID();
				if(idMap == 8710)
				{
					if(!pUser->GetFriend(pTarget->GetID()))
						return;
					pTarget->SendMsg(this);
					return;
				}
				if(idMap == 1000 && QueryAdWatchUser() && strlen(szWords) >= 20)
					QueryAdWatchUser()->SendMsg(this);
				pTarget->SendMsg(this);
			}
			else
			{
				CMsgName msg;
				if(msg.Create(25, szReceiver, 0))
					pUser->SendMsg(&msg);
			}
		}
		break;
	case	_TXTATR_TEAM:
		{
			if (pUser)
			{
				CTeam* pTeam = pUser->GetTeam();
				if (pTeam)
					pTeam->BroadcastTeamMsg(this, pUser);
			}
		}
		break;
	case	_TXTATR_FRIEND:
		{
			if (pUser)
				pUser->BroadcastFriendsMsg(this);
		}
		break;
	case	_TXTATR_SYNDICATE:
		{
			if (pUser)
			{
				OBJID idSyn = pUser->GetSynID();
				CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
				if (pSyn)
				{
					if(pSyn->GetInt64(SYNDATA_MONEY) < SYN_MONEY_BASELINE)
					{
						pUser->SendSysMsg("The /rank9999 fund is too low; this function is closed.");
						break;
					}
					pSyn->BroadcastSynMsg(this, pUser);

					m_pInfo->idTransmit	= pSyn->GetID();
					MapGroup(PID)->QueryIntraMsg()->TransmitMsg(this, GetSocketID(), GetNpcID());
				}
			}
		}
		break;
	case	_TXTATR_LEAVEWORD:
		{
			if (pUser)
			{
				if(!::TalkStrCheck(szWords, true))
				{
					pUser->SendSysMsg(STR_INVALID_CHARACTER);
					return ;
				}
				if(LeaveWord()->InsertUserWords(pUser, szReceiver, szWords) != 2)
					return;
				CUserPtr pTarget = UserManager()->GetUser(szReceiver);
				if(!pTarget)
					return;
				m_pInfo->unTxtAttribute	= _TXTATR_PRIVATE;
				m_pInfo->dwData			= pUser->GetLookFace();
				pTarget->SendMsg(this);
			}
		}
		break;
	case	_TXTATR_SYNANNOUNCE:
		{
			LPCTSTR pAnnounce = szWords;
			if(!pUser || pUser->GetSynID() == ID_NONE || pUser->GetSynRankShow() != RANK_Leader)
				return ;
			if(!::TalkStrCheck(szWords, true))
			{
				pUser->SendSysMsg(STR_INVALID_CHARACTER);
				return ;
			}

			CSyndicate* pSyn = SynManager()->QuerySyndicate(pUser->GetSynID());
			IF_OK(pSyn)
			{
				pSyn->SetTenet(pAnnounce, true);
				pSyn->BroadcastSubSynMsg(GetSocketID(), GetNpcID(), pAnnounce, NULL, NULL, 0xFFFFFF, _TXTATR_SYNANNOUNCE);
			}
		}
		break;
	case	_TXTATR_CRYOUT:
		{
			if (pUser && pUser->QueryBooth())
			{
				if(!::TalkStrCheck(szWords, true))
				{
					pUser->SendSysMsg(STR_INVALID_MSG);
					return ;
				}

				pUser->QueryBooth()->SetCryOut(szWords);
				pUser->BroadcastRoomMsg(this, false);
			}
		}
		break;
	case	_TXTATR_MSG_TRADE:
	case	_TXTATR_MSG_FRIEND:
	case	_TXTATR_MSG_TEAM:
	case	_TXTATR_MSG_SYN:
	case	_TXTATR_MSG_OTHER:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if(!pUser)
				return ;
			if(pUser->GetLev() < LOGIN_FREE_LEVEL)
			{
				pUser->SendSysMsg(STR_LOW_LEVEL);
				return ;
			}
			if(!::TalkStrCheck(szWords, true))
			{
				pUser->SendSysMsg(STR_INVALID_CHARACTER);
				return ;
			}

				if(m_pInfo->unTxtAttribute == _TXTATR_MSG_SYN)
			{
				OBJID idSyn = pUser->GetSynID();
				if(idSyn == ID_NONE)
					return ;

				SetTransData(idSyn);
			}

			MapGroup(PID)->QueryIntraMsg()->TransmitWorldMsg(this);
		}
		break;
	case	_TXTATR_MSG_SYSTEM:
		{
			ASSERT(!"_TXTATR_MSG_OTHER");
		}
		break;

	case	_TXTATR_SERVE:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				return;

			if (pUser->IsGM())
			{
				CUserPtr pTarget = UserManager()->GetUser(szReceiver);
				if (pTarget)
					pTarget->SendMsg(this);
				else
					MapGroup(PID)->QueryIntraMsg()->TransmitWorldMsg(this, szReceiver);
			}
			else
			{
					MapGroup(PID)->QueryIntraMsg()->TransmitWorldMsg(this);
			}
		}
		break;

	case	_TXTATR_REJECT:
		{
			CUserPtr pTarget = UserManager()->GetUser(szReceiver);
			if(pTarget)
			{
				pTarget->SendMsg(this);

				if (strcmp(szWords, "a") == 0)
					pTarget->FetchApply(CUser::APPLY_FRIEND, pUser->GetID());
				else if (strcmp(szWords, "b") == 0)
					pTarget->FetchApply(CUser::APPLY_TRADE, pUser->GetID());
				else if (strcmp(szWords, "c") == 0)
					pTarget->FetchApply(CUser::APPLY_TEAMAPPLY, pUser->GetID());
				else if (strcmp(szWords, "d") == 0)
					pTarget->FetchApply(CUser::APPLY_TEACHERAPPLY, pUser->GetID());
				else if (strcmp(szWords, "e") == 0)
					pTarget->FetchApply(CUser::APPLY_STUDENTAPPLY, pUser->GetID());
			}
		}
		break;

	case	_TXTATR_FAMILY_ANNOUNCE:
		{
			if (pUser && pUser->QueryFamilyAttr() && pUser->QueryFamilyAttr()->GetFamilyID() != ID_NONE)
			{
				if(!::TalkStrCheck(szWords, true))
				{
					pUser->SendSysMsg(STR_INVALID_CHARACTER);
					return ;
				}
				CFamily* pFamily = pUser->QueryFamilyAttr() ? pUser->QueryFamilyAttr()->QueryFamily() : NULL;
				IF_OK(pFamily)
					pFamily->SetAnnounce(pUser, szWords);
			}
		}
		break;

	case	_TXTATR_FAMILY:
		{
			if (pUser && pUser->QueryFamilyAttr())
			{
				CFamily* pFamily = pUser->QueryFamilyAttr()->QueryFamily();
				if(pFamily)
					pFamily->BroadcastMsg(this, pUser);
			}
		}
		break;

	default:
		{
			if(m_pInfo->unTxtAttribute == _TXTATR_TALK && pRole->QueryStatus(153))
				return;
			pRole->BroadcastRoomMsg(this, EXCLUDE_SELF);
			if(QueryAdWatchUser())
			{
				CGameMap* pMap = pRole->GetMap();
				if(pMap)
				{
					OBJID idMap = pMap->GetID();
					if(idMap == 1000 || ConfigSet()->IsInArea(idMap, pRole->GetPosX(), pRole->GetPosY()))
						QueryAdWatchUser()->SendMsg(this);
				}
			}
		}
		break;
	}
}

#include "MsgAction2.h"
#include "UserEudPackage.h"
#include "BroodPackage.h"
#include "FamilyFightMgr.h"
#include "BizPartner.h"
#include "CastleMgr.h"
#include "MagicFieldMgr.h"
#include "Merge.h"
#include "ItemType.h"
#include "G_Common.h"
#include "Digest.h"
#include "GameAction.h"
#include "GeneratorDataSet.h"
void CMsgTalk::ProcessGmCmd(CUser* pUser, char* szCmd, char* szWords)
{
	if(!pUser->IsPM())
		return;

	char	szCmdWord[256]	= "NO_CMD";
	if(stricmp(szCmd, "SHOW_EUD") == 0)
	{
		for(int i = 0; i < pUser->QueryEudemonPackage()->Size(); i++)
		{
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByIndex(i);
			pUser->SendSysMsg("Eudemon id[%d], eudemon item id:%d", pEudemon->GetID(), pEudemon->GetItemID());
		}
	}
	else if(stricmp(szCmd, "drop_item") == 0)
	{
		::RandGet(100, true);
		int		nLev = 0, nTimes = 0, nCoe = 1;
		if(sscanf(szWords+1, "%s %d %d %d", szCmdWord, &nLev, &nTimes, &nCoe) < 3)
			return;
		FILE* fp = fopen("drop_item.txt", "w");
		if(!fp)
			return;
		fprintf(fp, "%16s,%16s,%16s,%16s,%16s,%16s,%16s,%16s,%16s,%16s,%16s,%16s,%16s\n",
				"name", "type", "rqr_pro", "rqr_lev", "amount", "amount_limit", "gem1", "gem2", "magic3", "eud_atk1", "eud_atk2", "eud_atk3", "eud_atk4");
		for(int i = 0; i < nTimes; i++)
		{
			ItemInfoStruct	info;
			if(CItem::CreateItemInfo(info, nCoe, nLev))
			{
				CItemTypeData* pType = ItemType()->QueryItemType(info.idType);
				if(pType)
					fprintf(fp, "%16s,%16d,%16d,%16d,%16d,%16d,%16d,%16d,%16d,%16d,%16d,%16d,%16d\n",
							pType->GetStr(ITEMTYPEDATA_NAME), info.idType, pType->GetInt(ITEMTYPEDATA_REQ_PROF), pType->GetInt(ITEMTYPEDATA_REQ_LEVEL),
							info.nAmount, info.nAmountLimit, info.nGem1, info.nGem2, info.nMagic3,
							info.ucEudemonAttack1, info.ucEudemonAttack2, info.ucEudemonAttack3, info.ucEudemonAttack4);
			}
		}
		fclose(fp);
		pUser->SendSysMsg("create drop item with monster lev %d, rand coe %d, for %d times.", nLev, nCoe, nTimes);
	}
	else if(stricmp(szCmd, "eud_evolve") == 0)
	{
		char	szName[_MAX_NAMESIZE];
		int		nLevel = 1;
		if(sscanf(szWords+1, "%s %15s %d", szCmdWord, szName, &nLevel) < 3)
			return;
		for(int i = 0; i < pUser->QueryEudemonPackage()->Size(); i++)
		{
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByIndex(i);
			if(stricmp(pEudemon->GetName(), szName) == 0)
				pEudemon->Evolve(nLevel);
		}
	}
	else if(stricmp(szCmd, "Court") == 0)
	{
		OBJID	idTarget = ID_NONE;
		if(sscanf(szWords+1, "%s %u", szCmdWord, &idTarget) < 2)
			return;
		CUser* pTarget = UserManager()->GetUser(idTarget);
		if(pTarget)
			pTarget->Court(pUser->GetID());
	}
	else if(stricmp(szCmd, "eud_awardmagic") == 0)
	{
		int		nType = 0, nLevel = 0;
		int		nSave = 1;
		if(sscanf(szWords+1, "%s %d %d %d", szCmdWord, &nType, &nLevel, &nSave) < 3)
			return;
		for(int i = 0; i < pUser->QueryEudemonPackage()->Size(); i++)
		{
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByIndex(i);
			if(pEudemon && pEudemon->IsPart12() && pEudemon->IsAlive())
				pEudemon->MagicTypeAction(nType, nLevel, nSave, 1);
		}
	}
	else if(stricmp(szCmd, "eud_boord_size") == 0)
	{
		DWORD	dwSize = 0;
		if(sscanf(szWords+1, "%s %u", szCmdWord, &dwSize) < 2)
			return;
		pUser->SetEudBroodPackSize(dwSize);
	}
	else if(stricmp(szCmd, "HATCH_All") == 0)
	{
		if(sscanf(szWords+1, "%s", szCmdWord) < 1)
			return;
		pUser->QueryEudBroodPack()->HatchEggs(true, 0);
	}
	else if(stricmp(szCmd, "eud_uplev") == 0)
	{
		DWORD	dwLev = 0;
		if(sscanf(szWords+1, "%s %u", szCmdWord, &dwLev) < 2)
			return;
		if((int)dwLev <= 0 || (int)dwLev >= 100)
			return;
		for(int i = 0; i < pUser->QueryEudemonPackage()->Size(); i++)
		{
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByIndex(i);
			if(pEudemon && pEudemon->IsAlive() && pEudemon->IsPart12())
			{
				for(int j = 0; j < (int)dwLev; j++)
					pEudemon->UpLevel();
				CMsgAction	msg;
				if(msg.Create(pEudemon->GetID(), 0, 0, 0, actionUplev, dwLev))
					pEudemon->BroadcastRoomMsg(&msg, true);
				pEudemon->SendAllAttrib(pUser, 0, false);
			}
		}
	}
	else if(stricmp(szCmd, "eud_setlev") == 0)
	{
		DWORD	dwLev = 0;
		if(sscanf(szWords+1, "%s %u", szCmdWord, &dwLev) < 2)
			return;
		if((int)dwLev <= 0 || (int)dwLev >= 255)
			return;
		for(int i = 0; i < pUser->QueryEudemonPackage()->Size(); i++)
		{
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByIndex(i);
			if(pEudemon && pEudemon->IsAlive() && pEudemon->IsPart12())
			{
				pEudemon->SetInt(EUD_LEVEL, dwLev, false);
				pEudemon->SendAllAttrib(pUser, 0, false);
			}
		}
	}
	else if(stricmp(szCmd, "monster_num") == 0)
	{
		OBJID	idGen = ID_NONE;
		if(sscanf(szWords+1, "%s %u", szCmdWord, &idGen) < 2)
			return;
		CGeneratorData* pData = GeneratorDataSet()->GetObj(idGen);
		if(!pData)
		{
			pUser->SendSysMsg("Generator [%d] area not found", idGen);
			return;
		}
		OBJID	idMap	= pData->GetInt(1);
		int		nPosX	= pData->GetInt(2);
		int		nPosY	= pData->GetInt(3);
		int		nCX		= pData->GetInt(4);
		int		nCY		= pData->GetInt(5);
		int		nAmount	= 0;
		CRoleSet* pSet = RoleManager()->QuerySet();
		if(pSet)
		{
			CRoleSet::Iterator pRole = pSet->NewEnum();
			if(pRole.Next())
			{
				if(pRole->IsMonster() && pRole->GetID() == idMap
						&& pRole->GetPosX() >= nPosX && pRole->GetPosY() >= nPosY
						&& pRole->GetPosX() <= nPosX + nCX && pRole->GetPosY() <= nPosY)
					nAmount = 1;
			}
		}
		pUser->SendSysMsg("Area [%u] has [%d] monsters.", idGen, nAmount);
	}
	else if(stricmp(szCmd, "QueryRole") == 0)
	{
		OBJID	idRole = ID_NONE;
		sscanf(szWords+1, "%s %u", szCmdWord, &idRole);
		if(idRole == ID_NONE)
			idRole = pUser->GetID();
		IRole* pRole = RoleManager()->QueryRole(idRole);
		if(!pRole)
			return;
		char	szText[512] = {0};
		OBJID	idOwner = pRole->QueryOwnerUser() ? pRole->QueryOwnerUser()->GetID() : ID_NONE;
		_snprintf(szText, 512, "[QueryRole:%d] lookface:%d pos(%d:%d) effect:0x%x lev:%d life:%d maxlife:%d ownerid:%d sizeadd:%d luck:0x%x exp:%d",
				idRole, pRole->GetLookFace(), pRole->GetPosX(), pRole->GetPosY(), pRole->GetEffect(NULL), pRole->GetLev(), pRole->GetLife(), pRole->GetMaxLife(1),
				idOwner, pRole->GetSizeAdd(), pRole->GetLuck(), pRole->GetExp());
		pUser->SendSysMsg(szText);
	}
	else if(stricmp(szCmd, "lifeadjust") == 0)
	{
		OBJID	idRole = ID_NONE;
		int		nAddLife = 0;
		sscanf(szWords+1, "%s %u %d", szCmdWord, &idRole, &nAddLife);
		if(idRole == ID_NONE)
			idRole = pUser->GetID();
		IRole* pRole = RoleManager()->QueryRole(idRole);
		if(!pRole)
			return;
		int nLife = pRole->GetLife() + nAddLife;
		if(nLife < 0)
			nLife = 0;
		else if((DWORD)nLife > pRole->GetMaxLife(1))
			nLife = pRole->GetMaxLife(1);
		nAddLife = nLife - pRole->GetLife();
		CMonster* pMonster = NULL;
		CUser* pTarget = NULL;
		CEudemon* pEudemon = NULL;
		if(pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
			pMonster->AddAttrib(_USERATTRIB_LIFE, nAddLife, SYNCHRO_BROADCAST);
		else if(pRole->QueryObj(OBJ_USER, IPP_OF(pTarget)))
			pTarget->AddAttrib(_USERATTRIB_LIFE, nAddLife, SYNCHRO_BROADCAST);
		else if(pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
			pEudemon->AddAttrib(_USERATTRIB_LIFE, nAddLife, SYNCHRO_BROADCAST);
	}
	else if(stricmp(szCmd, "eud_AbsorbGhost") == 0)
	{
		OBJID	idRole = ID_NONE;
		DWORD	dwAmount = 0;
		sscanf(szWords+1, "%s %u %u", szCmdWord, &idRole, &dwAmount);
		if(idRole == ID_NONE)
			idRole = pUser->GetID();
		IRole* pRole = RoleManager()->QueryRole(idRole);
		if(!pRole || dwAmount == 0)
			return;
		CEudemon* pEudemon = NULL;
		if(!pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
			return;
		pEudemon->SelfRoleAction((DWORD)(IRole*)pEudemon, dwAmount, 30100);
	}
	else if(stricmp(szCmd, "DetachStatus") == 0)
	{
		int		nStatus = -1;
		OBJID	idRole = ID_NONE;
		sscanf(szWords+1, "%s %d %u", szCmdWord, &nStatus, &idRole);
		if(idRole == ID_NONE)
			idRole = pUser->GetID();
		IRole* pRole = RoleManager()->QueryRole(idRole);
		if(pRole)
			pRole->DetachStatus(nStatus);
	}
	else if(stricmp(szCmd, "PreviewExpBall") == 0)
	{
		CItem* pItem = pUser->GetItemByType(500001);
		if(pItem)
			pUser->UseFeedItem(pItem->GetID());
	}
	else if(stricmp(szCmd, "UseExpBall") == 0)
	{
		CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByIndex(0);
		CItem* pItem = pUser->GetItemByType(500001);
		if(!pItem)
			return;
		if(pEudemon)
			pEudemon->UseExpBall(pItem->GetID());
		else
			pUser->UseExpBallItem(pItem->GetID());
	}
	else if(stricmp(szCmd, "Eud_AwardExp") == 0)
	{
		char	szName[_MAX_NAMESIZE];
		int		nExp = 0;
		if(sscanf(szWords+1, "%s %15s %d", szCmdWord, szName, &nExp) < 3)
			return;
		for(int i = 0; i < pUser->QueryEudemonPackage()->Size(); i++)
		{
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByIndex(i);
			if(pEudemon && stricmp(pEudemon->GetName(), szName) == 0)
				pEudemon->AwardExp(nExp);
		}
	}
	else if(stricmp(szCmd, "AwardExp") == 0)
	{
		int		nExp = 0;
		if(sscanf(szWords+1, "%s %d", szCmdWord, &nExp) < 2)
			return;
		pUser->AwardBattleExp(nExp, true, 0);
	}
	else if(stricmp(szCmd, "reborn") == 0)
	{
		pUser->Reborn(true, false, false);
	}
	else if(stricmp(szCmd, "cheater_check") == 0)
	{
		char	szCode[1024];
		memset(szCode, 0, sizeof(szCode));
		if(sscanf(szWords+1, "%s %s", szCmdWord, szCode) < 2)
			return;
		if((int)strlen(szCode) > 255)
			ASSERT(!"Cheater_check special code > 255");
		szCode[255] = 0;
		::Cheat_SetCode(szCode, 255);
		CUserManager::Iterator pTarget = UserManager()->NewEnum();
		while(pTarget.Next())
			pTarget->StartCheaterCheck();
	}
	else if(stricmp(szCmd, "StartCheckAuthCode") == 0)
	{
		pUser->StartCheckAuthCode(10);
	}
	else if(stricmp(szCmd, "SetCrimeStatus") == 0)
	{
		pUser->SetCrimeStatus(STATUS_CRIME, CRIME_KEEP_SECS);
	}
	else if(stricmp(szCmd, "ProcessAction") == 0)
	{
		OBJID	idAction = ID_NONE;
		if(sscanf(szWords+1, "%s %u", szCmd, &idAction) != 2)
			return;
		GameAction()->ProcessAction(idAction, pUser, NULL, NULL, NULL, 0);
	}
	else if(stricmp(szCmd, "showsize") == 0)
	{
		LOGDUMP("Monster:%u\n", sizeof(CMonster));
		LOGDUMP("CUser:%u\n", sizeof(CUser));
		LOGDUMP("CEudemon:%u\n", sizeof(CEudemon));
		LOGDUMP("CItem:%u\n", sizeof(CItem));
	}
	else if(stricmp(szCmd, "Totem_enable") == 0)
	{
		int		nType;
		if(sscanf(szWords+1, "%s %d", szCmdWord, &nType) < 2)
			return;
		CSyndicate* pSyn = pUser->GetSyndicate();
		if(!pSyn || pSyn->GetID() == ID_NONE)
			return;
		pSyn->OpenPole(nType);
	}
	else if(stricmp(szCmd, "syn_destory") == 0)
	{
		OBJID	idSyn;
		if(sscanf(szWords+1, "%s %u", szCmdWord, &idSyn) < 2)
			return;
		SynManager()->DestroySyndicate(idSyn, ID_NONE);
	}
	else if(stricmp(szCmd, "syn_delmember") == 0)
	{
		char	szName[256];
		if(sscanf(szWords+1, "%s %s", szCmdWord, szName) < 2)
			return;
		CSyndicate* pSyn = pUser->GetSyndicate();
		if(!pSyn || pSyn->GetID() == ID_NONE)
			return;
		if(pUser->GetSynRank() != RANK_Leader)
			return;
		if(stricmp(szName, pUser->GetName()) == 0)
			return;
		pSyn->DelMemberByName(szName, true, true);
	}
	else if(stricmp(szCmd, "star_tower") == 0)
	{
		int		nData = 0;
		if(sscanf(szWords+1, "%s %d", szCmd, &nData) != 2)
			return;
		if(!pUser->QueryFamilyAttr())
			return;
		CFamily* pFamily = pUser->QueryFamilyAttr()->QueryFamily();
		if(!pFamily)
			return;
		pFamily->AddInt(FAMILYDATA_STAR_TOWER, nData, true, true);
	}
	else if(stricmp(szCmd, "Family_level") == 0)
	{
		int		nData = 0;
		if(sscanf(szWords+1, "%s %d", szCmd, &nData) != 2)
			return;
		if(!pUser->QueryFamilyAttr())
			return;
		CFamily* pFamily = pUser->QueryFamilyAttr()->QueryFamily();
		if(!pFamily)
			return;
		pFamily->AddInt(FAMILYDATA_RANK, nData, true, true);
	}
	else if(stricmp(szCmd, "Family_Challenge") == 0)
	{
		int		nData = 0;
		if(sscanf(szWords+1, "%s %d", szCmd, &nData) != 2)
			return;
		MapGroup(m_idProcess)->GetFamilyFightMgr()->Challenge(pUser, nData);
	}
	else if(stricmp(szCmd, "Family_CancleOccupy") == 0)
	{
		int		nData = 0;
		if(sscanf(szWords+1, "%s %d", szCmd, &nData) != 2)
			return;
		MapGroup(m_idProcess)->GetFamilyFightMgr()->CancleOccupy(pUser, nData);
	}
	else if(stricmp(szCmd, "Family_JudgeVictor") == 0)
	{
		MapGroup(m_idProcess)->GetFamilyFightMgr()->JudgeVictor(pUser);
	}
	else if(stricmp(szCmd, "Family_EnterFight") == 0)
	{
		int		nData = 0;
		if(sscanf(szWords+1, "%s %d", szCmd, &nData) != 2)
			return;
		MapGroup(m_idProcess)->GetFamilyFightMgr()->EnterFight(pUser, nData);
	}
	else if(stricmp(szCmd, "PartnerFixedProc") == 0)
	{
		char	szName[_MAX_NAMESIZE];
		if(sscanf(szWords+1, "%s %15s", szCmd, szName) != 2)
			return;
		CBizPartner* pBizPartner = pUser->QueryBizPartner();
		if(!pBizPartner)
			return;
		CPartner* pPartner = pBizPartner->FindPartnerByName(szName);
		if(!pPartner)
			return;
		DWORD dwDate = ::TimeGet(TIME_MINUTE) - 100000000;
		pPartner->SetInt(PARTNERDATA_Date, dwDate, true);
		pBizPartner->SendInfo(pUser, pPartner->GetInt(PARTNERDATA_PartnerId));
		pBizPartner->CheckPartners(true);
		CUser* pTarget = UserManager()->GetUser(pPartner->GetInt(PARTNERDATA_PartnerId));
		if(!pTarget)
		{
			char	szSQL[1024];
			sprintf(szSQL, "UPDATE %s SET date=%u WHERE user_id=%u AND partner_id=%u LIMIT 1", _TBL_PARTNER, dwDate, pPartner->GetInt(PARTNERDATA_PartnerId), pUser->GetID());
			Database()->ExecuteSQL(szSQL, true);
			return;
		}
		CBizPartner* pTargetBiz = pTarget->QueryBizPartner();
		if(!pTargetBiz)
			return;
		CPartner* pSelf = pTargetBiz->GetPartner(pUser->GetID());
		if(!pSelf)
			return;
		pSelf->SetInt(PARTNERDATA_Date, dwDate, true);
		pTargetBiz->SendInfo(pTarget, pSelf->GetInt(PARTNERDATA_PartnerId));
		pTargetBiz->CheckPartners(true);
	}
	else if(stricmp(szCmd, "auto_pathfind") == 0)
	{
		int		nPosX, nPosY;
		OBJID	idMap = ID_NONE;
		if(sscanf(szWords+1, "%s %d %d %u", szCmd, &nPosX, &nPosY, &idMap) != 4)
			return;
		CMsgAction2	msg;
		if(msg.Create(action2_MapPoint, pUser->GetID(), nPosX, nPosY, 0, 0, idMap))
			pUser->SendMsg(&msg);
	}
	else if(stricmp(szCmd, "eud_rebornlimitadd") == 0)
	{
		OBJID	idEudemon = ID_NONE;
		int		nAdd = 0;
		if(sscanf(szWords+1, "%s %u %d", szCmd, &idEudemon, &nAdd) != 3)
			return;
		CEudemon* pEudemon = pUser->QueryEudemonByID(idEudemon);
		if(!pEudemon)
			return;
		int nData = pEudemon->GetInt(EUD_REBORN_LIMIT_ADD);
		pEudemon->SetInt(EUD_REBORN_LIMIT_ADD, nData + nAdd, true);
		pEudemon->SynchroAttrib(54, nData + nAdd);
	}
	else if(stricmp(szCmd, "LeaveSyn") == 0)
	{
		pUser->QuerySynAttr()->LeaveSyn(false, true, true, false);
	}
	else if(stricmp(szCmd, "CreateCastle") == 0)
	{
		char	szName[_MAX_NAMESIZE];
		if(sscanf(szWords+1, "%s %15s", szCmd, szName) != 2)
			return;
		CastleMgr()->BuildCastle(pUser, szName);
	}
	else if(stricmp(szCmd, "EnterCastle") == 0)
	{
		CastleMgr()->EnterCastle(pUser, 1, 0);
	}
	else if(stricmp(szCmd, "OfferExpToFriend") == 0)
	{
		pUser->ShareXpExpToFriend();
	}
	else if(stricmp(szCmd, "CreateMgcField") == 0)
	{
		int		nType = 0, nMagicType = 0, nSecs = 0, nPower = 0;
		if(sscanf(szWords+1, "%s %d %d %d", szCmd, &nType, &nMagicType, &nSecs, &nPower) != 5)
			return;
		bool bSuc = MgcFieldMgr()->AddField(pUser->GetID(), nType, nMagicType, nSecs, pUser->GetPosX(), pUser->GetPosY(), nPower);
		pUser->SendSysMsg("Field creation %s", bSuc ? "succeeded" : "failed");
	}
	else if(stricmp(szCmd, "LearnTalent") == 0)
	{
		int		nTalent = 0, nPosition = 0;
		if(sscanf(szWords+1, "%s %d %d", szCmd, &nTalent, &nPosition) != 3)
			return;
		for(int i = 0; i < pUser->QueryEudemonPackage()->Size(); i++)
		{
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByIndex(i);
			if(pEudemon && pEudemon->IsAlive() && pEudemon->IsPart12())
				pEudemon->SetTalent((BYTE)nTalent, nPosition);
		}
	}
	else if(stricmp(szCmd, "map_broadcast") == 0)
	{
		CMsgTalk	msg;
		if(msg.Create("abcdefg"))
			UserManager()->BroadcastMapMsg(pUser->GetMapID(), &msg, NULL);
	}
	else if(stricmp(szCmd, "CheckOutAllCard") == 0)
	{
		pUser->CheckOutAllCard();
	}
	else if(stricmp(szCmd, "setlock") == 0)
	{
		char	szPassword[255]	= "";
		if(sscanf(szWords+1, "%s %s", szCmd, szPassword) != 2)
			return;
		pUser->SetElock(szPassword);
	}
	else if(stricmp(szCmd, "md5") == 0)
	{
		char	szText[_MAX_NAMESIZE] = "";
		if(sscanf(szWords+1, "%s %15s", szCmd, szText) != 2)
			return;
		unsigned char	szMd5[16] = "";
		::Md5String(szText, szMd5, 16);
		::MyLogSave("md5_log", "txt:%s", szText);
		char	szLine[256] = "";
		for(int i = 0; i < 16; i++)
		{
			char	szHex[16] = "";
			sprintf(szHex, "0x%x,", szMd5[i]);
			strcat(szLine, szHex);
		}
		::MyLogSave("md5_log", "%s", szLine);
	}
	else if(stricmp(szCmd, "ErrorUserChangeName") == 0)
	{
		char	szName[_MAX_NAMESIZE] = "";
		if(sscanf(szWords+1, "%s %15s", szCmd, szName) != 2)
			return;
		CMerge::CheckMergeFly(pUser, szName);
	}
}

bool MkAwardItemEx(CUser* pUser, const char* pszWords)
{
	int nItemType = 0, nBonus = 0, nSoul = 0, setGem[2] = { 0, 0 }, nFire = 0, nWater = 0, nEarth = 0, nWind = 0;
	int nCount = sscanf(pszWords, "%*s %d %d %d %d %d %d %d %d %d", &nItemType, &nBonus, &nSoul, &setGem[0], &setGem[1], &nFire, &nWater, &nEarth, &nWind);
	if(nCount < 1)
	{
		pUser->SendSysMsg("[Usage: /awarditem item [bonus 0-12] [soul 0-9] [gem1] [gem2] [fire] [water] [earth] [wind]]");
		return true;
	}
	if(!ItemType()->QueryItemType(nItemType))
	{
		pUser->SendSysMsg("[There is no item %d.]", nItemType);
		return true;
	}
	if(nCount == 1)
		return false;
	if(!CItem::IsEquipment(nItemType))
	{
		pUser->SendSysMsg("[Item %d is not equipment: give it without extras.]", nItemType);
		return true;
	}
	if(nBonus < 0 || nBonus > 12 || nSoul < 0 || nSoul > MAX_LEVEL_QUALITYANDADDITION)
	{
		pUser->SendSysMsg("[The bonus must be 0 to 12, the soul 0 to 9.]");
		return true;
	}
	if(nFire < 0 || nFire > 255 || nWater < 0 || nWater > 255 || nEarth < 0 || nEarth > 255 || nWind < 0 || nWind > 255)
	{
		pUser->SendSysMsg("[Fire, water, earth and wind must be 0 to 255.]");
		return true;
	}
	int setSlot[2] = { GEM_NONE, GEM_NONE };
	for(int i = 0; i < 2; i++)
	{
		if(setGem[i] == 1)
			setSlot[i] = GEM_HOLE;
		else if(setGem[i] >= 1038000 && setGem[i] <= 1038290 && setGem[i] % 10 == 0 && ItemType()->QueryItemType(setGem[i]))
			setSlot[i] = (setGem[i] - 1038000) / 10 + 1;
		else if(setGem[i] != 0)
		{
			pUser->SendSysMsg("[%d is no gem for a socket. 0: none, 1: an open socket, or the gem's item number.]", setGem[i]);
			return true;
		}
	}
	ItemInfoStruct info;
	if(!ItemType()->GetInfo(nItemType, &info))
		return true;
	info.idOwner		= pUser->GetID();
	info.idPlayer		= pUser->GetID();
	info.nPosition		= pUser->QueryPackage()->GetItemPositionByType(nItemType);
	info.nIdent			&= ~_ITEM_STATUS_NOT_IDENT;
	info.nMagic3		= nBonus;
	info.dwWarGhostExp	= 2 * nSoul * nSoul * nSoul;
	info.ucSpecialEffect	= nSoul;
	info.nGem1			= setSlot[0];
	info.nGem2			= setSlot[1];
	info.ucEudemonAttack1	= nEarth;
	info.ucEudemonAttack2	= nWater;
	info.ucEudemonAttack3	= nFire;
	info.ucEudemonAttack4	= nWind;
	CItem* pItem = pUser->AwardItem(&info, SYNCHRO_TRUE, true, 0);
	if(pItem)
	{
		pUser->ItemLog(pItem, true);
		pUser->SendSysMsg("[Your items have increased.]");
	}
	return true;
}
