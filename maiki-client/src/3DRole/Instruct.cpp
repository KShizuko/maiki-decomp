#include "Instruct.h"
#include "AllMsg.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "3DRoleDataEx.h"
#include "Nobility.h"
#include "CorpsWar.h"
#include "FeatureHub.h"
#include <math.h>

CInstruct::CInstruct()
{
	this->ResetData08();
	this->Reset();
}

CInstruct::~CInstruct()
{
}

CInstruct* CInstruct::GetInstance()
{
	static CInstruct s_objInstruct;
	return &s_objInstruct;
}

CInstruct* InstructQuery()
{
	return CInstruct::GetInstance();
}

void CInstruct::ResetData08()
{
	m_dwData08	=0;
	::PostCmd(CMD_NORMAL + 895, 0);
}

void CInstruct::Reset()
{
	m_ucData04		=0;
	m_dwData1C		=0;
	m_dwData10		=0;
	m_nVipTimes		=0;
	m_nTitleTimes	=0;
	m_nData2C		=9999;
	m_dwData08		=0;
	m_dwTime60		=0;
	m_bShowBy		=0;
	m_nData4C		=0;
	m_nData50		=0;
	m_dwTime5C		=0;
	m_nData68		=0;
	m_dwTime6C		=0;
	m_bData70		=0;
	m_dwData20		=0;
	m_idTeacher		=0;
	m_nData54		=0;
	m_dwTime58		=0;
	m_dwData74		=0;
	m_setName.clear();
	m_dwData30		=0;
	m_dwMask8C		=0xFFFFFFFF;
	m_dwMask90		=0xFFFFFFFF;
	m_dwMask94		=0xFFFFFFFF;
	m_ucData88		=0;
	m_dwFlag		=2;
	m_dwData34		=0;
	m_dwData38		=0;
	m_strData3C		="";
	m_ucData71		=0;
	this->ClearInfo();
}

void CInstruct::SetData1C(DWORD dwData)
{
	m_dwData1C	=dwData;
}

DWORD CInstruct::GetData10()
{
	return m_dwData10;
}

int CInstruct::GetExtraTimes()
{
	int nTimes[7];
	if (g_objHero.GetLev() >= 100)
	{
		const NobilityInfo* pTitle = g_objHero.QueryNobility()->GetInfo();
		if (pTitle && pTitle->nTitle >= 1 && pTitle->nTitle <= 7)
		{
			int nTitle		=pTitle->nTitle;
			nTimes[0] = 400; nTimes[1] = 400; nTimes[2] = 300; nTimes[3] = 200; nTimes[4] = 200; nTimes[5] = 100; nTimes[6] = 100;
			m_nTitleTimes	=nTimes[nTitle - 1];
		}
		int nVip	=(int)g_objHero.GetData6298()->GetData();
		nTimes[0] = 100; nTimes[1] = 100; nTimes[2] = 100; nTimes[3] = 200; nTimes[4] = 200; nTimes[5] = 300;
		if (nVip >= 1)
			m_nVipTimes	=nTimes[nVip - 1];
	}
	return m_nTitleTimes + m_nVipTimes;
}

void CInstruct::GetExtraTimesInfo(int* pnVipTimes, int* pnTitleTimes)
{
	*pnVipTimes		=0;
	*pnTitleTimes	=0;
	if (g_objHero.GetLev() < 100)
		return;

	INobility* pNobility = g_objHero.QueryNobility();
	if (!pNobility)
		return;
	const NobilityInfo* pTitle = pNobility->GetInfo();
	int nTimes[7];
	if (pTitle && pTitle->nTitle >= 1 && pTitle->nTitle <= 7)
	{
		int nTitle		=pTitle->nTitle;
		nTimes[0] = 400; nTimes[1] = 400; nTimes[2] = 300; nTimes[3] = 200; nTimes[4] = 200; nTimes[5] = 100; nTimes[6] = 100;
		*pnTitleTimes	=nTimes[nTitle - 1];
	}
	int nVip	=(int)g_objHero.GetData6298()->GetData();
	nTimes[0] = 100; nTimes[1] = 100; nTimes[2] = 100; nTimes[3] = 200; nTimes[4] = 200; nTimes[5] = 300;
	if (nVip >= 1 && nVip <= 6)
		*pnVipTimes	=nTimes[nVip - 1];
}

void CInstruct::SetData10(DWORD dwData)
{
	m_dwData10	=dwData;
}

int CInstruct::GetLegionTimes()
{
	int nTimes[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
	int nRank = g_objHero.GetSyndicateSynRank();
	if (nRank <= 1)
		return 0;
	int nLeft = nTimes[nRank - 1] - m_nData2C;
	return (nLeft < 0) ? 0 : nLeft;
}

void CInstruct::ClearInfo()
{
	memset(m_ucDigit8C, 0, sizeof(m_ucDigit8C));
	memset(m_ucDigit90, 0, sizeof(m_ucDigit90));
	memset(m_ucDigit94, 0, 8);
	m_setInfoC8.clear();
	m_setInfo98.clear();
	m_setInfoB8.clear();
	m_setInfoA8.clear();
}

void CInstruct::LoadMask8C(DWORD dwMask)
{
	if (dwMask == 0xFFFFFFFF)
		return;

	char szMask[128] = "";
	_itoa(dwMask, szMask, 2);
	const char* pszDigit = szMask;
	for (int i = 31, nBase = 0; i > -1; i--, nBase += 100)
	{
		char szDigit[2] = {0, 0};
		if ((DWORD)(i + 1) <= strlen(szMask))
			strncpy(szDigit, pszDigit++, 1);
		else
			strncpy(szDigit, "0", 1);
		szDigit[1]	=0;
		m_ucDigit8C[i]	=(BYTE)atoi(szDigit);
		const VEC_INSTRUCTINFO* pSet	=MyGameDataImpQuery()->GetToDoList(13100 - nBase);
		if (!pSet)
			continue;
		InstructInfo* pInfo = this->FindInfo(pSet);
		if (!pInfo)
			continue;
		pInfo->dwFlag	=0;
		pInfo->dwFlag	|=0x10;
		if (dwMask & (1 << i))
		{
			pInfo->dwFlag	|=2;
			m_setInfo98.push_back(pInfo);
		}
		else if (this->CheckInfo(pInfo))
		{
			pInfo->dwFlag	|=4;
			m_setInfoB8.push_back(pInfo);
		}
		else
		{
			pInfo->dwFlag	|=8;
			m_setInfoA8.push_back(pInfo);
		}
	}
	::PostCmd(CMD_NORMAL + 951, 0);
}

void CInstruct::LoadMask90(DWORD dwMask)
{
	if (dwMask == 0xFFFFFFFF)
		return;

	char szMask[128] = "";
	sprintf(szMask, "%u", dwMask);
	const char* pszDigit = szMask;
	for (int i = 9, nSet = 20900; nSet > 19900; i--, nSet -= 100)
	{
		char szDigit[2] = {0, 0};
		if ((DWORD)(i + 1) <= strlen(szMask))
			strncpy(szDigit, pszDigit++, 1);
		else
			strncpy(szDigit, "0", 1);
		szDigit[1]	=0;
		int nDigit = atoi(szDigit);
		m_ucDigit90[i]	=(BYTE)nDigit;

		DWORD idSet = 0;
		if (nSet == 20700)
		{
			FeatureHubQuery()->SetData368(nDigit);
			::PostCmd(CMD_NORMAL + 926, 0);
			int nAdd	=FeatureHubQuery()->GetRest368();
			idSet	=nSet + nAdd;
		}
		else
			idSet	=nDigit + nSet;

		const VEC_INSTRUCTINFO* pSet	=MyGameDataImpQuery()->GetToDoList(idSet);
		if (!pSet)
			continue;
		InstructInfo* pInfo = this->FindInfo(pSet);
		if (!pInfo)
			continue;
		pInfo->dwFlag	=0;
		pInfo->dwFlag	|=0x20;
		if ((DWORD)pInfo->ucKey == (DWORD)nDigit)
		{
			pInfo->dwFlag	|=2;
			m_setInfo98.push_back(pInfo);
		}
		else if (this->CheckInfo(pInfo))
		{
			pInfo->dwFlag	|=4;
			m_setInfoB8.push_back(pInfo);
		}
		else
		{
			pInfo->dwFlag	|=8;
			m_setInfoA8.push_back(pInfo);
		}
	}
	::PostCmd(CMD_NORMAL + 951, 0);
}

void CInstruct::LoadMask94(DWORD dwMask)
{
	if (dwMask == 0xFFFFFFFF)
		return;
	if (dwMask > 0xEFFFFFFF)
		return;

	char szMask[128] = "";
	_itoa(dwMask, szMask, 16);
	const char* pszDigit = szMask;
	for (int i = 0, nBase = 0; nBase < 800; i++, nBase += 100)
	{
		char szDigit[2] = {0, 0};
		if ((DWORD)(7 - i) < strlen(szMask))
			strncpy(szDigit, pszDigit++, 1);
		else
			strncpy(szDigit, "0", 1);
		szDigit[1]	=0;
		int nDigit = strtol(szDigit, NULL, 16);
		m_ucDigit94[7 - i]	=(BYTE)nDigit;

		const VEC_INSTRUCTINFO* pSet	=MyGameDataImpQuery()->GetToDoList(nDigit + 30700 - nBase);
		if (!pSet)
			continue;
		InstructInfo* pInfo = this->FindInfo(pSet);
		if (!pInfo)
			continue;
		pInfo->dwFlag	=0;
		pInfo->dwFlag	|=0x40;
		if ((DWORD)pInfo->ucKey == (DWORD)nDigit)
		{
			pInfo->dwFlag	|=2;
			m_setInfo98.push_back(pInfo);
		}
		else if (this->CheckInfo(pInfo))
		{
			pInfo->dwFlag	|=4;
			m_setInfoB8.push_back(pInfo);
		}
		else
		{
			pInfo->dwFlag	|=8;
			m_setInfoA8.push_back(pInfo);
		}
	}
	::PostCmd(CMD_NORMAL + 951, 0);
}

int CInstruct::GetLotteryLeft()
{
	return 20 - m_ucDigit94[0] - m_ucDigit90[1];
}

bool CInstruct::CheckInfo(InstructInfo* pInfo)
{
	if (!pInfo)
		return false;

	bool bOk = true;
	if (pInfo->usMinLev != 0)
		bOk = (g_objHero.GetLev() >= pInfo->usMinLev);
	if (pInfo->usMaxLev != 0)
		bOk &= (g_objHero.GetLev() <= pInfo->usMaxLev);
	if (pInfo->ucData0C != 0)
		bOk &= (g_objHero.GetData11D8() != 0);
	if (pInfo->ucData0F != 0)
	{
		OBJID idSyn = CorpsWarQuery()->GetDataC4();
		bOk &= (idSyn == g_objHero.GetSydicateID());
	}
	if (pInfo->ucData10 != 0)
	{
		DWORD dwDataDDC	=g_objHero.GetDataDD8()->idLink;
		DWORD dwData1444	=g_objHero.GetData1444();
		bOk &= (dwData1444 == dwDataDDC);
	}
	if (pInfo->ucMinVip != 0)
	{
		int nVip	=(int)g_objHero.GetData6298()->GetData();
		bOk &= (nVip >= (int)pInfo->ucMinVip);
	}
	if (pInfo->ucMaxVip != 0)
	{
		int nVip	=(int)g_objHero.GetData6298()->GetData();
		bOk &= (nVip <= (int)pInfo->ucMaxVip);
	}
	if (pInfo->usMinSynRank != 0)
		bOk &= ((unsigned short)g_objHero.GetSyndicateRank() >= pInfo->usMinSynRank);
	if (pInfo->usMaxSynRank != 0)
		bOk &= ((unsigned short)g_objHero.GetSyndicateRank() <= pInfo->usMaxSynRank);
	if (pInfo->usMinData16 != 0)
	{
		unsigned short usDataDE0	=g_objHero.GetDataDD8()->usData;
		bOk &= (usDataDE0 >= pInfo->usMinData16);
	}
	if (pInfo->usMaxData18 != 0)
	{
		unsigned short usDataDE0	=g_objHero.GetDataDD8()->usData;
		bOk &= (usDataDE0 <= pInfo->usMaxData18);
	}
	if (pInfo->ucMaxTitle != 0)
	{
		INobility* pNobility = g_objHero.QueryNobility();
		const NobilityInfo* pTitle = pNobility ? pNobility->GetInfo() : NULL;
		if (pTitle)
			bOk &= (pTitle->nTitle <= (int)pInfo->ucMaxTitle);
	}
	if (pInfo->ucMinTitle != 0)
	{
		INobility* pNobility = g_objHero.QueryNobility();
		const NobilityInfo* pTitle = pNobility ? pNobility->GetInfo() : NULL;
		if (pTitle)
			bOk &= (pTitle->nTitle >= (int)pInfo->ucMinTitle);
	}
	if (pInfo->ucSex != 0)
		bOk &= ((DWORD)g_objHero.GetSex() == (DWORD)pInfo->ucSex);
	if (pInfo->ucProfession != 0)
		bOk &= (g_objHero.GetProfession() == (DWORD)pInfo->ucProfession);
	return bOk;
}

int CInstruct::GetInfoA8Amount()
{
	return m_setInfoA8.size();
}

InstructInfo* CInstruct::GetInfoA8ByIndex(int nIndex)
{
	if (nIndex < 0 || (UINT)nIndex >= m_setInfoA8.size())
		return NULL;
	return m_setInfoA8[nIndex];
}

VEC_INSTRUCTINFO* CInstruct::GetInfoA8Set()
{
	return &m_setInfoA8;
}

int CInstruct::GetInfo98Amount()
{
	return m_setInfo98.size();
}

InstructInfo* CInstruct::GetInfo98ByIndex(int nIndex)
{
	if (nIndex < 0 || (UINT)nIndex >= m_setInfo98.size())
		return NULL;
	return m_setInfo98[nIndex];
}

VEC_INSTRUCTINFO* CInstruct::GetInfo98Set()
{
	return &m_setInfo98;
}

int CInstruct::GetInfoB8Amount()
{
	return m_setInfoB8.size();
}

InstructInfo* CInstruct::GetInfoB8ByIndex(int nIndex)
{
	if (nIndex < 0 || (UINT)nIndex >= m_setInfoB8.size())
		return NULL;
	return m_setInfoB8[nIndex];
}

VEC_INSTRUCTINFO* CInstruct::GetInfoB8Set()
{
	return &m_setInfoB8;
}

void CInstruct::BuildInfoC8()
{
	VEC_INSTRUCTINFO::iterator it;
	for (it = m_setInfoB8.begin(); it != m_setInfoB8.end(); it++)
		m_setInfoC8.push_back(*it);
	for (it = m_setInfo98.begin(); it != m_setInfo98.end(); it++)
		m_setInfoC8.push_back(*it);
}

int CInstruct::GetInfoC8Amount()
{
	return m_setInfoC8.size();
}

InstructInfo* CInstruct::GetInfoC8ByIndex(int nIndex)
{
	if (nIndex < 0 || (UINT)nIndex >= m_setInfoC8.size())
		return NULL;
	return m_setInfoC8[nIndex];
}

bool CInstruct::HasInfoC8()
{
	return m_setInfoC8.size() != 0;
}

void CInstruct::SendMsgName96(OBJID id)
{
	m_idTarget	=id;
	CMsgName msg;
	if (msg.Create(150, NULL, id))
		msg.Send();
}

void CInstruct::SendMsgName97(OBJID id)
{
	m_idTarget	=id;
	CMsgName msg;
	if (msg.Create(151, NULL, id))
		msg.Send();
}

void CInstruct::ShowInstruct(OBJID idPlayer, OBJID idTarget)
{
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idPlayer, true);
	if (pPlayer)
	{
		m_idTeacher	=idPlayer;
		int nDir	=-1;
		if (idPlayer == g_objHero.GetID())
		{
			CPlayer* pTarget = g_objPlayerSet.GetPlayer(idTarget, false);
			if (pTarget)
			{
				CMyPos posTarget;
				pTarget->GetPos(posTarget);
				nDir	=g_objHero.GetDir(posTarget);
			}
		}
		if (pPlayer->GetMount() == 0)
		{
			CCommand cmd;
			cmd.bAddUp		=false;
			cmd.iStatus		=_CMDSTATUS_BEGIN;
			cmd.idTarget	=0;
			cmd.nDir		=nDir;
			cmd.iType		=_COMMAND_EMOTION;
			cmd.nData		=0x107;
			pPlayer->SetCommand(&cmd);
		}
		pPlayer->m_objEffect.Add("instruct", 0, 0, 0, 0);
	}

	CPlayer* pTarget = g_objPlayerSet.GetPlayer(idTarget, true);
	if (pTarget)
	{
		m_idTarget	=idTarget;
		m_bShowBy	=1;
		m_dwTime60	=::TimeGet();
	}
}

OBJID CInstruct::GetData24()
{
	return m_idTarget;
}

void CInstruct::ProcessInstruct()
{
	if (!m_bShowBy)
		return;
	int nSeconds = strtol(GameDataSetQuery()->GetStr(160945), NULL, 10);
	if (::TimeGet() < m_dwTime60 + nSeconds * 1000)
		return;

	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_idTarget, true);
	if (pPlayer)
	{
		int nDir	=-1;
		if (m_idTarget == g_objHero.GetID())
		{
			CPlayer* pTeacher = g_objPlayerSet.GetPlayer(m_idTeacher, false);
			if (pTeacher)
			{
				CMyPos posTeacher;
				pTeacher->GetPos(posTeacher);
				nDir	=g_objHero.GetDir(posTeacher);
			}
		}
		if (pPlayer->GetMount() == 0)
		{
			CCommand cmd;
			cmd.bAddUp		=false;
			cmd.iStatus		=_CMDSTATUS_BEGIN;
			cmd.idTarget	=0;
			cmd.nDir		=nDir;
			cmd.iType		=_COMMAND_EMOTION;
			cmd.nData		=0x7F;
			pPlayer->SetCommand(&cmd);
		}
		pPlayer->m_objEffect.Add("byinstruct", 0, 0, 0, 0);
	}
	m_bShowBy	=0;
}

void CInstruct::SetData4C(int nData)
{
	m_nData4C	=nData;
	m_dwTime58	=::TimeGet();
	m_dwTime5C	=m_dwTime58;
	m_nData54	=m_nData4C / 2;
}

void CInstruct::SetData50(int nData)
{
	m_nData50	=nData;
}

void CInstruct::ProcessData4C()
{
	if (g_objHero.IsDead())
		return;
	if (g_objHero.IsGhost())
		return;
	if (m_nData4C <= 0)
		return;

	if (::TimeGet() - m_dwTime5C > 600000)
	{
		int nData	=m_nData4C - 20;
		m_nData4C	=(nData < 0) ? 0 : nData;
		m_dwTime5C	=::TimeGet();
		m_nData54	=m_nData4C / 2;
		return;
	}
	if (m_nData4C <= 0)
		return;
	if (::TimeGet() - m_dwTime58 > 60000)
	{
		m_nData54--;
		m_dwTime58	=::TimeGet();
	}
}

void CInstruct::GetData4CInfo(DWORD* pData, int* pnData54, float* pfRate)
{
	*pnData54	=m_nData54;
	PlayerLevUpInfo info;
	memset(&info, 0, sizeof(info));
	float fData	=0;
	bool bFound	=g_objHero.GetLevUpInfo(m_nData4C * 10, &info);
	if (bFound)
	{
		pData[0]	=(DWORD)info.i64Sum;
		pData[1]	=(DWORD)(info.i64Sum >> 32);
		fData		=(float)((double)info.nPercent * (double)0.00001f + (double)info.sLevUp);
	}
	__int64 i64Exp = g_objHero.GetExp();
	double dData = (double)fData;
	double dExp = (double)i64Exp;
	__int64 i64Next = g_objHero.GetNextLevelExp(0, (int)g_objHero.GetLev());
	*pfRate	=(float)(dData - dExp / (double)i64Next);
}

void CInstruct::SetData68(int nSeconds)
{
	m_bData70	=1;
	m_nData68	=nSeconds;
	m_dwTime6C	=::TimeGet();
}

int CInstruct::GetData68()
{
	return m_nData68;
}

void CInstruct::Process()
{
	this->ProcessInstruct();
	this->ProcessData68();
	this->ProcessData4C();
	this->ProcessPlayers();
}

void CInstruct::ProcessData68()
{
	if (!m_bData70)
		return;
	if (::TimeGet() < m_dwTime6C + m_nData68 * 1000)
		return;

	g_objHero.QueryInstruct()->SetData1C(3);
	m_bData70	=0;
	int nVipTimes = 0, nTitleTimes = 0;
	this->GetExtraTimesInfo(&nVipTimes, &nTitleTimes);
	char szMsg[256] = "";
	if (nVipTimes > 0)
	{
		int nVip	=(int)g_objHero.GetData6298()->GetData();
		sprintf(szMsg, GameDataSetQuery()->GetStr(160910), nVip, nVipTimes);
		g_objGameMsg.AddMsg(szMsg);
	}
	if (nTitleTimes > 0)
	{
		INobility* pNobility = g_objHero.QueryNobility();
		if (!pNobility)
			return;
		const NobilityInfo* pNobilityInfo = pNobility->GetInfo();
		if (!pNobilityInfo)
			return;
		const ChawDetailInfo* pTitle = RoleDataQueryEx()->GetChawDetail(pNobilityInfo->nTitle);
		if (!pTitle)
			return;
		sprintf(szMsg, GameDataSetQuery()->GetStr(160911), pTitle->strText[0].c_str(), nTitleTimes);
		g_objGameMsg.AddMsg(szMsg);
	}
}

void CInstruct::SendMsgName95()
{
	CMsgName msg;
	if (msg.Create(149, "", 0))
		msg.Send();
}

void CInstruct::SetData2C(int nData)
{
	m_nData2C	=nData;
}

void CInstruct::AddName(const char* pszName)
{
	if (!pszName || strlen(pszName) == 0)
		return;
	m_setName.push_back(std::string(pszName));
}

std::string CInstruct::GetNameByIndex(int nIndex)
{
	if (nIndex >= 0 && (UINT)nIndex < m_setName.size())
		return m_setName[nIndex];
	return std::string((const char*)NULL);
}

int CInstruct::GetNameAmount()
{
	return m_setName.size();
}

void CInstruct::ClearName()
{
	m_setName.clear();
}

void CInstruct::DelName(const char* pszName)
{
	if (!pszName)
		return;
	std::vector<std::string>::iterator it;
	for (it = m_setName.begin(); it != m_setName.end(); it++)
	{
		if (pszName == *it)
		{
			m_setName.erase(it);
			return;
		}
	}
}

void CInstruct::SetData28(OBJID id)
{
	m_idTeacher	=id;
}

OBJID CInstruct::GetData28()
{
	return m_idTeacher;
}

void CInstruct::SendMsgName98()
{
	CMsgName msg;
	if (msg.Create(152, "", 0))
		msg.Send();
}

bool CInstruct::IsNameIn(const char* pszName)
{
	if (!pszName)
		return false;
	std::vector<std::string>::iterator it;
	for (it = m_setName.begin(); it != m_setName.end(); it++)
	{
		if (pszName == *it)
			return true;
	}
	return false;
}

int CInstruct::GetData2C()
{
	return m_nData2C;
}

void CInstruct::SetMask8C(DWORD dwMask)
{
	m_dwMask8C	=dwMask;
	this->ClearInfo();
	this->LoadMask8C(m_dwMask8C);
	this->LoadMask90(m_dwMask90);
	this->LoadMask94(m_dwMask94);
	this->BuildInfoC8();
}

void CInstruct::SetMask90(DWORD dwMask)
{
	m_dwMask90	=dwMask;
	this->ClearInfo();
	this->LoadMask8C(m_dwMask8C);
	this->LoadMask90(m_dwMask90);
	this->LoadMask94(m_dwMask94);
	this->BuildInfoC8();
}

int CInstruct::GetMask90Digit(int nIndex)
{
	if (nIndex < 0 || nIndex >= 10)
		return 0;
	DWORD dwDiv = (DWORD)(int)pow(10.0, (double)nIndex);
	return (m_dwMask90 / dwDiv) % 10;
}

void CInstruct::SetMask94(DWORD dwMask)
{
	m_dwMask94	=dwMask;
	this->ClearInfo();
	this->LoadMask8C(m_dwMask8C);
	this->LoadMask90(m_dwMask90);
	this->LoadMask94(m_dwMask94);
	this->BuildInfoC8();
}

InstructInfo* CInstruct::FindInfo(const VEC_INSTRUCTINFO* pSet)
{
	if (!pSet)
		return NULL;
	VEC_INSTRUCTINFO::const_iterator it;
	for (it = pSet->begin(); it != pSet->end(); it++)
	{
		InstructInfo* pInfo = *it;
		bool bOk = true;
		if (pInfo->usMinLev != 0)
			bOk = (g_objHero.GetLev() >= pInfo->usMinLev);
		if (pInfo->usMaxLev != 0)
			bOk &= (g_objHero.GetLev() <= pInfo->usMaxLev);
		if (pInfo->ucData0C != 0)
			bOk &= (g_objHero.GetData11D8() != 0);
		if (pInfo->ucMinVip != 0)
		{
			int nVip	=(int)g_objHero.GetData6298()->GetData();
			bOk &= (nVip >= (int)pInfo->ucMinVip);
		}
		if (pInfo->ucMaxVip != 0)
		{
			int nVip	=(int)g_objHero.GetData6298()->GetData();
			bOk &= (nVip <= (int)pInfo->ucMaxVip);
		}
		if (pInfo->usMinSynRank != 0)
			bOk &= ((unsigned short)g_objHero.GetSyndicateRank() >= pInfo->usMinSynRank);
		if (pInfo->usMaxSynRank != 0)
			bOk &= ((unsigned short)g_objHero.GetSyndicateRank() <= pInfo->usMaxSynRank);
		if (pInfo->usMinData16 != 0)
		{
			unsigned short usDataDE0	=g_objHero.GetDataDD8()->usData;
			bOk &= (usDataDE0 >= pInfo->usMinData16);
		}
		if (pInfo->usMaxData18 != 0)
		{
			unsigned short usDataDE0	=g_objHero.GetDataDD8()->usData;
			bOk &= (usDataDE0 <= pInfo->usMaxData18);
		}
		if (pInfo->ucMaxTitle != 0)
		{
			INobility* pNobility = g_objHero.QueryNobility();
			const NobilityInfo* pTitle = pNobility ? pNobility->GetInfo() : NULL;
			if (pTitle)
				bOk &= (pTitle->nTitle <= (int)pInfo->ucMaxTitle);
		}
		if (pInfo->ucMinTitle != 0)
		{
			INobility* pNobility = g_objHero.QueryNobility();
			const NobilityInfo* pTitle = pNobility ? pNobility->GetInfo() : NULL;
			if (pTitle)
				bOk &= (pTitle->nTitle >= (int)pInfo->ucMinTitle);
		}
		if (pInfo->ucSex != 0)
			bOk &= ((DWORD)g_objHero.GetSex() == (DWORD)pInfo->ucSex);
		if (pInfo->ucProfession != 0)
			bOk &= (g_objHero.GetProfession() == (DWORD)pInfo->ucProfession);
		if (bOk)
			return pInfo;
	}
	return NULL;
}

void CInstruct::SetData88(BYTE ucData)
{
	m_ucData88	=ucData;
}

BYTE CInstruct::GetData88()
{
	return m_ucData88;
}

void CInstruct::ProcessPlayers()
{
	for (int i = 0; i < g_objPlayerSet.GetPlayerAmount(); i++)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayerByIndex(i);
		if (!CPlayer::IsValidPt(pPlayer))
			continue;
		if (!pPlayer)
			continue;
		OBJID idPlayer = pPlayer->GetID();
		if (idPlayer < 1000000 || idPlayer > 1999999999)
			continue;

		if (m_dwFlag & 2)
		{
			if (pPlayer->GetDataE0() >= 1
					&& pPlayer->GetLev() >= g_objHero.GetLev() + 20)
				pPlayer->SetData1414(1);
			else
				pPlayer->SetData1414(0);
		}
		if (m_dwFlag & 4)
		{
			if (g_objHero.GetLev() >= pPlayer->GetLev() + 20
					&& !pPlayer->m_objEffect.TestEffect("kzdnimbus"))
				pPlayer->m_objEffect.Add("kzdnimbus", 0, 0, 0, 0);
		}
		if (m_dwFlag & 8)
		{
			if (strcmp(g_objHero.GetSyndicate(), pPlayer->GetSyndicate()) == 0
					&& g_objHero.GetLev() >= pPlayer->GetLev() + 20
					&& !g_objHero.QueryInstruct()->IsNameIn(pPlayer->GetName())
					&& !pPlayer->m_objEffect.TestEffect("kzdnimbus"))
				pPlayer->m_objEffect.Add("kzdnimbus", 0, 0, 0, 0);
		}
		if (m_dwFlag & 0x10)
		{
			CPlayer* pTeacher = g_objPlayerSet.GetPlayer(m_idTeacher, false);
			if (pTeacher && !pTeacher->m_objEffect.TestEffect("zdwjFlag"))
				pTeacher->m_objEffect.Add("zdwjFlag", 0, 0, 0, 0);
		}
	}
}

void CInstruct::SetFlag(DWORD dwFlag, int nOp)
{
	if (nOp == 0)
		m_dwFlag	|=dwFlag;
	else if (nOp == 1)
		m_dwFlag	&=~dwFlag;
}

BOOL CInstruct::TestFlag(DWORD dwFlag)
{
	return (m_dwFlag & dwFlag) != 0;
}

void CInstruct::SetData30(DWORD dwData30, DWORD dwData34, DWORD dwData38, std::string str)
{
	m_dwData30	=dwData30;
	m_dwData34	=dwData34;
	m_dwData38	=dwData38;
	m_strData3C	=str;
}

void CInstruct::GetData30(DWORD* pData30, DWORD& dwData38, std::string& str)
{
	pData30[0]	=m_dwData30;
	pData30[1]	=m_dwData34;
	dwData38	=m_dwData38;
	str			=m_strData3C;
}

BOOL CInstruct::TestPlayer(CPlayer* pPlayer, int nType)
{
	if (!pPlayer)
		return false;
	if (nType == 0)
		return g_objHero.GetLev() >= pPlayer->GetLev() + 20;
	if (nType != 1)
		return false;

	if (strcmp(g_objHero.GetSyndicate(), pPlayer->GetSyndicate()) != 0)
		return false;
	if (g_objHero.GetLev() < pPlayer->GetLev() + 20)
		return false;
	if (g_objHero.QueryInstruct()->IsNameIn(pPlayer->GetName()))
		return false;
	return true;
}

BYTE CInstruct::GetData71()
{
	return m_ucData71;
}

void CInstruct::SetData71(BYTE ucData)
{
	m_ucData71	=ucData;
}

void CInstruct::SetData74(DWORD dwData)
{
	m_dwData74	=dwData;
}

DWORD CInstruct::GetData74()
{
	return m_dwData74;
}

void CInstruct::SetData04(BYTE ucData)
{
	m_ucData04	=ucData;
}

BYTE CInstruct::GetData04()
{
	return m_ucData04;
}

void CInstruct::SetData08(DWORD dwData)
{
	m_dwData08	=dwData;
}

DWORD CInstruct::GetData08()
{
	return m_dwData08;
}

DWORD CInstruct::GetData1C()
{
	return m_dwData1C;
}

int CInstruct::GetData4C()
{
	return m_nData4C;
}

int CInstruct::GetData50()
{
	return m_nData50;
}
