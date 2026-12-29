#include "GameMsg.h"
#include "basefunc.h"
#include "Player.h"
#include "Hero.h"
#include "gamedataset.h"
#include "GamePlayerSet.h"
#include "../NdSound/NdSound.h"
#include "3DGameMap.h"
#include "3DRoleData.h"
#include "pet.h"
#include "GameDataSetProvisional.h"
#include "3DRoleDataEx.h"
#include "CharmRank.h"
#include "Magic.h"
#include "TerrainEffectManager.h"
#include "Instruct.h"
#include "RecordMap.h"
#include "CastleManager.h"
#include "SynPrompt.h"
#include "CorpsWar.h"
#include "SysTip.h"

static CRoleStatus StatusLow(__int64 i64Low)
{
	CRoleStatus status;
	status.i64Low = i64Low;
	return status;
}

BOOL	CPlayer::s_bShowName	=false;
HANDLE	CPlayer::s_hHeap		=NULL;
UINT	CPlayer::s_uNumAllocsInHeap	=0;

void * CPlayer::operator new(size_t size) throw()
{
	if (!s_hHeap)
	{
		s_hHeap	=::HeapCreate(0, 0, 0);
		if (!s_hHeap)
			return NULL;
	}
	void* p	=::HeapAlloc(s_hHeap, HEAP_ZERO_MEMORY, size);
	if (p)
	{
		s_uNumAllocsInHeap++;
	}
	return p;
}

void CPlayer::operator delete(void* p)
{
	if (!s_hHeap || s_uNumAllocsInHeap <= 0)
		return;

	if (::HeapFree(s_hHeap, 0, p))
	{
		s_uNumAllocsInHeap--;
	}

	if (s_uNumAllocsInHeap <= 0)
	{
		if (::HeapDestroy(s_hHeap))
			s_hHeap	=NULL;
	}
}

BOOL CPlayer::IsValidPt(void* p)
{
	if (!s_hHeap || !p)
		return false;

	if ((DWORD)p < 0x00010000 || (DWORD)p >= 0x7FFEFFFF)
		return false;

	if (::IsBadCodePtr((FARPROC)p))
		return false;

	BOOL bOk = ::HeapValidate(s_hHeap, 0, p);
	if(bOk == false)
		int kkk = 1;
	return bOk;
}

void CPlayer::ResetInfo()
{
	memset(&m_infoPlayer, 0L, offsetof(CPlayerInfo, dataLev));
	m_infoPlayer.dataLev.SetValue(0);
	m_infoPlayer.dataCurLife.SetValue(0);
	m_infoPlayer.dataCurMana.SetValue(0);
	m_infoPlayer.dataLife.SetValue(0);
	m_infoPlayer.dataMana.SetValue(0);
	m_infoPlayer.setCmd.clear();
	m_infoPlayer.setHonorTitle.clear();
	m_infoPlayer.setMedal.clear();
}

CPlayer::CPlayer()
{
	this->ResetInfo();
	m_nType = MAP_PLAYER;
	const DWORD MaxPhysicalForce = 100;
	m_infoPlayer.dwMaxPhysicalForce = MaxPhysicalForce;
	m_szCryOut = "";
	m_infoPlayer.dwKoAmount = 0;
	m_dwKoScale = 0;
	m_pFD = CFDword::CreateNew(::GetDate(), 256);
	m_szNpcTitle = "";
	m_dw1198 = 0;
	m_dw119C = 0;
	m_nAttackTimes = 0;
	m_ucData1414 = 0;
	m_pEffect11A4 = ::Game3DEffectCreate(NULL);
	m_pEffect11A8 = ::Game3DEffectCreate(NULL);
	m_pEffect13CC = ::Game3DEffectCreate(NULL);
	m_pEffect13D0 = ::Game3DEffectCreate(NULL);
	m_pEffect11AC = ::Game3DEffectCreate(NULL);
	m_pObj11B4 = NULL;
	this->ClearDataDD8();
	m_bMagicLock = 0;
	m_dwBA4 = 0;
	m_dwLastDamage = 0;
	m_pDataDF4 = ::CreateCharmRank();
	m_nData13D8 = ::RandGet(4, false) - 2;
	m_nData13DC = ::RandGet(4, false) - 2;
	m_dwNobilityRank = 0;
	m_dwData13E8 = 0;
	this->SetData13F4("");
	this->SetData1404("");
	m_dwDataE24[0] = 0; m_dwDataE24[1] = 0; m_dwDataE24[2] = 0; m_dwDataE24[3] = (DWORD)-1;
	m_dwDataE34[0] = (DWORD)-1; m_dwDataE34[2] = 0; m_dwDataE34[3] = 0;
	m_dwDataE34[1] = 0;
	m_dwData13E0 = 0;
}
CPlayer::~CPlayer()
{
	g_objGameMap.EndSoulOf(this->GetID());
	SAFE_DELETE(m_pFD);
	if(m_pEffect11A4){ m_pEffect11A4->Release(); } m_pEffect11A4 = NULL;
	if(m_pEffect11A8){ m_pEffect11A8->Release(); } m_pEffect11A8 = NULL;
	if(m_pEffect13CC){ m_pEffect13CC->Release(); } m_pEffect13CC = NULL;
	if(m_pEffect13D0){ m_pEffect13D0->Release(); } m_pEffect13D0 = NULL;
	if(m_pEffect11AC){ m_pEffect11AC->Release(); } m_pEffect11AC = NULL;
	this->DestroyMirror();
	if(m_pDataDF4)
		delete m_pDataDF4;
	m_pDataDF4 = NULL;
}

void CPlayer::ClearDataDD8()
{
	m_dataDD8.pRec = NULL;
	m_dataDD8.idLink = 0;
	m_dataDD8.usData = 0;
}
PlayerDataDD8* CPlayer::GetDataDD8()
{
	return &m_dataDD8;
}
static const struct { DWORD dwData; OBJID idStr; } s_setDataDD8Title[4] =
{
	{100, 128100},
	{50, 128101},
	{10, 128104},
	{0, 128105},
};
const char* CPlayer::GetDataDD8Title()
{
	int i;
	for(i = 0; i < 4; i++)
	{
		if(s_setDataDD8Title[i].dwData == this->GetDataDD8()->usData)
			return GameDataSetQuery()->GetStr(s_setDataDD8Title[i].idStr);
	}
	for(i = 0; i < 4; i++)
	{
		if(s_setDataDD8Title[i].dwData == 0)
			return GameDataSetQuery()->GetStr(s_setDataDD8Title[i].idStr);
	}
	return NULL;
}
void CPlayer::SetDataDD8(OBJID idLink, USHORT usData)
{
	if(this->GetID() == g_objHero.GetID())
	{
		if(m_dataDD8.idLink != 0)
		{
			if(idLink == 0)
			{
				PlayerLinkRec* pRec = g_objHero.GetRecord149C(m_dataDD8.idLink, 0);
				if(pRec)
					pRec->usStatus = 4;
				m_dataDD8.pRec = NULL;
				::PostCmd(CMD_NORMAL + 624, 0);
			}
			else
			{
				m_dataDD8.pRec = NULL;
			}
		}
		else if(idLink != 0)
		{
			PlayerLinkRec* pRec = g_objHero.GetRecord149C(idLink, 0);
			m_dataDD8.pRec = pRec;
			if(pRec)
				pRec->usStatus = 1;
		}
		else
		{
			m_dataDD8.pRec = NULL;
		}
	}
	m_dataDD8.idLink = idLink;
	m_dataDD8.usData = usData;
	if(idLink == 0)
	{
		m_dataDD8.pRec = NULL;
		return;
	}
	if(g_objHero.GetDataDD8()->idLink == 0)
		return;
	if(g_objHero.GetDataDD8()->pRec == NULL)
		return;
	if(g_objHero.GetDataDD8()->idLink == m_dataDD8.idLink)
	{
		g_objHero.GetDataDD8()->pRec->usStatus = 1;
		return;
	}
	for(int i = 0; i < 5; i++)
	{
		if(g_objHero.GetDataDD8()->pRec->setId18[i] == m_dataDD8.idLink)
		{
			g_objHero.GetDataDD8()->pRec->usStatus = 2;
			return;
		}
		if(g_objHero.GetDataDD8()->pRec->setId2C[i] == m_dataDD8.idLink)
		{
			g_objHero.GetDataDD8()->pRec->usStatus = 3;
			return;
		}
	}
}
void CPlayer::ShowDataDD8(int nMinX)
{
	if(!(this->GetID() >= PLAYER_ID_FIRST && this->GetID() <= PLAYER_ID_LAST))
		return;
	if(this->GetDataDD8()->idLink == 0)
		return;
	PlayerLinkRec* pRec = g_objHero.GetRecord149C(this->GetDataDD8()->idLink, this->GetID());
	this->GetDataDD8()->pRec = pRec;
	if(this->GetDataDD8()->pRec == NULL)
		return;
	int nFontSize = CMyBitmap::GetFontSize();
	int nHalfFont = nFontSize/2;
	g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);
	int nLen = strlen(this->GetDataDD8()->pRec->szName);
	if(nLen <= 0)
		return;
	DWORD dwColor;
	switch(this->GetDataDD8()->pRec->usStatus)
	{
	case 1:
	case 3:
		dwColor = 0xFFFF00;
		break;
	case 2:
		dwColor = 0xFF0000;
		break;
	default:
		dwColor = 0xFFFFFF;
		break;
	}
	int nNameShowOffset = this->GetNameOffset()*this->GetZoomPercent()/100;
	CCommand* pCommand = this->GetCommand();
	if (pCommand
		&& pCommand->nData == _ACTION_SITDOWN
		&& pCommand->iType == _COMMAND_EMOTION
		&& pCommand->iStatus == _CMDSTATUS_CONTINUE)
	{
		nNameShowOffset = this->GetNameOffset()*this->GetZoomPercent()/200;
	}
	CMyPos posShow;
	posShow.x = m_Info.posScr.x;
	if(this->GetID() != g_objHero.GetID() && !g_objHero.GetTeamMemberInfoByID(this->GetID()))
		posShow.y = m_Info.posScr.y - nFontSize*3 - 2*m_Info.nFlyOffset - nNameShowOffset - this->GetOffsetY();
	else
		posShow.y = m_Info.posScr.y - 2*(m_Info.nFlyOffset + 2*nFontSize + 4) - nNameShowOffset - this->GetOffsetY();
	g_objGameMap.MapScaleShowPos(posShow.x, posShow.y);
	posShow.x -= nLen*nHalfFont/2;
	if(posShow.x < nMinX)
		posShow.x = nMinX;
	CMyPos posShadow;
	posShadow.x = posShow.x+1;
	posShadow.y = posShow.y+1;
	g_objGameMap.m_InfoViewManager.AddStringView(this->GetDataDD8()->pRec->szName, posShadow, 0);
	g_objGameMap.m_InfoViewManager.AddStringView(this->GetDataDD8()->pRec->szName, posShow, dwColor);
	const char* pszTitle = this->GetDataDD8Title();
	if(strlen(pszTitle) == 0)
		return;
	if(this->GetDataDD8()->usData < 100)
		return;
	posShow.x += strlen(this->GetDataDD8()->pRec->szName)*nHalfFont;
	posShadow.x = posShow.x+1;
	posShadow.y = posShow.y+1;
	g_objGameMap.m_InfoViewManager.AddStringView((char*)this->GetDataDD8Title(), posShadow, 0);
	g_objGameMap.m_InfoViewManager.AddStringView((char*)this->GetDataDD8Title(), posShow, 0x6699FF);
}

static BOOL IsHiddenByStateFlag(CPlayer* pPlayer, CStateFlag* pStateFlag, BOOL bMapFlag = false)
{
	return pStateFlag->CheckState()
		&& (!bMapFlag || g_objGameMap.GetShowMapObjInfoFlag() == 0)
		&& pPlayer->GetID() != g_objHero.GetID()
		&& !pPlayer->IsMyPet()
		&& !pPlayer->IsNpc()
		&& !pPlayer->TestDataDC(2) && !pPlayer->TestDataDC(1) && !pPlayer->TestDataDC(4) && !pPlayer->TestDataDC(8) && !pPlayer->TestDataDC(0x20);
}
void CPlayer::Show(void* pInfo)
{
	CStateFlag* pStateFlag = g_objHero.QueryStateFlag();
	BOOL bShow;
	if (!g_objHero.QueryInstruct()->TestFlag(4) && !g_objHero.QueryInstruct()->TestFlag(8))
	{
		bShow = !IsHiddenByStateFlag(this, pStateFlag);
	}
	else if (this->GetID() == g_objHero.GetID() || this->IsMyPet() || this->IsNpc())
	{
		bShow = TRUE;
	}
	else if (this->IsPlayer() && g_objHero.QueryInstruct()->TestFlag(4) && g_objHero.QueryInstruct()->TestPlayer(this, 0))
	{
		bShow = TRUE;
	}
	else
	{
		bShow = this->IsPlayer() && g_objHero.QueryInstruct()->TestFlag(8) && g_objHero.QueryInstruct()->TestPlayer(this, 1);
	}
	if (bShow)
		CRole::Show();
	if (this->GetID() != g_objHero.GetID() && g_objHero.GetTeamMemberAmount() > 0
			&& g_objHero.GetTeamMemberInfoByID(this->GetID()))
		this->ShowLife();
	if (m_dw11A0 && m_dw11A0 < ::TimeGet())
	{
		m_dw11A0 = 0;
		m_objEffect.DeleteByName("TeamForbid");
	}
	if (this->IsMouseFocus())
	{
		if (!IsHiddenByStateFlag(this, pStateFlag, true))
			this->ShowInfo();
	}
	else
	{
		if (this->GetRoleType() == _ROLE_BOOTH_FLAG_NPC || this->GetRoleType() == 33
			|| CPlayer::s_bShowName || g_objGameMap.GetShowMapObjInfoFlag())
		{
			if((this->GetID() >= MONSTERID_FIRST  && this->GetID() <= MONSTERID_LAST)
				&& (this->TestStatus(USERSTATUS_DISAPPEARING) || this->TestStatus(USERSTATUS_DIE)))
			{
			}
			else
			{
				if (this->GetID() == g_objHero.GetID())
					this->ShowLife();
				if (!(this->GetID() >= 4000000002u && this->GetID() <= 4000079999u) || CastleManagerQuery()->GetData264())
				{
					this->ShowName(-255);
					this->ShowSyndicate(-255);
				}
			}
		}
	}
	if(this->IsPet())
	{
		PetRankInfo* pRank = ((CPet*)this)->GetRankInfo();
		if(pRank && pRank->usShow)
		{
			DynaRankInfo* pInfo = RoleDataQuery()->GetDynaRankInfo((pRank->usType+300)*1000+pRank->usLevel, 4);
			if(pInfo && pInfo->setStr.size() >= 6
				&& pInfo->setStr[5] != "null" && !m_objEffect.TestEffect(pInfo->setStr[5].c_str()))
				m_objEffect.Add(pInfo->setStr[5].c_str());
		}
	}
	CMyPos posNum;
	posNum.x = m_Info.posScr.x;
	posNum.y = m_Info.posScr.y-100;
	m_objZoomNum.Show(posNum);
}
void CPlayer::ShowLife()
{
	CMySize sizeFont;
	sizeFont.iHeight	=CMyBitmap::GetFontSize();
	sizeFont.iWidth		=sizeFont.iHeight/2;
	if(this->GetRoleType() == _ROLE_SYNFLAG_NPC &&
		this->GetData(CPlayer::_PLAYER_LIFE)>0 && this->GetMaxLife()>0)
	{
		DWORD dwBloodColor;
		DWORD dwMaxLife = this->GetMaxLife();
		DWORD dwLife = this->GetData(CPlayer::_PLAYER_LIFE);
		this->GetMaxLife();
		if(dwLife > dwMaxLife)
			dwBloodColor = _COLOR_GREEN;
		else if((DWORD)((int)dwMaxLife/2) < dwLife)
			dwBloodColor = _COLOR_YELLOW;
		else
			dwBloodColor = _COLOR_RED;
		int nBarAmount;
		if((int)dwMaxLife % 10000000 == 0)
			nBarAmount = (int)dwMaxLife/10000000;
		else
			nBarAmount = (int)dwMaxLife/10000000 + 1;
		int nBarWidth = 50, nBarHeight = 4;
		int nNameShowOffset = this->GetNameOffset()*this->GetZoomPercent()/100;
		int nShowX	=m_Info.posScr.x-nBarWidth/2;
		int nShowY	=m_Info.posScr.y-2*m_Info.nFlyOffset-sizeFont.iHeight*3-nNameShowOffset;
		for(int i = 0; i < nBarAmount; i ++)
		{
			CMyPos posBegin, posEnd;
			posBegin.x = nShowX;
			posBegin.y = nShowY-nBarHeight*i*2;
			posEnd.x   = nShowX+nBarWidth;
			posEnd.y   = posBegin.y+nBarHeight;
			g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
			g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
			CMyBitmap::ShowBlock(posBegin.x, posBegin.y, posEnd.x, posEnd.y, 0x55000000+_COLOR_GRAY);
			const DWORD dwCurrentMaxLife = 10000000;
			DWORD dwCurrentLife;
			if(dwLife > dwCurrentMaxLife*i)
			{
				dwCurrentLife = dwLife - dwCurrentMaxLife*i;
				if(dwCurrentLife > dwCurrentMaxLife)
					dwCurrentLife = dwCurrentMaxLife;
			}
			else
				dwCurrentLife = 0;
			int nLifeBarLen = 0;
			if(dwCurrentLife)
				nLifeBarLen = nBarWidth*dwCurrentLife/dwCurrentMaxLife;
			posBegin.x = nShowX;
			posBegin.y = nShowY-nBarHeight*i*2;
			posEnd.x   = nShowX+nLifeBarLen;
			posEnd.y   = posBegin.y+nBarHeight;
			g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
			g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
			CMyBitmap::ShowBlock(posBegin.x, posBegin.y, posEnd.x, posEnd.y, 0xff000000+dwBloodColor);
		}
	}
	else if(this->IsMyPet() && this->GetData(CPlayer::_PLAYER_LIFE) >0 && this->GetMaxLife()>0)
	{
		g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);
		int nBarWidth = 50, nBarHeight = 6;
		int nNameShowOffset = this->GetNameOffset()*this->GetZoomPercent()/100;
		int nShowX	=m_Info.posScr.x-nBarWidth/2;
		int nShowY	=m_Info.posScr.y-sizeFont.iHeight*3-2*m_Info.nFlyOffset-nNameShowOffset-this->GetOffsetY();
		CMyPos posBegin, posEnd;
		posBegin.x = nShowX;
		posBegin.y = nShowY;
		posEnd.x   = nShowX+nBarWidth;
		posEnd.y   = nShowY-nBarHeight;
		g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
		g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
		CMyBitmap::ShowBlock(posBegin.x-1, posBegin.y-1, posEnd.x+1, posEnd.y+1, 0x77000000+_COLOR_GRAY);
		CMyBitmap::ShowRect(posBegin.x-1, posBegin.y-1, posEnd.x, posEnd.y, 0x77000000+_COLOR_RED);
		int nLifeBarLen = nBarWidth*this->GetData(CPlayer::_PLAYER_LIFE)/this->GetMaxLife();
		posBegin.x = nShowX;
		posBegin.y = nShowY;
		posEnd.x   = nShowX+nLifeBarLen;
		posEnd.y   = nShowY-nBarHeight;
		g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
		g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
		CMyBitmap::ShowBlock(posBegin.x, posBegin.y, posEnd.x, posEnd.y, 0xffffff00);
	}
	else if (g_objHero.GetID() == this->GetID()
		&& this->GetData(CPlayer::_PLAYER_LIFE) >0 && this->GetMaxLife()>0)
	{
		g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);
		int nBarWidth = 50, nBarHeight = 6;
		int nNameShowOffset = this->GetNameOffset()*this->GetZoomPercent()/100;
		CCommand* pCommand = this->GetCommand();
		if (pCommand
			&& pCommand->nData == _ACTION_SITDOWN
			&& pCommand->iType == _COMMAND_EMOTION
			&& pCommand->iStatus == _CMDSTATUS_CONTINUE)
		{
			nNameShowOffset = this->GetNameOffset()*this->GetZoomPercent()/200;
		}
		int nShowX	=m_Info.posScr.x-nBarWidth/2;
		int nShowY	=m_Info.posScr.y-sizeFont.iHeight*3-2*m_Info.nFlyOffset-nNameShowOffset-this->GetOffsetY();
		CMyPos posBegin, posEnd;
		posBegin.x = nShowX;
		posBegin.y = nShowY;
		posEnd.x   = nShowX+nBarWidth;
		posEnd.y   = nShowY+nBarHeight;
		g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
		g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
		CMyBitmap::ShowBlock(posBegin.x-1, posBegin.y-1, posEnd.x+1, posEnd.y+1, 0x77000000+_COLOR_GRAY);
		CMyBitmap::ShowRect(posBegin.x-1, posBegin.y-1, posEnd.x, posEnd.y, 0x77000000+_COLOR_RED);
		int nLifeBarLen = nBarWidth*this->GetData(CPlayer::_PLAYER_LIFE)/this->GetMaxLife();
		posBegin.x = nShowX;
		posBegin.y = nShowY;
		posEnd.x   = nShowX+nLifeBarLen;
		posEnd.y   = nShowY+nBarHeight;
		g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
		g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
		CMyBitmap::ShowBlock(posBegin.x, posBegin.y, posEnd.x, posEnd.y, 0xffffff00);
	}
	else if (g_objHero.GetID() != this->GetID()
		&& g_objHero.GetTeamMemberInfoByID(this->GetID())!=NULL)
	{
		TeamMemberInfo* pTeamMemberInfo = g_objHero.GetTeamMemberInfoByID(this->GetID());
		if (pTeamMemberInfo == NULL)
			return;
		else if (pTeamMemberInfo->dwMaxHp >0)
		{
			g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);
			int nBarWidth = 50, nBarHeight = 6;
			int nNameShowOffset = this->GetNameOffset()*this->GetZoomPercent()/100;
			CCommand* pCommand = this->GetCommand();
			if (pCommand
				&& pCommand->nData == _ACTION_SITDOWN
				&& pCommand->iType == _COMMAND_EMOTION
				&& pCommand->iStatus == _CMDSTATUS_CONTINUE)
			{
				nNameShowOffset = this->GetNameOffset()*this->GetZoomPercent()/200;
			}
			int nShowX	=m_Info.posScr.x-nBarWidth/2;
			int nShowY	=m_Info.posScr.y-sizeFont.iHeight*3-2*m_Info.nFlyOffset-nNameShowOffset-this->GetOffsetY();
			CMyPos posBegin, posEnd;
			posBegin.x = nShowX;
			posBegin.y = nShowY;
			posEnd.x   = nShowX+nBarWidth;
			posEnd.y   = nShowY+nBarHeight;
			g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
			g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
			CMyBitmap::ShowBlock(posBegin.x-1, posBegin.y-1, posEnd.x+1, posEnd.y+1, 0x77000000+_COLOR_GRAY);
			CMyBitmap::ShowRect(posBegin.x-1, posBegin.y-1, posEnd.x, posEnd.y, 0x77000000+_COLOR_RED);
			int nLifeBarLen = nBarWidth*pTeamMemberInfo->dwHp/pTeamMemberInfo->dwMaxHp;
			posBegin.x = nShowX;
			posBegin.y = nShowY;
			posEnd.x   = nShowX+nLifeBarLen;
			posEnd.y   = nShowY+nBarHeight;
			g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
			g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
			CMyBitmap::ShowBlock(posBegin.x, posBegin.y, posEnd.x, posEnd.y, 0xffffff00);
		}
	}
	else if (this->IsNpc() &&
			this->GetData(CPlayer::_PLAYER_LIFE)>0 && this->GetMaxLife()>0)
	{
		int nBarWidth = 50, nBarHeight = 4;
		int nNameShowOffset = this->GetNameOffset()*this->GetZoomPercent()/100;
		int nShowX	=m_Info.posScr.x-nBarWidth/2;
		int nShowY	=m_Info.posScr.y-(2*m_Info.nFlyOffset+10)-nNameShowOffset;
		CMyPos posBegin, posEnd;
		posBegin.x = nShowX;
		posBegin.y = nShowY;
		posEnd.x   = nShowX+nBarWidth;
		posEnd.y   = nShowY+nBarHeight;
		g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
		g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
		CMyBitmap::ShowBlock(posBegin.x, posBegin.y, posEnd.x, posEnd.y, 0x55000000+_COLOR_GRAY);
		DWORD dwLife = this->GetData(CPlayer::_PLAYER_LIFE);
		int nLifeBarLen = (int)((__int64)dwLife*nBarWidth/(__int64)this->GetMaxLife());
		posBegin.x = nShowX;
		posBegin.y = nShowY;
		posEnd.x   = nShowX+nLifeBarLen;
		posEnd.y   = nShowY+nBarHeight;
		g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
		g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
		CMyBitmap::ShowBlock(posBegin.x, posBegin.y, posEnd.x, posEnd.y, 0xffB80303);
	}
}

void CPlayer::ShowName(int nMinX)
{
	if(this->GetRoleType() == _ROLE_STONE_MINE)
		return;
	if(this->GetID() != g_objHero.GetID() && !g_objHero.GetTeamMemberInfoByID(this->GetID()))
		this->ShowLife();
	CMySize sizeFont;
	sizeFont.iHeight	=CMyBitmap::GetFontSize();
	sizeFont.iWidth		=sizeFont.iHeight/2;
	g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);
	const char* pszString	=this->GetName();
	char szNameId[256] = "";
	if (g_objHero.QueryInstruct()->GetData74())
	{
		sprintf(szNameId, "%s[%u]", pszString, this->GetID());
		pszString = szNameId;
	}
	int iInfoLen	=strlen(pszString);
	if (iInfoLen <= 0)
		return;
	static DWORD dwNameFlashTimer = ::TimeGet();
	DWORD dwColor = _COLOR_WHITE;
	if (this->IsNpc())
	{
		dwColor = g_objHero.GetMonsterNameColor(this->GetLev());
	}
	else
	{
		if (this->TestStatus(USERSTATUS_RED))
			dwColor = _COLOR_RED;
		if(this->TestStatus(USERSTATUS_DARKRED))
			dwColor = _COLOR_BLACK;
		if(this->TestStatus(USERSTATUS_CRIME))
		{
			int nFrame = (::TimeGet() - dwNameFlashTimer)/200;
			if(nFrame > nFrame/2*2)
				dwColor = _COLOR_BLUE;
			else
				dwColor = _COLOR_WHITE;
		}
	}
	int nNameShowOffset = this->GetNameOffset()*this->GetZoomPercent()/100;
	CCommand* pCommand = this->GetCommand();
	if (pCommand
		&& pCommand->nData == _ACTION_SITDOWN
		&& pCommand->iType == _COMMAND_EMOTION
		&& pCommand->iStatus == _CMDSTATUS_CONTINUE)
	{
		nNameShowOffset = this->GetNameOffset()*this->GetZoomPercent()/200;
	}
	int nShowX	=m_Info.posScr.x+m_nData13D8;
	int nShowY	=m_nData13DC-2*(m_Info.nFlyOffset+sizeFont.iHeight)-nNameShowOffset+m_Info.posScr.y-this->GetOffsetY();
	if (this->GetID() == g_objHero.GetID())
		nShowY	=m_Info.posScr.y-2*(m_Info.nFlyOffset+sizeFont.iHeight)-nNameShowOffset-this->GetOffsetY();
	if(this->GetRoleType() == _ROLE_BOOTH_NPC || this->GetRoleType() == 0x22)
	{
		char szTemp[256];
		const OBJID idStr = 100124;
		sprintf(szTemp, "%s%s", pszString, GameDataSetQuery()->GetStr(idStr));
		g_objGameMap.MapScaleShowPos(nShowX, nShowY);
		nShowX -= iInfoLen*sizeFont.iWidth/2;
		DWORD dwBkColor = 0;
		if (((dwColor&0x00ff0000)>>16) < 0x20
				&& ((dwColor&0x00ff00)>>8) < 0x20
				&& (dwColor&0x00ff) < 0x20)
			dwBkColor = 0xaaaaaa;
		CMyPos posShow;
		posShow.x = nShowX+1;
		posShow.y = nShowY+1;
		g_objGameMap.m_InfoViewManager.AddStringView(szTemp, posShow, dwBkColor);
		posShow.x = nShowX;
		posShow.y = nShowY;
		g_objGameMap.m_InfoViewManager.AddStringView(szTemp, posShow, dwColor);
		return;
	}
	int nScrX = nShowX, nScrY = nShowY;
	int nShiftX = 0;
	g_objGameMap.MapScaleShowPos(nShowX, nShowY);
	DWORD dwBkColor = 0;
	if (((dwColor&0x00ff0000)>>16) < 0x20
			&& ((dwColor&0x00ff00)>>8) < 0x20
			&& (dwColor&0x00ff) < 0x20)
		dwBkColor = 0xaaaaaa;
	int nCenterX = nShowX;
	int nHalfLen = iInfoLen*sizeFont.iWidth/2;
	nShowX -= nHalfLen;
	if(nShowX < nMinX)
	{
		nShiftX = nMinX-nShowX;
		nShowX = nMinX;
	}
	CMyPos posShow;
	if(this->GetID() >= PLAYER_ID_FIRST && this->GetID() <= PLAYER_ID_LAST)
	{
		posShow.x = nShowX+1;
		posShow.y = nShowY+1;
		g_objGameMap.m_InfoViewManager.AddStringView((char*)pszString, posShow, dwBkColor);
		posShow.x = nShowX;
		posShow.y = nShowY;
		g_objGameMap.m_InfoViewManager.AddStringView((char*)pszString, posShow, dwColor);
		if(this->GetID() == g_objHero.GetID())
		{
			CSysTip* pTip = g_objHero.QuerySysTip();
			if(pTip && pTip->IsShow())
			{
				if(pTip->IsNewText())
					pTip->SetBeginTime(::TimeGet());
				int nTipX = nShowX+12;
				int nTipY = nShowY-45;
				g_objGameMap.MapScaleShowPos(nTipX, nTipY);
				pTip->ShowAni(nTipX, nTipY, 0);
			}
		}
		char szInfo[256] = "";
		if(this->GetSynRankName())
			sprintf(szInfo, "%s %s", this->GetSyndicate(), this->GetSynRankName());
		else
			sprintf(szInfo, "%s", this->GetSyndicate());
		int nChars = strlen(pszString) > strlen(szInfo) ? strlen(pszString) : strlen(szInfo);
		if(m_pDataDF4 && m_pDataDF4->IsInRank())
		{
			DynaRankInfo* pInfo = RoleDataQuery()->GetDynaRankInfo(m_pDataDF4->GetDynaRank(), 5);
			if(pInfo && m_pEffect13CC)
			{
				char szTitle[64] = "";
				if(pInfo->setStr[5].size() > 10)
					strcpy(szTitle, pInfo->setStr[5].c_str()+10);
				else
					strcpy(szTitle, pInfo->setStr[5].c_str());
				IAni* pAni = GameDataSetQuery()->GetDataAni("ani//control.ani", szTitle, 2, 30000);
				if(pAni)
				{
					int nNobility = (int)this->GetNobilityRank() > 0 ? 36 : 0;
					int nAniX = nChars*sizeFont.iWidth*128/2/g_objGameMap.GetScale()+nNobility+m_Info.posScr.x;
					int nAniY = m_Info.posScr.y-sizeFont.iHeight*3-(2*m_Info.nFlyOffset+4)-nNameShowOffset-this->GetOffsetY();
					g_objGameMap.MapScaleShowPos(nAniX, nAniY);
					nAniX += nShiftX;
					pAni->Show((::TimeGet()/200) % (DWORD)pAni->GetFrameAmount(), nAniX, nAniY, 0, 0);
				}
			}
		}
		if((int)this->GetNobilityRank() > 0)
		{
			const ChawDetailInfo* pChaw = RoleDataQueryEx()->GetChawDetail(this->GetNobilityRank());
			if(pChaw)
			{
				int nEffectX = nChars*sizeFont.iWidth*128/2/g_objGameMap.GetScale()+nShiftX+nScrX;
				if(!m_pEffect13D0->TestEffect(pChaw->strText[6].c_str()))
				{
					m_pEffect13D0->Clear();
					m_pEffect13D0->Add(pChaw->strText[6].c_str(), true);
				}
				CMyPos posWorld, posBg;
				g_objGameMap.Screen2World(nEffectX, nScrY, posWorld.x, posWorld.y);
				g_objGameMap.World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
				m_pEffect13D0->Process();
				m_pEffect13D0->Show(posBg, -1);
			}
		}
		if(m_ucData1414)
		{
			if(!m_pEffect11AC->TestEffect("yyzdnimbus"))
			{
				m_pEffect11AC->Clear();
				m_pEffect11AC->Add("yyzdnimbus", true);
			}
			CMyPos posWorld, posBg;
			g_objGameMap.Screen2World(nScrX, nScrY, posWorld.x, posWorld.y);
			g_objGameMap.World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
			m_pEffect11AC->Process();
			m_pEffect11AC->Show(posBg, -1);
		}
		if(this->IsMouseFocus() && this->TestStatus(USERSTATUS_TEAMLEADER))
		{
			char szAmount[16];
			sprintf(szAmount, "%d/%d", (int)(UCHAR)m_byB8C[2], 5);
			posShow.x = nShowX+21;
			posShow.y = nShowY-40;
			g_objGameMap.m_InfoViewManager.AddStringView(szAmount, posShow, dwColor);
		}
		return;
	}
	if(this->IsPet())
	{
		CPet* pPet = (CPet*)this;
		int nPetScrX = nScrX;
		int nPetScrY = nScrY;
		DWORD dwStar = pPet->GetStarAmount();
		if(dwStar > 0)
		{
			char szStar[256];
			sprintf(szStar, GameDataSetQuery()->GetStr(110016), dwStar);
			int nStarX = nCenterX-((strlen(szStar)*sizeFont.iWidth)>>1);
			posShow.x = nStarX+1;
			posShow.y = nShowY-3;
			g_objGameMap.m_InfoViewManager.AddStringView(szStar, posShow, dwBkColor);
			posShow.x = nStarX;
			posShow.y = nShowY-4;
			g_objGameMap.m_InfoViewManager.AddStringView(szStar, posShow, dwColor);
			int nEffectX = (int)((((DWORD)(strlen(szStar)*sizeFont.iWidth) << 7) >> 1) / (DWORD)g_objGameMap.GetScale()) + nScrX;
			int nEffectY = nPetScrY-4;
			char szEffect[64] = "PetStar";
			if(dwStar >= 60)		sprintf(szEffect, "eudstar%d", 60);
			else if(dwStar >= 50)	sprintf(szEffect, "eudstar%d", 50);
			else if(dwStar >= 40)	sprintf(szEffect, "eudstar%d", 40);
			else if(dwStar >= 30)	sprintf(szEffect, "PetStar%d", 6);
			else if(dwStar >= 26)	sprintf(szEffect, "PetStar%d", 5);
			else if(dwStar >= 21)	sprintf(szEffect, "PetStar%d", 4);
			else if(dwStar >= 16)	sprintf(szEffect, "PetStar%d", 3);
			else if(dwStar >= 11)	sprintf(szEffect, "PetStar%d", 2);
			else if(dwStar >= 6)	sprintf(szEffect, "PetStar%d", 1);
			if(!m_pEffect11A4->TestEffect(szEffect))
				m_pEffect11A4->Add(szEffect, true);
			CMyPos posWorld, posBg;
			g_objGameMap.Screen2World(nEffectX, nEffectY, posWorld.x, posWorld.y);
			g_objGameMap.World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
			m_pEffect11A4->Process();
			m_pEffect11A4->Show(posBg, -1);
			nShowY += CMyBitmap::GetFontSize()+1;
			nPetScrY = CMyBitmap::GetFontSize()+nScrY+1;
		}
		PetRankInfo* pRank = pPet->GetRankInfo();
		if(pRank && pRank->usShow)
		{
			DynaRankInfo* pInfo = RoleDataQuery()->GetDynaRankInfo((pRank->usType+300)*1000+pRank->usLevel, 4);
			if(pInfo)
			{
				int nRankX = nPetScrX+1-nHalfLen;
				int nRankY = nPetScrY-3;
				if(pInfo->setStr[4] != "null" && !m_pEffect11A8->TestEffect(pInfo->setStr[4].c_str()))
					m_pEffect11A8->Add(pInfo->setStr[4].c_str(), true);
				CMyPos posWorld, posBg;
				g_objGameMap.Screen2World(nRankX, nRankY, posWorld.x, posWorld.y);
				g_objGameMap.World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
				m_pEffect11A8->Process();
				m_pEffect11A8->Show(posBg, -1);
			}
		}
	}
	else if(this->IsMouseFocus() && this->IsMonster() && !this->IsGuard())
	{
		const CMonsterInfo* pInfo = RoleDataQuery()->GetMonsterInfoByType(m_Info.idMonsterType);
		if(pInfo)
		{
			int nHeroBonus = g_objHero.GetLevelBonus();
			int nDelta = (int)pInfo->dwReserved[0]-nHeroBonus;
			char szStar[256];
			char szLevel[255] = "";
			DWORD dwLevelColor = 0xffffffff;
			char szRate[256];
			char szExp[255] = "";
			if((int)pInfo->dwReserved[0] > 0)
			{
				sprintf(szStar, GameDataSetQuery()->GetStr(141210), pInfo->dwReserved[0]);
				if(nDelta > 0)
				{
					dwLevelColor = 0;
					int nDamage = (nDelta <= 10) ? 11-nDelta : 1;
					sprintf(szExp, GameDataSetQuery()->GetStr(141211), nDamage);
					strcat(szLevel, szStar);
					strcat(szLevel, szExp);
				}
				else if(nDelta == 0)
				{
					strcpy(szLevel, szStar);
				}
				else
				{
					int nExp = (int)pInfo->dwReserved[3]*nDelta/(-100);
					sprintf(szRate, GameDataSetQuery()->GetStr(141212), nExp);
					strcat(szLevel, szStar);
					strcat(szLevel, szRate);
				}
			}
			else
			{
				if(g_objHero.m_dwData54A0 == 0 || g_objHero.m_dwData549C != pInfo->idType)
					goto ShowNameText;
				sprintf(szStar, GameDataSetQuery()->GetStr(141210), 0);
				if(nHeroBonus > 0)
					sprintf(szExp, GameDataSetQuery()->GetStr(141212), g_objHero.m_dwData54A8*nHeroBonus/100);
				strcat(szLevel, szStar);
				strcat(szLevel, szExp);
			}
			int nEffectX = nScrX-nHalfLen-15;
			int nEffectY = nScrY-19;
			if(!m_pEffect11A4->TestEffect("battlelevstar"))
				m_pEffect11A4->Add("battlelevstar", true);
			CMyPos posWorld, posBg;
			g_objGameMap.Screen2World(nEffectX, nEffectY, posWorld.x, posWorld.y);
			g_objGameMap.World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
			m_pEffect11A4->Process();
			m_pEffect11A4->Show(posBg, -1);
			int nLevelY = nShowY-19;
			if(dwLevelColor)
			{
				posShow.x = nShowX+1;
				posShow.y = ++nLevelY;
				g_objGameMap.m_InfoViewManager.AddStringView(szLevel, posShow, dwBkColor);
			}
			posShow.x = nShowX;
			posShow.y = --nLevelY;
			g_objGameMap.m_InfoViewManager.AddStringView(szLevel, posShow, dwLevelColor);
		}
	}
ShowNameText:
	posShow.x = nShowX+1;
	posShow.y = nShowY-3;
	g_objGameMap.m_InfoViewManager.AddStringView((char*)pszString, posShow, dwBkColor);
	posShow.x = nShowX;
	posShow.y = nShowY-4;
	g_objGameMap.m_InfoViewManager.AddStringView((char*)pszString, posShow, dwColor);
	if(this->GetRoleType() == 0x2F || this->GetRoleType() == 0x30)
	{
		posShow.y -= 18;
		g_objGameMap.m_InfoViewManager.AddStringView((char*)this->GetData1404(), posShow, dwColor);
		if(strlen(this->GetData13F4()) != 0)
		{
			posShow.y -= 18;
			g_objGameMap.m_InfoViewManager.AddStringView((char*)this->GetData13F4(), posShow, dwColor);
		}
	}
	if(this->GetRoleType() == _ROLE_BOOTH_FLAG_NPC || this->GetRoleType() == 33)
	{
		int nStep = strtol(GameDataSetQuery()->GetStr(127267), NULL, 16);
		if(!nStep)
			nStep = 18;
		IAni* pDigits = GameDataSetQuery()->GetDataAni("ani//control.ani", "BoothNum", 2, 30000);
		if(!pDigits)
			return;
		char szNum[64] = "";
		sprintf(szNum, "%u", this->GetData13E8());
		int nNumX = atoi(GameDataSetQuery()->GetStr(127257));
		int nNumY = atoi(GameDataSetQuery()->GetStr(127258));
		IAni* pBg = GameDataSetQuery()->GetDataAni("ani/Control.Ani", "BoothNumBG", 2, 30000);
		if(pBg)
		{
			int nBgX = nNumX+nScrX-5;
			int nBgY = nScrY+nNumY+12;
			g_objGameMap.MapScaleShowPos(nBgX, nBgY);
			pBg->Show(0, nBgX, nBgY, 0, 0);
		}
		nNumX += nScrX;
		for(DWORD i = 0; i < strlen(szNum); i++)
		{
			char szDigit[2];
			szDigit[0] = szNum[i];
			szDigit[1] = 0;
			int nFrame = atoi(szDigit) % pDigits->GetFrameAmount();
			int nDigitX = nNumX;
			int nDigitY = nScrY+nNumY;
			g_objGameMap.MapScaleShowPos(nDigitX, nDigitY);
			pDigits->Show(nFrame, nDigitX, nDigitY, 0, 0);
			nNumX += nStep;
		}
	}
}

void CPlayer::ShowSyndicate (int nMinX)
{
	int nIDType = CRole::GetIDType(this->GetID());
	if((nIDType == _PLAYER_ID_SYSNPC || nIDType == _PLAYER_ID_DYNNPC) && this->GetRoleType() !=_ROLE_STONE_MINE)
	{
		if(m_szNpcTitle.length() > 0)
		{
			CMySize sizeFont;
			sizeFont.iHeight	=CMyBitmap::GetFontSize();
			sizeFont.iWidth		=sizeFont.iHeight/2;
			g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);
			int nNameShowOffset = this->GetNameOffset()*this->GetZoomPercent()/100;
			int nShowX	=m_Info.posScr.x;
			int nShowY	=m_Info.posScr.y - sizeFont.iHeight*2 - nNameShowOffset - this->GetOffsetY();
			g_objGameMap.MapScaleShowPos(nShowX, nShowY);
			nShowX -= (m_szNpcTitle.length()*sizeFont.iWidth)>>1;
			CMyPos posShow;
			posShow.x = nShowX;
			posShow.y = nShowY - sizeFont.iHeight - 6;
			g_objGameMap.m_InfoViewManager.AddStringView((char*)m_szNpcTitle.c_str(), posShow, _COLOR_BLACK);
			posShow.x = nShowX+1;
			posShow.y = nShowY - sizeFont.iHeight - this->GetOffsetY() - 5;
			g_objGameMap.m_InfoViewManager.AddStringView((char*)m_szNpcTitle.c_str(), posShow, _COLOR_YELLOW);
		}
		return;
	}
	if(this->GetID() < PLAYER_ID_FIRST || this->GetID() > PLAYER_ID_LAST)
		return;
	if(this->GetSydicateID() == 0)
		return;
	CMySize sizeFont;
	sizeFont.iHeight	=CMyBitmap::GetFontSize();
	sizeFont.iWidth		=sizeFont.iHeight/2;
	int iInfoLen	=strlen(this->GetSyndicate());
	if (iInfoLen <= 0)
		return;
	char szSyndicate[256] = "";
	sprintf(szSyndicate, "%s", this->GetSyndicate());
	char szSyndicateInfo[256] = "";
	sprintf(szSyndicateInfo, "%s", this->GetSyndicate());
	iInfoLen = strlen(szSyndicateInfo);
	OBJID idSyn = this->GetSydicateID();
	DWORD dwSyndicateColor;
	if (g_objHero.HasSynRecord2640(idSyn))
		dwSyndicateColor = _COLOR_GREEN;
	else if (g_objHero.HasSynRecord2650(idSyn))
		dwSyndicateColor = _COLOR_RED;
	else if (CorpsWarQuery()->GetDataC4() == this->GetSydicateID())
	{
		dwSyndicateColor = strtol(GameDataSetQuery()->GetStr(161052), NULL, 16);
		if (!dwSyndicateColor)
			dwSyndicateColor = 0xFC00FF;
	}
	else if (g_objHero.GetSydicateID() && idSyn == g_objHero.GetSydicateID())
		dwSyndicateColor = _COLOR_YELLOW;
	else
		dwSyndicateColor = _COLOR_WHITE;
	if (g_objHero.GetSydicateID() == ID_NONE)
	{
		if (m_infoPlayer.ucDataEB1 == 0)
			dwSyndicateColor = _COLOR_WHITE;
		else
		{
			dwSyndicateColor = strtol(GameDataSetQuery()->GetStr(161052), NULL, 16);
			if (!dwSyndicateColor)
				dwSyndicateColor = 0xFC00FF;
		}
	}
	int nNameShowOffset = this->GetNameOffset()*this->GetZoomPercent()/100;
	CCommand* pCommand = this->GetCommand();
	if (pCommand
		&& pCommand->nData == _ACTION_SITDOWN
		&& pCommand->iType == _COMMAND_EMOTION
		&& pCommand->iStatus == _CMDSTATUS_CONTINUE)
	{
		nNameShowOffset = this->GetNameOffset()*this->GetZoomPercent()/200;
	}
	int nShowX	=m_Info.posScr.x;
	int nShowY	=m_Info.posScr.y - 2*(m_Info.nFlyOffset+sizeFont.iHeight) - nNameShowOffset - this->GetOffsetY();
	g_objGameMap.MapScaleShowPos(nShowX, nShowY);
	nShowX -= iInfoLen*sizeFont.iWidth/2;
	nShowY += sizeFont.iHeight;
	if(nShowX < nMinX)
		nShowX = nMinX;
	CMyPos posShow;
	posShow.x = nShowX+1;
	posShow.y = nShowY+1;
	g_objGameMap.m_InfoViewManager.AddStringView(szSyndicateInfo, posShow, 0x0);
	posShow.x = nShowX;
	posShow.y = nShowY;
	g_objGameMap.m_InfoViewManager.AddStringView(szSyndicateInfo, posShow, dwSyndicateColor);
	if(strlen(this->GetSubSyndicate()) == 0)
	{
		nShowX += (strlen(szSyndicate)) * sizeFont.iWidth;
		posShow.x = nShowX+1;
		posShow.y = nShowY+1;
		g_objGameMap.m_InfoViewManager.AddStringView(this->GetSynRankName(), posShow, 0x0);
		DWORD dwRankColor;
		if (CorpsWarQuery()->GetDataC4() == this->GetSydicateID())
		{
			dwRankColor = strtol(GameDataSetQuery()->GetStr(161054), NULL, 16);
			if (!dwRankColor)
				dwRankColor = 0x443DE0;
		}
		else
			dwRankColor = 0x6699ff;
		posShow.x = nShowX;
		posShow.y = nShowY;
		g_objGameMap.m_InfoViewManager.AddStringView(this->GetSynRankName(), posShow, dwRankColor);
	}
	if(strlen(this->GetSubSyndicate()) != 0)
	{
		posShow.x = nShowX + strlen(szSyndicate) * sizeFont.iWidth;
		posShow.y = nShowY+1;
		g_objGameMap.m_InfoViewManager.AddAniView("ani/common.ani", "Syndicate", posShow, 0);
		nShowX += (2+strlen(szSyndicate)) * sizeFont.iWidth;
		posShow.x = nShowX+1;
		posShow.y = nShowY+1;
		g_objGameMap.m_InfoViewManager.AddStringView(this->GetSubSyndicate(), posShow, 0x0);
		posShow.x = nShowX;
		posShow.y = nShowY;
		g_objGameMap.m_InfoViewManager.AddStringView(this->GetSubSyndicate(), posShow, dwSyndicateColor);
	}
	if(strlen(this->GetSubSyndicate()) != 0 && this->GetSyndicateRank() != 200)
	{
		nShowX += (strlen(this->GetSubSyndicate())) * sizeFont.iWidth;
		posShow.x = nShowX+1;
		posShow.y = nShowY+1;
		g_objGameMap.m_InfoViewManager.AddStringView(this->GetSynRankName(), posShow, 0x0);
		posShow.x = nShowX;
		posShow.y = nShowY;
		g_objGameMap.m_InfoViewManager.AddStringView(this->GetSynRankName(), posShow, 0x6699ff);
	}
}

void CPlayer::ShowInfo(void)
{
	if (this->IsNpc() || this->IsPet()
		|| (this->GetID() >= 4000000002u && this->GetID() <= 4000079999u))
	{
		this->ShowName(0);
		this->ShowSyndicate(0);
		return;
	}
	if(this->GetRoleType() == _ROLE_MOUSE_NPC)
		return;
	IAni* pIcon = RoleDataQuery()->GetPlayerFaceIcon (this->GetFace(), this->GetLook(), 0);
	if(!pIcon)
		return;
	int nFontSize = CMyBitmap::GetFontSize();
	int nShowX	=m_Info.posScr.x-65;
	int nShowY	=m_Info.posScr.y-nFontSize-142-this->GetOffsetY()-2*m_Info.nFlyOffset;
	g_objGameMap.MapScaleShowPos(nShowX, nShowY);
	int nIconSize = (g_objGameMap.GetScale()<<5)/128;
	pIcon->ShowEx(0, nShowX, nShowY, NULL, nIconSize, nIconSize, 0, 0);
	this->ShowName(nShowX+nIconSize);
	this->ShowSyndicate(nShowX+nIconSize);
	this->ShowDataDD8(nShowX+nIconSize);
}

DWORD CPlayer::SetCommand (CCommand* pCommand)
{
	if (!pCommand)
		return false;
	switch(pCommand->iType)
	{
	case _COMMAND_DIE:
		{
			m_setCmdList.clear();
			this->ResetActionData();
			int nCmds = m_infoPlayer.setCmd.size();
			for (int i = 0; i < nCmds; i++)
			{
				CCommand& cmd = m_infoPlayer.setCmd[i];
				CRole::SetCommand(&cmd);
				CRole::ProcessCommand();
				this->ResetActionData();
			}
			m_infoPlayer.setCmd.clear();
			CRole::SetCommand(pCommand);
		}
		break;
	case _COMMAND_SHITHAPPEN:
	case _COMMAND_INTONE:
	case _COMMAND_ATTACK:
	case _COMMAND_SHOOT:
	case _COMMAND_SPATTACK:
	case _COMMAND_RUSHATK:
	case _COMMAND_LOCKATK:
	case _COMMAND_BUMP:
		{
			if (pCommand->iType != _COMMAND_INTONE)
				m_setCmdList.clear();
			int nCmds = m_infoPlayer.setCmd.size();
			for (int i = 0; i < nCmds; i++)
			{
				CCommand& cmd = m_infoPlayer.setCmd[i];
				CRole::SetCommand(&cmd);
				CRole::ProcessCommand();
				this->ResetActionData();
			}
			m_infoPlayer.setCmd.clear();
			this->ResetActionData();
			CRole::SetCommand(pCommand);
		}
		break;
	case _COMMAND_TAKEOFF:
	case _COMMAND_LANDING:
	case _COMMAND_JUMP:
	case _COMMAND_WALK:
	case _COMMAND_RUN:
	case _COMMAND_WALKFORWARD:
	case _COMMAND_RUNFORWARD:
	case _COMMAND_FOLLOW:
	case 34:
		{
			m_setCmdList.clear();
			int nCmds = m_infoPlayer.setCmd.size();
			for (int i = nCmds - 1; i >= 0 ; i--)
			{
				CONST CCommand& cmd = m_infoPlayer.setCmd[i];
				switch (cmd.iType)
				{
				case _COMMAND_EMOTION:
				case _COMMAND_ACTION:
				case _COMMAND_STANDBY:
				case _COMMAND_POSE:
				case _COMMAND_MINE:
				case _COMMAND_WOUND:
				case _COMMAND_DEFEND:
					m_infoPlayer.setCmd.erase(m_infoPlayer.setCmd.begin() + i);
					break;
				default:
					break;
				}
			}
			if (this->IsIdle())
				this->ResetActionData();
			m_infoPlayer.setCmd.push_back(*pCommand);
		}
		break;
	case _COMMAND_ACTION:
		{
			this->ResetActionData();
			int nCmds = m_infoPlayer.setCmd.size();
			for (int i=0; i<nCmds; i++)
			{
				CCommand& cmd = m_infoPlayer.setCmd[i];
				CRole::SetCommand(&cmd);
				CRole::ProcessCommand();
				this->ResetActionData();
			}
			m_infoPlayer.setCmd.clear();
			m_setCmdList.clear();
			return CRole::SetCommand(pCommand);
		}
		break;
	default:
		m_infoPlayer.setCmd.push_back(*pCommand);
		break;
	}
	return TRUE;
}
void CPlayer::ApplyLifeCmd(const LifeCmdInfo& info)
{
	this->AddZoomNum(info.nLife, (this->IsPlayer() || this->IsPet()) ? 5 : 2, 0xff0000ff, 300, 30);
	if(info.nType == 1)
	{
		int nRealLife = (int)this->GetData(CPlayer::_PLAYER_LIFE)-info.nLife;
		this->SetData(CPlayer::_PLAYER_LIFE, __max(0, nRealLife));
	}
}
void    CPlayer::SynTrack(BOOL bMove)
{
	if(!bMove)
	{
		if(m_setLife.size() > 0)
		{
			LifeCmdInfo info = m_setLife.front();
			m_setLife.erase(m_setLife.begin());
			this->ApplyLifeCmd(info);
			this->SetActionCmd(_ACTION_BRUISE0, -1, 0, 0);
		}
		return;
	}
	if(this->IsDead())
	{
		this->ResetActionData();

		int nCmds = m_infoPlayer.setCmd.size();
		for (int i=0; i<nCmds; i++)
		{
			CCommand cmd = m_infoPlayer.setCmd[i];
			CRole::SetCommand(&cmd);
			CRole::ProcessCommand();
			this->ResetActionData();
		}
		m_infoPlayer.setCmd.clear();
		while(m_setCmd.size() > 0)
		{
			delete m_setCmd.front();
			m_setCmd.erase(m_setCmd.begin());
		}
		while(true)
		{
			if(m_setLife.size() > 0)
			{
				LifeCmdInfo info = m_setLife.front();
				m_setLife.erase(m_setLife.begin());
				this->ApplyLifeCmd(info);
			}
			else
			{
				break;
			}
		}
		return;
	}
	this->SetWorldPos(m_Info.posActionEnd);
	CMyPos posCell;
	g_objGameMap.World2Cell(m_Info.posActionEnd.x, m_Info.posActionEnd.y, posCell.x, posCell.y);
	this->SetPos(posCell);
	if (_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
		this->ProcessCommand();
	m_Info.iActFrameIndex	= m_Info.iActFrameAmount.GetValue();
	if(m_setCmd.size() > 0)
	{
		CCommand* pCmd = m_setCmd.front();
		if(m_setLife.size() > 0)
		{
			LifeCmdInfo info = m_setLife.front();
			m_setLife.erase(m_setLife.begin());
			this->ApplyLifeCmd(info);
		}
		CRole::SetCommand(pCmd);
		if(strcmp(pCmd->szString0, "NULL") != 0)
			m_objEffect.Add(pCmd->szString0,false,0,this->GetLook());
		if(strcmp(pCmd->szString1, "NULL") != 0)
			::DXPlaySound(pCmd->szString1);
		delete pCmd;
		m_setCmd.erase(m_setCmd.begin());
	}
	else
	{
		if(m_setLife.size() > 0)
		{
			LifeCmdInfo info = m_setLife.front();
			m_setLife.erase(m_setLife.begin());
			this->ApplyLifeCmd(info);
		}
	}
}
void CPlayer::Process(void* pInfo)
{
	if(m_pObj11B4 && m_pObj11B4->GetCommandType() != _COMMAND_FOLLOW)
	{
		CCommand cmd;
		cmd.iType = _COMMAND_FOLLOW;
		cmd.idTarget = this->GetID();
		cmd.nData = 5;
		m_pObj11B4->SetCommand(&cmd);
		if((DWORD)this->GetDistance(m_pObj11B4) > 30)
		{
			USHORT usLook = m_pObj11B4->GetLook();
			this->CreateMirror(usLook);
		}
	}
	if(!m_pIRoleView)
		return;
	if(m_Info.dwData80)
	{
		DWORD dwMiscId = (DWORD)m_pIRoleView->GetVariable(_VAR_MISC_ID);
		const SocialityActionInfo* pAction = RoleDataQuery()->GetSocialityAction(m_Info.iActType);
		if(pAction)
		{
			if(!pAction->ucData4)
			{
				if(!dwMiscId && m_pIRoleView)
					m_pIRoleView->SetVariable(_VAR_MISC, 0);
			}
			else if(dwMiscId && m_pIRoleView)
				m_pIRoleView->SetVariable(_VAR_MISC, 0);
		}
		else if(!dwMiscId && m_pIRoleView)
			m_pIRoleView->SetVariable(_VAR_MISC, m_Info.dwData80);
	}
	if(!(m_Info.cmdProc.iType == _COMMAND_EMOTION && (m_Info.cmdProc.nData == _ACTION_INTONE
		|| m_Info.cmdProc.nData == _ACTION_INTONE_DURATION) || (m_Info.cmdProc.iType == _COMMAND_INTONE &&
		m_Info.cmdProc.nData == _ACTION_INTONE_LAUNCH)))
		m_Info.nFlyOffsetGoal = 0;
	if(this->IsFlying())
	{
		if(this->GetMount())
			this->SetFlyOffset(0);
		this->SetFlyOffsetGoal(g_nFlyOffset);
	}
	else
		this->SetFlyOffsetGoal(0);
	this->ProcessAniEffect();
	this->ProcessDataE3C();

	if (this->ProcessAction())
	{
		CPlayer* pLocker = g_objPlayerSet.GetPlayer(m_idLocker, true);
		BOOL bProcess = true;
		if(!pLocker || m_idLocker != this->GetID())
			bProcess = false;
		if(m_setCmd.size() > 0 && bProcess)
		{
			CCommand* pCmd = m_setCmd.front();

			if(m_setLife.size() > 0)
			{
				LifeCmdInfo info = m_setLife.front();
				m_setLife.erase(m_setLife.begin());
				this->AddZoomNum(info.nLife, (this->IsPlayer() || this->IsPet()) ? 5 : 2, 0xff0000ff, 300, 30);
			}
			if(strcmp(pCmd->szString0, "NULL") != 0)
				m_objEffect.Add(pCmd->szString0,false,0,this->GetLook());
			if(strcmp(pCmd->szString1, "NULL") != 0)
				::DXPlaySound(pCmd->szString1);
			CRole::SetCommand(pCmd);
			delete pCmd;
			m_setCmd.erase(m_setCmd.begin());
			if(m_idLocker == this->GetID())
			{
				int nAmount = g_objPlayerSet.GetPlayerAmount();
				for(int i = 0; i < nAmount+1; i ++)
				{
					CPlayer* pPlayer;
					if(i < nAmount)
						pPlayer = g_objPlayerSet.GetPlayerByIndex(i);
					else
						pPlayer = &g_objHero;
					if(pPlayer && pPlayer->m_idLocker == this->GetID()
						&& pPlayer->GetID() != this->GetID())
					{
						pPlayer->SynTrack();
					}
				}
			}
		}
		else
		{
			if(!pLocker && m_setLife.size() > 0)
			{
				LifeCmdInfo info = m_setLife.front();
				m_setLife.erase(m_setLife.begin());
				this->ApplyLifeCmd(info);
			}
			if (m_infoPlayer.setCmd.size() > 0)
			{
				CCommand cmd = m_infoPlayer.setCmd.front();
				CRole::SetCommand(&cmd);

				m_infoPlayer.setCmd.pop_front();
			}
		}

		this->ProcessCommand();
		this->SetActionData();
	}
	else
	{
		if (this->IsIdle())
		{
			if (this->ProcessTimerCommand())
			{
				this->ProcessCommand();
				this->SetActionData();
			}
		}
	}

	if (this->GetActionType() == _ACTION_WALKL ||
			this->GetActionType() == _ACTION_WALKR ||
				this->GetActionType() == _ACTION_RUNL ||
					this->GetActionType() == _ACTION_RUNR ||
						this->GetActionType() == _ACTION_JUMP ||
							this->GetActionType() == _ACTION_JUMP_BACK)
	{
		CMyPos posCurrent = m_Info.posMap;
		CMyPos posPreStep;
		int nDir = this->GetDir();
		if(nDir > 3)
			g_objGameMap.World2Cell(m_Info.posActionEnd.x, m_Info.posActionEnd.y, posPreStep.x, posPreStep.y);
		else
			g_objGameMap.World2Cell(m_Info.posActionBegin.x, m_Info.posActionBegin.y, posPreStep.x, posPreStep.y);

		m_Info.posMap = posPreStep;

		if (!m_dwLastDamage && g_objGameMap.IsPosVisible(m_Info.posMap, 2))
			g_objGameMap.ApplyObjShow(this);

		m_Info.posMap = posCurrent;
	}
	else
	{
		if (!m_dwLastDamage && g_objGameMap.IsPosVisible(m_Info.posMap, 2))
			g_objGameMap.ApplyObjShow(this);
	}

	if (m_szCryOut.length() > 0 && ((int)m_tmCryOut < 0 || ::TimeGetSecond() < m_tmCryOut))
	{
		if (RandGet(100) == 1)
		{
			this->Say(m_szCryOut.c_str());
		}
	}
	m_objFStr.Process();
	const int nStepUp = 1;
	const int nStepDn = 4;

	if(m_Info.nFlyOffset < m_Info.nFlyOffsetGoal)
	{
		m_Info.nFlyOffset += nStepUp;
		if(m_Info.nFlyOffset > m_Info.nFlyOffsetGoal)
			m_Info.nFlyOffset = m_Info.nFlyOffsetGoal;
	}
	if(m_Info.nFlyOffset > m_Info.nFlyOffsetGoal)
	{
		m_Info.nFlyOffset -= nStepDn;
		if(m_Info.nFlyOffset < m_Info.nFlyOffsetGoal)
			m_Info.nFlyOffset = m_Info.nFlyOffsetGoal;
	}
}
void CPlayer::CreateMirror(int nLook)
{
	if(m_pObj11B4)
		this->DestroyMirror();
	m_pObj11B4 = new CPlayer;
	if(!m_pObj11B4 || !g_objGameMap.GetInteractiveLayer())
		return;
	m_pObj11B4->Create(nLook, 1);
	m_pObj11B4->SetPos(m_Info.posMap);
	m_pObj11B4->m_Info.posWorld = m_Info.posWorld;
	g_objGameMap.GetInteractiveLayer()->AddMapObj(m_pObj11B4);
}
void CPlayer::DestroyMirror()
{
	if(m_pObj11B4 && g_objGameMap.GetInteractiveLayer())
	{
		g_objGameMap.GetInteractiveLayer()->DelObj(m_pObj11B4, 1);
		SAFE_DELETE(m_pObj11B4);
	}
}
void CPlayer::SetUcA0D()
{
	if(!m_pDataDF4)
		return;
	int nRank = m_pDataDF4->GetDynaRank();
	if(nRank <= 0)
		return;
	this->SetVisible(true);
	DynaRankInfo* pInfo = RoleDataQuery()->GetDynaRankInfo(nRank, 0);
	if(pInfo)
	{
		if(this->GetID() == g_objHero.GetID())
		{
			char szMsg[256] = "";
			const OBJID idStr = (nRank/100000)*100000 == 100000 ? 129012 : 129013;
			sprintf(szMsg, GameDataSetQuery()->GetStr(idStr), nRank%10000);
			g_objGameMsg.AddMsg(szMsg, 0x7D5, 0xFF0000, 0, 0);
		}
		char szTitle[64] = "";
		if(pInfo->setStr.size() != 0)
		{
			char szTemp[64] = "";
			strncpy(szTemp, pInfo->setStr[0].c_str(), 63);
			strcpy(szTitle, szTemp+7);
		}
		this->SetArmor(atoi(szTitle));
		this->SetVisible(false);
	}
	else if(this->GetID() == g_objHero.GetID())
	{
		CItem* pItem = g_objHero.GetEquipment(12);
		if(pItem && pItem->GetSort() == 14)
			this->SetArmor(pItem->GetTypeID());
		else if(g_objHero.GetEquipment(3))
			this->SetArmor(g_objHero.GetEquipment(3)->GetTypeID());
	}
	else if(m_dwBA4)
	{
		this->SetArmor(m_dwBA4);
	}
	pInfo = RoleDataQuery()->GetDynaRankInfo(nRank, 3);
	if(pInfo)
	{
		char szEffect[64] = "";
		if(pInfo->setStr.size() > 3)
		{
			char szTemp[64] = "";
			strncpy(szTemp, pInfo->setStr[3].c_str(), 63);
			strcpy(szEffect, szTemp+10);
		}
		m_objEffect.Add(szEffect, false, 0, 0, false);
	}
}
void CPlayer::SetMate(const char* pszMate)
{
	if(!pszMate || _MAX_NAMESIZE <= strlen(pszMate))
		return;

	strcpy(m_infoPlayer.szMate, pszMate);
}

void CPlayer::DoLevelUp()
{
	m_infoPlayer.nExp = 0;
	if(this->IsPet())
	{
		this->m_objEffect.Add("petLevelup",false,0,this->GetLook());
		::PostCmd(0x402, this->GetID());
	}
	else
	{
		if (this->GetID() == g_objHero.GetID())
		{
			if(this->GetLev() >= 4 && this->GetLev() <= 9 && g_objHero.GetSchoolMemberAmount() < 1)
				::PostCmd(0x4DB, 0);
			switch(this->GetLev())
			{
			case 5:
			case 14:
			case 18:
				::PostCmd(0x4DC, this->GetLev());
				break;
			case 10:
				::PostCmd(0x4DC, this->GetLev());
				::PostCmd(0x4D6, this->GetLev());
				break;
			case 15:
				::PostCmd(0x4D6, this->GetLev());
				break;
			}
			this->m_objEffect.Add("Levelup_self",false,0,this->GetLook());
		}
		this->m_objEffect.Add("Levelup",false,0,this->GetLook());
	}

	if (this->IsVisible())
	{
		CMyPos posWorld = { 0, 0 };
		this->GetWorldPos(posWorld);

		if (this->IsPet())
			::DXPlaySound("sound/monster_lev_up.wav", posWorld.x, posWorld.y, 2000);
		else if (this->IsPlayer())
			::DXPlaySound("sound/role_lev_up.wav", posWorld.x, posWorld.y, 2000);
	}
}
void CPlayer::ReplaceStatus	(CRoleStatus dwStatus)
{
	this->ProcessStatusEffect(dwStatus);

	if (this->TestStatus(USERSTATUS_XPFULL))
	{
		if ((dwStatus&USERSTATUS_XPFULL) != CRoleStatus())
		{
			m_dwKoScale = 100;
			m_infoPlayer.dwKoAmount = 0;
		}
	}

	if (this->TestStatus(0x0200000000000000))
	{
		if ((dwStatus&0x0200000000000000) != CRoleStatus())
		{
			m_dwKoScale = 100;
			m_infoPlayer.dwKoAmount = 0;
		}
	}

	if (this->GetID() != g_objHero.GetID())
	{
		if ((dwStatus&USERSTATUS_SORB_REFLECT) != CRoleStatus())
		{
			if (!this->TestStatus(USERSTATUS_SORB_REFLECT))
			{
				if (this->GetID() == g_objHero.m_dwData54D4)
					m_objEffect.Add("combattarget", false, 0, this->GetLook(), true);
				else
					m_objEffect.Add("combating", false, 0, this->GetLook(), true);
			}
		}
		else if (this->TestStatus(USERSTATUS_SORB_REFLECT))
		{
			m_objEffect.DeleteByName("combating");
			m_objEffect.DeleteByName("combattarget");
		}
	}

	if ((dwStatus&StatusLow(1)) != CRoleStatus() && !this->TestStatus(StatusLow(1)))
		this->Transform(0x54);

	if ((dwStatus&USERSTATUS_MAGICDAMAGE) != CRoleStatus())
	{
		if (!this->TestStatus(USERSTATUS_MAGICDAMAGE))
		{
			this->ResetStepDir();
		}
	}

	if ((dwStatus&USERSTATUS_DIE) != CRoleStatus())
	{
	}
	else
	{
		if (TestStatus(USERSTATUS_DIE))
		{
			this->ResetActionData();
			this->StandBy();
		}
	}

	if ((dwStatus&USERSTATUS_DISAPPEARING) != CRoleStatus() && !this->TestStatus(USERSTATUS_DISAPPEARING))
	{
		m_tmDisappear = ::TimeGet();
		const CMonsterInfo* pInfo = RoleDataQuery()->GetMonsterInfoByType(m_Info.idMonsterType);
		if(pInfo)
		{
			if(strcmp(pInfo->szDisappearEffect, "NULL") != 0)
			{
				this->m_objEffect.Add(pInfo->szDisappearEffect,false,0,this->GetLook());
			}
			if(strcmp(pInfo->szDisappearSound, "NULL") != 0)
			{
				CMyPos posWorld;
				this->GetWorldPos(posWorld);
				::DXPlaySound((char*)pInfo->szDisappearSound, posWorld.x, posWorld.y, 1000);
			}
		}
	}

	if(!this->TestStatus(0x00800000))
	{
		if((dwStatus&0x00800000) != CRoleStatus())
		{
			this->ResetActionData();
			CMyPos posCell;
			this->GetPos(posCell);
			CCommand cmd;
			cmd.iType		=_COMMAND_TAKEOFF;
			cmd.iStatus		=_CMDSTATUS_BEGIN;
			cmd.posTarget	=posCell;
			this->SetCommand(&cmd);
		}
	}
	else
	{
		if((dwStatus&0x00800000) == CRoleStatus())
		{
			this->ResetActionData();
			CMyPos posCell;
			this->GetPos(posCell);
			CCommand cmd;
			cmd.iType		=_COMMAND_LANDING;
			cmd.iStatus		=_CMDSTATUS_BEGIN;
			cmd.posTarget	=posCell;
			this->SetCommand(&cmd);
		}
	}

	if(!this->TestStatus(StatusLow(0x20)))
	{
		if((dwStatus&StatusLow(0x20)) != CRoleStatus() && this->IsPet())
		{
			this->ResetActionData();
			CMyPos posCell;
			this->GetPos(posCell);
			CCommand cmd;
			cmd.iType		=_COMMAND_TAKEOFF;
			cmd.iStatus		=_CMDSTATUS_BEGIN;
			cmd.posTarget	=posCell;
			this->SetCommand(&cmd);
		}
	}
	else if((dwStatus&StatusLow(0x20)) == CRoleStatus())
	{
		this->ResetActionData();
		CMyPos posCell;
		this->GetPos(posCell);
		CCommand cmd;
		cmd.iType		=_COMMAND_LANDING;
		cmd.iStatus		=_CMDSTATUS_BEGIN;
		cmd.posTarget	=posCell;
		this->SetCommand(&cmd);
		if(this->GetID() == g_objHero.GetID())
		{
			CMagic* pMagic = g_objHero.GetMagic(g_objHero.m_dwData13E0);
			if(pMagic)
			{
				if(g_objGameMap.IsRegionFlag80())
				{
					pMagic->SetData0C(::TimeGet() - pMagic->m_infoMagicType.dwActiveTime*1000);
					pMagic->SetCountDown(0);
				}
				else
				{
					pMagic->SetData0C(::TimeGet());
					pMagic->SetCountDown(pMagic->m_infoMagicType.dwActiveTime*1000);
				}
				::PostCmd(CMD_NORMAL + 918, pMagic->m_infoMagicType.dwActionSort);
			}
			::PostCmd(CMD_NORMAL + 1205, 0);
		}
	}

	m_dwStatus = dwStatus;
}
OBJID CPlayer::GetSydicateID()
{
	return m_infoPlayer.idSyndicate;
}
void CPlayer::SetSyndicateID(OBJID idSyndicate)
{
	m_infoPlayer.idSyndicate = idSyndicate;	
}
USHORT CPlayer::GetSyndicateRank()
{
	return m_infoPlayer.usSyndicateRank;
}
void CPlayer::SetSyndicateRank(USHORT usRank)
{
	m_infoPlayer.usSyndicateRank = usRank;
}
void CPlayer::SetSyndicateProffer(int nSyndicateProffer)
{
	m_infoPlayer.nSyndicateProffer = nSyndicateProffer;
}
char* CPlayer::GetSyndicate()
{
	return g_objPlayerSet.GetSyndicateName(m_infoPlayer.idSyndicate);
}
char* CPlayer::GetSubSyndicate()
{
	return g_objPlayerSet.GetSyndicateLeaderName(m_infoPlayer.idSyndicate);
}
char*	CPlayer::GetSyndicateLeaderName()
{
	return m_infoPlayer.szSyndicateLeader;
}
void	CPlayer::SetSyndicateLeaderName(char* pszLeader)
{
	if(pszLeader)
		strcpy(m_infoPlayer.szSyndicateLeader, pszLeader);
}
__int64	CPlayer::GetSyndicateFund()
{
	return m_infoPlayer.i64SyndicateFund;
}
void	CPlayer::SetSyndicateFund(__int64 i64Fund)
{
	m_infoPlayer.i64SyndicateFund = i64Fund;
}
DWORD	CPlayer::GetSyndicateEmoney()
{
	return m_infoPlayer.dwSyndicateEmoney;
}
void	CPlayer::SetSyndicateEmoney(DWORD dwEmoney)
{
	m_infoPlayer.dwSyndicateEmoney = dwEmoney;
}
char*	CPlayer::GetDataED4()
{
	return m_infoPlayer.szDataED4;
}
void	CPlayer::SetDataED4(const char* pszData)
{
	if(pszData)
		strcpy(m_infoPlayer.szDataED4, pszData);
	else
		memset(m_infoPlayer.szDataED4, 0, sizeof(m_infoPlayer.szDataED4));
}
DWORD	CPlayer::GetSyndicatePopulation()
{
	return m_infoPlayer.dwSyndicatePopulation;
}
void	CPlayer::SetSyndicatePopulation(DWORD dwPopulation)
{
	m_infoPlayer.dwSyndicatePopulation = dwPopulation;
}

void CPlayer::SetMaxLife(DWORD dwMaxLife)
{
	if(m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_MAX_LIFE, dwMaxLife);
	m_infoPlayer.dwMaxLife = dwMaxLife;
}

DWORD CPlayer::GetLife()
{
	return m_infoPlayer.dataLife.GetValue();
}

void CPlayer::SetLife(DWORD dwLife)
{
	if(m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_LIFE, dwLife);

	m_infoPlayer.dataLife.SetValue(dwLife);
}

DWORD CPlayer::GetMana()
{
	return m_infoPlayer.dataMana.GetValue();
}

void CPlayer::SetMana(DWORD dwMana)
{
	int nMana = m_infoPlayer.dataMana.GetValue();
	if(nMana > (int)dwMana && g_objHero.GetID() == this->GetID())
		g_objHero.m_objCheck.DecMana();
	m_infoPlayer.dataMana.SetValue(dwMana);
}

void CPlayer::AddProfessionalCoolposEffect(DWORD dwProfessional, BOOL bAllNosuch )
{
}
void CPlayer::AddMoneyEffect(DWORD dwMoney)
{
	char szStr[64];
	sprintf(szStr, "$ %u", dwMoney);
	if(dwMoney < 1000 && !this->TestStatus(USERSTATUS_ADJUST_DROPMONEY))
	{
		this->m_objEffect.Add("money",false,0,this->GetLook());
		this->AddFStr(szStr, 64,0x00ffffff,3,0);
	}
	else
	{
		this->m_objEffect.Add("muchmoney",false,0,this->GetLook());
		this->AddFStr(szStr, 64,0x00ffffff,3,1000);
	}
}
BOOL CPlayer::IsBaddy()
{
	if(this->TestStatus(USERSTATUS_CRIME) || this->TestStatus(USERSTATUS_DARKRED))
		return true;
	return false;
}
DWORD CPlayer::GetCurLife()
{
	return m_infoPlayer.dataCurLife.GetValue();
}
void CPlayer::SetCurLife(int nLife)
{
	m_infoPlayer.dataCurLife.SetValue(nLife);
}
DWORD CPlayer::GetCurMana()
{
	return m_infoPlayer.dataCurMana.GetValue();
}
void CPlayer::SetCurMana(int nMana)
{
	m_infoPlayer.dataCurMana.SetValue(nMana);
}
void	CPlayer::ProcessStatusEffect(CRoleStatus dwStatus)
{
	int nAmount = RoleDataQuery()->GetStatusEffectInfoAmount();
	for(int i = 0; i < nAmount; i ++)
	{
		StatusEffectInfo* pInfo = RoleDataQuery()->GetStatusEffectInfoByIndex(i);
		if(!pInfo)
			continue;
		CRoleStatus statusInfo;
		statusInfo.i64Low = pInfo->dwStatus2;
		statusInfo.i64High = pInfo->dwStatus;
		if ((dwStatus&statusInfo) != CRoleStatus())
		{
			if (!this->TestStatus(statusInfo))
			{
				if (strcmp(pInfo->sz2DEffect, "NULL") != 0 && (!this->TestAniEffect(pInfo->sz2DEffect)))
					this->AddAniEffect(pInfo->sz2DEffect);
				if(strcmp(pInfo->sz3DEffect, "NULL") != 0)
					m_objEffect.Add(pInfo->sz3DEffect,false,0,0);
			}
		}
		else
		{
			if (this->TestStatus(statusInfo))
			{
				if(strcmp(pInfo->sz2DEffect, "NULL") != 0)
					this->ClrAniEffect(pInfo->sz2DEffect);
				if(strcmp(pInfo->sz3DEffect, "NULL") != 0)
					m_objEffect.DeleteByName(pInfo->sz3DEffect);
			}
		}
	}
}
DWORD	CPlayer::GetData(DWORD dwDataType)
{
	if(m_pFD)
		return m_pFD->GetValue(dwDataType);
	return 0;
}
void	CPlayer::SetData(DWORD dwDataType, DWORD dwData)
{

	if(g_objHero.GetID() == this->GetID() && _PLAYER_LIFE == dwDataType)
	{
		int nLife = this->GetData(_PLAYER_LIFE);
		if(nLife > (int)dwData)
			g_objHero.m_objCheck.DecLife();
	}
	if(m_pFD)
		m_pFD->SetValue(dwData, dwDataType);
}
DWORD			CPlayer::GetHonorTitleAmount()
{
	return m_infoPlayer.setHonorTitle.size();
}
const char*			CPlayer::GetHororTitle(int nIndex)
{
	if(nIndex < 0 && (DWORD)nIndex >= m_infoPlayer.setHonorTitle.size())
		return NULL;
	return RoleDataQuery()->GetHonorTitle(nIndex);
}
unsigned char	CPlayer::GetHororTitleIndex(int nIndex)
{
	if(nIndex < 0 && (DWORD)nIndex >= m_infoPlayer.setHonorTitle.size())
		return 0;
	return m_infoPlayer.setHonorTitle.data()[nIndex];
}
void			CPlayer::AddHororTitle(int nIndex)
{
	int i;
	for(i = 0; i < (int)m_infoPlayer.setHonorTitle.size(); i ++)
	{
		if(nIndex = m_infoPlayer.setHonorTitle[i])
			break;
	}
	if(i == (int)m_infoPlayer.setHonorTitle.size())
		m_infoPlayer.setHonorTitle.push_back((unsigned char)nIndex);
}
DWORD			CPlayer::GetMedalAmount()
{
	return m_infoPlayer.setMedal.size();
}
const char*			CPlayer::GetMedale(int nIndex)
{
	if(nIndex < 0 && (DWORD)nIndex >= m_infoPlayer.setMedal.size())
		return NULL;
	return RoleDataQuery()->GetMedal(nIndex);
}
unsigned char	CPlayer::GetMedaleIndex(int nIndex)
{
	if(nIndex < 0 && (DWORD)nIndex >= m_infoPlayer.setMedal.size())
		return 0;
	return m_infoPlayer.setMedal.data()[nIndex];
}
void			CPlayer::AddMedaleTitle(int nIndex)
{
	int i;
	for(i = 0; i < (int)m_infoPlayer.setMedal.size(); i ++)
	{
		if(nIndex = m_infoPlayer.setMedal[i])
			break;
	}
	if(i == (int)m_infoPlayer.setMedal.size())
		m_infoPlayer.setMedal.push_back((unsigned char)nIndex);
}
DWORD	CPlayer::GetMercenaryLevel()
{
	return m_infoPlayer.dwMercenaryLevel;
}
void	CPlayer::SetMercenaryLevel(DWORD dwMercenaryLevel)
{
	m_infoPlayer.dwMercenaryLevel = dwMercenaryLevel;
}
DWORD	CPlayer::GetMercenaryExp()
{
	return m_infoPlayer.dwMercenaryExp;
}
void	CPlayer::SetMercenaryExp(DWORD dwMercenaryExp)
{
	m_infoPlayer.dwMercenaryExp = dwMercenaryExp;
}
DWORD	CPlayer::GetSelectedHonorTitle()
{
	return m_infoPlayer.dwSelectHonorTitle;
}
void	CPlayer::SetSelectedHonorTitle(DWORD dwSelectedTitle)
{
	m_infoPlayer.dwSelectHonorTitle = dwSelectedTitle;
}
DWORD	CPlayer::GetNobilityRank()
{
	return m_dwNobilityRank;
}
void	CPlayer::SetNobilityRank(DWORD dwNobilityTitle, BOOL bEffect)
{
	if((int)dwNobilityTitle > 0 && bEffect)
	{
		const ChawDetailInfo* pInfo = RoleDataQueryEx()->GetChawDetail(dwNobilityTitle);
		if(pInfo)
		{
			if(m_objEffect.TestEffect(pInfo->strText[3].c_str()))
				m_objEffect.DeleteByName(pInfo->strText[3].c_str());
			m_objEffect.Add(pInfo->strText[3].c_str(), false, 0, 0, false);
			if(m_objEffect.TestEffect(pInfo->strText[4].c_str()))
				m_objEffect.DeleteByName(pInfo->strText[4].c_str());
			m_objEffect.Add(pInfo->strText[4].c_str(), false, 0, 0, false);
		}
	}
	m_dwNobilityRank = dwNobilityTitle;
}
USHORT	CPlayer::GetDataE0()
{
	return m_infoPlayer.usDataE0;
}
void	CPlayer::SetDataE0(USHORT usData)
{
	m_infoPlayer.usDataE0 = usData;
}
void	CPlayer::SetTutorLevel(DWORD dwLevel)
{
	m_infoPlayer.dwTutorLevel = dwLevel;
}
void	CPlayer::SetTutorExp(int nExp)
{
	m_infoPlayer.dwTutorExp = nExp;
}
DWORD	CPlayer::GetTutorLevel()
{
	return m_infoPlayer.dwTutorLevel;
}
int		CPlayer::GetTutorExp()
{
	return m_infoPlayer.dwTutorExp;
}
void	CPlayer::SetNpcTitle(const char* pszTitle)
{
	if(pszTitle)
		m_szNpcTitle = pszTitle;
}
void	CPlayer::SetSyndicateLevel(UINT uiLevel)
{
	m_infoPlayer.uiSyndicateLevel = uiLevel;
}
void	CPlayer::SetSyndicateFamer(DWORD dwFamer)
{
	m_infoPlayer.dwSyndicateFamer = dwFamer;
}
void	CPlayer::SetIDWhoAttackMe(OBJID id)
{
	if(this->IsMyPet())
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(id, false);
		if(pPlayer && (pPlayer->IsPlayer() || pPlayer->IsPet()))
			g_objHero.SetIDWhoAttackMe(id);
	}
	m_idWhoAttackMe = id;
	m_dwTimeWhoAttackMe = ::TimeGet();
}

void	CPlayer::SetPetSocialAction(DWORD idAction, int nDir)
{
	int nAmount = g_objPlayerSet.GetPlayerAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayerByIndex(i);
		if(pPlayer && pPlayer->IsPet() && pPlayer->GetPetOwnerId() == this->GetID())
			((CPet*)pPlayer)->SocialAction(idAction, nDir);
	}
}

__int64	CPlayer::GetExp() const
{
	return m_infoPlayer.nExp;
}
__int64	CPlayer::GetExpCapped()
{
	__int64 i64Cap = m_i64ExpCap;
	if(this->GetExp() >= i64Cap)
		return i64Cap;
	return this->GetExp();
}
void	CPlayer::SetCryOut(char* pszStr, int nSeconds)
{
	if(!pszStr)
		return;
	m_szCryOut = pszStr;
	if(nSeconds > 0)
		m_tmCryOut = ::TimeGetSecond()+nSeconds;
	else
		m_tmCryOut = nSeconds;
}

void CPlayer::SetTimerCommand(CCommand& cmd, DWORD tmExecute, const char* pszEffect, const char* pszSound)
{
	TimerCmdInfo info;
	info.cmd = cmd;
	info.tmExecute = tmExecute;

	if (pszEffect)
		info.strEffect = pszEffect;

	if (pszSound)
		info.strSound = pszSound;

	m_setCmdList.push_back(info);
}

void CPlayer::ClrTimerCommand()
{
	m_setCmdList.clear();
}

bool CPlayer::ProcessTimerCommand(void)
{
	if (m_setCmdList.size() <= 0)
		return false;

	std::list< TimerCmdInfo >::iterator iter = m_setCmdList.begin();
	for ( ; iter != m_setCmdList.end(); iter++)
	{
		TimerCmdInfo& info = (*iter);
		if (::TimeGet() >= info.tmExecute)
		{
			if (info.cmd.iType == _COMMAND_DIE)
			{
				this->ResetActionData();
				int nCmds = m_infoPlayer.setCmd.size();
				for (int i = 0; i < nCmds; i++)
				{
					CCommand& cmd = m_infoPlayer.setCmd[i];
					CRole::SetCommand(&cmd);
					CRole::ProcessCommand();
					this->ResetActionData();
				}
				m_infoPlayer.setCmd.clear();
			}
			CRole::SetCommand(&info.cmd);

			if (info.strEffect.size())
				m_objEffect.Add((char*)info.strEffect.c_str(),false,0,this->GetLook());

			if (info.strSound.size())
			{
				CMyPos pos;
				this->GetWorldPos(pos);
				::DXPlaySound((char*)info.strSound.c_str(), pos.x, pos.y, 2000);
			}

			m_setCmdList.erase(iter);

			return true;
		}
	}

	return false;
}

void CPlayer::AddActionEndEffect(void)
{
	if(!m_pDataDF4 || !m_pDataDF4->IsInRank())
	{
		CRole::AddActionEndEffect();
		return;
	}
	int nRank = m_pDataDF4->GetDynaRank();
	if(nRank <= 0)
		return;
	DynaRankInfo* pRank = RoleDataQuery()->GetDynaRankInfo(nRank, 1);
	if(!pRank)
		return;
	char szEffect[64] = "";
	strcpy(szEffect, pRank->setStr[1].c_str()+8);
	g_objGameMap.Add3DMapEffect(m_Info.posWorld, szEffect, true, false);
}
void CPlayer::SetData13E8(DWORD dwData)
{
	m_dwData13E8 = dwData;
}
DWORD CPlayer::GetData13E8()
{
	return m_dwData13E8;
}
void CPlayer::SetData13F4(const char* pszData)
{
	m_strData13F4 = pszData;
}
const char* CPlayer::GetData13F4()
{
	return m_strData13F4.c_str();
}
void CPlayer::SetData1404(const char* pszData)
{
	m_strData1404 = pszData;
}
const char* CPlayer::GetData1404()
{
	return m_strData1404.c_str();
}
int CPlayer::GetNameOffset()
{
	if(!this->IsPlayer() && !this->IsPet())
		return OFFSET_NAMESHOW;
	BOOL bFlag = g_objGameMap.IsMapTypeFlag400000();
	double dOffset = (double)CRole::s_fBaseScale * 120.0f / 0.75f;
	if(bFlag)
		dOffset += 15.0f;
	return (int)dOffset;
}
void CPlayer::ProcessDataE24()
{
	if(!g_objGameMap.IsRegionFlag80())
	{
		this->BeginDataE40();
		if(g_objHero.GetID() == this->GetID())
		{
			g_objHero.SendMsg1032Action83();
		}
	}
}
void CPlayer::BeginDataE40()
{
	m_dwDataE34[3] = 1;
	m_objEffect.Add("skill398", false, 0, 0, false);
	m_dwDataE24[3] = ::TimeGet();
	m_dwDataE24[2] = 1;
	m_dwDataE34[2] = 1;
	::DXPlaySound("sound/20050_1.wav", 0, 0, 0, 0, 100);
}
void CPlayer::ShowDataE24()
{
	if(m_infoPlayer.dwProfession != 30)
		return;
	const char* pszEffect = NULL;
	int nCount = (int)m_dwDataE24[0];
	if(nCount >= 200)
		pszEffect = "skill401_4";
	else if(nCount >= 150)
		pszEffect = "skill401_3";
	else if(nCount >= 100)
		pszEffect = "skill401_2";
	else if(nCount >= 50)
		pszEffect = "skill401_1";
	else
		pszEffect = "skill401";
	if(!m_objEffect.TestEffect(pszEffect))
		m_objEffect.Add(pszEffect, false, 0, 0, false);
	m_dwDataE24[0] = 0;
}
void CPlayer::SetDataE24(DWORD dwData)
{
	m_dwDataE24[0] = dwData;
}
void CPlayer::SetDataE38(DWORD dwData)
{
	m_dwDataE34[1] = dwData;
}
void CPlayer::Transform(int nLook)
{
	if(m_infoPlayer.dwProfession == 30)
	{
		if(m_dwDataE34[2] == 2 || this->TestStatus(StatusLow(1)))
		{
			CTransformInfo* pInfo = RoleDataQuery()->GetTransformInfo(nLook);
			if(pInfo && pInfo->nLook)
				m_dwDataE34[2] = 0;
		}
	}
	m_dwDataE24[1] = nLook;
	CRole::Transform(nLook);
}
void CPlayer::ProcessDataE3C()
{
	if(m_infoPlayer.dwProfession == 30)
	{
		if(m_dwDataE34[3])
		{
			if(::TimeGet() - m_dwDataE24[3] >= 1000 && m_dwDataE24[2])
			{
				this->Transform(0x54);
				m_dwDataE24[2] = 0;
				m_dwDataE24[3] = (DWORD)-1;
				char szFile[] = "ini/tme/skill398_1.tme";
				CTerainEffectUnit* pUnit = CTerainEffectUnit::CreateNew(szFile);
				if(pUnit)
				{
					CMyPos posWorld;
					this->GetWorldPos(posWorld);
					pUnit->SetPos(posWorld);
					g_objGameMap.AddTerrainMagicUnit(pUnit);
				}
			}
			if(!m_objEffect.TestEffect("skill398"))
			{
				m_dwDataE34[3] = 0;
				if(g_objHero.GetID() == this->GetID())
				{
					g_objHero.SendBurstXp();
				}
			}
		}
		if(m_dwDataE34[2] == 2 && ::TimeGet() - m_dwDataE34[0] >= 1500)
		{
			this->EndDataE3C();
			this->ResetActionData();
			this->SetIntoneCmd(0x335, -1, 0, 0);
		}
	}
	if(this->TestStatus(USERSTATUS_XPFULL) && m_infoPlayer.dwProfession == 30 && this->TestStatus(StatusLow(1)))
	{
		const char* pszEffect = NULL;
		int nCount = (int)m_dwDataE24[0];
		if(nCount >= 200)
			pszEffect = "skill407_4";
		else if(nCount >= 150)
			pszEffect = "skill407_3";
		else if(nCount >= 100)
			pszEffect = "skill407_2";
		else if(nCount >= 50)
			pszEffect = "skill407_1";
		else
			pszEffect = "skill407";
		if(!m_objEffect.TestEffect(pszEffect))
			m_objEffect.Add(pszEffect, false, 0, 0, false);
		if(g_objHero.GetID() == this->GetID())
		{
			int nData671C = g_objHero.GetData671C();
			if(nData671C == 2005 && !m_objEffect.TestEffect("skill404+Screen"))
				m_objEffect.Add("skill404+Screen", false, 0, 0, false);
		}
	}
}
void CPlayer::BeginDataE3C()
{
	m_dwDataE34[2] = 2;
	m_dwDataE34[0] = ::TimeGet();
	this->ShowDataE24();
}
void CPlayer::EndDataE3C()
{
	m_dwDataE34[2] = 0;
	this->Transform(0);
}
char* CPlayer::GetSynRankName()
{
	return CPlayer::GetRankName(m_infoPlayer.usSyndicateRank, m_infoPlayer.ucDataEBC);
}
char* CPlayer::GetSynRankNameGroup(USHORT usRank, UCHAR ucType)
{
	char szKey[32] = "";
	char szText[128] = "";
	strcpy(szKey, "type");
	sprintf(szText, "%s%d", szKey, ucType);
	USHORT usGroup = 0;
	if(usRank == 1000)
		usGroup = 1;
	else if(usRank == 890 || usRank == 880)
		usGroup = 2;
	else if(usRank == 850 || usRank == 840)
		usGroup = 3;
	else if(usRank == 200 || usRank == 100 || usRank == 250 || usRank == 240 || usRank == 230 || usRank == 201)
		usGroup = 4;
	else
		usGroup = (USHORT)(((int)usRank/100)*100);
	return (char*)RoleDataQueryEx()->GetSynMemberTitle(szText, usGroup);
}
char* CPlayer::GetRankName(USHORT usRank, UCHAR ucType)
{
	char szKey[32] = "";
	char szText[128] = "";
	strcpy(szKey, "type");
	sprintf(szText, "%s%d", szKey, ucType);
	return (char*)RoleDataQueryEx()->GetSynMemberTitle(szText, usRank);
}
void CPlayer::AddDataDC(DWORD dwFlag)
{
	m_infoPlayer.dwDataDC |= dwFlag;
}
DWORD CPlayer::TestDataDC(DWORD dwFlag)
{
	return m_infoPlayer.dwDataDC & dwFlag;
}
void CPlayer::DelDataDC(DWORD dwFlag)
{
	m_infoPlayer.dwDataDC &= ~dwFlag;
}

bool CPlayer::GetLevUpInfo(int nExp, PlayerLevUpInfo* pInfo)
{
	short sLevUp = 0;
	int nPercent = 0;
	DWORD dwLev = m_infoPlayer.dataLev.GetValue();
	__int64 i64Exp = this->GetExp();
	__int64 i64Sum = 0;
	CAntiAddiction* pAnti = AntiAddictionQuery();
	if (pAnti->IsEnable())
	{
		int nState = pAnti->GetState();
		if (nState == 1)
			nExp = nExp/2;
		else if (nState == 0)
			nExp = 0;
	}
	if (pInfo)
		pInfo->nExp = nExp;
	if (nExp == 0 && pInfo)
		pInfo->ucNoExp = 1;
	int nLoop = 0;
	while (nExp >= 0)
	{
		int nType = 0;
		if (this->GetID() >= MONSTERID_FIRST && this->GetID() <= PETID_LAST)
		{
			CItem* pItem = g_objHero.GetItem(this->GetID(), true);
			if (pItem)
			{
				CItem::EudemonInfo* pData388 = pItem->QueryEudemonInfo();
				nType = pData388 ? (int)pData388->m_dwData31C : 1;
			}
		}
		int nMaxLev = g_objHero.GetLevelExpAmount(nType);
		if ((int)dwLev >= nMaxLev)
		{
			nPercent = 0;
			break;
		}
		const LevelExpInfo* pRec = g_objHero.GetLevelExpInfo(nType, dwLev);
		if (!pRec)
			return false;
		__int64 i64Need = pRec->i64Exp;
		int nUpLevPoint = pRec->nData18*10;
		__int64 nUpLevNeedExp = i64Need - i64Exp;
		__int64 nUpLevNeedPoint = (__int64)nUpLevPoint*nUpLevNeedExp/i64Need;
		if (m_infoPlayer.dataLev.GetValue() > 124)
			nUpLevNeedPoint = nUpLevNeedExp/10000*(__int64)nUpLevPoint/i64Need*10000;
		MYASSERT(nUpLevPoint > 0 && nUpLevNeedExp > 0 && nUpLevNeedPoint >= 0);
		if ((__int64)nExp >= nUpLevNeedPoint)
		{
			sLevUp++;
			dwLev++;
			i64Exp = 0;
			i64Sum += nUpLevNeedExp;
		}
		else
		{
			int nPart = ::MulDiv(nExp, 100000, nUpLevPoint);
			if (i64Need > 0x53E2D6238DA3i64)
				nPercent = (int)(i64Exp/(i64Need/100000)) + nPart;
			else
				nPercent = (int)(i64Exp*100000/i64Need) + nPart;
			if (i64Need > 0x53E2D6238DA3i64)
				i64Sum += (i64Need/100000)*(__int64)nPart;
			else
				i64Sum += (__int64)nPart*i64Need/100000;
		}
		nExp -= (int)nUpLevNeedPoint;
		nLoop++;
		MYASSERT(nLoop < 50);
	}
	if (pInfo)
	{
		pInfo->sLevUp = sLevUp;
		pInfo->i64Sum = i64Sum;
		pInfo->nPercent = nPercent;
	}
	return true;
}
