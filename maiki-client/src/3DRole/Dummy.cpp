#include "Dummy.h"
#include "3DGameMap.h"
#include "3DRoleData.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "AllMsg.h"
#include "GameMsg.h"

CDummy::CDummy()
{
	m_nCurrentDummyDir = 7;
	m_nDummyFrameIndex = 0;
	m_bDummyPlay = true;
	m_bLock = false;
	m_idDummyTemplate = ID_NONE;
	m_nCurrentDummyAction = _ACTION_STANDBY;
	for(int i = 0; i < _MAX_EQUIPMENT; i ++)
	{
		m_pEquipment[i] = NULL;
	}
	m_objDummy.SetLastDamage(1);
}

CDummy::~CDummy()
{
	this->ClearEquipment();
}

void CDummy::ShowDummy(CMyPos posScr, int nZoomPercent, int nRotateX, int nRotateY)
{

	CMyBitmap::ClearBuffer(true, false, 0);
	if(m_idDummyTemplate == ID_NONE)
		this->LockDummy();

	CMyPos posWorld;

	CMyBitmap::GetScreenWidth();
	CMyBitmap::GetScreenHeight();

	g_objGameMap.Screen2World(posScr.x, posScr.y, posWorld.x, posWorld.y);
	m_objDummy.SetWorldPos(posWorld);
	m_objDummy.SetZoomPercent(nZoomPercent);

	if (!m_objDummy.m_pIRoleView)
		return;
	int nRotate	= -45*m_objDummy.GetDir()-45;
	int nBgX, nBgY;
	g_objGameMap.World2Bg(posWorld.x, posWorld.y, nBgX, nBgY);

	float fScale = nZoomPercent*0.0069999998f;
	m_objDummy.m_pIRoleView->SetPos(nBgX, nBgY, 0, nRotate, fScale);
	m_objDummy.m_pIRoleView->SetVariable(_VAR_ROTATEX, nRotateX);
	m_objDummy.m_pIRoleView->SetVariable(_VAR_ROTATEY, nRotateY);
	CMyPos posView;
	g_objGameMap.GetViewPos(posView);

	int nViewportBgX, nViewportBgY;
	g_objGameMap.World2Bg(posView.x, posView.y, nViewportBgX, nViewportBgY);

	int nFrameInterval = RoleDataQuery()->GetActionTimeInterval(m_nCurrentDummyAction);
	int nFrameAmount = m_objDummy.m_pIRoleView->SetAction(m_nCurrentDummyAction, true, false, 0, 0, true);

	if(m_bDummyPlay && (::TimeGet() - m_dwDummyTimer >= (DWORD)nFrameInterval))
	{
		m_nDummyFrameIndex  ++;
		m_dwDummyTimer = ::TimeGet();
	}
	if(m_nDummyFrameIndex >= nFrameAmount)
		m_nDummyFrameIndex = 0;

	m_objDummy.m_pIRoleView->SetVariable(_VAR_FRAME, m_nDummyFrameIndex);
	m_objDummy.m_pIRoleView->SetLightOffset(CRole::s_nShadowType, 300, -300, -1000, 0.8f, 0.1f, 0.1f, 0.1f);
	DWORD dwARGB = g_objGameMap.GetARGB();
	unsigned char ucA = (unsigned char)(dwARGB >> 24);
	unsigned char ucR = (unsigned char)(dwARGB >> 16);
	unsigned char ucG = (unsigned char)(dwARGB >> 8);
	unsigned char ucB = (unsigned char)dwARGB;
	const double dByte = 1.0/255;
	const double dHalfByte = 1.0/510;
	if(m_objDummy.TestStatus(4))
		m_objDummy.m_pIRoleView->SetRGBA((float)(ucA*dHalfByte), (float)(ucR*dByte), (float)(ucG*dByte), (float)(ucB*dByte));
	else
		m_objDummy.m_pIRoleView->SetRGBA((float)(ucA*dByte), (float)(ucR*dByte), (float)(ucG*dByte), (float)(ucB*dByte));
	m_objDummy.m_pIRoleView->Draw(nViewportBgX, nViewportBgY);
}
#undef SAFE_DELETE
#define SAFE_DELETE(p) { if(p) delete p; p=NULL; }

void CDummy::ProcessDummy()
{
	if(!m_objDummy.m_pIRoleView)
		this->LockDummy();
	m_objDummy.Process(NULL);
}
BOOL CDummy::LockDummy(OBJID idPlayer, USHORT usHair, USHORT usHead)
{
	if(idPlayer == ID_NONE)
		idPlayer = g_objHero.GetID();

	CPlayer* pDummyTemplate = g_objPlayerSet.GetPlayer(idPlayer, true);
	if(!pDummyTemplate)
		pDummyTemplate = g_pViewPlayer;
	if(!pDummyTemplate)
		return false;
	m_idDummyTemplate = idPlayer;

	OBJID idTemplate = pDummyTemplate->GetID();
	if(!(idTemplate >= 1000000 && idTemplate <= 1999999999))
	{
		if(idTemplate < 2000000000 || idTemplate > 3999999999u)
			return false;
		if(g_objHero.GetPetRole(idTemplate))
			return false;
		OBJID idOwner = pDummyTemplate->GetPetOwnerId();
		m_idDummyTemplate = idOwner;
		pDummyTemplate = g_objPlayerSet.GetPlayer(idOwner, true);
		if(!pDummyTemplate)
			return false;
	}

	if(pDummyTemplate->GetRoleType() != _ROLE_HERO
		&& pDummyTemplate->GetRoleType() != _ROLE_PLAYER
		&& pDummyTemplate->GetRoleType() != _ROLE_MONSTER)

		return false;

	if(!m_objDummy.m_pIRoleView)
		m_objDummy.Create(pDummyTemplate->GetLook());
	else
		m_objDummy.SetLook(pDummyTemplate->GetLook());

	m_objDummy.SetArmor(pDummyTemplate->GetArmor());
	m_objDummy.SetHead(usHead ? usHead : pDummyTemplate->GetHead());
	m_objDummy.SetHair(usHair ? usHair : pDummyTemplate->GetHair());
	m_objDummy.SetProfession(pDummyTemplate->GetProfession());
	m_objDummy.SetArmet(pDummyTemplate->GetArmet());
	m_objDummy.SetRWeapon(pDummyTemplate->GetRWeapon());
	m_objDummy.SetLWeapon(pDummyTemplate->GetLWeapon());
	m_objDummy.SetNobilityRank(pDummyTemplate->GetNobilityRank(), false);
	m_objDummy.SetDir(7);
	m_objDummy.SetMate("");
	m_objDummy.SetSyndicateID(pDummyTemplate->GetSydicateID());
	m_objDummy.SetSyndicateRank(pDummyTemplate->GetSyndicateRank());
	m_objDummy.SetDataEBC(pDummyTemplate->GetDataEBC());
	if(pDummyTemplate->TestStatus(4))
		m_objDummy.ReplaceStatus(4);
	else
		m_objDummy.ClrStatus(4);
	strcpy(m_szName, pDummyTemplate->GetName());
	if(idPlayer != ID_NONE && idPlayer != g_objHero.GetID())
	{
		CMsgAction msg;
		if(msg.Create(g_objHero.GetID(), 0, 0, 0, actionQueryEquipment, m_idDummyTemplate))
		{
			msg.Send();
			this->ClearEquipment();
		}
		CMsgName Msgname;
		if(Msgname.Create(NAMEACT_QUERY_MATE, "", m_idDummyTemplate))
			Msgname.Send();
	}
	return true;
}
void	CDummy::ClearEquipment()
{
	for(int i = 0; i < _MAX_EQUIPMENT; i ++)
	{
		SAFE_DELETE(m_pEquipment[i]);
	}
}

BOOL	CDummy::SetEquipment(int nPosition, CItem* pItem)
{
	if(!pItem)
		return false;
	if(pItem->GetID() != m_idDummyTemplate)
	{
		return false;
	}
	MYASSERT(nPosition-1>=0 && nPosition-1<_MAX_EQUIPMENT);

	int nType = nPosition-1;
	if((unsigned)nType <= 11 && nType != 10)
		m_pEquipment[nType] = pItem;
	return true;
}
