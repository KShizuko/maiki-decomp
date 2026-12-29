#include "User.h"
#include "MapGroup.h"
#include "MsgUserAttrib.h"
#include "MsgName.h"
void CUser::SetBusiness(int nBusiness, bool bSynchro)
{
	m_data.SetBusiness(nBusiness, true);
	if(bSynchro)
	{
		CMsgUserAttrib msg;
		IF_OK(msg.Create(this->GetID(), _USERATTRIB_BUSINESS, nBusiness))
			this->SendMsg(&msg);
	}
}

bool CUser::BindBusiness(bool bSynchro)
{
	SetBusiness(0xFF, bSynchro);
	DWORD	dwTime	= ::TimeGet(TIME_MINUTE);
	::MyLogSave("gmlog/business", "login: User[%s][%u], BusinessTime[%d], time[%d]", this->GetName(), this->GetID(), dwTime / 10000, dwTime);
	return true;
}

bool CUser::ApplyBusiness()
{
	CHECKF(this->GetBusiness() == 0);
	SetBusiness(::TimeGet(TIME_MINUTE, 432000) / 10000, true);
	return true;
}

void CUser::CancelBusiness()
{
	CHECK(this->GetBusiness() != 0);
	int nData = (this->GetBusiness() != 0xFF);
	SetBusiness(0, true);

	CMsgName msg;
	IF_OK(msg.CreateHead(NAMEACT_CANCEL_BUSINESS,nData))
		this->SendMsg(&msg);
	::MyLogSave("gmlog/business", "cancel: User[%s][%u], time[%d]", this->GetName(), this->GetID(), ::TimeGet(TIME_MINUTE));
}

void CUser::BusinessBindSucc()
{
	BindBusiness(true);
	CMsgName msg;
	IF_OK(msg.CreateHead(NAMEACT_BUSINESS_BIND_SUCC, 0))
		this->SendMsg(&msg);
}

bool CUser::CheckBusiness()
{
	DWORD dwBusiness = this->GetBusiness();
	if(dwBusiness && dwBusiness != 0xFF && ::TimeGet(TIME_MINUTE) / 10000 >= dwBusiness)
		return BindBusiness(true);
	return false;
}

int CUser::GetBusinessRemainDays()
{
	DWORD dwBusiness = this->GetBusiness();
	if(dwBusiness && dwBusiness != 0xFF)
	{
		DWORD dwToday = ::TimeGet(TIME_MINUTE) / 10000;
		if(dwToday < dwBusiness)
			return ::DateStampDiff(dwBusiness, dwToday);
	}
	return 0;
}
