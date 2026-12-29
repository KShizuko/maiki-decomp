#include "MsgNpcInfo.h"
#include "3DGameMap.h"
#include "GamePlayerSet.h"
#include "Player.h"
#include "3DRoleData.h"
#include "Hero.h"
#include "FeatureHub.h"
#include "GameDataSet.h"

CMsgNpcInfo::CMsgNpcInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szName, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgNpcInfo::~CMsgNpcInfo()
{
}

BOOL CMsgNpcInfo::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_NPCINFO != this->GetType())
		return false;
	return true;
}

void CMsgNpcInfo::Process(void* pInfo)
{
	if (m_pInfo->usType == 0x7A)
	{
		CCombatRegion region;
		region.SetRect(m_pInfo->usCellX, m_pInfo->usCellY, m_pInfo->usLook, m_pInfo->usSort);
		g_objHero.m_objCombatRegion.Add(region, m_pInfo->id, m_pInfo->usCellX, m_pInfo->usCellY);
		return;
	}
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->id);
	if(pPlayer && pPlayer->GetRoleType() != 127)
	{
		g_objPlayerSet.DelPlayer(m_pInfo->id);
		pPlayer = NULL;
	}
	if(!pPlayer)
	{
		pPlayer	=new CPlayer;
		MYASSERT (pPlayer);
		pPlayer->SetID(m_pInfo->id);
		pPlayer->SetName("");
		if(m_pInfo->usType == _ROLE_BOOTH_NPC || m_pInfo->usType == 34)
			pPlayer->Create(m_pInfo->usLook, _ROLE_VIEW_BOOTH);
		else if(m_pInfo->usType == _ROLE_DICE_NPC)
			pPlayer->Create(m_pInfo->usLook, _ROLE_VIEW_DICENPC);
		else if(m_pInfo->usType == _ROLE_FURNITURE_NPC || m_pInfo->usType == _ROLE_CITY_GATE_NPC ||
			_ROLE_CITY_WALL_NPC == m_pInfo->usType || _ROLE_CITY_MOAT_NPC == m_pInfo->usType ||
			m_pInfo->usType == 48 || m_pInfo->usType == 47)
		{
			CMyPos posNpc;
			posNpc.x = (int)m_pInfo->usCellX;
			posNpc.y = (int)m_pInfo->usCellY;
			pPlayer->Create(m_pInfo->usLook, _ROLE_VIEW_TERRAIN, m_pInfo->id, posNpc);
			pPlayer->SetPos(posNpc);
		}
		else if(m_pInfo->usType == _ROLE_FORGE_NPC)
			pPlayer->Create(m_pInfo->usLook, _ROLE_VIEW_NPCX);
		else
			pPlayer->Create(m_pInfo->usLook, _ROLE_VIEW_TASKNPC);

		pPlayer->SetRoleType(m_pInfo->usType);
		if(m_pInfo->usType == _ROLE_BOOTH_FLAG_NPC || m_pInfo->usType == 33)
			pPlayer->SetData13E8(m_pInfo->dwData);
		if(!(m_pInfo->usType == _ROLE_FURNITURE_NPC || m_pInfo->usType == _ROLE_CITY_GATE_NPC ||
			_ROLE_CITY_WALL_NPC == m_pInfo->usType || _ROLE_CITY_MOAT_NPC == m_pInfo->usType))
		{
			CMyPos posNpc;
			posNpc.x = (int)m_pInfo->usCellX;
			posNpc.y = (int)m_pInfo->usCellY;
			pPlayer->SetPos(posNpc);
			NpcTypeInfo* pInfo = RoleDataQuery()->GetNpcTypeInfo(m_pInfo->usLook/10);
			MYASSERT(pInfo);
			if(pInfo)
			{
				pPlayer->SetDir(m_pInfo->usLook%10);
				if(_stricmp(pInfo->szNpcName, "NULL") != 0)
					pPlayer->SetName(pInfo->szNpcName);
				pPlayer->m_objEffect.Add(pInfo->szEffectIndex,false,0,pPlayer->GetLook());
			}
			if(m_StrPacker.GetStrAmount() > 0)
			{
				char szName[64];
				m_StrPacker.GetString(0, szName, 16);
				pPlayer->SetName(szName);
				if(m_pInfo->usType == 47 || m_pInfo->usType == 48)
				{
					m_StrPacker.GetString(1, szName, 16);
					pPlayer->SetData1404(szName);
					if(m_pInfo->dwData != 0)
					{
						m_StrPacker.GetString(2, szName, 16);
						pPlayer->SetData13F4(szName);
					}
					else
						pPlayer->SetData13F4("");
				}
			}
		}
		g_objPlayerSet.AddPlayer(pPlayer);
	}
	int nIDType = CRole::GetIDType(m_pInfo->id);
	if((nIDType == _PLAYER_ID_SYSNPC || nIDType == _PLAYER_ID_DYNNPC) && pPlayer)
	{
		NpcTypeInfo* pInfo = RoleDataQuery()->GetNpcTypeInfo(m_pInfo->usLook/10);
		if(pInfo)
		{
			pPlayer->SetZoomPercent(pInfo->nZoomPercent);
			if(_stricmp(pInfo->szNpcName, "NULL") != 0)
				pPlayer->SetNpcTitle(pInfo->szNpcTitle);
		}
	}

	if(m_pInfo->usType == 127 && m_StrPacker.GetStrAmount() >= 4)
	{
		FEATUREHUB_ADVERT info;
		info.idRole	=0;
		info.nData4	=-1;
		info.dwTime	=0;
		char szTemp[256]	="";
		m_StrPacker.GetString(0, szTemp, 255);
		info.str28	=szTemp;
		memset(szTemp, 0, sizeof(szTemp));
		m_StrPacker.GetString(1, szTemp, 255);
		int nState	=atoi(szTemp);
		memset(szTemp, 0, sizeof(szTemp));
		m_StrPacker.GetString(2, szTemp, 255);
		info.str18	=szTemp;
		memset(szTemp, 0, sizeof(szTemp));
		m_StrPacker.GetString(3, szTemp, 255);
		info.str8	=szTemp;
		if(nState != 2)
			info.str8	=GameDataSetQuery()->GetStr(161617);
		else
			info.str8	=szTemp;
		info.idRole	=m_pInfo->id;
		FeatureHubQuery()->AddAdvert(&info);
	}
}

BOOL CMsgNpcInfo::Create(CMyPos posNpc, int nLook)
{
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_NPCINFO;
	
	m_pInfo->usLook = nLook;
	m_pInfo->usCellX = posNpc.x;
	m_pInfo->usCellY = posNpc.y;
	return true;
}
