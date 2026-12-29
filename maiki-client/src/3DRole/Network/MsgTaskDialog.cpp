#include "MsgTaskDialog.h"

#include "Hero.h"
CMsgTaskDialog::CMsgTaskDialog()
{
	Init();
	m_pInfo	=(MSG_Info* )m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}
CMsgTaskDialog::~CMsgTaskDialog()
{
}

BOOL CMsgTaskDialog::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;

	if((unsigned short)dwMsgSize != GetSize(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_TASKDIALOG != GetType(pbufMsg, dwMsgSize))
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}
BOOL CMsgTaskDialog::Create(int nIndex, char* pszStr, OBJID idAction, int nAction)
{
	this->Init();
	m_pInfo->ucAction = nAction;
	m_pInfo->idxTask = nIndex;
	if(pszStr)
		m_StrPacker.AddString(pszStr);
	m_pInfo->idTask = idAction;
	m_pInfo->unMsgType	=_MSG_TASKDIALOG;
	m_pInfo->unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}
void CMsgTaskDialog::Process(void *pInfo)
{
	BOOL bEnglish = (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0);
	switch(m_pInfo->ucAction)
	{
	case MSGDIALOG_TEXT:
		{
			TaskDialogLine* pLine = new TaskDialogLine;
			memset(pLine, 0, sizeof(TaskDialogLine));
			MYASSERT(pLine);
			if(m_StrPacker.GetStrAmount() > 0)
			{
				m_StrPacker.GetString(0, pLine->szStr, sizeof(pLine->szStr));
				if (bEnglish)
					::ReplaceString(pLine->szStr, '~', ' ');
			}
			pLine->dwData = m_pInfo->usData;
			pLine->posLine.x = m_pInfo->usPosX;
			pLine->posLine.y = m_pInfo->usPosY;
			pLine->nType = _TASKDIALOG_TEXT;
			pLine->nIndex = m_pInfo->idxTask;
			g_objHero.AddTaskDialogLine(pLine);
		}
		break;

	case MSGDIALOG_LINK:
	case _TASKDIALOG_LIST:
		{
			TaskDialogLine* pLine = new TaskDialogLine;
			memset(pLine, 0, sizeof(TaskDialogLine));
			MYASSERT(pLine);
			if(m_StrPacker.GetStrAmount() > 0)
			{
				m_StrPacker.GetString(0, pLine->szStr, sizeof(pLine->szStr));
				if (bEnglish)
					::ReplaceString(pLine->szStr, '~', ' ');
			}
			pLine->dwData = m_pInfo->usData;
			pLine->posLine.x = m_pInfo->usPosX;
			pLine->posLine.y = m_pInfo->usPosY;
			pLine->nType = _TASKDIALOG_LINK;
			pLine->nIndex = m_pInfo->idxTask;
			g_objHero.AddTaskDialogLine(pLine);
		}
		break;
	case MSGDIALOG_EDIT:
	case MSGDIALOG_EDIT6:
	case MSGDIALOG_EDIT7:
		{
			TaskDialogLine* pLine = new TaskDialogLine;
			memset(pLine, 0, sizeof(TaskDialogLine));
			MYASSERT(pLine);
			if(m_StrPacker.GetStrAmount() > 0)
			{
				m_StrPacker.GetString(0, pLine->szStr, sizeof(pLine->szStr));
				if (bEnglish)
					::ReplaceString(pLine->szStr, '~', ' ');
			}
			pLine->dwData = m_pInfo->usData;
			pLine->posLine.x = m_pInfo->usPosX;
			pLine->posLine.y = m_pInfo->usPosY;
			if(m_pInfo->ucAction == MSGDIALOG_EDIT)
				pLine->nType = _TASKDIALOG_EDIT;
			else if(m_pInfo->ucAction == MSGDIALOG_EDIT6)
				pLine->nType = 6;
			else
				pLine->nType = 7;
			pLine->nIndex = m_pInfo->idxTask;
			g_objHero.AddTaskDialogLine(pLine);
		}
		break;
	case MSGDIALOG_PIC:
		{
			TaskDialogLine* pLine = new TaskDialogLine;
			memset(pLine, 0, sizeof(TaskDialogLine));
			MYASSERT(pLine);
			if(m_StrPacker.GetStrAmount() > 0)
			{
				m_StrPacker.GetString(0, pLine->szStr, sizeof(pLine->szStr));
				if (bEnglish)
					::ReplaceString(pLine->szStr, '~', ' ');
			}
			pLine->dwData = m_pInfo->usData;
			pLine->posLine.x = m_pInfo->usPosX;
			pLine->posLine.y = m_pInfo->usPosY;
			pLine->nType = _TASKDIALOG_PIC;
			pLine->nIndex = m_pInfo->idxTask;
			g_objHero.AddTaskDialogLine(pLine);
		}
		break;
	case MSGDIALOG_CREATE:
		{
			TaskDialogLine* pLine = new TaskDialogLine;
			memset(pLine, 0, sizeof(TaskDialogLine));
			MYASSERT(pLine);
			if(m_StrPacker.GetStrAmount() > 0)
			{
				m_StrPacker.GetString(0, pLine->szStr, sizeof(pLine->szStr));
				if (bEnglish)
					::ReplaceString(pLine->szStr, '~', ' ');
			}
			pLine->dwData = m_pInfo->usData;
			pLine->posLine.x = m_pInfo->usPosX;
			pLine->posLine.y = m_pInfo->usPosY;
			pLine->nType = _TASKDIALOG_DEFAULT;
			pLine->nIndex = m_pInfo->idxTask;
			g_objHero.AddTaskDialogLine(pLine);
			g_objHero.CreateTaskDialog();
			::PostCmd(CMD_TASKDIALOGOPEN);
		}
		break;
	case MSGDIALOG_LINE200:
		{
			TaskDialogLine* pLine = new TaskDialogLine;
			memset(pLine, 0, sizeof(TaskDialogLine));
			MYASSERT(pLine);
			if(m_StrPacker.GetStrAmount() > 0)
			{
				m_StrPacker.GetString(0, pLine->szStr, sizeof(pLine->szStr));
				if (bEnglish)
					::ReplaceString(pLine->szStr, '~', ' ');
			}
			pLine->dwData = m_pInfo->usData;
			pLine->posLine.x = m_pInfo->usPosX;
			pLine->posLine.y = m_pInfo->usPosY;
			pLine->nType = 8;
			pLine->nIndex = m_pInfo->idxTask;
			g_objHero.AddTaskDialogLine(pLine);
		}
		break;
	case MSGDIALOG_CREATE201:
		{
			TaskDialogLine* pLine = new TaskDialogLine;
			memset(pLine, 0, sizeof(TaskDialogLine));
			MYASSERT(pLine);
			if(m_StrPacker.GetStrAmount() > 0)
			{
				m_StrPacker.GetString(0, pLine->szStr, sizeof(pLine->szStr));
				if (bEnglish)
					::ReplaceString(pLine->szStr, '~', ' ');
			}
			pLine->dwData = m_pInfo->usData;
			pLine->posLine.x = m_pInfo->usPosX;
			pLine->posLine.y = m_pInfo->usPosY;
			pLine->nType = _TASKDIALOG_DEFAULT;
			pLine->nIndex = m_pInfo->idxTask;
			g_objHero.AddTaskDialogLine(pLine);
			g_objHero.CreateTaskDialog();
			::PostCmd(CMD_NORMAL + 458);
		}
		break;
	default:
		break;
	}
}
