#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgAction.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgActionProbe : CMsgAction
{
    typedef CMsgAction::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgActionProbe, m_pInfo); }
};

static_assert(sizeof(CMsgAction) == 0x408, "");
static_assert(sizeof(MsgActionProbe::Info) == 0x1C, "");
static_assert(offsetof(MsgActionProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgActionProbe::Info, dwTimeStamp) == 0x4, "");
static_assert(offsetof(MsgActionProbe::Info, idUser) == 0x8, "");
static_assert(offsetof(MsgActionProbe::Info, unPosX) == 0xC && offsetof(MsgActionProbe::Info, unPosY) == 0xE, "");
static_assert(offsetof(MsgActionProbe::Info, unDir) == 0x10, "");
static_assert(offsetof(MsgActionProbe::Info, dwData) == 0x14 && offsetof(MsgActionProbe::Info, usTargetPosX) == 0x14 && offsetof(MsgActionProbe::Info, usTargetPosY) == 0x16, "");
static_assert(offsetof(MsgActionProbe::Info, usAction) == 0x18, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgAction::*)(OBJID, int, int, USHORT, USHORT, DWORD)>(&CMsgAction::Create)), BOOL (CMsgAction::*)(OBJID, int, int, USHORT, USHORT, DWORD)>::value, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgAction::*)(OBJID, int, int, USHORT, USHORT, USHORT, USHORT, DWORD)>(&CMsgAction::Create)), BOOL (CMsgAction::*)(OBJID, int, int, USHORT, USHORT, USHORT, USHORT, DWORD)>::value, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgAction::*)(DWORD, OBJID, DWORD, USHORT)>(&CMsgAction::Create)), BOOL (CMsgAction::*)(DWORD, OBJID, DWORD, USHORT)>::value, "");
static_assert(actionEnterMap == 0x2545 && actionGetItemSet == 0x2546 && actionGetGoodFriend == 0x2547 && actionGetWeaponSkillSet == 0x2552 && actionGetMagicSet == 0x2553 && actionGetSynAttr == 0x2555, "");
static_assert(actionChgDir == 0x2538 && actionEmotion == 0x253A && actionJump == 0x254A, "");
static_assert(actionChgMap == 0x253E && actionXpCLear == 0x254F && actionReborn == 0x2550 && actionDelRole == 0x2551 && actionSetPkMode == 0x2554 && actionGhost == 0x2556, "");
static_assert(actionFlyMap == 0x253F && actionUplev == 0x254E && actionMine == 0x255B && actionAbortMagic == 0x255E && actionMapARGB == 0x255F && actionKickBack == 0x2570, "");
static_assert(actionTeamMemeberPos == 0x255C && actionQueryTeamMember == 0x2561 && actionDropMagic == 0x2571 && actionDisappear == 0x2598 && actionChangeFace == 0x255A, "");
static_assert(actionCreateBooth == 0x2562 && actionResumeBooth == 0x2564 && actionDestroyBooth == 0x2565 && actionQueryEquipment == 0x2568, "");
static_assert(actionPostCmd == 0x2567 && actionGetMoney == 0x256C && actionQueryEnemyInfo == 0x256E && actionSoundEffect == 0x2573 && actionOpenDialog == 0x257C, "");
static_assert(actionLeaveMap == 0x2549 && actionEquip == 0x254C && actionUnequip == 0x254D && actionSynchro == 0x2557 && actionQueryPlayer == 0x255D && actionQueryFriendInfo == 0x2558 && actionQueryLeaveWord == 0x2559, "");
static_assert(actionDropSkill == 0x2572 && actionAbortTransform == 0x2569 && actionLanding == 0x256B, "");
static_assert(actionTableRequest == 0x261D && actionTableAct == 0x261E && actionTableClear == 0x261F && actionProbeResult == 0x2621, "");
static_assert(actionLockUser == 0x2592 && actionUnLockUser == 0x2593 && actionMagicTrack == 0x2594 && actionBurstXp == 0x2596 && actionChangeToRandomPos == 0x2597, "");
static_assert(actionQueryCharmSort == 0x25A3 && actionQuerySkillSet == 0x25A4 && actionCheckCarryStatus == 0x25F4, "");
static_assert(actionGetFamilyAttr == 0x266A && actionQueryPwdState == 0x25A6 && actionQueryCard == 0x25A7, "");
static_assert(action2611 == 0x2611 && action2625 == 0x2625 && action267B == 0x267B && action267D == 0x267D && action2681 == 0x2681, "");
static_assert(std::is_same<decltype(&CMsgAction::CreateData), BOOL (CMsgAction::*)(DWORD, OBJID, DWORD, USHORT)>::value, "");

TEST_CLASS(ClientMsgActionHeader)
{
public:
    TEST_METHOD(InfoPointerFollowsTheBuffer)
    {
        Assert::IsTrue(MsgActionProbe::InfoPtr() == 0x404);
    }
};
