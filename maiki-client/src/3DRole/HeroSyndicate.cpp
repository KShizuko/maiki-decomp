#include "Hero.h"
#include "AllMsg.h"
#include "GameMsg.h"
#include "GamePlayerSet.h"
#include "GameDataSet.h"
#include <algorithm>
#include <functional>
#include "FeatureHub.h"

void CHero::SetLastSyndicateApplyID(OBJID idApply)
{
	m_idLastSyndicateApply = idApply;
}
void CHero::SyndicateApplyJoin(OBJID idTarget)
{
	CMsgSyndicate msg;
	if(msg.Create(APPLY_JOIN, idTarget))
		msg.Send();
}
#if 0
{
	if(this->GetSydicateID() != ID_NONE)
	{
		OBJID idLeaveSyndicate = 100065;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idLeaveSyndicate));
		return;
	}
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idTarget);
	{
		if(!pPlayer)
		{
			OBJID idErrorTarget = 100066;
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idErrorTarget));
			return;
		}
	}
	if(pPlayer->GetSydicateID() == ID_NONE)
	{
		char szMsg[128];
		const OBJID idCanNotJion = 100067;
		sprintf(szMsg, GameDataSetQuery()->GetStr(idCanNotJion), pPlayer->GetName());
		g_objGameMsg.AddMsg(szMsg);
		return;
	}

	CMsgSyndicate msg;
	if(msg.Create(APPLY_JOIN, idTarget))
	{
		msg.Send();
		OBJID idApplicationSend = 100069;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idApplicationSend));
	}
}
#endif
void CHero::SynDicateAcceptJoin()
{
	CMsgSyndicate msg;
	if(msg.Create(INVITE_JOIN, m_idLastSyndicateApply))
		msg.Send();
}
void CHero::SyndicateApplyInvite(OBJID idTarget)
{
	if(this->GetSydicateID() == ID_NONE)
	{
		OBJID idPleaseJoinSyndicateFirst = 100070;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idPleaseJoinSyndicateFirst));
		return;
	}
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idTarget);
	{
		if(!pPlayer)
		{
			OBJID idErrorTarget = 100072;
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idErrorTarget));
			return;
		}
	}
	if(pPlayer->GetSydicateID() != ID_NONE)
	{
		OBJID idTargetHaveSyndicate = 100073;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idTargetHaveSyndicate));
		return;
	}
	CMsgSyndicate msg;
	if(msg.Create(INVITE_JOIN, idTarget))
		msg.Send();
}
void CHero::SyndicateAcceptInvite()
{
	CMsgSyndicate msg;
	if(msg.Create(APPLY_JOIN, m_idLastSyndicateApply))
		msg.Send();
}
void CHero::SetLastSyndicateID(OBJID idSynDicate)
{
	m_idLastSyndicate = idSynDicate;
}
OBJID CHero::GetLastSyndicateID()
{
	return m_idLastSyndicate;
}
void CHero::LeaveSyndicate()
{
	if(this->GetSydicateID() == ID_NONE)
		return;

	CMsgSyndicate msg;
	if(msg.Create(LEAVE_SYN, g_objHero.GetID()))
		msg.Send();
}
void CHero::SynContribute(DWORD dwMoney)
{
	if(this->GetSydicateID() == ID_NONE)
	{
		OBJID idHaveNoSynDicate = 100074;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idHaveNoSynDicate));
		return;
	}
	if(this->GetMoney() < dwMoney)
	{
		OBJID idMoneyNotEnough = 100075;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMoneyNotEnough));
		return;
	}
	CMsgSyndicate msg;
	if(msg.Create(DONATE_MONEY, dwMoney))
		msg.Send();
}
void CHero::SynContributeEmoney(DWORD dwEmoney)
{
	if(this->GetSydicateID() == ID_NONE)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100074));
		return;
	}
	if(this->GetEmoney() < dwEmoney)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(120111));
		return;
	}
	CMsgSyndicate msg;
	if(msg.Create(142, dwEmoney))
		msg.Send();
}
void CHero::SetSyndicateAnnounce(char* pszWord)
{
	if(pszWord)
	{
		strcpy(m_szSyndicateAnnounce, pszWord);
		::PostCmd(CMD_FLASH_SYNDICATE_WORD);
	}
}
char* CHero::GetSyndicateAnnounce()
{
	return m_szSyndicateAnnounce;
}
void CHero::SetSyndicateAnnounceTime(DWORD dwTime)
{
	if (dwTime)
	{
		int nYear = dwTime / 10000;
		int nMonth = ( dwTime / 100 ) % 100;
		int nDay = dwTime % 100 ;
		sprintf( m_szSyndicateAnnounceTime, "%d-%d-%d",nYear, nMonth, nDay) ;
	}
}
char* CHero::GetSyndicateAnnounceTime()
{
	return m_szSyndicateAnnounceTime;
}
void CHero::SendAction257E(DWORD dwData)
{
	CMsgAction msg;
	if(msg.Create(this->GetID(), 0, 0, 0, 0x257E, dwData))
		msg.Send();
}

int		CHero::GetSynWarReportAmount ()
{
	return m_dequeSynWarReport.size();
}
char*	CHero::GetSynWarReportLine(int nIndex)
{
	int nAmount = m_dequeSynWarReport.size();
	if(nIndex >= nAmount && nIndex < 0)
		return NULL;
	return m_dequeSynWarReport[nIndex];
}
void	CHero::ClearSynWarReport()
{
	int nAmount = m_dequeSynWarReport.size();
	for(int i = 0; i < nAmount; i ++)
	{
		char* pszChar = m_dequeSynWarReport[i];
		delete[] pszChar;
	}
	m_dequeSynWarReport.clear();
}
void	CHero::AddSynWarReport(char* pszLine)
{
	if(!pszLine)
		return;
	if(strlen(pszLine) >= 512)
		return;
	char* pszTemp = new char[512];
	strcpy(pszTemp, pszLine);
	m_dequeSynWarReport.push_back(pszTemp);
	m_dwTimeSynWarReportLastFlash = ::TimeGet();
}
void	CHero::ShowSynWarReport()
{
	const DWORD dwDelay = 60 * 1000;
	if(::TimeGet() - m_dwTimeSynWarReportLastFlash > dwDelay)
		return;
	CMyPos posShow = {CMyBitmap::GetScreenWidth()-400, 200};
	CMySize sizeFont;
	CMyBitmap::GetFontSize(sizeFont);
	int nAmount = this->GetSynWarReportAmount();
	for(int i = 0; i < nAmount; i ++)
	{
		char* pszLine = this->GetSynWarReportLine(i);
		if(pszLine)
		{
			posShow.y += sizeFont.iHeight +5;
			CMyBitmap::ShowString(posShow.x, posShow.y, 0, pszLine);
		}
	}
}
void	CHero::SendSyndicateAnnounce(char* pszStr)
{
	if(!pszStr)
		return;
	CMsgTalk msg;
	if(msg.Create((char*)g_objHero.GetName(), (char*)GameDataSetQuery()->GetStr(100026), pszStr, NULL, 0xffffff, _TXTATR_SYNANNOUNCEG, _TXT_NORMAL, 0))
		msg.Send();
}
void	CHero::QuerySynMemberList(OBJID idSyn, int nIndex, BOOL bFlag)
{
	char szText[128] = "";
	if(bFlag)
		sprintf(szText, "%d %d", 0, idSyn);
	else
		sprintf(szText, "%d %d", 1, idSyn);
	CMsgName msg;
	if(msg.Create(NAMEACT_MEMBERLIST, szText, (USHORT)(m_nSynListIndex + 1), (USHORT)nIndex))
		msg.Send();
}
int CHero::GetSynMemberAmount()
{
	return m_setSyndicateMember.size();
}
SynMemberInfo* CHero::GetSynMemberByIndex(int nIndex)
{
	int nAmount = m_setSyndicateMember.size();
	if(nIndex < 0 || nIndex >= nAmount)
		return NULL;
	 return m_setSyndicateMember[nIndex];
}
SynMemberInfo* CHero::FindSynMember(OBJID idMember)
{
	int nAmount = m_setSyndicateMember.size();
	for(int i = 0; i < nAmount; i ++)
	{
		SynMemberInfo* pInfo = m_setSyndicateMember[i];
		if(pInfo->dwData0C == idMember)
			return pInfo;
	}
	return NULL;
}
void CHero::ClearSynMember()
{
	int nAmount = m_setSyndicateMember.size();
	for(int i = 0; i < nAmount; i ++)
	{
		SynMemberInfo* pInfo = m_setSyndicateMember[i];
		SAFE_DELETE(pInfo);
	}
	m_setSyndicateMember.clear();
	this->ClearData6468();
}

void CHero::AddSynMember(char* pszMember)
{
	if(!pszMember)
		return;
	char szTemp[256] = "";
	SynMemberInfo* pInfo = new (std::nothrow) SynMemberInfo;
	if(!pInfo)
		return;
	memset(pInfo, 0, sizeof(SynMemberInfo));
	OBJID idMember = 0;
	if(6 != sscanf(pszMember, "%u %s %d %d %u %d", &idMember, szTemp, &pInfo->usRank, &pInfo->bOnLine, &pInfo->dwData0C, &pInfo->dwData44[0]))
		return;
	if(strlen(szTemp) < _MAX_NAMESIZE)
		strcpy(pInfo->szName, szTemp);
	else
		strcpy(pInfo->szName, "overflow");

	strcpy(pInfo->szMate, "...");

	pInfo->ucLevel = 0;
	pInfo->nProffer = 0;
	pInfo->sPk = 0;
	pInfo->ucNobilityRank = 0;
	pInfo->ucProfession = 0;
	pInfo->dwData44[1] = 0;
	pInfo->dwData44[2] = 0;

	m_setSyndicateMember.push_back(pInfo);
}
OBJID CHero::AddSynMemberEx(char* pszMember)
{
	if(!pszMember)
		return 0;
	char szName[256] = "";
	char szMate[256] = "";
	SynMemberInfo* pInfo = new (std::nothrow) SynMemberInfo;
	if(!pInfo)
		return 0;
	OBJID idMember = 0;
	memset(pInfo, 0, sizeof(SynMemberInfo));
	sscanf(pszMember, "%u %s %d %d %u %s %u %u %d %d", &idMember, szName, &pInfo->usRank, &pInfo->bOnLine, &pInfo->dwData0C, szMate,
		&pInfo->dwData44[1], &pInfo->dwData44[2], &pInfo->dwData44[0], &pInfo->ucNobilityRank);
	if(strlen(szName) < _MAX_NAMESIZE)
		strcpy(pInfo->szName, szName);
	else
		strcpy(pInfo->szName, "overflow");
	if(strlen(szMate) < _MAX_NAMESIZE)
		strcpy(pInfo->szMate, szMate);
	else
		strcpy(pInfo->szMate, "overflow");

	pInfo->ucLevel = 0;
	pInfo->nProffer = 0;
	pInfo->sPk = 0;
	pInfo->ucNobilityRank = 0;
	pInfo->ucProfession = 0;

	m_setSyndicateMember.push_back(pInfo);
	return idMember;
}
void CHero::KickoutSynMember(char* pszTargetName)
{
	if(!pszTargetName)
		return;
	CMsgSyndicate msg;
	if(msg.Create(KICKOUT_MEMBER, pszTargetName))
		msg.Send();
}
void CHero::SetSynLeader(int nAction,char* pszTargetName)
{
	if (!pszTargetName)
		return;
	CMsgSyndicate msg;
	unsigned char ucAction;
	switch(nAction)
	{
	case 1:
		ucAction = 116;
		break;
	case 2:
		ucAction = 117;
		break;
	case 3:
		ucAction = 118;
		break;
	default:
		break;
	}
	if(msg.Create(ucAction, pszTargetName))
		msg.Send();
}
void CHero::QuerySynMember(char* pszName)
{
	if(!pszName)
		return;
	strcpy(m_objSynMemberInfo.szName, pszName);
	strcpy(m_objSynMemberInfo.szMate, "...");

	m_objSynMemberInfo.ucLevel = 0;
	m_objSynMemberInfo.nProffer = 0;
	m_objSynMemberInfo.sPk = 0;
	m_objSynMemberInfo.ucNobilityRank = 0;
	m_objSynMemberInfo.ucProfession = 0;
	m_objSynMemberInfo.dwData4C = 0;

	CMsgSynMemberInfo msg;
	if(msg.Create(pszName))
		msg.Send();
}
void CHero::AddAllySyn(OBJID idTarget)
{
	if (idTarget == 0)
		return;
	CMsgSyndicate msg;
	if (msg.Create(21, idTarget))
		msg.Send();
}
void CHero::AddAntagonizeSyn(char* pszName)
{
	if (!pszName)
		return;
	CMsgSyndicate msg;
	if (msg.Create(_SET_ANTAGONIZE, pszName))
		msg.Send();
}
void CHero::ClearAntagonizeSyn(char* pszName)
{
	if (!pszName)
		return;
	CMsgSyndicate msg;
	if (msg.Create(_CLEAR_ANTAGONIZE, pszName))
		msg.Send();
}
void CHero::SendSynName25(char* pszName)
{
	if (!pszName)
		return;
	CMsgSyndicate msg;
	if (msg.Create(25, pszName))
		msg.Send();
}
void CHero::AddSynKickDoc(char* pszName)
{
	if(pszName && strlen(pszName))
		m_setSynKickDoc.push_back(pszName);
}
void CHero::SetData1834(DWORD dwData)
{
	m_dwData1834 = dwData;
}
DWORD CHero::GetData1834()
{
	return m_dwData1834;
}
void CHero::SetData1838(USHORT usData)
{
	m_wData1838 = usData;
}
USHORT CHero::GetData1838()
{
	return m_wData1838;
}
void CHero::SetData1840(USHORT usData)
{
	m_wData1840 = usData;
}
USHORT CHero::GetData1840()
{
	return m_wData1840;
}
void CHero::SetSynMemberRank(OBJID idMember, USHORT usRank)
{
	SynMemberInfo* pInfo = g_objHero.FindSynMember(idMember);
	if(!pInfo)
		return;
	if(!pInfo->bOnLine)
	{
		::PostCmd(CMD_NORMAL + 197, 143152);
		return;
	}
	USHORT usRankPair[8][2] =
	{
		{1000, 990}, {920, 610}, {990, 611}, {980, 611}, {890, 510}, {880, 510}, {850, 511}, {840, 511},
	};
	USHORT usHeroRank = (USHORT)g_objHero.GetSyndicateRank();
	if(usRank == 0)
	{
		int i;
		for(i = 0; i < 8; i ++)
		{
			if(usRankPair[i][0] == usHeroRank)
				break;
		}
		if(i >= 8)
			return;
		usRank = usRankPair[i][1];
		if(usRank == 0)
			return;
	}
	BOOL bNamed = false;
	const char* pszNamed = this->GetDataED4();
	if(pszNamed && strlen(pszNamed))
		bNamed = true;
	USHORT usMemberRank = pInfo->usRank;
	if((((int)usMemberRank) / 10) % 10 == 1)
	{
		char szMsg[255] = "";
		if(bNamed && strcmp(pszNamed, pInfo->szName) == 0)
		{
			sprintf(szMsg, GameDataSetQuery()->GetStr(143161), pInfo->szName);
			g_objGameMsg.AddMsg(szMsg);
			return;
		}
		sprintf(szMsg, GameDataSetQuery()->GetStr(143155), pInfo->szName);
		g_objGameMsg.AddMsg(szMsg);
		return;
	}
	if(this->IsSynRank602(usMemberRank))
	{
		char szMsg[256] = "";
		sprintf(szMsg, GameDataSetQuery()->GetStr(143155), pInfo->szName);
		g_objGameMsg.AddMsg(szMsg);
		return;
	}
	if(usRank == 610 || usRank == 611 || usRank == 510 || usRank == 511)
	{
		if(!g_objPlayerSet.GetPlayer(pInfo->dwData0C))
		{
			::PostCmd(CMD_NORMAL + 197, 143153);
			return;
		}
		if(bNamed)
		{
			::PostCmd(CMD_NORMAL + 611, 0);
			return;
		}
		if(usRank == 610 || usRank == 611)
			this->RequestSynRank610(pInfo, usRank);
		else
			this->RequestSynRank510(pInfo, usRank);
		return;
	}
	if(usRank == 990)
	{
		this->RequestSynRank990(pInfo);
		return;
	}
	if(usRank == 980 || usRank == 880 || usRank == 840 || usRank == 680)
	{
		this->RequestSynRankOnce(pInfo, usRank);
		return;
	}
	if(!this->IsSynRank602(usRank))
		return;
	this->RequestSynRank(pInfo, usRank);
}
void CHero::RequestSynRank(SynMemberInfo* pInfo, USHORT usRank)
{
	if(!pInfo)
		return;
	this->SetData1834(pInfo->dwData0C);
	this->SetData1838(usRank);
	::PostCmd(CMD_NORMAL + 610, usRank);
}
void CHero::RequestSynRankOnce(SynMemberInfo* pInfo, USHORT usRank)
{
	if(!pInfo)
		return;
	if(pInfo->usRank == usRank)
	{
		::PostCmd(CMD_NORMAL + 817, pInfo->dwData0C);
		return;
	}
	this->SetData1834(pInfo->dwData0C);
	this->SetData1838(usRank);
	::PostCmd(CMD_NORMAL + 610, usRank);
}
void CHero::RequestSynRank990(SynMemberInfo* pInfo)
{
	if(!pInfo)
		return;
	if(pInfo->usRank == 990)
	{
		char szMsg[255] = "";
		const char* pszRank = CPlayer::GetSynRankNameGroup(990, g_objHero.GetDataEBC());
		sprintf(szMsg, GameDataSetQuery()->GetStr(143154), pInfo->szName, pszRank ? pszRank : "unknow");
		g_objGameMsg.AddMsg(szMsg);
		return;
	}
	this->SetData1834(pInfo->dwData0C);
	this->SetData1838(990);
	::PostCmd(CMD_NORMAL + 610, 990);
}
void CHero::RequestSynRank610(SynMemberInfo* pInfo, USHORT usRank)
{
	if(!pInfo)
		return;
	char szMsg[255] = "";
	const char* pszRank = CPlayer::GetSynRankNameGroup(pInfo->usRank, g_objHero.GetDataEBC());
	if(pInfo->usRank < 610)
	{
		this->SetData1834(pInfo->dwData0C);
		this->SetData1838(usRank);
		::PostCmd(CMD_NORMAL + 610, usRank);
		return;
	}
	if(pInfo->usRank == 620 || pInfo->usRank == 690)
		sprintf(szMsg, GameDataSetQuery()->GetStr(143157), pInfo->szName, pszRank ? pszRank : "unknow");
	else
		sprintf(szMsg, GameDataSetQuery()->GetStr(143159), pInfo->szName);
	g_objGameMsg.AddMsg(szMsg);
}
void CHero::RequestSynRank510(SynMemberInfo* pInfo, USHORT usRank)
{
	if(!pInfo)
		return;
	char szMsg[255] = "";
	const char* pszRank = CPlayer::GetSynRankNameGroup(pInfo->usRank, g_objHero.GetDataEBC());
	if(pInfo->usRank < 510)
	{
		this->SetData1834(pInfo->dwData0C);
		this->SetData1838(usRank);
		::PostCmd(CMD_NORMAL + 610, usRank);
		return;
	}
	if(pInfo->usRank == 590)
		sprintf(szMsg, GameDataSetQuery()->GetStr(143157), pInfo->szName, pszRank ? pszRank : "unknow");
	else
		sprintf(szMsg, GameDataSetQuery()->GetStr(143159), pInfo->szName);
	g_objGameMsg.AddMsg(szMsg);
}
void CHero::SendSynRank(OBJID idMember, USHORT usRank)
{
	CMsgSyndicate msg;
	if(msg.Create(SYN_ACTION_120, idMember, (OBJID)usRank))
	{
		msg.Send();
		if(usRank == 610 || usRank == 611 || usRank == 510 || usRank == 511)
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(143174));
	}
}
void CHero::SendSyn7C(OBJID idTarget, char* pszName)
{
	if(!pszName)
	{
		CMsgSyndicate msg;
		if(msg.Create(124, idTarget))
			msg.Send();
	}
	else
	{
		CMsgSyndicate msg;
		if(msg.Create(124, pszName, 0))
			msg.Send();
	}
}
void CHero::SendSyn7E()
{
	CMsgSyndicate msg;
	if(msg.Create(126, this->GetID()))
		msg.Send();
}
void CHero::SendSyn7B()
{
	CMsgSyndicate msg;
	if(msg.Create(123, g_objHero.GetData183C()))
		msg.Send();
}
void CHero::SendSyn8A()
{
	CMsgSyndicate msg;
	if(msg.Create(SYN_ACTION_138, g_objHero.GetData183C()))
		msg.Send();
}
void CHero::SendSyn8B()
{
	CMsgSyndicate msg;
	if(msg.Create(139, g_objHero.GetData183C()))
		msg.Send();
}
void CHero::SendSyn7A()
{
	CMsgSyndicate msg;
	if(msg.Create(122, (OBJID)0))
		msg.Send();
}
void CHero::SetData183C(DWORD dwData)
{
	m_dwData183C = dwData;
}
DWORD CHero::GetData183C()
{
	return m_dwData183C;
}
void CHero::SetData1844(const char* pszData)
{
	m_strData1844 = pszData;
}
const char* CHero::GetData1844()
{
	return m_strData1844.c_str();
}
void CHero::ClearSynMemberPage()
{
	int nAmount = m_setSyndicatePage.size();
	for(int i = 0; i < nAmount; i ++)
	{
		SynPageInfo* pInfo = m_setSyndicatePage[i];
		SAFE_DELETE(pInfo);
	}
	m_setSyndicatePage.clear();
}
HeroInfo1510* CHero::GetInfo1510()
{
	return &m_info1510;
}
void CHero::SetInfo1510(const HeroInfo1510* pInfo)
{
	memcpy(&m_info1510, pInfo, sizeof(HeroInfo1510));
	::PostCmd(CMD_NORMAL + 403, 0);
}
void CHero::Send2051Action10()
{
	CMsg2051 msg;
	if(msg.Create(10, this->GetID(), 0))
		msg.Send();
}
DWORD* CHero::GetData14DC()
{
	return m_dwData14DC;
}
void CHero::SetData14DC(const DWORD* pData)
{
	memcpy(m_dwData14DC, pData, sizeof(m_dwData14DC));
	::PostCmd(CMD_NORMAL + 404, 0);
}
void CHero::Send2051Action13(const char* pszName)
{
	if(!pszName)
		return;
	HeroRecord14AC* pRecord = this->GetRecord14ACByName(pszName);
	if(!pRecord)
		return;
	CMsg2051 msg;
	if(msg.Create(13, pRecord->id, 0))
		msg.Send();
}
void CHero::Contribute2051(DWORD dwMoney)
{
	HeroInfo1510* pInfo = g_objHero.GetInfo1510();
	if(pInfo->i64Data28 >= 0x7CE66C50E2840000)
		return;
	if(this->GetDataDD8()->idLink == 0)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100074));
		return;
	}
	if(this->GetMoney() < dwMoney)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100075));
		return;
	}
	CMsg2051 msg;
	if(msg.Create(22, this->GetID(), dwMoney))
		msg.Send();
}
void CHero::Send2051Action20()
{
	CMsg2051 msg;
	if(msg.Create(20, 0, 0))
		msg.Send();
}
char* CHero::GetData1560()
{
	return m_pszData1560;
}
void CHero::SetData1560(const char* pszWords)
{
	if(!m_pszData1560)
		m_pszData1560 = new (std::nothrow) char[256];
	if(!m_pszData1560)
	{
		m_pszData1560 = NULL;
		return;
	}
	strcpy(m_pszData1560, pszWords);
	BOOL bData = false;
	if(this->GetDataDD8()->usData == 100)
		bData = true;
	::PostCmd(CMD_NORMAL + 405, bData);
}
void CHero::SendTalk2130(char* pszWords)
{
	CMsgTalk msg;
	if(msg.Create((char*)"", (char*)"", pszWords, NULL, 0xffffff, _TXTATR_NORMAL + 130, _TXT_NORMAL, 0))
		msg.Send();
}
void CHero::DelSynRecord2640(OBJID idRecord)
{
	for(UINT i = 0; i < m_setData2640.size(); i ++)
	{
		HeroSynRecord2640* pRecord = m_setData2640[i];
		if(pRecord && idRecord == pRecord->idData)
		{
			SAFE_DELETE(pRecord);
			m_setData2640.erase(m_setData2640.begin() + i);
			return;
		}
	}
}
void CHero::DelSynRecord2650(OBJID idRecord)
{
	for(UINT i = 0; i < m_setData2650.size(); i ++)
	{
		HeroSynRecord2640* pRecord = m_setData2650[i];
		if(pRecord && idRecord == pRecord->idData)
		{
			SAFE_DELETE(pRecord);
			m_setData2650.erase(m_setData2650.begin() + i);
			return;
		}
	}
}
BOOL CHero::HasSynRecord2640(OBJID idRecord)
{
	for(UINT i = 0; i < m_setData2640.size(); i ++)
	{
		HeroSynRecord2640* pRecord = m_setData2640[i];
		if(pRecord && idRecord == pRecord->idData)
			return true;
	}
	return false;
}
BOOL CHero::HasSynRecord2650(OBJID idRecord)
{
	for(UINT i = 0; i < m_setData2650.size(); i ++)
	{
		HeroSynRecord2640* pRecord = m_setData2650[i];
		if(pRecord && idRecord == pRecord->idData)
			return true;
	}
	return false;
}
void CHero::ClearAllySyn(OBJID idTarget)
{
	if(idTarget)
	{
		CMsgSyndicate msg;
		if(msg.Create(_CLEAR_ALLY, idTarget))
			msg.Send();
	}
}
void CHero::SendAction2671()
{
	CMsgAction msg;
	if(msg.Create((OBJID)1, (USHORT)0x2671))
		msg.Send();
}
void CHero::DelSynRecord(OBJID idSyn)
{
	if(g_objHero.GetSydicateID() == idSyn)
	{
		for(UINT i = 0; i < g_objHero.m_setData2640.size(); i ++)
		{
			if(g_objHero.m_setData2640[i])
				delete g_objHero.m_setData2640[i];
			g_objHero.m_setData2640[i] = NULL;
		}
		g_objHero.m_setData2640.erase(g_objHero.m_setData2640.begin(), g_objHero.m_setData2640.end());
		for(UINT j = 0; j < g_objHero.m_setData2650.size(); j ++)
		{
			if(g_objHero.m_setData2650[j])
				delete g_objHero.m_setData2650[j];
			g_objHero.m_setData2650[j] = NULL;
		}
		g_objHero.m_setData2650.clear();
	}
	else
	{
		for(int i = 0; i < (int)g_objHero.m_setData2640.size(); i ++)
		{
			HeroSynRecord2640* pRecord = (i >= 0 && (UINT)i < g_objHero.m_setData2640.size()) ? g_objHero.m_setData2640[i] : NULL;
			if(pRecord->idData == idSyn)
			{
				SAFE_DELETE(pRecord);
				m_setData2640.erase(m_setData2640.begin() + i);
				break;
			}
		}
		for(int j = 0; j < (int)g_objHero.m_setData2650.size(); j ++)
		{
			HeroSynRecord2640* pRecord = (j >= 0 && (UINT)j < g_objHero.m_setData2650.size()) ? g_objHero.m_setData2650[j] : NULL;
			if(pRecord->idData == idSyn)
			{
				SAFE_DELETE(pRecord);
				m_setData2650.erase(m_setData2650.begin() + j);
				break;
			}
		}
	}
	::PostCmd(CMD_NORMAL + 151, 0);
}
void CHero::DelSynMember(OBJID idMember)
{
	int nAmount = m_setSyndicateMember.size();
	for(int i = 0; i < nAmount; i ++)
	{
		SynMemberInfo* pInfo = m_setSyndicateMember[i];
		if(pInfo->dwData0C == idMember)
		{
			SAFE_DELETE(pInfo);
			m_setSyndicateMember.erase(m_setSyndicateMember.begin() + i);
			return;
		}
	}
}
void CHero::SetData62D4(DWORD dwData)
{
	m_dwData62D4 = dwData;
}
void CHero::SetData62D8(DWORD dwData)
{
	m_dwData62D8 = dwData;
}
void CHero::SetData62E0(DWORD dwData)
{
	m_dwData62E0 = dwData;
}
void CHero::SetData62DC(DWORD dwData)
{
	m_dwData62DC = dwData;
}
void CHero::SetOtherProfferEmoney(DWORD dwData)
{
	m_dwOtherProfferEmoney = dwData;
}
const USHORT RANK_SecondLeader_SPECIAL	= 980;
const USHORT RANK_Elder_SPECIAL			= 880;
const USHORT RANK_Guard_SPECIAL			= 840;
const USHORT RANK_GroupLeader_SPECIAL	= 680;

int CHero::GetSpecialRankValue(USHORT usRank)
{
	MYASSERT(RANK_SecondLeader_SPECIAL == usRank || RANK_Elder_SPECIAL == usRank || RANK_Guard_SPECIAL == usRank || RANK_GroupLeader_SPECIAL == usRank);
	OBJID idString = 0;
	switch(usRank)
	{
	case RANK_SecondLeader_SPECIAL:
		idString = 160413;
		break;
	case RANK_Elder_SPECIAL:
		idString = 160414;
		break;
	case RANK_Guard_SPECIAL:
		idString = 160415;
		break;
	case RANK_GroupLeader_SPECIAL:
		idString = 160416;
		break;
	}
	char szTemp[32] = "";
	strncpy(szTemp, GameDataSetQuery()->GetStr(idString), 31);
	return atoi(szTemp);
}
void CHero::SendSyn88(OBJID idTarget)
{
	CMsgSyndicate msg;
	if(msg.Create(136, idTarget))
		msg.Send();
}
void CHero::QuerySynRankAmount()
{
	m_setData62F4.clear();
	DWORD dwRank[5] = { 990, 980, 880, 840, 680 };
	for(int i = 0; i < 5; i ++)
	{
		CMsgName msg;
		if(msg.Create(NAMEACT_230, NULL, dwRank[i]))
			msg.Send();
	}
}
BOOL CHero::IsSynRankFull(USHORT usRank)
{
	if(this->IsSynRank602(usRank))
		return (int)m_dwData63BC >= (int)m_dwData63C0;
	for(UINT i = 0; i < m_setData62F4.size(); i ++)
	{
		if(usRank == m_setData62F4[i].wData0)
			return m_setData62F4[i].wData2 >= m_setData62F4[i].wData4;
	}
	return false;
}
void CHero::GetSynRankData(USHORT usRank, DWORD* pdwLimit, DWORD* pdwAmount)
{
	if(this->IsSynRank602(usRank))
	{
		*pdwAmount = m_dwData63BC;
		*pdwLimit = m_dwData63C0;
		return;
	}
	for(UINT i = 0; i < m_setData62F4.size(); i ++)
	{
		if(usRank == m_setData62F4[i].wData0)
		{
			*pdwAmount = m_setData62F4[i].wData2;
			*pdwLimit = m_setData62F4[i].wData4;
		}
	}
}
void CHero::UpdateSynMemberRank(OBJID idMember, USHORT usRank)
{
	DWORD dwAmount = m_setSyndicateMember.size();
	for(DWORD i = 0; i < dwAmount; i ++)
	{
		SynMemberInfo* pInfo = m_setSyndicateMember[i];
		if(pInfo && idMember == pInfo->dwData0C)
		{
			pInfo->usRank = usRank;
			if(idMember == g_objHero.GetID())
				this->ResetNamedSynMember(usRank);
			return;
		}
	}
}
void CHero::SendName109(DWORD dwData, DWORD dwSlot)
{
	FeatureHubQuery()->SetData218(dwSlot);
	CMsgName msg;
	if(msg.Create(NAMEACT_109, NULL, dwData))
		msg.Send();
}
void CHero::ResetNamedSynMember(USHORT usRank)
{
	if(usRank == 920 || usRank == 990 || usRank == 980 || usRank == 890 || usRank == 880 || usRank == 850 || usRank == 840)
		return;
	const char* pszName = g_objHero.GetDataED4();
	if(!pszName || strlen(pszName) == 0)
		return;
	DWORD dwAmount = m_setSyndicateMember.size();
	for(DWORD i = 0; i < dwAmount; i ++)
	{
		SynMemberInfo* pInfo = m_setSyndicateMember[i];
		if(pInfo && strcmp(pszName, pInfo->szName) == 0)
		{
			g_objHero.SetDataED4(NULL);
			pInfo->usRank = 200;
			return;
		}
	}
}
DWORD CHero::GetSynAttr636C(USHORT usType, int nKind)
{
	if(nKind == 0)
	{
		for(UINT i = 0; i < m_setData636C.size(); i ++)
		{
			if(usType == m_setData636C[i].usType)
				return m_setData636C[i].dwData;
		}
	}
	else if(nKind == 1)
	{
		for(UINT i = 0; i < m_setData6604.size(); i ++)
		{
			if(usType == m_setData6604[i].usType)
				return m_setData6604[i].dwData;
		}
	}
	return 0;
}
DWORD CHero::GetSynAttr637C(int nType, int nKind)
{
	if(nKind == 0)
	{
		for(UINT i = 0; i < m_setData637C.size(); i ++)
		{
			if(nType == m_setData637C[i].nType)
				return m_setData637C[i].dwData;
		}
	}
	else if(nKind == 1)
	{
		for(UINT i = 0; i < m_setData6614.size(); i ++)
		{
			if(nType == m_setData6614[i].nType)
				return m_setData6614[i].dwData;
		}
	}
	return 0;
}
void CHero::SendName111(USHORT usPosX, int nData, USHORT usPosY)
{
	CMsgName msg;
	char szTemp[128] = "";
	_itoa(nData, szTemp, 10);
	if(msg.Create(NAMEACT_111, szTemp, usPosX, usPosY))
		msg.Send();
}
void CHero::SendAction2678()
{
	m_idData6360 = 0;
	m_ucData6364 = 1;
	CMsgAction msg;
	if(msg.Create((OBJID)1, (USHORT)0x2678))
		msg.Send();
}
void CHero::SendName110(const char* pszName)
{
	CMsgName msg;
	if(msg.Create(110, pszName))
		msg.Send();
}
HeroRecord63AC* CHero::FindRecord63AC(OBJID idRecord)
{
	for(UINT i = 0; i < m_setData63AC.size(); i ++)
	{
		if(idRecord == m_setData63AC[i].idData)
			return &m_setData63AC[i];
	}
	return NULL;
}
void CHero::SendSyn8C(OBJID idTarget)
{
	CMsgSyndicate msg;
	if(msg.Create(SYN_ACTION_140, idTarget))
		msg.Send();
	g_objHero.SendName114();
	g_objHero.SendName115();
}
void CHero::SendSyn89(OBJID idTarget, USHORT usData)
{
	CMsgSyndicate msg;
	if(msg.Create(SYN_ACTION_137, idTarget, (OBJID)usData))
		msg.Send();
	g_objHero.SendName114();
	g_objHero.SendName115();
}
void CHero::SendName114()
{
	CMsgName msg;
	if(msg.Create(NAMEACT_114, NULL, g_objHero.GetID()))
		msg.Send();
}
void CHero::SendName115()
{
	this->ClearRecord63AC();
	CMsgName msg;
	if(msg.Create(NAMEACT_115, NULL, g_objHero.GetID()))
		msg.Send();
}
void CHero::ClearRecord63AC()
{
	m_setData63AC.clear();
}
void CHero::SendSyn8D()
{
	CMsgSyndicate msg;
	if(msg.Create(SYN_ACTION_141, (OBJID)1))
		msg.Send();
}
bool CHero::IsSynRank602(USHORT usRank)
{
	if(usRank == 602 || usRank == 603)
		return true;
	return false;
}
USHORT CHero::GetHeroRank602()
{
	USHORT usRankPair[1][2] = { {1000, 602} };
	USHORT usHeroRank = (USHORT)g_objHero.GetSyndicateRank();
	for(UINT i = 0; i < 1; i ++)
	{
		if(usHeroRank == usRankPair[i][0])
			return usRankPair[i][1];
	}
	return 0;
}
bool CHero::IsHeroSpecialRank()
{
	USHORT usRank = (USHORT)this->GetSyndicateRank();
	if(usRank == 980 || usRank == 880 || usRank == 840 || usRank == 680 || usRank == 610 || usRank == 611 || usRank == 510 || usRank == 511 || usRank == 602)
		return true;
	return false;
}
void CHero::SendName129(DWORD dwData, USHORT usData)
{
	m_dwData6648 = 0;
	CMsgName msg;
	char szTemp[64] = "";
	sprintf(szTemp, "%d", usData);
	if(msg.Create(NAMEACT_129, szTemp, dwData))
		msg.Send();
}
static int	s_nSynMemberFindMode = 0;
struct CSynMemberFind : public std::binary_function<SynMemberInfo*, DWORD, bool>
{
	bool operator()(SynMemberInfo* pInfo, DWORD dwData) const
	{
		if(s_nSynMemberFindMode == 1)
		{
			if(dwData == 990)
				return pInfo->usRank == 990 || pInfo->usRank == 980;
			if(dwData == 890)
				return pInfo->usRank == 890 || pInfo->usRank == 880;
			if(dwData == 850)
				return pInfo->usRank == 850 || pInfo->usRank == 840;
			if(dwData == 690)
				return pInfo->usRank == 690 || pInfo->usRank == 680;
			return dwData == pInfo->usRank;
		}
		else if(s_nSynMemberFindMode == 2)
			return strcmp(pInfo->szName, (const char*)dwData) == 0;
		else if(s_nSynMemberFindMode == 3)
			return pInfo->dwData0C == dwData;
		return pInfo->dwData44[1] == dwData;
	}
};
void CHero::CollectSynMembers(USHORT usRank)
{
	if(m_setSyndicateMember.size() == 0)
		return;
	s_nSynMemberFindMode = 1;
	DEQUE_SYNMEMBER::iterator it = std::find_if(m_setSyndicateMember.begin(), m_setSyndicateMember.end(),
			std::bind2nd(CSynMemberFind(), (DWORD)usRank));
	while(it != m_setSyndicateMember.end())
	{
		SynMemberInfo* pInfo = *it;
		if(!pInfo)
			return;
		m_setData6468.push_back(pInfo);

		char* pszMate = pInfo->szMate;
		if(pszMate && strlen(pszMate))
		{
			s_nSynMemberFindMode = 2;
			DEQUE_SYNMEMBER::iterator itMate = std::find_if(m_setSyndicateMember.begin(), m_setSyndicateMember.end(),
					std::bind2nd(CSynMemberFind(), (DWORD)pszMate));
			if(itMate != m_setSyndicateMember.end())
			{
				SynMemberInfo* pMate = *itMate;
				if(pMate)
				{
					m_setData6468.push_back(pMate);
					if(pMate->dwData44[2] != 0)
					{
						s_nSynMemberFindMode = 3;
						DEQUE_SYNMEMBER::iterator itData = std::find_if(m_setSyndicateMember.begin(), m_setSyndicateMember.end(),
								std::bind2nd(CSynMemberFind(), pMate->dwData44[2]));
						if(itData != m_setSyndicateMember.end())
							m_setData6468.push_back(*itData);
					}
				}
			}
		}
		if(pInfo->dwData44[2] != 0)
		{
			s_nSynMemberFindMode = 3;
			DEQUE_SYNMEMBER::iterator itData = std::find_if(m_setSyndicateMember.begin(), m_setSyndicateMember.end(),
					std::bind2nd(CSynMemberFind(), pInfo->dwData44[2]));
			if(itData != m_setSyndicateMember.end())
				m_setData6468.push_back(*itData);
		}
		if(pInfo->usRank == 1000)
		{
			s_nSynMemberFindMode = 4;
			DEQUE_SYNMEMBER::iterator itSub = std::find_if(m_setSyndicateMember.begin(), m_setSyndicateMember.end(),
					std::bind2nd(CSynMemberFind(), pInfo->dwData0C));
			while(itSub != m_setSyndicateMember.end())
			{
				m_setData6468.push_back(*itSub);
				itSub = std::find_if(++itSub, m_setSyndicateMember.end(), std::bind2nd(CSynMemberFind(), pInfo->dwData0C));
			}
		}
		s_nSynMemberFindMode = 1;
		it = std::find_if(++it, m_setSyndicateMember.end(), std::bind2nd(CSynMemberFind(), usRank));
	}
}
SynMemberInfo* CHero::GetData6468(int nIndex)
{
	if(nIndex < 0 || (DWORD)nIndex >= m_setData6468.size())
		return NULL;
	return m_setData6468[nIndex];
}
void CHero::SetData65C4(DWORD dwTime)
{
	if (dwTime)
	{
		int nYear = dwTime / 10000;
		int nMonth = ( dwTime / 100 ) % 100;
		int nDay = dwTime % 100 ;
		sprintf( m_szData65C4, "%d-%d-%d",nYear, nMonth, nDay) ;
	}
}
void CHero::ClearSynAttr6604()
{
	m_setData6604.clear();
	m_setData6614.clear();
}
void CHero::QuerySynMemberEx(char* pszName, DWORD dwData)
{
	this->QuerySynMember(pszName);
}
DWORD CHero::GetSynInfo6328Population()
{
	SyndicateInfo* pInfo = g_objHero.GetSynInfo6328();
	return pInfo ? pInfo->dwSyndicatePopulation : 0;
}
DWORD CHero::GetSynInfo6328Rank()
{
	SyndicateInfo* pInfo = g_objHero.GetSynInfo6328();
	if(pInfo)
		return pInfo->usRank;
	return 0;
}
void CHero::QuerySynAttr(DWORD dwData)
{
	this->ClearSynAttr6604();
	CMsgDataArray msg;
	DWORD dwLong = dwData;
	if(msg.Create(_DATAARRAY_ACTION_210, 1, &dwLong))
		msg.Send();
}
void CHero::SendName132(DWORD dwData)
{
	CMsgName msg;
	if(msg.Create(132, NULL, dwData))
		msg.Send();
}
void CHero::SendName133(const char* pszName)
{
	if(pszName && strlen(pszName))
	{
		memset(m_szData64C4, 0, sizeof(m_szData64C4));
		memset(m_szData65C4, 0, sizeof(m_szData65C4));
		CMsgName msg;
		if(msg.Create(NAMEACT_133, pszName, 0))
			msg.Send();
	}
}
UCHAR CHero::GetSynInfo6328Data37()
{
	SyndicateInfo* pInfo = g_objHero.GetSynInfo6328();
	return pInfo ? pInfo->ucData37 : 0;
}
void CHero::ClearData6468()
{
	m_setData6468.erase(m_setData6468.begin(), m_setData6468.end());
}
