#if !defined(AFX_MYPROGRESS_H__5EB25FBE_E467_490D_8D85_C86A9AA0B826__INCLUDED_)
#define AFX_MYPROGRESS_H__5EB25FBE_E467_490D_8D85_C86A9AA0B826__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class IGame3DEffect;

const int		MY_PROGRESS_V		=	0;
const int		MY_PROGRESS_HLEFT	=	10;
const int		MY_PROGRESS_HRIGHT	=	11;
const int		MY_PROGRESS_BLOCK   =	36;

class CMyProgress : public CProgressCtrl
{
public:
	CMyProgress();

private:
	struct MyProgressParameter
	{
		char		m_strProgressID[64] ;
		BOOL		m_bBorder ;
		CPoint		m_BorderOffset ;
		CPoint		m_IntPoint ;
		int			m_nWidth ;
		int			m_nHWidth ;
		int			m_nHeight ;
		float		m_nStep ;
		float		m_fAddStep ;
		BYTE		m_btType ;
		int			m_nMax ;
		int			m_nUpper ;
		int			m_nLower ;
		BYTE		m_btShowMode ;
	} m_PrgPar ;
	DWORD			m_dwMouseMoveMsg ;
	CPoint			m_EffectPoint ;
	IGame3DEffect*	m_pEffect ;

public:

	public:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	void SetProgressID(char* ProgressID);
	void SetWidthAndHeight( int nWidth, int nHeight, int nHWidth );
	void SetRange( int nUpper, int nLower );
	void ResetValue( int nLower, int nUpper );
	BOOL Init ( int xPos, int yPos, char *ProgressID, int nLower, int nUpper, BYTE btType, BOOL bBorder = false, CPoint BorderPnt = CPoint ( 0, 0 ) );
	void Show ( int x, int y, int nPos, int nCurpos, UCHAR ucAlpha=255, bool bEffectAtEnd=false);
	void SetIntPoint ( int x, int y );
	void AddEffect ( const char* pszEffect, bool bEverPlay );
	void DelEffect ( const char* pszEffect );
	virtual ~CMyProgress();

protected:
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnMove(int x, int y);

	DECLARE_MESSAGE_MAP()
	friend struct MyProgressProbe;
};

#endif
