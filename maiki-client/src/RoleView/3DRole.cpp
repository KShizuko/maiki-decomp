#include "3DRole.h"
#include "GameDataSet.h"
#include "3DRoleData.h"
#include "ndsound.h"

const OBJID ID_NONE = 0;
static const int _ACTION_ATTACK0	= 401;
static const int _ACTION_ATTACK1	= 402;
static const int _ACTION_ATTACK2	= 403;
static const int _ACTION_FLY_ATTACK	= 520;
static const int _ACTION_FAST_SHOOT	= 620;

#ifdef _ANALYSIS_ON
DWORD g_dw3DRoleDrawTime = 0;
DWORD g_dw3DRoleDrawAmount = 0;
DWORD g_dw3DRoleDrawTimeMax = 0;
DWORD g_dw3DRoleDrawTimeFrame = 0;
DWORD g_dw3DRoleDrawAmountFrame = 0;
#endif

C3DRole::C3DRole ()
{
	m_fPosX = m_fPosY = 0;
	m_fPosH = 0;
	m_nRotateZ = 0;
	m_nRotateX = -37;
	m_nRotateY = 0;
	m_fScale = 1.0f;
	m_LightOffset.x = 0;
	m_LightOffset.y = 0;
	m_LightOffset.z = -1000;
	m_nShadowType = 2;
	m_a = 1.0f;
	m_r = 0.3f;
	m_g = 0.3f;
	m_b = 0.3f;
	m_nAsb = -1;
	m_nAdb = -1;
	m_idArmor	= 0;
	m_idArmet	= 0;
	m_idLWeapon	= 0;
	m_idRWeapon	= 0;
	m_idMount	= 0;
	m_idMisc	= 0;
	m_idArmorType	= 0;
	m_idArmetType	= 0;
	m_idLWeaponType	= 0;
	m_idRWeaponType	= 0;
	m_idMountType	= 0;
	m_idMiscType	= 0;
	m_idHeadType	= 0;
	m_nHairType		= 0;
	m_dwData108		= 0;
	m_dwMiscEffectData	= 0;
	m_nLook		= 0;
	m_nHair		= 0;
	m_idHead	= 0;
	m_nLookClone	= 0;
	m_nEffectHeight	= 0;
	m_pMotionArmor	= NULL;
	m_pMotionArmet	= NULL;
	m_pMotionWeaponR= NULL;
	m_pMotionWeaponL= NULL;
	m_pMotionMount	= NULL;
	m_pMotionMisc	= NULL;
	m_pRole = ::I3DRoleCreate();
	if (m_pRole)
	{
		m_pRole->AddPart("body", "v_mount", "mount", 0);
		m_pRole->AddPart("armet", "v_armet", "body", 0);
		m_pRole->AddPart("r_weapon", "v_r_weapon", "body", 0);
		m_pRole->AddPart("l_weapon", "v_l_weapon", "body", 0);
		m_pRole->AddPart("misc", "v_mantle", "body", 0);
		m_pRole->AddPart("mount", "none", "none", 0);
	}
	m_setBodyEffect.clear();
	m_setWeaponEffect.clear();
	m_setMiscEffect.clear();
	m_pEffect = ::Game3DEffectCreate(NULL);
}

C3DRole::~C3DRole ()
{
	if (m_pEffect)
		m_pEffect->Release();
	m_pEffect = NULL;
	if (m_pRole)
		m_pRole->Release();
	m_pRole = NULL;
}

void C3DRole::ResetMotion	(void)
{
	m_pMotionArmor	= NULL;
	m_pMotionArmet	= NULL;
	m_pMotionWeaponR= NULL;
	m_pMotionWeaponL= NULL;
	m_pMotionMount	= NULL;
	m_pMotionMisc	= NULL;
}

DWORD C3DRole::GetWeaponActionData (void)
{
	OBJID idRWeapon = m_idRWeapon;
	OBJID idLWeapon = m_idLWeapon;
	if ((m_idLWeapon/1000)%1000 == 500)
		idRWeapon = m_idLWeapon;
	if (m_idRWeapon/10000 == 105)
		idLWeapon = m_idRWeapon;
	if (idRWeapon && !idLWeapon)
	{
		return (idRWeapon%1000000)/1000;
	}
	if (!idRWeapon && idLWeapon)
	{
		return 700;
	}
	if (idRWeapon && idLWeapon)
	{
		if (((idLWeapon%1000000)/100000) == 9)
		{
			return 7*100 + ((idRWeapon%1000000)/10000);
		}
		else if (((idLWeapon%1000000)/100000) == 4)
		{
			return 6*100 + ((idRWeapon%100000)/10000)*10 + ((idLWeapon%100000)/10000);
		}
		if(idRWeapon / 1000 == 500)
			return 500;
	}
	return 0;
}

DWORD C3DRole::GetMountActionData (void)
{
	if (!m_idMount)
		return 0;
	return (m_idMount/1000)%100;
}

DWORD C3DRole::GetMiscActionData (void)
{
	if (!m_idMisc)
		return 0;
	return (m_idMisc/10)%100;
}

I3DMotion* C3DRole::GetMountMotion (OBJID idMount, int nActionType)
{
	__int64 idMotion = (__int64)idMount*1000 + (__int64)nActionType;
	I3DMotion* pMotion = GameDataSetQuery()->Get3DMotion("mount", idMotion, 0, 0);
	if (pMotion)
		return pMotion;
	return GameDataSetQuery()->Get3DMotion("mount", (__int64)((idMount/1000)*1000+999)*1000 + (__int64)nActionType, 0, 0);
}

I3DMotion* C3DRole::GetWeaponMotion	(OBJID idWeapon, int nActionType)
{
	__int64 idKey = (__int64)this->GetMountActionData()*10000000 + (__int64)idWeapon%10000000;
	idKey = idKey*1000000 + (__int64)((m_nLook%1000)*1000);
	__int64 idMotion = idKey + (__int64)nActionType;
	I3DMotion* pMotion  = GameDataSetQuery()->Get3DMotion("r_weapon", idMotion, 0, 0);
	if (pMotion)
		return pMotion;
	idMotion = idKey + 999;
	pMotion  = GameDataSetQuery()->Get3DMotion("r_weapon", idMotion, 0, 0);
	if (pMotion)
		return pMotion;
	idMotion = idKey + (999 - (idKey/1000)%1000)*1000 + (__int64)nActionType;
	pMotion  = GameDataSetQuery()->Get3DMotion("r_weapon", idMotion, 0, 0);
	if (pMotion)
		return pMotion;
	idMotion = (idKey/1000000)*1000000 + 999999;
	pMotion  = GameDataSetQuery()->Get3DMotion("r_weapon", idMotion, 0, 0);
	return pMotion;
}

I3DMotion* C3DRole::GetArmetMotion (OBJID idArmet, DWORD dwWeaponData, int nActionType)
{
	__int64 idKey = (__int64)this->GetMountActionData()*100 + (idArmet%100);
	idKey = idKey*1000000000 + (__int64)((m_nLook%1000)*1000000) + ((dwWeaponData/1000)%1000)*1000;
	__int64 idMotion = idKey + (__int64)nActionType;
	I3DMotion* pMotion  = GameDataSetQuery()->Get3DMotion("armet", idMotion, 0, 0);
	if (pMotion)
		return pMotion;
	idMotion = idKey + 999;
	pMotion  = GameDataSetQuery()->Get3DMotion("armet", idMotion, 0, 0);
	if (pMotion)
		return pMotion;
	idMotion = idKey + (999 - (idKey/1000)%1000)*1000 + (__int64)nActionType;
	pMotion  = GameDataSetQuery()->Get3DMotion("armet", idMotion, 0, 0);
	if (pMotion)
		return pMotion;
	idMotion = (idKey/1000000)*1000000 + 999999;
	pMotion  = GameDataSetQuery()->Get3DMotion("armet", idMotion, 0, 0);
	return pMotion;
}

I3DMotion* C3DRole::GetMiscMotion (OBJID idMisc, DWORD dwWeaponData, int nActionType)
{
	__int64 idKey = (__int64)this->GetMountActionData()*100 + this->GetMiscActionData();
	idKey = idKey*1000000000 + (__int64)((m_nLook%1000)*1000000) + ((dwWeaponData/1000)%1000)*1000;
	__int64 idMotion = idKey + (__int64)nActionType;
	I3DMotion* pMotion  = GameDataSetQuery()->Get3DMotion("misc", idMotion, 0, 0);
	if (pMotion)
		return pMotion;
	idMotion = idKey + 999;
	pMotion  = GameDataSetQuery()->Get3DMotion("misc", idMotion, 0, 0);
	if (pMotion)
		return pMotion;
	idMotion = idKey + (999 - (idKey/1000)%1000)*1000 + (__int64)nActionType;
	pMotion  = GameDataSetQuery()->Get3DMotion("misc", idMotion, 0, 0);
	if (pMotion)
		return pMotion;
	idMotion = (idKey/1000000)*1000000 + 999999;
	pMotion  = GameDataSetQuery()->Get3DMotion("misc", idMotion, 0, 0);
	return pMotion;
}

BOOL C3DRole::SetLWeapon(OBJID idType)
{
	if (idType/10000 == 105)
	{
		if ((m_idLWeapon/1000)%1000 != 500)
		{
			this->ResetMotion();
			m_pRole->DelPart("l_weapon");
			m_idLWeapon = 0;
		}
		return this->SetRWeapon(idType);
	}
	if (idType == 0 && m_idRWeapon/10000 == 105)
	{
		this->ResetMotion();
		m_pRole->DelPart("r_weapon");
		m_idRWeapon = 0;
		return true;
	}
	idType %= 1000000;
	this->ResetMotion();
	m_pRole->DelPart("l_weapon");
	m_idLWeapon = 0;
	if(idType == ID_NONE)
		return false;
	if (!m_pRole->AddPart("l_weapon", "v_l_weapon", "body", idType))
		return false;
	m_idLWeapon = idType;
	return true;
}

BOOL C3DRole::SetRWeapon(OBJID idType)
{
	if ((idType/1000)%1000 == 500)
	{
		if (m_idRWeapon/10000 != 105)
		{
			this->ResetMotion();
			m_pRole->DelPart("r_weapon");
			m_idRWeapon = 0;
		}
		return this->SetLWeapon(idType);
	}
	if (idType/10000 != 105)
	{
		if ((m_idLWeapon/1000)%1000 == 500)
			this->SetLWeapon(0);
		idType %= 1000000;
	}
	this->ResetMotion();
	m_pRole->DelPart("r_weapon");
	m_idRWeapon = 0;
	if(idType == ID_NONE)
		return false;
	if (!m_pRole->AddPart("r_weapon", "v_r_weapon", "body", idType))
		return false;
	m_idRWeapon = idType;
	return true;
}

void C3DRole::SetMount(OBJID idMountType)
{
	this->ResetMotion();
	m_pRole->DelPart("mount");
	idMountType %= 1000000;
	m_idMount = 0;
	if(idMountType == ID_NONE)
		return;
	if (m_pRole->AddPart("mount", "none", "none", idMountType))
		m_idMount = idMountType;
}

void C3DRole::SetMisc(OBJID idType)
{
	this->ResetMotion();
	m_pRole->DelPart("misc");
	m_idMisc = 0;
	idType %= 1000000;
	if(idType == ID_NONE)
		return;
	OBJID idMisc = m_nLook*1000000 + idType;
	if (m_pRole->AddPart("misc", "v_mantle", "body", idMisc))
		m_idMisc = idMisc;
}

void C3DRole::SetArmor(OBJID idType)
{
	this->ResetMotion();
	m_pRole->DelPart("body");
	idType %= 1000000;
	m_idArmor = m_nLook*1000000+idType/10*10;
	if (!m_pRole->AddPart("body", "v_mount", "mount", m_idArmor))
	{
		m_idArmor = 0;
		return;
	}
	if (m_idHead != 0)
		m_pRole->AddPartMesh("body", "head", m_idHead);
	if (m_idArmet != 0)
		m_pRole->AddPartMesh("body", "armet", m_idArmet);
}

void C3DRole::SetLook(int nLook)
{
	MYASSERT (nLook > 0 && nLook < 1000);
	m_nLook = nLook;
	OBJID idArmor;
	if (!m_idArmor)
		idArmor = nLook*1000000;
	else
		idArmor = nLook*1000000;
	if (!m_pRole->AddPart("body", "v_mount", "mount", idArmor))
		return;
	m_idArmor = idArmor;
	m_idArmorType = idArmor;
	if (m_idHead)
		this->SetHead(m_idHead);
	if (m_nHair)
		this->SetHair(m_nHair);
	if (m_idRWeapon)
		this->SetRWeapon(m_idRWeapon);
	if (m_idLWeapon)
		this->SetLWeapon(m_idLWeapon);
	if (m_idMount)
		this->SetMount(m_idMount);
	if (m_idMisc)
		this->SetMisc(m_idMisc);
}

void C3DRole::SetArmet(OBJID idArmetType)
{
	this->ResetMotion();
	idArmetType = idArmetType%1000000;
	if (119 != (idArmetType%1000000)/1000)
		idArmetType = (idArmetType/10)*10;
	int nSubType = (idArmetType%1000000)/1000;
	if (nSubType == 117 || nSubType == 118 || nSubType == 177 || nSubType == 178 || (nSubType == 112 && (idArmetType/10)%10 == 8))
	{
		if (m_idArmet)
		{
			int nSubType = (m_idArmet%1000000)/1000;
			if (nSubType == 119)
				return;
			else
			{
				m_pRole->ReplacePartMesh("body", "armet", m_idArmet);
				m_idArmet = 0;
				if (m_nHair != 0)
				{
					m_idArmet = m_nLook*1000000 + m_nHair + 119000;
					if (!m_pRole->AddPartMesh("body", "armet", m_idArmet))
						m_idArmet = 0;
				}
			}
		}
		return;
	}
	else if (nSubType == 119)
	{
		if (m_idArmet)
		{
			int nSubType = (m_idArmet%1000000)/1000;
			if (nSubType != 119)
				return;
			m_pRole->ReplacePartMesh("body", "armet", m_idArmet);
			m_idArmet = 0;
		}
		if ((idArmetType%1000) == 0)
			return;
		m_idArmet = m_nLook*1000000+idArmetType;
		if (!m_pRole->AddPartMesh("body", "armet", m_idArmet))
			m_idArmet = 0;
		return;
	}
	else
	{
		if (idArmetType == ID_NONE)
		{
			if (!m_idArmet)
				return;
			int nSubType = (m_idArmet%1000000)/1000;
			if (nSubType == 119)
				return;
			m_pRole->ReplacePartMesh("body", "armet", m_idArmet);
			m_idArmet = 0;
			if (m_nHair == 0)
				return;
			m_idArmet = m_nLook*1000000 + m_nHair + 119000;
		}
		else
		{
			m_pRole->ReplacePartMesh("body", "armet", m_idArmet);
			m_idArmet = m_nLook*1000000+idArmetType;
		}
		if (!m_pRole->AddPartMesh("body", "armet", m_idArmet))
			m_idArmet = 0;
	}
}

void C3DRole::SetHair(int nHair)
{
	m_nHair = nHair;
	this->SetArmet(nHair+119000);
	m_idArmetType = m_idArmet;
}

void C3DRole::SetHead(OBJID idHead)
{
	idHead = (int)idHead % 1000000;
	if (m_nLook == 1)
		idHead += 1000000;
	else if (m_nLook == 2)
		idHead += 2000000;
	if (m_idHead == idHead)
		return;
	m_pRole->ReplacePartMesh("body", "head", m_idHead);
	m_idHead = 0;
	if (m_pRole->AddPartMesh("body", "head", idHead))
		m_idHead = idHead;
}

void C3DRole::Transform(int nLook)
{
	this->ResetMotion();
	m_idLWeapon	= 0;
	m_idRWeapon	= 0;
	m_idMount	= 0;
	m_idMisc	= 0;
	m_idArmet	= 0;
	m_idArmor	= 0;
	m_idLWeaponType	= 0;
	m_idRWeaponType	= 0;
	m_idMountType	= 0;
	m_idMiscType	= 0;
	m_idArmetType	= 0;
	m_idArmorType	= 0;
	m_pRole->DelPart(NULL);
	m_pRole->Clear3DEffect(NULL, NULL);
	this->SetLook(nLook);
}

void	C3DRole::SetPartEffect(const char* pszKind, OBJID idPart, int nActionType, DWORD dwData)
{
	if (!pszKind)
		return;
	int nVariant = 0;
	const char* pszEffect = RoleDataQuery()->GetRolePart3DEffect(m_nLook, nActionType, (idPart%1000000)/1000, idPart%1000, nVariant);
	if (0 == strcmp(pszKind, "body"))
	{
		if (!pszEffect || !m_pEffect->TestEffect(pszEffect))
		{
			for (UINT i = 0; i < m_setBodyEffect.size(); i++)
				m_pEffect->DeleteByName(m_setBodyEffect[i].c_str());
			m_setBodyEffect.clear();
		}
	}
	else if (0 == strcmp(pszKind, "r_weapon"))
	{
		if (!pszEffect || !m_pRole->TestEffect(pszEffect, "r_weapon"))
		{
			for (UINT i = 0; i < m_setWeaponEffect.size(); i++)
				m_pRole->Clear3DEffect(m_setWeaponEffect[i].c_str(), pszKind);
			m_setWeaponEffect.clear();
		}
	}
	else if (0 == strcmp(pszKind, "misc"))
	{
		if (!pszEffect || !m_pRole->TestEffect(pszEffect, "misc"))
		{
			for (UINT i = 0; i < m_setMiscEffect.size(); i++)
				m_pRole->Clear3DEffect(m_setMiscEffect[i].strEffect.c_str(), pszKind);
			m_setMiscEffect.clear();
		}
	}
	while (pszEffect)
	{
		if (0 == strcmp(pszKind, "body"))
		{
			if (!m_pEffect->TestEffect(pszEffect))
			{
				m_pEffect->Add(pszEffect, true);
				m_setBodyEffect.insert(m_setBodyEffect.end(), 1, std::string(pszEffect));
			}
		}
		else if (0 == strcmp(pszKind, "r_weapon"))
		{
			if (!m_pRole->TestEffect(pszEffect, "r_weapon"))
			{
				m_pRole->AddEffect(pszEffect, pszKind, TRUE);
				m_setWeaponEffect.insert(m_setWeaponEffect.end(), 1, std::string(pszEffect));
			}
		}
		else if (0 == strcmp(pszKind, "misc"))
		{
			if (!m_pRole->TestEffect(pszEffect, "misc"))
			{
				m_pRole->AddEffect(pszEffect, "misc", TRUE);
				RoleMiscEffect info;
				info.strEffect = pszEffect;
				m_setMiscEffect.insert(m_setMiscEffect.end(), 1, info);
			}
		}
		nVariant++;
		pszEffect = RoleDataQuery()->GetRolePart3DEffect(m_nLook, nActionType, (idPart%1000000)/1000, idPart%1000, nVariant);
	}
}

void C3DRole::SetFrame (DWORD dwFrame)
{
	if(m_pRole)
		m_pRole->SetFrame(dwFrame);
}

BOOL	C3DRole::SetVariable(int nVariableType, DWORD dwData)
{
	switch(nVariableType)
	{
	case _VAR_LOOK:
		this->SetLook((int)dwData);
		return true;
	case _VAR_HAIR:
		if (m_nHair == 0)
		{
			this->SetHair((int)dwData);
			m_nHairType = m_nHair;
		}
		else
			m_nHairType = dwData;
		return true;
	case _VAR_HEAD:
		if (m_idHead == 0)
		{
			this->SetHead(dwData);
			m_idHeadType = m_idHead;
		}
		else
			this->SetHead(dwData);
		return true;
	case _VAR_TRANSFORM:
		this->Transform((int)dwData);
		return true;
	case _VAR_ARMOR:
		m_idArmorType = dwData;
		return true;
	case _VAR_ARMET:
		m_idArmetType = dwData;
		return true;
	case _VAR_RWEAPON:
		m_idRWeaponType = dwData;
		return true;
	case _VAR_LWEAPON:
		m_idLWeaponType = dwData;
		return true;
	case _VAR_MOUNT:
		m_idMountType = dwData;
		return true;
	case _VAR_MISC:
		m_idMiscType = dwData;
		return true;
	case _VAR_FRAME:
		this->SetFrame(dwData);
		return true;
	case _VAR_ROTATEX:
		this->SetRotateX(dwData);
		return true;
	case _VAR_ROTATEY:
		m_nRotateY = dwData;
		return true;
	case _VAR_EFFECT_HEIGHT:
		m_nEffectHeight = dwData;
		return true;
	case _VAR_BLEND:
		m_nAsb = dwData & 0xffff;
		m_nAdb = dwData >> 16;
		return true;
	case _VAR_MISC_EFFECT_DATA:
		m_dwMiscEffectData = dwData;
		return true;
	}
	return false;
}

__int64	C3DRole::GetVariable(int nVariableType)
{
	switch(nVariableType)
	{
		case _VAR_LOOK:
			return m_nLook;
		case _VAR_RWEAPON_ID:
			return m_idRWeapon;
		case _VAR_LWEAPON_ID:
			return m_idLWeapon;
		case _VAR_ARMET_ID:
			return m_idArmet;
		case _VAR_ARMOR_ID:
			return m_idArmor%1000000;
		case _VAR_MOUNT_ID:
			return m_idMount;
		case _VAR_MISC_ID:
			return m_idMisc%1000000;
		case _VAR_LOOKCLONE:
			return m_nLookClone;
		case _VAR_WEAPON_ACTION_DATA:
			return this->GetWeaponActionData();
		case _VAR_ACTION_DATA:
			return this->GetActionData();
		case _VAR_ACTION_TYPE:
			return m_nActionType;
		case _VAR_FRAME_AMOUNT:
			if (m_pMotionArmor)
				return m_pMotionArmor->GetFrameAmount();
			break;
		case _VAR_BODY_LOADED:
			if (!m_pRole)
				return 0;
			return m_pRole->IsPartLoaded("body");
	}
	return 0;
}

__int64	C3DRole::GetActionData(void)
{
	return (__int64)this->GetMountActionData()*1000000000 + (__int64)(m_nLook*1000000) + (DWORD)(this->GetWeaponActionData()*1000) + (__int64)m_nActionType;
}

BOOL	C3DRole::PrepareAction(int nActionType)
{
	int nOldAction = m_nActionType;
	m_nActionType = nActionType;
	__int64 idBodyMotion = this->GetActionData();
	m_nActionType = nOldAction;
	m_pMotionArmor = GameDataSetQuery()->Get3DMotion("body", idBodyMotion, 1, 0);
	return m_pMotionArmor != NULL;
}

int		C3DRole::SetAction(int nActionType, BOOL bResetMotion, BOOL bPlaySound, int nWorldX, int nWorldY, BOOL bSetEffect, DWORD dwTerrain)
{
	m_nActionType = nActionType;
	if (bResetMotion || !m_pMotionArmor)
	{
		__int64 idBodyMotion = this->GetActionData();
		m_pMotionArmor = GameDataSetQuery()->Get3DMotion("body", idBodyMotion, 0, 0);
		if (!m_pMotionArmor)
		{
			__int64 idDefaultMotion = (int)(m_nLook *1000000 + nActionType);
			m_pMotionArmor	 = GameDataSetQuery()->Get3DMotion("body", idDefaultMotion, 0, 0);
			if (!m_pMotionArmor)
				return 0;
		}
	}
	if (m_idArmor)
	{
		if (bSetEffect)
			this->SetPartEffect("body", m_idArmor, nActionType, 0);
		m_pRole->SetMotion("body", m_pMotionArmor);
	}
	if (m_idMisc)
	{
		if (bSetEffect)
			this->SetPartEffect("misc", m_idMisc, nActionType, m_dwMiscEffectData);
		if (bResetMotion || !m_pMotionMisc)
			m_pMotionMisc = this->GetMiscMotion(m_idMisc, this->GetWeaponActionData(), nActionType);
		m_pRole->SetMotion("misc", m_pMotionMisc);
	}
	if (m_idMount)
	{
		if (bSetEffect)
			this->SetPartEffect("mount", m_idMount, nActionType, 0);
		if (bResetMotion || !m_pMotionMount)
			m_pMotionMount = this->GetMountMotion(m_idMount, nActionType);
		m_pRole->SetMotion("mount", m_pMotionMount);
	}
	if (m_idArmet)
	{
		if (bSetEffect)
			this->SetPartEffect("armet", m_idArmet, nActionType, 0);
		if (bResetMotion || !m_pMotionArmet)
			m_pMotionArmet = this->GetArmetMotion(m_idArmet, this->GetWeaponActionData(), nActionType);
		m_pRole->SetMotion("armet", m_pMotionArmet);
	}
	if (m_idRWeapon)
	{
		if (bSetEffect)
			this->SetPartEffect("r_weapon", m_idRWeapon, nActionType, 0);
		if (bResetMotion || !m_pMotionWeaponR)
			m_pMotionWeaponR = this->GetWeaponMotion(m_idRWeapon, nActionType);
		m_pRole->SetMotion("r_weapon", m_pMotionWeaponR);
	}
	if (m_idLWeapon)
	{
		if (bSetEffect)
			this->SetPartEffect("l_weapon", m_idLWeapon, nActionType, 0);
		if (bResetMotion || !m_pMotionWeaponL)
			m_pMotionWeaponL = this->GetWeaponMotion(m_idLWeapon, nActionType);
		m_pRole->SetMotion("l_weapon", m_pMotionWeaponL);
	}
	if (bPlaySound)
	{
		const char* pszSound = RoleDataQuery()->GetActionSound(m_nLook, this->GetWeaponActionData(), nActionType, dwTerrain);
		if (pszSound)
		{
			const int nRange = 3000;
			::DXPlaySound ((char*)pszSound, nWorldX, nWorldY, nRange);
		}
	}
	return m_pMotionArmor->GetFrameAmount();
}

void	C3DRole::SetPos ( float fX, float fY, float fHeight, int nRotate, float fScale )
{
	m_fPosX = fX;
	m_fPosY = fY;
	if (!CMyBitmap::GameCameraIsProject())
		m_fPosH = fHeight*2;
	else
		m_fPosH = fHeight;
	m_nRotateZ = nRotate;
	m_fScale = fScale;
}

void	C3DRole::SetLightOffset( int type, float x, float y, float z, float a, float r, float g, float b )
{
	m_nShadowType = type;
	m_LightOffset.x = x;
	m_LightOffset.y = -y;
	m_LightOffset.z = -z;
	m_a = a;
	m_r = r;
	m_g = g;
	m_b = b;
	if (m_pRole)
		m_pRole->SetLightOffset(type, x, -y, -z, a, 1.0f, 1.0f, 1.0f);
}

void	C3DRole::SetRGBA ( float alpha, float red, float green, float blue )
{
	if(m_pRole)
		m_pRole->SetARGB(alpha, red, green, blue);
}

void	C3DRole::AddPartEffect ( int nPart, const char* pszEffect )
{
	if (!pszEffect)
		return;
	if (!m_pRole)
		return;
	switch (nPart)
	{
	case _ROLE_PART_ARMET:
		m_pRole->AddEffect(pszEffect, "armet", TRUE);
		return;
	case _ROLE_PART_BODY:
		m_pRole->AddEffect(pszEffect, "body", TRUE);
		return;
	case _ROLE_PART_RWEAPON:
		m_pRole->AddEffect(pszEffect, "r_weapon", TRUE);
		return;
	case _ROLE_PART_LWEAPON:
		m_pRole->AddEffect(pszEffect, "l_weapon", TRUE);
		return;
	case _ROLE_PART_MOUNT:
		m_pRole->AddEffect(pszEffect, "mount", TRUE);
		return;
	case _ROLE_PART_MISC:
		m_pRole->AddEffect(pszEffect, "misc", TRUE);
		return;
	}
}

BOOL	C3DRole::HitTest ( int nHitScreenX, int nHitScreenY, int nMapX, int nMapY )
{
	if (!m_pRole)
		return false;
	D3DXVECTOR3 vFrom, vDir;
	CMyBitmap::ScrRayBuild ( nHitScreenX, nHitScreenY, vFrom, vDir );
	D3DXMATRIXA16 matrix;
	D3DXMatrixInverse ( &matrix, NULL, &m_matrix );
	D3DXVECTOR3 from, dir;
	D3DXVec3TransformCoord ( &from, &vFrom, &matrix );
	D3DXVec3TransformNormal ( &dir, &vDir, &matrix );
	D3DXVECTOR3 min, max;
	min.x = -40.0f;		min.y = -40.0f;		min.z = -180.0f;
	max.x = 40.0f;		max.y = 40.0f;		max.z = -20.0f;
	return D3DXBoxBoundProbe ( &min, &max, &from, &dir ) ? true : false;
}

BOOL	C3DRole::Draw ( int nMapX, int nMapY )
{
	if (!m_pRole)
		return false;
	if (!m_pRole->IsPartLoaded("body"))
		return false;
#ifdef _ANALYSIS_ON
	DWORD dwAnalysisTime = ::TimeGet();
#endif
	CMyBitmap::PrepareModle();

	D3DXMATRIXA16 matrix;
	D3DXMatrixIdentity ( &matrix );
	D3DXMATRIXA16 matrixWorld;
	D3DXMatrixIdentity ( &matrixWorld );
	if (CMyBitmap::GameCameraIsProject())
	{
		CMyBitmap::Common_Scale ( &matrix, m_fScale, m_fScale, m_fScale );
		CMyBitmap::Common_Translate ( &matrix, 0, 0, m_fPosH );
		CMyBitmap::Common_Rotate ( &matrix, 0, 0, D3DXToRadian ( ( float )( m_nRotateZ % 360 ) ) );
		CMyBitmap::Common_Rotate ( &matrixWorld, D3DXToRadian ( ( float )m_nRotateX ), 0, D3DXToRadian ( ( float )m_nRotateY ) );
		CMyBitmap::Common_Translate ( &matrixWorld, m_fPosX, m_fPosY, 0 );
	}
	else
	{
		CMyBitmap::Common_Scale ( &matrix, m_fScale, m_fScale, m_fScale );
		CMyBitmap::Common_Translate ( &matrix, 0, 0, m_fPosH );
		CMyBitmap::Common_Rotate ( &matrix, 0, 0, D3DXToRadian ( ( float )( m_nRotateZ % 360 ) ) );
		CMyBitmap::Common_Rotate ( &matrixWorld, D3DXToRadian ( ( float )m_nRotateX ), 0, D3DXToRadian ( ( float )m_nRotateY ) );
		CMyBitmap::Common_Translate ( &matrixWorld, m_fPosX, 0, m_fPosY );
	}
	D3DXMATRIXA16 matrixAll;
	D3DXMatrixMultiply ( &matrixAll, &matrix, &matrixWorld );
	m_matrix = matrixAll;

	BOOL bDrawArmet = true;
	if (m_idArmor)
	{
		if ((m_idArmor/1000)%1000 == 137 && m_idArmor%100 >= 20 && m_idArmor%100 <= 90)
			bDrawArmet = false;
	}

	m_pRole->Draw ( "mount", &matrix, &matrixWorld, false );
	m_pRole->Draw ( "head", &matrix, &matrixWorld, false );
	if (bDrawArmet)
		m_pRole->Draw ( "armet", &matrix, &matrixWorld, false );
	m_pRole->Draw ( "body", &matrix, &matrixWorld, false );
	m_pRole->Draw ( "misc", &matrix, &matrixWorld, true );
	if (m_idRWeapon/10000 != 105 ||
		m_nActionType == _ACTION_ATTACK0 ||
		m_nActionType == _ACTION_ATTACK1 ||
		m_nActionType == _ACTION_ATTACK2 ||
		m_nActionType == _ACTION_FLY_ATTACK ||
		m_nActionType == _ACTION_FAST_SHOOT)
	{
		m_pRole->Draw ( "r_weapon", &matrix, &matrixWorld, true );
	}
	m_pRole->Draw ( "l_weapon", &matrix, &matrixWorld, true );
	m_pRole->ClearMatrix ( "body" );
	if (m_idMount)
		m_pRole->ClearMatrix ( "mount" );
	if (m_pEffect)
	{
		CMyPos posEffect;
		posEffect.x = (int)m_fPosX;
		posEffect.y = (int)(m_fPosY - m_nEffectHeight);
		m_pEffect->Show ( posEffect, -1 );
	}
	this->CheckLoaded();
#ifdef _ANALYSIS_ON
	DWORD dwTimePass = ::TimeGet()  - dwAnalysisTime;
	g_dw3DRoleDrawTime += dwTimePass;
	g_dw3DRoleDrawAmount ++;
	g_dw3DRoleDrawTimeFrame += dwTimePass;
	g_dw3DRoleDrawAmountFrame ++;
	if(dwTimePass > g_dw3DRoleDrawTimeMax)
		g_dw3DRoleDrawTimeMax = dwTimePass;
#endif
	return true;
}

BOOL C3DRole::IsPartLoaded(const char* pszKind, OBJID id)
{
	RolePartInfo* pInfo = GameDataSetQuery()->GetRolePartInfo(pszKind, id);
	if (pInfo)
	{
		for (int i = 0; i < pInfo->nPart; i++)
		{
			if (!GameDataSetQuery()->Get3DObj(pInfo->idMesh[i], 0, 0) && pInfo->idMesh[i])
				return false;
			if (!GameDataSetQuery()->Get3DTexture(pInfo->idTexture[i], 0, 0) && pInfo->idTexture[i])
				return false;
		}
	}
	return true;
}

void C3DRole::CheckLoaded(void)
{
	if (m_idArmor != m_idArmorType && this->IsPartLoaded("body", m_nLook*1000000 + m_idArmorType/10*10))
	{
		this->SetArmor(m_idArmorType);
		m_idArmorType = m_idArmor;
	}
	if (m_idArmet != m_idArmetType && this->IsPartLoaded("armet", m_idArmetType))
	{
		this->SetArmet(m_idArmetType);
		m_idArmetType = m_idArmet;
	}
	if (m_idLWeapon != m_idLWeaponType && this->IsPartLoaded("l_weapon", m_idLWeaponType))
	{
		this->SetLWeapon(m_idLWeaponType);
		m_idLWeaponType = m_idLWeapon;
	}
	if (m_idRWeapon != m_idRWeaponType && this->IsPartLoaded("r_weapon", m_idRWeaponType))
	{
		this->SetRWeapon(m_idRWeaponType);
		m_idRWeaponType = m_idRWeapon;
	}
	if (m_idMount != m_idMountType && this->IsPartLoaded("mount", m_idMountType))
	{
		this->SetMount(m_idMountType);
		m_idMountType = m_idMount;
	}
	if (m_idMisc != m_idMiscType && this->IsPartLoaded("misc", m_idMiscType))
	{
		this->SetMisc(m_idMiscType);
		m_idMiscType = m_idMisc;
	}
	if (m_idHead != m_idHeadType && this->IsPartLoaded("head", m_idHeadType))
	{
		this->SetHead(m_idHeadType);
		m_idHeadType = m_idHead;
	}
	if (m_nHair != m_nHairType && this->IsPartLoaded("armet", m_nLook*1000000 + m_nHairType + 119000))
	{
		this->SetHair(m_nHairType);
		m_nHairType = m_nHair;
	}
}
