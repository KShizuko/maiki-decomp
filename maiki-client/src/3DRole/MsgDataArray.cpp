#include "MsgDataArray.h"
#include "Hero.h"
#include "BitIdSet.h"
#include "GamePlayerSet.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "3DRoleData.h"
#include "3DRoleDataEx.h"
#include "NDsound.h"
#include "Item.h"
#include "Pet.h"
#include "Nobility.h"
#include "CorpsWar.h"
#include "SynTotem.h"
#include "SynPrompt.h"
#include "DefShare.h"
#include "PotencyShare.h"
#include "FeatureHub.h"
#include "SchoolMember.h"
#include "Instruct.h"
#include "CharmRank.h"
#include "Shop.h"

CMsgDataArray::CMsgDataArray()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgDataArray::~CMsgDataArray()
{

}

BOOL CMsgDataArray::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_DATAARRAY != this->GetType())
		return false;

	return true;
}

void CMsgDataArray::Process(void* pInfo)
{
	switch (m_pInfo->ucAction)
	{
	case _DATAARRAY_ACTION_MEDAL:
		{
			for (int i = 0; i < m_pInfo->ucAmount; i++)
				g_objHero.AddMedaleTitle(m_pInfo->ucChar[i]);
		}
		break;
	case _DATAARRAY_ACTION_HONORTITLE:
		{
			for (int i = 0; i < m_pInfo->ucAmount; i++)
				g_objHero.AddHororTitle(m_pInfo->ucChar[i]);
		}
		break;
	case _DATAARRAY_ACTION_HERO4CD8:
		g_objHero.SetData4CD8(m_pInfo->dwLong[0], m_pInfo->dwLong[1], m_pInfo->dwLong[2]);
		break;
	case _DATAARRAY_ACTION_HERO5184:
		g_objHero.m_dwData5184 = m_pInfo->dwLong[1];
		g_objHero.m_dwData5188 = m_pInfo->dwLong[2];
		g_objHero.m_dwData5E14 = m_pInfo->dwLong[3];
		g_objHero.m_dwData5E1C = m_pInfo->dwLong[4];
		g_objHero.m_dwData5E24 = m_pInfo->dwLong[5];
		break;
	case _DATAARRAY_ACTION_KOPOWER:
		CHero::SetKoPower((USHORT)m_pInfo->dwLong[0]);
		break;
	case _DATAARRAY_ACTION_HERO4F30:
		{
			for (int i = 0; i < 5; i++)
				g_objHero.m_dwData4F30[i] = m_pInfo->dwLong[i];
			::PostCmd(CMD_NORMAL + 210);
		}
		break;
	case _DATAARRAY_ACTION_HERO4F44:
		{
			for (int i = 0; i < 7; i++)
				g_objHero.m_wData4F44[i] = (WORD)m_pInfo->dwLong[i];
		}
		break;
	case _DATAARRAY_ACTION_TABLE:
		{
			g_objHero.m_dwTableParam[0] = m_pInfo->dwLong[0];
			g_objHero.AddTableRecord(m_pInfo->dwLong[0], m_pInfo->dwLong[3], m_pInfo->dwLong[1], _TABLERECORD_NONE, false);
			for (int i = 4; i < m_pInfo->ucAmount; i += 3)
				g_objHero.AddTableRecord(m_pInfo->dwLong[0], m_pInfo->dwLong[i+2], m_pInfo->dwLong[i+1], m_pInfo->dwLong[i], true);
			::PostCmd(CMD_NORMAL + 214, 1);
		}
		break;
	case _DATAARRAY_ACTION_CHECKDATA3:
		g_objHero.SetCheckData(m_pInfo->dwLong[0], 0);
		g_objHero.SetCheckData(m_pInfo->dwLong[1], 1);
		g_objHero.SetCheckData(m_pInfo->dwLong[2], 2);
		g_objHero.m_dwData52D8 = m_pInfo->dwLong[3];
		::PostCmd(CMD_NORMAL + 226, 1);
		break;
	case _DATAARRAY_ACTION_CHECKDATA1:
		g_objHero.SetCheckData(m_pInfo->dwLong[0], 0);
		g_objHero.m_dwData52D8 = m_pInfo->dwLong[1];
		::PostCmd(CMD_NORMAL + 226, 1);
		break;
	case _DATAARRAY_ACTION_DATA5320:
		g_objHero.SetData5320(m_pInfo->dwLong[0], m_pInfo->dwLong[1], m_pInfo->dwLong[2], m_pInfo->dwLong[3]);
		::PostCmd(CMD_NORMAL + 231);
		break;
	case _DATAARRAY_ACTION_BITIDSET:
	case _DATAARRAY_ACTION_BITIDSET + 1:
	case _DATAARRAY_ACTION_BITIDSET + 2:
	case _DATAARRAY_ACTION_BITIDSET + 3:
	case _DATAARRAY_ACTION_BITIDSET + 4:
		g_objBitIdSet.SetMask(m_pInfo->dwLong[0], m_pInfo->dwLong[1], m_pInfo->ucAction - _DATAARRAY_ACTION_BITIDSET);
		break;
	case _DATAARRAY_ACTION_HERO549C:
		g_objHero.m_dwData549C = m_pInfo->dwLong[0];
		g_objHero.m_dwData54A4 = ::TimeGet();
		g_objHero.m_dwData54A0 = m_pInfo->dwLong[1] * 1000;
		g_objHero.m_dwData54A8 = m_pInfo->dwLong[2];
		break;
	case _DATAARRAY_ACTION_HERO11E4:
		{
			DWORD dwData[6];
			dwData[0] = m_pInfo->dwLong[0];
			dwData[1] = m_pInfo->dwLong[1];
			dwData[2] = ::TimeGet();
			dwData[3] = m_pInfo->dwLong[3];
			dwData[4] = m_pInfo->dwLong[4];
			dwData[5] = m_pInfo->dwLong[5];
			OBJID idItem = m_pInfo->dwLong[2];
			CItem* pItem = g_objHero.GetItem(idItem, true);
			if (!pItem)
				pItem = g_objHero.GetPackageItem(idItem);
			if (pItem)
			{
				if (pItem->m_dwData390 != 0)
					break;
				pItem->SetRecord0A8(dwData);
			}
			if (pItem->m_dwData390 != 0)
				break;
			::PostCmd(CMD_NORMAL + 3, 1);
			::PostCmd(CMD_NORMAL + 252, idItem);
		}
		break;
	case _DATAARRAY_ACTION_100:
		{
			DWORD dwData[6];
			for (int i = 0; i < 4; i++)
				dwData[i] = m_pInfo->dwLong[i];
			dwData[4] = m_pInfo->dwLong[5];
			dwData[5] = m_pInfo->dwLong[4];
			g_objHero.SetData624C(dwData);
		}
		break;
	case _DATAARRAY_ACTION_104:
		g_objHero.SetRecord61E0(m_pInfo->dwLong[0], m_pInfo->dwLong[1], m_pInfo->dwLong[2], m_pInfo->dwLong[3], m_pInfo->dwLong[4]);
		break;
	case _DATAARRAY_ACTION_105:
		{
			CItem* pItem = g_objHero.GetItem(m_pInfo->dwLong[2], true);
			if (!pItem)
				break;
			if (pItem->GetRecord0A8() && *(DWORD*)pItem->GetRecord0A8() == m_pInfo->dwLong[0])
				pItem->FreeRecord0A8();
		}
		break;
	case _DATAARRAY_ACTION_106:
		{
			if (g_objHero.GetSex() == 1)
				g_objHero.m_dwData5330 = (m_pInfo->dwLong[0] == 0);
			else if (g_objHero.GetSex() == 2)
			{
				g_objHero.SetData5FF8And6000(m_pInfo->dwLong[0], m_pInfo->dwLong[1], m_pInfo->dwLong[2], m_pInfo->dwLong[3]);
			}
		}
		break;
	case _DATAARRAY_ACTION_107:
		{
			OBJID idSender		= m_pInfo->dwLong[0];
			OBJID idReceiver	= m_pInfo->dwLong[1];
			if (g_objHero.GetID() == idSender)
			{
				g_objHero.m_objEffect.Add("flower1", 0, 0, 0, 0);
				::DXPlaySound("Sound/flower1.wav", 0, 0, 0, 0, 100);
				if (m_pInfo->dwLong[5] == 0)
					g_objHero.m_dwData5330 = 0;
				char szMsg[255] = {0};
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idReceiver);
				if (!pPlayer)
					break;
				sprintf(szMsg, GameDataSetQuery()->GetStr(142600), pPlayer->GetName());
				g_objGameMsg.AddMsg(szMsg);
			}
			else if (g_objHero.GetID() == idReceiver)
			{
				g_objHero.m_dwData5338 = 1;
				if (m_pInfo->dwLong[5] == 0)
				{
					::PostCmd(CMD_NORMAL + 233, idSender);
					g_objHero.SetData600C(0);
				}
				else
				{
					::PostCmd(CMD_NORMAL + 250, idSender);
					g_objHero.SetItemTypeName533C(m_pInfo->dwLong[5]);
					g_objHero.SetData600C((m_pInfo->dwLong[2] != 0) + 1);
				}
				int nDelta = 0;
				DWORD dwKind = 0;
				if (m_pInfo->dwLong[2] == 0)
				{
					nDelta = g_objHero.SetData5FF8(m_pInfo->dwLong[3], m_pInfo->dwLong[4]);
					dwKind = 1000;
				}
				else
				{
					nDelta = g_objHero.SetData6000(m_pInfo->dwLong[3], m_pInfo->dwLong[4]);
					dwKind = 2000;
				}
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idSender);
				if (!pPlayer)
					break;
				const char* pszName = pPlayer->GetName();
				if (!pszName || strlen(pszName) == 0)
					break;
				g_objHero.AddFlowerRecord(pszName, dwKind, nDelta);
			}
			else
			{
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idReceiver);
				if (pPlayer)
				{
					pPlayer->m_objEffect.Add("flower2", 0, 0, pPlayer->GetLook(), 0);
					::DXPlaySound("Sound/flower2.wav", 0, 0, 0, 0, 100);
				}
			}
		}
		break;
	case _DATAARRAY_ACTION_108:
		{
			CPlayer* pRole = (m_pInfo->dwLong[0] == g_objHero.GetID()) ? (CPlayer*)&g_objHero : g_objPlayerSet.GetPlayer(m_pInfo->dwLong[0]);
			if (!pRole)
				break;
			CCharmRank* pCharmRank = pRole->GetCharmRank();
			if (!pCharmRank)
				break;
			pCharmRank->SetRedRose((UCHAR)m_pInfo->dwLong[1], (UCHAR)m_pInfo->dwLong[2]);
			pCharmRank->SetWhiteRose((UCHAR)m_pInfo->dwLong[3], (UCHAR)m_pInfo->dwLong[4]);
			pRole->SetUcA0D();
		}
		break;
	case _DATAARRAY_ACTION_109:
		{
			CPlayer* pRole = (m_pInfo->dwLong[0] == g_objHero.GetID()) ? (CPlayer*)&g_objHero : g_objPlayerSet.GetPlayer(m_pInfo->dwLong[0]);
			if (!pRole)
				break;
			CCharmRank* pCharmRank = pRole->GetCharmRank();
			if (!pCharmRank)
				break;
			if (m_pInfo->dwLong[1])
				pCharmRank->SetWhiteRose((UCHAR)m_pInfo->dwLong[2], (UCHAR)m_pInfo->dwLong[3]);
			else
				pCharmRank->SetRedRose((UCHAR)m_pInfo->dwLong[2], (UCHAR)m_pInfo->dwLong[3]);
			pRole->SetUcA0D();
		}
		break;
	case _DATAARRAY_ACTION_130:
		{
			if (FeatureHubQuery()->GetDataE4() == 0)
			{
				if (m_pInfo->dwLong[0] > 0 || m_pInfo->dwLong[1] >= 1 || m_pInfo->dwLong[2] >= 100)
					::PostCmd(CMD_NORMAL + 893);
				FeatureHubQuery()->SetDataE4(1);
			}
			FeatureHubQuery()->SetDataD4(m_pInfo->dwLong[0], m_pInfo->dwLong[1], m_pInfo->dwLong[2]);
			::PostCmd(CMD_NORMAL + 892);
		}
		break;
	case _DATAARRAY_ACTION_199:
		{
			int nDataA0 = FeatureHubQuery()->GetDataA0();
			CSchoolMember* pTeacher = g_objHero.GetTeacher();
			if (pTeacher && !pTeacher->GetData4A() && pTeacher->GetStatus() && nDataA0 != -1 && nDataA0 != m_pInfo->nLong[1])
			{
				char szMsg[256] = {0};
				sprintf(szMsg, GameDataSetQuery()->GetStr(161213), m_pInfo->dwLong[1]);
				g_objGameMsg.AddMsg(szMsg);
			}
			FeatureHubQuery()->SetData9C(m_pInfo->dwLong[0], m_pInfo->nLong[1]);
			CPotencyShare* pShare = g_objHero.QueryPotencyShare();
			if (!pShare)
				break;
			if (m_pInfo->dwLong[1] > pShare->GetPotency())
				pShare->Reset();
			else
				FeatureHubQuery()->SetData9C(0, 0);
			::PostCmd(CMD_NORMAL + 93);
			::PostCmd(CMD_NORMAL + 881);
		}
		break;
	case _DATAARRAY_ACTION_200:
		g_objHero.QueryDefShare()->SetShare(m_pInfo->dwLong[0], m_pInfo->dwLong[2] >> 16, m_pInfo->dwLong[1], m_pInfo->dwLong[2] & 0xFFFF);
		break;
	case _DATAARRAY_ACTION_201:
		{
			CPlayer* pSender = g_objPlayerSet.GetPlayer(m_pInfo->dwLong[0]);
			if (!pSender)
				break;
			char szMsg[255] = {0};
			CPlayer* pTarget = g_objPlayerSet.GetPlayer(m_pInfo->dwLong[1]);
			if (pTarget)
			{
				char szSender[255] = {0};
				char szTarget[255] = {0};
				strcpy(szSender, pSender->GetName());
				strcpy(szTarget, pTarget->GetName());
				sprintf(szMsg, GameDataSetQuery()->GetStr(142427), szSender, szTarget);
				if (m_pInfo->dwLong[2] & 1)
				{
					if (!pTarget->m_objEffect.TestEffect("defshare"))
						pTarget->m_objEffect.Add("defshare", 0, 0, pSender->GetLook(), 0);
				}
				else if (m_pInfo->dwLong[2] & 2)
				{
					if (!pTarget->m_objEffect.TestEffect("defshare"))
						pTarget->m_objEffect.Add("defshare", 0, 0, pSender->GetLook(), 0);
				}
			}
			else
				sprintf(szMsg, GameDataSetQuery()->GetStr(142428), pSender->GetName());
			g_objGameMsg.AddMsg(szMsg);
		}
		break;
	case _DATAARRAY_ACTION_202:
		{
			g_objHero.QueryPotencyShare()->SetShare(m_pInfo->dwLong[0], m_pInfo->dwLong[1]);
			if (m_pInfo->nLong[1] > FeatureHubQuery()->GetDataA0())
			{
				FeatureHubQuery()->SetData9C(0, 0);
				::PostCmd(CMD_NORMAL + 93);
				::PostCmd(CMD_NORMAL + 881);
				break;
			}
			CPotencyShare* pShare = g_objHero.QueryPotencyShare();
			if (pShare)
				pShare->Reset();
		}
		break;
	case _DATAARRAY_ACTION_203:
		{
			SynTotemData9C data;
			if (m_pInfo->dwLong[1] == 0)
			{
				data.dwData0	= 4;
				data.dwData4	= m_pInfo->dwLong[2];
				data.dwData8	= 0;
			}
			else
			{
				data.dwData0	= 3;
				data.dwData4	= m_pInfo->dwLong[3];
				data.dwData8	= m_pInfo->dwLong[2];
				g_objHero.QuerySynPrompt()->ShowInfo(m_pInfo->dwLong[0]);
				g_objHero.QuerySynTotem()->CheckItemFlag();
				::PostCmd(CMD_NORMAL + 433, 0);
			}
			g_objHero.QuerySynTotem()->SetData9C(&data);
		}
		break;
	case _DATAARRAY_ACTION_205:
		if (m_pInfo->dwLong[0] == g_objHero.GetSydicateID())
			g_objHero.QuerySynTotem()->SetData94(m_pInfo->dwLong[1]);
		else
			g_objHero.QuerySynTotem()->SetData98(m_pInfo->dwLong[1]);
		break;
	case _DATAARRAY_ACTION_206:
		::PostCmd(CMD_NORMAL + 811, m_pInfo->dwLong[0]);
		break;
	case _DATAARRAY_ACTION_207:
		{
			HeroInfo1510* pInfo1510 = g_objHero.GetInfo1510();
			pInfo1510->idPlayer	= m_pInfo->dwLong[0];
			pInfo1510->dwData3C	= m_pInfo->dwLong[1];
			pInfo1510->dwData38	= m_pInfo->dwLong[2];
		}
		::PostCmd(CMD_NORMAL + 403);
		break;
	case _DATAARRAY_ACTION_209:
		{
			OBJID idRole	= m_pInfo->dwLong[0];
			CPlayer* pRole = g_objPlayerSet.GetPlayer(idRole, true);
			if (!pRole)
				break;
			int idMount = 0, nZoom = 0;
			if (!RoleDataQueryEx()->GetMountType(m_pInfo->dwLong[1], m_pInfo->dwLong[3], &idMount, &nZoom))
				break;
			pRole->SetMount(idMount);
			pRole->SetZoomPercent(nZoom);
			pRole->m_Info.dwData84 = m_pInfo->dwLong[3];
			pRole->m_Info.dwData8C = m_pInfo->dwLong[4];
			pRole->m_Info.dwData88 = m_pInfo->dwLong[5];
			pRole->m_Info.dwData90 = m_pInfo->dwLong[2];
			if (g_objHero.GetID() == idRole)
			{
				g_objHero.m_objEffect.Add("rideup", 0, 0, 0, 0);
				g_objHero.m_dwData6314 = 0;
				::PostCmd(CMD_NORMAL + 131);
			}
			else
				pRole->m_objEffect.Add("rideup", 0, 0, pRole->GetLook(), 0);
			if (m_pInfo->dwLong[4] == 1)
			{
				int nValue = m_pInfo->dwLong[5] * 1000 + 300001;
				DynaRankInfo* pInfo = RoleDataQuery()->GetDynaRankInfo(nValue, 2);
				if (pInfo)
					pRole->m_objEffect.Add(pInfo->setStr[2].c_str(), 0, 0, pRole->GetLook(), 0);
				pInfo = RoleDataQuery()->GetDynaRankInfo(nValue, 3);
				if (pInfo)
					pRole->m_objEffect.Add(pInfo->setStr[3].c_str(), 0, 0, pRole->GetLook(), 0);
			}
			RoleDataQuery()->PlaySound("10347", 0, 0, 0, 0, 100);
		}
		break;
	case _DATAARRAY_ACTION_210:
		{
			OBJID idSyn = m_pInfo->dwLong[11];
			if (idSyn == g_objHero.GetSydicateID())
			{
				g_objHero.m_setData636C.clear();
				g_objHero.m_setData637C.clear();
			}
			else
			{
				g_objHero.m_setData6604.clear();
				g_objHero.m_setData6614.clear();
			}
			const USHORT usType636C[4] = {0x37A, 0x2B2, 0x24E, 0x1EA};
			for (int i = 0; i < 4; i++)
			{
				HeroSynAttr636C rec;
				rec.usType	= usType636C[i];
				rec.dwData	= m_pInfo->dwLong[i];
				if (idSyn == g_objHero.GetSydicateID())
					g_objHero.m_setData636C.push_back(rec);
				else
					g_objHero.m_setData6604.push_back(rec);
			}
			for (int i = 2; i < 4; i++)
			{
				HeroSynAttr637C rec;
				rec.nType	= i;
				rec.dwData	= m_pInfo->dwLong[i + 2];
				if (idSyn == g_objHero.GetSydicateID())
					g_objHero.m_setData637C.push_back(rec);
				else
					g_objHero.m_setData6614.push_back(rec);
			}
			for (int i = 4; i < 9; i++)
			{
				HeroSynAttr637C rec;
				rec.nType	= i;
				rec.dwData	= m_pInfo->dwLong[i + 2];
				if (idSyn == g_objHero.GetSydicateID())
					g_objHero.AddSynAttr637C(rec);
				else
					g_objHero.AddSynAttr6614(rec);
			}
		}
		break;
	case _DATAARRAY_ACTION_211:
		{
			char szMsg[256] = "";
			NobilityInfo* pInfo = g_objHero.QueryNobility()->GetInfo();
			char szDonate[64] = "";
			_ultoa(m_pInfo->dwLong[0], szDonate, 10);
			InsertComma(szDonate);
			char szTotal[64] = "";
			_i64toa(pInfo->i64Donation, szTotal, 10);
			InsertComma(szTotal);
			const ChawDetailInfo* pTitle = RoleDataQueryEx()->GetChawDetail(pInfo->nTitle);
			if (pTitle)
				return;
			if (pInfo->nRank == 0)
				sprintf(szMsg, GameDataSetQuery()->GetStr(127213), szDonate, szTotal, pTitle->strText[0].c_str());
			else if (pInfo->nRank > 50 && pInfo->nTitle != 0)
				sprintf(szMsg, GameDataSetQuery()->GetStr(190008), szDonate, szTotal, pTitle->strText[0].c_str());
			else if (pInfo->nRank > 50)
				sprintf(szMsg, GameDataSetQuery()->GetStr(127214), szDonate, szTotal);
			else if (pInfo->nRank < g_objHero.QueryNobility()->GetLastRank())
				sprintf(szMsg, GameDataSetQuery()->GetStr(190009), szDonate, szTotal, pInfo->nRank, pTitle->strText[0].c_str());
			else
				sprintf(szMsg, GameDataSetQuery()->GetStr(127212), szDonate, szTotal, pInfo->nRank, pTitle->strText[0].c_str());
			g_objHero.SetActionMessage(szMsg);
			::PostCmd(CMD_NORMAL + 86);
		}
		break;
	case _DATAARRAY_ACTION_212:
		g_objHero.QuerySynPrompt()->SetData6C(m_pInfo->dwLong[0]);
		g_objHero.QuerySynPrompt()->SetData04(m_pInfo->dwLong[1]);
		g_objHero.QuerySynPrompt()->SetData09(m_pInfo->dwLong[2] > 0);
		break;
	case _DATAARRAY_ACTION_213:
		{
			NobilityInfo30 info;
			info.dwData0	= m_pInfo->dwLong[0];
			info.dwData4	= m_pInfo->dwLong[1];
			info.dwData8	= m_pInfo->dwLong[2];
			info.dwData0C	= m_pInfo->dwLong[3];
			g_objHero.QueryNobility()->SetInfo30(&info);
		}
		break;
	case _DATAARRAY_ACTION_215:
		{
			for (int i = 0; i < 6; i++)
				g_objHero.QueryNobility()->SetDataE0(i, ((__int64)m_pInfo->dwLong[2*i+1] << 32) | m_pInfo->dwLong[2*i]);
			::PostCmd(CMD_NORMAL + 871, 0);
		}
		break;
	case _DATAARRAY_ACTION_216:
		{
			__int64 i64Exp = CorpsWarQuery()->GetExp() + m_pInfo->dwLong[0];
			__int64 i64Gold = CorpsWarQuery()->GetGold() + m_pInfo->dwLong[1];
			CorpsWarQuery()->SetGold(i64Gold);
			CorpsWarQuery()->SetExp(i64Exp);
		}
		break;
	case _DATAARRAY_ACTION_217:
		{
			int i = 0;
			for (; i < m_pInfo->ucAmount - 1; i += 2)
			{
				CFriend* pFriend = g_objHero.GetFriend(m_pInfo->dwLong[i], 0);
				if (pFriend) pFriend->SetData68((__int64)m_pInfo->nLong[i + 1]);
			}
			FeatureHubQuery()->SetData20((__int64)m_pInfo->nLong[i]);
		}
		::PostCmd(CMD_NORMAL + 639);
		break;
	case _DATAARRAY_ACTION_218:
		::PostCmd(CMD_NORMAL + 464, m_pInfo->dwLong[1]);
		::PostCmd(CMD_NORMAL + 179, m_pInfo->dwLong[2] ? 0x0A : 0x0B);
		::PostCmd(CMD_NORMAL + 179, m_pInfo->dwLong[3] ? 0x28 : 0x29);
		::PostCmd(CMD_NORMAL + 179, m_pInfo->dwLong[4] ? 0x32 : 0x33);
		::PostCmd(CMD_NORMAL + 179, m_pInfo->dwLong[5] ? 0x3C : 0x3D);
		::PostCmd(CMD_NORMAL + 179, m_pInfo->dwLong[6] ? 0x50 : 0x51);
		::PostCmd(CMD_NORMAL + 179, m_pInfo->dwLong[7] ? 0x5A : 0x5B);
		::PostCmd(CMD_NORMAL + 179, m_pInfo->dwLong[8] ? 0x46 : 0x47);
		break;
	case _DATAARRAY_ACTION_220:
		{
			FeatureHubQuery()->SetData68();
			FeatureHubQuery()->ClearEntry3C();
			FEATUREHUB_ENTRY3C info;
			info.nKey	=0x0A;
			info.dwData4	=m_pInfo->sShort[0];
			FeatureHubQuery()->AddEntry3C(&info);
			info.nKey	=0x32;
			info.dwData4	=m_pInfo->sShort[1];
			FeatureHubQuery()->AddEntry3C(&info);
			info.nKey	=0x270F;
			info.dwData4	=m_pInfo->sShort[2];
			FeatureHubQuery()->AddEntry3C(&info);
			FeatureHubQuery()->SetData50(m_pInfo->sShort[4], m_pInfo->sShort[3]);
			FeatureHubQuery()->UpdateData4C();
		}
		::PostCmd(CMD_NORMAL + 644);
		break;
	case _DATAARRAY_ACTION_221:
		FeatureHubQuery()->SetEntry3C(0x0A, m_pInfo->sShort[0]);
		FeatureHubQuery()->SetEntry3C(0x32, m_pInfo->sShort[1]);
		FeatureHubQuery()->UpdateData4C();
		::PostCmd(CMD_NORMAL + 644);
		break;
	case _DATAARRAY_ACTION_223:
		FeatureHubQuery()->SetIpInfo(m_pInfo->dwLong[0], m_pInfo->dwLong[1], m_pInfo->dwLong[2]);
		FeatureHubQuery()->QueryIpInfoEnabled();
		break;
	case _DATAARRAY_ACTION_224:
		FeatureHubQuery()->SetDataE8(1, m_pInfo->dwLong[0], 0);
		::PostCmd(CMD_NORMAL + 896);
		break;
	case _DATAARRAY_ACTION_226:
		{
			if (g_objHero.QueryInstruct()->GetData71())
				g_objHero.QueryInstruct()->SetData71(0);
			MyGameDataImpQuery()->SetData114(m_pInfo->dwLong[0], m_pInfo->dwLong[1], m_pInfo->dwLong[2], m_pInfo->dwLong[3]);
			::PostCmd(CMD_NORMAL + 471);
		}
		break;
	case _DATAARRAY_ACTION_227:
		{
			if (m_pInfo->dwLong[1] != g_objHero.GetID())
				break;
			CPet* pPet = g_objHero.GetPetByItem(m_pInfo->dwLong[0], 0);
			if (!pPet)
				break;
			g_objHero.SetIdData1D90(pPet->GetID());
			pPet->SetCoolDown((USHORT)m_pInfo->dwLong[2], ::TimeGet(), 1);
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(pPet->GetID());
			if (pPlayer)
			{
				if (m_pInfo->dwLong[3])
					pPlayer->m_objEffect.Add("talentsucceed2", 0, 0, pPlayer->GetLook(), 0);
				else
					pPlayer->m_objEffect.Add("talentfail2", 0, 0, pPlayer->GetLook(), 0);
			}
			::PostCmd(CMD_NORMAL + 207, m_pInfo->dwLong[3]);
		}
		break;
	case _DATAARRAY_ACTION_228:
		for (int i = 0; i < m_pInfo->ucAmount; i++)
			FeatureHubQuery()->AddEntry284(m_pInfo->dwLong[i]);
		FeatureHubQuery()->PostEntry284();
		break;
	case _DATAARRAY_ACTION_230:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->dwLong[0], true);
			if (!pPlayer)
				break;
			pPlayer->SetDataE24(m_pInfo->dwLong[1]);
		}
		break;
	case _DATAARRAY_ACTION_231:
		if (m_pInfo->dwLong[1])
			::PostCmd(CMD_NORMAL + 491, m_pInfo->dwLong[0]);
		else
			::PostCmd(CMD_NORMAL + 197, 127777);
		break;
	default:
		break;
	}
}

BOOL CMsgDataArray::Create(unsigned char ucAction, int nAmount, const DWORD* pData)
{
	this->Init();
	m_pInfo->unMsgSize	= (USHORT)(nAmount*sizeof(unsigned long) + sizeof(MSG_Info));
	m_pInfo->unMsgType	= _MSG_DATAARRAY;
	m_pInfo->ucAction	= ucAction;
	m_pInfo->ucAmount	= (unsigned char)nAmount;
	memcpy(m_pInfo->dwLong, pData, nAmount*sizeof(unsigned long));
	return true;
}

BOOL CMsgDataArray::Create(unsigned char ucAction, int nAmount, const char* pData)
{
	this->Init();
	m_pInfo->unMsgSize	= (USHORT)(nAmount + 0x0F);
	m_pInfo->unMsgType	= _MSG_DATAARRAY;
	m_pInfo->ucAction	= ucAction;
	m_pInfo->ucAmount	= (unsigned char)nAmount;
	memcpy(m_pInfo->ucChar, pData, nAmount);
	return true;
}

BOOL CMsgDataArray::Create(unsigned char ucAction)
{
	this->Init();
	m_pInfo->unMsgSize	= 0x10;
	m_pInfo->unMsgType	= _MSG_DATAARRAY;
	m_pInfo->ucAction	= ucAction;
	m_pInfo->ucAmount	= 1;
	return true;
}
