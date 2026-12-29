#if !defined(AFX_INSTRUCT_H__INCLUDED_)
#define AFX_INSTRUCT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <vector>
#include <string>
#include "MyGameDataImp.h"

class CPlayer;

class CInstruct
{
	friend struct InstructProbe;
public:
	CInstruct();
	~CInstruct();

	static CInstruct*	GetInstance();

public:
	virtual void			ResetData08		();
	virtual void			SetData04		(BYTE ucData);
	virtual BYTE			GetData04		();
	virtual void			SetData08		(DWORD dwData);
	virtual DWORD			GetData08		();
	virtual void			Reset			();
	virtual void			Process			();
	virtual DWORD			GetData1C		();
	virtual void			SetData1C		(DWORD dwData);
	virtual void			SetData10		(DWORD dwData);
	virtual void			SetFlag			(DWORD dwFlag, int nOp);
	virtual BOOL			TestFlag		(DWORD dwFlag);
	virtual DWORD			GetData10		();
	virtual int				GetExtraTimes	();
	virtual void			GetExtraTimesInfo(int* pnVipTimes, int* pnTitleTimes);
	virtual void			DelName			(const char* pszName);
	virtual void			SetData2C		(int nData);
	virtual int				GetData2C		();
	virtual int				GetLegionTimes	();
	virtual void			ClearName		();
	virtual void			AddName			(const char* pszName);
	virtual std::string		GetNameByIndex	(int nIndex);
	virtual int				GetNameAmount	();
	virtual bool			IsNameIn		(const char* pszName);
	virtual OBJID			GetData24		();
	virtual OBJID			GetData28		();
	virtual void			SetData30		(DWORD dwData30, DWORD dwData34, DWORD dwData38, std::string str);
	virtual void			GetData30		(DWORD* pData30, DWORD& dwData38, std::string& str);
	virtual void			SetData4C		(int nData);
	virtual int				GetData4C		();
	virtual void			SetData50		(int nData);
	virtual int				GetData50		();
	virtual void			GetData4CInfo	(DWORD* pData, int* pnData54, float* pfRate);
	virtual void			SetData68		(int nSeconds);
	virtual int				GetData68		();
	virtual BOOL			TestPlayer		(CPlayer* pPlayer, int nType);
	virtual void			SendMsgName96	(OBJID id);
	virtual void			SendMsgName97	(OBJID id);
	virtual void			SendMsgName95	();
	virtual void			SendMsgName98	();
	virtual void			ShowInstruct	(OBJID idPlayer, OBJID idTarget);
	virtual void			SetData88		(BYTE ucData);
	virtual BYTE			GetData88		();
	virtual int				GetInfoA8Amount	();
	virtual InstructInfo*	GetInfoA8ByIndex(int nIndex);
	virtual VEC_INSTRUCTINFO*	GetInfoA8Set();
	virtual int				GetInfo98Amount	();
	virtual InstructInfo*	GetInfo98ByIndex(int nIndex);
	virtual VEC_INSTRUCTINFO*	GetInfo98Set();
	virtual int				GetInfoB8Amount	();
	virtual InstructInfo*	GetInfoB8ByIndex(int nIndex);
	virtual VEC_INSTRUCTINFO*	GetInfoB8Set();
	virtual int				GetInfoC8Amount	();
	virtual InstructInfo*	GetInfoC8ByIndex(int nIndex);
	virtual bool			HasInfoC8		();
	virtual int				GetLotteryLeft	();
	virtual void			SetMask8C		(DWORD dwMask);
	virtual void			SetMask90		(DWORD dwMask);
	virtual void			SetMask94		(DWORD dwMask);
	virtual int				GetMask90Digit	(int nIndex);
	virtual BYTE			GetData71		();
	virtual void			SetData71		(BYTE ucData);
	virtual void			SetData74		(DWORD dwData);
	virtual DWORD			GetData74		();
	virtual void			ProcessPlayers	();
	virtual void			ProcessData68	();
	virtual void			ProcessInstruct	();
	virtual void			ProcessData4C	();
	virtual void			SetData28		(OBJID id);
	virtual void			ClearInfo		();
	virtual void			LoadMask8C		(DWORD dwMask);
	virtual void			LoadMask90		(DWORD dwMask);
	virtual void			LoadMask94		(DWORD dwMask);

private:
	bool			CheckInfo		(InstructInfo* pInfo);
	void			BuildInfoC8		();
	InstructInfo*	FindInfo		(const VEC_INSTRUCTINFO* pSet);

private:
	BYTE				m_ucData04;
	DWORD				m_dwData08;
	DWORD				m_dwFlag;
	DWORD				m_dwData10;
	int					m_nVipTimes;
	int					m_nTitleTimes;
	DWORD				m_dwData1C;
	DWORD				m_dwData20;
	OBJID				m_idTarget;
	OBJID				m_idTeacher;
	int					m_nData2C;
	DWORD				m_dwData30, m_dwData34, m_dwData38;
	std::string			m_strData3C;
	int					m_nData4C;
	int					m_nData50;
	int					m_nData54;
	DWORD				m_dwTime58;
	DWORD				m_dwTime5C;
	DWORD				m_dwTime60;
	BYTE				m_bShowBy;
	int					m_nData68;
	DWORD				m_dwTime6C;
	BYTE				m_bData70;
	BYTE				m_ucData71;
	DWORD				m_dwData74;
	std::vector<std::string>	m_setName;
	BYTE				m_ucData88;
	DWORD				m_dwMask8C;
	DWORD				m_dwMask90;
	DWORD				m_dwMask94;
	BYTE				m_ucDigit8C[32];
	BYTE				m_ucDigit90[10];
	BYTE				m_ucDigit94[10];
	VEC_INSTRUCTINFO	m_setInfo98;
	VEC_INSTRUCTINFO	m_setInfoA8;
	VEC_INSTRUCTINFO	m_setInfoB8;
	VEC_INSTRUCTINFO	m_setInfoC8;
};

CInstruct*	InstructQuery	();

#endif
