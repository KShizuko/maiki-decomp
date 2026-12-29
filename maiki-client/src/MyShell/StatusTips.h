#ifndef _STATUSTIPS_H
#define _STATUSTIPS_H

#include <vector>
#include <string>
#include "3DRoleData.h"
#include "RoleEffect.h"
#include "Hero.h"
#include "StatusTip.h"

class CStatusTip1 : public CStatusTip
{
public:
	virtual void	Process			();
	virtual void	UpdateFlash		();
};

class CStatusTip2 : public CStatusTip
{
public:
	virtual void	Show			();
	virtual void	Process			();
};

class CStatusTip4 : public CStatusTip
{
public:
	virtual void	OnClick			();
};

class CStatusTip8 : public CStatusTip
{
public:
	virtual void	Process			();
};

class CStatusTip10 : public CStatusTip
{
public:
	virtual void	Show			();
	virtual void	Process			();
	virtual void	UpdateFlash		();
	virtual void	SetData			(CStatusTip* pOld);
};

class CStatusTip20 : public CStatusTip
{
public:
	virtual void	SetData			(CStatusTip* pOld);
};

class CStatusTip40 : public CStatusTip
{
public:
	CStatusTip40();
	virtual void	Show			();
	virtual void	BuildTip		();
	virtual void	OnClick			();

	bool			m_bStart;
	DWORD			m_dwStartTime;
};

class CStatusTip80 : public CStatusTip
{
public:
	CStatusTip80() : m_dwData0A0(0), m_dwData0A4(0), m_dwData1116A0(0), m_dwData1116A4(0), m_dwData0A8(0)	{}
	virtual void	Show			();
	virtual void	Process			();
	virtual void	BuildTip		();
	virtual void	OnClick			();
	virtual void	UpdateFlash		();

	DWORD			m_dwData0A0;
	DWORD			m_dwData0A4;
	DWORD			m_dwData1116A0;
	DWORD			m_dwData1116A4;
	DWORD			m_dwData0A8;
};

class CStatusTip200 : public CStatusTip
{
public:
	virtual void	Process			();
	virtual void	BuildTip		();
};

class CStatusTip400 : public CStatusTip
{
public:
	virtual void	Process			();
};

class CStatusTip800 : public CStatusTip
{
public:
	CStatusTip800() : m_dwData0A0(0)	{}
	virtual void	Show			();
	virtual void	BuildTip		();
	virtual void	UpdateFlash		();

	DWORD			m_dwData0A0;
};

class CStatusTip1000 : public CStatusTip
{
public:
	virtual void	Process			();
	virtual void	BuildTip		();

	std::string		m_strData098;
};
class CStatusTip2000 : public CStatusTip
{
public:
	virtual void	Process			();
	virtual void	BuildTip		();

	std::string		m_strData098;
};
class CStatusTip10000 : public CStatusTip
{
public:
	virtual void	Process			();
	virtual void	BuildTip		();
};
class CStatusTip20000 : public CStatusTip
{
public:
	virtual void	BuildTip		();
};
class CStatusTip80000 : public CStatusTip
{
public:
	virtual void	Process			();
};
class CStatusTip400000 : public CStatusTip
{
public:
	virtual void	Process			();
};
class CStatusTip800000 : public CStatusTip
{
public:
	virtual void	Process			();
};
class CStatusTip1000000 : public CStatusTip
{
public:
	CStatusTip1000000() : m_ucData098(0), m_dwData09C(0), m_usData0A0(0)	{}
	virtual void	Show			();
	virtual void	Process			();
	virtual void	BuildTip		();
	virtual void	OnClick			();

	BYTE			m_ucData098;
	DWORD			m_dwData09C;
	WORD			m_usData0A0;
};
class CStatusTip2000000 : public CStatusTip
{
public:
	virtual void	Show			();
	virtual void	BuildTip		();
	virtual void	OnClick			();
};
class CStatusTip4000000 : public CStatusTip
{
public:
	virtual void	Show			();
	virtual void	OnClick			();
};
class CStatusTip8000000 : public CStatusTip
{
public:
	virtual void	Process			();
};
class CStatusTip10000000 : public CStatusTip
{
public:
	virtual void	Process			();
};
class CStatusTip20000000 : public CStatusTip
{
public:
	CStatusTip20000000() : m_ucData098(0), m_ucData099(0), m_dwData09C(0xFFFFFFFF), m_dwData0A0(0)	{}
	virtual void	Show			();
	virtual void	Process			();
	virtual void	BuildTip		();
	virtual void	OnClick			();

	BYTE			m_ucData098;
	BYTE			m_ucData099;
	DWORD			m_dwData09C;
	DWORD			m_dwData0A0;
};
class CStatusTip40000000 : public CStatusTip
{
public:
	CStatusTip40000000() : m_ucData098(0)	{}
	virtual void	Show			();
	virtual void	Process			();
	virtual void	BuildTip		();
	virtual void	OnClick			();

	BYTE			m_ucData098;
};
class CStatusTip80000000 : public CStatusTip
{
public:
	virtual void	BuildTip		();
	virtual void	OnClick			();

	DWORD			m_dwData098;
	DWORD			m_dwData09C;
};
class CStatusTip400000000 : public CStatusTip
{
public:
	virtual void	Show			();
	virtual void	Process			();
	virtual void	BuildTip		();
	virtual void	OnClick			();
};
class CStatusTip800000000 : public CStatusTip
{
public:
	virtual void	BuildTip		();
};
class CStatusTip1000000000 : public CStatusTip
{
public:
	virtual void	Process			();
};
class CStatusTip2000000000 : public CStatusTip
{
public:
	virtual void	Process			();
};
class CStatusTip4000000000 : public CStatusTip
{
public:
	virtual void	Process			();
};
class CStatusTip8000000000 : public CStatusTip
{
public:
	virtual void	Process			();
};
class CStatusTip10000000000 : public CStatusTip
{
public:
	virtual void	Process			();
	virtual void	BuildTip		();
};
class CStatusTip20000000000 : public CStatusTip
{
public:
	virtual void	Process			();
	virtual void	BuildTip		();
};

class CHeroStatusTips : public CStatusTips
{
public:
	CHeroStatusTips(int nType, const char* pszName);
	virtual ~CHeroStatusTips();

	virtual void	UpdateTips		();
	virtual void	CheckHeroStatus	();

	BOOL			ReplaceTip		(__int64 i64Flag, CStatusTip* pTip);
	BOOL			ChangeStatus	(__int64 i64Old, __int64 i64New, const CHero::HeroMapValue& value);
	CStatusTip*		CreateTip		(StatusTipsInfo* pInfo, const CHero::HeroMapValue* pValue);
};

CHeroStatusTips*	HeroStatusTipsQuery		();
void				HeroStatusTipsDestroy	();

extern DWORD g_dwHistoryPage;

#endif
