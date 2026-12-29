#if !defined(AFX_ZOOMNUM_H__43C6571A_40D0_4AC0_8DC8_378B7B5672C5__INCLUDED_)
#define AFX_ZOOMNUM_H__43C6571A_40D0_4AC0_8DC8_378B7B5672C5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
class C3DTextEffect;
typedef struct
{
	int nNum;
	int	nOffsetX;
	int nType;
	DWORD dwTimeBegin;
	DWORD dwColor;
	DWORD dwDelay;
	C3DTextEffect* pEffect;
}ZoomNumInfo;

#include <deque>
using namespace std;
typedef deque<ZoomNumInfo>DEQUE_ZOOMNUMINFO;

class CZoomNum
{
public:
	CZoomNum();
	virtual ~CZoomNum();

private:
	DWORD m_dwFrameTime;
	DEQUE_ZOOMNUMINFO m_setInfo;

private:
	void Destroy();

public:
	void Add(int nNum, DWORD dwColor, DWORD dwDelay, int nRandOffset, int nType);
	void Show(CMyPos posShow);
};

#endif
