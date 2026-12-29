#include "SynTotem.h"
#include "AllMsg.h"
#include "Hero.h"
#include "Item.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "3DRoleDataEx.h"
#include "Msg2058.h"
#include <stdio.h>

ISynTotem* SynTotemQuery()
{
	return CSynTotem::GetInstance();
}

ISynTotem* CSynTotem::GetInstance()
{
	static CSynTotem s_objSynTotem;
	return &s_objSynTotem;
}

CSynTotem::CSynTotem()
{
	m_nData94	=0;
	this->Reset();
	this->ResetRank();
}

CSynTotem::~CSynTotem()
{
}

void CSynTotem::CheckBattleAdd()
{
	if (m_nDataE8 == 0)
		return;
	if (m_nDataF0 == 1)
		return;
	m_nDataF0	=1;

	if ((USHORT)g_objHero.GetSyndicateRank() < 900)
		return;
	if (this->GetData94() >= 64)
		return;

	BattleAddInfo* pInfo = RoleDataQueryEx()->GetBattleAddInfo();
	if (pInfo->dwNew == 1)
	{
		pInfo->dwNew	=0;
		::PostCmd(CMD_NORMAL + 434, 64 - this->GetData94());
	}
}

void CSynTotem::AddMsg(const std::string* pStr)
{
	if (!pStr)
		return;
	m_setMsg.push_back(*pStr);
}

SynTotemItemInfo* CSynTotem::GetItemInfo()
{
	return &m_infoItem;
}

void CSynTotem::AddItemInfo(const SynTotemItemInfo* pInfo)
{
	if (!pInfo)
		return;

	for (VEC_SYNTOTEMITEMFLAG::iterator it = m_setItemFlag.begin(); it != m_setItemFlag.end(); it++)
	{
		if (it->idItem == pInfo->idItem && it->dwData == 0)
			return;
	}
	m_setItemInfo.push_back(*pInfo);
}

void CSynTotem::SendMsg2058(OBJID idItem)
{
	CMsg2058 msg;
	msg.Create(idItem, 1);
	msg.Send();
}

BOOL CSynTotem::HasItemFlag(OBJID idItem, DWORD )
{
	for (VEC_SYNTOTEMITEMFLAG::iterator it = m_setItemFlag.begin(); it != m_setItemFlag.end(); it++)
	{
		if (it->idItem == idItem && it->dwData == 1)
			return TRUE;
	}
	return FALSE;
}

void CSynTotem::CheckItemFlag()
{
	if (!g_objHero.GetSydicateID())
	{
		if (m_setItemFlag.size() != 0)
		{
			m_setItemFlag.clear();
			::PostCmd(CMD_NORMAL + 433, 0);
		}
		return;
	}
	for (VEC_SYNTOTEMITEMFLAG::iterator it = m_setItemFlag.begin(); it != m_setItemFlag.end(); it++)
	{
		if (it->dwData == 1 && g_objHero.GetItem(it->idItem, true))
			this->SendMsg2058(it->idItem);
	}
}

void CSynTotem::SetItemFlag(OBJID idItem, DWORD dwData)
{
	for (VEC_SYNTOTEMITEMFLAG::iterator it = m_setItemFlag.begin(); it != m_setItemFlag.end(); it++)
	{
		if (it->idItem == idItem)
			it->dwData	=dwData;
	}
}

void CSynTotem::Reset()
{
	m_nDataE4	=0;
	m_nDataE8	=0;
	m_nDataEC	=0;
	m_setItemFlag.clear();
	m_setItemInfo.clear();
	m_setMsg.clear();
	m_nDataF0	=0;
}

int CSynTotem::GetDataE4()
{
	return m_nDataE4;
}

void CSynTotem::SetDataE4(int nData)
{
	m_nDataE4	=nData;
}

void CSynTotem::SetDataE8(int nData)
{
	m_nDataE8	=nData;
}

void CSynTotem::Empty9(DWORD dwData)
{
}

void CSynTotem::Process()
{
	this->CheckBattleAdd();

	if (m_nDataE8 == 1 && m_setMsg.size() != 0)
	{
		for (DWORD i = 0; i < m_setMsg.size(); i++)
		{
			std::string str = m_setMsg[i];
			g_objGameMsg.AddMsg(str.c_str());
		}
		m_setMsg.clear();
	}

	if (this->GetDataE4() != 1
			&& m_nDataE8 != 0
			&& m_setItemInfo.size() != 0)
	{
		m_infoItem	=m_setItemInfo[0];
		m_setItemInfo.pop_front();
		this->SetDataE4(1);
		this->CheckItemInfo();
	}
}

void CSynTotem::AddRank(const SynTotemRank* pInfo)
{
	if (!pInfo)
		return;
	m_setRank.push_back(*pInfo);
}

SynTotemRank* CSynTotem::GetRank(int nIndex)
{
	if (nIndex < 0 || (DWORD)nIndex >= m_setRank.size())
		return NULL;
	return &m_setRank[nIndex];
}

void CSynTotem::ClearRank()
{
	m_setRank.clear();
}

int CSynTotem::GetRankAmount()
{
	return m_setRank.size();
}

void CSynTotem::SendAction2670(DWORD dwData, DWORD dwFirst)
{
	CMsgAction msg;
	if (msg.CreateData(dwFirst, g_objHero.GetID(), dwData, 0x2670))
		msg.Send();
}

int CSynTotem::GetData94()
{
	return m_nData94;
}

void CSynTotem::SetData94(int nData)
{
	m_nData94	=nData;
}

void CSynTotem::SendDataArrayCC(DWORD dwData)
{
	CMsgDataArray msg;
	DWORD dwArray	=dwData;
	if (msg.Create(204, 1, &dwArray))
		msg.Send();
}

void CSynTotem::SetData9C(const SynTotemData9C* pData)
{
	if (!pData)
		return;
	m_data9C	=*pData;
	::PostCmd(CMD_NORMAL + 422, m_data9C.dwData0);
}

SynTotemData9C* CSynTotem::GetData9C()
{
	return &m_data9C;
}

void CSynTotem::SendDataArrayCB(OBJID idItem)
{
	CMsgDataArray msg;
	DWORD dwArray	=idItem;
	if (msg.Create(203, 1, &dwArray))
		msg.Send();

	CItem* pItem = g_objHero.GetItem(idItem, true);
	if (pItem)
	{
		unsigned char ucFlag = pItem->GetData05();
		if (ucFlag)
		{
			pItem->SetData05(0);
			::PostCmd(CMD_FLASHITEM, 1);
		}
	}
}

void CSynTotem::SendAction2672(DWORD dwData)
{
	CMsgAction msg;
	if (msg.Create(1, 1, dwData, 0x2672))
		msg.Send();
}

void CSynTotem::SendAction2676(DWORD dwFirst, DWORD dwData)
{
	CMsgAction msg;
	if (msg.Create(dwFirst, 1, dwData, 0x2676))
		msg.Send();
}

void CSynTotem::SetDataA8(DWORD dwData)
{
	m_dwDataA8	=dwData;
}

void CSynTotem::SetDataAC(DWORD dwData)
{
	m_dwDataAC	=dwData;
}

DWORD CSynTotem::GetDataA8()
{
	return m_dwDataA8;
}

DWORD CSynTotem::GetDataAC()
{
	return m_dwDataAC;
}

int CSynTotem::GetDataB0()
{
	return m_nDataB0;
}

void CSynTotem::SetDataB0(int nData)
{
	m_nDataB0	=nData;
}

int CSynTotem::GetActiveFund()
{
	if (m_nDataB0 >= 29)
		return 30000000;
	if (m_nDataB0 >= 25)
		return 25000000;
	if (m_nDataB0 >= 19)
		return 20000000;
	if (m_nDataB0 >= 13)
		return 15000000;
	return m_nDataB0 < 8 ? 5000000 : 10000000;
}

void CSynTotem::CheckItemInfo()
{
	CItem* pItem = g_objHero.GetItem(m_infoItem.idItem, true);
	if (!pItem)
	{
		this->SetDataE4(0);
		return;
	}
	CItem::EudemonInfo* pEudemon = pItem->QueryEudemonInfo();
	if (!pEudemon
			|| (int)pEudemon->m_dwData2B0 < 500
			|| pItem->GetData28() != 0
			|| !g_objHero.GetSydicateID())
	{
		this->UnlistItem(pItem);
		this->SetDataE4(0);
		return;
	}

	if (!m_infoItem.ucData0C)
	{
		if (((USHORT)g_objHero.GetSyndicateRank() == 1000 || (USHORT)g_objHero.GetSyndicateRank() == 990)
				&& m_infoItem.nData08 <= 100 && m_infoItem.nData08 != 0)
		{
			char szMsg[256]	="";
			sprintf(szMsg, GameDataSetQuery()->GetStr(129413), pItem->GetMonsterName());
			g_objHero.SetActionMessage(szMsg);
			::PostCmd(CMD_ACTION_MESSAGEBOX, 0);
		}
		this->UnlistItem(pItem);
		this->SetDataE4(0);
		return;
	}

	if (m_infoItem.ucData0D)
	{
		this->UnlistItem(pItem);
		this->SetDataE4(0);
		return;
	}

	int nMark = pItem->QueryEudemonInfo() ? (int)pItem->QueryEudemonInfo()->m_dwData2B0 : 0;
	if (m_infoItem.nData10 >= nMark)
	{
		this->UnlistItem(pItem);
		this->SetDataE4(0);
		return;
	}

	for (VEC_SYNTOTEMITEMFLAG::iterator it = m_setItemFlag.begin(); it != m_setItemFlag.end(); it++)
	{
		if (it->idItem == pItem->GetID())
		{
			this->SetDataE4(0);
			return;
		}
	}

	SynTotemItemFlag info;
	info.idItem	=pItem->GetID();
	info.dwData	=1;
	m_setItemFlag.push_back(info);
	::PostCmd(CMD_NORMAL + 433, 0);
	this->SetDataE4(0);
}

void CSynTotem::UnlistItem(CItem* pItem)
{
	if (this->HasItemFlag(pItem->GetID(), 0))
	{
		this->SetItemFlag(pItem->GetID(), 0);
		::PostCmd(CMD_NORMAL + 433, pItem->GetID());
	}
}

void CSynTotem::SendAction2679(DWORD dwData, OBJID idUser)
{
	CMsgAction msg;
	if (msg.CreateData(1, idUser, dwData, 0x2679))
		msg.Send();
}

void CSynTotem::SendAction267A(DWORD dwData, DWORD dwFirst, OBJID idUser)
{
	CMsgAction msg;
	if (msg.CreateData(dwFirst, idUser, dwData, 0x267A))
		msg.Send();
}

void CSynTotem::SetData98(DWORD dwData)
{
	m_dwData98	=dwData;
}

DWORD CSynTotem::GetData98()
{
	return m_dwData98;
}

void CSynTotem::SendAction266F(DWORD dwData)
{
	CMsgAction msg;
	if (msg.Create(1, 1, dwData, 0x266F))
		msg.Send();
}

void CSynTotem::AddEudemon(int nKey, const SynTotemEudemon& info)
{
	MAP_SYNTOTEMEUDEMON::iterator it = m_mapEudemon.find(nKey);
	if (it != m_mapEudemon.end())
	{
		it->second.push_back(info);
		return;
	}

	VEC_SYNTOTEMEUDEMON setEudemon;
	setEudemon.push_back(info);
	m_mapEudemon[nKey]	=setEudemon;
}

void CSynTotem::ClearEudemon(int nKey)
{
	MAP_SYNTOTEMEUDEMON::iterator it = m_mapEudemon.find(nKey);
	if (it != m_mapEudemon.end())
		it->second.clear();
}

void CSynTotem::ClearAllEudemon()
{
	for (MAP_SYNTOTEMEUDEMON::iterator it = m_mapEudemon.begin(); it != m_mapEudemon.end(); it++)
		it->second.clear();
	m_mapEudemon.clear();
}

bool CSynTotem::HasEudemon(int nKey)
{
	return m_mapEudemon.find(nKey) != m_mapEudemon.end();
}

SynTotemEudemon* CSynTotem::FindEudemon(int nKey, OBJID idKey)
{
	MAP_SYNTOTEMEUDEMON::iterator it = m_mapEudemon.find(nKey);
	if (it == m_mapEudemon.end())
		return NULL;

	for (VEC_SYNTOTEMEUDEMON::iterator itEud = it->second.begin(); itEud != it->second.end(); itEud++)
	{
		if (itEud->idKey == idKey)
			return &(*itEud);
	}
	return NULL;
}

int CSynTotem::GetTotemPower(USHORT usType)
{
	return (int)RoleDataQueryEx()->GetTotemPower(usType) * m_nData94 / 100;
}

void CSynTotem::ResetRank()
{
	this->ClearRank();
}
