#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "MapGroup.h"
#include "User.h"
#include "Friend.h"
#undef	private
#undef	protected

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(CoreFriendTests)
{
public:
	TEST_METHOD(ConstructorZeroesTheTimerAndTheTwoDwords)
	{
		CFriend* pFriend = CFriend::CreateNew();
		Assert::IsNotNull(pFriend);
		Assert::AreEqual(0, pFriend->m_tLeaveWord.m_nInterval);
		Assert::AreEqual(0, (int)pFriend->m_tLeaveWord.m_tUpdateTime);
		Assert::AreEqual(0u, (unsigned)pFriend->m_dwShareExp);
		Assert::AreEqual(0u, (unsigned)pFriend->m_dwShareExpTotal);
		pFriend->ReleaseByOwner();
	}

	TEST_METHOD(CreateNewFriendCopiesTheRecord)
	{
		FriendInfoStruct info;
		memset(&info, 0, sizeof(info));
		info.id			= 101;
		info.idUser		= 202;
		info.idFriend	= 303;
		strcpy(info.szFriendName, "abc");
		CFriend* pFriend = CFriend::CreateNewFriend(&info);
		Assert::IsNotNull(pFriend);
		Assert::AreEqual(0, memcmp(&pFriend->m_Info, &info, sizeof(FriendInfoStruct)));
		Assert::AreEqual(0x1C, (int)sizeof(FriendInfoStruct));
		Assert::AreEqual(0x08, (int)offsetof(CFriend, m_Info));
		pFriend->ReleaseByOwner();
	}
};
