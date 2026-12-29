#if !defined(AFX_MONSTERFACE_H__INCLUDED_)
#define AFX_MONSTERFACE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <deque>
#include <map>
#include <vector>

class IGame3DEffect;

struct FACE_NUM
{
	int					nPosX;
	int					nPosY;
	IGame3DEffect*		pEffect;

	FACE_NUM();
};

struct MONSTER_FACE
{
	std::vector<FACE_NUM*>	setFaceNum;
	int					nPosX;
	int					nPosY;
	OBJID				idType;
	DWORD				dwTime;
	DWORD				dwCount;
	BYTE				ucState;
};

struct MONSTERFACE_KILL
{
	OBJID				idType;
	DWORD				dwCount;
};

typedef std::deque<MONSTER_FACE>		DEQUE_MONSTERFACE;
typedef std::map<OBJID, int>			MAP_MONSTERCOUNT;
typedef std::vector<MONSTERFACE_KILL>	VECTOR_MONSTERKILL;

class IMonsterFace
{
public:
	virtual void			AddKill				(OBJID idType, DWORD dwCount)		= 0;
	virtual void			ClearKill			()									= 0;
	virtual void			Empty2				()									= 0;
	virtual void			ShowKill			()									= 0;
	virtual void			SetKillTime			(DWORD dwTime)						= 0;
	virtual BOOL			IsFaceExist			(OBJID idType)						= 0;
	virtual void			AddFace				(OBJID idType, DWORD dwCount, bool bAdd)	= 0;
	virtual void			HideFace			(OBJID idType)						= 0;
	virtual void			HideAllFace			()									= 0;
	virtual void			Process				()									= 0;
	virtual void			Show				()									= 0;
	virtual int				GetCount			(OBJID idType, BOOL bQuery)			= 0;
	virtual void			SetCount			(OBJID idType, int nCount)			= 0;
	virtual int				GetCountByIndex		(int nIndex, OBJID* pidType)		= 0;
	virtual void			ClearCount			()									= 0;
	virtual int				GetCountAmount		()									= 0;
	virtual USHORT*			GetSpecialCount		()									= 0;
	virtual void			SetSpecialCount		(const USHORT* pCount, USHORT usData)	= 0;
	virtual void			QuerySpecial		(bool bAll, USHORT usData)			= 0;
	virtual void			Reset				()									= 0;
	virtual					~IMonsterFace		()									= 0;
};

inline IMonsterFace::~IMonsterFace() {}

class CMonsterFace : public IMonsterFace
{
public:
	CMonsterFace();
	virtual ~CMonsterFace();

	static IMonsterFace*	GetInstance();

public:
	virtual void			AddKill				(OBJID idType, DWORD dwCount);
	virtual void			ClearKill			();
	virtual void			Empty2				();
	virtual void			ShowKill			();
	virtual void			SetKillTime			(DWORD dwTime);
	virtual BOOL			IsFaceExist			(OBJID idType);
	virtual void			AddFace				(OBJID idType, DWORD dwCount, bool bAdd);
	virtual void			HideFace			(OBJID idType);
	virtual void			HideAllFace			();
	virtual void			Process				();
	virtual void			Show				();
	virtual int				GetCount			(OBJID idType, BOOL bQuery);
	virtual void			SetCount			(OBJID idType, int nCount);
	virtual int				GetCountByIndex		(int nIndex, OBJID* pidType);
	virtual void			ClearCount			();
	virtual int				GetCountAmount		();
	virtual USHORT*			GetSpecialCount		();
	virtual void			SetSpecialCount		(const USHORT* pCount, USHORT usData);
	virtual void			QuerySpecial		(bool bAll, USHORT usData);
	virtual void			Reset				();

private:
	USHORT					m_usCount[5];
	DEQUE_MONSTERFACE		m_deqFace;
	MAP_MONSTERCOUNT		m_mapCount;
	DWORD					m_dwKillTime;
	VECTOR_MONSTERKILL		m_setKill;
};

IMonsterFace*	MonsterFaceQuery	();

#endif
