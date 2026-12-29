#include "3DSimpleRole.h"
#include "GameDataSet.h"
#include "3DGameMap.h"
#include "Role.h"

C3DSimpleRole::C3DSimpleRole()
{
	m_obj3DRole			= ::RoleViewCreate(_ROLE_VIEW_ROLE);
	m_obj3DSimpleObj	= ::Simple3DObjCreate(ID_NONE);

	m_nIndex			= -1;
	m_nLook				= -1;
	m_dwBegin			= ::TimeGet();
	m_idSimpleObj		= ID_NONE;
	m_idMotionStandBy	= ID_NONE;
	m_idMotionBlaze		= ID_NONE;
	m_bBlaze			= false;
	m_bSetFlash			= false;
	m_obj3DSimpleObj->SetOblique(false);
	m_obj3DSimpleObj->SetShadowType(CRole::SHADOW_NONE);
	m_pSound			= NULL;
}

C3DSimpleRole::~C3DSimpleRole()
{
	if(m_obj3DSimpleObj)
		m_obj3DSimpleObj->Release();
	m_obj3DSimpleObj = NULL;
	if(m_obj3DRole)
		m_obj3DRole->Release();
	m_obj3DRole = NULL;
}

void C3DSimpleRole::SetFlashEffect()
{
	m_bSetFlash = true;
}

BOOL C3DSimpleRole::ShowPet(int nIndex, CMyPos posScr, int nRotateX, int nStatus, int nZoomPercent, float fAlpha)
{
	if(m_nIndex != nIndex)
	{
		m_nIndex = nIndex;
		m_bBlaze = true;
		const char szIniFile[]="ini/3DSimpleRole.ini";
		char szTitle[64], szSubtitle[64];
		sprintf(szTitle, "Pet%d", m_nIndex);

		strcpy(szSubtitle, "Look");
		int nData;
		MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, nData));
		m_idSimpleObj = nData;


		strcpy(szSubtitle, "Size");
		MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, nData));
		m_nZoomPercent = nData;

		strcpy(szSubtitle, "XPos");
		MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, nData));
		m_XPos = nData;

		strcpy(szSubtitle, "YPos");
		MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, nData));
		m_YPos = nData;

		strcpy(szSubtitle, "3DStandByMotion");
		MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, nData));
		m_idMotionStandBy = nData;

		strcpy(szSubtitle, "3DBlazeMotion");
		MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, nData));
		m_idMotionBlaze = nData;
		m_obj3DSimpleObj->Create(m_idSimpleObj);

		I3DMotion* p3DMotion = GameDataSetQuery()->Get3DMotion("body", m_idMotionStandBy, 1, 0);
		if(p3DMotion)
		{
			m_obj3DSimpleObj->SetMotion(p3DMotion);
			m_dwFrameAmount = p3DMotion->GetFrameAmount();
			m_nSimpRoleAction = m_idMotionStandBy;
		}

		m_dwFlashDelayTime = 0;
	}
	BOOL bReturn = false;

	const DWORD dwFrameInterval = 33;
	DWORD dwFrame = (::TimeGet() - m_dwBegin)/dwFrameInterval;

	if (dwFrame > m_dwFrameAmount)
	{
		dwFrame = 0;
		m_dwBegin = ::TimeGet();

		if (!m_bBlaze)
		{
			m_bBlaze = true;
			m_nSimpRoleAction = m_idMotionBlaze;
		}
		else
		{
			m_bBlaze = false;
			m_nSimpRoleAction = m_idMotionStandBy;
		}
	}

	I3DMotion* p3DMotion = GameDataSetQuery()->Get3DMotion("body", m_nSimpRoleAction, 1, 0);
	if(!p3DMotion)
		return bReturn;
	m_obj3DSimpleObj->SetMotion(p3DMotion);
	m_dwFrameAmount = p3DMotion->GetFrameAmount();

	m_obj3DSimpleObj->SetFrame(dwFrame);


	CMyPos posWorld, posMap;
	g_objGameMap.Screen2World(posScr.x - m_XPos, posScr.y - m_YPos, posWorld.x, posWorld.y);
	g_objGameMap.World2Bg(posWorld.x, posWorld.y, posMap.x, posMap.y);

	m_obj3DSimpleObj->SetPos(posMap.x, posMap.y, 0, nRotateX, (nZoomPercent ? nZoomPercent : m_nZoomPercent)*0.01f);

	CMyPos posView;
	g_objGameMap.GetViewPos(posView);
	int nViewportBgX, nViewportBgY;
	g_objGameMap.World2Bg(posView.x, posView.y, nViewportBgX, nViewportBgY);


	if (m_bSetFlash)
	{
		const char szIniFile[]="ini/3DSimpleRole.ini";
		char szTitle[64], szSubtitle[64];
		sprintf(szTitle, "Pet%d", m_nIndex);

		m_objEffectF.Clear();
		char szIndex[_MAX_STRING];
		strcpy(szSubtitle, "F3DEffect");
		if(::IniStrGet(szIniFile, szTitle, szSubtitle, szIndex))
			m_objEffectF.Add(szIndex,false,0,m_obj3DRole->GetVariable(_VAR_LOOK));
		m_bSetFlash = FALSE;
		m_dwFlashDelayTime = ::TimeGet();
	}

	int PET_FLASHDELAY_TIME = 1000;

	if (m_dwFlashDelayTime != 0 && ::TimeGet() - m_dwFlashDelayTime >= PET_FLASHDELAY_TIME )
	{
		m_dwFlashDelayTime  = 0;
	}

	if (m_dwFlashDelayTime == 0)
	{
		m_obj3DSimpleObj->SetARGB(fAlpha, 1.0f, 1.0f, 1.0f);
		m_obj3DSimpleObj->Draw2BG(nViewportBgX, nViewportBgY);
	}

	m_objEffectF.Process();
	m_objEffectF.Show(posMap.x, posMap.y, NULL);

	return bReturn;
}

BOOL C3DSimpleRole::ShowNpc(int nIndex, CMyPos posScr, int nRotateX, int nStatus, int nZoomPercent, float fAlpha)
{
	if(m_nIndex != nIndex)
	{
		m_nIndex = nIndex;
		m_bBlaze = true;
		const char szIniFile[]="ini/3DSimpleRole.ini";
		char szTitle[64], szSubtitle[64];
		sprintf(szTitle, "Npc%d", m_nIndex);

		strcpy(szSubtitle, "Look");
		int nData;
		MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, nData));
		m_idSimpleObj = nData;


		strcpy(szSubtitle, "Size");
		MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, nData));
		m_nZoomPercent = nData;

		strcpy(szSubtitle, "XPos");
		MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, nData));
		m_XPos = nData;

		strcpy(szSubtitle, "YPos");
		MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, nData));
		m_YPos = nData;

		strcpy(szSubtitle, "3DStandByMotion");
		MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, nData));
		m_idMotionStandBy = nData;

		strcpy(szSubtitle, "3DBlazeMotion");
		MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, nData));
		m_idMotionBlaze = nData;
		m_obj3DSimpleObj->Create(m_idSimpleObj);

		I3DMotion* p3DMotion = GameDataSetQuery()->Get3DMotion("body", m_idMotionStandBy, 1, 0);
		if(p3DMotion)
		{
			m_obj3DSimpleObj->SetMotion(p3DMotion);
			m_dwFrameAmount = p3DMotion->GetFrameAmount();
			m_nSimpRoleAction = m_idMotionStandBy;
		}

		m_dwFlashDelayTime = 0;
	}
	BOOL bReturn = false;

	const DWORD dwFrameInterval = 33;
	DWORD dwFrame = (::TimeGet() - m_dwBegin)/dwFrameInterval;

	if (dwFrame > m_dwFrameAmount)
	{
		dwFrame = 0;
		m_dwBegin = ::TimeGet();

		if (!m_bBlaze)
		{
			m_bBlaze = true;
			m_nSimpRoleAction = m_idMotionBlaze;
		}
		else
		{
			m_bBlaze = false;
			m_nSimpRoleAction = m_idMotionStandBy;
		}
	}

	I3DMotion* p3DMotion = GameDataSetQuery()->Get3DMotion("body", m_nSimpRoleAction, 1, 0);
	if(!p3DMotion)
		return bReturn;
	m_obj3DSimpleObj->SetMotion(p3DMotion);
	m_dwFrameAmount = p3DMotion->GetFrameAmount();

	m_obj3DSimpleObj->SetFrame(dwFrame);


	CMyPos posWorld, posMap;
	g_objGameMap.Screen2World(posScr.x - m_XPos, posScr.y - m_YPos, posWorld.x, posWorld.y);
	g_objGameMap.World2Bg(posWorld.x, posWorld.y, posMap.x, posMap.y);

	m_obj3DSimpleObj->SetPos(posMap.x, posMap.y, 0, nRotateX, (nZoomPercent ? nZoomPercent : m_nZoomPercent)*0.01f);

	CMyPos posView;
	g_objGameMap.GetViewPos(posView);
	int nViewportBgX, nViewportBgY;
	g_objGameMap.World2Bg(posView.x, posView.y, nViewportBgX, nViewportBgY);


	if (m_bSetFlash)
	{
		const char szIniFile[]="ini/3DSimpleRole.ini";
		char szTitle[64], szSubtitle[64];
		sprintf(szTitle, "Pet%d", m_nIndex);

		m_objEffectF.Clear();
		char szIndex[_MAX_STRING];
		strcpy(szSubtitle, "F3DEffect");
		if(::IniStrGet(szIniFile, szTitle, szSubtitle, szIndex))
			m_objEffectF.Add(szIndex,false,0,m_obj3DRole->GetVariable(_VAR_LOOK));
		m_bSetFlash = FALSE;
		m_dwFlashDelayTime = ::TimeGet();
	}

	int PET_FLASHDELAY_TIME = 1000;

	if (m_dwFlashDelayTime != 0 && ::TimeGet() - m_dwFlashDelayTime >= PET_FLASHDELAY_TIME )
	{
		m_dwFlashDelayTime  = 0;
	}

	if (m_dwFlashDelayTime == 0)
	{
		m_obj3DSimpleObj->SetARGB(fAlpha, 1.0f, 1.0f, 1.0f);
		m_obj3DSimpleObj->Draw2BG(nViewportBgX, nViewportBgY);
	}

	m_objEffectF.Process();
	m_objEffectF.Show(posMap.x, posMap.y, NULL);

	return bReturn;
}
