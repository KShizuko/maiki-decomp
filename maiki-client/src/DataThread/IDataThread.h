#ifndef _IDATATHREAD_H_
#define _IDATATHREAD_H_

#ifdef	DATATHREAD_EXPORTS
#define DATATHREAD_API __declspec ( dllexport )
#else
#define DATATHREAD_API __declspec ( dllimport )
#endif

class IDataThreadObj
{
public:
	virtual __int64	GetID		( void ) = 0;
	virtual void	Load		( void ) = 0;
	virtual int		GetLoadMode	( void ) = 0;
	virtual void	Release		( void ) = 0;
};

#define DATATHREAD_LOADMODE_ATONCE	1

class IDataThread
{
public:
	virtual int				Release			( void ) = 0;
	virtual void			SetPriority		( int nPriority ) = 0;
	virtual void			SetLoadAtOnce	( bool bAtOnce ) = 0;
	virtual IDataThreadObj*	GetLoaded		( void ) = 0;
	virtual IDataThreadObj*	AddRequest		( IDataThreadObj* pObj ) = 0;
	virtual BOOL			IsIdle			( void ) = 0;
	virtual BOOL			Process			( void ) = 0;
};

DATATHREAD_API IDataThread* DataThreadCreateNew ( void );

#endif
