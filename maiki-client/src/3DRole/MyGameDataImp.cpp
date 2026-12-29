#include "MyGameDataImp.h"
#include "Hero.h"
#include "GameDataSet.h"
#include "3DRoleData.h"
#include "SayHello.h"
#include "FeatureHub.h"
#include "nd_bitmap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <sstream>
#include <algorithm>
#include <new>

static CMyGameDataImp*	s_pMyGameDataImp	=NULL;
static char	s_szIniFile[256];

CMyGameDataIni::~CMyGameDataIni()
{
	for (VECTOR_MYGAMEDATA_SECTION::iterator it = m_setSection.begin(); it != m_setSection.end(); it++)
	{
		delete *it;
		*it	=NULL;
	}
	m_setSection.clear();
}

VECTOR_MYGAMEDATA_SECTION::iterator CMyGameDataIni::GetFirst(MYGAMEDATA_SECTION*& pSection)
{
	if (m_setSection.size() != 0)
		pSection = *m_setSection.begin();
	return m_setSection.begin();
}

BOOL CMyGameDataIni::GetNext(VECTOR_MYGAMEDATA_SECTION::iterator& it, MYGAMEDATA_SECTION*& pSection)
{
	it++;
	if (it == m_setSection.end())
		return false;
	pSection = *it;
	return true;
}

const char* CMyGameDataIni::GetString(MYGAMEDATA_SECTION* pSection, const char* pszKey, BOOL bReport)
{
	if (!pSection)
		return "";
	std::map<std::string, std::string>::iterator it = pSection->mapValue.find(pszKey);
	if (it == pSection->mapValue.end())
	{
		if (bReport)
			LogMsg("File \"%s\" Read Error on Group \"%s\" Session \"%s\"", s_szIniFile, pSection->strName.c_str(), pszKey);
		return "";
	}
	return it->second.c_str();
}

int CMyGameDataIni::GetInt(MYGAMEDATA_SECTION* pSection, const char* pszKey, int nDefault, BOOL bReport)
{
	if (!pSection)
		return nDefault;
	std::map<std::string, std::string>::iterator it = pSection->mapValue.find(pszKey);
	if (it == pSection->mapValue.end())
	{
		if (bReport)
			LogMsg("File \"%s\" Read Error on Group \"%s\" Session \"%s\"", s_szIniFile, pSection->strName.c_str(), pszKey);
		return nDefault;
	}
	return atoi(it->second.c_str());
}

void CMyGameDataImp::Release()
{
	delete s_pMyGameDataImp;
	s_pMyGameDataImp	=NULL;
}

void MyGameDataImpRelease()
{
	CMyGameDataImp::Release();
}

CMyGameDataImp::CMyGameDataImp()
{
}

CMyGameDataImp::~CMyGameDataImp()
{
	this->CMyGameDataImp::Clear();
}

IMyGameData* CMyGameDataImp::GetInstance()
{
	if (!s_pMyGameDataImp)
		s_pMyGameDataImp	=new (std::nothrow) CMyGameDataImp;
	return s_pMyGameDataImp;
}

IMyGameData* MyGameDataImpQuery()
{
	return CMyGameDataImp::GetInstance();
}

BOOL CMyGameDataImp::ReadIniFile(const char* pszFile, CMyGameDataIni& ini)
{
	if (!pszFile)
		return false;

	strcpy(s_szIniFile, pszFile);
	FILE* fp = fopen(pszFile, "r");
	if (!fp)
	{
		LogMsg("打开文件：%s出错！", pszFile);
		return false;
	}

	char szLine[2048] = "";
	int nLine = 0;
	while (fgets(szLine, 2048, fp))
	{
		nLine++;
		int nLen = strlen(szLine);
		if (nLen <= 0)
			continue;
		if (szLine[0] == ';')
			continue;
		if (szLine[0] == '/')
		{
			if (szLine[1] == '/')
				continue;
		}
		else if (szLine[0] == '\n')
			continue;
		if (szLine[nLen - 1] == '\n')
			szLine[nLen - 1] = 0;

		char szSection[260] = "";
		if (sscanf(szLine, "[%s", szSection) != 1)
			continue;
		char* pEnd = strchr(szSection, ']');
		if (!pEnd)
		{
			LogMsg("Error Title line %s in %s", szLine, pszFile);
			fclose(fp);
			return false;
		}
		*pEnd = 0;
		ReplaceString(szSection, '~', ' ');

		MYGAMEDATA_SECTION* pSection = new MYGAMEDATA_SECTION;
		pSection->strName = szSection;

		while (fgets(szLine, 2048, fp))
		{
			nLine++;
			nLen = strlen(szLine);
			if (nLen <= 0)
				continue;
			if (szLine[0] == ';')
				continue;
			if (szLine[0] == '/')
			{
				if (szLine[1] == '/')
					continue;
			}
			else if (szLine[0] == '\n')
				continue;
			else if (szLine[0] == '[')
			{
				fseek(fp, -nLen - 1, SEEK_CUR);
				break;
			}
			if (szLine[nLen - 1] == '\n')
				szLine[nLen - 1] = 0;

			char szKey[256] = "";
			char szValue[1024] = "";
			char* pEqual = strstr(szLine, "=");
			if (!pEqual)
				continue;
			strncpy(szKey, szLine, pEqual - szLine);
			strcpy(szValue, pEqual + 1);
			pSection->mapValue[szKey] = szValue;
		}
		ini.m_setSection.push_back(pSection);
	}
	fclose(fp);
	return true;
}

void CMyGameDataImp::Reload()
{
	this->Clear();
	this->Load();
}

void CMyGameDataImp::Clear()
{
	this->ClearBuildingType();
	this->ClearFurniture();
	this->ClearScene();
	this->ClearTalk();
	this->ClearNpcInfo();
	this->ClearCastleLevel();
	this->ClearRealmTip();
	this->ClearToDoList();
	this->ClearMagicField();
	this->ClearSynWarTutorial();
	this->ClearEmptyA();
	this->ClearTutorType();
	this->ClearTodolistHelp();
	this->ClearEmptyB();
	this->ClearOfficialType();
	this->ClearOfficialType();
	this->ClearPortal();
	this->ClearBattleTutorial();
	this->ClearSponsor();
	this->ClearCardShow();
	this->ClearMiscType();
	this->ClearAlchemy();
	this->ClearGameDate();
	this->ClearBattleEffect();
	this->ClearSilentWord();
}

void CMyGameDataImp::Load()
{
	this->LoadBuildingType();
	this->LoadFurniture();
	this->LoadScene();
	this->LoadTalk();
	this->LoadNpcInfo();
	this->LoadCastleLevel();
	this->LoadRealmTip();
	this->LoadMagicField();
	this->LoadToDoList();
	this->LoadItemCategory();
	this->LoadSynWarTutorial();
	this->LoadTutorType();
	this->LoadTodolistHelp();
	this->LoadEudConsultantTutorial();
	this->LoadOfficialType();
	this->LoadDepotNpc();
	this->LoadPortal();
	this->LoadBattleTutorial();
	this->LoadSponsor();
	this->LoadMiscType();
	this->LoadCardShow();
	this->LoadAlchemy();
	this->LoadBattleEffect();
	this->LoadGameDate();
	this->LoadSilentWord();
	this->LoadMoonBox();
}

BOOL CMyGameDataImp::LoadFurniture()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/furniture.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		OBJID id = atoi(pSection->strName.c_str());
		if (id == 0)
			continue;

		CastleUnitTypeInfo1 info;
		info.id			=id;
		info.dwData04	=ini.GetInt(pSection, "BuildType", 0, false);
		info.nCenterX	=ini.GetInt(pSection, "CenterX", 0, false);
		info.nCenterY	=ini.GetInt(pSection, "CenterY", 0, false);
		info.nBaseX		=ini.GetInt(pSection, "BaseX", 0, false);
		info.nBaseY		=ini.GetInt(pSection, "BaseY", 0, false);
		info.nScopeX	=ini.GetInt(pSection, "ScopeX", 0, false);
		info.nScopeY	=ini.GetInt(pSection, "ScopeY", 0, false);
		info.str20		=ini.GetString(pSection, "Name", false);
		info.str30		=ini.GetString(pSection, "TypeName", false);
		info.strSeason[0]	=ini.GetString(pSection, "Spring", false);
		info.strSeason[1]	=ini.GetString(pSection, "Summer", false);
		info.strSeason[2]	=ini.GetString(pSection, "Autumn", false);
		info.strSeason[3]	=ini.GetString(pSection, "Winter", false);
		const char* pszForbid = ini.GetString(pSection, "ForbidTerrain", false);
		if (strlen(pszForbid) != 0 && _stricmp(pszForbid, "NULL") != 0)
			::StringSplitInt(pszForbid, info.setForbidTerrain, ',');

		OBJID idKey = id / 10;
		MAP_CASTLEUNITTYPEINFO1::iterator iter = m_mapFurniture.find(idKey);
		if (iter == m_mapFurniture.end())
		{
			VECTOR_CASTLEUNITTYPEINFO1REC* pSet = new VECTOR_CASTLEUNITTYPEINFO1REC;
			pSet->push_back(info);
			m_mapFurniture.insert(MAP_CASTLEUNITTYPEINFO1::value_type(idKey, pSet));
		}
		else
		{
			VECTOR_CASTLEUNITTYPEINFO1REC* pSet = iter->second;
			int i = 0;
			for (VECTOR_CASTLEUNITTYPEINFO1REC::iterator iterInfo = pSet->begin(); iterInfo != pSet->end(); iterInfo++, i++)
			{
				if (id < iterInfo->id)
					break;
			}
			pSet->insert(pSet->begin() + i, info);
		}
	} while (ini.GetNext(it, pSection));
	return true;
}

CastleUnitTypeInfo1* CMyGameDataImp::GetFurniture(OBJID id, int nMode)
{
	MAP_CASTLEUNITTYPEINFO1::iterator it = m_mapFurniture.find(id / 10);
	if (it == m_mapFurniture.end())
		return NULL;
	VECTOR_CASTLEUNITTYPEINFO1REC* pSet = it->second;
	for (int i = 0; (UINT)i < pSet->size(); i++)
	{
		if ((*pSet)[i].id == id)
		{
			switch (nMode)
			{
			case 1:
				i--;
				if (i < 0)
					i = pSet->size() - 1;
				break;
			case 2:
				i = (i + 1) % pSet->size();
				break;
			}
			return &(*pSet)[i];
		}
	}
	return NULL;
}

void CMyGameDataImp::ListFurniture(VECTOR_CASTLEUNITTYPEINFO1& setInfo)
{
	for (MAP_CASTLEUNITTYPEINFO1::iterator it = m_mapFurniture.begin(); it != m_mapFurniture.end(); it++)
	{
		VECTOR_CASTLEUNITTYPEINFO1REC* pSet = it->second;
		for (UINT i = 0; i < pSet->size(); i++)
			setInfo.push_back(&(*pSet)[i]);
	}
}

void CMyGameDataImp::ClearFurniture()
{
	for (MAP_CASTLEUNITTYPEINFO1::iterator it = m_mapFurniture.begin(); it != m_mapFurniture.end(); it++)
		delete it->second;
	m_mapFurniture.clear();
}

BOOL CMyGameDataImp::LoadScene()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/scene.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		OBJID id = atoi(pSection->strName.c_str());
		if (id == 0)
			continue;

		CastleUnitTypeInfo0 info;
		info.id			=id;
		info.dwData04	=ini.GetInt(pSection, "BuildType", 0, false);
		info.nBaseX		=ini.GetInt(pSection, "BaseX", 0, false);
		info.nBaseY		=ini.GetInt(pSection, "BaseY", 0, false);
		info.str10		=ini.GetString(pSection, "Name", false);
		info.str20		=ini.GetString(pSection, "TypeName", false);
		info.strSeason[0]	=ini.GetString(pSection, "Spring", false);
		info.strSeason[1]	=ini.GetString(pSection, "Summer", false);
		info.strSeason[2]	=ini.GetString(pSection, "Autumn", false);
		info.strSeason[3]	=ini.GetString(pSection, "Winter", false);
		const char* pszForbid = ini.GetString(pSection, "ForbidTerrain", false);
		if (strlen(pszForbid) != 0 && _stricmp(pszForbid, "NULL") != 0)
			::StringSplitInt(pszForbid, info.setForbidTerrain, ',');

		OBJID idKey = id / 10;
		MAP_CASTLEUNITTYPEINFO0::iterator iter = m_mapScene.find(idKey);
		if (iter == m_mapScene.end())
		{
			VECTOR_CASTLEUNITTYPEINFO0REC* pSet = new VECTOR_CASTLEUNITTYPEINFO0REC;
			pSet->push_back(info);
			m_mapScene.insert(MAP_CASTLEUNITTYPEINFO0::value_type(idKey, pSet));
		}
		else
		{
			VECTOR_CASTLEUNITTYPEINFO0REC* pSet = iter->second;
			int i = 0;
			for (VECTOR_CASTLEUNITTYPEINFO0REC::iterator iterInfo = pSet->begin(); iterInfo != pSet->end(); iterInfo++, i++)
			{
				if (id < iterInfo->id)
					break;
			}
			pSet->insert(pSet->begin() + i, info);
		}
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearScene()
{
	for (MAP_CASTLEUNITTYPEINFO0::iterator it = m_mapScene.begin(); it != m_mapScene.end(); it++)
		delete it->second;
	m_mapScene.clear();
}

CastleUnitTypeInfo0* CMyGameDataImp::GetScene(OBJID id, int nMode)
{
	MAP_CASTLEUNITTYPEINFO0::iterator it = m_mapScene.find(id / 10);
	if (it == m_mapScene.end())
		return NULL;
	VECTOR_CASTLEUNITTYPEINFO0REC* pSet = it->second;
	for (int i = 0; (UINT)i < pSet->size(); i++)
	{
		if ((*pSet)[i].id == id)
		{
			switch (nMode)
			{
			case 1:
				i--;
				if (i < 0)
					i = pSet->size() - 1;
				break;
			case 2:
				i = (i + 1) % pSet->size();
				break;
			}
			return &(*pSet)[i];
		}
	}
	return NULL;
}

void CMyGameDataImp::ListScene(VECTOR_CASTLEUNITTYPEINFO0& setInfo)
{
	for (MAP_CASTLEUNITTYPEINFO0::iterator it = m_mapScene.begin(); it != m_mapScene.end(); it++)
	{
		VECTOR_CASTLEUNITTYPEINFO0REC* pSet = it->second;
		for (UINT i = 0; i < pSet->size(); i++)
			setInfo.push_back(&(*pSet)[i]);
	}
}

BOOL CMyGameDataImp::LoadBuildingType()
{
	char szFile[] = "ini/BuildingType.dat";
	FILE* fp = fopen(szFile, "rb");
	if (!fp)
	{
		LogMsg("buildingType.dat read error!");
		return false;
	}

	int nAmount = 0;
	fread(&nAmount, 1, 4, fp);
	for (int i = 0; i < nAmount; i++)
	{
		BUILDINGTYPE_FILEINFO info;
		fread(&info, 1, sizeof(BUILDINGTYPE_FILEINFO), fp);

		CastleObjTypeInfo* pInfo = new CastleObjTypeInfo;
		pInfo->id			=info.id;
		pInfo->ucData15		=info.ucData0F;
		pInfo->ucData14		=info.ucData0E;
		pInfo->ucData16		=info.ucData10;
		pInfo->dwPosX		=info.dwPosX;
		pInfo->dwPosY		=info.dwPosY;
		pInfo->dwData0C		=info.ucData0C;
		pInfo->dwData10		=info.ucData0D;
		pInfo->dwData98		=info.dwData294;
		pInfo->dwDataA0		=info.dwData29C;
		pInfo->dwDataA4		=info.dwData2A0;
		pInfo->dwDataA8		=info.dwData2A4;
		pInfo->dwDataAC		=info.dwData2A8;
		pInfo->str38		=info.szText51;
		pInfo->str48		=info.szText71;
		pInfo->str28		=info.szText31;
		pInfo->str18		=info.szText11;
		pInfo->str58[0]		=info.szText91[0];
		pInfo->str58[1]		=info.szText91[1];
		pInfo->str58[2]		=info.szText91[2];
		pInfo->str58[3]		=info.szText91[3];
		pInfo->ucData9C		=info.ucData298;
		pInfo->ucData9D		=info.ucData299;

		int nCount = 0;
		fread(&nCount, 1, 4, fp);
		for (int j = 0; j < nCount; j++)
		{
			int nData = 0;
			fread(&nData, 1, 4, fp);
			pInfo->setData.push_back(nData);
		}

		MAP_CASTLEOBJTYPEINFO::iterator it = m_mapBuildingType.find(info.id);
		if (it != m_mapBuildingType.end())
		{
			delete it->second;
			it->second	=NULL;
		}
		m_mapBuildingType[info.id]	=pInfo;
	}
	fclose(fp);
	return true;
}

void CMyGameDataImp::ClearBuildingType()
{
	for (MAP_CASTLEOBJTYPEINFO::iterator it = m_mapBuildingType.begin(); it != m_mapBuildingType.end(); it++)
	{
		delete it->second;
		it->second	=NULL;
	}
	m_mapBuildingType.clear();
}

CastleObjTypeInfo* CMyGameDataImp::GetBuildingType(OBJID id)
{
	MAP_CASTLEOBJTYPEINFO::iterator it = m_mapBuildingType.find(id);
	if (it == m_mapBuildingType.end())
		return NULL;
	return it->second;
}

void CMyGameDataImp::ListBuildingType(VECTOR_CASTLEOBJTYPEINFO& setInfo)
{
	for (MAP_CASTLEOBJTYPEINFO::iterator it = m_mapBuildingType.begin(); it != m_mapBuildingType.end(); it++)
		setInfo.push_back(it->second);
}

BOOL CMyGameDataImp::LoadTalk()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/Speak.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		OBJID id = atoi(pSection->strName.c_str());
		if (id == 0)
			continue;

		VECTOR_CASTLETALKINFO* pSet = NULL;
		MAP_CASTLETALKINFO::iterator iter = m_mapTalk.find(id);
		if (iter == m_mapTalk.end())
		{
			pSet = new VECTOR_CASTLETALKINFO;
			m_mapTalk.insert(MAP_CASTLETALKINFO::value_type(id, pSet));
		}
		else
			pSet = iter->second;

		for (std::map<std::string, std::string>::iterator iterValue = pSection->mapValue.begin(); iterValue != pSection->mapValue.end(); iterValue++)
		{
			int nIndex = 0;
			int nKey = 0;
			int nOption = 0;
			if (sscanf(iterValue->first.c_str(), "<A%d><B%d>", &nIndex, &nKey) == 2)
			{
				CastleTalkInfo* pInfo = new CastleTalkInfo;
				pInfo->nIndex	=nIndex;
				pInfo->nData04	=nKey;
				pInfo->strText	=iterValue->second;
				pSet->push_back(pInfo);
			}
			else if (sscanf(iterValue->first.c_str(), "<B%d><A%d>", &nKey, &nOption) == 2)
			{
				for (VECTOR_CASTLETALKINFO::iterator iterTalk = pSet->begin(); iterTalk != pSet->end(); iterTalk++)
				{
					CastleTalkInfo* pInfo = *iterTalk;
					if (pInfo->nData04 == nKey)
					{
						CastleTalkOption option;
						option.dwData10	=nOption;
						option.strText	=iterValue->second;
						pInfo->setOption.push_back(option);
						break;
					}
				}
			}
		}
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearTalk()
{
	MAP_CASTLETALKINFO::iterator it;
	for (it = m_mapTalk.begin(); it != m_mapTalk.end(); it++)
	{
		VECTOR_CASTLETALKINFO* pSet = it->second;
		for (VECTOR_CASTLETALKINFO::iterator iterTalk = pSet->begin(); iterTalk != pSet->end(); iterTalk++)
			delete *iterTalk;
		pSet->clear();
	}
	for (it = m_mapTalk.begin(); it != m_mapTalk.end(); it++)
		delete it->second;
	m_mapTalk.clear();
}

CastleTalkInfo* CMyGameDataImp::GetTalk(OBJID id)
{
	return this->GetTalkByIndex(id, 1);
}

CastleTalkInfo* CMyGameDataImp::GetTalkByIndex(OBJID id, int nIndex)
{
	MAP_CASTLETALKINFO::iterator it = m_mapTalk.find(id);
	if (it == m_mapTalk.end())
		return NULL;

	VECTOR_CASTLETALKINFO setTalk;
	VECTOR_CASTLETALKINFO* pSet = it->second;
	for (VECTOR_CASTLETALKINFO::iterator iter = pSet->begin(); iter != pSet->end(); iter++)
	{
		if ((*iter)->nIndex == nIndex)
			setTalk.push_back(*iter);
	}
	if (setTalk.size() == 0)
		return NULL;
	int nPos = ::RandBetween(0, setTalk.size() - 1);
	return setTalk[nPos];
}

BOOL CMyGameDataImp::LoadCastleLevel()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/CastleLevReq.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		int nLevel = 0;
		if (sscanf(pSection->strName.c_str(), "Level%d", &nLevel) != 1)
			continue;

		CastleLevelInfo info;
		info.nLevel			=nLevel;
		info.dwMoney		=ini.GetInt(pSection, "Money", 0, false);
		info.dwEmoney		=ini.GetInt(pSection, "Emoney", 0, false);
		info.dwWoods		=ini.GetInt(pSection, "Woods", 0, false);
		info.dwPopulation	=ini.GetInt(pSection, "Population", 0, false);
		info.dwData14		=ini.GetInt(pSection, "BuildNumEveryday", 0, false);
		m_setCastleLevel.push_back(info);
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearCastleLevel()
{
	m_setCastleLevel.clear();
}

CastleLevelInfo* CMyGameDataImp::GetCastleLevel(int nLevel)
{
	for (UINT i = 0; i < m_setCastleLevel.size(); i++)
	{
		if (m_setCastleLevel[i].nLevel == nLevel)
			return &m_setCastleLevel[i];
	}
	return NULL;
}

BOOL CMyGameDataImp::LoadNpcInfo()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/CastleNpc.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		int nType = 0;
		if (sscanf(pSection->strName.c_str(), "NpcType%d", &nType) != 1)
			continue;

		CastleUnitNameInfo info;
		info.ucType		=ini.GetInt(pSection, "Type", 0, false);
		info.dwLook		=ini.GetInt(pSection, "Lookface", 0, false);
		info.ucRangeX	=ini.GetInt(pSection, "RangeX", 0, false);
		info.ucRangeY	=ini.GetInt(pSection, "RangeY", 0, false);
		info.dwData18	=ini.GetInt(pSection, "NpcFace", 0, false);
		info.dwData1C	=ini.GetInt(pSection, "3dSimpleRole", 0, false);
		info.strName	=ini.GetString(pSection, "Name", false);
		const char* pszForbid = ini.GetString(pSection, "ForbidTerrain", false);
		if (strlen(pszForbid) != 0 && _stricmp(pszForbid, "NULL") != 0)
			::StringSplitInt(pszForbid, info.setForbidTerrain, ',');
		const char* pszSpeak = ini.GetString(pSection, "Speak", false);
		if (strlen(pszSpeak) != 0 && _stricmp(pszSpeak, "NULL") != 0)
			::StringSplitInt(pszSpeak, info.setTalk, ',');

		m_mapNpcInfo[nType]	=info;
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearNpcInfo()
{
	m_mapNpcInfo.clear();
}

CastleUnitNameInfo* CMyGameDataImp::GetNpcInfo(OBJID idType)
{
	MAP_CASTLEUNITNAMEINFO::iterator it = m_mapNpcInfo.find(idType);
	if (it == m_mapNpcInfo.end())
		return NULL;
	return &it->second;
}

BOOL CMyGameDataImp::LoadRealmTip()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/RealmTips.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		char szName[128] = "";
		if (sscanf(pSection->strName.c_str(), "%s", szName) != 1)
			continue;

		RealmTypeInfo* pInfo = new RealmTypeInfo;
		pInfo->strSection	=szName;
		pInfo->i64Flag		=atoi(ini.GetString(pSection, "Flag", true));
		pInfo->nPriority	=ini.GetInt(pSection, "PriorityLevel", 1, false);
		pInfo->nType		=ini.GetInt(pSection, "Type", 1, false);
		pInfo->strTitle		=ini.GetString(pSection, "Num", false);
		std::string strNote = ini.GetString(pSection, "Note", true);
		pInfo->setDesc.push_back(strNote);
		pInfo->strName		=ini.GetString(pSection, "Name", true);
		m_setRealmTip.push_back(pInfo);
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearRealmTip()
{
	for (VECTOR_REALMTYPEINFO::iterator it = m_setRealmTip.begin(); it != m_setRealmTip.end(); it++)
		delete *it;
	m_setRealmTip.clear();
}

RealmTypeInfo* CMyGameDataImp::GetRealmTipByIndex(int nIndex)
{
	if (nIndex < 0 || (UINT)nIndex >= m_setRealmTip.size())
		return NULL;
	return m_setRealmTip[nIndex];
}

RealmTypeInfo* CMyGameDataImp::GetRealmTip(__int64 i64Flag)
{
	for (VECTOR_REALMTYPEINFO::iterator it = m_setRealmTip.begin(); it != m_setRealmTip.end(); it++)
	{
		if ((*it)->i64Flag == i64Flag)
			return *it;
	}
	return NULL;
}

int CMyGameDataImp::GetRealmTipAmount()
{
	return m_setRealmTip.size();
}

BOOL CMyGameDataImp::LoadMagicField()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/MagicField.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		RealmRecord info;
		if (sscanf(pSection->strName.c_str(), "%d", &info.idType) != 1)
			continue;
		info.id			=ini.GetInt(pSection, "SkillID", 1, false);
		info.dwLook		=ini.GetInt(pSection, "LookFace", 0, false);
		info.dwData0C	=ini.GetInt(pSection, "Power", 0, false);
		info.dwData14	=ini.GetInt(pSection, "WholeMap", 1, false);
		info.nKind		=ini.GetInt(pSection, "Target", 0, false);
		m_setMagicField.push_back(info);
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearMagicField()
{
	m_setMagicField.clear();
}

RealmRecord* CMyGameDataImp::GetMagicFieldByType(OBJID idType)
{
	for (VECTOR_REALMRECORD::iterator it = m_setMagicField.begin(); it != m_setMagicField.end(); it++)
	{
		if (it->idType == idType)
			return &(*it);
	}
	return NULL;
}

RealmRecord* CMyGameDataImp::GetMagicField(OBJID id)
{
	for (VECTOR_REALMRECORD::iterator it = m_setMagicField.begin(); it != m_setMagicField.end(); it++)
	{
		if (it->id == id)
			return &(*it);
	}
	return NULL;
}

BOOL CMyGameDataImp::LoadToDoList()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/ToDoList.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		DWORD id = atoi(pSection->strName.c_str());
		if (id == 0)
			continue;

		InstructInfo* pInfo = new (std::nothrow) InstructInfo;
		if (!pInfo)
			return false;
		pInfo->dwData00	=id;
		pInfo->dwData04	=ini.GetInt(pSection, "Type", 0, true);

		std::string strValue;
		int nFirst = 0, nSecond = 0;
		strValue	=ini.GetString(pSection, "HeroLevReq", true);
		if (sscanf(strValue.c_str(), "%d, %d", &nFirst, &nSecond) == 2)
		{
			pInfo->usMinLev	=nFirst;
			pInfo->usMaxLev	=nSecond;
		}
		else
			this->ReportReadError(s_szIniFile, pSection->strName.c_str(), "HeroLevReq");
		pInfo->ucData0C	=ini.GetInt(pSection, "GodBlessReq", 0, true);
		strValue	=ini.GetString(pSection, "VipLevReq", true);
		if (sscanf(strValue.c_str(), "%d, %d", &nFirst, &nSecond) == 2)
		{
			pInfo->ucMinVip	=nFirst;
			pInfo->ucMaxVip	=nSecond;
		}
		else
			this->ReportReadError(s_szIniFile, pSection->strName.c_str(), "VipLevReq");
		strValue	=ini.GetString(pSection, "SynRankReq", true);
		if (sscanf(strValue.c_str(), "%d, %d", &nFirst, &nSecond) == 2)
		{
			pInfo->usMinSynRank	=nFirst;
			pInfo->usMaxSynRank	=nSecond;
		}
		else
			this->ReportReadError(s_szIniFile, pSection->strName.c_str(), "SynRankReq");
		pInfo->ucData0F			=ini.GetInt(pSection, "IsOccupyMapSynMember", 0, true);
		pInfo->ucData10			=ini.GetInt(pSection, "IsOccupyMapFamilyMember", 0, true);
		pInfo->ucBtnActionType	=ini.GetInt(pSection, "BtnActionType", 0, true);
		strValue	=ini.GetString(pSection, "FamilyRankReq", true);
		if (sscanf(strValue.c_str(), "%d, %d", &nFirst, &nSecond) == 2)
		{
			pInfo->usMinData16	=nFirst;
			pInfo->usMaxData18	=nSecond;
		}
		else
			this->ReportReadError(s_szIniFile, pSection->strName.c_str(), "FamilyRankReq");
		strValue	=ini.GetString(pSection, "NoblesseReq", true);
		if (sscanf(strValue.c_str(), "%d, %d", &nFirst, &nSecond) == 2)
		{
			pInfo->ucMaxTitle	=nFirst;
			pInfo->ucMinTitle	=nSecond;
		}
		else
			this->ReportReadError(s_szIniFile, pSection->strName.c_str(), "NoblesseReq");
		pInfo->ucKey			=ini.GetInt(pSection, "DeciamlFinish", 0, true);
		pInfo->ucSex			=ini.GetInt(pSection, "Sex", 0, true);
		pInfo->ucProfession		=ini.GetInt(pSection, "Professional", 0, true);
		pInfo->strBtnTitle		=ini.GetString(pSection, "BtnTitle", true);
		pInfo->usDlgID			=ini.GetInt(pSection, "DlgID", 0, true);
		pInfo->strTrue			=ini.GetString(pSection, "True", true);
		pInfo->strFalse			=ini.GetString(pSection, "False", true);
		pInfo->strDesc			=ini.GetString(pSection, "Desc", true);
		pInfo->strAutoRunTitle	=ini.GetString(pSection, "AutoRunTitle", true);
		pInfo->dwFlag	=0;

		MAP_INSTRUCTINFO::iterator iter = m_mapToDoList.find(pInfo->dwData04);
		if (iter != m_mapToDoList.end())
			iter->second.push_back(pInfo);
		else
		{
			VEC_INSTRUCTINFO setInfo;
			setInfo.push_back(pInfo);
			m_mapToDoList.insert(MAP_INSTRUCTINFO::value_type(pInfo->dwData04, setInfo));
		}
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearToDoList()
{
	for (MAP_INSTRUCTINFO::iterator it = m_mapToDoList.begin(); it != m_mapToDoList.end(); it++)
	{
		for (VEC_INSTRUCTINFO::iterator iter = it->second.begin(); iter != it->second.end(); iter++)
			delete *iter;
		it->second.clear();
	}
	m_mapToDoList.clear();
}

VEC_INSTRUCTINFO* CMyGameDataImp::GetToDoList(DWORD dwType)
{
	MAP_INSTRUCTINFO::iterator it = m_mapToDoList.find(dwType);
	if (it == m_mapToDoList.end())
		return NULL;
	return &it->second;
}

BOOL CMyGameDataImp::LoadItemCategory()
{
	char szFile[] = "ini/ItemCategory.dat";
	FILE* fp = fopen(szFile, "rb");
	if (!fp)
	{
		LogMsg("ItemCategory.dat read error!");
		return false;
	}

	int nAmount = 0;
	fread(&nAmount, 1, 4, fp);
	for (int i = 0; i < nAmount; i++)
	{
		char szName[256] = "";
		fread(szName, 1, 0x64, fp);
		int nCount = 0;
		fread(&nCount, 1, 4, fp);
		for (int j = 0; j < nCount; j++)
		{
			ITEMCATEGORY_RANGE range;
			fread(&range, 1, sizeof(ITEMCATEGORY_RANGE), fp);
			std::string strName = szName;
			m_mapItemCategory.insert(MAP_ITEMCATEGORY::value_type(strName, VECTOR_ITEMCATEGORY_RANGE())).first->second.push_back(range);
		}
	}
	fclose(fp);
	return true;
}

BOOL CMyGameDataImp::IsItemTypeOfClass(const char* pszClass, OBJID idType)
{
	MAP_ITEMCATEGORY::iterator it = m_mapItemCategory.find(pszClass);
	if (it == m_mapItemCategory.end())
		return false;
	for (VECTOR_ITEMCATEGORY_RANGE::iterator iter = it->second.begin(); iter != it->second.end(); iter++)
	{
		if (idType >= iter->dwMin && idType <= iter->dwMax)
			return true;
	}
	return false;
}

void CMyGameDataImp::ListItemTypeOfClass(const char* pszClass, std::vector<OBJID>& setType)
{
	MAP_ITEMCATEGORY::iterator it = m_mapItemCategory.find(pszClass);
	if (it == m_mapItemCategory.end())
		return;
	for (VECTOR_ITEMCATEGORY_RANGE::iterator iter = it->second.begin(); iter != it->second.end(); iter++)
	{
		for (OBJID idType = iter->dwMin; idType <= iter->dwMax; idType++)
			setType.push_back(idType);
	}
}

void CMyGameDataImp::ReportReadError(std::string strFile, std::string strSection, std::string strKey)
{
	LogMsg("File \"%s\" Read Error on Group \"%s\" Session \"%s\"", strFile.c_str(), strSection.c_str(), strKey.c_str());
}

BOOL CMyGameDataImp::LoadSynWarTutorial()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/SynWarTutorial.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		if ((DWORD)atoi(pSection->strName.c_str()) == 0)
			continue;

		SYNWARTUTORIAL_INFO info;
		info.strTitle	=ini.GetString(pSection, "Title", false);
		std::string strDesc;
		strDesc	=ini.GetString(pSection, "Desc", false);
		std::stringstream ss(strDesc);
		std::string strLine;
		while (std::getline(ss, strLine, '|'))
			info.setDesc.push_back(strLine);
		m_setSynWarTutorial.push_back(info);
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearSynWarTutorial()
{
	m_setSynWarTutorial.clear();
}

int CMyGameDataImp::GetSynWarTutorialAmount()
{
	return m_setSynWarTutorial.size();
}

SYNWARTUTORIAL_INFO* CMyGameDataImp::GetSynWarTutorialByIndex(int nIndex)
{
	if (nIndex < 0 || (UINT)nIndex >= m_setSynWarTutorial.size())
		return NULL;
	return &m_setSynWarTutorial[nIndex];
}

BOOL CMyGameDataImp::LoadTutorType()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/TutorType.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		if ((DWORD)atoi(pSection->strName.c_str()) == 0)
			continue;

		TUTORTYPE_INFO* pInfo = new (std::nothrow) TUTORTYPE_INFO;
		if (!pInfo)
			return false;
		pInfo->usTutorLev		=ini.GetInt(pSection, "TutorLev", 0, true);
		pInfo->ucStudentNum		=ini.GetInt(pSection, "StudentNum", 0, true);
		pInfo->ucBattleShare	=ini.GetInt(pSection, "BattleShare", 0, true);
		pInfo->ucFetchFactor	=ini.GetInt(pSection, "FetchFactor", 0, true);
		pInfo->usExpNeed		=ini.GetInt(pSection, "ExpNeed", 0, true);
		pInfo->ucLevNeed		=ini.GetInt(pSection, "LevNeed", 0, true);
		m_setTutorType.push_back(pInfo);
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearTutorType()
{
	for (VECTOR_TUTORTYPE::iterator it = m_setTutorType.begin(); it != m_setTutorType.end(); it++)
		delete *it;
	m_setTutorType.clear();
}

TUTORTYPE_INFO* CMyGameDataImp::GetTutorType(int nTutorLev)
{
	for (VECTOR_TUTORTYPE::iterator it = m_setTutorType.begin(); it != m_setTutorType.end(); it++)
	{
		if ((*it)->usTutorLev == (unsigned short)nTutorLev)
			return *it;
	}
	return NULL;
}

int CMyGameDataImp::GetTutorTypeAmount()
{
	return m_setTutorType.size();
}

BOOL CMyGameDataImp::LoadTodolistHelp()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/TodolistHelp.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		TODOLISTHELP_INFO* pInfo = new (std::nothrow) TODOLISTHELP_INFO;
		if (!pInfo)
			return false;

		std::string strValue;
		int nFirst = 0, nSecond = 0;
		strValue	=ini.GetString(pSection, "LevReq", true);
		if (sscanf(strValue.c_str(), "%d, %d", &nFirst, &nSecond) == 2)
		{
			pInfo->ucMinLev	=nFirst;
			pInfo->ucMaxLev	=nSecond;
		}
		else
			this->ReportReadError(s_szIniFile, pSection->strName.c_str(), "LevReq");
		pInfo->ucGodBless	=ini.GetInt(pSection, "GodBlessReq", 0, true);
		strValue	=ini.GetString(pSection, "VipLevReq", true);
		if (sscanf(strValue.c_str(), "%d, %d", &nFirst, &nSecond) == 2)
		{
			pInfo->ucMinVip	=nFirst;
			pInfo->ucMaxVip	=nSecond;
		}
		else
			this->ReportReadError(s_szIniFile, pSection->strName.c_str(), "VipLevReq");
		pInfo->ucProfession	=ini.GetInt(pSection, "Professional", 0, true);
		pInfo->ucAmount		=ini.GetInt(pSection, "Amount", 0, true);
		for (int i = 0; i < pInfo->ucAmount; )
		{
			char szKey[256] = "";
			i++;
			sprintf(szKey, "Line%d", i);
			std::string strLine;
			strLine.assign(ini.GetString(pSection, szKey, true));
			pInfo->setLine.push_back(strLine);
		}
		m_setTodolistHelp.push_back(pInfo);
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearTodolistHelp()
{
	for (VECTOR_TODOLISTHELP::iterator it = m_setTodolistHelp.begin(); it != m_setTodolistHelp.end(); it++)
		delete *it;
	m_setTodolistHelp.clear();
}

bool CMyGameDataImp::GetTodolistHelp(VECTOR_MYGAMEDATA_STRING& setLine)
{
	if (m_setTodolistHelp.size() == 0)
		return false;
	setLine.erase(setLine.begin(), setLine.end());

	for (UINT i = 1; i < m_setTodolistHelp.size(); i++)
	{
		TODOLISTHELP_INFO* pInfo = m_setTodolistHelp[i];
		bool bOk = true;
		if (!pInfo)
			continue;
		if (pInfo->ucMinLev != 0)
			bOk = (g_objHero.GetLev() >= pInfo->ucMinLev);
		if (pInfo->ucMaxLev != 0)
			bOk &= (g_objHero.GetLev() <= pInfo->ucMaxLev);
		if (pInfo->ucGodBless != 0)
			bOk &= (g_objHero.GetData11D8() != 0);
		if (pInfo->ucMinVip != 0)
		{
			int nVip	=(int)g_objHero.GetData6298()->GetData();
			bOk &= (nVip >= (int)pInfo->ucMinVip);
		}
		if (pInfo->ucMaxVip != 0)
		{
			int nVip	=(int)g_objHero.GetData6298()->GetData();
			bOk &= (nVip <= (int)pInfo->ucMaxVip);
		}
		if (pInfo->ucProfession != 0)
			bOk &= (g_objHero.GetProfession() == (DWORD)pInfo->ucProfession);
		if (!bOk)
			continue;
		for (VECTOR_MYGAMEDATA_STRING::iterator it = pInfo->setLine.begin(); it != pInfo->setLine.end(); it++)
			setLine.push_back(*it);
	}

	if (m_setTodolistHelp.size() == 0)
		return false;
	TODOLISTHELP_INFO* pFirst = m_setTodolistHelp[0];
	if (!pFirst)
		return false;
	for (VECTOR_MYGAMEDATA_STRING::iterator it = pFirst->setLine.begin(); it != pFirst->setLine.end(); it++)
		setLine.push_back(*it);
	return true;
}

BOOL CMyGameDataImp::LoadEudConsultantTutorial()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/EudConsultantTutorial.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		int id = atoi(pSection->strName.c_str());
		if (id <= 0)
			continue;

		VECTOR_MYGAMEDATA_STRING setLine;
		int nAmount = ini.GetInt(pSection, "LineAmount", 0, false);
		for (int i = 1; i <= nAmount; i++)
		{
			char szKey[256] = "";
			sprintf(szKey, "Line%d", i);
			std::string strLine;
			strLine	=ini.GetString(pSection, szKey, false);
			setLine.push_back(strLine);
		}
		m_mapEudConsultantTutorial.insert(MAP_MYGAMEDATA_STRINGS::value_type(id, VECTOR_MYGAMEDATA_STRING())).first->second = setLine;
	} while (ini.GetNext(it, pSection));
	return true;
}

BOOL CMyGameDataImp::GetEudConsultantTutorial(int idType, VECTOR_MYGAMEDATA_STRING& setLine)
{
	MAP_MYGAMEDATA_STRINGS::iterator it = m_mapEudConsultantTutorial.find(idType);
	if (it == m_mapEudConsultantTutorial.end())
		return false;
	setLine	=it->second;
	return true;
}

BOOL CMyGameDataImp::LoadOfficialType()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/OfficialType.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		int id = atoi(pSection->strName.c_str());
		if (id <= 0)
			continue;

		COUNSELLOR_DATA info;
		info.nType		=id;
		info.nReqLev	=ini.GetInt(pSection, "ReqLev", 0, true);
		info.nData8		=ini.GetInt(pSection, "Data0", 0, true);
		info.nData0C	=ini.GetInt(pSection, "Data1", 0, true);
		info.nData10	=ini.GetInt(pSection, "Data2", 0, true);
		info.nData14	=ini.GetInt(pSection, "Data3", 0, true);

		MAP_COUNSELLOR_DATA::iterator iter = m_mapOfficialType.find(id);
		if (iter != m_mapOfficialType.end())
		{
			VECTOR_COUNSELLOR_DATA& setInfo = m_mapOfficialType.insert(MAP_COUNSELLOR_DATA::value_type(id, VECTOR_COUNSELLOR_DATA())).first->second;
			UINT i = 0;
			for (; i < setInfo.size(); i++)
			{
				if (info.nReqLev < setInfo[i].nReqLev)
					break;
			}
			setInfo.insert(setInfo.begin() + i, info);
		}
		else
		{
			VECTOR_COUNSELLOR_DATA setInfo;
			setInfo.push_back(info);
			m_mapOfficialType.insert(MAP_COUNSELLOR_DATA::value_type(id, VECTOR_COUNSELLOR_DATA())).first->second = setInfo;
		}
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearOfficialType()
{
	m_mapOfficialType.clear();
}

COUNSELLOR_DATA* CMyGameDataImp::GetOfficialType(int nType, int nLevel, int* pIsLast)
{
	MAP_COUNSELLOR_DATA::iterator it = m_mapOfficialType.find(nType);
	if (it == m_mapOfficialType.end() || m_mapOfficialType.size() == 0)
		return NULL;
	VECTOR_COUNSELLOR_DATA& setInfo = m_mapOfficialType[nType];
	for (int i = (int)setInfo.size() - 1; i >= 0; i--)
	{
		if (nLevel >= setInfo[i].nReqLev)
		{
			if (pIsLast)
				*pIsLast = (i == (int)setInfo.size() - 1);
			return &setInfo[i];
		}
	}
	return setInfo.empty() ? NULL : &setInfo[0];
}

static char	s_szOfficialTypeName[64];
const char* CMyGameDataImp::GetOfficialTypeName(int nStar, DWORD dwData, unsigned char ucData)
{
	if (dwData % 10 == 0 && ucData == 0)
	{
		strncpy(s_szOfficialTypeName, GameDataSetQuery()->GetStr(140001), 0x3F);
		return s_szOfficialTypeName;
	}
	if (nStar >= 100)
	{
		_snprintf(s_szOfficialTypeName, 0x3F, GameDataSetQuery()->GetStr(120107), nStar / 100);
		return s_szOfficialTypeName;
	}
	return (const char*)RoleDataQuery()->GetGradeInfo(nStar);
}

BOOL CMyGameDataImp::LoadDepotNpc()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/DepotNpc.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		int id = atoi(pSection->strName.c_str());
		if (id <= 0)
			continue;
		m_mapDepotNpc.insert(MAP_DEPOTNPC::value_type(id, std::string())).first->second = ini.GetString(pSection, "Name", true);
	} while (ini.GetNext(it, pSection));
	return true;
}

const char* CMyGameDataImp::GetDepotNpcName(OBJID idNpc)
{
	MAP_DEPOTNPC::iterator it = m_mapDepotNpc.find(idNpc);
	if (it == m_mapDepotNpc.end())
		return "";
	return m_mapDepotNpc[idNpc].c_str();
}

BOOL CMyGameDataImp::LoadPortal()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/Portal.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		PORTAL_INFO* pInfo = new (std::nothrow) PORTAL_INFO;
		if (!pInfo)
			return false;

		int nId = ini.GetInt(pSection, "ID", 0, true);
		if (nId > 0)
			pInfo->id	=nId;
		else
			this->ReportReadError(s_szIniFile, pSection->strName.c_str(), "ID");

		for (int i = 0; i < 3; i++)
		{
			char szKey[256] = "";
			sprintf(szKey, "RequireType%d", i);
			int nType = ini.GetInt(pSection, szKey, -1, true);
			if (nType < 0)
			{
				this->ReportReadError(s_szIniFile, pSection->strName.c_str(), szKey);
				continue;
			}
			pInfo->nRequireType[i]	=nType;
			char szRequire[256] = "";
			sprintf(szRequire, "Require%d", i);
			pInfo->strRequire[i]	=ini.GetString(pSection, szRequire, true);
		}
		m_mapPortal.insert(MAP_PORTAL::value_type(pInfo->id, (PORTAL_INFO*)NULL)).first->second = pInfo;
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearPortal()
{
	for (MAP_PORTAL::iterator it = m_mapPortal.begin(); it != m_mapPortal.end(); it++)
		delete it->second;
	m_mapPortal.clear();
}

PORTAL_INFO* CMyGameDataImp::GetPortal(int id)
{
	MAP_PORTAL::iterator it = m_mapPortal.find(id);
	if (it == m_mapPortal.end())
		return NULL;
	return m_mapPortal.insert(MAP_PORTAL::value_type(id, (PORTAL_INFO*)NULL)).first->second;
}

void CMyGameDataImp::SetData114(DWORD dwData0, DWORD dwData1, DWORD dwData2, DWORD dwData3)
{
	m_dwData114[0]	=dwData0;
	m_dwData114[1]	=dwData1;
	m_dwData114[2]	=dwData2;
	m_dwData114[3]	=dwData3;
}

DWORD* CMyGameDataImp::GetData114()
{
	return m_dwData114;
}

BOOL CMyGameDataImp::LoadBattleTutorial()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/BattleTutorial.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		int id = atoi(pSection->strName.c_str());
		if (id < 0)
			continue;

		int nType = ini.GetInt(pSection, "Type", 0, false);
		DEQUE_MYGAMEDATA_STRING setLine;
		int nAmount = ini.GetInt(pSection, "LineAmount", 0, false);
		for (int i = 1; i <= nAmount; i++)
		{
			char szKey[256] = "";
			sprintf(szKey, "Line%d", i);
			std::string strLine;
			strLine	=ini.GetString(pSection, szKey, false);
			setLine.push_back(strLine);
		}
		m_mapBattleTutorial.insert(MAP_BATTLETUTORIAL::value_type(id, BATTLETUTORIAL_INFO(nType, setLine)));
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearBattleTutorial()
{
	m_mapBattleTutorial.clear();
}

BOOL CMyGameDataImp::GetBattleTutorial(int id, DEQUE_MYGAMEDATA_STRING& setLine, int nType)
{
	if (nType == 0)
		nType = 1;
	std::pair<MAP_BATTLETUTORIAL::iterator, MAP_BATTLETUTORIAL::iterator> range = m_mapBattleTutorial.equal_range(id);
	for (MAP_BATTLETUTORIAL::iterator it = range.first; it != range.second; it++)
	{
		if (it->second.first == nType)
		{
			setLine	=it->second.second;
			return true;
		}
	}
	return false;
}

BOOL CMyGameDataImp::LoadSponsor()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/Sponsor.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		int id = atoi(pSection->strName.c_str());
		if (id < 1)
			continue;

		SPONSOR_INFO* pStCompetitionAd = new (std::nothrow) SPONSOR_INFO;
		MYASSERT(pStCompetitionAd);
		pStCompetitionAd->usId		=id;
		pStCompetitionAd->ucType	=ini.GetInt(pSection, "Type", 0, false);
		pStCompetitionAd->ucMod		=ini.GetInt(pSection, "Mod", 0, false);
		const char* pszSpan = ini.GetString(pSection, "ShowTimeSpan", false);
		if (pszSpan && strlen(pszSpan) != 0
				&& sscanf(pszSpan, "%d-%d", &pStCompetitionAd->dwBegin, &pStCompetitionAd->dwEnd) == 2)
		{
			pStCompetitionAd->strFlash	=ini.GetString(pSection, "Flash", false);
			pStCompetitionAd->strIC		=ini.GetString(pSection, "IC", false);
			m_setSponsor.push_back(pStCompetitionAd);
		}
		else
			delete pStCompetitionAd;
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearSponsor()
{
	for (DEQUE_SPONSOR::iterator it = m_setSponsor.begin(); it != m_setSponsor.end(); it++)
		delete *it;
	m_setSponsor.clear();
}

void CMyGameDataImp::GetSponsor(SPONSOR_INFO** ppInfo, DEQUE_SPONSOR& setFirst, DEQUE_SPONSOR& setSecond)
{
	SPONSOR_FILTER filter;
	filter.nMode	=0;
	DEQUE_SPONSOR::iterator it = std::find_if(m_setSponsor.begin(), m_setSponsor.end(), filter);
	if (it != m_setSponsor.end())
	{
		*ppInfo	=*it;
		return;
	}

	setFirst.erase(setFirst.begin(), setFirst.end());
	setSecond.erase(setSecond.begin(), setSecond.end());
	filter.nMode	=1;
	for (it = m_setSponsor.begin(); it != m_setSponsor.end(); it++)
	{
		if (!filter(*it))
			setFirst.push_back(*it);
	}
	filter.nMode	=2;
	for (it = m_setSponsor.begin(); it != m_setSponsor.end(); it++)
	{
		if (!filter(*it))
			setSecond.push_back(*it);
	}
}

bool SPONSOR_FILTER::IsOutOfTime(const SPONSOR_INFO* pInfo) const
{
	if (!pInfo)
		return true;
	if (pInfo->dwBegin == 0 && pInfo->dwEnd == 0)
		return false;
	time_t tNow = time(NULL);
	struct tm* pTime = localtime(&tNow);
	DWORD dwToday = (pTime->tm_year * 100 + pTime->tm_mon + 190001) * 100 + pTime->tm_mday;
	if (dwToday < pInfo->dwBegin || dwToday > pInfo->dwEnd)
		return true;
	return false;
}

bool SPONSOR_FILTER::operator()(const SPONSOR_INFO* pInfo) const
{
	if (nMode == 0)
	{
		if (!pInfo)
			return false;
		if ((pInfo->dwBegin != 0 || pInfo->dwEnd != 0) && this->IsOutOfTime(pInfo))
			return false;
		return (pInfo->ucMod == 1);
	}
	if (nMode != 1 && nMode != 2)
		return false;
	if (!pInfo)
		return true;
	if ((pInfo->dwBegin != 0 || pInfo->dwEnd != 0) && this->IsOutOfTime(pInfo))
		return true;
	if (pInfo->ucMod == 1)
		return true;
	if (nMode == 1)
		return (pInfo->ucType != 1);
	return (pInfo->ucType != 0);
}

BOOL CMyGameDataImp::LoadMiscType()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/MiscType.ini", ini))
		return false;

	m_setMiscType.clear();
	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		int nAmount = ini.GetInt(pSection, "Amount", 0, false);
		for (int i = 1; i <= nAmount; i++)
		{
			char szKey[256] = "";
			sprintf(szKey, "%d", i);
			MISCTYPE_INFO info;
			info.nIndex	=i;
			info.nValue	=ini.GetInt(pSection, szKey, 0, false);
			m_setMiscType.push_back(info);
		}
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearMiscType()
{
	m_setMiscType.clear();
}

int CMyGameDataImp::GetMiscType(int nIndex)
{
	for (UINT i = 0; i < m_setMiscType.size(); i++)
	{
		if (m_setMiscType[i].nIndex == nIndex)
			return m_setMiscType[i].nValue;
	}
	return 0;
}

CARDSHOW_INFO* CMyGameDataImp::GetCardShow(OBJID id)
{
	for (VECTOR_CARDSHOW::iterator it = m_setCardShow.begin(); it != m_setCardShow.end(); it++)
	{
		if ((*it)->id == id)
			return *it;
	}
	return NULL;
}

BOOL CMyGameDataImp::LoadCardShow()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/CardShow.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		int id = atoi(pSection->strName.c_str());
		if (id < 0)
			continue;

		CARDSHOW_INFO* pInfo = new (std::nothrow) CARDSHOW_INFO;
		if (!pInfo)
			continue;
		pInfo->i64Mask	=0;
		pInfo->nPosX	=0;
		pInfo->nPosY	=0;
		pInfo->nPosX2	=0;
		pInfo->nPosY2	=0;
		pInfo->id		=id;
		pInfo->nType	=ini.GetInt(pSection, "Type", 0, true);

		const char* pszPos = ini.GetString(pSection, "StrPos", true);
		if (pszPos && strlen(pszPos) != 0)
			CardShowReadPos(pszPos, pInfo);
		const char* pszMask = ini.GetString(pSection, "Mask", true);
		if (pszMask && strlen(pszMask) != 0)
			pInfo->i64Mask	=::HexToInt64(pszMask);
		pInfo->strName		=ini.GetString(pSection, "Name", true);
		pInfo->strEffect1	=ini.GetString(pSection, "ShowEffect01", true);
		pInfo->strEffect2	=ini.GetString(pSection, "ShowEffect02", true);
		pInfo->strAni		=ini.GetString(pSection, "Ani", true);
		pInfo->strText		=ini.GetString(pSection, "Text", true);
		m_setCardShow.push_back(pInfo);
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearCardShow()
{
	for (VECTOR_CARDSHOW::iterator it = m_setCardShow.begin(); it != m_setCardShow.end(); it++)
		delete *it;
	m_setCardShow.clear();
}

OBJID CMyGameDataImp::GetCardShowIdByMask(__int64 i64Mask)
{
	for (VECTOR_CARDSHOW::iterator it = m_setCardShow.begin(); it != m_setCardShow.end(); it++)
	{
		if (*it && (*it)->i64Mask == i64Mask)
			return (*it)->id;
	}
	return 0;
}

OBJID CMyGameDataImp::GetCardShowIdByName(const char* pszName)
{
	if (!pszName || strlen(pszName) == 0)
		return 0;
	for (VECTOR_CARDSHOW::iterator it = m_setCardShow.begin(); it != m_setCardShow.end(); it++)
	{
		if (*it && _stricmp((*it)->strName.c_str(), pszName) == 0)
			return (*it)->id;
	}
	return 0;
}

BOOL CMyGameDataImp::LoadAlchemy()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/Alchemy.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		int id = atoi(pSection->strName.c_str());
		if (id < 0)
			continue;

		ALCHEMY_INFO* pInfo = new (std::nothrow) ALCHEMY_INFO;
		if (!pInfo)
			continue;
		pInfo->nTotalAmount	=ini.GetInt(pSection, "TotalAmount", 0, true);
		pInfo->nLevelAdd	=ini.GetInt(pSection, "nLevelAdd", 0, true);
		char szKey[256] = "";
		int i = 0;
		sprintf(szKey, "Type%d", i);
		int nValue = ini.GetInt(pSection, szKey, 0, false);
		while (nValue != 0)
		{
			ALCHEMY_ENTRY entry;
			entry.nKind	=nValue / 1000;
			entry.nType	=nValue % 1000;
			sprintf(szKey, "Type%d_Amount", i);
			entry.nAmount	=ini.GetInt(pSection, szKey, 0, true);
			pInfo->setType.push_back(entry);
			i++;
			sprintf(szKey, "Type%d", i);
			nValue = ini.GetInt(pSection, szKey, 0, false);
		}
		m_mapAlchemy.insert(MAP_ALCHEMY::value_type(id, (ALCHEMY_INFO*)NULL)).first->second = pInfo;
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearAlchemy()
{
	for (MAP_ALCHEMY::iterator it = m_mapAlchemy.begin(); it != m_mapAlchemy.end(); it++)
	{
		delete it->second;
		it->second	=NULL;
	}
	m_mapAlchemy.clear();
}

ALCHEMY_INFO* CMyGameDataImp::GetAlchemy(int nLevel)
{
	for (MAP_ALCHEMY::reverse_iterator it = m_mapAlchemy.rbegin(); it != m_mapAlchemy.rend(); it++)
	{
		if (nLevel >= it->first)
			return it->second;
	}
	return NULL;
}

BOOL CMyGameDataImp::LoadBattleEffect()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/BattleEffect.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		int id = atoi(pSection->strName.c_str());
		if (id < 0)
			continue;
		m_mapBattleEffect.insert(MAP_BATTLEEFFECT::value_type(id, std::string())).first->second = ini.GetString(pSection, "BattleBg", true);
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearBattleEffect()
{
	m_mapBattleEffect.clear();
}

const char* CMyGameDataImp::GetBattleEffect(int nValue)
{
	for (MAP_BATTLEEFFECT::iterator it = m_mapBattleEffect.begin(); it != m_mapBattleEffect.end(); it++)
	{
		if (nValue <= it->first)
			return it->second.c_str();
	}
	return "";
}

BOOL CMyGameDataImp::LoadGameDate()
{
	CMyGameDataIni ini;
	if (!this->ReadIniFile("ini/GameDate.ini", ini))
		return false;

	MYGAMEDATA_SECTION* pSection;
	VECTOR_MYGAMEDATA_SECTION::iterator it = ini.GetFirst(pSection);
	if (it == ini.m_setSection.end())
		return true;
	do
	{
		MYGAMEDATA_SECTION* pInfo = new (std::nothrow) MYGAMEDATA_SECTION;
		if (!pInfo)
			continue;
		pInfo->strName	=pSection->strName;
		pInfo->mapValue	=pSection->mapValue;
		m_setGameDate.push_back(pInfo);
	} while (ini.GetNext(it, pSection));
	return true;
}

void CMyGameDataImp::ClearGameDate()
{
	for (VECTOR_MYGAMEDATA_SECTION::iterator it = m_setGameDate.begin(); it != m_setGameDate.end(); it++)
	{
		if (*it)
			delete *it;
		*it	=NULL;
	}
	m_setGameDate.clear();
}

std::string CMyGameDataImp::GetMonthName(USHORT usMonth)
{
	for (VECTOR_MYGAMEDATA_SECTION::iterator it = m_setGameDate.begin(); it != m_setGameDate.end(); it++)
	{
		std::string strName	=(*it)->strName;
		if (strcmp("month", strName.c_str()) == 0)
		{
			char szKey[128]	="";
			sprintf(szKey, "%02d", usMonth);
			return (*it)->mapValue[szKey];
		}
	}
	return "";
}

std::string CMyGameDataImp::GetDayName(USHORT usDay)
{
	for (VECTOR_MYGAMEDATA_SECTION::iterator it = m_setGameDate.begin(); it != m_setGameDate.end(); it++)
	{
		std::string strName	=(*it)->strName;
		if (strcmp("day", strName.c_str()) == 0)
		{
			char szKey[128]	="";
			sprintf(szKey, "%02d", usDay);
			return (*it)->mapValue[szKey];
		}
	}
	return "";
}

std::string CMyGameDataImp::GetFestivalName(USHORT usKey)
{
	for (VECTOR_MYGAMEDATA_SECTION::iterator it = m_setGameDate.begin(); it != m_setGameDate.end(); it++)
	{
		std::string strName	=(*it)->strName;
		if (strcmp("festival", strName.c_str()) == 0)
		{
			char szKey[128]	="";
			sprintf(szKey, "%04d", usKey);
			return (*it)->mapValue[szKey];
		}
	}
	return "";
}

std::string CMyGameDataImp::GetLunarDate(USHORT usYear, USHORT usMonth, USHORT usDay, USHORT usKey)
{
	std::string strMonth	=this->GetMonthName(usMonth);
	std::string strDay		=this->GetDayName(usDay);
	char szText[256]	="";
	if (usKey == 0)
		sprintf(szText, GameDataSetQuery()->GetStr(161588), usYear, strMonth.c_str(), strDay.c_str());
	else
	{
		std::string strFestival	=this->GetFestivalName(usKey);
		sprintf(szText, GameDataSetQuery()->GetStr(161589), usYear, strMonth.c_str(), strDay.c_str(), strFestival.c_str());
	}
	return szText;
}

void CMyGameDataImp::LoadSilentWord()
{
	m_setSilentWord.clear();
	char szFile[]	="ini/Slient.dat";
	FILE* fp	=fopen(szFile, "rb");
	if (!fp)
		return;
	int nAmount	=0;
	fread(&nAmount, 4, 1, fp);
	char szKey[256]	="■中国2008奥运会北京■";
	for (int i = 0; i < nAmount; i++)
	{
		char szLine[1024]	="";
		fread(szLine, 1024, 1, fp);
		SilentWordDecode(szLine, 1024, szKey);
		char szWord[32]	="";
		std::string strLine(szLine);
		std::stringstream ss(strLine, std::ios_base::in | std::ios_base::out);
		std::string str;
		for (int n = 0; std::getline(ss, str, '_') && n < 32; n++)
		{
			str.erase(str.find_last_not_of("\n") + 1);
			strcat(szWord, str.c_str());
		}
		if (strlen(szWord) != 0)
			SilentWordAdd(szWord, &m_setSilentWord);
	}
	fclose(fp);
}

void CMyGameDataImp::ClearSilentWord()
{
	for (UINT i = 0; i < m_setSilentWord.size(); i++)
	{
		if (m_setSilentWord[i])
			delete [] m_setSilentWord[i];
	}
	m_setSilentWord.clear();
}

VECTOR_SILENTWORD* CMyGameDataImp::GetSilentWord()
{
	return &m_setSilentWord;
}

BOOL CMyGameDataImp::GetMoonBox(int nKind, int nBox, BYTE* puc2, BYTE* puc3)
{
	for (UINT i = 0; i < m_setMoonBox.size(); i++)
	{
		if (m_setMoonBox[i].ucKind == nKind && m_setMoonBox[i].ucBox == nBox)
		{
			*puc2	=m_setMoonBox[i].uc2;
			*puc3	=m_setMoonBox[i].uc3;
			return TRUE;
		}
	}
	return FALSE;
}

BOOL CMyGameDataImp::GetMoonBoxItem(int nKind, int nBox, std::deque<DWORD>& setType)
{
	for (UINT i = 0; i < m_setMoonBox.size(); i++)
	{
		if (m_setMoonBox[i].ucKind == nKind && m_setMoonBox[i].ucBox == nBox)
		{
			setType	=m_setMoonBox[i].setType;
			return TRUE;
		}
	}
	return FALSE;
}

BOOL CMyGameDataImp::LoadMoonBox()
{
	char szFile[]	="ini/moonbox.dat";
	FILE* fp	=fopen(szFile, "rb");
	if (!fp)
		return FALSE;
	int nAmount	=0;
	fread(&nAmount, 1, 4, fp);
	for (int i = 0; i < nAmount; i++)
	{
		MOONBOX_INFO info;
		fread(&info.ucKind, 1, 1, fp);
		fread(&info.ucBox, 1, 1, fp);
		fread(&info.uc2, 1, 1, fp);
		fread(&info.uc3, 1, 1, fp);
		int nType	=0;
		fread(&nType, 4, 1, fp);
		for (int j = 0; j < nType; j++)
		{
			DWORD idType	=0;
			fread(&idType, 4, 1, fp);
			info.setType.push_back(idType);
		}
		m_setMoonBox.push_back(info);
	}
	fclose(fp);
	return TRUE;
}

void CMyGameDataImp::ClearEmptyA()	{}
void CMyGameDataImp::ClearEmptyB()	{}

void ShowTextVertical(int nPosX, int nPosY, DWORD dwColor, const char* pszText, const char* pszFont, int nFontSize, int nSpace)
{
	if (!pszText)
		return;
	dwColor |= 0xFF000000;
	int nPos = nPosY;
	int nLen = strlen(pszText);
	for (int i = 0; i < nLen; i++)
	{
		if (::IsDBCSLeadByte(pszText[i]))
		{
			char szChar[3];
			szChar[0] = pszText[i];
			szChar[1] = pszText[i + 1];
			szChar[2] = '\0';
			if (pszFont)
				CMyBitmap::ShowString(nPosX, nPos, dwColor, szChar, pszFont, nFontSize, false);
			else
				CMyBitmap::ShowString(nPos, nPosY, dwColor, szChar, GameDataSetQuery()->GetStr(10049), nFontSize, false);
			nPos += nFontSize + nSpace;
			i++;
		}
		else
		{
			char szChar[2];
			szChar[0] = pszText[i];
			szChar[1] = '\0';
			if (pszFont)
				CMyBitmap::ShowString(nPosX, nPos, dwColor, szChar, pszFont, nFontSize, false);
			else
				CMyBitmap::ShowString(nPosX, nPos, dwColor, szChar, GameDataSetQuery()->GetStr(10049), nFontSize, false);
			nPos += nFontSize + nSpace;
		}
	}
}

__time32_t MakeTime(int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec)
{
	struct tm tmTime;
	memset(&tmTime, 0, sizeof(tmTime));
	tmTime.tm_year	=nYear - 1900;
	tmTime.tm_mon	=nMonth - 1;
	tmTime.tm_mday	=nDay;
	tmTime.tm_hour	=nHour;
	tmTime.tm_min	=nMin;
	tmTime.tm_sec	=nSec;
	return ::_mktime32(&tmTime);
}

void ShowTipText(const char* pszText, int nPosX, int nPosY, int nLineWidth, DWORD dwColor, int nMode)
{
	if (!pszText)
		return;
	std::vector<std::string> setLine;
	CutText(pszText, nLineWidth, &setLine);
	CMySize sizeFont;
	CMyBitmap::GetFontSize(sizeFont);
	int nShowX = sizeFont.iWidth + nPosX;
	int nShowY = 0;
	if (nMode == 0)
		nShowY = nPosY - (sizeFont.iHeight + 2) * setLine.size() - sizeFont.iHeight;
	else if (nMode == 1)
		nShowY = nPosY;
	int nTipWidth = sizeFont.iWidth * nLineWidth * 2;
	int nTextHeight = setLine.size() * sizeFont.iHeight * 3 / 2;
	if (nTipWidth + nShowX >= CMyBitmap::GetScreenWidth())
		nShowX -= nTipWidth;
	else if (nShowX < 2)
		nShowX = 2;
	if (nMode == 0 && nShowY - nTextHeight < 0)
		nShowY += nTextHeight + sizeFont.iHeight * 3;
	IAni* pAni = GameDataSetQuery()->GetDataAni("ani/Control.Ani", "DialogNorMsg", EXIGENCE_IMMEDIATE, 30000);
	if (pAni)
	{
		CMyBitmap* pBmp = pAni->GetFrame(0);
		if (pBmp)
		{
			RECT rect = {0, 0, pBmp->GetWidth(), pBmp->GetHeight()};
			pAni->ShowEx(0, nShowX, nShowY, &rect, sizeFont.iWidth * nLineWidth * 2 + 4, sizeFont.iHeight * 3 / 2 * setLine.size(), 0, 0);
		}
	}
	for (UINT i = 0; i < setLine.size(); i++)
		CMyBitmap::ShowString(nShowX + 2, sizeFont.iHeight * 3 / 2 * i + nShowY + 2, dwColor, setLine[i].c_str());
}

void ShowColorText(int nPosX, int nPosY, const char* pszText, const char* pszFont, int nFontSize, BOOL bAlpha)
{
	int nLen = strlen(pszText);
	DWORD dwColor = 0xFFFFFFFF;
	std::string strText = pszText;
	int nBegin = 0;
	for (int i = 0; i < nLen; i++)
	{
		if (pszText[i] == '[' && i + 10 < nLen && pszText[i + 1] == '/' && pszText[i + 10] == ']')
		{
			char* pEnd;
			int nColor = strtol(pszText + i + 2, &pEnd, 16);
			if (nColor > 0)
				CMyBitmap::ShowString(nPosX, nPosY, dwColor, strText.substr(nBegin, i - nBegin).c_str(), pszFont, nFontSize, bAlpha);
			if (nFontSize > 0)
				nPosX += (int)((nFontSize + 1.0f) * 0.5f) * (i - nBegin);
			else
			{
				CMySize sizeFont;
				CMyBitmap::GetFontSize(sizeFont);
				nPosX += (i - nBegin) * sizeFont.iWidth;
			}
			dwColor = nColor;
			nBegin = i + 11;
		}
	}
	if (nBegin < nLen)
		CMyBitmap::ShowString(nPosX, nPosY, dwColor, strText.substr(nBegin, nLen - nBegin).c_str(), pszFont, nFontSize, bAlpha);
}

void ShowColorRuns(const std::vector<FEATUREHUB_RUN>* psetRun, const char* pszLine, int nPosX, int nPosY, int nCharIndex)
{
	std::vector<FEATUREHUB_RUN>::const_iterator it = psetRun->begin();
	std::vector<FEATUREHUB_RUN>::const_iterator itEnd = psetRun->end();
	if (it == itEnd)
		return;
	if (it->nPos == 0)
		it++;
	if (it == itEnd)
		return;
	while (it->nPos <= nCharIndex && it->nPos != 0)
	{
		it++;
		if (it == itEnd)
			break;
	}
	if (it == itEnd)
		return;
	int nStart = 0;
	do
	{
		if ((UINT)nStart >= strlen(pszLine))
			return;
		char szText[256] = "";
		strncpy(szText, pszLine + nStart, it->nPos - nStart - nCharIndex);
		int nWidth = ShowEmotionText(nPosX, nPosY, it->dwColor, szText, NULL, 18, 16, NULL, 12, 1);
		if (it->ucUnderline)
			CMyBitmap::ShowLine(nPosX, nPosY + 12, nWidth + nPosX, nPosY + 12, 0xFFFFFFFF);
		nStart = it->nPos - nCharIndex;
		it++;
		nPosX += nWidth;
	} while (it != psetRun->end());
}
