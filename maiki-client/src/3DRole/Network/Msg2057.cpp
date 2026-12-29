#include "AllMsg.h"
#include "Hero.h"
#include "Item.h"
#include "3DRoleDataEx.h"
#include "SynTotem.h"

CMsg2057::CMsg2057()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg2057::~CMsg2057()
{

}

BOOL CMsg2057::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE2057 == this->GetType();
}

void CMsg2057::Process(void* pInfo)
{
	switch (m_pInfo->usAction)
	{
	case 0:
		{
			g_objHero.QuerySynTotem()->ClearRank();
			g_objHero.QuerySynTotem()->SetDataAC(m_pInfo->dwDataC);

			SynTotemRank info;
			for (int i = 0; i < m_pInfo->sAmount; i++)
			{
				const MSG_Record0& rec	=m_pInfo->setRecord0[i];
				info.dwData0	=rec.dwData0;
				info.dwData4	=rec.dwData4;
				info.strName20	=rec.szName20;
				info.nData18	=rec.nData18 / 100;
				info.strName30	=rec.szName30;
				info.dwData8	=rec.dwData8;

				g_objHero.QuerySynTotem()->AddRank(&info);
			}

			if (m_pInfo->idSyndicate == g_objHero.GetSydicateID())
				g_objHero.SetData6364(1);
			else if (m_pInfo->idSyndicate != g_objHero.GetSydicateID())
				g_objHero.SetData6364(2);

			::PostCmd(CMD_NORMAL + 425, m_pInfo->dwData8);
		}
		break;

	case 1:
		{
			g_objHero.QuerySynTotem()->ClearEudemon(m_pInfo->dwData8);
			g_objHero.QuerySynTotem()->SetDataB0(m_pInfo->dwData14);

			const MSG_Record1* pRecord	=m_pInfo->setRecord1;
			if (!pRecord)
				return;

			SynTotemEudemon info;
			for (int i = 0; i < m_pInfo->sAmount; i++)
			{
				info.dwData8	=pRecord[i].dwData8;
				info.dwDataC	=pRecord[i].dwDataC;
				info.idKey		=pRecord[i].idKey;
				info.ucData18	=pRecord[i].ucData18;
				info.dwData10	=pRecord[i].dwData10;
				info.dwData14	=pRecord[i].dwData14;

				ItemTypeInfo infoType;
				if (CItem::s_ItemData.GetItemTypeInfo(RoleDataQueryEx()->GetTotemPole(info.idKey), infoType))
					info.strName	=infoType.szName.GetString();

				g_objHero.QuerySynTotem()->AddEudemon(m_pInfo->dwData8, info);
			}

			if (m_pInfo->idSyndicate == g_objHero.GetSydicateID())
				g_objHero.SetData6364(1);
			else if (m_pInfo->idSyndicate != g_objHero.GetSydicateID())
				g_objHero.SetData6364(2);

			::PostCmd(CMD_NORMAL + 424, m_pInfo->dwData8);
		}
		break;
	}
}
