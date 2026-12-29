#if !defined(AFX_RADAR_H__F603F447_D77F_48B4_A419_C0DD98DD7917__INCLUDED_)
#define AFX_RADAR_H__F603F447_D77F_48B4_A419_C0DD98DD7917__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include "Ani.h"
#include "Hero.h"

enum{
		_MODE_128 = 0,
		_MODE_256 = 1,
		_MODE_512 = 2,
	};
class CRadar
{
public:
	CRadar();
	virtual ~CRadar();
public:
	void LoadNpc();
	void ShowBigMap(CMyPos posScr, OBJID idMap, CMySize sizeDlgBg);
	void Show(CMyPos posScr, OBJID idMap, int nMode);
	void ShowTip();

private:
	BOOL IsInMask(int nX, int nY, int nPosX, int nPosY);
	CMyPos AdjustPos(int nX, int nY, int nPosX, int nPosY);

	typedef struct
	{
		OBJID idMapDoc;
		CMyPos posNpc;
		int	   NpcType;
	}NpcInfo;
	vector<NpcInfo> m_setNpcInfo;

	typedef struct
	{
		int		nPosX;
		int		nPosY;
		DWORD	dwColor;
		string	strText;
	}TipInfo;
	vector<TipInfo> m_setTipInfo;
	CMyBitmap*	m_pBmpShow;
	CMyBitmap*	m_pBmpMap;
	int			m_nMaskWidth;
	int			m_nMaskHeight;
	DWORD*		m_pMaskData;

	friend struct RadarProbe;
};

#endif
