#if !defined(AFX_FEATUREHUB_H__INCLUDED_)
#define AFX_FEATUREHUB_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include "RoleEffect.h"
#include "Realm.h"
#include <vector>
#include <deque>
#include <map>
#include <string>
#include <new>
#include <math.h>
#include <wchar.h>

struct FEATUREHUB_ENTRY08
{
	OBJID	id;
	DWORD	dwData4;
	BOOL	bData8;
};
typedef std::vector<FEATUREHUB_ENTRY08>	VECTOR_FEATUREHUB_ENTRY08;

struct FEATUREHUB_ENTRY28
{
	OBJID		idFriend;
	DWORD		dwLook;
	BOOL		bOnline;
	std::string	strName;
	int			nData1C;
};
typedef std::vector<FEATUREHUB_ENTRY28>	VECTOR_FEATUREHUB_ENTRY28;

inline bool FeatureHubEntry28NotPositive(const FEATUREHUB_ENTRY28& info)	{ return info.nData1C <= 0; }
inline bool FeatureHubEntry28Greater(const FEATUREHUB_ENTRY28& info1, const FEATUREHUB_ENTRY28& info2)	{ return info1.nData1C > info2.nData1C; }

struct FEATUREHUB_ENTRY3C
{
	int			nKey;
	DWORD		dwData4;
};
typedef std::vector<FEATUREHUB_ENTRY3C>	VECTOR_FEATUREHUB_ENTRY3C;

struct FEATUREHUB_DATA4C
{
	int			nData4C;
	DWORD		dwData50;
};

struct FEATUREHUB_ENTRY16C
{
	int			nData0;
	UINT		uData4;
	UINT		uData8;
};

class CItem;
class CFriend;

typedef std::map<OBJID, DWORD>	MAP_FEATUREHUB_MARK;

struct FEATUREHUB_ENTRY328
{
	DWORD		dwData0;
	DWORD		dwData4;
};

struct FEATUREHUB_ENTRY384
{
	OBJID			id;
	std::string		strName;
	int				nData14;
	DWORD			dwData18;
	DWORD			dwData1C;
};
typedef std::vector<FEATUREHUB_ENTRY384*>	VECTOR_FEATUREHUB_ENTRY384;

struct FEATUREHUB_ENTRY1BC
{
	BYTE		ucData00;
	BYTE		ucPad01[3];
	int			nData04;
	DWORD		dwData08;
	UINT		uData0C;
	DWORD		dwData10;
	USHORT		usData14;
	BYTE		ucData16;
	BYTE		ucData17;
	USHORT		usData18;
	BYTE		ucData1A;
	BYTE		ucData1B;
	DWORD		dwData1C;
	char		szData20[16];
	char		szData30[16];
	DWORD		dwData40;
	int			nData44;
	UINT		uData48;
	UINT		uData4C;
	DWORD		dwData50;
	DWORD		dwData54;
};

struct FEATUREHUB_ENTRY1F4
{
	OBJID		idItem;
	DWORD		dwCount;
};
typedef std::vector<FEATUREHUB_ENTRY1F4>	VECTOR_FEATUREHUB_ENTRY1F4;

struct FEATUREHUB_RUN
{
	int			nPos;
	DWORD		dwColor;
	BYTE		ucUnderline;
};
typedef std::vector<FEATUREHUB_RUN>	VECTOR_FEATUREHUB_RUN;

inline bool FeatureHubRunLess(const FEATUREHUB_RUN& run1, const FEATUREHUB_RUN& run2)	{ return run1.nPos < run2.nPos; }

struct FEATUREHUB_ENTRY208
{
	DWORD		dwData0;
	DWORD		dwData4;
	DWORD		dwColor;
	BYTE		ucData0C;
	std::string	strKey;
};
typedef std::vector<FEATUREHUB_ENTRY208>	VECTOR_FEATUREHUB_ENTRY208;

struct FEATUREHUB_MEMBER
{
	OBJID		id;
	DWORD		dwData4;
	bool		bOnline;
	std::string	strName;
	int			nData1C;
	float		fData20;
	float		fData24;
	int			nData28;
};
typedef std::vector<FEATUREHUB_MEMBER*>	VECTOR_FEATUREHUB_MEMBER;

struct FEATUREHUB_GREATER20
{
	bool operator()(const FEATUREHUB_MEMBER* p1, const FEATUREHUB_MEMBER* p2) const	{ return p1->fData20 > p2->fData20; }
};
struct FEATUREHUB_GREATER28
{
	bool operator()(const FEATUREHUB_MEMBER* p1, const FEATUREHUB_MEMBER* p2) const	{ return p1->nData28 > p2->nData28; }
};
struct FEATUREHUB_GREATER24
{
	bool operator()(const FEATUREHUB_MEMBER* p1, const FEATUREHUB_MEMBER* p2) const	{ return p1->fData24 > p2->fData24; }
};

struct FEATUREHUB_BOARD
{
	OBJID			id;
	int				nData4;
	std::string		str8;
	std::string		str18;
	FEATUREHUB_BOARD() : id(0), nData4(-1)	{}
};

struct FEATUREHUB_AUCTION
{
	OBJID			id;
	int				nData4;
	DWORD			dwData8;
	DWORD			dwHour;
	DWORD			dwMinute;
	DWORD			dwData14;
	std::string		str18;
	std::string		str28;
	std::string		str38;
	FEATUREHUB_AUCTION()	{ this->Reset(); }
	void	Reset()
	{
		id			=0;
		nData4		=-1;
		dwData8		=0;
		dwHour		=0;
		dwMinute	=0;
		dwData14	=0;
		str28		="";
		str18		="";
		str38		="";
	}
};

struct FEATUREHUB_ADVERT
{
	OBJID			idRole;
	int				nData4;
	std::string		str8;
	std::string		str18;
	std::string		str28;
	DWORD			dwTime;
};
typedef std::vector<FEATUREHUB_ADVERT>	VECTOR_FEATUREHUB_ADVERT;

struct FEATUREHUB_SEIZED
{
	CItem*			pItem;
	DWORD			dwData4;
	DWORD			dwData8;
	DWORD			dwDataC;
	DWORD			dwData10;
	char			szName[16];
	DWORD			dwData24;
	int				nData28;
	DWORD			dwData2C;
};
typedef std::deque<FEATUREHUB_SEIZED>	DEQUE_FEATUREHUB_SEIZED;

inline int FeatureHubGetDigit(DWORD dwDigits, int nPlace)
{
	if (nPlace < 0 || nPlace >= 8)
		return 0;
	return dwDigits / (DWORD)(__int64)pow(10.0, (double)nPlace) % 10;
}
inline DWORD FeatureHubAddDigit(DWORD dwDigits, int nPlace)
{
	if (nPlace < 0)
		return dwDigits;
	return (DWORD)(__int64)(pow(10.0, (double)nPlace) + (double)dwDigits);
}

inline BOOL FeatureHubMaskWord(WCHAR* pwszText, const WCHAR* pwszWord)
{
	int nText	=wcslen(pwszText);
	int nWord	=wcslen(pwszWord);
	if (nText < nWord)
		return FALSE;
	BOOL bFound	=FALSE;
	for (int j = 0; j <= nText - nWord; j++)
	{
		int nPlace[32]	={0};
		int k;
		for (k = 0; k < nWord; k++)
		{
			if (pwszText[j + k] != pwszWord[k] && pwszWord[k] != L'*')
				break;
			if (pwszWord[k] != L'*')
				nPlace[k]	=j + k + 1;
		}
		if (k < nWord)
			continue;
		bFound	=TRUE;
		for (int n = 0; n < 32; n++)
		{
			if (nPlace[n])
				pwszText[nPlace[n] - 1]	=L'*';
		}
	}
	return bFound;
}

class IFeatureHub
{
public:
	virtual void                 OpenFeatureDialog        (DWORD dwType)	= 0;
	virtual void                 Reset                    ()	= 0;
	virtual void                 Process                  ()	= 0;
	virtual void                 SetFlag04                (bool bFlag)	= 0;
	virtual bool                 GetFlag04                ()	= 0;
	virtual void                 SetEntry08               (OBJID id, DWORD dwData4, BOOL bData8)	= 0;
	virtual void                 DelEntry08               (OBJID id)	= 0;
	virtual void                 DelEntry08Marked         ()	= 0;
	virtual int                  GetEntry08Amount         ()	= 0;
	virtual FEATUREHUB_ENTRY08*  GetEntry08ByIndex        (USHORT usIndex)	= 0;
	virtual CRealmSet*           GetRealmSet              ()	= 0;
	virtual void                 SendName174              (const char* pszName, DWORD dwData)	= 0;
	virtual void                 CheckMapDoc              ()	= 0;
	virtual void                 CheckRegion              ()	= 0;
	virtual void                 SetData1C                ()	= 0;
	virtual void                 SendDataArrayD9          ()	= 0;
	virtual void                 SetData20                (__int64 i64Data)	= 0;
	virtual __int64              GetData20                ()	= 0;
	virtual void                 SendNameC9               ()	= 0;
	virtual int                  GetEntry28Amount         ()	= 0;
	virtual FEATUREHUB_ENTRY28*  GetEntry28ByIndex        (int nIndex)	= 0;
	virtual void                 UpdateEntry28            ()	= 0;
	virtual void                 SetData68                ()	= 0;
	virtual void                 CheckData38              (int nData)	= 0;
	virtual int                  GetFreeData              (int nData)	= 0;
	virtual BOOL                 TestData25               ()	= 0;
	virtual void                 AddEntry3C               (const FEATUREHUB_ENTRY3C* pEntry)	= 0;
	virtual void                 ClearEntry3C             ()	= 0;
	virtual void                 SetData50                (DWORD dwData50, int nData54)	= 0;
	virtual void                 UpdateData4C             ()	= 0;
	virtual void                 GetData4C                (FEATUREHUB_DATA4C* pData)	= 0;
	virtual void                 SendDataArrayDE          ()	= 0;
	virtual void                 SetEntry3C               (int nKey, DWORD dwData4)	= 0;
	virtual const char*          GetStr58                 ()	= 0;
	virtual void                 SetStr58                 (const char* pszText)	= 0;
	virtual int                  GetLevel35               ()	= 0;
	virtual void                 SendNameD3               ()	= 0;
	virtual void                 SendNameD4               ()	= 0;
	virtual void                 SendNameD5               ()	= 0;
	virtual void                 ClearMember              ()	= 0;
	virtual bool                 IsDataA0AbovePotency     ()	= 0;
	virtual BOOL                 HasDataD4                ()	= 0;
	virtual int                  GetLevelBand             (int nLevel)	= 0;
	virtual int                  GetDataA0                ()	= 0;
	virtual void                 SetData9C                (DWORD dwData9C, int nDataA0)	= 0;
	virtual bool                 GetTeacherInfo           (OBJID* pidTeacher, int* pnData)	= 0;
	virtual bool                 CheckLevelGap            (int nLevelA, int nLevelB, int nMode)	= 0;
	virtual void                 GetDataD4                (int* pnDataD4, int* pnDataD8, float* pfDataDC)	= 0;
	virtual void                 SetDataD4                (int nDataD4, int nDataD8, int nDataDC)	= 0;
	virtual void                 ClearMemberA4            ()	= 0;
	virtual void                 AddMemberA4              (FEATUREHUB_MEMBER* pMember)	= 0;
	virtual int                  CountMemberA4            (int nMode)	= 0;
	virtual FEATUREHUB_MEMBER*   GetSortedMemberA4        (int nMode, int nIndex)	= 0;
	virtual FEATUREHUB_MEMBER*   FindMemberA4             (OBJID id)	= 0;
	virtual void                 SumMemberA4              (float* pfData20, int* pnData28, float* pfData24)	= 0;
	virtual void                 SetMemberState           (OBJID id, DWORD dwOnline, DWORD dwData4)	= 0;
	virtual void                 SetDataE4                (DWORD dwData)	= 0;
	virtual DWORD                GetDataE4                ()	= 0;
	virtual int                  GetTutorValue            ()	= 0;
	virtual void                 ClearMemberB4            ()	= 0;
	virtual void                 AddMemberB4              (FEATUREHUB_MEMBER* pMember)	= 0;
	virtual int                  CountMemberB4            (int nMode)	= 0;
	virtual FEATUREHUB_MEMBER*   GetSortedMemberB4        (int nMode, int nIndex)	= 0;
	virtual FEATUREHUB_MEMBER*   FindMemberB4             (OBJID id)	= 0;
	virtual void                 ClearMemberC4            ()	= 0;
	virtual void                 AddMemberC4              (FEATUREHUB_MEMBER* pMember)	= 0;
	virtual int                  CountMemberC4            (int nMode)	= 0;
	virtual FEATUREHUB_MEMBER*   GetSortedMemberC4        (int nMode, int nIndex)	= 0;
	virtual FEATUREHUB_MEMBER*   FindMemberC4             (OBJID id)	= 0;
	virtual void                 Send1032_6B              ()	= 0;
	virtual void                 Send1032Query            (int nMode, DWORD dwData1, DWORD dwData2)	= 0;
	virtual void                 ResetMemberB4            ()	= 0;
	virtual void                 Send1032_68              (OBJID id)	= 0;
	virtual void                 Send1032_6A              ()	= 0;
	virtual void                 ClearTeacher             ()	= 0;
	virtual void                 Send1032_78              (DWORD dwData)	= 0;
	virtual void                 SendNameD7               (DWORD dwData, const char* pszName)	= 0;
	virtual void                 SendNameD6               ()	= 0;
	virtual const char*          GetStr6C                 (int nIndex)	= 0;
	virtual void                 SetStr6C                 (int nIndex, const char* pszText)	= 0;
	virtual const char*          GetStr104                ()	= 0;
	virtual void                 ShowIpInfo               ()	= 0;
	virtual void                 SetIpInfo                (DWORD dwDateF4, DWORD dwDateF8, DWORD dwIp)	= 0;
	virtual void                 QueryIpInfo              ()	= 0;
	virtual void                 QueryIpInfoEnabled       ()	= 0;
	virtual void                 SetDataE8                (DWORD dwDataE8, DWORD dwDataEC, DWORD dwDataF0)	= 0;
	virtual void                 GetDataE8                (DWORD* pdwDataE8, DWORD* pdwDataEC, DWORD* pdwDataF0)	= 0;
	virtual void                 SendMsg1040Act1          (OBJID id, DWORD dwData)	= 0;
	virtual void                 SendMsg1040Act2          (OBJID id, DWORD dwData)	= 0;
	virtual void                 SendMsg1040Act3          (OBJID id)	= 0;
	virtual void                 SetFlag134               (bool bFlag)	= 0;
	virtual bool                 GetFlag134               ()	= 0;
	virtual BOOL                 TestData158              (DWORD dwMask)	= 0;
	virtual void                 SetData158               (DWORD dwData)	= 0;
	virtual void                 CheckIdle                ()	= 0;
	virtual void                 ShowFunctionEffect       ()	= 0;
	virtual DWORD                GetData138               ()	= 0;
	virtual void                 SetData138               (DWORD dwData)	= 0;
	virtual void                 SendNameDC               (const char* pszName)	= 0;
	virtual void                 SendDataArrayE1          (DWORD dwData0, DWORD dwData1, DWORD dwData2, DWORD dwData3, DWORD dwData4)	= 0;
	virtual void                 SendNameE3               (DWORD dwData)	= 0;
	virtual void                 PostSwitch               (BOOL bOn)	= 0;
	virtual void                 SetData15C               (int nData15C, DWORD dwData160, DWORD dwData164, DWORD dwData168, BOOL bPost)	= 0;
	virtual void                 GetData15C               (int* pnData15C, DWORD* pdwData160, DWORD* pdwData164, DWORD* pdwData168)	= 0;
	virtual void                 AddEntry16C              (const FEATUREHUB_ENTRY16C* pEntry)	= 0;
	virtual BOOL                 PopEntry16C              ()	= 0;
	virtual BYTE                 GetData19C               ()	= 0;
	virtual void                 SetData19C               (BYTE ucData)	= 0;
	virtual void                 SendMsg1035Act2          (OBJID id, DWORD dwData)	= 0;
	virtual void                 SendMsg1035Act3          (OBJID id, DWORD dwData)	= 0;
	virtual void                 SendMsg1035Act5          ()	= 0;
	virtual void                 SendMsg1035Act6          ()	= 0;
	virtual void                 SendMsg1035Act7          (OBJID id, DWORD dwData)	= 0;
	virtual void                 SendMsg1035Act8          ()	= 0;
	virtual DWORD                GetData1A4               ()	= 0;
	virtual DWORD                GetData1A0               ()	= 0;
	virtual void                 SetData1A4               (DWORD dwData)	= 0;
	virtual void                 SetData1A0               (DWORD dwData)	= 0;
	virtual std::vector<CItem*>* GetItemList1A8           ()	= 0;
	virtual void                 UpdateEudemonItem        (int nMode, OBJID idItem)	= 0;
	virtual DWORD                GetData1B8               ()	= 0;
	virtual void                 SetData1B8               (DWORD dwData)	= 0;
	virtual void                 QueryEntry1BC            (USHORT usPage)	= 0;
	virtual int                  GetEntry1BCAmount        ()	= 0;
	virtual FEATUREHUB_ENTRY1BC* GetEntry1BCByIndex       (int nIndex)	= 0;
	virtual FEATUREHUB_ENTRY1BC* FindEntry1BC             (UINT uData0C)	= 0;
	virtual void                 SetData1EC               (DWORD dwData)	= 0;
	virtual DWORD                GetData1EC               ()	= 0;
	virtual void                 SetData1F0               (DWORD dwData)	= 0;
	virtual DWORD                GetData1F0               ()	= 0;
	virtual OBJID                AddEntry1BC              (const char* pszLine)	= 0;
	virtual void                 ClearEntry1F4            ()	= 0;
	virtual void                 AddEntry1F4              (OBJID idItem)	= 0;
	virtual OBJID                GetEntry1F4ByIndex       (int nIndex)	= 0;
	virtual int                  GetEntry1F4Amount        ()	= 0;
	virtual void                 SetData204               (DWORD dwData)	= 0;
	virtual DWORD                GetData204               ()	= 0;
	virtual DWORD                GetEntry1F4Count         (OBJID idType)	= 0;
	virtual const char*          GetStrMsg                ()	= 0;
	virtual bool                 SendDataArrayE3          (OBJID idItem, DWORD dwData2, DWORD dwData3, DWORD dwData4, DWORD dwData5)	= 0;
	virtual void                 SetData22C               (DWORD dwData)	= 0;
	virtual DWORD                GetData22C               ()	= 0;
	virtual void                 SetData230               (DWORD dwData)	= 0;
	virtual DWORD                GetData230               ()	= 0;
	virtual void                 AddRun                   (VECTOR_FEATUREHUB_RUN* pSet, const FEATUREHUB_RUN* pRun, DWORD dwDefault)	= 0;
	virtual void                 ParseRuns                (const char* pszText, VECTOR_FEATUREHUB_RUN* pSet, DWORD dwColor)	= 0;
	virtual FEATUREHUB_ENTRY208* GetEntry208              ()	= 0;
	virtual void                 ClearEntry208            ()	= 0;
	virtual bool                 SetEntry208              (DWORD dwData0, DWORD dwData4, const char* pszKey, DWORD dwColor, BYTE ucData0C)	= 0;
	virtual void                 SendMsg1041Act2          (DWORD dwData, const char* pszSecond, const char* pszFirst)	= 0;
	virtual void                 SendMsg1041Act1          (DWORD dwData, const char* pszSecond, const char* pszFirst)	= 0;
	virtual void                 SendNameE8               (DWORD dwData)	= 0;
	virtual const char*          FormatLink               (const char* pszText)	= 0;
	virtual const char*          StripColorTags           (const char* pszText)	= 0;
	virtual const char*          FormatLinkName           (const char* pszText)	= 0;
	virtual void                 InitColor21C             ()	= 0;
	virtual DWORD                GetColor21C              (int nKey)	= 0;
	virtual int                  FindColor21C             (DWORD dwColor)	= 0;
	virtual void                 SetData218               (int nData)	= 0;
	virtual int                  GetData218               ()	= 0;
	virtual void                 SendItem120              (OBJID id, DWORD dwData)	= 0;
	virtual void                 SendItem121              (OBJID id, DWORD dwData)	= 0;
	virtual void                 SendNameEB               ()	= 0;
	virtual void                 ClearMaps                ()	= 0;
	virtual void                 ClearEntry2C4            ()	= 0;
	virtual void                 UpdateFlag308            ()	= 0;
	virtual void                 Nop166                   (DWORD dwData1, DWORD dwData2, DWORD dwData3)	= 0;
	virtual void                 UpdateEntry2C4           ()	= 0;
	virtual void                 AddItem294               (CItem* pItem)	= 0;
	virtual int                  GetEntry2C4Amount        ()	= 0;
	virtual CItem*               GetItem2C4               (int nIndex)	= 0;
	virtual CItem*               GetItem2C4ById           (OBJID idItem)	= 0;
	virtual void                 DelItem2C4               (OBJID idItem)	= 0;
	virtual void                 RebuildMaps              ()	= 0;
	virtual void                 SetMapValue              (int nMode, OBJID id, DWORD dwValue)	= 0;
	virtual DWORD                GetMapValue              (int nMode, OBJID id)	= 0;
	virtual void                 DelMapValue              (int nMode, OBJID id)	= 0;
	virtual BOOL                 IsMapAllSet              ()	= 0;
	virtual void                 UpdateEntry254           ()	= 0;
	virtual void                 DelEntry254              (OBJID idFriend)	= 0;
	virtual int                  GetEntry254Amount        ()	= 0;
	virtual CFriend*             GetEntry254ByIndex       (int nIndex)	= 0;
	virtual void                 RemoveEntry254           (OBJID idFriend)	= 0;
	virtual void                 PostEntry284             ()	= 0;
	virtual void                 AddEntry284              (DWORD dwData)	= 0;
	virtual void                 SendNameEE               ()	= 0;
	virtual void                 SendNameEF               ()	= 0;
	virtual void                 SendNameEF2              ()	= 0;
	virtual BOOL                 GetDate2F4Text           (char* pszText)	= 0;
	virtual void                 SetData2F4               (DWORD dwData)	= 0;
	virtual BOOL                 TestData2F4              (int nMode)	= 0;
	virtual void                 PostData2F4              ()	= 0;
	virtual void                 SetData30C               (DWORD dwData)	= 0;
	virtual DWORD                GetData30C               ()	= 0;
	virtual void                 ClearEntry2F8            ()	= 0;
	virtual void                 UpdateEntry2F8           (CItem* pItem)	= 0;
	virtual BOOL                 FillEntry2F8             ()	= 0;
	virtual void                 DelEntry2F8              (OBJID idItem)	= 0;
	virtual int                  GetEntry2F8Amount        ()	= 0;
	virtual OBJID                GetEntry2F8ByIndex       (int nIndex)	= 0;
	virtual void                 ClearData308             ()	= 0;
	virtual DWORD                TestData308              (DWORD dwMask)	= 0;
	virtual void                 AddEntry2F8              (OBJID idItem)	= 0;
	virtual void                 SetData308               (DWORD dwData)	= 0;
	virtual void                 SetData370               (DWORD dwData)	= 0;
	virtual DWORD                GetData370               ()	= 0;
	virtual void                 SetData310               (DWORD dwData)	= 0;
	virtual DWORD                GetData310               ()	= 0;
	virtual void                 SendMsg2051Act22         (DWORD dwData)	= 0;
	virtual void                 AddEntry328              (const FEATUREHUB_ENTRY328* pEntry)	= 0;
	virtual int                  GetEntry328Amount        ()	= 0;
	virtual FEATUREHUB_ENTRY328* GetEntry328ByIndex       (int nIndex)	= 0;
	virtual void                 SetData358               (DWORD dwTime)	= 0;
	virtual void                 ProcessHelp              ()	= 0;
	virtual int                  CountEquipLevel          ()	= 0;
	virtual void                 SetData368               (DWORD dwData)	= 0;
	virtual int                  GetRest368               ()	= 0;
	virtual DWORD                GetData36C               ()	= 0;
	virtual void                 SetData36C               (DWORD dwData)	= 0;
	virtual void                 Send1032_8C              ()	= 0;
	virtual void                 SetData314               (DWORD dwData314, DWORD dwData318, DWORD dwData31C, DWORD dwData320, DWORD dwData324)	= 0;
	virtual void                 SetData314Part           (DWORD dwData314, DWORD dwData318, DWORD dwData31C)	= 0;
	virtual void                 GetData314               (DWORD* pdwData314, DWORD* pdwData318, DWORD* pdwData31C, DWORD* pdwData320, DWORD* pdwData324)	= 0;
	virtual void                 GetData314Part           (DWORD* pdwData314, DWORD* pdwData318, DWORD* pdwData31C)	= 0;
	virtual void                 SendDataArrayE7          (DWORD dwData0, const DWORD* pData, int nAmount)	= 0;
	virtual BOOL                 IsMarked374              (OBJID id)	= 0;
	virtual void                 SetMark374               (OBJID id)	= 0;
	virtual void                 DelMark374               (OBJID id)	= 0;
	virtual void                 ClearMark374             ()	= 0;
	virtual void                 SendNameF2               (DWORD dwData)	= 0;
	virtual void                 SendNameF3               ()	= 0;
	virtual void                 SendNameF4               (DWORD dwData)	= 0;
	virtual void                 SendNameF5               (DWORD dwData, long nValue)	= 0;
	virtual void                 SendNameF6               ()	= 0;
	virtual void                 SendNameF7               ()	= 0;
	virtual void                 SendNameFB               ()	= 0;
	virtual void                 SendNameFA               ()	= 0;
	virtual void                 SendNameF8               (DWORD dwData)	= 0;
	virtual void                 AddEntry384              (FEATUREHUB_ENTRY384* pEntry)	= 0;
	virtual FEATUREHUB_ENTRY384* GetEntry384ByIndex       (int nIndex)	= 0;
	virtual void                 ClearEntry384            ()	= 0;
	virtual DWORD                GetData394               ()	= 0;
	virtual void                 SetData394               (DWORD dwData)	= 0;
	virtual DWORD                GetData398               ()	= 0;
	virtual void                 SetData398               (DWORD dwData)	= 0;
	virtual BYTE                 GetData39C               ()	= 0;
	virtual void                 SetData39C               (BYTE ucData)	= 0;
	virtual void                 GetBgPos                 (CMyPos* pPos, int nScreenX, int nScreenY)	= 0;
	virtual void                         BuyVipItem               (OBJID idType, DWORD dwUnused, DWORD dwAmount)	= 0;
	virtual void                         SetDigits                (DWORD dwDigits)	= 0;
	virtual int                          GetDigit                 (int nPlace)	= 0;
	virtual void                         AddDigit                 (DWORD dwUnused, int nPlace)	= 0;
	virtual void                         SetInfo3A4               (DWORD dwData3A4, const char* pszText, DWORD dwData3B8, DWORD dwData3BC)	= 0;
	virtual void                         GetInfo3A4               (DWORD& dwData3A4, std::string& strText, DWORD& dwData3B8, DWORD& dwData3BC)	= 0;
	virtual void                         SendMsg1053              (DWORD dwData)	= 0;
	virtual void                         SendBid                  (std::string strText, int nPrice)	= 0;
	virtual void                         SendAdvertText           (const char* pszText)	= 0;
	virtual void                         SendTakeIncome           ()	= 0;
	virtual void                         QueryBoard               ()	= 0;
	virtual void                         SendMsg1043ById          (OBJID id, int nMode)	= 0;
	virtual void                         SendQueryIncome          ()	= 0;
	virtual void                         SetData4AC               (DWORD dwData)	= 0;
	virtual DWORD                        GetData4AC               ()	= 0;
	virtual void                         SetAuction               (const FEATUREHUB_AUCTION& info)	= 0;
	virtual void                         GetAuction               (OBJID& id, int& nData4, std::string& str28, std::string& str18, DWORD& dwData8, DWORD& dwHour, DWORD& dwMinute, DWORD& dwData14, std::string& str38)	= 0;
	virtual void                         SetData3D0               (DWORD dwData)	= 0;
	virtual DWORD                        GetData3D0               ()	= 0;
	virtual void                         SetStr3C0                (std::string strText)	= 0;
	virtual void                         ApplyStr3C0              (OBJID id)	= 0;
	virtual void                         GetBoard                 (int nIndex, OBJID& id, int& nData4, std::string& str8, std::string& str18)	= 0;
	virtual void                         SetBoard                 (int nIndex, OBJID id, int nData4, std::string str8, std::string str18)	= 0;
	virtual void                         GetBoardText             (OBJID id, std::string& strText)	= 0;
	virtual void                         AddAdvert                (const FEATUREHUB_ADVERT* pInfo)	= 0;
	virtual void                         DelAdvert                (OBJID idRole)	= 0;
	virtual void                         ProcessAdvert            ()	= 0;
	virtual void                         SetData4B0               (BYTE ucData)	= 0;
	virtual BYTE                         GetData4B0               ()	= 0;
	virtual void                         SetData4B4               (DWORD dwData)	= 0;
	virtual DWORD                        GetData4B4               ()	= 0;
	virtual void                         SendLotteryPick          (USHORT usData0, USHORT usData1)	= 0;
	virtual void                         SetStr4B8                (std::string strText)	= 0;
	virtual std::string*                 GetStr4B8                ()	= 0;
	virtual void                         MaskMutedWord            (char* pszText)	= 0;
	virtual void                         AddSeized                (int nList, const FEATUREHUB_SEIZED* pInfo)	= 0;
	virtual FEATUREHUB_SEIZED*           GetSeized                (int nList, short nIndex)	= 0;
	virtual FEATUREHUB_SEIZED*           FindSeized               (int nList, OBJID idItem)	= 0;
	virtual short                        GetSeizedAmount          (int nList)	= 0;
	virtual void                         ClearSeized              (int nList)	= 0;
	virtual void                         SendSeizedOp             (int nMode, DWORD dwData)	= 0;
	virtual void                         QuerySeized              (int nList, DWORD dwData10, DWORD dwData0C)	= 0;
	virtual void                         QuerySeizedInfo          (BOOL bData0, BOOL bData1)	= 0;
	virtual void                         SendSeized8              ()	= 0;
	virtual void                         SetData5B8               (DWORD dwData)	= 0;
	virtual DWORD                        GetData5B8               ()	= 0;
	virtual void                         SetData5BC               (DWORD dwData)	= 0;
	virtual DWORD                        GetData5BC               ()	= 0;
	virtual void                         ReportSearch             (int nType)	= 0;
	virtual void                         KeepItem                 (CItem* pItem)	= 0;
	virtual void                         ReleaseItem              ()	= 0;
};

class CFeatureHub : public IFeatureHub
{
	friend struct FeatureHubProbe;
public:
	CFeatureHub();
	~CFeatureHub();

	static IFeatureHub*	GetInstance	();
	static void			Destroy		();

public:
	virtual void                 OpenFeatureDialog        (DWORD dwType);
	virtual void                 Reset                    ();
	virtual void                 Process                  ();
	virtual void                 SetFlag04                (bool bFlag);
	virtual bool                 GetFlag04                ();
	virtual void                 SetEntry08               (OBJID id, DWORD dwData4, BOOL bData8);
	virtual void                 DelEntry08               (OBJID id);
	virtual void                 DelEntry08Marked         ();
	virtual int                  GetEntry08Amount         ();
	virtual FEATUREHUB_ENTRY08*  GetEntry08ByIndex        (USHORT usIndex);
	virtual CRealmSet*           GetRealmSet              ();
	virtual void                 SendName174              (const char* pszName, DWORD dwData);
	virtual void                 CheckMapDoc              ();
	virtual void                 CheckRegion              ();
	virtual void                 SetData1C                ();
	virtual void                 SendDataArrayD9          ();
	virtual void                 SetData20                (__int64 i64Data);
	virtual __int64              GetData20                ();
	virtual void                 SendNameC9               ();
	virtual int                  GetEntry28Amount         ();
	virtual FEATUREHUB_ENTRY28*  GetEntry28ByIndex        (int nIndex);
	virtual void                 UpdateEntry28            ();
	virtual void                 SetData68                ();
	virtual void                 CheckData38              (int nData);
	virtual int                  GetFreeData              (int nData);
	virtual BOOL                 TestData25               ();
	virtual void                 AddEntry3C               (const FEATUREHUB_ENTRY3C* pEntry);
	virtual void                 ClearEntry3C             ();
	virtual void                 SetData50                (DWORD dwData50, int nData54);
	virtual void                 UpdateData4C             ();
	virtual void                 GetData4C                (FEATUREHUB_DATA4C* pData);
	virtual void                 SendDataArrayDE          ();
	virtual void                 SetEntry3C               (int nKey, DWORD dwData4);
	virtual const char*          GetStr58                 ();
	virtual void                 SetStr58                 (const char* pszText);
	virtual int                  GetLevel35               ();
	virtual void                 SendNameD3               ();
	virtual void                 SendNameD4               ();
	virtual void                 SendNameD5               ();
	virtual void                 ClearMember              ();
	virtual bool                 IsDataA0AbovePotency     ();
	virtual BOOL                 HasDataD4                ();
	virtual int                  GetLevelBand             (int nLevel);
	virtual int                  GetDataA0                ();
	virtual void                 SetData9C                (DWORD dwData9C, int nDataA0);
	virtual bool                 GetTeacherInfo           (OBJID* pidTeacher, int* pnData);
	virtual bool                 CheckLevelGap            (int nLevelA, int nLevelB, int nMode);
	virtual void                 GetDataD4                (int* pnDataD4, int* pnDataD8, float* pfDataDC);
	virtual void                 SetDataD4                (int nDataD4, int nDataD8, int nDataDC);
	virtual void                 ClearMemberA4            ();
	virtual void                 AddMemberA4              (FEATUREHUB_MEMBER* pMember);
	virtual int                  CountMemberA4            (int nMode);
	virtual FEATUREHUB_MEMBER*   GetSortedMemberA4        (int nMode, int nIndex);
	virtual FEATUREHUB_MEMBER*   FindMemberA4             (OBJID id);
	virtual void                 SumMemberA4              (float* pfData20, int* pnData28, float* pfData24);
	virtual void                 SetMemberState           (OBJID id, DWORD dwOnline, DWORD dwData4);
	virtual void                 SetDataE4                (DWORD dwData);
	virtual DWORD                GetDataE4                ();
	virtual int                  GetTutorValue            ();
	virtual void                 ClearMemberB4            ();
	virtual void                 AddMemberB4              (FEATUREHUB_MEMBER* pMember);
	virtual int                  CountMemberB4            (int nMode);
	virtual FEATUREHUB_MEMBER*   GetSortedMemberB4        (int nMode, int nIndex);
	virtual FEATUREHUB_MEMBER*   FindMemberB4             (OBJID id);
	virtual void                 ClearMemberC4            ();
	virtual void                 AddMemberC4              (FEATUREHUB_MEMBER* pMember);
	virtual int                  CountMemberC4            (int nMode);
	virtual FEATUREHUB_MEMBER*   GetSortedMemberC4        (int nMode, int nIndex);
	virtual FEATUREHUB_MEMBER*   FindMemberC4             (OBJID id);
	virtual void                 Send1032_6B              ();
	virtual void                 Send1032Query            (int nMode, DWORD dwData1, DWORD dwData2);
	virtual void                 ResetMemberB4            ();
	virtual void                 Send1032_68              (OBJID id);
	virtual void                 Send1032_6A              ();
	virtual void                 ClearTeacher             ();
	virtual void                 Send1032_78              (DWORD dwData);
	virtual void                 SendNameD7               (DWORD dwData, const char* pszName);
	virtual void                 SendNameD6               ();
	virtual const char*          GetStr6C                 (int nIndex);
	virtual void                 SetStr6C                 (int nIndex, const char* pszText);
	virtual const char*          GetStr104                ();
	virtual void                 ShowIpInfo               ();
	virtual void                 SetIpInfo                (DWORD dwDateF4, DWORD dwDateF8, DWORD dwIp);
	virtual void                 QueryIpInfo              ();
	virtual void                 QueryIpInfoEnabled       ();
	virtual void                 SetDataE8                (DWORD dwDataE8, DWORD dwDataEC, DWORD dwDataF0);
	virtual void                 GetDataE8                (DWORD* pdwDataE8, DWORD* pdwDataEC, DWORD* pdwDataF0);
	virtual void                 SendMsg1040Act1          (OBJID id, DWORD dwData);
	virtual void                 SendMsg1040Act2          (OBJID id, DWORD dwData);
	virtual void                 SendMsg1040Act3          (OBJID id);
	virtual void                 SetFlag134               (bool bFlag);
	virtual bool                 GetFlag134               ();
	virtual BOOL                 TestData158              (DWORD dwMask);
	virtual void                 SetData158               (DWORD dwData);
	virtual void                 CheckIdle                ();
	virtual void                 ShowFunctionEffect       ();
	virtual DWORD                GetData138               ();
	virtual void                 SetData138               (DWORD dwData);
	virtual void                 SendNameDC               (const char* pszName);
	virtual void                 SendDataArrayE1          (DWORD dwData0, DWORD dwData1, DWORD dwData2, DWORD dwData3, DWORD dwData4);
	virtual void                 SendNameE3               (DWORD dwData);
	virtual void                 PostSwitch               (BOOL bOn);
	virtual void                 SetData15C               (int nData15C, DWORD dwData160, DWORD dwData164, DWORD dwData168, BOOL bPost);
	virtual void                 GetData15C               (int* pnData15C, DWORD* pdwData160, DWORD* pdwData164, DWORD* pdwData168);
	virtual void                 AddEntry16C              (const FEATUREHUB_ENTRY16C* pEntry);
	virtual BOOL                 PopEntry16C              ();
	virtual BYTE                 GetData19C               ();
	virtual void                 SetData19C               (BYTE ucData);
	virtual void                 SendMsg1035Act2          (OBJID id, DWORD dwData);
	virtual void                 SendMsg1035Act3          (OBJID id, DWORD dwData);
	virtual void                 SendMsg1035Act5          ();
	virtual void                 SendMsg1035Act6          ();
	virtual void                 SendMsg1035Act7          (OBJID id, DWORD dwData);
	virtual void                 SendMsg1035Act8          ();
	virtual DWORD                GetData1A4               ();
	virtual DWORD                GetData1A0               ();
	virtual void                 SetData1A4               (DWORD dwData);
	virtual void                 SetData1A0               (DWORD dwData);
	virtual std::vector<CItem*>* GetItemList1A8           ();
	virtual void                 UpdateEudemonItem        (int nMode, OBJID idItem);
	virtual DWORD                GetData1B8               ();
	virtual void                 SetData1B8               (DWORD dwData);
	virtual void                 QueryEntry1BC            (USHORT usPage);
	virtual int                  GetEntry1BCAmount        ();
	virtual FEATUREHUB_ENTRY1BC* GetEntry1BCByIndex       (int nIndex);
	virtual FEATUREHUB_ENTRY1BC* FindEntry1BC             (UINT uData0C);
	virtual void                 SetData1EC               (DWORD dwData);
	virtual DWORD                GetData1EC               ();
	virtual void                 SetData1F0               (DWORD dwData);
	virtual DWORD                GetData1F0               ();
	virtual OBJID                AddEntry1BC              (const char* pszLine);
	virtual void                 ClearEntry1F4            ();
	virtual void                 AddEntry1F4              (OBJID idItem);
	virtual OBJID                GetEntry1F4ByIndex       (int nIndex);
	virtual int                  GetEntry1F4Amount        ();
	virtual void                 SetData204               (DWORD dwData);
	virtual DWORD                GetData204               ();
	virtual DWORD                GetEntry1F4Count         (OBJID idType);
	virtual const char*          GetStrMsg                ();
	virtual bool                 SendDataArrayE3          (OBJID idItem, DWORD dwData2, DWORD dwData3, DWORD dwData4, DWORD dwData5);
	virtual void                 SetData22C               (DWORD dwData);
	virtual DWORD                GetData22C               ();
	virtual void                 SetData230               (DWORD dwData);
	virtual DWORD                GetData230               ();
	virtual void                 AddRun                   (VECTOR_FEATUREHUB_RUN* pSet, const FEATUREHUB_RUN* pRun, DWORD dwDefault);
	virtual void                 ParseRuns                (const char* pszText, VECTOR_FEATUREHUB_RUN* pSet, DWORD dwColor);
	virtual FEATUREHUB_ENTRY208* GetEntry208              ();
	virtual void                 ClearEntry208            ();
	virtual bool                 SetEntry208              (DWORD dwData0, DWORD dwData4, const char* pszKey, DWORD dwColor, BYTE ucData0C);
	virtual void                 SendMsg1041Act2          (DWORD dwData, const char* pszSecond, const char* pszFirst);
	virtual void                 SendMsg1041Act1          (DWORD dwData, const char* pszSecond, const char* pszFirst);
	virtual void                 SendNameE8               (DWORD dwData);
	virtual const char*          FormatLink               (const char* pszText);
	virtual const char*          StripColorTags           (const char* pszText);
	virtual const char*          FormatLinkName           (const char* pszText);
	virtual void                 InitColor21C             ();
	virtual DWORD                GetColor21C              (int nKey);
	virtual int                  FindColor21C             (DWORD dwColor);
	virtual void                 SetData218               (int nData);
	virtual int                  GetData218               ();
	virtual void                 SendItem120              (OBJID id, DWORD dwData);
	virtual void                 SendItem121              (OBJID id, DWORD dwData);
	virtual void                 SendNameEB               ();
	virtual void                 ClearMaps                ();
	virtual void                 ClearEntry2C4            ();
	virtual void                 UpdateFlag308            ();
	virtual void                 Nop166                   (DWORD dwData1, DWORD dwData2, DWORD dwData3);
	virtual void                 UpdateEntry2C4           ();
	virtual void                 AddItem294               (CItem* pItem);
	virtual int                  GetEntry2C4Amount        ();
	virtual CItem*               GetItem2C4               (int nIndex);
	virtual CItem*               GetItem2C4ById           (OBJID idItem);
	virtual void                 DelItem2C4               (OBJID idItem);
	virtual void                 RebuildMaps              ();
	virtual void                 SetMapValue              (int nMode, OBJID id, DWORD dwValue);
	virtual DWORD                GetMapValue              (int nMode, OBJID id);
	virtual void                 DelMapValue              (int nMode, OBJID id);
	virtual BOOL                 IsMapAllSet              ();
	virtual void                 UpdateEntry254           ();
	virtual void                 DelEntry254              (OBJID idFriend);
	virtual int                  GetEntry254Amount        ();
	virtual CFriend*             GetEntry254ByIndex       (int nIndex);
	virtual void                 RemoveEntry254           (OBJID idFriend);
	virtual void                 PostEntry284             ();
	virtual void                 AddEntry284              (DWORD dwData);
	virtual void                 SendNameEE               ();
	virtual void                 SendNameEF               ();
	virtual void                 SendNameEF2              ();
	virtual BOOL                 GetDate2F4Text           (char* pszText);
	virtual void                 SetData2F4               (DWORD dwData);
	virtual BOOL                 TestData2F4              (int nMode);
	virtual void                 PostData2F4              ();
	virtual void                 SetData30C               (DWORD dwData);
	virtual DWORD                GetData30C               ();
	virtual void                 ClearEntry2F8            ();
	virtual void                 UpdateEntry2F8           (CItem* pItem);
	virtual BOOL                 FillEntry2F8             ();
	virtual void                 DelEntry2F8              (OBJID idItem);
	virtual int                  GetEntry2F8Amount        ();
	virtual OBJID                GetEntry2F8ByIndex       (int nIndex);
	virtual void                 ClearData308             ();
	virtual DWORD                TestData308              (DWORD dwMask);
	virtual void                 AddEntry2F8              (OBJID idItem);
	virtual void                 SetData308               (DWORD dwData);
	virtual void                 SetData370               (DWORD dwData);
	virtual DWORD                GetData370               ();
	virtual void                 SetData310               (DWORD dwData);
	virtual DWORD                GetData310               ();
	virtual void                 SendMsg2051Act22         (DWORD dwData);
	virtual void                 AddEntry328              (const FEATUREHUB_ENTRY328* pEntry);
	virtual int                  GetEntry328Amount        ();
	virtual FEATUREHUB_ENTRY328* GetEntry328ByIndex       (int nIndex);
	virtual void                 SetData358               (DWORD dwTime);
	virtual void                 ProcessHelp              ();
	virtual int                  CountEquipLevel          ();
	virtual void                 SetData368               (DWORD dwData);
	virtual int                  GetRest368               ();
	virtual DWORD                GetData36C               ();
	virtual void                 SetData36C               (DWORD dwData);
	virtual void                 Send1032_8C              ();
	virtual void                 SetData314               (DWORD dwData314, DWORD dwData318, DWORD dwData31C, DWORD dwData320, DWORD dwData324);
	virtual void                 SetData314Part           (DWORD dwData314, DWORD dwData318, DWORD dwData31C);
	virtual void                 GetData314               (DWORD* pdwData314, DWORD* pdwData318, DWORD* pdwData31C, DWORD* pdwData320, DWORD* pdwData324);
	virtual void                 GetData314Part           (DWORD* pdwData314, DWORD* pdwData318, DWORD* pdwData31C);
	virtual void                 SendDataArrayE7          (DWORD dwData0, const DWORD* pData, int nAmount);
	virtual BOOL                 IsMarked374              (OBJID id);
	virtual void                 SetMark374               (OBJID id);
	virtual void                 DelMark374               (OBJID id);
	virtual void                 ClearMark374             ();
	virtual void                 SendNameF2               (DWORD dwData);
	virtual void                 SendNameF3               ();
	virtual void                 SendNameF4               (DWORD dwData);
	virtual void                 SendNameF5               (DWORD dwData, long nValue);
	virtual void                 SendNameF6               ();
	virtual void                 SendNameF7               ();
	virtual void                 SendNameFB               ();
	virtual void                 SendNameFA               ();
	virtual void                 SendNameF8               (DWORD dwData);
	virtual void                 AddEntry384              (FEATUREHUB_ENTRY384* pEntry);
	virtual FEATUREHUB_ENTRY384* GetEntry384ByIndex       (int nIndex);
	virtual void                 ClearEntry384            ();
	virtual DWORD                GetData394               ();
	virtual void                 SetData394               (DWORD dwData);
	virtual DWORD                GetData398               ();
	virtual void                 SetData398               (DWORD dwData);
	virtual BYTE                 GetData39C               ();
	virtual void                 SetData39C               (BYTE ucData);
	virtual void                 GetBgPos                 (CMyPos* pPos, int nScreenX, int nScreenY);
	virtual void                         BuyVipItem               (OBJID idType, DWORD dwUnused, DWORD dwAmount);
	virtual void                         SetDigits                (DWORD dwDigits);
	virtual int                          GetDigit                 (int nPlace);
	virtual void                         AddDigit                 (DWORD dwUnused, int nPlace);
	virtual void                         SetInfo3A4               (DWORD dwData3A4, const char* pszText, DWORD dwData3B8, DWORD dwData3BC);
	virtual void                         GetInfo3A4               (DWORD& dwData3A4, std::string& strText, DWORD& dwData3B8, DWORD& dwData3BC);
	virtual void                         SendMsg1053              (DWORD dwData);
	virtual void                         SendBid                  (std::string strText, int nPrice);
	virtual void                         SendAdvertText           (const char* pszText);
	virtual void                         SendTakeIncome           ();
	virtual void                         QueryBoard               ();
	virtual void                         SendMsg1043ById          (OBJID id, int nMode);
	virtual void                         SendQueryIncome          ();
	virtual void                         SetData4AC               (DWORD dwData);
	virtual DWORD                        GetData4AC               ();
	virtual void                         SetAuction               (const FEATUREHUB_AUCTION& info);
	virtual void                         GetAuction               (OBJID& id, int& nData4, std::string& str28, std::string& str18, DWORD& dwData8, DWORD& dwHour, DWORD& dwMinute, DWORD& dwData14, std::string& str38);
	virtual void                         SetData3D0               (DWORD dwData);
	virtual DWORD                        GetData3D0               ();
	virtual void                         SetStr3C0                (std::string strText);
	virtual void                         ApplyStr3C0              (OBJID id);
	virtual void                         GetBoard                 (int nIndex, OBJID& id, int& nData4, std::string& str8, std::string& str18);
	virtual void                         SetBoard                 (int nIndex, OBJID id, int nData4, std::string str8, std::string str18);
	virtual void                         GetBoardText             (OBJID id, std::string& strText);
	virtual void                         AddAdvert                (const FEATUREHUB_ADVERT* pInfo);
	virtual void                         DelAdvert                (OBJID idRole);
	virtual void                         ProcessAdvert            ();
	virtual void                         SetData4B0               (BYTE ucData);
	virtual BYTE                         GetData4B0               ();
	virtual void                         SetData4B4               (DWORD dwData);
	virtual DWORD                        GetData4B4               ();
	virtual void                         SendLotteryPick          (USHORT usData0, USHORT usData1);
	virtual void                         SetStr4B8                (std::string strText);
	virtual std::string*                 GetStr4B8                ();
	virtual void                         MaskMutedWord            (char* pszText);
	virtual void                         AddSeized                (int nList, const FEATUREHUB_SEIZED* pInfo);
	virtual FEATUREHUB_SEIZED*           GetSeized                (int nList, short nIndex);
	virtual FEATUREHUB_SEIZED*           FindSeized               (int nList, OBJID idItem);
	virtual short                        GetSeizedAmount          (int nList);
	virtual void                         ClearSeized              (int nList);
	virtual void                         SendSeizedOp             (int nMode, DWORD dwData);
	virtual void                         QuerySeized              (int nList, DWORD dwData10, DWORD dwData0C);
	virtual void                         QuerySeizedInfo          (BOOL bData0, BOOL bData1);
	virtual void                         SendSeized8              ();
	virtual void                         SetData5B8               (DWORD dwData);
	virtual DWORD                        GetData5B8               ();
	virtual void                         SetData5BC               (DWORD dwData);
	virtual DWORD                        GetData5BC               ();
	virtual void                         ReportSearch             (int nType);
	virtual void                         KeepItem                 (CItem* pItem);
	virtual void                         ReleaseItem              ();
	virtual void                 ResetMember              ();

private:
	void	UseRegionItem	();
	void	SetStr104		(const char* pszText);
	bool	HasPlayersAround();
	void	ClearEntry1BC	();
	void	ClearItem294	();
	void	AddEntry234		(OBJID idItem);

	static unsigned __stdcall	QueryIpInfoThread	(void* pParam);

private:
	bool						m_bFlag04;
	VECTOR_FEATUREHUB_ENTRY08	m_setEntry08;
	CRealmSet*					m_pRealmSet;
	DWORD						m_dwData1C;
	__int64						m_i64Data20;
	VECTOR_FEATUREHUB_ENTRY28	m_setEntry28;
	int							m_nData38;
	VECTOR_FEATUREHUB_ENTRY3C	m_set3C;
	int							m_nData4C;
	DWORD						m_dwData50;
	int							m_nData54;
	std::string					m_str58;
	DWORD						m_dwData68;
	std::string					m_str6C[3];
	DWORD						m_dwData9C;
	int							m_nDataA0;
	VECTOR_FEATUREHUB_MEMBER	m_setMemberA4;
	VECTOR_FEATUREHUB_MEMBER	m_setMemberB4;
	VECTOR_FEATUREHUB_MEMBER	m_setMemberC4;
	int							m_nDataD4;
	int							m_nDataD8;
	int							m_nDataDC;
	DWORD						m_dwDataE4;
	DWORD						m_dwDataE8;
	DWORD						m_dwDataEC;
	DWORD						m_dwDataF0;
	DWORD						m_dwDateF4;
	DWORD						m_dwDateF8;
	DWORD						m_dwIpFC;
	DWORD						m_dwMsgTime;
	std::string					m_str104;
	std::string					m_strMsg;
	DWORD						m_dwMsgRestart;
	int							m_nIdleX;
	int							m_nIdleY;
	DWORD						m_dwResetTime;
	bool						m_bFlag134;
	DWORD						m_dwData138;
	CRoleEffect					m_objEffect;
	int							m_nData150;
	int							m_nData154;
	DWORD						m_dwData158;
	int							m_nData15C;
	DWORD						m_dwData160;
	DWORD						m_dwData164;
	DWORD						m_dwData168;
	std::deque<FEATUREHUB_ENTRY16C>	m_set16C;
	BYTE						m_ucData19C;
	DWORD						m_dwData1A0;
	DWORD						m_dwData1A4;
	std::vector<CItem*>			m_set1A8;
	DWORD						m_dwData1B8;
	std::deque<FEATUREHUB_ENTRY1BC*>	m_set1BC;
	DWORD						m_dwData1EC;
	DWORD						m_dwData1F0;
	VECTOR_FEATUREHUB_ENTRY1F4	m_set1F4;
	DWORD						m_dwData204;
	VECTOR_FEATUREHUB_ENTRY208	m_set208;
	int							m_nData218;
	std::map<int, DWORD>		m_map21C;
	DWORD						m_dwData22C;
	DWORD						m_dwData230;
	MAP_FEATUREHUB_MARK			m_map234;
	MAP_FEATUREHUB_MARK			m_map244;
	std::deque<CFriend*>		m_set254;
	std::vector<DWORD>			m_set284;
	std::deque<CItem*>			m_set294;
	std::deque<OBJID>			m_set2C4;
	DWORD						m_dwData2F4;
	std::vector<OBJID>			m_set2F8;
	DWORD						m_dwData308;
	DWORD						m_dwData30C;
	DWORD						m_dwData310;
	DWORD						m_dwData314;
	DWORD						m_dwData318;
	DWORD						m_dwData31C;
	DWORD						m_dwData320;
	DWORD						m_dwData324;
	std::deque<FEATUREHUB_ENTRY328>	m_set328;
	DWORD						m_dwData358;
	DWORD						m_dwData360;
	DWORD						m_dwData364;
	DWORD						m_dwData368;
	DWORD						m_dwData36C;
	DWORD						m_dwData370;
	MAP_FEATUREHUB_MARK			m_map374;
	VECTOR_FEATUREHUB_ENTRY384	m_set384;
	DWORD						m_dwData394;
	DWORD						m_dwData398;
	BYTE						m_ucData39C;
	DWORD						m_dwData3A0;
	DWORD						m_dwData3A4;
	std::string					m_str3A8;
	DWORD						m_dwData3B8;
	DWORD						m_dwData3BC;
	std::string					m_str3C0;
	DWORD						m_dwData3D0;
	int							m_nData3D4;
	int							m_nData3D8;
	VECTOR_FEATUREHUB_ADVERT	m_setAdvert;
	FEATUREHUB_BOARD			m_infoBoard[3];
	FEATUREHUB_AUCTION			m_infoAuction;
	DWORD						m_dwData4AC;
	BYTE						m_ucData4B0;
	DWORD						m_dwData4B4;
	std::string					m_str4B8;
	DEQUE_FEATUREHUB_SEIZED		m_setSeized[5];
	DWORD						m_dwData5B8;
	DWORD						m_dwData5BC;
	CItem*						m_pItem5C0;
};

IFeatureHub*	FeatureHubQuery		();
void			FeatureHubDestroy	();

#endif
