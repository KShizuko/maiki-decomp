#include "MsgNpcInfoEX.h"
#include "GamePlayerset.h"
#include "Player.h"
#include "3DRoleData.h"
#include "3DGameMap.h"
CMsgNpcInfoEX::CMsgNpcInfoEX()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szName, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgNpcInfoEX::~CMsgNpcInfoEX()
{
}
BOOL CMsgNpcInfoEX::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_NPCINFOEX != this->GetType())
		return false;
	return true;
}
void CMsgNpcInfoEX::Process(void* pInfo)
{
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->id);
	if(pPlayer)
	{
		g_objPlayerSet.DelPlayer(m_pInfo->id);
		pPlayer = NULL;
	}
	if(!pPlayer)
	{
		switch(m_pInfo->usType)
		{
		case _ROLE_FURNITURE_NPC:
		case _ROLE_CITY_GATE_NPC:
		case _ROLE_CITY_WALL_NPC:
		case _ROLE_CITY_MOAT_NPC:
			{
				pPlayer	=new CPlayer;
				MYASSERT (pPlayer);
				pPlayer->SetID(m_pInfo->id);
				CMyPos posNpc;
				posNpc.x = (int)m_pInfo->usCellX;
				posNpc.y = (int)m_pInfo->usCellY;
				pPlayer->SetPos(posNpc);
				TerrainNpcTypeInfo* pInfo = RoleDataQuery()->GetTerrainNpcInfo(m_pInfo->usLook/10);
				pPlayer->Create(m_pInfo->usLook, _ROLE_VIEW_TERRAIN, m_pInfo->id, posNpc);
				MYASSERT(pInfo);
				if(m_pInfo->usType == _ROLE_CITY_GATE_NPC)
					pPlayer->SetAddSize(2);
				pPlayer->SetDir(m_pInfo->usLook%10);
				if(_stricmp(pInfo->szNpcName, "NULL") != 0)
					pPlayer->SetName(pInfo->szNpcName);
				pPlayer->SetRoleType(m_pInfo->usType);
				if(_stricmp(pInfo->szNpcName, "NULL") != 0)
				{
					if(m_StrPacker.GetStrAmount() > 0)
					{
						char szName[64];
						m_StrPacker.GetString(0, szName, 16);
						pPlayer->SetName(szName);
					}
				}
				g_objPlayerSet.AddPlayer(pPlayer);
				pPlayer->SetMaxLife(m_pInfo->dwMaxLife);
				pPlayer->SetData(CPlayer::_PLAYER_LIFE, m_pInfo->dwLife);
			}
			break;
		case _ROLE_SYNFLAG_NPC:
		case 124:
			{
				pPlayer	=new CPlayer;
				MYASSERT (pPlayer);
				pPlayer->SetID(m_pInfo->id);
				pPlayer->SetName("");
				pPlayer->SetLev(m_pInfo->usLevel);
				pPlayer->Create(m_pInfo->usLook, _ROLE_VIEW_SYNSTONE);
				pPlayer->SetRoleType(m_pInfo->usType);
				CMyPos posNpc;
				posNpc.x = (int)m_pInfo->usCellX;
				posNpc.y = (int)m_pInfo->usCellY;
				pPlayer->SetPos(posNpc);
				g_objPlayerSet.AddPlayer(pPlayer);
				pPlayer->SetMaxLife(m_pInfo->dwMaxLife);
				pPlayer->SetLife(m_pInfo->dwLife);
				pPlayer->SetData(CPlayer::_PLAYER_LIFE, m_pInfo->dwLife);
				NpcTypeInfo* pInfo = RoleDataQuery()->GetNpcTypeInfo(m_pInfo->usLook/10);
				if(!pInfo) {
					MYASSERT(pInfo);
					break;
				}
				if(_stricmp(pInfo->szNpcName, "NULL") != 0)
					pPlayer->SetName(pInfo->szNpcName);
				if(_stricmp(pInfo->szNpcName, "NULL") != 0)
				{
					if(m_StrPacker.GetStrAmount() > 0)
					{
						char szName[64] = "";
						m_StrPacker.GetString(0, szName, 64);
						pPlayer->SetName(szName);
					}
				}
				pPlayer->m_objEffect.Add(pInfo->szEffectIndex,false,0,pPlayer->GetLook());
				pPlayer->SetAddSize(7);
				pPlayer->SetZoomPercent(pInfo->nZoomPercent);
			}
			break;
		case _ROLE_BOOTH_NPC:
		case 34:
			{
				pPlayer	=new CPlayer;
				MYASSERT (pPlayer);
				pPlayer->SetID(m_pInfo->id);
				pPlayer->SetName("");
				pPlayer->Create(m_pInfo->usLook, _ROLE_VIEW_BOOTH);
				pPlayer->SetRoleType(m_pInfo->usType);
				CMyPos posNpc;
				posNpc.x = (int)m_pInfo->usCellX;
				posNpc.y = (int)m_pInfo->usCellY;
				pPlayer->SetPos(posNpc);
				NpcTypeInfo* pInfo = RoleDataQuery()->GetNpcTypeInfo(m_pInfo->usLook/10);
				MYASSERT(pInfo);
				if(_stricmp(pInfo->szNpcName, "NULL") != 0)
					pPlayer->SetName(pInfo->szNpcName);
				pPlayer->m_objEffect.Add(pInfo->szEffectIndex,false,0,pPlayer->GetLook());
				if(_stricmp(pInfo->szNpcName, "NULL") != 0)
				{
					if(m_StrPacker.GetStrAmount() > 0)
					{
						char szName[64];
						m_StrPacker.GetString(0, szName, 16);
						pPlayer->SetName(szName);
					}
				}
				g_objPlayerSet.AddPlayer(pPlayer);
			}
			break;
		case _ROLE_WEAPONGOAL_NPC:
		case _ROLE_MAGICGOAL_NPC:
		case _ROLE_BOWGOAL_NPC:
			{
				pPlayer	=new CPlayer;
				MYASSERT (pPlayer);
				pPlayer->SetID(m_pInfo->id);
				pPlayer->SetName("");
				pPlayer->Create(m_pInfo->usLook, _ROLE_VIEW_TARGET);
				pPlayer->SetRoleType(m_pInfo->usType);
				pPlayer->SetLev(m_pInfo->usLevel);
				CMyPos posNpc;
				posNpc.x = (int)m_pInfo->usCellX;
				posNpc.y = (int)m_pInfo->usCellY;
				pPlayer->SetPos(posNpc);
				NpcTypeInfo* pInfo = RoleDataQuery()->GetNpcTypeInfo(m_pInfo->usLook/10);
				MYASSERT(pInfo);
				if(_stricmp(pInfo->szNpcName, "NULL") != 0)
					pPlayer->SetName(pInfo->szNpcName);
				pPlayer->m_objEffect.Add(pInfo->szEffectIndex,false,0,pPlayer->GetLook());
				if(_stricmp(pInfo->szNpcName, "NULL") != 0)
				{
					if(m_StrPacker.GetStrAmount() > 0)
					{
						char szName[64];
						m_StrPacker.GetString(0, szName, 16);
						pPlayer->SetName(szName);
					}
				}
				g_objPlayerSet.AddPlayer(pPlayer);
				pPlayer->SetMaxLife(m_pInfo->dwMaxLife);
				pPlayer->SetData(CPlayer::_PLAYER_LIFE, m_pInfo->dwLife);
			}
			break;
		default:
			{
				pPlayer	=new CPlayer;
				MYASSERT (pPlayer);
				pPlayer->SetID(m_pInfo->id);
				pPlayer->SetName("");
				pPlayer->Create(m_pInfo->usLook, _ROLE_VIEW_TASKNPC);
				pPlayer->SetRoleType(m_pInfo->usType);
				pPlayer->SetLev(m_pInfo->usLevel);
				CMyPos posNpc;
				posNpc.x = (int)m_pInfo->usCellX;
				posNpc.y = (int)m_pInfo->usCellY;
				pPlayer->SetPos(posNpc);
				NpcTypeInfo* pInfo = RoleDataQuery()->GetNpcTypeInfo(m_pInfo->usLook/10);
				MYASSERT(pInfo);
				if(_stricmp(pInfo->szNpcName, "NULL") != 0)
					pPlayer->SetName(pInfo->szNpcName);
				pPlayer->m_objEffect.Add(pInfo->szEffectIndex,false,0,pPlayer->GetLook());
				if(_stricmp(pInfo->szNpcName, "NULL") != 0)
				{
					if(m_StrPacker.GetStrAmount() > 0)
					{
						char szName[64];
						m_StrPacker.GetString(0, szName, 16);
						pPlayer->SetName(szName);
					}
				}
				g_objPlayerSet.AddPlayer(pPlayer);
				pPlayer->SetMaxLife(m_pInfo->dwMaxLife);
				pPlayer->SetData(CPlayer::_PLAYER_LIFE, m_pInfo->dwLife);
			}
			break;
		}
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
}
