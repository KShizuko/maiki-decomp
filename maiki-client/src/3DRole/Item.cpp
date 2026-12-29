#include "basefunc.h"
#include "item.h"
#include "3DRoleData.h"
#include "3DGameMap.h"
#include "Hero.h"
#include "CorpsWar.h"
#include "FeatureHub.h"
#include "3DRoleDataEx.h"
#include "MyGameDataImp.h"

CItemData CItem::s_ItemData;

std::vector<CItem::PetDescribeInfo> CItem::s_setPetDescribe;
static char s_szRankName[64];
static char s_szMaskText[512];
static char s_szRequiredText[256];

CItem::CItem()
{
	m_nMaxAttackModify		=0;
	m_nMinAttackModify		=0;
	m_nDefenceModify		=0;
	m_nDexterityModify		=0;
	m_nDodgeModify			=0;
	m_nMagicAttackModify	=0;
	m_nMagicDefenceModify	=0;
	m_nFrameIndex			=0;
	m_dwWarGhostExp			=0;
	m_dwGemAtkType			=0;
	m_dwAvailabeTime		=0;
	m_dwGrow				=0;
	memset(m_dwData280, 0, sizeof(m_dwData280));
	m_dwData290				=0;
	memset(m_szMonsterName, 0, sizeof(m_szMonsterName));
	memset(m_szData294, 0, sizeof(m_szData294));
	m_dwData324				=0;
	m_dwData320				=0;
	m_dwData2A8				=0;
	m_dwData220				=0;
	memset(&m_infoType, 0, sizeof(ItemTypeInfo));
	s_setPetDescribe.clear();
	m_dwData318				=0;
	m_dwData340				=0;
	m_pEudemonInfo			=NULL;
	m_dwData390				=0;
	m_dwShopList			=0;
}
CItem::~CItem()
{
	s_setPetDescribe.clear();
	if(m_pEudemonInfo)
	{
		if(m_pEudemonInfo->m_pData0A8)
		{
			operator delete(m_pEudemonInfo->m_pData0A8);
			m_pEudemonInfo->m_pData0A8 = NULL;
		}
	}
	if(m_pEudemonInfo)
		delete m_pEudemonInfo;
	m_pEudemonInfo = NULL;
}
BOOL CItem::Create(OBJID idItem, OBJID idItemType)
{
	if(idItem == ID_NONE || idItemType == ID_NONE)
		return false;

	if(this->GetPackageType() == 1)
	{
		ItemTypeInfo infoOld = m_infoType;
		if(!s_ItemData.GetItemTypeInfo(idItemType, m_infoType))
			return false;
		m_infoType.usMagicAttack	= infoOld.usMagicAttack;
		m_infoType.usMaxAttack		= infoOld.usMaxAttack;
		m_infoType.usMinAttack		= infoOld.usMinAttack;
		m_infoType.uLuck			= infoOld.uLuck;
		m_infoType.ucMagic2			= infoOld.ucMagic2;
		m_infoType.usMagicDefence	= infoOld.usMagicDefence;
		m_infoType.usDefense		= infoOld.usDefense;
		m_infoType.ucGem1			= infoOld.ucGem1;
		m_infoType.ucMagic1			= infoOld.ucMagic1;
		m_infoType.usAmount			= infoOld.usAmount;
		m_infoType.ucMagic3			= infoOld.ucMagic3;
		m_infoType.usAmountLimit	= infoOld.usAmountLimit;
		m_infoType.ucStatus			= infoOld.ucStatus;
	}
	else if(!s_ItemData.GetItemTypeInfo(idItemType, m_infoType))
		return false;
	m_idItem = 	idItem;
	if(((m_infoType.uID%10000000)/10000 == 107 || (m_infoType.uID%10000000)/10000 == 108) && !m_pEudemonInfo)
	{
		m_pEudemonInfo = new EudemonInfo;
		this->InitEudemonInfo();
	}
	if(this->GetPackageType() == 1)
		return true;
	m_usOriginalAmountLimit = this->GetAmountLimit();
	m_usOriginalAmount = this->GetAmount();
	return true;
}
void CItem::InitEudemonInfo()
{
	if(!m_pEudemonInfo)
		return;
	m_pEudemonInfo->m_ucData05		= 0;
	m_pEudemonInfo->m_dwData274		= 0;
	m_pEudemonInfo->m_dwData14		= 0;
	m_pEudemonInfo->m_dwData18		= 0;
	m_pEudemonInfo->m_bMonsterDie	= 0;
	m_pEudemonInfo->m_dwData31C		= 1;
	m_pEudemonInfo->m_dwData2AC		= 0;
	m_pEudemonInfo->m_dwData2B0		= 0;
	m_pEudemonInfo->m_ucData2B4		= 0;
	m_pEudemonInfo->m_ucData2B5		= 0;
	for(int i = 0; i < 4; i++)
		m_pEudemonInfo->m_dwData2B8[i]	= 0;
	for(int j = 0; j < 7; j++)
		m_pEudemonInfo->m_usData2C8[j]	= 0;
	for(int k = 0; k < 7; k++)
		m_pEudemonInfo->m_usData2E4[k]	= 0;
	m_pEudemonInfo->m_usData278		= 0;
	m_pEudemonInfo->m_usData2E4[7]	= 0;
	m_pEudemonInfo->m_dwData80		= 0;
	m_pEudemonInfo->m_pData0A8		= NULL;
	m_pEudemonInfo->m_dwData24		= 0;
	m_pEudemonInfo->m_dwData0AC		= 0;
	m_pEudemonInfo->m_dwData28		= 0;
	m_pEudemonInfo->m_dwData2C		= 0;
	m_pEudemonInfo->m_dwData30		= 0;
	m_pEudemonInfo->m_dwData34		= 0;
	memset(m_pEudemonInfo->m_usData2F4, 0, sizeof(m_pEudemonInfo->m_usData2F4));
	m_pEudemonInfo->m_dwData0B4		= 0;
}
int	CItem::GetSort()
{
	return CItem::ItemGetSort(m_infoType.uID);
}
int	CItem::GetSubType()
{
	return CItem::ItemGetSubType(m_infoType.uID);
}
DWORD CItem::GetSellPrice()
{
	if(this->GetAmountLimit() == 0)
		return 0;

	int nAmount = this->GetAmount();
	if (nAmount > this->GetAmountLimit())
		nAmount = this->GetAmountLimit();

	DWORD dwPrice = this->GetPrice();
	dwPrice = dwPrice + MulDiv(dwPrice, this->GetQuality()*5, 100)
				+ MulDiv(dwPrice, (this->GetAddition()/10)*5, 100)
				+ MulDiv(dwPrice, this->GetLucky()*5, 100);
	dwPrice = MulDiv(dwPrice/3, nAmount, this->GetOriginalAmount());

	const int UNIDENT_SALE_FEE = 1;
	if(this->TestStatus(_ITEM_STATUS_NOT_IDENT))
		dwPrice = UNIDENT_SALE_FEE;

	return dwPrice;
}

DWORD CItem::GetRepairCost()
{
	if( this->GetAmountLimit() == this->GetAmount())
		return 0;
	int nRecoverDurability = __max(0,  this->GetAmountLimit() - this->GetAmount());
	int nRepairCost	= 0;
	if(this->GetAmountLimit() > 0)
		nRepairCost	= (DWORD)(this->GetPrice() * nRecoverDurability) / this->GetAmountLimit() / 2;

	return __max(1, nRepairCost);
}

DWORD CItem::GetWeaponSkillType ()
{
	if (ITEMSORT_WEAPON_SINGLE_HAND != this->GetSort()
			&& ITEMSORT_WEAPON_DOUBLE_HAND != this->GetSort()
			&& ITEMSORT_SHIELD != this->GetSort())
		return 0;

	return (this->GetTypeID()%1000000)/1000;
}

int CItem::ItemGetSort (OBJID idType)
{
	int nType = ITEMSORT_INVALID;
	switch((idType%10000000)/100000)
	{
	case 10:
		nType = ITEMSORT_EXPEND;
		break;

	case 1:
		{
			switch((idType%1000000)/10000)
			{
			case 11:
				nType = ITEMSORT_HELMET;
				break;
			case 12:
				nType = ITEMSORT_NECKLACE;
				break;
			case 13:
				nType = ITEMSORT_ARMOR;
				break;
			case 14:
				nType = ITEMSORT_TREASURE;
				break;
			case 15:
				nType = ITEMSORT_RING;
				break;
			case 16:
				nType = ITEMSORT_SHOES;
				break;
			case 19:
				nType = 14;
				break;
			}
		}
		break;

	case 2:
		nType = 15;
		break;

	case 4:
		nType = ITEMSORT_WEAPON_SINGLE_HAND;
		break;

	case 5:
		nType = ITEMSORT_WEAPON_DOUBLE_HAND;
		break;
	case 6:
		nType = ITEMSORT_MOUNT;
		break;
	case 7:
		nType = ITEMSORT_OTHER;
		break;
	case 8:
		nType = 13;
		break;

	case 9:
		nType = ITEMSORT_SHIELD;
		break;
	}

	return nType;
}

int CItem::ItemGetSubType(OBJID idType)
{
	int nType = EXPEND_INVALID;
	switch((idType%10000000)/100000)
	{
	case 7:
	case 8:
	case 10:
		nType = (idType%100000);
		break;

	case 4:
	case 5:
		nType = (idType%100000);
		break;
	}

	return nType;
}

unsigned short CItem::GetMagicDefence()
{
	return m_infoType.usMagicDefence;
}
char* CItem::GetDesc()
{
	return m_infoType.szDesc;
}
void	CItem::SetBoothSellPrice(DWORD dwPrice)
{
	m_dwSellPrice = dwPrice;
}
DWORD	CItem::GetBoothSellPrice()
{
	return m_dwSellPrice;
}
void	CItem::SetOwnerID(OBJID idOwner)
{
	m_idOwner = idOwner;
}
BOOL	CItem::IsNonsuchItem(OBJID idItemType)
{
	if ((idItemType / 100000 ) < 10 && !( idItemType >= 700000 && idItemType <= 800000) && idItemType%10 == 9)
		return true;
	return false;
}
void	CItem::SetStatus(unsigned char ucStatus)
{
	m_infoType.ucStatus = ucStatus;
}
BOOL	CItem::TestStatus(unsigned char ucStatus)
{
	if ( m_infoType.ucStatus == 0  && ucStatus == 0)
		return true;

	return m_infoType.ucStatus & ucStatus;
}
BOOL	CItem::TestData270(unsigned short usMask)
{
	if ( !m_pEudemonInfo )
		return 0;
	if ( m_pEudemonInfo->m_usData270 == 0  && usMask == 0)
		return true;

	return m_pEudemonInfo->m_usData270 & usMask;
}
BOOL  CItem::TestTarget(unsigned short usTarget)
{
	if (usTarget== TARGET_NONE)
	{
		if (this->GetTarget() == TARGET_NONE)
			return TRUE;
		else
			return FALSE;
	}
	else
		return ((this->GetTarget()&usTarget) == usTarget);
}
BOOL CItem::TestMonopolyItem(unsigned char ucMonopoly)
{
	if (ucMonopoly == 0)
	{
		if (this->GetMonopoly() == 0)
			return TRUE;
		else
			return FALSE;
	}
	else
	    return ((this->GetMonopoly()&ucMonopoly) == ucMonopoly);
}
void	CItem::ShowMiniItem(int nX, int nY , BOOL bScale, int nSize, unsigned short usFixSize)
{
	char szAni[256] = "";
	sprintf(szAni, "%u", this->GetTypeID());

	IAni* pAni = RoleDataQuery()->GetItemMinIcon(this->GetTypeID());
	if (!pAni)
		return;
	int nFrame = 0;
	if(pAni->GetFrameAmount() > 1)
	{
		int nAmount = pAni->GetFrameAmount();
		nFrame = (::TimeGet()/100)%nAmount;
	}
	CMyBitmap* pBmp = pAni->GetFrame(nFrame);
	if(!pBmp)
		return;
	CMySize sizeBmp;
	pBmp->GetSize(sizeBmp.iWidth, sizeBmp.iHeight);
	if (nSize != -1)
	{
		int nPercent = 100;
		if(sizeBmp.iWidth)
			nPercent = nSize*100/sizeBmp.iWidth;
		pBmp->ShowEx(nX, nY , NULL, sizeBmp.iWidth*nPercent/100, sizeBmp.iHeight*nPercent/100);
	}
	else if (bScale)
	{
		pBmp->ShowEx(nX, nY , NULL, sizeBmp.iWidth/2, sizeBmp.iHeight/2);
	}
	else
		pBmp->ShowEx(nX, nY , NULL, usFixSize, usFixSize);
}
int	CItem::GetQuality(void)
{
	return (this->GetTypeID()/1000000000)*10 + (this->GetTypeID()%10);
}
int	CItem::GetPackageType()
{
	if(this->GetSort() != ITEMSORT_EXPEND)
		return 0;
	if((this->GetSubType()/10000)*10000 == ITEMTYPE_EUDEMON)
		return 1;
	if((this->GetSubType()/10000)*10000 == ITEMTYPE_EUDEMONEGG)
		return 2;
	return 0;
}
int	CItem::GetSoulPackageType()
{
	if(this->GetSort() == ITEMSORT_EXPEND)
	{
		if(this->GetSubType()/1000*1000 == ITEMTYPE_GHOSTGEM_ACTIVE_ATK ||
			this->GetSubType()/1000*1000 == ITEMTYPE_GHOSTGEM_PASSIVE_ATK ||
			this->GetSubType()/1000*1000 == ITEMTYPE_GHOSTGEM_EUDEMON ||
			this->GetSubType()/1000*1000 == ITEMTYPE_GHOSTGEM_RELEASE ||
			this->GetSubType()/1000*1000 == ITEMTYPE_GHOSTGEM_TRACE ||
			this->GetSubType()/1000*1000 == ITEMTYPE_GHOSTGEM_PROTECTIVE ||
			this->GetSubType()/1000*1000 == ITEMTYPE_GHOSTGEM_SPECIAL	||
			this->GetSubType()/1000*1000 == ITEMTYPE_GHOSTGEM_INVITE)
			return 3;
	}
	return 0;
}
char* CItem::GetMonsterName()
{
	if(m_pEudemonInfo && m_szMonsterName && strlen(m_szMonsterName)>0)
		return m_szMonsterName;
	else
		return this->GetName();
}
BOOL CItem::IsEquipment()
{
	return CItem::IsEquipmentSort(this->GetSort());
}
BOOL CItem::IsEquipmentSort(int nSort)
{
	return nSort == ITEMSORT_HELMET || nSort == ITEMSORT_NECKLACE || nSort == ITEMSORT_ARMOR || nSort == ITEMSORT_TREASURE
		|| nSort == ITEMSORT_WEAPON_SINGLE_HAND || nSort == ITEMSORT_SHIELD || nSort == ITEMSORT_RING || nSort == ITEMSORT_SHOES || nSort == 14;
}
const char* CItem::GetRequiredText()
{
	ItemTypeInfo info;
	if(!s_ItemData.GetItemTypeInfo(m_infoType.uID, info))
		return NULL;
	const char* pszProfession = g_objHero.GetProfessionalName(info.ucRequiredProfession);
	struct { char szLevel[5]; char cPad0[3]; char szProfession[10]; char cPad1[2]; } objText;
	memset(&objText, 0, sizeof(objText));
	bool bHasProfession = false;
	if(0 != strcmp(pszProfession, "ERROR"))
	{
		strcpy(objText.szProfession, pszProfession);
		bHasProfession = true;
	}
	if(info.ucRequiredLevel)
		sprintf(objText.szLevel, GameDataSetQuery()->GetStr(10083), info.ucRequiredLevel);
	else if(!bHasProfession)
		strcpy(objText.szLevel, GameDataSetQuery()->GetStr(10075));
	sprintf(s_szRequiredText, "%s%s", objText.szLevel, objText.szProfession);
	return s_szRequiredText;
}
BOOL CItem::IsExpendOr13()
{
	return this->GetSort() == ITEMSORT_EXPEND || this->GetSort() == 13;
}
void CItem::SetMonsterDie(BOOL bDie)
{
	if(!m_pEudemonInfo)
		return;
	m_pEudemonInfo->m_bMonsterDie = bDie;
	if((m_infoType.uID%10000000)/10000 == 107 && m_pEudemonInfo->m_bMonsterDie && g_objHero.GetLev() <= 15)
		::PostCmd(0x4D7, this->GetID());
	if((m_infoType.uID%10000000)/10000 == 107 && (g_objGameMap.GetType() & 0x80) && !CorpsWarQuery()->GetState())
	{
		if(m_pEudemonInfo->m_bMonsterDie)
			CorpsWarQuery()->AddRequest(this->GetID());
		else
			CorpsWarQuery()->DelRequest(this->GetID());
	}
}
void CItem::ShowExpBall(int nX, int nY, int nWidth, int nHeight)
{
	int nLevel = (int)m_dwData318/10000;
	char szTitle[64];
	if(nLevel < 25)
		strcpy(szTitle, "ball00");
	else if(nLevel < 50)
		strcpy(szTitle, "ball25");
	else if(nLevel < 75)
		strcpy(szTitle, "ball50");
	else if(nLevel < 100)
		strcpy(szTitle, "ball75");
	else
		strcpy(szTitle, "ball100");
	char szAni[60] = "";
	if(!this->IsSpecialExpball())
	{
		strcpy(szAni, "EXP");
		strcat(szAni, szTitle);
	}
	else
		strcpy(szAni, szTitle);
	IAni* pAni = GameDataSetQuery()->GetDataAni("ani/Control.ANI", szAni, EXIGENCE_IMMEDIATE, 30*1000);
	if(!pAni)
		return;
	int nPercent = 100;
	CMyBitmap* pBmp = pAni->GetFrame(0);
	if(!pBmp)
		return;
	if(nWidth && nHeight && pBmp->GetWidth())
		nPercent = nWidth*100/pBmp->GetWidth();
	pBmp->ShowEx(nX, nY, NULL, pBmp->GetWidth()*nPercent/100, pBmp->GetHeight()*nPercent/100);
}
bool CItem::HasMagicSlot()
{
	if(!m_pEudemonInfo)
		return false;
	unsigned char ucSlot[5] = {m_infoType.ucMagic1, m_infoType.ucMagic2, m_infoType.ucMagic3, m_pEudemonInfo->m_ucData2B4, m_pEudemonInfo->m_ucData2B5};
	for(int i = 0; i < 5; i++)
	{
		if(ucSlot[i] != 0 && ucSlot[i] != 0xFF)
			return true;
	}
	return false;
}
bool CItem::TestSlot(unsigned short usValue)
{
	if(usValue == 0)
		return false;
	if(!m_pEudemonInfo)
		return false;
	return usValue == m_infoType.ucGem1 || usValue == m_infoType.ucMagic1 || usValue == m_infoType.ucMagic2
		|| usValue == m_infoType.ucMagic3 || usValue == m_pEudemonInfo->m_ucData2B4 || usValue == m_pEudemonInfo->m_ucData2B5;
}
const char* CItem::GetRankName()
{
	if(!m_pEudemonInfo || (m_infoType.uID%10 == 0 && m_pEudemonInfo->m_dwData274 == 0))
	{
		strncpy(s_szRankName, GameDataSetQuery()->GetStr(140001), 0x3F);
		return s_szRankName;
	}
	if((int)m_pEudemonInfo->m_dwData2B0 >= 100)
	{
		_snprintf(s_szRankName, 0x3F, GameDataSetQuery()->GetStr(120107), (int)m_pEudemonInfo->m_dwData2B0/100);
		return s_szRankName;
	}
	return (const char*)RoleDataQuery()->GetGradeInfo(m_pEudemonInfo->m_dwData2B0);
}
char* CItem::GetPetDescribe(unsigned char ucIndex, char* pszBuffer)
{
	if(ucIndex >= 6)
	{
		strcpy(pszBuffer, "NULL");
		return pszBuffer;
	}
	PetDescribeInfo info;
	for(unsigned int i = 0; i < s_setPetDescribe.size(); i++)
	{
		info = s_setPetDescribe[i];
		if(info.idType == m_infoType.uID)
		{
			strcpy(pszBuffer, info.setLine[ucIndex]);
			return pszBuffer;
		}
	}
	info.setLine.clear();
	info.idType = m_infoType.uID;
	const char szIniFile[] = "ini/PetDescribe.ini";
	char szTitle[64];
	sprintf(szTitle, "%d", m_infoType.uID);
	for(int j = 1; j <= 6; j++)
	{
		char* pszLine = new char[0x100];
		memset(pszLine, 0, 0x100);
		char szSubTitle[64];
		sprintf(szSubTitle, "Describe%d", j);
		if(!::GetPrivateProfileStringA(szTitle, szSubTitle, "", pszLine, 0xFF, szIniFile))
		{
			::LogMsg("Get PetType(%d) Describe Error", m_infoType.uID);
			sprintf(pszLine, "NULL");
		}
		pszLine[0xFF] = 0;
		::ReplaceString(pszLine, '~', ' ');
		info.setLine.push_back(pszLine);
	}
	s_setPetDescribe.push_back(info);
	sprintf(pszBuffer, info.setLine[ucIndex]);
	return pszBuffer;
}
CItem::CItem(const CItem& item)
{
	memcpy(this, &item, sizeof(CItem));
	if(item.m_pEudemonInfo)
	{
		m_pEudemonInfo = new EudemonInfo;
		memcpy(m_pEudemonInfo, item.m_pEudemonInfo, sizeof(EudemonInfo));
		if(item.m_pEudemonInfo->m_pData0A8)
		{
			m_pEudemonInfo->m_pData0A8 = operator new(0x18);
			memcpy(m_pEudemonInfo->m_pData0A8, item.m_pEudemonInfo->m_pData0A8, 0x18);
		}
	}
}
void CItem::SetRecord0A8(const void* pRecord)
{
	if(!m_pEudemonInfo)
		return;
	if(!m_pEudemonInfo->m_pData0A8)
		m_pEudemonInfo->m_pData0A8 = operator new(0x18);
	if(pRecord)
		memcpy(m_pEudemonInfo->m_pData0A8, pRecord, 0x18);
}
void* CItem::GetRecord0A8()
{
	return m_pEudemonInfo ? m_pEudemonInfo->m_pData0A8 : NULL;
}
void CItem::FreeRecord0A8()
{
	if(!m_pEudemonInfo)
		return;
	if(m_pEudemonInfo->m_pData0A8)
		operator delete(m_pEudemonInfo->m_pData0A8);
	m_pEudemonInfo->m_pData0A8 = NULL;
}
BOOL CItem::TestData390(DWORD dwMask)
{
	return (m_dwData390 & dwMask) != 0;
}
BOOL CItem::HasData390()
{
	return this->TestData390(1) || this->TestData390(2);
}
const char* CItem::GetMaskText(int nIndex)
{
	memset(s_szMaskText, 0, sizeof(s_szMaskText));
	DWORD dwMask = m_dwData390;
	if(dwMask & 1)
		dwMask = 1;
	if(dwMask & 2)
		dwMask = 2;
	if(dwMask & 0x1000000)
		dwMask = 0x1000000;
	if(dwMask & 0x2000000)
		dwMask = 0x2000000;
	switch(nIndex)
	{
	case 1: case 2: case 3: case 4: case 5: case 8: case 9: case 10: case 11:
		{
			int nClass = (m_infoType.uID%10000000)/10000;
			if(nClass == 107)
				strcpy(s_szMaskText, GameDataSetQuery()->GetStr(170016));
			else if(nClass == 108)
				strcpy(s_szMaskText, GameDataSetQuery()->GetStr(170015));
			else
				strcpy(s_szMaskText, GameDataSetQuery()->GetStr(170014));
			if(dwMask == 1 || dwMask == 0x1000000)
				strcat(s_szMaskText, GameDataSetQuery()->GetStr(170017));
			else if(dwMask == 2 || dwMask == 0x2000000)
				strcat(s_szMaskText, GameDataSetQuery()->GetStr(170018));
			switch(nIndex)
			{
			case 1:		strcat(s_szMaskText, GameDataSetQuery()->GetStr(170023));	break;
			case 2:		strcat(s_szMaskText, GameDataSetQuery()->GetStr(170021));	break;
			case 3:		strcat(s_szMaskText, GameDataSetQuery()->GetStr(170022));	break;
			case 4:		strcat(s_szMaskText, GameDataSetQuery()->GetStr(170019));	break;
			case 5:		strcat(s_szMaskText, GameDataSetQuery()->GetStr(170020));	break;
			case 8:		strcat(s_szMaskText, GameDataSetQuery()->GetStr(170027));	break;
			case 9:		strcat(s_szMaskText, GameDataSetQuery()->GetStr(170028));	break;
			case 10:	strcat(s_szMaskText, GameDataSetQuery()->GetStr(170029));	break;
			case 11:	strcat(s_szMaskText, GameDataSetQuery()->GetStr(170030));	break;
			}
		}
		break;
	case 6: case 7:
		if(dwMask == 1 || dwMask == 0x1000000)
			strcpy(s_szMaskText, GameDataSetQuery()->GetStr(170017));
		else if(dwMask == 2 || dwMask == 0x2000000)
			strcpy(s_szMaskText, GameDataSetQuery()->GetStr(170026));
		if(nIndex == 6)
			strcat(s_szMaskText, GameDataSetQuery()->GetStr(170025));
		else
			strcat(s_szMaskText, GameDataSetQuery()->GetStr(170024));
		break;
	}
	return s_szMaskText;
}
static BOOL ItemTypeIsClass(const char* pszClass, OBJID idType)
{
	return MyGameDataImpQuery()->IsItemTypeOfClass(pszClass, idType);
}
#define ITEM_CLASS_TEST(func, cls)	BOOL CItem::func() { return ItemTypeIsClass(cls, m_infoType.uID); }
ITEM_CLASS_TEST(IsExpball,				"Expball")
ITEM_CLASS_TEST(IsSpecialExpball,		"SpecialExpball")
ITEM_CLASS_TEST(IsExpBallGift,			"ExpBallGift")
ITEM_CLASS_TEST(IsExpcrystal,			"Expcrystal")
ITEM_CLASS_TEST(IsExpcrystalGift,		"ExpcrystalGift")
ITEM_CLASS_TEST(IsMedicaEudStar,		"MedicaEudStar")
ITEM_CLASS_TEST(IsMoonBoxCommon,		"MoonBoxCommon")
ITEM_CLASS_TEST(IsMoonBoxEx,			"MoonBoxEx")
ITEM_CLASS_TEST(IsMedicaAttribute,		"MedicaAttribute")
ITEM_CLASS_TEST(IsMedicaEletric,		"MedicaEletric")
ITEM_CLASS_TEST(IsMedicaEudRelive,		"MedicaEudRelive")
ITEM_CLASS_TEST(IsPlantEudSminar,		"PlantEudSminar")
ITEM_CLASS_TEST(IsSpecialExpBallGift,	"SpecialExpBallGift")
ITEM_CLASS_TEST(IsEudLock,				"EudLock")
ITEM_CLASS_TEST(IsEudBinder,			"EudBinder")
ITEM_CLASS_TEST(IsReleaseEudBinder,		"ReleaseEudBinder")
ITEM_CLASS_TEST(IsDragonBall,			"DragonBall")
ITEM_CLASS_TEST(IsShootingStar,			"ShootingStar")
ITEM_CLASS_TEST(IsSoulStoneClass,		"SoulStone")
ITEM_CLASS_TEST(IsDragonHeart,			"DragonHeart")
ITEM_CLASS_TEST(IsSoulking,				"Soulking")
ITEM_CLASS_TEST(IsMagicSoulHeart,		"MagicSoulHeart")
ITEM_CLASS_TEST(IsAddEudRebornTimes,	"AddEudRebornTimes")
ITEM_CLASS_TEST(IsMemoryStone,			"MemoryStone")
ITEM_CLASS_TEST(IsMagicWafer,			"MagicWafer")
ITEM_CLASS_TEST(IsGuardBaby,			"GuardBaby")
ITEM_CLASS_TEST(IsRebuildCurseGrass,	"RebuildCurseGrass")
ITEM_CLASS_TEST(IsRebuildLuckGrass,		"RebuildLuckGrass")
ITEM_CLASS_TEST(IsKillCounting,			"KillCounting")
ITEM_CLASS_TEST(IsSpellEudScore,		"SpellEudScore")
ITEM_CLASS_TEST(IsSpellEquipIdenty,		"SpellEquipIdenty")
ITEM_CLASS_TEST(IsSpellQueryTrade,		"SpellQueryTrade")
ITEM_CLASS_TEST(Is2ExpDrug,				"2ExpDrug")
ITEM_CLASS_TEST(Is3ExpDrug,				"3ExpDrug")
ITEM_CLASS_TEST(IsSynWarRebornItem,		"SynWarRebornItem")
ITEM_CLASS_TEST(IsAliveSoulStoneClass,	"AliveSoulStone")
ITEM_CLASS_TEST(IsImproveSoulStoneClass,"ImproveSoulStone")
ITEM_CLASS_TEST(IsChipItem,				"ChipItem")
ITEM_CLASS_TEST(IsFlower,				"Flower")
ITEM_CLASS_TEST(IsFirework,				"Firework")
ITEM_CLASS_TEST(IsKnowledgeGained,		"KnowledgeGained")
ITEM_CLASS_TEST(IsMoneyBag,				"MoneyBag")
ITEM_CLASS_TEST(IsEquipReleaseBind,		"EquipReleaseBind")
ITEM_CLASS_TEST(IsSoulDrug,				"SoulDrug")
ITEM_CLASS_TEST(IsUseToPlayer,			"UseToPlayer")
#undef ITEM_CLASS_TEST
BOOL CItem::IsEquipBinder()
{
	return ItemTypeIsClass("EquipBinder", m_infoType.uID) != 0;
}
BOOL CItem::IsChatEffect()
{
	return ItemTypeIsClass("ChatEffect", m_infoType.uID) != 0;
}
BOOL CItem::TestKillCounting()
{
	return this->IsKillCounting();
}
int CItem::GetPlantbookType()
{
	if(ItemTypeIsClass("PrimaryEudPlantbook", m_infoType.uID))
		return 1;
	return ItemTypeIsClass("AdvancedEudPlantbook", m_infoType.uID) ? 2 : 0;
}
BOOL CItem::IsChatEffectExpired()
{
	if(!this->IsChatEffect())
		return TRUE;
	struct tm* pTm = ::ServerTime();
	int nToday = (pTm->tm_year*100 + pTm->tm_mon + 190001)*100 + pTm->tm_mday;
	return nToday > (int)m_dwAvailabeTime;
}
int CItem::GetAdditionAttackMax()
{
	ItemAdditionInfo info;
	return s_ItemData.GetItemAdditionInfo(m_infoType.uID, m_infoType.ucMagic3, info) ? info.nAttackMax : 0;
}
int CItem::GetAdditionMAttackMax()
{
	ItemAdditionInfo info;
	return s_ItemData.GetItemAdditionInfo(m_infoType.uID, m_infoType.ucMagic3, info) ? info.nMAttackMax : 0;
}
int CItem::GetAdditionDefense()
{
	ItemAdditionInfo info;
	return s_ItemData.GetItemAdditionInfo(m_infoType.uID, m_infoType.ucMagic3, info) ? info.nDefense : 0;
}
int CItem::GetAdditionMDef()
{
	ItemAdditionInfo info;
	return s_ItemData.GetItemAdditionInfo(m_infoType.uID, m_infoType.ucMagic3, info) ? info.nMDef : 0;
}
BOOL CItem::IsListedType()
{
	OBJID idType = m_infoType.uID;
	if(idType >= 1071420 && idType <= 1071422)	return TRUE;
	if(idType >= 1079420 && idType <= 1079422)	return TRUE;
	if(idType >= 1071520 && idType <= 1071522)	return TRUE;
	if(idType >= 1079520 && idType <= 1079522)	return TRUE;
	return idType == 1081420 || idType == 1081520 || idType == 729060 || idType == 729061;
}
int CItem::GetPriceValue()
{
	if((m_infoType.uID%10000000)/10000 == 107)
	{
		int nData = m_pEudemonInfo ? (int)m_pEudemonInfo->m_dwData2B0 : 0;
		return RoleDataQueryEx()->GetItemPrice3(m_infoType.uID, nData/100);
	}
	if(this->IsEquipment())
		return RoleDataQueryEx()->GetItemPrice2(m_infoType.uID, m_infoType.ucGem1, m_infoType.ucGem2, m_infoType.ucMagic3);
	return RoleDataQueryEx()->GetItemPrice1(m_infoType.uID);
}
BOOL CItem::IsType9899()
{
	return CItem::TypeIs9899(m_infoType.uID);
}
BOOL CItem::IsType7071()
{
	return CItem::TypeIs7071(m_infoType.uID);
}
BOOL CItem::IsType7073()
{
	return CItem::TypeIs7073(m_infoType.uID);
}
BOOL CItem::TypeIs9899(OBJID idType)
{
	OBJID idSub = idType/10%100;
	return idSub == 99 || idSub == 98;
}
BOOL CItem::TypeIs7071(OBJID idType)
{
	OBJID idSub = idType/10%100;
	return idSub == 70 || idSub == 71 || idSub == 46;
}
BOOL CItem::TypeIs7073(OBJID idType)
{
	OBJID idSub = idType/10%100;
	return idSub == 70 || idSub == 71 || idSub == 72 || idSub == 73 || idSub == 46 || idSub == 56;
}
unsigned short CItem::GetData7EIndex()
{
	if(!m_pEudemonInfo)
		return 0;
	DWORD dwBit[11] = {0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000};
	DWORD dwData = m_pEudemonInfo->m_usData2E4[7];
	for(int i = 0; i < 11; i++)
	{
		if(dwBit[i] & dwData)
			return (unsigned short)(i + 1);
	}
	return 0;
}
bool CItem::TestData340(int nMode)
{
	if(nMode == 2)
		return m_dwData340 == 1;
	if(nMode == 1)
		return m_dwData340 == 0;
	if(nMode == 4 && m_dwData340 != 1 && m_dwData340 != 0)
		return true;
	return false;
}
void CItem::GetDate340(DWORD* pdwYear, DWORD* pdwMonth, DWORD* pdwDay)
{
	DWORD dwDate = m_dwData340/10000;
	*pdwYear	= dwDate/10000;
	*pdwMonth	= dwDate%10000/100;
	*pdwDay		= dwDate%100;
}
BOOL CItem::IsRecommendEquipment()
{
	if(!this->IsEquipment() || !this->TestData340(1) || this->TestStatus(0x40))
		return FALSE;
	if(FeatureHubQuery()->TestData2F4(0xFF) || this->HasData390())
		return FALSE;
	int nScore;
	switch(this->GetQuality())
	{
	case 1:		nScore = 10;	break;
	case 2:		nScore = 30;	break;
	case 3:		nScore = 80;	break;
	case 4:		nScore = 150;	break;
	default:	nScore = 5;		break;
	}
	if(m_infoType.ucGem1)
	{
		if(!m_infoType.ucGem2)
			nScore += 100;
		if(m_infoType.ucGem2)
			nScore += 200;
	}
	if(m_infoType.ucMagic3 >= 9 && m_infoType.ucMagic3 < 0x0C)
		nScore += 50;
	else if(m_infoType.ucMagic3 >= 0x0C && m_infoType.ucMagic3 < 0xFF)
		nScore += 100;
	return nScore >= 200;
}
BOOL CItem::IsBestEquipment()
{
	if(!this->IsEquipment())
		return FALSE;
	if(g_objHero.GetProfession() != m_infoType.ucRequiredProfession || this->GetSort() == 14)
		return FALSE;
	int nCount = 0;
	DWORD dwMax = 1;
	int nPosition[6] = {1, 2, 3, 4, 7, 8};
	for(int i = 0; i < 6; i++)
	{
		CItem* pItem = g_objHero.GetEquipment(nPosition[i]);
		if(!pItem || g_objHero.GetProfession() != pItem->m_infoType.ucRequiredProfession || pItem->GetSort() != this->GetSort())
			continue;
		if((DWORD)pItem->GetPriceValue() > dwMax)
		{
			dwMax = (DWORD)pItem->GetPriceValue();
			nCount = 1;
		}
		else if((DWORD)pItem->GetPriceValue() == dwMax)
			nCount++;
	}
	int nAmount = g_objHero.GetItemAmount(PACKAGE_BAG);
	for(int j = 0; j < nAmount; j++)
	{
		CItem* pItem = g_objHero.GetItemByIndex(j, PACKAGE_BAG);
		if(!pItem || !pItem->IsEquipment() || pItem->GetSort() == 14)
			continue;
		if(g_objHero.GetProfession() != pItem->m_infoType.ucRequiredProfession || pItem->GetSort() != this->GetSort())
			continue;
		if((DWORD)pItem->GetPriceValue() > dwMax)
		{
			dwMax = (DWORD)pItem->GetPriceValue();
			nCount = 1;
		}
		else if((DWORD)pItem->GetPriceValue() == dwMax)
			nCount++;
	}
	return nCount == 1 && (DWORD)this->GetPriceValue() == dwMax;
}
int CItem::Level0B4(int nValue)
{
	if(nValue <= 0)
		return 0;
	if(nValue <= 300)
		return 1;
	return (nValue > 600) + 2;
}
int CItem::GetLevel0B4()
{
	return this->Level0B4(this->GetData0B4());
}
int CItem::GetRankLevel()
{
	if(!m_pEudemonInfo)
		return 0;
	int nData = (int)m_pEudemonInfo->m_dwData2B0;
	if(this->IsType9899())
	{
		if(nData >= 4500)	return 3;
		if(nData >= 4000)	return 2;
		if(nData >= 3500)	return 1;
		return 0;
	}
	if(nData >= 3500)	return 3;
	if(nData >= 2000)	return 2;
	if(m_pEudemonInfo && (int)m_pEudemonInfo->m_dwData274 >= 5)
		return 1;
	return 0;
}
BOOL CItem::TestRankLevel()
{
	if(!m_pEudemonInfo)
		return FALSE;
	int nData = (int)m_pEudemonInfo->m_dwData2B0;
	int nLimit = m_infoType.usAmountLimit;
	DWORD dwData0B4 = m_pEudemonInfo->m_dwData0B4;
	if(this->IsType9899())
	{
		if(dwData0B4 < 300)		return nData >= 3500 && nLimit >= 70;
		if(dwData0B4 < 600)		return nData >= 4000 && nLimit >= 70;
		if(dwData0B4 < 900)		return nData >= 4500 && nLimit >= 70;
		if(dwData0B4 < 1000)	return nData >= 5500 && nLimit >= 70;
		return FALSE;
	}
	if(dwData0B4 < 300)		return m_pEudemonInfo && (int)m_pEudemonInfo->m_dwData274 >= 5 && nLimit >= 50;
	if(dwData0B4 < 600)		return nData >= 2000 && nLimit >= 70;
	if(dwData0B4 < 900)		return nData >= 3500 && nLimit >= 70;
	if(dwData0B4 < 1000)	return nData >= 5500 && nLimit >= 70;
	return FALSE;
}
void CItem::GetPetLevelText(int nType, char* pszBuffer)
{
	if(nType != 0x10 && nType != 0x20 && nType != 0x40)
		return;
	int nLevel = this->GetLevel0B4();
	char szText[256] = "";
	switch(nLevel)
	{
	case 0:	strcpy(szText, "PetNo");		break;
	case 1:	strcpy(szText, "PetInside");	break;
	case 2:	strcpy(szText, "PetFormer");	break;
	case 3:	strcpy(szText, "PetGold");		break;
	}
	sprintf(pszBuffer, "%s%d", szText, nType);
}
DWORD CItem::GetTypeData26C()
{
	ItemTypeInfo info;
	if(!s_ItemData.GetItemTypeInfo(m_infoType.uID, info))
		return 0;
	return info.dwData26C;
}
void CItem::SetData7EBit(int nBit, bool bSet)
{
	unsigned short usMask = (unsigned short)(0x10 << (nBit - 1));
	if(bSet)
		m_pEudemonInfo->m_usData2E4[7] |= usMask;
	else
		m_pEudemonInfo->m_usData2E4[7] &= ~usMask;
}
void CItem::ShowControlAni(int nX, int nY, const char* pszTitle, BOOL bHalf, int nSize, unsigned short usFixSize)
{
	extern char	g_strControlAni[32];
	if(!pszTitle)
		return;
	IAni* pAni = GameDataSetQuery()->GetDataAni(g_strControlAni, pszTitle, EXIGENCE_IMMEDIATE, 30*1000);
	if(!pAni)
		return;
	CMyBitmap* pBmp = pAni->GetFrame(0);
	if(!pBmp)
		return;
	CMySize sizeBmp;
	pBmp->GetSize(sizeBmp.iWidth, sizeBmp.iHeight);
	if(nSize != -1)
	{
		int nPercent = 100;
		if(sizeBmp.iWidth)
			nPercent = nSize*100/sizeBmp.iWidth;
		pBmp->ShowEx(nX, nY, NULL, sizeBmp.iWidth*nPercent/100, sizeBmp.iHeight*nPercent/100);
	}
	else if(bHalf)
		pBmp->ShowEx(nX, nY, NULL, sizeBmp.iWidth/2, sizeBmp.iHeight/2);
	else
		pBmp->ShowEx(nX, nY, NULL, usFixSize, usFixSize);
}
void CItem::SetShopList(DWORD dwList)	{ m_dwShopList = dwList; }
DWORD CItem::GetShopList()	{ return m_dwShopList; }
void CItem::ShowSeminar(int nX, int nY, int nWidth, int nHeight)
{
	IAni* pAni = GameDataSetQuery()->GetDataAni("ani/Control.ANI", "Seminar", EXIGENCE_IMMEDIATE, 30*1000);
	if(!pAni)
		return;
	int nPercent = 100;
	CMyBitmap* pBmp = pAni->GetFrame(m_dwData318 != 0);
	if(!pBmp)
		return;
	if(nWidth && nHeight && pBmp->GetWidth())
		nPercent = nWidth*100/pBmp->GetWidth();
	pBmp->ShowEx(nX, nY, NULL, pBmp->GetWidth()*nPercent/100, pBmp->GetHeight()*nPercent/100);
}
