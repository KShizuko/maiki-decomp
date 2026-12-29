#if !defined(MK_BIZPARTNER_H)
#define MK_BIZPARTNER_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "GameObj.h"
#include "GameData.h"
#include "TimeOut.h"
#include "AutoLink.h"
enum PARTNERDATA
{
	PARTNERDATA_Id = 0,
	PARTNERDATA_UserId,
	PARTNERDATA_PartnerId,
	PARTNERDATA_PartnerName,
	PARTNERDATA_Date,
	PARTNERDATA_MAX,
};
char	szPartnerTable[];
typedef	CGameData<PARTNERDATA, szPartnerTable, szID>		CPartnerData;

#include "T_SingleMap.h"
const int	MAX_PARTNER_AMOUNT		= 20;
const int	PARTNER_PROBATION_HOURS	= 72;
struct PARTNERINFO
{
	OBJID	idPartner;
	int		nHoursLeft;
	DWORD	dwLookFace;
	char	szName[_MAX_NAMESIZE];
	bool	bOnline;
};
class CUser;
class CPartner : public CGameObj
{
public:
	virtual OBJID	GetID()			{ CHECKF(m_pData); return m_pData->GetInt(PARTNERDATA_PartnerId); }
	virtual ULONG	ReleaseByOwner()	{ delete this; return 0; }
public:
	static CPartner*	CreateNew	(PROCESS_ID idProcess)	{ CPartner* pPartner = new CPartner; if(pPartner) pPartner->m_idProcess = idProcess; return pPartner; }
protected:
	CPartner();
	virtual ~CPartner();
public:
	bool	Create			(IRecordset* pRes);
	bool	Create			(OBJID idUser, OBJID idTarget, LPCTSTR lpszName, DWORD dwDate);
	LPCTSTR	GetStr			(int idx);
	int		GetInt			(int idx);
	bool	SetInt			(int idx, int nData, bool bUpdate);
	bool	GetInfo			(PARTNERINFO* pInfo);
	static int	HoursLeft	(DWORD dwDate, DWORD dwNow);
	bool	IsFormal		();
	bool	DeleteRecord	();	bool	IsLeaveWordEnable	()	{ return m_tLeaveWord.ToNextTime(60); }
protected:
	CPartnerData*	m_pData;
	CTimeOut		m_tLeaveWord;
	PROCESS_ID		m_idProcess;
protected:
	MYHEAP_DECLARATION(s_heap)
};
typedef	CSingleMap<CPartner>	CPartnerSet;
class CBizPartner
{
public:
	bool	IsPartner(OBJID idPartner);
	CPartnerSet*	QueryPartnerSet()	{ CHECKF(m_pPartnerSet); return m_pPartnerSet; }
public:
	CBizPartner();
	virtual void	Release()	{ delete this; }
	virtual ~CBizPartner();
	bool		Create				(PROCESS_ID idProcess, CUser* pUser);
	void		ClearPartners		();
	bool		AddPartner			(CUser* pTarget);
	bool		DelPartner			(OBJID idPartner);
	bool		HasPartner			(OBJID idPartner);
	CPartner*	GetPartner			(OBJID idPartner);
	CPartner*	FindPartnerByName	(LPCTSTR lpcszName);
	void		CheckPartners		(bool bSynchro);
	bool		CheckFormalById		(OBJID idPartner, bool bSynchro);
	bool		CheckFormal			(CPartner* pPartner, bool bSynchro);
	void		OnTimer				();
	bool		GetPartnerInfo		(OBJID idPartner, PARTNERINFO* pInfo);
	void		SendAll				(CUser* pUser);
	void		SendInfo			(CUser* pUser, OBJID idPartner);
	void		SendPartnerInfo		(CUser* pUser, PARTNERINFO& info);
	void		BroadcastOnline		(bool bOnline);
	void		BeforeDelRole		();
protected:
	CAutoLink<CUser>	m_pOwner;
	CPartnerSet*		m_pPartnerSet;
	CTimeOut			m_tCheck;
	PROCESS_ID			m_idProcess;
};

#endif
