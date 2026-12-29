#include "3DMapEffectNew.h"
#include "InteractiveLayer.h"
#include "3Dgamemap.h"
#include "Role.h"

void C3DMapEffectNew::Show(void* pInfo)
{
	if(m_bDie)
		return;
	if(!m_bSimpleObj)
	{
		if(m_pEffect)
			m_pEffect->SetHeight(m_nOffsetY);
	}

	CMyPos posScr, posWorld;
	if(s_bStroke)
	{
		g_objGameMap.Bg2World(m_posWorld.x, m_posWorld.y, posWorld.x, posWorld.y);
		g_objGameMap.World2Screen(posWorld.x, posWorld.y, posScr.x, posScr.y);
		CMyBitmap::ShowBlock(posScr.x-32, posScr.y-32, posScr.x+32, posScr.y+32, 0xff000000);
	}
	if(!m_bDie)
	{
		if(!m_bSimpleObj)
		{
			if(m_pEffect)
			{
				m_pEffect->Rotate(m_fVertical, 0.0, m_fHorizontal, -1, false);
				m_pEffect->Scale(m_fScaleX, m_fScaleY, m_fScaleZ, -1, false);
				m_pEffect->Show(m_posWorld);
			}
		}
		else
		{
			CMyPos posBG = {m_posWorld.x, m_posWorld.y};

			CMyPos posView;
			g_objGameMap.GetViewPos(posView);

			int nViewportBgX, nViewportBgY;

			int nRotate	= 0;

			g_objGameMap.World2Bg(posView.x, posView.y, nViewportBgX, nViewportBgY);
			union
			{
				DWORD dwColor;
				struct
				{
					unsigned char ucAlpha;
					unsigned char ucRed;
					unsigned char ucGreen;
					unsigned char ucBlue;
				}InfoColor;
			};
			float alphaShadow	= 0.8f;
			dwColor = g_objGameMap.GetARGB();
			float fColor = (float)((InfoColor.ucRed + InfoColor.ucGreen + InfoColor.ucBlue)*0.000130718954248366);
			if(m_objSimple)
			{
				m_objSimple->SetLightOffset(CRole::s_nShadowType, 300, -300, -1000, alphaShadow, fColor, fColor, fColor);

				m_objSimple->Rotate(m_fVertical, 0.0, m_fHorizontal);
				m_objSimple->Scale(m_fScaleX, m_fScaleY, m_fScaleZ);

				m_objSimple->SetFrame(m_dwFrameIndex);
				m_objSimple->SetPos(posBG.x, posBG.y, 0, nRotate, 1.0f);
				m_objSimple->Draw2BG(nViewportBgX, nViewportBgY);
			}
		}
	}
}

void C3DMapEffectNew::LoadDataObj(FILE* fp)
{
	if(!fp)
		return;
	fread(m_szIndex, sizeof(char), 64, fp);
	fread(&m_posWorld, sizeof(CMyPos), 1, fp);
	this->Create(m_posWorld, m_szIndex);
	fread(&(this->m_fVertical), sizeof (float), 1, fp);
	fread(&(this->m_fVertical), sizeof (float), 1, fp);
	fread(&(this->m_fHorizontal), sizeof (float), 1, fp);
	fread(&(this->m_fScaleX), sizeof (float), 1, fp);
	fread(&(this->m_fScaleY), sizeof (float), 1, fp);
	fread(&(this->m_fScaleZ), sizeof (float), 1, fp);
	if(!m_bSimpleObj)
	{
		if(m_pEffect)
			m_pEffect->EverPlay();
	}
	m_bDelSelf	= true;
	m_bDie = false;
	m_nOffsetY = 0;
	m_bSave = true;
}
