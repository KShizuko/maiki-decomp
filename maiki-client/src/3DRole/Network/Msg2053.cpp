#include "AllMsg.h"
#include "Hero.h"

CMsg2053::CMsg2053()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg2053::~CMsg2053()
{

}

BOOL CMsg2053::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE2053 == this->GetType();
}

void CMsg2053::Process(void* pInfo)
{
	USHORT usAction	=m_pInfo->usAction;
	switch (usAction)
	{
	case 1:
		{
			g_objHero.SetDataDD8(m_pInfo->idPlayer, m_pInfo->usData50);
			INFO_Block info;
			memcpy(&info, &m_pInfo->idPlayer, sizeof(info));
			info.i64Data28	=((__int64)m_pInfo->dwData30 << 32) + m_pInfo->dwData34;
			info.dwData38	=m_pInfo->dwData40;
			info.dwData3C	=m_pInfo->dwData44;
			info.dwData40	=m_pInfo->dwData48;
			info.usData14	=(USHORT)m_pInfo->dwData0C[4];
			info.dwData44	=m_pInfo->dwData4C;
			g_objHero.SetInfo1510((const HeroInfo1510*)&info);
			::PostCmd(CMD_NORMAL + 403, 0);
		}
		break;
	case 2:
	case 3:
		{
			PlayerLinkRec* pRec	=g_objHero.GetRecord149C(m_pInfo->idPlayer, 0);
			if (pRec)
				memcpy(pRec->setId18, m_pInfo->dwData0C, 5 * sizeof(DWORD));

			if (g_objHero.GetDataDD8()->idLink == 0)
				return;
			if (g_objHero.GetDataDD8()->idLink == m_pInfo->idPlayer)
				return;
			OBJID idLinked	=g_objHero.GetDataDD8()->idLink;
			PlayerLinkRec* pLinked	=g_objHero.GetRecord149C(idLinked, 0);
			if (!pLinked)
				return;
			if (!pRec)
				return;

			const OBJID* pLinkedSet	=(usAction == 3) ? pLinked->setId2C : pLinked->setId18;
			const OBJID* pSet		=(usAction == 3) ? pRec->setId2C : pRec->setId18;
			USHORT usStatus			=(usAction == 3) ? 3 : 2;
			for (int i = 0; i < 5; i++)
			{
				OBJID id	=pLinkedSet[i];
				if (!id)
					return;
				for (int j = 0; j < 5; j++)
				{
					if (!pSet[j])
						break;
					if (id == pSet[j])
					{
						pRec->usStatus	=usStatus;
						return;
					}
				}
			}
		}
		break;
	default:
		break;
	}
}
