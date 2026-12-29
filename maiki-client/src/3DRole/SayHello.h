#ifndef _SAYHELLO_H
#define _SAYHELLO_H

#include "windows.h"
#include "basefunc.H"
#include <string>
#include <vector>

class CSayHello
{
	friend struct SayHelloProbe;
public:
	CSayHello();
	~CSayHello();

private:
	char	m_szWords[512];
	int		m_iX, m_iY, m_iDir;
	CMySize	m_objFontSize;
	DWORD	m_dwTimeStart;
	int		m_iOff;
	bool	m_bEmotion;
	DWORD	m_dwShowTime;
	float	m_fScale;

private:
	int  DrawHelloBox(int nType);
	void ShowHelloWords(int nPosY, int nType);

public:
	void ShowWords(int iScrX, int iScrY, int iDir, int nType = 0);
	void SetWords(const char* pszWords, DWORD dwShowTime = 6000, float fScale = 1.0f);
};

int ShowEmotionText(int iPosX, int iPosY, DWORD dwColor, const char* pszString, void* pIcons, int nIconWidth, int nIconHeight, const char* pszFont, int nFontSize, int nShow);

void CutText(std::string str, int nWidth, std::vector<std::string>* psetLine);
#endif
