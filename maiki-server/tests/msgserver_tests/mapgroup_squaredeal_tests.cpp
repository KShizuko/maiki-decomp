#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <type_traits>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "SquareDeal.h"
#include "User.h"
#include "Item.h"
#include "ItemData.h"
#include "Eudemon.h"
#include "MsgUserAttrib.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(ITEMPOSITION_PACK_BEGIN == 50 && ITEMPOSITION_PACK_END == 55, "");
static_assert(CELLS_PER_VIEW == 18, "");
static_assert(_MAX_MONEYLIMIT == 4000000000u, "");
static_assert(_USERATTRIB_EMONEY == 46, "");
static_assert(EUDEMONDATA_ORI_OWNER_NAME == 2 && EUDEMONDATA_FIDELITY == 23, "");
static_assert(EUDEMON_DEC_FIDELITY_WHEN_DEAL == 1000, "");
static_assert(ITEMDATA_TYPE == 1 && ITEMDATA_NAME == 101 && ITEMDATA_MAGIC3 == 12, "");
static_assert(ITEMDATA_REQ_LEVEL == 104, "");
static_assert(ITEMTYPE_equipment == 21 && ITEMTYPE_weapon == 1, "");
static_assert(EUD_RELATIONSHIP == 104, "");
static_assert(SYNCHRO_TRUE == 1 && SYNCHRO_FALSE == 0 && UPDATE_TRUE == 1 && UPDATE_FALSE == 0, "");

namespace
{
	class CSquareDealProbe : public CSquareDeal
	{
	public:
		typedef bool	(CSquareDeal::*CHECK_PACK)(CUser*, CUser*, const vector<OBJID>&);
		typedef bool	(CSquareDeal::*CHECK_PLUNDER)(bool*);
		typedef void	(CSquareDeal::*SET_PLUNDER)();
		typedef BOOL	(CSquareDeal::*TRADE_OK)();
		static_assert(std::is_same<decltype(&CSquareDealProbe::CheckPackSpare), CHECK_PACK>::value, "");
		static_assert(std::is_same<decltype(&CSquareDealProbe::CheckPlunder), CHECK_PLUNDER>::value, "");
		static_assert(std::is_same<decltype(&CSquareDealProbe::SetPlunderItems), SET_PLUNDER>::value, "");
		static_assert(std::is_same<decltype(&CSquareDealProbe::TradeOK), TRADE_OK>::value, "");
		static size_t	WarnSize()		{ return sizeof(((CSquareDealProbe*)0)->m_nPlunderWarn); }
	};
}

TEST_CLASS(SquareDealTests)
{
public:
	TEST_METHOD(PlunderWarningCounterIsAnInt)
	{
		Assert::AreEqual((size_t)4, CSquareDealProbe::WarnSize());
	}
};
