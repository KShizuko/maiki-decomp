#ifndef _2DMAPCASTLEITEM_H
#define _2DMAPCASTLEITEM_H
#include "2DMapObj.h"
#include <string>
class C2DMapCastleItem : public C2DMapObj
{
public:
	C2DMapCastleItem();
	virtual ~C2DMapCastleItem();

private:
	std::string	m_strAniFile;
	std::string	m_strAniTitle;
	CMyPos		m_posOffset;
	int			m_nData3C;
	DWORD		m_dwFrameInterval;
	DWORD		m_dwTimeBegin;
	int			m_nFrameIndex;
	CMySize		m_sizeBase;
	friend struct MapCastleItemProbe;

public:
	void	Show		(void* pInfo);
	void	Process		(void* pInfo);
	int		GetObjType	();
	void	GetBase		(CMySize& infoSize);
	void	SetBase		(CMySize infoSize);
	BOOL	IsFocus		();

public:
	BOOL	Create		(const char* pszAniFile, const char* pszAniTitle);
	void	SetOffset	(int nOffsetX, int nOffsetY);
	CMyPos	GetOffset	();
	void	SetData3C	(int nData);
};

#endif
