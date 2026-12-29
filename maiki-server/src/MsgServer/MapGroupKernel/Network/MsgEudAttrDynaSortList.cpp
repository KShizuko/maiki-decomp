#include "AllMsg.h"
#include "MsgEudAttrDynaSortList.h"
CMsgEudAttrDynaSortList::CMsgEudAttrDynaSortList()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgEudAttrDynaSortList::~CMsgEudAttrDynaSortList()
{
}
BOOL CMsgEudAttrDynaSortList::Create(char* pbufMsg, DWORD dwMsgSize)
{
	ASSERT(!"CMsgEudAttrDynaSortList::Create");
	return false;
}
bool CMsgEudAttrDynaSortList::Create(int nPgAmount, int nPageNo, int nPart21, int nSubType)
{
	this->Init();
	m_pInfo->usSubType	= nSubType;
	m_pInfo->nPageNo	= nPageNo;
	m_pInfo->nPgAmount	= nPgAmount;
	m_pInfo->usPart21		= nPart21;
	m_pInfo->sAmount	= 0;

	m_unMsgType	=_MSG_EUDATTRDYNASORTLIST;
	m_unMsgSize	=16;
	return true;
}
bool CMsgEudAttrDynaSortList::Append(const EUDATTR_SORT_INFO* pInfo)
{
	memcpy(&m_pInfo->setInfo[m_pInfo->sAmount], pInfo, sizeof(EUDATTR_SORT_INFO));
	m_pInfo->sAmount++;
	m_unMsgSize	+= sizeof(EUDATTR_SORT_INFO);
	CHECKF(m_unMsgSize <= _MAX_MSGSIZE);
	return true;
}
void CMsgEudAttrDynaSortList::Process(void* pInfo)
{
	ASSERT(!"CMsgEudAttrDynaSortList::Process");
}
