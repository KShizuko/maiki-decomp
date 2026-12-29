#if !defined(AFX_CORPSWAR_H__INCLUDED_)
#define AFX_CORPSWAR_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <vector>
#include <deque>
#include <string>

struct CORPSWAR_CMD
{
	DWORD		dwCommand;
	DWORD		dwData;
};
typedef std::deque<CORPSWAR_CMD>	DEQUE_CORPSWARCMD;

struct CORPSWAR_RANK
{
	DWORD			dwData;
	std::string		strName;
};

struct CORPSWAR_MEMBER
{
	OBJID		id;
	DWORD		dwData;
	DWORD		dwPosX;
	DWORD		dwPosY;
};
typedef std::vector<CORPSWAR_MEMBER>	VECTOR_CORPSWARMEMBER;

struct CORPSWAR_TEXT
{
	int				nPosX;
	int				nPosY;
	DWORD			dwColor;
	std::string		strText;
};
typedef std::vector<CORPSWAR_TEXT>	VECTOR_CORPSWARTEXT;

typedef std::vector<std::string>	VECTOR_CORPSWARSTRING;
typedef std::deque<std::string>		DEQUE_CORPSWARSTRING;

class ICorpsWar
{
public:
	virtual void			SetLandId			(OBJID id)							= 0;
	virtual OBJID			GetLandId			()									= 0;
	virtual bool			GetData04			()									= 0;
	virtual void			SetData04			(bool bData)						= 0;
	virtual void			SetLandName			(const char* pszName)				= 0;
	virtual char*			GetLandName			()									= 0;
	virtual void			SetPoleName			(const char* pszName)				= 0;
	virtual char*			GetPoleName			()									= 0;
	virtual void			SetPoleId			(OBJID id)							= 0;
	virtual OBJID			GetPoleId			()									= 0;
	virtual void			Join				()									= 0;
	virtual void			Start				()									= 0;
	virtual void			End					()									= 0;
	virtual void			Show				()									= 0;
	virtual void			SetSynRank			(int nIndex, DWORD dwData, const char* pszName)	= 0;
	virtual void			SendAction0A		()									= 0;
	virtual void			AddRequest			(OBJID id)							= 0;
	virtual void			ProcessCmd			()									= 0;
	virtual void			DelRequest			(OBJID id)							= 0;
	virtual void			AnswerA				(int nMode, DWORD dwData)			= 0;
	virtual void			AnswerB				(int nMode, DWORD dwData)			= 0;
	virtual BOOL			IsCmdEmpty			()									= 0;
	virtual void			Reset				()									= 0;
	virtual int				GetState			()									= 0;
	virtual void			ClearSynRank		()									= 0;
	virtual bool			Revive				()									= 0;
	virtual void			ProcessRevive		()									= 0;
	virtual void			StartRevive			(DWORD dwData, bool bDataBE, bool bDataBD)	= 0;
	virtual void			SetDataC4			(DWORD dwData)						= 0;
	virtual DWORD			GetDataC4			()									= 0;
	virtual void			SetExp				(__int64 i64Exp)					= 0;
	virtual void			SetGold				(__int64 i64Gold)					= 0;
	virtual __int64			GetExp				()									= 0;
	virtual __int64			GetGold				()									= 0;
	virtual const char*		GetText154			()									= 0;
	virtual DWORD			GetData164			()									= 0;
	virtual DWORD			GetKill				()									= 0;
	virtual void			SetKill				(DWORD dwKill)						= 0;
	virtual void			GetData170			(DWORD* pdwData170, DWORD* pdwData174)	= 0;
	virtual void			SetData170			(DWORD dwData170, DWORD dwData174)	= 0;
	virtual DWORD			GetGold16C			()									= 0;
	virtual void			SetGold16C			(DWORD dwGold)						= 0;
	virtual void			SetDataE8			(DWORD dwData)						= 0;
	virtual void			SetDataEC			(DWORD dwData)						= 0;
	virtual void			GetDataE8			(DWORD* pdwData, DWORD* pdwMax)		= 0;
	virtual void			GetDataEC			(DWORD* pdwData, DWORD* pdwMax)		= 0;
	virtual void			SetData198			(DWORD dwData)						= 0;
	virtual DWORD			GetData198			()									= 0;
	virtual int				GetName178Amount	()									= 0;
	virtual void			ClearName178		()									= 0;
	virtual void			AddName178			(const char* pszName)				= 0;
	virtual const char*		GetName178			(int nIndex)						= 0;
	virtual int				GetName188Amount	()									= 0;
	virtual void			ClearName188		()									= 0;
	virtual void			AddName188			(const char* pszName)				= 0;
	virtual const char*		GetName188			(int nIndex)						= 0;
	virtual CORPSWAR_RANK*	GetHeroSynRank		(int* pnIndex)						= 0;
	virtual CORPSWAR_RANK*	GetSynRank			(int nIndex)						= 0;
	virtual void			SetPlayerRank		(int nIndex, DWORD dwData, const char* pszName)	= 0;
	virtual void			ClearPlayerRank		()									= 0;
	virtual CORPSWAR_RANK*	GetHeroPlayerRank	(int* pnIndex)						= 0;
	virtual CORPSWAR_RANK*	GetPlayerRank		(int nIndex)						= 0;
	virtual void			SetText154			(const char* pszText, DWORD dwData)	= 0;
	virtual void			QueryLand			()									= 0;
	virtual void			SetCountDown		(DWORD dwSecond)					= 0;
	virtual DWORD			GetCountDown		()									= 0;
	virtual void			QueryName178		(OBJID id)							= 0;
	virtual void			QueryName188		()									= 0;
	virtual void			SendAction0F		()									= 0;
	virtual int				GetResult			()									= 0;
	virtual void			Query				()									= 0;
	virtual void			ClearTip			()									= 0;
	virtual void			AddTip				(std::string strTip)				= 0;
	virtual DEQUE_CORPSWARSTRING*	GetTipSet	()									= 0;
	virtual void			SetData1DC			(DWORD dwData)						= 0;
	virtual DWORD			GetData1DC			()									= 0;
	virtual void			SetSide				(OBJID id)							= 0;
	virtual OBJID			GetSide				()									= 0;
	virtual void			ShowResult			()									= 0;
	virtual int				GetResultShow		()									= 0;
	virtual void			SetResultShow		(int nShow)							= 0;
	virtual void			SendMsgNameC8		()									= 0;
	virtual int				GetMemberAmount		()									= 0;
	virtual CORPSWAR_MEMBER*	GetMemberByIndex	(USHORT usIndex)				= 0;
	virtual void			ClearMember			()									= 0;
	virtual void			AddMember			(const CORPSWAR_MEMBER* pMember)	= 0;
	virtual void			SetMemberPos		(OBJID id, DWORD dwPosX, DWORD dwPosY)	= 0;
	virtual void			ResetRevive			()									= 0;
	virtual void			Process				()									= 0;
	virtual void			ProcessMember		()									= 0;
};

class CCorpsWar : public ICorpsWar
{
public:
	CCorpsWar();
	~CCorpsWar();

	static ICorpsWar*	GetInstance	();
	static void			Destroy		();

public:
	virtual void			SetLandId			(OBJID id);
	virtual OBJID			GetLandId			();
	virtual bool			GetData04			();
	virtual void			SetData04			(bool bData);
	virtual void			SetLandName			(const char* pszName);
	virtual char*			GetLandName			();
	virtual void			SetPoleName			(const char* pszName);
	virtual char*			GetPoleName			();
	virtual void			SetPoleId			(OBJID id);
	virtual OBJID			GetPoleId			();
	virtual void			Join				();
	virtual void			Start				();
	virtual void			End					();
	virtual void			Show				();
	virtual void			SetSynRank			(int nIndex, DWORD dwData, const char* pszName);
	virtual void			SendAction0A		();
	virtual void			AddRequest			(OBJID id);
	virtual void			ProcessCmd			();
	virtual void			DelRequest			(OBJID id);
	virtual void			AnswerA				(int nMode, DWORD dwData);
	virtual void			AnswerB				(int nMode, DWORD dwData);
	virtual BOOL			IsCmdEmpty			();
	virtual void			Reset				();
	virtual int				GetState			();
	virtual void			ClearSynRank		();
	virtual bool			Revive				();
	virtual void			ProcessRevive		();
	virtual void			StartRevive			(DWORD dwData, bool bDataBE, bool bDataBD);
	virtual void			SetDataC4			(DWORD dwData);
	virtual DWORD			GetDataC4			();
	virtual void			SetExp				(__int64 i64Exp);
	virtual void			SetGold				(__int64 i64Gold);
	virtual __int64			GetExp				();
	virtual __int64			GetGold				();
	virtual const char*		GetText154			();
	virtual DWORD			GetData164			();
	virtual DWORD			GetKill				();
	virtual void			SetKill				(DWORD dwKill);
	virtual void			GetData170			(DWORD* pdwData170, DWORD* pdwData174);
	virtual void			SetData170			(DWORD dwData170, DWORD dwData174);
	virtual DWORD			GetGold16C			();
	virtual void			SetGold16C			(DWORD dwGold);
	virtual void			SetDataE8			(DWORD dwData);
	virtual void			SetDataEC			(DWORD dwData);
	virtual void			GetDataE8			(DWORD* pdwData, DWORD* pdwMax);
	virtual void			GetDataEC			(DWORD* pdwData, DWORD* pdwMax);
	virtual void			SetData198			(DWORD dwData);
	virtual DWORD			GetData198			();
	virtual int				GetName178Amount	();
	virtual void			ClearName178		();
	virtual void			AddName178			(const char* pszName);
	virtual const char*		GetName178			(int nIndex);
	virtual int				GetName188Amount	();
	virtual void			ClearName188		();
	virtual void			AddName188			(const char* pszName);
	virtual const char*		GetName188			(int nIndex);
	virtual CORPSWAR_RANK*	GetHeroSynRank		(int* pnIndex);
	virtual CORPSWAR_RANK*	GetSynRank			(int nIndex);
	virtual void			SetPlayerRank		(int nIndex, DWORD dwData, const char* pszName);
	virtual void			ClearPlayerRank		();
	virtual CORPSWAR_RANK*	GetHeroPlayerRank	(int* pnIndex);
	virtual CORPSWAR_RANK*	GetPlayerRank		(int nIndex);
	virtual void			SetText154			(const char* pszText, DWORD dwData);
	virtual void			QueryLand			();
	virtual void			SetCountDown		(DWORD dwSecond);
	virtual DWORD			GetCountDown		();
	virtual void			QueryName178		(OBJID id);
	virtual void			QueryName188		();
	virtual void			SendAction0F		();
	virtual int				GetResult			();
	virtual void			Query				();
	virtual void			ClearTip			();
	virtual void			AddTip				(std::string strTip);
	virtual DEQUE_CORPSWARSTRING*	GetTipSet	();
	virtual void			SetData1DC			(DWORD dwData);
	virtual DWORD			GetData1DC			();
	virtual void			SetSide				(OBJID id);
	virtual OBJID			GetSide				();
	virtual void			ShowResult			();
	virtual int				GetResultShow		();
	virtual void			SetResultShow		(int nShow);
	virtual void			SendMsgNameC8		();
	virtual int				GetMemberAmount		();
	virtual CORPSWAR_MEMBER*	GetMemberByIndex	(USHORT usIndex);
	virtual void			ClearMember			();
	virtual void			AddMember			(const CORPSWAR_MEMBER* pMember);
	virtual void			SetMemberPos		(OBJID id, DWORD dwPosX, DWORD dwPosY);
	virtual void			ResetRevive			();
	virtual void			Process				();
	virtual void			ProcessMember		();
	virtual void			ShowText			(int nBottom, int nPosX, int nPosY, const VECTOR_CORPSWARTEXT* pSetText, int nWidth);
	virtual bool			FindDeadEudemon		();

private:
	bool					m_bData04;
	OBJID					m_idLand;
	OBJID					m_idPole;
	char					m_szLand[16];
	char					m_szPole[16];
	int						m_nState;
	std::vector<OBJID>		m_setRequest;
	DEQUE_CORPSWARCMD		m_setCmd;
	CORPSWAR_RANK			m_setSynRank[3];
	DWORD					m_dwResultShowTime;
	bool					m_bResultShowTime;
	DWORD					m_dwReviveTime;
	bool					m_bRevive;
	bool					m_bReviveBD;
	bool					m_bReviveBE;
	DWORD					m_dwReviveItem;
	DWORD					m_dwDataC4;
	__int64					m_i64Exp;
	__int64					m_i64Gold;
	VECTOR_CORPSWARMEMBER	m_setMember;
	DWORD					m_dwDataE8;
	DWORD					m_dwDataEC;
	CORPSWAR_RANK			m_setPlayerRank[5];
	std::string				m_strText154;
	DWORD					m_dwData164;
	DWORD					m_dwKill;
	DWORD					m_dwGold16C;
	DWORD					m_dwData170;
	DWORD					m_dwData174;
	VECTOR_CORPSWARSTRING	m_setName178;
	VECTOR_CORPSWARSTRING	m_setName188;
	DWORD					m_dwData198;
	DWORD					m_dwCountDown;
	DWORD					m_dwCountDownTime;
	DWORD					m_dwData1A4;
	int						m_nResult;
	DEQUE_CORPSWARSTRING	m_setTip;
	DWORD					m_dwData1DC;
	OBJID					m_idSide;
	DWORD					m_dwQueryTime;
	int						m_nResultShow;
};

ICorpsWar*	CorpsWarQuery	();
void		CorpsWarDestroy	();

#endif
