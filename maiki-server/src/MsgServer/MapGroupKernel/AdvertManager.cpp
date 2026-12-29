#include "AdvertManager.h"
#include "AllMsg.h"
#include "MsgAdvertList.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "User.h"
#include "GameMap.h"
#include <vector>
char	szAdvertQueueTable[]	= "cq_advert_queue";
const DWORD	ADVERT_REGION_MASK	= 0x80;
CAdvertManager::CAdvertManager()
{
	for(int i = 0; i < MK_ADVERT_TYPE_AMOUNT; i++)
	{
		m_tm[i].Clear();
		memset(&m_advert[i], 0, sizeof(MK_ADVERT_SHOW));
	}
	m_idLastAdvert	= ID_NONE;
}

CAdvertManager::~CAdvertManager()
{
	for(int i = 0; i < MK_ADVERT_TYPE_AMOUNT; i++)
	{
		ADVERT_SET::iterator it = m_setAdvert[i].begin();
		for(; it != m_setAdvert[i].end(); it++)
		{
			CAdvertData* pData = *it;
			if(pData)
				pData->Release();
		}
		m_setAdvert[i].clear();
	}
}

bool CAdvertManager::Create(IDatabase* pDb, PROCESS_ID idProcess)
{
	m_idProcess		= idProcess;
	m_idLastAdvert	= ID_NONE;

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s ", "cq_advert_queue");
	IRecordset* pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		UINT nAmount = pRes->RecordCount();
		if(nAmount > 0)
		{
			ADVERT_SET	setTemp[MK_ADVERT_TYPE_AMOUNT];
			for(UINT i = 0; i < nAmount; i++)
			{
				CAdvertData* pData = CAdvertData::CreateNew();
				IF_OK(pData && pData->Create(pRes))
				{
					int nType = pData->GetInt(ADVERT_Type);
					if(nType >= 0 && nType < MK_ADVERT_TYPE_AMOUNT)
					{
						setTemp[nType].push_back(pData);
						m_idLastAdvert	= __max(m_idLastAdvert, pData->GetID());
					}
					else
						pData->Release();
				}
				pRes->MoveNext();
			}

			for(int i = 0; i < MK_ADVERT_TYPE_AMOUNT; i++)
			{
				if(setTemp[i].size() > 0)
				{
					CAdvertData* pFirst = *setTemp[i].begin();
					m_setAdvert[i].push_back(pFirst);
					setTemp[i].erase(setTemp[i].begin());
					OBJID	idHead		= pFirst->GetID();
					OBJID	idTailNext	= pFirst->GetInt(ADVERT_NextId);
					while(!setTemp[i].empty())
					{
						ADVERT_SET::iterator it = setTemp[i].begin();
						for(; it != setTemp[i].end(); it++)
						{
							CAdvertData* pData = *it;
							if(pData)
							{
								if((OBJID)pData->GetInt(ADVERT_NextId) == idHead)
								{
									idHead	= pData->GetID();
									m_setAdvert[i].insert(m_setAdvert[i].begin(), pData);
									break;
								}
								else if(pData->GetID() == idTailNext)
								{
									idTailNext	= pData->GetInt(ADVERT_NextId);
									m_setAdvert[i].push_back(pData);
									break;
								}
							}
						}
						if(it == setTemp[i].end())
							break;
						setTemp[i].erase(it);
					}
				}
			}
		}
		pRes->Release();
	}
	return true;
}

bool CAdvertManager::ShowAdvert(MK_ADVERT_SHOW* pAdvert)
{
	if(!pAdvert)
		return false;

	char szType[2];
	sprintf(szType, "%d", pAdvert->nType + 1);
	szType[1] = 0;
	CMsgTalk msg;
	IF_OK(msg.Create( pAdvert->szName, ALLUSERS_NAME, pAdvert->szWords, szType, 0xffffff, _TXTATR_MARKET_ADVERT))
	{
		CUserManager::Iterator pUser = UserManager()->NewEnum();
		while(pUser.Next())
		{
			CGameMap* pMap = pUser->GetMap();
			if(pMap && pMap->IsInRegionType(ADVERT_REGION_MASK, pUser->GetPosX(), pUser->GetPosY()))
				pUser->SendMsg(&msg);
		}
	}

	char szSQL[1024];
	sprintf(szSQL, "INSERT INTO %s set type=%d, user_id=%u, user_name='%s', publish_time=%d, addition=%u, words='%s'",
				"cq_advert_log", pAdvert->nType, pAdvert->idUser, pAdvert->szName, TimeGet(TIME_SECOND), pAdvert->dwAddition, pAdvert->szWords);
	Database()->ExecuteSQL(szSQL, false);
	return true;
}

bool CAdvertManager::ShowNext(int nType)
{
	CHECKF(IsValidType(nType));
	if(m_setAdvert[nType].size() <= 0)
		return false;

	bool bResult = false;
	CAdvertData* pData = *m_setAdvert[nType].begin();
	if(pData)
	{
		memset(&m_advert[nType], 0, sizeof(MK_ADVERT_SHOW));
		m_advert[nType].nType		= pData->GetInt(ADVERT_Type);
		m_advert[nType].id			= pData->GetID();
		m_advert[nType].idUser		= pData->GetInt(ADVERT_UserId);
		m_advert[nType].dwAddition	= pData->GetInt(ADVERT_Addition);
		SafeCopy(m_advert[nType].szName, pData->GetStr(ADVERT_UserName), _MAX_NAMESIZE);
		SafeCopy(m_advert[nType].szWords, pData->GetStr(ADVERT_Words), _MAX_ADVERT_SIZE);
		ShowAdvert(&m_advert[nType]);
		pData->DeleteRecord();
		pData->Release();
		bResult = true;
	}
	m_setAdvert[nType].erase(m_setAdvert[nType].begin());
	return bResult;
}

bool CAdvertManager::Publish(CUser* pUser, int nType, LPCTSTR szWords)
{
	if(!szWords)
		return false;
	int nLen = strlen(szWords);
	CHECKF((nLen>0 && nLen < _MAX_ADVERT_SIZE));
	if(!IsValidType(nType, pUser))
		return false;

	if(!(m_tm[nType].IsActive() && !m_tm[nType].ToNextTime()) && m_setAdvert[nType].size() <= 0)
	{
		if(!m_tm[nType].IsActive())
			m_tm[nType].Startup(ADVERT_SHOW_SECS);
		memset(&m_advert[nType], 0, sizeof(MK_ADVERT_SHOW));
		m_advert[nType].nType		= nType;
		m_advert[nType].idUser		= pUser->GetID();
		m_advert[nType].dwAddition	= 0;
		SafeCopy(m_advert[nType].szName, pUser->GetName(), _MAX_NAMESIZE);
		SafeCopy(m_advert[nType].szWords, szWords, _MAX_ADVERT_SIZE);
		if(ShowAdvert(&m_advert[nType]))
		{
			char szText[1024];
			sprintf(szText, "Advertisement posted on board No. %d.", nType + 1);
			CMsgTalk msg;
			IF_OK(msg.Create(_TXTATR_MESSAGEBOX, szText))
				pUser->SendMsg(&msg);
			return true;
		}
	}

	CAdvertData* pData = CAdvertData::CreateNew();
	IF_OK(pData && pData->Create(Database(), ID_NONE))
	{
		pData->SetInt(ADVERT_Type, nType);
		pData->SetInt(ADVERT_UserId, pUser->GetID());
		pData->SetStr(ADVERT_UserName, pUser->GetName(), _MAX_NAMESIZE);
		pData->SetInt(ADVERT_CreateTime, TimeGet(TIME_SECOND));
		pData->SetStr(ADVERT_Words, szWords, _MAX_ADVERT_SIZE);
		pData->InsertRecord();
		if(m_setAdvert[nType].size() > 0)
		{
			CAdvertData* pLast = m_setAdvert[nType].back();
			if(pLast)
			{
				pLast->SetInt(ADVERT_NextId, pData->GetID());
				pLast->Update();
			}
		}
		m_setAdvert[nType].push_back(pData);
		m_idLastAdvert	= pData->GetID();

		int nAmount = m_setAdvert[nType].size();
		char szText[1024];
		sprintf(szText, "Advertisement accepted. On board No. %d your message is number %d in the queue and will be posted in about %d minutes.", nType + 1, nAmount, nAmount*10);
		CMsgTalk msg;
		IF_OK(msg.Create(_TXTATR_MESSAGEBOX, szText))
			pUser->SendMsg(&msg);
		return true;
	}
	return false;
}

int CAdvertManager::MoveUp(int nType, OBJID idAdvert, int nStep)
{
	if(!IsValidType(nType))
		return -3;
	if(idAdvert > m_idLastAdvert)
		return -3;

	ADVERT_SET::iterator it = m_setAdvert[nType].begin();
	CAdvertData* pData = NULL;
	int nPos = 0;
	for(; it != m_setAdvert[nType].end(); it++, nPos++)
	{
		pData = *it;
		if(pData && pData->GetID() == idAdvert)
			break;
	}
	if(it == m_setAdvert[nType].end())
		return -1;

	int nDist = std::distance(m_setAdvert[nType].begin(), it);
	int nMove = (nDist < nStep) ? nDist : nStep;
	if(nMove == 0)
		return -2;
	ADVERT_SET::iterator itNew = it;
	std::advance(itNew, -nMove);
	int nNewPos = nPos - nMove;
	if(nNewPos <= 0)
		nNewPos = 0;

	pData->SetInt(ADVERT_Addition, pData->GetInt(ADVERT_Addition) + nStep);
	ADVERT_SET::iterator itPrev = it;
	itPrev--;
	CAdvertData* pPrev = *itPrev;
	if(pPrev)
	{
		pPrev->SetInt(ADVERT_NextId, pData->GetInt(ADVERT_NextId));
		pPrev->Update();
	}
	m_setAdvert[nType].erase(it);
	if(itNew != m_setAdvert[nType].begin())
	{
		ADVERT_SET::iterator itBefore = itNew;
		itBefore--;
		CAdvertData* pBefore = *itBefore;
		if(pBefore)
		{
			pBefore->SetInt(ADVERT_NextId, pData->GetID());
			pBefore->Update();
		}
	}
	ADVERT_SET::iterator itIns = m_setAdvert[nType].insert(itNew, pData);
	itIns++;
	if(itIns != m_setAdvert[nType].end())
	{
		CAdvertData* pNext = *itIns;
		if(pNext)
			pData->SetInt(ADVERT_NextId, pNext->GetID());
	}
	pData->Update();
	return nNewPos;
}

bool CAdvertManager::OnTimer()
{
	for(int i = 0; i < MK_ADVERT_TYPE_AMOUNT; i++)
	{
		if(!m_tm[i].IsActive())
		{
			if(m_advert[i].idUser == ID_NONE && ShowNext(i))
				m_tm[i].Startup(ADVERT_SHOW_SECS);
		}
		else if(m_tm[i].ToNextTime())
		{
			if(!ShowNext(i))
				m_tm[i].Clear();
		}
	}
	return true;
}

void CAdvertManager::SendList(CUser* pUser, int nType, int nPageNo, int nBoard)
{
	CHECK(nPageNo > 0);
	CHECK(IsValidType( nType, pUser ));

	int nEnd = nPageNo * ADVERT_PER_PAGE;
	if(nEnd - ADVERT_PER_PAGE > (int)m_setAdvert[nType].size())
		return;

	CMsgAdvertList	msg0;
	CMsgAdvertList	msg1;
	msg0.Create(nPageNo, 0, nBoard);
	msg1.Create(nPageNo, 1, nBoard);
	int nAmount0 = 0;
	int i = 0;
	ADVERT_SET::iterator it = m_setAdvert[nType].begin();
	for(; it != m_setAdvert[nType].end() && i < nEnd; it++, i++)
	{
		if(i >= nEnd - ADVERT_PER_PAGE)
		{
			ADVERTLIST_INFO	info;
			memset(&info, 0, sizeof(info));
			CAdvertData* pData = *it;
			if(pData)
			{
				info.dwType		= nType + 1;
				info.id			= pData->GetID();
				info.dwIndex	= i + 1;
				info.idOwner	= pData->GetInt(ADVERT_UserId);
				info.dwData		= pData->GetInt(ADVERT_Addition);
				SafeCopy(info.szName, pData->GetStr(ADVERT_UserName), _MAX_NAMESIZE);
				SafeCopy(info.szWords, pData->GetStr(ADVERT_Words), _MAX_ADVERT_SIZE);
				if(nAmount0 <= ADVERT_PART0_LAST)
				{
					msg0.Append(&info);
					nAmount0++;
				}
				else
					msg1.Append(&info);
			}
		}
	}
	if(nAmount0 > 0 || nPageNo == 1)
	{
		pUser->SendMsg(&msg0);
		pUser->SendMsg(&msg1);
	}
}

void CAdvertManager::SendMyList(CUser* pUser, int nType, int nPageNo)
{
	CHECK(nPageNo > 0);
	CHECK(IsValidType( nType, pUser ));

	int nEnd = nPageNo * ADVERT_PER_PAGE;
	if(nEnd - ADVERT_PER_PAGE > (int)m_setAdvert[nType].size())
		return;

	OBJID idUser = pUser->GetID();
	std::vector<ADVERTLIST_INFO>	setInfo;
	int nPos = 1;
	ADVERT_SET::iterator it = m_setAdvert[nType].begin();
	for(; it != m_setAdvert[nType].end(); it++, nPos++)
	{
		CAdvertData* pData = *it;
		if(pData && (OBJID)pData->GetInt(ADVERT_UserId) == idUser && pData->GetInt(ADVERT_Type) == nType)
		{
			ADVERTLIST_INFO	info;
			memset(&info, 0, sizeof(info));
			info.id			= pData->GetID();
			info.idOwner	= idUser;
			info.dwType		= nType + 1;
			info.dwIndex	= nPos;
			SafeCopy(info.szName, pData->GetStr(ADVERT_UserName), _MAX_NAMESIZE);
			info.dwData		= pData->GetInt(ADVERT_Addition);
			SafeCopy(info.szWords, pData->GetStr(ADVERT_Words), _MAX_ADVERT_SIZE);
			setInfo.push_back(info);
		}
	}

	CMsgAdvertList	msg0;
	CMsgAdvertList	msg1;
	msg0.Create(nPageNo, 0, 1);
	msg1.Create(nPageNo, 1, 1);
	int nAmount0 = 0;
	for(int i = 0; i < setInfo.size() && i < nEnd; i++)
	{
		if(i >= nEnd - ADVERT_PER_PAGE)
		{
			if(nAmount0 <= ADVERT_PART0_LAST)
			{
				msg0.Append(&setInfo[i]);
				nAmount0++;
			}
			else
				msg1.Append(&setInfo[i]);
		}
	}
	if(nAmount0 > 0 || nPageNo == 1)
	{
		pUser->SendMsg(&msg0);
		pUser->SendMsg(&msg1);
	}
}

void CAdvertManager::SendListAt(CUser* pUser, int nType, OBJID idAdvert)
{
	CHECK(pUser);
	CHECK(IsValidType( nType, pUser ));

	int nPos = 0;
	ADVERT_SET::iterator it = m_setAdvert[nType].begin();
	for(; it != m_setAdvert[nType].end(); it++, nPos++)
	{
		CAdvertData* pData = *it;
		if(pData && pData->GetID() == idAdvert)
		{
			SendList(pUser, nType, nPos/ADVERT_PER_PAGE + 1, 2);
			return;
		}
	}
}

bool CAdvertManager::IsValidType(int nType, CUser* pUser)
{
	return nType >= 0 && nType < MK_ADVERT_TYPE_AMOUNT;
}
