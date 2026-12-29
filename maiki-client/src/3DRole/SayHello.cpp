#include "sayhello.h"
#include "Gamedataset.h"
#include "3DRoleData.h"
#include "nd_bitmap.h"
const int _SAY_HELLO_SHOW_TIME = 6000;

CSayHello::CSayHello()
{
	m_bEmotion = false;
	m_dwShowTime = _SAY_HELLO_SHOW_TIME;
	m_fScale = 1.0f;
}

CSayHello::~CSayHello()
{
}

void CSayHello::SetWords(const char* pszWords, DWORD dwShowTime, float fScale)
{
	if(!pszWords)
		return;

	if(fScale > 1.0f)
	{
		if(strlen(pszWords) >= 512)
			return;
	}
	else if(strlen(pszWords) >= 128)
		return;
	m_dwShowTime = dwShowTime;
	m_dwTimeStart	=::TimeGet();
	m_fScale = fScale;
	strcpy(m_szWords, pszWords);
	m_bEmotion = false;
	if(m_szWords[0] == '#' && m_szWords[1] >= '0' && m_szWords[1] <= '9'
		&& m_szWords[2] >= '0' && m_szWords[2] <= '9' && strlen(m_szWords) <= 3)
	{
		m_bEmotion = true;
		memmove(m_szWords, m_szWords + 1, strlen(m_szWords + 1) + 1);
	}
}

void CSayHello::ShowWords(int iScrX, int iScrY, int iDir, int nType)
{
	if(strlen(m_szWords) == 0)
		return;
	if( ::TimeGet() - m_dwTimeStart >= m_dwShowTime )
		return;

	iDir	=( iDir+8-1 )%8;
	if( iDir < 4 )
		iDir	=0;
	else
		iDir	=1;

    m_iX = iScrX;
    m_iY = iScrY;
    m_iDir = iDir;
    CMyBitmap::GetFontSize(m_objFontSize);

	if(m_bEmotion)
	{
		int nEmotion = atoi(m_szWords);
		if(nEmotion < 0)
			return;
		if(nEmotion >= RoleDataQuery()->GetEmotionAmount())
			return;
		IAni* pAni = RoleDataQuery()->GetEmotionIcon(nEmotion, EXIGENCE_NORMAL);
		if(!pAni)
			return;
		DWORD dwAmount = pAni->GetFrameAmount();
		pAni->Show(((::TimeGet() - m_dwTimeStart)/200)%dwAmount, m_iX-10, m_iY, 0, 0);
		return;
	}

    int nPosY = DrawHelloBox(nType);
    ShowHelloWords(nPosY, nType);
}
int CSayHello::DrawHelloBox(int nType)
{
	char szAniFile[64]="ani/common.ani";
	char szDialog[64]="Dialog";
	if(nType == 1)
	{
		strcpy(szAniFile, "ani/control.ani");
		strcpy(szDialog, "PetSay");
	}
	IAni* pAni = GameDataSetQuery()->GetDataAni(szAniFile, szDialog, EXIGENCE_IMMEDIATE, 30000);
	if(!pAni)
		return 0;
	CMyBitmap* pBmp = NULL;
	int nPosX = m_iX;
	if(m_iDir == 0)
	{
		pBmp = pAni->GetFrame(0);
	}
	else if(nType)
	{
		pBmp = pAni->GetFrame(1);
		nPosX = m_iX-120;
	}
	else
	{
		pBmp = pAni->GetFrame(1);
		nPosX = m_iX-170;
	}
	if(!pBmp)
		return 0;
	int nWidth, nHeight;
	pBmp->GetSize(nWidth, nHeight);
	int nPosY = m_iY;
	if(m_fScale > 1.0f)
	{
		nPosY = (int)(nPosY - ((double)nHeight * m_fScale - nHeight)) + 180;
		nHeight += 40;
	}
	pBmp->ShowEx(nPosX, nPosY, NULL, nWidth, (int)((double)nHeight * m_fScale), 0, 0, 0);
	return m_fScale > 1.0f ? nPosY + 10 : nPosY;
}
void CSayHello::ShowHelloWords(int nPosY, int nType)
{
	CMyPos posPic;
	if(m_iDir == 0)
	{
		posPic.x = m_iX+12;
		posPic.y = nPosY+8;
	}
	else
	{
		if(nType)
			posPic.x = m_iX-108;
		else
			posPic.x = m_iX-158;
		posPic.y = nPosY+8;
	}
	if( strlen( m_szWords ) <= 0 )
		return;

       const int _COLOR_WORDS = _COLOR_YELLOW;
	   int iWordsCounter, iTotalCounter ;
       iWordsCounter = 0;
       iTotalCounter = 0;

	   char szAniFile[]="ani/common.ani";
	   char szDialog[]="Dialog";
	   IAni* pAni = GameDataSetQuery()->GetDataAni(szAniFile, szDialog, EXIGENCE_IMMEDIATE, 30000);
	   if(!pAni)
		   return;

	   CMyBitmap* pBmp = pAni->GetFrame(0);
	   if(!pBmp)
		   return;
	   int nBoxWidth = 160;
	   if(nType)
		   nBoxWidth = 120;
	   int nMaxWord = nBoxWidth / (m_objFontSize.iWidth + 1);
	   if(nType)
		   nMaxWord = (nBoxWidth - 14) / (m_objFontSize.iWidth + 1);
	   const int nMaxLine = 10;
	   std::vector<std::string> setLine;
	   for(int n = 0; n < 20; n++)
		   setLine.push_back(std::string());
	   int nLineEnd = 0;

       unsigned char ucTemp;
       char cETemp[2], cCTemp[3] , cFTemp[4];
       while(1)
       {
		if(nMaxLine < iTotalCounter / nMaxWord)
			break;
        if((iWordsCounter) > (int)strlen(m_szWords))
                break;
        ucTemp = (unsigned char)m_szWords[iWordsCounter];
		if(ucTemp == ' ' && 0 == strcmp(GameDataSetQuery()->GetVersionInfo(), "English"))
		{
			const char* pszWord = m_szWords + iWordsCounter;
			int nWordLen = strlen(pszWord);
			int n = 1;
			while(n < nWordLen && pszWord[n] != ' ')
				n++;
			if(n + iTotalCounter > nLineEnd + nMaxWord)
			{
				nLineEnd += nMaxWord;
				iTotalCounter = nLineEnd;
				iWordsCounter++;
				continue;
			}
		}
        if(ucTemp<0x80)
		{
			if (ucTemp == '#' && iWordsCounter + 2 <= (int)strlen (m_szWords)
				&& (m_szWords[iWordsCounter+1] >='0' && m_szWords[iWordsCounter+1] <= '9')
				&& (m_szWords[iWordsCounter+2] >='0' && m_szWords[iWordsCounter+2] <= '9') )
			{
				if((iTotalCounter % nMaxWord) == (nMaxWord - 1))
                {
					iWordsCounter -= 3;
					iTotalCounter --;
					cFTemp[0] = ' ';
					cFTemp[1] = ' ';
					cFTemp[2] = ' ';
					cFTemp[3] = '\0';
                }
				else
				{
					cFTemp[0] = m_szWords[iWordsCounter];
					cFTemp[1] = m_szWords[iWordsCounter + 1];
					cFTemp[2] = m_szWords[iWordsCounter + 2];
					cFTemp[3] = '\0';
                }
				setLine[iTotalCounter / nMaxWord] += cFTemp;
                iWordsCounter +=3;
                iTotalCounter +=3;
			}
			else
            {
				cETemp[0] = m_szWords[iWordsCounter];
                cETemp[1] = '\0';
				setLine[iTotalCounter / nMaxWord] += cETemp;

                iWordsCounter ++;
                iTotalCounter ++;
			}
        }
        else
        {
                if((iTotalCounter % nMaxWord) == (nMaxWord - 1))
                {
                  iWordsCounter -= 2;
                  iTotalCounter --;
                  cCTemp[0] = ' ';
                  cCTemp[1] = ' ';
                  cCTemp[2] = '\0';
                }
                else
                {
                cCTemp[0] = m_szWords[iWordsCounter];
                cCTemp[1] = m_szWords[iWordsCounter + 1];
                cCTemp[2] = '\0';
                }
				setLine[iTotalCounter / nMaxWord] += cCTemp;

                iWordsCounter += 2;
                iTotalCounter += 2;
        }
       }
	for(int i = 0; i < 20; i++)
	{
		if(setLine[i].size() == 0)
			break;
		::ShowEmotionText(posPic.x, posPic.y + i * (m_objFontSize.iHeight+4), _COLOR_WORDS, setLine[i].c_str(),
			GameDataSetQuery()->QueryInterface(0), 22, 22, NULL, 12, 1);
	}
}
int ShowEmotionText(int iPosX, int iPosY, DWORD dwColor, const char* pszString, void* pIcons, int nIconWidth, int nIconHeight, const char* pszFont, int nFontSize, int nShow)
{
	if(!pszString)
		return 0;
	dwColor |= 0xFF000000;
	int nX = iPosX;
	int nY = iPosY;
	int nLen = strlen(pszString);
	int nOffsetY = (UINT)(nIconHeight - nFontSize) / 2;
	for(int i = 0; i < nLen; i++)
	{
		char c = pszString[i];
		if(c == '\n')
		{
			nX = iPosX;
			if(nIconHeight == 22)
				nY += nFontSize/4 + nFontSize;
			else
				nY += nIconHeight + 2;
			continue;
		}
		if(c == '#' && i + 2 < nLen
			&& pszString[i+1] >= '0' && pszString[i+1] <= '9'
			&& pszString[i+2] >= '0' && pszString[i+2] <= '9')
		{
			char szNum[16] = "";
			strncpy(szNum, pszString + i + 1, 2);
			IAni* pAni = RoleDataQuery()->GetEmotionIcon(atoi(szNum), EXIGENCE_NORMAL);
			if(nShow)
			{
				if(pAni)
				{
					UINT uFrame = (::TimeGet()/200)%pAni->GetFrameAmount();
					pAni->ShowEx(uFrame, nX, nY-nOffsetY, NULL, nIconWidth, nIconHeight, 0, 0);
				}
				else
				{
					char szText[4] = {0};
					strncpy(szText, pszString, 3);
					CMyBitmap::ShowString(nX, nY, dwColor, szText, pszFont, nFontSize, false);
				}
			}
			i += 2;
			nX += nIconWidth;
			continue;
		}
		if(::IsDBCSLeadByte((BYTE)c))
		{
			char szText[3] = {pszString[i], pszString[i+1], 0};
			if(nShow && pszFont)
				CMyBitmap::ShowString(nX, nY, dwColor, szText, (char*)pszFont, nFontSize, false);
			else if(nShow == 1)
				CMyBitmap::ShowString(nX, nY, dwColor, szText, (char*)GameDataSetQuery()->GetStr(10049), nFontSize, false);
			nX += nFontSize;
			i++;
			continue;
		}
		char szText[2] = {c, 0};
		if(nShow && pszFont)
			CMyBitmap::ShowString(nX, nY, dwColor, szText, (char*)pszFont, nFontSize, false);
		else if(nShow == 1)
			CMyBitmap::ShowString(nX, nY, dwColor, szText, (char*)GameDataSetQuery()->GetStr(10049), nFontSize, false);
		nX += (int)((nFontSize + 1.0f)*0.5f);
	}
	return nX - iPosX;
}
void CutText(std::string str, int nWidth, std::vector<std::string>* psetLine)
{
	struct
	{
		char	strText[256];
		char	strTemp[256];
		int		nCharIndex[64];
	} frame = { { 0 }, { 0 }, { 0 } };
	int nLineWidth = nWidth * 2;
	int nDescLine = 0;
	int nSingle = 0;
	int nLineNum = 0;
	strcpy(frame.strText, str.c_str());
	UINT i = 0;
	for (i = 0; i < strlen(frame.strText) && nDescLine < 63; i++)
	{
		if (CMyBitmap::IsDBCSLeadByte(frame.strText, i))
		{
			nLineNum += 2;
			i++;
			if (nLineNum > nLineWidth)
				i -= 2;
		}
		else
		{
			nSingle++;
			nLineNum++;
		}
		if (nLineNum >= nLineWidth || frame.strText[i] == '\n')
		{
			if (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0)
			{
				for (int j = i; j > frame.nCharIndex[nDescLine]; j--)
				{
					if (frame.strText[j] == ' ')
					{
						i = j;
						break;
					}
				}
			}
			int nIndex;
			if (nLineNum >= nLineWidth && nSingle % 2 != 0)
				nIndex = i - nLineNum + nLineWidth + 2;
			else
				nIndex = i + 1;
			nDescLine++;
			nLineNum = 0;
			nSingle = 0;
			frame.nCharIndex[nDescLine] = nIndex;
		}
	}
	if (nLineNum < nLineWidth && nLineNum != 0)
	{
		nDescLine++;
		frame.nCharIndex[nDescLine] = i;
	}
	memset(frame.strTemp, 0, sizeof(frame.strTemp));
	for (int k = 0; k < nDescLine; k++)
	{
		int nLen = frame.nCharIndex[k + 1] - frame.nCharIndex[k];
		strncpy(frame.strTemp, frame.strText + frame.nCharIndex[k], nLen);
		frame.strTemp[nLen] = 0;
		if (frame.strTemp[nLen - 2] == '\r' && frame.strTemp[nLen - 1] == '\n')
			frame.strTemp[nLen - 2] = 0;
		psetLine->push_back(std::string(frame.strTemp));
	}
}
