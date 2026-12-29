#include "winsock2.h"
#include "IpAddressSet.h"
#include "MapGroup.h"
CIPAddrSet::CIPAddrSet()		{}

void CIPAddrSet::Release()		{ delete this; }

CIPAddrSet::~CIPAddrSet()		{}

bool CIPAddrSet::Create()
{
	char szSQL[1024];
	sprintf(szSQL, "SELECT id, code, ip1, ip2 FROM %s ORDER BY id", "cq_ip_address");
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	IF_OK(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			IPADDR_INFO	info;
			info.dwCode	= pRes->GetInt(1);
			info.dwIP1	= pRes->GetInt(2);
			info.dwIP2	= pRes->GetInt(3);
			m_setIP.push_back(info);
			pRes->MoveNext();
		}
	}

	return true;
}

DWORD CIPAddrSet::GetCode(DWORD dwIP)
{
	DWORD	dwAddr = htonl(dwIP);
	int		nLow	= 0;
	int		nHigh	= m_setIP.size() - 1;
	while(nLow <= nHigh)
	{
		int	nMid = (nLow + nHigh) / 2;
		if(dwAddr >= m_setIP[nMid].dwIP1 && dwAddr <= m_setIP[nMid].dwIP2)
			return m_setIP[nMid].dwCode;

		if(dwAddr > m_setIP[nMid].dwIP2)
			nLow	= nMid + 1;
		else if(dwAddr < m_setIP[nMid].dwIP1)
			nHigh	= nMid - 1;
	}

	return 0;
}
