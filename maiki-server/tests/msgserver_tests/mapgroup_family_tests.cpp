#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <map>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "Family.h"
#include "FamilyAttr.h"
#include "FamilyMgr.h"
#undef	private
#undef	protected

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(MK_FAMILY_MEMBER) == 0x18 && offsetof(MK_FAMILY_MEMBER, idPlayer) == 0x00 && offsetof(MK_FAMILY_MEMBER, szName) == 0x04
		&& offsetof(MK_FAMILY_MEMBER, nRank) == 0x14, "");
static_assert(sizeof(MK_FAMILY_INFO) == 0x50 && offsetof(MK_FAMILY_INFO, szName) == 0x04 && offsetof(MK_FAMILY_INFO, nRank) == 0x14
		&& offsetof(MK_FAMILY_INFO, idLeader) == 0x18 && offsetof(MK_FAMILY_INFO, szLeader) == 0x1C && offsetof(MK_FAMILY_INFO, nRepute) == 0x2C, "");
static_assert(offsetof(MK_FAMILY_INFO, i64Money) == 0x30 && offsetof(MK_FAMILY_INFO, nAmount) == 0x38 && offsetof(MK_FAMILY_INFO, dwCreateDate) == 0x3C
		&& offsetof(MK_FAMILY_INFO, szCreator) == 0x40, "");
static_assert(offsetof(CFamily, m_pData) == 0x08 && offsetof(CFamily, m_mapMember) == 0x0C, "");
static_assert(offsetof(CFamilyAttr, m_idProcess) == 0x04 && offsetof(CFamilyAttr, m_pData) == 0x08 && offsetof(CFamilyAttr, m_pUser) == 0x0C
		&& offsetof(CFamilyAttr, m_pFamily) == 0x18 && sizeof(CFamilyAttr) == 0x24, "");
static_assert(offsetof(CFamilyMgr, m_mapLeaveTimes) == 0x04, "");
static_assert(FAMILYDATA_family_name == 1 && FAMILYDATA_RANK == 2 && FAMILYDATA_LEADER_NAME == 3 && FAMILYDATA_LEADER_ID == 4 && FAMILYDATA_ANNOUNCE == 5
		&& FAMILYDATA_MONEY == 6 && FAMILYDATA_REPUTE == 7 && FAMILYDATA_amount == 8 && FAMILYDATA_CREATE_DATE == 0x13 && FAMILYDATA_CREATE_NAME == 0x14
		&& FAMILYDATA_DEL_FLAG == 0x15 && FAMILYDATA_STAR_TOWER == 0x16 && FAMILYDATA_CHALLENGE_MAP == 0x17 && FAMILYDATA_FAMILY_MAP == 0x18, "");
static_assert(FAMILYATTRDATA_MIN == -1 && FAMILYATTRDATA_family_id == 1 && FAMILYATTRDATA_rank == 2 && FAMILYATTRDATA_proffer == 3
		&& FAMILYATTRDATA_join_date == 4 && FAMILYATTRDATA_auto_exercise == 5 && FAMILYATTRDATA_MAX == 7, "");
static_assert(FAMILY_MBRANK_LEADER == 100 && FAMILY_MBRANK_MATE == 50 && FAMILY_MBRANK_MEMBER == 10 && FAMILY_MEMBER_LOAD == 12, "");
static_assert(FAMILY_MONEY_MAX == 9000000000000000000ULL, "");
