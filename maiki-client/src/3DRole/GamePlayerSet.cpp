#pragma warning(disable:4786)
#include "player.h"
#include "GamePlayerSet.h"
#include "3DGameMap.h"
#include "Hero.h"
#include "AllMsg.h"
#include "3DRoleData.h"
#include "BoothMask.h"
#include <new>
#include "Instruct.h"
#include "MonsterFace.h"
#include "FeatureHub.h"
CGamePlayerSet	g_objPlayerSet;
const DWORD CREATE_3DROLE_INTERVAL = 300;

CGamePlayerSet::CGamePlayerSet()
{
	this->Init();
	m_dwTimeFor3DRole = ::TimeGet();
	m_idWhiteSyn = m_idBlackSyn = ID_NONE;
	m_pFaceEffectWhite = ::Game3DEffectCreate(NULL);
	m_pFaceEffectBlack = ::Game3DEffectCreate(NULL);
}

CGamePlayerSet::~CGamePlayerSet()
{
	this->Destroy();
	this->DestroySyndicateInfo();
	if(m_pFaceEffectWhite)
		m_pFaceEffectWhite->Release();
	m_pFaceEffectWhite = NULL;
	if(m_pFaceEffectBlack)
		m_pFaceEffectBlack->Release();
	m_pFaceEffectBlack = NULL;
}

void CGamePlayerSet::DestroySyndicateInfo()
{
	int nAmount = m_setSyndicateInfo.size();
	for(int i = nAmount-1; i >= 0; i --)
	{
		InfoSyndicate* pInfo = m_setSyndicateInfo[i];
		SAFE_DELETE(pInfo);
	}
	m_setSyndicateInfo.clear();
}
void CGamePlayerSet::Init(void)
{
	m_dequePlayer.clear();
	m_pFocusPlayer	=NULL;
}

void CGamePlayerSet::Destroy(void)
{
	this->DelAllPlayer();

	m_pFocusPlayer	=NULL;
}

BOOL CGamePlayerSet::AddPlayer(CPlayer* pPlayer)
{
	if (!CPlayer::IsValidPt(pPlayer))
		return false;

	if (this->GetPlayer(pPlayer->GetID()))
		return false;
	switch(pPlayer->GetRoleType())
	{
	case _ROLE_BOOTH_NPC:
	case 34:
		{
			CMyPos posNpc;
			pPlayer->GetPos(posNpc);
			int nDir = pPlayer->GetDir()%8;
			for(int i = 0; i < 5; i ++)
			{
				CMyPos posMask;
				posMask.x = posNpc.x + BoothMaskOffset[nDir][i][0];
				posMask.y = posNpc.y + BoothMaskOffset[nDir][i][1];
				g_objGameMap.SetGroundMask(posMask.x, posMask.y, 1);
			}
		}
		m_dequePlayer.push_back(pPlayer);
		g_objGameMap.AddInteractiveObj(pPlayer);
		return true;
	default:
		{
			if(pPlayer->IsNpc())
			{
				this->SetNpcMask(pPlayer, 1);
			}
			else if(pPlayer->IsPlayer())
			{
				pPlayer->m_byB8C[1] = 0;
				pPlayer->m_byB8C[0] = 0;
				pPlayer->AddDataDC(g_objHero.GetPlayerRelation(pPlayer));
			}
		}
		break;
	}
	if(pPlayer->IsMonster() && !pPlayer->IsGuard())
		g_objHero.m_bData5284 = 1;
	m_dequePlayer.push_back(pPlayer);
	g_objGameMap.AddInteractiveObj(pPlayer);

	return true;
}

void CGamePlayerSet::SetNpcMask(CPlayer* pPlayer, BYTE ucMask)
{
	if(!pPlayer)
		return;
	if(!pPlayer->IsNpc())
		return;

	NpcTypeInfo* pInfo = RoleDataQuery()->GetNpcTypeInfo(pPlayer->GetLook()/10);
	if(pInfo)
	{
		const int _DELTA_X[8]={0,-1,-1,-1,0,1,1,1};
		const int _DELTA_Y[8]={1,1,0,-1,-1,-1,0,1};
		int nDirFront = (pPlayer->GetDir()+8)%8;
		int nDirBack = (nDirFront+4+8)%8;
		int nDirLeft = (nDirFront-2+8)%8;
		int nDirRight = (nDirFront+2+8)%8;
		CMyPos posOrg, posFront, posBack, posLeft, posRight;
		pPlayer->GetPos(posOrg);
		posFront.x = posOrg.x + _DELTA_X[nDirFront] * pInfo->nFront;
		posFront.y = posOrg.y + _DELTA_Y[nDirFront] * pInfo->nFront;

		posBack.x = posOrg.x + _DELTA_X[nDirBack] * pInfo->nBack;
		posBack.y = posOrg.y + _DELTA_Y[nDirBack] * pInfo->nBack;

		posLeft.x = posOrg.x + _DELTA_X[nDirLeft] * pInfo->nLeft;
		posLeft.y = posOrg.y + _DELTA_Y[nDirLeft] * pInfo->nLeft;

		posRight.x = posOrg.x + _DELTA_X[nDirRight] * pInfo->nRight;
		posRight.y = posOrg.y + _DELTA_Y[nDirRight] * pInfo->nRight;

		int nMinX = __min(__min(posFront.x, posBack.x), __min(posLeft.x, posRight.x));
		int nMinY = __min(__min(posFront.y, posBack.y), __min(posLeft.y, posRight.y));

		int nMaxX = __max(__max(posFront.x, posBack.x), __max(posLeft.x, posRight.x));
		int nMaxY = __max(__max(posFront.y, posBack.y), __max(posLeft.y, posRight.y));
		for(int i = nMinY; i <= nMaxY; i ++)
		{
			for(int j = nMinX; j <= nMaxX; j ++)
			{
				g_objGameMap.SetGroundMask(j, i, ucMask);
			}
		}
	}
}

BOOL CGamePlayerSet::DelPlayer(OBJID id, BOOL bDelObj)
{
	int nPlayerAmount	=m_dequePlayer.size();

	CPlayer* pMyPlayer = this->GetPlayer(id);
	if(pMyPlayer && pMyPlayer->IsMyPet())
	{
		g_objHero.DelPet(id);
	}

	for (int i=nPlayerAmount-1; i>=0; i--)
	{
		CPlayer* pPlayer = m_dequePlayer[i];
		if(CPlayer::IsValidPt(pPlayer) && id == pPlayer->GetID())
		{
			if (m_pFocusPlayer == pPlayer)
				m_pFocusPlayer = NULL;

			if(pPlayer->GetRoleType() == _ROLE_BOOTH_NPC || pPlayer->GetRoleType() == 34)
			{
				CMyPos posNpc;
				pPlayer->GetPos(posNpc);
				for(int i = 0; i < 5; i ++)
				{
					CMyPos posMask;
					int nDir = pPlayer->GetDir()%8;
					posMask.x = posNpc.x + BoothMaskOffset[nDir][i][0];
					posMask.y = posNpc.y + BoothMaskOffset[nDir][i][1];
					if(g_objGameMap.GetCell(posMask.x, posMask.y))
						g_objGameMap.SetGroundMask(posMask.x, posMask.y, 0);
				}

				{
					if (0 == strcmp(pPlayer->GetName(), g_objHero.GetName()))
						g_objHero.SetCryOut("", -1);
					CPlayer* pOwner = this->GetPlayer(pPlayer->GetName());
					if (pOwner)
					{
						pOwner->SetCryOut("", -1);
					}
				}
			}
			else
			{
				this->SetNpcMask(pPlayer, 0);
			}
			if(pPlayer->IsMonster() && !pPlayer->IsGuard())
				g_objHero.m_bData5284 = 1;
			if (bDelObj)
			{
				g_objGameMap.DelInteractiveObj(pPlayer);
				if(pPlayer->GetViewType() == _ROLE_VIEW_TERRAIN)
					g_objGameMap.DeleteTerrainNpc(pPlayer->GetID());
				SAFE_DELETE (pPlayer);
			}

			m_dequePlayer.erase(m_dequePlayer.begin()+i);
			return true;
		}
	}

	return false;
}

static inline BOOL IsKeptRoleType(int nType)
{
	return nType == 35 || nType == 36 || nType == 37 || nType == 38 || nType == 39 || nType == 40 || nType == 41 || nType == 42;
}

void CGamePlayerSet::DelAllPlayer(BOOL bExcludeMyPet)
{
	int nPlayerAmount	=m_dequePlayer.size();
	if(bExcludeMyPet)
	{
		for (int i=nPlayerAmount-1; i>=0; i--)
		{
			CPlayer* pPlayer = m_dequePlayer[i];
			if (!CPlayer::IsValidPt(pPlayer))
			{
				g_objGameMap.DelInteractiveObj(pPlayer);
				m_dequePlayer.erase(m_dequePlayer.begin()+i);
			}
			else if(!pPlayer->IsMyPet() && !IsKeptRoleType(pPlayer->GetRoleType()))
			{
				g_objGameMap.DelInteractiveObj(pPlayer);
				SAFE_DELETE (pPlayer);
				m_dequePlayer.erase(m_dequePlayer.begin()+i);
			}
		}
	}
	else
	{
		for (int i=nPlayerAmount-1; i>=0; i--)
		{
			CPlayer* pPlayer = m_dequePlayer[i];
			if (CPlayer::IsValidPt(pPlayer))
			{
				if(!IsKeptRoleType(pPlayer->GetRoleType()))
				{
					g_objGameMap.DelInteractiveObj(pPlayer);
					SAFE_DELETE (pPlayer);
					m_dequePlayer.erase(m_dequePlayer.begin()+i);
				}
			}
			else
			{
				g_objGameMap.DelInteractiveObj(pPlayer);
				m_dequePlayer.erase(m_dequePlayer.begin()+i);
			}
		}
	}
	m_pFocusPlayer = NULL;
	g_objHero.QueryMonsterFace()->HideAllFace();
}

CPlayer* CGamePlayerSet::GetPlayerByIndex(DWORD dwIndex) const
{
	if(dwIndex >= m_dequePlayer.size())
		return NULL;

	return m_dequePlayer[dwIndex];
}

CPlayer* CGamePlayerSet::GetPlayer	(const char* pszName) const
{
	if (!pszName)
		return NULL;

	int nPlayerAmount	=m_dequePlayer.size();
	for (int i=nPlayerAmount-1; i>=0; i--)
	{
		CPlayer* pPlayer = m_dequePlayer[i];
		if (!CPlayer::IsValidPt(pPlayer))
			continue;

		if (pPlayer->IsPlayer() &&
				0 == strcmp(pPlayer->GetName(), pszName))
		{
			return pPlayer;
		}
	}

	return NULL;
}

CPlayer* CGamePlayerSet::GetPlayer	(OBJID id, BOOL bIncludeSelf) const
{
	if (!id)
		return NULL;
	if(bIncludeSelf && g_objHero.GetID() == id)
		return &g_objHero;
	int nPlayerAmount	=m_dequePlayer.size();
	for (int i=nPlayerAmount-1; i>=0; i--)
	{
		CPlayer* pPlayer	=m_dequePlayer[i];
		if (!CPlayer::IsValidPt(pPlayer))
			continue;

		if(id == pPlayer->GetID())
			return pPlayer;
	}

	return NULL;
}

CPlayer* CGamePlayerSet::GetPlayer	(int nMapX, int nMapY, int nRoleType) const
{
	int nPlayerAmount	=m_dequePlayer.size();
	for (int i=nPlayerAmount-1; i>=0; i--)
	{
		CPlayer* pPlayer	=m_dequePlayer[i];
		if (!CPlayer::IsValidPt(pPlayer))
			continue;

		CMyPos posPlayer;
		pPlayer->GetPos(posPlayer);

		if(nMapX == posPlayer.x && nMapY == posPlayer.y)
		{
			if(nRoleType == _ROLE_NPC_NONE)
				return pPlayer;
			else if(pPlayer->GetRoleType() == nRoleType)
				return pPlayer;
		}
	}

	return NULL;
}

CPlayer* CGamePlayerSet::GetFocusPlayer(DWORD dwFlag )
{
	if (CPlayer::IsValidPt(m_pFocusPlayer))
	{
		if (g_objHero.QueryInstruct()->TestFlag(4) && !g_objHero.QueryInstruct()->TestPlayer(m_pFocusPlayer, 0))
			return NULL;
		if (g_objHero.QueryInstruct()->TestFlag(8) && !g_objHero.QueryInstruct()->TestPlayer(m_pFocusPlayer, 1))
			return NULL;
	}
	if (PLAYER_NORMAL == dwFlag)
	{
		if (CPlayer::IsValidPt(m_pFocusPlayer))
			return m_pFocusPlayer;
		else
		{
			m_pFocusPlayer = NULL;
			return NULL;
		}
	}

	CPlayer* pFocusPlayer = NULL;
	if ((dwFlag&PLAYER_INCLUDESELF) && g_objHero.IsMouseFocus())
		pFocusPlayer = &g_objHero;

	int iPlayerAmount = this->GetPlayerAmount();
	for(int i=iPlayerAmount-1; i>=0; i--)
	{
		CPlayer* pPlayer = m_dequePlayer[i];
		if (!CPlayer::IsValidPt(pPlayer))
			continue;
		if (pPlayer->GetID() == MOUSE_PLAYER_ID)
			continue;
		if (pPlayer->IsDead())
		{
			BOOL bCanDead = false;
			if (dwFlag&PLAYER_INCLUDEDEAD)
				bCanDead = true;
			if (dwFlag&PLAYER_INCLUDEDEADMONSTER)
				bCanDead = true;
			if (dwFlag&PLAYER_DEADONLY)
				bCanDead = true;
			if (!bCanDead)
				continue;
		}
		if(dwFlag&PLAYER_DEADONLY)
			if(!pPlayer->IsDead())
				continue;
		if (pPlayer->IsMouseFocus())
		{
			if(pPlayer->IsHypersensitive())
			{
				m_pFocusPlayer = pPlayer;
				return pPlayer;
			}
			if (pFocusPlayer)
			{
				CMyPos posFocusPlayer;
				pFocusPlayer->GetPos(posFocusPlayer);

				CMyPos posPlayer;
				pPlayer->GetPos(posPlayer);

				if ((posPlayer.x+posPlayer.y >= posFocusPlayer.x+posFocusPlayer.y) ||
					(g_objHero.GetPkMode() == PKMODE_ARRESTMENT && !pFocusPlayer->IsBaddy() && pPlayer->IsBaddy()))
				{
					if (dwFlag&PLAYER_MONSTERPRI)
					{
						if (pFocusPlayer->IsNpc())
						{
							if (pPlayer->IsNpc())
								pFocusPlayer = pPlayer;
						}
						else
						{
							if (pPlayer->IsNpc())
								pFocusPlayer = pPlayer;
							else
							{
								if (g_objHero.GetFriend(pFocusPlayer->GetID(), 0)
										|| g_objHero.GetTeamMemberInfoByID(pFocusPlayer->GetID())
										|| g_objHero.GetSydicateID() == pFocusPlayer->GetSydicateID())
								{
									pFocusPlayer = pPlayer;
								}
								else
								{
									if (g_objHero.GetFriend(pFocusPlayer->GetID(), 0)
											|| g_objHero.GetTeamMemberInfoByID(pFocusPlayer->GetID())
											|| g_objHero.GetSydicateID() == pFocusPlayer->GetSydicateID())
									{
									}
									else
										pFocusPlayer = pPlayer;
								}
							}
						}
					}
					else if (dwFlag&PLAYER_PLAYERPRI)
					{
						if (!pFocusPlayer->IsNpc())
						{
							if (!pPlayer->IsNpc())
								pFocusPlayer = pPlayer;
						}
						else
						{
							pFocusPlayer = pPlayer;
						}
					}
					else
					{
						pFocusPlayer = pPlayer;
					}
				}
			}
			else
				pFocusPlayer = pPlayer;
		}
	}

	return pFocusPlayer;
}

void CGamePlayerSet::ShowX(void)
{
}

void CGamePlayerSet::ProcessManager(int nHeroX, int nHeroY)
{
	g_objHero.m_objCombatRegion.Process(nHeroX, nHeroY);
	int iPlayerAmount = this->GetPlayerAmount();
	for(int i=iPlayerAmount-1; i>=0; i--)
	{
		CPlayer* pPlayer	=m_dequePlayer[i];
		if (CPlayer::IsValidPt(pPlayer) && pPlayer && !pPlayer->IsMyPet() && !IsKeptRoleType(pPlayer->GetRoleType())
				&& pPlayer->GetID() != MOUSE_PLAYER_ID)
		{
			if (nHeroX > 0 && nHeroY > 0)
			{
				int nPosX=0, nPosY=0;
				CMyPos posHero, posPlayer;
				posHero.x = nHeroX;
				posHero.y = nHeroY;
				pPlayer->GetPos(posPlayer);

				if(g_objGameMap.Outof9Block(posHero, posPlayer))
				{
					if (m_pFocusPlayer == pPlayer)
						m_pFocusPlayer = NULL;
					if (pPlayer->IsNpc())
						this->SetNpcMask(pPlayer, 0);
					if (pPlayer->GetViewType() == _ROLE_VIEW_TERRAIN)
						g_objGameMap.DeleteTerrainNpc(pPlayer->GetID());
					if (pPlayer->GetRoleType() == 0x7F)
						FeatureHubQuery()->DelAdvert(pPlayer->GetID());

					m_dequePlayer.erase(m_dequePlayer.begin()+i);
					g_objGameMap.DelInteractiveObj(pPlayer);
					SAFE_DELETE(pPlayer);
				}
			}
		}
	}
}

void CGamePlayerSet::Process(int nHeroX, int nHeroY)
{
	m_pFocusPlayer	=NULL;
	DWORD dwDistance = 999;

	int iPlayerAmount = this->GetPlayerAmount();
	for(int i=iPlayerAmount-1; i>=0; i--)
	{
		CPlayer* pPlayer	=m_dequePlayer[i];
		if (CPlayer::IsValidPt(pPlayer))
		{
			if (!pPlayer->IsDead() && pPlayer->IsMouseFocus())
			{
				if(pPlayer->IsHypersensitive())
				{
					m_pFocusPlayer = pPlayer;
					break;
				}
				if (m_pFocusPlayer)
				{
					CMyPos posFocusPlayer;
					m_pFocusPlayer->GetPos(posFocusPlayer);

					CMyPos posPlayer;
					pPlayer->GetPos(posPlayer);

					if (posPlayer.x+posPlayer.y >= posFocusPlayer.x+posFocusPlayer.y)
						m_pFocusPlayer = pPlayer;
				}
				else
					m_pFocusPlayer = pPlayer;
			}

		}
		else
		{
			if (m_pFocusPlayer == pPlayer)
				m_pFocusPlayer = NULL;

			g_objGameMap.DelInteractiveObj(pPlayer);
			m_dequePlayer.erase(m_dequePlayer.begin()+i);
		}
	}
	m_pFaceEffectWhite->Process();
	m_pFaceEffectBlack->Process();
	static DWORD s_dwTimeProcessManager = ::TimeGet();
	static int s_nLastHeroX = 0, s_nLastHeroY = 0;
	if (s_nLastHeroX != nHeroX || s_nLastHeroY != nHeroY)
	{
		s_dwTimeProcessManager = ::TimeGet();
		s_nLastHeroX = nHeroX;
		s_nLastHeroY = nHeroY;
	}
	if(::TimeGet() - s_dwTimeProcessManager > 60000)
	{
		s_dwTimeProcessManager = ::TimeGet();
		this->ProcessManager(nHeroX, nHeroY);
	}
}
BOOL	CGamePlayerSet::AddSyndicate(OBJID idSyndaicate,OBJID idTopSyndaicate, char* pszName,char* pszLeaderName,DWORD dwStatus)
{
	if (idSyndaicate == ID_NONE)
		return FALSE;

	int nAmount = m_setSyndicateInfo.size();
	for(int i=0;i<nAmount;i++)
	{
		InfoSyndicate* pInfo = m_setSyndicateInfo[i];
		if(pInfo && pInfo->idSyndicate == idSyndaicate)
			return FALSE;
	}
	const OBJID idStrNone = 100021;
	InfoSyndicate* pInfoSyndicate = new InfoSyndicate;
	pInfoSyndicate->idSyndicate = idSyndaicate;
	pInfoSyndicate->idTopSyndicate = idTopSyndaicate;
	strcpy(pInfoSyndicate->szSyndicateName,pszName);
	strcpy(pInfoSyndicate->szSyndicateLeaderName,pszLeaderName);
	pInfoSyndicate->dwStatus = dwStatus;

	m_setSyndicateInfo.push_back(pInfoSyndicate);
	return TRUE;
}

char*	CGamePlayerSet::GetSyndicateLeaderName(OBJID idSyndaicate)
{
	const OBJID idStrNone = 100021;
	static InfoSyndicate infoNoSyndicate = {ID_NONE,ID_NONE, "NONE","NONE",SYNDICATE_NORMAL};
	strncpy(infoNoSyndicate.szSyndicateLeaderName, GameDataSetQuery()->GetStr(idStrNone), 15);
	if(idSyndaicate == ID_NONE)
		return infoNoSyndicate.szSyndicateLeaderName;

	int nAmount = m_setSyndicateInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		InfoSyndicate* pInfo = m_setSyndicateInfo[i];
		if(pInfo && pInfo->idSyndicate == idSyndaicate)
			return pInfo->szSyndicateLeaderName;
	}
	return "";
}
char* CGamePlayerSet::GetSyndicateName(OBJID idSyndaicate)
{
	const OBJID idStrNone = 100021;
	static InfoSyndicate infoNoSyndicate = {ID_NONE,ID_NONE, "NONE","NONE",SYNDICATE_NORMAL};
	strncpy(infoNoSyndicate.szSyndicateName, GameDataSetQuery()->GetStr(idStrNone), 15);
	if(idSyndaicate == ID_NONE)
		return infoNoSyndicate.szSyndicateName;

	int nAmount = m_setSyndicateInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		InfoSyndicate* pInfo = m_setSyndicateInfo[i];
		if(pInfo && pInfo->idSyndicate == idSyndaicate)
			return pInfo->szSyndicateName;
	}

	CMsgSyndicate msg;
	if(msg.Create(QUERY_SYN_NAME, idSyndaicate))
		msg.Send();

	InfoSyndicate* pInfo = new (std::nothrow) InfoSyndicate;
	MYASSERT(pInfo);
	pInfo->idSyndicate = idSyndaicate;
	pInfo->idTopSyndicate = idSyndaicate;
	strcpy(pInfo->szSyndicateName, "");
	strcpy(pInfo->szSyndicateLeaderName, "");
	pInfo->dwStatus	= SYNDICATE_NORMAL;
	m_setSyndicateInfo.push_back(pInfo);
	return pInfo->szSyndicateName;
}
void CGamePlayerSet::SetSyndicateName(OBJID idSyndaicate, char* pszName, char* pszLeaderName)
{
	if(!pszName || !pszLeaderName)
		return;

	int nAmount = m_setSyndicateInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		InfoSyndicate* pInfo = m_setSyndicateInfo[i];
		if(pInfo && pInfo->idSyndicate == idSyndaicate)
		{
			strcpy(pInfo->szSyndicateName, pszName);
			strcpy(pInfo->szSyndicateLeaderName, pszLeaderName);
			return;
		}
	}

	return;
}
void  CGamePlayerSet::SetSyndicateStatus(OBJID idSyndaicate, DWORD dwStatus)
{
	CGamePlayerSet::GetSyndicateName(idSyndaicate);
	int nAmount = m_setSyndicateInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		InfoSyndicate* pInfo = m_setSyndicateInfo[i];
		if(pInfo && pInfo->idSyndicate == idSyndaicate)
		{
			pInfo->dwStatus = dwStatus;
			return;
		}
	}
}
void CGamePlayerSet::ClearAllSyndicateStatus()
{
	int nAmount = m_setSyndicateInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		InfoSyndicate* pInfo = m_setSyndicateInfo[i];
		if(pInfo)
		{
			pInfo->dwStatus = SYNDICATE_NORMAL;
		}
	}
}
DWORD	CGamePlayerSet::GetSyndicateStatus(OBJID idSyndaicate)
{
	int nAmount = m_setSyndicateInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		InfoSyndicate* pInfo = m_setSyndicateInfo[i];
		if(pInfo && pInfo->idSyndicate == idSyndaicate)
		{
			return pInfo->dwStatus;
		}
	}
	return SYNDICATE_NORMAL;
}
void	CGamePlayerSet::SetWhiteSynId(OBJID idWhiteSyn)
{
	m_idWhiteSyn = idWhiteSyn;
	m_pFaceEffectWhite->Clear();
	m_pFaceEffectWhite->Add("White_Frame");
}
void	CGamePlayerSet::SetBlackSynId(OBJID idBlackSyn)
{
	m_idBlackSyn = idBlackSyn;
	m_pFaceEffectBlack->Clear();
	m_pFaceEffectBlack->Add("Black_Frame");
}
void	CGamePlayerSet::DestroySyndicate(OBJID idSyndicate)
{
	if(g_objHero.GetSydicateID() == idSyndicate)
	{
		g_objHero.SetSyndicateAnnounce("");
		g_objHero.SetSyndicateFund(0);
		g_objHero.SetSyndicateEmoney(0);
		g_objHero.SetSyndicateLeaderName("");
		g_objHero.SetSyndicatePopulation(0);
		g_objHero.SetSyndicateProffer(0);
		g_objHero.SetSyndicateRank(RANK_NONE);
		g_objHero.SetSyndicateID(ID_NONE);
	}

	int nAmount = this->GetPlayerAmount();
	for(int i = 0; i < nAmount; i ++)
	{
		CPlayer* pPlayer = this->GetPlayerByIndex(i);
		if(pPlayer && pPlayer->GetSydicateID() == idSyndicate)
		{
			pPlayer->SetSyndicateID(ID_NONE);
			pPlayer->SetSyndicateFund(0);
			pPlayer->SetSyndicateEmoney(0);
			pPlayer->SetSyndicateLeaderName("");
			pPlayer->SetSyndicatePopulation(0);
			pPlayer->SetSyndicateProffer(0);
			pPlayer->SetSyndicateRank(ID_NONE);
		}
	}

	nAmount  = m_setSyndicateInfo.size();
	for(int i =nAmount-1 ;i>=0;i--)
	{
		InfoSyndicate* pInfo =  m_setSyndicateInfo[i];
		if (pInfo && pInfo->idSyndicate == idSyndicate)
		{
			SAFE_DELETE(pInfo);
			m_setSyndicateInfo.erase(m_setSyndicateInfo.begin() + i);
		}
	}
	::PostCmd(CMD_FLASH_SYNALLY);
}

void CGamePlayerSet::SetMantle(OBJID idSyndicate, OBJID idMantle)
{
	int nAmount = this->GetPlayerAmount();
	for(int i = 0; i < nAmount; i ++)
	{
		CPlayer* pPlayer = this->GetPlayerByIndex(i);
		if(pPlayer && pPlayer->GetSydicateID() == idSyndicate)
			pPlayer->SetMantle(idMantle);
	}
	if(g_objHero.GetSydicateID() == idSyndicate)
		g_objHero.SetMantle(idMantle);
}

int CGamePlayerSet::GetMaxMonsterLevel()
{
	int nLevel = -1;
	for(int i = this->GetPlayerAmount() - 1; i >= 0; i --)
	{
		CPlayer* pPlayer = m_dequePlayer[i];
		if(CPlayer::IsValidPt(pPlayer) && pPlayer->IsMonster() && !pPlayer->IsGuard())
		{
			int nLev = (int)pPlayer->GetLev();
			if(nLev > nLevel)
				nLevel = nLev;
		}
	}
	return nLevel;
}
