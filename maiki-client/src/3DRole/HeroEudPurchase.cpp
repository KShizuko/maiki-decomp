#include "Hero.h"
#include "AllMsg.h"
#include "GameMsg.h"
#include "GameDataSet.h"

const USHORT	_ACTION_QUERYEUDPURCHASE	=0x2637;

void CHero::AddEudPurchase(const HeroEudPurchase& info)
{
	m_setData1418.push_back(info);
}
HeroEudPurchase* CHero::GetEudPurchaseByIndex(int nIndex)
{
	if (nIndex < 0 || (UINT)nIndex >= m_setData1418.size())
		return NULL;
	return &m_setData1418[nIndex];
}
int CHero::GetEudPurchaseAmount()
{
	return m_setData1418.size();
}
void CHero::ClearEudPurchase()
{
	m_setData1418.clear();
}
void CHero::QueryEudPurchase(int nPosX, DWORD dwData, int nPosY)
{
	CMsgAction msg;
	if (msg.Create(this->GetID(), nPosX, nPosY, 0, _ACTION_QUERYEUDPURCHASE, dwData))
		msg.Send();
}
void CHero::ChangeEudPurchase(int nIndex, DWORD dwData)
{
	HeroEudPurchase* pInfo	=g_objHero.GetEudPurchaseByIndex(nIndex);
	if (!pInfo)
		return;
	CMsgDataArray msg;
	DWORD dwArray[4]	={pInfo->idData, 1, (DWORD)(pInfo->nData8 + pInfo->nData4 * 100), dwData};
	if (msg.Create(102, 4, dwArray))
		msg.Send();
}
void CHero::CancelEudPurchase(int nIndex)
{
	HeroEudPurchase* pInfo	=g_objHero.GetEudPurchaseByIndex(nIndex);
	if (!pInfo)
		return;
	if (pInfo->dwData10 != 1 && (DWORD)4000000000 - pInfo->dwData14 <= g_objHero.GetMoney())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(129205));
		return;
	}
	CMsgDataArray msg;
	DWORD dwArray[3]	={pInfo->idData, 1, (DWORD)(pInfo->nData8 + pInfo->nData4 * 100)};
	if (msg.Create(103, 3, dwArray))
		msg.Send();
}
