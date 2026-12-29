#include <windows.h>
#include <stdio.h>
#include <map>
#include <mbstring.h>
#include <math.h>
#include <vector>
#include <deque>
#include <string>
#include "BaseFunc.h"
#include "3DRoleDataX.h"
#include "NDsound.h"

const DWORD _ACTION_UNIVERSAL	= 999;
const DWORD _LOOKTYPE_UNIVERSAL = 999;
const DWORD _WEAPONTYPE_UNIVERSAL = 999;
const DWORD _PARTTYPE_UNIVERSAL = 999;
const DWORD _VARIABLE_UNIVERSAL = 999;

class C3DRoleDataX;
static C3DRoleDataX* s_pRoleData = NULL;

#undef SAFE_DELETE
#define SAFE_DELETE(p) { if(p){ delete p; p=NULL; }}

IRoleData* RoleDataQuery ( void )
{
	if (!s_pRoleData)
		s_pRoleData = new (std::nothrow) C3DRoleDataX;
	return s_pRoleData;
}

void RoleDataDestroy ( void )
{
	if (s_pRoleData)
		delete s_pRoleData;
	s_pRoleData = NULL;
}

C3DRoleDataX::C3DRoleDataX()
{
	FILE* fp = fopen("TqLocal", "r");
	if (fp)
	{
		m_bTqLocal = true;
		fclose(fp);
	}
	else
		m_bTqLocal = false;
}

C3DRoleDataX::~C3DRoleDataX()
{
	this->Destroy();
}

void C3DRoleDataX::Reload ( void )
{
	this->Destroy();
	this->Init();
}

void C3DRoleDataX::Destroy()
{
	this->DestroyChatTips();
	this->DestroyGlobalVariable();
	this->DestroyPosAniInfo();
	this->DestroyStatusTips();
	m_setKoEffect.clear();
	this->DestroyNobilityTitleInfo();
	this->DestroyUserHelpInfo();
	this->DestroyNpcTypeInfo();
	this->DestroyMonsterInfo();
	this->DestroyDisdainInfo();
	this->DestroyHonorTitleInfo();
	this->DestroyMedalInfo();
	this->DestroyEffectIndexInfo();
	this->DestroyTrackInfo();
	this->DestroyActionInfo();
	this->DestroyTyroHelp();
	this->DestroyMonsterGuide();
	this->DestroyMonsterBook();
	this->DestroySoundGoods();
	this->DestroySoundEvent();
	this->DestroySoundRes();
	m_setSocialityAction.clear();
	m_setSocialityId.clear();
	m_setTalentInfo.clear();
	m_setDynaRank.clear();
	m_setDynamicRank.clear();
	m_setGrade.clear();
	m_setItemEffect.clear();
	m_setWeaponCombinInfo.clear();
	m_setEmotion.clear();
	m_setChangeEgg.clear();
	m_setMy3DEffectInfo.clear();
}

void C3DRoleDataX::Init ( void )
{
	this->Destroy();
	this->CreateMaterialInfo();
	this->CreateActionInfo();
	this->Create3DEffectInfo();
	this->CreateWeaponCombinInfo();
	this->CreateActionMapEffectInfo();
	this->CreateMonsterInfo();
	this->CreateMy3DEffectInfo();
	this->LoadCommonIni();
	this->CreateTransFormInfo();
	this->Create3DSimpleObjInfo();
	this->CreateNpcTypeInfo();
	this->CreateSoundInfo();
	this->CreateEffectInfo();
	this->CreateMapMagicItemInfo();
	this->CreateStatusEffectInfo();
	this->CreateUserHelpInfo();
	this->CreateTerrainNpcTypeInfo();
	this->CreateTextAction();
	this->CreatePetInfo();
	this->CreateActionDelayInfo();
	this->CreateWeaponInfo();
	this->CreateActionCtrlInfo();
	this->CreateItemEffectInfo();
	this->CreateNobilityTitleInfo();
	this->CreateSocialityAction();
	this->CreateKeywordInfo();
	this->CreateTalentInfo();
	this->CreateDynaRankInfo();
	this->CreateDynamicRankInfo();
	this->CreateGradeInfo();
	this->CreateDisdainInfo();
	this->CreateHonorTitleInfo();
	this->CreateMedalInfo();
	this->CreateEffectIndexInfo();
	this->CreateTrackInfo();
	this->CreateShadowMask();
	this->CreateChatTips();
	this->CreateGlobalVariable();
	this->CreateKoEffect();
	this->CreateKoPowerEffect();
	m_setEmotion.clear();
	this->CreateEmotionInfo();
	this->CreatePosAniInfo();
	this->CreateStatusTips();
	this->CreatePlayTitle();
	this->CreatePlayInfo();
	this->CreateTyroHelp();
	this->CreateMonsterGuide();
	this->CreateMonsterBook();
	this->CreateSoundRes();
	this->CreateSoundGoods();
	this->CreateSoundEvent();
	this->CreateChangeEgg();
	this->PreloadMotion();
}
BOOL C3DRoleDataX::CreateActionInfo()
{
	m_setActionInfo.clear();
	char szDataFile[]="ini/Action.dat";
	FILE* fp = fopen(szDataFile, "rb");
	if (!fp)
	{
		::ErrorMsg("Open file %s error", szDataFile);
		return false;
	}
	DWORD dwAmount;
	fread(&dwAmount, sizeof(DWORD), 1, fp);
	typedef struct
	{
		DWORD	dwCheck1;
		DWORD	dwActionIndex;
		DWORD	dwCheck2;
		DWORD	dwTimeInterval;
		DWORD	dwCheck3;
	}ActionFileImage;
	for(DWORD i = 0; i < dwAmount; i++)
	{
		ActionFileImage imageInfo;
		fread(&imageInfo, sizeof(ActionFileImage), 1, fp);
		DWORD dwCheck1 = imageInfo.dwActionIndex * 2 + imageInfo.dwTimeInterval + i;
		DWORD dwCheck2 = i*dwCheck1 + imageInfo.dwActionIndex*imageInfo.dwTimeInterval - i;
		DWORD dwCheck3 = dwCheck1*imageInfo.dwActionIndex + dwCheck2*7 + imageInfo.dwTimeInterval*i;
		BOOL bCheckOk = true;
		if(dwCheck1 != imageInfo.dwCheck1)
			bCheckOk = false;
		if(dwCheck2 != imageInfo.dwCheck2)
			bCheckOk = false;
		if(dwCheck3 != imageInfo.dwCheck3)
			bCheckOk = false;
		if(!bCheckOk)
			MYASSERT(false);
		m_setActionInfo[imageInfo.dwActionIndex]=imageInfo.dwTimeInterval;
	}

	fclose(fp);
	return true;
}
void C3DRoleDataX::DestroyActionInfo()
{
	m_setActionInfo.clear();
}
static __int64 ReplaceKeyDigits(__int64 key, DWORD nFrom, DWORD nTo, DWORD nValue)
{
	if (nFrom > nTo)
	{
		DWORD n = nFrom; nFrom = nTo; nTo = n;
	}
	__int64 low = (__int64) pow(10.0, nFrom);
	__int64 high = (__int64) pow(10.0, nTo + 1);
	__int64 rest = 0;
	if (nFrom != 0)
		rest = key % low;
	return key / high * high + (__int64) nValue * low + rest;
}
DWORD C3DRoleDataX::GetActionTimeInterval(__int64 idAction)
{
	if (!m_setActionInfo.empty())
	{
		MAP_ACTIONINFO::iterator iter = m_setActionInfo.find(idAction);
		if (iter != m_setActionInfo.end())
			return iter->second;
		iter = m_setActionInfo.find(ReplaceKeyDigits(idAction, 0, 2, 999));
		if (iter != m_setActionInfo.end())
			return iter->second;
		iter = m_setActionInfo.find(ReplaceKeyDigits(idAction, 3, 5, 999));
		if (iter != m_setActionInfo.end())
			return iter->second;
		iter = m_setActionInfo.find(ReplaceKeyDigits(idAction, 6, 8, 999));
		if (iter != m_setActionInfo.end())
			return iter->second;
		iter = m_setActionInfo.find(ReplaceKeyDigits(idAction, 9, 10, 99));
		if (iter != m_setActionInfo.end())
			return iter->second;
		iter = m_setActionInfo.find(ReplaceKeyDigits(idAction, 6, 10, 99999));
		if (iter != m_setActionInfo.end())
			return iter->second;
		iter = m_setActionInfo.find(ReplaceKeyDigits(idAction, 3, 8, 999999));
		if (iter != m_setActionInfo.end())
			return iter->second;
		iter = m_setActionInfo.find(ReplaceKeyDigits(ReplaceKeyDigits(idAction, 9, 10, 999999), 3, 5, 999999));
		if (iter != m_setActionInfo.end())
			return iter->second;
		return 33;
	}

	switch (idAction % 1000)
	{
	case 100:
	case 101:
	case 102:
	case 103:
		return 66;
	case 110:
	case 120:
	case 121:
		return 25;
	case 451:
	case 452:
	case 453:
	case 460:
	case 465:
	case 470:
		return 10;
	default:
		return 33;
	}
}
BOOL C3DRoleDataX::CreateWeaponCombinInfo()
{
	const char szIniFile[]="ini/WeaponCombin.ini";
	FILE* fp =fopen(szIniFile, "r");
	if (!fp)
		return false;
	while (true)
	{
		DWORD idxRWeapon = 0, idxLWeapon = 0;
		int rval = fscanf(fp, "%u.%u\n", &idxRWeapon, &idxLWeapon);
		if (rval == EOF)
			break;
		WeaponCombinInfo info;
		info.idxRWeapon = idxRWeapon;
		info.idxLWeapon = idxLWeapon;
		m_setWeaponCombinInfo.push_back(info);
	}
	fclose(fp);
	return true;
}
BOOL C3DRoleDataX::CanWeaponCombin(DWORD idxRWeapon, DWORD idxLWeapon)
{
	int nAmount = m_setWeaponCombinInfo.size();
	for (int i = 0; i < nAmount; i++)
	{
		if (m_setWeaponCombinInfo[i].idxRWeapon == idxRWeapon && m_setWeaponCombinInfo[i].idxLWeapon == idxLWeapon)
			return true;
	}
	return false;
}
BOOL C3DRoleDataX::Create3DEffectInfo()
{
	m_setGame3DEffectInfo.clear();

	const char szIniFile[]="ini/Action3DEffect.ini";
	FILE* fp =fopen(szIniFile, "r");
	if (!fp)
		return false;
	while (true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		if (szLine[0] == '/' || szLine[0] == ';')
			continue;
		char szEffect[256] = { 0 };
		char szVar[256] = { 0 };
		__int64 nLook = 0, idxAction = 0, idxPart = 0, nVariant = 0;
		if (4 != sscanf(szLine, "%u.%u.%u.%s", (DWORD*)&nLook, (DWORD*)&idxAction, (DWORD*)&idxPart, szVar))
		{
			::ErrorMsg("invalid line [%s] found in %s.", szLine, szIniFile);
			continue;
		}
		__int64 idxVar = atoi(szVar);
		int nLen = strlen(szVar);
		for (int i = 0; i < nLen; i++)
		{
			if (szVar[i] == '_')
				nVariant = atoi(&szVar[i+1]);
			if (szVar[i] == '=')
			{
				strcpy(szEffect, &szVar[i+1]);
				break;
			}
		}
		__int64 id = (((nVariant * 1000 + nLook) * 1000 + idxAction) * 1000 + idxPart) * 1000 + idxVar;
		m_setGame3DEffectInfo[id]=szEffect;
	}
	fclose(fp);
	return true;
}
const char* C3DRoleDataX::GetRolePart3DEffect(DWORD dwLook, DWORD idxAction, DWORD idxPart, DWORD idxVar, DWORD dwVariant)
{
	__int64 id = ((__int64)dwVariant * 1000 + dwLook) * 1000000000 + idxAction * 1000000 + idxPart * 1000 + idxVar;
	MAP_GAME3DEFFECTINFO::iterator iter = m_setGame3DEffectInfo.find(id);
	if (iter != m_setGame3DEffectInfo.end())
		return iter->second.c_str();

	id = ((__int64)dwVariant * 1000 + dwLook) * 1000000000 + _ACTION_UNIVERSAL * 1000000 + idxPart * 1000 + idxVar;
	iter = m_setGame3DEffectInfo.find(id);
	if (iter != m_setGame3DEffectInfo.end())
		return iter->second.c_str();

	id = ((__int64)dwVariant * 1000 + dwLook) * 1000000000 + idxAction * 1000000 + _WEAPONTYPE_UNIVERSAL * 1000 + idxVar;
	iter = m_setGame3DEffectInfo.find(id);
	if (iter != m_setGame3DEffectInfo.end())
		return iter->second.c_str();

	id = ((__int64)dwVariant * 1000 + dwLook) * 1000000000 + idxAction * 1000000 + idxPart * 1000 + _VARIABLE_UNIVERSAL;
	iter = m_setGame3DEffectInfo.find(id);
	if (iter != m_setGame3DEffectInfo.end())
		return iter->second.c_str();

	return NULL;
}

BOOL C3DRoleDataX::CreateSoundInfo(void)
{
	const char szIniFile[]="ini/ActionSound.ini";
	FILE* fp = fopen(szIniFile, "r");
	IF_NOT (fp)
		return false;
	while (true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		DWORD idxLook, idxAction, idxWeapon, dwTerrain;
		char szSound[256] = "";
		if (5 != sscanf(szLine, "%u.%u.%u.%u=%s", &dwTerrain, &idxLook, &idxWeapon, &idxAction, szSound))
			continue;





		MYASSERT (strlen(szSound) < 128);
		__int64 id = dwTerrain*1000000000 + idxLook*1000000 + idxWeapon*1000+idxAction;
		m_setSoundInfo[id]=szSound;
	}
	fclose(fp);
	return true;
}
const char* C3DRoleDataX::GetActionSound(DWORD idxLook, DWORD idxWeapon, DWORD idxAction, DWORD dwTerrain)
{
	if (idxAction == 100)
		return NULL;

	__int64 id = dwTerrain * 1000000000 + idxLook*1000000 + idxWeapon*1000+idxAction;
	MAP_GAMESOUNDINFO::iterator iter = m_setSoundInfo.find(id);
	if (iter != m_setSoundInfo.end())
		return iter->second.c_str();

	id = dwTerrain * 1000000000 + idxLook*1000000 + 999*1000+idxAction;
	iter = m_setSoundInfo.find(id);
	if (iter != m_setSoundInfo.end())
		return iter->second.c_str();

	id = idxLook*1000000 + idxWeapon*1000+idxAction;
	iter = m_setSoundInfo.find(id);
	if (iter != m_setSoundInfo.end())
		return iter->second.c_str();

	id = idxLook*1000000 + 999*1000+idxAction;
	iter = m_setSoundInfo.find(id);
	if (iter != m_setSoundInfo.end())
		return iter->second.c_str();

	return NULL;
}
void C3DRoleDataX::CreateShadowMask()
{
	m_setShadowMask.clear();
	char szIniFile[] = "ini/ShadowMask.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
		return;
	int nLook = 0;
	char szLine[1024];
	while (fgets(szLine, 1023, fp))
	{
		sscanf(szLine, "%u", &nLook);
		m_setShadowMask[nLook] = 0;
	}
	fclose(fp);
}
bool C3DRoleDataX::IsShadowMask(int nLook)
{
	return m_setShadowMask.find(nLook) == m_setShadowMask.end();
}
BOOL C3DRoleDataX::CreateTransFormInfo()
{
	m_setTransFormInfo.clear();
	CONST char INI_FILE[] = "ini/AdditiveSize.ini";
	char szTitle[64];
	char szSubtitle[64];

	strcpy(szTitle, "Header");
	strcpy(szSubtitle, "Amount");
	int nAmount = 0;
	::IniDataGet(INI_FILE, szTitle, szSubtitle, nAmount, true);
	for(int i = 0; i < nAmount; i ++)
	{
		int nIndex = 0;
		strcpy(szTitle, "Header");
		sprintf(szSubtitle, "Index%d", i);
		::IniDataGet(INI_FILE, szTitle, szSubtitle, nIndex, true);

		sprintf(szTitle, "Transform%d", nIndex);
		strcpy(szSubtitle, "Look");
		int nLook;
		::IniDataGet(INI_FILE, szTitle, szSubtitle, nLook, true);

		int nSize;
		strcpy(szSubtitle, "AdditiveSize");
		::IniDataGet(INI_FILE, szTitle, szSubtitle, nSize, true);
		CTransformInfo info;
		info.nLook = nLook;
		info.nAddSize = nSize;

		strcpy(szSubtitle, "Jump");
		char szJump[256];
		::IniStrGet(INI_FILE, szTitle, szSubtitle, szJump, true);
		if(strcmp(szJump, "ON") == 0)
			info.bCanJump = true;
		else
			info.bCanJump = false;

		int nScale;
		strcpy(szSubtitle, "Scale");
		::IniDataGet(INI_FILE, szTitle, szSubtitle, nScale, true);
		info.nScale = nScale;
		info.nIndex = nIndex;
		m_setTransFormInfo[nIndex] = info;
	}

	return true;
}
CTransformInfo* C3DRoleDataX::GetTransformInfo(int nIndex)
{
	MAP_TRANSFORMINFO::iterator iter = m_setTransFormInfo.find(nIndex);
	if (iter == m_setTransFormInfo.end())
		return NULL;
	return &iter->second;
}

BOOL C3DRoleDataX::CreateMonsterInfo(void)
{
	CONST CHAR INI_FILE[] = "ini/Monster.dat";
	FILE* fp = fopen(INI_FILE, "rb");
	MYASSERT(fp);
	m_setMonsterInfo.clear();

	int nAmount;
	fread(&nAmount, sizeof(int), 1, fp);
	for (int i = 0; i < nAmount; i++)
	{
		CMonsterInfo* pInfo = new CMonsterInfo;
		fread(pInfo, sizeof(CMonsterInfo), 1, fp);
		m_setMonsterInfo.push_back(pInfo);
	}
	fclose(fp);
	return true;
}
void C3DRoleDataX::DestroyMonsterInfo()
{
	int nAmount = m_setMonsterInfo.size();
	for(int i = nAmount-1; i >= 0; i --)
	{
		CMonsterInfo* pInfo = m_setMonsterInfo[i];
		if (pInfo)
			delete pInfo;
	}
	m_setMonsterInfo.clear();
}
const CMonsterInfo* C3DRoleDataX::GetMonsterInfo(const char* pszMonster)
{
	if (!pszMonster && strlen(pszMonster)>16)
		return NULL;

	int nInfoAmount = m_setMonsterInfo.size();
	for (int i=nInfoAmount-1; i>=0; i--)
	{
		CMonsterInfo* pInfo = m_setMonsterInfo[i];
		if (pInfo && 0 == strcmp(pszMonster, pInfo->szMonster))
			return pInfo;
	}

	return NULL;
}
const CMonsterInfo* C3DRoleDataX::GetMonsterInfoByType(DWORD idType)
{
	if (idType == 0)
		return NULL;

	int nInfoAmount = m_setMonsterInfo.size();
	for (int i=nInfoAmount-1; i>=0; i--)
	{
		CMonsterInfo* pInfo = m_setMonsterInfo[i];
		if (pInfo && idType == pInfo->idType)
			return pInfo;
	}

	return NULL;
}
BOOL C3DRoleDataX::CreateActionMapEffectInfo()
{
	const char szIniFile[] = "ini/ActionMap3DEffect.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", szIniFile);
		return false;
	}
	while (true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[256] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		atoi(szTitle);
		ActionMapEffectInfo info;
		BOOL bSucRead = true;
		bSucRead &= fscanf(fp, "Index=%d\n", &info.idx);
		bSucRead &= fscanf(fp, "Effect=%s\n", info.szEffect);
		bSucRead &= fscanf(fp, "ShowTime=%d\n", &info.nShowTime);
		bSucRead &= fscanf(fp, "Rotate=%d\n", &info.bRotate);
		if(!fscanf(fp, "Type=%d\n", &info.nType))
			info.nType = 0;
		if (!bSucRead)
		{
			::ErrorMsg("error data: %s of %s", szTitle, szIniFile);
			return false;
		}
		m_setMapEffectInfo[(__int64)info.idx] = info;
	}
	fclose(fp);
	return true;
}
const ActionMapEffectInfo* C3DRoleDataX::GetActionMapEffect (int nLook, int nAction, int nTerrain) const
{
	const int nWildCard = 999;
	__int64 idx = (__int64)nLook*1000000 + (__int64)nAction*1000 + nTerrain;
	MAP_ACTIONMAPEFFECT::const_iterator iter = m_setMapEffectInfo.find(idx);
	if (iter != m_setMapEffectInfo.end())
		return &iter->second;
	idx = (__int64)nWildCard*1000000 + (__int64)nAction*1000 + nTerrain;
	iter = m_setMapEffectInfo.find(idx);
	if (iter != m_setMapEffectInfo.end())
		return &iter->second;
	idx = (__int64)nLook*1000000 + (__int64)nWildCard*1000 + nTerrain;
	iter = m_setMapEffectInfo.find(idx);
	if (iter != m_setMapEffectInfo.end())
		return &iter->second;
	idx = (__int64)nLook*1000000 + (__int64)nAction*1000 + nWildCard;
	iter = m_setMapEffectInfo.find(idx);
	if (iter != m_setMapEffectInfo.end())
		return &iter->second;
	idx = (__int64)nWildCard*1000000 + (__int64)nWildCard*1000 + nTerrain;
	iter = m_setMapEffectInfo.find(idx);
	if (iter != m_setMapEffectInfo.end())
		return &iter->second;
	idx = (__int64)nWildCard*1000000 + (__int64)nAction*1000 + nWildCard;
	iter = m_setMapEffectInfo.find(idx);
	if (iter != m_setMapEffectInfo.end())
		return &iter->second;
	idx = (__int64)nLook*1000000 + (__int64)nWildCard*1000 + nWildCard;
	iter = m_setMapEffectInfo.find(idx);
	if (iter != m_setMapEffectInfo.end())
		return &iter->second;
	return NULL;
}
BOOL C3DRoleDataX::CreateMy3DEffectInfo()
{
	CONST CHAR INI_FILE[] = "ini/3DEffect.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}

	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;

		char szTitle[256] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;

		szTitle[strlen(szTitle)-1] = '\0';

		CMy3DEffectInfo info;
		memset(&info, 0L, sizeof(CMy3DEffectInfo));

		strcpy(info.szIndex, szTitle);

		BOOL bSuc = true;
		bSuc &= fscanf(fp, "Amount=%d\n", &info.nAmount);
		if (!bSuc)
		{
			::ErrorMsg("error part amount data: %s of %s", szTitle, INI_FILE);
			break;
		}

		for (int i=0; i<info.nAmount; i++)
		{
			char szIndex[256] = "";

			sprintf(szIndex, "EffectId%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &info.idEffect[i]);

			sprintf(szIndex, "TextureId%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &info.idTexture[i]);

			sprintf(szIndex, "ASB%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &info.nASB[i]);

			sprintf(szIndex, "ADB%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &info.nADB[i]);
		}

		bSuc &= fscanf(fp, "Delay=%d\n", &info.nDelay);
		bSuc &= fscanf(fp, "LoopTime=%d\n", &info.nLoopTime);
		bSuc &= fscanf(fp, "FrameInterval=%d\n", &info.nFrameInterval);
		bSuc &= fscanf(fp, "LoopInterval=%d\n", &info.nLoopInterval);
		bSuc &= fscanf(fp, "OffsetX=%d\n", &info.nOffsetX);
		bSuc &= fscanf(fp, "OffsetY=%d\n", &info.nOffsetY);
		bSuc &= fscanf(fp, "OffsetZ=%d\n", &info.nOffsetZ);
		if (!bSuc)
		{
			::ErrorMsg("error data: [%s] of %s", szTitle, INI_FILE);
			break;
		}

		m_setMy3DEffectInfo.push_back(info);
	}

	fclose(fp);
	return true;
}
const CMy3DEffectInfo* C3DRoleDataX::GetMy3DEffectInfo(const char* pszIndex)
{
	if (!pszIndex)
		return NULL;

	int nAmount = m_setMy3DEffectInfo.size();
	for (int i=nAmount-1; i>=0; i--)
	{
		if (0 == strcmp(m_setMy3DEffectInfo[i].szIndex, pszIndex))
			return &m_setMy3DEffectInfo[i];
	}

	return NULL;
}
void C3DRoleDataX::Color2Value(DWORD dwColor, D3DCOLORVALUE* pValue)
{
	const float fRate = 1.0f/255.0f;
	pValue->a = (dwColor >> 24) * fRate;
	pValue->r = ((dwColor >> 16) & 0xff) * fRate;
	pValue->g = ((dwColor >> 8) & 0xff) * fRate;
	pValue->b = (dwColor & 0xff) * fRate;
}
BOOL C3DRoleDataX::CreateMaterialInfo()
{
	FILE* fp = fopen("ini/Material.ini", "r");
	if (!fp)
		return false;
	int nAmount = 0;
	fscanf(fp, "material=%d\n", &nAmount);
	char szName[256] = "";
	DWORD dwAmbient = 0, dwDiffuse = 0, dwSpecular = 0, dwEmissive = 0, dwPower = 0;
	for (int i = 0; i < nAmount; i++)
	{
		fscanf(fp, "%s %x %x %x %x %u\n", szName, &dwAmbient, &dwDiffuse, &dwSpecular, &dwEmissive, &dwPower);
		D3DMATERIAL8 material;
		ZeroMemory(&material, sizeof(material));
		this->Color2Value(dwAmbient, &material.Ambient);
		this->Color2Value(dwDiffuse, &material.Diffuse);
		this->Color2Value(dwSpecular, &material.Specular);
		this->Color2Value(dwEmissive, &material.Emissive);
		material.Power = (float)dwPower;
		std::string strName = szName;
		m_setMaterial[strName] = material;
	}
	fclose(fp);
	return true;
}

void C3DRoleDataX::LoadCommonIni()
{
	const char szIniFile[]="ini/Common.ini";
	char szTitle[64];
	char szSubtitle[64];
	strcpy(szTitle, "Playerface");
	strcpy(szSubtitle, "MaleFaceAmount");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nMaleFaceAmount));
	strcpy(szSubtitle, "FemaleFaceAmount");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nFemaleFaceAmount));

	strcpy(szTitle, "EmblemAmount");
	strcpy(szSubtitle, "EmblemAmount");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nEmblemAmount));

	strcpy(szTitle, "Statuary");
	strcpy(szSubtitle, "LeaderScale");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nLeaderScale));
	strcpy(szSubtitle, "LeaderMaxLife");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nLeaderMaxLife));
	strcpy(szSubtitle, "AssistantScale");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nAssistantScale));
	strcpy(szSubtitle, "AssistantMaxLife");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nAssistantMaxLife));
	strcpy(szSubtitle, "SubLeaderScale");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nSubLeaderScale));
	strcpy(szSubtitle, "SubLeaderMaxLife");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nSubLeaderMaxLife));
}
const KeywordInfo* C3DRoleDataX::GetKeywordInfoByIndex(int nIndex)
{
	if (m_setKeyword.empty())
		return NULL;
	if ((DWORD)nIndex > m_setKeyword.size() || nIndex < 0)
		return NULL;
	return &*m_setKeyword.begin() + nIndex;
}
const KeywordInfo* C3DRoleDataX::GetKeywordInfo(const char* pszKey)
{
	for (std::vector<KeywordInfo>::iterator iter = m_setKeyword.begin(); iter != m_setKeyword.end(); iter++)
	{
		if (iter->strKey == pszKey)
			return &*iter;
	}
	return NULL;
}
int C3DRoleDataX::GetKeywordAmount()
{
	return m_setKeyword.size();
}
void C3DRoleDataX::CreateKeywordInfo()
{
	m_setKeyword.clear();
	char szIniFile[] = "ini/Keyword.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
		return;
	KeywordInfo info;
	char szLine[1024];
	while (fgets(szLine, 1023, fp))
	{
		int nIndex;
		char szKey[128], szValue[128];
		if (3 != sscanf(szLine, "%d=%s %s\n", &nIndex, szKey, szValue))
			continue;
		info.strKey = szKey;
		info.strValue = szValue;
		m_setKeyword.push_back(info);
	}
	fclose(fp);
}
BOOL C3DRoleDataX::Create3DSimpleObjInfo()
{
	CONST CHAR INI_FILE[] = "ini/3DSimpleObj.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[256] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		C3DSimpleObjInfo info;
		memset(&info, 0L, sizeof(C3DSimpleObjInfo));
		info.idType = atoi(szTitle+strlen("ObjIDType"));
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "PartAmount=%d\n", &info.nParts);
		if (!bSuc || info.nParts > _MAXPART_SIMPLEOBJ)
		{
			::ErrorMsg("error part amount data: %s of %s, must <= %d", szTitle, INI_FILE, _MAXPART_SIMPLEOBJ);
			break;
		}
		for (int i = 0; i < info.nParts; i++)
		{
			char szFormat[256] = "";
			sprintf(szFormat, "Part%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szFormat, &info.idMesh[i]);
			sprintf(szFormat, "Texture%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szFormat, &info.idTexture[i]);
			if (!bSuc)
			{
				::ErrorMsg("error data: %s of %s, must <= %d", szTitle, INI_FILE);
				break;
			}
		}
		m_set3DSimpleObjInfo.push_back(info);
	}
	fclose(fp);
	return true;
}
C3DSimpleObjInfo* C3DRoleDataX::Get3DSimpleObjInfo(OBJID idType)
{
	int nAmount = m_set3DSimpleObjInfo.size();
	for (int i = 0; i < nAmount; i++)
	{
		if (m_set3DSimpleObjInfo[i].idType == idType)
			return &m_set3DSimpleObjInfo[i];
	}
	::ErrorMsg("3DSimpleObj [%u] not found!", idType);
	if (m_set3DSimpleObjInfo.empty())
		return NULL;
	return &m_set3DSimpleObjInfo[0];
}
BOOL	C3DRoleDataX::CreateTerrainNpcTypeInfo()
{
	CONST CHAR INI_FILE[] = "ini/TerrainNpc.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[256] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		TerrainNpcTypeInfo info;
		info.nType = atoi(szTitle+strlen("NpcType"));
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "Name=%s\n", info.szNpcName);
		for(int i = 0; i < 8; i ++)
		{
			char szFile[_MAX_PATH] = "";
			int nDir = 0;
			fscanf(fp, "Dir%d=%s\n", &nDir, szFile);
			std::string str = szFile;
			info.setStr.push_back(str);
		}
		if (!bSuc)
		{
			fclose(fp);
			::ErrorMsg("error data: %s of %s", szTitle, INI_FILE);
			break;
		}
		m_setTerrainNpcTypeInfo.push_back(info);
	}
	fclose(fp);
	return true;
}
TerrainNpcTypeInfo*			C3DRoleDataX::GetTerrainNpcInfo(OBJID idType)
{
	int nAmount = m_setTerrainNpcTypeInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		if(m_setTerrainNpcTypeInfo[i].nType == idType)
		{
			return &m_setTerrainNpcTypeInfo[i];
		}
	}
	if(nAmount > 0)
		return &m_setTerrainNpcTypeInfo[0];
	return NULL;
}

BOOL C3DRoleDataX::CreateNpcTypeInfo()
{
	CONST CHAR INI_FILE[] = "ini/Npc.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[256] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		NpcTypeInfo* pInfo = new (std::nothrow) NpcTypeInfo;
		MYASSERT(pInfo);
		memset(pInfo, 0, sizeof(NpcTypeInfo));
		pInfo->nType = atoi(szTitle+strlen("NpcType"));
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "Name=%s\n", pInfo->szNpcName);
		bSuc &= fscanf(fp, "SimpleObjID=%u\n", &pInfo->idSimpleObj);
		bSuc &= fscanf(fp, "StandByMotion=%u\n", &pInfo->idMotionStandBy);
		bSuc &= fscanf(fp, "BlazeMotion=%u\n", &pInfo->idMotionBlaze);
		bSuc &= fscanf(fp, "BlazeMotion1=%u\n", &pInfo->idMotionBlaze1);
		bSuc &= fscanf(fp, "BlazeMotion2=%u\n", &pInfo->idMotionBlaze2);
		bSuc &= fscanf(fp, "RestMotion=%u\n", &pInfo->idMotionRest);
		bSuc &= fscanf(fp, "Effect=%s\n", pInfo->szEffectIndex);
		pInfo->nZoomPercent = 100;
		strcpy(pInfo->szNpcTitle, "");
		fscanf(fp, "ZoomPercent=%d\n", &pInfo->nZoomPercent);
		fscanf(fp, "Note=%s\n", pInfo->szNpcTitle);
		if(0 == strcmp(pInfo->szNpcTitle, "NULL"))
			strcpy(pInfo->szNpcTitle, "");
		pInfo->bMouseSign = true;
		fscanf(fp, "MouseSign=%d\n", &pInfo->bMouseSign);
		pInfo->bChangeDir = true;
		fscanf(fp, "ChangeDir=%d\n", &pInfo->bChangeDir);
		pInfo->nRight = pInfo->nLeft = pInfo->nBack = pInfo->nFront = 0;
		fscanf(fp, "FrontBlock=%d\n", &pInfo->nFront);
		fscanf(fp, "BackBlock=%d\n", &pInfo->nBack);
		fscanf(fp, "LeftBlock=%d\n", &pInfo->nLeft);
		fscanf(fp, "RightBlock=%d\n", &pInfo->nRight);
		if (!bSuc)
		{
			::ErrorMsg("error data: %s of %s", szTitle, INI_FILE);
			break;
		}
		m_setNpcType.push_back(pInfo);
	}
	fclose(fp);
	return true;
}
void C3DRoleDataX::DestroyNpcTypeInfo()
{
	int nAmount = m_setNpcType.size();
	for (int i = 0; i < nAmount; i++)
	{
		if (m_setNpcType[i])
			delete m_setNpcType[i];
		m_setNpcType[i] = NULL;
	}
	m_setNpcType.clear();
}
NpcTypeInfo* C3DRoleDataX::GetNpcTypeInfo(OBJID idType)
{
	int nAmount = m_setNpcType.size();
	for (int i = 0; i < nAmount; i++)
	{
		NpcTypeInfo* pInfo = m_setNpcType[i];
		if (pInfo && pInfo->nType == (int)idType)
			return pInfo;
	}
	return m_setNpcType[0];
}
NpcXTypeInfo* C3DRoleDataX::GetNpcXTypeInfo(int nType)
{
	if (m_setNpcXType.empty())
		return NULL;
	MAP_NPCXTYPEINFO::iterator iter = m_setNpcXType.find(nType);
	if (iter == m_setNpcXType.end())
		return &m_setNpcXType.begin()->second;
	return &iter->second;
}
BOOL C3DRoleDataX::CreateActionDelayInfo()
{
	CONST CHAR INI_FILE[] = "ini/ActionDelay.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return FALSE;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[256] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		DWORD dwKey = (DWORD) atoi(szTitle);
		CActionDelayInfo info;
		BOOL bSuc = TRUE;
		bSuc &= fscanf(fp, "WoundDelay=%u\n", &info.tmWoundDelay);
		bSuc &= fscanf(fp, "BlockDelay=%u\n", &info.tmBlockDelay);
		bSuc &= fscanf(fp, "DieDelay=%u\n",	&info.tmDieDelay);
		if (!bSuc)
		{
			::ErrorMsg("error data: %s of %s", szTitle, INI_FILE);
			return FALSE;
		}
		m_setActionDelayInfo[dwKey] = info;
	}
	fclose(fp);
	return TRUE;
}
CONST CActionDelayInfo*		C3DRoleDataX::GetActionDelayInfo	(DWORD dwKey) CONST
{
	std::map< DWORD, CActionDelayInfo >::const_iterator iter = m_setActionDelayInfo.find(dwKey);
	if (iter == m_setActionDelayInfo.end())
		return NULL;

	return &((*iter).second);
}
BOOL C3DRoleDataX::CreateWeaponInfo()
{
	CONST CHAR INI_FILE[] = "ini/WeaponEffect.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return FALSE;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[256] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		DWORD dwKey = (DWORD) atoi(szTitle);
		CWeaponInfo info;
		BOOL bSuc = TRUE;
		char szEffect[256] = "";
		bSuc &= fscanf(fp, "HitEffect=%s\n", szEffect);
		info.strHitEffect = szEffect;
		if (info.strHitEffect == "none")
			info.strHitEffect = "";
		char szSound[256] = "";
		bSuc &= fscanf(fp, "HitSound=%s\n", szSound);
		info.strHitSound = szSound;
		if (info.strHitSound == "none")
			info.strHitSound = "";
		bSuc &= fscanf(fp, "BlkEffect=%s\n", szEffect);
		info.strBlkEffect = szEffect;
		if (info.strBlkEffect == "none")
			info.strBlkEffect = "";
		bSuc &= fscanf(fp, "BlkSound=%s\n", szSound);
		info.strBlkSound = szSound;
		if (info.strBlkSound == "none")
			info.strBlkSound = "";
		if (!bSuc)
		{
			::ErrorMsg("error data: %s of %s", szTitle, INI_FILE);
			return FALSE;
		}
		m_setWeaponInfo[dwKey] = info;
	}
	fclose(fp);
	return TRUE;
}
CONST CWeaponInfo* C3DRoleDataX::GetWeaponInfo (DWORD dwKey) CONST
{
	std::map< DWORD, CWeaponInfo >::const_iterator iter = m_setWeaponInfo.find(dwKey);
	if (iter == m_setWeaponInfo.end())
		return NULL;

	return &((*iter).second);
}
CONST CMediaEffectInfo* C3DRoleDataX::GetMediaEffectInfo (DWORD dwKey) CONST
{
	std::map< DWORD, CMediaEffectInfo >::const_iterator iter = m_setMediaEffectInfo.find(dwKey);
	if (iter == m_setMediaEffectInfo.end())
		return NULL;

	return &((*iter).second);
}
CONST RestrainInfo* C3DRoleDataX::GetRestrainInfo (DWORD dwKey) CONST
{
	std::map< DWORD, RestrainInfo >::const_iterator iter = m_setRestrainInfo.find(dwKey);
	if (iter == m_setRestrainInfo.end())
		return NULL;

	return &((*iter).second);
}
BOOL C3DRoleDataX::CreateActionCtrlInfo()
{
	CONST CHAR INI_FILE[] = "ini/ActionCtrl.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return FALSE;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[256] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		__int64 dwKey = _atoi64(szTitle);
		CActionCtrlInfo info;
		BOOL bSuc = TRUE;
		bSuc &= fscanf(fp, "Section=%d\n", &info.nSection);
		info.nSection %= CActionCtrlInfo::MAX_ACTION_SECTION;
		for (int i = 0; i < info.nSection; i++)
		{
			char szFormat[256] = "";
			sprintf(szFormat, "TimePercent%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szFormat, &info.nTimePercent[i]);
			sprintf(szFormat, "MovePercent%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szFormat, &info.nMovePercent[i]);
		}
		if (!bSuc)
		{
			::ErrorMsg("error data: %s of %s", szTitle, INI_FILE);
			return FALSE;
		}
		m_setActionCtrlInfo[dwKey] = info;
	}
	fclose(fp);
	return TRUE;
}
CONST CActionCtrlInfo* C3DRoleDataX::GetActionCtrlInfo (__int64 dwKey) CONST
{
	std::map< __int64, CActionCtrlInfo >::const_iterator iter = m_setActionCtrlInfo.find(dwKey);
	if (iter != m_setActionCtrlInfo.end())
		return &((*iter).second);
	iter = m_setActionCtrlInfo.find(dwKey = dwKey%1000000 + 999*1000000);
	if (iter != m_setActionCtrlInfo.end())
		return &((*iter).second);
	iter = m_setActionCtrlInfo.find(dwKey = dwKey/1000000%1000*1000000 + 999*1000 + dwKey%1000);
	if (iter != m_setActionCtrlInfo.end())
		return &((*iter).second);
	iter = m_setActionCtrlInfo.find(dwKey = dwKey/1000*1000 + 999);
	if (iter != m_setActionCtrlInfo.end())
		return &((*iter).second);
	iter = m_setActionCtrlInfo.find(dwKey = dwKey%1000 + 999*1000 + 999*1000000);
	if (iter != m_setActionCtrlInfo.end())
		return &((*iter).second);
	iter = m_setActionCtrlInfo.find(dwKey = 999*1000000 + dwKey/1000%1000*1000 + 999);
	if (iter != m_setActionCtrlInfo.end())
		return &((*iter).second);
	iter = m_setActionCtrlInfo.find(dwKey = dwKey/1000000%1000*1000000 + 999*1000 + 999);
	if (iter != m_setActionCtrlInfo.end())
		return &((*iter).second);
	return NULL;
}
char* C3DRoleDataX::GetPkTitle(int nPkValue)
{
	for(int i = 0; i < m_setPkTitle.size(); i ++)
	{
		PkTitleInfo& info = m_setPkTitle[i];
		if(nPkValue <= info.nMaxPkValue && nPkValue >= info.nMinPkValue)
		{
			return info.szTitle;
		}
	}
	return NULL;
}
EffectInfo* C3DRoleDataX::GetEffectInfo(char* pszIndex)
{
	if(!pszIndex)
		return NULL;
	int nAmount = m_setEffectInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		EffectInfo& info = m_setEffectInfo[i];
		if(strcmp(info.szTitle, pszIndex) == 0)
		{
			return &info;
		}
	}
	return NULL;
}
BOOL C3DRoleDataX::CreateEffectInfo()
{
	CONST CHAR INI_FILE[] = "ini/Effect.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[256] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		EffectInfo info;
		memset(&info, 0L, sizeof(EffectInfo));
		strcpy(info.szTitle, szTitle);
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "AniTitle=%s\n", info.szAniTitle);
		bSuc &= fscanf(fp, "LoopTime=%d\n", &info.dwLoopTime);
		bSuc &= fscanf(fp, "FrameInterval=%d\n", &info.dwFrameInterval);
		bSuc &= fscanf(fp, "ShowWay=%d\n", &info.dwShowWay);
		bSuc &= fscanf(fp, "LoopInterval=%d\n", &info.dwLoopInterval);
		bSuc &= fscanf(fp, "OffsetX=%d\n", &info.nOffsetX);
		bSuc &= fscanf(fp, "OffsetY=%d\n", &info.nOffsetY);
		bSuc &= fscanf(fp, "Exigence=%d\n", &info.nExigence);
		bSuc &= fscanf(fp, "Delay=%d\n", &info.dwDelay);
		if (!bSuc)
		{
			::ErrorMsg("error data: %s of %s", szTitle, INI_FILE);
			break;
		}
		m_setEffectInfo.push_back(info);
	}
	fclose(fp);
	return true;
}

BOOL C3DRoleDataX::CreateMapMagicItemInfo()
{
	CONST CHAR INI_FILE[] = "ini/MapMagicItem.ini";
	FILE* fp = fopen(INI_FILE, "r");
	IF_NOT (fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[256] = "";
		int nType = 0;
		if (1 != sscanf(szLine, "[Type%d]", &nType))
			continue;
		MapMagicItemInfo info;
		memset(&info, 0L, sizeof(MapMagicItemInfo));
		info.idType = nType;
		BOOL bSucRead = true;
		bSucRead &= fscanf(fp, "Start=%s\n", info.szStart);
		bSucRead &= fscanf(fp, "Last=%s\n", info.szLast);
		bSucRead &= fscanf(fp, "End=%s\n", info.szEnd);
		fscanf(fp, "Name=%s\n", info.szName);
		fscanf(fp, "NameHeight=%d\n", &info.nNameHeight);
		char szColor[32];
		if (1 == fscanf(fp, "NameColor=%s\n", szColor))
			info.dwNameColor = strtoul(szColor, NULL, 16);
		if (!bSucRead)
		{
			::ErrorMsg("error data: %s of %s", szTitle, INI_FILE);
			break;
		}
		m_setMapMagicItem.push_back(info);
	}
	fclose(fp);
	return true;
}
MapMagicItemInfo*	C3DRoleDataX::GetMapMagicItemInfo(int nType)
{
	int nAmount = m_setMapMagicItem.size();
	for(int i = 0; i < nAmount; i ++)
	{
		if(m_setMapMagicItem[i].idType == nType)
			return &m_setMapMagicItem[i];
	}
	return NULL;
}
FlyingObjInfo*	C3DRoleDataX::GetFlyingObjInfo(OBJID idItem, OBJID idWeaponType)
{
	char szKey[256] = "";
	sprintf(szKey, "%u.%u", idWeaponType, idItem);
	MAP_FLYINGOBJINFO::iterator iter = m_setFlyObjInfo.find(szKey);
	if (iter != m_setFlyObjInfo.end())
		return &iter->second;
	sprintf(szKey, "%u.%u", 999999, idItem);
	iter = m_setFlyObjInfo.find(szKey);
	if (iter != m_setFlyObjInfo.end())
		return &iter->second;
	sprintf(szKey, "%u.%u", idWeaponType, 999999);
	iter = m_setFlyObjInfo.find(szKey);
	if (iter != m_setFlyObjInfo.end())
		return &iter->second;
	if (m_setFlyObjInfo.empty())
		return NULL;
	return &m_setFlyObjInfo.begin()->second;
}
TerrainWeatherInfo*	C3DRoleDataX::GetWeatherInfo(int nTerrain)
{
	int nAmount = m_setTerrainWeatherInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		if(m_setTerrainWeatherInfo[i].nTerrain == nTerrain)
			return &m_setTerrainWeatherInfo[i];
	}
	return NULL;
}
StatusEffectInfo*	C3DRoleDataX::GetStatusEffectInfoByIndex(int nIndex)
{
	int nAmount = m_setStatusEffectInfo.size();
	if(nIndex < 0 || nIndex >= nAmount)
		return NULL;
	return &m_setStatusEffectInfo[nIndex];
}
DWORD C3DRoleDataX::GetStatusEffectInfoAmount()
{
	return m_setStatusEffectInfo.size();
}

BOOL C3DRoleDataX::CreateStatusEffectInfo()
{
	char szIni[]="ini/statuseffect.ini";
	StatusEffectInfo info;
	FILE* fp = fopen(szIni, "r");
	IF_NOT (fp)
		return false;
	char szLine[1024] = { 0 };
	while (fgets(szLine, 1023, fp))
	{
		memset(&info, 0, sizeof(StatusEffectInfo));
		if (sscanf(szLine, "%I64x %s %s %I64x", &info.dwStatus, info.sz3DEffect, info.sz2DEffect, &info.dwStatus2))
			m_setStatusEffectInfo.push_back(info);
	}
	fclose(fp);
	return true;
}

BOOL	C3DRoleDataX::CreateUserHelpInfo()
{
	const char szDataFile[] = "ini/UserHelpInfo.dat";
	FILE* fp = fopen(szDataFile, "rb");
	MYASSERT(fp);

	char szHeader[32];
	fread(szHeader, sizeof(char), 32, fp);

	DWORD dwVersion;
	fread(&dwVersion, sizeof(DWORD), 1, fp);

	DWORD dwRecordAmount;
	fread(&dwRecordAmount, sizeof(DWORD), 1, fp);
	for(DWORD dwCounter = 0; dwCounter < dwRecordAmount; dwCounter++)
	{
		UserHelpInfo* pInfo = new (std::nothrow) UserHelpInfo;
		MYASSERT(pInfo);
		fread(&pInfo->nMaxLevel, sizeof(int), 1, fp);
		fread(&pInfo->nMinLevel, sizeof(int), 1, fp);
		fread(&pInfo->nProfession, sizeof(int), 1, fp);
		fread(&pInfo->nSex,sizeof(int),1,fp);
		fread(&pInfo->nMapId,sizeof(int),1,fp);
		fread(&pInfo->nStatus,sizeof(int),1,fp);
		fread(&pInfo->nStatusLevel,sizeof(int),1,fp);
		fread(&pInfo->nItemType,sizeof(int),1,fp);
		fread(&pInfo->nMagicId,sizeof(int),1,fp);
		fread(&pInfo->nMagicLevel,sizeof(int),1,fp);

		if(pInfo->nMaxLevel <0) pInfo->nMaxLevel = 0;
		if(pInfo->nMinLevel <0) pInfo->nMinLevel = 0;
		if(pInfo->nProfession <0) pInfo->nProfession = 0;
		if(pInfo->nSex <0) pInfo->nSex = 0;
		if(pInfo->nMapId <0) pInfo->nMapId = 0;
		if(pInfo->nStatus <0) pInfo->nStatus = 0;
		if(pInfo->nStatusLevel <0) pInfo->nStatusLevel = 0;
		if(pInfo->nItemType <0) pInfo->nItemType = 0;
		if(pInfo->nMagicId <0) pInfo->nMagicId = 0;
		if(pInfo->nMagicLevel <0) pInfo->nMagicLevel = 0;

		DWORD dwStrAmount;
		fread(&dwStrAmount, sizeof(DWORD), 1, fp);
		for(DWORD dwStrCounter = 0; dwStrCounter < dwStrAmount; dwStrCounter++)
		{
			DWORD dwLength;
			fread(&dwLength, sizeof(DWORD), 1, fp);

			char szStr[256];
			fread(szStr, sizeof(char), dwLength, fp);
			std::string str = szStr;
			pInfo->m_setStr.push_back(str);
		}
		m_setUserHelpInfo.push_back(pInfo);
	}
	fclose(fp);
	return true;
}
void	C3DRoleDataX::DestroyUserHelpInfo()
{
	int nAmount = m_setUserHelpInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		UserHelpInfo* pInfo = m_setUserHelpInfo[i];
		SAFE_DELETE(pInfo);
	}
	m_setUserHelpInfo.clear();
}
UserHelpInfo* C3DRoleDataX::GetUserHelpInfoByIndex(int nIndex)
{
	int nAmount = m_setUserHelpInfo.size();
	if (nIndex<0 || nIndex >=nAmount)
		return NULL;
	return m_setUserHelpInfo[nIndex];
}
int C3DRoleDataX::GetUserHelpInfoAmount()
{
	return m_setUserHelpInfo.size();
}
const char*	C3DRoleDataX::GetUserHelpInfoLineByIndex(int nProfessional, int nLevel, int nSex,int nMapId,int nStatus,int nStatusLevel,int nItemType,int nMagicId, int nIndex)
{
	int nAmount = m_setUserHelpInfo.size();
	for(int i = 1; i < nAmount; i ++)
	{
		UserHelpInfo* pInfo = m_setUserHelpInfo[i];
		if(pInfo
			&& pInfo->nProfession == nProfessional
			&& nLevel <= pInfo->nMaxLevel
			&& nLevel >= pInfo->nMinLevel
			&& nStatus == pInfo->nStatus
			&& nStatusLevel == pInfo->nStatusLevel
			&& nSex == pInfo->nSex
			&& nMapId == pInfo->nMapId
			&& nItemType == pInfo->nItemType
			&& nMagicId == pInfo->nMagicId)
		{
			int nStrAmount = pInfo->m_setStr.size();
			if(nIndex >= nStrAmount || nIndex < 0)
				return NULL;
			return pInfo->m_setStr[nIndex].c_str();
		}
	}
	if(nAmount == 0)
		return NULL;
	UserHelpInfo* pInfo = m_setUserHelpInfo[0];
	if(!pInfo)
		return NULL;
	int nStrAmount = pInfo->m_setStr.size();
	if(nIndex >= nStrAmount || nIndex < 0)
		return NULL;
	return pInfo->m_setStr[nIndex].c_str();
}
int		C3DRoleDataX::GetUserHelpInfoLineAmount(int nProfessional, int nLevel, int nSex,int nMapId,int nStatus,int nStatusLevel,int nItemType,int nMagicId)
{
	int nAmount = m_setUserHelpInfo.size();
	UserHelpInfo* pInfo = NULL;
	for(int i = 1; i < nAmount; i ++)
	{
		pInfo = m_setUserHelpInfo[i];
		if(pInfo
			&& pInfo->nProfession == nProfessional
			&& nLevel <= pInfo->nMaxLevel
			&& nLevel >= pInfo->nMinLevel
			&& nStatus == pInfo->nStatus
			&& nStatusLevel == pInfo->nStatusLevel
			&& nSex == pInfo->nSex
			&& nMapId == pInfo->nMapId
			&& nItemType == pInfo->nItemType
			&& nMagicId == pInfo->nMagicId)
		{
			return pInfo->m_setStr.size();
		}
	}
	if(nAmount == 0)
		return 0;
	pInfo = m_setUserHelpInfo[0];
	if(!pInfo)
		return 0;
	return pInfo->m_setStr.size();
}
int							C3DRoleDataX::GetTipsAmount()
{
	return m_setTipsInfo.size();
}
int							C3DRoleDataX::GetTipLineAmount(int nIndex)
{
	int nAmount = m_setTipsInfo.size();
	if((nIndex < 0) || (nIndex >= nAmount))
		return 0;
	return m_setTipsInfo[nIndex].m_setStr.size();
}
char*						C3DRoleDataX::GetTipLine(int nTipIndex, int nLineIndex)
{
	int nAmount = m_setTipsInfo.size();
	if((nTipIndex < 0) || (nTipIndex >= nAmount))
		return NULL;
	TipsInfo* pInfo = &m_setTipsInfo[nTipIndex];
	nAmount = pInfo->m_setStr.size();
	if((nLineIndex < 0) || (nLineIndex >= nAmount))
		return NULL;
	return (char*)pInfo->m_setStr[nLineIndex].c_str();
}
BOOL C3DRoleDataX::CreateTextAction()
{
	char szIniFile[] = "ini/TxtAction.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
		return false;
	char szAction[256], szText[256];
	while (EOF != fscanf(fp, "%s  %s\n", szAction, szText))
	{
		TextActionInfo info;
		info.strAction = szAction;
		info.strText = szText;
		m_setTextAction.push_back(info);
	}
	fclose(fp);
	return true;
}
int C3DRoleDataX::GetTextActionAmount()
{
	return m_setTextAction.size();
}
const char* C3DRoleDataX::GetTextActionTitle(int nIndex)
{
	if (nIndex < 0 || nIndex >= (int) m_setTextAction.size())
		return NULL;
	return m_setTextAction[nIndex].strAction.c_str();
}
const char* C3DRoleDataX::GetTextAction(int nIndex)
{
	if (nIndex < 0 || nIndex >= (int) m_setTextAction.size())
		return NULL;
	return m_setTextAction[nIndex].strText.c_str();
}
BOOL	C3DRoleDataX::CreatePetInfo()
{
 	const char szPetData[]	=	"ini/pet.dat";
	FILE* fp = fopen(szPetData, "rb");
	if(!fp)
		return false;
	int nRecordAmount = 0;
	fread(&nRecordAmount, sizeof(int), 1, fp);
	for(int i = 0; i < nRecordAmount; i ++)
	{
		PetInfo info;
		DWORD dwMethodAmount = 0;
		fread(&dwMethodAmount, sizeof(DWORD), 1, fp);
		DWORD dwMyCheck = 0;
		for(DWORD j = 0; j < dwMethodAmount; j++)
		{
			int nMethod = 0;
			fread(&nMethod, sizeof(int), 1, fp);
			info.setLocateTargetMethod.push_back(nMethod);
			dwMyCheck += nMethod;
		}
		dwMyCheck = dwMethodAmount*dwMyCheck;
		fread(&info.nEnvMethod, sizeof(int), 1, fp);
		fread(&info.nAddSize, sizeof(int), 1, fp);
		fread(&info.nScale, sizeof(int), 1, fp);
		fread(&info.nAttackRange, sizeof(int), 1, fp);
		fread(&info.dwAttackInterval, sizeof(DWORD), 1, fp);
		DWORD dwCheck = 0;
		fread(&dwCheck, sizeof(DWORD), 1, fp);
		dwMyCheck += info.nEnvMethod + info.setLocateTargetMethod.size() * 2
			+ info.nAddSize + info.nAttackRange * info.dwAttackInterval;
		if(dwCheck != dwMyCheck)
			exit(-1);
		m_setPetInfo.push_back(info);
	}
	fclose(fp);
	return true;
}
PetInfo*	C3DRoleDataX::GetPetInfo(int nIndex)
{
	int nAmount = m_setPetInfo.size();
	if(nIndex < 0 || nIndex >= nAmount)
		return NULL;
	return &m_setPetInfo[nIndex];
}
GameMapInfo*	C3DRoleDataX::GetGameMapInfo(OBJID idMap)
{
	MAP_GAMEMAPINFO::iterator iter = m_setGameMapInfo.find(idMap);
	if (iter != m_setGameMapInfo.end())
		return &iter->second;
	return NULL;
}
ItemEffectInfo* C3DRoleDataX::GetItemEffectInfo(DWORD idType)
{
	std::map<DWORD, ItemEffectInfo>::iterator iter = m_setItemEffect.find(idType);
	if (iter == m_setItemEffect.end())
		return NULL;
	return &iter->second;
}
void C3DRoleDataX::CreateItemEffectInfo()
{
	char szIniFile[] = "ini/itemeffect.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
		return;
	char szLine[1024];
	while (fgets(szLine, 1023, fp))
	{
		DWORD idType;
		char sz0[256], sz1[256], sz2[256], sz3[256], sz4[256];
		if (6 != sscanf(szLine, "%u %s %s %s %s %s\n", &idType, sz0, sz1, sz2, sz3, sz4))
			continue;
		ItemEffectInfo info;
		info.strEffect0 = sz0;
		info.strEffect1 = sz1;
		info.strEffect2 = sz2;
		info.strEffect3 = sz3;
		info.strEffect4 = sz4;
		m_setItemEffect[idType] = info;
	}
	fclose(fp);
}
BOOL C3DRoleDataX::CreateNobilityTitleInfo()
{
	this->DestroyNobilityTitleInfo();
	const char szIniFile[] = "ini/Common.ini";
	char szTitle[64];
	char szSubtitle[64];
	strcpy(szTitle, "NobilityTitle");
	strcpy(szSubtitle, "Amount");
	int nAmount = 0;
	::IniDataGet(szIniFile, szTitle, szSubtitle, nAmount, true);
	for (int i = 0; i < nAmount; i++)
	{
		char szStr[64];
		sprintf(szSubtitle, "Title%d", i);
		::IniStrGet(szIniFile, szTitle, szSubtitle, szStr, true);
		m_setNobilityTitle.push_back(szStr);
	}
	return true;
}
void C3DRoleDataX::DestroyNobilityTitleInfo()
{
	m_setNobilityTitle.clear();
}
const char* C3DRoleDataX::GetNobilityTitle(int nIndex)
{
	int nAmount = m_setNobilityTitle.size();
	if (nIndex < 0 || nIndex >= nAmount)
		return NULL;
	return m_setNobilityTitle[nIndex].c_str();
}
void C3DRoleDataX::CreateSocialityAction()
{
	m_setSocialityAction.clear();
	m_setSocialityId.clear();
	char szIniFile[] = "ini/SocialityAction.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
		return;
	char szLine[1024] = "";
	while (fgets(szLine, 1023, fp))
	{
		int nFirst;
		DWORD idAction;
		char szName[64];
		int n0, n1, n2, n3, n4, nData, n5;
		if (10 == sscanf(szLine, "%d %d %s %d %d %d %d %d %d %d\n", &nFirst, &idAction, szName, &n0, &n1, &n2, &n3, &n4, &nData, &n5))
		{
			SocialityActionInfo info;
			info.strName = szName;
			info.nData = nData;
			info.wReserved = 0;
			info.wData0 = (WORD)n0;
			info.ucData1 = (BYTE)n1;
			info.ucData2 = (BYTE)n2;
			info.ucData3 = (BYTE)n3;
			info.ucHidden = (BYTE)n4;
			info.ucData4 = (BYTE)n5;
			m_setSocialityAction[idAction] = info;
			if (!info.ucHidden)
				m_setSocialityId.push_back(idAction);
		}
		memset(szLine, 0, sizeof(szLine));
	}
	fclose(fp);
}
DWORD C3DRoleDataX::GetSocialityActionId(int nIndex)
{
	if (nIndex < 0)
		return 0;
	if ((DWORD)nIndex >= m_setSocialityId.size())
		return 0;
	return m_setSocialityId[nIndex];
}
SocialityActionInfo* C3DRoleDataX::GetSocialityAction(DWORD idAction)
{
	std::map<DWORD, SocialityActionInfo>::iterator iter = m_setSocialityAction.find(idAction);
	if (iter == m_setSocialityAction.end())
		return NULL;
	return &iter->second;
}
int C3DRoleDataX::GetSocialityActionAmount()
{
	return m_setSocialityId.size();
}
void C3DRoleDataX::CreateTalentInfo()
{
	m_setTalentInfo.clear();
	char szIniFile[] = "ini/TalentType.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
		return;
	int nAmount = 0;
	fscanf(fp, "Amount=%d\n", &nAmount);
	char szName[256] = "";
	char szNote[256] = "";
	char szLine[1024] = "";
	for (int i = 0; i < nAmount; i++)
	{
		fgets(szLine, 1023, fp);
		TalentInfo info;
		int nWord0, nWord1, nWord2, nWord3, nWord4, nWord5;
		int* p1 = info.nData1;
		int* p2 = info.nData2;
		int* p3 = info.nData3;
		if (0x34 != sscanf(szLine, "%d %d %s %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %s\n",
			&info.idType, &info.nData0, szName, &nWord0, &nWord1,
			p1, p1+1, p1+2, p1+3, p1+4, p1+5, p1+6, p1+7, p1+8, p1+9, p1+10, p1+11, p1+12, p1+13, p1+14, p1+15, p1+16, p1+17, p1+18,
			&nWord2, &nWord3,
			p2, p2+1, p2+2, p2+3, p2+4, p2+5, p2+6, p2+7, p2+8, p2+9, p2+10, p2+11, p2+12, p2+13, p2+14,
			&nWord4, &nWord5,
			p3, p3+1, p3+2, p3+3, p3+4, p3+5, p3+6, p3+7,
			szNote))
			continue;
		info.wData0 = (WORD)nWord0;
		info.wData1 = (WORD)nWord1;
		info.wData2 = (WORD)nWord2;
		info.wData3 = (WORD)nWord3;
		info.wData4 = (WORD)nWord4;
		info.wData5 = (WORD)nWord5;
		WORD* pwData = (WORD*)&info.nData1[7];
		*pwData = (WORD)(*pwData / 10);
		::ReplaceString(szName, '~', ' ');
		::ReplaceString(szNote, '~', ' ');
		info.strName = szName;
		info.strNote = szNote;
		info.nData0 &= 0xFFFF; info.nData1[0] &= 0xFFFF; info.nData1[7] &= 0xFFFF; info.nData2[1] &= 0xFFFF; info.nData2[3] &= 0xFFFF; info.nData2[5] &= 0xFFFF; info.nData2[8] &= 0xFFFF; info.nData3[7] &= 0xFFFF; m_setTalentInfo[info.idType] = info;
	}
	fclose(fp);
}
void C3DRoleDataX::CreateChangeEgg()
{
	m_setChangeEgg.clear();
	char szIniFile[] = "ini/ChangeEgg.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
		return;
	char szLine[1024];
	while (fgets(szLine, 1023, fp))
	{
		if (szLine[0] == ';')
			continue;
		ChangeEggInfo info;
		if (2 != sscanf(szLine, "%u %u\n", &info.idKey, &info.idValue))
			continue;
		m_setChangeEgg.push_back(info);
	}
	fclose(fp);
}
DWORD C3DRoleDataX::GetChangeEgg(DWORD idKey)
{
	for (std::vector<ChangeEggInfo>::iterator iter = m_setChangeEgg.begin(); iter != m_setChangeEgg.end(); iter++)
	{
		if (iter->idKey == idKey)
			return iter->idValue;
	}
	return 0;
}
TalentInfo* C3DRoleDataX::GetTalentInfo(DWORD idType)
{
	std::map<DWORD, TalentInfo>::iterator iter = m_setTalentInfo.find(idType);
	if (iter == m_setTalentInfo.end())
		return NULL;
	return &iter->second;
}
int C3DRoleDataX::GetDynaRankAmount()
{
	return m_setDynaRank.size();
}
DynaRankInfo* C3DRoleDataX::GetDynaRankInfoByIndex(int nIndex)
{
	if (m_setDynaRank.empty() || nIndex < 0 || (DWORD)nIndex >= m_setDynaRank.size())
		return NULL;
	return &m_setDynaRank[nIndex];
}
DynaRankInfo* C3DRoleDataX::GetDynaRankInfo(int nValue, int nIndex)
{
	for (std::vector<DynaRankInfo>::iterator iter = m_setDynaRank.begin(); iter != m_setDynaRank.end(); iter++)
	{
		if (iter->nMin <= nValue && iter->nMax >= nValue)
		{
			if (iter->setStr.empty() || (DWORD)nIndex >= iter->setStr.size() || nIndex < 0)
				return NULL;
			if (iter->setStr[nIndex] == "null")
				return NULL;
			return &*iter;
		}
	}
	return NULL;
}
void C3DRoleDataX::CreateDynaRankInfo()
{
	m_setDynaRank.clear();
	char szIniFile[] = "ini/Dynarank.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
		return;
	char szLine[1024];
	while (fgets(szLine, 1023, fp))
	{
		if (szLine[0] == ';')
			continue;
		DynaRankInfo info;
		char szStr[6][128];
		if (8 != sscanf(szLine, "%d %d %s %s %s %s %s %s\n", &info.nMin, &info.nMax, szStr[0], szStr[1], szStr[2], szStr[3], szStr[4], szStr[5]))
			continue;
		for (int i = 0; i < 6; i++)
		{
			std::string str = szStr[i];
			info.setStr.push_back(str);
		}
		m_setDynaRank.push_back(info);
	}
	fclose(fp);
}
DynamicRankInfo* C3DRoleDataX::GetDynamicRankInfo(int idRank)
{
	for (std::vector<DynamicRankInfo>::iterator iter = m_setDynamicRank.begin(); iter != m_setDynamicRank.end(); iter++)
	{
		if (iter->idRank == idRank)
			return &*iter;
	}
	return NULL;
}
void C3DRoleDataX::CreateDynamicRankInfo()
{
	m_setDynamicRank.clear();
	char szIniFile[] = "ini/DynamicRank.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
		return;
	char szLine[1024];
	int nLine = 0;
	while (fgets(szLine, 1023, fp))
	{
		DynamicRankInfo info;
		char szStr[4][128];
		if (5 != sscanf(szLine, "%d=%s %s %s %s\n", &info.idRank, szStr[0], szStr[1], szStr[2], szStr[3]))
		{
			char szError[256];
			sprintf(szError, "DynamicRank.ini Read Error in line of %d!", nLine);
			::ErrorMsg(szError);
			break;
		}
		for (int i = 0; i < 4; i++)
		{
			std::string str = szStr[i];
			info.setStr.push_back(str);
		}
		m_setDynamicRank.push_back(info);
		nLine++;
	}
	fclose(fp);
}
GradeInfo* C3DRoleDataX::GetGradeInfo(int nValue)
{
	for (DWORD i = 0; i < m_setGrade.size(); i++)
	{
		GradeInfo info = m_setGrade[i];
		if (nValue >= info.nMin && nValue < info.nMax)
			return &m_setGrade[i];
	}
	return NULL;
}
void C3DRoleDataX::CreateGradeInfo()
{
	m_setGrade.clear();
	char szIniFile[] = "ini/grade.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
		return;
	GradeInfo info;
	while (EOF != fscanf(fp, "%s =%d,%d\n", info.szName, &info.nMin, &info.nMax))
		m_setGrade.push_back(info);
	fclose(fp);
}
BOOL C3DRoleDataX::GetDisdain(int nKey, int* pValue)
{
	std::map<int, DisdainInfo*>::iterator iter = m_setDisdain.find(nKey);
	if (iter != m_setDisdain.end())
	{
		*pValue = iter->second->nValue;
		return true;
	}
	int nMin = 99999, nMax = -99999;
	for (iter = m_setDisdain.begin(); iter != m_setDisdain.end(); iter++)
	{
		int nThis = iter->second->nKey;
		if (nThis < nMin)
			nMin = nThis;
		if (nThis > nMax)
			nMax = nThis;
	}
	if (nKey >= nMax)
		*pValue = m_setDisdain[nMax]->nValue;
	else if (nKey <= nMin)
		*pValue = m_setDisdain[nMin]->nValue;
	return false;
}
void C3DRoleDataX::CreateDisdainInfo()
{
	char szDataFile[] = "ini/Disdain.dat";
	FILE* fp = fopen(szDataFile, "rb");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", szDataFile);
		return;
	}
	m_setDisdain.clear();
	int nAmount = 0;
	fread(&nAmount, sizeof(int), 1, fp);
	for (int i = 0; i < nAmount; i++)
	{
		DisdainInfo* pInfo = new DisdainInfo;
		fread(pInfo, sizeof(DisdainInfo), 1, fp);
		m_setDisdain[pInfo->nKey] = pInfo;
	}
	fclose(fp);
}
void C3DRoleDataX::DestroyDisdainInfo()
{
	for (std::map<int, DisdainInfo*>::iterator iter = m_setDisdain.begin(); iter != m_setDisdain.end(); iter++)
	{
		if (iter->second)
		{
			delete iter->second;
			iter->second = NULL;
		}
	}
	m_setDisdain.clear();
}
BOOL C3DRoleDataX::CreateHonorTitleInfo()
{
	this->DestroyHonorTitleInfo();
	const char szIniFile[] = "ini/Common.ini";
	char szTitle[64];
	char szSubtitle[64];
	strcpy(szTitle, "HonorTitle");
	strcpy(szSubtitle, "Amount");
	int nAmount = 0;
	::IniDataGet(szIniFile, szTitle, szSubtitle, nAmount, true);
	for (int i = 0; i < nAmount; i++)
	{
		char szStr[64];
		sprintf(szSubtitle, "Title%d", i);
		::IniStrGet(szIniFile, szTitle, szSubtitle, szStr, true);
		m_setHonorTitle.push_back(szStr);
	}
	return true;
}
void C3DRoleDataX::DestroyHonorTitleInfo()
{
	m_setHonorTitle.clear();
}
const char* C3DRoleDataX::GetHonorTitle(int nIndex)
{
	int nAmount = m_setHonorTitle.size();
	if (nIndex < 0 || nIndex >= nAmount)
		return NULL;
	return m_setHonorTitle[nIndex].c_str();
}
BOOL C3DRoleDataX::CreateMedalInfo()
{
	this->DestroyMedalInfo();
	const char szIniFile[] = "ini/Common.ini";
	char szTitle[64];
	char szSubtitle[64];
	strcpy(szTitle, "MedalTitle");
	strcpy(szSubtitle, "Amount");
	int nAmount = 0;
	::IniDataGet(szIniFile, szTitle, szSubtitle, nAmount, true);
	for (int i = 0; i < nAmount; i++)
	{
		char szStr[64];
		sprintf(szSubtitle, "Title%d", i);
		::IniStrGet(szIniFile, szTitle, szSubtitle, szStr, true);
		m_setMedal.push_back(szStr);
	}
	return true;
}
void C3DRoleDataX::DestroyMedalInfo()
{
	m_setMedal.clear();
}
const char* C3DRoleDataX::GetMedal(int nIndex)
{
	int nAmount = m_setMedal.size();
	if (nIndex < 0 || nIndex >= nAmount)
		return NULL;
	return m_setMedal[nIndex].c_str();
}
EffectIndex* C3DRoleDataX::GetEffectIndexInfo(OBJID id)
{
	std::map<OBJID, EffectIndex>::iterator iter = m_setEffectIndexInfo.find(id);
	if (iter != m_setEffectIndexInfo.end())
		return &iter->second;
	return NULL;
}
BOOL C3DRoleDataX::CreateEffectIndexInfo()
{
	this->DestroyEffectIndexInfo();
	const char szIniFile[] = "ini/Effectindex.ini";
	FILE* fp = fopen(szIniFile, "r");
	if(fp)
	{
		char szLine[1024];
		while(NULL != fgets(szLine, 1023, fp))
		{
			if(strlen(szLine) <= 0)
				continue;
			if(szLine[0] == ';')
				continue;
			DWORD			dwID;
			char			strEffect[256];
			char			strWave[256];
			DWORD			dwData;
			if(4 == sscanf(szLine, "%u %s %s %u\n", &dwID, strEffect, strWave, &dwData))
			{
				EffectIndex info;
				info.strEffect = strEffect;
				info.strWave = strWave;
				info.dwData = dwData;
				m_setEffectIndexInfo[dwID] = info;
			}
		}
		fclose(fp);
	}
	return true;
}
void C3DRoleDataX::DestroyEffectIndexInfo()
{
	m_setEffectIndexInfo.clear();
}
BOOL C3DRoleDataX::CreateTrackInfo()
{
	const char szIniFile[] = "ini/track.ini";
	FILE* fp = fopen(szIniFile, "r");
	if(fp)
	{
		char szLine[1024];
		while(NULL != fgets(szLine, 1023, fp))
		{
			if(strlen(szLine) <= 0)
				continue;
			if(szLine[0] == ';')
				continue;
			DWORD			dwID;
			int				nAction;
			int				nStartFrame;
			int				nEndFrame;
			int				nFrameInterval;
			int				nHeight;
			char			strEffect[256];
			char			strWave[256];
			if(8 == sscanf(szLine, "%u %d %d %d %d %d %s %s\n", &dwID,
				&nAction, &nStartFrame, &nEndFrame, &nFrameInterval,
				&nHeight, strEffect, strWave))
			{
				TrackInfo* pInfo = new (std::nothrow) TrackInfo;
				if(pInfo)
				{
					pInfo->dwID = dwID;
					pInfo->nAction = nAction;
					pInfo->nStartFrame = nStartFrame;
					pInfo->nEndFrame = nEndFrame;
					pInfo->nFrameInterval = nFrameInterval;
					pInfo->nHeight = nHeight;
					pInfo->strEffect = strEffect;
					pInfo->strWave = strWave;
					std::map<OBJID, TrackInfo*>::iterator iter = m_setTrackInfo.find(pInfo->dwID);
					if (iter != m_setTrackInfo.end())
						SAFE_DELETE(iter->second);
					m_setTrackInfo[pInfo->dwID] = pInfo;
				}
			}
		}
		fclose(fp);
	}
	return true;
}
void C3DRoleDataX::DestroyTrackInfo()
{
	std::map<OBJID, TrackInfo*>::iterator iter = m_setTrackInfo.begin();
	while(iter != m_setTrackInfo.end())
	{
		SAFE_DELETE(iter->second);
		iter ++;
	}
	m_setTrackInfo.clear();
}
TrackInfo* C3DRoleDataX::GetTrackInfo(OBJID id)
{
	std::map<OBJID, TrackInfo*>::iterator iter = m_setTrackInfo.find(id);
	if(iter != m_setTrackInfo.end())
		return iter->second;
	return NULL;
}
IAni* C3DRoleDataX::GetItemMinIcon ( OBJID idItemType, int nExigence )
{
	if(idItemType == 0)
	{
		return NULL;
	}
	else
	{
		char szAniFile[] = "ani/ItemMinIcon.Ani";
		char szTitle[64];
		sprintf(szTitle, "Item%d", idItemType);
		IAni* pAni = ::GameDataSetQuery()->GetDataAni(szAniFile, szTitle, nExigence);
		if (!pAni)
		{
			pAni = ::GameDataSetQuery()->GetDataAni(szAniFile, "ItemDefault", nExigence);
		}

		return pAni;
	}
}
IAni* C3DRoleDataX::GetPlayerFaceIcon ( int nFace, int nLook, int nExigence )
{
	char szAniFile[] = "ani/PlayerFace.Ani";
	char szTitle[64];
	if (nFace < 0)
		nFace = 0;
	sprintf(szTitle, "Face%d", (nFace%1000+1)*10000 + nLook);
	return ::GameDataSetQuery()->GetDataAni(szAniFile, szTitle, nExigence);
}

IAni* C3DRoleDataX::GetNpcFaceIcon ( int nFace, int nExigence )
{
	char szAniFile[] = "ani/NpcFace.Ani";
	char szTitle[64];
	sprintf(szTitle, "Face%d", nFace);
	return ::GameDataSetQuery()->GetDataAni(szAniFile, szTitle, nExigence);
}
void C3DRoleDataX::CreateChatTips()
{
	this->DestroyChatTips();
	char szIniFile[] = "ini/ChatTips.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", szIniFile);
		return;
	}
	int nAmount = 0;
	fscanf(fp, "Amount=%d\n", &nAmount);
	for (int i = 1; i <= nAmount; i++)
	{
		char szSection[256] = "";
		char szNote[512] = "";
		sprintf(szSection, "ChatTips%04d", i);
		if (0 == GetPrivateProfileStringA(szSection, "note", "", szNote, 0x200, szIniFile))
		{
			::ErrorMsg("error part amount data: %s of %s", szSection, szIniFile);
			break;
		}
		std::string str = szNote;
		m_setChatTips.push_back(str);
	}
	fclose(fp);
}
const char* C3DRoleDataX::GetChatTip(int nIndex)
{
	if (nIndex < 0 || m_setChatTips.empty() || (DWORD)nIndex >= m_setChatTips.size())
		return "NULL";
	return m_setChatTips[nIndex].c_str();
}
int C3DRoleDataX::GetChatTipAmount()
{
	return m_setChatTips.size();
}
void C3DRoleDataX::DestroyChatTips()
{
	m_setChatTips.clear();
}
void C3DRoleDataX::CreateGlobalVariable()
{
	this->DestroyGlobalVariable();
	char szIniFile[] = "ini/GlobalVariable.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
		return;
	char szLine[1024];
	while (fgets(szLine, 1023, fp))
	{
		GlobalVariableInfo info;
		char szName[128];
		if (8 != sscanf(szLine, "%d %d %d %d %d %d %d %s\n", &info.idVar, &info.nData[0], &info.nData[1], &info.nData[2], &info.nData[3], &info.nData[4], &info.nData[5], szName))
			continue;
		info.strName = szName;
		m_setGlobalVariable.push_back(info);
	}
	fclose(fp);
}
GlobalVariableInfo* C3DRoleDataX::GetGlobalVariableByData(int nData0, int nData1)
{
	for (DWORD i = 0; i < m_setGlobalVariable.size(); i++)
	{
		GlobalVariableInfo info = m_setGlobalVariable[i];
		if (info.nData[0] == nData0 && info.nData[1] == nData1)
			return &m_setGlobalVariable[i];
	}
	return NULL;
}
GlobalVariableInfo* C3DRoleDataX::GetGlobalVariable(int idVar, int nData)
{
	for (DWORD i = 0; i < m_setGlobalVariable.size(); i++)
	{
		GlobalVariableInfo info = m_setGlobalVariable[i];
		if (idVar != 0)
		{
			if (info.idVar == idVar)
				return &m_setGlobalVariable[i];
		}
		else
		{
			if (info.nData[0] == nData)
				return &m_setGlobalVariable[i];
		}
	}
	return NULL;
}
void C3DRoleDataX::DestroyGlobalVariable()
{
	m_setGlobalVariable.clear();
}
const char* C3DRoleDataX::GetKoEffect(int nKo)
{
	for (DWORD i = 0; i < m_setKoEffect.size(); i++)
	{
		if (m_setKoEffect[i].nKo == nKo)
			return m_setKoEffect[i].strEffect.c_str();
	}
	return NULL;
}
void C3DRoleDataX::CreateKoEffect()
{
	m_setKoEffect.clear();
	char szIniFile[] = "ini/KoEffect.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
		return;
	int nAmount = 0;
	fscanf(fp, "Amount=%d\n", &nAmount);
	for (int i = 0; i < nAmount; i++)
	{
		KoEffectInfo info;
		char szEffect[128];
		if (2 != fscanf(fp, "%d %s\n", &info.nKo, szEffect))
			continue;
		info.strEffect = szEffect;
		m_setKoEffect.push_back(info);
	}
	fclose(fp);
}
const char* C3DRoleDataX::GetKoPowerEffect(int nValue)
{
	for (DWORD i = 0; i < m_setKoPowerEffect.size(); i++)
	{
		if (nValue >= m_setKoPowerEffect[i].nMin && nValue < m_setKoPowerEffect[i].nMax)
			return m_setKoPowerEffect[i].strEffect.c_str();
	}
	return NULL;
}
void C3DRoleDataX::CreateKoPowerEffect()
{
	m_setKoPowerEffect.clear();
	char szIniFile[] = "ini/KoPowerEffect.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
		return;
	int nAmount = 0;
	fscanf(fp, "Amount=%d\n", &nAmount);
	for (int i = 0; i < nAmount; i++)
	{
		KoPowerEffectInfo info;
		char szEffect[128];
		if (3 != fscanf(fp, "%d %d %s\n", &info.nMin, &info.nMax, szEffect))
			continue;
		info.strEffect = szEffect;
		m_setKoPowerEffect.push_back(info);
	}
	fclose(fp);
}
int C3DRoleDataX::GetEmotionAmount()
{
	return m_setEmotion.size();
}
const char* C3DRoleDataX::GetEmotionText(int nIndex)
{
	int nAmount = m_setEmotion.size();
	if (nIndex >= nAmount || nIndex < 0)
		return NULL;
	return m_setEmotion[nIndex].c_str();
}
IAni* C3DRoleDataX::GetEmotionIcon(UINT uIndex, int nExigence)
{
	char szAniFile[] = "ani/EmotionIco.Ani";
	char szTitle[64];
	sprintf(szTitle, "ICON%d", uIndex % (m_setEmotion.size() + 1));
	return ::GameDataSetQuery()->GetDataAni(szAniFile, szTitle, nExigence);
}
void C3DRoleDataX::CreateEmotionInfo()
{
	m_setEmotion.clear();
	char szIniFile[] = "ini/EmotionIco.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
		return;
	char szLine[1024];
	while (fgets(szLine, 1023, fp))
	{
		int nIndex;
		char szText[128];
		if (2 != sscanf(szLine, "%d %s\n", &nIndex, szText))
			continue;
		std::string str = szText;
		m_setEmotion.push_back(str);
	}
	fclose(fp);
}
IAni* C3DRoleDataX::GetPetFaceIcon(int nFace, int nExigence)
{
	if (nFace == 0)
		return NULL;
	char szAniFile[] = "ani/PetFace.Ani";
	char szTitle[64];
	sprintf(szTitle, "Face%d", nFace);
	return ::GameDataSetQuery()->GetDataAni(szAniFile, szTitle, nExigence);
}
IAni* C3DRoleDataX::GetPetTantleIcon(int nIndex, int nExigence)
{
	char szAniFile[] = "ani/PetTantleIcon.ANI";
	char szTitle[64];
	sprintf(szTitle, "Tantle%d", nIndex);
	return ::GameDataSetQuery()->GetDataAni(szAniFile, szTitle, nExigence);
}
void C3DRoleDataX::ShowInfoBack(int x, int y, int nWidth, int nHeight)
{
	IAni* pAni = ::GameDataSetQuery()->GetDataAni("ani/control.ani", "InfoBack", 2);
	if (!pAni)
		return;
	RECT rcTop		= { 2, 0, 30, 2 };
	RECT rcSide		= { 0, 2, 2, 30 };
	RECT rcMiddle	= { 2, 2, 30, 30 };
	RECT rcTopLeft	= { 0, 0, 2, 2 };
	RECT rcTopRight	= { 30, 0, 32, 2 };
	RECT rcBotLeft	= { 0, 30, 2, 32 };
	RECT rcBotRight	= { 30, 30, 32, 32 };
	pAni->ShowEx(0, x, y, &rcMiddle, nWidth, nHeight, 0, 0);
	pAni->ShowEx(0, x, y, &rcTop, nWidth, 2, 0, 0);
	int yBottom = y + nHeight;
	pAni->ShowEx(0, x, yBottom, &rcTop, nWidth, 2, 0, 0);
	pAni->ShowEx(0, x, y, &rcSide, 2, nHeight, 0, 0);
	int xRight = x + nWidth;
	pAni->ShowEx(0, xRight, y, &rcSide, 2, nHeight, 0, 0);
	pAni->ShowEx(0, x, y, &rcTopLeft, 2, 2, 0, 0);
	pAni->ShowEx(0, xRight-2, y, &rcTopRight, 2, 2, 0, 0);
	pAni->ShowEx(0, x, yBottom-2, &rcBotLeft, 2, 2, 0, 0);
	pAni->ShowEx(0, xRight-2, yBottom-2, &rcBotRight, 2, 2, 0, 0);
}

BOOL C3DRoleDataX::CreatePosAniInfo()
{
	CONST CHAR INI_FILE[] = "ini/PosAni.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[256] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		PosAniInfo* pInfo = new (std::nothrow) PosAniInfo;
		MYASSERT(pInfo);
		pInfo->strTitle = szTitle;
		int nAmount = 0;
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "Amount=%d\n", &nAmount);
		if (!bSuc)
		{
			::ErrorMsg("error part amount data: %s of %s", szTitle, INI_FILE);
			break;
		}
		PosAniItem item;
		for (int i = 0; i < nAmount; i++)
		{
			char szIndex[256] = "";
			char szAni[356] = "";
			sprintf(szIndex, "AniIndex%d=%s\n", i, "%s");
			bSuc &= fscanf(fp, szIndex, szAni);
			if (bSuc)
				item.strAni = szAni;
			sprintf(szIndex, "PosX%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &item.nPosX);
			sprintf(szIndex, "PosY%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &item.nPosY);
			if (bSuc)
				pInfo->setItem.push_back(item);
		}
		if (!bSuc)
		{
			::ErrorMsg("error data: %s of %s", szTitle, INI_FILE);
			break;
		}
		m_setPosAni.push_back(pInfo);
	}
	fclose(fp);
	return true;
}
void C3DRoleDataX::DestroyPosAniInfo()
{
	int nAmount = m_setPosAni.size();
	for (int i = 0; i < nAmount; i++)
	{
		PosAniInfo* pInfo = m_setPosAni[i];
		SAFE_DELETE(pInfo);
	}
	m_setPosAni.clear();
}
int C3DRoleDataX::GetPosAniAmount(const char* pszTitle)
{
	int nAmount = m_setPosAni.size();
	for (int i = 0; i < nAmount; i++)
	{
		if (0 == strcmp(m_setPosAni[i]->strTitle.c_str(), pszTitle))
			return m_setPosAni[i]->setItem.size();
	}
	return 0;
}
BOOL C3DRoleDataX::GetPosAniInfo(const char* pszTitle, int nIndex, char* pszAni, int* pX, int* pY)
{
	int nAmount = m_setPosAni.size();
	for (int i = 0; i < nAmount; i++)
	{
		PosAniInfo* pInfo = m_setPosAni[i];
		if (0 == strcmp(pInfo->strTitle.c_str(), pszTitle))
		{
			strcpy(pszAni, pInfo->setItem[nIndex].strAni.c_str());
			*pX = pInfo->setItem[nIndex].nPosX;
			*pY = pInfo->setItem[nIndex].nPosY;
			return true;
		}
	}
	return false;
}
IAni* C3DRoleDataX::GetEmblemIcon(int nIndex, int nExigence)
{
	char szAniFile[] = "ani/Emblem.Ani";
	char szTitle[64];
	sprintf(szTitle, "Emblem%d", nIndex);
	return ::GameDataSetQuery()->GetDataAni(szAniFile, szTitle, nExigence);
}
IAni* C3DRoleDataX::GetStatusIcon(const char* pszTitle, int nExigence)
{
	if (!pszTitle)
		return NULL;
	char szAniFile[] = "ani/StatusIcon.Ani";
	return ::GameDataSetQuery()->GetDataAni(szAniFile, pszTitle, nExigence);
}
void C3DRoleDataX::CreateStatusTips()
{
	CONST CHAR INI_FILE[] = "ini/StatusTips.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szText[1024] = "";
		if (0 == sscanf(szLine, "[%s]", szText))
			continue;
		StatusTipsInfo* pInfo = new StatusTipsInfo;
		szText[strlen(szText)-1] = '\0';
		::ReplaceString(szText, '~', ' ');
		pInfo->strTitle = szText;
		m_setStatusTips.push_back(pInfo);
		while (fgets(szLine, 1024, fp))
		{
			if (szLine[0] == '\n' || szLine[0] == ';')
				continue;
			int nLen = strlen(szLine);
			if (nLen <= 0)
				continue;
			if (szLine[0] == '[')
			{
				fseek(fp, -nLen - 1, SEEK_CUR);
				break;
			}
			if (szLine[nLen-1] == '\n')
				szLine[nLen-1] = '\0';
			char szKey[255] = { 0 };
			char szValue[255] = { 0 };
			char* pEqual = strstr(szLine, "=");
			if (!pEqual)
				continue;
			strncpy(szKey, szLine, pEqual - szLine);
			strcpy(szValue, pEqual + 1);
			if (0 == _stricmp(szKey, "Flag"))
				pInfo->i64Flag = this->HexToI64(szValue);
			else if (0 == _stricmp(szKey, "Type"))
				pInfo->nType = atoi(szValue);
			else if (0 == _stricmp(szKey, "Name"))
			{
				::ReplaceString(szValue, '~', ' ');
				pInfo->strName = szValue;
			}
			else if (0 == _stricmp(szKey, "Num"))
			{
				::ReplaceString(szValue, '~', ' ');
				pInfo->strNum = szValue;
			}
			else if (0 == _stricmp(szKey, "PriorityLevel"))
				pInfo->nPriorityLevel = atoi(szValue);
			else if (0 == _stricmp(szKey, "Note"))
			{
				::ReplaceString(szValue, '~', ' ');
				std::string str = szValue;
				pInfo->setNote.push_back(str);
			}
		}
	}
	fclose(fp);
}
void C3DRoleDataX::DestroyStatusTips()
{
	int nAmount = m_setStatusTips.size();
	for (int i = 0; i < nAmount; i++)
	{
		StatusTipsInfo* pInfo = m_setStatusTips[i];
		SAFE_DELETE(pInfo);
	}
	m_setStatusTips.clear();
}
int C3DRoleDataX::GetStatusTipsAmount()
{
	return m_setStatusTips.size();
}
StatusTipsInfo* C3DRoleDataX::GetStatusTipsByIndex(int nIndex)
{
	if (nIndex < 0 || m_setStatusTips.empty() || (DWORD)nIndex >= m_setStatusTips.size())
		return NULL;
	return m_setStatusTips[nIndex];
}
IAni* C3DRoleDataX::GetMedalIcon(int nIndex, int nExigence)
{
	char szAniFile[] = "ani/Medal.Ani";
	char szTitle[64];
	sprintf(szTitle, "Medal%d", nIndex);
	return ::GameDataSetQuery()->GetDataAni(szAniFile, szTitle, nExigence);
}
void C3DRoleDataX::CreatePlayInfo()
{
	char szDataFile[] = "ini/play.dat";
	FILE* fp = fopen(szDataFile, "rb");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", szDataFile);
		return;
	}
	fseek(fp, 0x700, SEEK_SET);
	int nAmount = 0;
	fread(&nAmount, sizeof(int), 1, fp);
	for (int i = 0; i < nAmount; i++)
	{
		PlayInfo info;
		fread(&info, sizeof(PlayInfo), 1, fp);
		m_setPlayInfo.push_back(info);
	}
	fclose(fp);
}
const char* C3DRoleDataX::GetPlayText(int nType, int nIndex)
{
	for (std::vector<PlayInfo>::iterator iter = m_setPlayInfo.begin(); iter != m_setPlayInfo.end(); iter++)
	{
		if (iter->nType == nType && iter->nIndex == nIndex)
			return iter->szText;
	}
	return "null";
}
void C3DRoleDataX::CreatePlayTitle()
{
	char szDataFile[] = "ini/play.dat";
	FILE* fp = fopen(szDataFile, "rb");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", szDataFile);
		return;
	}
	for (int i = 0; i < 7; i++)
		fread(m_szPlayTitle[i], 0x100, 1, fp);
	fclose(fp);
}
const char* C3DRoleDataX::GetPlayTitle(int nIndex)
{
	if ((DWORD)nIndex > 6)
		return m_szPlayTitle[6];
	return m_szPlayTitle[nIndex];
}
StatusTipsInfo* C3DRoleDataX::GetStatusTipsByFlag(__int64 i64Flag)
{
	for (std::vector<StatusTipsInfo*>::iterator iter = m_setStatusTips.begin(); iter != m_setStatusTips.end(); iter++)
	{
		if ((*iter)->i64Flag == i64Flag)
			return *iter;
	}
	return NULL;
}
BOOL C3DRoleDataX::CreateMonsterBook()
{
	CONST CHAR INI_FILE[] = "ini/monsterbook.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szText[1024] = "";
		if (0 == sscanf(szLine, "[%s]", szText))
			continue;
		MonsterBookInfo* pInfo = new MonsterBookInfo;
		szText[strlen(szText)-1] = '\0';
		pInfo->idMonster = atol(szText);
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "name=%s\n", szText);
		pInfo->strName = szText;
		bSuc &= fscanf(fp, "subject=%s\n", szText);
		pInfo->strSubject = szText;
		bSuc &= fscanf(fp, "infomation=%s\n", szText);
		pInfo->strInfomation = szText;
		if (bSuc)
			m_setMonsterBook.insert(std::make_pair(pInfo->idMonster, pInfo));
		else
			delete pInfo;
	}
	fclose(fp);
	return true;
}
void C3DRoleDataX::DestroyMonsterBook()
{
	for (std::map<DWORD, MonsterBookInfo*>::iterator iter = m_setMonsterBook.begin(); iter != m_setMonsterBook.end(); iter++)
		SAFE_DELETE(iter->second);
	m_setMonsterBook.clear();
}
MonsterBookInfo* C3DRoleDataX::GetMonsterBookInfo(DWORD idMonster)
{
	std::map<DWORD, MonsterBookInfo*>::iterator iter = m_setMonsterBook.find(idMonster);
	if (iter == m_setMonsterBook.end())
		return NULL;
	return iter->second;
}
bool C3DRoleDataX::CreateTyroHelp()
{
	char szIniFile[] = "ini/TyroHelp.ini";
	FILE* fp = fopen(szIniFile, "rt");
	if (!fp)
		return false;
	m_setTyroHelp.clear();
	TyroHelpInfo* pInfo = NULL;
	std::string strId;
	char szLine[1024];
	while (fgets(szLine, 1024, fp))
	{
		if (szLine[0] == '\n' || szLine[0] == ';')
			continue;
		if (szLine[0] == '[')
		{
			char* pEnd = strchr(szLine, ']');
			if (!pEnd)
				continue;
			if (pInfo)
				m_setTyroHelp[atoi(strId.c_str())] = pInfo;
			pInfo = new TyroHelpInfo;
			pInfo->nX = 0;
			pInfo->nY = 0;
			pInfo->nDisplayType = 0;
			pInfo->nMonsterGuide = 0;
			pInfo->nTime = 0;
			*pEnd = '\0';
			strId = szLine + 1;
			continue;
		}
		char* pValue = strchr(szLine, '=');
		if (!pValue)
			continue;
		*pValue = '\0';
		pValue++;
		TrimLeft(pValue);
		TrimRight(pValue);
		if (!pInfo)
			continue;
		if (0 == strcmp(szLine, "Text"))
			pInfo->strText = pValue;
		else if (0 == strcmp(szLine, "DisplayType"))
			pInfo->nDisplayType = atoi(pValue);
		else if (0 == strcmp(szLine, "x"))
			pInfo->nX = atoi(pValue);
		else if (0 == strcmp(szLine, "y"))
			pInfo->nY = atoi(pValue);
		else if (0 == strcmp(szLine, "MonsterGuide"))
			pInfo->nMonsterGuide = atoi(pValue);
		else if (0 == strcmp(szLine, "Time"))
			pInfo->nTime = atoi(pValue);
		else if (0 == strcmp(szLine, "Dir"))
			pInfo->nDir = atoi(pValue);
	}
	if (pInfo)
		m_setTyroHelp[atoi(strId.c_str())] = pInfo;
	fclose(fp);
	return true;
}
TyroHelpInfo* C3DRoleDataX::GetTyroHelpInfo(DWORD idHelp)
{
	std::map<DWORD, TyroHelpInfo*>::iterator iter = m_setTyroHelp.find(idHelp);
	if (iter == m_setTyroHelp.end())
		return NULL;
	return iter->second;
}
void C3DRoleDataX::DestroyTyroHelp()
{
	for (std::map<DWORD, TyroHelpInfo*>::iterator iter = m_setTyroHelp.begin(); iter != m_setTyroHelp.end(); iter++)
		delete iter->second;
	m_setTyroHelp.clear();
}
bool C3DRoleDataX::CreateMonsterGuide()
{
	char szIniFile[] = "ini/MonsterGuide.ini";
	FILE* fp = fopen(szIniFile, "rt");
	if (!fp)
		return false;
	m_setMonsterGuide.clear();
	MonsterGuideInfo* pInfo = NULL;
	std::string strId;
	char szLine[1024];
	while (fgets(szLine, 1024, fp))
	{
		if (szLine[0] == '\n' || szLine[0] == ';')
			continue;
		if (szLine[0] == '[')
		{
			char* pEnd = strchr(szLine, ']');
			if (!pEnd)
				continue;
			if (pInfo)
				m_setMonsterGuide[atoi(strId.c_str())] = pInfo;
			pInfo = new MonsterGuideInfo;
			pInfo->idMonster = 0;
			*pEnd = '\0';
			strId = szLine + 1;
			continue;
		}
		char* pValue = strchr(szLine, '=');
		if (!pValue)
			continue;
		*pValue = '\0';
		pValue++;
		TrimLeft(pValue);
		TrimRight(pValue);
		if (!pInfo)
			continue;
		if (0 == strcmp(szLine, "Text"))
			pInfo->strText = pValue;
		else if (0 == strcmp(szLine, "Monster"))
			pInfo->idMonster = atoi(pValue);
		else if (0 == strcmp(szLine, "Map"))
		{
			MonsterGuidePos pos;
			if (4 == sscanf(pValue, "%lu %d %d %d", &pos.idMap, &pos.nX, &pos.nY, &pos.nZ))
				pInfo->setPos.push_back(pos);
		}
	}
	if (pInfo)
		m_setMonsterGuide[atoi(strId.c_str())] = pInfo;
	fclose(fp);
	return true;
}
MonsterGuideInfo* C3DRoleDataX::GetMonsterGuideInfo(DWORD idGuide)
{
	std::map<DWORD, MonsterGuideInfo*>::iterator iter = m_setMonsterGuide.find(idGuide);
	if (iter == m_setMonsterGuide.end())
		return NULL;
	return iter->second;
}
void C3DRoleDataX::DestroyMonsterGuide()
{
	for (std::map<DWORD, MonsterGuideInfo*>::iterator iter = m_setMonsterGuide.begin(); iter != m_setMonsterGuide.end(); iter++)
		delete iter->second;
	m_setMonsterGuide.clear();
}
MonsterGuidePos* C3DRoleDataX::GetMonsterGuidePos(MonsterGuideInfo* pInfo, DWORD idMap)
{
	if (!pInfo)
		return NULL;
	int nAmount = pInfo->setPos.size();
	for (int i = 0; i < nAmount; i++)
	{
		if (pInfo->setPos[i].idMap == idMap)
			return &pInfo->setPos[i];
	}
	return NULL;
}
IAni* C3DRoleDataX::GetLifeSkillIcon(const char* pszTitle, int nExigence)
{
	char szAniFile[] = "ani/LifeSkill.Ani";
	return ::GameDataSetQuery()->GetDataAni(szAniFile, pszTitle, nExigence);
}
void C3DRoleDataX::DestroySoundRes()
{
	for (std::map<std::string, std::vector<std::string>*>::iterator iter = m_setSoundRes.begin(); iter != m_setSoundRes.end(); iter++)
		SAFE_DELETE(iter->second);
	m_setSoundRes.clear();
}
bool C3DRoleDataX::CreateSoundRes()
{
	char szIniFile[] = "ini/SoundRes.ini";
	FILE* fp = fopen(szIniFile, "rt");
	if (!fp)
		return false;
	std::vector<std::string>* pList = NULL;
	std::string strName;
	char szLine[1024];
	while (fgets(szLine, 1024, fp))
	{
		if (szLine[0] == '\n' || szLine[0] == ';')
			continue;
		if (szLine[0] == '[')
		{
			char* pEnd = strchr(szLine, ']');
			if (!pEnd)
				continue;
			if (pList)
				m_setSoundRes[strName] = pList;
			pList = new std::vector<std::string>;
			*pEnd = '\0';
			strName = szLine + 1;
			continue;
		}
		TrimLeft(szLine);
		TrimRight(szLine);
		char* pValue = strchr(szLine, '=');
		if (!pValue)
			continue;
		*pValue = '\0';
		pValue++;
		TrimLeft(pValue);
		if (0 == strcmp(szLine, "Sound") && pList)
		{
			std::string str = pValue;
			pList->push_back(str);
		}
	}
	if (pList)
		m_setSoundRes[strName] = pList;
	fclose(fp);
	return true;
}
const char* C3DRoleDataX::GetSoundRes(const char* pszSound)
{
	if (!pszSound || !pszSound[0])
		return NULL;
	std::string strName = pszSound;
	std::map<std::string, std::vector<std::string>*>::iterator iter = m_setSoundRes.find(strName);
	if (iter == m_setSoundRes.end())
		return pszSound;
	std::vector<std::string>* pList = iter->second;
	switch (pList->size())
	{
	case 0:
		return NULL;
	case 1:
		return (*pList)[0].c_str();
	default:
		srand(::TimeGet());
		return (*pList)[(DWORD)rand() % pList->size()].c_str();
	}
}
bool C3DRoleDataX::PlaySound(const char* pszSound, int nWorldX, int nWorldY, int nRange, int nLoop, int nVolume)
{
	char* pszFile = (char*)this->GetSoundRes(pszSound);
	if (!pszFile || !pszFile[0])
		return false;
	const CSound* pSound = ::DXGetSound(pszFile, nWorldX, nWorldY);
	if (pSound)
		::DXClose2DSound((CSound*)pSound);
	return NULL != ::DXPlaySound(pszFile, nWorldX, nWorldY, nRange, nLoop, nVolume);
}
bool C3DRoleDataX::Play3DSound(const char* pszSound, int nWorldX, int nWorldY, int nWorldZ, int nRange, int nLoop)
{
	char* pszFile = (char*)this->GetSoundRes(pszSound);
	if (!pszFile || !pszFile[0])
		return false;
	const C3DSound* pSound = ::DXGet3DSound(pszFile, nWorldX, nWorldY);
	if (pSound)
		::DXClose3DSound((C3DSound*)pSound);
	return NULL != ::DXPlay3DSound(pszFile, nWorldX, nWorldY, nWorldZ, nRange, nLoop);
}
void C3DRoleDataX::DestroySoundGoods()
{
	for (std::map<int, CSoundGoods*>::iterator iter = m_setSoundGoods.begin(); iter != m_setSoundGoods.end(); iter++)
		SAFE_DELETE(iter->second);
	m_setSoundGoods.clear();
}
static int SoundEventOfName(const char* pszName)
{
	if (0 == strcmp(pszName, "MouseMove"))
		return 1;
	if (0 == strcmp(pszName, "Takeup"))
		return 2;
	if (0 == strcmp(pszName, "Use"))
		return 3;
	if (0 == strcmp(pszName, "Drop"))
		return 4;
	if (0 == strcmp(pszName, "PickUp"))
		return 5;
	if (0 == strcmp(pszName, "Placed"))
		return 6;
	return 0;
}
bool C3DRoleDataX::CreateSoundGoods()
{
	char szIniFile[] = "ini/SoundGoods.ini";
	FILE* fp = fopen(szIniFile, "rt");
	if (!fp)
		return false;
	CSoundGoods* pGoods = NULL;
	std::string strName;
	char szLine[1024];
	while (fgets(szLine, 1024, fp))
	{
		if (szLine[0] == '\n' || szLine[0] == ';')
			continue;
		if (szLine[0] == '[')
		{
			char* pEnd = strchr(szLine, ']');
			if (!pEnd)
				continue;
			if (pGoods)
				m_setSoundGoods[SoundEventOfName(strName.c_str())] = pGoods;
			pGoods = new CSoundGoods;
			*pEnd = '\0';
			strName = szLine + 1;
			continue;
		}
		TrimLeft(szLine);
		TrimRight(szLine);
		DWORD idItem;
		char szSound[260];
		if (2 != sscanf(szLine, "%lu=%s\n", &idItem, szSound))
			continue;
		std::string* pStr = new std::string(szSound);
		pGoods->m_setSound[idItem] = pStr;
	}
	if (pGoods)
		m_setSoundGoods[SoundEventOfName(strName.c_str())] = pGoods;
	fclose(fp);
	return true;
}
CSoundGoods::~CSoundGoods()
{
	for (std::map<DWORD, std::string*>::iterator iter = m_setSound.begin(); iter != m_setSound.end(); iter++)
		delete iter->second;
	m_setSound.clear();
}
const char* C3DRoleDataX::FindGoodsSound(CSoundGoods* pGoods, DWORD dwKey)
{
	std::map<DWORD, std::string*>::iterator iter = pGoods->m_setSound.find(dwKey);
	if (iter == pGoods->m_setSound.end() || !iter->second)
		return NULL;
	return iter->second->c_str();
}
const char* C3DRoleDataX::GetItemSound(int nEvent, DWORD idItem)
{
	std::map<int, CSoundGoods*>::iterator iter = m_setSoundGoods.find(nEvent);
	if (iter == m_setSoundGoods.end() || !iter->second)
		return NULL;
	CSoundGoods* pGoods = iter->second;

	const char* pszSound = this->FindGoodsSound(pGoods, idItem);
	if (pszSound)
		return pszSound;

	DWORD a = idItem / 10000;
	DWORD r = idItem % 10000;
	DWORD b = r / 1000;
	DWORD r2 = r % 1000;
	DWORD e = r2 / 10;
	DWORD d = r2 % 100;

	DWORD dwKeys[] =
	{
		((a*10 + b)*100 + e)*10 + 9,
		(a*10 + b)*1000 + d + 990,
		(a*1000 + e + 900)*10 + d,
		d + 10*e + 1000*b + 99990000,
		(a*10 + b)*1000 + 999,
		10000*a + 9990 + d,
		10000*a + 9999,
		(a*1000 + b)*10 + 9009,
		9999999,
	};
	for (int i = 0; i < sizeof(dwKeys)/sizeof(dwKeys[0]); i++)
	{
		pszSound = this->FindGoodsSound(pGoods, dwKeys[i]);
		if (pszSound)
			return pszSound;
	}
	return NULL;
}
const char* C3DRoleDataX::GetSoundEvent(int nEvent)
{
	std::map<int, std::string>::iterator iter = m_setSoundEvent.find(nEvent);
	if (iter == m_setSoundEvent.end())
		return NULL;
	return iter->second.c_str();
}
void C3DRoleDataX::DestroySoundEvent()
{
	m_setSoundEvent.clear();
}
void C3DRoleDataX::CreateSoundEvent()
{
	char szIniFile[] = "ini/SoundEvent.ini";
	FILE* fp = fopen(szIniFile, "rt");
	if (!fp)
		return;
	char szLine[1024];
	while (fgets(szLine, 1024, fp))
	{
		if (szLine[0] == '\n' || szLine[0] == ';')
			continue;
		int nEvent;
		char szSound[260];
		if (2 != sscanf(szLine, "%d=%s\n", &nEvent, szSound))
			continue;
		m_setSoundEvent[nEvent] = szSound;
	}
	fclose(fp);
}
void C3DRoleDataX::PreloadMotion()
{
	char szIniFile[] = "ini/3dmotionpreload.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
		return;
	char szLine[1024];
	while (fgets(szLine, 1023, fp))
	{
		DWORD idMotion;
		if (1 != sscanf(szLine, "%u", &idMotion))
			continue;
		::GameDataSetQuery()->Get3DMotion("body", idMotion, 1, (DWORD)-1);
	}
	fclose(fp);
}
__int64 C3DRoleDataX::HexToI64(const char* pszHex)
{
	if (!pszHex || strlen(pszHex) == 0)
		return 0;
	char szHex[2][30];
	memset(szHex, 0, sizeof(szHex));
	const char* pszLow = pszHex;
	int nLen = strlen(pszHex);
	if (nLen > 8)
	{
		strncpy(szHex[1], pszHex, nLen - 8);
		pszLow = pszHex + nLen - 8;
	}
	strcpy(szHex[0], pszLow);
	DWORD dwLow = strtoul(szHex[0], NULL, 16);
	DWORD dwHigh = strtoul(szHex[1], NULL, 16);
	return (__int64)((double)(__int64)dwHigh * pow(2.0, 32.0) + (double)(__int64)dwLow);
}
