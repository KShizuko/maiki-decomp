#include "Hero.h"
#include "AllMsg.h"
#include "3DGamemap.h"
#include "GamePlayerset.h"
#include "3DRoleData.h"
#include <new>

int CHero::GetTaskDialogLineAmount()
{
	return m_objTaskDialog.GetLineAmount();
}
TaskDialogLine*	CHero::GetTaskDialogLineByIndex(int nIndex)
{
	return m_objTaskDialog.GetLineByIndex(nIndex);
}
void CHero::AnswerTaskDialog(int nIndex, char* pszEdit)
{
	CMsgTaskDialog msg;
	if(msg.Create(nIndex, pszEdit))
		msg.Send();

}
void CHero::CreateTaskDialog()
{
	m_objTaskDialog.Create();
}
void CHero::ActiveNpc(OBJID idNpc, DWORD dwData)
{
	if (idNpc == ID_NONE)
		return;
	if (this->TestStatus(USERSTATUS_SORB_REFLECT))
		return;
	CMsgNpc msg;
	if (msg.Create(EVENT_BEACTIVED, idNpc))
		msg.Send();
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idNpc);
	if(pPlayer)
	{
		if(!this->IsDead())
		{
			if (pPlayer->GetRoleType() == _ROLE_FORGE_NPC)
				pPlayer->SetActionCmd(_ACTION_SAYHELLO, -1, 0, 0);
			else
				pPlayer->m_pIRoleView->SetVariable(26, 0);
		}
		this->SetData1C60(idNpc, dwData);

		CMyPos posPlayer;
		pPlayer->GetPos(posPlayer.x, posPlayer.y);
		CMyPos posHero;
		this->GetPos(posHero.x, posHero.y);
		int nDir = g_objGameMap.GetDirection(posPlayer.x, posPlayer.y, posHero.x, posHero.y);
		int nType = pPlayer->GetRoleType();
		NpcTypeInfo* pInfo = RoleDataQuery()->GetNpcTypeInfo(pPlayer->GetLook()/10);
		if(pInfo && pInfo->bChangeDir)
		{
			if (nType == _ROLE_FORGE_NPC)
				pPlayer->SetDir(nDir);
			else if (nType != _ROLE_BOOTH_FLAG_NPC)
				pPlayer->m_pIRoleView->SetVariable(_VAR_DIRECT_DIR, nDir);
		}
	}
}
void CHero::AddTaskDialogLine(TaskDialogLine* pLine)
{
	m_objTaskDialog.AddLine(pLine);
}

void	CHero::AddPlayerTaskList(OBJID idTask, const char* szTitle , UCHAR ucReqLev )
{
	ST_TASK_TITLE* pTaskTitle = new (std::nothrow) ST_TASK_TITLE;
	MYASSERT(pTaskTitle);
	pTaskTitle->idTask = idTask;
	pTaskTitle->ucReqLev = ucReqLev;
	strcpy(pTaskTitle->szTitle ,szTitle);
	m_setPlayerTask.push_back(pTaskTitle);
}
void	CHero::ClearPlayerTaskList()
{
	int nAmount = m_setPlayerTask.size();
	for(int i=0;i<nAmount;i++)
	{
		ST_TASK_TITLE* pTaskTitle = m_setPlayerTask[i];
		SAFE_DELETE(pTaskTitle);
	}
	m_setPlayerTask.clear();
}
DWORD	CHero::GetPlayerTaskAmout()
{
	return m_setPlayerTask.size();
}
ST_TASK_TITLE*	CHero::GetPlayerTaskIndex(int nIndex)
{
	int nAmount = m_setPlayerTask.size();
	if(nIndex < 0 || nIndex >= nAmount)
		return NULL;
	return m_setPlayerTask[nIndex];
}
void	CHero::QueryPlayerTaskAcceptedList(OBJID idLast)
{
	CMsgAction actionMsg;
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	if(actionMsg.Create(this->GetID(), posHero.x, posHero.y, this->GetDir(), actionQueryPlayerTaskAcceptedList, idLast))
		actionMsg.Send();
}
void	CHero::QueryPlayerTaskUnacceptedList(OBJID idLast)
{
	CMsgAction actionMsg;
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	if(actionMsg.Create(this->GetID(), posHero.x, posHero.y, this->GetDir(), actionQueryPlayerTaskUnacceptedList, idLast))
		actionMsg.Send();
}
void	CHero::QueryPlayerMyTaskList(OBJID idLast)
{
	CMsgAction actionMsg;
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	if(actionMsg.Create(this->GetID(), posHero.x, posHero.y, this->GetDir(), actionQueryPlayerMyTaskList, idLast))
		actionMsg.Send();
}
void	CHero::QueryPlayerTaskDetial(OBJID idTask)
{
	CMsgAction actionMsg;
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	if(actionMsg.Create(this->GetID(), posHero.x, posHero.y, this->GetDir(), actionQueryPlayerTaskDetail, idTask))
		actionMsg.Send();
}
void	CHero::AcceptPlayerTask(OBJID idTask)
{
	CMsgAction actionMsg;
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	if(actionMsg.Create(this->GetID(), posHero.x, posHero.y, this->GetDir(), actionAcceptPlayerTask, idTask))
		actionMsg.Send();
}
void	CHero::CancelPlayerTask(OBJID idTask)
{
	CMsgAction actionMsg;
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	if(actionMsg.Create(this->GetID(), posHero.x, posHero.y, this->GetDir(), actionCancelPlayerTask, idTask))
		actionMsg.Send();
}
void	CHero::WantPk(const char* pszName, const char* pszTitle, const char* pszDesc,
			   DWORD dwMoney, UCHAR ucRankReq,OBJID idItem0,
			   OBJID idItem1, OBJID idItem2, OBJID idItem3,
			   OBJID idItem4)
{
	CMsgPlayerTask taskMsg;
	taskMsg.WantPk(pszName, pszTitle, pszDesc, dwMoney,ucRankReq, idItem0, idItem1, idItem2, idItem3, idItem4);
}
void	CHero::WantItem(const char* pszName,  const char* pszTitle, const char* pszDesc,UCHAR ucType,
				 DWORD dwDurability, UCHAR ucAddition, UCHAR ucDegree,
				 WORD dwMoney, UCHAR ucRankReq,OBJID idItem0, OBJID idItem1, OBJID idItem2, OBJID idItem3,
				 OBJID idItem4)
{
	CMsgPlayerTask taskMsg;
	taskMsg.WantItem(pszName, pszTitle, pszDesc, ucType,dwDurability, ucAddition, ucDegree,
						dwMoney, ucRankReq, idItem0, idItem1, idItem2, idItem3, idItem4);
}
