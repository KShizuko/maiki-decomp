#include "Merge.h"
#include "MapGroup.h"
#include "GameConfig.h"
#include "User.h"
#include "WorldKernel/StrChecker.h"
#include "AutoPtr.h"

struct MK_MERGE_NAME_COL		{ const char* pszTable; const char* pszCol; };
static const MK_MERGE_NAME_COL	s_setNameCol[] = {
	{ "cq_announce",				"name" },
	{ "cq_donation_dynasort_rec",	"user_name" },
	{ "cq_dyna_rank_rec",			"user_name" },
	{ "cq_enemy",					"Enemyname" },
	{ "cq_family",					"leader_name" },
	{ "cq_family",					"create_name" },
	{ "cq_friend",					"friendname" },
	{ "cq_partner",					"partner_name" },
	{ "cq_syndicate",				"leader_name" },
	{ "cq_tutor",					"user_name" },
	{ "cq_tutor",					"tutor_name" },
	{ "cq_user",					"mate" },
};
struct MK_MERGE_ID_COL			{ const char* pszTable; const char* pszIdCol; const char* pszNameCol; };
static const MK_MERGE_ID_COL	s_setIdCol[] = {
	{ "cq_announce",				"user_id",		"name" },
	{ "cq_addresslist",				"link_id",		"link_name" },
	{ "cq_donation_dynasort_rec",	"user_id",		"user_name" },
	{ "cq_dyna_rank_rec",			"user_id",		"user_name" },
	{ "cq_enemy",					"enemy",		"enemyname" },
	{ "cq_family",					"leader_id",	"leader_name" },
	{ "cq_partner",					"partner_id",	"partner_name" },
	{ "cq_friend",					"friend",		"friendname" },
	{ "cq_pk_item",					"target_id",	"target_name" },
	{ "cq_pk_item",					"hunter_id",	"hunter_name" },
	{ "cq_syndicate",				"leader_id",	"leader_name" },
	{ "cq_tutor",					"user_id",		"user_name" },
	{ "cq_tutor",					"tutor_id",		"tutor_name" },
};
void CMerge::UpdateNameByName(LPCTSTR szOldName, LPCTSTR szNewName)
{
	CHECK(szOldName && szNewName && szOldName[0] && szNewName[0]);

	char szSQL[1024] = "";
	for(int i = 0; i < sizeof(s_setNameCol)/sizeof(s_setNameCol[0]); i++)
	{
		sprintf(szSQL, "UPDATE %s SET %s='%s' WHERE %s='%s' LIMIT 2000000000", s_setNameCol[i].pszTable, s_setNameCol[i].pszCol, szNewName, s_setNameCol[i].pszCol, szOldName);
		Database()->ExecuteSQL(szSQL);
	}
	sprintf(szSQL, "UPDATE cq_dynanpc SET owner_name='%s' WHERE owner_name='%s' && ownertype=1 LIMIT 2000000000", szNewName, szOldName);
	Database()->ExecuteSQL(szSQL);
}

void CMerge::UpdateNameByID(OBJID idObj, LPCTSTR szName, LPCTSTR szNewName)
{
	char szSQL[1024];
	for(int i = 0; i < sizeof(s_setIdCol)/sizeof(s_setIdCol[0]); i++)
	{
		sprintf(szSQL, "UPDATE %s SET %s='%s' WHERE %s=%u LIMIT 200000", s_setIdCol[i].pszTable, s_setIdCol[i].pszNameCol, szNewName, s_setIdCol[i].pszIdCol, idObj);
		Database()->ExecuteSQL(szSQL);
	}
	sprintf(szSQL, "UPDATE cq_dynanpc SET owner_name='%s' WHERE owner_id=%u && ownertype=1 LIMIT 2000000000", szNewName, idObj);
	Database()->ExecuteSQL(szSQL);
}

void CMerge::ProcessForceRename()
{
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM cq_dup_name WHERE type=4 && complete=1");
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(!pRes)
		return;

	for(UINT i = 0; i < pRes->RecordCount(); i++)
	{
		if(pRes->GetInt(2) == 4)
		{
			UpdateNameByID(pRes->GetInt(3), pRes->GetStr(5), pRes->GetStr(6));
			pRes->SetInt(1, 2);
			pRes->UpdateRecord(true);
		}
		pRes->MoveNext();
	}
}

bool CMerge::Create()
{
	ProcessForceRename();

	m_bMerge	= false;
	CConfigData* pConfig = ConfigSet()->QueryConfig(6003);
	if(pConfig && pConfig->GetInt(CONFIGDATA_DATA1) > 0)
		m_bMerge	= true;

	if(m_bMerge)
	{
		char szSQL[1024];
		sprintf(szSQL, "SELECT * FROM cq_dup_name WHERE type>=1 && type<=3 && complete=1");
		CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
		if(pRes)
		{
			for(UINT i = 0; i < pRes->RecordCount(); i++)
			{
				if(pRes->GetInt(2) == 1)
					UpdateNameByName(pRes->GetStr(5), pRes->GetStr(6));
				pRes->SetInt(1, 2);
				pRes->UpdateRecord(true);
				pRes->MoveNext();
			}
		}
	}
	return true;
}

bool CMerge::IsLegalName(LPCTSTR pszName)
{
	if(!pszName || strlen(pszName) < 2 || strlen(pszName) >= _MAX_NAMESIZE)
		return false;
	if(!::NameStrCheck((char*)pszName))
		return false;
	if(!StrChecker()->IsLegal(pszName))
		return false;
	return true;
}

bool CMerge::IsForceRenameName(LPCTSTR pszName)
{
	return strstr(pszName, "强制改名") != NULL;
}

bool CMerge::CheckMergeFly(CUser* pUser, LPCTSTR pszAccept)
{
	CHECKF(pUser);

	char szOldName[_MAX_NAMESIZE];
	SafeCopy(szOldName, pUser->GetName(), _MAX_NAMESIZE);
	if(!IsForceRenameName(szOldName))
		return false;
	if(!IsLegalName(pszAccept))
	{
		pUser->SendSysMsg("Invalid name.");
		return false;
	}

	char szSQL[1024];
	sprintf(szSQL, "SELECT count(*) FROM cq_user WHERE name = '%s'", pszAccept);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes->GetInt(0) > 0)
	{
		pUser->SendMessageBox("Your new name is the same as another player's. Please choose another name.");
		return false;
	}

	sprintf(szSQL, "UPDATE cq_user SET name='%s' WHERE id=%u LIMIT 1", pszAccept, pUser->GetID());
	Database()->ExecuteSQL(szSQL);
	sprintf(szSQL, "INSERT INTO cq_dup_name SET complete=1, old_name='%s', name='%s', new_name='%s', object_id=%u, type=4", szOldName, szOldName, pszAccept, pUser->GetID());
	Database()->ExecuteSQL(szSQL);
	pUser->SendMessageBox("You have already applied for a name change. Please check tomorrow.");
	::MyLogSave("gmlog/chg_error_name", "account_id:%u user_id:%u old_name:%s new_name:%s", pUser->GetAccountID(), pUser->GetID(), szOldName, pszAccept);
	return true;
}
