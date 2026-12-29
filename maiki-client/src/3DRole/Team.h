#if !defined(AFX_TEAM_H__72157DB5_CD53_47C3_90DC_649832C0F995__INCLUDED_)
#define AFX_TEAM_H__72157DB5_CD53_47C3_90DC_649832C0F995__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include "Game3DEffectEx.h"
#include "ImageString.h"

typedef struct _TeamMemberInfo
{
	_TeamMemberInfo()	{posCell.x = posCell.y = 0; bHasPos = false;}

	char	szName[_MAX_NAMESIZE];
	OBJID	id;
	DWORD	dwFace;
	DWORD	dwMaxHp;
	DWORD	dwHp;
	BOOL	bActive;
	DWORD	m_dwQueryBegin;
	BOOL	bBeginSearch;
	DWORD	dwLook;
	USHORT	usData30, usData32;
	char	szData34[_MAX_NAMESIZE];
	UCHAR	ucNobility;
	char	szNobility[19];
	DWORD	dwData58;
	USHORT	usHeroMana;
	USHORT	usHeroData;
	__int64	nExp;
	CImageString objExp;
	CMyPos	posCell;
	BOOL	bHasPos;
	UCHAR	ucFlagB4;
	UCHAR	ucPadB9[7];
}TeamMemberInfo;

#include <deque>
using namespace std;
typedef deque<TeamMemberInfo*>DEQUE_TEAMMEMBER;

class CTeam
{
	friend struct TeamProbe;
public:
	CTeam();
	virtual ~CTeam();

private:
	DWORD	m_dwData04;
	deque<OBJID*>	m_setApply;
	DEQUE_TEAMMEMBER m_setMember;
	DWORD	m_dwTimeBegin;
	DWORD	m_dwTimeFocusBegin;
	OBJID	m_idPlayerLastApply;
	char	m_szNamePlayerLastApply[_MAX_NAMESIZE];
	BOOL	m_bClosed;
	UCHAR	m_ucExpShare;
	int		m_nFocusIndex;
	int		m_nFocusIndexFrame;
	DWORD	m_dwData94;
	int		m_nExp;
	int		m_nExpHigh;
	UCHAR	m_ucExpDraw;
	CImageString	m_objExp;

public:
	void Destroy();
	void AddMember(TeamMemberInfo* pInfo);
	void DelMember(OBJID idMember);
	TeamMemberInfo* GetMemberInfo(OBJID idMember);
	TeamMemberInfo* GetMemberInfoByIndex(int nIndex);
	int GetMemberInfoAmount();

	BOOL SetLastApplyID(OBJID idPlayer, const char* pszName = NULL);
	OBJID GetLastApplyID(){return m_idPlayerLastApply;}
	void CloseTeam(){m_bClosed = true;}
	void OpenTeam(){m_bClosed = false;}
	BOOL IsTeamClosed(){return m_bClosed;}
	char* GetLastApplyName(){return m_szNamePlayerLastApply;}

	CMyPos	m_posLeader;
	DWORD	m_dwDataE4;
public:
	static TeamMemberInfo* CreateNewMemberInfo(char* pszName, OBJID id,
						DWORD dwFace, DWORD dwHP, DWORD dwMaxHp, DWORD dwLook = 0,
						USHORT usData30 = 0, USHORT usData32 = 0, DWORD dwData58 = 0,
						const char* pszData34 = "", UCHAR ucNobility = 0);
public:
	void Process();

	int  FindApply(OBJID id);
	int  GetApplyAmount()	{return (int)m_setApply.size();}
	void ClearApply();
	BOOL SwapLeader(OBJID idMember);
	void SetMemberFlag(OBJID idMember, UCHAR ucFlag);
	void ShowExp();
	__int64 GetMemberExp(OBJID idMember);
	void SetMemberExp(OBJID idMember, __int64 i64Exp);
	void SetExp(__int64 i64Exp, BOOL bReset);
	__int64 GetExp()	{return ((__int64)m_nExpHigh << 32) | (DWORD)m_nExp;}
	void SetMemberPos(OBJID idMember, int nX, int nY, BOOL bHasPos);
	void ClearMemberExp();
private:
	void SetExpWords(__int64 i64Exp)	{m_nExp = (int)i64Exp; m_nExpHigh = (int)(i64Exp >> 32);}
};

#endif
