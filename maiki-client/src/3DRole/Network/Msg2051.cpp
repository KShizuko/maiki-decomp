#include "AllMsg.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "RecordMap.h"
#include "FeatureHub.h"
#include <stdio.h>
#include <new>
#include <stdlib.h>
#include <string.h>

CMsg2051::CMsg2051()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsg2051::~CMsg2051()
{

}

BOOL CMsg2051::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE2051 == this->GetType();
}

bool CMsg2051::Create(USHORT usAction, DWORD dwData8, DWORD dwData0C)
{
	this->Init();
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE2051;
	m_pInfo->dwData0C	=dwData0C;
	m_pInfo->usAction	=usAction;
	m_pInfo->dwData8	=dwData8;

	m_pInfo->unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}

void CMsg2051::Process(void* pInfo)
{
	switch (m_pInfo->usAction)
	{
	case 1:
		if (g_objHero.GetID() == m_pInfo->dwData8)
		{
			g_objHero.SetDataDD8(m_pInfo->dwData0C, (USHORT)m_pInfo->dwData10);
		}
		break;
	case 2:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->dwData8, false);
			if (!pPlayer)
				break;
			HeroRecord1448 rec;
			memset(&rec, 0, sizeof(rec));
			rec.dwData20 = 0;
			rec.dwData24 = pPlayer->GetID();
			strcpy(rec.szName, pPlayer->GetName());
			if (g_objHero.GetDataDD8()->pRec)
				strcpy(rec.szData10, g_objHero.GetDataDD8()->pRec->szName);
			g_objHero.SetRecord1474(&rec);
			::PostCmd(CMD_NORMAL + 401, 0);
		}
		break;
	case 3:
		if (m_pInfo->dwData0C == 0)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(129070));
		}
		else
		{
			PlayerLinkRec* pRec = g_objHero.GetRecord149C(g_objHero.GetDataDD8()->idLink, 0);
			if (pRec)
				pRec->usStatus = 1;
		}
		break;
	case 4:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->dwData8, false);
			if (!pPlayer)
				break;
			HeroRecord1448 rec;
			rec.dwData24 = pPlayer->GetID();
			rec.dwData20 = pPlayer->GetDataDD8()->idLink;
			strcpy(rec.szName, pPlayer->GetName());
			if (m_StrPacker.GetStrAmount() > 0)
				m_StrPacker.GetString(0, rec.szData10, 16);
			else
				strcpy(rec.szData10, "");
			g_objHero.SetRecord1448(&rec);
			::PostCmd(CMD_NORMAL + 400, 0);
		}
		break;
	case 5:
		if (m_pInfo->dwData0C == 0)
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(129071));
		break;
	case 12:
	case 18:
	case 23:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			if (nAmount == 0)
				break;
			if (m_pInfo->usAction == 12)
				g_objHero.ClearRecord14AC();
			char szLine[256] = "";
			HeroRecord14AC rec;
			for (int i = 0; i < nAmount; i++)
			{
				m_StrPacker.GetString(i, szLine, 256);
				sscanf(szLine, "%u %d %d %s", &rec.id, (int*)&rec.usData06, (int*)&rec.bData18, rec.szName);
				rec.usData04 = 100;
				HeroRecord14AC* pRec = g_objHero.GetRecord14AC(rec.id);
				if (pRec)
					*pRec = rec;
				else
					g_objHero.AddRecord14AC(&rec);
			}
			::PostCmd(CMD_NORMAL + 402, 0);
		}
		break;
	case 16:
		{
		PlayerLinkRec rec;
		memset(&rec, 0, sizeof(rec));
		rec.id = m_pInfo->dwData0C;
		if (m_StrPacker.GetStrAmount() > 0)
			m_StrPacker.GetString(0, rec.szName, 16);
		if (g_objHero.GetID() == m_pInfo->dwData8)
		{
			rec.usStatus = 1;
			::PostCmd(CMD_NORMAL + 403, 0);
		}
		else
		{
			rec.usStatus = 4;
		}
		g_objHero.AddRecord149C(&rec);
		}
		if (g_objHero.GetID() == m_pInfo->dwData8)
		{
			g_objHero.SetDataDD8(m_pInfo->dwData0C, (USHORT)m_pInfo->dwData10);
		}
		break;
	case 19:
		g_objHero.DelRecord14AC(m_pInfo->dwData8);
		break;
	case 24:
		g_objHero.SetData1440(m_pInfo->dwData8);
		::PostCmd(CMD_NORMAL + 623, 0);
		break;
	case 25:
		{
			char szFirst[16], szSecond[16];
			memset(szFirst, 0, sizeof(szFirst));
			memset(szSecond, 0, sizeof(szSecond));
			if (m_StrPacker.GetStrAmount() > 0)
			{
				m_StrPacker.GetString(0, szFirst, 16);
				m_StrPacker.GetString(1, szSecond, 16);
			}

			HERO_RECORD1C04* pRecord = g_objHero.GetRecord1C04();
			if (pRecord)
			{
				char szThird[64] = "";
				m_StrPacker.GetString(2, szThird, 16);
				pRecord->bData1C = (int)m_pInfo->dwData10 > 0;
				pRecord->bData1D = atoi(szThird) > 0;
				IEntryMap* pEntryMap = g_objHero.QueryEntryMap();
				pEntryMap->SetData14(atoi(szThird) > 0);
				::PostCmd(CMD_NORMAL + 430, 0);
			}

			g_objHero.SetData1444(atoi(szFirst));
			g_objHero.SetData142C(szSecond);
			g_objHero.SetData143C(m_pInfo->dwData0C);
			g_objHero.SetData1440(m_pInfo->dwData8);
			if (m_StrPacker.GetStrAmount() >= 4)
			{
				char szString3[256] = "";
				m_StrPacker.GetString(3, szString3, 256);
				FeatureHubQuery()->SetData310(atoi(szString3));
			}
			if (m_StrPacker.GetStrAmount() >= 5)
			{
				char szString4[256] = "";
				m_StrPacker.GetString(4, szString4, 256);
				FeatureHubQuery()->SetData370(atoi(szString4) == 1);
			}

			DWORD dwDataDDC = g_objHero.GetDataDD8()->idLink;
			HeroInfo1510* pInfo1510 = g_objHero.GetInfo1510();
			if (dwDataDDC != 0 && dwDataDDC == (DWORD)atoi(szFirst))
			{
				if (dwDataDDC == (DWORD)atoi(szFirst))
					::PostCmd(CMD_NORMAL + 617, m_pInfo->dwData10);
			}
			else if (pInfo1510 && pInfo1510->dwData38 != 0 && pInfo1510->dwData38 == m_pInfo->dwData8)
				::PostCmd(CMD_NORMAL + 618, 1);
			else
				::PostCmd(CMD_NORMAL + 618, 0);
		}
		break;
	case 27:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			if (nAmount <= 0)
				break;
			char szLine[256] = "";
			int nKey = 0;
			for (int i = 0; i < nAmount; i++)
			{
				memset(szLine, 0, sizeof(szLine));
				m_StrPacker.GetString(i, szLine, 256);
				EntryMapInfo info;
				if (5 == sscanf(szLine, "%u %d %s %d %d", &info.dwData0, &nKey, info.szName4, &info.nData14, &info.nData18))
				{
					IEntryMap* pEntryMap = g_objHero.QueryEntryMap();
					if (pEntryMap)
						pEntryMap->AddEntry(nKey, info);
				}
			}
			g_objHero.QueryEntryMap()->SetData14(m_pInfo->dwData0C != 0);
			::PostCmd(CMD_NORMAL + 818, m_pInfo->dwData8);
		}
		break;
	case 28:
		{
			HERO_RECORD1C04 rec;
			HERO_RECORD1C04* pRecord = g_objHero.GetRecord1C04();
			if (pRecord)
				memcpy(&rec, pRecord, sizeof(rec));
			rec.bData00 = m_pInfo->dwData10 != 0;
			rec.dwData04 = m_pInfo->dwData0C;
			rec.dwData0C = m_pInfo->dwData8;
			CItem* pItem = g_objHero.GetItem1BF8();
			if (!pItem)
			{
				pItem = new (std::nothrow) CItem;
				if (!pItem)
					break;
				if (!pItem->Create(99999, rec.dwData04))
				{
					delete pItem;
					break;
				}
			}
			if (pItem->GetTypeID() != rec.dwData04 && !pItem->Create(99999, rec.dwData04))
				break;
			char szData[256] = "";
			m_StrPacker.GetString(0, szData, 256);
			if (7 == sscanf(szData, "%u %d %d %d %u %u %d", &rec.dwData10, &rec.dwData08, &rec.dwData14, &rec.dwData18, &rec.dwData20, &rec.dwData24, &rec.dwData28))
				g_objHero.SetItem1BF8(pItem, &rec);
			pItem = g_objHero.GetItem1BFC();
			if (!pItem)
			{
				pItem = new (std::nothrow) CItem;
				if (!pItem)
					break;
				if (!pItem->Create(99998, rec.dwData10))
				{
					delete pItem;
					break;
				}
			}
			if (pItem->GetTypeID() != rec.dwData10 && !pItem->Create(99998, rec.dwData10))
				break;
			g_objHero.SetItem1BFC(pItem);
		}
		break;
	case 31:
		if (!g_objPlayerSet.GetPlayer(m_pInfo->dwData0C, true))
			break;
		switch (m_pInfo->dwData10)
		{
		case 1:
			g_objHero.m_objEffect.Add("fam_gain", 0, 0, 0, 0);
			break;
		case 2:
			g_objHero.m_objEffect.Add("fam_exp", 0, 0, 0, 0);
			break;
		case 3:
			g_objHero.m_objEffect.Add("fam_gain_special", 0, 0, 0, 0);
			break;
		case 4:
			g_objHero.m_objEffect.Add("fam_exp_special", 0, 0, 0, 0);
			break;
		}
		break;
	case 33:
		::PostCmd(CMD_NORMAL + 445, 0);
		g_objHero.SetData63C4(1);
		break;
	case 34:
		FeatureHubQuery()->SetData310(m_pInfo->dwData0C);
		::PostCmd(CMD_NORMAL + 923, 0);
		break;
	}
}
