#include "StringInfoView.h"
#include "ND_BITMAP.h"
#include <new>
#undef SAFE_DELETE
#define SAFE_DELETE(p) { if(p) delete p; p=NULL; }

CStringInfoView::CStringInfoView()
{
	
}

CStringInfoView::~CStringInfoView()
{
	
}

CStringInfoView* CStringInfoView::CreateNew(char* pszStr, CMyPos posShow, DWORD dwColor)
{
	CStringInfoView* pView = new (std::nothrow) CStringInfoView;
	MYASSERT(pView);
	if(pView->Create(pszStr, posShow, dwColor))
		return pView;
	SAFE_DELETE(pView);
	return NULL;
}
void CStringInfoView::Show()
{
	CMyBitmap::ShowString(m_posShow.x, m_posShow.y, m_dwColor, m_szStr.GetString());
}

BOOL CStringInfoView::Create(char* pszStr, CMyPos posShow, DWORD dwColor)
{
	if(!pszStr || strlen(pszStr) >= 128)
		return false;
	m_szStr.SetString(pszStr);
	m_posShow.x	= 	posShow.x;
	m_posShow.y	= 	posShow.y;
	m_dwColor = dwColor;
	return true;
}
