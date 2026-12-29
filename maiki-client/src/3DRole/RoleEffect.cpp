#include "RoleEffect.h"
#include "BaseFunc.h"
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>

IGame3DEffect*	g_pScreenEffect	= NULL;

CRoleEffect::CRoleEffect()
{
	m_pEffect	= ::Game3DEffectCreate(NULL);
	m_pView		= NULL;
}

CRoleEffect::~CRoleEffect()
{
	m_pEffect->Release();
}

BOOL CRoleEffect::Show(int nX, int nY, const char* pszIndex)
{
	int nId = -1;
	if(pszIndex)
	{
		nId = m_pEffect->GetId(pszIndex);
		if(nId == -1)
			return nId;
	}
	CMyPos posWorld = {nX, nY};
	return m_pEffect->Show(posWorld, nId);
}

BOOL CRoleEffect::TestEffect(const char* pszIndex)
{
	if(strstr(pszIndex, "+Screen"))
		return g_pScreenEffect->TestEffect(pszIndex);
	return m_pEffect->TestEffect(pszIndex);
}

int CRoleEffect::Add(const char* pszIndex, BOOL bDir, int nDir, int nLook, bool bEverPlay)
{
	if(!pszIndex)
		return 0;
	char szLine[256] = "";
	IGame3DEffect* pEffect = m_pEffect;
	for(unsigned int i = 0; i < strlen(pszIndex) + 1; i++)
	{
		szLine[i] = pszIndex[i];
		if(szLine[i] == '+')
		{
			if(0 == strcmp(pszIndex + i, "+Screen"))
			{
				if(!g_pScreenEffect)
				{
					g_pScreenEffect = ::Game3DEffectCreate(NULL);
					if(!g_pScreenEffect)
						return 0;
				}
				pEffect = g_pScreenEffect;
			}
			else
				szLine[i] = ' ';
		}
	}
	char szWord1[256];
	char szWord0[256];
	if(2 == sscanf(szLine, "%s %s", szWord0, szWord1))
	{
		if(szWord1[1] == '_')
		{
			szWord1[0] = 1;
			if(m_pView)
				m_pView->AddKindEffect(szWord1 + 2, pszIndex);
		}
		return 0;
	}
	std::vector<std::string> setStr;
	::StringSplit(std::string(pszIndex), setStr, '|');
	int nAmount = setStr.size();
	if(nAmount < 1)
		return 0;
	m_bDir = bDir;
	if(bDir)
		m_fDir = (float)(7.0685775 - nDir*0.7853975);
	else
		m_fDir = 0;
	int nId = 0;
	for(int i = 0; i < nAmount; i++)
	{
		nId = pEffect->Add(setStr[i].c_str(), true);
		if(bEverPlay)
			pEffect->EverPlay(nId);
		if(m_bDir)
			pEffect->SetDir(nId, (int)m_fDir);
	}
	return nId;
}
