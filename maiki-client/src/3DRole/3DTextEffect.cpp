#include "3DTextEffect.h"
#include "3DGameMap.h"

C3DTextEffect::C3DTextEffect()
{
	m_pEffect	= NULL;
	m_nScreenY	= 0;
	m_nScreenX	= 0;
	m_dwColor	= 0xffffffff;
	m_fScaleX	= 0.6f;
	m_fScaleZ	= 1.0f;
	m_nRotateY	= 0;
	m_nRotateZ	= 0;
	m_nRotateX	= 0;
	m_nSpace	= 0;
	memset(m_szText, 0, sizeof(m_szText));
	m_pEffect	= Game3DEffectCreate(NULL);
}

C3DTextEffect::~C3DTextEffect()
{
	if(m_pEffect)
		m_pEffect->Release();
	m_pEffect = NULL;
}
void C3DTextEffect::ShowEffect(int nScreenX, int nScreenY, IGame3DEffect* pEffect)
{
	pEffect->SetOblique(0);
	pEffect->SetPos(0, -200.0f, 0, -1, false);
	pEffect->Process();
	int nWorldX, nWorldY;
	g_objGameMap.Screen2World(nScreenX, nScreenY, nWorldX, nWorldY);
	CMyPos posBg;
	g_objGameMap.World2Bg(nWorldX, nWorldY, posBg.x, posBg.y);
	pEffect->Show(posBg, -1);
}
void C3DTextEffect::SetText(const char* pszText, const std::vector<std::string>& setEffect)
{
	if(!pszText)
		return;
	if(0 == strcmp(pszText, m_szText))
		return;
	int nLength = strlen(pszText);
	if((DWORD)nLength >= 32)
		return;
	if((DWORD)nLength != setEffect.size())
		return;
	m_pEffect->Clear();
	strcpy(m_szText, pszText);
	for(int i = 0; i < nLength; i ++)
		m_pEffect->Add(setEffect[i].c_str(), true);
}
void C3DTextEffect::Show()
{
	m_pEffect->Reset();
	int nLength = strlen(m_szText);
	const float fRadian = 0.017453292f;
	for(int i = 0; i < nLength; i ++)
	{
		m_pEffect->Scale(m_fScaleX, 1.0f, m_fScaleZ, i, false);
		m_pEffect->Rotate(m_nRotateX*fRadian, m_nRotateY*fRadian, m_nRotateZ*fRadian, i, false);
		m_pEffect->SetColor(m_dwColor, i);
		m_pEffect->SetPos(i*m_nSpace*m_fScaleX*0.6f, 0, 0, i, false);
	}
	ShowEffect(m_nScreenX, m_nScreenY, m_pEffect);
}
