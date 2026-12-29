#include "AllMsg.h"
#include "Hero.h"

CMsg2061::CMsg2061()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsg2061::~CMsg2061()
{

}

BOOL CMsg2061::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE2061 == this->GetType();
}

void CMsg2061::Process(void* pInfo)
{
	HeroInfo63F0& info63F0 = g_objHero.m_objInfo63F0;

	switch (m_pInfo->ucAction)
	{
	case 1:
		{
			info63F0.dwData10[0]	=m_pInfo->dwData[0];
			info63F0.dwData10[1]	=m_pInfo->dwData[1];
			info63F0.dwData10[2]	=m_pInfo->dwData[2];
			info63F0.dwData10[3]	=m_pInfo->dwData[3];
			info63F0.setInfo0.clear();

			int nAmount = m_StrPacker.GetStrAmount();
			for (int i = 0; i < nAmount; i++)
			{
				char szBuf[256]	="";
				char szName[100]	="";
				m_StrPacker.GetString(i, szBuf, 256);
				HeroInfo63F0::Info0 info;
				sscanf(szBuf, "%s %d %d %d %d", szName, &info.dwData10, &info.wData14, &info.wData16, &info.dwData18);
				info.strName	=szName;
				info63F0.setInfo0.push_back(info);
			}
			::PostCmd(CMD_NORMAL + 632, 0);
		}
		break;
	case 2:
		{
			info63F0.dwData20[0]	=m_pInfo->dwData[0];
			info63F0.dwData20[1]	=m_pInfo->dwData[1];
			info63F0.dwData20[2]	=m_pInfo->dwData[2];
			info63F0.setInfo1.clear();
			info63F0.dwData4C	=0;
			info63F0.str3C		="";
			info63F0.dwData60	=0;
			info63F0.str50		="";
			info63F0.ResetData64();

			int nAmount = m_StrPacker.GetStrAmount();
			for (int i = 0; i < nAmount; i++)
			{
				char szBuf[256]	="";
				int nKind = 0;
				m_StrPacker.GetString(i, szBuf, 256);
				sscanf(szBuf, "%d", &nKind);

				if (nKind == 9)
				{
					char szName[100]	="";
					sscanf(szBuf, "%d %s %d", &nKind, szName, &info63F0.dwData4C);
					info63F0.str3C	=szName;
				}
				else if (nKind == 8)
				{
					char szName[100]	="";
					HeroInfo63F0::Info1 info;
					sscanf(szBuf, "%d %s %d %d %d %d", &nKind, szName, &info.dwData14, &info.dwData18, &info.dwData1C, &info.dwData20);
					info.strName	=szName;
					info63F0.setInfo1.push_back(info);
				}
				else if (nKind == 0x0F)
				{
					sscanf(szBuf, "%d %d %d", &nKind, &info63F0.ucData64[0][0], &info63F0.ucData64[0][1]);
				}
				else if (nKind == 0x10)
				{
					sscanf(szBuf, "%d %d %d", &nKind, &info63F0.ucData64[1][0], &info63F0.ucData64[1][1]);
				}
				else if (nKind == 0x11)
				{
					sscanf(szBuf, "%d %d %d", &nKind, &info63F0.ucData64[2][0], &info63F0.ucData64[2][1]);
				}
				else if (nKind == 0x12)
				{
					sscanf(szBuf, "%d %d %d %d", &nKind, &info63F0.ucData64[3][0], &info63F0.ucData64[3][1], &info63F0.dwData6C);
				}
				else if (nKind == 0x0A)
				{
					char szText[256]	="";
					if (3 == sscanf(szBuf, "%d %s %d", &nKind, szText, &info63F0.dwData60))
						info63F0.str50	=szText;
				}
			}
			::PostCmd(CMD_NORMAL + 633, 0);
		}
		break;
	}
}
