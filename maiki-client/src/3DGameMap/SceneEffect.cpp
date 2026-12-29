#include "SceneEffect.h"
#include "3DGameMap.h"
#include <stdlib.h>

CSceneEffect::CSceneEffect()
{
	m_dwFlags	= 0;
	m_pEffect	= ::Game3DEffectCreate(NULL);
}

CSceneEffect::~CSceneEffect()
{
	if(m_pEffect)
		m_pEffect->Release();
	m_pEffect	= NULL;
}

void CSceneEffect::Process()
{
	CMyPos posWorld, posBg;
	g_objGameMap.Screen2World(CMyBitmap::GetScreenWidth() / 2, CMyBitmap::GetScreenHeight() - 100, posWorld.x, posWorld.y);
	g_objGameMap.Screen2World(CMyBitmap::GetScreenWidth() / 2, CMyBitmap::GetScreenHeight() - 100, posWorld.x, posWorld.y);
	g_objGameMap.World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);

	int nH = 0;
	int nV = 0;
	if(abs(posBg.x - m_posTile[0].x) > CMyBitmap::GetScreenWidth())
		nH = 1;
	if(abs(posBg.x - m_posTile[1].x) > CMyBitmap::GetScreenWidth())
		nH = (nH == 1) ? 3 : 2;
	if(abs(posBg.y - m_posTile[0].y) > CMyBitmap::GetScreenHeight())
		nV = 4;
	if(abs(posBg.y - m_posTile[2].y) > CMyBitmap::GetScreenHeight())
		nV = (nV == 4) ? 6 : 5;

	if(nH == 3 || nV == 6)
	{
		CMyPos posWorld2, posBg2;
		g_objGameMap.Screen2World(-20, CMyBitmap::GetScreenHeight() - 100, posWorld2.x, posWorld2.y);
		g_objGameMap.World2Bg(posWorld2.x, posWorld2.y, posBg2.x, posBg2.y);
		m_posTile[0].x	= posBg2.x;
		m_posTile[0].y	= posBg2.y;
		m_posTile[2].x	= posBg2.x;
		m_posTile[2].y	= CMyBitmap::GetScreenHeight() + posBg2.y;
		g_objGameMap.Screen2World(CMyBitmap::GetScreenWidth() + 20, CMyBitmap::GetScreenHeight() - 100, posWorld2.x, posWorld2.y);
		g_objGameMap.World2Bg(posWorld2.x, posWorld2.y, posBg2.x, posBg2.y);
		m_posTile[1].x	= posBg2.x;
		m_posTile[1].y	= posBg2.y;
		m_posTile[3].x	= posBg2.x;
		m_posTile[3].y	= CMyBitmap::GetScreenHeight() + posBg2.y;
	}

	if(nH == 1)
	{
		m_posTile[0].x	= CMyBitmap::GetScreenWidth() + m_posTile[1].x;
		if(abs(posBg.x - m_posTile[0].x) > CMyBitmap::GetScreenWidth())
			m_posTile[0].x	= m_posTile[1].x - CMyBitmap::GetScreenWidth();
		m_posTile[2].x	= m_posTile[0].x;
	}
	else if(nH == 2)
	{
		m_posTile[1].x	= CMyBitmap::GetScreenWidth() + m_posTile[0].x;
		if(abs(posBg.x - m_posTile[1].x) > CMyBitmap::GetScreenWidth())
			m_posTile[1].x	= m_posTile[0].x - CMyBitmap::GetScreenWidth();
		m_posTile[3].x	= m_posTile[1].x;
	}

	if(nV == 4)
	{
		m_posTile[0].y	= CMyBitmap::GetScreenHeight() + m_posTile[2].y;
		if(abs(posBg.y - m_posTile[0].y) > CMyBitmap::GetScreenHeight())
			m_posTile[0].y	= m_posTile[2].y - CMyBitmap::GetScreenHeight();
		m_posTile[1].y	= m_posTile[0].y;
	}
	else if(nV == 5)
	{
		m_posTile[2].y	= CMyBitmap::GetScreenHeight() + m_posTile[0].y;
		if(abs(posBg.y - m_posTile[2].y) > CMyBitmap::GetScreenHeight())
			m_posTile[2].y	= m_posTile[0].y - CMyBitmap::GetScreenHeight();
		m_posTile[3].y	= m_posTile[2].y;
	}

	m_pEffect->Process();

	if(m_dwFlags & 0x01)
	{
		if(!m_pEffect->TestEffect("rainy"))
			m_pEffect->Add("rainy", true);
	}
	else
		m_pEffect->DeleteByName("rainy");
	if(m_dwFlags & 0x02)
	{
		if(!m_pEffect->TestEffect("snowy"))
			m_pEffect->Add("snowy", true);
	}
	else
		m_pEffect->DeleteByName("snowy");
	if(m_dwFlags & 0x04)
	{
		if(!m_pEffect->TestEffect("sands"))
			m_pEffect->Add("sands", true);
	}
	else
		m_pEffect->DeleteByName("sands");
	if(m_dwFlags & 0x08)
	{
		if(!m_pEffect->TestEffect("leaf"))
			m_pEffect->Add("leaf", true);
	}
	else
		m_pEffect->DeleteByName("leaf");
	if(m_dwFlags & 0x10)
	{
		if(!m_pEffect->TestEffect("bamboo"))
			m_pEffect->Add("bamboo", true);
	}
	else
		m_pEffect->DeleteByName("bamboo");
	if(m_dwFlags & 0x20)
	{
		if(!m_pEffect->TestEffect("dandelion"))
			m_pEffect->Add("dandelion", true);
	}
	else
		m_pEffect->DeleteByName("dandelion");
	if(m_dwFlags & 0x40)
	{
		if(!m_pEffect->TestEffect("flying"))
			m_pEffect->Add("flying", true);
	}
	else
		m_pEffect->DeleteByName("flying");
	if(m_dwFlags & 0x80)
	{
		if(!m_pEffect->TestEffect("worm"))
			m_pEffect->Add("worm", true);
	}
	else
		m_pEffect->DeleteByName("worm");
	if(m_dwFlags & 0x100)
	{
		if(!m_pEffect->TestEffect("cloudy"))
			m_pEffect->Add("cloudy", true);
	}
	else
		m_pEffect->DeleteByName("cloudy");
	if(m_dwFlags & 0x200)
	{
		if(!m_pEffect->TestEffect("flower"))
			m_pEffect->Add("flower", true);
	}
	else
		m_pEffect->DeleteByName("flower");
}

void CSceneEffect::Show()
{
	m_pEffect->Show(m_posTile[0], -1);
	m_pEffect->Show(m_posTile[1], -1);
	m_pEffect->Show(m_posTile[2], -1);
	m_pEffect->Show(m_posTile[3], -1);
}

void CSceneEffect::AddFlag(DWORD dwFlag)
{
	m_dwFlags	|= dwFlag;
}

void CSceneEffect::DelFlag(DWORD dwFlag)
{
	m_dwFlags	&= ~dwFlag;
}

BOOL CSceneEffect::IsEmpty()
{
	return m_dwFlags == 0;
}
