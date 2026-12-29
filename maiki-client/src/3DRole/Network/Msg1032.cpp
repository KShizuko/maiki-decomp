#include "AllMsg.h"
#include "Hero.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "GamePlayerSet.h"
#include "Player.h"
#include "SchoolMember.h"
#include "AutoRun.h"
#include "Nobility.h"
#include "CastleManager.h"

CMsg1032::CMsg1032()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1032::~CMsg1032()
{

}

bool CMsg1032::Create(USHORT usAction, OBJID idUser, USHORT unPosX, USHORT unPosY, USHORT unDir, DWORD dwData, DWORD dwData8)
{
	if (usAction == 0)
		return false;
	if (idUser == ID_NONE)
		return false;

	this->Init();
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1032;

	m_pInfo->dwTimeStamp	=::TimeGet();
	m_pInfo->idUser			=idUser;
	m_pInfo->unPosX			=unPosX;
	m_pInfo->unPosY			=unPosY;
	m_pInfo->unDir			=unDir;
	m_pInfo->dwData			=dwData;
	m_pInfo->dwData8		=dwData8;
	m_pInfo->usAction		=usAction;
	return true;
}

bool CMsg1032::Create(USHORT usAction, DWORD dwData8, USHORT usData18, USHORT usData1A)
{
	if (usAction == 0)
		return false;

	this->Init();
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1032;

	m_pInfo->usData18	=usData18;
	m_pInfo->usData1A	=usData1A;
	m_pInfo->dwData8	=dwData8;
	m_pInfo->usAction	=usAction;
	return true;
}

bool CMsg1032::Create(USHORT usAction, DWORD dwData, OBJID idUser)
{
	if (usAction == 0)
		return false;

	this->Init();
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1032;

	m_pInfo->usAction	=usAction;
	m_pInfo->dwData		=dwData;
	m_pInfo->idUser		=idUser;
	return true;
}

BOOL CMsg1032::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1032 == this->GetType();
}

void CMsg1032::Process(void* pInfo)
{
	switch (m_pInfo->usAction)
	{
	case 1:
		if (g_objHero.m_objBoothManager.IsActive())
			break;
		g_objHero.QueryAutoRun()->SetArriveData(m_pInfo->dwData8);
		g_objHero.QueryAutoRun()->Start(m_pInfo->unPosX, m_pInfo->unPosY, NULL, true);
		break;

	case 12:
		{
			NobilityCastleInfo* pCastle = g_objHero.QueryNobility()->GetCastleInfo();
			if (!pCastle)
				break;
			char szMsg[256] = "";
			const char* pszText = pCastle->strText.c_str();
			sprintf(szMsg, GameDataSetQuery()->GetStr(121025), pszText);
			g_objGameMsg.AddMsg(szMsg);
		}
		break;

	case 14:
		CastleManagerQuery()->UpgradeByType(m_pInfo->dwData);
		break;

	case 20:
		CastleManagerQuery()->ChangeRole(m_pInfo->idUser, m_pInfo->dwData, m_pInfo->dwTimeStamp, m_pInfo->unPosX, m_pInfo->unPosY);
		break;

	case 26:
		CastleManagerQuery()->SetEffectFlag(2, 0);
		break;

	case 28:
		CastleManagerQuery()->SetData244(m_pInfo->dwData);
		::PostCmd(CMD_NORMAL + 846, 0);
		break;

	case 29:
		CastleManagerQuery()->SetData248(m_pInfo->dwData);
		::PostCmd(CMD_NORMAL + 858, m_pInfo->dwData | 0xFFFF0000);
		break;

	case 40:
		CastleManagerQuery()->PostPairs(6);
		break;

	case 101:
		{
			if (!g_objHero.m_objEffect.TestEffect("bless"))
				g_objHero.m_objEffect.Add("bless", false, 0, 0, false);
			char szMsg[256] = "";
			sprintf(szMsg, GameDataSetQuery()->GetStr(161210), m_pInfo->dwData);
			g_objGameMsg.AddMsg(szMsg);
		}
		break;

	case 102:
		::PostCmd(CMD_NORMAL + 885, 0);
		break;

	case 104:
		if (m_pInfo->dwData == 1)
			::PostCmd(CMD_NORMAL + 197, 161219);
		else if (m_pInfo->dwData == 2)
			::PostCmd(CMD_NORMAL + 197, 161218);
		break;

	case 106:
		if (!g_objHero.m_objEffect.TestEffect("uplevtecher"))
			g_objHero.m_objEffect.Add("uplevtecher", false, 0, 0, false);
		::PostCmd(CMD_NORMAL + 890, 0);
		break;

	case 120:
		{
			CSchoolMember* pMember = g_objHero.GetSchoolMember(m_pInfo->idUser);
			if (!pMember)
				break;
			pMember->SetData58(m_pInfo->unPosX);
			pMember->SetLevel((UCHAR)m_pInfo->unPosY);
			CSchoolMember* pTeacher = g_objHero.GetTeacher();
			if (pTeacher && pTeacher->GetID() == m_pInfo->idUser)
				::PostCmd(CMD_NORMAL + 897, 0);
			else
				::PostCmd(CMD_NORMAL + 881, 0);
		}
		break;

	case 130:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->idUser, true);
			if (pPlayer)
			{
				pPlayer->SetDataE38(m_pInfo->dwData);
				pPlayer->BeginDataE3C();
			}
		}
		break;

	case 131:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->idUser, true);
			if (pPlayer)
				pPlayer->BeginDataE40();
		}
		break;

	default:
		break;
	}
}
