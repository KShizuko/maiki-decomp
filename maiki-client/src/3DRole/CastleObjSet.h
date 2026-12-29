#ifndef _CASTLEOBJSET_H
#define _CASTLEOBJSET_H

#include <vector>
#include <string>
#include "BaseFunc.h"
#include "MyGameDataImp.h"

struct CastleObj
{
	const char*	pszStr0;
	const char*	pszStr1;
	const char*	pszStr2;
	const char*	pszStr3;
	int			nPosX;
	int			nPosY;
	OBJID		idType;
	OBJID		id;
	DWORD		dwData20;
	DWORD		dwData24;
	BYTE		ucData28;
	BYTE		ucData29;
	BYTE		ucData2A;
	BYTE		ucData2B;
	BYTE		ucData2C;
	DWORD		dwData30;
	DWORD		dwData34;
	DWORD		dwData38;
	DWORD		dwData3C;
};

const int	CASTLEOBJ_KIND_POS	= 2;
const int	CASTLEOBJ_KIND_FIX	= 6;

typedef std::vector<CastleObj*> VECTOR_CASTLEOBJ;

class CCastleObjSet
{
public:

	void		Add				(OBJID idType, OBJID id, DWORD dwData, const CMyPos* pPos);
	void		Update			(OBJID id, OBJID idType, DWORD dwData, WORD usPosX, WORD usPosY);
	void		Clear			(void);
	void		Del				(OBJID id);
	CastleObj*	GetObjByIndex	(int nIndex);
	CastleObj*	GetObj			(OBJID id);
	int			GetAmount		(void);

private:
	VECTOR_CASTLEOBJ	m_setObj;
};

#endif
