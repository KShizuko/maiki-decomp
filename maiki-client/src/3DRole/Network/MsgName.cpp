#include "AllMsg.h"
#include "GamePlayerSet.h"
#include "Hero.h"
#include "3DGameMap.h"
#include "SkyLayer.h"
#include "ProcessProbe.h"
#include "NDsound.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "3DRoleDataEx.h"
#include "Nobility.h"
#include "SynTotem.h"
#include "SynPrompt.h"
#include "Instruct.h"
#include "MateInTeam.h"
#include "MyGameDataImp.h"
#include <new>
#include "CorpsWar.h"
#include "CastleManager.h"
#include "BoothRecord.h"
#include "Counsellor.h"
#include "FeatureHub.h"
#include "Realm.h"
#include <algorithm>
#include "TeamSearch.h"
#include "ContactPerson.h"
#include "../Chat/IChatInfoManager.h"

extern UINT g_uStatus;

CMsgName::CMsgName()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgName::~CMsgName()
{

}

BOOL CMsgName::Create(int nType, const char* pszName, DWORD dwData)
{
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_NAME;
	m_pInfo->dwData	=dwData;
	m_pInfo->usType	=(USHORT)nType;
	if(pszName)
		m_StrPacker.AddString(pszName);
	m_pInfo->unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	return true;
}

BOOL CMsgName::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_NAME != this->GetType())
		return false;

	return true;
}

BOOL CMsgName::Create(int nType, const char* pszName, USHORT usPosX, USHORT usPosY)
{
	if(!pszName || strlen(pszName) >= _MAX_NAMESIZE)
		return false;

	this->Init();

	m_pInfo->unMsgType	=_MSG_NAME;

	m_pInfo->usPosX	=usPosX;
	m_pInfo->usPosY	=usPosY;
	m_pInfo->usType	=(USHORT)nType;
	m_StrPacker.AddString(pszName);
	m_pInfo->unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	return true;
}

BOOL CMsgName::CreatePos(int nType, USHORT usPosX, USHORT usPosY)
{
	this->Init();

	m_pInfo->unMsgType	=_MSG_NAME;
	m_pInfo->usPosX	=usPosX;
	m_pInfo->usPosY	=usPosY;
	m_pInfo->usType	=(USHORT)nType;
	m_pInfo->unMsgSize	=sizeof(MSG_Info)-1;

	return true;
}

void CMsgName::Process(void* pInfo)
{
#ifdef _MSGDEBUG
	::LogSave("Process CMsgName, data:%u, str:%s",
		m_pInfo->dwData,
		m_pInfo->szName);

#endif

	char szName[255] = "";
	if(m_StrPacker.GetStrAmount() > 0)
		m_StrPacker.GetString(0, szName, 255);

	switch(m_pInfo->usType)
	{
	case NAMEACT_123:
		{
			g_objHero.m_wData5FD0	=0;
			g_objHero.m_objBooth2.SetID(0);
			g_objHero.m_strData5FD4	="";
			::PostCmd(CMD_NORMAL + 442, 0);
		}
		break;

	case NAMEACT_125:
		{
			g_objHero.m_wData5FD0	=m_pInfo->usPosX;
			g_objHero.m_objBooth2.SetID(m_pInfo->dwData);
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			g_objHero.m_strData5FD4	=szTemp;
			::PostCmd(CMD_NORMAL + 442, 0);
		}
		break;

	case NAMEACT_124:
		{
			g_objHero.m_dwData5FB4	=m_pInfo->dwData;
			g_objHero.m_dwData5FB8	=::TimeGet() / 1000;
			::PostCmd(CMD_NORMAL + 440, 0);
		}
		break;

	case NAMEACT_126:
		::PostCmd(CMD_NORMAL + 441, m_pInfo->dwData);
		break;

	case NAMEACT_112:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			std::string str = szTemp;
			g_objHero.QuerySynTotem()->AddMsg(&str);
		}
		break;

	case NAMEACT_MEMBERLIST:
	case NAMEACT_MEMBERLIST_SPECIFYSYN:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			if (nAmount == 0)
				break;
			for(int i = 0; i < nAmount; i ++)
			{
				char szTemp[256] = "";
				m_StrPacker.GetString(i, szTemp, 256);
				g_objHero.SetSynListIndex(m_pInfo->usPosX);
				g_objHero.m_dwData6460	=m_pInfo->usPosY;
				g_objHero.AddSynMember(szTemp);
			}
			char szLine[256] = "";
			m_StrPacker.GetString(0, szLine, 256);
			OBJID idSyn = 0;
			char szSyn[16] = "";
			int nData90 = 0, nData94 = 0;
			DWORD dwData30 = 0;
			int nData17 = 0;
			if (6 != sscanf(szLine, "%u %s %d %d %u %d", &idSyn, szSyn, &nData90, &nData94, &dwData30, &nData17))
				break;
			if (idSyn == g_objHero.GetSydicateID())
				::PostCmd(CMD_OPEN_FLASH_SYN_MEMBER, 0);
			else
				::PostCmd(CMD_OPEN_FLASH_SYN_MEMBER, 1);
		}
		break;

	case NAMEACT_231:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			if (nAmount <= 0)
				break;
			OBJID idSyn = 0;
			for(int i = 0; i < nAmount; i ++)
			{
				char szTemp[256] = "";
				m_StrPacker.GetString(i, szTemp, 256);
				idSyn = FeatureHubQuery()->AddEntry1BC(szTemp);
			}
			FeatureHubQuery()->SetData1F0(nAmount);
			DWORD dwData129 = FeatureHubQuery()->GetData1F0();
			if (m_pInfo->dwData > dwData129)
				break;
			if (idSyn != g_objHero.GetSydicateID())
				break;
			::PostCmd(CMD_NORMAL + 910, FeatureHubQuery()->GetData1EC());
		}
		break;

	case NAMEACT_129:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			if (nAmount <= 0)
				break;
			OBJID idSyn = 0;
			for(int i = 0; i < nAmount; i ++)
			{
				char szTemp[256] = "";
				m_StrPacker.GetString(i, szTemp, 256);
				idSyn = g_objHero.AddSynMemberEx(szTemp);
			}
			g_objHero.m_dwData6648	+=nAmount;
			if (m_pInfo->dwData > g_objHero.m_dwData6648)
				break;
			g_objHero.CollectSynMembers(g_objHero.m_wData6464);
			if (idSyn == g_objHero.GetSydicateID())
				::PostCmd(CMD_OPEN_FLASH_SYN_MEMBER, 0);
			else
				::PostCmd(CMD_OPEN_FLASH_SYN_MEMBER, 1);
		}
		break;

	case NAMEACT_MEMBERLIST_PAGE:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			if (nAmount == 0)
				break;
			g_objHero.ClearSynMemberPage();
			for(int i = 0; i < nAmount; i ++)
			{
				char szTemp[256];
				m_StrPacker.GetString(i, szTemp, 256);
				g_objHero.SetSynListPage(m_pInfo->dwData);
				g_objHero.AddSynMember(szTemp);
			}
			::PostCmd(CMD_NORMAL + 182, 0);
		}
		break;

	case NAMEACT_106:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			if (nAmount == 0)
				break;
			for(int i = 0; i < nAmount; i ++)
			{
				char szTemp[256];
				m_StrPacker.GetString(i, szTemp, 256);
				g_objHero.AddRecord2780(szTemp);
			}
			g_objHero.m_dwData6368	=m_pInfo->usPosY >> 8;
			::PostCmd(CMD_NORMAL + 615, 0);
		}
		break;

	case NAMEACT_111:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			if (nAmount == 0)
				break;
			for(int i = 0; i < nAmount; i ++)
			{
				char szTemp[256];
				m_StrPacker.GetString(i, szTemp, 256);
				g_objHero.AddRecord2780(szTemp);
			}
			g_objHero.m_dwData64C0	=m_pInfo->usPosY >> 8;
			::PostCmd(CMD_NORMAL + 820, 0);
		}
		break;

	case NAMEACT_107:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			if (nAmount != 0)
			{
				for(int i = 0; i < nAmount; i ++)
				{
					char szTemp[256];
					m_StrPacker.GetString(i, szTemp, 256);
					g_objHero.AddRecord27B0(szTemp);
				}
				g_objHero.SetData27E0((USHORT)m_pInfo->dwData);
			}
			::PostCmd(CMD_NORMAL + 616, 0);
		}
		break;

	case NAMEACT_ROLEEFFECT:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer((OBJID)m_pInfo->dwData, true);
			if (0 == strncmp(szName, "/firework", strlen("/firework")))
			{
				char szCmd[256] = "";
				char szText[256] = "";
				if (2 == sscanf(szName, "%s %s", szCmd, szText))
				{
					char* pszText = szName + strlen(szCmd) + 1;
					int nPosX	= CMyBitmap::GetScreenWidth()/2 - 300;
					int nPosY	= CMyBitmap::GetScreenHeight()/2 - 200;
					int nLen	= strlen(pszText);
					DWORD dwDelay = 0;
					char* p = pszText;
					int i = 0;
					while (i < nLen)
					{
						char szChar[16] = {0};
						if (*p == ' ')
						{
							i++;
							p++;
							dwDelay += 400;
							continue;
						}
						if (::IsDBCSLeadByte(pszText, i)
							|| (i + 1 < nLen && !::IsDBCSLeadByte(pszText, i + 1)))
						{
							strncpy(szChar, p, 2);
							i += 2;
							p += 2;
							dwDelay += 800;
						}
						else
						{
							strncpy(szChar, p, 1);
							i++;
							p++;
							dwDelay += 400;
						}
						int nX = nPosX + ::RandGet(460);
						int nY = nPosY + ::RandGet(120);
						CSkyLayer* pSky = g_objGameMap.GetSkyLayer();
						pSky->CreateFireWork_Char(nX, nY, szChar, 0, dwDelay);
					}
				}
				else
				{
					if (pPlayer)
						pPlayer->m_objEffect.Add(szName + 1, false, 0, pPlayer->GetLook(), false);
				}
			}
			else if (pPlayer)
				pPlayer->m_objEffect.Add(szName, false, 0, pPlayer->GetLook(), false);
		}
		break;

	case NAMEACT_MAPEFFECT:
		{
			CMyPos posWorld = { 0, 0 };
			g_objGameMap.Cell2World(m_pInfo->usPosX, m_pInfo->usPosY, posWorld.x, posWorld.y);

			g_objGameMap.Add3DMapEffect(posWorld, szName);
		}
		break;

	case NAMEACT_WANTED:
		strcpy(g_objHero.m_szWanted, szName);
		break;

	case NAMEACT_POLICEWANTED:
		strcpy(g_objHero.m_szPoliceWanted, szName);
		break;

	case NAMEACT_FIREWORKS:
		{
			int nPosX	= CMyBitmap::GetScreenWidth()/2 - 140 ;
			int nPosY	= CMyBitmap::GetScreenHeight()/2 - 150;

			int nStrlen	=strlen(szName);
			if (nStrlen%2 == 1)
				nStrlen--;

			CSkyLayer *pSky = g_objGameMap.GetSkyLayer();

			for (int i=0; i<nStrlen; i+=2)
			{
				char szChar[_MAX_NAMESIZE];
				memset(szChar, 0L, _MAX_NAMESIZE);
				strncpy(szChar, szName+i, 2);
				DWORD dwDelay = i*(300+::RandGet(150));
				int nY = nPosY + rand()%120;
				int nX = nPosX + rand()%280;
				pSky->CreateFireWork_Char(nX, nY, szChar, (i%3+1), dwDelay);
			}
		}
		break;

	case NAMEACT_CHANGE_SYN:
		{

			char szSubName[_MAX_NAMESIZE] = "";
			if(m_StrPacker.GetStrAmount() > 1)
				m_StrPacker.GetString(1, szSubName, _MAX_NAMESIZE);
			if(strlen(szSubName) > 6)
				strcpy(szSubName, "...");
			g_objPlayerSet.SetSyndicateName(m_pInfo->dwData, szName, szSubName);
			if(g_objHero.GetSydicateID() == m_pInfo->dwData)
				::PostCmd(CMD_FLASH_SYNDICATE);
		}
		break;

	case NAMEACT_MATE:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer((OBJID)m_pInfo->dwData, true);
			if(pPlayer)
			{
				if (pPlayer->GetID() == g_objHero.GetID())
				{
					if (g_objHero.QueryMateInTeam()->IsMateInTeam())
						g_objHero.QueryMateInTeam()->Reset();
					else
						g_objHero.QueryMateInTeam()->SetMate(szName);
					if (0 == strcmp(GameDataSetQuery()->GetStr(100021), szName))
					{
						CPlayer* pMate = g_objPlayerSet.GetPlayer(g_objHero.GetMate());
						if (pMate)
							pMate->DelDataDC(0x20);
					}
					else
					{
						CPlayer* pMate = g_objPlayerSet.GetPlayer(szName);
						if (pMate)
							pMate->AddDataDC(0x20);
					}
					g_objHero.SetMate(szName);
					::PostCmd(CMD_LEVELUP, 0);
				}
				else
					pPlayer->SetMate(szName);
			}
		}
		break;
	case NAMEACT_QUERY_MATE:
		{
			g_objHero.m_objPlayerDummy.SetMate(szName);
			::PostCmd(CMD_FLASH_OTHERPLAYER_EQUIPMENT);
		}
		break;
	case NAMEACT_DICE_BONUS:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			for(int i = 0; i < nAmount; i ++)
			{
				char szTemp[256];
				m_StrPacker.GetString(i, szTemp, _MAX_NAMESIZE);
				g_objHero.m_objDiceManager.UpdatePlayer(szTemp, m_pInfo->dwData);
			}
			::PostCmd(CMD_DICE_FLASH_PLAYERLIST);
		}
		break;
	case NAMEACT_DELDICE_PLAYER:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			for(int i = 0; i < nAmount; i ++)
			{
				char szTemp[256];
				m_StrPacker.GetString(i, szTemp, _MAX_NAMESIZE);
				if(strcmp(g_objHero.GetName(), szTemp) == 0)
				{
					g_objHero.m_objDiceManager.Close(false);
					::PostCmd(CMD_DICE_QUIT);
				}
				g_objHero.m_objDiceManager.DelPlayer(szTemp);
				::PostCmd(CMD_DICE_FLASH_PLAYERLIST);
			}

		}
		break;
	case NAMEACT_ADDDICE_PLAYER:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			for(int i = 0; i < nAmount; i ++)
			{
				char szTemp[256];
				m_StrPacker.GetString(i, szTemp, _MAX_NAMESIZE);
				if(strcmp(g_objHero.GetName(), szTemp) == 0)
				{
					g_objHero.m_objDiceManager.Open(m_pInfo->dwData, false);
					::PostCmd(CMD_DICE_JOIN);
				}
				g_objHero.m_objDiceManager.UpdatePlayer(szTemp);
				::PostCmd(CMD_DICE_FLASH_PLAYERLIST);
			}

		}
		break;
	case NAMEACT_PLAYER_WAVE:
		{
			if(m_StrPacker.GetStrAmount() > 0)
			{
				char szTemp[256];
				m_StrPacker.GetString(0, szTemp, 256);
				CMyPos posCell, posWorld;
				posCell.x = m_pInfo->usPosX;
				posCell.y = m_pInfo->usPosY;
				if(posCell.x != 0 || posCell.y != 0)
				{
					g_objGameMap.Cell2World(posCell.x, posCell.y, posWorld.x, posWorld.y);
					::DXPlaySound(szTemp, posWorld.x, posWorld.y, 2000);
				}
				else
				{
					::DXPlaySound(szTemp, 0, 0, 0);
				}
			}
		}
		break;
	case NAMEACT_PROCESSPROBE:
		{
			if (m_pInfo->dwData == 999999)
			{
				if (m_StrPacker.GetStrAmount() > 0)
				{
					char szSpec[256];
					m_StrPacker.GetString(0, szSpec, 256);
					DWORD dwHit = ::ProcessProbe(szSpec) ? 1 : 0;
					if (dwHit)
						g_objHero.m_dwCheckWord = 0xD5C53;
					DWORD dwFirst = g_objHero.GetData1C60();
					if (dwFirst == 0)
						dwFirst = 0x9752;
					CMsgAction msg;
					if (msg.CreateData(dwFirst, (OBJID)0xEA, dwHit, (USHORT)actionProbeResult))
						msg.Send();
				}
			}
			else
			{
				if (strstr(g_objHero.m_strData63C8.c_str(), "HYLINK"))
				{
					char szMsg[256];
					sprintf(szMsg, GameDataSetQuery()->GetStr(142310), g_objHero.m_strData63D8.c_str());
					g_objGameMsg.AddMsg(_TXTATR_NORMAL, szMsg);
				}
				else
					::PostCmd(CMD_NORMAL + 631, 0);
			}
		}
		break;

	case NAMEACT_113:
		{
			if ((int)m_StrPacker.GetStrAmount() <= 0)
				break;
			char szTemp[255] = "";
			m_StrPacker.GetString(0, szTemp, 255);
			NobilityInfo info;
			if (3 != sscanf(szTemp, "%d %d %I64d", &info.nTitle, &info.nRank, &info.i64Donation))
				break;
			info.nRank++;
			g_objHero.QueryNobility()->SetInfo(&info);
			const ChawDetailInfo* pTitle = RoleDataQueryEx()->GetChawDetail(info.nTitle);
			if (pTitle)
				g_objHero.QueryNobility()->SetData08(pTitle->nData);
			else
				g_objHero.QueryNobility()->SetData08(0);
			g_objHero.SetNobilityRank(info.nTitle, false);
		}
		break;

	case NAMEACT_30:
		{
			if ((int)m_StrPacker.GetStrAmount() <= 0)
				break;
			char szTemp[255] = "";
			char szName30[255] = "";
			m_StrPacker.GetString(0, szName30, sizeof(szName30));
			char szText1[128] = "";
			char szText2[128] = "";
			char szText3[128] = "";
			memset(szTemp, 0, sizeof(szTemp));
			m_StrPacker.GetString(1, szTemp, 255);
			OBJID idPlayer = 0;
			int nData20 = 0, nData2C = 0, nData18 = 0;
			if (7 != sscanf(szTemp, "%u %d %d %d %s %s %s", &idPlayer, &nData20, &nData2C, &nData18, szText1, szText2, szText3))
				break;
			BOOL bOnline = (g_objPlayerSet.GetPlayer(idPlayer, false) != NULL);
			NobilityInfo* pNobility = g_objHero.QueryNobility()->GetInfo();
			int nTitle = 0;
			if (pNobility)
				nTitle = pNobility->nTitle;
			ChaterInfoMgrQuery()->SetChatInfo(szName30, idPlayer, nData20, nData2C, nData18, nTitle, szText1,
				szText2, szText3, bOnline);
		}
		break;

	case NAMEACT_100:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			if (nAmount <= 0)
				break;
			char szTemp[256] = "";
			OBJID idSyn = 0;
			m_StrPacker.GetString(0, szTemp, 256);
			if (1 != sscanf(szTemp, "%d", &idSyn))
				break;
			if (idSyn == g_objHero.GetSydicateID())
			{
				for (int i = 0; i < (int)g_objHero.m_setData2640.size(); i++)
					SAFE_DELETE(g_objHero.m_setData2640[i]);
				g_objHero.m_setData2640.clear();
			}
			else
				g_objHero.m_setData6624.clear();
			for (int i = 1; i < nAmount; i++)
			{
				char szLine[256] = "";
				m_StrPacker.GetString(i, szLine, 256);
				HeroSynRecord2640* pRecord = new (std::nothrow) HeroSynRecord2640;
				if (4 != sscanf(szLine, "%u %s %u %d", &pRecord->idData, pRecord->szName, &pRecord->dwData14, &pRecord->nData18))
					continue;
				if (idSyn == g_objHero.GetSydicateID())
				{
					if (pRecord)
						g_objHero.m_setData2640.push_back(pRecord);
				}
				else
				{
					if (pRecord)
						g_objHero.m_setData6624.push_back(pRecord);
				}
			}
			if (idSyn != g_objHero.GetSydicateID())
				::PostCmd(CMD_NORMAL + 838, 1);
		}
		break;

	case NAMEACT_101:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			if (nAmount <= 0)
				break;
			char szTemp[256] = "";
			OBJID idSyn = 0;
			m_StrPacker.GetString(0, szTemp, 256);
			if (1 != sscanf(szTemp, "%d", &idSyn))
				break;
			if (idSyn == g_objHero.GetSydicateID())
			{
				for (int i = 0; i < (int)g_objHero.m_setData2650.size(); i++)
					SAFE_DELETE(g_objHero.m_setData2650[i]);
				g_objHero.m_setData2650.clear();
			}
			else
				g_objHero.m_setData6634.clear();
			for (int i = 1; i < nAmount; i++)
			{
				char szLine[256] = "";
				m_StrPacker.GetString(i, szLine, 256);
				HeroSynRecord2640* pRecord = new (std::nothrow) HeroSynRecord2640;
				if (4 != sscanf(szLine, "%u %s %u %d", &pRecord->idData, pRecord->szName, &pRecord->dwData14, &pRecord->nData18))
					continue;
				if (idSyn == g_objHero.GetSydicateID())
				{
					if (pRecord)
						g_objHero.m_setData2650.push_back(pRecord);
				}
				else
				{
					if (pRecord)
						g_objHero.m_setData6634.push_back(pRecord);
				}
			}
			if (idSyn != g_objHero.GetSydicateID())
				::PostCmd(CMD_NORMAL + 838, 1);
		}
		break;

	case NAMEACT_102:
		{
			if ((int)m_StrPacker.GetStrAmount() > 1)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			HeroSynRecord2640* pRecord = new (std::nothrow) HeroSynRecord2640;
			if (4 != sscanf(szTemp, "%u %s %u %d", &pRecord->idData, pRecord->szName, &pRecord->dwData14, &pRecord->nData18))
				break;
			if (pRecord)
				g_objHero.m_setData2640.push_back(pRecord);
			::PostCmd(CMD_NORMAL + 806, 0);
		}
		break;

	case NAMEACT_103:
		{
			if ((int)m_StrPacker.GetStrAmount() > 1)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			HeroSynRecord2640* pRecord = new (std::nothrow) HeroSynRecord2640;
			if (4 != sscanf(szTemp, "%u %s %u %d", &pRecord->idData, pRecord->szName, &pRecord->dwData14, &pRecord->nData18))
				break;
			if (pRecord)
				g_objHero.m_setData2650.push_back(pRecord);
			::PostCmd(CMD_NORMAL + 807, 0);
		}
		break;

	case NAMEACT_104:
		{
			if (g_objHero.GetID() != m_pInfo->dwData)
				break;
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			g_objHero.SetDataED4(szTemp);
		}
		break;

	case NAMEACT_51:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			g_objHero.SetData62E4(szTemp[0], szTemp[1], szTemp[2]);
			if (m_pInfo->dwData == 0)
			{
				g_uStatus = _STATUS_REGISTER;
				::PostCmd(CMD_NORMAL + 621, m_pInfo->dwData);
				break;
			}
			if (m_pInfo->dwData == 2)
				::PostCmd(CMD_NORMAL + 619, 4);
			::PostCmd(CMD_NORMAL + 621, m_pInfo->dwData);
		}
		break;

	case NAMEACT_52:
		::PostCmd(CMD_NORMAL + 622, m_pInfo->dwData);
		break;

	case NAMEACT_109:
		{
			g_objHero.m_dwData6304	=m_pInfo->dwData;
			if (FeatureHubQuery()->GetData218() == 0)
				::PostCmd(CMD_NORMAL + 816, 0);
			else
				FeatureHubQuery()->GetData218();
		}
		break;

	case NAMEACT_116:
		g_objHero.ClearEudemonData24();
		break;

	case NAMEACT_119:
		g_objHero.SetData1428(1);
		break;

	case NAMEACT_114:
		{
			if (m_pInfo->dwData != g_objHero.GetID())
				break;
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			int nData10 = 0, nData18 = 0;
			if (2 != sscanf(szTemp, "%d %d", &nData10, &nData18))
				break;
			g_objHero.m_dwData63C0	=nData10;
			g_objHero.m_dwData63BC	=nData18;
			::PostCmd(CMD_NORMAL + 832, 0);
		}
		break;

	case NAMEACT_115:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			if ((OBJID)atoi(szTemp) != g_objHero.GetID())
				break;
			char szMember[16] = "";
			OBJID idMember = 0;
			int nData18 = 0;
			for (int i = 1; i < (int)m_StrPacker.GetStrAmount(); i++)
			{
				m_StrPacker.GetString(i, szTemp, 256);
				if (3 != sscanf(szTemp, "%u %s %d", &idMember, szMember, &nData18))
					break;
				HeroRecord63AC rec;
				rec.idData	=idMember;
				rec.nData	=nData18;
				rec.strName	=szMember;
				g_objHero.m_setData63AC.push_back(rec);
			}
			::PostCmd(CMD_NORMAL + 827, 0);
		}
		break;

	case NAMEACT_117:
		{
			SynPromptStarInfo info;
			info.nRank	=m_pInfo->dwData;
			char szTemp[128] = "";
			m_StrPacker.GetString(0, szTemp, 128);
			if (szTemp && strlen(szTemp) != 0)
				info.strOwner	=szTemp;
			else
				info.strOwner	="unknow";
			memset(szTemp, 0, sizeof(szTemp));
			m_StrPacker.GetString(1, szTemp, 128);
			if (szTemp && strlen(szTemp) != 0)
				info.strName	=szTemp;
			else
				info.strName	="unknow";
			memset(szTemp, 0, sizeof(szTemp));
			m_StrPacker.GetString(2, szTemp, 128);
			if (szTemp && strlen(szTemp) != 0)
				info.strList	=szTemp;
			else
				info.strList	="unknow";
			if (!g_objHero.QuerySynPrompt()->IsReady())
				g_objHero.QuerySynPrompt()->AddStarInfo(info);
			else
				g_objHero.QuerySynPrompt()->CheckStarInfo(&info);
		}
		break;

	case NAMEACT_118:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			char szTemp[256] = "";
			OBJID idSyn = 0;
			bool bPost = false;
			for (int i = 0; i < (int)m_StrPacker.GetStrAmount(); i++)
			{
				memset(szTemp, 0, sizeof(szTemp));
				int nData10 = 0, nData18 = 0, nData2C = 0;
				m_StrPacker.GetString(i, szTemp, 256);
				if (4 != sscanf(szTemp, "%d %d %d %d", &idSyn, &nData18, &nData2C, &nData10))
					break;
				if (i == 0)
				{
					if (idSyn == g_objHero.GetSydicateID())
					{
						g_objHero.QuerySynPrompt()->ClearInfo0C();
						bPost = false;
					}
					else if (idSyn != g_objHero.GetSydicateID())
						bPost = true;
				}
				if ((USHORT)nData10 != 0)
				{
					SynPromptInfo0C info;
					info.usKey		=(USHORT)nData18;
					info.usData02	=0;
					info.dwData04	=nData2C & 0xFFFF;
					info.dwData08	=nData10 & 0xFFFF;
					if (idSyn == g_objHero.GetSydicateID())
						g_objHero.QuerySynPrompt()->AddInfo0C(info);
					else
						g_objHero.QuerySynPrompt()->AddInfo1C(info);
				}
			}
			if (bPost)
				::PostCmd(CMD_NORMAL + 840, 1);
		}
		break;

	case NAMEACT_120:
		{
			if (m_pInfo->dwData != 0)
				break;
			for (int i = 0; i < g_objHero.GetListItemAmount(0); i++)
			{
				CItem* pItem = g_objHero.GetListItem(i, 0);
				if (pItem)
				{
					if (pItem->GetData05())
						pItem->SetData05(0);
				}
			}
			::PostCmd(CMD_FLASHITEM, 1);
		}
		break;

	case NAMEACT_127:
		{
			CBoothRecord* pBoothRecord = BoothRecordQuery();
			pBoothRecord->AddCount(m_pInfo->dwData == 0);
			pBoothRecord->Release();
			if (m_StrPacker.GetStrAmount() > 0)
			{
				char szText[100] = "";
				char szMsg[256] = "";
				m_StrPacker.GetString(0, szText, 100);
				if (m_pInfo->dwData == 0)
					sprintf(szMsg, GameDataSetQuery()->GetStr(143393), szText);
				else
					sprintf(szMsg, GameDataSetQuery()->GetStr(143392), szText);
				g_objGameMsg.AddMsg(szMsg);
			}
			::PostCmd(CMD_NORMAL + 636, 0);
		}
		break;

	case NAMEACT_128:
		FeatureHubQuery()->SetFlag04(m_pInfo->dwData != 0);
		break;

	case NAMEACT_130:
	case NAMEACT_131:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			g_objHero.m_dwData649C	=m_pInfo->dwData;
			char szTemp[256] = "";
			VEC_NAMERANK setInfo;
			setInfo.reserve(10);
			int nPages = 0;
			for (int i = 0; i < (int)m_StrPacker.GetStrAmount(); i++)
			{
				memset(szTemp, 0, sizeof(szTemp));
				m_StrPacker.GetString(i, szTemp, 256);
				NameRankInfo info;
				char szInfoName[16] = {0};
				if (4 == sscanf(szTemp, "%d %s %d %d", &info.nData0, szInfoName, &info.nData4, &info.nData8))
				{
					if (i == 0)
						nPages = info.nData0 / 10 + (info.nData0 % 10 != 0 ? 1 : 0);
					info.strName	=szInfoName;
					setInfo.push_back(info);
				}
			}
			std::sort(setInfo.begin(), setInfo.end(), NameRankInfoGreater());
			g_objHero.SetRankList(nPages, setInfo);
			if (m_pInfo->usType == NAMEACT_130)
				::PostCmd(CMD_NORMAL + 836, 1000);
			else if (m_pInfo->usType == NAMEACT_131)
				::PostCmd(CMD_NORMAL + 836, 2000);
		}
		break;

	case NAMEACT_133:
	case NAMEACT_134:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			if (szTemp)
				strcpy(g_objHero.m_szData64C4, szTemp);
			::PostCmd(CMD_NORMAL + 839, 0);
		}
		break;

	case NAMEACT_135:
		{
			if (m_pInfo->dwData == 1)
				g_objHero.m_ucData6644	=1;
			else if (m_pInfo->dwData == 0)
				g_objHero.m_ucData6644	=0;
		}
		break;

	case NAMEACT_137:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer((OBJID)m_pInfo->dwData, true);
			int nPosX = 0, nPosY = 0;
			if (!pPlayer)
				break;
			if (!pPlayer->TestStatus(0x4000000000000000))
				break;
			pPlayer->GetPos(nPosX, nPosY);
			pPlayer->SetActionCmd(362, -1, 0, 0);
		}
		break;

	case NAMEACT_142:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			OBJID idRole = 0;
			DWORD dwData30 = 0;
			int nNum = 0;
			if (3 != sscanf(szTemp, "%u %u %d", &idRole, &dwData30, &nNum))
				break;
			CPlayer* pRole = g_objPlayerSet.GetPlayer(idRole, true);
			CMyPos posRole = { 0, 0 };
			if (pRole)
				pRole->GetPos(posRole.x, posRole.y);
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer((OBJID)m_pInfo->dwData, true);
			if (pPlayer)
			{
				if (!pPlayer->m_objEffect.TestEffect("bite01"))
					pPlayer->m_objEffect.Add("bite01");
				pPlayer->SetDir(pPlayer->GetDir(posRole));
				pPlayer->SetActionCmd(350 + ::RandGet(3), -1, 0, 0);
			}
			g_objHero.QueryNobility()->AddZoomNum(idRole, nNum);
		}
		break;

	case NAMEACT_138:
		{
			if (m_pInfo->dwData == g_objHero.GetID())
			{
				char szText[100] = "";
				char szMsg[256] = "";
				m_StrPacker.GetString(0, szText, 100);
				sprintf(szMsg, GameDataSetQuery()->GetStr(121013), szText);
				g_objGameMsg.AddMsg(szMsg);
			}
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer((OBJID)m_pInfo->dwData, true);
			if (pPlayer && !pPlayer->m_objEffect.TestEffect("bite02"))
				pPlayer->m_objEffect.Add("bite02");
		}
		break;

	case NAMEACT_140:
		{
			NobilityBattleInfo* pInfo = g_objHero.QueryNobility()->GetBattleInfo();
			if (!pInfo)
				break;
			int nData = m_pInfo->usPosY;
			pInfo->dwBattle	=nData / 10;
			float fData68 = (float)((double)(nData % 10) * 0.1f + nData / 10);
			memcpy(&pInfo->dwData68, &fData68, sizeof(DWORD));
			pInfo->dwData58	=m_pInfo->usPosY;
			::PostCmd(CMD_NORMAL + 863, 0);
		}
		break;

	case NAMEACT_141:
		{
			INobility* pNobility = g_objHero.QueryNobility();
			int nData = m_pInfo->usPosY;
			float fData = (float)((double)(nData % 10) * 0.1f + nData / 10);
			DWORD dwBegin = ::TimeGet();
			DWORD dwData68 = 0;
			memcpy(&dwData68, &fData, sizeof(DWORD));
			pNobility->SetBattle(m_pInfo->usPosX * 1000, nData / 10, dwBegin, dwData68);
			::PostCmd(CMD_NORMAL + 863, 0);
		}
		break;

	case NAMEACT_145:
		{
			NobilityInfo40 info;
			info.dwData10	=m_pInfo->dwData;
			info.strName	="";
			if (info.dwData10 != 0)
			{
				char szTemp[100] = "";
				m_StrPacker.GetString(0, szTemp, 100);
				info.strName	=szTemp;
			}
			g_objHero.QueryNobility()->SetInfo40(&info);
		}
		break;

	case NAMEACT_143:
		{
			if (!CastleManagerQuery()->IsState0())
				break;
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			CastleManagerQuery()->SetCastleText(0, szTemp);
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(160773));
			::PostCmd(CMD_NORMAL + 854, 0);
		}
		break;

	case NAMEACT_144:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			CastleManagerQuery()->ClearText();
			char szTemp[256] = "";
			for (UINT i = 0; i < m_StrPacker.GetStrAmount(); i++)
			{
				CASTLE_TEXT text;
				char szName[64] = "";
				m_StrPacker.GetString(i, szTemp, 256);
				int nData0C = 0;
				if (5 == sscanf(szTemp, "%d %d %u %s %d", &text.dwData00, &text.dwData04, &text.dwData08, szName, &nData0C))
				{
					text.ucData0C	=(BYTE)nData0C;
					text.str		=szName;
					CastleManagerQuery()->AddText(text);
				}
			}
			CASTLE_TEXT text;
			if (CastleManagerQuery()->GetText(0, 0, &text))
				::PostCmd(CMD_NORMAL + 850, 0);
			else if (CastleManagerQuery()->GetText(1, 0, &text))
				::PostCmd(CMD_NORMAL + 850, 1);
		}
		break;

	case NAMEACT_147:
		{
			::PostCmd(CMD_NORMAL + 197, 160873);
			FeatureHubQuery()->SetData1B8(1);
		}
		break;

	case NAMEACT_148:
		{
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			CastleManagerQuery()->SetName254(szTemp);
			::PostCmd(CMD_NORMAL + 852, m_pInfo->dwData);
			if (0 == strcmp(g_objHero.GetName(), szTemp))
			{
				DWORD dwData1B8 = FeatureHubQuery()->GetData1B8();
				FeatureHubQuery()->SetData1B8(dwData1B8 + 1);
			}
		}
		break;

	case NAMEACT_149:
		{
			if (m_pInfo->dwData == 600)
			{
				g_objHero.QueryInstruct()->SetData1C(2);
				g_objHero.QueryInstruct()->SetData68(600);
			}
			else
				g_objHero.QueryInstruct()->SetData68(m_pInfo->dwData);
		}
		break;

	case NAMEACT_152:
		{
			g_objHero.QueryInstruct()->SetData2C(m_pInfo->dwData);
			g_objHero.QueryInstruct()->ClearName();
			for (int i = 0; i < (int)m_StrPacker.GetStrAmount(); i++)
			{
				char szTemp[256] = "";
				m_StrPacker.GetString(i, szTemp, 256);
				g_objHero.QueryInstruct()->AddName(szTemp);
			}
		}
		break;

	case NAMEACT_154:
		{
			if (g_objHero.GetSydicateID() != m_pInfo->dwData)
				break;
			g_objHero.QueryInstruct()->ClearName();
			g_objHero.QueryInstruct()->SetData2C(0);
		}
		break;

	case NAMEACT_155:
		{
			if (g_objHero.GetSydicateID() != m_pInfo->dwData)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			g_objHero.QueryInstruct()->AddName(szTemp);
			int nData = g_objHero.QueryInstruct()->GetData2C();
			g_objHero.QueryInstruct()->SetData2C(nData + 1);
			::PostCmd(CMD_NORMAL + 868, 0);
		}
		break;

	case NAMEACT_153:
		{
			if (g_objHero.GetSydicateID() != m_pInfo->dwData)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			g_objHero.QueryInstruct()->DelName(szTemp);
		}
		break;

	case NAMEACT_156:
		{
			OBJID idPlayer = g_objHero.QueryInstruct()->GetData24();
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idPlayer, false);
			if (!pPlayer)
				break;
			pPlayer->GetLev();
			g_objHero.GetLev();
			char szMsg[256] = "";
			if (m_pInfo->dwData == 1)
			{
				CInstruct* pInstruct = g_objHero.QueryInstruct();
				IGameDataSet* pDataSet = GameDataSetQuery();
				int nData = (int)pInstruct->GetData10() / 100;
				const char* pszPlayer = pPlayer->GetName();
				sprintf(szMsg, pDataSet->GetStr(160942), pszPlayer, nData);
			}
			else if (m_pInfo->dwData == 2)
			{
				CInstruct* pInstruct = g_objHero.QueryInstruct();
				IGameDataSet* pDataSet = GameDataSetQuery();
				int nData = pInstruct->GetLegionTimes();
				const char* pszPlayer = pPlayer->GetName();
				sprintf(szMsg, pDataSet->GetStr(160943), pszPlayer, nData);
			}
			g_objGameMsg.AddMsg(szMsg);
		}
		break;

	case NAMEACT_157:
		{
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			char szPlayer[16] = {0};
			DWORD dwData90 = 0;
			int nData94 = 0, nData10 = 0, nData18 = 0, nData30 = 0;
			unsigned __int64 i64Data = 0;
			if (7 != sscanf(szTemp, "%u %s %d %d %d %d %I64u", &dwData90, szPlayer, &nData94, &nData10, &nData18, &nData30, &i64Data))
				break;
			char szMsg[256] = "";
			sprintf(szMsg, GameDataSetQuery()->GetStr(160944), szPlayer, nData10, nData18);
			g_objGameMsg.AddMsg(szMsg);
			g_objHero.QueryInstruct()->SetData30((DWORD)i64Data, (DWORD)(i64Data >> 32), nData10, std::string(szPlayer));
			::PostCmd(CMD_NORMAL + 886, 0);
			::PostCmd(CMD_NORMAL + 887, 0);
			int nCompatible = 0;
			RoleDataQueryEx()->GetCompatible("10004", &nCompatible);
			if (nCompatible == 1)
			{
				::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x100), 0);
			}
			(void)dwData90; (void)nData94; (void)nData30;
		}
		break;

	case NAMEACT_158:
		{
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			OBJID idPlayer = 0, idTarget = 0;
			if (2 != sscanf(szTemp, "%u %u", &idPlayer, &idTarget))
				break;
			g_objHero.QueryInstruct()->ShowInstruct(idPlayer, idTarget);
		}
		break;

	case NAMEACT_167:
		{
			if (m_StrPacker.GetStrAmount() < 1)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			int nIndex = m_pInfo->dwData;
			if (nIndex <= 0 || nIndex > 4)
				break;
			int nType[4] = { 0x14, 0x15, 0x16, 0x17 };
			const char* pszFormat = RoleDataQueryEx()->GetMsgEffectText(nType[4 - nIndex], 0);
			char szMsg[256] = "";
			if (!pszFormat)
				break;
			sprintf(szMsg, pszFormat, szTemp, g_objGameMap.GetMapName());
			g_objGameMsg.AddMsg(szMsg);
		}
		break;

	case NAMEACT_168:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			char szTemp[256] = "";
			OBJID idMember = 0;
			int nData = 0;
			for (int i = 0; i < (int)m_StrPacker.GetStrAmount(); i++)
			{
				m_StrPacker.GetString(i, szTemp, 256);
				char szData[64];
				if (3 != sscanf(szTemp, "%u %d %s", &idMember, &nData, szData))
					continue;
				for (int j = 0; j < g_objHero.GetTeamMemberAmount(); j++)
				{
					TeamMemberInfo* pMember = g_objHero.GetTeamMemberInfo(j);
					if (pMember && pMember->id == idMember)
					{
						pMember->ucNobility	=(UCHAR)nData;
						break;
					}
				}
			}
			::PostCmd(CMD_FLASH_TEAM_FACE, 0);
		}
		break;

	case NAMEACT_170:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			CorpsWarQuery()->ClearName188();
			for (UINT i = 0; i < m_StrPacker.GetStrAmount(); i++)
			{
				char szTemp[256] = "";
				m_StrPacker.GetString(i, szTemp, 256);
				CorpsWarQuery()->AddName188(szTemp);
			}
			::PostCmd(CMD_NORMAL + 873, 4);
		}
		break;

	case NAMEACT_171:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			CorpsWarQuery()->SetData198(m_pInfo->dwData);
			for (UINT i = 0; i < m_StrPacker.GetStrAmount(); i++)
			{
				char szTemp[256] = "";
				m_StrPacker.GetString(i, szTemp, 256);
				CorpsWarQuery()->AddName178(szTemp);
			}
			::PostCmd(CMD_NORMAL + 873, 4);
		}
		break;

	case NAMEACT_172:
		{
			CorpsWarQuery()->SetDataE8(m_pInfo->dwData);
			::PostCmd(CMD_NORMAL + 874, 0);
		}
		break;

	case NAMEACT_173:
		{
			CorpsWarQuery()->SetDataEC(m_pInfo->dwData);
			::PostCmd(CMD_NORMAL + 874, 1);
		}
		break;

	case NAMEACT_176:
		CorpsWarQuery()->SetDataC4(m_pInfo->dwData);
		break;

	case NAMEACT_159:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			int nPower = 0;
			char szCreator[64];
			if (2 != sscanf(szTemp, "%d %s", &nPower, szCreator))
				break;
			CRealmSet* pRealmSet = FeatureHubQuery()->GetRealmSet();
			if (pRealmSet)
				pRealmSet->ShowReplaced(m_pInfo->usPosX, m_pInfo->usPosY, nPower, szCreator);
		}
		break;

	case NAMEACT_160:
		{
			CRealmSet* pRealmSet = FeatureHubQuery()->GetRealmSet();
			if (pRealmSet)
				pRealmSet->OnOwnerLeave(m_pInfo->dwData);
		}
		break;

	case NAMEACT_161:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			char szKiller[128];
			m_StrPacker.GetString(0, szKiller, 128);
			CRealmSet* pRealmSet = FeatureHubQuery()->GetRealmSet();
			if (pRealmSet)
				pRealmSet->OnOwnerKilled(m_pInfo->dwData, szKiller);
		}
		break;

	case NAMEACT_162:
		{
			CRealmSet* pRealmSet = FeatureHubQuery()->GetRealmSet();
			if (pRealmSet)
				pRealmSet->ShowPowerTooLow(m_pInfo->dwData);
		}
		break;

	case NAMEACT_175:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			char szTemp[128];
			m_StrPacker.GetString(0, szTemp, 128);
			CRealmSet* pRealmSet = FeatureHubQuery()->GetRealmSet();
			if (pRealmSet)
				pRealmSet->ShowOutOfRange(m_pInfo->dwData, szTemp);
		}
		break;

	case NAMEACT_177:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			if (CorpsWarQuery()->GetLandId() == 0)
				CorpsWarQuery()->SetText154(GameDataSetQuery()->GetStr(10840), m_pInfo->dwData);
			else
				CorpsWarQuery()->SetText154(szTemp, m_pInfo->dwData);
			::PostCmd(CMD_NORMAL + 872, 0);
		}
		break;

	case NAMEACT_164:
		{
			if (m_pInfo->dwData != 0)
				break;
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			char szData[256] = "";
			OBJID idMember = 0;
			int nData = 0;
			if (3 != sscanf(szTemp, "%u %d %s", &idMember, &nData, szData))
				break;
			CSchoolMember* pMember = g_objHero.GetSchoolMember(idMember);
			if (!pMember)
				break;
			pMember->SetNobilityRank((UCHAR)nData);
			::PostCmd(CMD_NORMAL + 881, 0);
		}
		break;

	case NAMEACT_200:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			CorpsWarQuery()->SetDataE8(m_pInfo->dwData);
			{
				ICorpsWar* pCorpsWar = CorpsWarQuery();
				pCorpsWar->SetDataEC(atoi(szTemp));
			}
			::PostCmd(CMD_NORMAL + 872, 0);
		}
		break;

	case NAMEACT_190:
		{
			if (m_StrPacker.GetStrAmount() == 0)
				break;
			if (m_pInfo->usPosY == 1)
				g_objHero.ClearContactList();
			for (int i = 0; (DWORD)i < (DWORD)m_StrPacker.GetStrAmount(); i++)
			{
				char szTemp[256] = "";
				m_StrPacker.GetString(i, szTemp, 256);
				char szContact[256] = "";
				int nType = 0;
				DWORD dwData = 0;
				if (3 == sscanf(szTemp, "%d %s %u", &nType, szContact, &dwData))
				{
					g_objHero.AddContact(CContactPerson::CreateNew(dwData, szContact, (UCHAR)nType));
				}
			}
			::PostCmd(CMD_NORMAL + 451, 0);
		}
		break;

	case NAMEACT_191:
		{
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			OBJID idContact = 0;
			int nData = 0;
			if (2 != sscanf(szTemp, "%u %d", &idContact, &nData))
				break;
			CContactPerson* pContact = g_objHero.GetContact(idContact);
			if (!pContact)
				break;
			pContact->SetOnline((UCHAR)nData);
			::PostCmd(CMD_NORMAL + 451, 0);
		}
		break;

	case NAMEACT_203:
		{
			for (int i = 0; i < (int)m_StrPacker.GetStrAmount(); i++)
			{
				char szTemp[256] = "";
				m_StrPacker.GetString(i, szTemp, 256);
				OBJID idLeader = 0;
				char szName[16] = "";
				int nData14 = 0, nData18 = 0, nData1C = 0, nData20 = 0, nData24 = 0;
				if (7 != sscanf(szTemp, "%u %s %d %d %d %d %d", &idLeader, szName, &nData14, &nData18, &nData1C, &nData20, &nData24))
					continue;
				TeamSearchTeamInfo* pInfo = new (std::nothrow) TeamSearchTeamInfo;
				if (!pInfo)
					break;
				pInfo->idLeader	= idLeader;
				pInfo->strName	= szName;
				pInfo->nLevel	= nData14;
				pInfo->nData18	= nData18;
				pInfo->nData1C	= nData1C;
				pInfo->nData20	= nData20;
				pInfo->bData24	= (nData24 == 1);
				if (m_pInfo->usPosY == 0)
					g_objHero.QueryTeamSearch()->AddTeam(pInfo);
				else if (m_pInfo->usPosY == 1)
					g_objHero.QueryTeamSearch()->UpdateTeam(pInfo);
			}
			if (m_pInfo->usPosY == 0 && (int)m_pInfo->usPosX == g_objHero.QueryTeamSearch()->GetTeamAmount())
			{
				g_objHero.QueryTeamSearch()->SortTeam();
				::PostCmd(CMD_NORMAL + 456, 1);
			}
		}
		break;

	case NAMEACT_202:
		{
			if (m_pInfo->usPosX == 0)
				break;
			if (m_pInfo->usPosX < m_pInfo->usPosY)
				break;
			if (m_pInfo->usPosY == 1)
			{
				if (g_objHero.QueryTeamSearch()->GetPlayerAmount() > 0)
					g_objHero.QueryTeamSearch()->ClearPlayer();
			}
			for (int i = 0; i < (int)m_StrPacker.GetStrAmount(); i++)
			{
				char szTemp[256] = "";
				m_StrPacker.GetString(i, szTemp, 256);
				OBJID idPlayer = 0;
				char szName[16] = "";
				int nLevel = 0, nData18 = 0;
				if (4 != sscanf(szTemp, "%u %s %d %d", &idPlayer, szName, &nLevel, &nData18))
					continue;
				TeamSearchPlayerInfo* pInfo = new (std::nothrow) TeamSearchPlayerInfo;
				if (!pInfo)
					break;
				pInfo->idPlayer		= idPlayer;
				pInfo->nLevel		= nLevel;
				pInfo->strName		= szName;
				pInfo->bExpDouble	= (nData18 == 1);
				g_objHero.QueryTeamSearch()->AddPlayer(pInfo);
			}
			if (m_pInfo->usPosX == m_pInfo->usPosY)
				::PostCmd(CMD_NORMAL + 457, 1);
		}
		break;

	case NAMEACT_205:
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127356));
			g_objHero.QueryTeamSearch()->DelPlayer(m_pInfo->dwData);
		}
		break;

	case NAMEACT_204:
		g_objHero.QueryTeamSearch()->DelTeam(m_pInfo->dwData);
		break;

	case NAMEACT_179:
	case NAMEACT_180:
	case NAMEACT_181:
		{
			CRealmSet* pRealmSet = FeatureHubQuery()->GetRealmSet();
			if (pRealmSet)
				pRealmSet->OnOwnerLeaveGroup(m_pInfo->dwData, m_pInfo->usType == NAMEACT_179 ? 1 : (m_pInfo->usType == NAMEACT_180 ? 2 : 3));
		}
		break;

	case NAMEACT_201:
		{
			g_objHero.m_objEffect.Add("FriendExp01");
			char szMsg[256];
			sprintf(szMsg, GameDataSetQuery()->GetStr(145924), (double)m_pInfo->dwData * (double)(float)(1.0 / 6000.0));
			g_objGameMsg.AddMsg(szMsg);
			FeatureHubQuery()->SetData20(0);
			::PostCmd(CMD_NORMAL + 639, 0);
		}
		break;

	case NAMEACT_211:
		::PostCmd(CMD_NORMAL + 640, 0);
		break;

	case NAMEACT_212:
		::PostCmd(CMD_NORMAL + 641, 0);
		break;

	case NAMEACT_214:
		{
			if (m_StrPacker.GetStrAmount() < 2)
				break;
			char szTemp[256];
			m_StrPacker.GetString(0, szTemp, 256);
			FeatureHubQuery()->SetStr6C(1, szTemp);
			m_StrPacker.GetString(1, szTemp, 256);
			FeatureHubQuery()->SetStr6C(2, szTemp);
			::PostCmd(CMD_NORMAL + 642, 0);
		}
		break;

	case NAMEACT_216:
		::PostCmd(CMD_NORMAL + 645, m_pInfo->dwData);
		break;

	case NAMEACT_218:
		CounsellorQuery()->SetJumpTimes(m_pInfo->usPosX, m_pInfo->usPosY);
		break;

	case NAMEACT_220:
		::PostCmd(CMD_NORMAL + 901, 0);
		break;

	case NAMEACT_221:
		FeatureHubQuery()->PostSwitch(1);
		break;

	case NAMEACT_222:
		FeatureHubQuery()->PostSwitch(0);
		break;

	case NAMEACT_223:
		::PostCmd(CMD_NORMAL + 902, 0);
		break;

	case NAMEACT_224:
		{
			::PostCmd(CMD_NORMAL + 904, 1);
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161350));
		}
		break;

	case NAMEACT_225:
		::PostCmd(CMD_NORMAL + 904, 1);
		break;

	case NAMEACT_226:
		::PostCmd(CMD_NORMAL + 900, 1);
		break;

	case NAMEACT_54:
		FeatureHubQuery()->SetData19C(1);
		break;

	case NAMEACT_228:
		g_uStatus = _STATUS_WAITING;
		break;

	case NAMEACT_229:
		FeatureHubQuery()->SetData1B8(m_pInfo->dwData);
		break;

	case NAMEACT_230:
		{
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			if (strlen(szTemp) == 0)
				break;
			HeroData62F4 data;
			data.wData0	=(WORD)atoi(szTemp);
			data.wData4	=m_pInfo->usPosX;
			data.wData2	=m_pInfo->usPosY;
			data.wData6	=0;
			g_objHero.m_setData62F4.push_back(data);
			::PostCmd(CMD_NORMAL + 911, 0);
		}
		break;

	case NAMEACT_233:
		::PostCmd(CMD_NORMAL + 909, m_pInfo->dwData);
		break;

	case NAMEACT_232:
		{
			if (m_pInfo->usPosY == 0)
				::PostCmd(CMD_NORMAL + 482, m_pInfo->usPosX);
			else if (m_pInfo->usPosY == 1)
				::PostCmd(CMD_NORMAL + 481, m_pInfo->usPosX);
		}
		break;

	case NAMEACT_234:
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(146091));
		break;

	case NAMEACT_236:
		::PostCmd(CMD_NORMAL + 483, 1);
		break;

	case NAMEACT_237:
		{
			char szTemp[256] = "";
			m_StrPacker.GetString(0, szTemp, 256);
			if (strlen(szTemp) == 0)
				break;
			int nType = atoi(szTemp);
			if (nType == 71)
			{
				std::vector<DWORD> setMagic;
				g_objHero.GetMagicTypeBySort(nType, setMagic);
				for (int i = 0; i < (int)setMagic.size(); i++)
				{
					CMagic* pMagic = g_objHero.GetMagic(setMagic[i]);
					if (pMagic)
					{
						pMagic->SetCountDown(m_pInfo->dwData * 1000);
					}
				}
			}
			else if (nType == 28 || nType == 70)
			{
				CMagic* pMagic = g_objHero.GetMagic(nType != 28 ? 2007 : 2006);
				if (pMagic)
				{
					pMagic->SetCountDown(m_pInfo->dwData * 1000);
				}
			}
			::PostCmd(CMD_NORMAL + 918, nType);
		}
		break;

	case NAMEACT_238:
		::PostCmd(CMD_NORMAL + 917, 0);
		break;

	case NAMEACT_239:
		::PostCmd(CMD_NORMAL + 920, m_pInfo->dwData);
		break;

	case NAMEACT_240:
		::PostCmd(CMD_NORMAL + 197, 161488);
		break;

	case NAMEACT_241:
		::PostCmd(CMD_NORMAL + 487, m_pInfo->dwData);
		break;

	case NAMEACT_CHANGE_EUDEMON_NAME:
		::PostCmd(CMD_NORMAL + 489, m_pInfo->dwData);
		break;

	case NAMEACT_242:
		{
			FeatureHubQuery()->ClearEntry384();
			FeatureHubQuery()->SetData398(m_pInfo->dwData);
			for (UINT i = 0; i < m_StrPacker.GetStrAmount(); i++)
			{
				char szLine[256] = "";
				m_StrPacker.GetString(i, szLine, 256);
				char szName[64] = "";
				OBJID idFirst = 0;
				int nSecond = 0;
				DWORD dwFourth = 0;
				if (4 != sscanf(szLine, "%u %d %s %u", &idFirst, &nSecond, szName, &dwFourth))
					continue;
				if (idFirst == g_objHero.GetID())
					continue;
				FEATUREHUB_ENTRY384* pEntry = new FEATUREHUB_ENTRY384;
				pEntry->dwData1C	=dwFourth / 10000 % 1000;
				pEntry->dwData18	=dwFourth % 1000;
				pEntry->strName		=szName;
				pEntry->nData14		=nSecond;
				pEntry->id			=idFirst;
				FeatureHubQuery()->AddEntry384(pEntry);
			}
			::PostCmd(CMD_NORMAL + 485, 0);
		}
		break;

	case NAMEACT_245:
		{
			FeatureHubQuery()->SetData394(m_pInfo->dwData);
			if (!g_objHero.TestStatus(USERSTATUS_CANNOTMOVE))
				g_objHero.SetStatus(USERSTATUS_CANNOTMOVE);
			::PostCmd(CMD_NORMAL + 486, 0);
		}
		break;

	case NAMEACT_246:
		FeatureHubQuery()->SetData39C(1);
		break;

	case NAMEACT_247:
		FeatureHubQuery()->SetData39C(0);
		break;

	case NAMEACT_249:
		::PostCmd(CMD_NORMAL + 490, 0);
		break;

	case NAMEACT_252:
		::PostCmd(CMD_NORMAL + 494, 0);
		break;

	case NAMEACT_253:
		::PostCmd(CMD_NORMAL + 495, 0);
		break;

	case NAMEACT_254:
		FeatureHubQuery()->SetDigits(m_pInfo->dwData);
		::PostCmd(CMD_NORMAL + 495, -1);
		break;

	case NAMEACT_255:
		{
			char szNum[256] = "";
			m_StrPacker.GetString(0, szNum, 256);
			if (strlen(szNum) > 0)
				FeatureHubQuery()->AddDigit(m_pInfo->dwData, atoi(szNum));
			::PostCmd(CMD_NORMAL + 496, m_pInfo->dwData);
		}
		break;

	case NAMEACT_262:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			for (int i = 0; i < nAmount; i++)
			{
				FEATUREHUB_SEIZED info;
				memset(&info, 0, sizeof(info));
				info.pItem	=new (std::nothrow) CItem;
				char szLine[128] = "";
				info.nData28	=2;
				m_StrPacker.GetString(i, szLine, 128);
				sscanf(szLine, "%u %s %d %d %u %u", &info.dwData10, info.szName, &info.dwData8, &info.dwDataC, &info.dwData4, &info.dwData2C);
				FeatureHubQuery()->AddSeized(1, &info);
			}
			::PostCmd(CMD_NORMAL + 2206, 0);
		}
		break;

	case NAMEACT_263:
		{
			int nAmount = m_pInfo->dwData;
			char szLine[256] = "";
			m_StrPacker.GetString(0, szLine, 256);
			if (nAmount > 0 && strlen(szLine) > 0)
			{
				char szHunter[64] = "";
				char szOwner[64] = "";
				OBJID idHunter = 0;
				OBJID idOwner = 0;
				if (4 == sscanf(szLine, "%u %s %u %s", &idHunter, szHunter, &idOwner, szOwner))
				{
					if (g_objHero.GetID() == idHunter)
					{
						g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(170037), nAmount);
						::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x100000), 0);
						::PostCmd(CMD_NORMAL + 2010, 1);
					}
					else if (g_objHero.GetID() == idOwner)
					{
						g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(170038), nAmount, szHunter);
						::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x200000), 0);
						::PostCmd(CMD_NORMAL + 2010, 1);
					}
				}
			}
		}
		break;

	case NAMEACT_264:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			for (int i = 0; i < nAmount; i++)
			{
				FEATUREHUB_SEIZED info;
				memset(&info, 0, sizeof(info));
				info.pItem	=new (std::nothrow) CItem;
				char szLine[128] = "";
				info.nData28	=2;
				m_StrPacker.GetString(i, szLine, 128);
				sscanf(szLine, "%u %s %d %u %u %u", &info.dwData10, info.szName, &info.dwData8, &info.dwDataC, &info.dwData4, &info.dwData2C);
				FeatureHubQuery()->AddSeized(3, &info);
			}
			::PostCmd(CMD_NORMAL + 2207, 1);
		}
		break;

	case NAMEACT_265:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			for (int i = 0; i < nAmount; i++)
			{
				FEATUREHUB_SEIZED info;
				info.pItem	=new (std::nothrow) CItem;
				memset(&info, 0, sizeof(info));
				char szLine[128] = "";
				info.nData28	=1;
				m_StrPacker.GetString(i, szLine, 128);
				sscanf(szLine, "%u %s", &info.dwData10, info.szName);
				FeatureHubQuery()->AddSeized(2, &info);
			}
			::PostCmd(CMD_NORMAL + 2205, 0);
		}
		break;

	case NAMEACT_266:
		{
			int nAmount = m_StrPacker.GetStrAmount();
			for (int i = 0; i < nAmount; i++)
			{
				FEATUREHUB_SEIZED info;
				memset(&info, 0, sizeof(info));
				info.pItem	=new (std::nothrow) CItem;
				char szLine[128] = "";
				info.nData28	=1;
				m_StrPacker.GetString(i, szLine, 128);
				sscanf(szLine, "%u %s", &info.dwData10, info.szName);
				FeatureHubQuery()->AddSeized(4, &info);
			}
			::PostCmd(CMD_NORMAL + 2205, 0);
		}
		break;

	default:
		break;
	}
}
