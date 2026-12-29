#include "TalentSub.h"
#include "MapGroup.h"
#include "User.h"
#include "Eudemon.h"
#include "MapManager.h"
#include "MapItem.h"
#include "MagicFieldMgr.h"
#include "MsgDataArray.h"
CTalentSub::CTalentSub()
{
	m_pUser = NULL;	m_pEudemon = NULL;	m_idProcess = ID_NONE;	m_pData = NULL;	m_idTalent = ID_NONE;	m_nState = TALENTSUB_STATE_NONE;	m_dwData1 = 0;	m_dwData2 = 0;	m_dwData3 = 0;
}
bool CTalentSub::Create(PROCESS_ID idProcess, CUser* pUser, CEudemon* pEudemon, CTalentTypeData* pData, OBJID idTalent)
{
	CHECKF(pUser);
	CHECKF(pEudemon);
	CHECKF(pData);

	m_pData		= pData;
	m_pEudemon	= pEudemon;
	m_pUser		= pUser;
	m_idTalent	= idTalent;
	m_idProcess	= idProcess;
	return true;
}

bool CTalentSub::Use(DWORD dwData1, DWORD dwData2, DWORD dwData3)
{
	if(!m_pData)
		return false;

	if(m_nState != TALENTSUB_STATE_NONE)
	{
		m_pUser->SendSysMsg("Unable to use this talent for now.");
		return false;
	}

	m_dwData1	= dwData1;
	m_dwData2	= dwData2;
	m_dwData3	= dwData3;

	if(m_pData->GetInt(TALENTTYPEDATA_INTONE_SPEED) > 0
		|| m_pData->GetInt(TALENTTYPEDATA_APPLY_MS) > 0
		|| m_pData->GetInt(TALENTTYPEDATA_DELAY_MS) > 0)
	{
		m_tIntone.Clear();
		m_nState = TALENTSUB_STATE_INTONE;
		m_tIntone.Startup(m_pData->GetInt(TALENTTYPEDATA_INTONE_SPEED));
		return true;
	}

	return Process();
}

bool CTalentSub::Process()
{
	if(!m_pData)
		return false;

	switch(m_pData->GetInt(TALENTTYPEDATA_SORT))
	{
	case	TALENTSUB_SORT_TELEPORT:
		return ProcessTeleport();
	case	TALENTSUB_SORT_JUMP:
		return ProcessJump();
	case	TALENTSUB_SORT_RETURNCITY:
		return ProcessReturnCity();
	case	TALENTSUB_SORT_PICKMAPITEM:
		return ProcessPickMapItem();
	case	TALENTSUB_SORT_IDENTITEM:
		return ProcessIdentItem();
	case	TALENTSUB_SORT_REPAIRITEM:
		return ProcessRepairItem();
	case	201:	case	202:	case	203:	case	204:	case	205:
		return ProcessBattleLevMgcField();
	}
	return false;
}

bool CTalentSub::ProcessTeleport()
{
	if(!m_pUser || !m_pEudemon || !m_pData)
		return false;

	int nPercent	= m_pData->GetInt(TALENTTYPEDATA_PERCENT);
	int nDelay		= m_pData->GetInt(TALENTTYPEDATA_DELAY_MS);
	int nCost		= m_pData->GetInt(TALENTTYPEDATA_COST);

	if(!m_pEudemon->IsPart12() && !m_pEudemon->IsShowAsOwner())
	{
		m_pUser->SendSysMsg("The eudemon is not summoned. Unable to use the talent.");
		return false;
	}
	if(!m_pEudemon->IsAlive())
	{
		m_pUser->SendSysMsg("The eudemon is dead. Unable to use the talent.");
		return false;
	}
	if(m_pUser->GetMoney() < (DWORD)nCost)
	{
		m_pUser->SendSysMsg("You don't have enough gold. Unable to use this talent.");
		return false;
	}

	m_pUser->SpendMoney(nCost, true);
	if(::RandGet(TALENTSUB_RATE_BASE) >= TALENTSUB_RATE_BASE - nPercent
		&& m_pUser->FlyToRandomPos())
	{
		m_pUser->SendSysMsg("The Teleport talent succeeded.");
		CMsgDataArray msg;
		long setLong[4];
		setLong[0]	= m_pEudemon->GetItemID();
		setLong[1]	= m_pUser->GetID();
		setLong[2]	= m_idTalent;
		setLong[3]	= 1;
		IF_OK(msg.Create(_DATAARRAY_EUDEMON_TALENT, 4, setLong))
			m_pUser->SendMsg(&msg);
		return true;
	}

	m_pUser->SendSysMsg("The Teleport talent failed.");
	return false;
}

bool CTalentSub::ProcessJump()
{
	if(!m_pUser || !m_pEudemon || !m_pData)
		return false;

	int nPercent	= m_pData->GetInt(TALENTTYPEDATA_PERCENT);
	int nDelay		= m_pData->GetInt(TALENTTYPEDATA_DELAY_MS);
	int nCost		= m_pData->GetInt(TALENTTYPEDATA_COST);
	int nRangeX		= m_pData->GetInt(TALENTTYPEDATA_DATA1);
	int nRangeY		= m_pData->GetInt(TALENTTYPEDATA_DATA2);

	if(!m_pEudemon->IsPart12() && !m_pEudemon->IsShowAsOwner())
	{
		m_pUser->SendSysMsg("The eudemon is not summoned. Unable to use the talent.");
		return false;
	}
	if(!m_pEudemon->IsAlive())
	{
		m_pUser->SendSysMsg("The eudemon is dead. Unable to use the talent.");
		return false;
	}
	if(m_pUser->GetMoney() < (DWORD)nCost)
	{
		m_pUser->SendSysMsg("You don't have enough gold. Unable to use this talent.");
		return false;
	}

	m_pUser->SpendMoney(nCost, true);
	if(::RandGet(TALENTSUB_RATE_BASE) >= TALENTSUB_RATE_BASE - nPercent
		&& m_pUser->JumpPosRand(m_pUser->GetPosX(), m_pUser->GetPosY(), nRangeX, nRangeY, true))
	{
		m_pUser->SendSysMsg("The Short Teleport talent succeeded.");
		CMsgDataArray msg;
		long setLong[4];
		setLong[0]	= m_pEudemon->GetItemID();
		setLong[1]	= m_pUser->GetID();
		setLong[2]	= m_idTalent;
		setLong[3]	= 1;
		IF_OK(msg.Create(_DATAARRAY_EUDEMON_TALENT, 4, setLong))
			m_pUser->SendMsg(&msg);
		return true;
	}

	m_pUser->SendSysMsg("The Short Teleport talent failed.");
	return false;
}

bool CTalentSub::ProcessReturnCity()
{
	if(!m_pUser || !m_pEudemon || !m_pData)
		return false;

	int nPercent	= m_pData->GetInt(TALENTTYPEDATA_PERCENT);
	int nDelay		= m_pData->GetInt(TALENTTYPEDATA_DELAY_MS);
	int nCost		= m_pData->GetInt(TALENTTYPEDATA_COST);

	if(!m_pEudemon->IsPart12() && !m_pEudemon->IsShowAsOwner())
	{
		m_pUser->SendSysMsg("The eudemon is not summoned. Unable to use the talent.");
		return false;
	}
	if(!m_pEudemon->IsAlive())
	{
		m_pUser->SendSysMsg("The eudemon is dead. Unable to use the talent.");
		return false;
	}
	if(m_pUser->GetMoney() < (DWORD)nCost)
	{
		m_pUser->SendSysMsg("You don't have enough gold. Unable to use this talent.");
		return false;
	}

	m_pUser->SpendMoney(nCost, true);
	if(::RandGet(TALENTSUB_RATE_BASE) >= TALENTSUB_RATE_BASE - nPercent
		&& m_pUser->FlyToMainMap())
	{
		m_pUser->SendSysMsg("The Town Portal talent succeeded.");
		CMsgDataArray msg;
		long setLong[4];
		setLong[0]	= m_pEudemon->GetItemID();
		setLong[1]	= m_pUser->GetID();
		setLong[2]	= m_idTalent;
		setLong[3]	= 1;
		IF_OK(msg.Create(_DATAARRAY_EUDEMON_TALENT, 4, setLong))
			m_pUser->SendMsg(&msg);
		return true;
	}

	m_pUser->SendSysMsg("The Town Portal talent failed.");
	return false;
}

bool CTalentSub::ProcessPickMapItem()
{
	if(!m_pUser || !m_pEudemon)
		return false;
	if(!m_pEudemon->IsAlive())
		return false;
	if(m_pEudemon->IsPart12())
		return false;

	CMapItem* pMapItem = MapManager()->QueryMapItem(m_dwData1);
	if(!pMapItem)
		return false;
	if(m_pUser->GetDistance(pMapItem->GetPosX(), pMapItem->GetPosY()) > TALENTSUB_PICK_DISTANCE)
		return false;
	if(pMapItem->GetPosX() != m_pEudemon->GetPosX())
		return false;
	if(pMapItem->GetPosY() != m_pEudemon->GetPosY())
		return false;
	return true;
}

bool CTalentSub::ProcessBattleLevMgcField()
{
	if(!m_pUser || !m_pEudemon || !m_pData)
		return false;

	if(!m_pEudemon->IsPart12() && !m_pEudemon->IsShowAsOwner())
	{
		m_pUser->SendSysMsg("The eudemon is not summoned. Unable to use the talent.");
		return false;
	}
	if(!m_pEudemon->IsAlive())
	{
		m_pUser->SendSysMsg("The eudemon is dead. Unable to use the talent.");
		return false;
	}

	OBJID	idType	= m_pData->GetID();
	int		nSort	= m_pData->GetInt(TALENTTYPEDATA_SORT);
	int		nSecs	= m_pData->GetInt(TALENTTYPEDATA_ACTIVE_TIMES);
	int		nPower	= m_pData->GetInt(TALENTTYPEDATA_POWER);
	int		nPosX	= m_pUser->GetPosX();
	int		nPosY	= m_pUser->GetPosY();
	bool	bRet	= false;
	DEBUG_TRY
		return MgcFieldMgr()->AddField(m_pUser->GetID(), (USHORT)nSort, (USHORT)idType, nSecs, nPosX, nPosY, nPower);
	DEBUG_CATCH("CTalentSub::ProcessBattleLevMgcField()")
	return bRet;
}

bool CTalentSub::ProcessIdentItem()
{
	if(!m_pUser || !m_pEudemon || !m_pData)
		return false;

	int nPercent	= m_pData->GetInt(TALENTTYPEDATA_PERCENT);
	int nCost		= m_pData->GetInt(TALENTTYPEDATA_COST);

	if(!m_pEudemon->IsPart12() && !m_pEudemon->IsShowAsOwner())	{ m_pUser->SendSysMsg("The eudemon is not summoned. Unable to use the talent.");	return false; }
	if(!m_pEudemon->IsAlive())	{ m_pUser->SendSysMsg("The eudemon is dead. Unable to use the talent.");	return false; }
	if(m_pUser->GetMoney() < (DWORD)nCost)	{ m_pUser->SendSysMsg("You don't have enough gold. Unable to use this talent.");	return false; }

	m_pUser->SpendMoney(nCost, true);
	if(::RandGet(TALENTSUB_RATE_BASE) < TALENTSUB_RATE_BASE - nPercent)
	{
		m_pUser->SendSysMsg("Sorry, the skill failed.");
		return false;
	}
	if(!m_pUser->IdentItem(m_dwData1, true, 0))
		return false;

	CMsgDataArray msg;
	long setLong[4];
	setLong[0]	= m_pEudemon->GetItemID();
	setLong[1]	= m_pUser->GetID();
	setLong[2]	= m_idTalent;
	setLong[3]	= 1;
	IF_OK(msg.Create(_DATAARRAY_EUDEMON_TALENT, 4, setLong))
		m_pUser->SendMsg(&msg);
	return true;
}

bool CTalentSub::ProcessRepairItem()
{
	if(!m_pUser || !m_pEudemon || !m_pData)
		return false;

	int nPercent	= m_pData->GetInt(TALENTTYPEDATA_PERCENT);
	int nCost		= m_pData->GetInt(TALENTTYPEDATA_COST);

	if(!m_pEudemon->IsPart12() && !m_pEudemon->IsShowAsOwner())
	{
		m_pUser->SendSysMsg("The eudemon is not summoned. Unable to use the talent.");
		return false;
	}
	if(!m_pEudemon->IsAlive())
	{
		m_pUser->SendSysMsg("The eudemon is dead. Unable to use the talent.");
		return false;
	}
	if(m_pUser->GetMoney() < (DWORD)nCost)
	{
		m_pUser->SendSysMsg("You don't have enough gold. Unable to use this talent.");
		return false;
	}

	m_pUser->SpendMoney(nCost, true);
	if(::RandGet(TALENTSUB_RATE_BASE) < TALENTSUB_RATE_BASE - nPercent)
	{
		m_pUser->SendSysMsg("Sorry, the skill failed.");
		return false;
	}
	if(!m_pUser->RepairItem(m_dwData1, m_dwData2, ID_NONE, true))
		return false;

	CMsgDataArray msg;
	long setLong[4];
	setLong[0]	= m_pEudemon->GetItemID();
	setLong[1]	= m_pUser->GetID();
	setLong[2]	= m_idTalent;
	setLong[3]	= 1;
	IF_OK(msg.Create(_DATAARRAY_EUDEMON_TALENT, 4, setLong))
		m_pUser->SendMsg(&msg);
	return true;
}

void CTalentSub::OnTimer(DWORD dwTimeNow)
{
	if(!m_pData)
		return;

	switch(m_nState)
	{
	case	TALENTSUB_STATE_INTONE:
		if(!m_tIntone.IsActive() || m_tIntone.TimeOver())
		{
			m_tApply.Clear();
			if(!Process())
			{
				OBJID idEudemon = ID_NONE;
				if(m_pEudemon)
					idEudemon = m_pEudemon->GetItemID();
				if(m_pUser)
				{
					CMsgDataArray msg;
					long setLong[4];
					setLong[0]	= idEudemon;
					setLong[1]	= m_pUser->GetID();
					setLong[2]	= m_idTalent;
					setLong[3]	= 0;
					IF_OK(msg.Create(_DATAARRAY_EUDEMON_TALENT, 4, setLong))
						m_pUser->SendMsg(&msg);
				}
				m_nState = TALENTSUB_STATE_DELAY;
				m_tDelay.Clear();
				m_tDelay.Startup(m_pData->GetInt(TALENTTYPEDATA_DELAY_MS));
			}
			m_nState = TALENTSUB_STATE_APPLY;
			m_tApply.Startup(m_pData->GetInt(TALENTTYPEDATA_APPLY_MS));
		}
		break;
	case	TALENTSUB_STATE_APPLY:
		if(!m_tApply.IsActive() || m_tApply.TimeOver())
		{
			m_nState = TALENTSUB_STATE_DELAY;
			m_tDelay.Clear();
			m_tDelay.Startup(m_pData->GetInt(TALENTTYPEDATA_DELAY_MS));
		}
		break;
	case	TALENTSUB_STATE_DELAY:
		if(!m_tDelay.IsActive() || m_tDelay.TimeOver())
			m_nState = TALENTSUB_STATE_NONE;
		break;
	}
}
