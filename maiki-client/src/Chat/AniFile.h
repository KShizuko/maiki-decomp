#if !defined(MK_CHAT_ANIFILE_H)
#define MK_CHAT_ANIFILE_H

#include <windows.h>
#include <string>
#include <vector>

struct ANI_INFO
{
	std::string					strIndex;
	std::vector<std::string>	setFrame;

	const char*	GetFrame(UINT uFrame)	{ return setFrame[uFrame % setFrame.size()].c_str(); }
};

typedef std::vector<ANI_INFO>	VECTOR_ANIINFO;

class CAniFile
{
public:
	CAniFile();
	virtual ~CAniFile();

	bool		Load(const char* pszFile);
	ANI_INFO*	Find(const char* pszIndex);
	int			GetFrameAmount(const char* pszIndex);
	const char*	GetFrame(const char* pszIndex, UINT uFrame);

	VECTOR_ANIINFO&	GetAniInfo()	{ return m_setAniInfo; }

	friend struct CAniFileProbe;

protected:
	VECTOR_ANIINFO	m_setAniInfo;
	char			m_szFileName[MAX_PATH];
};

#endif
