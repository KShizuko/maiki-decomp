#include "MonsterFace.h"
#include "AllMsg.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "3DGameMap.h"
#include "3DRoleData.h"
#include "3DRoleDataEx.h"
#include "GameDataSet.h"
#include "Game3DEffectEx.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <new>

FACE_NUM::FACE_NUM()
{
	pEffect	=Game3DEffectCreate(NULL);
}

IMonsterFace* MonsterFaceQuery()
{
	return CMonsterFace::GetInstance();
}

IMonsterFace* CMonsterFace::GetInstance()
{
	static CMonsterFace s_objMonsterFace;
	return &s_objMonsterFace;
}

CMonsterFace::CMonsterFace()
{
}

CMonsterFace::~CMonsterFace()
{
}

void CMonsterFace::AddFace(OBJID idType, DWORD dwCount, bool bAdd)
{
	if (idType == 0)
		return;

	int i = 0;
	for (DEQUE_MONSTERFACE::iterator it = m_deqFace.begin(); it != m_deqFace.end(); it++, i++)
	{
		if (it->idType == idType)
		{
			if (bAdd)
				it->dwCount	=dwCount + it->dwCount;
			else
				it->dwCount	=dwCount;
			it->dwTime	=0;
			it->ucState	=1;
			return;
		}
		if (it->idType > idType)
			break;
	}

	MONSTER_FACE info;
	info.nPosX		=0;
	info.nPosY		=0;
	info.dwTime		=0;
	info.dwCount	=dwCount;
	info.idType		=idType;
	info.ucState	=2;
	m_deqFace.insert(m_deqFace.begin() + i, info);
}

BOOL CMonsterFace::IsFaceExist(OBJID idType)
{
	for (DEQUE_MONSTERFACE::iterator it = m_deqFace.begin(); it != m_deqFace.end(); it++)
	{
		if (it->idType == idType)
			return true;
	}
	return false;
}

void CMonsterFace::HideFace(OBJID idType)
{
	if (idType == 0)
		return;

	for (DEQUE_MONSTERFACE::iterator it = m_deqFace.begin(); it != m_deqFace.end(); it++)
	{
		if (it->idType == idType)
		{
			it->dwTime	=::TimeGet() + 3000;
			return;
		}
	}
}

void CMonsterFace::HideAllFace()
{
	for (DEQUE_MONSTERFACE::iterator it = m_deqFace.begin(); it != m_deqFace.end(); it++)
		it->dwTime	=::TimeGet() + 3000;
}

void CMonsterFace::ClearCount()
{
	m_mapCount.clear();
}

USHORT* CMonsterFace::GetSpecialCount()
{
	return m_usCount;
}

void CMonsterFace::SetSpecialCount(const USHORT* pCount, USHORT usData)
{
	memcpy(m_usCount, pCount, sizeof(m_usCount));
	::PostCmd(CMD_NORMAL + 209, (int)(((DWORD)usData << 16) | 1));
}

int CMonsterFace::GetCountByIndex(int nIndex, OBJID* pidType)
{
	if ((UINT)nIndex >= m_mapCount.size())
		return -1;

	MAP_MONSTERCOUNT::iterator it = m_mapCount.begin();
	std::advance(it, nIndex);
	*pidType	=it->first;
	return it->second;
}

int CMonsterFace::GetCount(OBJID idType, BOOL bQuery)
{
	if (idType == 0 && !bQuery)
		return -1;

	MAP_MONSTERCOUNT::iterator it = m_mapCount.find(idType);
	if (idType != 0 && it != m_mapCount.end())
		return it->second;

	if (bQuery)
	{
		CMsg1028 msg;
		if (msg.Create(g_objHero.GetID(), idType + 1000000000, 0, 0, 1))
			msg.Send();
	}
	return -1;
}

void CMonsterFace::SetCount(OBJID idType, int nCount)
{
	if (idType == 0)
		return;

	m_mapCount.insert(MAP_MONSTERCOUNT::value_type(idType, 0));
	m_mapCount[idType]	=nCount;
}

void CMonsterFace::Process()
{
	MAP_MONSTERCOUNT mapMonster;

	int nAmount	=g_objPlayerSet.GetPlayerAmount();
	for (int i = 0; i < nAmount; i++)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayerByIndex(i);
		if (!CPlayer::IsValidPt(pPlayer))
			continue;
		if (!pPlayer)
			continue;
		if (!pPlayer->IsMonster())
			continue;
		if (pPlayer->IsGuard())
			continue;
		const CMonsterInfo* pInfo = RoleDataQuery()->GetMonsterInfoByType(pPlayer->GetMonsterTypeId());
		if (!pInfo)
			continue;
		mapMonster[pInfo->dwReserved[2]]++;
	}

	for (DEQUE_MONSTERFACE::iterator itFace = m_deqFace.begin(); itFace != m_deqFace.end(); itFace++)
	{
		if (mapMonster.find(itFace->idType) == mapMonster.end())
		{
			if (itFace->dwTime == 0)
				itFace->dwTime	=::TimeGet() + 3000;
		}
		else
			itFace->dwTime	=0;
	}

	int nPrevY	=0;
	bool bNew	=false;
	DEQUE_MONSTERFACE::iterator it = m_deqFace.begin();
	while (it != m_deqFace.end())
	{
		if (nPrevY != 0)
		{
			char szNum[64] = "";
			sprintf(szNum, "%d", it->dwCount);
			int nPosY	=it->nPosY;
			it->nPosY	=nPrevY;
			nPrevY		=nPosY;
			for (UINT i = 0; i < strlen(szNum) && i < it->setFaceNum.size(); i++)
			{
				if (it->setFaceNum[i])
					it->setFaceNum[i]->nPosY	=it->nPosY;
			}
		}

		if (it->dwTime != 0 && it->dwTime <= ::TimeGet())
		{
			nPrevY	=it->nPosY;
			for (std::vector<FACE_NUM*>::iterator itNum = it->setFaceNum.begin(); itNum != it->setFaceNum.end(); itNum++)
			{
				FACE_NUM* pNum = *itNum;
				if (pNum)
				{
					if (pNum->pEffect)
						pNum->pEffect->Release();
					pNum->pEffect	=NULL;
					delete pNum;
				}
				*itNum	=NULL;
			}
			it	=m_deqFace.erase(it);
			continue;
		}

		if (bNew && it->ucState != 2)
		{
			char szNum[64] = "";
			sprintf(szNum, "%d", it->dwCount);
			if (it != m_deqFace.end() - 1)
				it->nPosY	=(it + 1)->nPosY;
			else
				it->nPosY	+=-32;
			for (UINT i = 0; i < strlen(szNum) && i < it->setFaceNum.size(); i++)
			{
				if (it->setFaceNum[i])
					it->setFaceNum[i]->nPosY	=it->nPosY;
			}
		}
		else if (it->ucState != 0)
		{
			if (it->ucState == 2)
				bNew	=true;
			it->ucState	=0;

			for (std::vector<FACE_NUM*>::iterator itNum = it->setFaceNum.begin(); itNum != it->setFaceNum.end(); itNum++)
			{
				FACE_NUM* pNum = *itNum;
				if (pNum)
				{
					if (pNum->pEffect)
						pNum->pEffect->Release();
					pNum->pEffect	=NULL;
					delete pNum;
				}
				*itNum	=NULL;
			}
			it->setFaceNum.clear();

			char szNum[64] = "";
			sprintf(szNum, "%d", it->dwCount);
			int nPosX	=CMyBitmap::GetScreenWidth() - 34;
			int nPosY	=CMyBitmap::GetScreenHeight() - 156;
			int nIndex	=it - m_deqFace.begin();
			it->nPosX	=nPosX;
			it->nPosY	=nPosY - nIndex * 32;
			for (UINT i = 0; i < strlen(szNum); i++)
			{
				char szIndex[64] = "";
				FACE_NUM* pstruFaceNum = new (std::nothrow) FACE_NUM;
				MYASSERT(pstruFaceNum);
				int nDigit	=(int)((double)it->dwCount / pow(10.0, (double)(strlen(szNum) - i - 1))) % 10;
				sprintf(szIndex, "Kill-M-Std-%d", nDigit);
				pstruFaceNum->pEffect->Add(szIndex, true);
				sprintf(szIndex, "Kill-M-Effect-%d", nDigit);
				pstruFaceNum->pEffect->Add(szIndex, true);
				pstruFaceNum->nPosX	=(int)(i - strlen(szNum)) * 32 + nPosX;
				pstruFaceNum->nPosY	=it->nPosY;
				it->setFaceNum.push_back(pstruFaceNum);
			}
		}

		for (std::vector<FACE_NUM*>::iterator itNum = it->setFaceNum.begin(); itNum != it->setFaceNum.end(); itNum++)
		{
			FACE_NUM** ppNum = &(*itNum);
			if (ppNum && (*ppNum)->pEffect)
				(*ppNum)->pEffect->Process();
		}
		it++;
	}
}

void CMonsterFace::Show()
{
	bool bTip	=false;
	for (DEQUE_MONSTERFACE::iterator it = m_deqFace.begin(); it != m_deqFace.end(); it++)
	{
		for (std::vector<FACE_NUM*>::iterator itNum = it->setFaceNum.begin(); itNum != it->setFaceNum.end(); itNum++)
		{
			FACE_NUM** ppNum = &(*itNum);
			if (!ppNum || !(*ppNum)->pEffect)
				continue;
			FACE_NUM* pNum = *ppNum;

			CMyPos posWorld, posBg;
			g_objGameMap.Screen2World(pNum->nPosX, pNum->nPosY, posWorld.x, posWorld.y);
			g_objGameMap.World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
			if (itNum == it->setFaceNum.begin())
				pNum->pEffect->Scale(1.1f, 1.0f, 1.1f, -1, false);
			pNum->pEffect->SetColor(0xFFFFFFFF, -1);
			if (it->dwTime != 0)
			{
				DWORD dwNow		=::TimeGet();
				DWORD dwAlpha	=(it->dwTime * 255 - dwNow * 255) / 3000;
				pNum->pEffect->SetColor((dwAlpha << 24) | 0xFFFFFF, -1);
			}
			pNum->pEffect->Show(posBg, -1);
		}

		const MonsterFaceInfo* pInfo = RoleDataQueryEx()->GetMonsterFaceInfo(it->idType);
		if (!pInfo)
			continue;
		IAni* pAni = GameDataSetQuery()->GetDataAni("ani/common.ani", pInfo->strAni.c_str(), EXIGENCE_NORMAL);
		if (!pAni)
			continue;
		pAni->Show(0, it->nPosX, it->nPosY, 255, 0);
		if (bTip)
			continue;

		int nMouseX, nMouseY;
		::MouseCheck(nMouseX, nMouseY);
		if (nMouseX < it->nPosX || nMouseX > it->nPosX + 32
				|| nMouseY < it->nPosY || nMouseY > it->nPosY + 32)
			continue;

		char szTip[256] = "";
		bTip	=true;
		sprintf(szTip, GameDataSetQuery()->GetStr(129213), pInfo->strFace.c_str(), it->dwCount);
		CMySize sizeFont;
		CMyBitmap::GetFontSize(sizeFont);
		IAni* pBack = GameDataSetQuery()->GetDataAni("ani/Control.Ani", "DialogNorMsg", EXIGENCE_IMMEDIATE);
		if (pBack)
		{
			CMyBitmap* pBmp = pBack->GetFrame(0);
			if (pBmp)
			{
				RECT rcSrc;
				rcSrc.left		=0;
				rcSrc.top		=0;
				rcSrc.bottom	=pBmp->GetHeight();
				rcSrc.bottom	=pBmp->GetWidth();
				pBack->ShowEx(0, nMouseX - (int)strlen(szTip) * sizeFont.iWidth - 2, nMouseY - sizeFont.iHeight - 2, &rcSrc,
						strlen(szTip) * sizeFont.iWidth + 4, sizeFont.iHeight + 4);
			}
		}
		CMyBitmap::ShowString(nMouseX - (int)strlen(szTip) * sizeFont.iWidth, nMouseY - sizeFont.iHeight, 0xffffffff, szTip);
	}
	this->ShowKill();
}

void CMonsterFace::Reset()
{
	for (DEQUE_MONSTERFACE::iterator it = m_deqFace.begin(); it != m_deqFace.end(); it++)
	{
		for (std::vector<FACE_NUM*>::iterator itNum = it->setFaceNum.begin(); itNum != it->setFaceNum.end(); itNum++)
		{
			FACE_NUM* pNum = *itNum;
			if (pNum)
			{
				if (pNum->pEffect)
					pNum->pEffect->Release();
				pNum->pEffect	=NULL;
				delete pNum;
			}
			*itNum	=NULL;
		}
	}
	m_deqFace.clear();
	m_mapCount.clear();
	memset(m_usCount, 0, sizeof(m_usCount));
	this->ClearKill();
}

void CMonsterFace::QuerySpecial(bool bAll, USHORT usData)
{
	CMsg1028 msg;
	if (!bAll)
	{
		if (msg.Create(g_objHero.GetID(), 0, 0, 1, usData))
			msg.Send();
	}
	else
	{
		if (msg.Create(g_objHero.GetID(), 0, 0, 4, usData))
			msg.Send();
	}
}

void CMonsterFace::AddKill(OBJID idType, DWORD dwCount)
{
	if (idType > 0)
	{
		MONSTERFACE_KILL info = {idType, dwCount};
		m_setKill.push_back(info);
	}
}

void CMonsterFace::ClearKill()
{
	m_dwKillTime	=0;
	m_setKill.clear();
}

void CMonsterFace::ShowKill()
{
	if (m_setKill.empty() || m_dwKillTime == 0)
		return;

	DWORD dwNow	=::TimeGet();
	if (m_dwKillTime + 13000 <= dwNow)
	{
		m_dwKillTime	=0;
		return;
	}
	int nAlpha	=255;
	if (m_dwKillTime + 10000 <= dwNow)
	{
		nAlpha	=(int)(((m_dwKillTime + 13000) * 255 - dwNow * 255) / 3000);
		if (nAlpha <= 0 || nAlpha > 255)
			return;
	}

	int nLine	=0;
	IAni* pAni = GameDataSetQuery()->GetDataAni("ani/control.ani", "killsnumteam01", EXIGENCE_IMMEDIATE);
	if (pAni)
	{
		pAni->Show(0, 730, 160, nAlpha, 0);
		nLine	=1;
	}

	int nMouseX, nMouseY;
	BOOL bTip	=false;
	::MouseCheck(nMouseX, nMouseY);
	int nPosY	=nLine * 40 + 168;
	for (VECTOR_MONSTERKILL::iterator it = m_setKill.begin(); it != m_setKill.end(); it++, nPosY += 40)
	{
		IAni* pFrame = GameDataSetQuery()->GetDataAni("ani/control.ani", "killsnumteam02", EXIGENCE_IMMEDIATE);
		if (pFrame)
			pFrame->Show(0, 750, nPosY - 8, nAlpha, 0);

		const MonsterFaceInfo* pInfo = RoleDataQueryEx()->GetMonsterFaceInfo(it->idType);
		if (!pInfo)
			continue;
		IAni* pFace = GameDataSetQuery()->GetDataAni("ani/common.ani", pInfo->strAni.c_str(), EXIGENCE_NORMAL);
		if (!pFace)
			continue;
		pFace->Show(0, 759, nPosY - 3, nAlpha, 0);
		IAni* pSign = GameDataSetQuery()->GetDataAni("ani/control.ani", "killsnumteam03", EXIGENCE_NORMAL);
		if (pSign)
			pSign->Show(0, 784, nPosY, nAlpha, 0);
		IAni* pNum = GameDataSetQuery()->GetDataAni("ani/control.ani", "num03", EXIGENCE_NORMAL);
		if (pNum)
		{
			char szCount[64] = "";
			sprintf(szCount, "%u", it->dwCount);
			for (UINT i = 0; i < strlen(szCount); i++)
				pNum->Show((szCount[i] - '0') % 10, 801 + 17 * (int)i, nPosY, nAlpha, 0);
		}

		if (bTip)
			continue;
		if (m_dwKillTime + 10000 <= dwNow)
			continue;
		if (nMouseX < 750 || nMouseX > 782
				|| nMouseY < nPosY - 8 || nMouseY > nPosY + 24)
			continue;

		char szTip[128] = "";
		bTip	=true;
		sprintf(szTip, "%s", pInfo->strFace.c_str());
		CMySize sizeFont;
		CMyBitmap::GetFontSize(sizeFont);
		IAni* pBack = GameDataSetQuery()->GetDataAni("ani/Control.Ani", "DialogNorMsg", EXIGENCE_IMMEDIATE);
		if (pBack)
		{
			CMyBitmap* pBmp = pBack->GetFrame(0);
			if (pBmp)
			{
				RECT rcSrc;
				rcSrc.left		=0;
				rcSrc.top		=0;
				rcSrc.bottom	=pBmp->GetHeight();
				rcSrc.bottom	=pBmp->GetWidth();
				pBack->ShowEx(0, nMouseX - (int)strlen(szTip) * sizeFont.iWidth - 2, nMouseY - sizeFont.iHeight - 2, &rcSrc,
						strlen(szTip) * sizeFont.iWidth + 4, sizeFont.iHeight + 4);
			}
		}
		CMyBitmap::ShowString(nMouseX - (int)strlen(szTip) * sizeFont.iWidth, nMouseY - sizeFont.iHeight, 0xffffffff, szTip);
	}
}

void CMonsterFace::SetKillTime(DWORD dwTime)
{
	m_dwKillTime	=dwTime;
	::PostCmd(CMD_NORMAL + 427, 0);
}

void CMonsterFace::Empty2()
{
}

int CMonsterFace::GetCountAmount()
{
	return m_mapCount.size();
}
