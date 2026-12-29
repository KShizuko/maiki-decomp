#include "EudemonInfo.h"
#include "MapGroup.h"
#include "User.h"
#include "MsgEudemonAttrib.h"
int CEudemonInfo::GetExpType()
{
	CHECKF(m_pItem);
	CItemTypeData* pType = ItemType()->QueryItemType(m_pItem->GetInt(ITEMDATA_TYPE));
	if(!pType)
		return 0;
	return pType->GetInt((ITEMTYPEDATA)37);
}

bool CEudemonInfo::SendInfo(CUser* pTarget, int nQueryType, bool bAll)
{
	CHECKF(pTarget);
	CHECKF(m_pItem);

	CMsgEudemonAttrib msg;
	IF_OK(msg.Create(m_pItem->GetID(), EUDATTR_LIFE, this->GetLife(), nQueryType))
	{
		msg.Append(7, (DWORD)((GetData(0x15)-1)*GetData(7) + GetData(0x23)*100) / 100);
		msg.Append(0x0A, GetData(0x15));
		msg.Append(8, GetData(0x17)/100);
		msg.AppendExp(9, GetData64(0x16));
		msg.Append(0x17, GetExpType());
		msg.Append(0x15, GetData(0x1B));
		msg.Append(0x0E, GetData(0x18)&0xFF);
		msg.Append(0x0F, GetData(0x19)&0xFF);
		msg.Append(0x10, GetData(0x1A)&0xFF);
		msg.Append(0x11, GetData(0x1E)&0xFF);
		msg.Append(0x12, GetData(0x1F)&0xFF);
		msg.Append(0x1C, GetData(0x23));
		msg.Append(0x19, GetData(0x20));
		msg.Append(0x1B, GetData(0x22));
		msg.Append(0x1A, GetData(0x21));
		msg.Append(0x0C, GetData(0x14));
		msg.Append(0x16, GetData(0x1D));
	}

	bool bShow = (GetData(0x1C)&0xFFFF) != 0 || m_pItem->GetInt(ITEMDATA_TYPE)%10 > 0;
	if(bAll || bShow)
	{
		msg.Append(0x14, GetData(0x1C)&0xFFFF);
		msg.Append(0x18, GetData(0x0C));
		msg.Append(0x0D, GetData(0x13));
		msg.Append(1, (DWORD)((GetData(0x15)-1)*GetData(5) + ((GetData(0x20)/100)%100)*1000) / 1000);
		msg.Append(0, (DWORD)((GetData(0x15)-1)*GetData(8) + (GetData(0x20)%100)*1000) / 1000);
		msg.Append(3, (DWORD)((GetData(0x15)-1)*GetData(6) + ((GetData(0x21)/100)%100)*1000) / 1000);
		msg.Append(2, (DWORD)((GetData(0x15)-1)*GetData(9) + (GetData(0x21)%100)*1000) / 1000);
		msg.Append(4, (DWORD)((GetData(0x15)-1)*GetData(0x24) + ((GetData(0x22)/100)%100)*1000) / 1000);
		msg.Append(5, (DWORD)((GetData(0x15)-1)*GetData(0x25) + (GetData(0x22)%100)*1000) / 1000);
		msg.Append(0x24, GetData(7));
		msg.Append(0x25, GetData(5));
		msg.Append(0x26, GetData(8));
		msg.Append(0x27, GetData(6));
		msg.Append(0x28, GetData(9));
		msg.Append(0x29, GetData(0x24));
		msg.Append(0x2A, GetData(0x25));
		if(GetData(0x30) > 0)
			msg.Append(0x39, GetData(0x30));
	}

	return pTarget->SendMsg(&msg);
}
