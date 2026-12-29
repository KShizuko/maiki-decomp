#include "FeatureHub.h"
#include "AllMsg.h"
#include "MsgDataArray.h"
#include "Hero.h"
#include "Item.h"
#include "Realm.h"
#include "PotencyShare.h"
#include "SchoolMember.h"
#include "3DGameMap.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "GamePlayerSet.h"
#include "Friend.h"
#include "RecordMap.h"
#include "Instruct.h"
#include "MyGameDataImp.h"
#include "Msg1032.h"
#include "CastleManager.h"
#include "3DRoleDataEx.h"
#include <time.h>
#include <wininet.h>
#include <process.h>
#include <stdlib.h>
#include <math.h>
#include <algorithm>
#include <new>

static CFeatureHub*	s_pFeatureHub	=NULL;
static char	s_szQueryIpUrl83[256];
static char	s_szQueryIpUrl84[256];

CFeatureHub::CFeatureHub()
	: m_pRealmSet(NULL), m_dwData1C(1)
	, m_ucData4B0(0)
{
	this->CFeatureHub::Reset();
}

CFeatureHub::~CFeatureHub()
{
	if (m_pRealmSet)
		delete m_pRealmSet;
	m_pRealmSet	=NULL;

	m_set208.erase(m_set208.begin(), m_set208.end());
	this->CFeatureHub::ClearMember();
	this->ClearItem294();
	for (int i = 0; i < 5; i++)
		this->CFeatureHub::ClearSeized(i);
}

IFeatureHub* CFeatureHub::GetInstance()
{
	if (!s_pFeatureHub)
		s_pFeatureHub	=new (std::nothrow) CFeatureHub;
	return s_pFeatureHub;
}

IFeatureHub* FeatureHubQuery()
{
	return CFeatureHub::GetInstance();
}

void CFeatureHub::Destroy()
{
	delete s_pFeatureHub;
	s_pFeatureHub	=NULL;
}

void FeatureHubDestroy()
{
	CFeatureHub::Destroy();
}

void CFeatureHub::Reset()
{
	m_dwData5B8	=0;
	m_dwData5BC	=0;
	m_bFlag04	=false;
	m_setEntry08.clear();
	m_i64Data20	=0;
	m_setEntry28.clear();
	m_nData4C	=99999;
	m_dwData50	=0;
	m_nData54	=0;
	m_set3C.clear();
	m_dwData68	=0;
	m_nData38	=0;
	m_dwDataE8	=0;
	m_dwDataEC	=0;
	m_dwDataF0	=0;
	m_nIdleX	=0;
	m_nIdleY	=0;
	m_dwResetTime	=::TimeGet();
	m_dwData158	=0;
	m_bFlag134	=false;
	m_dwData138	=0;
	m_dwMsgRestart	=0;
	m_dwMsgTime	=0;
	m_dwData368	=0;

	m_nData150	=strtol(GameDataSetQuery()->GetStr(161283), NULL, 10);
	if (m_nData150 == 0)
		m_nData150	=200;
	m_nData154	=strtol(GameDataSetQuery()->GetStr(161284), NULL, 10);
	if (m_nData154 == 0)
		m_nData154	=200;
	m_nData3D4	=strtol(GameDataSetQuery()->GetStr(161586), NULL, 10);
	if (m_nData3D4 == 0)
		m_nData3D4	=10000;
	m_nData3D8	=strtol(GameDataSetQuery()->GetStr(161587), NULL, 10);
	if (m_nData3D8 == 0)
		m_nData3D8	=10000;

	this->ResetMember();
	m_nData15C	=-1;
	m_dwData160	=0;
	m_dwData164	=0;
	m_dwData168	=0;
	m_set16C.clear();
	m_ucData19C	=0;
	m_set1A8.clear();
	m_dwData1A0	=0;
	m_dwData1A4	=0;
	m_dwData1B8	=0;
	m_dwData1F0	=0;
	m_dwData1EC	=0;
	m_set1BC.clear();
	m_dwData204	=0;
	m_nData218	=-1;
	m_dwData22C	=0;
	m_dwData230	=0;
	this->ClearEntry1F4();
	this->InitColor21C();
	m_set254.clear();
	m_set284.clear();
	m_set294.clear();
	m_set2C4.clear();
	m_set2F8.clear();
	m_dwData360	=0;
	m_dwData308	=0;
	m_dwData2F4	=0;
	m_dwData30C	=0;
	m_dwData310	=0;
	m_dwData358	=0;
	m_dwData364	=0;
	m_dwData36C	=0;
	m_set328.clear();
	m_dwData370	=0;
	m_dwData394	=0;
	m_dwData398	=0;
	m_ucData39C	=0;
	m_dwData3A0	=0;
	m_dwData3A4	=0;
	m_str3A8	="";
	m_dwData3B8	=0;
	m_dwData3BC	=0;
	m_dwData3D0	=0;
	m_setAdvert.clear();
	for (int i = 0; i < 3; i++)
	{
		m_infoBoard[i].id		=0;
		m_infoBoard[i].nData4	=-1;
		m_infoBoard[i].str18	="";
		m_infoBoard[i].str8		="";
	}
	m_infoAuction.Reset();
	m_str3C0	="";
	m_dwData4B4	=0;
	m_str4B8	="";
	m_pItem5C0	=NULL;
}

void CFeatureHub::Process()
{
	if (m_pRealmSet)
		m_pRealmSet->Process();
	this->ProcessHelp();
	DWORD dwNow	=::TimeGet();
	if (m_dwMsgRestart)
	{
		m_dwMsgRestart	=0;
		m_dwMsgTime	=::TimeGet();
	}
	if (dwNow - m_dwMsgTime < 8000)
		g_objGameMsg.AddMsg(m_strMsg.c_str());
	g_objHero.ProcessLunarMagic();
}

void CFeatureHub::SetFlag04(bool bFlag)
{
	m_bFlag04	=bFlag;
}

bool CFeatureHub::GetFlag04()
{
	return m_bFlag04;
}

void CFeatureHub::SetEntry08(OBJID id, DWORD dwData4, BOOL bData8)
{
	for (VECTOR_FEATUREHUB_ENTRY08::iterator it = m_setEntry08.begin(); it != m_setEntry08.end(); it++)
	{
		if (it->id == id)
		{
			it->bData8	=bData8;
			it->dwData4	=dwData4;
			return;
		}
	}
	FEATUREHUB_ENTRY08 info;
	info.id		=id;
	info.dwData4	=dwData4;
	info.bData8	=bData8;
	m_setEntry08.push_back(info);
}

void CFeatureHub::DelEntry08(OBJID id)
{
	for (VECTOR_FEATUREHUB_ENTRY08::iterator it = m_setEntry08.begin(); it != m_setEntry08.end(); it++)
	{
		if (it->id == id)
		{
			m_setEntry08.erase(it);
			return;
		}
	}
}

void CFeatureHub::DelEntry08Marked()
{
	VECTOR_FEATUREHUB_ENTRY08::iterator it = m_setEntry08.begin();
	while (it != m_setEntry08.end())
	{
		if (it->bData8)
			it	=m_setEntry08.erase(it);
		else
			it++;
	}
}

int CFeatureHub::GetEntry08Amount()
{
	return m_setEntry08.size();
}

FEATUREHUB_ENTRY08* CFeatureHub::GetEntry08ByIndex(USHORT usIndex)
{
	if (usIndex >= m_setEntry08.size())
		return NULL;
	return &m_setEntry08[usIndex];
}

CRealmSet* CFeatureHub::GetRealmSet()
{
	if (!m_pRealmSet)
		m_pRealmSet	=new (std::nothrow) CRealmSet;
	return m_pRealmSet;
}

void CFeatureHub::SendName174(const char* pszName, DWORD dwData)
{
	CMsgName msg;
	if (msg.Create(NAMEACT_174, pszName, dwData))
		msg.Send();
}

void CFeatureHub::Send1032_6B()
{
	CMsg1032 msg;
	if (msg.Create(0x6B, 0, 0))
		msg.Send();
}

bool CFeatureHub::IsDataA0AbovePotency()
{
	if (m_nDataA0 <= 0)
		return false;
	int nPotency	=0;
	CPotencyShare* pShare	=g_objHero.QueryPotencyShare();
	if (pShare)
		nPotency	=pShare->GetPotency();
	if (m_nDataA0 > nPotency)
		return true;
	return false;
}

int CFeatureHub::GetDataA0()
{
	return m_nDataA0;
}

BOOL CFeatureHub::HasDataD4()
{
	if (m_nDataD4 > 0 || m_nDataD8 > 0 || m_nDataDC >= 100)
		return 1;
	return 0;
}

void CFeatureHub::GetDataD4(int* pnDataD4, int* pnDataD8, float* pfDataDC)
{
	*pnDataD4	=m_nDataD4;
	*pnDataD8	=m_nDataD8;
	*pfDataDC	=(float)(m_nDataDC * (double)0.01f);
}

void CFeatureHub::Send1032Query(int nMode, DWORD dwData1, DWORD dwData2)
{
	CMsg1032 msg;
	BOOL bBuilt = false;
	if (nMode == 0)
		bBuilt = msg.Create(0x64, 0, 0);
	else if (nMode == 1)
		bBuilt = msg.Create(0x65, 0, 0);
	else if (nMode == 2)
		bBuilt = msg.Create(0x66, 1, 0, 0, 0, dwData1, dwData2);
	if (bBuilt)
		msg.Send();
}

void CFeatureHub::ResetMember()
{
	m_dwData9C	=0;
	m_nDataA0	=-1;
	this->ClearMember();
	m_nDataD4	=0;
	m_nDataD8	=0;
	m_nDataDC	=0;
	m_dwDataE4	=0;
}

void CFeatureHub::ClearMember()
{
	this->ClearMemberA4();
	this->ClearMemberB4();
	this->ClearMemberC4();
}

int CFeatureHub::CountMemberA4(int nMode)
{
	int nCount	=0;
	if (nMode == 0)
	{
		for (VECTOR_FEATUREHUB_MEMBER::iterator it = m_setMemberA4.begin(); it != m_setMemberA4.end(); it++)
		{
			if (!(fabs((*it)->fData20) <= 1e-6f))
				nCount++;
		}
	}
	else if (nMode == 1)
	{
		for (VECTOR_FEATUREHUB_MEMBER::iterator it = m_setMemberA4.begin(); it != m_setMemberA4.end(); it++)
		{
			if ((*it)->nData28 > 0 && (*it)->nData1C != 16)
				nCount++;
		}
	}
	else if (nMode == 2)
	{
		for (VECTOR_FEATUREHUB_MEMBER::iterator it = m_setMemberA4.begin(); it != m_setMemberA4.end(); it++)
		{
			if (!(fabs((*it)->fData24) <= 1e-6f))
				nCount++;
		}
	}
	return nCount;
}

void CFeatureHub::SumMemberA4(float* pfData20, int* pnData28, float* pfData24)
{
	*pfData20	=0;
	*pnData28	=0;
	*pfData24	=0;
	int i;
	for (i = 0; i < (int)m_setMemberA4.size(); i++)
		*pfData20	+=m_setMemberA4[i]->fData20;
	for (i = 0; i < (int)m_setMemberA4.size(); i++)
		*pnData28	+=m_setMemberA4[i]->nData28;
	for (i = 0; i < (int)m_setMemberA4.size(); i++)
		*pfData24	+=m_setMemberA4[i]->fData24;
}

FEATUREHUB_MEMBER* CFeatureHub::GetSortedMemberA4(int nMode, int nIndex)
{
	if (nIndex < 0 || (DWORD)nIndex >= m_setMemberA4.size())
		return NULL;
	if (nIndex == 0)
	{
		if (nMode == 0)
			std::sort(m_setMemberA4.begin(), m_setMemberA4.end(), FEATUREHUB_GREATER20());
		else if (nMode == 1)
			std::sort(m_setMemberA4.begin(), m_setMemberA4.end(), FEATUREHUB_GREATER28());
		else if (nMode == 2)
			std::sort(m_setMemberA4.begin(), m_setMemberA4.end(), FEATUREHUB_GREATER24());
	}
	return m_setMemberA4[nIndex];
}

void CFeatureHub::AddMemberA4(FEATUREHUB_MEMBER* pMember)
{
	if (!pMember)
		return;
	bool bFound	=false;
	for (int i = 0; i < (int)m_setMemberA4.size(); i++)
	{
		FEATUREHUB_MEMBER* p	=m_setMemberA4[i];
		if (p && p->id == pMember->id)
		{
			p->bOnline	=pMember->bOnline;
			p->dwData4	=pMember->dwData4;
			p->fData20	=pMember->fData20;
			p->nData28	=pMember->nData28;
			p->fData24	=pMember->fData24;
			bFound	=true;
		}
	}
	if (!bFound)
		m_setMemberA4.push_back(pMember);
}

void CFeatureHub::ResetMemberB4()
{
	m_setMemberB4.clear();
	CMsg1032 msg;
	if (msg.Create(0x67, 0, 0))
		msg.Send();
}

int CFeatureHub::CountMemberB4(int nMode)
{
	int nCount	=0;
	if (nMode == 0)
	{
		for (VECTOR_FEATUREHUB_MEMBER::iterator it = m_setMemberB4.begin(); it != m_setMemberB4.end(); it++)
		{
			if (!(fabs((*it)->fData20) <= 1e-6f))
				nCount++;
		}
	}
	else if (nMode == 1)
	{
		for (VECTOR_FEATUREHUB_MEMBER::iterator it = m_setMemberB4.begin(); it != m_setMemberB4.end(); it++)
		{
			if ((*it)->nData28 > 0 && (*it)->nData1C != 16)
				nCount++;
		}
	}
	else if (nMode == 2)
	{
		for (VECTOR_FEATUREHUB_MEMBER::iterator it = m_setMemberB4.begin(); it != m_setMemberB4.end(); it++)
		{
			if (!(fabs((*it)->fData24) <= 1e-6f))
				nCount++;
		}
	}
	return nCount;
}

FEATUREHUB_MEMBER* CFeatureHub::GetSortedMemberB4(int nMode, int nIndex)
{
	if (nIndex < 0 || (DWORD)nIndex >= m_setMemberB4.size())
		return NULL;
	if (nIndex == 0)
	{
		if (nMode == 0)
			std::sort(m_setMemberB4.begin(), m_setMemberB4.end(), FEATUREHUB_GREATER20());
		else if (nMode == 1)
			std::sort(m_setMemberB4.begin(), m_setMemberB4.end(), FEATUREHUB_GREATER28());
		else if (nMode == 2)
			std::sort(m_setMemberB4.begin(), m_setMemberB4.end(), FEATUREHUB_GREATER24());
	}
	return m_setMemberB4.at(nIndex);
}

void CFeatureHub::AddMemberB4(FEATUREHUB_MEMBER* pMember)
{
	if (pMember)
		m_setMemberB4.push_back(pMember);
}

int CFeatureHub::CountMemberC4(int nMode)
{
	int nCount	=0;
	if (nMode == 0)
	{
		for (VECTOR_FEATUREHUB_MEMBER::iterator it = m_setMemberC4.begin(); it != m_setMemberC4.end(); it++)
		{
			if (!(fabs((*it)->fData20) <= 1e-6f))
				nCount++;
		}
	}
	else if (nMode == 1)
	{
		for (VECTOR_FEATUREHUB_MEMBER::iterator it = m_setMemberC4.begin(); it != m_setMemberC4.end(); it++)
		{
			if ((*it)->nData28 > 0 && (*it)->nData1C != 16)
				nCount++;
		}
	}
	else if (nMode == 2)
	{
		for (VECTOR_FEATUREHUB_MEMBER::iterator it = m_setMemberC4.begin(); it != m_setMemberC4.end(); it++)
		{
			if (!(fabs((*it)->fData24) <= 1e-6f))
				nCount++;
		}
	}
	return nCount;
}

FEATUREHUB_MEMBER* CFeatureHub::GetSortedMemberC4(int nMode, int nIndex)
{
	if (nIndex < 0 || (DWORD)nIndex >= m_setMemberC4.size())
		return NULL;
	if (nIndex == 0)
	{
		if (nMode == 0)
			std::sort(m_setMemberC4.begin(), m_setMemberC4.end(), FEATUREHUB_GREATER20());
		else if (nMode == 1)
			std::sort(m_setMemberC4.begin(), m_setMemberC4.end(), FEATUREHUB_GREATER28());
		else if (nMode == 2)
			std::sort(m_setMemberC4.begin(), m_setMemberC4.end(), FEATUREHUB_GREATER24());
	}
	return m_setMemberC4.at(nIndex);
}

void CFeatureHub::AddMemberC4(FEATUREHUB_MEMBER* pMember)
{
	if (pMember)
		m_setMemberC4.push_back(pMember);
}

void CFeatureHub::SetDataD4(int nDataD4, int nDataD8, int nDataDC)
{
	m_nDataD4	=nDataD4;
	m_nDataD8	=nDataD8;
	m_nDataDC	=nDataDC;
}

void CFeatureHub::ClearMemberA4()
{
	for (VECTOR_FEATUREHUB_MEMBER::iterator it = m_setMemberA4.begin(); it != m_setMemberA4.end(); it++)
	{
		if (*it)
			delete *it;
	}
	m_setMemberA4.clear();
}

void CFeatureHub::ClearMemberB4()
{
	for (VECTOR_FEATUREHUB_MEMBER::iterator it = m_setMemberB4.begin(); it != m_setMemberB4.end(); it++)
	{
		if (*it)
			delete *it;
	}
	m_setMemberB4.clear();
}

void CFeatureHub::ClearMemberC4()
{
	for (VECTOR_FEATUREHUB_MEMBER::iterator it = m_setMemberC4.begin(); it != m_setMemberC4.end(); it++)
	{
		if (*it)
			delete *it;
	}
	m_setMemberC4.clear();
}

void CFeatureHub::Send1032_68(OBJID id)
{
	CMsg1032 msg;
	if (msg.Create(0x68, id, 0, 0, 0, 0, 0))
		msg.Send();
}

bool CFeatureHub::GetTeacherInfo(OBJID* pidTeacher, int* pnData)
{
	CSchoolMember* pTeacher	=g_objHero.GetTeacher();
	if (pTeacher && pTeacher->GetData4A())
	{
		*pidTeacher	=pTeacher->GetID();
		*pnData		=3 - pTeacher->GetData4A();
		return true;
	}
	return false;
}

bool CFeatureHub::CheckLevelGap(int nLevelA, int nLevelB, int nMode)
{
	int nMin	=strtol(GameDataSetQuery()->GetStr(161244), NULL, 10);
	if (nMin == 0)
		nMin	=50;
	int nLevel, nGap;
	if (nMode == 0)
	{
		nLevel	=nLevelA;
		nGap	=nLevelA - nLevelB;
	}
	else if (nMode == 1)
	{
		nLevel	=nLevelB;
		nGap	=nLevelB - nLevelA;
	}
	else
		return false;

	if ((DWORD)nLevel >= (DWORD)nMin && nLevel <= 89 && nGap >= 30)
		return true;
	if (nLevel >= 90 && nLevel <= 99 && nGap >= 20)
		return true;
	if (nLevel >= 100 && nGap >= 10)
		return true;
	return false;
}

void CFeatureHub::SetData9C(DWORD dwData9C, int nDataA0)
{
	m_dwData9C	=dwData9C;
	m_nDataA0	=nDataA0;
}

FEATUREHUB_MEMBER* CFeatureHub::FindMemberA4(OBJID id)
{
	for (int i = 0; i < (int)m_setMemberA4.size(); i++)
	{
		FEATUREHUB_MEMBER* p	=m_setMemberA4.at(i);
		if (p && id == p->id)
			return p;
	}
	return NULL;
}

FEATUREHUB_MEMBER* CFeatureHub::FindMemberB4(OBJID id)
{
	for (int i = 0; i < (int)m_setMemberB4.size(); i++)
	{
		FEATUREHUB_MEMBER* p	=m_setMemberB4.at(i);
		if (p && id == p->id)
			return p;
	}
	return NULL;
}

FEATUREHUB_MEMBER* CFeatureHub::FindMemberC4(OBJID id)
{
	for (int i = 0; i < (int)m_setMemberC4.size(); i++)
	{
		FEATUREHUB_MEMBER* p	=m_setMemberC4.at(i);
		if (p && id == p->id)
			return p;
	}
	return NULL;
}

void CFeatureHub::Send1032_6A()
{
	CMsg1032 msg;
	if (msg.Create(0x6A, 0, 0))
		msg.Send();
}

int CFeatureHub::GetLevelBand(int nLevel)
{
	if (nLevel >= 1 && nLevel <= 39)
		return 1;
	if (nLevel >= 40 && nLevel <= 69)
		return 2;
	if (nLevel >= 70 && nLevel <= 79)
		return 3;
	if (nLevel >= 80 && nLevel <= 89)
		return 4;
	if (nLevel >= 90 && nLevel <= 132)
		return 5;
	return 0;
}

void CFeatureHub::ClearTeacher()
{
	g_objHero.ClearSchoolMemberList2();
	CMsg1032 msg;
	if (msg.Create(0x69, 0, 0))
		msg.Send();
}

void CFeatureHub::SetMemberState(OBJID id, DWORD dwOnline, DWORD dwData4)
{
	int i;
	for (i = 0; i < (int)m_setMemberA4.size(); i++)
	{
		FEATUREHUB_MEMBER* p	=m_setMemberA4.at(i);
		if (p && id == p->id)
		{
			p->dwData4	=dwData4;
			p->bOnline	=(dwOnline != 0);
			break;
		}
	}
	for (i = 0; i < (int)m_setMemberB4.size(); i++)
	{
		FEATUREHUB_MEMBER* p	=m_setMemberB4.at(i);
		if (p && id == p->id)
		{
			p->dwData4	=dwData4;
			p->bOnline	=(dwOnline != 0);
			break;
		}
	}
	for (i = 0; i < (int)m_setMemberC4.size(); i++)
	{
		FEATUREHUB_MEMBER* p	=m_setMemberC4.at(i);
		if (p && id == p->id)
		{
			p->dwData4	=dwData4;
			p->bOnline	=(dwOnline != 0);
			break;
		}
	}
	::PostCmd(CMD_NORMAL + 894, 0);
}

void CFeatureHub::SetDataE4(DWORD dwData)
{
	m_dwDataE4	=dwData;
}

DWORD CFeatureHub::GetDataE4()
{
	return m_dwDataE4;
}

void CFeatureHub::CheckRegion()
{
	if (!g_objGameMap.IsRegionFlag2000())
	{
		m_dwData1C	=0;
		this->UseRegionItem();
	}
}

void CFeatureHub::CheckMapDoc()
{
	MapDocTypeInfo* pInfo	=g_objGameMap.GetFirstMapDocType();
	if (pInfo && m_dwData1C && (pInfo->dwType & 0x8000))
	{
		m_dwData1C	=0;
		this->UseRegionItem();
	}
}

void CFeatureHub::UseRegionItem()
{
	g_objHero.SortPetPackage(1);
	int nAmount	=g_objHero.GetListItemAmount(0);
	for (int i = 0; i < nAmount; i++)
	{
		CItem* pItem	=g_objHero.GetListItem(i, 0);
		if (pItem && g_objHero.CanUseMountItem(pItem))
		{
			g_objHero.UseMountItem(pItem->GetID());
			return;
		}
	}
}

void CFeatureHub::SetData1C()
{
	m_dwData1C	=1;
}

void CFeatureHub::SendDataArrayD9()
{
	CMsgDataArray msg;
	if (msg.Create((unsigned char)_DATAARRAY_ACTION_217))
		msg.Send();
}

void CFeatureHub::SendNameC9()
{
	CMsgName msg;
	if (msg.CreatePos(NAMEACT_201, 0, 0))
		msg.Send();
}

void CFeatureHub::SetData20(__int64 i64Data)
{
	m_i64Data20	=i64Data;
}

__int64 CFeatureHub::GetData20()
{
	return m_i64Data20;
}

int CFeatureHub::GetEntry28Amount()
{
	return m_setEntry28.size();
}

FEATUREHUB_ENTRY28* CFeatureHub::GetEntry28ByIndex(int nIndex)
{
	if (nIndex < 0 || (DWORD)nIndex >= m_setEntry28.size())
		return NULL;
	return &m_setEntry28[nIndex];
}

void CFeatureHub::UpdateEntry28()
{
	int nAmount	=g_objHero.GetFriendAmount(0);
	for (int i = 0; i < nAmount; i++)
	{
		CFriend* pFriend	=g_objHero.GetFriendByIndex(i, 0);
		if (!pFriend)
			continue;
		DWORD dwIndex	=0;
		for (; dwIndex < m_setEntry28.size(); dwIndex++)
		{
			if (m_setEntry28[dwIndex].idFriend == pFriend->GetID())
				break;
		}
		if (dwIndex < m_setEntry28.size())
		{
			FEATUREHUB_ENTRY28& info	=m_setEntry28[dwIndex];
			info.nData1C	=(int)pFriend->GetData68();
			info.strName	=pFriend->GetName();
			info.bOnline	=pFriend->IsOnline();
			info.idFriend	=pFriend->GetID();
			info.dwLook		=pFriend->GetLook() + pFriend->GetFace() * 10000;
		}
		else
		{
			FEATUREHUB_ENTRY28 info;
			info.nData1C	=(int)pFriend->GetData68();
			info.strName	=pFriend->GetName();
			info.bOnline	=pFriend->IsOnline();
			info.idFriend	=pFriend->GetID();
			info.dwLook		=pFriend->GetFace();
			m_setEntry28.insert(m_setEntry28.end(), 1, info);
		}
	}
	m_setEntry28.erase(std::remove_if(m_setEntry28.begin(), m_setEntry28.end(), FeatureHubEntry28NotPositive), m_setEntry28.end());
	std::sort(m_setEntry28.begin(), m_setEntry28.end(), FeatureHubEntry28Greater);
	if (m_setEntry28.size() > 50)
		m_setEntry28.erase(m_setEntry28.begin() + 50, m_setEntry28.end());
}

int CFeatureHub::GetFreeData(int nData)
{
	int nPotency	=(int)g_objHero.QueryPotencyShare()->GetPotency();
	int nHeroData5E28	=(int)g_objHero.GetData5E28();
	int nHeroRealm	=g_objHero.GetRealmEffectValue();
	int nHeroNobility	=g_objHero.GetNobilityPenalty();
	int nResult	=nData - nPotency - nHeroData5E28 - nHeroRealm - nHeroNobility;
	int nDataA0	=0;
	if (FeatureHubQuery()->GetDataA0() >= 0)
		nDataA0	=FeatureHubQuery()->GetDataA0();
	return nResult - nDataA0;
}

BOOL CFeatureHub::TestData25()
{
	FeatureHubQuery()->SendDataArrayDE();
	int nLevel	=(USHORT)FeatureHubQuery()->GetLevel35();
	if (nLevel == 0)
		return false;
	if ((int)g_objHero.GetNobilityRank() > 0)
		g_objHero.GetNobilityRank();
	FEATUREHUB_DATA4C data;
	FeatureHubQuery()->GetData4C(&data);
	if (data.nData4C > 50)
		return true;
	int nHeroLevTotal	=g_objHero.GetLevTotal();
	if (FeatureHubQuery()->GetFreeData(nHeroLevTotal) >= 300)
		return true;
	return nLevel >= 3;
}

void CFeatureHub::CheckData38(int nData)
{
	if (!m_dwData68)
		return;
	int nFree	=this->GetFreeData(nData);
	int nLast	=m_nData38;
	if (nFree <= nLast)
		return;
	for (UINT i = 0; i < m_set3C.size(); i++)
	{
		DWORD dwStep	=m_set3C[i].dwData4;
		if ((DWORD)nLast < dwStep && (DWORD)nFree >= dwStep && (DWORD)nFree > m_dwData50)
		{
			CMsgDataArray msg;
			if (msg.Create((unsigned char)_DATAARRAY_ACTION_220))
				msg.Send();
			m_nData38	=nFree;
			return;
		}
	}
	if (nLast >= 300)
		return;
	if (nFree < 300)
		return;
	if ((DWORD)nFree <= m_dwData50)
		return;
	if (m_nData54 >= 50)
	{
		const FEATUREHUB_ENTRY3C* pLast	=m_set3C.data() + m_set3C.size() - 1;
		if ((DWORD)nFree <= pLast->dwData4)
		{
			m_nData38	=nFree;
			return;
		}
	}
	CMsgDataArray msg;
	if (msg.Create((unsigned char)_DATAARRAY_ACTION_220))
		msg.Send();
	m_nData38	=nFree;
}

void CFeatureHub::AddEntry3C(const FEATUREHUB_ENTRY3C* pEntry)
{
	UINT i	=0;
	for (; i < m_set3C.size(); i++)
	{
		if (pEntry->nKey < m_set3C[i].nKey)
			break;
	}
	m_set3C.insert(m_set3C.begin() + i, 1, *pEntry);
}

void CFeatureHub::ClearEntry3C()
{
	m_set3C.clear();
}

void CFeatureHub::SetData50(DWORD dwData50, int nData54)
{
	m_dwData50	=dwData50;
	m_nData54	=nData54;
}

void CFeatureHub::UpdateData4C()
{
	if (m_dwData50 == 0)
	{
		m_nData4C	=99999;
		return;
	}
	if (m_set3C.size() < 3)
		return;
	if (m_dwData50 >= m_set3C[0].dwData4)
	{
		m_nData4C	=9;
		return;
	}
	if (m_dwData50 >= m_set3C[1].dwData4)
	{
		m_nData4C	=49;
		return;
	}
	m_nData4C	=99999;
}

void CFeatureHub::SendDataArrayDE()
{
	CMsgDataArray msg;
	if (msg.Create((unsigned char)_DATAARRAY_ACTION_222))
		msg.Send();
}

int CFeatureHub::GetLevel35()
{
	int nDigit	=g_objHero.QueryInstruct()->GetMask90Digit(0);
	FEATUREHUB_DATA4C data;
	FeatureHubQuery()->GetData4C(&data);
	int nLevel	=0;
	if (data.nData4C <= 50)
	{
		nLevel	=1;
		if (data.nData4C <= 10)
			nLevel	=2;
	}
	if ((int)g_objHero.GetNobilityRank() > 0 && (int)g_objHero.GetNobilityRank() <= 3)
		nLevel++;
	int nResult	=nLevel - nDigit;
	if (nResult <= 0)
		return 0;
	return nResult;
}

void CFeatureHub::SetEntry3C(int nKey, DWORD dwData4)
{
	for (UINT i = 0; i < m_set3C.size(); i++)
	{
		if (m_set3C[i].nKey == nKey)
		{
			m_set3C[i].dwData4	=dwData4;
			return;
		}
	}
}

const char* CFeatureHub::GetStr58()
{
	return m_str58.c_str();
}

void CFeatureHub::SetStr58(const char* pszText)
{
	m_str58	=pszText;
}

void CFeatureHub::SendNameD3()
{
	if (m_str58.length() == 0)
		return;
	CMsgName msg;
	if (msg.Create(NAMEACT_211, m_str58.c_str(), 0))
		msg.Send();
}

void CFeatureHub::SendNameD4()
{
	CMsgName msg;
	if (msg.CreatePos(NAMEACT_212, 0, 0))
		msg.Send();
}

void CFeatureHub::SendNameD5()
{
	CMsgName msg;
	if (msg.CreatePos(NAMEACT_213, 0, 0))
		msg.Send();
}

void CFeatureHub::SetData68()
{
	m_dwData68	=1;
}

int CFeatureHub::GetTutorValue()
{
	const TUTORTYPE_INFO* pRecord	=MyGameDataImpQuery()->GetTutorType(g_objHero.GetTutorLevel() + 1);
	if (!pRecord)
		return 0;
	return pRecord->ucFetchFactor * g_objHero.GetTutorExp();
}

void CFeatureHub::SendNameD7(DWORD dwData, const char* pszName)
{
	if (!pszName)
		return;
	CMsgName msg;
	if (msg.Create(NAMEACT_215, pszName, dwData))
		msg.Send();
}

void CFeatureHub::SendNameD6()
{
	CMsgName msg;
	if (msg.CreatePos(NAMEACT_214, 0, 0))
		msg.Send();
}

const char* CFeatureHub::GetStr6C(int nIndex)
{
	if (nIndex >= 3)
		return NULL;
	return m_str6C[nIndex - 1].c_str();
}

void CFeatureHub::SetStr6C(int nIndex, const char* pszText)
{
	if (nIndex >= 3)
		return;
	m_str6C[nIndex - 1]	=pszText;
}

void CFeatureHub::OpenFeatureDialog(DWORD dwType)
{
	switch (dwType)
	{
	case 1:
		::PostCmd(CMD_NORMAL + 101, 0);
		break;
	case 3:
		::PostCmd(CMD_NORMAL + 104, 0);
		break;
	case 4:
		::PostCmd(CMD_NORMAL + 103, 0);
		break;
	case 5:
		::PostCmd(CMD_NORMAL + 100, 0);
		break;
	case 6:
		::PostCmd(CMD_NORMAL + 97, 0);
		break;
	case 7:
		::PostCmd(CMD_NORMAL + 96, 0);
		break;
	case 8:
		::PostCmd(CMD_NORMAL + 99, 0);
		break;
	case 10:
		::PostCmd(CMD_NORMAL + 105, 0);
		break;
	case 11:
		::PostCmd(CMD_NORMAL + 106, 0);
		break;
	case 12:
		::PostCmd(CMD_NORMAL + 107, 0);
		break;
	case 13:
		::PostCmd(CMD_NORMAL + 110, 0);
		break;
	case 14:
		::PostCmd(CMD_NORMAL + 111, 0);
		break;
	case 15:
		::PostCmd(CMD_NORMAL + 112, 0);
		break;
	case 16:
		::PostCmd(CMD_NORMAL + 113, 0);
		break;
	case 17:
		::PostCmd(CMD_NORMAL + 115, 0);
		break;
	case 18:
		::PostCmd(CMD_NORMAL + 116, 0);
		break;
	case 19:
		::PostCmd(CMD_NORMAL + 117, 0);
		break;
	case 20:
		::PostCmd(CMD_NORMAL + 118, 0);
		break;
	case 21:
		::PostCmd(CMD_NORMAL + 119, 0);
		break;
	case 22:
		::PostCmd(CMD_NORMAL + 120, 0);
		break;
	case 23:
		::PostCmd(CMD_NORMAL + 124, 0);
		break;
	case 24:
		::PostCmd(CMD_NORMAL + 125, 0);
		break;
	case 25:
		::PostCmd(CMD_NORMAL + 126, 0);
		break;
	case 26:
		::PostCmd(CMD_NORMAL + 127, 0);
		break;
	case 27:
		::PostCmd(CMD_NORMAL + 129, 0);
		break;
	case 28:
		::PostCmd(CMD_NORMAL + 87, 0);
		break;
	case 29:
		::PostCmd(CMD_NORMAL + 153, 0);
		break;
	case 30:
		::PostCmd(CMD_NORMAL + 168, 0);
		break;
	case 31:
		::PostCmd(CMD_NORMAL + 169, 0);
		break;
	case 32:
		::PostCmd(CMD_NORMAL + 176, 0);
		break;
	case 33:
		g_objHero.ClearMercenaryData();
		g_objHero.SendMercenaryAction1(0);
		break;
	case 34:
		g_objHero.SendMercenaryAction5();
		break;
	case 35:
		::PostCmd(CMD_NORMAL + 193, 0);
		break;
	case 36:
		::PostCmd(CMD_NORMAL + 198, 0);
		break;
	case 37:
		::PostCmd(CMD_NORMAL + 199, 0);
		break;
	case 38:
		::PostCmd(CMD_NORMAL + 199, 1);
		break;
	case 39:
		::PostCmd(CMD_NORMAL + 201, 1);
		break;
	case 40:
		::PostCmd(CMD_NORMAL + 202, 0);
		break;
	case 41:
		::PostCmd(CMD_NORMAL + 202, 1);
		break;
	case 42:
		::PostCmd(CMD_NORMAL + 199, 2);
		break;
	case 43:
		::PostCmd(CMD_NORMAL + 206, 1);
		break;
	case 44:
		g_objHero.ActTable(3, 0);
		break;
	case 45:
		::PostCmd(CMD_NORMAL + 218, 0);
		break;
	case 46:
		::PostCmd(CMD_NORMAL + 199, 3);
		break;
	case 47:
		::PostCmd(CMD_NORMAL + 215, 0);
		break;
	case 48:
		::PostCmd(CMD_NORMAL + 199, 4);
		break;
	case 49:
		::PostCmd(CMD_NORMAL + 223, 0);
		break;
	case 50:
		::PostCmd(CMD_NORMAL + 226, 0);
		break;
	case 51:
		::PostCmd(CMD_NORMAL + 235, 0);
		break;
	case 52:
		::PostCmd(CMD_NORMAL + 251, 0);
		break;
	case 53:
		::PostCmd(CMD_NORMAL + 406, 0);
		break;
	case 54:
		g_objHero.QueryEudPurchase(1, 0, 1);
		break;
	case 55:
		::PostCmd(CMD_NORMAL + 410, 0);
		break;
	case 56:
		::PostCmd(CMD_NORMAL + 415, 0);
		break;
	case 57:
		::PostCmd(CMD_NORMAL + 802, 0);
		break;
	case 58:
		::PostCmd(CMD_NORMAL + 813, 0);
		break;
	case 59:
		{
			IEntryMap* pEntryMap	=g_objHero.QueryEntryMap();
			if (!pEntryMap)
				break;
			pEntryMap->Clear();
			pEntryMap->SendMsg2051Act1B(1);
		}
		break;
	case 60:
		g_objHero.OpenPackage(g_objHero.GetData1C60(), 0x83, -1, 0);
		::PostCmd(CMD_NORMAL + 906, 0);
		break;
	case 61:
		CastleManagerQuery()->SendCmd28();
		break;
	case 63:
		FeatureHubQuery()->QueryBoard();
		FeatureHubQuery()->SendMsg1043ById(m_dwData4AC, 1);
		break;
	case 70:
		::PostCmd(CMD_NORMAL + 2208, 0);
		break;
	case 71:
		::PostCmd(CMD_NORMAL + 2209, 0);
		break;
	case 300:
		::PostCmd(CMD_NORMAL + 432, 0);
		break;
	case 301:
		::PostCmd(CMD_NORMAL + 446, 0);
		break;
	default:
		break;
	}
}

void CFeatureHub::SetDataE8(DWORD dwDataE8, DWORD dwDataEC, DWORD dwDataF0)
{
	m_dwDataE8	=dwDataE8;
	m_dwDataEC	=dwDataEC;
	m_dwDataF0	=dwDataF0;
}

void CFeatureHub::GetDataE8(DWORD* pdwDataE8, DWORD* pdwDataEC, DWORD* pdwDataF0)
{
	*pdwDataE8	=m_dwDataE8;
	*pdwDataEC	=m_dwDataEC;
	*pdwDataF0	=m_dwDataF0;
}

void CFeatureHub::Send1032_78(DWORD dwData)
{
	CMsg1032 msg;
	if (msg.Create(0x78, dwData, 0, 0, 0, 0, 0))
		msg.Send();
}

void CFeatureHub::SetIpInfo(DWORD dwDateF4, DWORD dwDateF8, DWORD dwIp)
{
	m_dwDateF4	=dwDateF4;
	m_dwDateF8	=dwDateF8;
	m_dwIpFC	=dwIp;
}

void CFeatureHub::SetStr104(const char* pszText)
{
	m_str104	=pszText;
}

const char* CFeatureHub::GetStr104()
{
	return m_str104.c_str();
}

void CFeatureHub::ShowIpInfo()
{
	DWORD dwYear1	=m_dwDateF4 / 10000;
	DWORD dwMonth1	=m_dwDateF4 / 100 % 100;
	DWORD dwDay1	=m_dwDateF4 % 100;
	DWORD dwYear2	=m_dwDateF8 / 10000;
	DWORD dwMonth2	=m_dwDateF8 / 100 % 100;
	DWORD dwDay2	=m_dwDateF8 % 100;
	in_addr addr;
	addr.s_addr	=m_dwIpFC;
	const char* pszIp	=::inet_ntoa(addr);
	const char* pszInfo	=m_str104.c_str();
	char szMsg[1024];
	sprintf(szMsg, GameDataSetQuery()->GetStr(146020), g_objHero.GetName(), dwYear1, dwMonth1, dwDay1, dwYear2, dwMonth2, dwDay2, pszIp, pszInfo);
	m_strMsg	=szMsg;
	m_dwMsgRestart	=1;
	::PostCmd(CMD_NORMAL + 476, 0);
}

unsigned __stdcall CFeatureHub::QueryIpInfoThread(void* pParam)
{
	std::string strUrl	=(const char*)pParam;
	HINTERNET hInternet	=::InternetOpenA("MSDN SurfBear", 0, NULL, NULL, 0);
	if (!hInternet)
		return 0;
	HINTERNET hUrl	=::InternetOpenUrlA(hInternet, strUrl.c_str(), NULL, 0, INTERNET_FLAG_RELOAD, 0);
	if (!hUrl)
		return 0;
	char szData[1024 + 1]	="";
	DWORD dwRead	=0;
	::InternetReadFile(hUrl, szData, 1024, &dwRead);
	szData[dwRead]	=0;
	char szLine1[256 + 1]	="";
	const char* pszData	=szData;
	int i	=0;
	for (; i < 256; i++, pszData++)
	{
		if (*pszData == '\n')
			break;
		szLine1[i]	=*pszData;
	}
	const char* pszText	=NULL;
	char szLine2[256 + 1]	="";
	if (atoi(szLine1) == 1)
	{
		pszData++;
		for (i = 0; i < 256; i++, pszData++)
		{
			if (*pszData == '\n')
				break;
			szLine2[i]	=*pszData;
		}
		if (strlen(szLine2) != 0)
			pszText	=szLine2;
	}
	if (!pszText)
		pszText	=GameDataSetQuery()->GetStr(146045);
	s_pFeatureHub->SetStr104(pszText);
	::PostCmd(CMD_NORMAL + 646, 0);
	::InternetCloseHandle(hUrl);
	::InternetCloseHandle(hInternet);
	return 0;
}

void CFeatureHub::QueryIpInfoEnabled()
{
	char szFile[]	="ini/GameSetUp.ini";
	char szSection[]	="QueryIpInfo";
	char szKey[256]	="Enable";
	if (!::GetPrivateProfileIntA(szSection, szKey, 0, szFile))
		return;
	strcpy(szKey, "Url");
	char szUrl[256];
	if (!::GetPrivateProfileStringA(szSection, szKey, "0", szUrl, 256, szFile))
		return;
	in_addr addr;
	addr.s_addr	=m_dwIpFC;
	sprintf(s_szQueryIpUrl84, "%s%s", szUrl, ::inet_ntoa(addr));
	unsigned uThreadID	=0;
	_beginthreadex(NULL, 0, QueryIpInfoThread, s_szQueryIpUrl84, 0, &uThreadID);
}

void CFeatureHub::QueryIpInfo()
{
	char szFile[]	="ini/GameSetUp.ini";
	char szSection[]	="QueryIpInfo";
	char szKey[256]	="Url";
	char szUrl[256];
	if (!::GetPrivateProfileStringA(szSection, szKey, "0", szUrl, 256, szFile))
		return;
	in_addr addr;
	addr.s_addr	=m_dwIpFC;
	sprintf(s_szQueryIpUrl83, "%s%s", szUrl, ::inet_ntoa(addr));
	unsigned uThreadID	=0;
	_beginthreadex(NULL, 0, QueryIpInfoThread, s_szQueryIpUrl83, 0, &uThreadID);
}

void CFeatureHub::SendMsg1040Act1(OBJID id, DWORD dwData)
{
	CMsg1040 msg;
	CMsg1040::MSG_Entry info;
	memset(&info, 0, sizeof(info));
	info.id			=id;
	info.dwData4	=dwData;
	if (msg.Create(1, &info))
		msg.Send();
}

void CFeatureHub::SendMsg1040Act2(OBJID id, DWORD dwData)
{
	CMsg1040 msg;
	CMsg1040::MSG_Entry info;
	memset(&info, 0, sizeof(info));
	info.id			=id;
	info.dwData4	=dwData;
	if (msg.Create(2, &info))
		msg.Send();
}

void CFeatureHub::SendMsg1040Act3(OBJID id)
{
	CMsg1040 msg;
	CMsg1040::MSG_Entry info;
	memset(&info, 0, sizeof(info));
	info.id			=id;
	if (msg.Create(3, &info))
		msg.Send();
}

void CFeatureHub::SetFlag134(bool bFlag)
{
	m_bFlag134	=bFlag;
	if (bFlag)
		return;
	m_nIdleX	=0;
	m_nIdleY	=0;
	m_dwData158	|=2;
	CMsgName msg;
	if (msg.Create(NAMEACT_219, "", 0))
		msg.Send();
}

bool CFeatureHub::GetFlag134()
{
	return m_bFlag134;
}

void CFeatureHub::CheckIdle()
{
	int nHeroX, nHeroY;
	g_objHero.GetPos(nHeroX, nHeroY);
	CMyPos posHero	={nHeroX, nHeroY};
	if (!g_objGameMap.TestRegionType(posHero, 0x80))
		return;
	if (!m_bFlag134)
		return;
	if (m_nIdleX == 0 && m_nIdleY == 0)
	{
		m_nIdleX	=nHeroX;
		m_nIdleY	=nHeroY;
		m_dwResetTime	=::TimeGet();
	}
	if (nHeroX == m_nIdleX && nHeroY == m_nIdleY)
	{
		if (::TimeGet() - m_dwResetTime < 60000)
			return;
		if (!this->HasPlayersAround())
			return;
		if (g_objHero.QueryStateFlag()->CheckState() != 0)
			return;
		g_objHero.QueryStateFlag()->SetState(1);
		m_dwData138	=1;
		return;
	}
	m_nIdleX	=nHeroX;
	m_nIdleY	=nHeroY;
	m_dwResetTime	=::TimeGet();
}

bool CFeatureHub::HasPlayersAround()
{
	int nCount	=0;
	for (int i = 0; i < g_objPlayerSet.GetPlayerAmount(); i++)
	{
		CPlayer* pPlayer	=g_objPlayerSet.GetPlayerByIndex(i);
		if (!pPlayer)
			continue;
		OBJID id	=pPlayer->GetID();
		if (id >= 1000000 && id <= 1999999999 && id != g_objHero.GetID())
			nCount++;
	}
	return nCount >= 10;
}

void CFeatureHub::ShowFunctionEffect()
{
	if (m_dwData138 == 1)
	{
		if (m_objEffect.TestEffect("hidefunction"))
			m_objEffect.Clear();
		if (!m_objEffect.TestEffect("displayfunction"))
			m_objEffect.Add("displayfunction", 0, 0, 0, 0);
	}
	else if (m_dwData138 == 2)
	{
		if (m_objEffect.TestEffect("displayfunction"))
			m_objEffect.Clear();
		if (!m_objEffect.TestEffect("hidefunction"))
			m_objEffect.Add("hidefunction", 0, 0, 0, 0);
		m_dwData138	=0;
	}
	int nWorldX, nWorldY;
	g_objGameMap.Screen2World(m_nData150, m_nData154, nWorldX, nWorldY);
	int nBgX, nBgY;
	g_objGameMap.World2Bg(nWorldX, nWorldY, nBgX, nBgY);
	m_objEffect.Process();
	m_objEffect.Show(nBgX, nBgY, NULL);
}

DWORD CFeatureHub::GetData138()
{
	return m_dwData138;
}

void CFeatureHub::SetData138(DWORD dwData)
{
	m_dwData138	=dwData;
}

BOOL CFeatureHub::TestData158(DWORD dwMask)
{
	return (m_dwData158 & dwMask) ? 1 : 0;
}

void CFeatureHub::SetData158(DWORD dwData)
{
	m_dwData158	=dwData;
	if (!this->TestData158(2))
		this->SetFlag134(true);
}

void CFeatureHub::SendNameDC(const char* pszName)
{
	if (!pszName || strlen(pszName) == 0)
		return;
	CMsgName msg;
	if (msg.Create(NAMEACT_220, pszName, 0))
		msg.Send();
}

void CFeatureHub::PostSwitch(BOOL bOn)
{
	if (!bOn)
		::PostCmd(CMD_NORMAL + 901, 0);
	else
		::PostCmd(CMD_NORMAL + 902, 1);
}

void CFeatureHub::SendDataArrayE1(DWORD dwData0, DWORD dwData1, DWORD dwData2, DWORD dwData3, DWORD dwData4)
{
	CMsgDataArray msg;
	DWORD dwArray[5]	={dwData0, dwData1, dwData2, dwData3, dwData4};
	if (msg.Create((unsigned char)_DATAARRAY_ACTION_225, 5, dwArray))
		msg.Send();
}

void CFeatureHub::SetData15C(int nData15C, DWORD dwData160, DWORD dwData164, DWORD dwData168, BOOL bPost)
{
	m_nData15C	=nData15C;
	m_dwData160	=dwData160;
	m_dwData164	=dwData164;
	m_dwData168	=dwData168;
	if (bPost)
		::PostCmd(CMD_NORMAL + 903, 0);
}

void CFeatureHub::GetData15C(int* pnData15C, DWORD* pdwData160, DWORD* pdwData164, DWORD* pdwData168)
{
	*pnData15C	=m_nData15C;
	*pdwData160	=m_dwData160;
	*pdwData164	=m_dwData164;
	*pdwData168	=m_dwData168;
}

void CFeatureHub::AddEntry16C(const FEATUREHUB_ENTRY16C* pEntry)
{
	m_set16C.push_back(*pEntry);
}

BOOL CFeatureHub::PopEntry16C()
{
	if (m_set16C.size() == 0)
		return false;
	FEATUREHUB_ENTRY16C info	=m_set16C.front();
	this->SetData15C(1, info.nData0, info.uData4, info.uData8, 0);
	::PostCmd(CMD_NORMAL + 903, 0);
	m_set16C.pop_front();
	return true;
}

void CFeatureHub::SendNameE3(DWORD dwData)
{
	CMsgName msg;
	if (msg.Create(NAMEACT_227, "", dwData))
		msg.Send();
}

BYTE CFeatureHub::GetData19C()
{
	return m_ucData19C;
}

void CFeatureHub::SetData19C(BYTE ucData)
{
	m_ucData19C	=ucData;
}

DWORD CFeatureHub::GetData1A4()
{
	return m_dwData1A4;
}

DWORD CFeatureHub::GetData1A0()
{
	return m_dwData1A0;
}

void CFeatureHub::SetData1A4(DWORD dwData)
{
	m_dwData1A4	=dwData;
}

void CFeatureHub::GetData4C(FEATUREHUB_DATA4C* pData)
{
	pData->nData4C	=m_nData4C;
	pData->dwData50	=m_dwData50;
}

static char	s_szLinkText[512];
static char	s_szPlainText[256];
static char	s_szLinkName[256];

struct FEATUREHUB_ITEMSTATE1
{
	bool operator()(CItem* pItem) const
	{
		if (!pItem || !pItem->QueryEudemonInfo())
			return false;
		return pItem->QueryEudemonInfo()->m_ucData04 == 1;
	}
};

struct FEATUREHUB_ITEMGREATER
{
	bool operator()(CItem* pItem1, CItem* pItem2) const
	{
		if (!pItem1 || !pItem2)
			return false;
		if (pItem1->GetData2B0() != pItem2->GetData2B0())
			return (int)pItem1->GetData2B0() > (int)pItem2->GetData2B0();
		if (pItem1->GetData2AC() != pItem2->GetData2AC())
			return pItem1->GetData2AC() < pItem2->GetData2AC();
		return (int)pItem1->GetData274() > (int)pItem2->GetData274();
	}
};

void CFeatureHub::SendMsg1035Act2(OBJID id, DWORD dwData)
{
	CMsg1035 msg;
	if (msg.Create(2, id, dwData))
		msg.Send();
}

void CFeatureHub::SendMsg1035Act3(OBJID id, DWORD dwData)
{
	CMsg1035 msg;
	if (msg.Create(3, id, dwData))
		msg.Send();
}

void CFeatureHub::SendMsg1035Act5()
{
	CMsg1035 msg;
	if (msg.Create(5))
		msg.Send();
}

void CFeatureHub::SendMsg1035Act6()
{
	CMsg1035 msg;
	if (msg.Create(6))
		msg.Send();
}

void CFeatureHub::SendMsg1035Act7(OBJID id, DWORD dwData)
{
	CMsg1035 msg;
	if (msg.Create(7, id, dwData))
		msg.Send();
}

void CFeatureHub::SendMsg1035Act8()
{
	CMsg1035 msg;
	if (msg.Create(8, g_objHero.GetID(), 0))
		msg.Send();
}

void CFeatureHub::SetData1A0(DWORD dwData)
{
	m_dwData1A0	=dwData;
}

std::vector<CItem*>* CFeatureHub::GetItemList1A8()
{
	m_set1A8.clear();
	if (g_objHero.GetPackageType() != 0x83)
		return &m_set1A8;

	std::vector<CItem*> setItem;
	int nAmount	=g_objHero.GetPackageItemAmount();
	for (int i = 0; i < nAmount; i++)
	{
		CItem* pItem	=g_objHero.GetPackageItemByIndex(i);
		if (!pItem || !pItem->QueryEudemonInfo())
			continue;
		if ((int)pItem->QueryEudemonInfo()->m_dwData2B0 < 3000)
			continue;
		setItem.push_back(pItem);
	}
	if (setItem.size() == 0)
		return &m_set1A8;

	std::vector<CItem*> setState1;
	std::vector<CItem*> setOther;
	std::vector<CItem*>::iterator it;
	for (it = setItem.begin(); it != setItem.end(); it++)
	{
		if (FEATUREHUB_ITEMSTATE1()(*it))
			setState1.push_back(*it);
	}
	for (it = setItem.begin(); it != setItem.end(); it++)
	{
		if (!FEATUREHUB_ITEMSTATE1()(*it))
			setOther.push_back(*it);
	}
	if (setState1.size() != 0)
	{
		std::sort(setState1.begin(), setState1.end(), FEATUREHUB_ITEMGREATER());
		for (it = setState1.begin(); it != setState1.end(); it++)
			m_set1A8.push_back(*it);
	}
	if (!setOther.empty())
	{
		std::sort(setOther.begin(), setOther.end(), FEATUREHUB_ITEMGREATER());
		for (it = setOther.begin(); it != setOther.end(); it++)
			m_set1A8.push_back(*it);
	}
	return &m_set1A8;
}

void CFeatureHub::UpdateEudemonItem(int nMode, OBJID idItem)
{
	if (nMode != 1)
		return;
	CItem* pItem	=g_objHero.GetPackageItem(idItem);
	if (pItem)
	{
		if (pItem->QueryEudemonInfo())
			pItem->QueryEudemonInfo()->m_dwData274	+=10;
		if (pItem->QueryEudemonInfo())
			pItem->QueryEudemonInfo()->m_dwData2B0	+=10;
		if (pItem->QueryEudemonInfo())
			pItem->QueryEudemonInfo()->m_ucData04	=2;
		CItem* pOther	=g_objHero.GetItem(idItem, true);
		if (pOther && pOther->QueryEudemonInfo())
			pOther->QueryEudemonInfo()->m_ucData04	=2;
	}
	::PostCmd(CMD_NORMAL + 907, 1);
}

DWORD CFeatureHub::GetData1B8()
{
	return m_dwData1B8;
}

void CFeatureHub::SetData1B8(DWORD dwData)
{
	m_dwData1B8	=dwData;
}

void CFeatureHub::QueryEntry1BC(USHORT usPage)
{
	this->ClearEntry1BC();
	m_dwData1F0	=0;
	CMsgName msg;
	char szPage[64]	="";
	sprintf(szPage, "%d", usPage);
	if (msg.Create(NAMEACT_231, szPage, g_objHero.GetSydicateID()))
		msg.Send();
}

int CFeatureHub::GetEntry1BCAmount()
{
	return m_set1BC.size();
}

FEATUREHUB_ENTRY1BC* CFeatureHub::GetEntry1BCByIndex(int nIndex)
{
	if (nIndex < 0 || (DWORD)nIndex >= m_set1BC.size())
		return NULL;
	return m_set1BC[nIndex];
}

FEATUREHUB_ENTRY1BC* CFeatureHub::FindEntry1BC(UINT uData0C)
{
	DWORD dwAmount	=m_set1BC.size();
	for (DWORD i = 0; i < dwAmount; i++)
	{
		FEATUREHUB_ENTRY1BC* pEntry	=m_set1BC[i];
		if (pEntry && pEntry->uData0C == uData0C)
			return pEntry;
	}
	return NULL;
}

void CFeatureHub::SetData1EC(DWORD dwData)
{
	m_dwData1EC	=dwData;
}

DWORD CFeatureHub::GetData1EC()
{
	return m_dwData1EC;
}

void CFeatureHub::SetData1F0(DWORD dwData)
{
	m_dwData1F0	=dwData;
}

DWORD CFeatureHub::GetData1F0()
{
	return m_dwData1F0;
}

OBJID CFeatureHub::AddEntry1BC(const char* pszLine)
{
	if (!pszLine)
		return 0;
	char szText1[256]	="";
	char szText2[256]	="";
	OBJID id	=0;
	FEATUREHUB_ENTRY1BC* pEntry	=new (std::nothrow) FEATUREHUB_ENTRY1BC;
	if (!pEntry)
		return 0;
	memset(pEntry, 0, sizeof(FEATUREHUB_ENTRY1BC));
	if (sscanf(pszLine, "%u %s %d %d %u %s %u %u %d %d", (unsigned int*)&id, szText1, (int*)&pEntry->usData14, &pEntry->nData04,
		&pEntry->uData0C, szText2, &pEntry->uData48, &pEntry->uData4C, &pEntry->nData44, (int*)&pEntry->ucData17) != 10)
		return 0;
	if (pEntry->usData14 != m_dwData1EC)
	{
		delete pEntry;
		return id;
	}
	if (strlen(szText1) < 16)
		strcpy(pEntry->szData20, szText1);
	else
		strcpy(pEntry->szData20, "overflow");
	if (strlen(szText2) < 16)
		strcpy(pEntry->szData30, szText2);
	else
		strcpy(pEntry->szData30, "overflow");
	pEntry->ucData00	=0;
	pEntry->dwData10	=0;
	pEntry->usData18	=0;
	pEntry->ucData17	=0;
	pEntry->ucData16	=0;
	m_set1BC.push_back(pEntry);
	return id;
}

void CFeatureHub::ClearEntry1BC()
{
	if (m_set1BC.size() == 0)
		return;
	for (std::deque<FEATUREHUB_ENTRY1BC*>::iterator it = m_set1BC.begin(); it != m_set1BC.end(); it++)
	{
		if (*it)
			delete *it;
	}
	m_set1BC.erase(m_set1BC.begin(), m_set1BC.end());
}

void CFeatureHub::ClearEntry1F4()
{
	m_set1F4.clear();
}

void CFeatureHub::AddEntry1F4(OBJID idItem)
{
	CItem* pItem	=g_objHero.GetPackageItem(idItem);
	if (!pItem)
		return;
	for (DWORD i = 0; i < m_set1F4.size(); i++)
	{
		CItem* pOther	=g_objHero.GetPackageItem(m_set1F4[i].idItem);
		if (pOther && pOther->GetTypeID() == pItem->GetTypeID())
		{
			m_set1F4[i].dwCount++;
			return;
		}
	}
	FEATUREHUB_ENTRY1F4 info;
	info.idItem		=idItem;
	info.dwCount	=1;
	m_set1F4.push_back(info);
}

OBJID CFeatureHub::GetEntry1F4ByIndex(int nIndex)
{
	if (nIndex < 0 || (DWORD)nIndex >= m_set1F4.size())
		return 0;
	return m_set1F4[nIndex].idItem;
}

int CFeatureHub::GetEntry1F4Amount()
{
	return m_set1F4.size();
}

void CFeatureHub::SetData204(DWORD dwData)
{
	m_dwData204	=dwData;
}

DWORD CFeatureHub::GetData204()
{
	return m_dwData204;
}

DWORD CFeatureHub::GetEntry1F4Count(OBJID idType)
{
	for (DWORD i = 0; i < m_set1F4.size(); i++)
	{
		DWORD dwCount	=m_set1F4[i].dwCount;
		CItem* pItem	=g_objHero.GetPackageItem(m_set1F4[i].idItem);
		if (pItem && pItem->GetTypeID() == idType)
			return dwCount;
	}
	return 0;
}

const char* CFeatureHub::GetStrMsg()
{
	return m_strMsg.c_str();
}

bool CFeatureHub::SendDataArrayE3(OBJID idItem, DWORD dwData2, DWORD dwData3, DWORD dwData4, DWORD dwData5)
{
	CMsgDataArray msg;
	DWORD dwArray[6]	={idItem, g_objHero.GetID(), dwData2, dwData3, dwData4, dwData5};
	if (!msg.Create((unsigned char)_DATAARRAY_ACTION_227, 6, dwArray))
		return false;
	msg.Send();
	return true;
}

void CFeatureHub::SetData22C(DWORD dwData)
{
	m_dwData22C	=dwData;
}

DWORD CFeatureHub::GetData22C()
{
	return m_dwData22C;
}

void CFeatureHub::SetData230(DWORD dwData)
{
	m_dwData230	=dwData;
}

DWORD CFeatureHub::GetData230()
{
	return m_dwData230;
}

void CFeatureHub::AddRun(VECTOR_FEATUREHUB_RUN* pSet, const FEATUREHUB_RUN* pRun, DWORD dwDefault)
{
	for (VECTOR_FEATUREHUB_RUN::iterator it = pSet->begin(); it != pSet->end(); it++)
	{
		if (it->nPos == pRun->nPos)
		{
			if (it->dwColor == (DWORD)pRun->nPos)
				return;
			if (it->dwColor != dwDefault)
				return;
			it->dwColor	=pRun->dwColor;
			return;
		}
	}
	pSet->push_back(*pRun);
}

void CFeatureHub::ParseRuns(const char* pszText, VECTOR_FEATUREHUB_RUN* pSet, DWORD dwColor)
{
	if (!pszText)
		return;
	pSet->clear();
	if (m_set208.empty())
	{
		FEATUREHUB_RUN info;
		info.nPos			=strlen(pszText);
		info.dwColor		=dwColor;
		info.ucUnderline	=0;
		this->AddRun(pSet, &info, 0xFFFFFF);
		return;
	}
	for (VECTOR_FEATUREHUB_ENTRY208::iterator it = m_set208.begin(); it != m_set208.end(); it++)
	{
		int nOffset	=0;
		char szText[256]	="";
		SafeStrcpy(szText, 256, pszText);
		while (strcmp(szText, "") != 0)
		{
			int nLen	=it->strKey.length();
			if (nLen == 0)
				break;
			char* p	=strstr(szText, it->strKey.c_str());
			if (!p)
			{
				FEATUREHUB_RUN info;
				info.nPos			=strlen(pszText);
				info.dwColor		=dwColor;
				info.ucUnderline	=0;
				this->AddRun(pSet, &info, 0xFFFFFF);
				break;
			}
			FEATUREHUB_RUN info;
			info.nPos			=p - szText + nOffset;
			info.dwColor		=dwColor;
			info.ucUnderline	=0;
			nOffset	=info.nPos;
			this->AddRun(pSet, &info, 0xFFFFFF);
			nOffset	+=nLen;
			info.nPos			=nOffset;
			info.dwColor		=it->dwColor;
			info.ucUnderline	=1;
			this->AddRun(pSet, &info, 0xFFFFFF);
			memmove(szText, p + nLen, strlen(p + nLen) + 1);
		}
	}
	std::sort(pSet->begin(), pSet->end(), FeatureHubRunLess);
}

FEATUREHUB_ENTRY208* CFeatureHub::GetEntry208()
{
	if (m_set208.size() == 1)
		return &m_set208[0];
	return NULL;
}

void CFeatureHub::ClearEntry208()
{
	m_set208.clear();
}

bool CFeatureHub::SetEntry208(DWORD dwData0, DWORD dwData4, const char* pszKey, DWORD dwColor, BYTE ucData0C)
{
	m_set208.clear();
	FEATUREHUB_ENTRY208 info;
	info.dwData0	=dwData0;
	info.strKey		=pszKey;
	info.dwData4	=dwData4;
	info.dwColor	=dwColor;
	info.ucData0C	=ucData0C;
	m_set208.push_back(info);
	return true;
}

void CFeatureHub::SendMsg1041Act2(DWORD dwData, const char* pszSecond, const char* pszFirst)
{
	CMsg1041 msg;
	if (msg.Create(2, 9, pszFirst, dwData, pszSecond))
		msg.Send();
}

void CFeatureHub::SendMsg1041Act1(DWORD dwData, const char* pszSecond, const char* pszFirst)
{
	CMsg1041 msg;
	if (msg.Create(1, 0x0D, pszFirst, dwData, pszSecond))
		msg.Send();
}

void CFeatureHub::SendNameE8(DWORD dwData)
{
	CMsgName msg;
	if (msg.CreatePos(NAMEACT_232, (USHORT)dwData, 0))
		msg.Send();
}

const char* CFeatureHub::FormatLink(const char* pszText)
{
	if (!pszText)
		return NULL;
	char szName[256]	="";
	int nData0	=0;
	int nData1	=0;
	int nData2	=0;
	s_szLinkText[0]	=0;
	const char* pszMark	=strstr(pszText, "$[");
	const char* pszEnd	=NULL;
	if (pszMark)
		pszEnd	=strstr(pszMark, "]$");
	if (!pszMark || !pszEnd || pszEnd - pszMark <= 2)
	{
		SafeStrcpy(s_szLinkText, 256, pszText);
		return s_szLinkText;
	}
	char szMark[256]	="";
	SafeStrncpy(szMark, 256, pszMark, pszEnd - pszMark);
	if (sscanf(szMark, "$[%d %d %d %s", &nData0, &nData1, &nData2, szName) != 4)
	{
		SafeStrcpy(s_szLinkText, 256, pszText);
		return s_szLinkText;
	}
	char szPrefix[256]	="";
	SafeStrncpy(szPrefix, 256, pszText, pszMark - pszText);
	switch (nData0)
	{
	case 0:
		nData0	=4;
		break;
	case 1:
		nData0	=5;
		break;
	case 2:
		nData0	=7;
		break;
	case 3:
		nData0	=6;
		break;
	}
	DWORD dwColor	=FeatureHubQuery()->GetColor21C(nData2);
	sprintf(s_szLinkText, "</%x>%s</%x>[/%d/%d=%s]</%x>%s", 0xFFFFFF, szPrefix, dwColor, nData0, nData1, szName, 0xFFFFFF, pszEnd + 2);
	return s_szLinkText;
}

const char* CFeatureHub::StripColorTags(const char* pszText)
{
	if (!pszText)
		return NULL;
	s_szPlainText[0]	=0;
	std::vector<std::string> setPiece;
	const char* pszTag	=strstr(pszText, "</");
	char szPiece[256]	="";
	while (pszTag)
	{
		const char* pszClose	=strstr(pszTag, ">");
		if (!pszClose)
		{
			setPiece.push_back(std::string(pszTag));
			break;
		}
		SafeStrcpy(szPiece, 256, pszClose + 1);
		char* pszCut	=strstr(szPiece, "</");
		if (pszCut)
			*pszCut	=0;
		setPiece.push_back(std::string(szPiece));
		pszTag	=strstr(pszClose + 1, "</");
	}
	if (setPiece.size() == 0)
	{
		SafeStrcpy(s_szPlainText, 256, pszText);
		return s_szPlainText;
	}
	for (DWORD i = 0; i < setPiece.size(); i++)
	{
		const char* pszPiece	=setPiece[i].c_str();
		char szLine[256]	="";
		const char* pszMark	=strstr(pszPiece, "[/");
		const char* pszEnd	=NULL;
		if (pszMark)
			pszEnd	=strstr(pszMark, "]");
		if (pszMark && pszEnd && pszEnd - pszMark > 2)
		{
			int nData0	=0;
			int nData1	=0;
			char szName[256]	="";
			if (sscanf(pszMark, "[/%d/%d=%[^]]", &nData0, &nData1, szName) == 3)
			{
				char szPrefix[256]	="";
				SafeStrncpy(szPrefix, 256, pszPiece, pszMark - pszPiece);
				sprintf(szLine, "%s[%s]%s", szPrefix, szName, pszEnd + 1);
				SafeStrcat(s_szPlainText, 256, szLine);
				continue;
			}
		}
		SafeStrcat(s_szPlainText, 256, setPiece[i].c_str());
	}
	return s_szPlainText;
}

const char* CFeatureHub::FormatLinkName(const char* pszText)
{
	if (!pszText)
		return NULL;
	char szName[256]	="";
	int nData0	=0;
	int nData1	=0;
	int nData2	=0;
	s_szLinkName[0]	=0;
	const char* pszMark	=strstr(pszText, "$[");
	const char* pszEnd	=NULL;
	if (pszMark)
		pszEnd	=strstr(pszMark, "]$");
	if (!pszMark || !pszEnd || pszEnd - pszMark <= 2)
	{
		SafeStrcpy(s_szLinkName, 256, pszText);
		return s_szLinkName;
	}
	char szMark[256]	="";
	SafeStrncpy(szMark, 256, pszMark, pszEnd - pszMark);
	if (sscanf(szMark, "$[%d %d %d %s", &nData0, &nData1, &nData2, szName) != 4)
	{
		SafeStrcpy(s_szLinkName, 256, pszText);
		return s_szLinkName;
	}
	char szPrefix[256]	="";
	SafeStrncpy(szPrefix, 256, pszText, pszMark - pszText);
	sprintf(s_szLinkName, "%s[%s]%s", szPrefix, szName, pszEnd + 2);
	return s_szLinkName;
}

void CFeatureHub::InitColor21C()
{
	m_map21C[0]	=0xFFFFFF;
	m_map21C[1]	=0xFF00;
	m_map21C[2]	=0x80FF;
	m_map21C[3]	=0xFF0000;
	m_map21C[4]	=0xFF8040;
	m_map21C[5]	=0xFFC71A;
}

DWORD CFeatureHub::GetColor21C(int nKey)
{
	if (nKey < 0)
		return 0xFFFFFF;
	return m_map21C[nKey];
}

int CFeatureHub::FindColor21C(DWORD dwColor)
{
	for (std::map<int, DWORD>::iterator it = m_map21C.begin(); it != m_map21C.end(); it++)
	{
		if (it->second == dwColor)
			return it->first;
	}
	return -1;
}

void CFeatureHub::SetData218(int nData)
{
	m_nData218	=nData;
}

int CFeatureHub::GetData218()
{
	return m_nData218;
}

void CFeatureHub::SendItem120(OBJID id, DWORD dwData)
{
	CMsgItem msg;
	if (msg.Create(id, dwData, ITEMACT_120))
		msg.Send();
}

void CFeatureHub::Nop166(DWORD, DWORD, DWORD)
{
}

int CFeatureHub::GetEntry2C4Amount()
{
	return m_set2C4.size();
}

CItem* CFeatureHub::GetItem2C4(int nIndex)
{
	if (nIndex < 0 || (DWORD)nIndex >= m_set2C4.size())
		return NULL;
	OBJID idItem	=m_set2C4[nIndex];
	CItem* pItem	=g_objHero.GetItem(idItem, false);
	if (pItem)
		return pItem;
	const int nPosition[6]	={1, 2, 3, 4, 7, 8};
	for (int i = 0; i < 6; i++)
	{
		pItem	=g_objHero.GetEquipment(nPosition[i]);
		if (pItem && pItem->TestData340(4) && pItem->GetID() == idItem)
			return pItem;
	}
	for (DWORD j = 0; j < m_set294.size(); j++)
	{
		pItem	=m_set294[j];
		if (pItem && pItem->GetID() == idItem)
			return pItem;
	}
	if (!pItem)
		m_set2C4.erase(std::remove(m_set2C4.begin(), m_set2C4.end(), idItem), m_set2C4.end());
	return NULL;
}

static BOOL IsRecommendItem(CItem* pItem)
{
	return pItem->IsRecommendEquipment();
}

static bool FeatureHubFriendOnline(CFriend* pFriend)
{
	return pFriend && pFriend->IsOnline();
}

CItem* CFeatureHub::GetItem2C4ById(OBJID idItem)
{
	CItem* pItem	=g_objHero.GetItem(idItem, false);
	if (pItem)
		return pItem;
	const int nPosition[6]	={1, 2, 3, 4, 7, 8};
	for (int i = 0; i < 6; i++)
	{
		pItem	=g_objHero.GetEquipment(nPosition[i]);
		if (pItem && pItem->TestData340(4) && pItem->GetID() == idItem)
			return pItem;
	}
	for (DWORD j = 0; j < m_set294.size(); j++)
	{
		pItem	=m_set294[j];
		if (pItem && pItem->GetID() == idItem)
			return pItem;
	}
	if (!pItem)
		m_set2C4.erase(std::remove(m_set2C4.begin(), m_set2C4.end(), idItem), m_set2C4.end());
	return NULL;
}

void CFeatureHub::RebuildMaps()
{
	m_map234.erase(m_map234.begin(), m_map234.end());
	m_map244.erase(m_map244.begin(), m_map244.end());
	for (DWORD i = 0; i < m_set2C4.size(); i++)
	{
		OBJID idItem	=m_set2C4[i];
		CItem* pItem	=g_objHero.GetItem(idItem, false);
		if (pItem)
		{
			m_map234.insert(MAP_FEATUREHUB_MARK::value_type(pItem->GetID(), 0));
			continue;
		}
		for (DWORD j = 0; j < m_set294.size(); j++)
		{
			pItem	=m_set294[j];
			if (pItem && pItem->GetID() == idItem)
			{
				m_map234.insert(MAP_FEATUREHUB_MARK::value_type(pItem->GetID(), 0));
				break;
			}
		}
	}
	for (DWORD k = 0; k < m_set254.size(); k++)
	{
		CFriend* pFriend	=m_set254[k];
		if (pFriend)
			m_map244.insert(MAP_FEATUREHUB_MARK::value_type(pFriend->GetID(), 0));
	}
}

DWORD CFeatureHub::GetMapValue(int nMode, OBJID id)
{
	if (nMode == 0)
	{
		MAP_FEATUREHUB_MARK::iterator it	=m_map234.find(id);
		if (it != m_map234.end())
			return it->second;
	}
	else if (nMode == 1)
	{
		for (MAP_FEATUREHUB_MARK::iterator it = m_map244.begin(); it != m_map244.end(); it++)
		{
			if (it->first == id)
				return it->second;
		}
	}
	return 0;
}

void CFeatureHub::SetMapValue(int nMode, OBJID id, DWORD dwValue)
{
	if (nMode == 0)
	{
		MAP_FEATUREHUB_MARK::iterator it	=m_map234.find(id);
		if (it != m_map234.end())
			it->second	=dwValue;
	}
	else if (nMode == 1)
	{
		MAP_FEATUREHUB_MARK::iterator it	=m_map244.find(id);
		if (it != m_map244.end())
			it->second	=dwValue;
	}
}

void CFeatureHub::DelMapValue(int nMode, OBJID id)
{
	if (nMode == 0)
	{
		MAP_FEATUREHUB_MARK::iterator it	=m_map234.find(id);
		if (it != m_map234.end())
			m_map234.erase(it);
	}
	else if (nMode == 1)
	{
		MAP_FEATUREHUB_MARK::iterator it	=m_map244.find(id);
		if (it != m_map244.end())
			m_map244.erase(it);
	}
}

void CFeatureHub::UpdateEntry254()
{
	m_set254.erase(m_set254.begin(), m_set254.end());
	int nAmount	=g_objHero.GetFriendAmount(1);
	for (int i = 0; i < nAmount; i++)
	{
		CFriend* pFriend	=g_objHero.GetFriendByIndex(i, 1);
		if (!pFriend || pFriend->GetData08() <= 0)
			continue;
		m_set254.push_back(pFriend);
		OBJID idFriend	=pFriend->GetID();
		if (m_map244.find(idFriend) == m_map244.end())
			m_map244.insert(MAP_FEATUREHUB_MARK::value_type(pFriend->GetID(), 0));
	}
	if (m_set254.size() != 0)
		std::partition(m_set254.begin(), m_set254.end(), FeatureHubFriendOnline);
}

void CFeatureHub::DelEntry254(OBJID idFriend)
{
	std::deque<CFriend*>::iterator it;
	for (it = m_set254.begin(); it != m_set254.end(); it++)
	{
		if (*it && (*it)->GetID() == idFriend)
			break;
	}
	if (it == m_set254.end())
		return;
	m_set254.erase(it);
	this->DelMapValue(1, idFriend);
}

int CFeatureHub::GetEntry254Amount()
{
	return m_set254.size();
}

CFriend* CFeatureHub::GetEntry254ByIndex(int nIndex)
{
	if (nIndex < 0 || (DWORD)nIndex >= m_set254.size())
		return NULL;
	return m_set254[nIndex];
}

BOOL CFeatureHub::IsMapAllSet()
{
	for (std::deque<OBJID>::iterator itId = m_set2C4.begin(); itId != m_set2C4.end(); itId++)
	{
		MAP_FEATUREHUB_MARK::iterator it	=m_map234.find(*itId);
		if (it != m_map234.end() && it->second == 0)
			return FALSE;
	}
	for (MAP_FEATUREHUB_MARK::iterator it = m_map244.begin(); it != m_map244.end(); it++)
	{
		if (it->second == 0)
			return FALSE;
	}
	return TRUE;
}

void CFeatureHub::ClearMaps()
{
	m_map244.erase(m_map244.begin(), m_map244.end());
	m_map234.erase(m_map234.begin(), m_map234.end());
}

void CFeatureHub::RemoveEntry254(OBJID idFriend)
{
	this->DelEntry254(idFriend);
	this->DelMapValue(1, idFriend);
	this->UpdateEntry254();
	::PostCmd(CMD_NORMAL + 913, 1);
}

void CFeatureHub::ClearEntry2C4()
{
	m_set2C4.erase(m_set2C4.begin(), m_set2C4.end());
	m_map244.erase(m_map244.begin(), m_map244.end());
	m_map234.erase(m_map234.begin(), m_map234.end());
	this->ClearItem294();
}

void CFeatureHub::DelItem2C4(OBJID idItem)
{
	if (this->GetItem2C4ById(idItem))
	{
		std::deque<OBJID>::iterator itId	=std::find(m_set2C4.begin(), m_set2C4.end(), idItem);
		if (itId != m_set2C4.end())
			m_set2C4.erase(itId);
		for (std::deque<CItem*>::iterator it = m_set294.begin(); it != m_set294.end(); it++)
		{
			CItem* pItem	=*it;
			if (pItem && pItem->GetID() == idItem)
			{
				if (pItem)
					delete pItem;
				m_set294.erase(it);
				break;
			}
		}
	}
	this->UpdateEntry2C4();
	::PostCmd(CMD_NORMAL + 913, 0);
}

void CFeatureHub::PostEntry284()
{
	for (DWORD i = 0; i < m_set284.size(); i++)
		::PostCmd(CMD_NORMAL + 914, m_set284[i]);
}

void CFeatureHub::AddEntry284(DWORD dwData)
{
	m_set284.push_back(dwData);
}

void CFeatureHub::SendNameEB()
{
	CMsgName msg;
	if (msg.Create(NAMEACT_235, "", 0))
		msg.Send();
}

void CFeatureHub::ClearItem294()
{
	for (std::deque<CItem*>::iterator it = m_set294.begin(); it != m_set294.end(); it++)
	{
		if (*it)
			delete *it;
	}
	m_set294.erase(m_set294.begin(), m_set294.end());
}

void CFeatureHub::UpdateFlag308()
{
	if (m_set294.size() != 0 && !(m_dwData308 & 2))
		m_dwData308	|=2;
	for (int i = 0; i < g_objHero.GetItemAmount(PACKAGE_BAG); i++)
	{
		CItem* pItem	=g_objHero.GetItemByIndex(i, PACKAGE_BAG);
		if (pItem && pItem->IsEquipment() && pItem->TestData340(4))
		{
			if (!(m_dwData308 & 2))
				m_dwData308	|=2;
			break;
		}
	}
	const int nPosition[6]	={1, 2, 3, 4, 7, 8};
	for (int j = 0; j < 6; j++)
	{
		CItem* pItem	=g_objHero.GetEquipment(nPosition[j]);
		if (pItem && pItem->TestData340(4))
		{
			if (!(m_dwData308 & 2))
				m_dwData308	|=2;
			break;
		}
	}
	int nAmount	=g_objHero.GetFriendAmount(1);
	for (int k = 0; k < nAmount; k++)
	{
		CFriend* pFriend	=g_objHero.GetFriendByIndex(k, 1);
		if (pFriend && pFriend->GetData08() > 0)
		{
			if (!(m_dwData308 & 4))
				m_dwData308	|=4;
			break;
		}
	}
	if (this->FillEntry2F8())
	{
		if (!(m_dwData308 & 1))
			m_dwData308	|=1;
	}
	if ((BYTE)m_dwData308 & 7)
		::PostCmd(CMD_NORMAL + 912, 0);
}

void CFeatureHub::AddEntry234(OBJID idItem)
{
	if (m_map234.find(idItem) != m_map234.end())
		return;
	m_map234.insert(MAP_FEATUREHUB_MARK::value_type(idItem, 0));
}

void CFeatureHub::UpdateEntry2C4()
{
	m_set2C4.erase(m_set2C4.begin(), m_set2C4.end());
	for (int i = 0; i < g_objHero.GetItemAmount(PACKAGE_BAG); i++)
	{
		CItem* pItem	=g_objHero.GetItemByIndex(i, PACKAGE_BAG);
		if (pItem && pItem->IsEquipment() && pItem->TestData340(4))
		{
			m_set2C4.push_back(pItem->GetID());
			this->AddEntry234(pItem->GetID());
		}
	}
	const int nPosition[6]	={1, 2, 3, 4, 7, 8};
	for (int j = 0; j < 6; j++)
	{
		CItem* pItem	=g_objHero.GetEquipment(nPosition[j]);
		if (pItem && pItem->TestData340(4))
		{
			m_set2C4.push_back(pItem->GetID());
			this->AddEntry234(pItem->GetID());
		}
	}
	for (DWORD k = 0; k < m_set294.size(); k++)
	{
		CItem* pItem	=m_set294[k];
		if (pItem)
		{
			m_set2C4.push_back(pItem->GetID());
			this->AddEntry234(pItem->GetID());
		}
	}
}

void CFeatureHub::AddItem294(CItem* pItem)
{
	if (!pItem)
		return;
	m_set294.push_back(pItem);
}

void CFeatureHub::SendItem121(OBJID id, DWORD dwData)
{
	CMsgItem msg;
	if (msg.Create(id, dwData, ITEMACT_121))
		msg.Send();
}

void CFeatureHub::SendNameEE()
{
	CMsgName msg;
	if (msg.Create(NAMEACT_238, "", 0))
		msg.Send();
}

void CFeatureHub::SendNameEF()
{
	CMsgName msg;
	if (msg.Create(NAMEACT_239, "", 0))
		msg.Send();
}

void CFeatureHub::SendNameEF2()
{
	CMsgName msg;
	if (msg.Create(NAMEACT_239, "", 0))
		msg.Send();
}

BOOL CFeatureHub::GetDate2F4Text(char* pszText)
{
	if (m_dwData2F4 == 0 || m_dwData2F4 == 0xFF)
		return FALSE;
	struct tm* pTm	=::ServerTime();
	if (!pTm)
		return FALSE;
	__time32_t tNow	=::_mktime32(pTm);
	struct tm tmDate;
	memset(&tmDate, 0, sizeof(tmDate));
	int nDate	=(int)m_dwData2F4;
	tmDate.tm_year	=nDate / 10000 + 100;
	tmDate.tm_mon	=nDate % 10000 / 100 - 1;
	tmDate.tm_mday	=nDate % 100;
	__time32_t tDate	=::_mktime32(&tmDate);
	int nDays	=(int)(tDate - tNow) / 86400 + 1;
	char szText[5][128]	={"TH-number1", "TH-number2", "TH-number3", "TH-number4", "TH-number5"};
	if (nDays < 1 || nDays > 5 || !pszText)
		return FALSE;
	strcpy(pszText, szText[nDays - 1]);
	return TRUE;
}

void CFeatureHub::SetData2F4(DWORD dwData)
{
	m_dwData2F4	=dwData;
}

BOOL CFeatureHub::TestData2F4(int nMode)
{
	if (nMode == 9999)
		return m_dwData2F4 != 0 && m_dwData2F4 != 0xFF;
	if (nMode == 0)
		return m_dwData2F4 == 0;
	if (nMode == 0xFF)
		return m_dwData2F4 == 0xFF;
	return FALSE;
}

void CFeatureHub::PostData2F4()
{
	if (this->TestData2F4(9999))
	{
		::PostCmd(CMD_NORMAL + 917, 1);
		return;
	}
	if (this->TestData2F4(0xFF))
		::PostCmd(CMD_NORMAL + 917, 2);
}

BOOL CFeatureHub::FillEntry2F8()
{
	m_set2F8.erase(m_set2F8.begin(), m_set2F8.end());
	for (int i = 0; i < g_objHero.GetItemAmount(PACKAGE_BAG); i++)
	{
		CItem* pItem	=g_objHero.GetItemByIndex(i, PACKAGE_BAG);
		if (pItem && pItem->IsEquipment() && IsRecommendItem(pItem))
		{
			if (std::find(m_set2F8.begin(), m_set2F8.end(), pItem->GetID()) == m_set2F8.end())
				m_set2F8.push_back(pItem->GetID());
		}
	}
	const int nPosition[6]	={1, 2, 3, 4, 7, 8};
	for (int j = 0; j < 6; j++)
	{
		CItem* pItem	=g_objHero.GetEquipment(nPosition[j]);
		if (pItem && pItem->IsEquipment() && IsRecommendItem(pItem))
		{
			if (std::find(m_set2F8.begin(), m_set2F8.end(), pItem->GetID()) == m_set2F8.end())
				m_set2F8.push_back(pItem->GetID());
		}
	}
	return !m_set2F8.empty();
}

void CFeatureHub::UpdateEntry2F8(CItem* pItem)
{
	if (!pItem)
		return;
	if (IsRecommendItem(pItem))
	{
		if (std::find(m_set2F8.begin(), m_set2F8.end(), pItem->GetID()) != m_set2F8.end())
			return;
		m_set2F8.push_back(pItem->GetID());
		if (!m_set2F8.empty())
			::PostCmd(CMD_NORMAL + 922, 0);
		return;
	}
	if (IsRecommendItem(pItem))
		return;
	std::vector<OBJID>::iterator it	=std::find(m_set2F8.begin(), m_set2F8.end(), pItem->GetID());
	if (it == m_set2F8.end())
		return;
	m_set2F8.erase(it);
	::PostCmd(CMD_NORMAL + 922, 0);
}

void CFeatureHub::ClearEntry2F8()
{
	m_set2F8.erase(m_set2F8.begin(), m_set2F8.end());
}

void CFeatureHub::DelEntry2F8(OBJID idItem)
{
	if (m_set2F8.empty())
		return;
	std::vector<OBJID>::iterator it	=std::find(m_set2F8.begin(), m_set2F8.end(), idItem);
	if (it != m_set2F8.end())
		m_set2F8.erase(it);
	::PostCmd(CMD_NORMAL + 934, 0);
}

int CFeatureHub::GetEntry2F8Amount()
{
	return m_set2F8.size();
}

OBJID CFeatureHub::GetEntry2F8ByIndex(int nIndex)
{
	if (nIndex < 0 || m_set2F8.empty() || (DWORD)nIndex >= m_set2F8.size())
		return 0;
	return m_set2F8[nIndex];
}

void CFeatureHub::AddEntry2F8(OBJID idItem)
{
	m_set2F8.push_back(idItem);
}

DWORD CFeatureHub::GetData30C()
{
	return m_dwData30C;
}

void CFeatureHub::SetData30C(DWORD dwData)
{
	m_dwData30C	=dwData;
}

DWORD CFeatureHub::TestData308(DWORD dwMask)
{
	return m_dwData308 & dwMask;
}

void CFeatureHub::SetData308(DWORD dwData)
{
	m_dwData308	=dwData;
}

void CFeatureHub::ClearData308()
{
	m_dwData308	=0;
}

void CFeatureHub::SendMsg2051Act22(DWORD dwData)
{
	CMsg2051 msg;
	if (msg.Create(0x22, dwData, 1))
		msg.Send();
}

void CFeatureHub::SetData310(DWORD dwData)
{
	m_dwData310	=dwData;
}

DWORD CFeatureHub::GetData310()
{
	return m_dwData310;
}

void CFeatureHub::SetData314(DWORD dwData314, DWORD dwData318, DWORD dwData31C, DWORD dwData320, DWORD dwData324)
{
	m_dwData314	=dwData314;
	m_dwData318	=dwData318;
	m_dwData31C	=dwData31C;
	m_dwData320	=dwData320;
	m_dwData324	=dwData324;
}

void CFeatureHub::GetData314(DWORD* pdwData314, DWORD* pdwData318, DWORD* pdwData31C, DWORD* pdwData320, DWORD* pdwData324)
{
	*pdwData314	=m_dwData314;
	*pdwData318	=m_dwData318;
	*pdwData31C	=m_dwData31C;
	*pdwData320	=m_dwData320;
	*pdwData324	=m_dwData324;
}

void CFeatureHub::SetData314Part(DWORD dwData314, DWORD dwData318, DWORD dwData31C)
{
	m_dwData314	=dwData314;
	m_dwData318	=dwData318;
	m_dwData31C	=dwData31C;
}

void CFeatureHub::GetData314Part(DWORD* pdwData314, DWORD* pdwData318, DWORD* pdwData31C)
{
	*pdwData314	=m_dwData314;
	*pdwData318	=m_dwData318;
	*pdwData31C	=m_dwData31C;
}

void CFeatureHub::AddEntry328(const FEATUREHUB_ENTRY328* pEntry)
{
	m_set328.push_front(*pEntry);
}

int CFeatureHub::GetEntry328Amount()
{
	return m_set328.size();
}

FEATUREHUB_ENTRY328* CFeatureHub::GetEntry328ByIndex(int nIndex)
{
	if (nIndex < 0 || (DWORD)nIndex >= m_set328.size())
		return NULL;
	return &m_set328[nIndex];
}

void CFeatureHub::SetData358(DWORD dwTime)
{
	m_dwData358	=dwTime;
}

void CFeatureHub::ProcessHelp()
{
	if (m_dwData358 == 0)
		return;
	if (::TimeGet() - m_dwData358 > 15000 && !(m_dwData360 & 8))
	{
		if (g_objHero.TestStatus(USERSTATUS_DARKRED))
		{
			::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(8), 0);
			m_dwData360	|=8;
		}
	}
	if (::TimeGet() - m_dwData358 > 20000 && !(m_dwData360 & 0x10))
	{
		if (g_objHero.GetData11D8() && (int)g_objHero.GetData1588() < 3)
		{
			::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x10), 0);
			m_dwData360	|=0x10;
		}
	}
	if (::TimeGet() - m_dwData358 > 30000)
	{
		if (!(m_dwData360 & 1))
		{
			if (g_objHero.GetLev() >= 0x10 && g_objHero.GetLev() <= 0x14)
			{
				::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(1), 0);
				m_dwData360	|=1;
			}
		}
		int nCompatible	=0;
		RoleDataQueryEx()->GetCompatible("10004", &nCompatible);
		if (nCompatible == 1 && !(m_dwData360 & 4))
		{
			if ((int)g_objHero.QueryInstruct()->GetData10() / 100 >= 1)
			{
				OBJID idCard	=MyGameDataImpQuery()->GetCardShowIdByMask(4);
				int nValue	=(int)g_objHero.QueryInstruct()->GetData10() / 100;
				::PostMessage466(idCard, nValue);
				m_dwData360	|=4;
			}
		}
	}
	if (::TimeGet() - m_dwData358 > 60000 && ::TimeGet() - m_dwData358 < 60035 && !(m_dwData360 & 0x40))
	{
		if (g_objHero.GetLev() >= 0x33 && g_objHero.GetLev() <= 0x37 && !g_objHero.IsHaveStudent())
		{
			::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x40), 0);
			m_dwData360	|=0x40;
		}
	}
}

int CFeatureHub::CountEquipLevel()
{
	int nCount	=0;
	const int nPosition[6]	={1, 2, 3, 4, 7, 8};
	for (int i = 0; i < 6; i++)
	{
		CItem* pItem	=g_objHero.GetEquipment(nPosition[i]);
		if (!pItem)
			continue;
		ItemTypeInfo infoType;
		if (CItem::s_ItemData.GetItemTypeInfo(pItem->GetTypeID() + 10, infoType))
		{
			if ((DWORD)infoType.ucRequiredLevel <= g_objHero.GetLev())
				nCount++;
		}
	}
	return nCount;
}

void CFeatureHub::SetData368(DWORD dwData)
{
	m_dwData368	=dwData;
}

int CFeatureHub::GetRest368()
{
	if (g_objHero.GetLev() < 70)
		return 0;
	int nData6298	=(int)g_objHero.GetData6298()->GetData();
	if (nData6298 < 1)
		return 0;
	int nRest	=1 - (int)m_dwData368;
	if (nRest < 0)
		nRest	=0;
	return nRest;
}

DWORD CFeatureHub::GetData36C()
{
	return m_dwData36C;
}

void CFeatureHub::SetData36C(DWORD dwData)
{
	m_dwData36C	=dwData;
}

void CFeatureHub::Send1032_8C()
{
	CMsg1032 msg;
	if (msg.Create(0x8C, 0, 0))
		msg.Send();
}

void CFeatureHub::SetData370(DWORD dwData)
{
	m_dwData370	=dwData;
}

DWORD CFeatureHub::GetData370()
{
	return m_dwData370;
}

void CFeatureHub::SendDataArrayE7(DWORD dwData0, const DWORD* pData, int nAmount)
{
	if (nAmount < 0 || nAmount > 6)
		return;
	DWORD dwArray[7]	={dwData0, 0, 0, 0, 0, 0, 0};
	int nCount	=0;
	for (int i = 0; i < nAmount; i++)
	{
		dwArray[1 + i]	=pData[i];
		if ((int)pData[i] > 0)
			nCount++;
	}
	CMsgDataArray msg;
	if (msg.Create((unsigned char)_DATAARRAY_ACTION_231, nCount + 1, dwArray))
		msg.Send();
}

BOOL CFeatureHub::IsMarked374(OBJID id)
{
	return m_map374.find(id) != m_map374.end();
}

void CFeatureHub::SetMark374(OBJID id)
{
	m_map374.insert(MAP_FEATUREHUB_MARK::value_type(id, 0)).first->second	=1;
}

void CFeatureHub::DelMark374(OBJID id)
{
	MAP_FEATUREHUB_MARK::iterator it	=m_map374.find(id);
	if (it != m_map374.end())
		m_map374.erase(it);
}

void CFeatureHub::ClearMark374()
{
	m_map374.erase(m_map374.begin(), m_map374.end());
}

void CFeatureHub::SendNameF2(DWORD dwData)
{
	CMsgName msg;
	if (msg.Create(NAMEACT_242, "", dwData))
		msg.Send();
}

void CFeatureHub::SendNameF3()
{
	CMsgName msg;
	if (msg.Create(NAMEACT_243, "", 0))
		msg.Send();
}

void CFeatureHub::SendNameF4(DWORD dwData)
{
	CMsgName msg;
	if (msg.Create(NAMEACT_244, "", dwData))
		msg.Send();
}

void CFeatureHub::SendNameF5(DWORD dwData, long nValue)
{
	char szValue[64]	="";
	_ltoa(nValue, szValue, 10);
	CMsgName msg;
	if (msg.Create(NAMEACT_245, szValue, dwData))
		msg.Send();
}

void CFeatureHub::SendNameF6()
{
	CMsgName msg;
	if (msg.Create(NAMEACT_246, "", 0))
		msg.Send();
}

void CFeatureHub::SendNameFB()
{
	CMsgName msg;
	if (msg.Create(NAMEACT_251, "", 0))
		msg.Send();
}

void CFeatureHub::SendNameF7()
{
	CMsgName msg;
	if (msg.Create(NAMEACT_247, "", 0))
		msg.Send();
}

void CFeatureHub::SendNameFA()
{
	CMsgName msg;
	if (msg.Create(NAMEACT_250, "", 0))
		msg.Send();
}

void CFeatureHub::SendNameF8(DWORD dwData)
{
	CMsgName msg;
	if (msg.Create(NAMEACT_248, "", dwData))
		msg.Send();
}

void CFeatureHub::AddEntry384(FEATUREHUB_ENTRY384* pEntry)
{
	if (!pEntry)
		return;
	m_set384.push_back(pEntry);
}

FEATUREHUB_ENTRY384* CFeatureHub::GetEntry384ByIndex(int nIndex)
{
	if (nIndex < 0 || (DWORD)nIndex >= m_set384.size())
		return NULL;
	return m_set384[nIndex];
}

void CFeatureHub::ClearEntry384()
{
	for (VECTOR_FEATUREHUB_ENTRY384::iterator it = m_set384.begin(); it != m_set384.end(); it++)
	{
		if (*it)
			delete *it;
		*it	=NULL;
	}
	m_set384.erase(m_set384.begin(), m_set384.end());
}

DWORD CFeatureHub::GetData394()
{
	return m_dwData394;
}

void CFeatureHub::SetData394(DWORD dwData)
{
	m_dwData394	=dwData;
}

DWORD CFeatureHub::GetData398()
{
	return m_dwData398;
}

void CFeatureHub::SetData398(DWORD dwData)
{
	m_dwData398	=dwData;
}

BYTE CFeatureHub::GetData39C()
{
	return m_ucData39C;
}

void CFeatureHub::SetData39C(BYTE ucData)
{
	m_ucData39C	=ucData;
}

void CFeatureHub::GetBgPos(CMyPos* pPos, int nScreenX, int nScreenY)
{
	int nWorldX	=0, nWorldY	=0;
	g_objGameMap.Screen2World(nScreenX, nScreenY, nWorldX, nWorldY);
	int nBgX	=0, nBgY	=0;
	g_objGameMap.World2Bg(nWorldX, nWorldY, nBgX, nBgY);
	pPos->x	=nBgX;
	pPos->y	=nBgY;
}

void CFeatureHub::BuyVipItem(OBJID idType, DWORD , DWORD dwAmount)
{
	g_objHero.BuyItem(idType, dwAmount, RoleDataQueryEx()->GetVip(11), 2);
}

void CFeatureHub::SetDigits(DWORD dwDigits)
{
	m_dwData3A0	=dwDigits;
}

int CFeatureHub::GetDigit(int nPlace)
{
	return FeatureHubGetDigit(m_dwData3A0, nPlace);
}

void CFeatureHub::AddDigit(DWORD , int nPlace)
{
	m_dwData3A0	=FeatureHubAddDigit(m_dwData3A0, nPlace);
}

void CFeatureHub::SetInfo3A4(DWORD dwData3A4, const char* pszText, DWORD dwData3B8, DWORD dwData3BC)
{
	if (pszText)
		m_str3A8	=pszText;
	m_dwData3A4	=dwData3A4;
	m_dwData3B8	=dwData3B8;
	m_dwData3BC	=dwData3BC;
}

void CFeatureHub::GetInfo3A4(DWORD& dwData3A4, std::string& strText, DWORD& dwData3B8, DWORD& dwData3BC)
{
	dwData3A4	=m_dwData3A4;
	strText		=m_str3A8;
	dwData3B8	=m_dwData3B8;
	dwData3BC	=m_dwData3BC;
}

void CFeatureHub::SendMsg1053(DWORD dwData)
{
	CMsg1053 msg;
	if (msg.Create(dwData, 0, 0, NULL))
		msg.Send();
}

void CFeatureHub::SendBid(std::string strText, int nPrice)
{
	CMsg1043 msg;
	if (msg.Create(1, m_infoAuction.id, strText.c_str(), nPrice))
		msg.Send();
}

void CFeatureHub::SendAdvertText(const char* pszText)
{
	if (!pszText)
		return;
	m_str3C0	=pszText;
	CMsg1043 msg;
	if (msg.Create(3, m_infoAuction.id, pszText, 0))
		msg.Send();
}

void CFeatureHub::SendTakeIncome()
{
	CMsg1043 msg;
	if (msg.Create(4, m_infoAuction.id, NULL, 0))
		msg.Send();
}

void CFeatureHub::QueryBoard()
{
	for (int i = 0; i < 3; i++)
	{
		m_infoBoard[i].id		=0;
		m_infoBoard[i].nData4	=-1;
		m_infoBoard[i].str18	="";
		m_infoBoard[i].str8		="";
	}
	CMsg1043 msg;
	if (msg.Create(6, 0, NULL, 0))
		msg.Send();
}

void CFeatureHub::SendMsg1043ById(OBJID id, int nMode)
{
	CMsg1043 msg;
	if (nMode == 0)
	{
		if (msg.Create(2, id, NULL, 0))
			msg.Send();
	}
	else
	{
		if (msg.Create(7, id, NULL, 0))
			msg.Send();
	}
}

void CFeatureHub::SendQueryIncome()
{
	CMsg1043 msg;
	if (msg.Create(5, 0, NULL, 0))
		msg.Send();
}

void CFeatureHub::SetData4AC(DWORD dwData)
{
	m_dwData4AC	=dwData;
}

DWORD CFeatureHub::GetData4AC()
{
	return m_dwData4AC;
}

void CFeatureHub::SetAuction(const FEATUREHUB_AUCTION& info)
{
	m_infoAuction.Reset();
	m_infoAuction	=info;
}

void CFeatureHub::GetAuction(OBJID& id, int& nData4, std::string& str28, std::string& str18, DWORD& dwData8, DWORD& dwHour, DWORD& dwMinute, DWORD& dwData14, std::string& str38)
{
	id			=m_infoAuction.id;
	nData4		=m_infoAuction.nData4;
	str28		=m_infoAuction.str28;
	str18		=m_infoAuction.str18;
	dwData8		=m_infoAuction.dwData8;
	dwHour		=m_infoAuction.dwHour;
	dwMinute	=m_infoAuction.dwMinute;
	dwData14	=m_infoAuction.dwData14;
	str38		=m_infoAuction.str38;
}

void CFeatureHub::SetData3D0(DWORD dwData)
{
	m_dwData3D0	=dwData;
}

DWORD CFeatureHub::GetData3D0()
{
	return m_dwData3D0;
}

void CFeatureHub::SetStr3C0(std::string strText)
{
	m_str3C0	=strText;
}

void CFeatureHub::ApplyStr3C0(OBJID id)
{
	for (int i = 0; i < 3; i++)
	{
		if (m_infoBoard[i].id == id)
		{
			m_infoBoard[i].str8	=m_str3C0;
			return;
		}
	}
}

void CFeatureHub::GetBoard(int nIndex, OBJID& id, int& nData4, std::string& str8, std::string& str18)
{
	if (nIndex < 0 || nIndex >= 3)
		return;
	id		=m_infoBoard[nIndex].id;
	nData4	=m_infoBoard[nIndex].nData4;
	str8	=m_infoBoard[nIndex].str8;
	str18	=m_infoBoard[nIndex].str18;
}

void CFeatureHub::SetBoard(int nIndex, OBJID id, int nData4, std::string str8, std::string str18)
{
	if (nIndex < 0 || nIndex >= 3)
		return;
	m_infoBoard[nIndex].id		=id;
	m_infoBoard[nIndex].nData4	=nData4;
	m_infoBoard[nIndex].str8	=str8;
	m_infoBoard[nIndex].str18	=str18;
}

void CFeatureHub::GetBoardText(OBJID id, std::string& strText)
{
	for (int i = 0; i < 3; i++)
	{
		if (m_infoBoard[i].id == id)
		{
			strText	=m_infoBoard[i].str8;
			return;
		}
	}
}

void CFeatureHub::AddAdvert(const FEATUREHUB_ADVERT* pInfo)
{
	for (VECTOR_FEATUREHUB_ADVERT::iterator it = m_setAdvert.begin(); it != m_setAdvert.end(); it++)
	{
		if (it->idRole == pInfo->idRole)
		{
			it->nData4	=pInfo->nData4;
			it->str8	=pInfo->str8;
			it->dwTime	=0;
			return;
		}
	}
	m_setAdvert.push_back(*pInfo);
}

void CFeatureHub::DelAdvert(OBJID idRole)
{
	for (VECTOR_FEATUREHUB_ADVERT::iterator it = m_setAdvert.begin(); it != m_setAdvert.end(); it++)
	{
		if (it->idRole == idRole)
		{
			m_setAdvert.erase(it);
			return;
		}
	}
}

void CFeatureHub::ProcessAdvert()
{
	for (VECTOR_FEATUREHUB_ADVERT::iterator it = m_setAdvert.begin(); it != m_setAdvert.end(); it++)
	{
		if (it->str8.length() == 0 && it->nData4 != 2)
			continue;
		if (it->dwTime != 0 && ::TimeGet() <= m_nData3D8 + it->dwTime)
			continue;
		CPlayer* pPlayer	=g_objPlayerSet.GetPlayer(it->idRole, false);
		if (!pPlayer)
			continue;
		if (it->str8.length() == 0)
			continue;
		if (it->str8.length() < 0x80)
			pPlayer->Say(it->str8.c_str(), m_nData3D4, 1.0f);
		else if (it->str8.length() < 0x200)
			pPlayer->Say(it->str8.c_str(), m_nData3D4, 2.0f);
		it->dwTime	=::TimeGet();
	}
}

void CFeatureHub::SetData4B0(BYTE ucData)
{
	m_ucData4B0	=ucData;
}

BYTE CFeatureHub::GetData4B0()
{
	return m_ucData4B0;
}

void CFeatureHub::SetData4B4(DWORD dwData)
{
	m_dwData4B4	=dwData;
}

DWORD CFeatureHub::GetData4B4()
{
	return m_dwData4B4;
}

void CFeatureHub::SendLotteryPick(USHORT usData0, USHORT usData1)
{
	CMsg1032 msg;
	if (msg.Create(0x32, 1, usData0, usData1, 1, 1, 1))
		msg.Send();
}

void CFeatureHub::SetStr4B8(std::string strText)
{
	m_str4B8	=strText;
}

std::string* CFeatureHub::GetStr4B8()
{
	return &m_str4B8;
}

void CFeatureHub::MaskMutedWord(char* pszText)
{
	if (!pszText || strlen(pszText) == 0)
		return;
	VECTOR_SILENTWORD* pSet	=MyGameDataImpQuery()->GetSilentWord();
	if (!pSet)
		return;
	int nWide	=::MultiByteToWideChar(0, 0, pszText, -1, NULL, 0);
	WCHAR* pwszText	=new WCHAR[nWide + 1];
	memset(pwszText, 0, (nWide + 1) * sizeof(WCHAR));
	::MultiByteToWideChar(0, 0, pszText, -1, pwszText, nWide);
	BOOL bFound	=FALSE;
	for (UINT i = 0; i < pSet->size(); i++)
	{
		WCHAR* pwszWord	=(*pSet)[i];
		if (!pwszWord)
			continue;
		if (FeatureHubMaskWord(pwszText, pwszWord))
			bFound	=TRUE;
	}
	if (bFound)
	{
		int nLen	=::WideCharToMultiByte(0, 0, pwszText, -1, NULL, 0, NULL, NULL);
		::WideCharToMultiByte(0, 0, pwszText, -1, pszText, nLen, NULL, NULL);
	}
	if (pwszText)
		delete [] pwszText;
}

void CFeatureHub::AddSeized(int nList, const FEATUREHUB_SEIZED* pInfo)
{
	if (!pInfo->pItem && pInfo->nData28 != 1)
		return;
	m_setSeized[nList].push_back(*pInfo);
}

FEATUREHUB_SEIZED* CFeatureHub::GetSeized(int nList, short nIndex)
{
	if (nIndex < 0 || (UINT)nIndex >= m_setSeized[nList].size())
		return NULL;
	return &m_setSeized[nList][nIndex];
}

FEATUREHUB_SEIZED* CFeatureHub::FindSeized(int nList, OBJID idItem)
{
	for (UINT i = 0; i < m_setSeized[nList].size(); i++)
	{
		if (m_setSeized[nList][i].pItem && m_setSeized[nList][i].pItem->GetID() == idItem)
			return &m_setSeized[nList][i];
	}
	return NULL;
}

short CFeatureHub::GetSeizedAmount(int nList)
{
	return (short)m_setSeized[nList].size();
}

void CFeatureHub::ClearSeized(int nList)
{
	for (UINT i = 0; i < m_setSeized[nList].size(); i++)
	{
		if (m_setSeized[nList][i].pItem)
			delete m_setSeized[nList][i].pItem;
		m_setSeized[nList][i].pItem	=NULL;
	}
	m_setSeized[nList].clear();
}

void CFeatureHub::SendSeizedOp(int nMode, DWORD dwData)
{
	if (nMode == 2)
	{
		CMsg1142 msg;
		if (msg.Create(6, dwData))
			msg.Send();
	}
	else if (nMode == 1)
	{
		CMsg1142 msg;
		if (msg.Create(7, dwData))
			msg.Send();
	}
}

void CFeatureHub::QuerySeized(int nList, DWORD dwData10, DWORD dwData0C)
{
	this->ClearSeized(nList);

	USHORT usAction	=0;
	switch (nList)
	{
	case 1:	usAction	=1;	break;
	case 2:	usAction	=2;	break;
	case 3:	usAction	=3;	break;
	case 4:	usAction	=4;	break;
	}

	CMsg1142 msg;
	if (msg.Create(usAction, dwData10, dwData0C))
		msg.Send();
}

void CFeatureHub::QuerySeizedInfo(BOOL bData0, BOOL bData1)
{
	CMsg1142 msg;
	msg.CreateQuery(bData0, bData1);
	msg.Send();
}

void CFeatureHub::SendSeized8()
{
	CMsg1142 msg;
	if (msg.Create(8, 0))
		msg.Send();
}

void CFeatureHub::SetData5B8(DWORD dwData)
{
	m_dwData5B8	=dwData;
}

DWORD CFeatureHub::GetData5B8()
{
	return m_dwData5B8;
}

void CFeatureHub::SetData5BC(DWORD dwData)
{
	m_dwData5BC	=dwData;
}

DWORD CFeatureHub::GetData5BC()
{
	return m_dwData5BC;
}

static LPCSTR	s_pszSearchAccept[1]	={ "Accept: */*" };
void CFeatureHub::ReportSearch(int nType)
{
	char szHost[255]	="";
	char szObject[255]	="";
	char szParam[1024]	="";
	char szType[256]	="";
	strcpy(szHost, "localhost");
	strcpy(szObject, GameDataSetQuery()->GetStr(161659));
	strcpy(szParam, "?type=");
	sprintf(szType, "%d", nType);
	strcat(szParam, szType);
	strcat(szObject, szParam);
	HINTERNET hInternet	=::InternetOpenA("TYAgent", 0, NULL, NULL, 0);
	if (!hInternet)
		return;
	HINTERNET hConnect	=::InternetConnectA(hInternet, szHost, 80, NULL, NULL, 3, 0, 1);
	if (hConnect)
	{
		HINTERNET hRequest	=::HttpOpenRequestA(hConnect, "GET", szObject, NULL, NULL, s_pszSearchAccept, 0, 1);
		if (hRequest)
		{
			if (::HttpSendRequestA(hRequest, NULL, 0, NULL, 0))
				::InternetCloseHandle(hRequest);
		}
		::InternetCloseHandle(hConnect);
	}
	::InternetCloseHandle(hInternet);
}

void CFeatureHub::KeepItem(CItem* pItem)
{
	if (m_pItem5C0)
		this->ReleaseItem();
	m_pItem5C0	=pItem;
}

void CFeatureHub::ReleaseItem()
{
	if (!m_pItem5C0)
		return;
	g_objHero.m_dwGainAmount	=0;
	g_objHero.m_idGainItemType	=m_pItem5C0->GetTypeID();
	g_objHero.m_dwGainItemTime	=::TimeGet();
	if (!g_objHero.AddItem(m_pItem5C0, 1))
	{
		if (m_pItem5C0)
			delete m_pItem5C0;
		m_pItem5C0	=NULL;
		return;
	}
	::PostCmd(CMD_NORMAL + 3, 0);
	m_pItem5C0	=NULL;
}
