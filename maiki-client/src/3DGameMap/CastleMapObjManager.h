#if !defined(AFX_CASTLEMAPOBJMANAGER_H__INCLUDED_)
#define AFX_CASTLEMAPOBJMANAGER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <string>
#include <vector>

class CMapObj;
class CRole;

struct CASTLEMAPOBJ_INFO
{
	std::string	strAniFile;
	std::string	strAniTitle;
	int			nDir;
	OBJID		idType;
	OBJID		id;
	int			nPosX;
	int			nPosY;
	int			nRangeX;
	int			nRangeY;
	int			nScopeX;
	int			nScopeY;
	std::vector<int>*	pSetForbidTerrain;
	int			nKind;
	CMapObj*	pObj;
};

class CCastleMapObjManager
{
public:
	CCastleMapObjManager();
	~CCastleMapObjManager();

private:
	std::vector<CASTLEMAPOBJ_INFO*>	m_setObj;
	CASTLEMAPOBJ_INFO*				m_pMouseObj;
	std::vector<RECT>				m_setRect;
	friend struct CastleMapObjManagerProbe;

public:
	void	Process			();
	void	Clear			();
	BOOL	AddMapObj		(OBJID idType, int nDir, OBJID id, int nPosX, int nPosY, int nKind);
	BOOL	AddRole			(CRole* pRole, OBJID id, OBJID idType, int nPosX, int nPosY, int nKind);
	BOOL	DelObj			(OBJID id);
	int		GetDir			(OBJID id);
	int		SetDir			(OBJID id, int nDir);
	void	SetPos			(OBJID id, int nPosX, int nPosY);
	void	GetPos			(OBJID id, CMyPos& posCell);
	BOOL	IsFocus			(OBJID id);
	void	Show			();
	void	SetARGB			(OBJID id, DWORD dwARGB);
	BOOL	CanPlace		();

private:
	BOOL	CreateScene		(CASTLEMAPOBJ_INFO* pInfo, OBJID idType, int nMode, int nDir, OBJID id, int nPosX, int nPosY);
	BOOL	CreateBuilding	(CASTLEMAPOBJ_INFO* pInfo, OBJID idType, int nPosX, int nPosY, BOOL bFlag);
	BOOL	CreateFurniture	(CASTLEMAPOBJ_INFO* pInfo, OBJID idType, int nMode, int nDir, OBJID id, int nPosX, int nPosY);
	void	ClearMask		(CASTLEMAPOBJ_INFO* pInfo);
	void	SetMask			(CASTLEMAPOBJ_INFO* pInfo);
	void	ProcessMouseObj	();
	void	ShowCell		(int nPosX, int nPosY, DWORD dwColor);
	static BOOL	IsForbidTerrain	(DWORD dwTerrain, std::vector<int>* pSetTerrain);
};

#endif
