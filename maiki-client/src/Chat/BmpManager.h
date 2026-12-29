#if !defined(MK_CHAT_BMPMANAGER_H)
#define MK_CHAT_BMPMANAGER_H

#include <windows.h>
#include <string>
#include <vector>
#include <map>

#include "AniFile.h"

class CDib;

enum
{
	EBMP_FACEICON = 0,
	EBMP_EMOTION,
	EBMP_CHAT,
	EBMP_ITEMEMOTION,
	EBMP_MAX,
};

typedef std::map<std::string, std::vector<CDib*> >	MAP_BMP;

class CBmpManager
{
public:
	CBmpManager();
	~CBmpManager();

	void		Init();
	void		Destroy();
	int			GetEmotionAmount(int nType);
	const char*	GetEmotionTitle(int nIndex, int nType);
	const char*	GetEmotionTip(int nIndex);
	int			GetFrameAmount(const char* pszTitle, int nType);
	CDib*		GetBmp(const char* pszTitle, int nFrame, int nType);

	friend struct CBmpManagerProbe;

protected:
	void	LoadBmp(CAniFile* pAniFile, MAP_BMP* pMapBmp);
	void	ClearBmp(MAP_BMP* pMapBmp);
	void	LoadAni();
	void	ClearAllBmp();
	void	LoadEmotionTip();

protected:
	CAniFile					m_aniFile[EBMP_MAX];
	MAP_BMP						m_mapBmp[EBMP_MAX];
	std::vector<std::string>	m_setEmotionTip;
};

extern CBmpManager	g_objBmpManager;

struct BMP_KEY
{
	BYTE	byFirst;
	BYTE	bySecond;
	BYTE	byThird;
};

const char*	GetFullPath(const char* pszFile);
SIZE		GetDibSize(CDib* pDib);
HRGN		CreateDibRgn(HBITMAP hBmp, SIZE sizeBmp, BMP_KEY key);

#endif
