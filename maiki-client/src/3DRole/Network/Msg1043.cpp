#include "AllMsg.h"
#include "FeatureHub.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "BaseFunc.h"
#include <string>
#include <vector>

CMsg1043::CMsg1043()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsg1043::~CMsg1043()
{

}

BOOL CMsg1043::Create(USHORT usAction, OBJID idBoard, const char* pszText, DWORD dwData)
{
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1043;
	m_pInfo->usAction	=usAction;
	m_pInfo->idBoard	=idBoard;
	m_pInfo->dwData		=dwData;
	if (pszText && strlen(pszText) > 0)
		m_StrPacker.AddString(pszText);

	m_pInfo->unMsgSize	=(USHORT)(sizeof(MSG_Info)-1+m_StrPacker.GetSize());
	return true;
}

BOOL CMsg1043::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1043 == this->GetType();
}

void CMsg1043::Process(void* pInfo)
{
	switch (m_pInfo->usAction)
	{
	case 1:
		FeatureHubQuery()->ApplyStr3C0(m_pInfo->idBoard);
		::PostCmd(CMD_NORMAL + 929, 0);
		FeatureHubQuery()->QueryBoard();
		break;

	case 2:
	case 7:
		if (m_StrPacker.GetStrAmount() > 0)
		{
			char szLine[256]	="";
			m_StrPacker.GetString(0, szLine, 255);
			std::string strUnused;
			DWORD dwMinutes	=0;
			DWORD dwValue	=0;
			int nState		=-1;
			char szSecond[128]	="";
			char szName[128]	="";
			if (Msg1043ReadBoard(szLine, dwMinutes, dwValue, nState, szName, szSecond))
			{
				FEATUREHUB_AUCTION info;
				info.id			=m_pInfo->idBoard;
				info.nData4		=nState;
				info.dwData8	=dwValue;
				info.dwHour		=dwMinutes / 60;
				info.dwMinute	=dwMinutes % 60;
				info.dwData14	=m_pInfo->dwData;
				info.str28		=szName;
				info.str18		=szSecond;
				std::string strText;
				FeatureHubQuery()->GetBoardText(m_pInfo->idBoard, strText);
				info.str38		=strText;
				FeatureHubQuery()->SetAuction(info);
				if (m_pInfo->usAction == 2)
					::PostCmd(CMD_NORMAL + 928, 0);
				else
					::PostCmd(CMD_NORMAL + 932, 0);
			}
		}
		break;

	case 3:
		FeatureHubQuery()->ApplyStr3C0(m_pInfo->idBoard);
		::PostCmd(CMD_NORMAL + 929, 0);
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161599), _TXTATR_SYSTEM, 0xff0000, 0, 0, 0);
		break;

	case 4:
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161600), _TXTATR_SYSTEM, 0xff0000, 0, 0, 0);
		break;

	case 5:
		FeatureHubQuery()->SetData3D0(m_pInfo->dwData);
		::PostCmd(CMD_NORMAL + 931, 0);
		break;

	case 6:
		{
			for (UINT i = 0; i < m_StrPacker.GetStrAmount(); i++)
			{
				if ((int)i >= 3)
					break;

				char szLine[512]	="";
				m_StrPacker.GetString(i, szLine, 511);
				std::string strLine	=szLine;
				std::vector<std::string> setWord;
				::StringSplit(strLine, setWord, ' ');
				if (setWord.size() >= 3)
				{
					FEATUREHUB_BOARD info;
					info.id		=atol(setWord[0].c_str());
					info.nData4	=atoi(setWord[1].c_str());
					info.str18	=setWord[2];
					std::string strText;
					for (UINT k = 3; k < setWord.size(); k++)
					{
						strText += setWord[k];
						strText += " ";
					}
					info.str8	=strText;
					FeatureHubQuery()->SetBoard(i, info.id, info.nData4, info.str8, info.str18);
				}
			}
			::PostCmd(CMD_NORMAL + 929, 0);
		}
		break;
	}
}
