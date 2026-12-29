#include "BoothNpc.h"

const OBJID ID_NONE = 0;

CBoothNpc::CBoothNpc()
{
	m_dwItem1 = m_dwItem0 = ID_NONE;
}

CBoothNpc::~CBoothNpc()
{

}
BOOL CBoothNpc::HitTest ( int nHitScreenX, int nHitScreenY, int nMapX, int nMapY )
{
	for(int i = -2; i < 4; i ++)
	{
		for(int j = 0; j < 4; j ++)
		{
			int nX = nMapX + i;
			int nY = nMapY + j;
			if(nX == nHitScreenX && nY == nHitScreenY)
				return true;
		}
	}
	return false;
}
BOOL CBoothNpc::Draw (int nMapX, int nMapY)
{
	return true;
}
BOOL CBoothNpc::SetVariable(int nVariableType, DWORD dwData)
{
	switch(nVariableType)
	{
	case _VAR_ITEM0:
		m_dwItem0 = nVariableType;
		break;
	case _VAR_ITEM1:
		m_dwItem1 = nVariableType;
		break;
	default:
		return C3DTaskNpc::SetVariable(nVariableType, dwData);
		break;
	}
	return true;
}
