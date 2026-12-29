#include "Team.h"
#include "Player.h"
#include "GamePlayerSet.h"
#include "Hero.h"
#include "gamedataset.h"
#include "3DGameMap.h"
#include "AllMsg.h"
#include "GameDataSetProvisional.h"
#include "3DRoleData.h"
#include "3DRoleDataEx.h"
#include <new>

CTeam::CTeam()
{
	m_setMember.clear();
	this->OpenTeam();
	m_nFocusIndex = 0;
	m_dwTimeBegin = ::TimeGet();
	m_nFocusIndex = -1;
	m_dwDataE4 = 0;
	m_nExp = 0;
	m_nExpHigh = 0;
	m_ucExpShare = 0;
	memset(m_szNamePlayerLastApply, 0, sizeof(m_szNamePlayerLastApply));
}

CTeam::~CTeam()
{
	this->Destroy();
}
void CTeam::Destroy()
{
	m_dwDataE4 = 0;
	m_nExp = 0;
	m_nExpHigh = 0;
	int nAmount = m_setMember.size();
	for(int i = nAmount-1; i >= 0; i --)
	{
		TeamMemberInfo* pInfo = m_setMember[i];
		if(pInfo)
		{
			delete pInfo;
		}
	}
	m_setMember.clear();
	this->ClearApply();
}
int CTeam::FindApply(OBJID id)
{
	DWORD dwAmount = m_setApply.size();
	for(DWORD i = 0; i < dwAmount; i ++)
	{
		OBJID* pId = m_setApply[i];
		if(pId && *pId == id)
			return i+1;
	}
	return 0;
}
void CTeam::ClearApply()
{
	int nAmount = m_setApply.size();
	for(int i = nAmount-1; i >= 0; i --)
	{
		OBJID* pId = m_setApply[i];
		if(pId)
			delete pId;
	}
	m_setApply.clear();
}
void CTeam::AddMember(TeamMemberInfo* pInfo)
{
	if(!pInfo)
		return;

	int nAmount = m_setMember.size();
	for(int i = 0; i < nAmount; i ++)
	{
		TeamMemberInfo* pMyInfo = m_setMember[i];
		if(pMyInfo && (pMyInfo->id == pInfo->id))
		{
				pMyInfo->objExp.LeakDigits();
			*pMyInfo = *pInfo;
			delete pInfo;
			return;
		}
	}

	pInfo->m_dwQueryBegin = ::TimeGet();
	pInfo->ucFlagB4 = 0;
	m_setMember.push_back(pInfo);
}
void CTeam::DelMember(OBJID idMember)
{
	int nAmount = m_setMember.size();
	for(int i = nAmount-1; i >= 0; i --)
	{
		TeamMemberInfo* pInfo = m_setMember[i];
		if(pInfo && (pInfo->id ==idMember))
		{
			delete pInfo;
			m_setMember.erase(m_setMember.begin() + i);
		}
	}
	if(m_ucExpShare)
	{
		for(DWORD j = 0; j < m_setMember.size(); j ++)
		{
			TeamMemberInfo* pInfo = m_setMember[j];
			if(pInfo)
				this->SetMemberExp(pInfo->id, -1);
		}
	}
	if(m_setMember.size() <= 1)
		this->ClearMemberExp();
}
TeamMemberInfo* CTeam::GetMemberInfo(OBJID idMember)
{
	int nAmount = m_setMember.size();
	for(int i = 0; i < nAmount; i++)
	{
		TeamMemberInfo* pInfo = m_setMember[i];
		if(pInfo && (pInfo->id == idMember))
		{
			return pInfo;
		}
	}
	return NULL;
}
TeamMemberInfo* CTeam::GetMemberInfoByIndex(int nIndex)
{
	int nAmount = m_setMember.size();
	if((nIndex >= nAmount) || (nIndex < 0))
	{
		return NULL;
	}
	return m_setMember[nIndex];
}
int CTeam::GetMemberInfoAmount()
{
	return m_setMember.size();
}
BOOL CTeam::SetLastApplyID(OBJID idPlayer, const char* pszName)
{
	m_idPlayerLastApply = idPlayer;
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idPlayer);
	if(!pPlayer)
	{
		if(!pszName || strlen(pszName) == 0)
		{
			memset(m_szNamePlayerLastApply, 0, sizeof(m_szNamePlayerLastApply));
			return false;
		}
		strcpy(m_szNamePlayerLastApply, pszName);
		return true;
	}

	strcpy(m_szNamePlayerLastApply, pPlayer->GetName());
	return true;
}
BOOL CTeam::SwapLeader(OBJID idMember)
{
	int nAmount = m_setMember.size();
	for(int i = 0; i < nAmount; i ++)
	{
		TeamMemberInfo* pInfo = m_setMember[i];
		if(!pInfo || pInfo->id != idMember)
			continue;

		m_setMember.erase(m_setMember.begin() + i);
		TeamMemberInfo* pFirst = m_setMember.empty() ? *(TeamMemberInfo* volatile*)NULL : m_setMember[0];
		if(!pFirst)
			continue;

		char szMsg[256] = "";
		if(pFirst->id == g_objHero.GetID())
			sprintf(szMsg, GameDataSetQuery()->GetStr(61180), pInfo->szName);
		else if(pInfo->id == g_objHero.GetID())
			sprintf(szMsg, GameDataSetQuery()->GetStr(61181), pFirst->szName);
		else
			sprintf(szMsg, GameDataSetQuery()->GetStr(61182), pInfo->szName, pFirst->szName);
		g_objGameMsg.AddMsg(szMsg, 0x7D5, 0xFF0000, 0, 0);

		m_setMember.pop_front();
		m_setMember.push_front(pInfo);
		m_setMember.insert(m_setMember.begin() + i, pFirst);
		return true;
	}
	return false;
}
TeamMemberInfo* CTeam::CreateNewMemberInfo(char* pszName, OBJID id, DWORD dwFace, DWORD dwHp, DWORD dwMaxHp, DWORD dwLook,
										   USHORT usData30, USHORT usData32, DWORD dwData58, const char* pszData34, UCHAR ucNobility)
{
	if(!pszName)
		return NULL;
	if(!pszData34)
		return NULL;

	TeamMemberInfo* pInfo = new (std::nothrow) TeamMemberInfo;
	if(!pInfo)
		return NULL;

	strcpy(pInfo->szName, pszName);
	pInfo->id = id;
	pInfo->dwFace = dwFace;
	pInfo->dwHp = dwHp;
	pInfo->dwMaxHp = dwMaxHp;
	pInfo->dwLook = dwLook;
	pInfo->usData30 = usData30;
	pInfo->usData32 = usData32;
	strcpy(pInfo->szData34, pszData34);
	const ChawDetailInfo* pTitle = RoleDataQueryEx()->GetChawDetail(ucNobility);
	if(pTitle)
		strncpy(pInfo->szNobility, pTitle->strText[0].c_str(), 15);
	else
		strncpy(pInfo->szNobility, GameDataSetQuery()->GetStr(10550), 15);
	pInfo->dwData58 = dwData58;
	pInfo->ucNobility = ucNobility;
	pInfo->nExp = 0;
	pInfo->ucFlagB4 = 0;
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(pInfo->id);
	pInfo->usHeroMana = (USHORT)g_objHero.GetMana();
	pInfo->usHeroData = (USHORT)g_objHero.GetData13B4();
	if(!pPlayer)
	{
		pInfo->bActive = false;
	}
	else
	{
		pInfo->bActive = true;
	}
	return pInfo;
}
void CTeam::Process()
{
	int nAmount = m_setMember.size();
	for(int i = 0; i < nAmount; i ++)
	{
		TeamMemberInfo* pInfo = m_setMember[i];
		if(pInfo)
		{
			if(pInfo->id != g_objHero.GetID())
			{
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer(pInfo->id);
				if(!pPlayer)
				{
					pInfo->bActive = false;
				}
				else
				{
					pInfo->bActive = true;
				}
			}
		}
	}
}
void CTeam::SetMemberFlag(OBJID idMember, UCHAR ucFlag)
{
	TeamMemberInfo* pInfo = this->GetMemberInfo(idMember);
	if(!pInfo)
		return;
	pInfo->ucFlagB4 = ucFlag;
	::PostCmd(0x3FC);
}
static void AddExpDigits(CImageString& objNum, const char* pszNum, DWORD dwElapse)
{
	DWORD dwDelay = 0;
	for(DWORD i = 0; i < strlen(pszNum); i ++)
	{
		if(dwDelay/strlen(pszNum) > dwElapse)
			break;
		objNum.AddDigit(0.0, 999999.0, (UCHAR)(strlen(pszNum)-1-i));
		dwDelay += 3000;
	}
}
void CTeam::ShowExp()
{
	if(m_setMember.size() < 1)
		return;
	DWORD dwNow = ::TimeGet();
	if(m_setMember.size() != 0 && this->GetExp() > 0)
	{
		if(!m_ucExpDraw)
		{
			if(m_objExp.GetTimeBegin() + m_objExp.GetDuration() <= dwNow)
			{
				m_ucExpDraw = 1;
				::PostCmd(0x4A8, 1);
			}
		}
		if(m_ucExpDraw)
		{
			char szNum[64] = "";
			_i64toa(this->GetExp(), szNum, 10);
			AddExpDigits(m_objExp, szNum, dwNow - m_objExp.GetTimeBegin() - m_objExp.GetDuration());
		}
		if(m_objExp.GetTimeBegin() + m_objExp.GetDuration() + 5000 <= dwNow)
		{
			m_nExp = 0;
			m_nExpHigh = 0;
			m_ucExpShare = 0;
			::PostCmd(0x4A8, 0);
		}
	}
	if(g_objHero.TestStatus(((__int64)0x40) << 32) || this->GetExp() > 0)
		m_objExp.Show();

	if(m_setMember.size() <= 1)
		return;
	for(DWORD i = 0; i < m_setMember.size(); i ++)
	{
		TeamMemberInfo* pInfo = m_setMember[i];
		if(!pInfo || pInfo->nExp == 0)
			continue;
		if(pInfo->objExp.GetDuration() + pInfo->objExp.GetTimeBegin() <= dwNow)
		{
			if(pInfo->id == g_objHero.GetID())
			{
				int nElapse = dwNow - pInfo->objExp.GetDuration() - pInfo->objExp.GetTimeBegin();
				if(nElapse >= 5000)
				{
					__int64 i64Exp = g_objHero.GetExp();
					if(i64Exp < g_objHero.GetExp())
						g_objHero.m_i64ExpCap = i64Exp;
					else
						g_objHero.m_i64ExpCap = g_objHero.GetExp();
					__int64 i64New = ((__int64)g_objHero.m_dwData5194 << 32) | g_objHero.m_dwData5190;
					g_objHero.SetExp(i64New);
					if(g_objHero.m_i64ExpCap != 0)
						g_objHero.m_nExpPercent = (int)((i64New - g_objHero.GetExpCapped())/100);
					g_objGameMap.SetShowExp(pInfo->nExp);
					g_objHero.m_ucTeamExpFlags &= 0xFD;
					pInfo->objExp.SetScalePercent(100);
					g_objHero.m_dwData5190 = 0;
					g_objHero.m_dwData5194 = 0;
					pInfo->nExp = 0;
				}
				else
				{
					char szNum[64] = "";
					_i64toa(pInfo->nExp, szNum, 10);
					AddExpDigits(pInfo->objExp, szNum, nElapse);
					if(nElapse > 3000)
					{
						pInfo->objExp.SetStyle(6, 2);
						int nScale = nElapse*20/1000 + 100;
						pInfo->objExp.SetScalePercent(nScale);
						char szShow[64] = "";
						_i64toa(pInfo->nExp, szShow, 10);
						DWORD dwWidth = (strlen(szShow)+1)*(nScale*32/100)*3/5;
						CMyPos posShow = pInfo->objExp.GetShowPos();
						if(posShow.x + (int)dwWidth > CMyBitmap::GetScreenWidth())
						{
							posShow.x = CMyBitmap::GetScreenWidth() - dwWidth;
							pInfo->objExp.SetShowPos(posShow);
						}
					}
				}
			}
			else
			{
				int nElapse = dwNow - pInfo->objExp.GetDuration() - pInfo->objExp.GetTimeBegin();
				if(nElapse < 5000)
				{
					char szNum[64] = "";
					_i64toa(pInfo->nExp, szNum, 10);
					AddExpDigits(pInfo->objExp, szNum, nElapse);
					pInfo->objExp.AddAlpha(-3);
				}
				else
					pInfo->nExp = 0;
			}
		}
		pInfo->objExp.Show();
	}
}
__int64 CTeam::GetMemberExp(OBJID idMember)
{
	TeamMemberInfo* pInfo = this->GetMemberInfo(idMember);
	if(!pInfo)
		return 0;
	return pInfo->nExp;
}
void CTeam::SetMemberExp(OBJID idMember, __int64 i64Exp)
{
	TeamMemberInfo* pInfo = NULL;
	int nRow = 0;
	for(DWORD i = 0; i < m_setMember.size(); i ++, nRow ++)
	{
		pInfo = m_setMember[i];
		if(!pInfo)
			continue;
		if(pInfo->id == g_objHero.GetID())
		{
			if(pInfo->id == idMember)
				break;
			nRow --;
		}
		else if(pInfo->id == idMember)
			break;
	}
	if(!pInfo || pInfo->id != idMember)
		return;

	char szNum[64] = "";
	_i64toa(i64Exp, szNum, 10);
	int nX = CMyBitmap::GetScreenWidth() - 19 - strlen(szNum)*3*32/5;
	int nY;
	if(idMember != g_objHero.GetID())
		nY = (nRow << 6) + 0x130;
	else
		nY = ((int)m_setMember.size() << 6) + 0xDC;
	if(i64Exp < 0)
		return;
	pInfo->nExp = i64Exp;
	if(idMember == g_objHero.GetID())
	{
		if(i64Exp != 0 && m_setMember.size() > 1)
			g_objHero.m_ucTeamExpFlags |= 2;
		else
			g_objHero.m_ucTeamExpFlags &= 0xFD;
	}
	pInfo->objExp.SetStyle(7, idMember == g_objHero.GetID() ? 2 : 1);
	CMyPos posShow = {nX, nY};
	pInfo->objExp.SetShowPos(posShow);
	pInfo->objExp.SetTimeBegin(::TimeGet());
	pInfo->objExp.SetDuration(m_objExp.GetDuration());
	pInfo->objExp.SetString(szNum);
}
void CTeam::SetExp(__int64 i64Exp, BOOL bReset)
{
	if(!bReset)
	{
		if(this->GetExp() == 0)
		{
			m_objExp.SetStyle(6, 3);
			CMyPos posShow = {CMyBitmap::GetScreenWidth() - 322, CMyBitmap::GetScreenHeight() - 100};
			m_objExp.SetShowPos(posShow);
			m_objExp.SetScalePercent(100);
			m_objExp.SetTimeBegin(99999999);
		}
		char szNum[64] = "";
		this->SetExpWords(i64Exp);
		_i64toa(i64Exp, szNum, 10);
		m_objExp.SetString(szNum);
		return;
	}
	if(m_setMember.size() <= 1)
	{
		m_nExp = 0;
		m_nExpHigh = 0;
		m_objExp.SetStyle(6, 3);
		CMyPos posShow = {CMyBitmap::GetScreenWidth() - 322, CMyBitmap::GetScreenHeight() - 100};
		m_objExp.SetShowPos(posShow);
		m_objExp.SetScalePercent(100);
		m_objExp.SetTimeBegin(99999999);
		g_objHero.m_ucTeamExpFlags &= 0xFD;
		return;
	}
	char szAmount[64] = "";
	_i64toa(this->GetExp(), szAmount, 10);
	::PostCmd(0x4A8, 2);
	CMyPos posShow = {CMyBitmap::GetScreenWidth() - 19 - (int)(strlen(szAmount)*3*32/5), 0xE7};
	m_objExp.SetShowPos(posShow);
	m_ucExpShare = 1;
	m_ucExpDraw = 0;
	m_objExp.SetStyle(7, 0);
	char szNum[64] = "";
	_i64toa(this->GetExp(), szNum, 10);
	m_objExp.SetString(szNum);
	m_objExp.SetTimeBegin(::TimeGet());
	size_t nLen = strlen(szNum);
	if(nLen == 7)
		m_objExp.SetDuration(5000);
	else if(nLen > 7 && nLen <= 9)
		m_objExp.SetDuration(6000);
	else if(strlen(szNum) > 9)
		m_objExp.SetDuration(6000);
	else
		m_objExp.SetDuration(4000);
}
void CTeam::ClearMemberExp()
{
	int nAmount = m_setMember.size();
	for(int i = 0; i < nAmount; i ++)
	{
		TeamMemberInfo* pInfo = m_setMember[i];
		if(!pInfo)
			continue;
		if(pInfo->id == g_objHero.GetID())
		{
			__int64 i64Exp = g_objHero.GetExp();
			if(i64Exp < g_objHero.GetExp())
				g_objHero.m_i64ExpCap = i64Exp;
			else
				g_objHero.m_i64ExpCap = g_objHero.GetExp();
			if(g_objHero.m_ucTeamExpFlags & 2)
			{
				__int64 i64New = ((__int64)g_objHero.m_dwData5194 << 32) | g_objHero.m_dwData5190;
				g_objHero.SetExp(i64New);
				if(g_objHero.m_i64ExpCap != 0)
					g_objHero.m_nExpPercent = (int)((i64New - g_objHero.GetExpCapped())/100);
				g_objHero.m_ucTeamExpFlags &= 0xFD;
			}
			g_objGameMap.SetShowExp(pInfo->nExp);
			pInfo->objExp.SetScalePercent(100);
			g_objHero.m_dwData5190 = 0;
			g_objHero.m_dwData5194 = 0;
		}
		pInfo->nExp = 0;
	}
}
void CTeam::SetMemberPos(OBJID idMember, int nX, int nY, BOOL bHasPos)
{
	int nAmount = m_setMember.size();
	for(int i = 0; i < nAmount; i ++)
	{
		TeamMemberInfo* pInfo = m_setMember[i];
		if(pInfo->id == idMember)
		{
			pInfo->posCell.x = nX;
			pInfo->posCell.y = nY;
			pInfo->bHasPos = bHasPos;
			return;
		}
	}
}
