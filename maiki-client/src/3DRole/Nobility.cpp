#include "Nobility.h"
#include "AllMsg.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "GameDataSet.h"

const __int64	USERSTATUS_DATA62	=0x4000000000000000;
const __int64	USERSTATUS_DATA63	=(__int64)0x8000000000000000;

INobility* CNobility::GetInstance()
{
	static CNobility s_objNobility;
	return &s_objNobility;
}

INobility* NobilityQuery()
{
	return CNobility::GetInstance();
}

CNobility::CNobility()
{
	this->Reset();
}

CNobility::~CNobility()
{
}

void CNobility::Reserved0()
{
}

NobilityInfo* CNobility::GetInfo()
{
	return &m_infoNobility;
}

int CNobility::GetLastRank()
{
	return m_nLastRank;
}

void CNobility::SetInfo(const NobilityInfo* pInfo)
{
	m_nLastRank	=m_infoNobility.nRank;
	if (pInfo)
		m_infoNobility	=*pInfo;
}

void CNobility::Reset()
{
	m_infoNobility.i64Donation	=0;
	m_infoNobility.nRank		=0;
	m_infoNobility.nTitle		=0;
	m_dwData08	=0;
	m_nLastRank	=0;
	m_dwData04	=0;
	m_ucDataD8	=0;
	this->ClearRank();
	this->ResetCastle();
	memset(m_i64DataE0, 0, sizeof(m_i64DataE0));
}

void CNobility::ClearRank()
{
	m_setRank.clear();
}

void CNobility::SendDataArrayD3(DWORD dwData)
{
	DWORD dwArray	=dwData;
	CMsgDataArray msg;
	if (msg.Create(211, 1, &dwArray))
		msg.Send();
}

void CNobility::AddRank(const NobilityRankInfo* pInfo)
{
	if (!pInfo)
		return;
	m_setRank.push_back(*pInfo);
}

NobilityRankInfo* CNobility::GetRankByIndex(int nIndex)
{
	if (m_setRank.size() == 0)
		return NULL;
	if (nIndex < 0 || (UINT)nIndex >= m_setRank.size())
		return NULL;
	return &m_setRank[nIndex];
}

void CNobility::QueryRank(DWORD dwPage)
{
	CMsg2060 msg;
	if (msg.Create(2, 0, dwPage))
		msg.Send();
}

int CNobility::GetRankAmount()
{
	return m_setRank.size();
}

void CNobility::SetData04(DWORD dwData)
{
	m_dwData04	=dwData;
}

void CNobility::SetDataE0(int nIndex, __int64 i64Data)
{
	if (nIndex >= 0 && nIndex < 6)
		m_i64DataE0[nIndex]	=i64Data;
}

__int64 CNobility::GetDataE0(int nIndex)
{
	if (nIndex >= 0 && nIndex < 6)
		return m_i64DataE0[nIndex];
	return 0;
}

void CNobility::SendMsgNameA5()
{
	CMsgName msg;
	if (msg.Create(165, "", 0))
		msg.Send();
}

void CNobility::SendDataArrayD6(DWORD dwData)
{
	CMsgDataArray msg;
	if (msg.Create(214, 1, &dwData))
		msg.Send();
}

BOOL CNobility::HasDataE0()
{
	if (m_i64DataE0[0] != 0)
		return true;
	return false;
}

void CNobility::SendMsgNameA6()
{
	CMsgName msg;
	if (msg.Create(166, "", 0))
		msg.Send();
}

void CNobility::SendMsgNameB2()
{
	CMsgName msg;
	if (msg.Create(178, "", 0))
		msg.Send();
}

bool CNobility::TestHeroStatus62()
{
	return g_objHero.TestStatus(USERSTATUS_DATA62) != 0;
}

NobilityInfo6C* CNobility::GetInfo6C()
{
	return &m_info6C;
}

void CNobility::ResetCastle()
{
	m_infoCastle.strText	="";
	m_infoCastle.strName	="";
	m_infoCastleMap.dwData18	=0;
	m_infoCastleMap.dwData28	=0;
	m_infoCastleMap.dwData1C	=0;
	m_infoCastleMap.dwData2C	=0;
	m_infoCastleMap.dwData10	=0;
	m_infoCastleMap.strName		="";
	m_infoBattle.dwData58	=0;
	m_infoBattle.dwBattle	=0;
	m_infoBattle.dwBegin	=0;
	m_infoBattle.dwDuration	=0;
	m_infoBattle.dwData68	=0;
	m_info6C.dwData0		=0;
	m_info6C.dwData4		=0;
	m_dwData54				=0;
}

void CNobility::SetInfo6C(const NobilityInfo6C* pInfo)
{
	if (pInfo)
		m_info6C	=*pInfo;
}

void CNobility::ShowBattle()
{
	if (!g_objHero.TestStatus(USERSTATUS_DATA63))
		return;
	DWORD dwDuration	=m_infoBattle.dwDuration;
	int nLeft	=(int)(m_infoBattle.dwBegin + dwDuration - ::TimeGet());
	if (dwDuration == 0)
		return;
	if (m_infoBattle.dwBattle == 0)
		return;
	if (nLeft < 0)
		return;

	int nPosX	=strtol(GameDataSetQuery()->GetStr(121016), NULL, 10);
	int nPosY	=strtol(GameDataSetQuery()->GetStr(121017), NULL, 10);
	int nStep	=strtol(GameDataSetQuery()->GetStr(121018), NULL, 10);
	if (nPosX == 0)
		nPosX	=200;
	if (nPosY == 0)
		nPosY	=200;
	if (nStep == 0)
		nStep	=30;
	char szNum[64]	="";

	IAni* pAni	=GameDataSetQuery()->GetDataAni("ani/control.ani", "negative", EXIGENCE_IMMEDIATE, 30000);
	if (pAni)
		pAni->Show(0, nPosX, nPosY, 0, 0);

	pAni	=GameDataSetQuery()->GetDataAni("ani/control.ani", "BattleNum", EXIGENCE_IMMEDIATE, 30000);
	if (pAni)
	{
		sprintf(szNum, "%d", m_infoBattle.dwBattle);
		int nX	=nPosX + nStep;
		for (UINT i = 0; i < strlen(szNum); i++)
		{
			pAni->Show(szNum[i] - '0', nX, nPosY, 0, 0);
			nX	+=nStep;
		}
	}

	nPosX	=strtol(GameDataSetQuery()->GetStr(121019), NULL, 10);
	nPosY	=strtol(GameDataSetQuery()->GetStr(121020), NULL, 10);
	nStep	=strtol(GameDataSetQuery()->GetStr(121021), NULL, 10);
	if (nPosX == 0)
		nPosX	=230;
	if (nPosY == 0)
		nPosY	=230;
	if (nStep == 0)
		nStep	=30;

	pAni	=GameDataSetQuery()->GetDataAni("ani/control.ani", "TimeNum", EXIGENCE_IMMEDIATE, 30000);
	if (!pAni)
		return;
	sprintf(szNum, "%d", nLeft / 1000);
	int nX	=nPosX + nStep;
	for (UINT i = 0; i < strlen(szNum); i++)
	{
		pAni->Show(szNum[i] - '0', nX, nPosY, 0, 0);
		nX	+=nStep;
	}
}

void CNobility::SetBattle(DWORD dwDuration, DWORD dwBattle, DWORD dwBegin, DWORD dwData68)
{
	m_infoBattle.dwDuration	=dwDuration;
	m_infoBattle.dwBattle	=dwBattle;
	m_infoBattle.dwBegin	=dwBegin;
	m_infoBattle.dwData68	=dwData68;
}

NobilityBattleInfo* CNobility::GetBattleInfo()
{
	return &m_infoBattle;
}

bool CNobility::TestHeroStatus63()
{
	return g_objHero.TestStatus(USERSTATUS_DATA63) != 0;
}

void CNobility::SetData54(DWORD dwData)
{
	m_dwData54	=dwData;
}

NobilityCastleInfo* CNobility::GetCastleInfo()
{
	return &m_infoCastle;
}

void CNobility::SetCastleInfo(const NobilityCastleInfo* pInfo)
{
	if (!pInfo)
		return;
	m_infoCastle.strText	=pInfo->strText;
	m_infoCastle.strName	=pInfo->strName;
	m_infoCastle.dwData20	=pInfo->dwData20;
	m_infoCastle.dwData24	=pInfo->dwData24;
}

NobilityInfo40* CNobility::GetInfo40()
{
	return &m_info40;
}

void CNobility::SetInfo40(const NobilityInfo40* pInfo)
{
	if (pInfo)
	{
		m_info40.dwData10	=pInfo->dwData10;
		m_info40.strName	=pInfo->strName;
	}
	::PostCmd(CMD_NORMAL + 448, 0);
}

void CNobility::SendMsg1032Act11()
{
	CMsg1032 msg;
	if (msg.Create(0x11, g_objHero.GetID(), 0, 0, 0, 0, 0))
		msg.Send();
}

void CNobility::SendMsg1032Act0C()
{
	CMsg1032 msg;
	if (msg.Create(0x0C, g_objHero.GetID(), 0, 0, 0, 0, g_objHero.m_dwData1680))
		msg.Send();
}

NobilityCastleMapInfo* CNobility::GetCastleMapInfo()
{
	return &m_infoCastleMap;
}

void CNobility::SetCastleMapInfo(const NobilityCastleMapInfo* pInfo)
{
	if (!pInfo)
		return;
	m_infoCastleMap.dwData18	=pInfo->dwData18;
	m_infoCastleMap.dwData1C	=pInfo->dwData1C;
	m_infoCastleMap.dwData20	=pInfo->dwData20;
	m_infoCastleMap.dwData24	=pInfo->dwData24;
	m_infoCastleMap.dwData28	=pInfo->dwData28;
	m_infoCastleMap.dwData2C	=pInfo->dwData2C;
	m_infoCastleMap.dwData10	=pInfo->dwData10;
	m_infoCastleMap.strName		=pInfo->strName;
	m_infoCastleMap.dwData30	=pInfo->dwData30;
}

void CNobility::PostCastleMap()
{
	::PostCmd(CMD_NORMAL + 447, 0);
}

void CNobility::SendMsg1032Act06()
{
	CMsg1032 msg;
	if (msg.Create(6, g_objHero.GetID(), 0, 0, 0, 0, g_objHero.m_dwData1680))
		msg.Send();
}

void CNobility::SendMsg1032Act05(BYTE ucData)
{
	CMsg1032 msg;
	if (msg.Create(5, g_objHero.GetID(), 0, ucData, 0, 0, g_objHero.m_dwData1680))
		msg.Send();
}

bool CNobility::IsCastleMapOwner()
{
	OBJID idHero	=g_objHero.GetID();
	return this->GetCastleMapInfo()->dwData10 == idHero;
}

void CNobility::SendMsg1032Act0B(BYTE ucData)
{
	CMsg1032 msg;
	if (msg.Create(0x0B, g_objHero.GetID(), 0, ucData, 0, 0, g_objHero.m_dwData1680))
		msg.Send();
}

void CNobility::SendMsg1032Act07()
{
	CMsg1032 msg;
	if (msg.Create(7, g_objHero.GetID(), 0, 0, 0, 0, g_objHero.m_dwData1680))
		msg.Send();
}

void CNobility::SendMsg1032Act09(DWORD dwData)
{
	CMsg1032 msg;
	if (msg.Create(9, g_objHero.GetID(), 0, 0, 0, dwData, g_objHero.m_dwData1680))
		msg.Send();
}

void CNobility::SendMsg1032Act08(DWORD dwData, BYTE ucData)
{
	CMsg1032 msg;
	if (msg.Create(8, g_objHero.GetID(), 0, ucData, 0, dwData, g_objHero.m_dwData1680))
		msg.Send();
}

void CNobility::SendMsg1032Act10()
{
	CMsg1032 msg;
	if (msg.Create(0x10, g_objHero.GetID(), 0, 0, 0, 0, g_objHero.m_dwData1680))
		msg.Send();
}

NobilityInfo30* CNobility::GetInfo30()
{
	return &m_info30;
}

void CNobility::SetInfo30(const NobilityInfo30* pInfo)
{
	if (!pInfo)
		return;
	m_info30	=*pInfo;
	::PostCmd(CMD_NORMAL + 449, 0);
}

void CNobility::SendMsg1032Act12()
{
	CMsg1032 msg;
	if (msg.Create(0x12, g_objHero.GetID(), 0, 0, 0, 0, g_objHero.m_dwData1680))
		msg.Send();
}

void CNobility::AddZoomNum(OBJID idRole, int nNum)
{
	CPlayer* pPlayer	=g_objPlayerSet.GetPlayer(idRole, true);
	if (!pPlayer)
		return;
	if (idRole == g_objHero.GetID())
		pPlayer	=&g_objHero;
	if (!pPlayer)
		return;
	OBJID id	=pPlayer->GetID();
	if ((id >= PLAYER_ID_FIRST && id <= PLAYER_ID_LAST) || (id >= CALLPETID_FIRST && id <= CALLPETID_LAST))
		pPlayer->AddZoomNum(nNum, 5, 0xFF0000FF, 0, 0);
	else
		pPlayer->AddZoomNum(nNum, 2, 0xFF0000FF, 0, 0);
}

BYTE CNobility::GetDataD8()
{
	return m_ucDataD8;
}

void CNobility::SetDataD8(BYTE ucData)
{
	m_ucDataD8	=ucData;
}

void CNobility::SetData08(DWORD dwData)
{
	m_dwData08	=dwData;
}

DWORD CNobility::GetData08()
{
	return m_dwData08;
}

DWORD CNobility::GetData04()
{
	return m_dwData04;
}

DWORD CNobility::GetData54()
{
	return m_dwData54;
}
