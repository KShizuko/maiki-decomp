#include "User.h"
#include "AttribSynchroObj.h"
#include "MsgUserAttrib.h"
void CUser::SynchroAttrib(CAttribSynchroObj* pSynchroObj, int nSynchro)
{
	CHECK(pSynchroObj);

	CMsgUserAttrib	msg;
	msg.Create(GetID(), _USERATTRIB_NONE, (I64)0);
	for(int i = 0; i < pSynchroObj->GetAmount(); i++)
	{
		int nAttrib = pSynchroObj->Get(i);
		switch(nAttrib)
		{
		case _USERATTRIB_LIFE:			msg.Append(_USERATTRIB_LIFE, (I64)GetLife());				break;
		case _USERATTRIB_MAXLIFE:		msg.Append(_USERATTRIB_MAXLIFE, (I64)GetMaxLife(1));		break;
		case _USERATTRIB_MANA:			msg.Append(_USERATTRIB_MANA, (I64)GetMana());				break;
		case _USERATTRIB_MAXMANA:		msg.Append(_USERATTRIB_MAXMANA, (I64)GetMaxMana());			break;
		case _USERATTRIB_MONEY:			msg.Append(_USERATTRIB_MONEY, (I64)GetMoney());				break;
		case _USERATTRIB_EXP:			msg.Append(_USERATTRIB_EXP, GetExp());						break;
		case _USERATTRIB_PK:			msg.Append(_USERATTRIB_PK, (I64)m_data.GetPk());			break;
		case _USERATTRIB_PORFESSION:	msg.Append(_USERATTRIB_PORFESSION, (I64)GetProfession());	break;
		case _USERATTRIB_SIZEADD:		msg.Append(_USERATTRIB_SIZEADD, (I64)GetSizeAdd());		break;
		case _USERATTRIB_ENERGY:		msg.Append(_USERATTRIB_ENERGY, (I64)(int)GetInfoWord14A());	break;
		case _USERATTRIB_MONEYSAVED:	msg.Append(_USERATTRIB_MONEYSAVED, GetMoneySaved());		break;
		case _USERATTRIB_ADDPOINT:		msg.Append(_USERATTRIB_ADDPOINT, (I64)GetAddPoint());		break;
		case _USERATTRIB_LOOKFACE:		msg.Append(_USERATTRIB_LOOKFACE, (I64)GetLookFace());		break;
		case _USERATTRIB_LEV:			msg.Append(_USERATTRIB_LEV, (I64)GetLev());					break;
		case _USERATTRIB_SOUL:			msg.Append(_USERATTRIB_SOUL, (I64)m_data.m_Info.usSoul);	break;
		case _USERATTRIB_HEALTH:		msg.Append(_USERATTRIB_HEALTH, (I64)m_data.m_Info.usHealth);	break;
		case _USERATTRIB_FORCE:			msg.Append(_USERATTRIB_FORCE, (I64)m_data.m_Info.usForce);	break;
		case _USERATTRIB_SPEED:			msg.Append(_USERATTRIB_SPEED, (I64)AdjustSpeed(m_data.m_Info.usSpeed));	break;
		case _USERATTRIB_NOBILITYRANK:	msg.Append(_USERATTRIB_NOBILITYRANK, (I64)GetNobilityRank());	break;
		case _USERATTRIB_EXPLOIT:		msg.Append(_USERATTRIB_EXPLOIT, (I64)GetExploit());			break;
		case _USERATTRIB_MERCENARYRANK:	msg.Append(_USERATTRIB_MERCENARYRANK, (I64)GetMercenaryRank());	break;
		case _USERATTRIB_KEEPEFFECT:	msg.Append(GetEffect(NULL));								break;
		case _USERATTRIB_HAIR:			msg.Append(_USERATTRIB_HAIR, (I64)GetHair());				break;
		case _USERATTRIB_XP:			msg.Append(_USERATTRIB_XP, (I64)m_dwXP);					break;
		case _USERATTRIB_MERCENARYEXP:	msg.Append(_USERATTRIB_MERCENARYEXP, (I64)GetMercenaryExp());	break;
		case _USERATTRIB_TUTOR_EXP:		msg.Append(_USERATTRIB_TUTOR_EXP, (I64)GetTutorExp());		break;
		case _USERATTRIB_TUTOR_LEVEL:	msg.Append(_USERATTRIB_TUTOR_LEVEL, (I64)GetTutorLevel());	break;
		case _USERATTRIB_DEX:			msg.Append(_USERATTRIB_DEX, (I64)GetDex());					break;
		case _USERATTRIB_POTENTIAL:		msg.Append(_USERATTRIB_POTENTIAL, (I64)GetPotential());		break;
		case _USERATTRIB_MAXENERGY:		msg.Append(_USERATTRIB_MAXENERGY, (I64)GetStatusMaxEnergy());	break;
		case _USERATTRIB_MAXEUDEMON:	msg.Append(_USERATTRIB_MAXEUDEMON, (I64)GetMedalSelect());	break;
		case _USERATTRIB_MAXLIFEPERCENT:	msg.Append(_USERATTRIB_MAXLIFEPERCENT, (I64)GetMaxLifePercent());	break;
		case _USERATTRIB_SOUL_VALUE:	msg.Append(_USERATTRIB_SOUL_VALUE, (I64)(DWORD)GetEnergy());	break;
		case _USERATTRIB_SOUL_VALUE_MAX:	msg.Append(_USERATTRIB_SOUL_VALUE_MAX, (I64)GetMaxEnergy());	break;
		case _USERATTRIB_EMONEY:		msg.Append(_USERATTRIB_EMONEY, (I64)m_data.m_Info.dwEmoney);	break;
		case _USERATTRIB_WOOD:			msg.Append(_USERATTRIB_WOOD, (I64)m_data.m_Info.dwWood);	break;
		case _USERATTRIB_STONE:			msg.Append(_USERATTRIB_STONE, (I64)m_data.m_Info.dwStone);	break;
		case _USERATTRIB_TODOLISTMASK1:	msg.Append(_USERATTRIB_TODOLISTMASK1, (I64)m_data.m_Info.dwTodo_list_mask1);	break;
		case _USERATTRIB_TODO_LIST1:	msg.Append(_USERATTRIB_TODO_LIST1, (I64)m_data.m_Info.dwTodo_list1);	break;
		case _USERATTRIB_COACH:			msg.Append(_USERATTRIB_COACH, (I64)m_data.m_Info.usCoach);	break;
		case _USERATTRIB_COACH_TIME:	msg.Append(_USERATTRIB_COACH_TIME, (I64)m_data.m_Info.usCoach_time);	break;
		case _USERATTRIB_COACH_DEED:	msg.Append(_USERATTRIB_COACH_DEED, (I64)m_data.m_Info.usCoach_deed);	break;
		case _USERATTRIB_TODO_HEX1:		msg.Append(_USERATTRIB_TODO_HEX1, (I64)m_data.m_Info.dwTodo_list_hex1);	break;
		case _USERATTRIB_COACH_DATE:	msg.Append(_USERATTRIB_COACH_DATE, (I64)m_data.m_Info.usCoach_date);	break;
		case _USERATTRIB_WING_LEVEL:	msg.Append(_USERATTRIB_WING_LEVEL, (I64)m_ucWingLev);		break;
		case _USERATTRIB_TOKEN_EMONEY:	msg.Append(_USERATTRIB_TOKEN_EMONEY, (I64)m_data.m_Info.dwEmoney2);	break;
		default:
			LOGERROR("Error attrib:%u", nAttrib);
			break;
		}
	}

	if(nSynchro == SYNCHRO_BROADCAST)
		BroadcastRoomMsg(&msg, true);
	else
		SendMsg(&msg);
}
