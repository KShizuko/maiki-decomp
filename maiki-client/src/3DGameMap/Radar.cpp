#include "Radar.h"
#include "GameDataSet.h"
#include "3DGameMap.h"
#include "GamePlayerSet.h"
#include "nd_bitmap.h"
#include "CorpsWar.h"
#include "FeatureHub.h"

const int _MAP_FRAME_SIZEX = 128;
const int _MAP_FRAME_SIZEY = 98;
const int _POS_FRAME_SIZE = 8;

typedef CHero::RadarMarkInfo RadarMarkInfo;
static int				RadarMarkAmount()			{return (int)g_objHero.m_setRadarMark.size();}
static RadarMarkInfo*	RadarMarkByIndex(int nIndex){return (nIndex >= 0 && nIndex < (int)g_objHero.m_setRadarMark.size()) ? g_objHero.m_setRadarMark[nIndex] : NULL;}
static BOOL RadarTeamPos(TeamMemberInfo* pInfo, CMyPos& posCell)	{if(!pInfo->bHasPos) return false; posCell = pInfo->posCell; return true;}

CRadar::CRadar()
{
	m_setNpcInfo.clear();
	this->LoadNpc();
	m_pMaskData = NULL;
	m_nMaskWidth = 0;
	m_nMaskHeight = 0;
	m_pBmpShow = ::BmpCreate();
	m_pBmpMap = ::BmpCreate();
}

CRadar::~CRadar()
{
	m_setNpcInfo.clear();
	CMyBitmap::FreeDataBuf(m_pMaskData);
	if(m_pBmpShow) m_pBmpShow->Release(); m_pBmpShow = NULL;
	if(m_pBmpMap) m_pBmpMap->Release(); m_pBmpMap = NULL;
}
void CRadar::LoadNpc()
{
	FILE* fp = fopen("ini/Radar.ini", "r");
	if(!fp)
		return;
	while(true)
	{
		NpcInfo info;
		int nResult = fscanf(fp, "%u %u %u %d\n", &info.idMapDoc, &info.posNpc.x, &info.posNpc.y,&info.NpcType);
		if(nResult == EOF)
		{
			fclose(fp);
			return;
		}
		if(nResult == 4)
		{
			m_setNpcInfo.push_back(info);
		}
	}
}
BOOL CRadar::IsInMask(int nX, int nY, int nPosX, int nPosY)
{
	int nOffsetX = nX - nPosX;
	int nOffsetY = nY - nPosY;
	if(nOffsetX >= m_nMaskWidth || nOffsetX < 0)
		return false;
	if(nOffsetY >= m_nMaskHeight || nOffsetY < 0)
		return false;
	if(!m_pMaskData)
		return false;
	int nAlpha = (int)m_pMaskData[m_nMaskWidth*nOffsetY + nOffsetX] >> 24;
	if(nAlpha == 8 || nAlpha == 0)
		return false;
	return true;
}
CMyPos CRadar::AdjustPos(int nX, int nY, int nPosX, int nPosY)
{
	const float fSlope = 1.1176471f;
	CMyPos posResult = {nX, nY};
	if(nX <= nPosX || nY <= nPosY || nX >= nPosX + 128 || nY >= nPosY + 128)
		return posResult;
	if(nY <= nPosY + 64)
		return posResult;
	if(nX > nPosX + 38 && nX < nPosX + 91 && nY <= nPosY + 98)
		return posResult;
	int nHeight = nPosY - nY + 98;
	if(nHeight <= 0)
		return posResult;
	if(nX - nPosX <= 38)
	{
		int nWidth = nPosX - nX + 38;
		if((double)nWidth/nHeight > fSlope)
		{
			posResult.x = nPosX - (int)((double)nHeight*fSlope) + 46;
			posResult.y = nY - 8;
		}
		return posResult;
	}
	if(nX - nPosX < 91)
		return posResult;
	int nWidth = nX - nPosX - 91;
	if((double)nWidth/nHeight > fSlope)
	{
		posResult.x = nPosX - (int)((double)nHeight*(-fSlope)) + 83;
		posResult.y = nY - 8;
	}
	return posResult;
}
void CRadar::Show(CMyPos posScr, OBJID idMap, int nMode)
{
	const char szAniFile[] = "ani/MiniMap.ani";
	char szAniName[256] = "";
	sprintf(szAniName, "%u", idMap);
	IAni* pAni = GameDataSetQuery()->GetDataAni(szAniFile, szAniName);
	IAni* pHeroAni = GameDataSetQuery()->GetDataAni(szAniFile, "Hero");
	IAni* pAniLeader = GameDataSetQuery()->GetDataAni(szAniFile, "TeamLeader");
	IAni* pAniNpc = GameDataSetQuery()->GetDataAni(szAniFile, "Npc");
	IAni* pAniTransPoint = GameDataSetQuery()->GetDataAni(szAniFile,"TransPoint");

	if(!pAni)
		return;
	if(pAni->GetFrameAmount() != 3)
		return;
	CMySize sizeAni;
	switch(nMode)
	{
	case _MODE_128:
		sizeAni = pAni->GetSize((UINT)0);
		break;
	case _MODE_256:
		sizeAni = pAni->GetSize((UINT)1);
		break;
	case _MODE_512:
		sizeAni = pAni->GetSize((UINT)2);
		break;
	}
	CMyPos posScreenCenter;
	posScreenCenter.x = CMyBitmap::GetScreenWidth()/2;
	posScreenCenter.y = CMyBitmap::GetScreenHeight()/2;
	CMyPos posWorldCenter;
	g_objGameMap.Screen2World(posScreenCenter.x, posScreenCenter.y,
	posWorldCenter.x, posWorldCenter.y);
	CMyPos posBgCenter;
	g_objGameMap.World2Bg(posWorldCenter.x, posWorldCenter.y, posBgCenter.x, posBgCenter.y);

	CMySize sizeBg;
	g_objGameMap.GetBgSize(sizeBg);

	float fScaleX =(float) sizeAni.iWidth / sizeBg.iWidth;
	float fScaleY =(float) sizeAni.iHeight / sizeBg.iHeight;

	CMyPos posAniCenter;
	posAniCenter.x = posBgCenter.x * fScaleX;
	posAniCenter.y = posBgCenter.y * fScaleY;
	CMyPos posAni;
	posAni.x = posAniCenter.x - 64;
	posAni.y = posAniCenter.y - 49;

	if(posAni.x < -18)
		posAni.x = -18;
	if(posAni.y < -18)
		posAni.y = -18;
	if(posAni.x > sizeAni.iWidth-110)
		posAni.x = sizeAni.iWidth-110;
	if(posAni.y > sizeAni.iHeight-80)
		posAni.y = sizeAni.iHeight-80;
	CMyBitmap* pBmp = pAni->GetFrame(nMode);
	if(!pBmp)
		return;
	if(!m_pBmpMap->Reload(pBmp))
		return;

	RECT rect = {posAni.x, posAni.y, posAni.x + _MAP_FRAME_SIZEX, posAni.y + _MAP_FRAME_SIZEY};
	const char szControlFile[] = "ani/control.ani";
	IAni* pAniBg = GameDataSetQuery()->GetDataAni(szControlFile, "MiniMapBg", EXIGENCE_IMMEDIATE, 30*1000);
	if(pAniBg)
		pAniBg->Show(0, posScr.x, posScr.y);
	IAni* pAniMask = GameDataSetQuery()->GetDataAni(szControlFile, "MiniMapMask", EXIGENCE_IMMEDIATE, 30*1000);
	if(!pAniMask)
		return;
	CMyBitmap* pBmpMask = pAniMask->GetFrame(0);
	if(!pBmpMask)
		return;
	if(!m_pMaskData)
	{
		m_nMaskWidth = pBmpMask->GetWidth();
		m_nMaskHeight = pBmpMask->GetHeight();
		pBmpMask->GetPixels(&m_pMaskData);
	}
	if(!m_pBmpShow->Compose(m_pBmpMap, pBmpMask, rect))
		return;
	RECT rectShow = {0, 0, 128, 128};
	m_pBmpShow->ShowEx(posScr.x, posScr.y, &rectShow, 128, 128);

	posScr.x -=_POS_FRAME_SIZE;
	posScr.y -=_POS_FRAME_SIZE;

	CRealmSet* pRealmSet = FeatureHubQuery()->GetRealmSet();
	if(pRealmSet)
	{
		int nAmount = (WORD)pRealmSet->GetAmount();
		for(int i = 0; i < nAmount; i ++)
		{
			CRealm* pRealm = pRealmSet->GetByIndex(i);
			if(!pRealm || pRealm->IsNoCell())
				continue;
			CMyPos posBg, posItemScr, posWorld;
			g_objGameMap.Cell2World(pRealm->GetCenter().x, pRealm->GetCenter().y, posWorld.x, posWorld.y);
			g_objGameMap.World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
			char szFile[] = "ani/MiniMap.ani";
			IAni* pItemAni = GameDataSetQuery()->GetDataAni(szFile, "Fieldcenter", EXIGENCE_NORMAL, 30*1000);
			if(!pItemAni)
				continue;
			posItemScr.x = (int)((double)(posScr.x - posAni.x) + (double)posBg.x * fScaleX);
			posItemScr.y = (int)((double)posBg.y * fScaleY + (double)(posScr.y - posAni.y));
			if(this->IsInMask(posItemScr.x, posItemScr.y, posScr.x, posScr.y))
				pItemAni->Show(0, posItemScr.x, posItemScr.y);
		}
	}

	if (pAniNpc)
	{
		int nAmount = m_setNpcInfo.size();
		for(int i = 0; i < nAmount; i ++)
		{
			NpcInfo info = m_setNpcInfo[i];
			if(info.idMapDoc == g_objGameMap.GetIDDoc())
			{
				CMyPos posNpcCell, posNpcBg, posNpcScr, posNpcWorld;
				posNpcCell = info.posNpc;

				g_objGameMap.Cell2World(posNpcCell.x, posNpcCell.y, posNpcWorld.x, posNpcWorld.y);
				g_objGameMap.World2Bg(posNpcWorld.x, posNpcWorld.y, posNpcBg.x, posNpcBg.y);

				if (info.NpcType == 1)
				{
					posNpcScr.x = posScr.x - posAni.x + posNpcBg.x * fScaleX;
					posNpcScr.y = posScr.y - posAni.y + posNpcBg.y * fScaleY;
					if(this->IsInMask(posNpcScr.x, posNpcScr.y, posScr.x, posScr.y))
						pAniNpc->Show(0, posNpcScr.x, posNpcScr.y);
				}
				else if (info.NpcType == 2)
				{
					posNpcScr.x = posScr.x - posAni.x + posNpcBg.x * fScaleX ;
					posNpcScr.y = posScr.y - posAni.y + posNpcBg.y * fScaleY ;
					if(this->IsInMask(posNpcScr.x, posNpcScr.y, posScr.x, posScr.y) && pAniTransPoint)
						pAniTransPoint->Show(0, posNpcScr.x, posNpcScr.y);
				}
			}
		}
	}
	if(pAniTransPoint)
	{
		int nAmount = RadarMarkAmount();
		for(int i = 0; i < nAmount; i ++)
		{
			RadarMarkInfo* pMark = RadarMarkByIndex(i);
			if(!pMark)
				continue;
			if(pMark->idMap != g_objGameMap.GetIDDoc())
				continue;
			CMyPos posMarkBg, posMarkScr, posMarkWorld;
			g_objGameMap.Cell2World(pMark->nPosX, pMark->nPosY, posMarkWorld.x, posMarkWorld.y);
			g_objGameMap.World2Bg(posMarkWorld.x, posMarkWorld.y, posMarkBg.x, posMarkBg.y);
			posMarkScr.x = posScr.x - posAni.x + posMarkBg.x * fScaleX ;
			posMarkScr.y = posScr.y - posAni.y + posMarkBg.y * fScaleY ;
			if(this->IsInMask(posMarkScr.x, posMarkScr.y, posScr.x, posScr.y))
			{
				if(pMark->nType == 12)
					pAniTransPoint->Show(0, posMarkScr.x, posMarkScr.y);
				if(pMark->nType == 13)
					pAniTransPoint->Show(0, posMarkScr.x, posMarkScr.y);
			}
		}
	}
	CPlayer* pPlayer  = g_objPlayerSet.GetPlayer(g_objHero.GetMate());
	if(pPlayer )
	{
		CMyPos posMateCell, posMateBg, posMateScr, posMateWorld;

		pPlayer->GetPos(posMateCell);
		g_objGameMap.Cell2World(posMateCell.x, posMateCell.y, posMateWorld.x, posMateWorld.y);
		g_objGameMap.World2Bg(posMateWorld.x, posMateWorld.y, posMateBg.x, posMateBg.y);

		IAni* pMateAni = GameDataSetQuery()->GetDataAni(szAniFile, "Mate", EXIGENCE_IMMEDIATE, 30*1000);
		if (pMateAni)
		{
			posMateScr.x = posScr.x - posAni.x + posMateBg.x * fScaleX ;
			posMateScr.y = posScr.y - posAni.y + posMateBg.y * fScaleY ;
			if(this->IsInMask(posMateScr.x, posMateScr.y, posScr.x, posScr.y))
				pMateAni->Show(0, posMateScr.x, posMateScr.y);
		}
	}
	int i;
	int nTeamMemberAmount = g_objHero.GetTeamMemberAmount();
	for(i = 0; i < nTeamMemberAmount; i ++)
	{
		TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfo(i);
		if(!pInfo)
			continue;
		if (pInfo->id == g_objHero.GetID())
			continue;

		CMyPos posTeamCell, posTeamBg, posTeamScr, posTeamWorld;
		if(!RadarTeamPos(pInfo, posTeamCell))
			continue;
		g_objGameMap.Cell2World(posTeamCell.x, posTeamCell.y, posTeamWorld.x, posTeamWorld.y);
		g_objGameMap.World2Bg(posTeamWorld.x, posTeamWorld.y, posTeamBg.x, posTeamBg.y);

		IAni* pTeamAni;
		if (i == 0)
			pTeamAni = GameDataSetQuery()->GetDataAni(szAniFile, "TeamLeader", EXIGENCE_IMMEDIATE, 30*1000);
		else
			pTeamAni = GameDataSetQuery()->GetDataAni(szAniFile, "TeamMember", EXIGENCE_IMMEDIATE, 30*1000);
		if(pTeamAni)
		{
			posTeamScr.x = posScr.x - posAni.x + posTeamBg.x * fScaleX ;
			posTeamScr.y = posScr.y - posAni.y + posTeamBg.y * fScaleY ;
			if(this->IsInMask(posTeamScr.x, posTeamScr.y, posScr.x, posScr.y))
				pTeamAni->Show(0, posTeamScr.x, posTeamScr.y);
		}
	}
	BOOL bShowTeam = true;
	if(g_objHero.GetTeamMemberAmount() == 0)
		bShowTeam = false;
	if(::TimeGet() - g_objGameMap.GetFriendBeginShow() > 3 * 1000)
		bShowTeam = false;
	if(bShowTeam)
	{
		CMyPos posTeamCell, posTeamBg, posTeamScr, posTeamWorld;

		g_objGameMap.GetFriendPos(posTeamCell);
		g_objGameMap.Cell2World(posTeamCell.x, posTeamCell.y, posTeamWorld.x, posTeamWorld.y);
		g_objGameMap.World2Bg(posTeamWorld.x, posTeamWorld.y, posTeamBg.x, posTeamBg.y);

		IAni* pTeamAni = GameDataSetQuery()->GetDataAni(szAniFile, "TeamMember", EXIGENCE_IMMEDIATE, 30*1000);
		if(pTeamAni)
		{
			posTeamScr.x = posScr.x - posAni.x + posTeamBg.x * fScaleX ;
			posTeamScr.y = posScr.y - posAni.y + posTeamBg.y * fScaleY ;

			int nFrame = 0;
			if((::TimeGet() - g_objGameMap.GetFriendBeginShow())%100 < 20)
				nFrame = 1;

			if(this->IsInMask(posTeamScr.x, posTeamScr.y, posScr.x, posScr.y))
				pTeamAni->Show(nFrame, posTeamScr.x, posTeamScr.y);
		}
	}
	int nFriendAmount = g_objHero.GetFriendAmount(0);
	for(i = 0; i < nFriendAmount; i ++)
	{
		CFriend* pFriend = g_objHero.GetFriendByIndex(i, 0);
		if(!pFriend)
			continue;
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(pFriend->GetID());
		if(!pPlayer)
			continue;

		CMyPos posFriendCell, posFriendBg, posFriendScr, posFriendWorld;
		pPlayer->GetPos(posFriendCell);
		g_objGameMap.Cell2World(posFriendCell.x, posFriendCell.y, posFriendWorld.x, posFriendWorld.y);
		g_objGameMap.World2Bg(posFriendWorld.x, posFriendWorld.y, posFriendBg.x, posFriendBg.y);

		IAni* pFriendAni = GameDataSetQuery()->GetDataAni(szAniFile, "Friend", EXIGENCE_IMMEDIATE, 30*1000);
		if(pFriendAni)
		{
			posFriendScr.x = posScr.x  - posAni.x + posFriendBg.x * fScaleX ;
			posFriendScr.y = posScr.y  - posAni.y + posFriendBg.y * fScaleY ;
			if(this->IsInMask(posFriendScr.x, posFriendScr.y, posScr.x, posScr.y))
				pFriendAni->Show(0, posFriendScr.x, posFriendScr.y);
		}
	}
	int nEnemyAmount = g_objHero.GetEnemyAmount();
	for(i = 0; i < nEnemyAmount; i ++)
	{
		CEnemy* pEnemy = g_objHero.GetEnemyByIndex(i);
		if(!pEnemy)
			continue;
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(pEnemy->GetID());
		if(!pPlayer)
			continue;

		CMyPos posEnemyCell, posEnemyBg, posEnemyScr, posEnemyWorld;
		pPlayer->GetPos(posEnemyCell);

		g_objGameMap.Cell2World(posEnemyCell.x, posEnemyCell.y, posEnemyWorld.x, posEnemyWorld.y);
		g_objGameMap.World2Bg(posEnemyWorld.x, posEnemyWorld.y, posEnemyBg.x, posEnemyBg.y);

		IAni* pEnemyAni = GameDataSetQuery()->GetDataAni("ani/Minimap.ani", "Enemy", EXIGENCE_IMMEDIATE, 30*1000);
		if(pEnemyAni)
		{
			posEnemyScr.x = posScr.x  - posAni.x + posEnemyBg.x * fScaleX ;
			posEnemyScr.y = posScr.y  - posAni.y + posEnemyBg.y * fScaleY ;
			if(this->IsInMask(posEnemyScr.x, posEnemyScr.y, posScr.x, posScr.y))
				pEnemyAni->Show(0, posEnemyScr.x, posEnemyScr.y);
		}
	}

	if(pHeroAni)
	{
		CMyPos posHeroCell, posHeroBg, posHeroScr, posHeroWorld;
		g_objHero.GetPos(posHeroCell);
		g_objGameMap.Cell2World(posHeroCell.x, posHeroCell.y, posHeroWorld.x, posHeroWorld.y);
		g_objGameMap.World2Bg(posHeroWorld.x, posHeroWorld.y, posHeroBg.x, posHeroBg.y);

		posHeroScr.x = posScr.x - posAni.x + posHeroBg.x * fScaleX ;
		posHeroScr.y = posScr.y - posAni.y + posHeroBg.y * fScaleY ;
		if(posHeroScr.x > posScr.x + 120)
			posHeroScr.x = posScr.x + 120;
		else if (posHeroScr.x < posScr.x)
			posHeroScr.x = posScr.x;
		if (posHeroScr.y < posScr.y )
			posHeroScr.y = posScr.y ;
		else if (posHeroScr.y > posScr.y + 120)
			posHeroScr.y = posScr.y + 120;
		CMyPos posShow = this->AdjustPos(posHeroScr.x, posHeroScr.y, posScr.x, posScr.y);
		pHeroAni->Show(g_objHero.GetDir(), posShow.x, posShow.y);
	}
	if(!CorpsWarQuery()->GetState()
		&& (g_objGameMap.GetType() & 0x80))
	{
		int nAmount = (WORD)CorpsWarQuery()->GetMemberAmount();
		for(int i = 0; i < nAmount; i ++)
		{
			CORPSWAR_MEMBER* pInfo = CorpsWarQuery()->GetMemberByIndex(i);
			if(!pInfo)
				continue;
			if(pInfo->id == g_objHero.GetID())
				continue;
			CMyPos posBg, posInfoScr, posWorld;
			g_objGameMap.Cell2World(pInfo->dwPosX, pInfo->dwPosY, posWorld.x, posWorld.y);
			g_objGameMap.World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
			IAni* pInfoAni = GameDataSetQuery()->GetDataAni(szAniFile, "cominarms", EXIGENCE_IMMEDIATE, 30*1000);
			if(!pInfoAni)
				continue;
			posInfoScr.x = posScr.x - posAni.x + posBg.x * fScaleX;
			posInfoScr.y = posScr.y - posAni.y + posBg.y * fScaleY;
			if(this->IsInMask(posInfoScr.x, posInfoScr.y, posScr.x, posScr.y))
				pInfoAni->Show(0, posInfoScr.x, posInfoScr.y);
		}
	}
	for(int i = 0; i < g_objHero.GetSchoolMemberAmount(); i ++)
	{
		CSchoolMember* pMember = g_objHero.GetSchoolMemberByIndex(i);
		if(!pMember || !pMember->GetStatus() || !pMember->GetData68())
			continue;
		CMyPos posBg, posMemberScr, posWorld;
		CMyPos posCell = {(int)pMember->GetData4C(), (int)pMember->GetData50()};
		g_objGameMap.Cell2World(posCell.x, posCell.y, posWorld.x, posWorld.y);
		g_objGameMap.World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
		IAni* pMemberAni;
		if(pMember->GetRelation() == 4)
			pMemberAni = GameDataSetQuery()->GetDataAni(szAniFile, "Teacher", EXIGENCE_IMMEDIATE, 30*1000);
		else if(pMember->GetRelation() == 8)
			pMemberAni = GameDataSetQuery()->GetDataAni(szAniFile, "Disciple", EXIGENCE_IMMEDIATE, 30*1000);
		else
			continue;
		if(!pMemberAni)
			continue;
		posMemberScr.x = posScr.x - posAni.x + posBg.x * fScaleX;
		posMemberScr.y = posScr.y - posAni.y + posBg.y * fScaleY;
		if(this->IsInMask(posMemberScr.x, posMemberScr.y, posScr.x, posScr.y))
			pMemberAni->Show(0, posMemberScr.x, posMemberScr.y);
	}
}

void CRadar::ShowBigMap(CMyPos posScr, OBJID idMap, CMySize sizeDlgBg)
{
	const char szAniFile[] = "ani/MiniMap.ani";
	char szAniName[256] = "";
	sprintf(szAniName, "%u", idMap);
	IAni* pAni = GameDataSetQuery()->GetDataAni(szAniFile, szAniName);
	IAni* pHeroAni = GameDataSetQuery()->GetDataAni(szAniFile, "Hero");
	IAni* pAniLeader = GameDataSetQuery()->GetDataAni(szAniFile, "TeamLeader");
	IAni* pAniNpc = GameDataSetQuery()->GetDataAni(szAniFile, "Npc");
	IAni* pAniTransPoint = GameDataSetQuery()->GetDataAni(szAniFile,"TransPoint");

	if(!pAni)
		return;
	if(pAni->GetFrameAmount() != 3)
		return;
	CMySize sizeAni;
	sizeAni = pAni->GetSize((UINT)2);

	if (sizeAni.iWidth < sizeDlgBg.iWidth)
	{
		posScr.x = posScr.x + (sizeDlgBg.iWidth - sizeAni.iWidth)/2;
	}
	if (sizeAni.iHeight<sizeDlgBg.iHeight)
	{
		posScr.y = posScr.y + (sizeDlgBg.iHeight - sizeAni.iHeight)/2;
	}

	CMyPos posScreenCenter;
	posScreenCenter.x = CMyBitmap::GetScreenWidth()/2;
	posScreenCenter.y = CMyBitmap::GetScreenHeight()/2;
	CMyPos posWorldCenter;
	g_objGameMap.Screen2World(posScreenCenter.x, posScreenCenter.y,
		posWorldCenter.x, posWorldCenter.y);
	CMyPos posBgCenter;
	g_objGameMap.World2Bg(posWorldCenter.x, posWorldCenter.y, posBgCenter.x, posBgCenter.y);

	CMySize sizeBg;
	g_objGameMap.GetBgSize(sizeBg);

	float fScaleX = (float)sizeAni.iWidth / sizeBg.iWidth;
	float fScaleY = (float)sizeAni.iHeight / sizeBg.iHeight;

	CMyPos posAniCenter;
	posAniCenter.x = posBgCenter.x * fScaleX;
	posAniCenter.y = posBgCenter.y * fScaleY;

	CMyBitmap* pBmp = pAni->GetFrame(2);
	if(!pBmp)
		return;

	CMyPos posAni;
	posAni.x = posAniCenter.x - sizeDlgBg.iWidth/2;
	posAni.y = posAniCenter.y - sizeDlgBg.iHeight/2;

	if(posAni.x > sizeAni.iWidth-sizeDlgBg.iWidth )
		posAni.x = sizeAni.iWidth-sizeDlgBg.iWidth;
	if(posAni.x < 0)
		posAni.x = 0;
	if(posAni.y >   sizeAni.iHeight-sizeDlgBg.iHeight)
		posAni.y =   sizeAni.iHeight-sizeDlgBg.iHeight;
	if(posAni.y < 0)
		posAni.y = 0;

	RECT rect ;
	rect.left = posAni.x;
	rect.top =  posAni.y;
	if (sizeDlgBg.iWidth > sizeAni.iWidth)
		rect.right = posAni.x + sizeAni.iWidth;
	else
		rect.right = posAni.x + sizeDlgBg.iWidth;
	if (sizeDlgBg.iHeight > sizeAni.iHeight)
		rect.bottom = posAni.y + sizeAni.iHeight;
	else
		rect.bottom = posAni.y + sizeDlgBg.iHeight;

	pBmp->ShowEx(posScr.x, posScr.y, &rect, rect.right - rect.left, rect.bottom - rect.top);

	posScr.x -=_POS_FRAME_SIZE;
	posScr.y -=_POS_FRAME_SIZE;
	CMyPos posWorldLeft = {0, 0};

	CRealmSet* pRealmSet = FeatureHubQuery()->GetRealmSet();
	if(pRealmSet)
	{
		int nAmount = (WORD)pRealmSet->GetAmount();
		for(int i = 0; i < nAmount; i ++)
		{
			CRealm* pRealm = pRealmSet->GetByIndex(i);
			if(!pRealm || pRealm->IsNoCell())
				continue;
			CMyPos posBg, posItemScr, posWorld;
			g_objGameMap.Cell2World(pRealm->GetCenter().x, pRealm->GetCenter().y, posWorld.x, posWorld.y); posWorldLeft = posWorld;
			g_objGameMap.World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
			char szFile[] = "ani/MiniMap.ani";
			IAni* pItemAni = GameDataSetQuery()->GetDataAni(szFile, "Fieldcenter", EXIGENCE_NORMAL, 30*1000);
			if(!pItemAni)
				continue;
			posItemScr.x = (int)((double)(posScr.x - posAni.x) + (double)posBg.x * fScaleX);
			posItemScr.y = (int)((double)posBg.y * fScaleY + (double)(posScr.y - posAni.y));
			if(posItemScr.x > posScr.x && posItemScr.y > posScr.y
				&& posItemScr.x < posScr.x + sizeDlgBg.iWidth
				&& posItemScr.y < posScr.y + sizeDlgBg.iHeight)
				pItemAni->Show(0, posItemScr.x, posItemScr.y);
		}
	}

	if (pAniNpc)
	{
		int nAmount = m_setNpcInfo.size();
		for(int i = 0; i < nAmount; i ++)
		{
			NpcInfo info = m_setNpcInfo[i];
			if(info.idMapDoc == g_objGameMap.GetIDDoc())
			{
				CMyPos posNpcCell, posNpcBg, posNpcScr, posNpcWorld;
				CMySize sizeAni;
				posNpcCell = info.posNpc;

				g_objGameMap.Cell2World(posNpcCell.x, posNpcCell.y, posNpcWorld.x, posNpcWorld.y);
				g_objGameMap.World2Bg(posNpcWorld.x, posNpcWorld.y, posNpcBg.x, posNpcBg.y); posWorldLeft = posNpcBg;

				if (info.NpcType == 1)
				{
					sizeAni = pAniNpc->GetSize((UINT)0);
					posNpcScr.x = posScr.x - posAni.x + posNpcBg.x * fScaleX ;
					posNpcScr.y = posScr.y - posAni.y + posNpcBg.y * fScaleY ;
					if(posNpcScr.x > posScr.x && posNpcScr.y > posScr.y
						&& posNpcScr.x < posScr.x + sizeDlgBg.iWidth
						&& posNpcScr.y < posScr.y + sizeDlgBg.iHeight
						)
						pAniNpc->Show(0, posNpcScr.x, posNpcScr.y);
				}
				else if (info.NpcType == 2 && pAniTransPoint)
				{
					sizeAni = pAniTransPoint->GetSize((UINT)0);
					posNpcScr.x = posScr.x - posAni.x + posNpcBg.x * fScaleX ;
					posNpcScr.y = posScr.y - posAni.y + posNpcBg.y * fScaleY ;
					if(posNpcScr.x > posScr.x && posNpcScr.y > posScr.y
						&& posNpcScr.x < posScr.x + sizeDlgBg.iWidth
						&& posNpcScr.y < posScr.y + sizeDlgBg.iHeight
						)
						pAniTransPoint->Show(0, posNpcScr.x, posNpcScr.y);
				}
			}
		}
	}
	if(pAniTransPoint)
	{
		int nAmount = RadarMarkAmount();
		for(int i = 0; i < nAmount; i ++)
		{
			RadarMarkInfo* pMark = RadarMarkByIndex(i);
			if(!pMark)
				continue;
			if(pMark->idMap != g_objGameMap.GetIDDoc())
				continue;
			CMyPos posMarkBg, posMarkScr, posMarkWorld;
			g_objGameMap.Cell2World(pMark->nPosX, pMark->nPosY, posMarkWorld.x, posMarkWorld.y); posWorldLeft = posMarkWorld;
			g_objGameMap.World2Bg(posMarkWorld.x, posMarkWorld.y, posMarkBg.x, posMarkBg.y);
			CMySize sizeMark = pAniTransPoint->GetSize((UINT)0);
			posMarkScr.x = posScr.x - posAni.x + posMarkBg.x * fScaleX ;
			posMarkScr.y = posScr.y - posAni.y + posMarkBg.y * fScaleY ;
			if(posMarkScr.x > posScr.x && posMarkScr.y > posScr.y
				&& posMarkScr.x < posScr.x + sizeDlgBg.iWidth
				&& posMarkScr.y < posScr.y + sizeDlgBg.iHeight
				)
			{
				if(pMark->nType == 12)
					pAniTransPoint->Show(0, posMarkScr.x, posMarkScr.y);
				if(pMark->nType == 13)
					pAniTransPoint->Show(0, posMarkScr.x, posMarkScr.y);
			}
		}
	}
	CPlayer* pPlayer  = g_objPlayerSet.GetPlayer(g_objHero.GetMate());
	if(pPlayer )
	{
		CMyPos posMateCell, posMateBg, posMateScr, posMateWorld;

		pPlayer->GetPos(posMateCell);
		g_objGameMap.Cell2World(posMateCell.x, posMateCell.y, posMateWorld.x, posMateWorld.y); posWorldLeft = posMateWorld;
		g_objGameMap.World2Bg(posMateWorld.x, posMateWorld.y, posMateBg.x, posMateBg.y);

		IAni* pMateAni = GameDataSetQuery()->GetDataAni(szAniFile, "Mate", EXIGENCE_IMMEDIATE, 30*1000);
		if (pMateAni)
		{
			posMateScr.x = posScr.x - posAni.x + posMateBg.x * fScaleX ;
			posMateScr.y = posScr.y - posAni.y + posMateBg.y * fScaleY;

			if(posMateScr.x > posScr.x && posMateScr.y > posScr.y
				&& posMateScr.x < posScr.x + sizeDlgBg.iWidth
				&& posMateScr.y < posScr.y + sizeDlgBg.iHeight
				)
				pMateAni->Show(0, posMateScr.x, posMateScr.y);
		}
	}
	int i;
	int nTeamMemberAmount = g_objHero.GetTeamMemberAmount();
	for(i = 0; i < nTeamMemberAmount; i ++)
	{
		TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfo(i);
		if(!pInfo)
			continue;
		if(pInfo->id == g_objHero.GetID())
			continue;

		CMyPos posTeamCell, posTeamBg, posTeamScr, posTeamWorld;
		if(!RadarTeamPos(pInfo, posTeamCell))
			continue;

		g_objGameMap.Cell2World(posTeamCell.x, posTeamCell.y, posTeamWorld.x, posTeamWorld.y); posWorldLeft = posTeamWorld;
		g_objGameMap.World2Bg(posTeamWorld.x, posTeamWorld.y, posTeamBg.x, posTeamBg.y);

		IAni* pTeamAni;

		if (i == 0)
			pTeamAni = GameDataSetQuery()->GetDataAni(szAniFile, "TeamLeader", EXIGENCE_IMMEDIATE, 30*1000);
		else
			pTeamAni = GameDataSetQuery()->GetDataAni(szAniFile, "TeamMember", EXIGENCE_IMMEDIATE, 30*1000);
		if(pTeamAni)
		{
			posTeamScr.x = posScr.x - posAni.x + posTeamBg.x * fScaleX ;
			posTeamScr.y = posScr.y - posAni.y + posTeamBg.y * fScaleY ;
			if(posTeamScr.x > posScr.x && posTeamScr.y > posScr.y
				&& posTeamScr.x < posScr.x + sizeDlgBg.iWidth
				&& posTeamScr.y < posScr.y + sizeDlgBg.iHeight
				)
				pTeamAni->Show(0, posTeamScr.x, posTeamScr.y);
		}
	}

	BOOL bShowTeam = true;
	if(g_objHero.GetTeamMemberAmount() == 0)
		bShowTeam = false;
	if(::TimeGet() - g_objGameMap.GetFriendBeginShow() > 3 * 1000)
		bShowTeam = false;
	if(bShowTeam)
	{
		CMyPos posTeamCell, posTeamBg, posTeamScr, posTeamWorld;

		g_objGameMap.GetFriendPos(posTeamCell);
		g_objGameMap.Cell2World(posTeamCell.x, posTeamCell.y, posTeamWorld.x, posTeamWorld.y); posWorldLeft = posTeamWorld;
		g_objGameMap.World2Bg(posTeamWorld.x, posTeamWorld.y, posTeamBg.x, posTeamBg.y);

		IAni* pTeamAni = GameDataSetQuery()->GetDataAni(szAniFile, "TeamMember", EXIGENCE_IMMEDIATE, 30*1000);
		if(pTeamAni)
		{
			posTeamScr.x = posScr.x - posAni.x + posTeamBg.x * fScaleX ;
			posTeamScr.y = posScr.y - posAni.y + posTeamBg.y * fScaleY ;

			int nFrame = 0;
			if((::TimeGet() - g_objGameMap.GetFriendBeginShow())%100 < 20)
				nFrame = 1;

			if(posTeamScr.x > posScr.x && posTeamScr.y > posScr.y
				&& posTeamScr.x < posScr.x +  sizeDlgBg.iWidth
				&& posTeamScr.y < posScr.y + sizeDlgBg.iHeight )
				pTeamAni->Show(nFrame, posTeamScr.x, posTeamScr.y);
		}
	}
	int nFriendAmount = g_objHero.GetFriendAmount(0);
	for(i = 0; i < nFriendAmount; i ++)
	{
		CFriend* pFriend = g_objHero.GetFriendByIndex(i, 0);
		if(!pFriend)
			continue;
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(pFriend->GetID());
		if(!pPlayer)
			continue;

		CMyPos posFriendCell, posFriendBg, posFriendScr, posFriendWorld;
		pPlayer->GetPos(posFriendCell);
		g_objGameMap.Cell2World(posFriendCell.x, posFriendCell.y, posFriendWorld.x, posFriendWorld.y); posWorldLeft = posFriendWorld;
		g_objGameMap.World2Bg(posFriendWorld.x, posFriendWorld.y, posFriendBg.x, posFriendBg.y);

		IAni* pFriendAni = GameDataSetQuery()->GetDataAni(szAniFile, "Friend", EXIGENCE_IMMEDIATE, 30*1000);
		if(pFriendAni)
		{
			posFriendScr.x = posScr.x  - posAni.x + posFriendBg.x * fScaleX ;
			posFriendScr.y = posScr.y  - posAni.y + posFriendBg.y * fScaleY ;

			if(posFriendScr.x > posScr.x && posFriendScr.y > posScr.y
				&& posFriendScr.x < posScr.x + sizeDlgBg.iWidth
				&& posFriendScr.y < posScr.y + sizeDlgBg.iHeight
				)
				pFriendAni->Show(0, posFriendScr.x, posFriendScr.y);
		}
	}
	int nEnemyAmount = g_objHero.GetEnemyAmount();
	for(i = 0; i < nEnemyAmount; i ++)
	{
		CEnemy* pEnemy = g_objHero.GetEnemyByIndex(i);
		if(!pEnemy)
			continue;
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(pEnemy->GetID());
		if(!pPlayer)
			continue;

		CMyPos posEnemyCell, posEnemyBg, posEnemyScr, posEnemyWorld;
		pPlayer->GetPos(posEnemyCell);

		g_objGameMap.Cell2World(posEnemyCell.x, posEnemyCell.y, posEnemyWorld.x, posEnemyWorld.y); posWorldLeft = posEnemyWorld;
		g_objGameMap.World2Bg(posEnemyWorld.x, posEnemyWorld.y, posEnemyBg.x, posEnemyBg.y);

		IAni* pEnemyAni = GameDataSetQuery()->GetDataAni(szAniFile, "Enemy", EXIGENCE_IMMEDIATE, 30*1000);
		if(pEnemyAni)
		{
			posEnemyScr.x = posScr.x  - posAni.x + posEnemyBg.x * fScaleX ;
			posEnemyScr.y = posScr.y  - posAni.y + posEnemyBg.y * fScaleY ;

			if(posEnemyScr.x > posScr.x && posEnemyScr.y > posScr.y
				&& posEnemyScr.x < posScr.x + sizeDlgBg.iWidth
				&& posEnemyScr.y < posScr.y + sizeDlgBg.iHeight
				)
				pEnemyAni->Show(0, posEnemyScr.x, posEnemyScr.y);
		}
	}

	if(pHeroAni)
	{
		CMyPos posHeroCell, posHeroBg, posHeroScr, posHeroWorld;
		g_objHero.GetPos(posHeroCell);
		g_objGameMap.Cell2World(posHeroCell.x, posHeroCell.y, posHeroWorld.x, posHeroWorld.y); posWorldLeft = posHeroWorld;
		g_objGameMap.World2Bg(posHeroWorld.x, posHeroWorld.y, posHeroBg.x, posHeroBg.y);

		posHeroScr.x = posScr.x - posAni.x + posHeroBg.x * fScaleX ;
		posHeroScr.y = posScr.y - posAni.y + posHeroBg.y * fScaleY ;

		CMySize sizeMap;
		sizeMap = pAni->GetSize((UINT)2);
		if(posHeroScr.x > posScr.x + sizeMap.iWidth - _POS_FRAME_SIZE)
			posHeroScr.x = posScr.x + sizeMap.iWidth - _POS_FRAME_SIZE;
		else if (posHeroScr.x < posScr.x)
			posHeroScr.x = posScr.x;
		if (posHeroScr.y < posScr.y )
			posHeroScr.y = posScr.y ;
		else if (posHeroScr.y > posScr.y + sizeMap.iHeight - _POS_FRAME_SIZE)
			posHeroScr.y = posScr.y + sizeMap.iHeight - _POS_FRAME_SIZE;
		pHeroAni->Show(g_objHero.GetDir(), posHeroScr.x, posHeroScr.y);
	}
	if(!CorpsWarQuery()->GetState()
		&& (g_objGameMap.GetType() & 0x80))
	{
		int nAmount = (WORD)CorpsWarQuery()->GetMemberAmount();
		for(int i = 0; i < nAmount; i ++)
		{
			CORPSWAR_MEMBER* pInfo = CorpsWarQuery()->GetMemberByIndex(i);
			if(!pInfo)
				continue;
			if(pInfo->id == g_objHero.GetID())
				continue;
			CMyPos posBg, posInfoScr, posWorld;
			g_objGameMap.Cell2World(pInfo->dwPosX, pInfo->dwPosY, posWorld.x, posWorld.y); posWorldLeft = posWorld;
			g_objGameMap.World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
			IAni* pInfoAni = GameDataSetQuery()->GetDataAni(szAniFile, "cominarms", EXIGENCE_IMMEDIATE, 30*1000);
			if(!pInfoAni)
				continue;
			posInfoScr.x = posScr.x - posAni.x + posBg.x * fScaleX;
			posInfoScr.y = posScr.y - posAni.y + posBg.y * fScaleY;
			if(posInfoScr.x > posScr.x && posInfoScr.y > posScr.y
				&& posInfoScr.x < posScr.x + sizeDlgBg.iWidth
				&& posInfoScr.y < posScr.y + sizeDlgBg.iHeight)
				pInfoAni->Show(0, posInfoScr.x, posInfoScr.y);
		}
	}
	CMyPos posMemberScr = posWorldLeft;
	for(int i = 0; i < g_objHero.GetSchoolMemberAmount(); i ++)
	{
		CSchoolMember* pMember = g_objHero.GetSchoolMemberByIndex(i);
		if(!pMember || !pMember->GetStatus() || !pMember->GetData68())
			continue;
		CMyPos posBg, posWorld;
		CMyPos posCell = {(int)pMember->GetData4C(), (int)pMember->GetData50()};
		g_objGameMap.Cell2World(posCell.x, posCell.y, posWorld.x, posWorld.y);
		g_objGameMap.World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
		IAni* pMemberAni = NULL;
		if(pMember->GetRelation() == 4)
			pMemberAni = GameDataSetQuery()->GetDataAni(szAniFile, "Teacher", EXIGENCE_IMMEDIATE, 30*1000);
		else if(pMember->GetRelation() == 8)
			pMemberAni = GameDataSetQuery()->GetDataAni(szAniFile, "Disciple", EXIGENCE_IMMEDIATE, 30*1000);
		if(pMemberAni)
		{
			posMemberScr.x = posScr.x - posAni.x + posBg.x * fScaleX;
			posMemberScr.y = posScr.y - posAni.y + posBg.y * fScaleY;
			if(posMemberScr.x > posScr.x && posMemberScr.y > posScr.y
				&& posMemberScr.x < posScr.x + sizeDlgBg.iWidth
				&& posMemberScr.y < posScr.y + sizeDlgBg.iHeight)
				pMemberAni->Show(0, posMemberScr.x, posMemberScr.y);
		}
		CMyPos posMouse;
		::MouseCheck(posMouse.x, posMouse.y);
		if(abs(posMouse.x - posMemberScr.x) > 10 || abs(posMouse.y - posMemberScr.y) > 10)
			continue;
		DWORD dwColor = strtol(GameDataSetQuery()->GetStr(161181), NULL, 16);
		if(!dwColor)
			dwColor = 0xffffff;
		CMySize sizeFont;
		CMyBitmap::GetFontSize(sizeFont);
		char szText[256] = "";
		int nPosY = posMouse.y - sizeFont.iHeight*3;
		int nLine = sizeFont.iHeight*3/2;
		int nPosX = posMouse.x - 50;
		if(pMember->GetRelation() == 4)
			sprintf(szText, GameDataSetQuery()->GetStr(161178), pMember->GetName());
		else if(pMember->GetRelation() == 8)
			sprintf(szText, GameDataSetQuery()->GetStr(161179), pMember->GetName());
		TipInfo info;
		info.nPosX = nPosX;
		info.nPosY = nPosY;
		info.dwColor = dwColor;
		info.strText = szText;
		m_setTipInfo.push_back(info);
		sprintf(szText, GameDataSetQuery()->GetStr(161180), posCell.x, posCell.y);
		info.nPosX = nPosX;
		info.nPosY = nPosY + nLine;
		info.strText = szText;
		info.dwColor = dwColor;
		m_setTipInfo.push_back(info);
	}
}
void CRadar::ShowTip()
{
	for(UINT i = 0; i < m_setTipInfo.size(); i ++)
		CMyBitmap::ShowString(m_setTipInfo[i].nPosX, m_setTipInfo[i].nPosY, m_setTipInfo[i].dwColor, m_setTipInfo[i].strText.c_str());
	m_setTipInfo.clear();
}
