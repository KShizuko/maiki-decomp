#include "CppUnitTest.h"
#include <cstddef>
#include "3DTextEffect.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(C3DTextEffect) == 0x4C, "");
static_assert(offsetof(C3DTextEffect, m_szText) == 0x4 && offsetof(C3DTextEffect, m_nScreenX) == 0x24 && offsetof(C3DTextEffect, m_dwColor) == 0x2C, "");
static_assert(offsetof(C3DTextEffect, m_fScaleX) == 0x30 && offsetof(C3DTextEffect, m_nRotateX) == 0x38 && offsetof(C3DTextEffect, m_nSpace) == 0x44 && offsetof(C3DTextEffect, m_pEffect) == 0x48, "");
