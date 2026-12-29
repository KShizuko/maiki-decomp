#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "NetMsg.h"
#include "MsgTeam.h"
#include "MsgTeamEx.h"
#include "MsgFriend.h"
#include "MsgInteract.h"
#include "MsgFreeUnionMagicInfo.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifdef	NDEBUG
static_assert(offsetof(CMsgTeam::MSG_Info, unAction) == 0 && offsetof(CMsgTeam::MSG_Info, usAmount) == 2
		&& offsetof(CMsgTeam::MSG_Info, idPlayer) == 4 && offsetof(CMsgTeam::MSG_Info, dwExpHigh) == 8 && sizeof(CMsgTeam::MSG_Info) == 0x0C, "");
static_assert(sizeof(CMsgTeam::MSG_XPSHARE) == 0x0C && offsetof(CMsgTeam::MSG_XPSHARE, dwShareLow) == 4 && offsetof(CMsgTeam::MSG_XPSHARE, dwShareHigh) == 8, "");
static_assert(sizeof(CMsgTeam) == 0x420 && offsetof(CMsgTeam, m_pInfo) == 0x41C, "");
static_assert(offsetof(CMsgTeamEx::MSG_Info, usAction) == 0 && offsetof(CMsgTeamEx::MSG_Info, idUser) == 4
		&& offsetof(CMsgTeamEx::MSG_Info, dwData) == 8 && offsetof(CMsgTeamEx::MSG_Info, dwMagicType) == 0x0C
		&& offsetof(CMsgTeamEx::MSG_Info, ucXpLevel) == 0x10 && offsetof(CMsgTeamEx::MSG_Info, ucProfession) == 0x11
		&& offsetof(CMsgTeamEx::MSG_Info, ucLevel) == 0x12 && offsetof(CMsgTeamEx::MSG_Info, sExpAdjust) == 0x14
		&& offsetof(CMsgTeamEx::MSG_Info, szName) == 0x16 && sizeof(CMsgTeamEx::MSG_Info) == 0x18, "");
static_assert(sizeof(CMsgTeamEx) == 0x420 && offsetof(CMsgTeamEx, m_pInfo) == 0x41C, "");
static_assert(offsetof(CMsgFriend::MSG_Info, idFriend) == 0 && offsetof(CMsgFriend::MSG_Info, dwLookFace) == 4
		&& offsetof(CMsgFriend::MSG_Info, ucAction) == 8 && offsetof(CMsgFriend::MSG_Info, ucOnlineFlag) == 9
		&& offsetof(CMsgFriend::MSG_Info, ucLevel) == 0x0A && offsetof(CMsgFriend::MSG_Info, szName) == 0x0C
		&& sizeof(CMsgFriend::MSG_Info) == 0x1C, "");
static_assert(sizeof(CMsgFriend) == 0x420, "");
static_assert(offsetof(CMsgInteract::MSG_Info, dwTimeStamp) == 0 && offsetof(CMsgInteract::MSG_Info, idSender) == 4
		&& offsetof(CMsgInteract::MSG_Info, idTarget) == 8 && offsetof(CMsgInteract::MSG_Info, unPosX) == 0x0C
		&& offsetof(CMsgInteract::MSG_Info, unPosY) == 0x0E && offsetof(CMsgInteract::MSG_Info, unType) == 0x10
		&& offsetof(CMsgInteract::MSG_Info, dwData) == 0x14 && offsetof(CMsgInteract::MSG_Info, usMagicLevel) == 0x16
		&& offsetof(CMsgInteract::MSG_Info, dwDmgStyle) == 0x18 && sizeof(CMsgInteract::MSG_Info) == 0x1C, "");
static_assert(sizeof(CMsgInteract) == 0x420, "");
static_assert(offsetof(CMsgFreeUnionMagicInfo::MSG_Info, idUser) == 0 && offsetof(CMsgFreeUnionMagicInfo::MSG_Info, usAction) == 4
		&& offsetof(CMsgFreeUnionMagicInfo::MSG_Info, id) == 8 && offsetof(CMsgFreeUnionMagicInfo::MSG_Info, setMagic) == 0x0C
		&& offsetof(CMsgFreeUnionMagicInfo::MSG_Info, idTarget) == 0x0C && offsetof(CMsgFreeUnionMagicInfo::MSG_Info, usPosX) == 0x10
		&& offsetof(CMsgFreeUnionMagicInfo::MSG_Info, usPosY) == 0x12 && offsetof(CMsgFreeUnionMagicInfo::MSG_Info, dwTimeStamp) == 0x14
		&& offsetof(CMsgFreeUnionMagicInfo::MSG_Info, usCheck) == 0x18 && sizeof(CMsgFreeUnionMagicInfo::MSG_Info) == 0x1C, "");
static_assert(sizeof(CMsgFreeUnionMagicInfo) == 0x420, "");
#endif

TEST_CLASS(CoreMsgSocial2Tests)
{
public:
	TEST_METHOD(TypesAndSubtypes)
	{
		Assert::AreEqual(1118, (int)_MSG_FREEUNIONMAGICINFO);
		Assert::AreEqual(1023, (int)_MSG_TEAM);
		Assert::AreEqual(31, (int)_MSGTEAM_XP_EXP_SHARE_INFO);
		Assert::AreEqual(30, (int)_MSGTEAM_XP_TOTAL_EXP);
		Assert::AreEqual(25, (int)_MSGTEAM_OPENAUTOINVITE);
		Assert::AreEqual(37, (int)_MSGTEAM_AGREEJOIN_REMOTE);
		Assert::AreEqual(0, (int)_MSGTEAMEX_INVITE);
		Assert::AreEqual(1, (int)_MSGTEAMEX_CREATE);
		Assert::AreEqual(3, (int)_MSGTEAMEX_APPLYJOIN_REMOTE);
		Assert::AreEqual(20, _FRIEND_BREAK_TRANSMIT);
		Assert::AreEqual(35, (int)INTERACT_FETCH_SOUL_VALUE);
		Assert::AreEqual(5, (int)FREEUNIONMAGIC_ATTACK);
	}
};
