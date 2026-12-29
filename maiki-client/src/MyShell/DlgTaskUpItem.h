#if !defined(AFX_DLGTASKUPITEM_H__9F2E8688_825D_4809_BE11_5DEA8B825269__INCLUDED_)
#define AFX_DLGTASKUPITEM_H__9F2E8688_825D_4809_BE11_5DEA8B825269__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyImage.h"

class CDlgTaskUpItem : public CMyDialog
{
public:
	void SetTaskUpItem(OBJID idTaskItem);
	void SetUptaskId(UCHAR idTask);
	virtual BOOL Show();
	CDlgTaskUpItem(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_UPTASKITEM };
	CMyImage	m_ImgTaskItem;
	CMyButton	m_BtnUpCancel;
	CMyButton	m_BtnUpOk;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	UCHAR m_ucIdTask;
	OBJID m_TaskItemId;
	afx_msg void OnImgTaskitem();
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnUpcancel();
	afx_msg void OnBtnUpok();
	afx_msg void OnDoubleclickedImgTaskitem();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTaskUpItemProbe ;
};

#endif
