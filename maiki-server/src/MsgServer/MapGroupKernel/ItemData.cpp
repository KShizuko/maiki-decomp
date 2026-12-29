#include "ItemData.h"
#include "I_mydb.h"
#include "MapGroup.h"
#include "UserTable.h"
#include "ItemAddition.h"
#include "Item.h"
#include "I_RecordCache.h"
#include "G_Common.h"
#include "Eudemon.h"
char	szItemTable[] = _TBL_ITEM;
char	szEudemonTable[]	= _TBL_EUDEMON;
extern IRecordCache*	g_pItemCache;
extern int	GetServerMajorVersion();
MYHEAP_IMPLEMENTATION(CItemData,s_heap)		MYHEAP_IMPLEMENTATION(CVirEudItemData,s_heap)		MYHEAP_IMPLEMENTATION(CEudemonData,s_heap)
CItemData::CItemData()
{
	m_pData		= NULL;
	m_pType		= NULL;
	m_pAddition	= NULL;
}
CItemData::~CItemData()
{
	if(m_pData)
		m_pData->Release();
}

bool CItemData::Create(const ItemInfoStruct* pInfo)
{
	CHECKF(!m_pData);
	CHECKF(!m_pType);
	CHECKF(pInfo);

	m_pData = CGameItemData::CreateNew();
	CHECKF(m_pData);

	bool bInsert = false;
	if(g_pItemCache->IsEmpty())
	{
		IF_NOT(m_pData->Create(Database(), ID_NONE))
			return false;
		bInsert = true;
	}
	else
	{
		CAutoPtr<IRecord> pRec(g_pItemCache->PopRecord());
		IF_NOT(pRec && m_pData->Create(pRec, pRec->GetInt(ITEMDATA_ID_)))
			return false;
	}

	m_pData->SetInt(ITEMDATA_TYPE,			pInfo->idType);
	m_pData->SetInt(ITEMDATA_OWNERID,		pInfo->idOwner);
	m_pData->SetInt(ITEMDATA_PLAYERID,		pInfo->idPlayer);
	m_pData->SetInt(ITEMDATA_AMOUNT,		pInfo->nAmount);
	m_pData->SetInt(ITEMDATA_AMOUNTLIMIT,	pInfo->nAmountLimit);
	m_pData->SetInt(ITEMDATA_IDENT,			pInfo->nIdent);
	m_pData->SetInt(ITEMDATA_POSITION,		pInfo->nPosition);
	m_pData->SetInt(ITEMDATA_GEM1,			pInfo->nGem1);
	m_pData->SetInt(ITEMDATA_GEM2,			pInfo->nGem2);
	m_pData->SetInt(ITEMDATA_MAGIC1,		pInfo->nMagic1);
	m_pData->SetInt(ITEMDATA_MAGIC2,		pInfo->nMagic2);
	m_pData->SetInt(ITEMDATA_MAGIC3,		pInfo->nMagic3);
	m_pData->SetInt(ITEMDATA_DATA,			pInfo->nData);

	m_pData->SetInt(ITEMDATA_WARGHOSTEXP, pInfo->dwWarGhostExp);
	m_pData->SetInt(ITEMDATA_GEMTYPE, pInfo->dwGemAtkType);
	m_pData->SetInt(ITEMDATA_AVAILABLETIME, pInfo->dwAvailabeTime);
	m_pData->SetInt(ITEMDATA_EUDEMON_ATTACK1,	pInfo->ucEudemonAttack1);
	m_pData->SetInt(ITEMDATA_EUDEMON_ATTACK2,	pInfo->ucEudemonAttack2);
	m_pData->SetInt(ITEMDATA_EUDEMON_ATTACK3,	pInfo->ucEudemonAttack3);
	m_pData->SetInt(ITEMDATA_EUDEMON_ATTACK4,	pInfo->ucEudemonAttack4);
	m_pData->SetInt(ITEMDATA_SPECIAL_EFFECT,	pInfo->ucSpecialEffect);
	m_pData->SetInt(ITEMDATA_ITEM_MONOPOLY,		pInfo->ucMonopoly);
	if(!CItem::IsType(pInfo->idType, ITEMTYPE_eudemon) && !CItem::IsType(pInfo->idType, ITEMTYPE_eudemonEgg) && pInfo->szName)
		m_pData->SetStr(ITEMDATA_FORGENAME,	pInfo->szName, _MAX_NAMESIZE);

	if(bInsert)
	{
		IF_NOT(m_pData->InsertRecord())
			return false;
	}
	else
	{
		m_pData->SetInt(ITEMDATA_LOCKED,	0);
	}
	m_pData->SetInt(ITEMDATA_CHKSUM, ::CalcItemChkSum(m_pData->GetID(), pInfo->idType, pInfo->nGem1, pInfo->nGem2, pInfo->nMagic3));
	m_pData->Update();
	CHECKF(m_pData->GetID() < EUD_ITEM_ID_BEGIN);

	m_pType	= ItemType()->QueryItemType(pInfo->idType);
	IF_NOT(m_pType)
		return false;

	m_pAddition = ItemAddition()->QueryItemAddition(pInfo->idType, pInfo->nMagic3);
	CHECKF(!IsEudemon());

	return true;
}

bool CItemData::CreateByType (OBJID idType, OBJID idUser, int nPosition)
{
	CHECKF(!m_pData);
	CHECKF(!m_pType);
	CHECKF(idType != ID_NONE);

	m_pType	= ItemType()->QueryItemType(idType);
	IF_NOT(m_pType)
		return false;

	m_pData = CGameItemData::CreateNew();
	CHECKF(m_pData);

	bool bInsert = false;
	if(g_pItemCache->IsEmpty())
	{
		IF_NOT(m_pData->Create(Database(), ID_NONE))
			return false;
		bInsert = true;
	}
	else
	{
		CAutoPtr<IRecord> pRec(g_pItemCache->PopRecord());
		IF_NOT(pRec && m_pData->Create(pRec, pRec->GetInt(ITEMDATA_ID_)))
			return false;
	}

	m_pData->SetInt(ITEMDATA_TYPE,			idType);
	m_pData->SetInt(ITEMDATA_OWNERID,		idUser);
	m_pData->SetInt(ITEMDATA_PLAYERID,		idUser);
	m_pData->SetInt(ITEMDATA_AMOUNT,		GetInt(ITEMDATA_AMOUNT_ORIGINAL));
	m_pData->SetInt(ITEMDATA_AMOUNTLIMIT,	GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL));
	m_pData->SetInt(ITEMDATA_IDENT,			GetInt(ITEMDATA_IDENT_ORIGINAL));
	m_pData->SetInt(ITEMDATA_POSITION,		nPosition);
	m_pData->SetInt(ITEMDATA_GEM1,			GetInt(ITEMDATA_GEM1_ORIGINAL));
	m_pData->SetInt(ITEMDATA_GEM2,			GetInt(ITEMDATA_GEM2_ORIGINAL));
	m_pData->SetInt(ITEMDATA_MAGIC1,		GetInt(ITEMDATA_MAGIC1_ORIGINAL));
	m_pData->SetInt(ITEMDATA_MAGIC2,		GetInt(ITEMDATA_MAGIC2_ORIGINAL));
	m_pData->SetInt(ITEMDATA_MAGIC3,		GetInt(ITEMDATA_MAGIC3_ORIGINAL));

	m_pData->SetInt(ITEMDATA_WARGHOSTEXP,		GetInt(ITEMDATA_WARGHOSTEXP));
	m_pData->SetInt(ITEMDATA_GEMTYPE,		GetInt(ITEMDATA_GEMTYPE));
	m_pData->SetInt(ITEMDATA_AVAILABLETIME,		GetInt(ITEMDATA_AVAILABLETIME));
	m_pData->SetInt(ITEMDATA_EUDEMON_ATTACK1, GetInt(ITEMDATA_EUDEMON_ATTACK1));	m_pData->SetInt(ITEMDATA_EUDEMON_ATTACK2, GetInt(ITEMDATA_EUDEMON_ATTACK2));	m_pData->SetInt(ITEMDATA_EUDEMON_ATTACK3, GetInt(ITEMDATA_EUDEMON_ATTACK3));	m_pData->SetInt(ITEMDATA_EUDEMON_ATTACK4, GetInt(ITEMDATA_EUDEMON_ATTACK4));	m_pData->SetInt(ITEMDATA_SPECIAL_EFFECT, GetInt(ITEMDATA_SPECIAL_EFFECT));

	if(bInsert)
	{
		IF_NOT(m_pData->InsertRecord())
			return false;
	}
	else
	{
		m_pData->SetInt(ITEMDATA_LOCKED,	0);
	}

	m_pAddition = ItemAddition()->QueryItemAddition(idType, GetInt(ITEMDATA_ADDITION));
	CHECKF(!IsEudemon());

	m_pData->SetInt(ITEMDATA_CHKSUM, ::CalcItemChkSum(m_pData->GetID(), m_pData->GetInt(ITEMDATA_TYPE), m_pData->GetInt(ITEMDATA_GEM1), m_pData->GetInt(ITEMDATA_GEM2), m_pData->GetInt(ITEMDATA_MAGIC3)));
	m_pData->Update();
	return true;
}

bool CItemData::CreateByRes(IRecordset* pRes)
{
	CHECKF(!m_pData);
	CHECKF(!m_pType);
	CHECKF(pRes);

	m_pData = CGameItemData::CreateNew();
	IF_NOT(m_pData)
		return false;
	IF_NOT(m_pData->Create(pRes))
		return false;

	m_pType	= ItemType()->QueryItemType(GetInt(ITEMDATA_TYPE));
	if(!m_pType)
	{
		::DataLogSave("Unknown item type[%d] in the database", GetInt(ITEMDATA_TYPE));
		return false;
	}

	if(m_pData->GetInt(ITEMDATA_AVAILABLETIME) == ITEM_CHKSUM_STAMP)
	{
		if(!IsEudemonEgg())
			m_pData->SetInt(ITEMDATA_AVAILABLETIME, 0);
		m_pData->SetInt(ITEMDATA_CHKSUM, ::CalcItemChkSum(m_pData->GetID(), m_pData->GetInt(ITEMDATA_TYPE), m_pData->GetInt(ITEMDATA_GEM1), m_pData->GetInt(ITEMDATA_GEM2), m_pData->GetInt(ITEMDATA_MAGIC3)));
		m_pData->Update();
	}
	else if(::CalcItemChkSum(m_pData->GetID(), m_pData->GetInt(ITEMDATA_TYPE), m_pData->GetInt(ITEMDATA_GEM1), m_pData->GetInt(ITEMDATA_GEM2), m_pData->GetInt(ITEMDATA_MAGIC3))
				!= m_pData->GetInt(ITEMDATA_CHKSUM))
	{
		::MyLogSave("gmlog/itemchksum", "id[%u] idtype[%u] checksum failed.", m_pData->GetID(), m_pData->GetInt(ITEMDATA_TYPE));
		return false;
	}
	CHECKF(!IsEudemon());

	m_pAddition = ItemAddition()->QueryItemAddition(GetInt(ITEMDATA_TYPE), GetInt(ITEMDATA_ADDITION));

	return true;
}

bool CItemData::GetInfo	(ItemInfoStruct* pInfo)
{
	CHECKF(pInfo);
	CHECKF(GetID() != ID_NONE);

	pInfo->id			= GetID();
	pInfo->idType		= m_pData->GetInt(ITEMDATA_TYPE);
	pInfo->idOwner		= m_pData->GetInt(ITEMDATA_OWNERID);
	pInfo->idPlayer		= m_pData->GetInt(ITEMDATA_PLAYERID);
	pInfo->nAmount		= m_pData->GetInt(ITEMDATA_AMOUNT);
	pInfo->nAmountLimit	= m_pData->GetInt(ITEMDATA_AMOUNTLIMIT);
	pInfo->nIdent		= m_pData->GetInt(ITEMDATA_IDENT);
	pInfo->nPosition	= m_pData->GetInt(ITEMDATA_POSITION);
	pInfo->nGem1		= m_pData->GetInt(ITEMDATA_GEM1);
	pInfo->nGem2		= m_pData->GetInt(ITEMDATA_GEM2);
	pInfo->nMagic1		= m_pData->GetInt(ITEMDATA_MAGIC1);
	pInfo->nMagic2		= m_pData->GetInt(ITEMDATA_MAGIC2);
	pInfo->nMagic3		= m_pData->GetInt(ITEMDATA_MAGIC3);
	pInfo->nData		= m_pData->GetInt(ITEMDATA_DATA);

	pInfo->dwWarGhostExp = m_pData->GetInt(ITEMDATA_WARGHOSTEXP);
	pInfo->dwGemAtkType = m_pData->GetInt(ITEMDATA_GEMTYPE);
	pInfo->dwAvailabeTime = m_pData->GetInt(ITEMDATA_AVAILABLETIME);
	pInfo->ucEudemonAttack1	= m_pData->GetInt(ITEMDATA_EUDEMON_ATTACK1);	pInfo->ucEudemonAttack2	= m_pData->GetInt(ITEMDATA_EUDEMON_ATTACK2);
	pInfo->ucEudemonAttack3	= m_pData->GetInt(ITEMDATA_EUDEMON_ATTACK3);	pInfo->ucEudemonAttack4	= m_pData->GetInt(ITEMDATA_EUDEMON_ATTACK4);
	pInfo->ucSpecialEffect	= m_pData->GetInt(ITEMDATA_SPECIAL_EFFECT);		pInfo->ucMonopoly		= m_pData->GetInt(ITEMDATA_ITEM_MONOPOLY);
	pInfo->nPlunder			= m_pData->GetInt(ITEMDATA_PLUNDER);			pInfo->nLocked			= m_pData->GetInt(ITEMDATA_LOCKED);

	if (m_pData->GetStr(ITEMDATA_FORGENAME))
		::SafeCopy(pInfo->szName, GetStr(ITEMDATA_FORGENAME), _MAX_NAMESIZE);
	else
		pInfo->szName[0] = 0;

	return true;
}

bool CItemData::SaveInfo(void)
{
	CHECKF(m_pData);
	CHECKF(m_pType);

	m_pData->Update();

	return true;
}

bool CItemData::DeleteRecord()
{
	ASSERT(!this->IsEudemon());
	if(m_pData)
		m_pData->DeleteRecord();
	return true;
}

bool CItemData::DeleteToCache()
{
	g_pItemCache->PushRecord(m_pData->GetRecord());
	SAFE_RELEASE(m_pData);
	return true;
}

int CItemData::GetInt(ITEMDATA idx)
{
	if (IsEudemon())
	{
		switch (idx)
		{
		case ITEMDATA_EXP:
			idx = ITEMDATA_GEMTYPE;
			break;
		case ITEMDATA_GROWTH:
			idx = ITEMDATA_DATA;
			break;
		case ITEMDATA_EUDEMON_LEVEL:
			idx = ITEMDATA_AMOUNTLIMIT;
			break;
		case ITEMDATA_EUDEMON_LIFE:
			idx = ITEMDATA_WARGHOSTEXP;
			break;
		case ITEMDATA_FIDELITY:
			idx = ITEMDATA_AMOUNT;
			break;
		}
	}
	else if (IsSprite())
	{
		switch (idx)
		{
		case ITEMDATA_AMOUNT:
		case ITEMDATA_AMOUNTLIMIT:
			return 1;
			break;
		case ITEMDATA_DATA:
			return 0;
			break;
		case ITEMDATA_EXP:
			idx = ITEMDATA_AMOUNT;
			break;
		case ITEMDATA_ATTRIB:
			idx = ITEMDATA_AMOUNTLIMIT;
			break;
		case ITEMDATA_GROWTH:
			idx = ITEMDATA_DATA;
			break;
		case ITEMDATA_ATTACK_MAX_:
		case ITEMDATA_ATTACK_MIN_:
		case ITEMDATA_MAGICATK_MAX_:
		case ITEMDATA_MAGICATK_MIN_:
		case ITEMDATA_DEFENSE_:
		case ITEMDATA_MAGICDEF_:
		case ITEMDATA_MANA:
			{
				int nSpriteType = (m_pData->GetInt(ITEMDATA_TYPE)/1000)%10;
				if (((idx == ITEMDATA_ATTACK_MAX_ || idx == ITEMDATA_ATTACK_MIN_) && nSpriteType == _SPRITE_ADDITION_PATK)
					|| ((idx == ITEMDATA_MAGICATK_MAX_ || idx == ITEMDATA_MAGICATK_MIN_) && (nSpriteType == _SPRITE_ADDITION_MATK))
					|| (idx == ITEMDATA_DEFENSE_ && nSpriteType == _SPRITE_ADDITION_PDEF)
					|| (idx == ITEMDATA_MAGICDEF_ && nSpriteType == _SPRITE_ADDITION_MDEF)
					|| (idx == ITEMDATA_MANA && nSpriteType == _SPRITE_ADDITION_SOUL))
				{
					idx = ITEMDATA_AMOUNTLIMIT;
				} else
					return 0;
			}
			break;
		case ITEMDATA_REQ_LEVEL:
			{
				return 2*m_pType->GetInt((ITEMTYPEDATA)(ITEMDATA_REQ_LEVEL-ITEMTYPEDATA_OFFSET));
			}
			break;
		case ITEMDATA_SPRITE_LEVEL:
			idx = ITEMDATA_REQ_LEVEL;
			break;
		case ITEMDATA_GROWTH_ORIGINAL:
			idx = ITEMDATA_ATTACK_MAX_;
			break;
		case ITEMDATA_LEVEXP:
			idx = ITEMDATA_ATTACK_MIN_;
			break;
		};
	}
	else if(IsMount())
	{
		if(idx == ITEMDATA_GEM1)
			return GEM_NONE;
		else if(idx == ITEMDATA_INTIMACY)
			idx = ITEMDATA_GEM1;
	}

	if(idx < ITEMTYPEDATA_OFFSET)
		return m_pData->GetInt(idx);

	return m_pType->GetInt((ITEMTYPEDATA)(idx-ITEMTYPEDATA_OFFSET));
}

void CItemData::SetInt(ITEMDATA idx, int nData, bool bUpdate )
{
	if (IsSprite())
	{
		switch (idx)
		{
		case ITEMDATA_AMOUNT:
		case ITEMDATA_AMOUNTLIMIT:
		case ITEMDATA_DATA:
			ASSERT(!"CItemData::SetInt");
			return ;
			break;
		case ITEMDATA_EXP:
			idx = ITEMDATA_AMOUNT;
			break;
		case ITEMDATA_ATTRIB:
			idx = ITEMDATA_AMOUNTLIMIT;
			break;
		case ITEMDATA_GROWTH:
			idx = ITEMDATA_DATA;
			break;
		};
	}
	else if(IsMount())
	{
		CHECK(idx != ITEMDATA_GEM1);
		if(idx == ITEMDATA_INTIMACY)
			idx = ITEMDATA_GEM1;
	}
	else if (IsEudemon())
	{
		switch (idx)
		{
		case ITEMDATA_EXP:
			idx = ITEMDATA_GEMTYPE;
			break;
		case ITEMDATA_GROWTH:
			idx = ITEMDATA_DATA;
			break;
		case ITEMDATA_EUDEMON_LEVEL:
			idx = ITEMDATA_AMOUNTLIMIT;
			break;
		case ITEMDATA_EUDEMON_LIFE:
			idx = ITEMDATA_WARGHOSTEXP;
			break;
		case ITEMDATA_FIDELITY:
			idx = ITEMDATA_AMOUNT;
			break;
		}
	}

	CHECK(idx < ITEMTYPEDATA_OFFSET);
	m_pData->SetInt(idx, nData);
	switch (idx)
	{
	case ITEMDATA_TYPE:
	case ITEMDATA_GEM1:
	case ITEMDATA_GEM2:
	case ITEMDATA_MAGIC3:
		m_pData->SetInt(ITEMDATA_CHKSUM, ::CalcItemChkSum(m_pData->GetID(), m_pData->GetInt(ITEMDATA_TYPE), m_pData->GetInt(ITEMDATA_GEM1), m_pData->GetInt(ITEMDATA_GEM2), m_pData->GetInt(ITEMDATA_MAGIC3)));
		break;
	}
	if(bUpdate)
		m_pData->Update();
}

LPCTSTR CItemData::GetStr(ITEMDATA idx)
{
	ASSERT(!IsEudemon());

	if(idx < ITEMTYPEDATA_OFFSET)
		return m_pData->GetStr(idx);

	return m_pType->GetStr((ITEMTYPEDATA)(idx-ITEMTYPEDATA_OFFSET));
}

void CItemData::SetStr(ITEMDATA idx, LPCTSTR szData, int nSize, bool bUpdate )
{
	ASSERT(!IsEudemon());

	CHECK(idx < ITEMTYPEDATA_OFFSET);
	m_pData->SetStr(idx, szData, nSize);
	if(bUpdate)
		m_pData->Update();
}

CEudemonData::~CEudemonData()
{
	if(m_pData)
		m_pData->Update();
	SAFE_RELEASE(m_pData);
}

int CEudemonData::CalcChksum()
{
	int nSum1 = m_pData->GetInt(EUDEMONDATA_MAGICDEF_GROW_RATE) + m_pData->GetInt(EUDEMONDATA_PHYDEF_GROW_RATE) + m_pData->GetInt(EUDEMONDATA_DAMAGE_TYPE)
				+ m_pData->GetInt(EUDEMONDATA_LUCK) + m_pData->GetInt(EUDEMONDATA_MAGICATK_GROW_RATE_MAX) + m_pData->GetInt(EUDEMONDATA_PHYATK_GROW_RATE_MAX)
				+ m_pData->GetInt(EUDEMONDATA_LIFE_GROW_RATE) + m_pData->GetInt(EUDEMONDATA_MAGICATK_GROW_RATE) + m_pData->GetInt(EUDEMONDATA_PHYATK_GROW_RATE);
	int nSum2 = m_pData->GetInt(EUDEMONDATA_METE_LEV) + m_pData->GetInt(EUDEMONDATA_TALENT5) + m_pData->GetInt(EUDEMONDATA_TALENT4)
				+ m_pData->GetInt(EUDEMONDATA_TALENT3) + m_pData->GetInt(EUDEMONDATA_TALENT2) + m_pData->GetInt(EUDEMONDATA_TALENT1);
	int nSum3 = m_pData->GetInt(EUDEMONDATA_INITIAL_LIFE) + m_pData->GetInt(EUDEMONDATA_INITIAL_DEF) + m_pData->GetInt(EUDEMONDATA_INITIAL_MAGIC)
				+ m_pData->GetInt(EUDEMONDATA_INITIAL_PHY);
	return ::CalcEudemonChkSum(m_pData->GetID(), nSum1, nSum2, nSum3, m_pData->GetInt(EUDEMONDATA_REBORN_TIMES));
}

int CEudemonData::GetRebornLimit()
{
	int nLimit = (WORD)::GetEudemonRebornLimit(m_pData->GetInt(EUDEMONDATA_ITEM_TYPE));
	if(nLimit <= 0)
	{
		::DataLogSave("cq_grade: type [%u] has a wrong reborn_limit[%d].", m_pData->GetInt(EUDEMONDATA_ITEM_TYPE), nLimit);
		nLimit = EUDEMON_REBORN_LIMIT_DEFAULT;
	}
	return nLimit + __max(m_pData->GetInt(EUDEMONDATA_REBORN_LIMIT_ADD), 0);
}

void CEudemonData::SetInt(int idx, int nData)
{
	CHECK(m_pData);

	m_pData->SetInt((EUDEMONDATA)idx, nData);
	switch(idx)
	{
	case EUDEMONDATA_PHYATK_GROW_RATE:		case EUDEMONDATA_MAGICATK_GROW_RATE:	case EUDEMONDATA_LIFE_GROW_RATE:
	case EUDEMONDATA_PHYATK_GROW_RATE_MAX:	case EUDEMONDATA_MAGICATK_GROW_RATE_MAX:
	case EUDEMONDATA_LUCK:		case EUDEMONDATA_DAMAGE_TYPE:
	case EUDEMONDATA_TALENT1:	case EUDEMONDATA_TALENT2:	case EUDEMONDATA_TALENT3:
	case EUDEMONDATA_REBORN_TIMES:
	case EUDEMONDATA_TALENT4:	case EUDEMONDATA_TALENT5:
	case EUDEMONDATA_INITIAL_PHY:	case EUDEMONDATA_INITIAL_MAGIC:	case EUDEMONDATA_INITIAL_DEF:	case EUDEMONDATA_INITIAL_LIFE:
	case EUDEMONDATA_PHYDEF_GROW_RATE:	case EUDEMONDATA_MAGICDEF_GROW_RATE:	case EUDEMONDATA_METE_LEV:
		m_pData->SetInt(EUDEMONDATA_CHKSUM, CalcChksum());
		Statis()->m_dwPart11++;
		break;
	}
}

CVirEudItemData::CVirEudItemData()
{
	m_id			= ID_NONE;
	m_pType			= NULL;
	m_pEudemonData	= NULL;
}

CVirEudItemData::~CVirEudItemData()
{
	SAFE_RELEASE(m_pEudemonData);
}

bool CVirEudItemData::CreateByEudemonRes(IRecordset* pRes)
{
	CHECKF(!m_pType);
	CHECKF(!m_pEudemonData);
	CHECKF(pRes);

	m_id	= pRes->GetInt(EUDEMONDATA_ID);
	m_pType	= ItemType()->QueryItemType(pRes->GetInt(EUDEMONDATA_ITEM_TYPE));
	if(!m_pType)
	{
		::DataLogSave("Unknown item type[%d] in the database", GetInt(ITEMDATA_TYPE));
		return false;
	}

	m_pEudemonData = CEudemonData::CreateNew();
	IF_NOT(m_pEudemonData && m_pEudemonData->Create(pRes))
		return false;

	return true;
}

bool CVirEudItemData::Create(const ItemInfoStruct* pInfo)
{	OBJID idType = pInfo->idType;
	CHECKF(!m_pEudemonData);
	CHECKF(!m_pType);
	CHECKF(idType != ID_NONE);
	CHECKF(CItem::IsType(idType, ITEMTYPE_eudemonEgg) || CItem::IsType(idType, ITEMTYPE_eudemon));

	m_pType	= ItemType()->QueryItemType(idType);
	IF_NOT(m_pType)
		return false;

	m_pEudemonData = CEudemonData::CreateNew();
	CHECKF(m_pEudemonData);
	IF_NOT(m_pEudemonData->Create(Database(), ID_NONE))
		return false;

	m_pEudemonData->SetInt(EUDEMONDATA_AVAILABLETIME,	pInfo->dwAvailabeTime);
	m_pEudemonData->SetInt(EUDEMONDATA_ITEM_TYPE,		pInfo->idType);
	m_pEudemonData->SetInt(EUDEMONDATA_OWNERID,			pInfo->idOwner);
	m_pEudemonData->SetInt(EUDEMONDATA_PLAYERID,		pInfo->idPlayer);
	m_pEudemonData->SetInt(EUDEMONDATA_POSITION,		pInfo->nPosition);
	m_pEudemonData->SetStr(EUDEMONDATA_NAME, m_pType->GetStr(ITEMTYPEDATA_NAME), _MAX_NAMESIZE);
	this->SetInt(ITEMDATA_ITEM_MONOPOLY, pInfo->ucMonopoly, false);

	IF_NOT(m_pEudemonData->InsertRecord())
		return false;

	m_id	= m_pEudemonData->GetInt(EUDEMONDATA_ID);
	return true;
}

bool CVirEudItemData::CreateByType(OBJID idType, OBJID idUser, int nPosition)
{
	CHECKF(!m_pEudemonData);
	CHECKF(!m_pType);
	CHECKF(idType != ID_NONE);
	CHECKF(CItem::IsType(idType, ITEMTYPE_eudemonEgg) || CItem::IsType(idType, ITEMTYPE_eudemon));

	m_pType	= ItemType()->QueryItemType(idType);
	IF_NOT(m_pType)
		return false;

	m_pEudemonData = CEudemonData::CreateNew();
	CHECKF(m_pEudemonData);
	IF_NOT(m_pEudemonData->Create(Database(), ID_NONE))
		return false;

	m_pEudemonData->SetInt(EUDEMONDATA_ITEM_TYPE,		idType);
	m_pEudemonData->SetInt(EUDEMONDATA_OWNERID,			idUser);
	m_pEudemonData->SetInt(EUDEMONDATA_PLAYERID,		idUser);
	m_pEudemonData->SetInt(EUDEMONDATA_POSITION,		nPosition);
	m_pEudemonData->SetStr(EUDEMONDATA_NAME, m_pType->GetStr(ITEMTYPEDATA_NAME), _MAX_NAMESIZE);

	IF_NOT(m_pEudemonData->InsertRecord())
		return false;

	m_id	= m_pEudemonData->GetInt(EUDEMONDATA_ID);
	return true;
}

bool CVirEudItemData::DeleteRecord()
{
	CHECKF(m_pEudemonData);
	CHECKF(m_pType);

	m_pEudemonData->DeleteRecord();
	if(CItem::IsType(m_pType->GetID(), ITEMTYPE_eudemon))
	{
		char	szSQL[1024];
		sprintf(szSQL, "DELETE FROM %s WHERE ownerid=%u LIMIT 1234567890", _TBL_MAGIC, GetID());
		Database()->ExecuteSQL(szSQL, true);
	}
	return true;
}

int CVirEudItemData::GetInt(ITEMDATA idx)
{
	CHECKF(m_pEudemonData);

	switch(idx)
	{
	case ITEMDATA_TYPE:				return m_pEudemonData->GetInt(EUDEMONDATA_ITEM_TYPE);
	case ITEMDATA_OWNERID:			return m_pEudemonData->GetInt(EUDEMONDATA_OWNERID);
	case ITEMDATA_PLAYERID:			return m_pEudemonData->GetInt(EUDEMONDATA_PLAYERID);
	case ITEMDATA_POSITION:			return m_pEudemonData->GetInt(EUDEMONDATA_POSITION);
	case ITEMDATA_AVAILABLETIME:	return m_pEudemonData->GetInt(EUDEMONDATA_AVAILABLETIME);
	case ITEMDATA_PLUNDER:			return m_pEudemonData->GetInt(EUDEMONDATA_PLUNDER);
	case ITEMDATA_ITEM_MONOPOLY:	return m_pEudemonData->GetInt(EUDEMONDATA_RELATIONSHIP) >> 24;
	}
	return 0;
}

LPCTSTR CVirEudItemData::GetStr(ITEMDATA idx)
{
	if(idx == ITEMDATA_NAME)
		return m_pEudemonData->GetStr(EUDEMONDATA_NAME);
	return "";
}

void CVirEudItemData::SetInt(ITEMDATA idx, int nData, bool bUpdate )
{
	CHECK(m_pEudemonData);

	switch(idx)
	{
	case ITEMDATA_TYPE:
		m_pEudemonData->SetInt(EUDEMONDATA_ITEM_TYPE, nData);
		break;
	case ITEMDATA_OWNERID:
		m_pEudemonData->SetInt(EUDEMONDATA_OWNERID, nData);
		break;
	case ITEMDATA_PLAYERID:
		m_pEudemonData->SetInt(EUDEMONDATA_PLAYERID, nData);
		break;
	case ITEMDATA_POSITION:
		if(nData == ITEMPOSITION_STORAGE)
		{
			char	szCallStack[1024];
			::SysLogSave("position", "Version:%u position:%u. %s", GetServerMajorVersion(), m_pEudemonData->GetInt(EUDEMONDATA_POSITION), ::DumpCallStack(6, szCallStack, NULL));
			return;
		}
		m_pEudemonData->SetInt(EUDEMONDATA_POSITION, nData);
		break;
	case ITEMDATA_AVAILABLETIME:
		m_pEudemonData->SetInt(EUDEMONDATA_AVAILABLETIME, nData);
		break;
	case ITEMDATA_PLUNDER:
		m_pEudemonData->SetInt(EUDEMONDATA_PLUNDER, nData);
		break;
	case ITEMDATA_ITEM_MONOPOLY:
		m_pEudemonData->SetInt(EUDEMONDATA_RELATIONSHIP, m_pEudemonData->GetInt(EUDEMONDATA_RELATIONSHIP) | (nData << 24));
		break;
	default:
		{
			char	szCallStack[1024] = "";
			LOGERROR("CVirEudItemData::SetInt [%u]:%u. %s", idx, nData, ::DumpCallStack(6, szCallStack, NULL));
		}
		return;
	}
	if(bUpdate)
		m_pEudemonData->Update();
}

void CVirEudItemData::SetStr(ITEMDATA idx, LPCTSTR szData, int nSize, bool bUpdate )
{
	if(idx == ITEMDATA_NAME)
	{
		m_pEudemonData->SetStr(EUDEMONDATA_NAME, szData, nSize);
		if(bUpdate)
			m_pEudemonData->Update();
		return;
	}
	ASSERT(!"CVirEudItemData::SetInt");
}

bool CVirEudItemData::GetInfo(ItemInfoStruct* pInfo)
{
	CHECKF(pInfo);
	CHECKF(m_pEudemonData);
	CHECKF(GetID() != ID_NONE);

	memset(pInfo, 0, sizeof(ItemInfoStruct));
	pInfo->id				= GetID();
	pInfo->idType			= m_pEudemonData->GetInt(EUDEMONDATA_ITEM_TYPE);
	pInfo->idOwner			= m_pEudemonData->GetInt(EUDEMONDATA_OWNERID);
	pInfo->idPlayer			= m_pEudemonData->GetInt(EUDEMONDATA_PLAYERID);
	pInfo->nPosition		= m_pEudemonData->GetInt(EUDEMONDATA_POSITION);
	pInfo->dwAvailabeTime	= m_pEudemonData->GetInt(EUDEMONDATA_AVAILABLETIME);
	pInfo->nPlunder			= m_pEudemonData->GetInt(EUDEMONDATA_PLUNDER);
	pInfo->ucMonopoly		= m_pEudemonData->GetInt(EUDEMONDATA_RELATIONSHIP) >> 24;
	::SafeCopy(pInfo->szName, m_pEudemonData->GetStr(EUDEMONDATA_NAME), _MAX_NAMESIZE);
	return true;
}

bool CVirEudItemData::SaveInfo()
{
	if(m_pEudemonData)
		m_pEudemonData->Update();
	return true;
}
