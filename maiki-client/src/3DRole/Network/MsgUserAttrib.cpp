#include "AllMsg.h"
#include "hero.h"
#include "GamePlayerSet.h"
#include "3DGameMap.h"
#include "Nobility.h"
#include "BitIdSet.h"
#include "FeatureHub.h"
#include "MyGameDataImp.h"
#include "Instruct.h"

CMsgUserAttrib::CMsgUserAttrib()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgUserAttrib::~CMsgUserAttrib()
{

}

BOOL CMsgUserAttrib::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_USERATTRIB != this->GetType())
		return false;

	return true;
}

const __int64	USERSTATUS_DATA62	=0x4000000000000000;

void CMsgUserAttrib::Process(void *pInfo)
{
	CPlayer* pPlayer	=g_objPlayerSet.GetPlayer(m_pInfo->idUser);
	if (!pPlayer)
	{
		if (m_pInfo->idUser == g_objHero.GetID())
			pPlayer	=&g_objHero;
		else if (g_objHero.GetTeamMemberInfoByID (m_pInfo->idUser))
		{
			int nAmount = (int)m_pInfo->dwAttributeNum;
			for(int i = 0; i < nAmount; i ++)
			{
				switch(m_pInfo->aUserAttrib[i].ucAttributeType)
				{
				case _USERATTRIB_MAXLIFE:
					g_objHero.SetTeamMemberMaxHp(m_pInfo->idUser, m_pInfo->aUserAttrib[i].dwAttributeData);
					break;
				case _USERATTRIB_LIFE:
					g_objHero.SetTeamMemberHp(m_pInfo->idUser, m_pInfo->aUserAttrib[i].dwAttributeData);
					break;
				default:
					break;
				}
			}
			return;
		}
		else
			return;
	}
	__int64 i64Exp = 0;
	__int64 i64StatusLow = 0;
	__int64 i64Status = 0;
	BOOL bStatus = false;
	int nAmount = (int)m_pInfo->dwAttributeNum;
	int i;
	for(i = 0; i < nAmount; i ++)
	{
		DWORD dwData = m_pInfo->aUserAttrib[i].dwAttributeData;
		switch(m_pInfo->aUserAttrib[i].ucAttributeType)
		{
		case _USERATTRIB_PACKAGESIZE:
			if (pPlayer->GetID() == g_objHero.GetID())
				g_objHero.m_dwData4CD4 = dwData;
			break;
		case _USERATTRIB_MAXEUDEMON:
			if (pPlayer->GetID() == g_objHero.GetID())
				g_objHero.m_dwMaxPetCall = dwData;
			break;
		case _USERATTRIB_MAXENERGY:
			pPlayer->SetMaxPhysicalForce(dwData);
			break;
		case _USERATTRIB_LEV:
			pPlayer->SetLev(dwData);
			if (pPlayer->GetID() == g_objHero.GetID())
			{
				g_objHero.SetData(CPlayer::_PLAYER_CURRENTLIFE, 0);
				g_objHero.SetCurMana(0);
				if (g_objHero.GetLev() >= 132)
				{
					g_objBitIdSet.ClearFlag8();
					::PostCmd(CMD_NORMAL + 650, 0);
				}
				if (g_objHero.GetLev() <= 15)
				{
					if (g_objHero.GetLev() == 15)
					{
						::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(1), 0);
					}
					const DWORD dwTipLev[4] = {3, 6, 9, 12};
					for (int k = 0; k < 4; k++)
					{
						if (dwTipLev[k] == g_objHero.GetLev() && !g_objHero.IsHaveTeacher())
						{
							::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(2), 0);
							break;
						}
					}
				}
				else if (g_objHero.GetLev() == 50)
				{
					::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x40), 0);
				}
				if (FeatureHubQuery()->CountEquipLevel() > 0)
				{
					OBJID idCard = MyGameDataImpQuery()->GetCardShowIdByMask(0x1000);
					int nCount = FeatureHubQuery()->CountEquipLevel();
					::PostMessage466(idCard, nCount);
				}
				::PostCmd(CMD_LEVELUP);
			}
			break;
		case _USERATTRIB_MAXLIFE:
			pPlayer->SetMaxLife(dwData);
			g_objHero.SetTeamMemberMaxHp(pPlayer->GetID(), dwData);
			break;
		case _USERATTRIB_LIFE:
			if (!pPlayer->IsRoleLock())
			{
				pPlayer->SetData(CPlayer::_PLAYER_LIFE, dwData);
				if (pPlayer->GetID() <= SYSTRAPID_LAST || pPlayer->GetID() >= 4001000000u)
					pPlayer->SetLife(dwData);
			}
			g_objHero.SetTeamMemberHp(pPlayer->GetID(), dwData);
			break;
		case _USERATTRIB_MONEY:
			if (g_objHero.GetID() == m_pInfo->idUser)
			{
				if (dwData > g_objHero.GetMoney())
				{
					int nGain = (int)(dwData - g_objHero.GetMoney());
					if (nGain < 100)
						::PostCmd(CMD_NORMAL + 312, 0x10A1D1);
					else if (nGain < 1000)
						::PostCmd(CMD_NORMAL + 312, 0x10A1D2);
					else
						::PostCmd(CMD_NORMAL + 312, 0x10A1D3);
					g_objHero.m_dwGainAmount		= (DWORD)nGain;
					g_objHero.m_idGainItemType	= 0;
					g_objHero.m_dwGainItemTime	= ::TimeGet();
				}
				g_objHero.SetMoney(dwData);
			}
			break;
		case _USERATTRIB_MAXMANA:
			if (g_objHero.GetID() == m_pInfo->idUser)
				g_objHero.m_dwData13B4 = dwData;
			break;
		case _USERATTRIB_MANA:
			if (g_objHero.GetID() == m_pInfo->idUser && g_objHero.GetData(CPlayer::_PLAYER_MANA) > dwData
					&& dwData <= g_objHero.GetMaxMana()/2)
				g_objHero.AutoUseManaItem(true);
			pPlayer->SetData(CPlayer::_PLAYER_MANA, dwData);
			break;
		case _USERATTRIB_HAIR:
			pPlayer->SetHair((USHORT)dwData);
			break;
		case _USERATTRIB_EXP:
			i64Exp = dwData;
			break;
		case _USERATTRIB_EXPHIGH:
			{
				i64Exp |= (__int64)dwData << 32;
				if (g_objHero.GetID() == m_pInfo->idUser && (g_objHero.m_ucTeamExpFlags & 2))
				{
					g_objHero.m_dwData5194 = (DWORD)(i64Exp >> 32);
					g_objHero.m_dwData5190 = (DWORD)i64Exp;
					break;
				}
				__int64 i64Old = pPlayer->GetExp();
				if (i64Old < i64Exp)
					g_objGameMap.SetShowExp(i64Exp - i64Old);
				if (g_objHero.GetID() == m_pInfo->idUser && (g_objHero.m_ucTeamExpFlags & 4))
				{
					g_objHero.m_dwData5194 = (DWORD)(i64Exp >> 32);
					g_objHero.m_dwData5190 = (DWORD)i64Exp;
					break;
				}
				pPlayer->SetExp(i64Exp);
				if (pPlayer->m_i64ExpCap != 0)
					pPlayer->m_nExpPercent = (int)((i64Exp - pPlayer->GetExpCapped())/100);
			}
			break;
		case _USERATTRIB_LOOK:
			if (pPlayer->GetID() == g_objHero.GetID())
			{
				g_objHero.QueryNobility()->SetData54(0x3F5);
			}
			else if (pPlayer->TestStatus(USERSTATUS_DATA62))
			{
				while (pPlayer->m_setCmd.size() > 0)
				{
					CCommand* pCmd = pPlayer->m_setCmd[0];
					pPlayer->SetCommand(pCmd);
					pPlayer->ProcessCommand();
					pPlayer->ResetActionData();
					SAFE_DELETE(pCmd);
					pPlayer->m_setCmd.erase(pPlayer->m_setCmd.begin());
				}
			}
			pPlayer->SetHead((USHORT)((dwData/10000)%1000));
			pPlayer->SetSex(dwData%10);
			pPlayer->Transform(dwData/10000000);
			break;
		case _USERATTRIB_USERSTATUS:
			i64Status |= dwData;
			bStatus = true;
			break;
		case _USERATTRIB_KEEPEFFECT2:
			i64Status |= (__int64)dwData << 32;
			bStatus = true;
			break;
		case _USERATTRIB_USERSTATUS3:
			i64StatusLow |= dwData;
			bStatus = true;
			break;
		case _USERATTRIB_USERSTATUS4:
			i64StatusLow |= (__int64)dwData << 32;
			bStatus = true;
			break;
		case _USERATTRIB_ADDPOINT:
			pPlayer->SetAddPoint(dwData);
			break;
		case _USERATTRIB_PK:
			pPlayer->SetPk(dwData);
			break;
		case _USERATTRIB_PORFESSION:
			{
				pPlayer->SetProfession(dwData);
				if (m_pInfo->idUser == g_objHero.GetID() && g_objHero.m_bCanSetHelpTips)
					g_objHero.SetHelpTip();
			}
			break;
		case _USERATTRIB_SOUL:
			pPlayer->SetSoul(dwData);
			break;
		case _USERATTRIB_HEALTH:
			pPlayer->SetHealth(dwData);
			break;
		case _USERATTRIB_FORCE:
			pPlayer->SetForce(dwData);
			break;
		case _USERATTRIB_SPEED:
			{
				if (pPlayer->TestStatus(USERSTATUS_TEAMLEADER)&&
				(pPlayer->TestStatus(USERSTATUS_TEAM_HEALTH)||
					pPlayer->TestStatus(USERSTATUS_TEAM_ATTACK)||
					pPlayer->TestStatus(USERSTATUS_TEAM_DEFENCE)||
					pPlayer->TestStatus(USERSTATUS_TEAM_SPEED)||
					pPlayer->TestStatus(USERSTATUS_TEAM_SPIRIT)) )
				{
					break;
				}
				else
				{
					pPlayer->SetSpeedRate(dwData);
					pPlayer->SetDataA48(dwData);
				}
			}
			break;
		case _USERATTRIB_XP:
			if (pPlayer->GetID() == g_objHero.GetID())
			{
				if (g_objHero.m_bXpSkillEnable)
				{
					if (g_hGameWnd)
						::SendMessage(g_hGameWnd, WM_MY_MESSAGE, CMD_XPCHANGE, 0);
					pPlayer->SetXP(dwData);
					if (dwData == g_objHero.GetMaxXP())
						::PostCmd(CMD_XPFULL);
					if (dwData == 0)
						::PostCmd(CMD_XPEMPTY);
				}
			}
			else
				pPlayer->SetXP(dwData);
			break;
		case _USERATTRIB_PP:
			pPlayer->SetPhysicalForce(dwData);
			::PostCmd(CMD_PPCHANGE);
			break;
		case _USERATTRIB_PROFFER:
			pPlayer->SetSyndicateProffer((int)dwData);
			::PostCmd(CMD_FLASH_SYNDICATE);
			break;
		case _USERATTRIB_KO_ORDER:
			if(pPlayer->GetID() == g_objHero.GetID())
				g_objHero.m_dwData1288 = dwData;
			break;
		case _USERATTRIB_EXPLOIT:
			pPlayer->SetExploit(dwData);
			break;
		case _USERATTRIB_NOBILITYRANK:
			pPlayer->SetNobilityRank(dwData, false);
			break;
		case _USERATTRIB_ACTIONSPEED:
			pPlayer->SetSpeedRate(dwData);
			pPlayer->SetDataA48(dwData);
			break;
		case _USERATTRIB_MERCENARYLEVEL:
			{
				pPlayer->SetMercenaryLevel(dwData);
				if (m_pInfo->idUser == g_objHero.GetID() && g_objHero.m_bCanSetHelpTips)
					g_objHero.SetHelpTip();
			}
			break;
		case _USERATTRIB_MERCENARYEXP:
			pPlayer->SetMercenaryExp(dwData);
			break;
		case _USERATTRIB_FAT:
			break;
		case _USERATTRIB_TUTOR_EXP:
			pPlayer->SetTutorExp(dwData);
			break;
		case _USERATTRIB_TUTOR_LEVEL:
			pPlayer->SetTutorLevel(dwData);
			break;
		case _USERATTRIB_DEX:
			pPlayer->SetSpeed(dwData);
			pPlayer->SetDexterity(dwData);
			break;
		case _USERATTRIB_POTENTIAL:
			pPlayer->SetPotential(dwData);
			break;
		case _USERATTRIB_MAXLIFEPERCENT:
			pPlayer->SetMaxLifePercent(dwData);
			break;
		case _USERATTRIB_EMONEY:
			if (pPlayer->GetID() == g_objHero.GetID())
				g_objHero.SetEmoney(dwData);
			break;
		case _USERATTRIB_DATA64:
			if (pPlayer->GetID() == g_objHero.GetID())
				g_objHero.m_dataData1958.SetValue(dwData);
			break;
		case _USERATTRIB_DATA48:
			if (g_objHero.GetID() == m_pInfo->idUser)
				g_objHero.m_dwData136C = dwData;
			break;
		case _USERATTRIB_MIRROR:
			if (pPlayer->GetID() == g_objHero.GetID())
			{
				g_objHero.m_nMirrorLook = dwData;
				::PostCmd(CMD_NORMAL + 234, dwData);
				if (dwData)
					g_objHero.CreateMirror(dwData);
				else
					g_objHero.DestroyMirror();
			}
			else
			{
				if (dwData)
					pPlayer->CreateMirror(dwData);
				else
					pPlayer->DestroyMirror();
			}
			break;
		case _USERATTRIB_DATA52:
			if (g_objHero.GetID() == m_pInfo->idUser)
				g_objHero.m_dataData664C.SetValue(dwData);
			break;
		case _USERATTRIB_DATA44:
			pPlayer->SetData(3, dwData);
			break;
		case _USERATTRIB_DATA45:
			pPlayer->SetData(0x11, dwData);
			break;
		case _USERATTRIB_DATA54:
			g_objHero.QueryInstruct()->SetMask8C(dwData);
			break;
		case _USERATTRIB_DATA55:
			g_objHero.QueryInstruct()->SetMask90(dwData);
			break;
		case _USERATTRIB_DATA56:
			if (dwData > g_objHero.QueryInstruct()->GetData10())
				g_objHero.QueryInstruct()->SetData1C(4);
			else
				g_objHero.QueryInstruct()->SetData1C(0);
			g_objHero.QueryInstruct()->SetData10(dwData);
			if (!g_objHero.QueryInstruct()->GetData68())
				g_objHero.QueryInstruct()->SendMsgName95();
			break;
		case _USERATTRIB_DATA57:
			g_objHero.QueryInstruct()->SetData4C(dwData);
			break;
		case _USERATTRIB_DATA58:
			g_objHero.QueryInstruct()->SetData50(dwData);
			break;
		case _USERATTRIB_DATA59:
			g_objHero.QueryInstruct()->SetMask94(dwData);
			break;
		case _USERATTRIB_DATA62:
			FeatureHubQuery()->SetData2F4(dwData);
			break;
		case _USERATTRIB_DATA63:
			pPlayer->SetDataB4(dwData);
			break;
		default:
			break;
		}
	}
	if((m_pInfo->aUserAttrib[i].ucAttributeType != _USERATTRIB_EXP) &&
		(m_pInfo->aUserAttrib[i].ucAttributeType != _USERATTRIB_MANA) &&
		(m_pInfo->aUserAttrib[i].ucAttributeType != _USERATTRIB_LIFE) &&
		(m_pInfo->aUserAttrib[i].ucAttributeType != _USERATTRIB_MONEY) &&
		(m_pInfo->aUserAttrib[i].ucAttributeType != _USERATTRIB_EMONEY) &&
		(m_pInfo->aUserAttrib[i].ucAttributeType != _USERATTRIB_DATA64) &&
		(m_pInfo->aUserAttrib[i].ucAttributeType != _USERATTRIB_DATA48))
	{
		if (m_pInfo->idUser == g_objHero.GetID())
			::PostCmd(CMD_LEVELUP);
	}
	if (bStatus)
	{
		CRoleStatus status;
		status.i64Low = i64StatusLow;
		status.i64High = i64Status;
		pPlayer->ReplaceStatus(status);
		BOOL bFrenzy = pPlayer->TestStatus(USERSTATUS_FRENZY2);
		if (m_pInfo->idUser == g_objHero.GetID() && bFrenzy && !g_objHero.TestStatus(USERSTATUS_FRENZY2))
		{
			pPlayer->SetXP(0);
			::PostCmd(CMD_XPEMPTY);
			g_objHero.ClearKoEffect();
		}
	}
}
