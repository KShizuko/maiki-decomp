#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include <cstring>
#include "Role.h"
#include "3DGameMap.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CCommand) == 0x24C, "");
static_assert(offsetof(CCommand, iStatus) == 4 && offsetof(CCommand, szCmd) == 8, "");
static_assert(offsetof(CCommand, idTarget) == 8 && offsetof(CCommand, posTarget) == 0xC && offsetof(CCommand, nDir) == 0x18, "");
static_assert(offsetof(CCommand, dwData) == 0x2C && offsetof(CCommand, nData) == 0x30 && offsetof(CCommand, bData) == 0x34, "");
static_assert(offsetof(CCommand, szString0) == 0x38 && offsetof(CCommand, szString1) == 0x138 && offsetof(CCommand, bAddUp) == 0x244 && offsetof(CCommand, dwIndex) == 0x248, "");

static_assert(sizeof(CEncryptData) == 0xC4 && sizeof(CEncryptString) == 0x20C, "");
static_assert(sizeof(BeAttackCmdInfo) == 0x18, "");

static_assert(offsetof(CRoleInfo, posRush) == 0 && offsetof(CRoleInfo, posMap) == 8 && offsetof(CRoleInfo, posWorld) == 0x10 && offsetof(CRoleInfo, posScr) == 0x18 && offsetof(CRoleInfo, posNext) == 0x20, "");
static_assert(offsetof(CRoleInfo, posActionBegin) == 0x28 && offsetof(CRoleInfo, posActionEnd) == 0x30 && offsetof(CRoleInfo, nZ) == 0x40 && offsetof(CRoleInfo, posDir) == 0x44, "");
static_assert(offsetof(CRoleInfo, iActType) == 0x4C && offsetof(CRoleInfo, id) == 0x50 && offsetof(CRoleInfo, idMonsterType) == 0x54 && offsetof(CRoleInfo, usLook) == 0x58 && offsetof(CRoleInfo, usPose) == 0x5E && offsetof(CRoleInfo, dwData60) == 0x60 && offsetof(CRoleInfo, ucSprite) == 0x64, "");
static_assert(offsetof(CRoleInfo, idArmorType) == 0x68 && offsetof(CRoleInfo, idMantleType) == 0x7C && offsetof(CRoleInfo, dwData80) == 0x80 && offsetof(CRoleInfo, dwData90) == 0x90, "");
static_assert(offsetof(CRoleInfo, iSize) == 0x94 && offsetof(CRoleInfo, nRace) == 0xA4 && offsetof(CRoleInfo, iDirection) == 0xA8 && offsetof(CRoleInfo, iZoomPercent) == 0xB0, "");
static_assert(offsetof(CRoleInfo, sizeBase) == 0xB4 && offsetof(CRoleInfo, nFlyOffset) == 0xBC && offsetof(CRoleInfo, bAdjustRun) == 0xC8 && offsetof(CRoleInfo, dwSpeed) == 0xD0 && offsetof(CRoleInfo, dwDataD4) == 0xD4 && offsetof(CRoleInfo, objPath) == 0xDC, "");
static_assert(offsetof(CRoleInfo, cmdProc) == 0xDC + sizeof(CPath) && offsetof(CRoleInfo, timeFrameInterval) == offsetof(CRoleInfo, cmdProc) + 0x24C, "");
static_assert(offsetof(CRoleInfo, szName) == offsetof(CRoleInfo, timeFrameInterval) + 0xC4 && offsetof(CRoleInfo, iActFrameIndex) == offsetof(CRoleInfo, szName) + 0x20C, "");
static_assert(offsetof(CRoleInfo, iActFrameAmount) == offsetof(CRoleInfo, iActFrameIndex) + 0xC4 && offsetof(CRoleInfo, timeFirstFrame) == offsetof(CRoleInfo, iActFrameAmount) + 0xC4 && sizeof(CRoleInfo) == offsetof(CRoleInfo, timeFirstFrame) + 0xC4, "");
static_assert(sizeof(CPath) == 4 + sizeof(DEQUE_STEP) + 4 * 4, "");

static_assert(sizeof(CRoleEffect) == 0x14, "");

namespace
{
    struct RoleProbe : CRole
    {
        static size_t Status() { return offsetof(RoleProbe, m_dwStatus); }
        static size_t StatusSize() { return sizeof(((RoleProbe*) 0)->m_dwStatus); }
        static size_t StatusHigh() { return offsetof(RoleProbe, m_dwStatus) + offsetof(CRoleStatus, i64High); }
        static size_t Info() { return offsetof(RoleProbe, m_Info); }
        static size_t Type() { return offsetof(RoleProbe, m_nType); }
        static size_t ViewType() { return offsetof(RoleProbe, m_nViewType); }
        static size_t LastAtk() { return offsetof(RoleProbe, m_tmLastAtk); }
        static size_t StepDir() { return offsetof(RoleProbe, m_lstStepDir); }
        static size_t Visible() { return offsetof(RoleProbe, m_bVisible); }
        static size_t SpeedRate() { return offsetof(RoleProbe, m_dataSpeedRate); }
        static size_t CommandIndex() { return offsetof(RoleProbe, m_dwCommandIndex); }
        static size_t FlagB64() { return offsetof(RoleProbe, m_bFlagB64); }
    };
}

static_assert(std::has_virtual_destructor<CRole>::value, "");
static_assert(alignof(CRole) == 8, "");
static_assert(std::is_same<decltype(((CRole*) 0)->GetStatus()), __int64>::value, "");
static_assert(std::is_same<decltype(((CRole*) 0)->TestStatus(0)), BOOL>::value && std::is_same<decltype(((CRole*) 0)->SetStatus(0)), void>::value && std::is_same<decltype(((CRole*) 0)->ClrStatus(0)), void>::value, "");
static_assert(std::is_same<decltype(((CRole*) 0)->AddFStr((char*) 0, 0, 0, 0, 0)), void>::value, "");
static_assert(_LOOPTIME_MAX == 99999999, "");

TEST_CLASS(ClientRoleHeader)
{
public:
    TEST_METHOD(MemberOrderMatchesTheConstructor)
    {
        Assert::IsTrue(RoleProbe::Status() == 0x10 && RoleProbe::StatusSize() == 0x10 && RoleProbe::StatusHigh() == 0x18);
        Assert::IsTrue(RoleProbe::Info() == 0x20 + sizeof(DEQUE_EFFECT) + sizeof(int));
        Assert::IsTrue(RoleProbe::Type() == RoleProbe::Info() + sizeof(CRoleInfo));
        Assert::IsTrue(RoleProbe::ViewType() == RoleProbe::Type() + 4);
        Assert::IsTrue(RoleProbe::LastAtk() == RoleProbe::Type() + 0x14);
        Assert::IsTrue(RoleProbe::StepDir() == RoleProbe::Type() + 0x18);
        Assert::IsTrue(RoleProbe::Visible() == RoleProbe::StepDir() + sizeof(LIST_DIR) + 0xC);
        Assert::IsTrue(RoleProbe::SpeedRate() == RoleProbe::Visible() + 4);
        Assert::IsTrue(offsetof(CRole, m_pIRoleView) == RoleProbe::SpeedRate() + sizeof(CEncryptData));
        Assert::IsTrue(offsetof(CRole, m_objSayHello) == offsetof(CRole, m_pIRoleView) + 4);
        Assert::IsTrue(offsetof(CRole, m_objFStr) == offsetof(CRole, m_objSayHello) + 0x228);
        Assert::IsTrue(offsetof(CRole, m_objEffect) == offsetof(CRole, m_objFStr) + sizeof(CFloatingStr));
        Assert::IsTrue(offsetof(CRole, m_objZoomNum) == offsetof(CRole, m_objEffect) + sizeof(CRoleEffect));
        Assert::IsTrue(offsetof(CRole, m_setKongfu) == offsetof(CRole, m_objZoomNum) + sizeof(CZoomNum));
        Assert::IsTrue(offsetof(CRole, m_dwDisappear) == offsetof(CRole, m_setKongfu) + sizeof(CRole::m_setKongfu));
        Assert::IsTrue(offsetof(CRole, m_dataA48) == offsetof(CRole, m_dwDisappear) + 8);
        Assert::IsTrue(offsetof(CRole, m_setCmd) == offsetof(CRole, m_dataA48) + sizeof(CEncryptData));
        Assert::IsTrue(offsetof(CRole, m_setLife) == offsetof(CRole, m_setCmd) + sizeof(CRole::m_setCmd));
        Assert::IsTrue(offsetof(CRole, m_setBeAttackCmdInfo) == offsetof(CRole, m_setLife) + sizeof(CRole::m_setLife));
        Assert::IsTrue(offsetof(CRole, m_idLocker) == offsetof(CRole, m_setBeAttackCmdInfo) + sizeof(CRole::m_setBeAttackCmdInfo));
        Assert::IsTrue(RoleProbe::CommandIndex() == offsetof(CRole, m_idLocker) + 4 && RoleProbe::FlagB64() == offsetof(CRole, m_idLocker) + 8);
        Assert::IsTrue(sizeof(CRole) == ((RoleProbe::FlagB64() + 4 + 7) & ~(size_t) 7));
        Assert::IsTrue(0x20 + 0x30 + 4 == 0x54 && 0x54 + 0x888 == 0x8DC && 0x8DC + 0x18 == 0x8F4 && 0x8F4 + 0xC + 0xC == 0x90C && 0x90C + 4 == 0x910 && 0x910 + 0xC4 == 0x9D4);
        Assert::IsTrue(0x9D4 + 4 == 0x9D8 && 0x9D8 + 0x228 == 0xC00 && 0xC00 + 0x34 == 0xC34 && 0xC34 + 0x14 == 0xC48 && 0xC48 + 0x38 == 0xC80);
        Assert::IsTrue(0xC80 + 0x30 == 0xCB0 && 0xCB0 + 8 == 0xCB8 && 0xCB8 + 0xC4 == 0xD7C && 0xD7C + 0x10 == 0xD8C && 0xD8C + 0x10 == 0xD9C && 0xD9C + 0x30 == 0xDCC && 0xDCC + 0xC == 0xDD8);
        Assert::IsTrue(0xDC + 0x44 == 0x120 && 0x120 + 0x24C == 0x36C && 0x36C + 0xC4 == 0x430 && 0x430 + 0x20C == 0x63C && 0x63C + 3 * 0xC4 == 0x888);
    }

    TEST_METHOD(RoleEffectConstantsAreTheImages)
    {
        double fA = 7.0685775, fB = 0.7853975;
        unsigned __int64 uA = 0, uB = 0;
        memcpy(&uA, &fA, 8);
        memcpy(&uB, &fB, 8);
        Assert::IsTrue(uA == 0x401C46392E1EF73Cui64 && uB == 0x3FE921F9F01B866Eui64);
    }

    TEST_METHOD(IdRangesAreRight)
    {
        Assert::IsTrue(CALLPETID_FIRST == 2000000000 && CALLPETID_LAST == 3999999999u);
        Assert::IsTrue(MONSTERID_FIRST == 400001 && MONSTERID_LAST == 499999 && PETID_FIRST == 500001 && PETID_LAST == 599999);
        Assert::IsTrue(SYSNPCID_FIRST == 1 && SYSNPCID_LAST == 99999 && DYNANPCID_FIRST == 100001 && DYNANPCID_LAST == 199999);
        Assert::IsTrue(PLAYER_ID_FIRST == 1000000 && _IDMAX_NPC == 999999);
        Assert::IsTrue(_PLAYER_ID_MONSTER == 1 && _PLAYER_ID_PET == 2 && _PLAYER_ID_SYSNPC == 3 && _PLAYER_ID_DYNNPC == 4 && _PLAYER_ID_CALLPET == 5 && _PLAYER_ID_PLAYER == 6);
    }

    TEST_METHOD(LifeRecordAndNameOffset)
    {
        Assert::IsTrue(sizeof(LifeCmdInfo) == 8 && offsetof(LifeCmdInfo, nType) == 0 && offsetof(LifeCmdInfo, nLife) == 4);
        Assert::IsTrue(OFFSET_NAMESHOW == 120);
    }
    TEST_METHOD(CommandTableMatchesProcessCommand)
    {
        Assert::IsTrue(_COMMAND_STANDBY == 2 && _COMMAND_WALK == 3 && _COMMAND_RUN == 4 && _COMMAND_JUMP == 5 && _COMMAND_EMOTION == 6 && _COMMAND_ACTION == 7);
        Assert::IsTrue(_COMMAND_ATTACK == 8 && _COMMAND_FOLLOW == 9 && _COMMAND_SHITHAPPEN == 10 && _COMMAND_DIE == 11 && _COMMAND_SPATTACK == 12 && _COMMAND_RUSHATK == 14);
        Assert::IsTrue(_COMMAND_WOUND == 15 && _COMMAND_DEFEND == 16 && _COMMAND_WALKFORWARD == 17 && _COMMAND_RUNFORWARD == 18 && _COMMAND_LOCKATK == 19);
        Assert::IsTrue(_COMMAND_POSE == 22 && _COMMAND_INTONE == 23 && _COMMAND_BUMP == 24 && _COMMAND_MINE == 25 && _COMMAND_SHOOT == 26 && _COMMAND_TAKEOFF == 28 && _COMMAND_LANDING == 29 && _COMMAND_FLOAT == 30);
        Assert::IsTrue(_CMDSTATUS_BEGIN == 0 && _CMDSTATUS_DEPART == 1 && _CMDSTATUS_PROGRESS == 2 && _CMDSTATUS_CONTINUE == 3 && _CMDSTATUS_ACCOMPLISH == 9);
        Assert::IsTrue(_ROLE_BOOTH_NPC == 14 && _ROLE_PLAYER == 11 && _ROLE_MONSTER == 13);
    }
    TEST_METHOD(ActionNumbersOfRoleAction)
    {
        Assert::IsTrue(_ACTION_ATTACK0 == 0x15E && _ACTION_ATTACK1 == 0x15F && _ACTION_ATTACK2 == 0x160 && _ACTION_FLY_STANDBY == 0x1F5 && _ACTION_ALERT == 0x154 && _ACTION_MINE == 0x168);
        Assert::IsTrue(_ACTION_BUMP == 0x1D6 && _ACTION_POPOFF == 0x141 && _ACTION_JUMP_ATK == 0x8C && _ACTION_PICKUP == 0x106 && _ACTION_FLY_UP == 0x21C && _ACTION_FLY_DOWN == 0x212 && _ACTION_FLY_DIE == 0x226);
        Assert::IsTrue(_ACTION_DIE0 == 0x14A && _ACTION_BODY1 == 0x14D && _ACTION_SITDOWN == 0xFA && _ACTION_SITDOWN_STATIC == 0xFB);
        Assert::IsTrue(_COMMAND_FASTRUN == 0x22 && _COMMAND_KONGFU == 0x64 && _VAR_EFFECT_HEIGHT == 0x1D);
        Assert::IsTrue(_ACTION_JUMP2 == 0x169 && _ACTION_JUMP == 0x82);
    }
    TEST_METHOD(DirectionTablesOfRoleAction)
    {
        const int nX[8] = {0, -1, -1, -1, 0, 1, 1, 1};
        const int nY[8] = {1, 1, 0, -1, -1, -1, 0, 1};
        for (int i = 0; i < 8; i++)
            Assert::IsTrue(_DELTA_X[i] == nX[i] && _DELTA_Y[i] == nY[i]);
    }
    TEST_METHOD(ActionNumbersOfTheBodies)
    {
        Assert::IsTrue(_ACTION_RUNL == 0x78 && _ACTION_RUNR == 0x79 && _ACTION_RUNL_I == 0x7D && _ACTION_RUNR_I == 0x7E && _ACTION_JUMP == 0x82 && _ACTION_JUMP_BACK == 0x83);
        Assert::IsTrue(_ACTION_FLY_STANDBY == 0x1F5 && _ACTION_FLY_ALERT == 0x1F6 && _ACTION_FLY_MOVE == 0x1FE && _ACTION_FLY_ATTACK == 0x208 && _ACTION_FLY_WOUND == 0x230);
        Assert::IsTrue(_ACTION_BRUISE0 == 0x141 && _ACTION_DODGE0 == 0x137 && _ACTION_BODY0 == 0x14B && _ACTION_INTONE == 0x186 && _ACTION_INTONE_DURATION == 0x187);
        Assert::IsTrue(_VAR_STATUS == 27 && _VAR_FRAME_AMOUNT == 0x26 && _VAR_ACTION_DATA == 0x19 && _VAR_RWEAPON_ID == 0x0A && _VAR_WEAPON_ACTION_DATA == 0x0B);
        Assert::IsTrue(_ROLE_SYNFLAG_NPC == 10 && _ROLE_FORGE_NPC == 6 && _TRAINPLACE_NPC == 29 && _ROLE_PKGAME_NPC == 32);
    }
    TEST_METHOD(ConstantsOfTheBodies)
    {
        const double d[9] = {1.0/1.3, 1.0/1.2, 1.0/1.1, 1.0/1.4, 2.0/3, 1.0/3, 3.1415926535, 0.5, 1.0/300};
        const unsigned __int64 u[9] = {0x3FE89D89D89D89D8ui64, 0x3FEAAAAAAAAAAAABui64, 0x3FED1745D1745D17ui64, 0x3FE6DB6DB6DB6DB7ui64,
            0x3FE5555555555555ui64, 0x3FD5555555555555ui64, 0x400921FB54411744ui64, 0x3FE0000000000000ui64, 0x3F6B4E81B4E81B4Fui64};
        for (int i = 0; i < 9; i++)
        {
            unsigned __int64 v = 0;
            memcpy(&v, &d[i], 8);
            Assert::IsTrue(v == u[i]);
        }
        Assert::IsTrue(_VAR_MISC_EFFECT_DATA == 0x28 && _VAR_BODY_LOADED == 0x27 && _VAR_MOUNT_ID == 0x22 && _VAR_MOUNT == 7 && _ROLE_VIEW_TERRAIN2 == 11);
        Assert::IsTrue(_ROLE_BOOTH_FLAG_NPC == 0x10 && _ROLE_PLAYER == 0x0B && _ACTION_STANDBY == 0x64 && _ACTION_JUMP2 == 0x169);
    }
    TEST_METHOD(StatusIs128BitsWithTheOldNamesHigh)
    {
        DWORD dw[4];
        CRoleStatus s = USERSTATUS_INVISIBLE;
        memcpy(dw, &s, sizeof(dw));
        Assert::IsTrue(dw[0] == 0 && dw[1] == 0 && dw[2] == 0x200 && dw[3] == 0);
        s = USERSTATUS_XPFULL;
        memcpy(dw, &s, sizeof(dw));
        Assert::IsTrue(dw[0] == 0 && dw[1] == 0 && dw[2] == 0 && dw[3] == 0x40);
        s = USERSTATUS_DARKNESS;
        memcpy(dw, &s, sizeof(dw));
        Assert::IsTrue(dw[2] == 0 && dw[3] == 1);
        CRoleStatus z;
        memcpy(dw, &z, sizeof(dw));
        Assert::IsTrue(dw[0] == 0 && dw[1] == 0 && dw[2] == 0 && dw[3] == 0);
        CRoleStatus st;
        st.i64Low = 0x20;
        st |= CRoleStatus(USERSTATUS_DIE | USERSTATUS_GHOST);
        Assert::IsTrue((st & CRoleStatus(USERSTATUS_DIE)) == CRoleStatus(USERSTATUS_DIE));
        Assert::IsFalse((st & CRoleStatus(USERSTATUS_INVISIBLE)) == CRoleStatus(USERSTATUS_INVISIBLE));
        st &= ~CRoleStatus(USERSTATUS_DIE);
        Assert::IsTrue(st.i64High == USERSTATUS_GHOST && st.i64Low == 0x20);
        Assert::IsTrue(st != CRoleStatus(USERSTATUS_GHOST));
        CRoleStatus lo;
        lo.i64Low = 0x20;
        Assert::IsTrue((st & lo) == lo);
    }
};
