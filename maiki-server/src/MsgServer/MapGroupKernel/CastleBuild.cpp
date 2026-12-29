#include "CastleBuild.h"
#include "MapGroup.h"
#include <math.h>
#include "Castle.h"
#include "CastleMgr.h"
char	szBuildingTable[]	= "cq_building";
CCastleBuild::CCastleBuild()
{
	m_pData	= NULL;
}

CCastleBuild::~CCastleBuild()
{
	if(m_pData)
	{
		m_pData->Update();
		m_pData->Release();
	}
}

#include "CastleLevReq.h"
#include "CastleBuildType.h"
#include "User.h"
#include "Network/MsgUserAttrib.h"
#include "Network/MsgAction2.h"
#include "Network/MsgCastleAttrib.h"
#include "Network/MsgCastleBuild.h"
bool CCastleBuild::CreateByRes(IRecordset* pRes)
{
	CHECKF(!m_pData);
	CHECKF(pRes);

	m_pData	= CCastleBuildData::CreateNew();
	CHECKF(m_pData);

	IF_NOT(m_pData->Create(pRes))
		return false;

	return true;
}

bool CCastleBuild::CreateByCastleId(OBJID idCastle)
{
	CHECKF(!m_pData);

	m_pData	= CCastleBuildData::CreateNew();
	CHECKF(m_pData);

	IF_NOT(m_pData->Create(Database(), ID_NONE))
	{
		SAFE_RELEASE(m_pData);
		return false;
	}

	m_pData->SetInt(CASTLEBUILDDATA_CASTLEID, idCastle);
	IF_NOT(m_pData->InsertRecord())
	{
		SAFE_RELEASE(m_pData);
		return false;
	}
	return true;
}

void CCastleBuild::SetInt(int idx, int nData, bool bUpdate)
{
	CHECK(m_pData);

	m_pData->SetInt((CASTLEBUILDDATA)idx, nData);
	if(bUpdate)
		m_pData->Update();
}

bool CCastleBuild::HasBuild(OBJID idBuildType)
{
	CHECKF(m_pData);

	int nLev	= idBuildType % 10;
	int nDigit	= (idBuildType / 10) % 10;
	int nCol	= (idBuildType / 100) % 100;
	if(nCol < 0 || nCol > 21)
		return false;
	if(nDigit < 1 || nLev >= 9 || nLev < 1)
		return false;
	DWORD dwBuild = GetInt(CASTLEBUILDDATA_BUILD0 + nCol);
	if(dwBuild == 0)
		return false;
	if(nDigit != 1)
		dwBuild /= (int)pow(10.0, nDigit - 1);
	return (int)(dwBuild % 10) == nLev;
}

bool CCastleBuild::UpLevBuildByUser(CUser* pUser, OBJID idCurBuildType)
{
	CHECKF(pUser);
	CHECKF(m_pData);

	CCastle* pCastle = CastleMgr()->QueryCastle(m_pData->GetInt(CASTLEBUILDDATA_CASTLEID));
	if(!pCastle)
		return false;

	CCastleLevReqData* pLevReq = CastleLevReqSet()->QueryLevReq(pCastle->GetInt(CASTLEDATA_Level));
	if(!pLevReq)
	{
		::DataLogSave("Upgrading a castle: %s has no configuration for level [%d]", "cq_castle_lev_req", pCastle->GetInt(CASTLEDATA_Level));
		return false;
	}
	if(pCastle->GetInt(CASTLEDATA_BUILD_OPER_TIMES) >= pLevReq->GetInt(CASTLELEVREQDATA_BUILD_OPER_LIMIT))
		return false;

	OBJID idBuildType = idCurBuildType + 1;
	CBuildTypeData* pType = CastleBuildTypeSet()->QueryBuildType(idBuildType);
	if(!pType)
		return false;
	int nNewEffect = pType->GetInt(BUILDTYPEDATA_EFFECT);
	CBuildTypeData* pCurType = CastleBuildTypeSet()->QueryBuildType(idCurBuildType);
	if(!pCurType)
		return false;
	int nCurEffect = pCurType->GetInt(BUILDTYPEDATA_EFFECT);

	int nNeedLev = pType->GetInt(BUILDTYPEDATA_CASTLE_SUPPORT) % 100 / 10 + 1;
	if(pCastle->GetInt(CASTLEDATA_Level) < nNeedLev)
		return false;

	DWORD dwMoney	= pType->GetInt(BUILDTYPEDATA_MONEY);
	DWORD dwWood	= pType->GetInt(BUILDTYPEDATA_WOOD);
	DWORD dwStone	= pType->GetInt(BUILDTYPEDATA_STONE);
	DWORD dwEmoney	= pType->GetInt(BUILDTYPEDATA_EMONEY);
	OBJID idReqBuild = pType->GetInt(BUILDTYPEDATA_REQ_BUILD);
	if(idReqBuild != ID_NONE && !HasBuild(idReqBuild))
		return false;
	if(dwWood && pUser->GetWood() < dwWood)
		return false;
	if(dwStone && pUser->GetStone() < dwStone)
		return false;
	if(dwMoney && pUser->GetMoney() < dwMoney)
		return false;

	int nLev	= idCurBuildType % 10;
	int nDigit	= (idCurBuildType / 10) % 10;
	int nCol	= (idCurBuildType / 100) % 100;
	if(nCol < 0 || nCol > 21)
		return false;
	if(nDigit < 1 || nLev >= 9 || nLev < 1)
		return false;

	if(dwEmoney > 0)
	{
		CUser::PAY_INFO	payInfo;
		memset(&payInfo, 0, sizeof(payInfo));
		if(!pUser->CanPay(&payInfo, dwEmoney))
			return false;
		payInfo.idUser		= pUser->GetID();
		payInfo.idData		= idCurBuildType;
		payInfo.nCost		= dwEmoney;
		payInfo.nPart15		= 10;
		payInfo.nPart16		= 31;
		payInfo.idEudType	= idCurBuildType;
		if(!pUser->Pay(&payInfo))
			return false;
	}
	if(dwMoney && !pUser->SpendMoney(dwMoney, false))
		return false;
	if(dwWood && !pUser->SpendWood(dwWood, false))
		return false;
	if(dwStone && !pUser->SpendStone(dwStone, false))
		return false;

	CMsgUserAttrib	msgAttr;
	IF_OK(msgAttr.Create(pUser->GetID(), _USERATTRIB_MONEY, pUser->GetMoney()))
	{
		BOOL bAppend = msgAttr.Append(_USERATTRIB_EMONEY, pUser->GetEmoney());	bAppend &= msgAttr.Append(_USERATTRIB_WOOD, pUser->GetWood());	if(bAppend & msgAttr.Append(_USERATTRIB_STONE, pUser->GetStone()))
			pUser->SendMsg(&msgAttr);
	}

	double	dUnit	= pow(10.0, nDigit - 1);
	int		nNew	= (int)((nLev + 1) * dUnit);
	int		nOld	= (int)(nLev * dUnit);
	CASTLEBUILDDATA	idx	= (CASTLEBUILDDATA)(CASTLEBUILDDATA_BUILD0 + nCol);
	m_pData->SetInt(idx, m_pData->GetInt(idx) - nOld + nNew);
	m_pData->Update();

	int nCurType = pCurType->GetInt(BUILDTYPEDATA_TYPE);
	if(nCurType & 2)
		pCastle->SetInt(CASTLEDATA_HAPPINESS, pCastle->GetInt(CASTLEDATA_HAPPINESS) - nCurEffect, false);
	else if(nCurType & 4)
		pCastle->SetInt(CASTLEDATA_MAX_POPULATION, pCastle->GetInt(CASTLEDATA_MAX_POPULATION) - nCurEffect, false);
	else if(nCurType & 8)
		pCastle->SetInt(CASTLEDATA_MAX_FOOD, pCastle->GetInt(CASTLEDATA_MAX_FOOD) - nCurEffect, false);

	CMsgCastleAttrib	msgAttrib;
	msgAttrib.Create(pCastle->GetID());
	int nType = pType->GetInt(BUILDTYPEDATA_TYPE);
	if(nType & 2)
	{
		int nValue = pCastle->GetInt(CASTLEDATA_HAPPINESS) + nNewEffect;
		pCastle->SetInt(CASTLEDATA_HAPPINESS, nValue, false);
		msgAttrib.Append(1, nValue);
	}
	else if(nType & 4)
	{
		int nValue = pCastle->GetInt(CASTLEDATA_MAX_POPULATION) + nNewEffect;
		pCastle->SetInt(CASTLEDATA_MAX_POPULATION, nValue, false);
		msgAttrib.Append(4, nValue);
	}
	else if(nType & 8)
	{
		int nValue = pCastle->GetInt(CASTLEDATA_MAX_FOOD) + nNewEffect;
		pCastle->SetInt(CASTLEDATA_MAX_FOOD, nValue, false);
		msgAttrib.Append(3, nValue);
	}
	pUser->BroadcastMapMsg(&msgAttrib, true);
	CMsgAction2	msg;
	IF_OK(msg.Create(action2_CastleBuildUpLev, pUser->GetID(), 0, 0, 0, idBuildType, pCastle->GetID()))
		pUser->BroadcastMapMsg(&msg, true);

	int nTimes = pCastle->GetInt(CASTLEDATA_BUILD_OPER_TIMES) + 1;
	pCastle->SetInt(CASTLEDATA_BUILD_OPER_TIMES, nTimes, true);

	CMsgCastleAttrib	msgCastleAttr;
	IF_OK(msgCastleAttr.Create(pCastle->GetID()))
	{
		msgCastleAttr.Append(5, nTimes);
		pUser->SendMsg(&msgCastleAttr);
	}
	return true;
}

void CCastleBuild::SendInfo(CUser* pUser)
{
	CHECK(pUser);
	CMsgCastleBuild	msg;
	IF_OK(msg.Create(this))
		pUser->SendMsg(&msg);
}
void CCastleBuild::GetBuildTypes(std::vector<OBJID>* pSet)
{
	CHECK(m_pData);

	for(int i = CASTLEBUILDDATA_BUILD0; i <= CASTLEBUILDDATA_BUILD21; i++)
	{
		DWORD dwBuild = GetInt(i);
		if(dwBuild == 0)
			continue;

		for(int j = 1; j <= CASTLEBUILD_DIGITS; j++)
		{
			int nLev = dwBuild % 10;
			if(nLev >= 1)
				pSet->push_back(CASTLEBUILD_TYPE_BASE + (i - CASTLEBUILDDATA_BUILD0)*100 + j*10 + nLev);
			dwBuild /= 10;
			if(dwBuild == 0)
				break;
		}
	}
}

void CCastleBuild::InitBuilding(int nOldBuildingAmount, int nNewBuildingAmount)
{
	CHECK(m_pData);
	CHECK(nNewBuildingAmount > nOldBuildingAmount);

	int nAmount	= nNewBuildingAmount - nOldBuildingAmount;
	int nIdx	= nOldBuildingAmount / CASTLEBUILD_DIGITS + CASTLEBUILDDATA_BUILD0;
	if(nIdx > CASTLEBUILDDATA_BUILD21)
		return;

	int nPos	= nOldBuildingAmount % CASTLEBUILD_DIGITS + 1;
	DWORD dwBuild = GetInt(nIdx);
	int nDeadLoop = 0;
	while(nAmount > 0)
	{
		int nData = 0;
		for(int nExp = CASTLEBUILD_DIGITS - nPos; nPos <= CASTLEBUILD_DIGITS && nAmount > 0; nPos++, nExp--, nAmount--)
			nData = (int)(pow(10.0, nExp) + nData);
		SetInt(nIdx, nData + dwBuild, false);

		nIdx++;
		if(nIdx > CASTLEBUILDDATA_BUILD21)
			break;
		dwBuild = GetInt(nIdx);
		nPos	= 1;
		DEAD_LOOP_BREAK(nDeadLoop, 100)
	}
	m_pData->Update();
}
