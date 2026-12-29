#include "NpcGenerator.h"
#include "BaseFunc.h"
#include "NpcWorld.h"
#include "AllMsg.h"
#include <math.h>

char	szGenerator[] = _TBL_GENERATOR;
const int	RANDOM_GENERATOR_SECS			= 600;

CNpcGenerator::CNpcGenerator()
{
	SetObjType(OBJ_NPCGEN);
	m_pData	= CNpcGenData::CreateNew();

	m_nAmount			= 0;
	m_nGenAmount		= 0;
	m_nCurrGen			= 0;
	m_nMaxNpc			= 0;
	m_nGrid				= 0;
}

CNpcGenerator::~CNpcGenerator()
{
	if(m_pData)
		m_pData->Release();
}

bool CNpcGenerator::Create(IRecordset* pRes)
{
	if(!m_pData->Create(pRes))
		return false;

	m_timeoutRest.SetInterval(GetInt(NPCGENDATA_RESTSECS) + ::RandGet(GetInt(NPCGENDATA_RESTSECS)));
	m_timeoutRest.Update();

	m_nMaxNpc	= GetInt(NPCGENDATA_MAXAMOUNT);
	m_nGrid		= GetInt(NPCGENDATA_GRID);
	if(m_nMaxNpc == 0)
	{
		IF_NOT(m_nGrid >= 1)
			m_nMaxNpc = 1;
		else
			m_nMaxNpc		= (GetInt(NPCGENDATA_BOUNDCX) / m_nGrid) * (GetInt(NPCGENDATA_BOUNDCY) / m_nGrid);
		if(m_nMaxNpc < 1)
			m_nMaxNpc = 1;
	}

	CHECKF(m_nMaxNpc);

	if(m_nGrid == 0)
	{
		if(m_nMaxNpc > 1)
			m_nGrid = sqrt((double)(GetInt(NPCGENDATA_BOUNDCX) * GetInt(NPCGENDATA_BOUNDCY) / (m_nMaxNpc - 1))) + 1;
		else
			m_nGrid = (GetInt(NPCGENDATA_BOUNDCX) + GetInt(NPCGENDATA_BOUNDCY)) / 2;
		if(m_nGrid < 1)
			m_nGrid = 1;
	}

	CHECKF(m_nGrid);

	m_idxLastGen	= ::RandGet(m_nMaxNpc);
	m_pMap			= MapManager()->QueryMap(GetInt(NPCGENDATA_MAPID));

	if (!m_pMap)
	{
		LOGERROR("Error: npc generator [%u] got invalid map [%u]!", this->GetID(), this->GetInt(NPCGENDATA_MAPID));
		return false;
	}

	return true;
}

POINT CNpcGenerator::FindGenPos()
{
	POINT pos;

	if(GetInt(NPCGENDATA_BORNX) || GetInt(NPCGENDATA_BORNY))
	{
		pos.x = GetInt(NPCGENDATA_BORNX);
		pos.y = GetInt(NPCGENDATA_BORNY);
		return pos;
	}

	pos.x = GetInt(NPCGENDATA_BOUNDX);
	pos.y = GetInt(NPCGENDATA_BOUNDY);
	if(m_nMaxNpc <= 1)
	{
		pos.x = GetInt(NPCGENDATA_BOUNDX) + ::RandGet(GetInt(NPCGENDATA_BOUNDCX));
		pos.y = GetInt(NPCGENDATA_BOUNDY) + ::RandGet(GetInt(NPCGENDATA_BOUNDCY));
		return pos;
	}

	m_idxLastGen++;
	if(m_idxLastGen >= m_nMaxNpc)
		m_idxLastGen = 0;

	IF_NOT(m_nGrid > 0)
		return pos;
	int nGridX = GetInt(NPCGENDATA_BOUNDCX) / m_nGrid;
	if(nGridX < 0)
		nGridX = 1;
	pos.x = GetInt(NPCGENDATA_BOUNDX) + m_nGrid*(m_idxLastGen%nGridX) + ::RandGet(m_nGrid);
	pos.y = GetInt(NPCGENDATA_BOUNDY) + m_nGrid*(m_idxLastGen/nGridX) + ::RandGet(m_nGrid);

	return pos;
}

int CNpcGenerator::Generator(int nNum)
{
	if(!m_pMap)
		return 0;

	if(GetInt(NPCGENDATA_BEGIN))
	{
		if(!::IsTimeRange(GetInt(NPCGENDATA_BEGIN), GetInt(NPCGENDATA_END)))
			return 0;
	}

	if(m_nGenAmount >= GetMaxNpc())
		return 0;

	if(m_timeoutRest.ToNextTime())
	{
		if(GetInt(NPCGENDATA_RESTSECS) >= RANDOM_GENERATOR_SECS)
			m_timeoutRest.Startup(GetInt(NPCGENDATA_RESTSECS) + ::RandGet(GetInt(NPCGENDATA_RESTSECS)));

		m_nCurrGen	= GetInt(NPCGENDATA_MAXPERGEN);
	}

	if(m_nCurrGen <= 0)
		return 0;

	OBJID	idNewNpc	= ID_NONE;
	int nGenNum = 0;
	vector<GEN_INFO>	setInfo;
	nNum	= __min(m_nCurrGen, MAX_GENMORE);
	setInfo.resize(nNum);
	POINT pos;
	for(int i = 0; i < nNum; i++)
	{
		
		pos	= FindGenPos();
		if(!m_pMap->IsStandEnable(pos.x, pos.y))
		{
			pos.x	= GetInt(NPCGENDATA_BOUNDX) + ::RandGet(GetInt(NPCGENDATA_BOUNDCX));
			pos.y	= GetInt(NPCGENDATA_BOUNDY) + ::RandGet(GetInt(NPCGENDATA_BOUNDCY));

			if(!m_pMap->IsStandEnable(pos.x, pos.y))
				continue;
		}

		idNewNpc	= NpcManager()->SpawnNewNpcID();
		m_nCurrGen--;
		m_nGenAmount++;

		setInfo[nGenNum].id		= idNewNpc;
		setInfo[nGenNum].usPosX	= pos.x;
		setInfo[nGenNum].usPosY	= pos.y;
		nGenNum++;
		if(m_nCurrGen <= 0)
			break;
	}

	if(nGenNum > 1)
	{
		CMsgAiNpcInfo		msg;
		if(msg.Create(MSGAINPCINFO_CREATEMORE, GetID(), GetInt(NPCGENDATA_NPCTYPE), GetInt(NPCGENDATA_MAPID), nGenNum, setInfo))
			NpcWorld()->SendMsg(ID_NONE, &msg);
		nGenNum	= 1;
	}
	else if(nGenNum == 1)
	{
		CMsgAiNpcInfo		msg;
		if(msg.Create(MSGAINPCINFO_CREATENEW, idNewNpc, GetID(), GetInt(NPCGENDATA_NPCTYPE), GetInt(NPCGENDATA_MAPID), pos.x, pos.y, 0, 0, 0))
			NpcWorld()->SendMsg(ID_NONE, &msg);
	}

	return nGenNum;
}

void CNpcGenerator::GeneratorOK(OBJID idNpc)
{
	CHECK(idNpc != ID_NONE);

	m_nAmount++;

	if(m_nGenAmount - m_nAmount > MAXNPC_PER_ONTIMER)
	{
		LOGERROR("NPC generator: [%d] NPCs generated, [%d] created by the game server. Difference too large, synchronised by force.", m_nGenAmount, m_nAmount);
		m_nGenAmount = m_nAmount + MAXNPC_PER_ONTIMER;
	}
}

void CNpcGenerator::DeleteNpc(OBJID idNpc)
{
	CHECK(m_nAmount > 0);

	m_nAmount--;
	m_nGenAmount--;

	if(m_nGenAmount < m_nAmount)
	{
		LOGERROR("NPC generator: [%d] NPCs generated, [%d] created by the game server. Wrong numbers, synchronised by force.", m_nGenAmount, m_nAmount);
		m_nGenAmount = m_nAmount;
	}
}
