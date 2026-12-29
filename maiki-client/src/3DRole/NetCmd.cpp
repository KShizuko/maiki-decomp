#include "NetCmd.h"
#include "MsgTaskDialog.h"
void CNetCmd::SendCmd(int nIndex, const char* fmt, ...)
{
	if(fmt)
	{
		char szMsg[1024];
		vsprintf( szMsg, fmt, (char*) ((&fmt)+1) );
		CMsgTaskDialog msg;
		if(msg.Create(0, szMsg, nIndex, MSGDIALOG_TASKID))
			msg.Send();
	}
}
BOOL CNetCmd::SynBuyEmblem(DWORD dwIndex)
{
	dwIndex = dwIndex + 1;
	CNetCmd::SendCmd(_ID_SYN_BUY_EMBLEM, "%u", dwIndex);
	return true;
}
