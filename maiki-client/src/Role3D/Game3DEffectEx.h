#if !defined(AFX_GAME3DEFFECTEX_H__2DCBEF81_684D_4AF9_AB9B_029B8E3C6E21__INCLUDED_)
#define AFX_GAME3DEFFECTEX_H__2DCBEF81_684D_4AF9_AB9B_029B8E3C6E21__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "BaseFunc.h"
#include "d3dx8compat.h"
#include "3DEffect.h"

#ifdef	ROLE3D_EXPORTS
#define ROLE3D_API __declspec ( dllexport )
#else
#define ROLE3D_API __declspec ( dllimport )
#endif

struct Game3DEffectIdInfo
{
	OBJID idEffect;
	OBJID idTexture;
	PTCL_INFO* pPtclInfo;
	ShapeBackupInfo* pShapeInfoBuf;
	int nShapes;
	BOOL bLoaded;
	Game3DEffectIdInfo();
	~Game3DEffectIdInfo();
};

enum
{
	_GAME3DEFFECT_STATE_NEW		= 0,
	_GAME3DEFFECT_STATE_DELAY	= 1,
	_GAME3DEFFECT_STATE_PLAYING	= 2,
	_GAME3DEFFECT_STATE_LOOPGAP	= 3,
	_GAME3DEFFECT_STATE_ENDED	= 4,
};

struct Game3DEffectExInfo
{
	Game3DEffectIdInfo* pIDInfo;
	int		nInfoAmount;
	char	szIndex[64];
	DWORD	dwTimeDelay;
	DWORD	dwCurrentFrameIndex;
	DWORD	dwTimeBegin;
	DWORD	dwFrameInterval;
	DWORD	dwLoopTime;
	DWORD	dwLoopInterval;
	int		nOffsetX;
	int		nOffsetY;
	int		nOffsetZ;
	int		nState;
	bool	bAutoDelete;
	int		nASB[8];
	int		nADB[8];
	float	fPosX, fPosY, fPosZ;
	float	fScaleX, fScaleY, fScaleZ;
	float	fRotateX, fRotateY, fRotateZ;
	DWORD	dwColor;
	DWORD	dwPauseTime;
	int		nId;
	DWORD	dwShowCount;

	Game3DEffectExInfo();
	~Game3DEffectExInfo();
};

#include <deque>
using namespace std;
typedef deque<Game3DEffectExInfo*>DEQUE_3DEFFECTEXINFO;

class IGame3DEffectHandler
{
public:
	virtual void	OnStart		( int nId ) = 0;
	virtual void	OnLoop		( int nId ) = 0;
	virtual void	OnLoopGap	( int nId ) = 0;
	virtual void	OnEnd		( int nId ) = 0;
	virtual void	OnDelete	( int nId ) = 0;
};

class IGame3DEffect
{
public:
	virtual DWORD	Release		( void ) = 0;
	virtual BOOL	Process		( void ) = 0;
	virtual void	Clear		( void ) = 0;
	virtual BOOL	Show		( CMyPos posWorld, int nId = -1 ) = 0;
	virtual int		Add			( const char* pszIndex, bool bAutoDelete = true ) = 0;
	virtual void	Delete		( int nId ) = 0;
	virtual void	DeleteByName( const char* pszIndex ) = 0;
	virtual void	Pause		( int nId = -1 ) = 0;
	virtual void	Resume		( int nId = -1 ) = 0;
	virtual void	SkipFrames	( int nFrames, int nId = -1 ) = 0;
	virtual void	SkipTime	( DWORD dwTime, int nId = -1 ) = 0;
	virtual void	Rotate		( float x, float y, float z, int nIndex = -1, bool bById = true ) = 0;
	virtual void	Scale		( float x, float y, float z, int nIndex = -1, bool bById = true ) = 0;
	virtual void	SetPos		( float x, float y, float z, int nIndex = -1, bool bById = true ) = 0;
	virtual void	SetDir		( int nId, int nAngle ) = 0;
	virtual void	BindMatrix	( D3DXMATRIXA16* pMatrix, int nId = -1 ) = 0;
	virtual void	Reset		( void ) = 0;
	virtual void	SetOffset3	( int nX, int nY, int nZ, int nId = -1 ) = 0;
	virtual void	SetOffset	( int nOffset ) = 0;
	virtual void	SetHeight	( float fHeight ) = 0;
	virtual void	SetOblique	( BOOL bOblique ) = 0;
	virtual void	SetColor	( DWORD dwColor, int nId = -1 ) = 0;
	virtual void	SetBlend	( int nASB, int nADB, int nId = -1, int nPart = -1 ) = 0;
	virtual DWORD	GetFrames	( int nId = -1 ) = 0;
	virtual BOOL	TestEffect	( const char* pszIndex ) = 0;
	virtual int		GetId		( const char* pszIndex ) = 0;
	virtual void	EverPlay	( int nId = -1 ) = 0;
	virtual void	SetHandler	( IGame3DEffectHandler* pHandler ) = 0;
	virtual void	SetFrameInterval ( DWORD dwInterval, int nId = -1 ) = 0;
	virtual DWORD	GetDelayFrames ( int nId ) = 0;
	virtual void	SetCurFrame	( int nFrame, int nId = -1 ) = 0;
	virtual void	SetTransformPart ( bool bTransform ) = 0;
	virtual ~IGame3DEffect() {}
};

extern "C" ROLE3D_API IGame3DEffect* Game3DEffectCreate ( IGame3DEffectHandler* pHandler );

class CGame3DEffectEx2 : public IGame3DEffect
{
public:
	CGame3DEffectEx2(IGame3DEffectHandler* pHandler);
	virtual ~CGame3DEffectEx2();

public:
	virtual DWORD	Release		( void );
	virtual BOOL	Process		( void );
	virtual void	Clear		( void );
	virtual BOOL	Show		( CMyPos posWorld, int nId = -1 );
	virtual int		Add			( const char* pszIndex, bool bAutoDelete = true );
	virtual void	Delete		( int nId );
	virtual void	DeleteByName( const char* pszIndex );
	virtual void	Pause		( int nId = -1 );
	virtual void	Resume		( int nId = -1 );
	virtual void	SkipFrames	( int nFrames, int nId = -1 );
	virtual void	SkipTime	( DWORD dwTime, int nId = -1 );
	virtual void	Rotate		( float x, float y, float z, int nIndex = -1, bool bById = true );
	virtual void	Scale		( float x, float y, float z, int nIndex = -1, bool bById = true );
	virtual void	SetPos		( float x, float y, float z, int nIndex = -1, bool bById = true );
	virtual void	SetDir		( int nId, int nAngle );
	virtual void	BindMatrix	( D3DXMATRIXA16* pMatrix, int nId = -1 );
	virtual void	Reset		( void );
	virtual void	SetOffset3	( int nX, int nY, int nZ, int nId = -1 );
	virtual void	SetOffset	( int nOffset ){m_nOffsetY = nOffset;}
	virtual void	SetHeight	( float fHeight );
	virtual void	SetOblique	( BOOL bOblique ){m_bOblique = bOblique;}
	virtual void	SetColor	( DWORD dwColor, int nId = -1 );
	virtual void	SetBlend	( int nASB, int nADB, int nId = -1, int nPart = -1 );
	virtual DWORD	GetFrames	( int nId = -1 );
	virtual BOOL	TestEffect	( const char* pszIndex );
	virtual int		GetId		( const char* pszIndex );
	virtual void	EverPlay	( int nId = -1 );
	virtual void	SetHandler	( IGame3DEffectHandler* pHandler ){m_pHandler = pHandler;}
	virtual void	SetFrameInterval ( DWORD dwInterval, int nId = -1 );
	virtual DWORD	GetDelayFrames ( int nId );
	virtual void	SetCurFrame	( int nFrame, int nId = -1 );
	virtual void	SetTransformPart ( bool bTransform ){m_bTransformPart = bTransform;}

	void	ShowPart	( class C3DRolePart* pPart );
private:
	int		m_nOffsetY;
	float	m_Height;
	BOOL	m_bOblique;
	int		m_nUnused;
	float	m_fX, m_fY, m_fZ;
	float	m_fPosX, m_fPosY, m_fPosZ;
	float	m_fScaleX, m_fScaleY, m_fScaleZ;
private:
	void Show(Game3DEffectExInfo* pInfo, CMyPos posWorld);
	void ShowPart(Game3DEffectExInfo* pInfo, class C3DRolePart* pPart);
	BOOL Process(Game3DEffectExInfo* pInfo);
	BOOL IsLoaded(Game3DEffectExInfo* pInfo);
private:
	DEQUE_3DEFFECTEXINFO m_setInfo;
	IGame3DEffectHandler* m_pHandler;
	bool	m_bTransformPart;

};

extern int g_nAdjustOblique;
extern int g_nAdjustSimpleObj;
extern int g_nAdjustEffect;
extern int g_nAdjustEffectOrder;
const int _ADJUST_UNSET = 0x05BAACFB;

#endif
