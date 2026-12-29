#include "Magic.h"
#include "Hero.h"
#include "3DGameMap.h"
CMagicData CMagic::s_objMagicData;

CMagic::CMagic()
{
	m_bEnable = true;
	m_dwTimeBegin = 0;
	m_dwLastUse = 0;
	m_dwData0C = 0;
	m_usCoolDown = 0;
	m_dwCountDown = 0;
	m_dwCountDownBegin = 0;
}

CMagic::~CMagic()
{

}

void CMagic::SetLastUse(DWORD dwTime)		{ m_dwLastUse = dwTime; }
DWORD CMagic::GetLastUse()					{ return m_dwLastUse; }
void CMagic::SetCoolDown(USHORT usCoolDown)	{ m_usCoolDown = usCoolDown; }
USHORT CMagic::GetCoolDown()				{ return m_usCoolDown; }
BOOL CMagic::Create(OBJID idType, DWORD dwLevel, DWORD dwExp)
{
	if(!s_objMagicData.GetMagicTypeInfo(idType, dwLevel, m_infoMagicType))
		return false;

	m_dwExp = dwExp;
	return true;
}
CMagic* CMagic::CreateNew(OBJID idType, DWORD dwLevel, DWORD dwExp)
{
	CMagic* pMagic = new (std::nothrow) CMagic;
	MYASSERT(pMagic);

	if(pMagic->Create(idType, dwLevel, dwExp))
	{
		return pMagic;
	}

	SAFE_DELETE(pMagic);
	return NULL;
}
char* CMagic::GetName()
{
	return m_infoMagicType.szName;
}
char* CMagic::GetDescribe()
{
	return m_infoMagicType.szDisc;
}
DWORD CMagic::GetExp()
{
	return m_dwExp;
}
DWORD CMagic::GetNextLevelExp()
{
	return m_infoMagicType.dwExpRequired;
}
DWORD CMagic::GetLevel()
{
	return m_infoMagicType.dwLevel;
}
OBJID CMagic::GetIDType()
{
	return m_infoMagicType.idMagicType;
}
BOOL CMagic::TestTarget(DWORD dwMask)
{
	return m_infoMagicType.dwTarget & dwMask;
}
DWORD CMagic::TestFlags(DWORD dwMask)
{
	return m_infoMagicType.dwFlags & dwMask;
}
BOOL CMagic::IsTransformMagic()
{
	return m_infoMagicType.dwActionSort == MAGICSORT_TRANSFORM;
}
BOOL CMagic::PetMagicProcess()
{
	return false;
}
BOOL CMagic::HeroMagicProcess()
{
	if(m_infoMagicType.idMagicType >= 30000)
		return false;
	const int _SHIELD_SUBTYPE = 900;
	BOOL bEnable = true;
	if(g_objHero.IsTransform() && !this->IsTransformMagic())
		bEnable = false;

	CONST int MAGIC_CIRCLEATK = 1115;
	if (MAGIC_CIRCLEATK == this->GetIDType())
	{
		CItem* pWeaponR = g_objHero.GetEquipment(ITEMPOSITION_WEAPONR);
		CItem* pWeaponL = g_objHero.GetEquipment(ITEMPOSITION_WEAPONL);

		if (!(pWeaponR && pWeaponL
			&& pWeaponR->GetWeaponSkillType() == pWeaponL->GetWeaponSkillType()))
		{
			bEnable = true;
		}
	}
	else if(this->GetWeaponRequired() == _SHIELD_SUBTYPE)
	{
		CItem* pWeaponL = g_objHero.GetEquipment(ITEMPOSITION_WEAPONL);
		if(!pWeaponL)
			bEnable = false;
		else if(pWeaponL->GetWeaponSkillType() != _SHIELD_SUBTYPE)
			bEnable = false;
	}
	else if(this->GetWeaponRequired() != 0)
	{
		CItem* pWeaponR = g_objHero.GetEquipment(ITEMPOSITION_WEAPONR);
		CItem* pWeaponL = g_objHero.GetEquipment(ITEMPOSITION_WEAPONL);

		BOOL bEnable = FALSE;
		if ((pWeaponR && pWeaponR->GetWeaponSkillType() == this->GetWeaponRequired())
			|| (pWeaponL && pWeaponL->GetWeaponSkillType() == this->GetWeaponRequired()))
		{
			bEnable = TRUE;
		}
		if (this->GetWeaponRequired() == 400
			&& ((pWeaponR &&  (pWeaponR->GetWeaponSkillType () == 410 || pWeaponR->GetWeaponSkillType () == 420) )
			|| ( pWeaponL &&  (pWeaponL->GetWeaponSkillType () == 410 || pWeaponL->GetWeaponSkillType () == 420))))
		{
			bEnable = TRUE;
		}
	}
	if(g_objHero.IsDead())
		bEnable = false;
	if(m_infoMagicType.dwXp == TYPE_XPSKILL && !g_objHero.TestStatus(USERSTATUS_XPFULL))
	{
		bEnable = false;
	}
	const int _TYPE_3 = 3;
	const __int64 _USERSTATUS_TYPE3 = 0x0200000000000000;
	if(m_infoMagicType.dwXp == _TYPE_3 && !g_objHero.TestStatus(_USERSTATUS_TYPE3))
	{
		bEnable = false;
	}
	if(m_infoMagicType.dwActionSort == MAGICSORT_TEAM_MAGIC && !g_objHero.IsTeamLeader())
	{
		bEnable = false;
	}
	if(bEnable != this->IsEnable())
	{
		m_bEnable = bEnable;
		return true;
	}
	return false;
}
BOOL CMagic::Process()
{
	if(::TimeGet() - m_dwTimeBegin < m_infoMagicType.dwDelay)
	{
		m_bEnable = false;
		return false;
	}

	m_bEnable = true;
	if (m_idOwner == g_objHero.GetID())
		return	this->HeroMagicProcess();
	else
		return  this->PetMagicProcess();
}
DWORD CMagic::GetData5A8()
{
	return m_infoMagicType.dwData5A8;
}
BOOL CMagic::IsCountDown()
{
	if(m_dwCountDown && ::TimeGet() <= m_dwCountDownBegin + m_dwCountDown)
		return true;
	return false;
}
void CMagic::SetCountDown(DWORD dwTime)
{
	m_dwCountDown = dwTime;
	m_dwCountDownBegin = ::TimeGet();
}
DWORD CMagic::GetCountDown()
{
	return m_dwCountDown;
}
DWORD CMagic::GetCountDownBegin()
{
	return m_dwCountDownBegin;
}
void CMagic::GetCountDownLeft(DWORD& dwMinute, DWORD& dwSecond)
{
	::TimeGet();
	DWORD dwLeft = (m_dwCountDownBegin + m_dwCountDown - ::TimeGet()) / 1000;
	dwMinute = dwLeft / 60;
	dwSecond = dwLeft % 60;
}
DWORD CMagic::GetActionSort()
{
	return m_infoMagicType.dwActionSort;
}
DWORD CMagic::GetCrime()
{
	return m_infoMagicType.dwCrime;
}
BOOL CMagic::GetSlot4()
{
	return 0;
}
