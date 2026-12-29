#include "AllMsg.h"
#include "basefunc.h"
#include "common.h"
#include "MapGroup.h"

CNetMsg::CNetMsg()
{
	Init();
}

CNetMsg::~CNetMsg()
{

}

void CNetMsg::Init()
{
	memset(m_bufMsg, 0L, sizeof(m_bufMsg));
	m_unMsgSize	=0;
	m_unMsgType	=_MSG_NONE;
}

BOOL CNetMsg::IsValid(void)
{
	if(_MSG_NONE == this->GetType())
		return false;

	return true;
}

BOOL CNetMsg::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}

void CNetMsg::Process(void *pInfo)
{
	char szMsg[1024];
	sprintf(szMsg, "Process Msg:%d, Size:%d", m_unMsgType, m_unMsgSize);
	::LogSave(szMsg);	
}

bool CNetMsg::SendMsg(CNetMsg* pMsg)
{
#ifdef _MYDEBUG
	::LogMsg("SendMsg:%d, size:%d", m_unMsgType, m_unMsgSize);

#endif
	if(!IsNpcMsg())
		return MapGroup(PID)->QueryIntraMsg()->SendClientMsg(m_idSocket, pMsg);
	else
		return MapGroup(PID)->QueryIntraMsg()->SendNpcMsg(m_idNpc, pMsg);
}

#pragma push_macro("new")
#undef	new
template<class T> inline void	ConstructMsg(void* pMemStack)	{ ::new(pMemStack) T; }
#pragma pop_macro("new")
CNetMsg* CNetMsg::CreateMsg(void* pMemStack, OBJID idMsg)
{
	CHECKF(pMemStack);

	switch(idMsg)
	{
	case _MSG_TALK:
		ConstructMsg<CMsgTalk>(pMemStack);
		break;
	case _MSG_MESSAGEBOARD:
		ConstructMsg<CMsgMessageBoard>(pMemStack);
		break;
	case _MSG_ACTION:
		ConstructMsg<CMsgAction>(pMemStack);
		break;
	case _MSG_ACTION2:
		ConstructMsg<CMsgAction2>(pMemStack);
		break;
	case _MSG_USERINFO:
		ConstructMsg<CMsgUserInfo>(pMemStack);
		break;
	case _MSG_PLAYER:
		ConstructMsg<CMsgPlayer>(pMemStack);
		break;
	case _MSG_TICK:
		ConstructMsg<CMsgTick>(pMemStack);
		break;
	case _MSG_ITEMINFO:
		ConstructMsg<CMsgItemInfo>(pMemStack);
		break;
	case _MSG_ITEM:
		ConstructMsg<CMsgItem>(pMemStack);
		break;
	case _MSG_FRIEND:
		ConstructMsg<CMsgFriend>(pMemStack);
		break;
	case _MSG_INTERACT:
		ConstructMsg<CMsgInteract>(pMemStack);
		break;
	case _MSG_USERATTRIB:
		ConstructMsg<CMsgUserAttrib>(pMemStack);
		break;
	case _MSG_NAME:
		ConstructMsg<CMsgName>(pMemStack);
		break;
	case _MSG_AINPCINFO:
		ConstructMsg<CMsgMonsterInfo>(pMemStack);
		break;
	case _MSG_WALKEX:
		ConstructMsg<CMsgWalkEx>(pMemStack);
		break;
	case _MSG_MAPITEM:
		ConstructMsg<CMsgMapItem>(pMemStack);
		break;
	case _MSG_TRADE:
		ConstructMsg<CMsgTrade>(pMemStack);
		break;
	case _MSG_NPC:
		ConstructMsg<CMsgNpc>(pMemStack);
		break;
	case _MSG_NPCINFO:
		ConstructMsg<CMsgNpcInfo>(pMemStack);
		break;
	case _MSG_PACKAGE:
		ConstructMsg<CMsgPackage>(pMemStack);
		break;
	case _MSG_DIALOG:
		ConstructMsg<CMsgDialog>(pMemStack);
		break;
	case _MSG_TEAM:
		ConstructMsg<CMsgTeam>(pMemStack);
		break;
	case _MSG_TEAMMEMBER:
		ConstructMsg<CMsgTeamMember>(pMemStack);
		break;
	case _MSG_MAGICINFO:
		ConstructMsg<CMsgMagicInfo>(pMemStack);
		break;
	case _MSG_FLUSHEXP:
		ConstructMsg<CMsgFlushExp>(pMemStack);
		break;
	case _MSG_WEAPONSKILL:
		ConstructMsg<CMsgWeaponSkill>(pMemStack);
		break;
	case _MSG_MAGICEFFECT:
		ConstructMsg<CMsgMagicEffect>(pMemStack);
		break;
	case _MSG_SYNATTRINFO:
		ConstructMsg<CMsgSynAttrInfo>(pMemStack);
		break;
	case _MSG_SYNDICATE:
		ConstructMsg<CMsgSyndicate>(pMemStack);
		break;
	case _MSG_FRIENDINFO:
		ConstructMsg<CMsgFriendInfo>(pMemStack);
		break;
	case _MSG_WEATHER:
		ConstructMsg<CMsgWeather>(pMemStack);
		break;
	case _MSG_ITEMINFOEX:
		ConstructMsg<CMsgItemInfoEx>(pMemStack);
		break;
	case _MSG_NPCINFOEX:
		ConstructMsg<CMsgNpcInfoEx>(pMemStack);
		break;
	case _MSG_MAPINFO:
		ConstructMsg<CMsgMapInfo>(pMemStack);
		break;
	case _MSG_SYNMEMBERINFO:
		ConstructMsg<CMsgSynMemberInfo>(pMemStack);
		break;
	case _MSG_DICE:
		ConstructMsg<CMsgBODice>(pMemStack);
		break;
	case _MSG_PETINFO:
		ConstructMsg<CMsgCallPetInfo>(pMemStack);
		break;
	case _MSG_DATAARRAY:
		ConstructMsg<CMsgDataArray>(pMemStack);
		break;
	case _MSG_SYNINFO:
		ConstructMsg<CMsgSynInfo>(pMemStack);
		break;
	case _MSG_EUDEMONATTRIB:
		ConstructMsg<CMsgEudemonAttrib>(pMemStack);
		break;
	case _MSG_SCHOOLMEMBER:
		ConstructMsg<CMsgSchoolMember>(pMemStack);
		break;
	case _MSG_PLAYERTASK:
		ConstructMsg<CMsgPlayerTask>(pMemStack);
		break;
	case _MSG_ANNOUNCE_INFO:
		ConstructMsg<CMsgAnnounceInfo>(pMemStack);
		break;
	case _MSG_ANNOUNCE_LIST:
		ConstructMsg<CMsgAnnounceList>(pMemStack);
		break;
	case _MSG_AUCTION:
		ConstructMsg<CMsgAuction>(pMemStack);
		break;
	case _MSG_ITEMATTRIB:
		ConstructMsg<CMsgItemAttrib>(pMemStack);
		break;
	case _MSG_EUDEMONINFO:
		ConstructMsg<CMsgEudemonInfo>(pMemStack);
		break;
	case _MSG_EUDPACKAGE:
		ConstructMsg<CMsgEudPackage>(pMemStack);
		break;
	case _MSG_FREEUNIONMAGICINFO:
		ConstructMsg<CMsgFreeUnionMagicInfo>(pMemStack);
		break;
	case _MSG_TASKLOG:
		ConstructMsg<CMsgTaskLog>(pMemStack);
		break;
	case _MSG_TEAMXP:
		ConstructMsg<CMsgTeamXP>(pMemStack);
		break;
	case _MSG_SERVERINFO:
		ConstructMsg<CMsgServerInfo>(pMemStack);
		break;
	case _MSG_TEAMEX:
		ConstructMsg<CMsgTeamEx>(pMemStack);
		break;
	case _MSG_NPCMERCENARYMISSION:
		ConstructMsg<CMsgNpcMercenaryMission>(pMemStack);
		break;
	case _MSG_TRAPKILL:
		ConstructMsg<CMsgTrapKill>(pMemStack);
		break;
	case _MSG_PELT:
		ConstructMsg<CMsgPelt>(pMemStack);
		break;
	case _MSG_STATISTICEVENT:
		ConstructMsg<CMsgStatisticEvent>(pMemStack);
		break;
	case _MSG_BOUT:
		ConstructMsg<CMsgBout>(pMemStack);
		break;
	case _MSG_PKGAME:
		ConstructMsg<CMsgPKGame>(pMemStack);
		break;
	case _MSG_FAMILY:
		ConstructMsg<CMsgFamily>(pMemStack);
		break;
	case _MSG_FAMILYINFO:
		ConstructMsg<CMsgFamilyInfo>(pMemStack);
		break;
	case _MSG_FAMILYATTRINFO:
		ConstructMsg<CMsgFamilyAttrInfo>(pMemStack);
		break;
	case _MSG_FAMILYMEMBERINFO:
		ConstructMsg<CMsgFamilyMemberInfo>(pMemStack);
		break;
	case _MSG_SYNPROFFERATTRIB:
		ConstructMsg<CMsgSynProfferAttrib>(pMemStack);
		break;
	case _MSG_SYNTOTEMLIST:
		ConstructMsg<CMsgSynTotemList>(pMemStack);
		break;
	case _MSG_QUIZ:
		ConstructMsg<CMsgQuiz>(pMemStack);
		break;
	case _MSG_TOTEMPREVIEW:
		ConstructMsg<CMsgTotemPreview>(pMemStack);
		break;
	case _MSG_PARTNER:
		ConstructMsg<CMsgPartner>(pMemStack);
		break;
	case _MSG_DONATIONSORTLIST:
		ConstructMsg<CMsgDonationSortList>(pMemStack);
		break;
	case _MSG_BATTLELEVATTRIB:
		ConstructMsg<CMsgBattleLevAttrib>(pMemStack);
		break;
	case _MSG_BOOTHOWNERINFO:
		ConstructMsg<CMsgBoothOwnerInfo>(pMemStack);
		break;
	case _MSG_SYNWAR:
		ConstructMsg<CMsgSynWar>(pMemStack);
		break;
	case _MSG_CASTLEBUILD:
		ConstructMsg<CMsgCastleBuild>(pMemStack);
		break;
	case _MSG_CASTLEITEM:
		ConstructMsg<CMsgCastleItem>(pMemStack);
		break;
	case _MSG_CASTLELANDINFO:
		ConstructMsg<CMsgCastleLandInfo>(pMemStack);
		break;
	case _MSG_POS:
		ConstructMsg<CMsgPos>(pMemStack);
		break;
	case _MSG_DATAINFO:
		ConstructMsg<CMsgDataInfo>(pMemStack);
		break;
	case _MSG_CONTACTPERSON:
		ConstructMsg<CMsgContactPerson>(pMemStack);
		break;
	case _MSG_CONTACTINFO:
		ConstructMsg<CMsgContactInfo>(pMemStack);
		break;
	case _MSG_OFFICIALEUD:
		ConstructMsg<CMsgOfficialEud>(pMemStack);
		break;
	case _MSG_QUERYINFO:
		ConstructMsg<CMsgQueryInfo>(pMemStack);
		break;
	case _MSG_VIRTUALTIME:
		ConstructMsg<CMsgVirtualTime>(pMemStack);
		break;
	case _MSG_NPCADVERT:
		ConstructMsg<CMsgNpcAdvert>(pMemStack);
		break;
	case _MSG_PKITEM:
		ConstructMsg<CMsgPKItem>(pMemStack);
		break;
	default:
		return NULL;
	}
	return (CNetMsg*)pMemStack;
}

bool CNetMsg::MakeClientMsg(PROCESS_ID idProcess, SOCKET_ID idSocket, OBJID idMsg, const char* pbufMsg, DWORD dwMsgSize, int nTrans)
{
	if(idMsg == _MSG_NONE || !pbufMsg || (int)dwMsgSize > GetMaxSize())
		return false;

	m_unMsgType		= idMsg;
	m_idProcess		= idProcess;
	m_nTransData	= nTrans;
	m_idSocket		= idSocket;
	m_idNpc			= ID_NONE;
	m_unMsgSize		= dwMsgSize;

	return this->Create((char*)pbufMsg, dwMsgSize) != 0;
}

bool CNetMsg::MakeNpcMsg(PROCESS_ID idProcess, OBJID idNpc, OBJID idMsg, const char* pbufMsg, DWORD dwMsgSize, int nTrans)
{
	if(idMsg == _MSG_NONE || !pbufMsg || (int)dwMsgSize > GetMaxSize())
		return false;

	m_unMsgType		= idMsg;
	m_idProcess		= idProcess;
	m_nTransData	= nTrans;
	m_idSocket		= SOCKET_NONE;
	m_idNpc			= idNpc;
	m_unMsgSize		= dwMsgSize;

	return this->Create((char*)pbufMsg, dwMsgSize) != 0;
}

CNetMsg* CNetMsg::CreateClientMsg(PROCESS_ID idProcess, SOCKET_ID idSocket, OBJID idMsg,
										const char* pbufMsg, DWORD dwMsgSize, int nTrans)
{
	if(idMsg == _MSG_NONE || !pbufMsg || (int)dwMsgSize > GetMaxSize())
		return NULL;

	CNetMsg* pMsg = CreateMsg(idMsg, pbufMsg, dwMsgSize);
	if(!pMsg)
		return NULL;

	pMsg->m_idProcess	= idProcess;
	pMsg->m_idSocket	= idSocket;
	pMsg->m_idNpc		= ID_NONE;
	pMsg->m_unMsgType	= idMsg;
	pMsg->m_unMsgSize	= dwMsgSize;
	pMsg->m_nTransData	= nTrans;

	if(!pMsg->CNetMsg::Create((char*)pbufMsg, dwMsgSize))
	{
		SAFE_DELETE(pMsg);
		return NULL;
	}
	else
	{
	#ifdef _MYDEBUG
		::LogMsg("\n--Receive Msg:%u, Size:%u", pMsg->GetType(), pMsg->GetSize());
	#endif
		return pMsg;
	}
}

CNetMsg* CNetMsg::CreateMsg(OBJID idMsg, const char* pbufMsg, DWORD dwMsgSize)
{
	CNetMsg* pMsg	=NULL;
	switch(idMsg)
	{
	case _MSG_TALK:
		pMsg	=new CMsgTalk;
		break;
	case _MSG_MESSAGEBOARD:
		pMsg	=new CMsgMessageBoard;
		break;
	case _MSG_ACTION:
		pMsg	=new CMsgAction;
		break;
	case _MSG_USERINFO:
		pMsg	=new CMsgUserInfo;
		break;
	case _MSG_PLAYER:
		pMsg	=new CMsgPlayer;
		break;
	case _MSG_TICK:
		pMsg	=new CMsgTick;
		break;
	case _MSG_ITEMINFO:
		pMsg	=new CMsgItemInfo;
		break;
	case _MSG_ITEM:
		pMsg	=new CMsgItem;
		break;
	case _MSG_FRIEND:
		pMsg	=new CMsgFriend;
		break;
	case _MSG_INTERACT:
		pMsg	=new CMsgInteract;
		break;
	case _MSG_USERATTRIB:
		pMsg	=new CMsgUserAttrib;
		break;
	case _MSG_NAME:
		pMsg	=new CMsgName;
		break;
	case _MSG_AINPCINFO:
		pMsg	=new CMsgMonsterInfo;
		break;
	case _MSG_NPCSERVER3:
		pMsg	=new CMsgBeauty;
		break;
	case _MSG_WALKEX:
		pMsg	=new CMsgWalkEx;
		break;
	case _MSG_MAPITEM:
		pMsg	=new CMsgMapItem;
		break;
	case _MSG_TRADE:
		pMsg	=new CMsgTrade;
		break;
	case _MSG_NPC:
		pMsg	= new CMsgNpc;
		break;
	case _MSG_NPCINFO:
		pMsg	= new CMsgNpcInfo;
		break;
	case _MSG_PACKAGE:
		pMsg	= new CMsgPackage;
		break;
	case _MSG_DIALOG:
		pMsg	= new CMsgDialog;
		break;
	case _MSG_TEAM:
		pMsg	= new CMsgTeam;
		break;
	case _MSG_TEAMMEMBER:
		pMsg	= new CMsgTeamMember;
		break;
	case _MSG_MAGICINFO:
		pMsg	= new CMsgMagicInfo;
		break;
	case _MSG_FLUSHEXP:
		pMsg	= new CMsgFlushExp;
		break;
	case _MSG_WEAPONSKILL:
		pMsg	= new CMsgWeaponSkill;
		break;
	case _MSG_MAGICEFFECT:
		pMsg	= new CMsgMagicEffect;
		break;
	case _MSG_SYNATTRINFO:
		pMsg	= new CMsgSynAttrInfo;
		break;
	case _MSG_SYNDICATE:
		pMsg	= new CMsgSyndicate;
		break;
	case _MSG_FRIENDINFO:
		pMsg	= new CMsgFriendInfo;
		break;
	case _MSG_WEATHER:
		pMsg	= new CMsgWeather;
		break;
	case _MSG_ITEMINFOEX:
		pMsg	= new CMsgItemInfoEx;
		break;
	case _MSG_NPCINFOEX:
		pMsg	= new CMsgNpcInfoEx;
		break;
	case _MSG_MAPINFO:
		pMsg	= new CMsgMapInfo;
		break;
	case _MSG_SYNMEMBERINFO:
		pMsg	= new CMsgSynMemberInfo;
		break;
	case _MSG_DICE:
		pMsg	= new CMsgBODice;
		break;
	case _MSG_PETINFO:
		pMsg	= new CMsgCallPetInfo;
		break;
	case _MSG_DATAARRAY:
		pMsg	= new CMsgDataArray;
		break;
	case _MSG_SYNINFO:
		pMsg	= new CMsgSynInfo;
		break;
	case _MSG_EUDEMONATTRIB:
		pMsg	= new CMsgEudemonAttrib;
		break;
	case _MSG_SCHOOLMEMBER:
		pMsg	= new CMsgSchoolMember;
		break;
	case _MSG_PLAYERTASK:
		pMsg	= new CMsgPlayerTask;
		break;
	case _MSG_ANNOUNCE_INFO:
		pMsg	= new CMsgAnnounceInfo;
		break;
	case _MSG_ANNOUNCE_LIST:
		pMsg	= new CMsgAnnounceList;
		break;
	case _MSG_AUCTION:
		pMsg	= new CMsgAuction;
		break;
	case _MSG_ITEMATTRIB:
		pMsg	= new CMsgItemAttrib;
		break;
	case _MSG_EUDEMONINFO:
		pMsg	= new CMsgEudemonInfo;
		break;
	case _MSG_EUDPACKAGE:
		pMsg	= new CMsgEudPackage;
		break;
	case _MSG_FREEUNIONMAGICINFO:
		pMsg	= new CMsgFreeUnionMagicInfo;
		break;
	case _MSG_TASKLOG:
		pMsg	= new CMsgTaskLog;
		break;
	case _MSG_TEAMXP:
		pMsg	= new CMsgTeamXP;
		break;
	case _MSG_SERVERINFO:
		pMsg	= new CMsgServerInfo;
		break;
	case _MSG_TEAMEX:
		pMsg	= new CMsgTeamEx;
		break;
	case _MSG_NPCMERCENARYMISSION:
		pMsg	= new CMsgNpcMercenaryMission;
		break;
	case _MSG_TRAPKILL:
		pMsg	= new CMsgTrapKill;
		break;
	case _MSG_PELT:
		pMsg	= new CMsgPelt;
		break;
	case _MSG_STATISTICEVENT:
		pMsg	= new CMsgStatisticEvent;
		break;
	case _MSG_BOUT:
		pMsg	= new CMsgBout;
		break;
	case _MSG_PKGAME:
		pMsg	= new CMsgPKGame;
		break;
	case _MSG_FAMILY:
		pMsg	= new CMsgFamily;
		break;
	case _MSG_FAMILYINFO:
		pMsg	= new CMsgFamilyInfo;
		break;
	case _MSG_FAMILYATTRINFO:
		pMsg	= new CMsgFamilyAttrInfo;
		break;
	case _MSG_FAMILYMEMBERINFO:
		pMsg	= new CMsgFamilyMemberInfo;
		break;
	case _MSG_SYNPROFFERATTRIB:
		pMsg	= new CMsgSynProfferAttrib;
		break;
	case _MSG_QUIZ:
		pMsg	= new CMsgQuiz;
		break;
	case _MSG_SYNWAR:
		pMsg	= new CMsgSynWar;
		break;
	case _MSG_CASTLEBUILD:
		pMsg	= new CMsgCastleBuild;
		break;
	case _MSG_CASTLEITEM:
		pMsg	= new CMsgCastleItem;
		break;
	case _MSG_CASTLELANDINFO:
		pMsg	= new CMsgCastleLandInfo;
		break;
	case _MSG_ACTION2:
		pMsg	= new CMsgAction2;
		break;
	case _MSG_POS:
		pMsg	= new CMsgPos;
		break;
	case _MSG_DATAINFO:
		pMsg	= new CMsgDataInfo;
		break;
	case _MSG_CONTACTPERSON:
		pMsg	= new CMsgContactPerson;
		break;
	case _MSG_CONTACTINFO:
		pMsg	= new CMsgContactInfo;
		break;
	case _MSG_OFFICIALEUD:
		pMsg	= new CMsgOfficialEud;
		break;
	case _MSG_QUERYINFO:
		pMsg	= new CMsgQueryInfo;
		break;
	case _MSG_VIRTUALTIME:
		pMsg	= new CMsgVirtualTime;
		break;
	case _MSG_NPCADVERT:
		pMsg	= new CMsgNpcAdvert;
		break;
	case _MSG_PKITEM:
		pMsg	= new CMsgPKItem;
		break;

	default:
		break;
	}
	return pMsg;
}
