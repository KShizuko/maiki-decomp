#include "MagicData.h"
#include <new>

CMagicData::CMagicData()
{
	this->Create();
}

CMagicData::~CMagicData()
{
	this->Destroy();
}

void CMagicData::Create()
{
	const char szIniFile[] = "ini/MagicType.ini";
	DWORD dwData[64];
	char szFileName[_MAX_NAMESIZE];
	struct { char szDisc[64]; char szTraceEffect[64]; } text;

	char szLine[1024];
	memset(dwData, 0, sizeof(dwData));
	FILE* fp = fopen(szIniFile, "r");
	if(!fp)
		return;

	while(fgets(szLine, 1023, fp))
	{
		char	szIntoneEffect[64];
		char	szIntoneSound[_MAX_PATH];
		char	szSenderEffect[64];
		char	szSenderSound[_MAX_PATH];
		DWORD	dwTargetDelay;
		char	szTargetEffect[64];
		char	szTargetSound[_MAX_PATH];
		char	szGroundEffect[64];
		char	szExtra[64];

		int nResult = sscanf(szLine, "%u %u %s %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %s %s %s %s %s %u %s %s %s %s %u %u %u %u %u %s %u %u %u %u %x %u %u/n",
					&dwData[0], &dwData[1], szFileName,
					&dwData[2], &dwData[3], &dwData[4], &dwData[5], &dwData[6],
					&dwData[7], &dwData[8], &dwData[9], &dwData[10], &dwData[11],
					&dwData[12], &dwData[13], &dwData[14], &dwData[15], &dwData[16],
					&dwData[17], &dwData[18], &dwData[19],
					&dwData[20], &dwData[21], &dwData[22], &dwData[23], &dwData[24], &dwData[25], &dwData[26],
					&dwData[27], &dwData[28], &dwData[29], &dwData[30],

					&dwData[31], &dwData[32], &dwData[33],
					&dwData[34], text.szDisc, szIntoneEffect, szIntoneSound, szSenderEffect,
					szSenderSound, &dwTargetDelay, szTargetEffect, szTargetSound,
					szGroundEffect, text.szTraceEffect, &dwData[35], &dwData[36], &dwData[37], &dwData[38],
					&dwData[39], szExtra, &dwData[40], &dwData[41], &dwData[42], &dwData[43], &dwData[44], &dwData[45], &dwData[46]);
		if(nResult == EOF)
			break;
		if(nResult != 59)
			continue;

		MagicTypeInfo* pInfo = new (std::nothrow) MagicTypeInfo;

		MYASSERT(pInfo);

		pInfo->idMagicType = dwData[0];
		pInfo->dwActionSort = dwData[1];
		strcpy(pInfo->szName, szFileName);
		pInfo->dwCrime = dwData[2];
		pInfo->dwGround = dwData[3];
		pInfo->dwMulti = dwData[4];
		pInfo->dwTarget = dwData[5];
		pInfo->dwLevel = dwData[6];
		pInfo->dwMpCost = dwData[7];
		pInfo->dwPotential = dwData[8];
		pInfo->dwPower = dwData[9];
		pInfo->dwIntoneDuration = dwData[10];
		pInfo->dwHitPoint = dwData[11];
		pInfo->dwDuration = dwData[12];
		pInfo->dwRange = dwData[13];
		pInfo->dwDistance = dwData[14];
		pInfo->dwStatus = dwData[15];
		pInfo->dwProfessionalRequired = dwData[16];
		pInfo->dwExpRequired = dwData[17];
		pInfo->dwMonsterLevelRequired	= dwData[18];
		pInfo->dwXp			 = dwData[19];
		pInfo->dwWeaponSubType = dwData[20];
		pInfo->dwActiveTime	= dwData[21];
		pInfo->dwAutoActive = dwData[22];
		pInfo->dwFloorAttribute = dwData[23];
		pInfo->dwAutoLearn = dwData[24];
		pInfo->dwLearnLevel = dwData[25];
		pInfo->dwDropWeapon = dwData[26];
		pInfo->dwUsePP = dwData[27];

		pInfo->dwWeaponHit = dwData[28];
		pInfo->idUseItem = dwData[29];
		pInfo->idNextMagic = dwData[30];
		pInfo->dwMagicBreak = dwData[31];


		pInfo->dwClientRepresent	= dwData[32];
		pInfo->dwSenderAction		= dwData[33];
		pInfo->dwNeedLevel          = dwData[34];
		pInfo->dwScreenRepresent	= dwData[35];
		pInfo->dwCanBeusedInMarket	= dwData[36];
		pInfo->dwTargetWoundDelay	= dwData[37];
		pInfo->dwDelay				= dwData[38];
		pInfo->bTrack				= dwData[39];
		strcpy(pInfo->szIntoneEffect, szIntoneEffect);
		strcpy(pInfo->szIntoneSound, szIntoneSound);
		strcpy(pInfo->szSenderEffect, szSenderEffect);
		strcpy(pInfo->szSenderSound, szSenderSound);
		pInfo->dwTargetDelay =  dwTargetDelay;
		strcpy(pInfo->szTargetEffect, szTargetEffect);
		strcpy(pInfo->szTargetSound, szTargetSound);
		strcpy(pInfo->szGroundEffect, szGroundEffect);
		strcpy(pInfo->szTraceEffect, text.szTraceEffect);
		strcpy(pInfo->szDisc, text.szDisc);
		strcpy(pInfo->szExtra, szExtra);
		if(pInfo->dwDelay == 0)
			pInfo->dwDelay = 300;
		m_setMagicType.push_back(pInfo);
		pInfo->dwExtra[0] = dwData[40];
		pInfo->dwExtra[1] = dwData[41];
		pInfo->dwExtra[2] = dwData[42];
		pInfo->dwExtra[3] = dwData[43];
		pInfo->dwFlags = dwData[44];
		pInfo->dwData5A4 = dwData[45];
		pInfo->dwData5A8 = dwData[46];
	}
	fclose(fp);
}
void CMagicData::Destroy()
{
	int nAmount = m_setMagicType.size();
	for(int i = 0; i < nAmount; i ++)
	{
		MagicTypeInfo* pInfo = m_setMagicType[i];
		delete pInfo;
	}
	m_setMagicType.clear();
}
BOOL CMagicData::GetMagicTypeInfo(OBJID dwIDType, DWORD dwLevel, MagicTypeInfo& infoMagic)
{
	int nAmount = m_setMagicType.size();
	for(int i = 0; i < nAmount; i ++)
	{
		MagicTypeInfo* pInfo = m_setMagicType[i];

		if	(pInfo &&
			(pInfo->idMagicType == dwIDType) &&
			(pInfo->dwLevel == dwLevel))
		{
			infoMagic = *pInfo;
			return true;
		}
	}
	return false;
}
