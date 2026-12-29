#if !defined(AFX_SCHOOLMEMBER_H__EFDFD5FF_944B_4BF9_A820_77640CD8959A__INCLUDED_)
#define AFX_SCHOOLMEMBER_H__EFDFD5FF_944B_4BF9_A820_77640CD8959A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "BaseFunc.h"
#include <string>

enum
{
		MEMBERSTATUS_OFFLINE = 0,
		MEMBERSTATUS_ONLINE,
};

class CSchoolMember
{
	friend struct SchoolMemberProbe;
public:
	CSchoolMember();
	virtual ~CSchoolMember();

private:
	OBJID	m_idMember;
	UCHAR	m_ucStatus;
	DWORD	m_dwRelation;
	char	m_szName[_MAX_NAMESIZE];
	char	m_szMate[_MAX_NAMESIZE];
	UCHAR	m_ucLevel;
	UCHAR	m_ucProfession;
	USHORT	m_usPkValue;
	UCHAR	m_ucNobilityRank;
	DWORD	m_dwSynID_Rank;
	USHORT	m_usData3C;
	DWORD	m_dwData40;
	DWORD	m_dwData44;
	UCHAR	m_ucData48;
	UCHAR	m_ucData49;
	UCHAR	m_ucData4A;
	DWORD	m_dwData4C;
	DWORD	m_dwData50;
	DWORD	m_dwData54;
	USHORT	m_usData58;
	float	m_fData5C;
	DWORD	m_dwData60;
	float	m_fData64;
	DWORD	m_dwData68;

public:
	static CSchoolMember* CreateNew(OBJID id, UCHAR ucStatus,char* pszName, UCHAR ucRelation,char* pszMate,UCHAR ucLevel,UCHAR ucProfession,USHORT usPkValue,UCHAR ucNobilityRank,DWORD dwSynID_Rank, DWORD dwData, UCHAR ucData48,
									USHORT usData3C, UCHAR ucData49, UCHAR ucData4A, DWORD dwData54, USHORT usData58);
	OBJID GetID() {return m_idMember;}
	UCHAR GetStatus() { return m_ucStatus;}
	char* GetName() {return m_szName;}
	DWORD GetRelation() {return m_dwRelation;}
	char* GetMate() {return m_szMate;}
	UCHAR GetLevel() {return m_ucLevel;}
	USHORT GetPk() {return m_usPkValue;}
	char* GetProfession() ;
	UCHAR GetNobilityRank();
	char* GetSynName();
	char* GetSynRank();
	DWORD GetData40() {return m_dwData40;}
	DWORD GetData44() {return m_dwData44;}
	UCHAR GetData48() {return m_ucData48;}
	USHORT GetData3C() {return m_usData3C;}
	UCHAR GetData49() {return m_ucData49;}
	UCHAR GetData4A() {return m_ucData4A;}
	DWORD GetData4C() {return m_dwData4C;}
	DWORD GetData50() {return m_dwData50;}
	DWORD GetData54() {return m_dwData54;}
	USHORT GetData58() {return m_usData58;}
	float GetData5C() {return m_fData5C;}
	DWORD GetData60() {return m_dwData60;}
	float GetData64() {return m_fData64;}
	DWORD GetData68() {return m_dwData68;}
	void GetData54Str(std::string& str);
	void SetID(OBJID idMember) {m_idMember=idMember;}
	void SetStatus(UCHAR ucStatus) {m_ucStatus = ucStatus;}
	void SetName(char* pszName) {strcpy(m_szName, pszName);}
	void SetRelation(UCHAR ucRelation) {DWORD setRelation[5] = {0, 4, 8, 0x10, 0x40}; m_dwRelation = setRelation[ucRelation];}
	void SetMate(char* pszMate) {strcpy(m_szMate, pszMate);}
	void SetLevel(UCHAR ucLevel) {m_ucLevel = ucLevel;}
	void SetProfession(UCHAR ucProfession) {m_ucProfession= ucProfession;}
	void SetPk(USHORT usPkValue) {m_usPkValue=usPkValue;}
	void SetNobilityRank(UCHAR ucNobilityRank) {m_ucNobilityRank= ucNobilityRank;}
	void SetSynRank(DWORD dwSynID_Rank) {m_dwSynID_Rank = dwSynID_Rank;}
	void SetData(DWORD dwData) {m_dwData44 = dwData/10000%1000; m_dwData40 = dwData%1000;}
	void SetData48(UCHAR ucData) {m_ucData48 = ucData;}
	void SetData3C(USHORT usData) {m_usData3C = usData;}
	void SetData49(UCHAR ucData) {m_ucData49 = ucData;}
	void SetData4A(UCHAR ucData) {m_ucData4A = ucData;}
	void SetData54(DWORD dwData) {m_dwData54 = dwData;}
	void SetData58(USHORT usData) {m_usData58 = usData;}
	void SetData4C(DWORD dwData4C, DWORD dwData50, DWORD dwData68);
	void SetData5C(float fData5C, DWORD dwData60, float fData64);
};
#include <deque>
using namespace std;
class CPlayer;
typedef deque<CSchoolMember* >  DEQUE_SCHOOLMEMBER;
#endif
