#include "AllMsg.h"
#include "Hero.h"
#include "GameDataSet.h"
#include "3DRoleData.h"
#include "SecretText.h"

CMsgQuiz::CMsgQuiz()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgQuiz::~CMsgQuiz()
{

}

BOOL CMsgQuiz::Create(UCHAR ucAction, USHORT usData, DWORD dwData, UCHAR ucData)
{
	this->Init();

	m_pInfo->ucAction	=ucAction;
	m_pInfo->usData		=usData;
	m_pInfo->dwData		=dwData;
	m_pInfo->ucData		=ucData;

	m_pInfo->unMsgType	=_MSG_QUIZGAME;
	m_pInfo->unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	return true;
}

BOOL CMsgQuiz::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_QUIZGAME == this->GetType();
}

void CMsgQuiz::Process(void* pInfo)
{
	switch (m_pInfo->ucAction)
	{
	case 1:
		{
			char szMsg[1024] = "";
			QUIZ_INFO info;
			char szName[16] = "";
			m_StrPacker.GetString(0, szMsg, 1024);
			sscanf(szMsg, "%s %d %d", szName, &info.nData0, &info.nData1);
			info.nKind		=2;
			info.strName	=szName;
			info.nData2		=1;
			g_objHero.QueryQuiz()->ClearInfo(-1);
			g_objHero.QueryQuiz()->SetInfo(&info, 0);
			g_objHero.QueryQuiz()->SetData188(0);
			g_objHero.QueryQuiz()->SetData18C(0);
		}
		break;

	case 2:
		if (m_pInfo->usFirstLen > 0 && m_pInfo->usSecondLen > 0)
		{
			SECRET_TEXT rec;
			rec.dwReserved	=m_pInfo->dwData;
			rec.uFirstLen	=min(m_pInfo->usFirstLen, (USHORT)sizeof(rec.bufFirst));
			rec.nKind		=0;
			memcpy(rec.bufFirst, m_pInfo->szBuf, rec.uFirstLen);
			rec.nData20C	=rec.GetFirstFieldInt(0);
			rec.nData208	=rec.GetFirstFieldInt(1) * 1000;
			rec.nNumber		=rec.GetFirstFieldInt(2);
			rec.uSecondLen	=min(m_pInfo->usSecondLen, (USHORT)sizeof(rec.bufSecond));
			memcpy(rec.bufSecond, m_pInfo->szBuf + m_pInfo->usFirstLen, rec.uSecondLen);
			QUIZ_MODE mode = { 3, (DWORD)rec.nData208, ::TimeGet() };
			g_objHero.QueryQuiz()->AddData(&rec, mode);
		}
		break;

	case 4:
		{
			char szMsg[1024] = "";
			m_StrPacker.GetString(0, szMsg, 1024);
			QUIZ_INFO info;
			sscanf(szMsg, "%d %d", &info.nData1, &info.nData2);
			info.nKind		=0;
			info.nData0		=m_pInfo->dwData;
			info.strName	="";
			g_objHero.QueryQuiz()->ClearInfo(info.nKind);
			g_objHero.QueryQuiz()->SetInfo(&info, 0);
			g_objHero.QueryQuiz()->SetDataA8(m_pInfo->dwData, 0);
			::PostCmd(CMD_NORMAL + 429, 2);
		}
		break;

	case 5:
		{
			char szMsg[1024] = "";
			m_StrPacker.GetString(0, szMsg, 1024);
			QUIZ_INFO info;
			sscanf(szMsg, "%d %d", &info.nData1, &info.nData2);
			info.nKind		=0;
			info.nData0		=m_pInfo->dwData;
			info.strName	="";
			g_objHero.QueryQuiz()->ClearInfo(info.nKind);
			g_objHero.QueryQuiz()->SetInfo(&info, 0);
			g_objHero.QueryQuiz()->SetDataA8(m_pInfo->dwData, 0);
			::PostCmd(CMD_NORMAL + 429, 3);
		}
		break;

	case 6:
		{
			char szMsg[1024] = "";
			m_StrPacker.GetString(0, szMsg, 1024);
			QUIZ_INFO info;
			sscanf(szMsg, "%d %d", &info.nData1, &info.nData2);
			info.nKind		=0;
			info.nData0		=m_pInfo->dwData;
			info.strName	="";
			g_objHero.QueryQuiz()->ClearInfo(info.nKind);
			g_objHero.QueryQuiz()->SetInfo(&info, 0);
			g_objHero.QueryQuiz()->SetDataA8(m_pInfo->dwData, 1);
		}
		break;

	case 7:
		{
			char szMsg[1024] = "";
			g_objHero.QueryQuiz()->ClearInfo(1);
			for (UINT i = 0; i < m_StrPacker.GetStrAmount(); i++)
			{
				char szName[16] = "";
				m_StrPacker.GetString(i, szMsg, 1024);
				QUIZ_INFO info;
				sscanf(szMsg, "%s %d %d %d", szName, &info.nData0, &info.nData1, &info.nData2);
				info.nKind		=1;
				info.strName	=szName;
				g_objHero.QueryQuiz()->SetInfo(&info, info.nData2);
			}
		}
		break;

	case MSGQUIZ_END:
		if (RoleDataQuery()->IsTqLocal())
			::LogMsg("Have Get MsgQuiz MSGQUIZ_END");
		::PostCmd(CMD_NORMAL + 428, 2);
		break;

	case 9:
		{
			char szMsg[1024] = "";
			m_StrPacker.GetString(0, szMsg, 1024);
			int nData0, nData1, nData2;
			sscanf(szMsg, "%d %d %d", &nData0, &nData1, &nData2);
			sprintf(szMsg, GameDataSetQuery()->GetStr(129333), nData0, nData1, nData2);
			g_objHero.SetActionMessage(szMsg);
			::PostCmd(CMD_NORMAL + 86, 0);
		}
		break;

	case 11:
		{
			char szMsg[1024] = "";
			m_StrPacker.GetString(0, szMsg, 1024);
			QUIZ_TIME time;
			sscanf(szMsg, "%d %d %d", &time.nData0, &time.nData1, &time.nData2);
			time.nData0	*=1000;
			QUIZ_MODE mode = { 4, (DWORD)time.nData0, ::TimeGet() };
			g_objHero.QueryQuiz()->AddData(&time, mode);
		}
		break;

	case 12:
		{
			QUIZ_INFO info;
			info.nData0		=m_pInfo->dwData;
			info.nData1		=m_pInfo->usData;
			info.nData2		=m_pInfo->ucData;
			info.strName	="";
			info.nKind		=0;
			g_objHero.QueryQuiz()->SetInfo(&info, 0);

			char szMsg[512] = "";
			if (info.nData2 > 0 && info.nData2 <= 3)
			{
				float fRate = 0;
				if (info.nData2 == 1)
					fRate	=0.5f;
				else if (info.nData2 == 2)
					fRate	=0.5f;
				else if (info.nData2 == 3)
					fRate	=0.25f;
				sprintf(szMsg, GameDataSetQuery()->GetStr(127729), info.nData0, info.nData1, info.nData2, fRate, GameDataSetQuery()->GetStr(127725 + info.nData2));
				if (!g_objHero.m_objEffect.TestEffect("EExpball"))
					g_objHero.m_objEffect.Add("EExpball", 0, 0, 0, 0);
				g_objHero.SetActionMessage(szMsg);
				::PostCmd(CMD_NORMAL + 86, 0);
			}
		}
		break;

	case 13:
		{
			char szMsg[1024] = "";
			g_objHero.QueryQuiz()->ClearInfo(1);
			for (UINT i = 0; i < m_StrPacker.GetStrAmount(); i++)
			{
				char szName[16] = "";
				m_StrPacker.GetString(i, szMsg, 1024);
				QUIZ_INFO info;
				sscanf(szMsg, "%s %d %d %d", szName, &info.nData0, &info.nData1, &info.nData2);
				info.nKind		=1;
				info.strName	=szName;
				g_objHero.QueryQuiz()->SetInfo(&info, info.nData2);
			}
		}
		break;

	case 14:
		{
			char szMsg[1024] = "";
			m_StrPacker.GetString(0, szMsg, 1024);
			QUIZ_INFO info;
			info.nKind		=2;
			info.strName	=szMsg;
			info.nData2		=1;
			info.nData0		=m_pInfo->dwData;
			info.nData1		=m_pInfo->usData;
			g_objHero.QueryQuiz()->ClearInfo(-1);
			g_objHero.QueryQuiz()->SetInfo(&info, 0);
		}
		break;

	case 15:
		if (m_pInfo->usFirstLen > 0 && m_pInfo->usSecondLen > 0)
		{
			SECRET_TEXT rec;
			rec.dwReserved	=m_pInfo->dwData;
			rec.uFirstLen	=min(m_pInfo->usFirstLen, (USHORT)sizeof(rec.bufFirst));
			rec.nKind		=1;
			memcpy(rec.bufFirst, m_pInfo->szBuf, rec.uFirstLen);
			rec.nData20C	=1;
			rec.nNumber		=1;
			rec.nData208	=30000;
			rec.uSecondLen	=min(m_pInfo->usSecondLen, (USHORT)sizeof(rec.bufSecond));
			memcpy(rec.bufSecond, m_pInfo->szBuf + m_pInfo->usFirstLen, rec.uSecondLen);
			QUIZ_MODE mode = { 6, (DWORD)rec.nData208, ::TimeGet() };
			g_objHero.QueryQuiz()->AddData(&rec, mode);
		}
		break;

	case 17:
		if (m_pInfo->dwData == 0)
		{
			if (m_pInfo->usData < 3 && m_pInfo->usData > 0)
			{
				::PostCmd(CMD_NORMAL + 465, 1);
				::PostCmd(CMD_NORMAL + 466, 3);
			}
			else if (m_pInfo->usData == 3)
				::PostCmd(CMD_NORMAL + 466, 4);
		}
		else if (m_pInfo->dwData == 1)
		{
			int nAmount = g_objHero.GetItemAmount(PACKAGE_BAG);
			if (g_objHero.GetPackageLimit(PACKAGE_BAG) - nAmount > 0)
			{
				::PostCmd(CMD_NORMAL + 465, 2);
				::PostCmd(CMD_NORMAL + 466, 2);
			}
			else
			{
				::PostCmd(CMD_NORMAL + 465, 3);
				::PostCmd(CMD_NORMAL + 466, 2);
			}
		}
		break;

	case 18:
		::PostCmd(CMD_NORMAL + 466, 5);
		break;

	case 21:
		g_objHero.QueryQuiz()->SetData188(m_pInfo->usData);
		g_objHero.QueryQuiz()->SetData18C(m_pInfo->dwData);
		break;

	default:
		break;
	}
}
