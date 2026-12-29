#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <type_traits>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "MapGroup.h"
#include "AllMsg.h"
#include "MsgSyndicate.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(_MSG_SYNDICATE == 1107, "");

static_assert(APPLY_JOIN == 1 && INVITE_JOIN == 2 && LEAVE_SYN == 3 && KICKOUT_MEMBER == 4 && QUERY_SYN_NAME == 6 && DONATE_MONEY == 11, "");
static_assert(SET_ALLY == 7 && CLEAR_ALLY == 8 && SET_ANTAGONIZE == 9 && CLEAR_ANTAGONIZE == 10 && QUERY_SYNATTR == 12 && SET_SYN == 14, "");
static_assert(SYN_APPLY_ALLY == 21 && _REFUSE_ALLY == 22 && _CLEAR_ALLY == 23 && _SET_ANTAGONIZE == 24 && _CLEAR_ANTAGONIZE == 25, "");
static_assert(NPCMSG_CREATE_SYN == 101 && NPCMSG_DESTROY_SYN == 102 && KICKOUT_MEMBER_INFO_QUERY == 110 && KICKOUT_MEMBER_AGREE == 111 && KICKOUT_MEMBER_NOAGREE == 112, "");
static_assert(SYNMEMBER_ASSIGN == 113 && SYN_DEMISE == 116 && SYN_SET_ASSISTANT == 117 && SYN_SET_TEAMLEADER == 118 && SYN_SET_PUBLISHTIME == 119, "");
static_assert(SYN_HIRE == 120 && SYN_HIRE_SUCC == 121 && SYN_DISMISS_SUCC == 125 && SYN_DONATE_EMONEY == 142, "");
static_assert(SYN_HIRE_REFUSE == 122 && SYN_HIRE_ACCEPT == 123 && SYN_DISMISS == 124 && SYN_RESIGN_ASSISTANT == 126 && SYN_OFFICIALISFULL == 135 && SYN_RENEWALOFDESIGNATED == 136, "");
static_assert(SYN_HIRE_HENCHMAN == 137 && SYN_HIRE_HENCHMAN_ACCEPT == 138 && SYN_HIRE_HENCHMAN_REFUSE == 139 && SYN_HIRE_HENCHMAN_DISMISS == 140 && SYN_HIRE_HENCHMAN_REQDISMISS == 141, "");

static_assert(std::is_same<decltype(static_cast<BOOL (CMsgSyndicate::*)(unsigned short, OBJID, OBJID, LPCTSTR)>(&CMsgSyndicate::Create)), BOOL (CMsgSyndicate::*)(unsigned short, OBJID, OBJID, LPCTSTR)>::value, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgSyndicate::*)(unsigned short, OBJID, OBJID)>(&CMsgSyndicate::Create)), BOOL (CMsgSyndicate::*)(unsigned short, OBJID, OBJID)>::value, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgSyndicate::*)(unsigned short, OBJID, OBJID, UCHAR, LPCTSTR)>(&CMsgSyndicate::Create)), BOOL (CMsgSyndicate::*)(unsigned short, OBJID, OBJID, UCHAR, LPCTSTR)>::value, "");

#ifdef	NDEBUG
static_assert(offsetof(CMsgSyndicate::MSG_Info, usAction) == 0x00 && offsetof(CMsgSyndicate::MSG_Info, idTarget) == 0x04 && offsetof(CMsgSyndicate::MSG_Info, dwData) == 0x04, "");
static_assert(offsetof(CMsgSyndicate::MSG_Info, idFealty) == 0x08 && offsetof(CMsgSyndicate::MSG_Info, idUser) == 0x08 && offsetof(CMsgSyndicate::MSG_Info, ucIndexCode) == 0x0C, "");
static_assert(offsetof(CMsgSyndicate::MSG_Info, szBuf) == 0x0D && sizeof(CMsgSyndicate::MSG_Info) == 0x10, "");
static_assert(sizeof(CMsgSyndicate) == 0x42C && offsetof(CMsgSyndicate, m_pInfo) == 0x41C && offsetof(CMsgSyndicate, m_StrPacker) == 0x420, "");

#define	REL(T, a, b)	((int)offsetof(T, a) - (int)offsetof(T, b))
static_assert(REL(CUser, m_nApply, m_pStatistic) == 0x194-0x54 && REL(CUser, m_idApplyTarget, m_pStatistic) == 0x198-0x54 && REL(CUser, m_pTeam, m_pStatistic) == 0x19C-0x54, "");
#endif
static_assert(CUser::APPLY_FRIEND == 1 && CUser::APPLY_JOIN_SYN == 6 && CUser::APPLY_INVITE_JOIN_SYN == 7 && CUser::APPLY_ALLY_SYN == 8, "");
