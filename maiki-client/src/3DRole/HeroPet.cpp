#include "Hero.h"
#include "Item.h"
#include "Pet.h"
#include "GamePlayerSet.h"
#include "FeatureHub.h"
OBJID CHero::GetPetItemID(int nIndex)
{
	int nAmount = this->GetPetItemAmount();
	MYASSERT (nIndex <nAmount && nIndex >=0);
	return m_setPetItem.data()[nIndex];
}
void CHero::UnAttachPetItems()
{
	int nAmount = this->GetPetItemAmount();
	if (nAmount == 0)
		return;
	m_setPetItem3.clear();
	for (int i = 0; i < nAmount; i++)
	{
		OBJID idItem = this->GetPetItemID(i);
		m_setPetItem3.push_back(idItem);
		this->UnAttachEudemon(idItem);
	}
}
void CHero::CallPetItems3()
{
	int nAmount = (int)m_setPetItem3.size();
	if (nAmount == 0)
		return;
	for (int i = 0; i < nAmount; i++)
		this->CallEudenmon(m_setPetItem3[i], 0);
}
void CHero::AttachPetItems3()
{
	int nAmount = (int)m_setPetItem3.size();
	if (nAmount == 0)
		return;
	for (int i = 0; i < nAmount; i++)
		this->AttachEudemon(m_setPetItem3[i]);
	m_setPetItem3.clear();
}
BOOL CHero::CallPetItem(OBJID idItem)
{
	if (g_objHero.CheckPet(idItem))
		return true;
	for (int i = 0; i < g_objHero.GetPetItemAmount(); i++)
	{
		OBJID idPetItem = g_objHero.GetPetItemID(i);
		if (idItem == idPetItem)
		{
			g_objHero.UnAttachEudemon(idPetItem);
			break;
		}
	}
	int nCalled = (int)g_objHero.m_setPetInfo.size();
	if (g_objHero.GetPetItemAmount() + nCalled >= (int)g_objHero.m_dwMaxPetCall)
	{
		CPet* pPet = g_objHero.GetPetByIndex2(0);
		if (pPet)
			g_objHero.KillEudenmon(pPet->GetItemID());
		else
			g_objHero.UnAttachEudemon(g_objHero.GetPetItemID(0));
	}
	g_objHero.CallEudenmon(idItem, 0);
	return false;
}
void CHero::ClearIdData1A30()
{
	m_idData1A30[0] = 0;
	m_idData1A30[1] = 0;
	m_idData1A30[2] = 0;
}
void CHero::FillIdData1A30()
{
	this->ClearIdData1A30();
	int nAmount = this->GetItemAmount(PACKAGE_PET);
	int nFound = 0;
	for (int i = 0; i < nAmount; i++)
	{
		CItem* pItem = this->GetListItem(i, 0);
		BOOL bItemTest = pItem->IsType9899();
		if (!bItemTest && (int)pItem->GetData2B0() / 100 > 0)
		{
			m_idData1A30[nFound] = pItem->GetID();
			nFound++;
		}
		if (nFound >= 3)
			break;
	}
}
BOOL CHero::HasIdData1A30(CItem* pItem)
{
	if (!pItem)
		return false;
	BOOL bSingleton = FeatureHubQuery()->TestData2F4(0xFF);
	if (bSingleton)
		return false;
	for (int i = 0; i < 3; i++)
	{
		if (pItem->GetID() == m_idData1A30[i])
			return true;
	}
	return false;
}
