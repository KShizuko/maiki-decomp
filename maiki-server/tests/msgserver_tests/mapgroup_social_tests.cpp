#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "User.h"
#include "Enemy.h"
#include "BizPartner.h"
#include "ContactPerson.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(CoreSocialTests)
{
public:
	TEST_METHOD(HoursLeftIsTheProbationBand)
	{
		const DWORD dwNow = 611201200;
		Assert::AreEqual(0, CPartner::HoursLeft(0, dwNow));
		Assert::AreEqual(72, CPartner::HoursLeft(611201200, dwNow));
		Assert::AreEqual(72, CPartner::HoursLeft(611201259, dwNow));
		Assert::AreEqual(71, CPartner::HoursLeft(611201100, dwNow));
		Assert::AreEqual(1, CPartner::HoursLeft(611171300, dwNow));
		Assert::AreEqual(0, CPartner::HoursLeft(611171200, dwNow));
		Assert::AreEqual(0, CPartner::HoursLeft(611201300, dwNow));
	}

	TEST_METHOD(EnemySetWithoutItsOwner)
	{
		CEnemy* pEnemy = CEnemy::CreateNew();
		Assert::IsNotNull(pEnemy);
		Assert::IsTrue(pEnemy->Create(4, NULL));

		CEnemyInfoStruct info;
		memset(&info, 0, sizeof(info));
		info.setEnemy[0] = 1001;	strcpy(info.setName[0], "SynthA");
		info.setEnemy[2] = 1003;	strcpy(info.setName[2], "SynthC");
		Assert::IsTrue(pEnemy->AppendInfo(&info));

		Assert::IsTrue(pEnemy->IsEnemy(1001));
		Assert::IsTrue(pEnemy->IsEnemy(1003));
		Assert::IsFalse(pEnemy->IsEnemy(1002));
		Assert::AreEqual("SynthC", pEnemy->GetName(1003));
		Assert::IsNull(pEnemy->GetName(1002));

		pEnemy->Add(1001, "SynthA2", false, false);
		pEnemy->Add(1004, "SynthD", false, false);

		CEnemyInfoStruct out;
		Assert::IsTrue(pEnemy->GetInfo(&out));
		Assert::AreEqual((OBJID)1003, out.setEnemy[0]);
		Assert::AreEqual((OBJID)1001, out.setEnemy[1]);
		Assert::AreEqual("SynthA2", (const char*)out.setName[1]);
		Assert::AreEqual((OBJID)1004, out.setEnemy[2]);
		Assert::AreEqual((OBJID)0, out.setEnemy[3]);
		pEnemy->Release();
	}

	TEST_METHOD(EnemyGetInfoStopsAtTen)
	{
		CEnemy* pEnemy = CEnemy::CreateNew();
		Assert::IsTrue(pEnemy->Create(4, NULL));
		for(int i = 0; i < MAX_ENEMYSIZE; i++)
		{
			char szName[_MAX_NAMESIZE];
			sprintf(szName, "Synth%d", i);
			pEnemy->Add(2000 + i, szName, false, false);
		}
		CEnemyInfoStruct out;
		Assert::IsTrue(pEnemy->GetInfo(&out));
		Assert::AreEqual((OBJID)2000, out.setEnemy[0]);
		Assert::AreEqual((OBJID)2009, out.setEnemy[MAX_ENEMYSIZE-1]);
		Assert::AreEqual("Synth9", (const char*)out.setName[MAX_ENEMYSIZE-1]);
		pEnemy->Release();
	}

	TEST_METHOD(EmptyContactList)
	{
		CContactPerson contacts;
		Assert::IsFalse(contacts.IsContact(1001));
		Assert::AreEqual((OBJID)ID_NONE, contacts.FindByName(NULL));
		Assert::AreEqual((OBJID)ID_NONE, contacts.FindByName("Synth"));
		Assert::IsFalse(contacts.IsLeaveWordEnable(1001));
		Assert::IsTrue(contacts.BeforeDelRole());
	}
};
