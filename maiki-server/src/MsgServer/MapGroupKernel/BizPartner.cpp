#include "windows.h"
#include "define.h"
#include "BizPartner.h"
#include "I_mydb.h"
#include "User.h"
#include "AllMsg.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "LeaveWord.h"
#include "MsgPartner.h"
char	szPartnerTable[] = _TBL_PARTNER;
MYHEAP_IMPLEMENTATION(CPartner,s_heap)

CPartner::CPartner()
{
	m_pData		= NULL;
	m_idProcess	= ID_NONE;
}

CPartner::~CPartner()
{
	if(m_pData)
	{
		m_pData->Update();
		m_pData->Release();
	}
}

bool CPartner::Create(IRecordset* pRes)
{
	ASSERT(!m_pData);

	m_pData = CPartnerData::CreateNew();
	CHECKF(m_pData);

	IF_NOT(m_pData->Create(pRes))
		return false;
	return true;
}

bool CPartner::Create(OBJID idUser, OBJID idTarget, LPCTSTR lpszName, DWORD dwDate)
{
	ASSERT(!m_pData);
	CHECKF(idUser && idTarget && lpszName);

	m_pData = CPartnerData::CreateNew();
	CHECKF(m_pData);

	IF_OK(m_pData->Create(Database(), ID_NONE))
	{
		m_pData->SetInt(PARTNERDATA_UserId, idUser);
		m_pData->SetInt(PARTNERDATA_PartnerId, idTarget);
		m_pData->SetStr(PARTNERDATA_PartnerName, lpszName, _MAX_NAMESIZE);
		m_pData->SetInt(PARTNERDATA_Date, dwDate);
		return m_pData->InsertRecord() != ID_NONE;
	}
	return false;
}

LPCTSTR CPartner::GetStr(int idx)
{
	CHECKF(m_pData);
	CHECKF(idx >= PARTNERDATA_Id && idx < PARTNERDATA_MAX);
	return m_pData->GetStr((PARTNERDATA)idx);
}

int CPartner::GetInt(int idx)
{
	CHECKF(m_pData);
	CHECKF(idx >= PARTNERDATA_Id && idx < PARTNERDATA_MAX);
	return m_pData->GetInt((PARTNERDATA)idx);
}

bool CPartner::SetInt(int idx, int nData, bool bUpdate)
{
	CHECKF(m_pData);
	CHECKF(idx >= PARTNERDATA_Id && idx < PARTNERDATA_MAX);
	m_pData->SetInt((PARTNERDATA)idx, nData);
	if(bUpdate)
		m_pData->Update();
	return true;
}

bool CPartner::GetInfo(PARTNERINFO* pInfo)
{
	CHECKF(m_pData);
	memset(pInfo, 0, sizeof(PARTNERINFO));
	OBJID	idPartner	= m_pData->GetInt(PARTNERDATA_PartnerId);
	CUser*	pUser		= UserManager()->GetUser(idPartner);
	pInfo->idPartner	= idPartner;
	pInfo->bOnline		= (pUser != NULL);
	pInfo->dwLookFace	= pUser ? pUser->GetLookFace() : 0;
	SafeCopy(pInfo->szName, m_pData->GetStr(PARTNERDATA_PartnerName), _MAX_NAMESIZE);
	if(IsFormal())
		pInfo->nHoursLeft	= 0;
	else
		pInfo->nHoursLeft	= HoursLeft(m_pData->GetInt(PARTNERDATA_Date), ::TimeGet(TIME_MINUTE));
	return true;
}

int CPartner::HoursLeft(DWORD dwDate, DWORD dwNow)
{
	if(dwDate == 0)
		return 0;

	int nPassed = ::HourStampDiff(dwNow/100, dwDate/100);

	if(nPassed >= 0 && nPassed < PARTNER_PROBATION_HOURS)
		return PARTNER_PROBATION_HOURS - nPassed;
	return 0;
}

bool CPartner::IsFormal()
{
	CHECKF(m_pData);
	return m_pData->GetInt(PARTNERDATA_Date) == 0;
}

bool CPartner::DeleteRecord()
{
	CHECKF(m_pData);

	IF_OK(m_pData->DeleteRecord())
	{
		SAFE_RELEASE(m_pData);
		return true;
	}
	return false;
}

CBizPartner::CBizPartner()
{
	m_pPartnerSet	= CPartnerSet::CreateNew(true);
	m_tCheck.Startup(3600);
}

CBizPartner::~CBizPartner()
{
	ClearPartners();
}

bool CBizPartner::Create(PROCESS_ID idProcess, CUser* pUser)
{
	CHECKF(m_pPartnerSet);
	CHECKF(pUser);

	m_idProcess	= idProcess;
	m_pOwner	= pUser;

	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE user_id=%u limit %d", _TBL_PARTNER, m_pOwner->GetID(), MAX_PARTNER_AMOUNT);
	IRecordset* pRes = Database()->CreateNewRecordset(szSQL, true);
	CAutoPtr<IRecordset>	pAutoRes(pRes);
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); pRes->MoveNext(), i++)
		{
			CPartner* pPartner = CPartner::CreateNew(m_idProcess);
			IF_OK(pPartner)
			{
				if(pPartner->Create(pRes))
				{
					if(HasPartner(pPartner->GetInt(PARTNERDATA_PartnerId)))
						pPartner->ReleaseByOwner();
					else
						m_pPartnerSet->AddObj(pPartner);
				}
				else
				{
					pPartner->ReleaseByOwner();
				}
			}
		}
	}
	CheckPartners(false);
	return true;
}

void CBizPartner::ClearPartners()
{
	CHECK(m_pPartnerSet);
	m_pPartnerSet->Clear();
}
bool CBizPartner::AddPartner(CUser* pTarget)
{
	CHECKF(m_pPartnerSet);
	CHECKF(m_pOwner);
	CHECKF(pTarget);

	if(HasPartner(pTarget->GetID()))
		return false;

	bool bRet = false;
	CPartner* pPartner = CPartner::CreateNew(m_idProcess);
	if(pPartner)
	{
		IF_OK(pPartner->Create( m_pOwner->GetID(), pTarget->GetID(), pTarget->GetName(), ::TimeGet(TIME_MINUTE) ))
		{
			bRet = m_pPartnerSet->AddObj(pPartner);
			if(!bRet)
				pPartner->ReleaseByOwner();
		}
		else
			pPartner->ReleaseByOwner();
	}
	return bRet;
}

bool CBizPartner::DelPartner(OBJID idPartner)
{
	CHECKF(m_pPartnerSet);
	CHECKF(m_pOwner);

	CPartner* pPartner = m_pPartnerSet->GetObj(idPartner);
	if(!pPartner)
		return false;
	if(!pPartner->DeleteRecord())
		return false;
	m_pPartnerSet->DelObj(idPartner);
	return true;
}

bool CBizPartner::HasPartner(OBJID idPartner)
{
	CHECKF(m_pPartnerSet);
	CHECKF(m_pOwner);

	return m_pPartnerSet->GetObj(idPartner) != NULL;
}

CPartner* CBizPartner::GetPartner(OBJID idPartner)
{
	CHECKF(m_pPartnerSet);
	CHECKF(m_pOwner);

	return m_pPartnerSet->GetObj(idPartner);
}

CPartner* CBizPartner::FindPartnerByName(LPCTSTR lpcszName)
{
	CHECKF(m_pPartnerSet);
	CHECKF(m_pOwner);

	CHECKF(lpcszName && strlen(lpcszName)>0);

	int nCount = 0;
	CPartnerSet::Iterator pPartner = m_pPartnerSet->NewEnum();
	while(pPartner.Next())
	{
		nCount++;
		if(strcmp(pPartner->GetStr(PARTNERDATA_PartnerName), lpcszName) == 0)
			return pPartner;

		if(nCount >= MAX_PARTNER_AMOUNT)
			break;
	}
	return NULL;
}

bool CBizPartner::IsPartner(OBJID idPartner)
{
	CHECKF(m_pPartnerSet);
	CHECKF(m_pOwner);
	CPartner* pPartner = m_pPartnerSet->GetObj(idPartner);
	if(pPartner && pPartner->IsFormal())
		return true;
	return false;
}

void CBizPartner::CheckPartners(bool bSynchro)
{
	CHECK(m_pPartnerSet);
	CHECK(m_pOwner);

	int nCount = 0;
	CPartnerSet::Iterator pPartner = m_pPartnerSet->NewEnum();
	while(pPartner.Next())
	{
		nCount++;
		if(CheckFormal(pPartner, bSynchro))
		{
			CUser* pTarget = UserManager()->GetUser(pPartner->GetInt(PARTNERDATA_PartnerId));
			if(pTarget && pTarget->QueryBizPartner())
				pTarget->QueryBizPartner()->CheckFormalById(m_pOwner->GetID(), bSynchro);
		}

		if(nCount >= MAX_PARTNER_AMOUNT)
			break;
	}
}

bool CBizPartner::CheckFormalById(OBJID idPartner, bool bSynchro)
{
	CHECKF(m_pPartnerSet);
	CHECKF(m_pOwner);

	CPartner* pPartner = m_pPartnerSet->GetObj(idPartner);
	if(!pPartner)
		return false;

	return CheckFormal(pPartner, bSynchro);
}

bool CBizPartner::CheckFormal(CPartner* pPartner, bool bSynchro)
{
	CHECKF(pPartner);
	CHECKF(m_pOwner);

	if(pPartner->IsFormal())
		return false;

	if(CPartner::HoursLeft(pPartner->GetInt(PARTNERDATA_Date), ::TimeGet(TIME_MINUTE)) > 0)
		return false;

	pPartner->SetInt(PARTNERDATA_Date, 0, true);

	PARTNERINFO	info;
	memset(&info, 0, sizeof(PARTNERINFO));
	pPartner->GetInfo(&info);
	if(bSynchro)
		SendPartnerInfo(m_pOwner, info);

	char	szBuf[1024];
	sprintf(szBuf, "Congratulations! You and %s are now business partners.", info.szName);
	CMsgName	msg;
	IF_OK(msg.Create( NAMEACT_BIZ_PARTNER_SUCC, szBuf))
		m_pOwner->SendMsg(&msg);
	return true;
}

void CBizPartner::OnTimer()
{
	if(m_tCheck.IsActive() && m_tCheck.ToNextTime())
		CheckPartners(true);
}

bool CBizPartner::GetPartnerInfo(OBJID idPartner, PARTNERINFO* pInfo)
{
	CHECKF(m_pPartnerSet);
	CHECKF(m_pOwner);

	CPartner* pPartner = m_pPartnerSet->GetObj(idPartner);
	if(!pPartner)
		return false;
	return pPartner->GetInfo(pInfo);
}

void CBizPartner::SendAll(CUser* pUser)
{
	CHECK(m_pPartnerSet);
	CHECK(m_pOwner);
	CHECK(pUser);

	int nCount = 0;
	CPartnerSet::Iterator pPartner = m_pPartnerSet->NewEnum();
	while(pPartner.Next())
	{
		nCount++;
		PARTNERINFO	info;
		if(pPartner->GetInfo(&info))
			SendPartnerInfo(pUser, info);

		if(nCount >= MAX_PARTNER_AMOUNT)
			break;
	}
}

void CBizPartner::SendInfo(CUser* pUser, OBJID idPartner)
{
	CHECK(m_pPartnerSet);
	CHECK(m_pOwner);
	CHECK(pUser);

	CPartner* pPartner = m_pPartnerSet->GetObj(idPartner);
	if(pPartner)
	{
		PARTNERINFO	info;
		if(pPartner->GetInfo(&info))
			SendPartnerInfo(pUser, info);
	}
}

void CBizPartner::SendPartnerInfo(CUser* pUser, PARTNERINFO& info)
{
	CHECK(m_pOwner);
	CHECK(pUser);

	CMsgPartner	msg;
	IF_OK(msg.Create( actionQueryPartnerData, &info))
		pUser->SendMsg(&msg);
}
void CBizPartner::BroadcastOnline(bool bOnline)
{
	CHECK(m_pPartnerSet);
	CHECK(m_pOwner);

	if(m_pPartnerSet->Size() == 0)
		return;

	PARTNERINFO	info;
	memset(&info, 0, sizeof(PARTNERINFO));
	info.idPartner	= m_pOwner->GetID();
	info.dwLookFace	= m_pOwner->GetLookFace();
	info.nHoursLeft	= 0;
	info.bOnline	= bOnline;
	SafeCopy(info.szName, m_pOwner->GetName(), _MAX_NAMESIZE);
	USHORT	usAction = bOnline ? actionPartnerOnline : actionPartnerOffline;
	CMsgPartner	msg;
	IF_NOT(msg.Create(usAction, &info))
		return;

	int nCount = 0;
	CPartnerSet::Iterator pPartner = m_pPartnerSet->NewEnum();
	while(pPartner.Next())
	{
		nCount++;
		CUser* pTarget = UserManager()->GetUser(pPartner->GetInt(PARTNERDATA_PartnerId));
		if(pTarget)
			pTarget->SendMsg(&msg);

		if(nCount >= MAX_PARTNER_AMOUNT)
			break;
	}
}
void CBizPartner::BeforeDelRole()
{
	CHECK(m_pPartnerSet);
	CHECK(m_pOwner);

	if(m_pPartnerSet->Size() == 0)
		return;

	DEBUG_TRY
	vector<CPartner*>	setPartner;
	int nCount = 0;
	CPartnerSet::Iterator pPartner = m_pPartnerSet->NewEnum();
	while(pPartner.Next())
	{
		CPartner* pObj = pPartner;
		nCount++;
		setPartner.push_back(pObj);

		if(nCount >= MAX_PARTNER_AMOUNT)
			break;
	}

	CLeaveWord* pLeaveWord = MapGroup(PID)->GetLeaveWord();

	char	szFormal[1024];
	sprintf(szFormal, "Your business partner %s has left this world.", m_pOwner->GetName());
	char	szProbation[1024];
	sprintf(szProbation, "Your business partner (in trial period) %s has left this world forever.", m_pOwner->GetName());

	for(int i = 0; i < setPartner.size(); i++)
	{
		CPartner* pObj = setPartner[i];
		OBJID idPartner = pObj->GetInt(PARTNERDATA_PartnerId);
		CUser* pTarget = UserManager()->GetUser(idPartner);
		if(pTarget)
		{
			CBizPartner* pTargetBiz = pTarget->QueryBizPartner();
			if(pTargetBiz && pTargetBiz->DelPartner(m_pOwner->GetID()))
			{
				CMsgPartner	msg;
				IF_OK(msg.Create2(actionPartnerRoleDel, m_pOwner->GetID()))
					pTarget->SendMsg(&msg);
				pTarget->SendSysMsg(pObj->IsFormal() ? szFormal : szProbation);
			}
		}
		else
		{
			SQLBUF	szSQL;
			sprintf(szSQL, "DELETE FROM %s WHERE user_id=%u AND partner_id=%u LIMIT 1", _TBL_PARTNER, idPartner, m_pOwner->GetID());
			Database()->ExecuteSQL(szSQL, true);

			if(pLeaveWord)
			{
				PARTNERINFO	info;
				memset(&info, 0, sizeof(PARTNERINFO));
				pObj->GetInfo(&info);
				pLeaveWord->InsertWords("SYSTEM", info.szName, pObj->IsFormal() ? szFormal : szProbation, 0);
			}
		}

		DelPartner(idPartner);

		if(nCount >= MAX_PARTNER_AMOUNT)
			break;
	}
	DEBUG_CATCH("CBizPartner::BeforeDelRole()")
}
