#include "User.h"
#include "MapGroup.h"
#include "AllMsg.h"
#include "MsgDataArray.h"
#include "MsgSchoolMember.h"
#include "MsgTalk.h"
#include "MsgName.h"
#include "Tutor.h"
#include "TutorexpManager.h"
#include "TutorDataSet.h"
#include "GameLogicFunc.h"
#include "EudemonOfficial.h"
#include "UserManager.h"
#include "I_MDatabase.h"
extern I_MemDb*	g_pMemDb;	char	szTutorContriTable[]		= "cq_tutor_contributions";	char	szGrandTutorContriTable[]	= "cq_tutor_contributions2";
#include "GameConfig.h"
#include "VariableSet.h"
#include "Eudemon.h"
bool CUser::AddTutor(OBJID idTutor, LPCTSTR szName)
{
	CHECKF(szName);
	m_pTutor	= CTutor::CreateNew();
	if (m_pTutor)
	{
		if (m_pTutor->CreateRecord(this->GetID(), idTutor, this->GetName(), szName, ::DateStamp(0)))
		{
			CUser* pTarget = UserManager()->GetUser(idTutor);
			if (pTarget)
			{
				CMsgSchoolMember msg;
				if (msg.Create(MESSAGEBOARD_ADDMEMBER, NULL, 0))
				{
					msg.Append(RELATION_TEACHER, MEMBERSTATUS_ONLINE, pTarget, m_pTutor->GetInfo());
					SendMsg(&msg);
				}
				pTarget->AddStudentRef(m_pTutor->GetInfo());
				if (pTarget->m_pTutor && pTarget->m_pTutor->GetInfo()->dwBetrayalFlag == 0)
					m_idGrandTutor	= pTarget->m_pTutor->GetTutorID();
				m_dwTutorLev	= pTarget->GetLev();
			}
			CTutorexpManager::SetUserData1(idTutor, GetID());
			return true;
		}
		else
			SAFE_DELETE (m_pTutor);
	}
	return false;
}
#include "MsgPos.h"
void CUser::RestoreTutor()
{
	CHECK(m_pTutor);
	m_pTutor->SetBetrayalFlag(0, true);
	OBJID idTutor = m_pTutor->GetTutorID();
	CUser* pTutorUser = UserManager()->GetUser(idTutor);
	if (pTutorUser)
	{
		pTutorUser->SetStudentBetrayal(GetID(), 0);
		CMsgSchoolMember msg;
		if (msg.Create(MESSAGEBOARD_UPDATEMEMBER, NULL, 0))
		{
			msg.Append(RELATION_TEACHER, MEMBERSTATUS_ONLINE, pTutorUser, m_pTutor->GetInfo());
			SendMsg(&msg);
		}
		CMsgSchoolMember msgTutor;
		if (msgTutor.Create(MESSAGEBOARD_UPDATEMEMBER, NULL, 0))
		{
			msgTutor.Append(RELATION_STUDENT, MEMBERSTATUS_ONLINE, this, m_pTutor->GetInfo());
			pTutorUser->SendMsg(&msgTutor);
		}
	}
	else
	{
		CMsgSchoolMember msg;
		if (msg.Create(MESSAGEBOARD_UPDATEMEMBER, NULL, 0))
		{
			msg.AppendTutor(RELATION_TEACHER, MEMBERSTATUS_OFFLINE, m_pTutor->GetInfo());
			SendMsg(&msg);
		}
	}
	CTutorexpManager::SetUserData1(idTutor, GetID());
}

void CUser::SetStudentBetrayal(OBJID idStudent, DWORD dwFlag)
{
	for (int i = 0; i < m_setStudent.size(); i++)
	{
		CTutor* pTutor = m_setStudent[i];
		if (pTutor && pTutor->GetUserID() == idStudent)
		{
			pTutor->SetBetrayalFlag(dwFlag, false);
			return;
		}
	}
}

bool CUser::BetrayTutor()
{
	if (!m_pTutor)
		return false;
	if (m_pTutor->GetInfo()->dwBetrayalFlag)
		return false;

	this->SendSysMsg("You ended the mentorship with %s. You cannot take another mentor for 3 days!", m_pTutor->GetTutorName());

	if (this->GetLev() >= LEAVETUTOR_LEVEL)
	{
		__int64	i64ExpPunish	= ::ExpPointToExp(18000, this->GetLev());
		IF_OK(i64ExpPunish > 0)
			this->AwardBattleExp(-1*i64ExpPunish);
	}

	int nDay = ::DateStamp(0) % 10000;
	m_pTutor->SetBetrayalFlag(nDay, true);
	OBJID idTutor = m_pTutor->GetTutorID();
	CUser* pTutorUser = UserManager()->GetUser(idTutor);
	if (pTutorUser)
	{
		pTutorUser->SetStudentBetrayal(GetID(), nDay);
		CMsgSchoolMember msg;
		if (msg.Create(MESSAGEBOARD_UPDATEMEMBER, NULL, 0))
		{
			msg.Append(RELATION_TEACHER, MEMBERSTATUS_ONLINE, pTutorUser, m_pTutor->GetInfo());
			SendMsg(&msg);
		}
		CMsgSchoolMember msgTutor;
		if (msgTutor.Create(MESSAGEBOARD_UPDATEMEMBER, NULL, 0))
		{
			msgTutor.Append(RELATION_STUDENT, MEMBERSTATUS_ONLINE, this, m_pTutor->GetInfo());
			pTutorUser->SendMsg(&msgTutor);
		}
	}
	else
	{
		CMsgSchoolMember msg;
		if (msg.Create(MESSAGEBOARD_UPDATEMEMBER, NULL, 0))
		{
			msg.AppendTutor(RELATION_TEACHER, MEMBERSTATUS_OFFLINE, m_pTutor->GetInfo());
			SendMsg(&msg);
		}
	}
	UpdateTutorShareBattle();
	CTutorexpManager::SetUserData0(idTutor, GetID());
	return true;
}

bool CUser::DelTutor()
{
	if (!m_pTutor)
		return false;

	OBJID idTutor = m_pTutor->GetTutorID();
	m_pTutor->DeleteRecord(Database());

	CMsgSchoolMember	msg;
	if (msg.Create(MESSAGEBOARD_DELMEMBER, NULL, 0))
	{
		if (msg.Append(RELATION_TEACHER, MEMBERSTATUS_OFFLINE, idTutor))
			SendMsg(&msg);
	}

	OBJID idUser = GetID();
	CUser* pUser = UserManager()->GetUser(idTutor);
	if (pUser)
		pUser->DelStudentRef(idUser);

	SAFE_DELETE (m_pTutor);
	DeleteContributions(idTutor, idUser);
	memset(&m_infoTutorSharePart93, 0, sizeof(m_infoTutorSharePart93));
	m_idGrandTutor	= ID_NONE;
	SAFE_RELEASE (m_pTutorContriData);
	SAFE_RELEASE (m_pGrandTutorContri);
	CTutorexpManager::SetUserData0(idTutor, idUser);
	return true;
}

bool CUser::DelTutorRef()
{
	if (!m_pTutor)
		return false;
	SendSysMsg("Your mentor %s feels unable to teach you and has ended the mentorship.", m_pTutor->GetTutorName());

	OBJID idTutor = m_pTutor->GetTutorID();
	SAFE_DELETE (m_pTutor);
	memset(&m_infoTutorSharePart93, 0, sizeof(m_infoTutorSharePart93));
	m_idGrandTutor	= ID_NONE;
	SAFE_RELEASE (m_pTutorContriData);
	SAFE_RELEASE (m_pGrandTutorContri);

	CMsgSchoolMember	msg;
	if (msg.Create(MESSAGEBOARD_DELMEMBER, NULL, 0))
	{
		if (msg.Append(RELATION_TEACHER, MEMBERSTATUS_OFFLINE, idTutor))
			SendMsg(&msg);
	}
	return true;
}

CTutor* CUser::GetStudent(OBJID idStudent)
{
	TUTOR_SET::iterator it = m_setStudent.begin();
	for (; it != m_setStudent.end(); it++)
	{
		CTutor* pTutor = *it;
		if (pTutor->GetUserID() == idStudent)
			return pTutor;
	}
	return NULL;
}
bool CUser::AddStudentRef(const TutorInfoStruct* pInfo)
{
	CHECKF (pInfo);

	TUTOR_SET::iterator it = m_setStudent.begin();
	for (; it != m_setStudent.end(); it++)
	{
		CTutor* pTutor = *it;
		if (pTutor->GetUserID() == pInfo->idUser && pTutor->GetTutorID() == this->GetID())
			return false;
	}

	CTutor* pTutor = CTutor::CreateNewTutor(pInfo);
	if (pTutor)
	{
		m_setStudent.push_back(pTutor);
		CMsgSchoolMember	msg;
		if (msg.Create(MESSAGEBOARD_ADDMEMBER, NULL, 0))
		{
			CUser* pUser = UserManager()->GetUser(pTutor->GetUserID());
			if (pUser)
			{
				if (msg.Append(RELATION_STUDENT, MEMBERSTATUS_ONLINE, pUser, pTutor->GetInfo()))
					SendMsg(&msg);
			}
			else
			{
				if (msg.AppendStudent(RELATION_STUDENT, MEMBERSTATUS_OFFLINE, pTutor->GetInfo()))
					SendMsg(&msg);
			}
		}
		return true;
	}
	return false;
}

bool CUser::DelStudent(OBJID idStudent)
{
	TUTOR_SET::iterator it = m_setStudent.begin();
	for (; it != m_setStudent.end(); it++)
	{
		CTutor* pTutor = *it;
		if (pTutor->GetUserID() == idStudent && pTutor->GetTutorID() == GetID())
		{
			this->SendSysMsg("You ended the mentorship with %s.", pTutor->GetUserName());

			idStudent = pTutor->GetUserID();
			pTutor->DeleteRecord(Database());
			SAFE_DELETE (pTutor);
			m_setStudent.erase(it);

			AwardTutorExp(-300);

			CMsgSchoolMember	msg;
			if (msg.Create(MESSAGEBOARD_DELMEMBER, NULL, 0))
			{
				if (msg.Append(RELATION_STUDENT, MEMBERSTATUS_OFFLINE, idStudent))
					SendMsg(&msg);
			}

			CUser* pUser = UserManager()->GetUser(idStudent);
			if (pUser)
				pUser->DelTutorRef();

			OBJID idTutor = GetID();
			DeleteContributions(idTutor, idStudent);
			CTutorexpManager::SetUserData0(idTutor, idStudent);
			return true;
		}
	}
	return false;
}

bool CUser::DelStudentRef(OBJID idStudent)
{
	TUTOR_SET::iterator it = m_setStudent.begin();
	for (; it != m_setStudent.end(); it++)
	{
		CTutor* pTutor = *it;
		if (pTutor->GetUserID() == idStudent && pTutor->GetTutorID() == GetID())
		{
			this->SendSysMsg("Your apprentice %s ended the mentorship with you.", pTutor->GetUserName());
			SAFE_DELETE (pTutor);
			m_setStudent.erase(it);

			CMsgSchoolMember	msg;
			if (msg.Create(MESSAGEBOARD_DELMEMBER, NULL, 0))
			{
				if (msg.Append(RELATION_STUDENT, MEMBERSTATUS_OFFLINE, idStudent))
					SendMsg(&msg);
			}

			return true;
		}
	}
	return false;
}

bool CUser::CreateAllTutor(IDatabase* pDb)
{
	IRecordset*	pRes = g_pMemDb->GetRecordset(GetID(), 3);
	if(pRes)
	{
		m_pTutor = CTutor::CreateNew();
		if(m_pTutor)
		{
			if(!m_pTutor->Create(pRes))
				SAFE_DELETE (m_pTutor);
		}
		SAFE_RELEASE (pRes);
	}

	pRes = g_pMemDb->GetRecordset(GetID(), 4);
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++)
		{
			CTutor*	pTutor = CTutor::CreateNew();
			if(pTutor)
			{
				if(pTutor->Create(pRes))
					m_setStudent.push_back(pTutor);
				else
					SAFE_DELETE (pTutor);
			}
			pRes->MoveNext();
		}
		SAFE_RELEASE (pRes);
	}

	CTutorexpData* pTutorexp = TutorexpManager()->AddTutorexpRef(GetID(), GetID());
	m_setTutorExpRecord[0] = GetID();
	if (GetLev() >= 50 && !pTutorexp)
	{
		TUTOREXP_ST st = { GetID(), (int)GetLev() };
		TutorexpManager()->CreateTutorexp(&st);
	}

	SQLBUF		szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE tutor_id=%u LIMIT 15", "cq_tutor_contributions", GetID());
	IRecordset* pContri = pDb->CreateNewRecordset(szSQL);	CAutoPtr<IRecordset> autoContri(pContri);
	if (pContri)
	{
		for (int i = 0; i < pContri->RecordCount(); i++)
		{
			TUTORCONTRI_INFO info;
			info.nType			= 0;
			info.idStudent		= pContri->GetInt(TUTORCONTRIDATA_STUDENTID);
			info.nUplevTime		= pContri->GetInt(TUTORCONTRIDATA_UPLEVTIME);
			info.nGodTime		= pContri->GetInt(TUTORCONTRIDATA_GODTIME);
			info.nRebornTimes	= pContri->GetInt(TUTORCONTRIDATA_REBORNTIMES);
			SafeCopy(info.szName, pContri->GetStr(TUTORCONTRIDATA_STUDENTNAME), _MAX_NAMESIZE);
			m_setTutorContri.push_back(info);
			pContri->MoveNext();
		}
	}
	for (int i = 0; i < m_setTutorContri.size(); i++)
	{
		sprintf(szSQL, "SELECT * FROM %s WHERE tutor_id=%u LIMIT 15", "cq_tutor_contributions2", m_setTutorContri[i].idStudent);
		IRecordset* pContri2 = pDb->CreateNewRecordset(szSQL);	CAutoPtr<IRecordset> autoContri2(pContri2);
		if (pContri2)
		{
			TUTORCONTRI_SET* pSet = new TUTORCONTRI_SET;
			CHECKF(pSet);
			m_mapStudentContri[m_setTutorContri[i].idStudent] = pSet;
			for (int j = 0; j < pContri2->RecordCount(); j++)
			{
				TUTORCONTRI_INFO info;
				info.nType			= 1;
				info.idStudent		= pContri2->GetInt(GRANDTUTORCONTRIDATA_STUDENTID);
				info.nUplevTime		= pContri2->GetInt(GRANDTUTORCONTRIDATA_UPLEVTIME);
				info.nGodTime		= pContri2->GetInt(GRANDTUTORCONTRIDATA_GODTIME);
				info.nRebornTimes	= pContri2->GetInt(GRANDTUTORCONTRIDATA_REBORNTIMES);
				SafeCopy(info.szName, pContri2->GetStr(GRANDTUTORCONTRIDATA_STUDENTNAME), _MAX_NAMESIZE);
				pSet->push_back(info);
				pContri2->MoveNext();
			}
		}
	}

	if (m_pTutor)
	{
		CTutorexpData* pTutorData = TutorexpManager()->AddTutorexpRef(GetID(), m_pTutor->GetTutorID());
		m_setTutorExpRecord[1] = m_pTutor->GetTutorID();
		if (pTutorData)
			m_dwTutorLev = pTutorData->GetInt(TUTOREXPDATA_TUTOR_LEV);

		sprintf(szSQL, "SELECT tutor_id FROM %s WHERE user_id=%u && betrayal_flag=0 LIMIT 1", _TBL_TUTOR, m_pTutor->GetTutorID());
		IRecordset* pGrand = pDb->CreateNewRecordset(szSQL);	CAutoPtr<IRecordset> autoGrand(pGrand);
		if (pGrand)
			m_idGrandTutor = pGrand->GetInt(0);
		if (m_idGrandTutor)
		{
			TutorexpManager()->AddTutorexpRef(GetID(), m_idGrandTutor);
			m_setTutorExpRecord[2] = m_idGrandTutor;
		}

		sprintf(szSQL, "SELECT * FROM %s WHERE tutor_id=%u && student_id=%u LIMIT 1", "cq_tutor_contributions", m_pTutor->GetTutorID(), GetID());
		IRecordset* pContriData = pDb->CreateNewRecordset(szSQL);	CAutoPtr<IRecordset> autoContriData(pContriData);
		if (pContriData)
		{
			CHECKF(m_pTutorContriData == NULL);
			m_pTutorContriData = CTutorContriData::CreateNew();
			if (m_pTutorContriData)
				m_pTutorContriData->Create(pContriData);
		}

		sprintf(szSQL, "SELECT * FROM %s WHERE tutor_id=%u && student_id=%u LIMIT 1", "cq_tutor_contributions2", m_pTutor->GetTutorID(), GetID());
		IRecordset* pGrandContri = pDb->CreateNewRecordset(szSQL);	CAutoPtr<IRecordset> autoGrandContri(pGrandContri);
		if (pGrandContri)
		{
			m_pGrandTutorContri = CGrandTutorContriData::CreateNew();
			if (m_pGrandTutorContri)
				m_pGrandTutorContri->Create(pGrandContri);
		}

		sprintf(szSQL, "SELECT * FROM %s WHERE tutor_id=%u LIMIT 15", _TBL_TUTOR, m_pTutor->GetTutorID());
		IRecordset* pFellow = pDb->CreateNewRecordset(szSQL);	CAutoPtr<IRecordset> autoFellow(pFellow);
		if (pFellow)
		{
			for (int i = 0; i < pFellow->RecordCount(); i++)
			{
				FELLOWSTUDENT_INFO info;
				info.idUser	= pFellow->GetInt(1);
				SafeCopy(info.szName, pFellow->GetStr(2), _MAX_NAMESIZE);
				if (info.idUser != GetID())
					m_setFellowStudent.push_back(info);
				pFellow->MoveNext();
			}
		}
	}
	return true;
}

void CUser::DeleteAllTutor()
{
	CTutorexpData* pData = TutorexpManager()->QueryTutorexp(GetID());
	if (pData)
		pData->Update();
	for (int i = 0; i < 3; i++)
	{
		OBJID idRecord = m_setTutorExpRecord[i];
		if (idRecord)
			TutorexpManager()->ReleaseTutorexpRef(GetID(), idRecord);
	}

	SAFE_DELETE (m_pTutor);

	TUTOR_SET::iterator it = m_setStudent.begin();
	for (; it != m_setStudent.end(); it++)
	{
		CTutor* pTutor = *it;
		SAFE_DELETE (pTutor);
	}
	m_setStudent.clear();
}

void CUser::SendTutorExpData()
{
	long arrData[3];
	CTutorexpData* pData = TutorexpManager()->QueryTutorexp(GetID());
	if(pData)
	{
		arrData[0]	= pData->GetInt(TUTOREXPDATA_UPLEVTIME);
		arrData[1]	= pData->GetInt(TUTOREXPDATA_GODTIME);
		arrData[2]	= pData->GetInt(TUTOREXPDATA_REBORNTIMES);
	}
	else
	{
		arrData[0]	= 0;
		arrData[1]	= 0;
		arrData[2]	= 0;
	}
	CMsgDataArray	msg;
	if(msg.Create(_DATAARRAY_TUTOR_EXP_DATA, 3, arrData))
		SendMsg(&msg);
}

void CUser::SendTutorInfo()
{
	if (!m_pTutor && GetStudentAmount() == 0)
		return;

	CMsgSchoolMember	msg;
	msg.Create(MESSAGEBOARD_ADDMEMBER, NULL, 0);
	if (m_pTutor)
	{
		CUser* pUser = UserManager()->GetUser(m_pTutor->GetTutorID());
		if (pUser)
			msg.Append(RELATION_TEACHER, MEMBERSTATUS_ONLINE, pUser, m_pTutor->GetInfo());
		else
			msg.AppendTutor(RELATION_TEACHER, MEMBERSTATUS_OFFLINE, m_pTutor->GetInfo());
	}
	SendMsg(&msg);

	CMsgSchoolMember	msgStudent;
	msgStudent.Create(MESSAGEBOARD_ADDMEMBER, NULL, 0);
	TUTOR_SET::iterator it = m_setStudent.begin();
	for (; it != m_setStudent.end(); it++)
	{
		CTutor* pTutor = *it;
		if (pTutor)
		{
			CUser* pUser = UserManager()->GetUser(pTutor->GetUserID());
			if (pUser)
				msgStudent.Append(RELATION_STUDENT, MEMBERSTATUS_ONLINE, pUser, pTutor->GetInfo());
			else
				msgStudent.AppendStudent(RELATION_STUDENT, MEMBERSTATUS_OFFLINE, pTutor->GetInfo());
		}
	}
	SendMsg(&msgStudent);
}

void CUser::AwardTutorExp(__int64 i64Exp)
{
	if (i64Exp != 0)
		AddAttrib(_USERATTRIB_TUTOR_EXP, i64Exp, SYNCHRO_TRUE);
}

void CUser::AddTutorProfit(float fExp)
{
	m_fTutorExpPool	+= fExp;
}

static __int64 GetTutorExpBallCost(int nTutorLev, __int64 i64Exp)
{
	CTutorTypeData* pData = TutorTypeSet()->QueryTutorType(nTutorLev);

	IF_OK(pData)
	{
		int nFactor = pData->GetInt(TUTORTYPEDATA_FETCH_FACTOR);
		return (i64Exp + (nFactor - 1)) / nFactor;
	}
	return 0;
}

static __int64 GetTutorExpBallAmount(int nTutorLev, int nTutorExp)
{
	CHECKF(nTutorExp > 0);

	CTutorTypeData* pData = TutorTypeSet()->QueryTutorType(nTutorLev);
	IF_OK(pData)
		return (__int64)nTutorExp * pData->GetInt(TUTORTYPEDATA_FETCH_FACTOR);
	return 0;
}

bool CUser::ExchangeTutorExpBall()
{
	if(GetLev() < 50)
		return false;
	if(GetLev() >= ConfigSet()->GetType2001())
		return false;

	CTutorexpData* pExpData = TutorexpManager()->QueryTutorexp(GetID());
	CHECKF(pExpData);

	__int64	i64UplevTime = pExpData->GetInt(TUTOREXPDATA_UPLEVTIME);
	if(i64UplevTime <= 0)
		return false;
	int nTutorExp = GetTutorExp();
	if(nTutorExp <= 0)
	{
		SendSysMsg("You don't have enough Mentor Exp.");
		return false;
	}
	__int64 i64Amount = GetTutorExpBallAmount(GetTutorLevel(), nTutorExp);
	if(i64Amount <= 0)
	{
		SendSysMsg("You don't have enough Mentor Exp.");
		return false;
	}
	__int64 i64Exchange = i64UplevTime;
	if(i64Amount < i64UplevTime)
		i64Exchange = i64Amount;
	__int64 i64Cost = GetTutorExpBallCost(GetTutorLevel(), i64Exchange);
	CHECKF(i64Cost > 0);

	AwardTutorExp(-i64Cost);
	pExpData->SetInt(TUTOREXPDATA_UPLEVTIME, (int)(i64UplevTime - i64Exchange));
	CEudemonOfficial* pOfficial = QueryEudemonOfficial();
	if(pOfficial && pOfficial->GetPart46() == 1)
		i64Exchange += (__int64)pOfficial->GetPart33() * i64Exchange / 1000;

	MK_UPLEV_INFO	info;
	if(CalcExpPointAdjust((int)i64Exchange * 10, &info))
		ApplyUplevInfo(&info);
	SendSysMsg("You spent %d Mentor Exp for %.2f apprentice contribution Exp Balls.", (int)(i64Cost / 6), (int)info.dwPart3 * (double)(1.0f / 6000));
	return true;
}

int CUser::TutorExpQuery()
{
	CTutorexpData* pData = TutorexpManager()->QueryTutorexp(GetID());
	CHECKF(pData);

	int nGodTime = pData->GetInt(TUTOREXPDATA_GODTIME);
	pData->SetInt(TUTOREXPDATA_GODTIME, 0);
	pData->Update();
	if(!AddGodTimePart120(nGodTime))
		return 0;
	return nGodTime;
}

bool CUser::UplevEudemonByTutorExp(OBJID idEudemon, int nUpTimes)
{
	CHECKF(nUpTimes > 0);
	if(nUpTimes > 30)
		nUpTimes = 30;

	CEudemon* pEudemon = QueryEudemonByID(idEudemon);
	if(!pEudemon)
		return false;
	int nLeft = 30 - VariableSet()->GetCoolDown(idEudemon, 100);
	if(nLeft < nUpTimes)
		nUpTimes = nLeft;
	if(nUpTimes <= 0)
		return false;
	int nLimit			= pEudemon->GetRebornLimit();
	int nRebornTimes	= pEudemon->GetInt(EUD_REBORN_TIMES);
	if(nLimit - nRebornTimes < nUpTimes)
		nUpTimes = nLimit - nRebornTimes;
	if(nUpTimes <= 0)
		return false;

	CTutorexpData* pData = TutorexpManager()->QueryTutorexp(GetID());
	CHECKF(pData);

	int nTutorReborn = pData->GetInt(TUTOREXPDATA_REBORNTIMES);
	if(nTutorReborn / 100 < nUpTimes)
		return false;
	VariableSet()->AddCoolDown(idEudemon, 100, nUpTimes);
	pData->SetInt(TUTOREXPDATA_REBORNTIMES, nTutorReborn - nUpTimes * 100);
	pEudemon->SetInt(EUD_REBORN_TIMES, nRebornTimes + nUpTimes, false);
	pEudemon->CalcStarLev(NULL, true);
	pEudemon->SendAllAttrib(false);
	QueryEudemonOfficial()->UpdateEudemon(pEudemon);
	return true;
}

void CUser::NotifyTutorStatus(int nStatus)
{
	if(!m_pTutor && m_setStudent.size() == 0)
		return;

	if(m_pTutor)
	{
		CUser* pTutorUser = UserManager()->GetUser(m_pTutor->GetTutorID());
		if(pTutorUser)
		{
			CMsgSchoolMember	msg;
			msg.Create(MESSAGEBOARD_UPDATEMEMBER, NULL, 0);
			msg.Append(RELATION_STUDENT, nStatus, this, m_pTutor->GetInfo());
			pTutorUser->SendMsg(&msg);
		}
	}

	char szMsg[_MAX_WORDSSIZE];
	if(nStatus == MEMBERSTATUS_ONLINE)
		sprintf(szMsg, "Your mentor %s has come to [Eudemons Online].", GetName());
	else
		sprintf(szMsg, "Your mentor %s has left [Eudemons Online].", GetName());

	for(int i = 0; i < m_setStudent.size(); i++)
	{
		CTutor* pStudent = m_setStudent[i];
		if(pStudent)
		{
			CUser* pUser = UserManager()->GetUser(pStudent->GetUserID());
			if(pUser)
			{
				CTutor* pTutor = pUser->QueryTutor();
				CMsgSchoolMember	msg;
				if(msg.Create(MESSAGEBOARD_UPDATEMEMBER, NULL, 0))
				{
					msg.Append(RELATION_TEACHER, nStatus, this, pTutor ? pTutor->GetInfo() : NULL);
					pUser->SendMsg(&msg);
				}
			}

			CMsgTalk	msgNotify;
			if(msgNotify.Create(SYSTEM_NAME, pStudent->GetUserName(), szMsg, NULL, 0xff0000, _TXTATR_SYSTEM) && pUser)
				pUser->SendMsg(&msgNotify);
		}
	}
}

bool CUser::IsStudentFull()
{
	CTutorTypeData* pData = TutorTypeSet()->QueryTutorType(GetTutorLevel());

	CHECKF(pData);
	return GetStudentAmount() >= pData->GetInt(TUTORTYPEDATA_STUDENT_NUM);
}

static void SendTutorShareBattle(CUser* pTarget, OBJID idTutor, int nShare)
{
	CHECK(pTarget);

	long arrData[2];
	arrData[0]	= idTutor;
	arrData[1]	= nShare;
	CMsgDataArray	msg;
	IF_OK(msg.Create(_DATAARRAY_TUTOR_SHARE_BATTLE, 2, arrData))
		pTarget->SendMsg(&msg);
}

void CUser::UpdateTutorShareBattle()
{
	if(m_pTutor && m_pTutor->GetInfo()->dwBetrayalFlag == 0)
	{
		OBJID idTutor = m_pTutor->GetTutorID();
		CUser* pTutorUser = UserManager()->GetUser(idTutor);
		if(pTutorUser)
		{
			int nBattleLev		= this->GetBattleValue(2);
			int nTutorBattleLev	= pTutorUser->GetBattleLev();
			int nShare = 0;
			if(nTutorBattleLev > nBattleLev)
			{
				CTutorTypeData* pData = TutorTypeSet()->GetTutorType(pTutorUser->GetTutorLevel() + 1);
				CHECK(pData);

				CBattleLimitData* pLimitData = BattleLimitSet()->GetBattleLimit(nBattleLev);
				CHECK(pLimitData);

				nShare = pData->GetInt(TUTORTYPEDATA_BATTLE_LEV_SHARE) * (nTutorBattleLev - nBattleLev) / 100;
				int nLimit = pLimitData->GetInt(BATTLELIMITDATA_TUTOR_LIMIT);
				if(nShare >= nLimit)
					nShare = nLimit;
			}

			if((DWORD)nShare > (DWORD)m_infoDefence.nOfferBattle)
			{
				m_infoDefence.idBattleSource	= ID_NONE;
				m_infoDefence.nOfferBattle		= 0;
				m_infoDefence.nBattle			= nShare;
				SendTutorShareBattle(this, idTutor, nShare);
			}
			else if(nShare != m_infoDefence.nBattle && m_infoDefence.nBattle != 0)
			{
				m_infoDefence.nBattle	= 0;
				SendTutorShareBattle(this, ID_NONE, 0);
				if(m_infoDefence.nOfferBattle != 0)
				{
					long arrData[2];	arrData[0] = m_infoDefence.idBattleSource;	arrData[1] = m_infoDefence.nOfferBattle;
					CMsgDataArray	msg;	if(msg.Create(_DATAARRAY_TEAM_FAMILY_SHARE_BATTLE, 2, arrData)) this->SendMsg(&msg);
				}
			}
			return;
		}
	}

	if(m_infoDefence.nBattle != 0)
	{
		m_infoDefence.nBattle	= 0;
		SendTutorShareBattle(this, ID_NONE, 0);
	}
}

void CUser::ProcessTutorBetrayal()
{
	if(m_pTutor && ::GetBetrayalLevel(m_pTutor->GetInfo()->dwBetrayalFlag) > 3)
		DelTutor();

	for(int i = m_setStudent.size() - 1; i >= 0; i--)
	{
		CTutor* pStudent = m_setStudent[i];
		if(pStudent && ::GetBetrayalLevel(pStudent->GetInfo()->dwBetrayalFlag) > 3)
		{
			OBJID idUser	= GetID();
			OBJID idStudent	= pStudent->GetUserID();
			pStudent->DeleteRecord(Database());
			SAFE_DELETE(pStudent);
			DeleteContributions(idUser, idStudent);
			m_setStudent.erase(m_setStudent.begin() + i);

			CMsgSchoolMember	msg;
			if(msg.Create(MESSAGEBOARD_DELMEMBER, NULL, 0)
					&& msg.Append(RELATION_STUDENT, MEMBERSTATUS_OFFLINE, idStudent, NULL))
				SendMsg(&msg);

			CUser* pUser = UserManager()->GetUser(idStudent);
			if(pUser)
				pUser->DelTutorRef();
		}
	}
}

void CUser::AddStudentContribution(int nUplevTime, int nGodTime, float fRebornTimes)
{
	if(!m_pTutor || m_pTutor->GetInfo()->dwBetrayalFlag != 0)
		return;

	MK_USER_TUTOR_SHARE* pInfo = QueryTutorShare();
	CHECK(pInfo);

	CTutorexpData* pExp = TutorexpManager()->QueryTutorexp(m_pTutor->GetTutorID());
	if(!pExp)
		return;

	const STUDENTTYPE* pTypeInfo = StudentTypeSet()->QueryByLev(0, GetLev());
	CHECK(pTypeInfo);

	int nUplev	= ::MulDiv(nUplevTime, pTypeInfo->nUplevTime, 100);
	int nGod	= ::MulDiv(nGodTime, pTypeInfo->nGodTime, 100);
	int nReborn	= (int)(pTypeInfo->nRebornTimes * fRebornTimes);
	pInfo->nTutorUplevTime	+= nUplev;
	pInfo->nTutorGodTime	+= nGod;
	pInfo->fTutorReborn		+= nReborn;

	int nData = pExp->GetInt(TUTOREXPDATA_UPLEVTIME) + nUplev;
	if(nData > 60000)
		nData = 60000;
	pExp->SetInt(TUTOREXPDATA_UPLEVTIME, nData);
	nData = pExp->GetInt(TUTOREXPDATA_GODTIME) + nGod;
	if(nData > 720)
		nData = 720;
	pExp->SetInt(TUTOREXPDATA_GODTIME, nData);
	nData = pExp->GetInt(TUTOREXPDATA_REBORNTIMES) + nReborn;
	if(nData > 36000)
		nData = 36000;
	pExp->SetInt(TUTOREXPDATA_REBORNTIMES, nData);

	if(!m_pTutorContriData)
	{
		m_pTutorContriData = CTutorContriData::CreateNew();
		if(m_pTutorContriData && m_pTutorContriData->Create(Database(), ID_NONE))
		{
			m_pTutorContriData->SetInt(TUTORCONTRIDATA_TUTORID, m_pTutor->GetTutorID());
			m_pTutorContriData->SetInt(TUTORCONTRIDATA_STUDENTID, GetID());
			m_pTutorContriData->SetStr(TUTORCONTRIDATA_STUDENTNAME, GetName(), _MAX_NAMESIZE);
			m_pTutorContriData->InsertRecord();
		}
	}
	if(m_pTutorContriData)
	{
		int nOldUplev	= m_pTutorContriData->GetInt(TUTORCONTRIDATA_UPLEVTIME);
		int nOldGod		= m_pTutorContriData->GetInt(TUTORCONTRIDATA_GODTIME);
		int nOldReborn	= m_pTutorContriData->GetInt(TUTORCONTRIDATA_REBORNTIMES);
		m_pTutorContriData->SetInt(TUTORCONTRIDATA_UPLEVTIME, nOldUplev + nUplev);
		m_pTutorContriData->SetInt(TUTORCONTRIDATA_GODTIME, nOldGod + nGod);
		m_pTutorContriData->SetInt(TUTORCONTRIDATA_REBORNTIMES, nOldReborn + nReborn);
		m_pTutorContriData->Update();
	}

	TUTOREXP_USERDATA* pUserData = CTutorexpManager::QueryUserData(m_pTutor->GetTutorID());
	if(pUserData)
	{
		OBJID idGrandTutor = pUserData->nPart2;
		if(idGrandTutor != m_idGrandTutor)
		{
			TutorexpManager()->ReleaseTutorexpRef(GetID(), m_idGrandTutor);
			pInfo->nGrandUplevTime	= 0;
			pInfo->nGrandGodTime	= 0;
			pInfo->fPart48			= 0;
			if(idGrandTutor != ID_NONE)
			{
				TutorexpManager()->AddTutorexpRef(GetID(), idGrandTutor);
				m_setTutorExpRecord[2] = idGrandTutor;
			}
		}
		m_idGrandTutor = idGrandTutor;
	}

	if(m_idGrandTutor == ID_NONE)
		return;
	CTutorexpData* pGrandExp = TutorexpManager()->QueryTutorexp(m_idGrandTutor);
	if(!pGrandExp)
		return;

	pTypeInfo = StudentTypeSet()->QueryByLev(1, GetLev());
	CHECK(pTypeInfo);

	nUplev	= ::MulDiv(nUplevTime, pTypeInfo->nUplevTime, 100);
	nGod	= ::MulDiv(nGodTime, pTypeInfo->nGodTime, 100);
	nReborn	= (int)(pTypeInfo->nRebornTimes * fRebornTimes);
	pInfo->nGrandUplevTime	+= nUplev;
	pInfo->nGrandGodTime	+= nGod;
	pInfo->fPart48			+= nReborn;

	nData = pGrandExp->GetInt(TUTOREXPDATA_UPLEVTIME) + nUplev;
	if(nData > 60000)
		nData = 60000;
	pGrandExp->SetInt(TUTOREXPDATA_UPLEVTIME, nData);
	nData = pGrandExp->GetInt(TUTOREXPDATA_GODTIME) + nGod;
	if(nData > 720)
		nData = 720;
	pGrandExp->SetInt(TUTOREXPDATA_GODTIME, nData);
	nData = pGrandExp->GetInt(TUTOREXPDATA_REBORNTIMES) + nReborn;
	if(nData > 36000)
		nData = 36000;
	pGrandExp->SetInt(TUTOREXPDATA_REBORNTIMES, nData);

	if(!m_pGrandTutorContri)
	{
		m_pGrandTutorContri = CGrandTutorContriData::CreateNew();
		if(m_pGrandTutorContri && m_pGrandTutorContri->Create(Database(), ID_NONE))
		{
			m_pGrandTutorContri->SetInt(GRANDTUTORCONTRIDATA_GRANDTUTORID, m_idGrandTutor);
			m_pGrandTutorContri->SetInt(GRANDTUTORCONTRIDATA_TUTORID, m_pTutor->GetTutorID());
			m_pGrandTutorContri->SetInt(GRANDTUTORCONTRIDATA_STUDENTID, GetID());
			m_pGrandTutorContri->SetStr(GRANDTUTORCONTRIDATA_STUDENTNAME, GetName(), _MAX_NAMESIZE);
			m_pGrandTutorContri->InsertRecord();
		}
	}
	if(m_pGrandTutorContri)
	{
		int nOldUplev	= m_pGrandTutorContri->GetInt(GRANDTUTORCONTRIDATA_UPLEVTIME);
		int nOldGod		= m_pGrandTutorContri->GetInt(GRANDTUTORCONTRIDATA_GODTIME);
		int nOldReborn	= m_pGrandTutorContri->GetInt(GRANDTUTORCONTRIDATA_REBORNTIMES);
		m_pGrandTutorContri->SetInt(GRANDTUTORCONTRIDATA_UPLEVTIME, nOldUplev + nUplev);
		m_pGrandTutorContri->SetInt(GRANDTUTORCONTRIDATA_GODTIME, nOldGod + nGod);
		m_pGrandTutorContri->SetInt(GRANDTUTORCONTRIDATA_REBORNTIMES, nOldReborn + nReborn);
		m_pGrandTutorContri->Update();
	}
}

void CUser::AwardToTutorProfit()
{
	int nTutorExp = (int)m_fTutorExpPool;
	if(nTutorExp > 0)
	{
		m_fTutorExpPool -= nTutorExp;
		AwardTutorExp(nTutorExp);
		SendSysMsg("%s gained %u Mentor Exp.", GetName(), nTutorExp / 6);
	}

	if(m_pTutor && m_pTutor->GetInfo()->dwBetrayalFlag == 0)
	{
		MK_USER_TUTOR_SHARE* pInfo = QueryTutorShare();
		CHECK(pInfo);

		int nUplevTime = ::ExpToUpLevTime(*(__int64*)pInfo->dwShareExp, GetLev()) + pInfo->nSharePoint / 10;
		if(nUplevTime > 0 || pInfo->nShareGodTime > 0 || pInfo->fShare > 0.0f)
		{
			DEBUG_TRY
			AddStudentContribution(nUplevTime, pInfo->nShareGodTime, pInfo->fShare);
			DEBUG_CATCH("AwardToTutorProfit")
			pInfo->dwShareExp[0]	= 0;
			pInfo->dwShareExp[1]	= 0;
			pInfo->nSharePoint		= 0;
			pInfo->nShareGodTime	= 0;
			pInfo->fShare			= 0;
			SendTutorContribution();
		}
	}
}
#include "Network/Msg1038.h"
void CUser::SendTutorContribution()
{
	MK_USER_TUTOR_SHARE* pInfo = QueryTutorShare();

	CHECK(pInfo);

	TUTORCONTRI_INFO info;
	info.idStudent = GetID();	::SafeCopy(info.szName, GetName(), _MAX_NAMESIZE);
	if(m_pTutor && m_pTutor->GetInfo()->dwBetrayalFlag == 0)
	{
		CUser* pTutorUser = UserManager()->GetUser(m_pTutor->GetTutorID());
		if(pTutorUser)
		{
			const STUDENTTYPE* pTypeInfo = StudentTypeSet()->QueryByLev(0, GetLev());
			CHECK(pTypeInfo);

			info.nType = 0;	info.nUplevTime = pInfo->nTutorUplevTime;	info.nGodTime = pInfo->nTutorGodTime;	info.nRebornTimes = (int)pInfo->fTutorReborn;
			CMsg1038 msg;
			if(msg.Create(&info, GetLookFace())) pTutorUser->SendMsg(&msg);
		}
	}

	if(m_idGrandTutor)
	{
		CUser* pGrandTutorUser = UserManager()->GetUser(m_idGrandTutor);
		if(pGrandTutorUser)
		{
			const STUDENTTYPE* pTypeInfo = StudentTypeSet()->QueryByLev(1, GetLev());
			CHECK(pTypeInfo);

			info.nType = 1;	info.nUplevTime = pInfo->nGrandUplevTime;	info.nGodTime = pInfo->nGrandGodTime;	info.nRebornTimes = (int)pInfo->fPart48;
			CMsg1038 msg;
			if(msg.Create(&info, GetLookFace())) pGrandTutorUser->SendMsg(&msg);
		}
	}
}
#include "Network/MsgStudentAwardList.h"
void CUser::SendStudentAwardList()
{
	CMsgStudentAwardList msg;	msg.Create(STUDENTAWARDLIST_CONTRI);
	bool bSend = true;
	for(int i = 0; i < m_setTutorContri.size(); i++)
	{
		TUTORCONTRI_INFO* pInfo = &m_setTutorContri[i];
		CUser* pUser = UserManager()->GetUser(pInfo->idStudent);
		DWORD dwLookFace = pUser ? pUser->GetLookFace() : 0;
		bSend |= msg.Append(pInfo, dwLookFace);
	}
	if(bSend)
	{
		SendMsg(&msg);
	}
}

int CUser::SendStudentAward(OBJID idStudent)
{
	if(!GetStudent(idStudent))
		return 1;

	STUDENTCONTRI_MAP::iterator it = m_mapStudentContri.find(idStudent);
	if(it == m_mapStudentContri.end())
		return 2;
	TUTORCONTRI_SET* pSet = it->second;
	if(!pSet)
		return 2;

	CMsgStudentAwardList msg;	msg.Create(STUDENTAWARDLIST_CONTRI);
	bool bSend = true;
	for(int i = 0; i < pSet->size(); i++)
	{
		TUTORCONTRI_INFO* pInfo = &(*pSet)[i];
		CUser* pUser = UserManager()->GetUser(pInfo->idStudent);
		DWORD dwLookFace = pUser ? pUser->GetLookFace() : 0;
		bSend |= msg.Append(pInfo, dwLookFace);
	}
	if(bSend)
	{
		SendMsg(&msg);
		return 0;
	}
	return 2;
}

void CUser::SendFellowStudentList()
{
	if(!m_pTutor)
		return;

	CMsgSchoolMember	msg;
	msg.Create(MESSAGEBOARD_ADDMEMBER, NULL, 0);
	CUser* pTutorUser = UserManager()->GetUser(m_pTutor->GetTutorID());
	if(pTutorUser)
	{
		int nAmount = pTutorUser->GetStudentAmount();
		for(int i = 0; i < nAmount; i++)
		{
			CTutor* pStudent = pTutorUser->GetStudentByIndex(i);
			if(pStudent && pStudent->GetUserID() != GetID())
			{
				CUser* pUser = UserManager()->GetUser(pStudent->GetUserID());
				if(pUser)
					msg.Append(4, MEMBERSTATUS_ONLINE, pUser, pStudent->GetInfo());
				else
					msg.AppendStudent(4, MEMBERSTATUS_OFFLINE, pStudent->GetInfo());
			}
		}
	}
	else
	{
		for(int i = 0; i < m_setFellowStudent.size(); i++)
		{
			FELLOWSTUDENT_INFO* pInfo = &m_setFellowStudent[i];
			CUser* pUser = UserManager()->GetUser(pInfo->idUser);
			if(pUser)
				msg.Append(4, MEMBERSTATUS_ONLINE, pUser, NULL);
			else
				msg.Append(4, MEMBERSTATUS_OFFLINE, pInfo->idUser, pInfo->szName);
		}
	}
	SendMsg(&msg);
}

void CUser::SendTutorPositions()
{
	CMsgPos msg;	msg.Create(MSGPOS_TUTOR_USER_POS);
	bool	bHasRelation	= false;
	bool	bAdded			= false;
	OBJID	idMap			= GetMapID();
	for(int i = 0; i < m_setStudent.size(); i++)
	{
		CTutor* pStudent = m_setStudent[i];
		if(pStudent && pStudent->GetInfo()->dwBetrayalFlag == 0)
		{
			bHasRelation = true;
			CUser* pUser = UserManager()->GetUser(pStudent->GetUserID());
			if(pUser && pUser->GetMapID() == idMap)
			{
				msg.Append(pUser->GetID(), pUser->GetPosX(), pUser->GetPosY());
				bAdded = true;
			}
		}
	}
	if(m_pTutor && m_pTutor->GetInfo()->dwBetrayalFlag == 0)
	{
		bHasRelation = true;
		CUser* pUser = UserManager()->GetUser(m_pTutor->GetTutorID());
		if(pUser && pUser->GetMapID() == idMap)
		{
			msg.Append(pUser->GetID(), pUser->GetPosX(), pUser->GetPosY());
			bAdded = true;
		}
	}
	if(bHasRelation)
	{
		if((m_dwPart101 & 4) || bAdded)	SendMsg(&msg);
	}
	if(bAdded)
		m_dwPart101 |= 4;
	else
		m_dwPart101 &= ~4;
}

void CUser::DeleteContributions(OBJID idTutor, OBJID idStudent)
{
	char szSQL[1024];
	sprintf(szSQL, "DELETE FROM %s WHERE tutor_id=%u && student_id=%u", "cq_tutor_contributions", idTutor, idStudent);
	Database()->ExecuteSQL(szSQL, true);
	sprintf(szSQL, "DELETE FROM %s WHERE tutor_id=%u && student_id=%u", "cq_tutor_contributions2", idTutor, idStudent);
	Database()->ExecuteSQL(szSQL, true);
	sprintf(szSQL, "DELETE FROM %s WHERE tutor_id=%u", "cq_tutor_contributions2", idStudent);
	Database()->ExecuteSQL(szSQL, true);
}
