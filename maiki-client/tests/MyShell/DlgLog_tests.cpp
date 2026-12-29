#include "stdafx.h"
#include "MyShell.h"
#include "DlgLog.h"
#include "NetworkDef.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CDialog, CDlgLog>::value, "");
static_assert(std::is_polymorphic<CDlgLog>::value, "");
static_assert(std::is_base_of<CButton, CMyButton>::value, "");
static_assert(_TXTATR_TALK == 0x7D7 && _TXTATR_PRIVATE == 0x7D1 && _TXTATR_SYNDICATE == 0x7D4 && _TXTATR_FRIEND == 0x7D9 && _TXTATR_TEAM == 0x7D3
    && _TXTATR_SYSTEM == 0x7D5 && _TXTATR_MY == 0x7DF, "");
static_assert(RGB(214, 213, 211) == 0xD3D5D6, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgLogProbe
{
    static_assert(CDlgLog::IDD == 218, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgLog, m_dwNextLogTime), DWORD)
        MK_NEXT(offsetof(CDlgLog, m_Hbr), HBRUSH)
        MK_NEXT(offsetof(CDlgLog, m_EdtHbr), HBRUSH)
        MK_NEXT(offsetof(CDlgLog, m_bFirst), BOOL)
        MK_NEXT(offsetof(CDlgLog, m_nLastLine), int)
        MK_NEXT(offsetof(CDlgLog, m_nLogChannel), int)
        MK_NEXT(offsetof(CDlgLog, m_hBmpBk), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpClose), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpCloseClick), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpHelp), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpHelpClick), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpAll), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpAllClick), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpG), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpGClick), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpS), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpSClick), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpFrd), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpFrdClick), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpTeam), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpTeamClick), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpFac), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpFacClick), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpSys), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpSysClick), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpMy), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpMyClick), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpDel), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_hBmpDelAll), HBITMAP)
        MK_NEXT(offsetof(CDlgLog, m_bScrollClick), bool)
        MK_NEXT(offsetof(CDlgLog, m_LogHelp), CMyButton)
        MK_NEXT(offsetof(CDlgLog, m_LogSys), CButton)
        MK_NEXT(offsetof(CDlgLog, m_LogMy), CButton)
        MK_NEXT(offsetof(CDlgLog, m_LogTeam), CButton)
        MK_NEXT(offsetof(CDlgLog, m_LogS), CButton)
        MK_NEXT(offsetof(CDlgLog, m_LogG), CButton)
        MK_NEXT(offsetof(CDlgLog, m_LogFrd), CButton)
        MK_NEXT(offsetof(CDlgLog, m_LogFac), CButton)
        MK_NEXT(offsetof(CDlgLog, m_LogAll), CButton)
        MK_NEXT(offsetof(CDlgLog, m_LogClose), CButton)
        MK_NEXT(offsetof(CDlgLog, m_LogDelAll), CButton)
        MK_NEXT(offsetof(CDlgLog, m_LogDel), CButton)
        MK_NEXT(offsetof(CDlgLog, m_LogRecord), CButton)
        MK_NEXT(offsetof(CDlgLog, m_LogData), CEdit)
        MK_NEXT(offsetof(CDlgLog, m_LogFile), CComboBox)
    }
};

TEST_CLASS(ClientDlgLogHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CDialog);
        DlgLogProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgLog) == RoundUp(o, __alignof(CDlgLog)));
    }
};
