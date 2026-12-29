#include "AniInfoView.h"
#include "GameDataSet.h"
#undef SAFE_DELETE
#define SAFE_DELETE(p) { if(p) delete p; p=NULL; }

CAniInfoView::CAniInfoView()
{
	memset(m_szFile, 0, sizeof(m_szFile));
	memset(m_szIndex, 0, sizeof(m_szIndex));
}

CAniInfoView::~CAniInfoView()
{

}

void CAniInfoView::Show()
{
	IAni* pAni = GameDataSetQuery()->GetDataAni(m_szFile, m_szIndex);
	if(pAni)
		pAni->Show(m_nFrame, m_posShow.x, m_posShow.y);
}
CAniInfoView* CAniInfoView::CreateNew(char* pszFile, char* pszIndex, CMyPos posShow, int nFrame)
{
	CAniInfoView* pView = new (std::nothrow) CAniInfoView;
	MYASSERT(pView);
	if(pView->Create(pszFile, pszIndex, posShow, nFrame))
		return pView;
	SAFE_DELETE(pView);
	return NULL;
}
BOOL CAniInfoView::Create(char* pszFile, char* pszIndex, CMyPos posShow, int nFrame)
{
	if(!pszFile || !pszIndex)
		return false;
	strcpy(m_szFile, pszFile);
	strcpy(m_szIndex, pszIndex);

	m_posShow.x = posShow.x;
	m_posShow.y = posShow.y;
	m_nFrame = nFrame;
	return true;
}
