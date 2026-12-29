#include "MapGroup.h"
#include "User.h"
#include "UserPackage.h"
#include "Item.h"
#include "Magic.h"
#include "Eudemon.h"
#include "EudemonOfficial.h"
#include "UserEudPackage.h"
#include "CounterMgr.h"
#include "RoleManager.h"
CEudemonPackage::CEudemonPackage()
{
	m_pOwner		= NULL;
	m_idProcess		= ID_NONE;
}

CEudemonPackage::~CEudemonPackage()	{ DeleteAll(); }

bool CEudemonPackage::Create(PROCESS_ID idProcess, CUser* pOwner)
{
	m_idProcess	= idProcess;
	m_pOwner	= pOwner;
	IUserPackage* pPackage = pOwner->QueryPackage();
	CHECKF(pPackage);

	int nLoaded = 0;
	int nAmount = pPackage->GetAmountByPosition(ITEMPOSITION_EUDEMON_PACK);
	for(int i = 0; i < nAmount; i++)
	{
		CItem* pItem = pPackage->GetItemByIndex(ITEMPOSITION_EUDEMON_PACK, i);
		if(pItem && pItem->IsEudemon())
		{
			CEudemon* pEudemon = CEudemon::CreateNew();
			CHECKF(pEudemon);

			if(pEudemon->Create(m_idProcess, m_pOwner, pItem, true))
			{
				m_setEudemon.AddObj(pEudemon);
				if(pEudemon->IsRebornOrEvolved())
					CounterMgr()->MemEudAddAll(pEudemon->GetInt(0x8C), pEudemon->GetStarLevel());
				if(++nLoaded >= EUDEMONPACKAGE_SIZE)
					break;
			}
			else
			{
				pEudemon->ReleaseByOwner();
			}
		}
	}

	vector<CItem*>	setEgg;
	nAmount = pPackage->GetAmountByPosition(ITEMPOSITION_EUDEMONEGG_PACK);
	for(int i = 0; i < nAmount; i++)
	{
		CItem* pItem = pPackage->GetItemByIndex(ITEMPOSITION_EUDEMONEGG_PACK, i);
		if(pItem && pItem->IsEudemonEgg() && pItem->GetInt(ITEMDATA_AVAILABLETIME) == 12345678)
			setEgg.push_back(pItem);
	}
	for(UINT j = 0; j < setEgg.size(); j++)
	{
		OBJID idItem = setEgg[j]->GetID();
		CItem* pEgg = m_pOwner->PopItem(idItem, true, false);
		CEudemon::Hatch(pOwner, pEgg, true);
		m_pOwner->AddItem(pEgg, true, true, false);
		CEudemon* pEudemon = m_pOwner->QueryEudemonByItemID(idItem);
		IF_OK(pEudemon)
		{
			pEudemon->SetRelationBits(1, 1);
			if((m_pOwner->GetProfessionByte() % 1000) / 10 == 1)
				pEudemon->MagicTypeAction(3000, 0, 1, 1);
		}
	}
	return true;
}

int CEudemonPackage::GetCallOutAmount()
{
	int nAmount = 0;
	CAutoLinkSet<CEudemon>::Iterator pEudemon = m_setEudemon.NewEnum();
	while(pEudemon.Next())
	{
		IF_OK(pEudemon)
		{
			if(pEudemon->IsPart12())
				nAmount++;
		}
	}
	return nAmount;
}

CEudemon* CEudemonPackage::QueryDeadCallOutEudemon()
{
	CAutoLinkSet<CEudemon>::Iterator pEudemon = m_setEudemon.NewEnum();
	while(pEudemon.Next())
	{
		IF_OK(pEudemon)
		{
			if(!pEudemon->QueryRole()->IsAlive() && pEudemon->IsPart12())
				return pEudemon;
		}
	}
	return NULL;
}

CEudemon* CEudemonPackage::QueryEudemon(OBJID idEudemon)
{
	CHECKF(idEudemon != ID_NONE);

	CAutoLinkSet<CEudemon>::Iterator pEudemon = m_setEudemon.NewEnum();
	while(pEudemon.Next())
	{
		IF_OK(pEudemon)
		{
			if(pEudemon->GetID() == idEudemon)
				return pEudemon;
		}
	}
	return NULL;
}

CEudemon* CEudemonPackage::QueryEudemonByItemID(OBJID idItem)
{
	CHECKF(idItem != ID_NONE);

	CAutoLinkSet<CEudemon>::Iterator pEudemon = m_setEudemon.NewEnum();
	while(pEudemon.Next())
	{
		IF_OK(pEudemon)
		{
			if(pEudemon->GetItemID() == idItem)
				return pEudemon;
		}
	}
	return NULL;
}

void CEudemonPackage::DelEudemonByItemID(OBJID idItem)
{
	CHECK(idItem != ID_NONE);

	CAutoLinkSet<CEudemon>::Iterator pEudemon = m_setEudemon.NewEnum();
	while(pEudemon.Next())
	{
		IF_OK(pEudemon)
		{
			if(pEudemon->GetItemID() == idItem)
			{
				if(pEudemon->IsRebornOrEvolved())
					CounterMgr()->MemEudDelAll(pEudemon->GetInt(0x8C), pEudemon->GetStarLevel());
				OBJID idObj = pEudemon->GetID();
				m_setEudemon.DelObj(idObj);
				RoleManager()->QuerySet()->DelObj(idObj);
				return;
			}
		}
	}
}

void CEudemonPackage::DeleteAll()
{
	vector<OBJID>	setID;
	CAutoLinkSet<CEudemon>::Iterator pEudemon = m_setEudemon.NewEnum();
	while(pEudemon.Next())
	{
		IF_OK(pEudemon)
		{
			setID.push_back(pEudemon->GetID());
			if(pEudemon->IsRebornOrEvolved())
				CounterMgr()->MemEudDelAll(pEudemon->GetInt(0x8C), pEudemon->GetStarLevel());
		}
	}

	for(UINT i = 0; i < setID.size(); i++)
	{
		m_setEudemon.DelObj(setID[i]);
		RoleManager()->QuerySet()->DelObj(setID[i]);
	}
}

void CEudemonPackage::AddEudemon(CEudemon* pEudemon)
{
	CHECK(m_pOwner && pEudemon);

	m_pOwner->QueryEudemonOfficial()->AddEudemon(pEudemon);
	m_pOwner->QueryEudemonOfficial()->ChangePackage(pEudemon->GetID(), m_pOwner->GetID());
	m_setEudemon.AddObj(pEudemon);
	if(pEudemon->IsRebornOrEvolved())
		CounterMgr()->MemEudAddAll(pEudemon->GetInt(0x8C), pEudemon->GetStarLevel());
}

bool CEudemonPackage::AddEudemonByItem(CItem* pItem)
{
	CHECKF(pItem && m_pOwner);
	CHECKF(pItem->IsEudemon());

	if(IsFull())
		return false;

	if(QueryEudemonByItemID(pItem->GetID()))
		return true;

	CEudemon* pEudemon = CEudemon::CreateNew();
	CHECKF(pEudemon);
	IF_NOT(pEudemon->Create(m_idProcess, m_pOwner, pItem))
	{
		pEudemon->ReleaseByOwner();
		return false;
	}

	AddEudemon(pEudemon);
	pEudemon->SendAllAttrib(false);
	if(pEudemon->QueryMagic())
		pEudemon->QueryMagic()->SendInfoToClient();
	return true;
}

bool CEudemonPackage::IsFull()
{
	return Size() >= EUDEMONPACKAGE_SIZE;
}
