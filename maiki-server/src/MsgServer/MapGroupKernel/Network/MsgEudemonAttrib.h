#if !defined(AFX_MSGEUDEMONATTRIB_H__8564AAFC_105E_49B7_9B62_12E1D65F5019__INCLUDED_)
#define AFX_MSGEUDEMONATTRIB_H__8564AAFC_105E_49B7_9B62_12E1D65F5019__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

enum {
	_EUDEMONATTRIB_ATK_MAX,
	_EUDEMONATTRIB_ATK_MIN,
	_EUDEMONATTRIB_MAGICATK_MAX,
	_EUDEMONATTRIB_MAGICATK_MIN,
	_EUDEMONATTRIB_DEF,
	_EUDEMONATTRIB_MAGICDEF,
	_EUDEMONATTRIB_LIFE,
	_EUDEMONATTRIB_MAXLIFE,
};

enum {
	EUDATTR_LIFE		= 6,	EUDATTRI_QUERY_SELF = 1,
	EUDATTR_EXP			= 9,
	EUDATTR_CARDID		= 22,
	EUDATTR_EXP_HIGH	= 55,
	EUDATTR_LAST		= 59,
};

typedef struct {
	DWORD	dwAttributeType;
	DWORD	dwAttributeData;
} ST_EUDEMON_ATTRIB;

class CMsgEudemonAttrib : public CNetMsg
{
public:
	CMsgEudemonAttrib();
	virtual ~CMsgEudemonAttrib();

public:
	BOOL	Create(OBJID idEudemon, int nType, DWORD dwData, int nQueryType);
	BOOL	Create(OBJID idEudemon, int nQueryType);
	BOOL	Append(int nType, DWORD dwData);
	BOOL	AppendExp(int nType, I64 i64Exp);

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(CGameSocket* pSocket);

private:
	typedef struct
	{
		MSGHEAD_DEFINE

		int					nQueryType;
		OBJID				idEudemon;
		DWORD				dwAttributeNum;
		ST_EUDEMON_ATTRIB	setEudemonAttrib[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;

};

#endif
