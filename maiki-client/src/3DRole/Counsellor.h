#if !defined(AFX_COUNSELLOR_H__INCLUDED_)
#define AFX_COUNSELLOR_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <vector>
#include <string>
#include "MyGameDataImp.h"

struct COUNSELLOR_INFO
{
	int				nType;
	OBJID			idEudemon;
	DWORD			dwData8;
	DWORD			dwData0C;
	unsigned char	ucData10;
	int				nStar;
	DWORD			dwTime;
	unsigned char	ucLevel;
	std::string		strName;
};
typedef std::vector<COUNSELLOR_INFO*>	VECTOR_COUNSELLOR;

struct COUNSELLOR_SHOW
{
	int				nPosX;
	int				nPosY;
	std::string		strAni;
	int				nOffsetX;
	float			fValue;
	bool			bFloat;
	bool			bPercent;
};

class CCounsellor
{
public:
	CCounsellor();
	~CCounsellor();

	static CCounsellor*	GetInstance	();
	static void			Destroy		();

	enum { KIND_AMOUNT = 11 };
	enum { STATE_LOCKED = 0, STATE_TIP = 1, STATE_FREE = 2, STATE_ACTIVE = 3, STATE_NONE = 4 };

public:
	virtual void				Init			();
	virtual int					GetState		(int nKind, std::string& strTip);
	virtual void				AddInfo			(COUNSELLOR_INFO* pInfo);
	virtual void				DelInfo			(OBJID idEudemon);
	virtual COUNSELLOR_INFO*	GetInfo			(OBJID idEudemon);
	virtual COUNSELLOR_INFO*	GetInfoByIndex	(int nIndex);
	virtual void				ClearInfo		();
	virtual void				SetInfo			(COUNSELLOR_INFO* pInfo);
	virtual void				AddActive		(COUNSELLOR_INFO* pInfo);
	virtual void				SetActive		(COUNSELLOR_INFO* pInfo);
	virtual void				DelActive		(OBJID idEudemon);
	virtual void				ClearActive		();
	virtual COUNSELLOR_INFO*	GetActive		(OBJID idEudemon);
	virtual COUNSELLOR_INFO*	GetActiveByKind	(int nKind);
	virtual BOOL				Jump			(int nPosX, int nPosY);
	virtual void				SetJumpTimes	(int nMirrorTimes, int nTimes);
	virtual void				ShowJump		();
	virtual const char*			GetKindName		(int nKind);
	virtual void				ShowKind		(int nKind, int nPosX, int nPosY, int nMode);
	virtual void				ShowValue		(int nKind, COUNSELLOR_SHOW* pShow, int nMode);
	virtual BOOL				GetShow			(COUNSELLOR_INFO* pInfo, COUNSELLOR_SHOW* pShow, int nMode);
	virtual const char*			GetTip			(COUNSELLOR_INFO* pInfo);
	virtual void				CountState		(int* pnActive, int* pnOpen);
	virtual void				GetPotencyData	(std::vector<std::pair<int, int> >& setData);
	virtual int					GetPotency		();
	virtual bool				IsKind			(COUNSELLOR_INFO* pInfo, int nKind);
	virtual bool				CanAppoint		(int nKind);
	virtual bool				IsAllAppointed	();
	virtual int					GetLimit		(int nKind);

private:
	BOOL	IsSpecialRegion	(int nPosX, int nPosY);
	BOOL	IsMarket		(int nPosX, int nPosY);
	void	GetJumpTimes	(int* pnTimes, int* pnMaxTimes);

private:
	VECTOR_COUNSELLOR	m_setInfo;
	VECTOR_COUNSELLOR	m_setActive;
	int					m_nTimes;
	int					m_nMirrorTimes;
	DWORD				m_dwJumpTime;
	std::string			m_strTip;
	int					m_nLimit[KIND_AMOUNT];
	OBJID				m_idName[KIND_AMOUNT];
	OBJID				m_idLabel[KIND_AMOUNT];
	OBJID				m_idOffset[KIND_AMOUNT];
};

CCounsellor*	CounsellorQuery();
void			CounsellorDestroy();

#endif
