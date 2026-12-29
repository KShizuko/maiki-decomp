#ifndef AUTHCODER_H
#define AUTHCODER_H

#include <windows.h>
#include <map>
#include <vector>

struct AUTHCODE_DATA
{
	int		v[4];
};

class CAuthCoder
{
public:
	CAuthCoder()					{}
	virtual ~CAuthCoder();	void	Release()	{ delete this; }
	bool	Init();
	DWORD	GetCode(DWORD key, DWORD idUser);
	DWORD	GetRandKey();

protected:
	typedef std::map<DWORD, AUTHCODE_DATA>	MAP_DATA;
	MAP_DATA			m_mapData;
	std::vector<DWORD>	m_setKey;
};

int		AuthCodeMix		(int n);

#endif
