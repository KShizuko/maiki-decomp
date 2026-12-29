#include "AllMsg.h"
#include "MsgFamilyAttrInfo.h"
CMsgFamilyAttrInfo::CMsgFamilyAttrInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgFamilyAttrInfo::~CMsgFamilyAttrInfo()
{
}
BOOL CMsgFamilyAttrInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_FAMILYATTRINFO != this->GetType())
		return false;

	return true;
}
bool CMsgFamilyAttrInfo::Create(const MK_FAMILYATTR_INFO* pInfo)
{
	this->Init();
	m_pInfo->usAction				= FAMILYATTRINFO_ATTR;
	m_pInfo->attr.idFamily			= pInfo->idFamily;
	::SafeCopy(m_pInfo->attr.szFamilyName, pInfo->szFamilyName, _MAX_NAMESIZE);
	m_pInfo->attr.usFamilyRank		= pInfo->usFamilyRank;
	::SafeCopy(m_pInfo->attr.szLeaderName, pInfo->szLeaderName, _MAX_NAMESIZE);
	m_pInfo->attr.dwMoneyHigh		= (DWORD)(pInfo->i64Money >> 32);
	m_pInfo->attr.dwMoneyLow		= (DWORD)pInfo->i64Money;
	m_pInfo->attr.nRepute			= pInfo->nRepute;
	m_pInfo->attr.nAmount			= pInfo->nAmount;
	m_pInfo->attr.idChallengeMap	= pInfo->idChallengeMap;
	m_pInfo->attr.idFamilyMap		= pInfo->idFamilyMap;
	m_pInfo->attr.nFightMapAttr		= pInfo->nFightMapAttr;
	m_pInfo->attr.nStarTower		= pInfo->nStarTower;
	m_pInfo->attr.usRank			= pInfo->usRank;
	m_pInfo->attr.nProffer			= pInfo->nProffer;

	m_unMsgType	=_MSG_FAMILYATTRINFO;
	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}
bool CMsgFamilyAttrInfo::Create(const MK_FAMILYATTR_BRIEF* pInfo)
{
	this->Init();
	m_pInfo->usAction	= FAMILYATTRINFO_BRIEF;
	memcpy(&m_pInfo->brief, pInfo, sizeof(MK_FAMILYATTR_BRIEF));

	m_unMsgType	=_MSG_FAMILYATTRINFO;
	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}
bool CMsgFamilyAttrInfo::Create(USHORT usAction, OBJID idFamily, int nAmount, const OBJID* pId)
{
	this->Init();
	m_pInfo->usAction		= usAction;
	m_pInfo->list.idFamily	= idFamily;
	for(int i = 0; i < nAmount; i++)
	{
		if(i >= 5)
			break;
		m_pInfo->list.setId[i]	= pId[i];
	}

	m_unMsgType	=_MSG_FAMILYATTRINFO;
	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}
void CMsgFamilyAttrInfo::Process(void* pInfo)
{
	ASSERT(!"CMsgFamilyAttrInfo::Process()");
}
