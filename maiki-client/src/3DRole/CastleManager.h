#if !defined(AFX_CASTLEMANAGER_H__INCLUDED_)
#define AFX_CASTLEMANAGER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include "CastleObjSet.h"
#include "CastleUnitSet.h"
#include "RoleEffect.h"
#include <vector>
#include <map>
#include <string>

class CPlayer;
class IAni;

struct CASTLE_ITEM
{
	OBJID		id;
	DWORD		dwData04;
	DWORD		dwData08;
	DWORD		dwData0C;
};
typedef std::vector<CASTLE_ITEM>	VECTOR_CASTLEITEM;

struct CASTLE_TASK
{
	DWORD		dwAction;
	DWORD		dwData;
	OBJID		idType;
	OBJID		id;
	int			nPosX;
	int			nPosY;
	DWORD		dwState;
};
typedef std::vector<CASTLE_TASK>	VECTOR_CASTLETASK;

struct CASTLE_TEXT
{
	DWORD		dwData00;
	DWORD		dwData04;
	DWORD		dwData08;
	BYTE		ucData0C;
	std::string	str;
};
typedef std::vector<CASTLE_TEXT>	VECTOR_CASTLETEXT;

struct CASTLE_PAIR
{
	DWORD		dwData00;
	DWORD		dwData04;
};
typedef std::vector<CASTLE_PAIR>	VECTOR_CASTLEPAIR;

typedef std::map<OBJID, DWORD>		MAP_CASTLEROLEDATA;

const int	CASTLE_KIND_AMOUNT		= 7;
const int	CASTLE_DATA_AMOUNT		= 14;
const int	CASTLE_TEXT_AMOUNT		= 1;

class ICastleManager
{
public:
	virtual void			Reset				()										= 0;
	virtual void			Init				()										= 0;
	virtual void			Slot2				()										= 0;
	virtual void			Reinit				()										= 0;
	virtual BOOL			IsState0			()										= 0;
	virtual BOOL			IsState1			()										= 0;
	virtual void			SetObjByDigits		(int nIndex, DWORD dwValue)				= 0;
	virtual void			AddUnit				(DWORD dwData, OBJID idType, WORD usPosX, WORD usPosY)	= 0;
	virtual void			DelRole				(OBJID id, BOOL bList)					= 0;
	virtual IAni*			LoadAni				(int nIndex)							= 0;
	virtual IAni*			GetIcon				(OBJID idType)							= 0;
	virtual int				GetKind				(OBJID idType)							= 0;
	virtual int				GetObjAmount		()										= 0;
	virtual CastleObj*		GetObjByIndex		(int nIndex)							= 0;
	virtual CastleObj*		GetObj				(OBJID id)								= 0;
	virtual CastleObj*			GetObjByLevel			(OBJID idType, DWORD dwLevel)			= 0;
	virtual BOOL			GetNextLevelObj		(OBJID idType, CastleObj* pObj)			= 0;
	virtual BOOL			GetObjInfo			(OBJID idType, CastleObj* pObj)			= 0;
	virtual BOOL			TestUpgrade			(OBJID id, int* pnResult)				= 0;
	virtual void			Upgrade				(OBJID id)								= 0;
	virtual void			GetObjBelowLevel	(VECTOR_CASTLEOBJ& setObj)				= 0;
	virtual BOOL			GoTo				(const char* pszDest, const CMyPos& posTarget)	= 0;
	virtual int				GetUnitAmount		()										= 0;
	virtual CastleUnit*		GetUnitByIndex		(int nIndex)							= 0;
	virtual CastleUnit*		GetUnit				(OBJID id)								= 0;
	virtual const char*		GetUnitTypeName		(OBJID idType)							= 0;
	virtual int				GetTypeIdAmount		()										= 0;
	virtual OBJID			GetTypeIdByIndex	(int nIndex)							= 0;
	virtual BOOL			IsTypeChanged		(OBJID idType)							= 0;
	virtual CPlayer*		CreateRole			(OBJID id, OBJID idType, int nPosX, int nPosY, int nKind)	= 0;
	virtual BOOL			GetRoleData			(OBJID id, DWORD* pdwData)				= 0;
	virtual BOOL			GetRoleByData		(DWORD dwData, OBJID* pid)				= 0;
	virtual void			SetCastleText		(int nIndex, const char* pszText)		= 0;
	virtual void			SetCastleData		(int nIndex, DWORD dwData)				= 0;
	virtual char*			GetCastleText		(int nIndex)							= 0;
	virtual DWORD			GetCastleData		(int nIndex)							= 0;
	virtual int				GetLevelValue		()										= 0;
	virtual void			SetState			(DWORD dwState)							= 0;
	virtual DWORD			GetState			()										= 0;
	virtual void			ApplyBuild			(OBJID id, BYTE ucLevel, WORD usPosX, WORD usPosY)	= 0;
	virtual void			ApplyChange			(OBJID id, BYTE ucLevel, WORD usPosX, WORD usPosY)	= 0;
	virtual void			ApplyLevel			(OBJID id, BYTE ucLevel)				= 0;
	virtual void			ApplyRemove			(OBJID id)								= 0;
	virtual void			SendCmd28			()										= 0;
	virtual void			SendName146			(const char* pszName)					= 0;
	virtual void			SendName143			(const char* pszName)					= 0;
	virtual void			SendCmd41			(OBJID idType, DWORD dwData)			= 0;
	virtual void			SendCmd15			(DWORD dwData)							= 0;
	virtual void			SendCmd27			(DWORD dwData)							= 0;
	virtual void			SendCmd25			()										= 0;
	virtual void			SendCmd29Zero		()										= 0;
	virtual void			SendCmd42			(OBJID idType)							= 0;
	virtual void			ChangeRole			(DWORD dwData, OBJID id, OBJID idType, WORD usPosX, WORD usPosY)	= 0;
	virtual void			MoveUnit			(DWORD dwData, WORD usPosX, WORD usPosY, WORD usLevel)	= 0;
	virtual void			ChangeUnitLevel		(DWORD dwData, WORD usLevel)			= 0;
	virtual void			DelUnit				(DWORD dwData)							= 0;
	virtual void			UpgradeByType		(OBJID idType)							= 0;
	virtual DWORD			GetData244			()										= 0;
	virtual void			SetData244			(DWORD dwData)							= 0;
	virtual void			SetData248			(DWORD dwData)							= 0;
	virtual void			SetData24C			(DWORD dwData)							= 0;
	virtual DWORD			GetData24C			()										= 0;
	virtual void			ClearText			()										= 0;
	virtual void			AddText			(const CASTLE_TEXT& text)							= 0;
	virtual bool			GetText			(DWORD dwData04, DWORD dwData00, CASTLE_TEXT* pText)	= 0;
	virtual void			SetEffectFlag			(DWORD dwFlag, OBJID id)			= 0;
	virtual void			ShowEffect			()										= 0;
	virtual int				GetItemAmount		()										= 0;
	virtual CASTLE_ITEM*	GetItemByIndex		(int nIndex)							= 0;
	virtual CASTLE_ITEM*	GetItem				(OBJID id)								= 0;
	virtual void			OpenTalk			(int nIndex)							= 0;
	virtual void			TalkToUnit			(OBJID id)							= 0;
	virtual void			AddBuildTask			(OBJID idType, DWORD dwData)			= 0;
	virtual void			DelTaskByData			(DWORD dwData)							= 0;
	virtual BOOL			AddTask			(OBJID idType, OBJID id, int nAction, DWORD dwData, const CMyPos* pPosCell)	= 0;
	virtual BOOL			CancelTask			(OBJID id)							= 0;
	virtual void			ProcessTask			()										= 0;
	virtual void			UndoTask			(OBJID id)							= 0;
	virtual int			GetTaskAmount			()										= 0;
	virtual CASTLE_TASK*			GetTaskByIndex			(int nIndex)							= 0;
	virtual CASTLE_TASK*			GetTask			(OBJID id)							= 0;
	virtual void			DelTask			(OBJID id)							= 0;
	virtual void			AddRemoveTask			(OBJID idType, DWORD dwData, OBJID id, int nPosX, int nPosY)	= 0;
	virtual void			DelRemoveTask			(OBJID id)							= 0;
	virtual void			RestoreRemoveTask			(int nIndex)							= 0;
	virtual int			GetRemoveTaskAmount			()										= 0;
	virtual CASTLE_TASK*			GetRemoveTaskByIndex			(int nIndex)							= 0;
	virtual void			ProcessEffect			()										= 0;
	virtual BOOL			GetScaleFlag		()										= 0;
	virtual void			SetScaleFlag		(BOOL bFlag)							= 0;
	virtual void			PostPairs			(DWORD dwMask)							= 0;
	virtual void			AddPair			(DWORD dwData00, DWORD dwData04)			= 0;
	virtual void			SetName254			(const char* pszName)					= 0;
	virtual char*			GetName254			()										= 0;
	virtual DWORD			GetLevelLimit		()										= 0;
	virtual DWORD			GetData264			()										= 0;
	virtual void			SetData264			(DWORD dwData)							= 0;
};

class CCastleManager : public ICastleManager
{
public:
	CCastleManager();
	~CCastleManager();

	static ICastleManager*	GetInstance		();
	static void				Destroy			();

public:
	virtual void			Reset				();
	virtual void			Init				();
	virtual void			Slot2				();
	virtual void			Reinit				();
	virtual BOOL			IsState0			();
	virtual BOOL			IsState1			();
	virtual void			SetObjByDigits		(int nIndex, DWORD dwValue);
	virtual void			AddUnit				(DWORD dwData, OBJID idType, WORD usPosX, WORD usPosY);
	virtual void			DelRole				(OBJID id, BOOL bList);
	virtual IAni*			LoadAni				(int nIndex);
	virtual IAni*			GetIcon				(OBJID idType);
	virtual int				GetKind				(OBJID idType);
	virtual int				GetObjAmount		();
	virtual CastleObj*		GetObjByIndex		(int nIndex);
	virtual CastleObj*		GetObj				(OBJID id);
	virtual CastleObj*			GetObjByLevel			(OBJID idType, DWORD dwLevel);
	virtual BOOL			GetNextLevelObj		(OBJID idType, CastleObj* pObj);
	virtual BOOL			GetObjInfo			(OBJID idType, CastleObj* pObj);
	virtual BOOL			TestUpgrade			(OBJID id, int* pnResult);
	virtual void			Upgrade				(OBJID id);
	virtual void			GetObjBelowLevel	(VECTOR_CASTLEOBJ& setObj);
	virtual BOOL			GoTo				(const char* pszDest, const CMyPos& posTarget);
	virtual int				GetUnitAmount		();
	virtual CastleUnit*		GetUnitByIndex		(int nIndex);
	virtual CastleUnit*		GetUnit				(OBJID id);
	virtual const char*		GetUnitTypeName		(OBJID idType);
	virtual int				GetTypeIdAmount		();
	virtual OBJID			GetTypeIdByIndex	(int nIndex);
	virtual BOOL			IsTypeChanged		(OBJID idType);
	virtual CPlayer*		CreateRole			(OBJID id, OBJID idType, int nPosX, int nPosY, int nKind);
	virtual BOOL			GetRoleData			(OBJID id, DWORD* pdwData);
	virtual BOOL			GetRoleByData		(DWORD dwData, OBJID* pid);
	virtual void			SetCastleText		(int nIndex, const char* pszText);
	virtual void			SetCastleData		(int nIndex, DWORD dwData);
	virtual char*			GetCastleText		(int nIndex);
	virtual DWORD			GetCastleData		(int nIndex);
	virtual int				GetLevelValue		();
	virtual void			SetState			(DWORD dwState);
	virtual DWORD			GetState			();
	virtual void			ApplyBuild			(OBJID id, BYTE ucLevel, WORD usPosX, WORD usPosY);
	virtual void			ApplyChange			(OBJID id, BYTE ucLevel, WORD usPosX, WORD usPosY);
	virtual void			ApplyLevel			(OBJID id, BYTE ucLevel);
	virtual void			ApplyRemove			(OBJID id);
	virtual void			SendCmd28			();
	virtual void			SendName146			(const char* pszName);
	virtual void			SendName143			(const char* pszName);
	virtual void			SendCmd41			(OBJID idType, DWORD dwData);
	virtual void			SendCmd15			(DWORD dwData);
	virtual void			SendCmd27			(DWORD dwData);
	virtual void			SendCmd25			();
	virtual void			SendCmd29Zero		();
	virtual void			SendCmd42			(OBJID idType);
	virtual void			ChangeRole			(DWORD dwData, OBJID id, OBJID idType, WORD usPosX, WORD usPosY);
	virtual void			MoveUnit			(DWORD dwData, WORD usPosX, WORD usPosY, WORD usLevel);
	virtual void			ChangeUnitLevel		(DWORD dwData, WORD usLevel);
	virtual void			DelUnit				(DWORD dwData);
	virtual void			UpgradeByType		(OBJID idType);
	virtual DWORD			GetData244			();
	virtual void			SetData244			(DWORD dwData);
	virtual void			SetData248			(DWORD dwData);
	virtual void			SetData24C			(DWORD dwData);
	virtual DWORD			GetData24C			();
	virtual void			ClearText			();
	virtual void			AddText			(const CASTLE_TEXT& text);
	virtual bool			GetText			(DWORD dwData04, DWORD dwData00, CASTLE_TEXT* pText);
	virtual void			SetEffectFlag			(DWORD dwFlag, OBJID id);
	virtual void			ShowEffect			();
	virtual int				GetItemAmount		();
	virtual CASTLE_ITEM*	GetItemByIndex		(int nIndex);
	virtual CASTLE_ITEM*	GetItem				(OBJID id);
	virtual void			OpenTalk			(int nIndex);
	virtual void			TalkToUnit			(OBJID id);
	virtual void			AddBuildTask			(OBJID idType, DWORD dwData);
	virtual void			DelTaskByData			(DWORD dwData);
	virtual BOOL			AddTask			(OBJID idType, OBJID id, int nAction, DWORD dwData, const CMyPos* pPosCell);
	virtual BOOL			CancelTask			(OBJID id);
	virtual void			ProcessTask			();
	virtual void			UndoTask			(OBJID id);
	virtual int			GetTaskAmount			();
	virtual CASTLE_TASK*			GetTaskByIndex			(int nIndex);
	virtual CASTLE_TASK*			GetTask			(OBJID id);
	virtual void			DelTask			(OBJID id);
	virtual void			AddRemoveTask			(OBJID idType, DWORD dwData, OBJID id, int nPosX, int nPosY);
	virtual void			DelRemoveTask			(OBJID id);
	virtual void			RestoreRemoveTask			(int nIndex);
	virtual int			GetRemoveTaskAmount			();
	virtual CASTLE_TASK*			GetRemoveTaskByIndex			(int nIndex);
	virtual void			ProcessEffect			();
	virtual BOOL			GetScaleFlag		();
	virtual void			SetScaleFlag		(BOOL bFlag);
	virtual void			PostPairs			(DWORD dwMask);
	virtual void			AddPair			(DWORD dwData00, DWORD dwData04);
	virtual void			SetName254			(const char* pszName);
	virtual char*			GetName254			();
	virtual DWORD			GetLevelLimit		();
	virtual DWORD			GetData264			();
	virtual void			SetData264			(DWORD dwData);
	virtual void			SendCmd40			(const CMyPos* pPosCell);
	virtual void			SendCmd29			();
	virtual void			Slot99				(DWORD dwArg0, DWORD dwArg1, DWORD dwArg2);
	virtual void			Slot100				(DWORD dwArg0);

private:
	CMyPos		FindFreePos			(OBJID idType, int nPosX, int nPosY, int nRangeX, int nRangeY);
	void		SetRoleData			(OBJID id, DWORD dwData);
	OBJID		GetId				(int nKind);
	void		PostChange			(OBJID id, BOOL bObj);
	CASTLE_TASK*	GetRemoveTask	(OBJID id);

private:
	bool					m_bData04;
	OBJID					m_idNext[CASTLE_KIND_AMOUNT];
	MAP_CASTLEROLEDATA		m_mapRoleData;
	DWORD					m_dwCastleData[CASTLE_DATA_AMOUNT];
	char					m_szCastleText[CASTLE_TEXT_AMOUNT][256];
	VECTOR_CASTLEITEM		m_setItem;
	VECTOR_CASTLETASK		m_setTask17C;
	VECTOR_CASTLETASK		m_setTask18C;
	BOOL					m_bScaleFlag;
	OBJID					m_id1A0;
	DWORD					m_dwData1A4;
	DWORD					m_dwData1A8;
	CCastleObjSet			m_objObjSet;
	CCastleUnitSet			m_objUnitSet;
	VECTOR_CASTLETEXT		m_setText1E0;
	VECTOR_CASTLEPAIR		m_setPair1F0;
	CRoleEffect				m_objEffect200;
	CRoleEffect				m_objEffect214;
	int						m_nEffectX228;
	int						m_nEffectY22C;
	DWORD					m_dwFlag230;
	DWORD					m_dwData234;
	OBJID					m_idEffect238;
	int						m_nEffectX23C;
	int						m_nEffectY240;
	DWORD					m_dwData244;
	DWORD					m_dwData248;
	DWORD					m_dwData24C;
	DWORD					m_dwState;
	char					m_szName254[16];
	DWORD					m_dwData264;
};

ICastleManager*	CastleManagerQuery		();
void			CastleManagerDestroy	();

#endif
