#include "AllMsg.h"
static int GetStatusAttribType(int nIndex);

CMsgUserAttrib::CMsgUserAttrib()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgUserAttrib::~CMsgUserAttrib()
{

}

BOOL CMsgUserAttrib::Create(OBJID idUser, int nType, I64 i64Data)
{
	CHECKF(nType == _USERATTRIB_NONE || nType >= 0);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info) - sizeof(UserAttribStruct);
	m_unMsgType		= _MSG_USERATTRIB;

	m_pInfo->idUser	=idUser;
	m_pInfo->dwAttributeNum	= 0;

	if(nType >= 0)
	{
		m_unMsgSize		+= sizeof(UserAttribStruct);
		m_pInfo->setUserAttrib[m_pInfo->dwAttributeNum].ucAttributeType	= nType;
		m_pInfo->setUserAttrib[m_pInfo->dwAttributeNum].dwAttributeData	= i64Data & 0xFFFFFFFF;
		m_pInfo->dwAttributeNum++;

		if (nType == _USERATTRIB_KEEPEFFECT)
		{
			m_unMsgSize		+= sizeof(UserAttribStruct);
			m_pInfo->setUserAttrib[m_pInfo->dwAttributeNum].ucAttributeType	= _USERATTRIB_KEEPEFFECT2;
			m_pInfo->setUserAttrib[m_pInfo->dwAttributeNum].dwAttributeData	= (i64Data >> 32) & 0xFFFFFFFF;
			m_pInfo->dwAttributeNum++;
		}
		else if (nType == _USERATTRIB_EXP)
		{
			m_unMsgSize		+= sizeof(UserAttribStruct);
			m_pInfo->setUserAttrib[m_pInfo->dwAttributeNum].ucAttributeType	= _USERATTRIB_EXP2;
			m_pInfo->setUserAttrib[m_pInfo->dwAttributeNum].dwAttributeData	= (i64Data >> 32) & 0xFFFFFFFF;
			m_pInfo->dwAttributeNum++;
		}
	}

	return true;
}

bool CMsgUserAttrib::Create(OBJID idUser, const DWORD* pStatus)
{
	this->Init();

	m_unMsgSize		= sizeof(MSG_Info) - sizeof(UserAttribStruct);
	m_unMsgType		= _MSG_USERATTRIB;

	m_pInfo->idUser	=idUser;
	m_pInfo->dwAttributeNum	= 0;
	bool bAppend = false;
	UserAttribStruct* pAttrib = &m_pInfo->setUserAttrib[m_pInfo->dwAttributeNum];
	for(int i = 0; i < 4; i++)
	{
		if(pStatus[i] != 0 && GetStatusAttribType(i) != 0)
		{
			int nSize = m_unMsgSize + sizeof(UserAttribStruct);
			CHECKF(nSize < MAX_PACKETSIZE);
			m_unMsgSize		= nSize;
			pAttrib->ucAttributeType	= GetStatusAttribType(i);
			pAttrib->dwAttributeData	= pStatus[i];
			pAttrib++;
			bAppend = true;
			m_pInfo->dwAttributeNum++;
		}
	}

	if(!bAppend)
	{
		int nSize = m_unMsgSize + sizeof(UserAttribStruct);
		CHECKF(nSize < MAX_PACKETSIZE);
		m_unMsgSize		= nSize;
		pAttrib->ucAttributeType	= _USERATTRIB_KEEPEFFECT;
		pAttrib->dwAttributeData	= 0;
		m_pInfo->dwAttributeNum++;
	}

	return true;
}

static int GetStatusAttribType(int nIndex)
{
	if(nIndex == 0)
		return _USERATTRIB_KEEPEFFECT;
	else if(nIndex == 1)
		return _USERATTRIB_KEEPEFFECT2;
	else if(nIndex == 2)
		return _USERATTRIB_KEEPEFFECT3;
	else if(nIndex == 3)
		return _USERATTRIB_KEEPEFFECT4;

	LOGERROR("Invalid attrib type %u.", nIndex);
	return 0;
}

BOOL CMsgUserAttrib::Append(int nType, I64 i64Data)
{
	CHECKF(nType >= 0);
	CHECKF(m_unMsgSize + sizeof(UserAttribStruct) < MAX_PACKETSIZE);
	if (nType == _USERATTRIB_KEEPEFFECT || nType == _USERATTRIB_EXP)

		CHECKF (m_unMsgSize + 2*sizeof(UserAttribStruct) < MAX_PACKETSIZE);

	m_unMsgSize		+= sizeof(UserAttribStruct);
	m_pInfo->setUserAttrib[m_pInfo->dwAttributeNum].ucAttributeType	= nType;
	m_pInfo->setUserAttrib[m_pInfo->dwAttributeNum].dwAttributeData	= i64Data & 0xFFFFFFFF;
	m_pInfo->dwAttributeNum++;

	if (nType == _USERATTRIB_KEEPEFFECT)
	{
		m_unMsgSize		+= sizeof(UserAttribStruct);
		m_pInfo->setUserAttrib[m_pInfo->dwAttributeNum].ucAttributeType	= _USERATTRIB_KEEPEFFECT2;
		m_pInfo->setUserAttrib[m_pInfo->dwAttributeNum].dwAttributeData	= (i64Data >> 32) & 0xFFFFFFFF;
		m_pInfo->dwAttributeNum++;
	}
	else if (nType == _USERATTRIB_EXP)
	{
		m_unMsgSize		+= sizeof(UserAttribStruct);
		m_pInfo->setUserAttrib[m_pInfo->dwAttributeNum].ucAttributeType	= _USERATTRIB_EXP2;
		m_pInfo->setUserAttrib[m_pInfo->dwAttributeNum].dwAttributeData	= (i64Data >> 32) & 0xFFFFFFFF;
		m_pInfo->dwAttributeNum++;
	}
	return true;
}

bool CMsgUserAttrib::Append(const DWORD* pStatus)
{
	bool bAppend = false;
	UserAttribStruct* pAttrib = &m_pInfo->setUserAttrib[m_pInfo->dwAttributeNum];
	for(int i = 0; i < 4; i++)
	{
		if(pStatus[i] != 0 && GetStatusAttribType(i) != 0)
		{
			int nSize = m_unMsgSize + sizeof(UserAttribStruct);
			CHECKF(nSize < MAX_PACKETSIZE);
			m_unMsgSize		= nSize;
			pAttrib->ucAttributeType	= GetStatusAttribType(i);
			pAttrib->dwAttributeData	= pStatus[i];
			pAttrib++;
			bAppend = true;
			m_pInfo->dwAttributeNum++;
		}
	}

	if(!bAppend)
	{
		int nSize = m_unMsgSize + sizeof(UserAttribStruct);
		CHECKF(nSize < MAX_PACKETSIZE);
		m_unMsgSize		= nSize;
		pAttrib->ucAttributeType	= _USERATTRIB_KEEPEFFECT;
		pAttrib->dwAttributeData	= 0;
		m_pInfo->dwAttributeNum++;
	}

	return true;
}

BOOL CMsgUserAttrib::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_USERATTRIB != this->GetType())
		return false;

	return true;
}

void CMsgUserAttrib::Process(CGameSocket* pSocket)
{
	::LogSave("invalid msg CMsgUserAttrib.");
}