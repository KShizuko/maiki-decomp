#include "Realm.h"
#include "AllMsg.h"
#include "Hero.h"
#include "Player.h"
#include "GamePlayerSet.h"
#include "3DGameMap.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "3DRoleData.h"
#include "RoleEffect.h"
#include "Magic.h"
#include "Shop.h"
#include <stdio.h>
#include <string.h>

extern char	g_strControlAni[32];

CRealmEffect::CRealmEffect(int nPosX, int nPosY, const char* pszIndex)
{
	m_pEffect	=new CRoleEffect;
	m_pEffect->Add(pszIndex, false, 0, 0, false);
	m_nPosX		=nPosX;
	m_nPosY		=nPosY;
}

CRealmEffect::~CRealmEffect()
{
	if (m_pEffect)
		delete m_pEffect;
	m_pEffect	=NULL;
}

void CRealmEffect::Show(void)
{
	int nWorldX, nWorldY;
	g_objGameMap.Cell2World(m_nPosX, m_nPosY, nWorldX, nWorldY);
	int nBgX, nBgY;
	g_objGameMap.World2Bg(nWorldX, nWorldY, nBgX, nBgY);
	m_pEffect->Process();
	m_pEffect->Show(nBgX, nBgY, NULL);
}

CRealm::CRealm()
{
	this->Reset();
}

CRealm::~CRealm()
{
	this->ClearEffect();
}

void CRealm::Reset(void)
{
	m_idType	=0;
	m_idNpc		=0;
	m_idOwner	=0;
	m_dwLook	=0;
	m_nPower	=0;
	m_strCreator	="";
	m_strName		="";
	m_dwTimeEnd	=0;
	m_dwLineWidth	=0;
	m_nEffect	=0;
	m_bNoCell	=0;
	m_posCell.x	=0;
	m_posCell.y	=0;
	m_dwData18	=0;
	m_dwData1C	=0;
	m_dwData20	=0;
	m_dwData24	=0;
}

void CRealm::ShowEffect(void)
{
	for (DWORD i = 0; i < m_setEffect.size(); i++)
		m_setEffect[i]->Show();
}

void CRealm::CreateEffect(void)
{
	this->ClearEffect();
	int x = m_posCell.x;
	int y = m_posCell.y;
	this->AddEffect(x - 27, y - 18, "Realm08");
	this->AddEffect(x - 27, y, "Realm08");
	this->AddEffect(x - 27, y + 18, "Realm08");
	this->AddEffect(x + 27, y - 18, "Realm08");
	this->AddEffect(x + 27, y, "Realm08");
	this->AddEffect(x + 27, y + 18, "Realm08");
	this->AddEffect(x - 18, y - 27, "Realm07");
	this->AddEffect(x, y - 27, "Realm07");
	this->AddEffect(x + 18, y - 27, "Realm07");
	this->AddEffect(x - 18, y + 27, "Realm07");
	this->AddEffect(x, y + 27, "Realm07");
	this->AddEffect(x + 18, y + 27, "Realm07");
	this->AddEffect(x - 27, y - 18, "Realm03");
	this->AddEffect(x - 27, y, "Realm03");
	this->AddEffect(x - 27, y + 18, "Realm03");
	this->AddEffect(x - 18, y - 27, "Realm04");
	this->AddEffect(x, y - 27, "Realm04");
	this->AddEffect(x + 18, y - 27, "Realm04");
	this->AddEffect(x + 27, y - 18, "Realm05");
	this->AddEffect(x + 27, y, "Realm05");
	this->AddEffect(x + 27, y + 18, "Realm05");
	this->AddEffect(x - 18, y + 27, "Realm06");
	this->AddEffect(x, y + 27, "Realm06");
	this->AddEffect(x + 18, y + 27, "Realm06");
}

BOOL CRealm::IsMember(CPlayer* pPlayer)
{
	if (!pPlayer)
		return false;
	if (!this->IsNoCell())
	{
		CMyPos posPlayer;
		pPlayer->GetPos(posPlayer);
		RECT rect = this->GetRect();
		POINT pt;
		pt.x = posPlayer.x;
		pt.y = posPlayer.y;
		if (!::PtInRect(&rect, pt))
			return false;
	}
	switch (m_nKind)
	{
	case 0:
		return true;
	case 1:
		return pPlayer->GetSydicateID() == m_idGroup;
	case 2:
		{
			OBJID idFamily = pPlayer->GetDataDD8()->idLink;
			return idFamily == m_idGroup;
		}
	case 3:
		if (g_objHero.GetID() == m_idOwner || g_objHero.m_objTeam.GetMemberInfo(m_idOwner))
		{
			if (g_objHero.GetID() == pPlayer->GetID())
				return true;
			if (g_objHero.m_objTeam.GetMemberInfo(pPlayer->GetID()))
				return true;
		}
		break;
	}
	return false;
}

void CRealm::AddEffect(int nPosX, int nPosY, const char* pszIndex)
{
	CRealmEffect* pEffect = new CRealmEffect(nPosX, nPosY, pszIndex);
	m_setEffect.push_back(pEffect);
}

void CRealm::ClearEffect(void)
{
	for (std::vector<CRealmEffect*>::iterator it = m_setEffect.begin(); it != m_setEffect.end(); it++)
	{
		if (*it)
			delete *it;
		*it = NULL;
	}
	m_setEffect.clear();
}

RECT CRealm::GetRect(void)
{
	RECT rect;
	rect.left	=m_posCell.x - 27;
	rect.top	=m_posCell.y - 27;
	rect.right	=m_posCell.x + 28;
	rect.bottom	=m_posCell.y + 28;
	return rect;
}

void CRealm::BuildDesc(void)
{
	const RealmTypeInfo* pType = MyGameDataImpQuery()->GetRealmTip(m_idType);
	if (!pType)
		return;
	m_setLine.clear();
	m_dwLineWidth	=0;
	this->AddLine(pType->strName.c_str());
	char szLine[256];
	sprintf(szLine, GameDataSetQuery()->GetStr(145581), this->GetCreator(), m_nPower);
	this->AddLine(szLine);
	int nSecond = (int)(m_dwTimeEnd - ::TimeGet()) / 1000;
	if (nSecond < 0)
		nSecond = 0;
	sprintf(szLine, GameDataSetQuery()->GetStr(145584), nSecond / 3600, nSecond % 3600 / 60, nSecond % 3600 % 60);
	this->AddLine(szLine);
	for (DWORD i = 0; i < pType->setDesc.size(); i++)
	{
		std::vector<std::string> setText;
		::SplitText(pType->setDesc[i], setText);
		for (DWORD j = 0; j < setText.size(); j++)
			this->AddLine(setText[j].c_str());
	}
}

void CRealm::AddLine(const char* pszLine)
{
	if (m_dwLineWidth <= strlen(pszLine))
		m_dwLineWidth = strlen(pszLine);
	m_setLine.push_back(std::string(pszLine));
}

void CRealm::ShowDesc(int nPosX, int nPosY)
{
	CMySize sizeFont;
	CMyBitmap::GetFontSize(sizeFont);
	int nStep = sizeFont.iHeight + 2;
	int nHeight = (int)m_setLine.size() * nStep + 8;
	int nWidth = (int)(m_dwLineWidth * 12) / 2 + 8;
	int x = nPosX + 2;
	nPosY += 4;
	if (x < 0)
		x = 0;
	else if (x + nWidth > CMyBitmap::GetScreenWidth())
		x = CMyBitmap::GetScreenWidth() - nWidth;
	this->ShowBack(x - 5, nPosY - 2, nWidth, nHeight);
	for (DWORD i = 0; i < m_setLine.size(); i++)
	{
		CMyBitmap::ShowString(x, nPosY, 0xffffffff, m_setLine[i].c_str(), NULL, 12, 0);
		nPosY += nStep;
	}
}

void CRealm::ShowBack(int nPosX, int nPosY, int nWidth, int nHeight)
{
	IAni* pBack = GameDataSetQuery()->GetDataAni(g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE);
	if (!pBack)
		return;
	CMyBitmap* pBmp = pBack->GetFrame(0);
	if (!pBmp)
		return;
	RECT rcSrc;
	rcSrc.left		=0;
	rcSrc.top		=0;
	rcSrc.right		=pBmp->GetWidth();
	rcSrc.bottom	=pBmp->GetHeight();
	pBack->ShowEx(0, nPosX, nPosY, &rcSrc, nWidth, nHeight);
}

BOOL CRealm::HasPlayer(CPlayer* pPlayer)
{
	return m_mapPlayer.find(pPlayer->GetID()) != m_mapPlayer.end();
}

void CRealm::AddPlayer(CPlayer* pPlayer)
{
	m_mapPlayer[pPlayer->GetID()] = pPlayer;
}

void CRealm::DelPlayer(CPlayer* pPlayer)
{
	m_mapPlayer.erase(pPlayer->GetID());
}

CRealmSet::CRealmSet()
{
	m_pObserver	=NULL;
	m_idSel		=0;
	this->Reset();
}

CRealmSet::~CRealmSet()
{

}

CRealm* CRealmSet::AddRealm(OBJID id, int nEffect, int nPosX, int nPosY, int nPower, const char* pszCreator, OBJID idOwner,
							DWORD dwSecond, OBJID idGroup, const char* pszGroup, const RealmRecord* pRecord, BOOL bShowMsg)
{
	if (this->FindRealm(id))
		return NULL;
	if (!pRecord)
		return NULL;
	const RealmTypeInfo* pType = MyGameDataImpQuery()->GetRealmTip(pRecord->idType);
	if (!pType)
		return NULL;
	CRealm* pRealm = new CRealm;
	pRealm->m_idType	=pRecord->idType;
	pRealm->m_id		=id;
	pRealm->m_idNpc		=this->NewNpcID();
	pRealm->m_bNoCell	=0;
	pRealm->m_strCreator	=pszCreator;
	pRealm->m_idOwner	=idOwner;
	pRealm->m_nKind		=pRecord->nKind;
	pRealm->m_dwTimeEnd	=::TimeGet() + dwSecond * 1000;
	pRealm->m_posCell.x	=nPosX;
	pRealm->m_posCell.y	=nPosY;
	pRealm->m_idGroup	=idGroup;
	pRealm->m_strGroup	=pszGroup;
	pRealm->m_dwLook	=pRecord->dwLook;
	pRealm->m_strName	=pType->strName;
	pRealm->m_nEffect	=nEffect;
	pRealm->m_nPower	=nPower;
	pRealm->CreateEffect();
	m_setRealm.push_back(pRealm);
	if (bShowMsg)
	{
		char szMsg[256] = "";
		sprintf(szMsg, GameDataSetQuery()->GetStr(145588), pszCreator, g_objGameMap.GetMapName(), pType->strTitle.c_str(),
				pType->strName.c_str(), pRealm->m_posCell.x, pRealm->m_posCell.y, dwSecond / 60);
		g_objGameMsg.AddMsg(szMsg);
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idOwner, true);
		if (pPlayer)
			pPlayer->m_objEffect.Add("Realm01", false, 0, pPlayer->GetLook(), false);
	}
	return pRealm;
}

CRealm* CRealmSet::AddRealmNoCell(OBJID id, int nEffect, int nPower, const char* pszCreator, OBJID idOwner, DWORD dwSecond,
								OBJID idGroup, const char* pszGroup, const RealmRecord* pRecord, BOOL bShowMsg)
{
	if (this->FindRealm(id))
		return NULL;
	if (!pRecord)
		return NULL;
	const RealmTypeInfo* pType = MyGameDataImpQuery()->GetRealmTip(pRecord->idType);
	if (!pType)
		return NULL;
	CRealm* pRealm = new CRealm;
	pRealm->m_idType	=pRecord->idType;
	pRealm->m_id		=id;
	pRealm->m_bNoCell	=1;
	pRealm->m_idNpc		=this->NewNpcID();
	pRealm->m_strCreator	=pszCreator;
	pRealm->m_idOwner	=idOwner;
	pRealm->m_idGroup	=idGroup;
	pRealm->m_strGroup	=pszGroup;
	pRealm->m_nKind		=pRecord->nKind;
	pRealm->m_dwTimeEnd	=::TimeGet() + dwSecond * 1000;
	pRealm->m_strName	=pType->strName;
	pRealm->m_nEffect	=nEffect;
	pRealm->m_nPower	=nPower;
	m_setRealmNoCell.push_back(pRealm);
	if (bShowMsg)
	{
		char szGroup[256] = "";
		if (strlen(pszGroup) != 0)
		{
			int nStr = 145808;
			switch (pRealm->m_nKind)
			{
			case 1:
				nStr = 145808;
				break;
			case 2:
				nStr = 145809;
				break;
			}
			sprintf(szGroup, GameDataSetQuery()->GetStr(nStr), pszGroup);
		}
		char szMsg[256] = "";
		sprintf(szMsg, GameDataSetQuery()->GetStr(145589), szGroup, pszCreator, g_objGameMap.GetMapName(), pRealm->GetName(),
				pType->strTitle.c_str(), dwSecond / 60);
		g_objGameMsg.AddMsg(szMsg);
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idOwner, true);
		if (pPlayer)
			pPlayer->m_objEffect.Add("Realm01", false, 0, pPlayer->GetLook(), false);
	}
	return pRealm;
}

void CRealmSet::DelRealm(OBJID id, BOOL bShowMsg)
{
	CRealm* pRealm = NULL;
	std::vector<CRealm*>::iterator it;
	for (it = m_setRealm.begin(); it != m_setRealm.end(); it++)
	{
		if ((*it)->GetID() == id)
		{
			pRealm = *it;
			m_setRealm.erase(it);
			break;
		}
	}
	for (it = m_setRealmNoCell.begin(); it != m_setRealmNoCell.end(); it++)
	{
		if ((*it)->GetID() == id)
		{
			pRealm = *it;
			m_setRealmNoCell.erase(it);
			break;
		}
	}
	if (!pRealm)
		return;
	if (bShowMsg)
	{
		char szMsg[256] = "";
		char szTitle[128] = "";
		const RealmTypeInfo* pType = MyGameDataImpQuery()->GetRealmTip(pRealm->GetType());
		if (pType)
			strcpy(szTitle, pType->strTitle.c_str());
		sprintf(szMsg, GameDataSetQuery()->GetStr(145590), pRealm->GetCreator(), g_objGameMap.GetMapName(), szTitle, pRealm->GetName());
		g_objGameMsg.AddMsg(szMsg);
	}
	g_objPlayerSet.DelPlayer(pRealm->GetNpcID(), true);
	if (m_pObserver)
		m_pObserver->OnLeave(pRealm->GetType(), pRealm->GetID());
	delete pRealm;
}

void CRealmSet::OnOwnerLeaveGroup(OBJID idOwner, int nKind)
{
	std::vector<CRealm*> setRealm;
	this->CollectByOwner(idOwner, setRealm);
	for (std::vector<CRealm*>::iterator it = setRealm.begin(); it != setRealm.end(); it++)
	{
		CRealm* pRealm = *it;
		if (!pRealm || nKind != pRealm->m_nKind)
			continue;
		char szMsg[256] = "";
		char szTitle[128] = "";
		const RealmTypeInfo* pType = MyGameDataImpQuery()->GetRealmTip(pRealm->GetType());
		if (pType)
			strcpy(szTitle, pType->strTitle.c_str());
		int nRealmKind = pRealm->m_nKind;
		if (nRealmKind > 0 && nRealmKind <= 2)
			sprintf(szMsg, GameDataSetQuery()->GetStr(145607), pRealm->GetCreator(), pRealm->GetGroup(), g_objGameMap.GetMapName(), szTitle, pRealm->GetName());
		else if (nRealmKind == 3)
			sprintf(szMsg, GameDataSetQuery()->GetStr(145607), pRealm->GetCreator(), GameDataSetQuery()->GetStr(145606), g_objGameMap.GetMapName(), szTitle, pRealm->GetName());
		else
			sprintf(szMsg, GameDataSetQuery()->GetStr(145590), pRealm->GetCreator(), g_objGameMap.GetMapName(), szTitle, pRealm->GetName());
		g_objGameMsg.AddMsg(szMsg);
	}
}

void CRealmSet::ShowReplaced(OBJID idRecord, OBJID idRecordMine, int nPower, const char* pszCreator)
{
	const RealmRecord* pRecord = MyGameDataImpQuery()->GetMagicField(idRecord);
	if (!pRecord)
		return;
	const RealmRecord* pRecordMine = MyGameDataImpQuery()->GetMagicField(idRecordMine);
	if (!pRecordMine)
		return;
	const RealmTypeInfo* pType = MyGameDataImpQuery()->GetRealmTip(pRecord->idType);
	if (!pType)
		return;
	const RealmTypeInfo* pTypeMine = MyGameDataImpQuery()->GetRealmTip(pRecordMine->idType);
	if (!pTypeMine)
		return;
	char szMsg[256];
	sprintf(szMsg, GameDataSetQuery()->GetStr(145591), nPower, pszCreator, pTypeMine->strName.c_str(), pType->strName.c_str());
	g_objGameMsg.AddMsg(szMsg);
}

void CRealmSet::CollectByOwner(OBJID idOwner, std::vector<CRealm*>& setRealm)
{
	std::vector<CRealm*>::iterator it;
	for (it = m_setRealmNoCell.begin(); it != m_setRealmNoCell.end(); it++)
	{
		if ((*it)->GetOwner() == idOwner)
			setRealm.push_back(*it);
	}
	for (it = m_setRealm.begin(); it != m_setRealm.end(); it++)
	{
		if ((*it)->GetOwner() == idOwner)
			setRealm.push_back(*it);
	}
}

void CRealmSet::OnOwnerLeave(OBJID idOwner)
{
	std::vector<CRealm*> setRealm;
	this->CollectByOwner(idOwner, setRealm);
	for (std::vector<CRealm*>::iterator it = setRealm.begin(); it != setRealm.end(); it++)
	{
		const RealmTypeInfo* pType = MyGameDataImpQuery()->GetRealmTip((*it)->GetType());
		if (!pType)
			continue;
		char szMsg[256] = "";
		sprintf(szMsg, GameDataSetQuery()->GetStr(145592), (*it)->GetCreator(), g_objGameMap.GetMapName(), pType->strTitle.c_str(), pType->strName.c_str());
		g_objGameMsg.AddMsg(szMsg);
	}
}

void CRealmSet::ShowOutOfRange(OBJID idRecord, const char* pszName)
{
	const RealmRecord* pRecord = MyGameDataImpQuery()->GetMagicField(idRecord);
	if (!pRecord)
		return;
	const RealmTypeInfo* pType = MyGameDataImpQuery()->GetRealmTip(pRecord->idType);
	if (!pType)
		return;
	char szMsg[256];
	sprintf(szMsg, GameDataSetQuery()->GetStr(145599), pszName, pType->strTitle.c_str(), pType->strName.c_str());
	g_objGameMsg.AddMsg(szMsg);
}

void CRealmSet::OnOwnerKilled(OBJID idOwner, const char* pszKiller)
{
	if (!pszKiller)
		return;
	std::vector<CRealm*> setRealm;
	this->CollectByOwner(idOwner, setRealm);
	for (std::vector<CRealm*>::iterator it = setRealm.begin(); it != setRealm.end(); it++)
	{
		CRealm* pRealm = *it;
		if (!pRealm)
			continue;
		const RealmTypeInfo* pType = MyGameDataImpQuery()->GetRealmTip(pRealm->GetType());
		if (!pType)
			continue;
		char szMsg[256];
		sprintf(szMsg, GameDataSetQuery()->GetStr(145595), pRealm->GetCreator(), pszKiller, g_objGameMap.GetMapName(), pType->strTitle.c_str(), pType->strName.c_str());
		g_objGameMsg.AddMsg(szMsg);
	}
}

void CRealmSet::ShowPowerTooLow(OBJID idRecord)
{
	if (idRecord == 0)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(145593));
		return;
	}
	const RealmRecord* pRecord = MyGameDataImpQuery()->GetMagicField(idRecord);
	if (!pRecord)
		return;
	const RealmTypeInfo* pType = MyGameDataImpQuery()->GetRealmTip(pRecord->idType);
	if (!pType)
		return;
	char szMsg[256];
	sprintf(szMsg, GameDataSetQuery()->GetStr(145594), pType->strName.c_str());
	g_objGameMsg.AddMsg(szMsg);
}

BOOL CRealmSet::CanCreate(const RealmRecord* pRecord)
{
	if (!pRecord)
		return false;
	if (!g_objGameMap.IsNotRegionFlag400000())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(145586));
		return false;
	}
	int nMax = 1;
	CMagic* pMagic = g_objHero.GetMagic(100);
	if (pMagic)
		nMax = (int)pMagic->GetPower();
	int nAmount = 0;
	std::vector<CRealm*>::iterator it;
	for (it = m_setRealm.begin(); it != m_setRealm.end(); it++)
	{
		if ((*it)->GetOwner() == g_objHero.GetID())
			nAmount++;
	}
	for (it = m_setRealmNoCell.begin(); it != m_setRealmNoCell.end(); it++)
	{
		if ((*it)->GetOwner() == g_objHero.GetID())
			nAmount++;
	}
	if (nAmount >= nMax)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(145587));
		return false;
	}
	const RealmTypeInfo* pType = MyGameDataImpQuery()->GetRealmTip(pRecord->idType);
	if (!pType)
		return false;
	char szMsg[256];
	switch (pRecord->nKind)
	{
	case 1:
		if (g_objHero.GetSydicateID() == 0)
		{
			sprintf(szMsg, GameDataSetQuery()->GetStr(145603), pType->strName.c_str());
			g_objGameMsg.AddMsg(szMsg);
			return false;
		}
		break;
	case 2:
		{
			OBJID idFamily = g_objHero.GetDataDD8()->idLink;
			if (idFamily == 0)
			{
				sprintf(szMsg, GameDataSetQuery()->GetStr(145604), pType->strName.c_str());
				g_objGameMsg.AddMsg(szMsg);
				return false;
			}
		}
		break;
	case 3:
		if (g_objHero.m_objTeam.GetMemberInfoAmount() == 0)
		{
			sprintf(szMsg, GameDataSetQuery()->GetStr(145605), pType->strName.c_str());
			g_objGameMsg.AddMsg(szMsg);
			return false;
		}
		break;
	}
	return true;
}

int CRealmSet::GetEffectValue(void)
{
	int nMax = 0;
	int nMin = 0;
	DWORD i;
	for (i = 0; i < m_setRealmNoCell.size(); i++)
	{
		CRealm* pRealm = m_setRealmNoCell[i];
		if (pRealm && pRealm->IsMember(&g_objHero))
		{
			int nEffect = pRealm->m_nEffect;
			if (nEffect > 0)
			{
				if (nMax <= nEffect)
					nMax = nEffect;
			}
			else if (nEffect < 0 && nMin >= nEffect)
				nMin = nEffect;
		}
	}
	for (i = 0; i < m_setRealm.size(); i++)
	{
		CRealm* pRealm = m_setRealm[i];
		if (pRealm && pRealm->IsMember(&g_objHero))
		{
			int nEffect = pRealm->m_nEffect;
			if (nEffect > 0)
			{
				if (nMax <= nEffect)
					nMax = nEffect;
			}
			else if (nEffect < 0 && nMin >= nEffect)
				nMin = nEffect;
		}
	}
	return nMax + nMin;
}

CRealm* CRealmSet::FindRealm(OBJID id)
{
	std::vector<CRealm*>::iterator it;
	for (it = m_setRealmNoCell.begin(); it != m_setRealmNoCell.end(); it++)
	{
		if ((*it)->GetID() == id)
			return *it;
	}
	for (it = m_setRealm.begin(); it != m_setRealm.end(); it++)
	{
		if ((*it)->GetID() == id)
			return *it;
	}
	return NULL;
}

CRealm* CRealmSet::FindRealmByNpc(OBJID idNpc)
{
	std::vector<CRealm*>::iterator it;
	for (it = m_setRealm.begin(); it != m_setRealm.end(); it++)
	{
		if ((*it)->GetNpcID() == idNpc)
			return *it;
	}
	for (it = m_setRealmNoCell.begin(); it != m_setRealmNoCell.end(); it++)
	{
		if ((*it)->GetNpcID() == idNpc)
			return *it;
	}
	return NULL;
}

void CRealmSet::Reset(void)
{
	m_idNpc	=0xEE7A6A41;
	m_setRealmNoCell.clear();
	m_setRealm.clear();
	m_idSel	=0;
	if (m_pObserver)
		m_pObserver->OnReset();
}

void CRealmSet::ShowSelectedDesc(void)
{
	if (m_idSel == 0)
		return;
	CRealm* pRealm = this->FindRealmByNpc(m_idSel);
	if (!pRealm)
		return;
	int nMouseX = 0, nMouseY = 0;
	::MouseCheck(nMouseX, nMouseY);
	pRealm->BuildDesc();
	pRealm->ShowDesc(nMouseX, nMouseY);
}

void CRealmSet::ShowDesc(OBJID id, int nPosX, int nPosY)
{
	CRealm* pRealm = this->FindRealm(id);
	if (!pRealm)
		return;
	pRealm->BuildDesc();
	pRealm->ShowDesc(nPosX, nPosY);
}

void CRealmSet::UpdatePlayers(CRealm* pRealm, SET_REALMPLAYER& setOwner, SET_REALMPLAYER& setMember)
{
	int nAmount = g_objPlayerSet.GetPlayerAmount();
	for (int i = 0; i < nAmount; i++)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayerByIndex(i);
		if (!pPlayer)
			continue;
		OBJID idPlayer = pPlayer->GetID();
		if (idPlayer < PLAYER_ID_FIRST || idPlayer > PLAYER_ID_LAST)
			continue;
		if (idPlayer == pRealm->GetOwner())
			setOwner.insert(pPlayer);
		if (pRealm->IsMember(pPlayer))
		{
			if (!pRealm->HasPlayer(pPlayer))
			{
				setMember.insert(pPlayer);
				pRealm->AddPlayer(pPlayer);
			}
		}
		else if (pRealm->HasPlayer(pPlayer))
			pRealm->DelPlayer(pPlayer);
	}
	if (g_objHero.GetID() == pRealm->GetOwner())
		setOwner.insert(&g_objHero);
	if (pRealm->IsMember(&g_objHero))
	{
		if (!pRealm->HasPlayer(&g_objHero))
		{
			setMember.insert(&g_objHero);
			pRealm->AddPlayer(&g_objHero);
		}
	}
	else if (pRealm->HasPlayer(&g_objHero))
		pRealm->DelPlayer(&g_objHero);
}

void CRealmSet::Process(void)
{
	if (m_setRealm.empty() && m_setRealmNoCell.empty())
		return;
	SET_REALMPLAYER setOwner;
	SET_REALMPLAYER setMember;
	std::vector<CRealm*>::iterator it;
	for (it = m_setRealm.begin(); it != m_setRealm.end(); it++)
	{
		CRealm* pRealm = *it;
		if (!pRealm)
			continue;
		if (!g_objGameMap.Outof9Block(g_objHero.GetAlignPos(), pRealm->GetCenter())
			&& !g_objPlayerSet.GetPlayer(pRealm->GetNpcID(), false))
		{
			CMyPos posNpc = pRealm->GetCenter();
			posNpc.x += 1;
			CPlayer* pPlayer = new CPlayer;
			pPlayer->Create(pRealm->GetLook(), _ROLE_VIEW_TASKNPC);
			pPlayer->SetPos(posNpc);
			pPlayer->SetID(pRealm->GetNpcID());
			pPlayer->SetRoleType(125);
			NpcTypeInfo* pInfo = RoleDataQuery()->GetNpcTypeInfo(pRealm->GetLook() / 10);
			if (pInfo)
			{
				pPlayer->m_objEffect.Add(pInfo->szEffectIndex, false, 0, pPlayer->GetLook(), false);
				pPlayer->SetZoomPercent(pInfo->nZoomPercent);
			}
			const RealmRecord* pTalent = MyGameDataImpQuery()->GetMagicFieldByType(pRealm->GetType());
			if (pTalent)
			{
				TalentInfo* pTalentInfo = RoleDataQuery()->GetTalentInfo(pTalent->id);
				if (pTalentInfo)
					pPlayer->SetName(pTalentInfo->strName.c_str());
			}
			g_objPlayerSet.AddPlayer(pPlayer);
		}
		this->Notify(pRealm);
		this->UpdatePlayers(pRealm, setOwner, setMember);
	}
	for (it = m_setRealmNoCell.begin(); it != m_setRealmNoCell.end(); it++)
	{
		CRealm* pRealm = *it;
		if (!pRealm)
			continue;
		this->Notify(pRealm);
		this->UpdatePlayers(pRealm, setOwner, setMember);
	}
	SET_REALMPLAYER::iterator iter;
	for (iter = setOwner.begin(); iter != setOwner.end(); iter++)
	{
		CPlayer* pPlayer = *iter;
		if (pPlayer && !pPlayer->m_objEffect.TestEffect("RealmSign"))
			pPlayer->m_objEffect.Add("RealmSign", false, 0, pPlayer->GetLook(), false);
	}
	for (iter = setMember.begin(); iter != setMember.end(); iter++)
	{
		CPlayer* pPlayer = *iter;
		if (pPlayer && !pPlayer->m_objEffect.TestEffect("Realm02"))
			pPlayer->m_objEffect.Add("Realm02", false, 0, pPlayer->GetLook(), false);
	}
}

void CRealmSet::Notify(CRealm* pRealm)
{
	if (!pRealm)
		return;
	if (pRealm->IsMember(&g_objHero))
	{
		if (m_pObserver)
			m_pObserver->OnEnter(pRealm->GetType(), pRealm->GetID());
	}
	else if (m_pObserver)
		m_pObserver->OnLeave(pRealm->GetType(), pRealm->GetID());
}

void CRealmSet::Show(void)
{
	for (DWORD i = 0; i < m_setRealm.size(); i++)
	{
		if (m_setRealm[i])
			m_setRealm[i]->ShowEffect();
	}
}

CRealm* CRealmSet::GetByIndex(int nIndex)
{
	int nAmountNoCell = m_setRealmNoCell.size();
	int nAmount = m_setRealm.size();
	if (nIndex < 0 || nIndex >= nAmount + nAmountNoCell)
		return NULL;
	if (nIndex >= nAmountNoCell)
		return m_setRealm[nIndex - nAmountNoCell];
	return m_setRealmNoCell[nIndex];
}

int CRealmSet::GetAmount(void)
{
	return m_setRealmNoCell.size() + m_setRealm.size();
}
