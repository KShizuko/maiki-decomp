#include "stdafx.h"
#include "MyShell.h"
#include "DlgVipLottery.h"
#include "CppUnitTest.h"
#include <cstddef>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(CDlgVipLottery::IDD == 700, "");
static_assert(sizeof(LOTTERY_MOVE) == 0x38, "");
static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(m, T, at, vc6) o = RoundUp(o, __alignof(T)); Assert::IsTrue(offsetof(MK_DLG, m) == o, L#m); o += sizeof(T); \
    v = RoundUp(v, __alignof(T) > 4 ? 4 : __alignof(T)); Assert::AreEqual((size_t)(at), v, L#m); v += vc6;

#define MK_DLG CDlgVipLottery

TEST_CLASS(ClientDlgVipLotteryHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog), v = 0xE0;
        MK_NEXT(m_BtnX, CMyButton, 0xE0, 0x2A4)
        MK_NEXT(m_BtnHelp, CMyButton, 0x384, 0x2A4)
        MK_NEXT(m_StaPrizeName, CMyStatic, 0x628, 0x150)
        MK_NEXT(m_StaEmoney, CMyStatic, 0x778, 0x150)
        MK_NEXT(m_ImgChance, CMyImage, 0x8C8, 0x19C)
        MK_NEXT(m_StaTip, CMyStatic, 0xA64, 0x150)
        MK_NEXT(m_StaChance, CMyStatic, 0xBB4, 0x150)
        MK_NEXT(m_ImgPrize, CMyImage, 0xD04, 0x19C)
        MK_NEXT(m_BtnBox15, CMyButton, 0xEA0, 0x2A4)
        MK_NEXT(m_BtnBox14, CMyButton, 0x1144, 0x2A4)
        MK_NEXT(m_BtnBox13, CMyButton, 0x13E8, 0x2A4)
        MK_NEXT(m_BtnBox12, CMyButton, 0x168C, 0x2A4)
        MK_NEXT(m_BtnBox11, CMyButton, 0x1930, 0x2A4)
        MK_NEXT(m_BtnBox10, CMyButton, 0x1BD4, 0x2A4)
        MK_NEXT(m_BtnBox9, CMyButton, 0x1E78, 0x2A4)
        MK_NEXT(m_BtnBox8, CMyButton, 0x211C, 0x2A4)
        MK_NEXT(m_BtnBox7, CMyButton, 0x23C0, 0x2A4)
        MK_NEXT(m_BtnBox6, CMyButton, 0x2664, 0x2A4)
        MK_NEXT(m_BtnBox5, CMyButton, 0x2908, 0x2A4)
        MK_NEXT(m_BtnBox4, CMyButton, 0x2BAC, 0x2A4)
        MK_NEXT(m_BtnBox3, CMyButton, 0x2E50, 0x2A4)
        MK_NEXT(m_BtnBox2, CMyButton, 0x30F4, 0x2A4)
        MK_NEXT(m_BtnBox1, CMyButton, 0x3398, 0x2A4)
        MK_NEXT(m_BtnReturn, CMyButton, 0x363C, 0x2A4)
        MK_NEXT(m_BtnClose, CMyButton, 0x38E0, 0x2A4)
        MK_NEXT(m_setMove, std::deque<LOTTERY_MOVE>, 0x3B84, 0x30)
        MK_NEXT(m_nState, int, 0x3BB4, 4)
        MK_NEXT(m_ptLamp, CPoint, 0x3BB8, 8)
        MK_NEXT(m_ptFocus, CPoint, 0x3BC0, 8)
        MK_NEXT(m_ptNewBox, CPoint, 0x3BC8, 8)
        MK_NEXT(m_ptChance, CPoint, 0x3BD0, 8)
        MK_NEXT(m_ptMiddle, CPoint, 0x3BD8, 8)
        MK_NEXT(m_ptBag, CPoint, 0x3BE0, 8)
        MK_NEXT(m_ptRollEnd, CPoint, 0x3BE8, 8)
        MK_NEXT(m_szBoxAni, char[5][256], 0x3BF0, 0x500)
        MK_NEXT(m_szNewBoxEffect, char[5][256], 0x40F0, 0x500)
        MK_NEXT(m_szRollEffect, char[5][256], 0x45F0, 0x500)
        MK_NEXT(m_pBtnBox, CMyButton*[5][3], 0x4AF0, 60)
        MK_NEXT(m_objLamp, CRoleEffect, 0x4B2C, 0x14)
        MK_NEXT(m_objNewBox, CRoleEffect, 0x4B40, 0x14)
        MK_NEXT(m_objFocus, CRoleEffect, 0x4B54, 0x14)
        MK_NEXT(m_nCol, int, 0x4B68, 4)
        MK_NEXT(m_nLine, int, 0x4B6C, 4)
        MK_NEXT(m_nChance, int, 0x4B70, 4)
        MK_NEXT(m_idPrize, OBJID, 0x4B74, 4)
        MK_NEXT(m_nData4B78, int, 0x4B78, 4)
        MK_NEXT(m_nData4B7C, int, 0x4B7C, 4)
        MK_NEXT(m_dwRollDelay, DWORD, 0x4B80, 4)
        MK_NEXT(m_dwBoxTime, DWORD, 0x4B84, 4)
        MK_NEXT(m_dwPrizeDelay, DWORD, 0x4B88, 4)
        MK_NEXT(m_dwRollTime, DWORD, 0x4B8C, 4)
        MK_NEXT(m_dwPrizeTime, DWORD, 0x4B90, 4)
        MK_NEXT(m_nRollRound, int, 0x4B94, 4)
        MK_NEXT(m_bTaken, BOOL, 0x4B98, 4)
        MK_NEXT(m_ptBox, CPoint, 0x4B9C, 8)
        MK_NEXT(m_dwData4BA4, DWORD, 0x4BA4, 4)
        Assert::AreEqual((size_t)0x4BA8, v);
        Assert::IsTrue(sizeof(CDlgVipLottery) == RoundUp(o, __alignof(CDlgVipLottery)));
    }

    TEST_METHOD(AMoveBeginsWithTheConstructorsValues)
    {
        Assert::AreEqual((size_t)0x24, offsetof(LOTTERY_MOVE, fSpeedX));
        Assert::AreEqual((size_t)0x34, offsetof(LOTTERY_MOVE, fShrink));
        LOTTERY_MOVE stMove;
        Assert::IsTrue(stMove.dwStart == 0 && stMove.idItem == 0 && stMove.nY1 == 0);
        Assert::IsTrue(stMove.fSpeedX == 1.0f && stMove.fSpeedY == 1.0f && stMove.fAddX == 0 && stMove.fAddY == 1.0f && stMove.fShrink == 1.0f);
    }

    TEST_METHOD(TheBoxFliesInALine)
    {
        LOTTERY_MOVE stMove;
        LotterySetMove(stMove, LOTTERY_MOVE_BOX, 2, 100, 500, 400, 200, 0, 300);
        Assert::AreEqual(1.0f, stMove.fSpeedX);
        Assert::AreEqual(-1.0f, stMove.fSpeedY);
        CPoint pnt = LotteryMovePoint(stMove, 150);
        Assert::IsTrue(pnt.x == 250 && pnt.y == 350);
        pnt = LotteryMovePoint(stMove, 300);
        Assert::IsTrue(pnt.x == 400 && pnt.y == 200);
        Assert::AreEqual(64, LotterySize(stMove, 300));
    }

    TEST_METHOD(ThePrizeFallsIntoTheBagAndHalvesItsSize)
    {
        LOTTERY_MOVE stMove;
        LotterySetMove(stMove, LOTTERY_MOVE_PRIZE, 813000, 298, 295, 630, 700, 2000, 512);
        CPoint pnt = LotteryMovePoint(stMove, 256);
        Assert::AreEqual(464L, pnt.x);
        Assert::AreEqual(396L, pnt.y);
        pnt = LotteryMovePoint(stMove, 512);
        LotteryLimitPoint(stMove, pnt);
        Assert::IsTrue(pnt.x == 630 && pnt.y >= 699 && pnt.y <= 700);
        Assert::AreEqual(64, LotterySize(stMove, 0));
        Assert::AreEqual(48, LotterySize(stMove, 256));
        Assert::AreEqual(32, LotterySize(stMove, 512));
    }

    TEST_METHOD(NothingFliesPastItsEnd)
    {
        LOTTERY_MOVE stMove;
        LotterySetMove(stMove, LOTTERY_MOVE_BOX, 0, 100, 500, 400, 200, 0, 300);
        CPoint pnt(401, 199);
        LotteryLimitPoint(stMove, pnt);
        Assert::IsTrue(pnt.x == 400 && pnt.y == 200);
        pnt = CPoint(399, 201);
        LotteryLimitPoint(stMove, pnt);
        Assert::IsTrue(pnt.x == 399 && pnt.y == 201);
    }

    TEST_METHOD(TheRollSlowsDownAndStandsOneLengthToTheLeft)
    {
        LOTTERY_MOVE stMove;
        stMove.nType = LOTTERY_MOVE_ROLL;
        stMove.nX0 = 297;
        stMove.nX1 = 100;
        LotteryRollSpeed(4, 2048, stMove.fSpeedX, stMove.fAddX);
        Assert::AreEqual(-2078.0f / 2048, stMove.fSpeedX);
        Assert::AreEqual(2078.0f / 2048 / 2048, stMove.fAddX);
        Assert::AreEqual(297, LotteryRollX(stMove, 0));
        int nHalf = LotteryRollX(stMove, 1024);
        Assert::IsTrue(nHalf < 297 - 1039 / 2 - 200);
        Assert::AreEqual(297 - 1039, LotteryRollX(stMove, 2048));
        Assert::IsFalse(0 != LotteryIsRollOver(stMove, 2047));
        Assert::IsFalse(0 != LotteryIsRollOver(stMove, 2048));
        Assert::IsTrue(0 != LotteryIsRollOver(stMove, 2049));
    }

    TEST_METHOD(TheStripEndsWithThePrizeAndTwoMore)
    {
        srand(1);
        std::deque<DWORD> setItem, setRoll;
        for (DWORD i = 1; i <= 5; i++)
            setItem.push_back(i);
        LotteryMakeRoll(setItem, setRoll, 16, 777);
        Assert::AreEqual((size_t)18, setRoll.size());
        Assert::AreEqual((DWORD)777, setRoll[15]);
        for (size_t i = 0; i < setRoll.size(); i++)
            Assert::IsTrue(i == 15 || (setRoll[i] >= 1 && setRoll[i] <= 5));
        for (size_t i = 0; i < 5; i++)
            Assert::IsTrue(setRoll[i] == setRoll[i + 5] && setRoll[i] == setRoll[i + 10]);
        Assert::AreEqual((size_t)5, setItem.size());

        std::deque<DWORD> setMany, setRoll2;
        for (DWORD i = 1; i <= 40; i++)
            setMany.push_back(i);
        LotteryMakeRoll(setMany, setRoll2, 16, 777);
        Assert::AreEqual((size_t)18, setRoll2.size());
        Assert::AreEqual((DWORD)777, setRoll2[15]);
    }
};
