#if !defined(AFX_FRIEND_H__175B4F68_F766_4995_9E8A_414301B232E2__INCLUDED_)
#define AFX_FRIEND_H__175B4F68_F766_4995_9E8A_414301B232E2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"

class CFriend
{
	friend struct FriendProbe;
public:
	CFriend();
	virtual ~CFriend();

private:
	DWORD	m_dwData04;
	int		m_nData08;
	OBJID	m_idFriend;
	char	m_szName[_MAX_NAMESIZE];
	BOOL	m_bFlagOnline;
	BOOL	m_bFlagNewMsg;

	DWORD	m_dwFace;
	DWORD	m_dwLevel;
	DWORD	m_dwProfessional;
	int		m_nPK;
	DWORD	m_IDSyndicate;
	USHORT	m_usRank;
	char	m_szMate[_MAX_NAMESIZE];
	DWORD	m_dwLook;
	DWORD	m_dwRace;
	UCHAR   m_ucNobilityRank;
	DWORD	m_dwExtra;
	UCHAR	m_ucData60;
	DWORD	m_dwData64;
	DWORD	m_dwData68;
	DWORD	m_dwData6C;
public:
	static CFriend* CreateNew(OBJID id, char* pszName, DWORD dwLookFace, BOOL m_bFlagOnline);
	OBJID	GetID(){return m_idFriend;}
	char*	GetName(){return m_szName;}
	BOOL	IsOnline(){return m_bFlagOnline;}
	BOOL	HaveNewMsg(){return m_bFlagNewMsg;}

	DWORD	GetProfessional();
	DWORD	GetRace();
	DWORD	GetLook();
	DWORD	GetFace(){return m_dwFace;}
	DWORD	GetLevel(){return m_dwLevel;}
	int		GetPK(){return m_nPK;}
	OBJID	GetSynDicateID(){return m_IDSyndicate;}
	USHORT	GetRank(){return m_usRank;}
	char*	GetMate(){return m_szMate;}
	UCHAR   GetNobilityRank(){return m_ucNobilityRank;}
	DWORD	GetExtra(){return m_dwExtra;}
	int		GetData08(){return m_nData08;}
	UCHAR	GetData60(){return m_ucData60;}
	DWORD	GetData68(){return m_dwData68;}
	char*	GetProfessionalName();
	char*	GetSyndicateName();
	char*	GetRankName();

	void	SetLook(int nLook){m_dwLook = nLook;}
	void	SetRace(int nRace){m_dwRace = nRace;}

	void	SetID(OBJID id){m_idFriend = id;}
	void	SetName(char* pszName){assert(pszName); strcpy(m_szName, pszName);}
	void	Online(){m_bFlagOnline = true;}
	void	Offline(){m_bFlagOnline = false;}
	void	SetNewMsg(BOOL bMsg){m_bFlagNewMsg = bMsg;}
	void	SetFace(DWORD dwFace){m_dwFace = dwFace;}
	void	SetLevel(DWORD dwLevel){m_dwLevel = dwLevel;}
	void	SetProfessional(DWORD dwProfessional){m_dwProfessional = dwProfessional;}
	void	SetPK(int nPK){m_nPK = nPK;}
	void	SetData68(__int64 i64Data){m_dwData68 = (DWORD)i64Data; m_dwData6C = (DWORD)(i64Data >> 32);}
	void	SetSyndicateID(OBJID idSyndicate){m_IDSyndicate = idSyndicate;}
	void	SetRank(USHORT usRank){m_usRank = usRank;}
	void	SetMate(char* pszMate){strcpy(m_szMate, pszMate);}
	void	SetNobilityRank(UCHAR ucNobilityRank){m_ucNobilityRank = ucNobilityRank;}
	void	SetExtra(DWORD dwExtra){m_dwExtra = dwExtra;}
	void	SetData08(int nData){m_nData08 = nData;}
	void	SetData60(UCHAR ucData){m_ucData60 = ucData;}
};

#include <deque>
using namespace std;
class CPlayer;
typedef deque<CFriend* >  DEQUE_FRIEND;

#endif
