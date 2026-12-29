#include "ZoomNum.h"
#include "GamedataSet.h"
#include "3DRoleData.h"
#include "3DTextEffect.h"
#include <string>
#include <vector>
#include <new>

CZoomNum::CZoomNum()
{
	m_dwFrameTime = 30;
}

CZoomNum::~CZoomNum()
{
	this->Destroy();
}
void CZoomNum::Destroy()
{
	for(unsigned int i = 0; i < m_setInfo.size(); i++)
	{
		ZoomNumInfo* pInfo = &m_setInfo[i];
		if(pInfo->pEffect)
			delete pInfo->pEffect;
		pInfo->pEffect = NULL;
	}
	m_setInfo.clear();
}
void CZoomNum::Add(int nNum, DWORD dwColor, DWORD dwDelay, int nRandOffset, int nType)
{
	ZoomNumInfo info;
	info.nNum = nNum;
	info.dwColor = dwColor;
	info.dwDelay = dwDelay;
	info.dwTimeBegin = ::TimeGet();
	if(nRandOffset != 0)
		info.nOffsetX = ::RandGet(nRandOffset*2)-nRandOffset;
	else
		info.nOffsetX = 0;
	info.nType = nType;
	info.pEffect = new (std::nothrow) C3DTextEffect;
	if(!info.pEffect)
		return;

	char szPrefix[20];
	switch(nType)
	{
	case 1:
		strcpy(szPrefix, "at");
		break;
	case 2:
		strcpy(szPrefix, "sat");
		break;
	case 3:
		strcpy(szPrefix, "xat");
		break;
	case 4:
		strcpy(szPrefix, "mat");
		break;
	case 5:
		strcpy(szPrefix, "pat");
		break;
	default:
		return;
	}
	char szNum[256] = "";
	sprintf(szNum, "%d", nNum);

	std::vector<std::string> setEffect;
	if(nNum == 0)
	{
		setEffect.push_back(std::string("MISS"));
		const CMy3DEffectInfo* pInfo = RoleDataQuery()->GetMy3DEffectInfo("MISS");
		if(pInfo)
			m_dwFrameTime = pInfo->nFrameInterval;
	}
	else
	{
		int nLen = strlen(szNum);
		for(int i = 0; i < nLen; i++)
		{
			char szEffect[256] = "";
			sprintf(szEffect, "%s%c", szPrefix, szNum[i]);
			setEffect.push_back(std::string(szEffect));
			if(i == 0)
			{
				const CMy3DEffectInfo* pInfo = RoleDataQuery()->GetMy3DEffectInfo(szEffect);
				if(pInfo)
					m_dwFrameTime = pInfo->nFrameInterval;
			}
		}
	}
	info.pEffect->SetText(szNum, setEffect);
	info.pEffect->m_nSpace = 64;
	if((int)m_setInfo.size() > 0)
	{
		DWORD dwNext = m_setInfo[m_setInfo.size()-1].dwTimeBegin + 50;
		if(info.dwTimeBegin < dwNext)
			info.dwTimeBegin = dwNext;
	}
	m_setInfo.push_back(info);
}
void CZoomNum::Show(CMyPos posShow)
{
	for(int i = (int)m_setInfo.size()-1; i >= 0; i--)
	{
		ZoomNumInfo* pInfo = &m_setInfo[i];
		DWORD dwTime = ::TimeGet();
		C3DTextEffect* pEffect = pInfo->pEffect;
		int nLen = strlen(pEffect->m_szText);
		if(dwTime < pInfo->dwTimeBegin)
			continue;
		DWORD dwFrame = (dwTime - pInfo->dwTimeBegin)/m_dwFrameTime;
		if(dwFrame <= 13)
		{
			if(dwFrame <= 10)
				dwFrame = (int)dwFrame/2;
			float fBase = 0.8f;
			int nOffset = 36;
			if(pInfo->nType == 3)
			{
				fBase = 1.0f;
				nOffset = 45;
			}
			double dScale = 1.0;
			if(pInfo->nNum != 0)
			{
				dScale = (double)fBase*0.6f;
				if(dwFrame <= 5)
				{
					float fScale = fBase*0.6f;
					double dZoom = fBase - (int)dwFrame*0.08;
					if(dZoom >= fScale)
						dScale = dZoom;
					else
						dScale = fScale;
				}
			}
			pEffect->m_fScaleX = (float)dScale;
			pEffect->m_fScaleZ = (float)dScale;
			pEffect->m_nScreenX = (int)((posShow.x + nOffset) - (double)pEffect->m_nSpace*nLen*dScale*0.5f + pInfo->nOffsetX);
			pEffect->m_nScreenY = posShow.y - 40;
		}
		else if(dwFrame <= 38)
		{
			float fBase = 0.8f;
			int nOffset = 36;
			if(pInfo->nType == 3)
			{
				fBase = 1.0f;
				nOffset = 45;
			}
			double dScale = 1.0;
			if(pInfo->nNum != 0)
				dScale = (double)fBase*0.6f;
			pEffect->m_fScaleX = (float)dScale;
			pEffect->m_fScaleZ = (float)dScale;
			pEffect->m_nScreenX = (int)((posShow.x + nOffset) - (double)pEffect->m_nSpace*nLen*dScale*0.5f + pInfo->nOffsetX);
			pEffect->m_nScreenY = posShow.y + (5-(int)dwFrame)*5;
			if(pInfo->nNum != 0)
			{
				int nAlpha = (int)((1.0 - (double)(dwFrame-13)*0.04f)*-255.0f);
				pEffect->m_dwColor = 0xFFFFFF - (nAlpha << 24);
			}
		}
		else
			continue;
		pEffect->Show();
	}
	for(int j = (int)m_setInfo.size()-1; j >= 0; j--)
	{
		ZoomNumInfo* pInfo = &m_setInfo[j];
		if(::TimeGet() < pInfo->dwTimeBegin)
			continue;
		if((::TimeGet() - pInfo->dwTimeBegin)/m_dwFrameTime <= 38)
			continue;
		if(pInfo->pEffect)
			delete pInfo->pEffect;
		m_setInfo.erase(m_setInfo.begin()+j);
	}
}
