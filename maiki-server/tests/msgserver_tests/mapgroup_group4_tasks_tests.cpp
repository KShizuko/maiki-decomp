#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <type_traits>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "MsgSchoolMember.h"
#include "MsgTaskList.h"
#include "MsgLifeSkillInfo.h"
#include "TutorData.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifdef	NDEBUG
struct CMsgSchoolMemberLayout : CMsgSchoolMember { typedef CMsgSchoolMember::MSG_Info INFO; using CMsgSchoolMember::m_pInfo; };
struct CMsgTaskListLayout : CMsgTaskList { typedef CMsgTaskList::MSG_Info INFO; using CMsgTaskList::m_pInfo; };
struct CMsgLifeSkillInfoLayout : CMsgLifeSkillInfo { typedef CMsgLifeSkillInfo::MSG_Info INFO; using CMsgLifeSkillInfo::m_pInfo; };
static_assert(sizeof(ST_MEMBERINFO) == 0x40 && offsetof(ST_MEMBERINFO, idMember) == 0 && offsetof(ST_MEMBERINFO, szName) == 4
		&& offsetof(ST_MEMBERINFO, szMate) == 0x14 && offsetof(ST_MEMBERINFO, ucLevel) == 0x24 && offsetof(ST_MEMBERINFO, ucProfession) == 0x25
		&& offsetof(ST_MEMBERINFO, ucBetrayalLevel) == 0x26 && offsetof(ST_MEMBERINFO, usPkValue) == 0x28 && offsetof(ST_MEMBERINFO, usSynRank) == 0x2A
		&& offsetof(ST_MEMBERINFO, ucNobilityRank) == 0x2C, "");
static_assert(offsetof(ST_MEMBERINFO, ucRelation) == 0x2D && offsetof(ST_MEMBERINFO, ucStatus) == 0x2E && offsetof(ST_MEMBERINFO, ucMemberTitle) == 0x2F
		&& offsetof(ST_MEMBERINFO, dwSynID) == 0x30 && offsetof(ST_MEMBERINFO, dwLookFace) == 0x34 && offsetof(ST_MEMBERINFO, usStatus152) == 0x38
		&& offsetof(ST_MEMBERINFO, usLevTotal) == 0x3A && offsetof(ST_MEMBERINFO, dwJoinDate) == 0x3C, "");
static_assert(offsetof(CMsgSchoolMemberLayout::INFO, ucAction) == 0 && offsetof(CMsgSchoolMemberLayout::INFO, ucAmount) == 1
		&& offsetof(CMsgSchoolMemberLayout::INFO, setMember) == 4 && offsetof(CMsgSchoolMemberLayout, m_pInfo) == 0x41C, "");
static_assert(sizeof(ST_TASK_TITLE) == 0x28 && offsetof(ST_TASK_TITLE, ucReqLev) == 4 && offsetof(ST_TASK_TITLE, szTitle) == 5, "");
static_assert(offsetof(CMsgTaskListLayout::INFO, usAmount) == 2 && offsetof(CMsgTaskListLayout::INFO, setTask) == 4 && offsetof(CMsgTaskListLayout, m_pInfo) == 0x41C, "");
static_assert(sizeof(CMsgLifeSkillInfoLayout::INFO) == 0x10 && offsetof(CMsgLifeSkillInfoLayout::INFO, dwExp) == 4 && offsetof(CMsgLifeSkillInfoLayout::INFO, usType) == 8
		&& offsetof(CMsgLifeSkillInfoLayout::INFO, usLevel) == 0x0A && offsetof(CMsgLifeSkillInfoLayout::INFO, ucExpReward) == 0x0C, "");
static_assert(sizeof(CMsgSchoolMember) == 0x420 && sizeof(CMsgTaskList) == 0x420 && sizeof(CMsgLifeSkillInfo) == 0x420, "");
#endif
static_assert(std::is_same<decltype(((CMsgSchoolMember*)0)->Append((UCHAR)1, (UCHAR)1, (CUser*)0)), BOOL>::value, "");
static_assert(std::is_same<decltype(((CMsgSchoolMember*)0)->AppendTutor((UCHAR)1, (UCHAR)1, (TutorInfoStruct*)0)), bool>::value, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static BYTE		WireByte(CNetMsg& msg, int nWire)	{ return (BYTE)msg.GetBuf()[nWire - 4]; }
static const char*	WireStr(CNetMsg& msg, int nWire)	{ return msg.GetBuf() + nWire - 4; }

TEST_CLASS(MapGroupGroup4TasksTests)
{
public:
	TEST_METHOD(TaskListCreateAndAppendBuildClientBytes)
	{
		CMsgTaskList msg;
		Assert::IsTrue(msg.Create(TASKLIST_ACCEPTED) == TRUE);
		Assert::AreEqual((OBJID)_MSG_TASK_LIST, msg.GetType());
		Assert::AreEqual(8, msg.GetSize() + 4);
		Assert::IsTrue(msg.Append(70001, 3, "TitleA") == TRUE);
		Assert::IsTrue(msg.Append(70002, 9, "A title of exactly thirty-two by") == TRUE);
		Assert::AreEqual(8 + 40*2, msg.GetSize() + 4);
		Assert::AreEqual((WORD)TASKLIST_ACCEPTED, WireWord(msg, 4));
		Assert::AreEqual((WORD)2, WireWord(msg, 6));
		Assert::AreEqual((DWORD)70001, WireDword(msg, 8));
		Assert::AreEqual((BYTE)3, WireByte(msg, 0x0C));
		Assert::AreEqual("TitleA", WireStr(msg, 0x0D));
		Assert::AreEqual((DWORD)70002, WireDword(msg, 8 + 40));
		Assert::AreEqual((BYTE)9, WireByte(msg, 0x0C + 40));
		Assert::AreEqual("A title of exactly thirty-two b", WireStr(msg, 0x0D + 40));
	}

	TEST_METHOD(TaskListCreateFromArray)
	{
		ST_TASK_TITLE set[2];
		memset(set, 0, sizeof(set));
		set[0].idTask = 81; set[0].ucReqLev = 1; strcpy(set[0].szTitle, "one");
		set[1].idTask = 82; set[1].ucReqLev = 2; strcpy(set[1].szTitle, "two");
		CMsgTaskList msg;
		Assert::IsTrue(msg.Create(TASKLIST_MYTASK, 2, set) == TRUE);
		Assert::AreEqual(8 + 80, msg.GetSize() + 4);
		Assert::AreEqual((WORD)TASKLIST_MYTASK, WireWord(msg, 4));
		Assert::AreEqual((WORD)2, WireWord(msg, 6));
		Assert::AreEqual((DWORD)82, WireDword(msg, 8 + 40));
		Assert::AreEqual((BYTE)2, WireByte(msg, 0x0C + 40));
		Assert::AreEqual("two", WireStr(msg, 0x0D + 40));
	}

	TEST_METHOD(LifeSkillInfoBuildsClientBytes)
	{
		CMsgLifeSkillInfo msg;
		Assert::IsTrue(msg.Create(1000123, 300, 5, 123456, 7));
		Assert::AreEqual((OBJID)1132, msg.GetType());
		Assert::AreEqual(0x14, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)1000123, WireDword(msg, 4));
		Assert::AreEqual((DWORD)123456, WireDword(msg, 8));
		Assert::AreEqual((WORD)300, WireWord(msg, 0x0C));
		Assert::AreEqual((WORD)5, WireWord(msg, 0x0E));
		Assert::AreEqual((BYTE)7, WireByte(msg, 0x10));
		CMsgLifeSkillInfo msg4;
		Assert::IsTrue(msg4.Create(1000123, 300, 9, 0));
		Assert::AreEqual((WORD)9, WireWord(msg4, 0x0E));
		Assert::AreEqual((BYTE)0, WireByte(msg4, 0x10));
	}

	TEST_METHOD(SchoolMemberAppendBuilds2008Entries)
	{
		CMsgSchoolMember msg;
		Assert::IsTrue(msg.Create(MESSAGEBOARD_DELMEMBER, NULL, 0) == TRUE);
		Assert::AreEqual((OBJID)_MSG_SCHOOLMEMBER, msg.GetType());
		Assert::AreEqual(8, msg.GetSize() + 4);
		Assert::IsTrue(msg.Append(RELATION_STUDENT, MEMBERSTATUS_OFFLINE, 5001, "Pupil") == TRUE);
		Assert::IsTrue(msg.Append(RELATION_TEACHER, MEMBERSTATUS_ONLINE, 5002) == TRUE);
		Assert::AreEqual(8 + 64*2, msg.GetSize() + 4);
		Assert::AreEqual((BYTE)MESSAGEBOARD_DELMEMBER, WireByte(msg, 4));
		Assert::AreEqual((BYTE)2, WireByte(msg, 5));
		Assert::AreEqual((DWORD)5001, WireDword(msg, 8));
		Assert::AreEqual("Pupil", WireStr(msg, 0x0C));
		Assert::AreEqual((BYTE)RELATION_STUDENT, WireByte(msg, 0x35));
		Assert::AreEqual((BYTE)MEMBERSTATUS_OFFLINE, WireByte(msg, 0x36));
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x38));
		Assert::AreEqual((DWORD)5002, WireDword(msg, 8 + 0x40));
		Assert::AreEqual("", WireStr(msg, 0x0C + 0x40));
		Assert::AreEqual((BYTE)RELATION_TEACHER, WireByte(msg, 0x35 + 0x40));
		Assert::AreEqual((BYTE)MEMBERSTATUS_ONLINE, WireByte(msg, 0x36 + 0x40));
	}

	TEST_METHOD(SchoolMemberTutorAppendsTakeTheRecord)
	{
		TutorInfoStruct info;
		memset(&info, 0, sizeof(info));
		info.id = 9; info.idUser = 6001; info.idTutor = 6002; strcpy(info.szUserName, "Student"); strcpy(info.szTutorName, "Tutor");
		info.dwBetrayalFlag = 0; info.dwJoinDate = 20060930;
		CMsgSchoolMember msg;
		Assert::IsTrue(msg.Create(MESSAGEBOARD_ADDMEMBER, NULL, 0) == TRUE);
		Assert::IsTrue(msg.AppendStudent(RELATION_STUDENT, MEMBERSTATUS_ONLINE, &info));
		info.dwBetrayalFlag = 1011;
		Assert::IsTrue(msg.AppendTutor(RELATION_TEACHER, MEMBERSTATUS_OFFLINE, &info));
		Assert::AreEqual(8 + 64*2, msg.GetSize() + 4);
		Assert::AreEqual((BYTE)2, WireByte(msg, 5));
		Assert::AreEqual((DWORD)6001, WireDword(msg, 8));
		Assert::AreEqual("Student", WireStr(msg, 0x0C));
		Assert::AreEqual((BYTE)RELATION_STUDENT, WireByte(msg, 0x35));
		Assert::AreEqual((BYTE)MEMBERSTATUS_ONLINE, WireByte(msg, 0x36));
		Assert::AreEqual((BYTE)0, WireByte(msg, 0x2E));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x30));
		Assert::AreEqual((DWORD)20060930, WireDword(msg, 0x44));
		Assert::AreEqual((DWORD)6002, WireDword(msg, 8 + 0x40));
		Assert::AreEqual("Tutor", WireStr(msg, 0x0C + 0x40));
		Assert::AreEqual((BYTE)RELATION_TEACHER, WireByte(msg, 0x35 + 0x40));
		Assert::IsTrue(WireByte(msg, 0x2E + 0x40) >= 1 && WireByte(msg, 0x2E + 0x40) <= 4);
		Assert::AreEqual((DWORD)20060930, WireDword(msg, 0x44 + 0x40));
	}

	TEST_METHOD(SchoolMemberCreateCopiesAndBounds)
	{
		ST_MEMBERINFO set[2];
		memset(set, 0, sizeof(set));
		set[0].idMember = 11; set[0].ucLevel = 30; set[0].dwLookFace = 1005; set[0].dwJoinDate = 77; set[0].usLevTotal = 0x1234; set[0].usStatus152 = 1;
		set[1].idMember = 12; set[1].usPkValue = 100; set[1].dwSynID = 0x123; set[1].usSynRank = 1000; set[1].ucMemberTitle = 7;
		CMsgSchoolMember msg;
		Assert::IsTrue(msg.Create(MESSAGEBOARD_UPDATEMEMBER, set, 2) == TRUE);
		Assert::AreEqual(8 + 64*2, msg.GetSize() + 4);
		Assert::AreEqual((BYTE)MESSAGEBOARD_UPDATEMEMBER, WireByte(msg, 4));
		Assert::AreEqual((BYTE)30, WireByte(msg, 0x2C));
		Assert::AreEqual((DWORD)1005, WireDword(msg, 0x3C));
		Assert::AreEqual((WORD)1, WireWord(msg, 0x40));
		Assert::AreEqual((WORD)0x1234, WireWord(msg, 0x42));
		Assert::AreEqual((DWORD)77, WireDword(msg, 0x44));
		Assert::AreEqual((DWORD)12, WireDword(msg, 8 + 0x40));
		Assert::AreEqual((WORD)100, WireWord(msg, 0x30 + 0x40));
		Assert::AreEqual((WORD)1000, WireWord(msg, 0x32 + 0x40));
		Assert::AreEqual((BYTE)7, WireByte(msg, 0x37 + 0x40));
		Assert::AreEqual((DWORD)0x123, WireDword(msg, 0x38 + 0x40));
		CMsgSchoolMember bound;
		Assert::IsTrue(bound.Create(MESSAGEBOARD_UPDATEMEMBER, NULL, 15) == TRUE);
		Assert::AreEqual((BYTE)0, WireByte(bound, 5));
		Assert::IsTrue(bound.Create(MESSAGEBOARD_UPDATEMEMBER, NULL, 16) == FALSE);
	}
};
