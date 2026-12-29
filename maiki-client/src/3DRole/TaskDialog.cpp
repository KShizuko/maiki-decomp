#include "TaskDialog.h"

CTaskDialog::CTaskDialog()
{
	m_bCreate = false;
}

CTaskDialog::~CTaskDialog()
{
	this->Destroy(-1);
}
void CTaskDialog::Destroy(int nType)
{
	int nAmount = m_setTaskDialogLine.size();
	if(nType == -1)
	{
		for(int i = 0; i < nAmount; i++)
		{
			TaskDialogLine* pLine = m_setTaskDialogLine[i];
			if(pLine)
				delete pLine;
		}
		m_setTaskDialogLine.clear();
	}
	else if(nType == 8)
	{
		for(int i = nAmount - 1; i >= 0; i--)
		{
			TaskDialogLine* pLine = m_setTaskDialogLine[i];
			if(pLine->nType == 8)
			{
				if(pLine)
					delete pLine;
				m_setTaskDialogLine.erase(m_setTaskDialogLine.begin() + i);
			}
		}
	}
	else
	{
		for(int i = nAmount - 1; i >= 0; i--)
		{
			TaskDialogLine* pLine = m_setTaskDialogLine[i];
			if(pLine->nType != 8)
			{
				if(pLine)
					delete pLine;
				m_setTaskDialogLine.erase(m_setTaskDialogLine.begin() + i);
			}
		}
	}
	m_bCreate = false;
}
TaskDialogLine*	CTaskDialog::GetLineByIndex(int nIndex)
{
	int nAmount = m_setTaskDialogLine.size();
	if((nIndex >= nAmount) || (nIndex < 0))
		return NULL;

	return m_setTaskDialogLine[nIndex];
}
void CTaskDialog::AddLine(TaskDialogLine* pLine)
{
	if(m_bCreate)
	{
		m_bCreate = false;
		this->Destroy(pLine->nType);
	}

	if(pLine)
		m_setTaskDialogLine.push_back(pLine);
}
