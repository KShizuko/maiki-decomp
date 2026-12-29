#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterBook.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgMonsterBook>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterBook::Show), BOOL (CDlgMonsterBook::*)()>::value, "");
static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef CMyImage*	MkImgRow[4];
typedef CMyStatic*	MkStaRow[4];

struct DlgMonsterBookProbe
{
    static_assert(CDlgMonsterBook::IDD == 2328, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterBook, m_nPage), int)
        MK_NEXT(offsetof(CDlgMonsterBook, m_nPageAmount), int)
        MK_NEXT(offsetof(CDlgMonsterBook, m_nKind), int)
        MK_NEXT(offsetof(CDlgMonsterBook, m_setData6C), std::string)
        MK_NEXT(offsetof(CDlgMonsterBook, m_pImgIcon), MkImgRow)
        MK_NEXT(offsetof(CDlgMonsterBook, m_pStaName), MkStaRow)
        MK_NEXT(offsetof(CDlgMonsterBook, m_pStaSubject), MkStaRow)
        MK_NEXT(offsetof(CDlgMonsterBook, m_pStaCount), MkStaRow)
        MK_NEXT(offsetof(CDlgMonsterBook, m_pImgBack), MkImgRow)
        MK_NEXT(offsetof(CDlgMonsterBook, m_ChkEncyclopedia), CMyCheck)
        MK_NEXT(offsetof(CDlgMonsterBook, m_ChkEudBook), CMyCheck)
        MK_NEXT(offsetof(CDlgMonsterBook, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterBook, m_BtnShell), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterBook, m_BtnPrev), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterBook, m_BtnLeft), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterBook, m_ImgIcon4), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterBook, m_ImgIcon3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterBook, m_ImgIcon2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterBook, m_ImgIcon1), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterBook, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterBook, m_BtnOre), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterBook, m_BtnNext), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterBook, m_BtnRight), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterBook, m_StaSubject4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterBook, m_StaSubject3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterBook, m_StaSubject2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterBook, m_StaSubject1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterBook, m_StaName4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterBook, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterBook, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterBook, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterBook, m_BtnHerb), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterBook, m_StaCount4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterBook, m_StaCount3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterBook, m_StaCount2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterBook, m_StaCount1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterBook, m_BtnFish), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterBook, m_BtnButterfly), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterBook, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterBook, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterBook, m_ImgBack4), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterBook, m_ImgBack3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterBook, m_ImgBack2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterBook, m_ImgBack1), CMyImage)
    }
};

TEST_CLASS(ClientDlgMonsterBookHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterBookProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterBook) == RoundUp(o, __alignof(CDlgMonsterBook)));
        Assert::IsTrue(offsetof(CDlgMonsterBook, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterBook, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
