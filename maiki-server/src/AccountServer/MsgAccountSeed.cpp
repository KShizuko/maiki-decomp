#include <assert.h>
#include <stdlib.h>
#include "MsgAccountSeed.h"

CMsgAccountSeed::CMsgAccountSeed()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgAccountSeed::~CMsgAccountSeed()
{

}

BOOL CMsgAccountSeed::Create(DWORD dwSeed)
{
	this->Init();

	m_pInfo->dwSeed		=dwSeed;

	m_pInfo->unMsgType	=_MSG_ACCOUNTSEED;
	m_pInfo->unMsgSize	=sizeof(MSG_Info);

	return true;
}

BOOL CMsgAccountSeed::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_ACCOUNTSEED != this->GetType())
		return false;

	return true;
}

void CMsgAccountSeed::MakeKey(DWORD dwSeed, unsigned char bufKey[ACCOUNTSEED_KEYSIZE])
{
	::srand(dwSeed);
	for(int i = 0; i < ACCOUNTSEED_KEYSIZE; i++)
		bufKey[i]	=(unsigned char)(::rand() & 0xFF);
}
