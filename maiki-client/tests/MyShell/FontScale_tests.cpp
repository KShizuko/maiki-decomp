#include "stdafx.h"
#include "MyShell.h"
#include "FontScale.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_polymorphic<CFontScale>::value, "");
static_assert(offsetof(CFontScale, m_FontCell) == 0x04, "");
static_assert(offsetof(CFontScale, m_bScale) == 0x3C, "");
static_assert(offsetof(CFontScale, m_nUnused) == 0x40, "");
static_assert(offsetof(CFontScale, m_fScaleX) == 0x44, "");
static_assert(offsetof(CFontScale, m_fScaleY) == 0x48, "");
static_assert(offsetof(CFontScale, m_pIni) == 0x4C, "");
static_assert(offsetof(CFontScale, m_mapWndID) == 0x50, "");
static_assert(offsetof(CFontScale, m_setLink) == 0x50 + sizeof(std::map<HWND, int>), "");
static_assert(offsetof(CFontScale, m_setLinkText) == offsetof(CFontScale, m_setLink) + sizeof(std::vector<const char*>), "");
static_assert(offsetof(CFontScale, m_hFocusWnd) == offsetof(CFontScale, m_setLinkText) + sizeof(std::deque<std::string>), "");
static_assert(offsetof(CFontScale, m_bEnableFocus) == offsetof(CFontScale, m_hFocusWnd) + 4, "");
static_assert(offsetof(CFontScale, m_bAutoWrite) == offsetof(CFontScale, m_hFocusWnd) + 8, "");
static_assert(offsetof(CFontScale, m_bWriteTitle) == offsetof(CFontScale, m_hFocusWnd) + 0x0C, "");
static_assert(offsetof(CFontScale, m_bForceCreateWnd) == offsetof(CFontScale, m_hFocusWnd) + 0x10, "");
static_assert(offsetof(CFontScale, m_hTitleWnd) == offsetof(CFontScale, m_hFocusWnd) + 0x14, "");
static_assert(offsetof(CFontScale, m_bDisplayTitle) == offsetof(CFontScale, m_hFocusWnd) + 0x18, "");
static_assert(offsetof(CFontScale, m_strDisplayTitle) == offsetof(CFontScale, m_hFocusWnd) + 0x1C, "");
static_assert(sizeof(CFontScale) == offsetof(CFontScale, m_strDisplayTitle) + sizeof(std::string), "");
static_assert(std::is_same<decltype(&CFontScale::Adjust), BOOL (CFontScale::*)(CWnd*, int)>::value, "");
static_assert(std::is_same<decltype(&CFontScale::GetString), const char* (CFontScale::*)(CWnd*, int, const char*)>::value, "");
static_assert(std::is_same<decltype(&CFontScale::GetLink), const char* (CFontScale::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CFontScale::WriteAni), void (CFontScale::*)(CWnd*, int, const char*)>::value, "");
static_assert(std::is_same<decltype(&CFontScale::WritePos), void (CFontScale::*)(CWnd*, int, int, int, int, int)>::value, "");
static_assert(std::is_same<decltype(&CFontScale::FindWnd), CWnd* (CFontScale::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CFontScale::Reload), void (CFontScale::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CFontScale::GetFocusWnd), HWND (CFontScale::*)(int*, int*)>::value, "");
static_assert(std::is_same<decltype(&CFontScale::BitmapToRegion), HRGN (CFontScale::*)(HBITMAP, int, int, COLORREF)>::value, "");
