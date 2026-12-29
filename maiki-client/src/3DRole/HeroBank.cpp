#include "Hero.h"
#include "AllMsg.h"
#include "GameMsg.h"
#include "3dGameMap.h"
#include "GameDataSet.h"
#include "GamePlayerSet.h"
#include "BoothRecord.h"
#include <new>

void CHero::QueryMoney()
{
	CMsgItem msg;
	if(msg.Create(m_objBank.GetId(), 0, ITEMACT_QUERYMONEYSAVED))
		msg.Send();
}
void CHero::DrawMoney(DWORD dwMoney)
{
	CMsgItem msg;
	if(msg.Create(m_objBank.GetId(), dwMoney, ITEMACT_DRAWMONEY))
		msg.Send();
	this->QueryMoney();
}
void CHero::SaveMoney(DWORD dwMoney)
{
	if(dwMoney > g_objHero.GetMoney())
		return;
	CMsgItem msg;
	if(msg.Create(m_objBank.GetId(), dwMoney, ITEMACT_SAVEMONEY))
		msg.Send();
	this->QueryMoney();
}
BOOL CHero::DropMoney(DWORD dwMoney, int x, int y)
{
	if(g_objGameMap.GetType() & MAPTYPE_FAMILY)
	{
		OBJID idCanNotDrop = 100146;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idCanNotDrop));
		return false;
	}
	if (dwMoney < 100)
	{
		OBJID idDropMoneyLimit = 100038;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idDropMoneyLimit));
		return false;
	}

	if (this->GetMoney() < dwMoney)
	{
		OBJID idMoneyNotEnough = 100039;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMoneyNotEnough));
		return false;
	}

	CMyPos posCell;
	g_objGameMap.Screen2Cell(x, y, posCell.x, posCell.y);

	CMyPos posHero = g_objHero.GetAlignPos();
	int nDir = g_objGameMap.GetDirection(posHero.x, posHero.y, posCell.x, posCell.y);

	{
		int nX[8]={1, -1, 0, 1, 1, -1, -1, 0};
		int nY[8]={1, -1, 1, 0, -1, 1, 0, -1};
		int i;
		for(i = 0; i < 8; i ++)
		{
			CMyPos posItem;
			posItem.x = posHero.x + nX[i];
			posItem.y = posHero.y + nY[i];
			unsigned short* pInfo = g_objGameMap.GetCell(posItem.x, posItem.y);
			if(pInfo)
			{
				if(!g_objGameMap.Get3DMapItem(posItem) && g_objGameMap.GetGroundMask(posItem.x, posItem.y) == 0 && !g_objPlayerSet.GetPlayer(posItem.x, posItem.y, 0))
				{
					posCell = posItem;
					break;
				}
			}
		}
		
		if (i >= 8)
		{
			OBJID idCanNotDrop = 100040;
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idCanNotDrop));
			return false;
		}
	}

	CMsgItem msg;
	if(msg.Create(dwMoney, posCell.x, posCell.y, ITEMACT_DROPMONEY))
		msg.Send();
	::PostCmd(CMD_NORMAL + 314, dwMoney < 1000 ? 0x10A1D2 : 0x10A1D3);

	return true;
}
__int64 CHero::GetSavedMoney()
{
	return m_objBank.GetMoney();
}
void CHero::SetSavedMoney(__int64 i64Money)
{
	m_objBank.SetMoney(i64Money);
	::PostCmd(CMD_FLASHBANKMONEY);
}
void CHero::OpenBank(OBJID idBank)
{
	m_objBank.Open(idBank);
	this->QueryMoney();
}
void CHero::CloseBank()
{
	m_objBank.Close();
}

static CBoothRecord*	s_pBoothRecord	=NULL;
static int				s_nBoothRecordRef	=0;

CBoothRecord* BoothRecordQuery()
{
	return CBoothRecord::GetInstance();
}
void CBoothRecord::Release()
{
	if (--s_nBoothRecordRef == 0)
	{
		delete s_pBoothRecord;
		s_pBoothRecord	=NULL;
	}
}
CBoothRecord::~CBoothRecord()
{
}
CBoothRecord* CBoothRecord::GetInstance()
{
	if (s_nBoothRecordRef == 0)
		s_pBoothRecord	=new (std::nothrow) CBoothRecord;
	s_nBoothRecordRef++;
	return s_pBoothRecord;
}
CBoothRecord::CBoothRecord()
{
}
void CBoothRecord::AddCount(BOOL bData)
{
	m_dwCount[bData ? 0 : 1]++;
}
DWORD CBoothRecord::GetCount(BOOL bData)
{
	return m_dwCount[bData ? 0 : 1];
}
void CBoothRecord::AddRecord(OBJID idItem, DWORD dwType, DWORD dwPrice, DWORD dwAddition, DWORD dwMoney)
{
	BOOTH_RECORD info;
	info.idItem		=idItem;
	info.dwType		=dwType;
	info.dwPrice	=dwPrice;
	info.dwAddition	=dwAddition;
	info.dwMoney	=dwMoney;
	info.dwState	=1;
	m_setRecord.push_back(info);
	::PostCmd(CMD_NORMAL + 630, 0);
}
void CBoothRecord::DelRecord(OBJID idItem)
{
	for (int i = 0; i < m_setRecord.size(); i++)
	{
		if (m_setRecord[i].idItem == idItem)
		{
			m_setRecord.erase(m_setRecord.begin() + i);
			break;
		}
	}
	::PostCmd(CMD_NORMAL + 630, 0);
}
void CBoothRecord::SellRecord(OBJID idItem, DWORD dwState)
{
	for (int i = 0; i < m_setRecord.size(); i++)
	{
		if (m_setRecord[i].idItem == idItem)
		{
			m_setRecord[i].dwState	=dwState;
			m_setSold.push_back(m_setRecord[i]);
			m_setRecord.erase(m_setRecord.begin() + i);
			break;
		}
	}
	::PostCmd(CMD_NORMAL + 630, 0);
}
__int64 CBoothRecord::GetSum(DWORD dwMoney, DWORD dwState)
{
	__int64 i64Sum = 0;
	for (int i = 0; i < m_setSold.size(); i++)
	{
		if (m_setSold[i].dwState == dwState && m_setSold[i].dwMoney == dwMoney)
			i64Sum += m_setSold[i].dwPrice;
	}
	return i64Sum;
}
DWORD CBoothRecord::GetAmount(BOOL bSold)
{
	if (bSold)
		return m_setSold.size();
	return m_setRecord.size();
}
BOOTH_RECORD* CBoothRecord::GetRecord(int nIndex, BOOL bSold)
{
	VECTOR_BOOTHRECORD& setRecord = bSold ? m_setSold : m_setRecord;
	if (nIndex < 0 || nIndex >= setRecord.size())
		return NULL;
	return &setRecord[nIndex];
}
void CBoothRecord::Clear()
{
	m_setSold.clear();
	m_setRecord.clear();
	m_dwCount[0]	=0;
	m_dwCount[1]	=0;
}
