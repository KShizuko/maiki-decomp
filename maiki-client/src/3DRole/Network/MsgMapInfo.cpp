#include "MsgMapInfo.h"
#include "3DGameMap.h"
#include "Hero.h"
#include "PkGame.h"
#include "CastleManager.h"
#include "FeatureHub.h"

CMsgMapInfo::CMsgMapInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgMapInfo::~CMsgMapInfo()
{

}

BOOL CMsgMapInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_MAPINFO != this->GetType())
		return false;

	return true;
}

void CMsgMapInfo::Process(void* pInfo)
{
	g_objGameMap.SetID(m_pInfo->idMap);
	g_objGameMap.SetIDDoc(m_pInfo->idDoc);
	g_objGameMap.SetType(m_pInfo->dwType);
	if (g_objHero.m_bCanSetHelpTips)
		g_objHero.SetHelpTip();

	if (!g_objGameMap.IsMapTypeFlag400000())
	{
		::PostCmd(CMD_NORMAL + 1200);
		::PostCmd(CMD_NORMAL + 849);
	}
	else
	{
		CastleManagerQuery()->SetScaleFlag(true);
	}
	if (!(g_objGameMap.GetType() & 0x80))
		::PostCmd(CMD_NORMAL + 880);

	FeatureHubQuery()->CheckMapDoc();

	if (g_objGameMap.IsMapDocChanged())
	{
		if (g_objHero.QueryPkGame()->IsActive())
			g_objHero.QueryPkGame()->ChangeField();
		::PostCmd(CMD_NORMAL + 455);
	}
}
