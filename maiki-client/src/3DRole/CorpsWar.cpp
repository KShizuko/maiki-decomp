#include "CorpsWar.h"
#include "AllMsg.h"
#include "Hero.h"
#include "Pet.h"
#include "Item.h"
#include "GamePlayerSet.h"
#include "3DGameMap.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "Shop.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

extern char	g_strControlAni[32];

static CCorpsWar*	s_pCorpsWar	=NULL;

ICorpsWar* CCorpsWar::GetInstance()
{
	if (!s_pCorpsWar)
		s_pCorpsWar	=new (std::nothrow) CCorpsWar;
	return s_pCorpsWar;
}

ICorpsWar* CorpsWarQuery()
{
	return CCorpsWar::GetInstance();
}

void CCorpsWar::Destroy()
{
	delete s_pCorpsWar;
	s_pCorpsWar	=NULL;
}

void CorpsWarDestroy()
{
	CCorpsWar::Destroy();
}

CCorpsWar::CCorpsWar()
{
	this->CCorpsWar::Reset();
	m_dwData1A4	=0;
	m_nResult	=0;
	m_dwDataC4	=0;
}

CCorpsWar::~CCorpsWar()
{
	m_setMember.clear();
}

void CCorpsWar::SetLandId(OBJID id)
{
	m_idLand	=id;
}

OBJID CCorpsWar::GetLandId()
{
	return m_idLand;
}

bool CCorpsWar::GetData04()
{
	return m_bData04;
}

void CCorpsWar::SetData04(bool bData)
{
	m_bData04	=bData;
}

char* CCorpsWar::GetLandName()
{
	return m_szLand;
}

char* CCorpsWar::GetPoleName()
{
	return m_szPole;
}

void CCorpsWar::Join()
{
	if (g_objHero.m_objBoothManager.IsActive())
		return;
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	if (g_objGameMap.TestRegionType(posHero, 0x8000))
		return;
	CMsg1033 msg;
	if (msg.Create(2))
		msg.Send();
}

void CCorpsWar::Reset()
{
	m_idLand	=0;
	m_idPole	=0;
	m_nState	=-1;
	m_setRequest.clear();
	m_setCmd.clear();
	memset(m_szLand, 0, sizeof(m_szLand));
	memset(m_szPole, 0, sizeof(m_szPole));
	for (int i = 0; i < 3; i++)
	{
		m_setSynRank[i].strName	="";
		m_setSynRank[i].dwData	=0;
	}
	for (int j = 0; j < 5; j++)
	{
		m_setPlayerRank[j].strName	="";
		m_setPlayerRank[j].dwData	=0;
	}
	m_dwDataE8	=0;
	m_dwDataEC	=0;
	m_strText154	="";
	m_dwKill	=0;
	m_dwGold16C	=0;
	m_dwData170	=0;
	m_dwData174	=0;
	m_dwData164	=0;
	m_setName178.clear();
	m_setName188.clear();
	m_dwData198	=0;
	m_dwCountDownTime	=0;
	m_dwCountDown	=0;
	m_dwReviveTime	=0;
	m_bRevive	=false;
	m_bReviveBE	=false;
	m_bReviveBD	=false;
	m_setTip.clear();
	m_i64Gold	=0;
	m_i64Exp	=0;
	m_dwReviveItem	=0;
	m_dwData1DC	=0;
	m_idSide	=-1;
	m_nResultShow	=0;
	::PostCmd(CMD_NORMAL + 879, 0);
	m_bResultShowTime	=false;
}

void CCorpsWar::Start()
{
	this->Reset();
	m_nState	=0;
	m_dwQueryTime	=::TimeGet();
}

void CCorpsWar::End()
{
	m_nState	=1;
	m_nResultShow	=0;
	::PostCmd(CMD_NORMAL + 879, 0);
	m_setRequest.clear();
	m_setCmd.clear();
	m_dwCountDown	=0;
	m_dwCountDownTime	=0;
	if (m_idSide == m_idLand)
		m_nResult	=1;
	else
		m_nResult	=2;
}

void CCorpsWar::SetSynRank(int nIndex, DWORD dwData, const char* pszName)
{
	if (nIndex < 0 || nIndex >= 3)
		return;
	if (!pszName || strlen(pszName) == 0)
		return;
	m_setSynRank[nIndex].dwData		=dwData;
	m_setSynRank[nIndex].strName	=pszName;
}

void CCorpsWar::Show()
{
	if (!(g_objGameMap.GetType() & 0x80))
		return;
	CMySize sizeFont;
	CMyBitmap::GetFontSize(sizeFont);
	char szText[256] = "";
	int nLineHeight = sizeFont.iHeight * 2;

	if (m_nState == 0)
	{
		if (m_bResultShowTime && ::TimeGet() > m_dwResultShowTime + 10000)
		{
			m_nResultShow	=1;
			m_bResultShowTime	=false;
			::PostCmd(CMD_NORMAL + 879, 1);
		}
		int nPosX = strtol(GameDataSetQuery()->GetStr(160741), NULL, 10);
		if (nPosX == 0)
			nPosX	=700;
		int nPosY = strtol(GameDataSetQuery()->GetStr(160742), NULL, 10);
		if (nPosY == 0)
			nPosY	=130;
		int nTextY = nPosY + 8;

		if (m_nResultShow == 2)
		{
			DWORD dwColor = strtol(GameDataSetQuery()->GetStr(161096), NULL, 16);
			if (dwColor == 0)
				dwColor	=0xFFFFFFFF;
			VECTOR_CORPSWARTEXT setText;
			for (int i = 0; i < 3; i++)
			{
				CORPSWAR_RANK info = m_setSynRank[i];
				if (info.strName.length() <= 0)
					break;
				char szData[128] = "";
				char szValue[128] = "";
				sprintf(szData, "%d", info.dwData);
				InsertComma(szData);
				sprintf(szValue, GameDataSetQuery()->GetStr(160997), szData);
				char szRank[128] = "";
				sprintf(szRank, GameDataSetQuery()->GetStr(160987), i + 1);
				char szName[128] = "";
				sprintf(szName, "%s", info.strName.c_str());
				sprintf(szText, "%-8s%-16s%-20s", szRank, szName, szValue);
				{
					CORPSWAR_TEXT text;
					text.nPosX		=nPosX + 25;
					text.nPosY		=nTextY;
					text.dwColor	=dwColor;
					text.strText	=szText;
					setText.push_back(text);
				}
				nTextY += nLineHeight;
			}
			for (int j = 0; j < 5; j++)
			{
				CORPSWAR_RANK info = m_setPlayerRank[j];
				if (info.strName.length() <= 0)
					break;
				char szRank[128] = "";
				sprintf(szRank, GameDataSetQuery()->GetStr(160987), j + 1);
				char szValue[128] = "";
				char szData[128] = "";
				sprintf(szData, "%d", info.dwData);
				InsertComma(szData);
				sprintf(szValue, GameDataSetQuery()->GetStr(160998), szData);
				sprintf(szText, "%-8s%-16s%-20s", szRank, info.strName.c_str(), szValue);
				{
					CORPSWAR_TEXT text;
					text.nPosX		=nPosX + 25;
					text.nPosY		=nTextY;
					text.dwColor	=dwColor;
					text.strText	=szText;
					setText.push_back(text);
				}
				nTextY += nLineHeight;
			}
			this->ShowText(nTextY, nPosX, nPosY, &setText, 0x118);
		}

		if (m_nResultShow == 1)
		{
			DWORD dwColor = strtol(GameDataSetQuery()->GetStr(161096), NULL, 16);
			if (dwColor == 0)
				dwColor	=0xFFFFFFFF;
			VECTOR_CORPSWARTEXT setText;
			for (int i = 0; i < 1; i++)
			{
				CORPSWAR_RANK info = m_setSynRank[i];
				if (info.strName.length() <= 0)
					break;
				char szData[128] = "";
				char szValue[128] = "";
				sprintf(szData, "%d", info.dwData);
				InsertComma(szData);
				sprintf(szValue, GameDataSetQuery()->GetStr(160997), szData);
				char szRank[128] = "";
				sprintf(szRank, GameDataSetQuery()->GetStr(160987), i + 1);
				char szName[128] = "";
				sprintf(szName, "%s", info.strName.c_str());
				sprintf(szText, "%-8s%-16s%-20s", szRank, szName, szValue);
				{
					CORPSWAR_TEXT text;
					text.nPosX		=nPosX + 25;
					text.nPosY		=nTextY;
					text.dwColor	=dwColor;
					text.strText	=szText;
					setText.push_back(text);
				}
				nTextY += nLineHeight;
			}
			for (int j = 0; j < 1; j++)
			{
				CORPSWAR_RANK info = m_setPlayerRank[j];
				if (info.strName.length() <= 0)
					break;
				char szRank[128] = "";
				sprintf(szRank, GameDataSetQuery()->GetStr(160987), j + 1);
				char szValue[128] = "";
				char szData[128] = "";
				sprintf(szData, "%d", info.dwData);
				InsertComma(szData);
				sprintf(szValue, GameDataSetQuery()->GetStr(160998), szData);
				sprintf(szText, "%-8s%-16s%-20s", szRank, info.strName.c_str(), szValue);
				{
					CORPSWAR_TEXT text;
					text.nPosX		=nPosX + 25;
					text.nPosY		=nTextY;
					text.dwColor	=dwColor;
					text.strText	=szText;
					setText.push_back(text);
				}
				nTextY += nLineHeight;
			}
			this->ShowText(nTextY, nPosX, nPosY, &setText, 0x118);
		}
	}

	int nPosX = strtol(GameDataSetQuery()->GetStr(160743), NULL, 10);
	if (nPosX == 0)
		nPosX	=380;
	int nPosY = strtol(GameDataSetQuery()->GetStr(160744), NULL, 10);
	if (nPosY == 0)
		nPosY	=130;
	int nTextX = nPosX + 10;
	int nTextY = nPosY + 8;
	VECTOR_CORPSWARTEXT setText;
	if (m_nState == 0)
	{
		if (::TimeGet() - m_dwQueryTime >= 30000)
		{
			CMsg1033 msg;
			if (msg.Create(14))
				msg.Send();
			m_dwQueryTime	=::TimeGet();
		}
		DWORD dwColor = strtol(GameDataSetQuery()->GetStr(160825), NULL, 16);
		if (dwColor == 0)
			dwColor	=0x7D32D;
		DWORD dwLeft = this->GetCountDown();
		if (dwLeft != 0)
		{
			DWORD dwTimeColor = strtol(GameDataSetQuery()->GetStr(161035), NULL, 16);
			if (dwTimeColor == 0)
				dwTimeColor	=0xFFFFFF;
			sprintf(szText, GameDataSetQuery()->GetStr(160999), dwLeft / 3600, dwLeft % 3600 / 60, dwLeft % 3600 % 60);
			{
				CORPSWAR_TEXT text;
				text.nPosX		=nTextX;
				text.nPosY		=nTextY;
				text.dwColor	=dwTimeColor;
				text.strText	=szText;
				setText.push_back(text);
			}
			nTextY += nLineHeight;
		}
		const char* pszPole = this->GetPoleName();
		if (pszPole && strlen(pszPole) > 0)
		{
			sprintf(szText, GameDataSetQuery()->GetStr(160745), pszPole);
			{
				CORPSWAR_TEXT text;
				text.nPosX		=nTextX;
				text.nPosY		=nTextY;
				text.dwColor	=dwColor;
				text.strText	=szText;
				setText.push_back(text);
			}
			nTextY += nLineHeight;
		}
		const char* pszLand = this->GetLandName();
		if (pszLand && strlen(pszLand) > 0)
		{
			sprintf(szText, GameDataSetQuery()->GetStr(160746), pszLand);
			{
				CORPSWAR_TEXT text;
				text.nPosX		=nTextX;
				text.nPosY		=nTextY;
				text.dwColor	=dwColor;
				text.strText	=szText;
				setText.push_back(text);
			}
			nTextY += nLineHeight;
		}
		DWORD dwKillColor = strtol(GameDataSetQuery()->GetStr(161036), NULL, 16);
		if (dwKillColor == 0)
			dwKillColor	=0xFFFFFF;
		sprintf(szText, GameDataSetQuery()->GetStr(161001), m_dwKill);
		{
			CORPSWAR_TEXT text;
			text.nPosX		=nTextX;
			text.nPosY		=nTextY;
			text.dwColor	=dwKillColor;
			text.strText	=szText;
			setText.push_back(text);
		}
		nTextY += nLineHeight;
		strtol(GameDataSetQuery()->GetStr(161068), NULL, 16);
		sprintf(szText, GameDataSetQuery()->GetStr(161066), m_i64Exp);
		{
			CORPSWAR_TEXT text;
			text.nPosX		=nTextX;
			text.nPosY		=nTextY;
			text.dwColor	=dwKillColor;
			text.strText	=szText;
			setText.push_back(text);
		}
		nTextY += nLineHeight;
		sprintf(szText, GameDataSetQuery()->GetStr(161067), m_i64Gold + m_dwGold16C);
		{
			CORPSWAR_TEXT text;
			text.nPosX		=nTextX;
			text.nPosY		=nTextY;
			text.dwColor	=dwKillColor;
			text.strText	=szText;
			setText.push_back(text);
		}
		nTextY += nLineHeight;
		this->ShowText(nTextY, nPosX, nPosY, &setText, 0xDC);
	}
	else if (m_nState == 1)
	{
		strcpy(szText, GameDataSetQuery()->GetStr(161037));
		{
			CORPSWAR_TEXT text;
			text.nPosX		=nTextX;
			text.nPosY		=nTextY;
			text.dwColor	=0xFFFFFF;
			text.strText	=szText;
			setText.push_back(text);
		}
		nTextY += nLineHeight;
		DWORD dwColor = strtol(GameDataSetQuery()->GetStr(161069), NULL, 16);
		if (dwColor == 0)
			dwColor	=0xFFFFFF;
		const char* pszLand = this->GetLandName();
		if (pszLand && strlen(pszLand) > 0)
		{
			sprintf(szText, GameDataSetQuery()->GetStr(161038), pszLand);
			{
				CORPSWAR_TEXT text;
				text.nPosX		=nTextX;
				text.nPosY		=nTextY;
				text.dwColor	=dwColor;
				text.strText	=szText;
				setText.push_back(text);
			}
			nTextY += nLineHeight;
		}
		if (m_nResult == 2)
		{
			strcpy(szText, GameDataSetQuery()->GetStr(161040));
			{
				CORPSWAR_TEXT text;
				text.nPosX		=nTextX;
				text.nPosY		=nTextY;
				text.dwColor	=dwColor;
				text.strText	=szText;
				setText.push_back(text);
			}
			nTextY += nLineHeight;
		}
		else if (m_nResult == 1)
		{
			strcpy(szText, GameDataSetQuery()->GetStr(161039));
			{
				CORPSWAR_TEXT text;
				text.nPosX		=nTextX;
				text.nPosY		=nTextY;
				text.dwColor	=dwColor;
				text.strText	=szText;
				setText.push_back(text);
			}
			nTextY += nLineHeight;
		}
		DWORD dwKillColor = strtol(GameDataSetQuery()->GetStr(161036), NULL, 16);
		if (dwKillColor == 0)
			dwKillColor	=0xFFFFFF;
		sprintf(szText, GameDataSetQuery()->GetStr(161001), m_dwKill);
		{
			CORPSWAR_TEXT text;
			text.nPosX		=nTextX;
			text.nPosY		=nTextY;
			text.dwColor	=dwKillColor;
			text.strText	=szText;
			setText.push_back(text);
		}
		this->ShowText(nTextY + nLineHeight, nPosX, nPosY, &setText, 0xE6);
	}
	else if (m_nState == -1)
	{
		DWORD dwColor = strtol(GameDataSetQuery()->GetStr(160825), NULL, 16);
		if (dwColor == 0)
			dwColor	=0x7D32D;
		const char* pszPole = this->GetPoleName();
		if (pszPole && strlen(pszPole) > 0)
		{
			sprintf(szText, GameDataSetQuery()->GetStr(160745), pszPole);
			{
				CORPSWAR_TEXT text;
				text.nPosX		=nTextX;
				text.nPosY		=nTextY;
				text.dwColor	=dwColor;
				text.strText	=szText;
				setText.push_back(text);
			}
			nTextY += nLineHeight;
		}
		const char* pszLand = this->GetLandName();
		if (pszLand && strlen(pszLand) > 0)
		{
			sprintf(szText, GameDataSetQuery()->GetStr(160746), pszLand);
			{
				CORPSWAR_TEXT text;
				text.nPosX		=nTextX;
				text.nPosY		=nTextY;
				text.dwColor	=dwColor;
				text.strText	=szText;
				setText.push_back(text);
			}
		}
	}

	if (m_nState == 0 && m_bRevive)
	{
		IAni* pAni = GameDataSetQuery()->GetDataAni(g_strControlAni, "petrelive01", EXIGENCE_IMMEDIATE, 30*1000);
		if (pAni)
		{
			int nAniX = atoi(GameDataSetQuery()->GetStr(145800));
			int nAniY = atoi(GameDataSetQuery()->GetStr(145801));
			pAni->Show(0, nAniX, nAniY);
		}
		int nShowX = atoi(GameDataSetQuery()->GetStr(145802));
		int nShowY = atoi(GameDataSetQuery()->GetStr(145803));
		DWORD dwNumColor = strtol(GameDataSetQuery()->GetStr(145804), NULL, 16);
		char szRevive[256];
		strcpy(szRevive, GameDataSetQuery()->GetStr(145805));
		int nLeft = 20 - (::TimeGet() - m_dwReviveTime) / 1000;
		if (nLeft < 0)
			nLeft	=0;
		char szNum[128];
		_itoa(nLeft, szNum, 10);
		strcat(szRevive, szNum);
		strcat(szRevive, GameDataSetQuery()->GetStr(145806));
		CMySize sizeNum;
		CMyBitmap::GetFontSize(sizeNum);
		IAni* pBack = GameDataSetQuery()->GetDataAni(g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE, 30*1000);
		if (pBack)
		{
			CMyBitmap* pBmp = pBack->GetFrame(0);
			if (pBmp)
			{
				RECT rcSrc;
				rcSrc.left		=0;
				rcSrc.top		=0;
				rcSrc.right		=pBmp->GetWidth();
				rcSrc.bottom	=pBmp->GetHeight();
				pBack->ShowEx(0, nShowX - 2, nShowY - 2, &rcSrc, strlen(szRevive) * sizeNum.iWidth + 4, sizeNum.iHeight + 4);
			}
		}
		CMyBitmap::ShowString(nShowX, nShowY, 0xFFFFFFFF, szRevive);
		CMyBitmap::ShowString(nShowX + strlen(GameDataSetQuery()->GetStr(145805)) * sizeNum.iWidth, nShowY, dwNumColor, szNum);
	}
}

void CCorpsWar::SendAction0A()
{
	CMsg1033 msg;
	if (msg.Create(10))
		msg.Send();
}

void CCorpsWar::AddRequest(OBJID id)
{
	for (std::vector<OBJID>::iterator it = m_setRequest.begin(); it != m_setRequest.end(); it++)
	{
		if (*it == id)
			return;
	}
	m_setRequest.push_back(id);
	CORPSWAR_CMD cmd;
	cmd.dwCommand	=CMD_NORMAL + 844;
	cmd.dwData		=id;
	m_setCmd.push_back(cmd);
	::PostCmd(CMD_NORMAL + 845, 0);
}

void CCorpsWar::ProcessCmd()
{
	if (m_setCmd.size() == 0)
		return;
	CORPSWAR_CMD cmd = m_setCmd.front();
	::PostCmd(cmd.dwCommand, cmd.dwData);
	m_setCmd.pop_front();
}

void CCorpsWar::DelRequest(OBJID id)
{
	for (std::vector<OBJID>::iterator it = m_setRequest.begin(); it != m_setRequest.end(); it++)
	{
		if (*it == id)
		{
			m_setRequest.erase(it);
			return;
		}
	}
}

void CCorpsWar::AnswerA(int nMode, DWORD dwData)
{
	if (nMode == 0)
	{
		CMsg1033 msg;
		if (msg.Create(9))
		{
			msg.Send();
			m_setCmd.clear();
			m_setRequest.clear();
		}
	}
	else if (nMode == 1)
	{
		CMsg1033::MSG_Entry info;
		memset(&info, 0, sizeof(info));
		info.dwData	=dwData;
		CMsg1033 msg;
		if (msg.Create(8, &info))
		{
			msg.Send();
			m_setCmd.clear();
			m_setRequest.clear();
		}
	}
}

void CCorpsWar::AnswerB(int nMode, DWORD dwData)
{
	if (nMode == 0)
	{
		CMsg1033 msg;
		if (msg.Create(7))
		{
			msg.Send();
			m_setCmd.clear();
			m_setRequest.clear();
		}
	}
	else if (nMode == 1)
	{
		CMsg1033::MSG_Entry info;
		memset(&info, 0, sizeof(info));
		info.dwData	=dwData;
		CMsg1033 msg;
		if (msg.Create(6, &info))
		{
			msg.Send();
			m_setCmd.clear();
			m_setRequest.clear();
		}
	}
}

BOOL CCorpsWar::IsCmdEmpty()
{
	return m_setCmd.size() == 0;
}

void CCorpsWar::SetLandName(const char* pszName)
{
	if (!pszName || strlen(pszName) == 0)
		return;
	strncpy(m_szLand, pszName, 15);
	m_szLand[strlen(m_szLand)]	=0;
}

void CCorpsWar::SetPoleName(const char* pszName)
{
	if (!pszName || strlen(pszName) == 0)
		return;
	strncpy(m_szPole, pszName, 15);
	m_szPole[strlen(m_szPole)]	=0;
}

int CCorpsWar::GetState()
{
	return m_nState;
}

void CCorpsWar::ClearSynRank()
{
	for (int i = 0; i < 3; i++)
	{
		m_setSynRank[i].strName	="";
		m_setSynRank[i].dwData	=0;
	}
}

void CCorpsWar::SetPoleId(OBJID id)
{
	m_idPole	=id;
}

OBJID CCorpsWar::GetPoleId()
{
	return m_idPole;
}

void CCorpsWar::SetDataE8(DWORD dwData)
{
	m_dwDataE8	=dwData;
}

void CCorpsWar::SetDataEC(DWORD dwData)
{
	m_dwDataEC	=dwData;
}

void CCorpsWar::GetDataE8(DWORD* pdwData, DWORD* pdwMax)
{
	*pdwData	=m_dwDataE8;
	*pdwMax	=strtol(GameDataSetQuery()->GetStr(161033), NULL, 10);
	if (*pdwMax == 0)
		*pdwMax	=200000000;
}

void CCorpsWar::GetDataEC(DWORD* pdwData, DWORD* pdwMax)
{
	*pdwData	=m_dwDataEC;
	*pdwMax	=strtol(GameDataSetQuery()->GetStr(161034), NULL, 10);
	if (*pdwMax == 0)
		*pdwMax	=200000000;
}

CORPSWAR_RANK* CCorpsWar::GetHeroSynRank(int* pnIndex)
{
	*pnIndex	=0;
	const char* pszSyn = g_objHero.GetSyndicate();
	if (!pszSyn)
		return NULL;
	for (int i = 0; i < 3; i++)
	{
		if (strcmp(pszSyn, m_setSynRank[i].strName.c_str()) == 0)
		{
			*pnIndex	=i;
			return &m_setSynRank[i];
		}
	}
	return NULL;
}

CORPSWAR_RANK* CCorpsWar::GetSynRank(int nIndex)
{
	if (nIndex < 0 || nIndex >= 3)
		return NULL;
	return &m_setSynRank[nIndex];
}

void CCorpsWar::SetPlayerRank(int nIndex, DWORD dwData, const char* pszName)
{
	if (nIndex < 0 || nIndex >= 5)
		return;
	if (!pszName || strlen(pszName) == 0)
		return;
	m_setPlayerRank[nIndex].dwData	=dwData;
	m_setPlayerRank[nIndex].strName	=pszName;
}

void CCorpsWar::ClearPlayerRank()
{
	for (int i = 0; i < 5; i++)
	{
		m_setPlayerRank[i].strName	="";
		m_setPlayerRank[i].dwData	=0;
	}
}

CORPSWAR_RANK* CCorpsWar::GetHeroPlayerRank(int* pnIndex)
{
	*pnIndex	=0;
	for (int i = 0; i < 5; i++)
	{
		if (strcmp(g_objHero.GetName(), m_setPlayerRank[i].strName.c_str()) == 0)
		{
			*pnIndex	=i;
			return &m_setPlayerRank[i];
		}
	}
	return NULL;
}

CORPSWAR_RANK* CCorpsWar::GetPlayerRank(int nIndex)
{
	if (nIndex < 0 || nIndex >= 5)
		return NULL;
	return &m_setPlayerRank[nIndex];
}

void CCorpsWar::SetText154(const char* pszText, DWORD dwData)
{
	if (!pszText || strlen(pszText) == 0)
		return;
	m_strText154	=pszText;
	m_dwData164		=dwData;
}

const char* CCorpsWar::GetText154()
{
	return m_strText154.c_str();
}

DWORD CCorpsWar::GetData164()
{
	return m_dwData164;
}

void CCorpsWar::SetKill(DWORD dwKill)
{
	m_dwKill	=dwKill;
}

DWORD CCorpsWar::GetKill()
{
	return m_dwKill;
}

void CCorpsWar::GetData170(DWORD* pdwData170, DWORD* pdwData174)
{
	*pdwData170	=m_dwData170;
	*pdwData174	=m_dwData174;
}

void CCorpsWar::SetData170(DWORD dwData170, DWORD dwData174)
{
	m_dwData170	=dwData170;
	m_dwData174	=dwData174;
}

DWORD CCorpsWar::GetGold16C()
{
	return m_dwGold16C;
}

void CCorpsWar::SetGold16C(DWORD dwGold)
{
	m_dwGold16C	=dwGold;
}

int CCorpsWar::GetName178Amount()
{
	return m_setName178.size();
}

const char* CCorpsWar::GetName178(int nIndex)
{
	if (nIndex < 0 || m_setName178.size() == 0 || (UINT)nIndex >= m_setName178.size())
		return NULL;
	return m_setName178[nIndex].c_str();
}

int CCorpsWar::GetName188Amount()
{
	return m_setName188.size();
}

const char* CCorpsWar::GetName188(int nIndex)
{
	if (nIndex < 0 || m_setName188.size() == 0 || (UINT)nIndex >= m_setName188.size())
		return NULL;
	return m_setName188[nIndex].c_str();
}

DWORD CCorpsWar::GetData198()
{
	return m_dwData198;
}

void CCorpsWar::SetData198(DWORD dwData)
{
	m_dwData198	=dwData;
}

void CCorpsWar::SetCountDown(DWORD dwSecond)
{
	m_dwCountDownTime	=::TimeGet();
	m_dwCountDown		=dwSecond;
}

DWORD CCorpsWar::GetCountDown()
{
	if ((int)(m_dwCountDown - (::TimeGet() - m_dwCountDownTime) / 1000) < 0)
		return 0;
	return m_dwCountDown - (::TimeGet() - m_dwCountDownTime) / 1000;
}

int CCorpsWar::GetResult()
{
	return m_nResult;
}

void CCorpsWar::AddName188(const char* pszName)
{
	if (!pszName || strlen(pszName) == 0)
		return;
	m_setName188.push_back(std::string(pszName));
}

void CCorpsWar::ClearName188()
{
	m_setName188.clear();
}

void CCorpsWar::ClearName178()
{
	m_setName178.clear();
}

void CCorpsWar::AddName178(const char* pszName)
{
	if (!pszName || strlen(pszName) == 0)
		return;
	m_setName178.push_back(std::string(pszName));
}

void CCorpsWar::QueryName178(OBJID id)
{
	if (id == 0)
		this->ClearName178();
	CMsgName msg;
	if (msg.Create(171, "", id))
		msg.Send();
}

void CCorpsWar::QueryName188()
{
	this->ClearName188();
	CMsgName msg;
	if (msg.Create(170, "", 0))
		msg.Send();
}

void CCorpsWar::Query()
{
	if (CorpsWarQuery()->GetState() == -1)
		return;
	CMsg1033 msg;
	if (msg.Create(13))
		msg.Send();
	if (msg.Create(14))
		msg.Send();
	this->QueryLand();
}

void CCorpsWar::ShowText(int nBottom, int nPosX, int nPosY, const VECTOR_CORPSWARTEXT* pSetText, int nWidth)
{
	CMySize sizeFont;
	CMyBitmap::GetFontSize(sizeFont);
	int nStep = sizeFont.iHeight * 2 / 3;
	int nLines = (nBottom - nPosY) / nStep;
	int nHeight = 0;
	if (nLines != 0)
		nHeight	=nLines * nStep + 10;
	IAni* pBack = GameDataSetQuery()->GetDataAni(g_strControlAni, "CorpsW_tmd3", EXIGENCE_IMMEDIATE, 30*1000);
	if (pBack && nHeight)
	{
		CMyBitmap* pBmp = pBack->GetFrame(0);
		if (pBmp)
		{
			RECT rcSrc;
			rcSrc.left		=0;
			rcSrc.top		=0;
			rcSrc.right		=rcSrc.left + pBmp->GetWidth();
			rcSrc.bottom	=rcSrc.top + pBmp->GetHeight();
			pBack->ShowEx(0, nPosX, nPosY, &rcSrc, nWidth, nHeight);
		}
	}
	for (VECTOR_CORPSWARTEXT::const_iterator it = pSetText->begin(); it != pSetText->end(); it++)
		CMyBitmap::ShowString(it->nPosX, it->nPosY, it->dwColor, it->strText.c_str(), NULL, 12);
}

void CCorpsWar::AddTip(std::string strTip)
{
	if (m_setTip.size() >= 15)
		m_setTip.pop_front();
	m_setTip.push_back(strTip);
}

DEQUE_CORPSWARSTRING* CCorpsWar::GetTipSet()
{
	return &m_setTip;
}

void CCorpsWar::ClearTip()
{
	m_setTip.clear();
}

bool CCorpsWar::Revive()
{
	if (g_objHero.IsDead() || g_objHero.IsGhost())
	{
		if (CorpsWarQuery()->GetData04())
		{
			this->AnswerA(0, 0);
			return true;
		}
		::PostCmd(CMD_NORMAL + 197, 160756);
		return true;
	}
	if (!this->FindDeadEudemon())
	{
		::PostCmd(CMD_NORMAL + 197, 161057);
		return true;
	}
	if (!(g_objGameMap.GetType() & 0x80))
		return true;
	if (m_bRevive)
		return true;
	m_bRevive	=true;
	m_bReviveBD	=false;
	m_bReviveBE	=false;
	m_dwReviveTime	=::TimeGet();
	g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161055), _TXTATR_NORMAL, 0xFF0000FF, 0x10, false, true);
	return true;
}

bool CCorpsWar::FindDeadEudemon()
{
	for (int i = 0; i < g_objHero.GetPetRoleAmount(0); i++)
	{
		CPet* pPet = g_objHero.GetPetRoleByIndex(i, 0);
		if (!pPet)
			continue;
		CItem* pItem = g_objHero.GetItem(pPet->GetItemID(), true);
		if (pItem && pItem->IsMonsterDie() && pItem->GetWarGhostExp() <= 0)
		{
			m_dwReviveItem	=pItem->GetID();
			return true;
		}
	}
	return false;
}

void CCorpsWar::ProcessRevive()
{
	if (!m_bRevive)
		return;
	if (::TimeGet() < m_dwReviveTime + 20000)
		return;
	if (m_bReviveBE)
	{
		if (m_bReviveBD)
			CorpsWarQuery()->AnswerB(0, 0);
		else
			CorpsWarQuery()->AnswerB(1, m_dwReviveItem);
	}
	else
	{
		this->AnswerA(1, m_dwReviveItem);
	}
	m_bRevive	=false;
}

void CCorpsWar::ResetRevive()
{
	m_dwReviveTime	=0;
	m_bRevive		=false;
	m_bReviveBE		=false;
	m_bReviveBD		=false;
}

void CCorpsWar::StartRevive(DWORD dwData, bool bDataBE, bool bDataBD)
{
	if (m_bRevive)
		return;
	m_bReviveBD		=bDataBD;
	m_bReviveBE		=bDataBE;
	m_dwReviveItem	=dwData;
	m_bRevive		=true;
	m_dwReviveTime	=::TimeGet();
}

void CCorpsWar::SetDataC4(DWORD dwData)
{
	m_dwDataC4	=dwData;
}

DWORD CCorpsWar::GetDataC4()
{
	return m_dwDataC4;
}

void CCorpsWar::SetData1DC(DWORD dwData)
{
	m_dwData1DC	=dwData;
}

DWORD CCorpsWar::GetData1DC()
{
	return m_dwData1DC;
}

void CCorpsWar::SetSide(OBJID id)
{
	m_idSide	=id;
}

OBJID CCorpsWar::GetSide()
{
	return m_idSide;
}

void CCorpsWar::SendAction0F()
{
	CMsg1033 msg;
	if (msg.Create(15))
		msg.Send();
}

void CCorpsWar::SetExp(__int64 i64Exp)
{
	m_i64Exp	=i64Exp;
}

void CCorpsWar::SetGold(__int64 i64Gold)
{
	m_i64Gold	=i64Gold;
}

__int64 CCorpsWar::GetExp()
{
	return m_i64Exp;
}

__int64 CCorpsWar::GetGold()
{
	return m_i64Gold;
}

void CCorpsWar::SetResultShow(int nShow)
{
	m_nResultShow	=nShow;
}

int CCorpsWar::GetResultShow()
{
	return m_nResultShow;
}

void CCorpsWar::ShowResult()
{
	m_bResultShowTime	=true;
	m_dwResultShowTime	=::TimeGet();
	if (m_nResultShow != 2)
	{
		m_nResultShow	=2;
		::PostCmd(CMD_NORMAL + 879, 2);
	}
}

void CCorpsWar::SendMsgNameC8()
{
	CMsgName msg;
	if (msg.Create(200, "", 0))
		msg.Send();
}

void CCorpsWar::QueryLand()
{
	if (CorpsWarQuery()->GetLandId() == 0)
	{
		CorpsWarQuery()->SetText154(GameDataSetQuery()->GetStr(10840), 0);
		return;
	}
	CMsgName msg;
	if (msg.Create(177, "", 0))
		msg.Send();
}

int CCorpsWar::GetMemberAmount()
{
	return m_setMember.size();
}

CORPSWAR_MEMBER* CCorpsWar::GetMemberByIndex(USHORT usIndex)
{
	if (m_setMember.size() == 0)
		return NULL;
	if (usIndex >= m_setMember.size())
		return NULL;
	return &m_setMember[usIndex];
}

void CCorpsWar::ClearMember()
{
	m_setMember.clear();
}

void CCorpsWar::AddMember(const CORPSWAR_MEMBER* pMember)
{
	m_setMember.push_back(*pMember);
}

void CCorpsWar::SetMemberPos(OBJID id, DWORD dwPosX, DWORD dwPosY)
{
	for (UINT i = 0; i < m_setMember.size(); i++)
	{
		if (m_setMember[i].id == id)
		{
			m_setMember[i].dwPosX	=dwPosX;
			m_setMember[i].dwPosY	=dwPosY;
		}
	}
}

void CCorpsWar::Process()
{
	this->ProcessMember();
	this->ProcessRevive();
}

void CCorpsWar::ProcessMember()
{
	if (m_nState != 0)
		return;
	if (!(g_objGameMap.GetType() & 0x80))
		return;
	for (UINT i = 0; i < m_setMember.size(); i++)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_setMember[i].id, false);
		if (!pPlayer)
			continue;
		if (!pPlayer->m_objEffect.TestEffect("pate"))
			pPlayer->m_objEffect.Add("pate", 0, 0, pPlayer->GetLook(), 0);
	}
}
