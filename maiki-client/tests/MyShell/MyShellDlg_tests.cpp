#include "stdafx.h"
#include "MyShell.h"
#include "MyShellDlg.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CDialog, CMyShellDlg>::value, "");
static_assert(std::is_polymorphic<CMyShellDlg>::value, "");
static_assert(IDD_MYSHELL_DIALOG == 102 && IDC_SLI_LINE == 1198 && IDC_BTN_SYSHIDE == 1199 && IDC_SHELL_BTN_MSGHIDE == 1200, "");
static_assert(IDD_DIALOG_LOGO == 273 && IDD_DIALOG_HELP == 215 && IDD_DIALOG_LOG == 218 && IDD_DIALOG_TITLEBAR == 195 && IDD_DIALOG_ROLECHOOSE == 150 && IDD_DIALOG_PROINTRO == 271 && IDD_DIALOG_ROLECREATE == 151 && IDD_DIALOG_LOGIN == 129, "");
static_assert(IDD_DIALOG_TASK == 173 && IDD_DIALOG_CONFIRM == 158 && IDD_MAIN_DIALOG == 130, "");
static_assert(CMyShellDlg::CMD_TEACHERREQ == 19 && CMyShellDlg::CMD_STUDENTREQ == 20 && CMyShellDlg::CMD_USEITEMTO == 21 && CMyShellDlg::CMD_ADDALLY == 22 && CMyShellDlg::CMD_FLOWER == 23 && CMyShellDlg::CMD_COMBAT == 24, "");
static_assert(CMyShellDlg::CMD_DATA25 == 0x19 && CMyShellDlg::CMD_DATA27 == 0x1B && CMyShellDlg::CMD_DATA30 == 0x1E && CMyShellDlg::CMD_DATA32 == 0x20 && CMyShellDlg::CMD_DATA34 == 0x22 && CMyShellDlg::CMD_DATA35 == 0x23, "");
static_assert(CMyShellDlg::CMD_FRDMAKE == 4 && CMyShellDlg::CMD_TEMJOIN == 6 && CMyShellDlg::CMD_TEMINVITE == 7 && CMyShellDlg::CMD_FACJOIN == 8 && CMyShellDlg::CMD_FACINVITE == 9 && CMyShellDlg::CMD_TRADE == 14 && CMyShellDlg::CMD_LAY == 15 && CMyShellDlg::CMD_MPCCOURT == 16 && CMyShellDlg::CMD_DELNPC == 17 && CMyShellDlg::CMD_NPCEQUIP == 18, "");
static_assert(_STATUS_NONE == 1000 && _STATUS_ACCOUNT == 1001 && _STATUS_LOGIN == 1003 && _STATUS_REGISTER == 1004 && _STATUS_WAITING == 1008 && _STATUS_NORMAL == 1010 && _STATUS_EXIT == 1100, "");
static_assert(ON_LOGIN_NEW == 3 && ON_ROLECHOOSE_RETURN == 4 && ON_ROLECHOOSE_CHOOSE == 5 && ON_ROLECREATE_RETURN == 6 && ON_TALK_CHAT == 33 && ON_ACTION_INI == 52 && ON_IMPTITEM_ACCEPT == 85 && ON_FUSE_CLOSE == 104 && ON_SETUP_KOSHOW == 105 && ON_FRIENDADD_ACCEPT == 106 && ON_ENCHANT_CLOSE == 107 , "");
static_assert(CMD_FLASHITEM == 1003 && CMD_SETPKMODE == 1025 && CMD_LEVELUP == 1026 && CMD_ACTION_OPENDIALOG == 1090 && CMD_FRIEND_APPLY == 1052 && CMD_ACTION_TEACHAPPLY == 1091 , "");
static_assert(DLG_MAIN == 3 && DLG_QUERY_MISSION == 9 && DLG_NPCBUY == 12 && DLG_MPCGOODS == 13 && DLG_TRADENPC == 15 && DLG_TRADEMPC == 16 && DLG_DEPOT == 17 && DLG_ACT == 20 && DLG_MAGIC == 21 && DLG_IMPROVE == 22 && DLG_NPCFACE == 23 && DLG_EMBED == 24 && DLG_MPCBOOTH == 28 && DLG_NPCBOOTH == 29 && DLG_NPCEQUIP == 36 && DLG_XP == 37 && DLG_BAG == 42 && DLG_FUSE == 43 && DLG_ENCHANT == 44 && DLG_NPCBUY_EMONEY == 45 && DLG_EXERCISE == 46 && DLG_EXECONFIRM == 47 && DLG_ALL == 48 , "");
static_assert(sizeof(DEVMODE) >= 148, "");

static_assert(IDD_MYSHELL_DIALOG == 102 && IDC_STCBG == 1000 && IDR_MAINFRAME == 128 && IDM_ABOUTBOX == 0x10 && IDD_ABOUTBOX == 100, "");
static_assert(IDD_DIALOG_HELP == 215 && IDD_DIALOG_LOG == 218 && IDD_DIALOG_TITLEBAR == 195 && IDD_DIALOG_CONFIRM == 158 && IDD_DIALOG_ROLECREATE == 151, "");
static_assert(CDlgLogin::IDD == 379 && CDlgDecide::IDD == 421 && CDlgCost::IDD == 431 && CDlgDelay::IDD == 406 && CDlgCultivate::IDD == 440 && CDlgConverge::IDD == 442 && CDlgCourtship::IDD == 463, "");
static_assert(sizeof(DEVMODE) >= 0x94, "");
static_assert(std::is_same<decltype(((CMyShellDlg*)0)->m_btIconType), BYTE>::value && std::is_same<decltype(((CMyShellDlg*)0)->m_btStaticID), BYTE>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

struct MyShellDlgProbe
{
    static size_t StcBg() { return offsetof(CMyShellDlg, m_stcBg); }
    static size_t StcBgSize() { return sizeof(((CMyShellDlg*)0)->m_stcBg); }
    static size_t Protected(int i)
    {
        switch (i)
        {
        case 0: return offsetof(CMyShellDlg, m_bProgressHold);
        case 1: return offsetof(CMyShellDlg, m_dwProgressNumber);
        case 2: return offsetof(CMyShellDlg, m_HoldX);
        case 3: return offsetof(CMyShellDlg, m_HoldY);
        case 4: return offsetof(CMyShellDlg, m_bInJustNow);
        case 5: return offsetof(CMyShellDlg, m_dwInTime);
        case 6: return offsetof(CMyShellDlg, m_bUseItem);
        case 7: return offsetof(CMyShellDlg, m_EffectExItem);
        case 8: return offsetof(CMyShellDlg, m_EffectEx17C5B4);
        case 9: return offsetof(CMyShellDlg, m_EffectExItemPos);
        case 10: return offsetof(CMyShellDlg, m_szCursorAni);
        case 11: return offsetof(CMyShellDlg, m_hIcon);
        case 12: return offsetof(CMyShellDlg, m_dwData39A070);
        case 13: return offsetof(CMyShellDlg, m_dwData39A0A8);
        case 14: return offsetof(CMyShellDlg, m_objNewsManager);
        }
        return 0;
    }
    static size_t CursorAniSize() { return sizeof(((CMyShellDlg*)0)->m_szCursorAni); }
};

#define MK_NEXT_MEMBER(m, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue(offsetof(CMyShellDlg, m) == o); o += sizeof(T);
#define MK_NEXT_PROBE(i, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue(MyShellDlgProbe::Protected(i) == o); o += sizeof(T);
#define MK_NEXT_GAP(m, n) Assert::IsTrue(offsetof(CMyShellDlg, m) == o); Assert::IsTrue(sizeof(((CMyShellDlg*)0)->m) == (n)); o += (n);

static_assert(std::is_same<decltype(((CMyShellDlg*)0)->m_btData60), BYTE>::value, "");

TEST_CLASS(MyShellDlgTests)
{
public:
    TEST_METHOD(LayoutIsRight)
    {
        size_t o = sizeof(CDialog);
        MK_NEXT_MEMBER(m_btData60, BYTE);
        MK_NEXT_MEMBER(m_DlgLogin, CDlgLogin);
        MK_NEXT_MEMBER(m_DlgRoleCreate, CDlgRoleCreate);
        MK_NEXT_MEMBER(m_DlgMain, CDlgMain);
        MK_NEXT_MEMBER(m_DlgConfirm, CDlgConfirm);
        MK_NEXT_MEMBER(m_DlgTask, CDlgTask);
        MK_NEXT_MEMBER(m_DlgTitleBar, CDlgTitleBar);
        MK_NEXT_MEMBER(m_pDlgHelp, CDlgHelp*);
        MK_NEXT_MEMBER(m_pDlgMindCompete, CDlgMindCompete*);
        MK_NEXT_MEMBER(m_DlgLog, CDlgLog);
        MK_NEXT_MEMBER(m_DlgDelay, CDlgDelay);
        MK_NEXT_MEMBER(m_DlgDecide, CDlgDecide);
        MK_NEXT_MEMBER(m_DlgTotemPotency, CDlgTotemPotency);
        MK_NEXT_MEMBER(m_DlgCost, CDlgCost);
        MK_NEXT_MEMBER(m_DlgTotemCue, CDlgTotemCue);
        MK_NEXT_MEMBER(m_DlgCultivate, CDlgCultivate);
        MK_NEXT_MEMBER(m_DlgConverge, CDlgConverge);
        MK_NEXT_MEMBER(m_DlgOccupyNotice, CDlgOccupyNotice);
        MK_NEXT_MEMBER(m_DlgCastleMapEnter, CDlgCastleMapEnter);
        MK_NEXT_MEMBER(m_DlgDifferentPlace, CDlgDifferentPlace);
        MK_NEXT_MEMBER(m_DlgGmAppeal, CDlgGmAppeal);
        MK_NEXT_MEMBER(m_DlgCastleMapBuy, CDlgCastleMapBuy);
        MK_NEXT_MEMBER(m_DlgCourtship, CDlgCourtship);
        MK_NEXT_MEMBER(m_DlgShopAmount, CDlgShopAmount);
        MK_NEXT_MEMBER(m_DlgFamilyWarPrompt, CDlgFamilyWarPrompt);
        MK_NEXT_MEMBER(m_DlgPwdCardActivate, CDlgPwdCardActivate);
        MK_NEXT_MEMBER(m_DlgCodeEnter, CDlgCodeEnter);
        MK_NEXT_MEMBER(m_DlgExitConfirm, CDlgExitConfirm);
        MK_NEXT_MEMBER(m_DlgBoothAdvertise, CDlgBoothAdvertise);
        MK_NEXT_MEMBER(m_DlgEudemonName, CDlgEudemonName);
        MK_NEXT_MEMBER(m_DlgRoleResume, CDlgRoleResume);
        MK_NEXT_MEMBER(m_DlgRoleResumeErr, CDlgRoleResumeErr);
        MK_NEXT_MEMBER(m_bLogin, BOOL);
        MK_NEXT_MEMBER(m_bWait, BOOL);
        MK_NEXT_MEMBER(m_bRoleCreate, BOOL);
        MK_NEXT_MEMBER(m_bMsgDlg, BOOL);
        MK_NEXT_MEMBER(m_MsgDlgPnt, CPoint);
        MK_NEXT_MEMBER(m_StaticPoint, CPoint[32]);
        MK_NEXT_MEMBER(m_dwData17BA38, DWORD);
        MK_NEXT_MEMBER(m_dwData17BA3C, DWORD);
        MK_NEXT_MEMBER(m_uMsgDlgType, UINT);
        MK_NEXT_MEMBER(m_dwMsgDlgOwner, DWORD);
        MK_NEXT_MEMBER(m_btStaticID, BYTE);
        MK_NEXT_MEMBER(m_bIconFix, BOOL);
        MK_NEXT_MEMBER(m_dwData395E24, DWORD);
        MK_NEXT_MEMBER(m_InitDlgRect, CRect);
        MK_NEXT_MEMBER(m_bDlgMove, BOOL);
        MK_NEXT_MEMBER(m_MsgDlgOwnerPnt, CPoint);
        MK_NEXT_MEMBER(m_nScreenMode, int);
        MK_NEXT_MEMBER(m_OldDeviceMode, DEVMODE);
        MK_NEXT_MEMBER(m_IconMousePnt, CPoint);
        MK_NEXT_MEMBER(m_IconShowPnt, CPoint);
        MK_NEXT_MEMBER(m_IconTypeID, OBJID);
        MK_NEXT_MEMBER(m_IconRealID, OBJID);
        MK_NEXT_MEMBER(m_IconIndex, DWORD);
        MK_NEXT_MEMBER(m_PickUpDlgID, UINT);
        MK_NEXT_MEMBER(m_btIconType, BYTE);
        MK_NEXT_MEMBER(m_MagicID, OBJID);
        MK_NEXT_MEMBER(m_DisMagicID, OBJID);
        MK_NEXT_MEMBER(m_XpID, OBJID);
        MK_NEXT_MEMBER(m_uCurSkill, UINT);
        MK_NEXT_MEMBER(m_strOwnerIni, char[128]);
        MK_NEXT_MEMBER(m_dwScale, DWORD);
        MK_NEXT_MEMBER(m_bAutoMagicAtk, BOOL);
        MK_NEXT_MEMBER(m_AutoMagicID, OBJID);
        MK_NEXT_MEMBER(m_AutoTargetID, OBJID);
        MK_NEXT_MEMBER(m_nFacWordValue, int);
        MK_NEXT_MEMBER(m_nImptIndex, int);
        MK_NEXT_MEMBER(m_nDropIndex, int);
        MK_NEXT_MEMBER(m_DropPnt, CPoint);
        MK_NEXT_MEMBER(m_dwData17BBE0, DWORD);
        MK_NEXT_MEMBER(m_dwData17BBE4, DWORD);
        MK_NEXT_MEMBER(m_dwData17BBE8, DWORD);
        MK_NEXT_MEMBER(m_bData17BBEC, BOOL);
        MK_NEXT_MEMBER(m_bExpShow, BOOL);
        MK_NEXT_MEMBER(m_bExit, BOOL);
        MK_NEXT_MEMBER(m_bLbuttonDown, BOOL);
        MK_NEXT_MEMBER(m_bLbuttonHold, BOOL);
        MK_NEXT_MEMBER(m_bRbuttonDown, BOOL);
        MK_NEXT_MEMBER(m_bRbuttonHold, BOOL);
        MK_NEXT_MEMBER(m_dwLastBtnDTime, DWORD);
        MK_NEXT_MEMBER(m_bInitSuc, BOOL);
        MK_NEXT_MEMBER(m_bSysMsg, BOOL);
        MK_NEXT_MEMBER(m_bHeadClosed, BOOL);
        MK_NEXT_MEMBER(m_dwData17BC18, DWORD);
        MK_NEXT_MEMBER(m_dwData17BC1C, DWORD);
        MK_NEXT_MEMBER(m_objSimpleRole, C3DSimpleRole);
        MK_NEXT_MEMBER(m_dwData39607C, DWORD);
        MK_NEXT_MEMBER(m_dwData396080, DWORD);
        MK_NEXT_MEMBER(m_dwData17BCA8, DWORD);
        MK_NEXT_MEMBER(m_dwData17BCAC, DWORD);
        MK_NEXT_MEMBER(m_dwGameLoop, DWORD);
        MK_NEXT_MEMBER(m_uCmd, UINT);
        MK_NEXT_MEMBER(m_hCursorPoint, HCURSOR);
        MK_NEXT_MEMBER(m_hCursorPointDown, HCURSOR);
        MK_NEXT_MEMBER(m_strData39609C, std::string);
        MK_NEXT_MEMBER(m_strData3960AC, std::string);
        MK_NEXT_MEMBER(m_strData3960BC, std::string);
        MK_NEXT_MEMBER(m_strData3960CC, std::string);
        MK_NEXT_MEMBER(m_strData3960DC, std::string);
        MK_NEXT_MEMBER(m_strData3960EC, std::string);
        MK_NEXT_MEMBER(m_strData3960FC, std::string);
        MK_NEXT_MEMBER(m_strData39610C, std::string);
        MK_NEXT_MEMBER(m_strData39611C, std::string);
        MK_NEXT_MEMBER(m_strData39612C, std::string);
        MK_NEXT_MEMBER(m_strData39613C, std::string);
        MK_NEXT_MEMBER(m_strData39614C, std::string);
        MK_NEXT_MEMBER(m_strData39615C, std::string);
        MK_NEXT_MEMBER(m_strData39616C, std::string);
        MK_NEXT_MEMBER(m_strData39617C, std::string);
        MK_NEXT_MEMBER(m_strData39618C, std::string);
        MK_NEXT_MEMBER(m_strData39619C, std::string);
        MK_NEXT_MEMBER(m_strData3961AC, std::string);
        MK_NEXT_MEMBER(m_strData3961BC, std::string);
        MK_NEXT_MEMBER(m_strData3961CC, std::string);
        MK_NEXT_MEMBER(m_strData3961DC, std::string);
        MK_NEXT_MEMBER(m_strData3961EC, std::string);
        MK_NEXT_MEMBER(m_nData17BD04, int);
        MK_NEXT_MEMBER(m_nData17BD08, int);
        MK_NEXT_MEMBER(m_dwData396204, DWORD);
        MK_NEXT_MEMBER(m_dwData396208, DWORD);
        MK_NEXT_MEMBER(m_dwData39620C, DWORD);
        MK_NEXT_MEMBER(m_dwData396210, DWORD);
        MK_NEXT_MEMBER(m_dwData396214, DWORD);
        MK_NEXT_MEMBER(m_dwData396218, DWORD);
        MK_NEXT_MEMBER(m_BtnData39621C, CMyButton);
        MK_NEXT_MEMBER(m_BtnData3964C0, CMyButton);
        MK_NEXT_MEMBER(m_BtnData396764, CMyButton);
        MK_NEXT_MEMBER(m_BtnData396A08, CMyButton);
        MK_NEXT_MEMBER(m_BtnData396CAC, CMyButton);
        MK_NEXT_MEMBER(m_BtnData396F50, CMyButton);
        MK_NEXT_MEMBER(m_BtnData3971F4, CMyButton);
        MK_NEXT_MEMBER(m_BtnData397498, CMyButton);
        MK_NEXT_MEMBER(m_BtnData39773C, CMyButton);
        MK_NEXT_MEMBER(m_ImgData3979E0, CMyImage);
        MK_NEXT_MEMBER(m_ImgData397B7C, CMyImage);
        MK_NEXT_MEMBER(m_StcData397D18, CMyStatic);
        MK_NEXT_MEMBER(m_StcData397E68, CMyStatic);
        MK_NEXT_MEMBER(m_BtnData397FB8, CMyButton);
        MK_NEXT_MEMBER(m_PrgData39825C, CMyProgress);
        MK_NEXT_MEMBER(m_PrgData398328, CMyProgress);
        MK_NEXT_MEMBER(m_BtnData3983F4, CMyButton);
        MK_NEXT_MEMBER(m_BtnData398698, CMyButton);
        MK_NEXT_MEMBER(m_BtnData39893C, CMyButton);
        MK_NEXT_MEMBER(m_BtnData398BE0, CMyButton);
        MK_NEXT_MEMBER(m_BtnData398E84, CMyButton);
        MK_NEXT_MEMBER(m_BtnData399128, CMyButton);
        MK_NEXT_MEMBER(m_ImgData3993CC, CMyImage);
        MK_NEXT_MEMBER(m_BtnData399568, CMyButton);
        MK_NEXT_MEMBER(m_BtnCapitulate, CMyButton);
        MK_NEXT_MEMBER(m_BtnDropGoods, CMyButton);
        MK_NEXT_MEMBER(m_BtnMainCombat, CMyButton);
        o = RoundUp(o, __alignof(CTestStatic));
        Assert::IsTrue(MyShellDlgProbe::StcBg() == o);
        o += MyShellDlgProbe::StcBgSize();
        MK_NEXT_MEMBER(m_dwData39A038, DWORD);
        MK_NEXT_MEMBER(m_dwDayOffset, DWORD);
        MK_NEXT_MEMBER(m_dwData3C4324, DWORD);
        MK_NEXT_MEMBER(m_btDayNotice, BYTE[3]);
        MK_NEXT_MEMBER(m_i64DayTime, __int64);
        MK_NEXT_MEMBER(m_btDayColor, BYTE);
        MK_NEXT_MEMBER(m_dwDayColor, DWORD);
        MK_NEXT_MEMBER(m_nDayMode, int);
        MK_NEXT_MEMBER(m_MusicVolume, int);
        MK_NEXT_MEMBER(m_SoundVolume, int);
        MK_NEXT_MEMBER(m_bPopWindows, BOOL);
        MK_NEXT_MEMBER(m_setData17C574, std::vector<CMyShellDlg::SHELL_EFFECT_INFO*>);
        MK_NEXT_PROBE(0, bool);
        MK_NEXT_PROBE(1, INT);
        MK_NEXT_PROBE(2, INT);
        MK_NEXT_PROBE(3, INT);
        MK_NEXT_PROBE(4, bool);
        MK_NEXT_PROBE(5, DWORD);
        MK_NEXT_PROBE(12, DWORD);
        MK_NEXT_PROBE(6, BOOL);
        MK_NEXT_PROBE(7, CRoleEffect);
        MK_NEXT_PROBE(9, CMyPos);
        MK_NEXT_PROBE(8, CRoleEffect);
        MK_NEXT_PROBE(13, DWORD);
        MK_NEXT_PROBE(14, CNewsManager);
        MK_NEXT_PROBE(10, char[64]);
        MK_NEXT_PROBE(11, HICON);
        Assert::IsTrue(MyShellDlgProbe::CursorAniSize() == 64);
        MK_NEXT_MEMBER(m_pGameFont, CFont*);
        Assert::IsTrue(sizeof(CMyShellDlg) == RoundUp(o, __alignof(CMyShellDlg)));
    }

    TEST_METHOD(TheDialogsSitWhereTheCtorConstructsThem)
    {
        Assert::IsTrue(offsetof(CMyShellDlg, m_btData60) == sizeof(CDialog));
        Assert::IsTrue(offsetof(CMyShellDlg, m_DlgLogin) == RoundUp(sizeof(CDialog) + 1, __alignof(CDlgLogin)));
        Assert::IsTrue(offsetof(CMyShellDlg, m_bLogin) > offsetof(CMyShellDlg, m_DlgEudemonName));
        Assert::IsTrue(MyShellDlgProbe::Protected(11) + sizeof(HICON) <= offsetof(CMyShellDlg, m_pGameFont));
    }

    TEST_METHOD(ADayColourGoesFromOneToTheOther)
    {
        Assert::AreEqual((unsigned)0xFF102030, (unsigned)MixDayColor(0x00102030, 0x00FFFFFF, 0));
        Assert::AreEqual((unsigned)0xFF851500, (unsigned)MixDayColor(0x00640A00, 0x00C82D00, 30000));
        Assert::AreEqual((unsigned)0xFF, (unsigned)(MixDayColor(0x00FFFFFF, 0x00FFFFFF, 30000) >> 24));
    }

    TEST_METHOD(TheDaysColourFollowsTheSun)
    {
        const __int64 r = 1000000, s = 5000000;
        const DWORD n = 0x000000, w = 0x646464, d = 0xC8C8C8, f = 0x323232;
        BOOL b;
        Assert::AreEqual((unsigned)0xFF000000, (unsigned)GetDayColor(r - 1, r, s, n, w, d, f, b));          Assert::IsTrue(b != 0);
        Assert::AreEqual((unsigned)0xFF000000, (unsigned)GetDayColor(r, r, s, n, w, d, f, b));              Assert::IsTrue(b == 0);
        Assert::AreEqual((unsigned)0xFF646464, (unsigned)GetDayColor(r + 90000, r, s, n, w, d, f, b));      Assert::IsTrue(b == 0);
        Assert::AreEqual((unsigned)0xFFC8C8C8, (unsigned)GetDayColor(r + 180000, r, s, n, w, d, f, b));     Assert::IsTrue(b != 0);
        Assert::AreEqual((unsigned)0xFFC8C8C8, (unsigned)GetDayColor(s - 1, r, s, n, w, d, f, b));          Assert::IsTrue(b != 0);
        Assert::AreEqual((unsigned)0xFFC8C8C8, (unsigned)GetDayColor(s, r, s, n, w, d, f, b));              Assert::IsTrue(b == 0);
        Assert::AreEqual((unsigned)0xFF323232, (unsigned)GetDayColor(s + 90000, r, s, n, w, d, f, b));      Assert::IsTrue(b == 0);
        Assert::AreEqual((unsigned)0xFF000000, (unsigned)GetDayColor(s + 180000, r, s, n, w, d, f, b));     Assert::IsTrue(b != 0);
    }

    TEST_METHOD(ASeizedItemsLinesFollowItsListAndItsDays)
    {
        int t[3]; DWORD c[3];
        Assert::AreEqual(3, SeizedLineTexts(2, 7, 0, 0, FALSE, t, c));
        Assert::IsTrue(t[0] == 190038 && t[1] == 190036 && t[2] == 190039 && c[0] == 0xff0000 && c[1] == 0xffffff && c[2] == 0xffff00);
        Assert::AreEqual(2, SeizedLineTexts(4, 8, 0, 0, FALSE, t, c));
        Assert::IsTrue(t[0] == 190033 && t[1] == 190040);
        Assert::AreEqual(3, SeizedLineTexts(2, 8, 1, 0, FALSE, t, c));
        Assert::IsTrue(t[0] == 190033 && t[1] == 190034 && t[2] == 190041);
        Assert::AreEqual(0, SeizedLineTexts(2, 8, 1, 1, FALSE, t, c));
        Assert::AreEqual(3, SeizedLineTexts(1, 0, 0, 0, TRUE, t, c));
        Assert::IsTrue(t[0] == 190038 && t[1] == 190042 && t[2] == 190046);
        Assert::AreEqual(2, SeizedLineTexts(3, 8, 1, 0, FALSE, t, c));
        Assert::IsTrue(t[0] == 190042 && t[1] == 190043 && c[0] == 0xffff00);
        Assert::AreEqual(0, SeizedLineTexts(3, 8, 0, 0, FALSE, t, c));
        Assert::AreEqual(0, SeizedLineTexts(5, 0, 0, 0, FALSE, t, c));
    }
};
