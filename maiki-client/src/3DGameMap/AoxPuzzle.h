#if !defined(AFX_AOXPUZZLE_H__INCLUDED_)
#define AFX_AOXPUZZLE_H__INCLUDED_

#include "BaseFunc.h"
#include <string>
#include <vector>
#include <map>
#include <new>
using namespace std;

class IAni;
class IPuzzleTriangle;
class IPuzzleBlock;
class ITargetBmp;

struct TqLayer
{
	WORD		wMaterial;
	DWORD		dwAlphaMask;
	int			nReserved;
	BYTE		byReserved;
	BYTE		bHead;
	TqLayer*	pNext;

	TqLayer();
	void		Add		(const TqLayer& info);
	TqLayer*	GetLast	(void);
	void		Destroy	(void);
};

struct TqMaterial
{
	string		strName;
	string		strFile;
	string		strTitle;
	DWORD		dwSrcBlend;
	DWORD		dwDestBlend;
	DWORD		dwColorOp;
	int			nType;
	int			nReserved;
};

struct TqVertex
{
	BYTE		byMaterial;
	BYTE		byShape;
	BYTE		byFrame;
	BYTE		byFlag;
	TqVertex()	{ byMaterial = 0xFF; }
};

class CAoxPuzzle
{
public:
	CAoxPuzzle();
	virtual ~CAoxPuzzle();

	bool	Load	(const char* pszFile);
	void	Show	(int nPosX, int nPosY);
	int		GetWidth	(void);
	int		GetHeight	(void);
	void	Process	(void);
	void	PreLoad	(int nPosX, int nPosY);
	void	Destroy	(void);

private:
	void		Create	(int nCols, int nRows);
	bool		LoadMaterial	(FILE* fp);
	bool		LoadShape		(FILE* fp);
	IAni*		GetAni	(WORD wMaterial);
	bool		IsGround	(WORD wMaterial);
	void		SetBlend	(WORD wMaterial);
	TqLayer*	GetBlock	(int nCellX, int nCellY);
	TqLayer*	GetBlockByIndex	(int nBlockX, int nBlockY);
	bool		GetShape	(WORD wShape, TqMaterial& info);
	void		GetVertex	(int nX, int nY, TqVertex& info);
	bool		IsFullVertex	(int nX, int nY);
	void		ShowVertexShape	(int nX, int nY, int nShowX, int nShowY, int nWidth, int nHeight);
	void		ShowVertexCorner	(int nX, int nY, int nShowX, int nShowY, int nWidth, int nHeight);
	void		SetLayerTriangle	(TqLayer* pLayer, int nX, int nY, int nShowX, int nShowY, int nTriangle, int nPass, int* pnLayer);
	void		PrepareAlpha	(ITargetBmp* pTarget, int nBlockX, int nBlockY);
	void		RenderBlock	(ITargetBmp* pTarget, int nBlockX, int nBlockY);
	static int	RoundDouble	(double fValue);
	static __int64	BlockKey	(int nBlockX, int nBlockY);

private:
	int					m_nBlockSize;
	int					m_nCols;
	int					m_nRows;
	int					m_nVersion;
	IPuzzleTriangle*	m_pPuzzleTriangle;
	IPuzzleBlock*		m_pBlock;
	vector<TqLayer*>		m_vSetPuzzleUnitData;
	map<DWORD, TqVertex>	m_mapVertex;
	vector<TqMaterial*>		m_setMaterial;
	vector<TqMaterial*>		m_setShape;
	map<DWORD, DWORD>		m_mapReserved;
	BYTE				m_abyAlpha[25];
	BYTE				m_abyAlphaLast[25];
	map<__int64, ITargetBmp*>	m_mapTarget;
	friend struct AoxPuzzleProbe;
};

inline TqLayer::TqLayer()
{
	wMaterial	= 0xFFFF;
	dwAlphaMask	= 0;
	nReserved	= -1;
	byReserved	= 0;
	bHead		= 0;
	pNext		= NULL;
}

inline void TqLayer::Add(const TqLayer& info)
{
	if (wMaterial == 0xFFFF)
	{
		dwAlphaMask	= info.dwAlphaMask;
		wMaterial	= info.wMaterial;
		return;
	}
	TqLayer* pNewLayer = new (std::nothrow) TqLayer;
	assert(pNewLayer);
	TqLayer* pLast	= this;
	if (pNext)
		pLast = pNext->GetLast();
	pLast->pNext			= pNewLayer;
	pNewLayer->dwAlphaMask	= info.dwAlphaMask;
	pNewLayer->wMaterial	= info.wMaterial;
	pNewLayer->pNext		= NULL;
}

inline TqLayer* TqLayer::GetLast(void)
{
	TqLayer* pLayer = this;
	while (pLayer->pNext)
		pLayer = pLayer->pNext;
	return pLayer;
}

inline void TqLayer::Destroy(void)
{
	if (pNext)
	{
		pNext->Destroy();
		pNext = NULL;
	}
	delete this;
}

#endif
