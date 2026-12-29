#include "ImageString.h"
#include "ND_Bitmap.h"
#include "GameDataSet.h"

CImageString::CImageString()
{
	memset(m_szString, 0, sizeof(m_szString));
	m_posShow.x = m_posShow.y = 0;
	m_dwColor = 0xffffff;
	m_dwAlpha = 0xff;
	m_dwScalePercent = 100;
	m_ucStyle = 1;
	m_ucSub = 0;
}

CImageString::~CImageString()
{

}

void CImageString::SetStyle(UCHAR ucStyle, UCHAR ucSub)
{
	m_ucStyle = ucStyle;
	m_ucSub = ucSub;
}

ImageDigitInfo* CImageString::GetDigit(UCHAR ucIndex)
{
	if (ucIndex >= m_setDigit.size())
		return NULL;
	return &m_setDigit[ucIndex];
}

void CImageString::AddDigit(double dPos, double dStep, UCHAR ucIndex)
{
	if (ucIndex == 0x80)
	{
		ImageDigitInfo info;
		info.ucDigit = 0x80;
		info.dPos = dPos;
		info.dStep = dStep;
		m_setDigit.push_back(info);
		return;
	}
	ImageDigitInfo* pInfo = this->GetDigit(ucIndex);
	if (pInfo)
	{
		pInfo->dStep = dStep;
		pInfo->dPos = dPos;
	}
}

static int DigitOf(char c)
{
	char szDigit[2] = {c, 0};
	return atoi(szDigit);
}

static int DigitOfRoll(char c, DWORD dwNow, int nWidth)
{
	char szDigit[10];
	szDigit[0] = c;
	memcpy(szDigit + 1, &dwNow, 4);
	memcpy(szDigit + 5, &nWidth, 4);
	szDigit[9] = 0;
	return atoi(szDigit);
}

void CImageString::SetString(const char* pszString)
{
	if (!pszString)
		return;
	if (strlen(pszString) >= 16)
		return;

	if (m_ucStyle == 2)
	{
		UCHAR ucAdd = (UCHAR)(strlen(pszString) - m_setDigit.size());
		for (int n = ucAdd; n != 0; n--)
			this->AddDigit(0, 1.0);
		for (unsigned int i = 0; i < strlen(pszString); i++)
		{
			if (strncmp(pszString + i, m_szString + i, 1) != 0)
			{
				if (this->GetDigit((UCHAR)i))
					this->AddDigit(0, 1.0, (UCHAR)i);
				else
					this->AddDigit(0, 1.0);
			}
		}
	}
	else if (m_ucStyle == 4)
	{
		m_setDigit.clear();
		m_dwAlpha = 0xff;
		for (unsigned int i = 0; i < strlen(pszString); i++)
			this->AddDigit(0, (double)(int)i);
	}
	else if (m_ucStyle == 5)
	{
		m_setDigit.clear();
		int nStep = 0;
		for (unsigned int i = 0; i < strlen(pszString); i++)
		{
			this->AddDigit((double)DigitOf(pszString[i]), (double)nStep);
			nStep--;
		}
	}
	else if (m_ucStyle == 7)
	{
		m_setDigit.clear();
		double dNow = (double)(__int64)::TimeGet();
		int nLen = strlen(pszString);
		for (int n = nLen; n > 0; n--)
		{
			int nStep = ::RandGet(10) + 60;
			this->AddDigit(dNow, (double)nStep);
		}
	}
	strcpy(m_szString, pszString);
}

void CImageString::Show(void)
{
	int nLen = strlen(m_szString);
	if (nLen <= 0)
		return;
	switch (m_ucStyle)
	{
	case 1:
	case 6:
	case 8:
		this->ShowStatic(nLen);
		break;
	case 2:
		this->ShowGrow(nLen);
		break;
	case 4:
		this->ShowScrollUp(nLen);
		break;
	case 5:
		this->ShowScrollDown(nLen);
		break;
	case 7:
		this->ShowRoll(nLen);
		break;
	}
}

void CImageString::ShowStatic(int nLen)
{
	char szFile[128];
	char szTitle[128];
	if (m_ucSub == 2)
	{
		strcpy(szFile, "ani/control.ani");
		strcpy(szTitle, "num02");
	}
	else if (m_ucSub == 3)
	{
		strcpy(szFile, "ani/control.ani");
		strcpy(szTitle, "XpTotal");
	}
	else
	{
		strcpy(szFile, "ani/common.ani");
		strcpy(szTitle, "Num");
	}
	IAni* pAni = GameDataSetQuery()->GetDataAni(szFile, szTitle, 0, 30000);
	if (!pAni)
		return;
	CMySize sizeAni = pAni->GetSize((UINT)0);
	int nWidth = (DWORD)(m_dwScalePercent*sizeAni.iWidth)/100;
	int nHeight = (DWORD)(m_dwScalePercent*sizeAni.iHeight)/100;
	int nX = m_posShow.x;
	if (m_ucStyle != 6 && m_ucStyle != 8)
		nX -= nWidth*nLen/2;
	int nY = m_posShow.y - nHeight/2;
	for (int i = 0; i < nLen; i++)
	{
		CMyBitmap* pBmp = pAni->GetFrame(m_szString[i] - '0');
		if (!pBmp)
			continue;
		pBmp->SetColor((BYTE)m_dwAlpha, (BYTE)(m_dwColor>>16), (BYTE)(m_dwColor>>8), (BYTE)m_dwColor);
		pBmp->ShowEx(i*nWidth*3/5 + nX, nY, NULL, nWidth, nHeight, 0, 0, 0);
	}
}

void CImageString::ShowGrow(int nLen)
{
	IAni* pAni = GameDataSetQuery()->GetDataAni("ani/common.ani", "Num", 0, 30000);
	if (!pAni)
		return;
	CMySize sizeAni = pAni->GetSize((UINT)0);
	for (int i = 0; i < nLen; i++)
	{
		CMyBitmap* pBmp = pAni->GetFrame(m_szString[i] - '0');
		if (!pBmp)
			continue;
		ImageDigitInfo* pInfo = this->GetDigit((UCHAR)i);
		pBmp->SetColor((BYTE)m_dwAlpha, (BYTE)(m_dwColor>>16), (BYTE)(m_dwColor>>8), (BYTE)m_dwColor);
		int nX = i*sizeAni.iWidth*3/5 + m_posShow.x;
		if (pInfo && Double2Int(pInfo->dPos) < 100)
		{
			pInfo->dPos += 1.0;
			double dPos = pInfo->dPos;
			RECT rect = {0, 0, 0, 0};
			rect.right = pBmp->GetWidth();
			rect.bottom = (int)(pBmp->GetHeight()*dPos*0.01);
			if (rect.bottom <= 0)
				rect.bottom = 1;
			if (Double2Int(dPos) >= 100)
				continue;
			pBmp->ShowEx(nX, m_posShow.y + pBmp->GetHeight() - rect.bottom, &rect, rect.right, rect.bottom, 0, 0, 0);
		}
		else
		{
			pBmp->Show(nX, m_posShow.y, 0, 0);
		}
	}
}

void CImageString::ShowScrollUp(int nLen)
{
	IAni* pAni = GameDataSetQuery()->GetDataAni("ani/control.ani", "CountP01", 0, 30000);
	if (!pAni)
		return;
	CMySize sizeAni = pAni->GetSize((UINT)0);
	int nX0 = m_posShow.x - sizeAni.iWidth*nLen/2;
	int nY0 = m_posShow.y - 12;
	for (int i = 0; i < nLen; i++)
	{
		CMyBitmap* pBmp = pAni->GetFrame(0);
		if (!pBmp)
			continue;
		ImageDigitInfo* pInfo = this->GetDigit((UCHAR)i);
		pBmp->SetColor((BYTE)m_dwAlpha, (BYTE)(m_dwColor>>16), (BYTE)(m_dwColor>>8), (BYTE)m_dwColor);
		if (!pInfo)
			continue;
		if (Double2Int(pInfo->dPos) >= 100)
			pInfo->dPos = 0;
		if (m_dwTimeBegin + m_dwDuration >= ::TimeGet())
		{
			if (i != 0)
				pInfo->dPos = pInfo->dStep + pInfo->dPos;
			else
			{
				DWORD dwTime = ::TimeGet() - m_dwTimeBegin;
				pInfo->dPos = (double)(__int64)(DWORD)(dwTime*DigitOf(m_szString[0])*10/m_dwDuration);
			}
		}
		else
		{
			pInfo->dPos = (double)(DigitOf(m_szString[i])*10);
		}
		RECT rect;
		rect.left = 0;
		rect.top = (int)(pInfo->dPos*2.4);
		rect.right = pBmp->GetWidth();
		rect.bottom = rect.top + 24;
		if (rect.bottom <= 0)
			return;
		int nX = i*sizeAni.iWidth*3/5 + nX0;
		if (rect.bottom <= 240)
		{
			pBmp->ShowEx(nX, nY0, &rect, pBmp->GetWidth(), 24, 0, 0, 0);
			continue;
		}
		int nOver = rect.bottom - 240;
		rect.bottom = 240;
		int nRest = 24 - nOver;
		if (nRest >= 0 && nRest <= 24)
			pBmp->ShowEx(nX, nY0, &rect, pBmp->GetWidth(), nRest, 0, 0, 0);
		rect.top = 0;
		rect.bottom = nOver;
		if (nOver <= 0)
			return;
		if (nOver > 24)
			continue;
		pBmp->ShowEx(nX, nRest + nY0, &rect, pBmp->GetWidth(), nOver, 0, 0, 0);
	}
}

void CImageString::ShowScrollDown(int nLen)
{
	IAni* pAni = GameDataSetQuery()->GetDataAni("ani/control.ani", "CountP", 0, 30000);
	if (!pAni)
		return;
	CMySize sizeAni = pAni->GetSize((UINT)0);
	int nX0 = m_posShow.x;
	int nY0 = m_posShow.y - 16;
	for (int i = 0; i < nLen; i++)
	{
		CMyBitmap* pBmp = pAni->GetFrame(0);
		if (!pBmp)
			continue;
		ImageDigitInfo* pInfo = this->GetDigit((UCHAR)i);
		pBmp->SetColor((BYTE)m_dwAlpha, (BYTE)(m_dwColor>>16), (BYTE)(m_dwColor>>8), (BYTE)m_dwColor);
		if (!pInfo)
			continue;
		if (Double2Int(pInfo->dPos) <= 0)
			pInfo->dPos = 100.0;
		if (m_dwTimeBegin + m_dwDuration >= ::TimeGet())
		{
			if (i != 0)
				pInfo->dPos = pInfo->dStep + pInfo->dPos;
			else
			{
				DWORD dwTime = m_dwTimeBegin - ::TimeGet() + m_dwDuration;
				pInfo->dPos = (double)(__int64)(DWORD)(dwTime*DigitOf(m_szString[0])*10/m_dwDuration + 10);
			}
		}
		else
		{
			pInfo->dPos = 10.0;
		}
		RECT rect;
		rect.left = 0;
		rect.bottom = (int)(pInfo->dPos*3.2);
		rect.right = pBmp->GetWidth();
		rect.top = rect.bottom - 32;
		int nX = i*sizeAni.iWidth*3/5 + nX0;
		if (rect.top >= 0)
		{
			pBmp->ShowEx(nX, nY0, &rect, pBmp->GetWidth(), 32, 0, 0, 0);
			continue;
		}
		int nOver = -rect.top;
		rect.top = 0;
		if (rect.bottom != 0)
		{
			int nRest = 32 - nOver;
			if (nRest >= 0 && nRest <= 32)
				pBmp->ShowEx(nX, nOver + nY0, &rect, pBmp->GetWidth(), nRest, 0, 0, 0);
		}
		rect.bottom = 320;
		rect.top = 320 - nOver;
		if (rect.top == 320)
			return;
		if (nOver < 0 || nOver > 32)
			continue;
		pBmp->ShowEx(nX, nY0, &rect, pBmp->GetWidth(), nOver, 0, 0, 0);
	}
}

void CImageString::ShowRoll(int nLen)
{
	char szTitle[32];
	sprintf(szTitle, "num%02d", (int)m_ucSub);
	IAni* pAni = GameDataSetQuery()->GetDataAni("ani/control.ani", szTitle, 0, 30000);
	if (!pAni)
		return;
	CMySize sizeAni = pAni->GetSize((UINT)0);
	int nWidth = (DWORD)(m_dwScalePercent*sizeAni.iWidth)/100;
	int nHeight = (DWORD)(m_dwScalePercent*sizeAni.iHeight)/100;
	int nX0 = m_posShow.x;
	int nY0 = m_posShow.y - nHeight/2;
	DWORD dwNow = ::TimeGet();
	const double dDone = 999999.0;
	DWORD dwDelay = 0;
	for (int i = 0; i < nLen; i++, dwDelay += 500)
	{
		ImageDigitInfo* pInfo = this->GetDigit((UCHAR)i);
		if (!pInfo)
			continue;
		double dNow = (double)(__int64)dwNow;
		if (dNow >= pInfo->dPos && pInfo->dStep != dDone)
		{
			if (m_ucSub != 0 && m_dwTimeBegin + nLen*500 - dwDelay > dwNow)
				continue;
			pInfo->dPos = dNow + pInfo->dStep;
			if (m_ucSub == 0)
			{
				if (pInfo->ucDigit >= 10)
					pInfo->ucDigit = (UCHAR)DigitOfRoll(m_szString[i], dwNow, nWidth);
				else
				{
					if (pInfo->ucDigit == 0)
						pInfo->ucDigit = 10;
					pInfo->ucDigit--;
				}
			}
			else
			{
				pInfo->ucDigit++;
				if (pInfo->ucDigit >= 10)
					pInfo->ucDigit = 0;
			}
		}
		if (pInfo->dStep == dDone)
			pInfo->ucDigit = (UCHAR)DigitOfRoll(m_ucSub == 0 ? '0' : m_szString[i], dwNow, nWidth);
		CMyBitmap* pBmp = pAni->GetFrame(pInfo->ucDigit);
		if (!pBmp)
			continue;
		pBmp->Show(i*nWidth*3/5 + nX0, nY0, 0, 0);
	}
}
