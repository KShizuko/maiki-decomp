#include "AllMsg.h"

CMsg1139::CMsg1139()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-offsetof(MSG_Info, szBuf));
}

CMsg1139::~CMsg1139()
{

}

BOOL CMsg1139::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1139 == this->GetType();
}

void CMsg1139::Process(void* pInfo)
{
	char szName[16]	="";
	char szText[16]	="";
	int nData		=0;
	if (m_StrPacker.GetStrAmount() > 0)
	{
		m_StrPacker.GetString(0, szName, 16);
		if (m_StrPacker.GetStrAmount() > 1)
		{
			char szData[16]	="";
			m_StrPacker.GetString(1, szData, 16);
			nData	=atol(szData);
			m_StrPacker.GetString(2, szText, 16);
		}
	}

	INFO_A infoA;
	infoA.dwData20	=m_pInfo->dwData20;
	infoA.dwData24	=nData;
	infoA.strText	=szText;
	infoA.strName	=szName;
	g_objHero.QueryNobility()->SetCastleInfo(&infoA);

	INFO_B infoB;
	infoB.dwData30	=m_pInfo->dwData4;
	infoB.dwData18	=m_pInfo->dwData8;
	infoB.dwData1C	=m_pInfo->dwData0C;
	infoB.dwData20	=m_pInfo->dwData18;
	infoB.dwData24	=m_pInfo->dwData1C;
	infoB.dwData28	=m_pInfo->dwData10;
	infoB.dwData2C	=m_pInfo->dwData14;
	infoB.dwData10	=m_pInfo->dwData20;
	infoB.strName	=szName;
	g_objHero.QueryNobility()->SetCastleMapInfo(&infoB);
}
