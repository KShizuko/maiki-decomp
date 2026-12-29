#include "AllMsg.h"
#include "MsgBattleLevAttrib.h"
CMsgBattleLevAttrib::CMsgBattleLevAttrib()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}
CMsgBattleLevAttrib::~CMsgBattleLevAttrib()
{
}
BOOL CMsgBattleLevAttrib::Create(BYTE btAction, OBJID idUser)
{
	CHECKF(btAction != actionBattleLevNone);

	this->Init();
	m_pInfo->btAction	= btAction;
	m_pInfo->idUser		= idUser;
	m_unMsgType	=_MSG_BATTLELEVATTRIB;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}
BOOL CMsgBattleLevAttrib::SetAttrib(int nIndex, DWORD dwData1, DWORD dwData2)
{
	if(m_pInfo->btAction == actionBattleLevList)
	{
		switch(nIndex)
		{
		case 0:
			m_pInfo->infoList.setData[0]	= dwData1;
			m_pInfo->infoList.setData[1]	= dwData2;
			return true;
		case 1:
			m_pInfo->infoList.setData[2]	= dwData2;
			return true;
		case 2:
			m_pInfo->infoList.setData[3]	= dwData1;
			m_pInfo->infoList.setData[4]	= dwData2;
			return true;
		case 3:
			m_pInfo->infoList.setData[5]	= dwData1;
			m_pInfo->infoList.setData[6]	= dwData2;
			return true;
		case 4:
			m_pInfo->infoList.setData[7]	= dwData1;
			m_pInfo->infoList.setData[8]	= dwData2;
			return true;
		case 5:
			m_pInfo->infoList.setData[9]	= dwData1;
			m_pInfo->infoList.setData[10]	= dwData2;
			return true;
		case 6:
			m_pInfo->infoList.setData[11]	= dwData1;
			m_pInfo->infoList.setData[12]	= dwData2;
			return true;
		case 7:
			m_pInfo->infoList.usTotal	= dwData2;
			return true;
		}
	}
	else
	{
		switch(nIndex)
		{
		case 11:
			m_pInfo->infoExtra.usSynRank	= dwData1;
			m_pInfo->infoExtra.ucTotemShare	= dwData2;
			return true;
		case 12:
			m_pInfo->infoExtra.ucNobilityRank	= dwData1;
			m_pInfo->infoExtra.ucNobilityValue	= dwData2;
			return true;
		case 13:
			m_pInfo->infoExtra.ucXpAdd	= dwData2;
			return true;
		case 14:
			m_pInfo->infoExtra.usMagicField	= dwData2;
			return true;
		case 19:
			m_pInfo->infoExtra.ucCastleLev	= dwData2;
			return true;
		case 20:
			m_pInfo->infoExtra.usBitten	= dwData2;
			return true;
		}
	}
	return false;
}
BOOL CMsgBattleLevAttrib::AppendValue(int nKind, int nData1, int nData2)
{
	char szBuf[1024] = "";
	sprintf(szBuf, "%d %d %d", nKind, nData1, nData2);
	return AppendString(szBuf);
}
BOOL CMsgBattleLevAttrib::AppendName(int nKind, const char* pszName, int nData)
{
	CHECKF(pszName);

	char szBuf[1024] = "";
	sprintf(szBuf, "%d %s %d", nKind, pszName, nData);
	return AppendString(szBuf);
}
BOOL CMsgBattleLevAttrib::AppendValue3(int nKind, int nData1, int nData2, int nData3)
{
	char szBuf[1024] = "";
	sprintf(szBuf, "%d %d %d %d", nKind, nData1, nData2, nData3);
	return AppendString(szBuf);
}
BOOL CMsgBattleLevAttrib::AppendEudemon(const char* pszEudName, int nStarLev, bool bAlive, bool bReborn, int nStar)
{
	CHECKF(m_pInfo->btAction == actionBattleLevList);
	CHECKF(pszEudName);

	char szBuf[1024] = "";
	sprintf(szBuf, "%s %d %d %d %d", pszEudName, nStarLev, bAlive, bReborn, nStar);
	return AppendString(szBuf);
}
BOOL CMsgBattleLevAttrib::AppendEudemonEx(const char* pszEudName, int nType, int nRank, int nRankValue, int nPower)
{
	CHECKF(m_pInfo->btAction == actionBattleLevExtraList);
	CHECKF(pszEudName);

	char szBuf[1024] = "";
	sprintf(szBuf, "%d %s %d %d %d %d", 8, pszEudName, nType, nRank, nRankValue, nPower);
	return AppendString(szBuf);
}
BOOL CMsgBattleLevAttrib::AppendUser(const char* pszUserName, int nData)
{
	CHECKF(m_pInfo->btAction == actionBattleLevExtraList);
	CHECKF(pszUserName);

	char szBuf[1024] = "";
	sprintf(szBuf, "%d %s %d", 9, pszUserName, nData);
	return AppendString(szBuf);
}
BOOL CMsgBattleLevAttrib::AppendString(const char* pcszStr)
{
	CHECKF(pcszStr);

	m_StrPacker.AddString(pcszStr);
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	CHECKF(m_unMsgSize < MAX_PACKETSIZE);
	return true;
}
BOOL CMsgBattleLevAttrib::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_USERATTRIB != this->GetType())
		return false;

	return true;
}
void CMsgBattleLevAttrib::Process(void* pInfo)
{
	::LogSave("invalid msg CMsgBattleLevAttrib.");
}
