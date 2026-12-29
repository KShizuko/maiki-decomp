#include "stdafx.h"
#include "FieldTips.h"
#include "FeatureHub.h"
#include "MyGameDataImp.h"
#include <new>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CRealmStatusTip::CRealmStatusTip()
{
	m_dwData098 = 0 ;
	m_idRealm = 0 ;
}

CRealmStatusTip::~CRealmStatusTip()
{
}

void CRealmStatusTip::ShowTip()
{
	if ( this->IsMouseOver () )
	{
		CRealmSet* pSet = FeatureHubQuery ()->GetRealmSet () ;
		if ( pSet )
			pSet->ShowDesc ( m_idRealm, m_rc.right, m_rc.bottom ) ;
	}
}

static CRealmStatusTips* s_pRealmStatusTips = NULL ;

CRealmStatusTips* RealmStatusTipsQuery()
{
	if ( s_pRealmStatusTips == NULL )
		s_pRealmStatusTips = new ( std::nothrow ) CRealmStatusTips ( 4, "PublicSelectD" ) ;
	return s_pRealmStatusTips ;
}

void RealmStatusTipsDestroy()
{
	if ( s_pRealmStatusTips != NULL )
		delete s_pRealmStatusTips ;
	s_pRealmStatusTips = NULL ;
}

CRealmStatusTips::CRealmStatusTips(int nType, const char* pszName)
	: CStatusTips ( nType, pszName )
{
	CRealmSet* pSet = FeatureHubQuery ()->GetRealmSet () ;
	if ( pSet )
		pSet->m_pObserver = this ;
}

CRealmStatusTips::~CRealmStatusTips()
{
}

BOOL CRealmStatusTips::HasRealmTip(__int64 i64Flag, OBJID idRealm)
{
	std::vector<CStatusTip*>::iterator itEnd = m_setTip.end () ;
	for ( std::vector<CStatusTip*>::iterator it = m_setTip.begin (); it != itEnd; it++ )
	{
		CRealmStatusTip* pTip = ( CRealmStatusTip* )*it ;
		if ( pTip->m_info.i64Flag == i64Flag && pTip->m_idRealm == idRealm )
			return true ;
	}
	return false ;
}

void CRealmStatusTips::RemoveRealmTip(__int64 i64Flag, OBJID idRealm)
{
	std::vector<CStatusTip*>::iterator it = m_setTip.begin () ;
	while ( it != m_setTip.end () )
	{
		CRealmStatusTip* pTip = ( CRealmStatusTip* )*it ;
		if ( pTip->m_info.i64Flag == i64Flag && pTip->m_idRealm == idRealm )
		{
			delete pTip ;
			it = m_setTip.erase ( it ) ;
		}
		else
			it++ ;
	}
}

void CRealmStatusTips::OnEnter(OBJID idType, OBJID id)
{
	if ( this->HasRealmTip ( idType, id ) )
		return ;
	RealmTypeInfo* pInfo = MyGameDataImpQuery ()->GetRealmTip ( idType ) ;
	if ( pInfo == NULL )
		return ;
	CRealmStatusTip* pTip = new ( std::nothrow ) CRealmStatusTip ;
	pTip->m_info.strTitle = pInfo->strSection ;
	pTip->m_info.nType = pInfo->nType ;
	pTip->m_info.strName = pInfo->strName ;
	pTip->m_info.strNum = pInfo->strTitle ;
	pTip->m_info.nPriorityLevel = pInfo->nPriority ;
	pTip->m_info.i64Flag = pInfo->i64Flag ;
	pTip->m_info.setNote = pInfo->setDesc ;
	pTip->m_idRealm = id ;
	m_setTip.push_back ( pTip ) ;
	this->SortTips () ;
	this->ArrangeTips () ;
}

void CRealmStatusTips::OnLeave(OBJID idType, OBJID id)
{
	if ( this->HasRealmTip ( idType, id ) )
	{
		this->RemoveRealmTip ( idType, id ) ;
		this->SortTips () ;
		this->ArrangeTips () ;
	}
}

void CRealmStatusTips::OnReset(void)
{
	this->Clear () ;
}
