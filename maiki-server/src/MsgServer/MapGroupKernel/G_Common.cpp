#include <math.h>
#include <time.h>
#include "G_Common.h"
#include "common.h"
#include "BaseFunc.h"

static const BYTE	s_bySubst[256] = {
	0x29, 0x2E, 0x43, 0xC9, 0xA2, 0xD8, 0x7C, 0x01, 0x3D, 0x36, 0x54, 0xA1, 0xEC, 0xF0, 0x06, 0x13,
	0x62, 0xA7, 0x05, 0xF3, 0xC0, 0xC7, 0x73, 0x8C, 0x98, 0x93, 0x2B, 0xD9, 0xBC, 0x4C, 0x82, 0xCA,
	0x1E, 0x9B, 0x57, 0x3C, 0xFD, 0xD4, 0xE0, 0x16, 0x67, 0x42, 0x6F, 0x18, 0x8A, 0x17, 0xE5, 0x12,
	0xBE, 0x4E, 0xC4, 0xD6, 0xDA, 0x9E, 0xDE, 0x49, 0xA0, 0xFB, 0xF5, 0x8E, 0xBB, 0x2F, 0xEE, 0x7A,
	0xA9, 0x68, 0x79, 0x91, 0x15, 0xB2, 0x07, 0x3F, 0x94, 0xC2, 0x10, 0x89, 0x0B, 0x22, 0x5F, 0x21,
	0x80, 0x7F, 0x5D, 0x9A, 0x5A, 0x90, 0x32, 0x27, 0x35, 0x3E, 0xCC, 0xE7, 0xBF, 0xF7, 0x97, 0x03,
	0xFF, 0x19, 0x30, 0xB3, 0x48, 0xA5, 0xB5, 0xD1, 0xD7, 0x5E, 0x92, 0x2A, 0xAC, 0x56, 0xAA, 0xC6,
	0x4F, 0xB8, 0x38, 0xD2, 0x96, 0xA4, 0x7D, 0xB6, 0x76, 0xFC, 0x6B, 0xE2, 0x9C, 0x74, 0x04, 0xF1,
	0x45, 0x9D, 0x70, 0x59, 0x64, 0x71, 0x87, 0x20, 0x86, 0x5B, 0xCF, 0x65, 0xE6, 0x2D, 0xA8, 0x02,
	0x1B, 0x60, 0x25, 0xAD, 0xAE, 0xB0, 0xB9, 0xF6, 0x1C, 0x46, 0x61, 0x69, 0x34, 0x40, 0x7E, 0x0F,
	0x55, 0x47, 0xA3, 0x23, 0xDD, 0x51, 0xAF, 0x3A, 0xC3, 0x5C, 0xF9, 0xCE, 0xBA, 0xC5, 0xEA, 0x26,
	0x2C, 0x53, 0x0D, 0x6E, 0x85, 0x28, 0x84, 0x09, 0xD3, 0xDF, 0xCD, 0xF4, 0x41, 0x81, 0x4D, 0x52,
	0x6A, 0xDC, 0x37, 0xC8, 0x6C, 0xC1, 0xAB, 0xFA, 0x24, 0xE1, 0x7B, 0x08, 0x0C, 0xBD, 0xB1, 0x4A,
	0x78, 0x88, 0x95, 0x8B, 0xE3, 0x63, 0xE8, 0x6D, 0xE9, 0xCB, 0xD5, 0xFE, 0x3B, 0x00, 0x1D, 0x39,
	0xF2, 0xEF, 0xB7, 0x0E, 0x66, 0x58, 0xD0, 0xE4, 0xA6, 0x77, 0x72, 0xF8, 0xEB, 0x75, 0x4B, 0x0A,
	0x31, 0x44, 0x50, 0xB4, 0x8F, 0xED, 0x1F, 0x1A, 0xDB, 0x99, 0x8D, 0x33, 0x9F, 0x11, 0x83, 0x14,
};
static const DWORD	s_dwEmoneyKey[3] = { 0x01C32094, 0x002F93C2, 0x009234D5 };
static char		s_szCheatCode[256];
static bool		s_bCheatCode	= false;

time_t GetServerTime()
{
	time_t	tNow;
	time(&tNow);
	return tNow;
}

bool IsInCircleRange(int x, int y, int nCenterX, int nCenterY, int nRange)
{
	int nDeltaX	= x - nCenterX;
	int nDeltaY	= y - nCenterY;
	int nDist2	= nDeltaY*nDeltaY + nDeltaX*nDeltaX;
	return nRange >= sqrt((double)nDist2) + 0.5;
}

bool IsInCircle(const POINT& pos, const POINT& posCenter, int nRange)
{
	return IsInCircleRange(pos.x, pos.y, posCenter.x, posCenter.y, nRange);
}

int CalcEudAttrScore(int nValue, int nData1, int nData3, int nData2, int nKind, bool bReborn)
{
	float	fData1	= (float)(nData1 * (double)0.01f);
	float	fData2	= (float)(nData2 * (double)0.01f);
	double	dValue	= nValue * (double)0.01f;
	float	fValue	= (float)dValue;
	float	fDelta	= (float)(dValue - fData1);
	double	dRange	= (double)fData2 - fData1;
	float	fRange	= (float)dRange;
	float	fLimit	= (float)(dRange * 1.19);
	double	dData3	= nData3 * (double)0.001f;
	if(bReborn && fDelta > fLimit)
	{
		int nDiv = 2100;
		if(nKind == 42 || nKind == 52)
			nDiv = 3000;
		else if(nKind == 8 || nKind == 9)
			nDiv = 2500;
		double dScore = (((double)fValue - fData2 * 1.19) + fData1 * 0.19) * fRange * nData3 * 15.0 / nDiv;
		return (int)(dScore + dData3 * fLimit * fLimit + 0.5);
	}
	int nScore = (int)(dData3 * fDelta * fDelta + 0.5f);
	if(nValue > nData1)
		return nScore;
	nScore = nScore / -3;
	return nScore < -20 ? -20 : nScore;
}

int CalcEudGrowScore(int nValue, int nData1, int nData3, int nData2, int nKind, bool bReborn)
{
	float	fData1	= (float)(nData1 * (double)0.001f);
	float	fData2	= (float)(nData2 * (double)0.001f);
	double	dValue	= nValue * (double)0.001f;
	float	fValue	= (float)dValue;
	float	fDelta	= (float)(dValue - fData1);
	double	dRange	= (double)fData2 - fData1;
	float	fRange	= (float)dRange;
	float	fLimit	= (float)(dRange * 1.19);
	double	dData3	= nData3 * (double)0.001f;
	if(bReborn && fDelta > fLimit)
	{
		int nDiv = 2100;
		if(nKind == 42 || nKind == 52)
			nDiv = 3000;
		else if(nKind == 8 || nKind == 9)
			nDiv = 2500;
		double dScore = (((double)fValue - fData2 * 1.19) + fData1 * 0.19) * fRange * fRange * nData3 * 15.0 / nDiv;
		return (int)(dScore + dData3 * fLimit * fLimit * fLimit + 0.5);
	}
	int nScore = (int)(dData3 * fDelta * fDelta * fDelta + 0.5f);
	if(nValue > nData1)
		return nScore;
	nScore = nScore / 3;
	return nScore < -20 ? -20 : nScore;
}

bool Cheat_CodeIsValid()
{
	return s_bCheatCode;
}

const char* Cheat_GetCode()
{
	return s_szCheatCode;
}

void Cheat_SetCode(const char* pszCode, int nLen)
{
	CHECK(nLen <= 255);
	SafeCopy(s_szCheatCode, pszCode, nLen);
	s_bCheatCode = true;
}

DWORD CalcItemChkSum(OBJID id, OBJID idType, DWORD dwGem1, DWORD dwGem2, DWORD dwMagic3)
{
	DWORD dwKeyA[8] = { 0x11347, 0xEEF6B, 0x79C5D, 0x997EF, 0x321, 0x2134, 0x3722, 0x1010D };
	DWORD dwKeyB[4] = { 0x521347, 0x12EF6B, 0x239C5D, 0x340EE4C };
	DWORD dwSum = (idType ^ dwGem1) + id + s_bySubst[dwGem1 & 0xFF] + dwKeyA[id & 7] + dwKeyB[dwMagic3 & 3];
	return dwSum + dwGem2*8 + idType + dwGem1 + dwMagic3;
}

DWORD CalcEudemonChkSum(OBJID id, DWORD dwSum1, DWORD dwSum2, DWORD dwSum3, DWORD dwReborn)
{
	DWORD dwKeyC[4] = { 0x11347, 0xEEF6B, 0x79C5D, 0x997EF };
	DWORD dwKeyD[8] = { 0x1347, 0xFF6B, 0xEC5D, 0x2997EF, 0x321, 0x2134, 0x3722, 0x1010D };
	DWORD dwSum = (dwSum2 ^ dwSum3) + id + dwKeyD[id & 7] + dwKeyC[dwReborn & 3];
	return dwSum + (dwSum2 >> 1) + dwSum1 + dwSum3 + dwReborn + 0x88CA6C00;
}

DWORD EmoneyChkSum(OBJID idAccount, DWORD dwEmoney, DWORD dwEmoney2)
{
	DWORD dwRot = (dwEmoney2 << 29) | (dwEmoney2 >> 3);
	DWORD dwSum = (s_dwEmoneyKey[dwEmoney % 3] + idAccount) ^ dwEmoney;
	if(dwRot != 0)
		dwSum += s_bySubst[dwEmoney2 & 0xFF] + dwRot;
	return dwSum;
}

bool EmoneyCostLog(DWORD d1, DWORD d2, DWORD d3, DWORD d4, DWORD d5, DWORD d6, DWORD d7, DWORD d8, DWORD d9, DWORD d10)
{
	::MyLogSave("gmlog/emoney_cost", "%u,%u,%u,%u,%u,%u,%u,%u,%u,%u\t", d1, d2, d3, d4, d5, d6, d7, d8, d9, d10);
	return true;
}

bool GmActionLog(DWORD d1, DWORD d2, DWORD d3, DWORD d4, DWORD d5, DWORD d6, DWORD d7, DWORD d8, DWORD d9)
{
	::MyLogSave("gmlog/action", "%u,%u,%u,%u,%u,%u,%u,%u,%u\t", d1, d2, d3, d4, d5, d6, d7, d8, d9);
	return true;
}
