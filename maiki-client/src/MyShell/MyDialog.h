#if !defined(AFX_MYDIALOG_H__INCLUDED_)
#define AFX_MYDIALOG_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <vector>
#include <map>
#include <list>
#include <string>

class CMyDialog ;

class IDlgProxy
{
public:
	virtual void		Open		() = 0 ;
	virtual void		Close		() = 0 ;
	virtual CMyDialog*	GetDialog	() = 0 ;
};

struct DLG_TASK
{
	DLG_TASK ( int nTaskMode, DWORD dwTaskTime ) : nMode ( nTaskMode ), dwTime ( dwTaskTime ) {}

	int		nMode ;
	DWORD	dwTime ;
	std::map<DWORD, IDlgProxy*>	mapProxy ;
};

class CMyDialog : public CDialog
{
public:
	CMyDialog ( UINT nIDTemplate, CWnd* pParent = NULL ) ;
	virtual ~CMyDialog () ;

	enum { SLIDE_NONE = 0, SLIDE_IN = 1, SLIDE_OUT = 2 } ;
	enum { SLIDE_DEFAULT_TIME = 300 } ;

public:
	CPoint	m_ptCursor ;
	CPoint	m_Pnt ;
	CPoint	m_ptWnd ;
	DWORD	m_dwSlideBegin ;
	float	m_fSlideStep ;
	int		m_nSlideState ;
	int		m_nSlideTime ;
	int		m_nSlideFrom ;
	BOOL	m_bShow ;
	BOOL	m_bDrag ;
	BOOL	m_bDragging ;
	CPoint	m_ptDragPos ;
	int		m_nIDD ;
	BOOL	m_bIniPlaced ;
	CWnd*	m_pParent ;
	bool	m_bCreated ;
	int		m_nCmdShow ;
	CRect	m_rcPos ;
	int		m_nCreateMode ;
	std::string	m_strBg ;
	DWORD	m_dwSerial ;
	BOOL	m_bSlideReset ;

public:
	BOOL	DoCreate		( UINT nIDTemplate, CWnd* pParent, bool bShow, bool bEnable ) ;
	BOOL	Register		( UINT nIDTemplate, CWnd* pParent, int nMode, int nReserved ) ;
	void	BringToTop		() ;
	void	ArrangeTop		() ;
	BOOL	SlideStep		( int nFrom, int nTo ) ;
	int		GetSlideOffset	() ;
	void	OnEnableDialog	( BOOL bEnable ) ;
	void	BeginDrag		() ;
	void	EndDrag			() ;
	void	OnDragTimer		() ;
	DWORD	GetSerial		() ;
	void	SetDlgPos		( int x, int y, int cx, int cy ) ;
	void	GetDlgRect		( LPRECT lpRect ) ;
	void	MouseEvent		( int x, int y, int nEvent ) ;

	static void		RemoveSliding	( DWORD dwSerial ) ;
	static BOOL		IsSliding		( DWORD dwSerial ) ;
	static void		AddSliding		( DWORD dwSerial ) ;
	static void		RemoveShown		( DWORD dwSerial, CMyDialog* pDlg ) ;
	static void		AddShown		( DWORD dwSerial, CMyDialog* pDlg ) ;
	static void		HideAll			() ;
	static void		BeginRestore	() ;
	static void		ProcessRestore	() ;
	static void		AddProxy		( DWORD dwSerial, IDlgProxy* pProxy ) ;
	static void		DestroyProxies	() ;
	static DLG_TASK*	CreateTask	( int nMode, int nDelay ) ;
	static void		AddTaskDlg		( DLG_TASK* pTask, CMyDialog* pDlg ) ;
	static void		QueueTask		( DLG_TASK* pTask ) ;
	static void		ProcessTasks	() ;
	static BOOL		IsAnyCaptureKey	() ;
	static void		AddKeyDlg		( CMyDialog* pDlg ) ;
	static void		AddTopDlg		( CMyDialog* pDlg ) ;
	static BOOL CALLBACK	EnumDlgProc	( HWND hWnd, LPARAM lParam ) ;
	static void		AddDrawn		( std::list<CMyDialog*>& setDlg, CMyDialog* pDlg )	{ setDlg.push_front ( pDlg ) ; }
	static std::map<HWND, CMyDialog*>&	GetDlgMap () ;
	static void		ShowAll			() ;

	static std::vector<DWORD>				s_setShown ;
	static std::map<HWND, CMyDialog*>		s_mapDlg ;
	static std::vector<DWORD>				s_setSaved ;
	static std::map<DWORD, IDlgProxy*>		s_mapProxy ;
	static std::vector<DLG_TASK*>			s_setTask ;
	static std::vector<DWORD>				s_setSliding ;
	static std::vector<CMyDialog*>			s_setTop ;
	static std::vector<CMyDialog*>			s_setKey ;
	static std::vector<CWnd*>				s_setBottom ;
	static DWORD	s_dwRestoreBegin ;
	static DWORD	s_dwSerialCount ;
	static BOOL		s_bRestore ;
	static BOOL		s_bMouseMove ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	virtual BOOL	Show			() ;
	virtual void	BeforeClose		() ;
	virtual void	AfterOpen		() ;
	virtual BOOL	EnableWindow	( BOOL bEnable = TRUE ) ;
	virtual BOOL	ShowWindow		( int nCmdShow ) ;
	virtual void	MoveWindow		( int x, int y, int nWidth, int nHeight, BOOL bRepaint = TRUE ) ;
	virtual void	MoveWindow		( LPCRECT lpRect, BOOL bRepaint = TRUE ) ;
	virtual BOOL	IsWindowEnabled	() ;
	virtual BOOL	IsWindowVisible	() ;
	virtual void	AfterCreate		() ;
	virtual BOOL	IsCaptureKey	() ;

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnMove(int x, int y);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
};

#endif
