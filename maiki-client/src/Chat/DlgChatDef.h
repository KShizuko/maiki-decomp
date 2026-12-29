#if !defined(MK_CHAT_DLGCHATDEF_H)
#define MK_CHAT_DLGCHATDEF_H

#include <windows.h>
#include <string.h>
#include <string>
#include <vector>

struct TIP_INFO
{
	RECT		rcItem;
	RECT		rcTip;
	std::string	strText;

	TIP_INFO()		{ this->Reset(); }
	void	Reset()	{ memset(&rcItem, 0, sizeof(rcItem)); memset(&rcTip, 0, sizeof(rcTip)); strText = ""; }
};

struct CHAT_MSG
{
	std::string	strText;
	std::string	strMsg;
	BOOL		bSelf;
};

inline void MaskMuteWords(char* pszText, std::vector<WCHAR*>& setWords)
{
	int nLen = ::MultiByteToWideChar(CP_ACP, 0, pszText, -1, NULL, 0);
	UINT uSize = nLen + 1;
	WCHAR* pszWide = new WCHAR[uSize];
	for (UINT n = 0; n < uSize; n++)
		pszWide[n] = 0;
	::MultiByteToWideChar(CP_ACP, 0, pszText, -1, pszWide, nLen);

	BOOL bFound = 0;
	for (UINT i = 0; i < setWords.size(); i++)
	{
		const WCHAR* pszWord = setWords[i];
		if (!pszWord)
			continue;

		int nTextLen = wcslen(pszWide);
		int nWordLen = wcslen(pszWord);
		if (nTextLen < nWordLen)
			continue;

		for (int j = 0; j <= nTextLen - nWordLen; j++)
		{
			int nPos[32] = { 0 };
			int k = 0;
			for (; k < nWordLen; k++)
			{
				if (pszWide[j + k] != pszWord[k] && pszWord[k] != L'*')
					break;
				if (pszWord[k] != L'*')
					nPos[k] = j + k + 1;
			}
			if (k < nWordLen)
				continue;

			bFound = 1;
			for (int m = 0; m < 32; m++)
			{
				if (nPos[m])
					pszWide[nPos[m] - 1] = L'*';
			}
		}
	}

	if (bFound)
	{
		int nSize = ::WideCharToMultiByte(CP_ACP, 0, pszWide, -1, NULL, 0, NULL, NULL);
		::WideCharToMultiByte(CP_ACP, 0, pszWide, -1, pszText, nSize, NULL, NULL);
	}
	delete[] pszWide;
}

#endif
