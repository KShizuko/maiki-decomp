#include "AllMsg.h"
#include "GamePlayerSet.h"
#include "Hero.h"
#include "MsgUserInfo.h"
#include "GameMsg.h"
#include "BitIdSet.h"
#include "FeatureHub.h"
#include "../Chat/IChatInfoManager.h"
CMsgUserInfo::CMsgUserInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;

	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgUserInfo::~CMsgUserInfo()
{

}

BOOL CMsgUserInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_USERINFO != this->GetType())
		return false;

	return true;
}

void CMsgUserInfo::Process(void *pInfo)
{
#ifdef _MSGDEBUG
	::LogMsg("Process CMsgUserInfo, id:%u", m_pInfo->id);
#endif
	char szName[_MAX_NAMESIZE]		="";
	char szMate[_MAX_NAMESIZE]		="";

	m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
	m_StrPacker.GetString(1, szMate, _MAX_NAMESIZE);

	g_objHero.SetName(szName);
	g_objHero.SetMate(szMate);

	g_objHero.SetID(m_pInfo->id);

	g_objHero.SetData(CPlayer::_PLAYER_LIFE, m_pInfo->usLife);
	g_objHero.SetMaxLife(m_pInfo->usMaxLife);
	g_objHero.SetData(CPlayer::_PLAYER_MANA, m_pInfo->usMana);
	g_objHero.SetData(3, m_pInfo->dwData40);
	g_objHero.SetData(0x11, m_pInfo->dwData44);

	g_objHero.SetForce(m_pInfo->usForce);
	g_objHero.SetConstitution(m_pInfo->usConstitution);
	g_objHero.SetSpeedRate(m_pInfo->usSpeed);
	g_objHero.SetSpeed(m_pInfo->usDexterity);
	g_objHero.SetHealth(m_pInfo->usHealth);
	g_objHero.SetSoul(m_pInfo->usSoul);

	__int64 i64Exp = ((__int64)m_pInfo->dwExp[1] << 32) + m_pInfo->dwExp[0];
	g_objHero.SetExp(i64Exp);
	if (g_objHero.m_i64ExpCap != 0)
		g_objHero.m_nExpPercent = (int)((i64Exp - g_objHero.GetExpCapped())/100);

	g_objHero.SetMoney(m_pInfo->dwMoney);
	g_objHero.SetEmoney(m_pInfo->dwEmoney);
	g_objHero.m_dataData1958.SetValue(m_pInfo->dwData98);

	g_objHero.Create(m_pInfo->dwLookFace%1000);
	g_objHero.SetHead((m_pInfo->dwLookFace/10000)%1000);
	g_objHero.SetSex(m_pInfo->dwLookFace%10);
	g_objHero.Transform(m_pInfo->dwLookFace/10000000);

	g_objHero.SetHair(m_pInfo->usHair);

	g_objHero.SetAutoAllot((DWORD)m_pInfo->ucAutoAllot);

	g_objHero.SetLev(m_pInfo->ucLevel);
	g_objHero.SetProfession(m_pInfo->ucProfession);
	g_objHero.SetAddPoint(m_pInfo->usAdditionalPoint);

	g_objHero.m_dwNobility = (DWORD)m_pInfo->ucNobility;
	g_objHero.m_dwMetempsychosis = (DWORD)m_pInfo->ucMetempsychosis;

	g_objHero.SetPk(m_pInfo->sPk);
	g_objGameMsg.m_objChatLog.SearchFile();

	g_objHero.SetExploit(m_pInfo->dwExploit);
	g_objHero.m_dwData136C = m_pInfo->dwData50;
	g_objHero.SetMercenaryExp(m_pInfo->dwMercenaryExp);
	g_objHero.SetMercenaryLevel(m_pInfo->ucMercenaryLevel);

	g_objHero.SetTutorExp(m_pInfo->dwTutorExp);
	g_objHero.SetTutorLevel(m_pInfo->ucTutorLevel);

	g_objHero.SetDexterity(m_pInfo->usDexterity);
	g_objHero.SetPotential(m_pInfo->nPotential);
	g_objHero.SetDataA48(m_pInfo->usSpeed);

	g_objHero.m_dwMaxPetCall = m_pInfo->usMaxEudemon;
	g_objHero.m_dwData4CD4 = m_pInfo->ucData54;
	FeatureHubQuery()->SetData2F4(m_pInfo->dwData94);
	for (int i = 0; i < 5; i++)
		g_objBitIdSet.SetMask(m_pInfo->dwMask[i][0], m_pInfo->dwMask[i][1], i);
	g_objHero.GetData6298()->SetData(m_pInfo->dwData8C);
	g_objHero.m_dataData664C.SetValue(m_pInfo->dwData90);
	g_objHero.SetDataB4(m_pInfo->ucData5D);
	FeatureHubQuery()->SetData158(m_pInfo->usData60);
	ChaterInfoMgrQuery()->Init();
	g_objHero.Ping(true);
	CMsgAction msg;
	MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionEnterMap));
	msg.Send();
}
