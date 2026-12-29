#include "CppUnitTest.h"
#include <type_traits>
#include "BaseFunc.h"
#include "ND_Bitmap.h"
#include "AniEffect.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(CAniEffect) == 0x64, "");
static_assert(std::has_virtual_destructor<CAniEffect>::value, "");
static_assert(_LOOPTIME_MAX == 99999999, "");
