#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#include "AllMsg.h"
#include "MapGroup.h"
#include "User.h"
#include "Eudemon.h"
#include "TalentSub.h"
#include "TalentTypeSet.h"
#include "MsgDataArray.h"

struct CTalentSubProbe : public CTalentSub { static void Check() {
  static_assert(offsetof(CTalentSubProbe, m_pUser) == 0x04, "");
  static_assert(offsetof(CTalentSubProbe, m_pEudemon) == 0x08, "");
  static_assert(offsetof(CTalentSubProbe, m_idProcess) == 0x0C, "");
  static_assert(offsetof(CTalentSubProbe, m_pData) == 0x10, "");
  static_assert(offsetof(CTalentSubProbe, m_idTalent) == 0x14, "");
  static_assert(offsetof(CTalentSubProbe, m_tIntone) == 0x18, "");
  static_assert(offsetof(CTalentSubProbe, m_tApply) == 0x20, "");
  static_assert(offsetof(CTalentSubProbe, m_tDelay) == 0x28, "");
  static_assert(offsetof(CTalentSubProbe, m_nState) == 0x30, "");
  static_assert(offsetof(CTalentSubProbe, m_dwData1) == 0x34, "");
  static_assert(offsetof(CTalentSubProbe, m_dwData3) == 0x3C, ""); } };
static_assert(sizeof(CTalentSub) == 0x40, "");
static_assert(sizeof(CTimeOutMS) == 8, "");
static_assert(_DATAARRAY_EUDEMON_TALENT == 0xE3, "");
static_assert(TALENTSUB_RATE_BASE == 1000, "");
static_assert(TALENTSUB_PICK_DISTANCE == 6, "");
static_assert(TALENTSUB_SORT_TELEPORT == 1 && TALENTSUB_SORT_JUMP == 2 && TALENTSUB_SORT_RETURNCITY == 3 && TALENTSUB_SORT_IDENTITEM == 4
    && TALENTSUB_SORT_REPAIRITEM == 5, "");
static_assert(TALENTSUB_SORT_PICKMAPITEM == 200 && TALENTSUB_SORT_MAGICFIELD_FIRST == 201 && TALENTSUB_SORT_MAGICFIELD_LAST == 205, "");
static_assert(TALENTSUB_STATE_INTONE == 1 && TALENTSUB_STATE_APPLY == 2 && TALENTSUB_STATE_DELAY == 3, "");
static_assert(TALENTTYPEDATA_SORT == 1 && TALENTTYPEDATA_POWER == 0x0A && TALENTTYPEDATA_INTONE_SPEED == 0x0B && TALENTTYPEDATA_PERCENT == 0x0C
    && TALENTTYPEDATA_ACTIVE_TIMES == 0x18 && TALENTTYPEDATA_DELAY_MS == 0x22 && TALENTTYPEDATA_APPLY_MS == 0x26 && TALENTTYPEDATA_COST == 0x2E
    && TALENTTYPEDATA_DATA1 == 0x2F && TALENTTYPEDATA_DATA2 == 0x30, "");

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
TEST_CLASS(TalentSubLayoutTests)
{
public:
	TEST_METHOD(LayoutIsAsserted)	{ CTalentSubProbe::Check(); }
};
