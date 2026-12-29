#include "Business.h"
#include "MapGroup.h"
#include "BusinessBankData.h"
#include "MapManager.h"
#include "RoleManager.h"
#include "EudemonOfficial.h"
#include "Network/MsgTalk.h"
#include "Network/MsgDataArray.h"
#include "Network/MsgUserAttrib.h"
CBusiness::CBusiness()		{ m_idProcess = ID_NONE; m_idGoodsType = ID_NONE; }
CBusiness::~CBusiness()		{}
bool CBusiness::Create(PROCESS_ID idProcess, CUser* pUser)
{
	CHECKF(pUser);
	m_pOwner	= pUser;
	m_idProcess	= idProcess;
	return true;
}

bool CBusiness::StartBusiness(OBJID idType, DWORD dwAmount, int nPrice, DWORD dwSecs)
{
	CHECKF(m_pOwner);
	if(!CanStartBusiness())
		return false;
	if(dwAmount == 0 || nPrice <= 0 || idType == ID_NONE)
		return false;

	DWORD	dwCost	= dwAmount * nPrice;
	if(m_pOwner->GetMoney() < dwCost)
		return false;

	m_idGoodsType	= idType;
	BUSINESSINFO	info;
	info.nType		= idType;
	info.nAmount	= dwAmount;
	info.nPrice		= nPrice;
	info.idUser		= m_pOwner->GetID();
	info.ucSendFlag	= 1;
	info.nTime		= ::TimeGet(TIME_SECOND) + dwSecs;
	CBusinessData* pData = BusinessDataSet()->AddBusiness(&info);
	if(pData)
		SetGoodsAttrib(idType);
	m_pOwner->AttachStatus(157, 0, dwSecs, 0, 0, 0, 0);
	m_pOwner->SpendMoney(dwCost, true);
	m_pOwner->m_dwBusinessStartTime	= ::TimeGet(TIME_SECOND);
	if(m_pOwner->QueryEudemonOfficial())
		m_pOwner->QueryEudemonOfficial()->ClearBusinessJumpCount(true);
	return true;
}

DWORD CBusiness::GetType()
{
	return m_idGoodsType;
}

bool CBusiness::SetGoodsAttrib(OBJID idType)
{
	CHECKF(m_pOwner);
	m_pOwner->SetAttrib(_USERATTRIB_SENDGOODS, idType, SYNCHRO_BROADCAST);
	return true;
}
bool CBusiness::ResumeBusiness()
{
	CHECKF(m_pOwner);
	CBusinessData* pData = BusinessDataSet()->QuerySending(m_pOwner->GetID());
	if(!pData)
		return false;

	DWORD	dwEnd	= pData->GetInt(BUSINESSDATA_TIME);
	DWORD	dwNow	= ::TimeGet(TIME_SECOND);
	if(dwEnd > dwNow)
	{
		m_pOwner->AttachStatus(157, 0, dwEnd - dwNow, 0, 0, 0, 0);
		m_idGoodsType	= pData->GetInt(BUSINESSDATA_TYPE);
		SetGoodsAttrib(pData->GetInt(BUSINESSDATA_TYPE));
		return true;
	}

	SetGoodsAttrib(0);
	AddBankMoney((__int64)pData->GetInt(BUSINESSDATA_PRICE) * pData->GetInt(BUSINESSDATA_AMOUNT));
	BusinessDataSet()->DeleteBusiness(m_pOwner->GetID(), pData->GetInt(BUSINESSDATA_TYPE));
	m_pOwner->SendSysMsg("Your trade run exceeded the time limit. Task failed.");
	m_idGoodsType	= ID_NONE;
	return true;
}

bool CBusiness::BusinessFail()
{
	CHECKF(m_pOwner);
	CBusinessData* pData = BusinessDataSet()->QuerySending(m_pOwner->GetID());
	if(!pData)
		return false;

	__int64	i64Money	= (__int64)pData->GetInt(BUSINESSDATA_PRICE) * pData->GetInt(BUSINESSDATA_AMOUNT);
	AddBankMoney((unsigned __int64)i64Money * 70 / 100);

	int		x0	= m_pOwner->GetPosX() - 6;
	int		y0	= m_pOwner->GetPosY() - 6;
	int		x1	= m_pOwner->GetPosX() + 6;
	int		y1	= m_pOwner->GetPosY() + 6;
	bool	bDropped	= false;
	for(int x = x0; x <= x1; x++)
	{
		for(int y = y0; y <= y1; y++)
		{
			if(m_pOwner->GetMap()->IsLayItemEnable(x, y) && !bDropped)
			{
				DropMoney((unsigned __int64)i64Money * 30 / 100, x, y);
				bDropped	= true;
			}
		}
	}

	BusinessDataSet()->DeleteBusiness(m_pOwner->GetID(), pData->GetInt(BUSINESSDATA_TYPE));
	SetGoodsAttrib(0);
	m_idGoodsType	= ID_NONE;
	return true;
}
bool CBusiness::BeKillByUser(CUser* pKiller)
{
	CHECKF(pKiller);
	CHECKF(m_pOwner);
	CBusinessData* pData = BusinessDataSet()->QuerySending(m_pOwner->GetID());
	if(!pData)
		return false;

	__int64	i64Money	= (__int64)pData->GetInt(BUSINESSDATA_PRICE) * pData->GetInt(BUSINESSDATA_AMOUNT);
	pKiller->AddMoney((int)i64Money);
	pKiller->SendMessageBox("You PKed %s, who was carrying goods, and got %u gold", m_pOwner->GetName(), i64Money);
	pKiller->AddShadinessMoney(i64Money, false);
	BusinessDataSet()->DeleteBusiness(m_pOwner->GetID(), pData->GetInt(BUSINESSDATA_TYPE));
	SetGoodsAttrib(0);
	m_idGoodsType	= ID_NONE;
	return true;
}
bool CBusiness::DropMoney(__int64 i64Money, int x, int y)
{
	CHECKF(m_pOwner);
	CHECKF(m_pOwner->GetMap()->IsLayItemEnable(x, y));
	CMapItem* pMapItem = CMapItem::CreateNew();
	if(!pMapItem)
		return false;

	DWORD	dwMoney	= ((unsigned __int64)i64Money < 0x7FFFFFFF) ? (DWORD)i64Money : 0x7FFFFFFE;
	POINT	pos;
	pos.x	= x;
	pos.y	= y;
	if(pMapItem->CreateMoney(MapManager()->SpawnMapItemID(), m_pOwner->GetMap(), pos, dwMoney, ID_NONE))
	{
		MapManager()->QueryMapItemSet()->AddObj(pMapItem);
		return true;
	}
	pMapItem->ReleaseByOwner();
	return false;
}

bool CBusiness::SellGoods()
{
	CHECKF(m_pOwner);
	if(!m_pOwner->QueryStatus(157))
		return false;
	CBusinessData* pData = BusinessDataSet()->QuerySending(m_pOwner->GetID());
	if(!pData)
		return false;

	DWORD	dwSellPrice	= GetShopPrice(0);
	int		nBuyPrice	= pData->GetInt(BUSINESSDATA_PRICE);
	DWORD	dwAmount	= pData->GetInt(BUSINESSDATA_AMOUNT);
	if(dwSellPrice < nBuyPrice)
		return false;

	DWORD	dwGain		= dwAmount * dwSellPrice;
	m_pOwner->AddMoney(dwGain);
	m_pOwner->SendMessageBox("You sold the wood for %u!", dwGain);
	int		nProfit		= dwSellPrice - nBuyPrice;
	__int64	i64Profit	= (__int64)nProfit * dwAmount;
	m_pOwner->AddShadinessMoney(i64Profit, false);
	if(i64Profit != 0)
	{
		SpendBankMoney(i64Profit);
		AddIncome(i64Profit);
	}
	m_pOwner->DetachStatus(157);
	BusinessDataSet()->DeleteBusiness(m_pOwner->GetID(), pData->GetInt(BUSINESSDATA_TYPE));
	SetGoodsAttrib(0);

	if(dwGain >= 10000000)
	{
		char	szMsg[1024];
		sprintf(szMsg, "%s sold wood in %s for %u gold.", m_pOwner->GetName(), m_pOwner->GetMap()->GetName(), dwGain);
		CMsgTalk	msg;
		IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, _COLOR_WHITE, _TXTATR_GM))
			RoleManager()->BroadcastMsg(&msg, NULL);
	}
	else
		m_pOwner->SendSysMsg("Player %s delivered %u logs to the timber buyer in %s, a profit of %I64u.", m_pOwner->GetName(), dwAmount, m_pOwner->GetMap()->GetName(), i64Profit);
	m_idGoodsType	= ID_NONE;

	DWORD	dwSpend	= ::TimeGet(TIME_SECOND) - m_pOwner->m_dwBusinessStartTime;
	if(dwSpend <= 120)
		::MyLogSave("gmlog/carrywood", "carrywood user [id:%u] [name:%s] | SpendTime[%u]", m_pOwner->GetID(), m_pOwner->GetName(), dwSpend);
	::MyLogSave("gmlog/carrywoodend", "carrywood user [id:%u] [name:%s] | GaintMoney[%u] | idProvince[%u] ProvSurplusMoney[%I64u]",
				m_pOwner->GetID(), m_pOwner->GetName(), dwGain, m_pOwner->GetMap()->GetProvinceID(), GetBankMoney(0));
	return true;
}

bool CBusiness::CheckTimeOut()
{
	CHECKF(m_pOwner);
	DWORD	dwNow	= ::TimeGet(TIME_SECOND);
	CBusinessData* pData = BusinessDataSet()->QuerySending(m_pOwner->GetID());
	if(!pData)
		return false;

	if(pData->GetInt(BUSINESSDATA_TIME) > dwNow)
		return true;

	AddBankMoney((__int64)pData->GetInt(BUSINESSDATA_PRICE) * pData->GetInt(BUSINESSDATA_AMOUNT));
	BusinessDataSet()->DeleteBusiness(m_pOwner->GetID(), pData->GetInt(BUSINESSDATA_TYPE));
	m_pOwner->SendSysMsg("Your trade run exceeded the time limit. Task failed.");
	SetGoodsAttrib(0);
	m_idGoodsType	= ID_NONE;
	return true;
}

bool CBusiness::QueryProvinceInfo(OBJID idProvince, DWORD dwPrice)
{
	CHECKF(m_pOwner);
	if(idProvince == ID_NONE)
		idProvince	= m_pOwner->GetMap()->GetProvinceID();

	unsigned __int64	setData[3];
	setData[0]	= GetBankMoney(idProvince);
	setData[1]	= (GetShopPrice(idProvince) > dwPrice) ? GetShopPrice(idProvince) - dwPrice : 0;
	setData[2]	= idProvince;
	CMsgDataArray	msg;
	if(msg.Create(_DATAARRAY_PROVINCE_INFO, 3, setData))
		m_pOwner->SendMsg(&msg);
	return true;
}

bool CBusiness::AddBankMoney(__int64 i64Money)
{
	CHECKF(m_pOwner);
	CBankData* pBank = BusinessBankDataSet()->QueryBank(m_pOwner->GetMap()->GetProvinceID());
	if(!pBank)
		return false;
	pBank->SetInt64(BANKDATA_BANK, pBank->GetInt64(BANKDATA_BANK) + i64Money);
	return true;
}

bool CBusiness::SpendBankMoney(__int64 i64Money)
{
	CHECKF(m_pOwner);
	CBankData* pBank = BusinessBankDataSet()->QueryBank(m_pOwner->GetMap()->GetProvinceID());
	if(!pBank)
		return false;
	unsigned __int64	u64Bank	= pBank->GetInt64(BANKDATA_BANK);
	pBank->SetInt64(BANKDATA_BANK, (u64Bank >= (unsigned __int64)i64Money) ? u64Bank - i64Money : 0);
	pBank->Update();
	return true;
}

__int64 CBusiness::GetBankMoney(OBJID idProvince)
{
	if(idProvince == ID_NONE)
	{
		CHECKF(m_pOwner);
		idProvince	= m_pOwner->GetMap()->GetProvinceID();
	}
	CBankData* pBank = BusinessBankDataSet()->QueryBank(idProvince);
	if(!pBank)
		return 0;
	return pBank->GetInt64(BANKDATA_BANK);
}
DWORD CBusiness::GetShopPrice(OBJID idProvince)
{
	if(idProvince == ID_NONE)
	{
		CHECKF(m_pOwner);
		idProvince	= m_pOwner->GetMap()->GetProvinceID();
	}
	CBankData* pBank = BusinessBankDataSet()->QueryBank(idProvince);
	unsigned __int64	u64Bank	= 0;
	if(pBank)
		u64Bank	= pBank->GetInt64(BANKDATA_BANK);
	CShopPriceData* pPrice = ShopPriceDataSet()->QueryPrice(idProvince, u64Bank);
	if(!pPrice)
		return 0;
	return pPrice->GetInt(SHOPPRICEDATA_PRICE);
}

bool CBusiness::AddIncome(__int64 i64Money)
{
	CHECKF(m_pOwner);
	CUserData* pData = m_pOwner->QueryUserData();
	if(!pData)
		return false;
	pData->SetIncome(pData->GetInfo().i64Income + i64Money, TRUE);
	return true;
}

bool CBusiness::CanStartBusiness()
{
	CHECKF(m_pOwner);
	return m_pOwner->QueryStatus(164) == NULL;
}

#include "VariableSet.h"
#include "AdNpcSet.h"

bool CVariableSet::SetCoolDown(OBJID idUser, DWORD dwType, int nData)
{
	VAR_KEY	key(idUser, dwType);
	VAR_MAP::iterator it = m_setVar.find(key);
	if(it != m_setVar.end())
	{
		it->second	= nData;
		return true;
	}
	m_setVar.insert(VAR_MAP::value_type(key, nData));
	return true;
}

bool CVariableSet::AddCoolDown(OBJID idUser, DWORD dwType, int nData)
{
	VAR_KEY	key(idUser, dwType);
	VAR_MAP::iterator it = m_setVar.find(key);
	if(it != m_setVar.end())
	{
		it->second	+= nData;
		return true;
	}
	m_setVar.insert(VAR_MAP::value_type(key, nData));
	return true;
}

int CVariableSet::GetCoolDown(OBJID idUser, DWORD dwType)
{
	VAR_MAP::iterator it = m_setVar.find(VAR_KEY(idUser, dwType));
	if(it != m_setVar.end())
		return it->second;
	return 0;
}

int CAdNpcSet::GetAmount()
{
	return m_setNpc.size();
}

OBJID CAdNpcSet::GetByIndex(int idx)
{
	if(GetAmount() > 0 && idx >= 0 && idx < GetAmount())
		return m_setNpc[idx];
	return ID_NONE;
}

void CAdNpcSet::AddNpc(OBJID idNpc)
{
	for(int i = 0; i < GetAmount(); i++)
	{
		if(m_setNpc[i] == idNpc)
			return;
	}
	m_setNpc.push_back(idNpc);
}
