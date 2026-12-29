#include "AuctionStorage.h"
#include "MapGroup.h"

CAuctionStorage::CAuctionStorage()
{
}
CAuctionStorage::~CAuctionStorage() 
{
	DEBUG_TRY
	pAUCTION_STORAGE_INFO pInfo;
    for(int i = 0; i < m_SetAuctionQueue.size(); i++)
	{
		pInfo = m_SetAuctionQueue.pop();
		if(pInfo)
			SAFE_DELETE(pInfo);
	}
	m_SetAuctionQueue.clear();
	for(int i = 0;i < m_SetSysAuction.size();i++)
	{
		pInfo = m_SetSysAuction.pop();
		if(pInfo)
			SAFE_DELETE(pInfo);
	}
	m_SetSysAuction.clear();
	DEBUG_CATCH("CAuctionStorage::~CAuctionStorage() ERROR!")
}
bool CAuctionStorage::Create(OBJID idNpc,int iType,IDatabase* pDb)
{
	CHECKF(idNpc);
    CHECKF(pDb);
	SQLBUF	szSQL;
	DEBUG_TRY
	if(iType == PLAYER_ITEM)
		sprintf(szSQL, "SELECT * FROM %s WHERE auction_id=%u and state=%d LIMIT %d", _TBL_AUCTION,idNpc,PLAYER_ITEM,AUCTION_PACKAGE_MAX);
	else if(iType == SYSTEM_ITEM)
		sprintf(szSQL, "SELECT * FROM %s WHERE auction_id=%u and state=%d LIMIT %d", _TBL_AUCTION,idNpc,SYSTEM_ITEM,AUCTION_SYSTEM_MAX);
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(!pRes)
		return true;
	for(UINT i = 0; i < pRes->RecordCount(); i++)
	{
		pAUCTION_STORAGE_INFO pInfo = new AUCTION_STORAGE_INFO;
		if(LoadInfo(pRes,pInfo))
		{
			if(iType == PLAYER_ITEM)
				m_SetAuctionQueue.push(pInfo);
			else
			{
				pInfo->idPlayer = 0;
				if(!strcmp(pInfo->szPlayer,""))
					SafeCopy(pInfo->szPlayer,SYSTEM_NAME,_MAX_NAMESIZE);
				m_SetSysAuction.push(pInfo);
			}
		}
		pRes->MoveNext();
	}
	DEBUG_CATCH("CAuctionStorage::Create Error!")
	return true;
}

bool CAuctionStorage::Create(IRecordset* pRes)
{
	return true;
}

bool CAuctionStorage::LoadInfo(IRecord* pRes,pAUCTION_STORAGE_INFO pInfo)
{
	CHECKF(pRes);
	pInfo->id				 = pRes->LoadDWord("id");
	pInfo->idAuction         = pRes->LoadDWord("auction_id");
	pInfo->idItem		   	 = pRes->LoadDWord("item_id");
	pInfo->dwValue           = pRes->LoadDWord("value");
	pInfo->iState            = pRes->LoadDWord("state");
    pRes->LoadString(pInfo->szPlayer, "auction_player", _MAX_NAMESIZE);
	return true;
}
pAUCTION_STORAGE_INFO CAuctionStorage::CreateInfo(OBJID id, OBJID idAuction, const char* szPlayer, OBJID idItem, DWORD dwValue, UCHAR nState)
{
	CHECKF(id != ID_NONE);
	pAUCTION_STORAGE_INFO pInfo = new AUCTION_STORAGE_INFO;
	CHECKF(pInfo);
	pInfo->idAuction	= idAuction;
	pInfo->idItem		= idItem;
	pInfo->dwValue		= dwValue;
	pInfo->id			= id;
	pInfo->iState		= nState;
	SafeCopy(pInfo->szPlayer, szPlayer, _MAX_NAMESIZE);
	return pInfo;
}
OBJID CAuctionStorage::CreateRecord(OBJID idAuction,const char* szPlayer,OBJID idItem, DWORD dwValue,UCHAR nType, IDatabase* pDb)
{
	CHECKF( pDb);
	SQLBUF	szSQL;
	sprintf(szSQL, "INSERT %s SET auction_id=%d, auction_player='%s', item_id=%d, value=%u, state=%d",
		_TBL_AUCTION, idAuction,szPlayer,idItem, dwValue,nType);
	pDb->ExecuteSQL(szSQL);
	return pDb->GetInsertId();
}

bool CAuctionStorage::DeleteRecord(OBJID id,IDatabase* pDb)
{
	SQLBUF	szSQL;
	sprintf(szSQL, "DELETE FROM %s WHERE id=%u", _TBL_AUCTION, id);
	return(pDb->ExecuteSQL(szSQL));
}
