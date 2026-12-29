#if !defined(AFX_BITIDSET_H__INCLUDED_)
#define AFX_BITIDSET_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <windows.h>
#include <vector>

typedef struct
{
	DWORD	idType;
	DWORD	dwLevel;
	DWORD	dwExp;
	UCHAR	ucFlag;
}TrainSkillInfo;

class CBitIdSet
{
public:
	CBitIdSet();
	~CBitIdSet();

	std::vector<DWORD>*	GetList		(int nIndex);
	void			ClearAll	(void);
	BOOL			SetMask		(DWORD dwLow, DWORD dwHigh, int nIndex);
	int				GetAmount	(int nIndex);
	DWORD			GetByIndex	(int nPos, int nIndex);
	class IAni*		GetIcon		(DWORD idType, int nExigence);

	void			SetTrainSkillExp	(DWORD idType, DWORD dwExp);
	void			SetTrainSkill		(DWORD idType, DWORD dwLevel, DWORD dwExp, UCHAR ucFlag);
	TrainSkillInfo*	GetTrainSkillByData	(DWORD dwData);
	void			ClearFlag8			(void);
	TrainSkillInfo*	GetTrainSkill		(DWORD idType);

	static int		GetEudBookExpData			(int nIndex);
	int				GetMonsterPlantSortAmount	(void);
	const char*		GetMonsterPlantSortTitle	(int nIndex);
	const char*		GetMonsterPlantSortName		(const char* pszTitle);
	int				GetMonsterPlantAmount		(const char* pszTitle);
	const char*		GetEudBookDes				(DWORD idDes, int nValue);
	const char*		GetMonsterPlantText			(const char* pszTitle, UINT nIndex);
	int				GetMonsterPlantId			(const char* pszTitle, UINT nIndex);

private:
	std::vector<DWORD>	m_setId[5];
	std::vector<TrainSkillInfo>	m_setTrainSkill;
};

extern CBitIdSet	g_objBitIdSet;

#endif
