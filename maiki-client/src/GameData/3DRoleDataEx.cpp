#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <new>
#include <mbstring.h>
#include <wctype.h>
#include "BaseFunc.h"
#include "3DRoleDataExX.h"

#undef SAFE_DELETE
#define SAFE_DELETE(p) { if(p){ delete p; p=NULL; }}

static C3DRoleDataExX* s_pRoleDataEx = NULL;
static char s_szCompatibleText[256];

IRoleDataEx* RoleDataQueryEx ( void )
{
	if (!s_pRoleDataEx)
		s_pRoleDataEx = new (std::nothrow) C3DRoleDataExX;
	return s_pRoleDataEx;
}

void RoleDataDestroyEx ( void )
{
	if (s_pRoleDataEx)
		delete s_pRoleDataEx;
	s_pRoleDataEx = NULL;
}

C3DRoleDataExX::C3DRoleDataExX()
{
	m_dwCompatibleData = 0;
}

C3DRoleDataExX::~C3DRoleDataExX()
{
	this->Destroy();
}

void C3DRoleDataExX::Init()
{
	this->CreateEudRbnType();
	this->CreateEudPurchaseType();
	this->CreateAreaInfo();
	this->CreateVip();
	this->CreateMapDestination();
	this->CreateMonsterFace();
	this->CreateMsgEffect();
	this->CreateEudBookSayHerro();
	this->CreateTotemPole();
	this->CreateSynMemberTitle();
	this->CreateTotemPower();
	this->CreateMountType();
	this->CreateItemPrice();
	this->CreateStarUpInfo();
	this->CreateNewsChannel();
	this->CreateMergeInfo();
	this->CreateChawDetail();
	this->CreateAutoFinishType();
	this->CreateCompatible();
	this->CreateEudBookExp();
	this->CreateEudBookDes();
	this->CreateMonsterPlantSort();
	this->CreateChatEffect();
	this->CreateSynCastle();
	this->CreateSynBadge();
	this->CreateSynTotemPillar();
	this->CreateMarketTarget();
}

void C3DRoleDataExX::Destroy()
{
	m_setEudRbnType.clear();
	m_setEudPurchaseType.clear();
	m_setEudPurchaseType2.clear();
	m_setAreaInfo.clear();
	m_setVip.clear();
	m_setMapDestination.clear();
	m_mapMonsterFace.clear();
	this->DestroyEudBookExp();
	this->DestroyEudBookDes();
	this->DestroyMonsterPlantSort();
	this->DestroyChatEffect();
	this->DestroyMsgEffect();
	this->DestroySynMemberTitle();
	this->DestroyItemPrice();
	this->DestroyNewsChannel();
	m_setEudBookSayHerro.clear();
	m_setTotemPole.clear();
	m_mapTotemPower.clear();
	m_mapMountType.clear();
	m_setStarUp.clear();
	m_infoBattleAdd.dwTime = 0;
	m_infoBattleAdd.dwRead = 0;
	m_infoBattleAdd.dwNew = 0;
	m_setMergeInfo.clear();
	m_setChawDetail.clear();
	m_setBatch.clear();
	m_setAutoFinishType.clear();
	this->DestroyCompatible();
	this->DestroySynCastle();
	this->DestroySynTotemPillar();
	this->DestroyMarketTarget();
}

void C3DRoleDataExX::Reload()
{
	this->Destroy();
	this->Init();
}

bool TrimLeft(char* pszText)
{
	if (!pszText)
		return false;
	char* p = pszText;
	if (*p)
	{
		while (true)
		{
			if (*p == ';' || (*p == '/' && p[1] == '/'))
			{
				*p = '\0';
				return true;
			}
			if (!iswctype((wint_t)(short)*p, _SPACE))
				break;
			p = (char*)_mbsinc((unsigned char*)p);
			if (*p == '\0')
				return true;
		}
		if (p && p != pszText)
			memmove(pszText, p, lstrlenA(p));
	}
	return true;
}

bool TrimRight(char* pszText)
{
	if (!pszText)
		return false;
	char* p = pszText;
	char* pTail = NULL;
	if (*p)
	{
		while (true)
		{
			if (*p == ';' || (*p == '/' && p[1] == '/'))
			{
				*p = '\0';
				break;
			}
			if (iswctype((wint_t)(short)*p, _SPACE) || *p == '\n')
			{
				if (!pTail)
					pTail = p;
			}
			else
				pTail = NULL;
			p = (char*)_mbsinc((unsigned char*)p);
			if (*p == '\0')
				break;
		}
		if (pTail)
			*pTail = '\0';
	}
	return true;
}

BOOL C3DRoleDataExX::CreateEudBookExp()
{
	CONST CHAR INI_FILE[] = "ini/EudBookExp.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	char szLine[1024] = "";
	int nLine = 0;
	while (fgets(szLine, 1024, fp))
	{
		nLine++;
		if (strlen(szLine) == 0 || szLine[0] == ';')
			continue;
		char szText[256] = "";
		int idExp = 0, nData = 0;
		if (3 == sscanf(szLine, "%d %d %s", &idExp, &nData, szText))
		{
			EudBookExpInfo* pInfo = new EudBookExpInfo;
			pInfo->nData = nData;
			pInfo->idExp = idExp;
			pInfo->strText = szText;
			m_setEudBookExp.push_back(pInfo);
		}
		else
			::ErrorMsg("error read %s on line %d", INI_FILE, nLine);
	}
	fclose(fp);
	return true;
}

void C3DRoleDataExX::DestroyEudBookExp()
{
	VECTOR_EUDBOOKEXP::iterator iter;
	for (iter = m_setEudBookExp.begin(); iter != m_setEudBookExp.end(); iter++)
		delete *iter;
	m_setEudBookExp.clear();
}

BOOL C3DRoleDataExX::GetEudBookExpData(int idExp, int* pData)
{
	VECTOR_EUDBOOKEXP::iterator iter;
	for (iter = m_setEudBookExp.begin(); iter != m_setEudBookExp.end(); iter++)
	{
		if ((*iter)->idExp == idExp)
		{
			*pData = (*iter)->nData;
			return true;
		}
	}
	return false;
}

const char* C3DRoleDataExX::GetEudBookExpText(int idExp)
{
	VECTOR_EUDBOOKEXP::iterator iter;
	for (iter = m_setEudBookExp.begin(); iter != m_setEudBookExp.end(); iter++)
	{
		if ((*iter)->idExp == idExp)
			return (*iter)->strText.c_str();
	}
	return NULL;
}

BOOL C3DRoleDataExX::GetMonsterPlantData(int idPlant, int* pData1, int* pData2, int* pData3, int* pData4, int* pData5)
{
	VECTOR_MONSTERPLANTSORT::iterator iter;
	for (iter = m_setMonsterPlantSort.begin(); iter != m_setMonsterPlantSort.end(); iter++)
	{
		std::vector<MonsterPlantInfo>::iterator it;
		for (it = (*iter)->setPlant.begin(); it != (*iter)->setPlant.end(); it++)
		{
			if (it->nData[0] == idPlant)
			{
				*pData1 = it->nData[1];
				*pData2 = it->nData[2];
				*pData3 = it->nData[3];
				*pData4 = it->nData[4];
				*pData5 = it->nData[5];
				return true;
			}
		}
	}
	*pData1 = 100;
	*pData2 = 100;
	*pData3 = 100;
	return false;
}

BOOL C3DRoleDataExX::CreateSynMemberTitle()
{
	CONST CHAR INI_FILE[] = "ini/synmembertitle.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	while (true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[1024] = "";
		if (0 == sscanf(szLine, "[%s]", szTitle))
			continue;
		SynMemberTitleInfo* pInfo = new SynMemberTitleInfo;
		szTitle[strlen(szTitle) - 1] = '\0';
		strcpy(pInfo->szTitle, szTitle);
		int nAmount = 0;
		if (1 != fscanf(fp, "Amount=%d\n", &nAmount))
		{
			::LogMsg("read error in [%s] of %s", pInfo, INI_FILE);
			delete pInfo;
			continue;
		}
		int nId = 0;
		for (int i = 0; i < nAmount; i++)
		{
			if (2 == fscanf(fp, "%d=%s\n", &nId, szTitle))
			{
				SynMemberTitleItem item;
				item.nId = nId;
				strcpy(item.szText, szTitle);
				pInfo->setItem.push_back(item);
			}
			else
			{
				::LogMsg("read error in [%s] of %s", pInfo, INI_FILE);
				delete pInfo;
			}
		}
		m_setSynMemberTitle.push_back(pInfo);
	}
	fclose(fp);
	return true;
}

void C3DRoleDataExX::DestroySynMemberTitle()
{
	for (int i = 0; i < m_setSynMemberTitle.size(); i++)
		SAFE_DELETE(m_setSynMemberTitle[i]);
	m_setSynMemberTitle.clear();
}

const char* C3DRoleDataExX::GetSynMemberTitle(const char* pszTitle, int nId)
{
	if (pszTitle)
	{
		for (int i = 0; i < m_setSynMemberTitle.size(); i++)
		{
			SynMemberTitleInfo* pInfo = m_setSynMemberTitle[i];
			if (strcmp(pszTitle, pInfo->szTitle) == 0)
			{
				for (int j = 0; j < pInfo->setItem.size(); j++)
				{
					if (pInfo->setItem[j].nId == nId)
						return pInfo->setItem[j].szText;
				}
			}
		}
	}
	return "";
}

BOOL C3DRoleDataExX::CreateMonsterPlantSort()
{
	CONST CHAR INI_FILE[] = "ini/EudBook.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	char szLine[1024] = "";
	int nLine = 0;
	while (fgets(szLine, 1024, fp))
	{
		nLine++;
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || szLine[0] != '[')
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		char szTitle[_MAX_PATH] = "";
		if (1 != sscanf(szLine, "[%s", szTitle))
			continue;
		char* p = strchr(szTitle, ']');
		if (!p)
		{
			fclose(fp);
			::LogMsg("Error Title line %s in %s", szLine, INI_FILE);
			return false;
		}
		*p = '\0';
		MonsterPlantSortInfo* pInfo = new (std::nothrow) MonsterPlantSortInfo;
		if (!pInfo)
		{
			return false;
		}
		char szName[255] = "";
		if (1 != fscanf(fp, "Title=%s\n", szName))
		{
			fclose(fp);
			::LogMsg("szTitle error in line %s of %s", nLine, INI_FILE);
			return false;
		}
		pInfo->strName = szName;
		pInfo->strTitle = szTitle;
		int nAmount = 0;
		if (1 != fscanf(fp, "Amount=%d\n", &nAmount))
		{
			fclose(fp);
			::LogMsg("Amount error in [%s] of %s", szTitle, INI_FILE);
			return false;
		}
		for (int i = 0; i < nAmount; i++)
		{
			MonsterPlantInfo info;
			char szText[255] = "";
			if (9 != fscanf(fp, "%d %d %d %d %d %d %d %d %s", &info.nData[0], &info.nData[1], &info.nData[2], &info.nData[3],
							&info.nData[4], &info.nData[5], &info.nData[6], &info.nData[7], szText))
			{
				fclose(fp);
				::LogMsg("error in [%s] of %s", szTitle, INI_FILE);
				return false;
			}
			info.strText = szText;
			pInfo->setPlant.push_back(info);
		}
		m_setMonsterPlantSort.push_back(pInfo);
	}
	fclose(fp);
	return true;
}

void C3DRoleDataExX::DestroyMonsterPlantSort()
{
	VECTOR_MONSTERPLANTSORT::iterator iter;
	for (iter = m_setMonsterPlantSort.begin(); iter != m_setMonsterPlantSort.end(); iter++)
		delete *iter;
	m_setMonsterPlantSort.clear();
}

int C3DRoleDataExX::GetMonsterPlantSortAmount()
{
	return m_setMonsterPlantSort.size();
}

const char* C3DRoleDataExX::GetMonsterPlantSortTitle(int nIndex)
{
	MYASSERT(nIndex>=0 && nIndex < m_setMonsterPlantSort.size());
	return m_setMonsterPlantSort[nIndex]->strTitle.c_str();
}

const char* C3DRoleDataExX::GetMonsterPlantSortName(const char* pszTitle)
{
	VECTOR_MONSTERPLANTSORT::iterator iter;
	for (iter = m_setMonsterPlantSort.begin(); iter != m_setMonsterPlantSort.end(); iter++)
	{
		if (_stricmp((*iter)->strTitle.c_str(), pszTitle) == 0)
			return (*iter)->strName.c_str();
	}
	return NULL;
}

int C3DRoleDataExX::GetMonsterPlantAmount(const char* pszTitle)
{
	VECTOR_MONSTERPLANTSORT::iterator iter;
	for (iter = m_setMonsterPlantSort.begin(); iter != m_setMonsterPlantSort.end(); iter++)
	{
		if (strcmp((*iter)->strTitle.c_str(), pszTitle) == 0)
			return (*iter)->setPlant.size();
	}
	return 0;
}

int C3DRoleDataExX::GetMonsterPlantId(const char* pszTitle, UINT nIndex)
{
	VECTOR_MONSTERPLANTSORT::iterator iter;
	for (iter = m_setMonsterPlantSort.begin(); iter != m_setMonsterPlantSort.end(); iter++)
	{
		if (strcmp((*iter)->strTitle.c_str(), pszTitle) == 0)
			return (*iter)->setPlant[nIndex % (*iter)->setPlant.size()].nData[0];
	}
	return 0;
}

const char* C3DRoleDataExX::GetMonsterPlantText(const char* pszTitle, UINT nIndex)
{
	VECTOR_MONSTERPLANTSORT::iterator iter;
	for (iter = m_setMonsterPlantSort.begin(); iter != m_setMonsterPlantSort.end(); iter++)
	{
		if (strcmp((*iter)->strTitle.c_str(), pszTitle) == 0)
			return (*iter)->setPlant[nIndex % (*iter)->setPlant.size()].strText.c_str();
	}
	return NULL;
}

BOOL C3DRoleDataExX::CreateEudBookDes()
{
	CONST CHAR INI_FILE[] = "ini/EudBookDes.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	char szLine[1024] = "";
	while (fgets(szLine, 1024, fp))
	{
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || szLine[0] != '[')
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		char szTitle[_MAX_PATH] = "";
		if (1 != sscanf(szLine, "[%s", szTitle))
			continue;
		char* p = strchr(szTitle, ']');
		if (!p)
		{
			fclose(fp);
			::LogMsg("Error Title line %s in %s", szLine, INI_FILE);
			return false;
		}
		*p = '\0';
		int nAmount = 0;
		if (1 != fscanf(fp, "Amount=%d\n", &nAmount))
		{
			fclose(fp);
			::LogMsg("Amount error in [%s] of %s", szTitle, INI_FILE);
			return false;
		}
		std::vector<EudBookDesInfo> setInfo;
		for (int i = 0; i < nAmount; i++)
		{
			char szText[1024] = "";
			int nMin = 0, nMax = 0;
			if (3 != fscanf(fp, "%d %d %s", &nMin, &nMax, szText))
			{
				fclose(fp);
				::LogMsg("error in [%s] of %s", szTitle, INI_FILE);
				return false;
			}
			EudBookDesInfo info;
			info.nMax = nMax;
			info.nMin = nMin;
			info.strText = szText;
			int nPos;
			while ((nPos = info.strText.find('~')) != std::string::npos)
				info.strText.replace(nPos, 1, " ");
			setInfo.push_back(info);
		}
		DWORD idDes = atoi(szTitle);
		if (idDes != 0)
			m_mapEudBookDes[idDes] = setInfo;
	}
	fclose(fp);
	return true;
}

void C3DRoleDataExX::DestroyEudBookDes()
{
	MAP_EUDBOOKDES::iterator iter;
	for (iter = m_mapEudBookDes.begin(); iter != m_mapEudBookDes.end(); iter++)
		iter->second.clear();
	m_mapEudBookDes.clear();
}

const char* C3DRoleDataExX::GetEudBookDes(DWORD idDes, int nValue)
{
	MAP_EUDBOOKDES::iterator iter = m_mapEudBookDes.find(idDes);
	if (iter != m_mapEudBookDes.end())
	{
		std::vector<EudBookDesInfo>::iterator it;
		for (it = iter->second.begin(); it != iter->second.end(); it++)
		{
			if (nValue <= it->nMax && nValue > it->nMin)
				return it->strText.c_str();
		}
	}
	return NULL;
}

void C3DRoleDataExX::CreateEudRbnType()
{
	m_setEudRbnType.clear();
	CONST CHAR INI_FILE[] = "ini/EudRbnType.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
		return;
	char szLine[1024];
	while (fgets(szLine, 1023, fp))
	{
		if (szLine[0] == ';')
			continue;
		EudRbnTypeInfo info;
		if (17 == sscanf(szLine, "%u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u\n",
						&info.dwData[0], &info.dwData[1], &info.dwData[2], &info.dwData[3], &info.dwData[4], &info.dwData[5],
						&info.dwData[6], &info.dwData[7], &info.dwData[8], &info.dwData[9], &info.dwData[10], &info.dwData[11],
						&info.dwData[12], &info.dwData[13], &info.dwData[14], &info.dwData[15], &info.dwData[16], szLine))
			m_setEudRbnType.push_back(info);
	}
	fclose(fp);
}

const EudRbnTypeInfo* C3DRoleDataExX::GetEudRbnTypeByIndex(int nIndex, int nUnused)
{
	if (nIndex >= 0 && nIndex < m_setEudRbnType.size())
		return &m_setEudRbnType[nIndex];
	return NULL;
}

const EudRbnTypeInfo* C3DRoleDataExX::GetEudRbnType(DWORD idType, int nUnused)
{
	std::vector<EudRbnTypeInfo>::iterator iter;
	for (iter = m_setEudRbnType.begin(); iter != m_setEudRbnType.end(); iter++)
	{
		if (iter->dwData[0] == idType)
			return &(*iter);
	}
	return NULL;
}

void C3DRoleDataExX::CreateEudPurchaseType()
{
	m_setEudPurchaseType.clear();
	m_setEudPurchaseType2.clear();
	char szKey[] = "★魔★域★突★破★100★万★";
	int nKeyLen = strlen(szKey);
	CONST CHAR INI_FILE[] = "ini/EudPurchaseType.dat";
	FILE* fp = fopen(INI_FILE, "rb");
	if (!fp)
		return;
	int nAmount = 0;
	fread(&nAmount, 4, 1, fp);
	int i;
	for (i = 0; i < nAmount; i++)
	{
		EudPurchaseTypeInfo info;
		memset(&info, 0, sizeof(info));
		fread(&info, sizeof(info), 1, fp);
		char c = szKey[i % nKeyLen];
		info.dwData[2] ^= (int)c;
		info.dwData[1] ^= (int)c;
		info.dwData[0] ^= (int)c;
		*(short*)info.szName ^= (short)c;
		info.idType ^= (int)c;
		m_setEudPurchaseType.push_back(info);
	}
	fread(&nAmount, 4, 1, fp);
	for (i = 0; i < nAmount; i++)
	{
		EudPurchaseTypeInfo info;
		memset(&info, 0, sizeof(info));
		fread(&info, sizeof(info), 1, fp);
		char c = szKey[i % nKeyLen];
		info.dwData[0] ^= (int)c;
		info.idType ^= (int)c;
		*(short*)info.szName ^= (short)c;
		info.dwData[1] = 0;
		info.dwData[2] = 0;
		m_setEudPurchaseType2.push_back(info);
	}
	fclose(fp);
}

const EudPurchaseTypeInfo* C3DRoleDataExX::GetEudPurchaseType(DWORD idType, int nList)
{
	std::vector<EudPurchaseTypeInfo>::iterator iter;
	if (nList == 0)
	{
		for (iter = m_setEudPurchaseType.begin(); iter != m_setEudPurchaseType.end(); iter++)
		{
			if (iter->idType == idType)
				return &(*iter);
		}
	}
	else
	{
		for (iter = m_setEudPurchaseType2.begin(); iter != m_setEudPurchaseType2.end(); iter++)
		{
			if (iter->idType == idType)
				return &(*iter);
		}
	}
	return NULL;
}

const EudPurchaseTypeInfo* C3DRoleDataExX::GetEudPurchaseTypeByIndex(int nIndex, int nList)
{
	if (nList == 0)
	{
		int nAmount = m_setEudPurchaseType.size();
		if (nIndex < 0 || nIndex >= nAmount)
			return NULL;
		return &m_setEudPurchaseType[nIndex];
	}
	else
	{
		int nAmount = m_setEudPurchaseType2.size();
		if (nIndex < 0 || nIndex >= nAmount)
			return NULL;
		return &m_setEudPurchaseType2[nIndex];
	}
}

int C3DRoleDataExX::GetEudPurchaseTypeAmount(int nList)
{
	if (nList == 0)
		return m_setEudPurchaseType.size();
	else
		return m_setEudPurchaseType2.size();
}

BOOL C3DRoleDataExX::CreateChatEffect()
{
	CONST CHAR INI_FILE[] = "ini/Chateffect.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	char szTitle[256] = "";
	while (true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle) - 1] = '\0';
		DWORD idChat = atoi(szTitle);
		ChatEffectInfo info;
		info.bShow = true;
		if (0 == fscanf(fp, "Width=%d\n", &info.nWidth))
		{
			::ErrorMsg("error data: %s of %s", szTitle, INI_FILE);
			return false;
		}
		char szText[256] = "";
		if (0 == fscanf(fp, "3deffect=%s\n", szText))
		{
			::ErrorMsg("error data: %s of %s", szTitle, INI_FILE);
			return false;
		}
		if (0 == _stricmp("null", szText))
			info.bShow = false;
		info.str3DEffect = szText;
		if (0 == fscanf(fp, "AniTitle=%s\n", szText))
		{
			::ErrorMsg("error data: %s of %s", szTitle, INI_FILE);
			return false;
		}
		info.strAniTitle = szText;
		m_mapChatEffect[idChat] = info;
	}
	fclose(fp);
	return true;
}

void C3DRoleDataExX::DestroyChatEffect()
{
	m_mapChatEffect.clear();
}

ChatEffectInfo* C3DRoleDataExX::GetChatEffectInfo(DWORD idChat)
{
	MAP_CHATEFFECT::iterator iter = m_mapChatEffect.find(idChat);
	if (iter != m_mapChatEffect.end())
		return &iter->second;
	return NULL;
}

BOOL C3DRoleDataExX::CreateAreaInfo()
{
	CONST CHAR INI_FILE[] = "ini/AreaInfo.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	char szLine[1024] = "";
	while (fgets(szLine, 1024, fp))
	{
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';')
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		int nAmount = 0;
		if (1 != sscanf(szLine, "Amount=%d\n", &nAmount))
		{
			fclose(fp);
			::LogMsg("Amount error in %s", INI_FILE);
			return false;
		}
		m_setAreaInfo.clear();
		for (int i = 0; i < nAmount; i++)
		{
			char szName[255] = "";
			int idArea = 0;
			if (2 != fscanf(fp, "%d %s", &idArea, szName))
			{
				fclose(fp);
				::LogMsg("error in %s", INI_FILE);
				return false;
			}
			AreaInfo info;
			info.idArea = idArea;
			info.strName = szName;
			m_setAreaInfo.push_back(info);
		}
	}
	fclose(fp);
	return true;
}

const char* C3DRoleDataExX::GetAreaName(int idArea)
{
	for (int i = 0; i < m_setAreaInfo.size(); i++)
	{
		if (m_setAreaInfo[i].idArea == idArea)
			return m_setAreaInfo[i].strName.c_str();
	}
	return NULL;
}

void C3DRoleDataExX::CreateVip()
{
	CONST CHAR INI_FILE[] = "ini/vip.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return;
	}
	char szLine[1024] = "";
	m_setVip.clear();
	while (fgets(szLine, 1024, fp))
	{
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';')
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		DataPairInfo info;
		if (2 != sscanf(szLine, "%u %u", &info.dwKey, &info.dwData))
		{
			fclose(fp);
			::LogMsg("error in %s", INI_FILE);
			return;
		}
		m_setVip.push_back(info);
	}
	fclose(fp);
}

DWORD C3DRoleDataExX::GetVip(DWORD dwKey)
{
	std::vector<DataPairInfo>::iterator iter;
	for (iter = m_setVip.begin(); iter != m_setVip.end(); iter++)
	{
		if (iter->dwKey == dwKey)
			return iter->dwData;
	}
	return 0;
}

BOOL C3DRoleDataExX::CreateMapDestination()
{
	CONST CHAR INI_FILE[] = "ini/MapDestination.dat";
	FILE* fp = fopen(INI_FILE, "rb");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	char szKey[] = "★魔★域★突★破★100★万★";
	int nKeyLen = strlen(szKey);
	int nAmount = 0;
	int i = 0;
	fread(&nAmount, 4, 1, fp);
	for (i = 0; i < nAmount; i++)
	{
		MapDestinationInfo info;
		memset(&info, 0, sizeof(info));
		fread(&info, sizeof(info), 1, fp);
		char c = szKey[i % nKeyLen];
		info.dwData[0] ^= (int)c;
		info.dwData[1] ^= (int)c;
		info.dwData[2] ^= (int)c;
		info.idParent ^= (int)c;
		info.idMap ^= (int)c;
		int j;
		for (j = 0; j < 0xFF; j++)
			((char*)&info)[0xFF + j] ^= c;
		for (j = 0; j < 0xFF; j++)
			info.szName[j] ^= c;
		for (UINT k = 0; k < strlen(info.szName); k++)
		{
			if (info.szName[k] == '~')
				info.szName[k] = ' ';
		}
		m_setMapDestination.push_back(info);
	}
	fclose(fp);
	return true;
}

void C3DRoleDataExX::GetMapDestinationByMap(DWORD idMap, std::vector<MapDestinationInfo>& setInfo)
{
	for (int i = 0; i < m_setMapDestination.size(); i++)
	{
		MapDestinationInfo& info = m_setMapDestination[i];
		if (info.idMap == idMap && info.idParent == -1)
			setInfo.push_back(info);
	}
}

void C3DRoleDataExX::GetMapDestinationByParent(DWORD idParent, std::vector<MapDestinationInfo>& setInfo)
{
	for (int i = 0; i < m_setMapDestination.size(); i++)
	{
		MapDestinationInfo& info = m_setMapDestination[i];
		if (info.idParent == idParent)
			setInfo.push_back(info);
	}
}

BOOL C3DRoleDataExX::GetMapDestination(DWORD idMap, std::string strName, MapDestinationInfo* pInfo, DWORD* pidMap)
{
	for (int i = 0; i < m_setMapDestination.size(); i++)
	{
		if (strName == m_setMapDestination[i].szName)
		{
			*pidMap = m_setMapDestination[i].idMap;
			if (m_setMapDestination[i].idMap == idMap)
			{
				*pInfo = m_setMapDestination[i];
				return true;
			}
		}
	}
	return false;
}

void C3DRoleDataExX::CreateMonsterFace()
{
	m_mapMonsterFace.clear();
	CONST CHAR INI_FILE[] = "ini/MonsterFace.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
		return;
	char szLine[1024];
	while (fgets(szLine, 1023, fp))
	{
		if (szLine[0] == ';' || szLine[0] == ' ')
			continue;
		MonsterFaceInfo info;
		int idType;
		char szFace[128];
		char szAni[256];
		if (3 == sscanf(szLine, "%d %s %s\n", &idType, szFace, szAni))
		{
			info.strFace = szFace;
			info.strAni = szAni;
			m_mapMonsterFace[idType] = info;
		}
	}
	fclose(fp);
}

const MonsterFaceInfo* C3DRoleDataExX::GetMonsterFaceInfo(DWORD idType)
{
	MAP_MONSTERFACE::iterator iter = m_mapMonsterFace.find(idType);
	if (iter != m_mapMonsterFace.end())
		return &iter->second;
	return NULL;
}

BOOL C3DRoleDataExX::CreateMsgEffect()
{
	CONST CHAR INI_FILE[] = "ini/msgeffect.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	char szLine[1024] = "";
	while (fgets(szLine, 1024, fp))
	{
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || szLine[0] != '[')
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		char szTitle[_MAX_PATH] = "";
		if (1 != sscanf(szLine, "[%s", szTitle))
			continue;
		char* p = strchr(szTitle, ']');
		if (!p)
		{
			fclose(fp);
			::LogMsg("Error Title line %s in %s", szLine, INI_FILE);
			return false;
		}
		*p = '\0';
		MsgEffectInfo* pInfo = new MsgEffectInfo;
		pInfo->nType = atoi(szTitle);
		char szEffect[256] = "";
		if (1 != fscanf(fp, "Effect=%s\n", szEffect))
		{
			fclose(fp);
			::LogMsg("read effect error in title %s ", szTitle);
			SAFE_DELETE(pInfo);
			return false;
		}
		pInfo->strEffect = szEffect;
		int nAmount = 0;
		if (1 != fscanf(fp, "Amount=%d\n", &nAmount))
		{
			fclose(fp);
			::LogMsg("read nAmount error in title %s ", szTitle);
			SAFE_DELETE(pInfo);
			return false;
		}
		for (int i = 0; i < nAmount; i++)
		{
			char szText[1024] = "";
			if (1 != fscanf(fp, "str=%s\n", szText))
			{
				fclose(fp);
				::LogMsg("read text error in title %s line %d", szTitle, i);
				SAFE_DELETE(pInfo);
				return false;
			}
			for (UINT j = 0; j < strlen(szText); j++)
			{
				if (szText[j] == '~')
					szText[j] = ' ';
			}
			std::string str = szText;
			pInfo->setText.push_back(str);
		}
		m_mapMsgEffect[pInfo->nType] = pInfo;
	}
	fclose(fp);
	return true;
}

void C3DRoleDataExX::DestroyMsgEffect()
{
	MAP_MSGEFFECT::iterator iter;
	for (iter = m_mapMsgEffect.begin(); iter != m_mapMsgEffect.end(); iter++)
		delete iter->second;
	m_mapMsgEffect.clear();
}

const char* C3DRoleDataExX::GetMsgEffect(int nType)
{
	MAP_MSGEFFECT::iterator iter = m_mapMsgEffect.find(nType + 10000);
	if (iter != m_mapMsgEffect.end())
		return iter->second->strEffect.c_str();
	return NULL;
}

const char* C3DRoleDataExX::GetMsgEffectText(int nType, int nIndex)
{
	MAP_MSGEFFECT::iterator iter = m_mapMsgEffect.find(nType + 10000);
	if (iter != m_mapMsgEffect.end())
	{
		MsgEffectInfo* pInfo = iter->second;
		if (nIndex >= 0 && nIndex < pInfo->setText.size())
			return pInfo->setText[nIndex].c_str();
	}
	return NULL;
}

BOOL C3DRoleDataExX::CreateEudBookSayHerro()
{
	CONST CHAR INI_FILE[] = "ini/EudBookSayHerro.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	m_setEudBookSayHerro.clear();
	char szLine[1024] = "";
	while (fgets(szLine, 1024, fp))
	{
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || szLine[0] != '[')
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		char szTitle[_MAX_PATH] = "";
		if (1 != sscanf(szLine, "[%s", szTitle))
			continue;
		char* p = strchr(szTitle, ']');
		if (!p)
		{
			fclose(fp);
			::LogMsg("Error Title line %s in %s", szLine, INI_FILE);
			return false;
		}
		*p = '\0';
		int nAmount = 0;
		if (1 != fscanf(fp, "Amount=%d\n", &nAmount))
		{
			fclose(fp);
			::LogMsg("Amount error in [%s] of %s", szTitle, INI_FILE);
			return false;
		}
		for (int i = 0; i < nAmount; i++)
		{
			char szText[1024] = "";
			int nMin = 0, nMax = 0;
			if (3 != fscanf(fp, "%d %d %s", &nMin, &nMax, szText))
			{
				fclose(fp);
				::LogMsg("error in [%s] of %s", szTitle, INI_FILE);
				return false;
			}
			for (UINT j = 0; j < strlen(szText); j++)
			{
				if (szText[j] == '~')
					szText[j] = ' ';
			}
			EudBookSayHerroInfo info;
			info.nMin = nMin;
			info.nMax = nMax;
			info.strText = szText;
			if (strcmp("up", szTitle) == 0)
				info.nType = 0;
			else if (strcmp("down", szTitle) == 0)
				info.nType = 1;
			else
			{
				::LogMsg("error in [%s] of %s", szTitle, INI_FILE);
				return false;
			}
			m_setEudBookSayHerro.push_back(info);
		}
	}
	fclose(fp);
	return true;
}

const EudBookSayHerroInfo* C3DRoleDataExX::GetEudBookSayHerro(int nType, int nValue)
{
	std::vector<EudBookSayHerroInfo>::iterator iter;
	for (iter = m_setEudBookSayHerro.begin(); iter != m_setEudBookSayHerro.end(); iter++)
	{
		if (iter->nType == nType && nValue <= iter->nMax && nValue > iter->nMin)
			return &(*iter);
	}
	return NULL;
}

void C3DRoleDataExX::CreateTotemPole()
{
	CONST CHAR INI_FILE[] = "ini/Totempole.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return;
	}
	m_setTotemPole.clear();
	char szLine[1024] = "";
	int nLine = 0;
	while (fgets(szLine, 1024, fp))
	{
		nLine++;
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || szLine[0] == ' ' || szLine[0] == '\n')
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		DataPairInfo info;
		if (2 != sscanf(szLine, "%u %u", &info.dwKey, &info.dwData))
		{
			fclose(fp);
			::LogMsg("error in [%d] of %s", nLine, INI_FILE);
			return;
		}
		m_setTotemPole.push_back(info);
	}
	fclose(fp);
}

DWORD C3DRoleDataExX::GetTotemPole(DWORD dwKey)
{
	std::vector<DataPairInfo>::iterator iter;
	for (iter = m_setTotemPole.begin(); iter != m_setTotemPole.end(); iter++)
	{
		if (iter->dwKey == dwKey)
			return iter->dwData;
	}
	return 0;
}

DWORD C3DRoleDataExX::GetTotemPoleKey(DWORD dwData)
{
	std::vector<DataPairInfo>::iterator iter;
	for (iter = m_setTotemPole.begin(); iter != m_setTotemPole.end(); iter++)
	{
		if (iter->dwData == dwData)
			return iter->dwKey;
	}
	return 0;
}

void C3DRoleDataExX::CreateTotemPower()
{
	CONST CHAR INI_FILE[] = "ini/TotemPower.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return;
	}
	m_mapTotemPower.clear();
	char szLine[1024] = "";
	UINT nLine = 0;
	while (fgets(szLine, 1024, fp))
	{
		nLine++;
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || szLine[0] == ' ' || szLine[0] == '\n')
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		DWORD idKey, dwData;
		if (2 != sscanf(szLine, "%u %u", &idKey, &dwData))
		{
			fclose(fp);
			::LogMsg("error in [%u] of %s", nLine, INI_FILE);
			return;
		}
		m_mapTotemPower[idKey] = dwData;
	}
	fclose(fp);
}

DWORD C3DRoleDataExX::GetTotemPower(DWORD idKey)
{
	MAP_TOTEMPOWER::iterator iter = m_mapTotemPower.find(idKey);
	if (iter != m_mapTotemPower.end())
		return iter->second;
	return 0;
}

void C3DRoleDataExX::CreateMountType()
{
	CONST CHAR INI_FILE[] = "ini/MountType.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::LogMsg("error on open %s.", INI_FILE);
		return;
	}
	char szLine[1024] = "";
	int nLine = 0;
	while (fgets(szLine, 1024, fp))
	{
		nLine++;
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || szLine[0] == '/' || szLine[0] != '[')
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		char szTitle[_MAX_PATH] = "";
		if (1 != sscanf(szLine, "[%s", szTitle))
			continue;
		char* p = strchr(szTitle, ']');
		if (!p)
		{
			fclose(fp);
			::LogMsg("Error Title line %s in %s", szLine, INI_FILE);
			return;
		}
		*p = '\0';
		DWORD idType = atoi(szTitle);
		m_mapMountType.insert(MAP_MOUNTTYPE::value_type(idType, std::vector<MountTypeInfo>()));
		while (fgets(szLine, 1024, fp))
		{
			nLine++;
			nLen = strlen(szLine);
			if (nLen <= 0)
				continue;
			if (szLine[0] == '[')
			{
				fseek(fp, -1 - nLen, SEEK_CUR);
				break;
			}
			if (szLine[0] == ';' || (szLine[0] == '/' && szLine[1] == '/') || szLine[0] == '\n')
				continue;
			if (szLine[nLen - 1] == '\n')
				szLine[nLen - 1] = '\0';
			MountTypeInfo info;
			int nData = 0;
			if (5 != sscanf(szLine, "%d-%d=%d %d %d", &info.nMin, &info.nMax, &info.idData, &nData, &info.nData))
				continue;
			MAP_MOUNTTYPE::iterator iter = m_mapMountType.insert(MAP_MOUNTTYPE::value_type(idType, std::vector<MountTypeInfo>())).first;
			iter->second.push_back(info);
			if (nData > 0)
				m_mapMountData.insert(MAP_MOUNTDATA::value_type(info.idData, nData));
		}
	}
	fclose(fp);
}

BOOL C3DRoleDataExX::GetMountTypeByHundred(DWORD idType, DWORD dwValue, int* pidData, int* pnData)
{
	return this->GetMountType(idType, dwValue / 100, pidData, pnData);
}

BOOL C3DRoleDataExX::GetMountType(DWORD idType, DWORD dwLevel, int* pidData, int* pnData)
{
	MAP_MOUNTTYPE::iterator iter = m_mapMountType.find(idType);
	if (iter != m_mapMountType.end())
	{
		int nLevel = dwLevel & 0xFF;
		std::vector<MountTypeInfo>::iterator it;
		for (it = iter->second.begin(); it != iter->second.end(); it++)
		{
			if (nLevel >= it->nMin && nLevel <= it->nMax)
			{
				*pidData = it->idData;
				*pnData = it->nData;
				return true;
			}
		}
	}
	return false;
}

int C3DRoleDataExX::GetMountData(DWORD idData)
{
	MAP_MOUNTDATA::iterator iter = m_mapMountData.find(idData);
	if (iter != m_mapMountData.end())
		return iter->second;
	return 0;
}

int C3DRoleDataExX::GetItemPrice2(DWORD idItem, int nGem1, int nGem2, int nPlus)
{
	int nItemPrice = 0;
	ItemPriceInfo* pInfo = m_ItemPrice.FindItem(idItem);
	if (pInfo)
		nItemPrice = pInfo->nPrice;
	int nGemPrice = m_ItemPrice.GetGemPrice(nGem1, nGem2);
	return m_ItemPrice.GetPlusPrice(nPlus) + nGemPrice + nItemPrice;
}

int C3DRoleDataExX::GetItemPrice1(DWORD idItem)
{
	ItemPriceInfo* pInfo = m_ItemPrice.FindItem(idItem);
	if (pInfo)
		return pInfo->nPrice;
	return 0;
}

int C3DRoleDataExX::GetItemPrice3(DWORD idType, int nStar)
{
	DWORD idKey = idType / 10 * 10;
	DWORD dwDigit = idType / 1000 % 10;
	if (dwDigit == 9)
		idKey -= 8000;
	ItemPriceEudemonInfo* pInfo = m_ItemPrice.FindEudemon(idKey);
	if (!pInfo)
		return 0;
	int nPrice = 0;
	if (nStar >= 0 && nStar < 100)
	{
		nPrice = pInfo->nStar[nStar];
		if (nPrice == 0)
			nPrice = pInfo->nStar[0];
	}
	int nThunder = 0;
	if (dwDigit == 9)
		nThunder = pInfo->nThunder;
	return nThunder + nPrice;
}

unsigned __int64 C3DRoleDataExX::GetItemPrice4(unsigned __int64 u64Value)
{
	if (m_ItemPrice.m_nExchangeRate == 0)
		m_ItemPrice.m_nExchangeRate = 1;
	return u64Value / m_ItemPrice.m_nExchangeRate;
}

void C3DRoleDataExX::ReadItemPriceSection(const char* pszTitle, int* pLine, DWORD idType, FILE* fp)
{
	if (!pszTitle || !fp)
		return;
	char szLine[1024] = "";
	while (fgets(szLine, 1024, fp))
	{
		(*pLine)++;
		int nLen = strlen(szLine);
		if (nLen <= 0)
			continue;
		if (szLine[0] == '[')
		{
			fseek(fp, -1 - nLen, SEEK_CUR);
			return;
		}
		if (szLine[0] == ';' || (szLine[0] == '/' && szLine[1] == '/') || szLine[0] == '\n')
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		if (strcmp(pszTitle, "item") == 0)
		{
			int idItem = 0, nPrice = 0;
			if (2 == sscanf(szLine, "%d %d", &idItem, &nPrice))
			{
				ItemPriceInfo& info = m_ItemPrice.m_mapData[idItem];
				info.idItem = idItem;
				info.nPrice = nPrice;
			}
		}
		else if (strcmp(pszTitle, "Eudemon") == 0)
		{
			int nStar = 0, nPrice = 0;
			ItemPriceEudemonInfo* pInfo = m_ItemPrice.m_mapPrice[idType];
			if (2 == sscanf(szLine, "%dstar=%d", &nStar, &nPrice))
			{
				if (nStar >= 0 && nStar < 100)
					pInfo->nStar[nStar] = nPrice;
			}
			else if (1 == sscanf(szLine, "Thunder=%d", &nPrice))
				pInfo->nThunder = nPrice;
		}
		else if (strcmp(pszTitle, "hole") == 0)
		{
			int nGem = 0, nLevel = 0, nPrice = 0;
			if (3 == sscanf(szLine, "gem%d-%d=%d", &nGem, &nLevel, &nPrice))
			{
				if (nGem - 1 >= 0 && nGem - 1 < 2 && nLevel >= 0 && nLevel < 0x100)
					m_ItemPrice.m_nGemPrice[(nGem - 1) * 0x100 + nLevel] = nPrice;
			}
		}
		else if (strcmp(pszTitle, "plus") == 0)
		{
			int nPlus = 0, nPrice = 0;
			if (2 == sscanf(szLine, "+%d=%d", &nPlus, &nPrice))
			{
				if (nPlus >= 0 && nPlus < 0x0D)
					m_ItemPrice.m_nPlusPrice[nPlus] = nPrice;
			}
		}
	}
}

BOOL C3DRoleDataExX::CreateItemPrice()
{
	CONST CHAR INI_FILE[] = "ini/itemprice.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
		return false;
	char szLine[1024] = "";
	int nLine = 0;
	while (fgets(szLine, 1024, fp))
	{
		nLine++;
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || szLine[0] == '/' || szLine[0] != '[')
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		char szTitle[_MAX_PATH] = "";
		if (1 != sscanf(szLine, "[%s", szTitle))
			continue;
		char* p = strchr(szTitle, ']');
		if (!p)
		{
			fclose(fp);
			return false;
		}
		*p = '\0';
		if (_stricmp(szTitle, "item") == 0)
			this->ReadItemPriceSection("item", &nLine, 0, fp);
		else if (strstr(szTitle, "1071"))
		{
			DWORD idType = atol(szTitle);
			ItemPriceEudemonInfo* pInfo = new ItemPriceEudemonInfo;
			memset(pInfo, 0, sizeof(ItemPriceEudemonInfo));
			m_ItemPrice.m_mapPrice[idType] = pInfo;
			pInfo->idType = idType;
			this->ReadItemPriceSection("Eudemon", &nLine, idType, fp);
		}
		else if (_stricmp(szTitle, "exchange_rate") == 0)
		{
			if (fgets(szLine, 1024, fp))
			{
				if (szLine[strlen(szLine) - 1] == '\n')
					szLine[strlen(szLine) - 1] = '\0';
				nLine++;
				int nRate = 1;
				if (1 == sscanf(szLine, "exchange_rate=%d", &nRate))
					m_ItemPrice.m_nExchangeRate = nRate;
			}
		}
		else if (_stricmp(szTitle, "hole") == 0)
			this->ReadItemPriceSection("hole", &nLine, 0, fp);
		else if (_stricmp(szTitle, "plus") == 0)
			this->ReadItemPriceSection("plus", &nLine, 0, fp);
	}
	fclose(fp);
	return true;
}

void C3DRoleDataExX::DestroyItemPrice()
{
	std::map<DWORD, ItemPriceEudemonInfo*>::iterator iter;
	for (iter = m_ItemPrice.m_mapPrice.begin(); iter != m_ItemPrice.m_mapPrice.end(); iter++)
	{
		if (iter->second)
			delete iter->second;
	}
	m_ItemPrice.m_mapPrice.clear();
	m_ItemPrice.m_mapData.clear();
}

CItemPriceData::CItemPriceData()
{
	memset(m_nGemPrice, 0, sizeof(m_nGemPrice));
	memset(m_nPlusPrice, 0, sizeof(m_nPlusPrice));
	m_nExchangeRate = 0;
}

CItemPriceData::~CItemPriceData()
{
	std::map<DWORD, ItemPriceEudemonInfo*>::iterator iter;
	for (iter = m_mapPrice.begin(); iter != m_mapPrice.end(); iter++)
	{
		if (iter->second)
			delete iter->second;
	}
	m_mapPrice.clear();
}

int CItemPriceData::GetGemPrice(int nGem1, int nGem2)
{
	if (nGem1 >= 0 && nGem1 < 0x100 && nGem2 >= 0 && nGem2 < 0x100)
		return m_nGemPrice[0x100 + nGem2] + m_nGemPrice[nGem1];
	return 0;
}

int CItemPriceData::GetPlusPrice(int nPlus)
{
	if (nPlus >= 0 && nPlus < 0x0D)
		return m_nPlusPrice[nPlus];
	return 0;
}

ItemPriceInfo* CItemPriceData::FindItem(DWORD idItem)
{
	std::map<DWORD, ItemPriceInfo>::iterator iter = m_mapData.find(idItem);
	if (iter != m_mapData.end())
		return &iter->second;
	return NULL;
}

ItemPriceEudemonInfo* CItemPriceData::FindEudemon(DWORD idType)
{
	std::map<DWORD, ItemPriceEudemonInfo*>::iterator iter = m_mapPrice.find(idType);
	if (iter != m_mapPrice.end())
		return iter->second;
	return NULL;
}

BOOL C3DRoleDataExX::CreateStarUpInfo()
{
	CONST CHAR INI_FILE[] = "ini/StarUpInfo.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
		return false;
	char szLine[1024] = "";
	while (fgets(szLine, 1024, fp))
	{
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || (szLine[0] == '/' && szLine[1] == '/'))
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		StarUpInfo info;
		int nValue = 0;
		if (3 != sscanf(szLine, "%d-%d %d", &info.nMin, &info.nMax, &nValue))
			continue;
		info.nDigit[0] = nValue / 1000;
		info.nDigit[1] = nValue / 100 % 10;
		info.nDigit[2] = nValue / 10 % 10;
		info.nDigit[3] = nValue % 10;
		m_setStarUp.push_back(info);
	}
	fclose(fp);
	return true;
}

const StarUpInfo* C3DRoleDataExX::GetStarUpInfo(int nStar)
{
	std::deque<StarUpInfo>::iterator iter;
	for (iter = m_setStarUp.begin(); iter != m_setStarUp.end(); iter++)
	{
		if (nStar >= iter->nMin && nStar <= iter->nMax)
			return &(*iter);
	}
	return NULL;
}

BOOL C3DRoleDataExX::LoadBattleAdd(const char* pszPath)
{
	char szFile[256] = "";
	sprintf(szFile, "%s%s", pszPath, "battleadd.ini");
	FILE* fp = fopen(szFile, "a+");
	if (!fp)
		return false;
	char szLine[1024] = "";
	BOOL bRead = false;
	BattleAddInfo info;
	info.dwTime = 0;
	info.dwRead = 0;
	info.dwNew = 0;
	while (fgets(szLine, 1024, fp))
	{
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || (szLine[0] == '/' && szLine[1] == '/'))
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		if (1 == sscanf(szLine, "%u", &info.dwTime))
		{
			info.dwRead = 1;
			bRead = true;
			break;
		}
	}
	fclose(fp);
	__time32_t tNow;
	_time32(&tNow);
	if (bRead)
	{
		if ((DWORD) tNow - info.dwTime > 0x3F480)
			info.dwNew = 1;
	}
	else
	{
		info.dwNew = 1;
		info.dwTime = (DWORD) tNow;
	}
	this->SetBattleAddInfo(&info, szFile);
	return true;
}

BattleAddInfo* C3DRoleDataExX::GetBattleAddInfo()
{
	return &m_infoBattleAdd;
}

void C3DRoleDataExX::SetBattleAddInfo(BattleAddInfo* pInfo, const char* pszFile)
{
	if (!pInfo || !pszFile)
		return;
	m_infoBattleAdd = *pInfo;
	if (pInfo->dwNew)
	{
		FILE* fp = fopen(pszFile, "w+");
		if (fp)
		{
			fprintf(fp, "%06u", pInfo->dwTime);
			fclose(fp);
		}
	}
}

NewsChannelData* C3DRoleDataExX::GetNewsChannel()
{
	return &m_NewsChannel;
}

void C3DRoleDataExX::DestroyNewsChannel()
{
	m_NewsChannel.setChannel.clear();
	m_NewsChannel.setText.clear();
	m_NewsChannel.dwData[0] = 0;
	m_NewsChannel.dwData[1] = 0;
}

BOOL C3DRoleDataExX::CreateNewsChannel()
{
	CONST CHAR INI_FILE[] = "ini/NewsChannel.dat";
	FILE* fp = fopen(INI_FILE, "rb");
	if (!fp)
		return false;
	m_NewsChannel.setChannel.clear();
	m_NewsChannel.setText.clear();
	fread(&m_NewsChannel.dwData[1], 4, 1, fp);
	fread(&m_NewsChannel.dwData[0], 4, 1, fp);
	int nAmount = 0;
	fread(&nAmount, 4, 1, fp);
	if (nAmount > 0)
	{
		int i;
		for (i = 0; i < nAmount; i++)
		{
			char szText[255] = "";
			int nLen = 0;
			fread(&nLen, 4, 1, fp);
			fread(szText, nLen, 1, fp);
			std::string str = szText;
			m_NewsChannel.setText.push_back(str);
		}
		nAmount = 0;
		fread(&nAmount, 4, 1, fp);
		for (i = 0; i < nAmount; i++)
		{
			NewsChannelInfo info;
			char szText[255] = "";
			int nLen = 0;
			fread(&nLen, 4, 1, fp);
			if (nLen > 0)
			{
				fread(szText, nLen, 1, fp);
				info.strName = szText;
			}
			memset(szText, 0, sizeof(szText));
			nLen = 0;
			fread(&nLen, 4, 1, fp);
			if (nLen > 0)
			{
				fread(szText, nLen, 1, fp);
				info.strText = szText;
			}
			m_NewsChannel.setChannel.push_back(info);
		}
	}
	fclose(fp);
	return true;
}

int C3DRoleDataExX::GetBatchAmount()
{
	return m_setBatch.size();
}

DWORD C3DRoleDataExX::GetBatch(int nIndex)
{
	if (m_setBatch.size() == 0 || nIndex < 0 || (UINT) nIndex >= m_setBatch.size())
		return 0;
	return m_setBatch[nIndex];
}

void C3DRoleDataExX::SaveBatch(DWORD idBatch)
{
	if (idBatch == 0)
		return;
	for (UINT i = 0; i < m_setBatch.size(); i++)
	{
		if (m_setBatch[i] == idBatch)
			return;
	}
	if (m_setBatch.size() >= 10)
		m_setBatch.pop_back();
	m_setBatch.push_front(idBatch);
	char szFile[256] = "";
	sprintf(szFile, "%s%s", m_strBatch.c_str(), "batch.ini");
	FILE* fp = fopen(szFile, "w");
	if (!fp)
		return;
	std::deque<DWORD>::iterator iter;
	for (iter = m_setBatch.begin(); iter != m_setBatch.end(); iter++)
		fprintf(fp, "%u\n", *iter);
	fclose(fp);
}

BOOL C3DRoleDataExX::LoadBatch(const char* pszPath)
{
	if (strcmp(pszPath, "NULL") != 0)
		m_strBatch = pszPath;
	m_setBatch.clear();
	char szFile[256] = "";
	sprintf(szFile, "%s%s", m_strBatch.c_str(), "batch.ini");
	FILE* fp = fopen(szFile, "a+");
	if (!fp)
		return false;
	char szLine[1024] = "";
	int nAmount = 0;
	while (fgets(szLine, 1024, fp))
	{
		if (nAmount >= 10)
			break;
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || (szLine[0] == '/' && szLine[1] == '/'))
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		DWORD idBatch;
		if (1 == sscanf(szLine, "%u", &idBatch))
		{
			m_setBatch.push_back(idBatch);
			nAmount++;
		}
	}
	fclose(fp);
	return true;
}

BOOL C3DRoleDataExX::CreateMergeInfo()
{
	m_setMergeInfo.clear();
	CONST CHAR INI_FILE[] = "ini/MergeInfo.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
		return false;
	char szLine[1024] = "";
	while (fgets(szLine, 1024, fp))
	{
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || (szLine[0] == '/' && szLine[1] == '/'))
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		MergeInfo info;
		if (2 == sscanf(szLine, "%d %d", &info.nType, &info.nData))
			m_setMergeInfo.push_back(info);
	}
	fclose(fp);
	return true;
}

int C3DRoleDataExX::GetMergeInfo(DWORD idType)
{
	DWORD idMerge = (idType % 1000 / 10 + 107100) * 10;
	if (!m_setMergeInfo.empty())
	{
		std::vector<MergeInfo>::iterator iter;
		for (iter = m_setMergeInfo.begin(); iter != m_setMergeInfo.end(); iter++)
		{
			if (iter->nType == (int) idMerge)
				return iter->nData;
		}
	}
	return 1500;
}

void C3DRoleDataExX::LoadSynCastle(int nScene)
{
	if (nScene == -1)
	{
		this->DestroySynCastle();
		this->CreateSynCastle();
		return;
	}
	char szSection[128] = "";
	sprintf(szSection, "Scene%d", nScene);
	int nType = GetPrivateProfileIntA(szSection, "LayoutType", 0, "ini/SynCastle.ini");
	if (nType < 1 || nType > 5)
		return;
	std::vector<SynCastleInfo*>& setInfo = m_setSynCastle[nType - 1];
	UINT i;
	for (i = 0; i < setInfo.size(); i++)
	{
		if (strcmp(setInfo[i]->strName.c_str(), szSection) == 0)
			break;
	}
	if (i == setInfo.size())
		return;
	SynCastleInfo* pInfo = setInfo[i];
	char szText[128] = "";
	char szIniFile[128] = "ini/SynCastle.ini";
	GetPrivateProfileStringA(szSection, "x", szText, szText, 127, szIniFile);
	pInfo->nX = atoi(szText);
	GetPrivateProfileStringA(szSection, "y", szText, szText, 127, szIniFile);
	pInfo->nY = atoi(szText);
	GetPrivateProfileStringA(szSection, "left", szText, szText, 127, szIniFile);
	pInfo->nLeft = atoi(szText);
	GetPrivateProfileStringA(szSection, "top", szText, szText, 127, szIniFile);
	pInfo->nTop = atoi(szText);
	GetPrivateProfileStringA(szSection, "right", szText, szText, 127, szIniFile);
	pInfo->nRight = atoi(szText);
	GetPrivateProfileStringA(szSection, "bottom", szText, szText, 127, szIniFile);
	pInfo->nBottom = atoi(szText);
	GetPrivateProfileStringA(szSection, "LayoutTypeLayoutType", szText, szText, 127, szIniFile);
	pInfo->ucLayoutType = (BYTE) atoi(szText);
	GetPrivateProfileStringA(szSection, "MinData", szText, szText, 127, szIniFile);
	pInfo->nMinData = atoi(szText);
	GetPrivateProfileStringA(szSection, "MaxData", szText, szText, 127, szIniFile);
	pInfo->nMaxData = atoi(szText);
	GetPrivateProfileStringA(szSection, "FocusOn", szText, szText, 127, szIniFile);
	pInfo->ucFocusOn = (BYTE) atoi(szText);
	GetPrivateProfileStringA(szSection, "BackScreen", szText, szText, 127, szIniFile);
	pInfo->ucBackScreen = (BYTE) atoi(szText);
	GetPrivateProfileStringA(szSection, "Frame1", szText, szText, 127, szIniFile);
	pInfo->strFrame1 = szText;
	GetPrivateProfileStringA(szSection, "Frame2", szText, szText, 127, szIniFile);
	pInfo->strFrame2 = szText;
	GetPrivateProfileStringA(szSection, "FrameEffect", szText, szText, 127, szIniFile);
	int nAmount = 0;
	if (sscanf(szText, "%d", &nAmount) && nAmount > 0)
	{
		char szAmount[256] = "";
		sprintf(szAmount, "%d", nAmount);
		char* pStart = szText + strlen(szAmount) + 1;
		char* pEnd = strchr(pStart, '|');
		while (pEnd)
		{
			char szEffect[255] = "";
			strncpy(szEffect, pStart, pEnd - pStart);
			std::string str = szEffect;
			pInfo->setFrameEffect.push_back(str);
			pStart = pEnd + 1;
			pEnd = strchr(pStart, '|');
		}
	}
	GetPrivateProfileStringA(szSection, "Effect", szText, szText, 127, szIniFile);
	pInfo->strEffect = szText;
	GetPrivateProfileStringA(szSection, "ClickMusic", szText, szText, 127, szIniFile);
	pInfo->strClickMusic = szText;
}

BOOL C3DRoleDataExX::CreateSynCastle()
{
	CONST CHAR INI_FILE[] = "ini/SynCastle.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
		return false;
	char szLine[1024] = "";
	int nLine = 0;
	while (fgets(szLine, 1024, fp))
	{
		nLine++;
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || (szLine[0] == '/' && szLine[1] == '/'))
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		char szTitle[_MAX_PATH] = "";
		if (1 != sscanf(szLine, "[%s", szTitle))
			continue;
		SynCastleInfo* pInfo = new (std::nothrow) SynCastleInfo;
		if (!pInfo)
		{
			fclose(fp);
			::LogMsg("new failed in %s", INI_FILE);
			return false;
		}
		char* p = strchr(szTitle, ']');
		if (!p)
		{
			SAFE_DELETE(pInfo);
			fclose(fp);
			::LogMsg("Error Title line %s in %s", szLine, INI_FILE);
			return false;
		}
		*p = '\0';
		pInfo->strName = szTitle;
		if (1 != fscanf(fp, "x=%d\n", &pInfo->nX))
		{
			fclose(fp);
			::LogMsg("read x error in title %s", szTitle);
			return false;
		}
		if (1 != fscanf(fp, "y=%d\n", &pInfo->nY))
		{
			fclose(fp);
			::LogMsg("read y error in title %s", szTitle);
			return false;
		}
		if (1 != fscanf(fp, "left=%d\n", &pInfo->nLeft))
		{
			fclose(fp);
			::LogMsg("read left error in title %s", szTitle);
			return false;
		}
		if (1 != fscanf(fp, "top=%d\n", &pInfo->nTop))
		{
			fclose(fp);
			::LogMsg("read top error in title %s", szTitle);
			return false;
		}
		if (1 != fscanf(fp, "right=%d\n", &pInfo->nRight))
		{
			fclose(fp);
			::LogMsg("read right error in title %s", szTitle);
			return false;
		}
		if (1 != fscanf(fp, "bottom=%d\n", &pInfo->nBottom))
		{
			fclose(fp);
			::LogMsg("read bottom error in title %s", szTitle);
			return false;
		}
		int nByte = 0;
		if (1 != fscanf(fp, "LayoutType=%d\n", &nByte))
		{
			fclose(fp);
			::LogMsg("read LayoutType error in title %s", szTitle);
			return false;
		}
		pInfo->ucLayoutType = (BYTE) nByte;
		if (1 != fscanf(fp, "MinData=%d\n", &pInfo->nMinData))
		{
			fclose(fp);
			::LogMsg("read MinData error in title %s", szTitle);
			return false;
		}
		if (1 != fscanf(fp, "MaxData=%d\n", &pInfo->nMaxData))
		{
			fclose(fp);
			::LogMsg("read MaxData error in title %s", szTitle);
			return false;
		}
		if (1 != fscanf(fp, "FocusOn=%d\n", &nByte))
		{
			fclose(fp);
			::LogMsg("read FocusOn error in title %s", szTitle);
			return false;
		}
		pInfo->ucFocusOn = (BYTE) nByte;
		if (1 != fscanf(fp, "BackScreen=%d\n", &nByte))
		{
			fclose(fp);
			::LogMsg("read BackScreen error in title %s", szTitle);
			return false;
		}
		pInfo->ucBackScreen = (BYTE) nByte;
		char szText[256] = "";
		if (1 != fscanf(fp, "Frame1=%s\n", szText))
		{
			fclose(fp);
			::LogMsg("read Frame1 error in title %s", szTitle);
			return false;
		}
		pInfo->strFrame1 = szText;
		if (1 != fscanf(fp, "Frame2=%s\n", szText))
		{
			fclose(fp);
			::LogMsg("read Frame2 error in title %s", szTitle);
			return false;
		}
		pInfo->strFrame2 = szText;
		if (1 != fscanf(fp, "FrameEffect=%s\n", szText))
		{
			fclose(fp);
			::LogMsg("read FrameEffect error in title %s", szTitle);
			return false;
		}
		int nAmount = 0;
		if (sscanf(szText, "%d", &nAmount) && nAmount > 0)
		{
			char szAmount[256] = "";
			sprintf(szAmount, "%d", nAmount);
			char* pStart = szText + strlen(szAmount) + 1;
			char* pEnd = strchr(pStart, '|');
			while (pEnd)
			{
				char szEffect[255] = "";
				strncpy(szEffect, pStart, pEnd - pStart);
				std::string str;
				str.assign(szEffect, strlen(szEffect));
				pInfo->setFrameEffect.push_back(str);
				pStart = pEnd + 1;
				pEnd = strchr(pStart, '|');
			}
		}
		if (1 != fscanf(fp, "Effect=%s\n", szText))
		{
			fclose(fp);
			::LogMsg("read Effect error in title %s", szTitle);
			return false;
		}
		pInfo->strEffect = szText;
		if (1 != fscanf(fp, "ClickMusic=%s\n", szText))
		{
			fclose(fp);
			::LogMsg("read ClickMusic error in title %s", szTitle);
			return false;
		}
		pInfo->strClickMusic = szText;
		switch (pInfo->ucLayoutType)
		{
		case 1:
			m_setSynCastle[0].push_back(pInfo);
			break;
		case 2:
			m_setSynCastle[1].push_back(pInfo);
			break;
		case 3:
			m_setSynCastle[2].push_back(pInfo);
			break;
		case 4:
			m_setSynCastle[3].push_back(pInfo);
			break;
		case 5:
			m_setSynCastle[4].push_back(pInfo);
			break;
		}
	}
	fclose(fp);
	return true;
}

BOOL C3DRoleDataExX::CreateSynBadge()
{
	CONST CHAR INI_FILE[] = "ini/SynBadge.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::LogMsg("error on open %s.", INI_FILE);
		return false;
	}
	char szLine[1024] = "";
	while (fgets(szLine, 1024, fp))
	{
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || (szLine[0] == '/' && szLine[1] == '/'))
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		char szName[256] = "";
		int idBadge = 0;
		if (2 != sscanf(szLine, "%d=%s\n", &idBadge, szName))
		{
			fclose(fp);
			::LogMsg("read effor in file %s", INI_FILE);
			return false;
		}
		SynBadgeInfo info;
		info.idBadge = (WORD) idBadge;
		info.strName = szName;
		m_setSynBadge.push_back(info);
	}
	fclose(fp);
	return true;
}

const char* C3DRoleDataExX::GetSynBadge(WORD idBadge)
{
	for (UINT i = 0; i < m_setSynBadge.size(); i++)
	{
		if (m_setSynBadge[i].idBadge == idBadge)
			return m_setSynBadge[i].strName.c_str();
	}
	return NULL;
}

void C3DRoleDataExX::CreateAutoFinishType()
{
	m_setAutoFinishType.clear();
	CONST CHAR INI_FILE[] = "ini/AutoFinishType.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
		return;
	char szLine[1024] = "";
	while (fgets(szLine, 1024, fp))
	{
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || (szLine[0] == '/' && szLine[1] == '/'))
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		AutoFinishTypeInfo info;
		if (5 == sscanf(szLine, "%u %d %d %d %u", &info.idType, &info.nData[0], &info.nData[1], &info.nData[2], &info.dwData))
			m_setAutoFinishType.push_back(info);
	}
	fclose(fp);
}

const AutoFinishTypeInfo* C3DRoleDataExX::GetAutoFinishType(int nData1, int nData2)
{
	std::vector<AutoFinishTypeInfo>::iterator iter;
	for (iter = m_setAutoFinishType.begin(); iter != m_setAutoFinishType.end(); iter++)
	{
		if (iter->nData[0] == nData1 && iter->nData[1] == nData2)
			return &(*iter);
	}
	return NULL;
}

const AutoFinishTypeInfo* C3DRoleDataExX::GetAutoFinishTypeEx(DWORD dwData, int nData2)
{
	std::vector<AutoFinishTypeInfo>::iterator iter;
	for (iter = m_setAutoFinishType.begin(); iter != m_setAutoFinishType.end(); iter++)
	{
		if (iter->dwData == dwData && iter->nData[1] == nData2)
			return &(*iter);
	}
	return NULL;
}

BOOL C3DRoleDataExX::CreateChawDetail()
{
	m_setChawDetail.clear();
	CONST CHAR INI_FILE[] = "ini/ChawDetail.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
		return false;
	char szLine[1024] = "";
	while (fgets(szLine, 1024, fp))
	{
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || (szLine[0] == '/' && szLine[1] == '/'))
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		ChawDetailInfo info;
		char szText1[128] = "", szText2[128] = "", szText3[128] = "", szText4[128] = "", szText5[128] = "";
		char szText6[128] = "", szText7[128] = "", szText8[128] = "", szText9[128] = "";
		if (11 == sscanf(szLine, "%d %s %s %s %s %s %s %s %d %s %s", &info.nId, szText1, szText2, szText3, szText4, szText5,
						szText6, szText7, &info.nData, szText8, szText9))
		{
			info.strText[0] = szText1;
			info.strText[1] = szText2;
			info.strText[2] = szText3;
			info.strText[3] = szText4;
			info.strText[4] = szText5;
			info.strText[5] = szText6;
			info.strText[6] = szText7;
			info.strText2[0] = szText8;
			info.strText2[1] = szText9;
			m_setChawDetail.push_back(info);
		}
	}
	fclose(fp);
	return true;
}

const ChawDetailInfo* C3DRoleDataExX::GetChawDetail(int idChaw)
{
	if (m_setChawDetail.size() == 0 || idChaw <= 0)
		return NULL;
	std::vector<ChawDetailInfo>::iterator iter;
	for (iter = m_setChawDetail.begin(); iter != m_setChawDetail.end(); iter++)
	{
		if (iter->nId == idChaw)
			return &(*iter);
	}
	return NULL;
}

BOOL C3DRoleDataExX::CreateCompatible()
{
	CONST CHAR DATA_FILE[] = "ini/Compatible.dat";
	FILE* fp = fopen(DATA_FILE, "rb");
	if (!fp)
	{
		::LogMsg("Compatible.dat read error!");
		return false;
	}
	int nAmount = 0;
	fread(&nAmount, 1, sizeof(int), fp);
	for (int i = 0; i < nAmount; i++)
	{
		int nSection = 0;
		fread(&nSection, 1, sizeof(int), fp);
		CompatibleInfo info;
		char szSection[32] = "";
		_itoa(nSection, szSection, 10);
		info.strSection = szSection;
		int nData = 0;
		fread(&nData, 1, sizeof(int), fp);
		for (int j = 0; j < nData; j++)
		{
			struct { char szData[32]; char szText[256 + 1]; } entry = { "", "" };
			fread(entry.szData, 1, 32, fp);
			fread(entry.szText, 1, 256, fp);
			info.strData = entry.szData;
			info.strText = entry.szText;
			m_setCompatible.push_back(info);
		}
	}
	fclose(fp);
	return true;
}

void C3DRoleDataExX::DestroyCompatible()
{
	m_setCompatible.clear();
}

bool C3DRoleDataExX::GetCompatible(const char* pszSection, int* pData)
{
	if (!pszSection)
		return false;
	char szData[32] = "";
	if (m_dwCompatibleData)
		sprintf(szData, "%d", m_dwCompatibleData);
	else
		strcpy(szData, "Default");
	int nAmount = m_setCompatible.size();
	for (int i = 0; i < nAmount; i++)
	{
		if (m_setCompatible[i].strSection == pszSection && m_setCompatible[i].strData == szData)
		{
			*pData = atoi(m_setCompatible[i].strText.c_str());
			return true;
		}
	}
	return false;
}

bool C3DRoleDataExX::GetCompatibleText(const char* pszSection, char* pszText, int nSize)
{
	if (!pszSection || !pszText || nSize <= 0)
		return false;
	char szData[32] = "";
	if (m_dwCompatibleData)
		sprintf(szData, "%d", m_dwCompatibleData);
	else
		strcpy(szData, "Default");
	int nAmount = m_setCompatible.size();
	for (int i = 0; i < nAmount; i++)
	{
		if (m_setCompatible[i].strSection == pszSection && m_setCompatible[i].strData == szData)
		{
			if (atoi(pszSection) == 20010)
			{
				char szKey[256] = "■中国2008奥运会北京■";
				strncpy(pszText, m_setCompatible[i].strText.c_str(), nSize - 1);
				pszText[nSize - 1] = '\0';
				this->DecodeText(pszText, 256, szKey);
				return true;
			}
			strncpy(pszText, m_setCompatible[i].strText.c_str(), nSize - 1);
			pszText[nSize - 1] = '\0';
			return true;
		}
	}
	return false;
}

void C3DRoleDataExX::DecodeText(char* pszText, int nSize, const char* pszKey)
{
	int nLen = strlen(pszKey);
	for (int i = 0; i < nSize; i++)
		pszText[i] ^= pszKey[i % nLen];
}

const char* C3DRoleDataExX::ReplaceCompatible(OBJID idStr)
{
	memset(s_szCompatibleText, 0, sizeof(s_szCompatibleText));
	strncpy(s_szCompatibleText, ::GameDataSetQuery()->GetStr(idStr), 0xFF);
	if (strstr(s_szCompatibleText, "<ComID="))
	{
		int idCom = 0;
		char szCom[256] = "";
		sscanf(s_szCompatibleText, "<ComID=%d>", &idCom);
		sprintf(szCom, "%d", idCom);
		this->GetCompatibleText(szCom, s_szCompatibleText, 0xFF);
	}
	return s_szCompatibleText;
}

int C3DRoleDataExX::GetSynCastleAmount0() { return m_setSynCastle[0].size(); }
int C3DRoleDataExX::GetSynCastleAmount1() { return m_setSynCastle[1].size(); }
int C3DRoleDataExX::GetSynCastleAmount2() { return m_setSynCastle[2].size(); }

SynCastleInfo* C3DRoleDataExX::GetSynCastle0(int nIndex)
{
	if (nIndex >= 0 && (UINT) nIndex < m_setSynCastle[0].size())
		return m_setSynCastle[0][nIndex];
	return NULL;
}
SynCastleInfo* C3DRoleDataExX::GetSynCastle1(int nIndex)
{
	if (nIndex >= 0 && (UINT) nIndex < m_setSynCastle[1].size())
		return m_setSynCastle[1][nIndex];
	return NULL;
}
SynCastleInfo* C3DRoleDataExX::GetSynCastle2(int nIndex)
{
	if (nIndex >= 0 && (UINT) nIndex < m_setSynCastle[2].size())
		return m_setSynCastle[2][nIndex];
	return NULL;
}

BOOL C3DRoleDataExX::CreateSynTotemPillar()
{
	CONST CHAR INI_FILE[] = "ini/SynTotemPillar.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	char szLine[1024] = "";
	while (fgets(szLine, 1024, fp))
	{
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || szLine[0] != '[')
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		char szTitle[_MAX_PATH] = "";
		if (1 != sscanf(szLine, "[%s", szTitle))
			continue;
		char* p = strchr(szTitle, ']');
		if (!p)
		{
			fclose(fp);
			::LogMsg("Error Title line %s in %s", szLine, INI_FILE);
			return false;
		}
		*p = '\0';
		SynTotemPillarInfo* pInfo = new (std::nothrow) SynTotemPillarInfo;
		pInfo->strName = szTitle;
		int nAmount = 0;
		if (1 != fscanf(fp, "Amount=%d\n", &nAmount))
		{
			fclose(fp);
			::LogMsg("Amount error in [%s] of %s", szTitle, INI_FILE);
			return false;
		}
		for (int i = 0; i < nAmount; i++)
		{
			SynTotemPillarEntry entry;
			char szText[255] = "";
			if (8 != fscanf(fp, "%d %d %d %d %d %d %d %s", &entry.nData[0], &entry.nData[1], &entry.nData[2], &entry.nData[3],
							&entry.nData[5], &entry.nData[6], &entry.nData[4], szText))
			{
				fclose(fp);
				::LogMsg("error in [%s] of %s", szTitle, INI_FILE);
				return false;
			}
			entry.strText = szText;
			pInfo->setEntry.push_back(entry);
		}
		m_setSynTotemPillar.push_back(pInfo);
	}
	fclose(fp);
	return true;
}

void C3DRoleDataExX::DestroySynTotemPillar()
{
	std::vector<SynTotemPillarInfo*>::iterator iter;
	for (iter = m_setSynTotemPillar.begin(); iter != m_setSynTotemPillar.end(); iter++)
	{
		if (*iter)
			delete *iter;
	}
	m_setSynTotemPillar.clear();
}

int C3DRoleDataExX::GetSynTotemPillarAmount()
{
	return m_setSynTotemPillar.size();
}

int C3DRoleDataExX::GetSynTotemPillar(const char* pszName)
{
	if (!pszName)
		return 0;
	std::vector<SynTotemPillarInfo*>::iterator iter;
	for (iter = m_setSynTotemPillar.begin(); iter != m_setSynTotemPillar.end(); iter++)
	{
		if (strcmp((*iter)->strName.c_str(), pszName) == 0)
			return (*iter)->setEntry.size();
	}
	return 0;
}

const char* C3DRoleDataExX::GetSynTotemPillarName(int nIndex)
{
	if (nIndex >= 0 && (UINT) nIndex < m_setMonsterPlantSort.size())
		return m_setSynTotemPillar[nIndex]->strName.c_str();
	return NULL;
}

int C3DRoleDataExX::GetSynTotemPillarData2(const char* pszName, UINT nIndex)
{
	if (!pszName)
		return 0;
	std::vector<SynTotemPillarInfo*>::iterator iter;
	for (iter = m_setSynTotemPillar.begin(); iter != m_setSynTotemPillar.end(); iter++)
	{
		if (strcmp((*iter)->strName.c_str(), pszName) == 0)
		{
			std::vector<SynTotemPillarEntry>& setEntry = (*iter)->setEntry;
			return setEntry[nIndex % setEntry.size()].nData[0];
		}
	}
	return 0;
}

SynCastleInfo* C3DRoleDataExX::GetSynCastle3(int nIndex)
{
	if (nIndex >= 0 && (UINT) nIndex < m_setSynCastle[3].size())
		return m_setSynCastle[3][nIndex];
	return NULL;
}

int C3DRoleDataExX::GetSynCastleAmount3() { return m_setSynCastle[3].size(); }

BOOL C3DRoleDataExX::GetSynTotemPillarData3(int idEntry, int* pData1, int* pData2, int* pData3, int* pData4, int* pData5, int* pData6)
{
	std::vector<SynTotemPillarInfo*>::iterator iter;
	for (iter = m_setSynTotemPillar.begin(); iter != m_setSynTotemPillar.end(); iter++)
	{
		std::vector<SynTotemPillarEntry>::iterator it;
		for (it = (*iter)->setEntry.begin(); it != (*iter)->setEntry.end(); it++)
		{
			if (it->nData[0] == idEntry)
			{
				*pData1 = it->nData[1];
				*pData2 = it->nData[2];
				*pData3 = it->nData[3];
				*pData4 = it->nData[5];
				*pData5 = it->nData[6];
				*pData6 = it->nData[4];
				return true;
			}
		}
	}
	*pData1 = 100;
	*pData2 = 100;
	*pData3 = 100;
	return false;
}

const char* C3DRoleDataExX::GetSynTotemPillarData1(const char* pszName, UINT nIndex)
{
	if (!pszName)
		return NULL;
	std::vector<SynTotemPillarInfo*>::iterator iter;
	for (iter = m_setSynTotemPillar.begin(); iter != m_setSynTotemPillar.end(); iter++)
	{
		if (strcmp((*iter)->strName.c_str(), pszName) == 0)
		{
			std::vector<SynTotemPillarEntry>& setEntry = (*iter)->setEntry;
			return setEntry[nIndex % setEntry.size()].strText.c_str();
		}
	}
	return NULL;
}

SynCastleInfo* C3DRoleDataExX::GetSynCastle4(int nIndex)
{
	if (nIndex >= 0 && (UINT) nIndex < m_setSynCastle[4].size())
		return m_setSynCastle[4][nIndex];
	return NULL;
}

int C3DRoleDataExX::GetSynCastleAmount4() { return m_setSynCastle[4].size(); }

void C3DRoleDataExX::DestroySynCastle()
{
	for (int k = 0; k < 5; k++)
	{
		for (UINT i = 0; i < m_setSynCastle[k].size(); i++)
			SAFE_DELETE(m_setSynCastle[k][i]);
		m_setSynCastle[k].clear();
	}
}

void C3DRoleDataExX::DestroyMarketTarget()
{
	MAP_MARKETTARGET::iterator iter;
	for (iter = m_mapMarketTarget.begin(); iter != m_mapMarketTarget.end(); iter++)
	{
		if (iter->second)
			delete iter->second;
	}
	m_mapMarketTarget.clear();
}

BOOL C3DRoleDataExX::CreateMarketTarget()
{
	CONST CHAR INI_FILE[] = "ini/MarketTargets.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::LogMsg("打开文件：%s出错！", INI_FILE);
		return false;
	}
	char szLine[1024] = "";
	int nLine = 0;
	while (fgets(szLine, 1024, fp))
	{
		nLine++;
		int nLen = strlen(szLine);
		if (nLen <= 0 || szLine[0] == ';' || szLine[0] != '[')
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = '\0';
		char szTitle[_MAX_PATH] = "";
		if (1 != sscanf(szLine, "[%s", szTitle))
			continue;
		char* p = strchr(szTitle, ']');
		if (!p)
		{
			fclose(fp);
			::LogMsg("Error Title line %s in %s", szLine, INI_FILE);
			return false;
		}
		*p = '\0';
		MarketTargetInfo* pInfo = new (std::nothrow) MarketTargetInfo;
		::ReplaceString(szTitle, '~', ' ');
		pInfo->strName = szTitle;
		pInfo->nPosY = -1;
		pInfo->nPosX = -1;
		pInfo->idNpc = -1;
		pInfo->nIndex = -1;
		while (fgets(szLine, 1024, fp))
		{
			nLine++;
			nLen = strlen(szLine);
			if (nLen <= 0)
				continue;
			if (szLine[0] == '[')
			{
				fseek(fp, -1 - nLen, SEEK_CUR);
				break;
			}
			if (szLine[0] == ';' || (szLine[0] == '/' && szLine[1] == '/') || szLine[0] == '\n')
				continue;
			if (szLine[nLen - 1] == '\n')
				szLine[nLen - 1] = '\0';
			char szKey[255] = "";
			char szValue[255] = "";
			char* pValue = strstr(szLine, "=");
			if (!pValue)
				continue;
			strncpy(szKey, szLine, pValue - szLine);
			strcpy(szValue, pValue + 1);
			if (_stricmp(szKey, "npcid") == 0)
				pInfo->idNpc = atoi(szValue);
			else if (_stricmp(szKey, "pos") == 0)
				sscanf(szValue, "%d,%d", &pInfo->nPosX, &pInfo->nPosY);
			else if (_stricmp(szKey, "index") == 0)
				pInfo->nIndex = atoi(szValue);
		}
		if (pInfo->nPosX == -1 || pInfo->nPosY == -1 || pInfo->idNpc == -1 || pInfo->nIndex == -1)
		{
			::LogMsg("Error entry line %s in %s", szLine, INI_FILE);
			if (pInfo)
				delete pInfo;
		}
		else
			m_mapMarketTarget.insert(MAP_MARKETTARGET::value_type(pInfo->idNpc, pInfo));
	}
	fclose(fp);
	return true;
}

const MarketTargetInfo* C3DRoleDataExX::GetMarketTarget(DWORD idNpc)
{
	MAP_MARKETTARGET::iterator iter = m_mapMarketTarget.find(idNpc);
	if (iter != m_mapMarketTarget.end())
		return iter->second;
	return NULL;
}

const MarketTargetInfo* C3DRoleDataExX::FindMarketTarget(int nIndex)
{
	MAP_MARKETTARGET::iterator iter;
	for (iter = m_mapMarketTarget.begin(); iter != m_mapMarketTarget.end(); iter++)
	{
		MarketTargetInfo* pInfo = iter->second;
		if (!pInfo)
			return NULL;
		if (pInfo->nIndex == nIndex)
			return pInfo;
	}
	return NULL;
}

BOOL C3DRoleDataExX::GetMonsterPlantDataEx(int idPlant, int* pData1, int* pData6, int* pData7)
{
	VECTOR_MONSTERPLANTSORT::iterator iter;
	for (iter = m_setMonsterPlantSort.begin(); iter != m_setMonsterPlantSort.end(); iter++)
	{
		std::vector<MonsterPlantInfo>::iterator it;
		for (it = (*iter)->setPlant.begin(); it != (*iter)->setPlant.end(); it++)
		{
			if (it->nData[0] == idPlant)
			{
				*pData1 = it->nData[1];
				*pData6 = it->nData[6];
				*pData7 = it->nData[7];
				return true;
			}
		}
	}
	*pData1 = 100;
	*pData6 = 0;
	*pData7 = 0;
	return false;
}

void C3DRoleDataExX::SetCompatibleData(DWORD dwData)
{
	m_dwCompatibleData = dwData;
}

DWORD C3DRoleDataExX::GetCompatibleData()
{
	return m_dwCompatibleData;
}
