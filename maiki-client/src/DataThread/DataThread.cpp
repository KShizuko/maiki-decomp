#pragma warning(disable:4786)
#include <windows.h>
#include <new>
#include <vector>
#include "IDataThread.h"

class CDataLock
{
public:
	CDataLock	( void )	{ ::InitializeCriticalSection ( &m_cs ) ; }
	~CDataLock	( void )	{ ::DeleteCriticalSection ( &m_cs ) ; }

	CRITICAL_SECTION	m_cs;
};

class CDataAutoLock
{
public:
	CDataAutoLock	( CRITICAL_SECTION* pcs )	{ m_pcs = pcs ; ::EnterCriticalSection ( m_pcs ) ; }
	~CDataAutoLock	( void )					{ ::LeaveCriticalSection ( m_pcs ) ; }

	CRITICAL_SECTION*	m_pcs;
};

class CDataThread : public IDataThread
{
public:
	CDataThread		( void ) ;
	~CDataThread	( void ) ;

	virtual int				Release			( void ) ;
	virtual void			SetPriority		( int nPriority ) ;
	virtual void			SetLoadAtOnce	( bool bAtOnce ) ;
	virtual IDataThreadObj*	GetLoaded		( void ) ;
	virtual IDataThreadObj*	AddRequest		( IDataThreadObj* pObj ) ;
	virtual BOOL			IsIdle			( void ) ;
	virtual BOOL			Process			( void ) ;

	HANDLE	m_hThread;
	bool	m_bLoadAtOnce;
};

static CDataLock						s_lock;
static std::vector<IDataThreadObj*>	s_setLoaded;
static std::vector<IDataThreadObj*>	s_setLoading;
static std::vector<IDataThreadObj*>	s_setRequest;
static HANDLE	s_hEventQuit	= NULL;
static HANDLE	s_hEventLoad	= NULL;
static BOOL		s_bIdle			= TRUE;

static void DataThreadProc ( void* pParam )
{
	HANDLE hEvent[2] = { s_hEventLoad, s_hEventQuit } ;
	if ( ::WaitForMultipleObjects ( 2, hEvent, FALSE, INFINITE ) == WAIT_OBJECT_0 )
	{
		do
		{
			s_bIdle = FALSE ;
			while ( !s_setLoading.empty () )
			{
				CDataAutoLock lock ( &s_lock.m_cs ) ;
				IDataThreadObj* pObj = *s_setLoading.begin () ;
				s_setLoading.erase ( s_setLoading.begin () ) ;
				pObj->Load () ;
				s_setLoaded.push_back ( pObj ) ;
			}
			s_bIdle = TRUE ;
		}
		while ( ::WaitForMultipleObjects ( 2, hEvent, FALSE, INFINITE ) == WAIT_OBJECT_0 ) ;
	}
	s_bIdle = TRUE ;
}

CDataThread::CDataThread ( void )
{
	m_hThread = NULL ;
	DWORD dwThreadID = 0 ;
	s_hEventLoad = ::CreateEvent ( NULL, FALSE, FALSE, NULL ) ;
	if ( !s_hEventLoad )
		return ;
	s_hEventQuit = ::CreateEvent ( NULL, FALSE, FALSE, NULL ) ;
	if ( !s_hEventQuit )
		return ;
	s_bIdle = TRUE ;
	m_bLoadAtOnce = false ;
	m_hThread = ::CreateThread ( NULL, 0, (LPTHREAD_START_ROUTINE)DataThreadProc, this, CREATE_SUSPENDED, &dwThreadID ) ;
	::ResumeThread ( m_hThread ) ;
}

CDataThread::~CDataThread ( void )
{
	if ( m_hThread )
	{
		::SetEvent ( s_hEventQuit ) ;
		::Sleep ( 100 ) ;
		::CloseHandle ( m_hThread ) ;
		m_hThread = NULL ;
	}
	if ( s_hEventLoad )
	{
		::CloseHandle ( s_hEventLoad ) ;
		s_hEventLoad = NULL ;
	}
	if ( s_hEventQuit )
	{
		::CloseHandle ( s_hEventQuit ) ;
		s_hEventQuit = NULL ;
	}
	std::vector<IDataThreadObj*>::iterator it;
	for ( it = s_setLoading.begin () ; it != s_setLoading.begin () ; it++ )
		( *it )->Release () ;
	for ( it = s_setRequest.begin () ; it != s_setRequest.begin () ; it++ )
		( *it )->Release () ;
	for ( it = s_setLoaded.begin () ; it != s_setLoaded.begin () ; it++ )
		( *it )->Release () ;
	::CloseHandle ( m_hThread ) ;
}

int CDataThread::Release ( void )
{
	delete this ;
	return 0 ;
}

void CDataThread::SetPriority ( int nPriority )
{
	if ( m_hThread )
		::SetThreadPriority ( m_hThread, nPriority ) ;
}

void CDataThread::SetLoadAtOnce ( bool bAtOnce )
{
	m_bLoadAtOnce = bAtOnce ;
}

IDataThreadObj* CDataThread::GetLoaded ( void )
{
	if ( !this->IsIdle () )
		return NULL ;
	::EnterCriticalSection ( &s_lock.m_cs ) ;
	if ( !s_setLoaded.empty () )
	{
		IDataThreadObj* pObj = *s_setLoaded.begin () ;
		s_setLoaded.erase ( s_setLoaded.begin () ) ;
		::LeaveCriticalSection ( &s_lock.m_cs ) ;
		return pObj ;
	}
	::LeaveCriticalSection ( &s_lock.m_cs ) ;
	return NULL ;
}

IDataThreadObj* CDataThread::AddRequest ( IDataThreadObj* pObj )
{
	if ( pObj->GetLoadMode () == DATATHREAD_LOADMODE_ATONCE || m_bLoadAtOnce )
	{
		pObj->Load () ;
		return pObj ;
	}
	s_setRequest.push_back ( pObj ) ;
	return NULL ;
}

BOOL CDataThread::IsIdle ( void )
{
	return s_bIdle ;
}

BOOL CDataThread::Process ( void )
{
	if ( !this->IsIdle () )
		return FALSE ;
	if ( !s_setRequest.empty () )
	{
		CDataAutoLock lock ( &s_lock.m_cs ) ;
		bool bNew = false ;
		std::vector<IDataThreadObj*>::iterator it;
		for ( it = s_setRequest.begin () ; it != s_setRequest.end () ; it++ )
		{
			bNew = true ;
			s_setLoading.push_back ( *it ) ;
		}
		s_setRequest.clear () ;
		if ( bNew )
			::SetEvent ( s_hEventLoad ) ;
	}
	if ( !s_setLoaded.empty () )
		return TRUE ;
	return FALSE ;
}

DATATHREAD_API IDataThread* DataThreadCreateNew ( void )
{
	return new ( std::nothrow ) CDataThread ;
}
