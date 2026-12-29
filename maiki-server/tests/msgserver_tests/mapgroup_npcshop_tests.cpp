#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"
#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif

#include "MapGroup.h"
#include "NpcShop.h"

#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifdef	NDEBUG
static_assert(sizeof(CNpcShop) == 0x10, "");
static_assert(offsetof(CNpcShop, m_setGoods) == 0x04 && offsetof(CNpcShop, m_pOwner) == 0x08
		&& offsetof(CNpcShop, m_idProcess) == 0x0C, "");
#endif

TEST_CLASS(NpcShopTests)
{
public:
	TEST_METHOD(NpcShopIsOneTablePointerAndThreeFields)
	{
		Assert::AreEqual((size_t)0x10, sizeof(CNpcShop));
	}
};
