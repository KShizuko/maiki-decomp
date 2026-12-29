#include "SynStone.h"
#include "3DRoleData.h"

CSynStone::CSynStone()
{
	m_nLook	=	0;
	m_nDir	=	-1;
	m_i64MaxLife = 0;
	m_i64Life = 0;
}

CSynStone::~CSynStone()
{
}
void CSynStone::SetLook(int nLook)
{
	const char szIniFile[]="ini/npcex.ini";
	char szTitle[64];
	char szSubTitle[64];
	sprintf(szTitle, "NpcType%d", nLook/10);
	m_nDir = nLook%10;
	strcpy(szSubTitle, "Amount");
	::IniDataGet(szIniFile, szTitle, szSubTitle, m_nAmount, true);
	if(m_nAmount > _TARGET_LOOK_AMOUNT)
		m_nAmount = _TARGET_LOOK_AMOUNT;
	for(int i = 0; i < m_nAmount; i ++)
	{
		sprintf(szSubTitle, "Var%d", i);
		::IniDataGet(szIniFile, szTitle, szSubTitle, m_nVarSet[i], true);
		sprintf(szSubTitle, "Look%d", i);
		::IniDataGet(szIniFile, szTitle, szSubTitle, m_nLookSet[i], true);
	}
	this->SetTrueLook(m_nLookSet[0]);
}
void CSynStone::SetTrueLook(int nLook)
{
	if(nLook != m_nLook)
	{
		m_nLook = nLook;
		NpcTypeInfo* pInfo = RoleDataQuery()->GetNpcTypeInfo(nLook/10);
		MYASSERT(pInfo);
		m_nDir = nLook%10;
		m_idSimpleObj = pInfo->idSimpleObj;
		strcpy(m_szName, pInfo->szNpcName);
		this->GetSimpleObj()->Create(pInfo->idSimpleObj);
	}
}
BOOL CSynStone::SetVariable(int nVariableType, DWORD dwData)
{
	switch(nVariableType)
	{
	case _VAR_LOOK:
		this->SetLook((int)dwData);
		return true;
	case _VAR_ROTATEX:
		this->GetSimpleObj()->SetObliqueAngle((int)dwData);
		return true;
	case _VAR_MAX_LIFE:
		this->SetMaxLife(dwData);
		return true;
	case _VAR_LIFE:
		this->SetLife(dwData);
		return true;
	}
	return false;
}
void CSynStone::SetLife(DWORD dwLife)
{
	m_i64Life = dwLife;
	for(int i = m_nAmount-1; i >= 0; i--)
	{
		int nVar = 100;
		if(m_i64MaxLife == 0)
			nVar = 100;
		else
		{
			nVar = (int)(m_i64Life*100/m_i64MaxLife);
			if(nVar >= 100)
				nVar = 100;
		}
		if(nVar <= m_nVarSet[i])
		{
			int nLook =  m_nLookSet[i];
			this->SetTrueLook(nLook);
			return;
		}
	}
}
void CSynStone::SetMaxLife(DWORD dwLife)
{
	m_i64MaxLife = dwLife;
	for(int i = m_nAmount-1; i >= 0; i--)
	{
		int nVar = 100;
		if(m_i64MaxLife == 0)
			nVar = 100;
		else
		{
			nVar = (int)(m_i64Life*100/m_i64MaxLife);
			if(nVar >= 100)
				nVar = 100;
		}
		if(nVar <= m_nVarSet[i])
		{
			int nLook =  m_nLookSet[i];
			this->SetTrueLook(nLook);
			return;
		}
	}
}
void	CSynStone::SetPos ( float fX, float fY, float fHeight, int nRotate, float fScale )
{
	int nMyRotate	= -45*m_nDir-45;
	this->GetSimpleObj()->SetPos((int)fX, (int)fY, (int)fHeight, nMyRotate, fScale);
}
void	CSynStone::SetLightOffset( int type, float x, float y, float z, float a, float r, float g, float b )
{
	this->GetSimpleObj()->SetLightOffset(type, x, y, z, a, r, g, b);
}
void	CSynStone::SetRGBA ( float alpha, float red, float green, float blue )
{
	this->GetSimpleObj()->SetARGB(alpha, red, green, blue);
}
BOOL	CSynStone::HitTest ( int nHitScreenX, int nHitScreenY, int nMapX, int nMapY )
{
	return this->GetSimpleObj()->HitTest(nHitScreenX, nHitScreenY, nMapX, nMapY);
}
BOOL  	CSynStone::Draw ( int nMapX, int nMapY )
{
	return this->GetSimpleObj()->Draw2BG(nMapX, nMapY);
}
__int64	CSynStone::GetVariable(int nVariableType)
{
	switch(nVariableType)
	{
	case _VAR_LOOK:
		return (m_nLook/10)*10 + m_nDir%8;
	default:
		return false;
	}
}
int	CSynStone::SetAction(int nActionType, BOOL bResetMotion, BOOL bPlayerSound, int nWorldX, int nWorldY, BOOL bSetEffect, DWORD dwTerrain)
{
	return 5;
}
