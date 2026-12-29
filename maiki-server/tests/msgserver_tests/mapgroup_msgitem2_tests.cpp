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
#include "AllMsg.h"
#include "MsgItem.h"
#include "MsgMapItem.h"
#include "Package.h"
#include "MsgPackage.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

static_assert(sizeof(void*) == 4, "");
static_assert(_MSG_ITEM == 1009 && _MSG_MAPITEM == 1101 && _MSG_PACKAGE == 1102, "");
static_assert(ITEMACT_EUDEMON_UNDERSTAND == 43 && ITEMACT_EUDEMON_DISMOUNT == 111 && ITEMACT_GHOSTEXCHGEXP_BUYGHOSTGEM == 112
	&& ITEMACT_GHOSTEXCHGEXP_UPLEV == 113 && ITEMACT_BOOTH_DEL_REMOTE == 117 && ITEMACT_QUERYMONEY == 122 && ITEMACT_QUERYEMONEY == 123, "");
static_assert(ITEMACT_QUERYMONEYSAVED == 9 && ITEMACT_SPENDMONEY == 13 && ITEMACT_CALL_EUDEMON == 31 && ITEMACT_DETACH_EUDEMON == 36, "");
static_assert(MSGMAPITEM_PICK == 3 && MSGMAPITEM_TRAP_CREATE == 13, "");
static_assert(MSGPACKAGE_TYPE_STORAGE == 10 && MSGPACKAGE_TYPE_AUCTION_STORAGE == 60 && MSGPACKAGE_TYPE_USERLOSTITEM == 130 && PACKAGE_LIMIT == 50, "");

#ifdef	NDEBUG
static_assert(sizeof(CMsgItem::MSG_Info) == 0x10 && offsetof(CMsgItem::MSG_Info, id) == 0 && offsetof(CMsgItem::MSG_Info, dwData) == 4
	&& offsetof(CMsgItem::MSG_Info, usAction) == 8 && offsetof(CMsgItem::MSG_Info, idTarget) == 0x0C
	&& offsetof(CMsgItem::MSG_Info, usTargetLow) == 0x0C && offsetof(CMsgItem::MSG_Info, ucTarget2) == 0x0E && offsetof(CMsgItem::MSG_Info, ucTarget3) == 0x0F, "");
static_assert(offsetof(CMsgItem::MSG_Info, usPosY) == 4 && offsetof(CMsgItem::MSG_Info, usPosX) == 6, "");
static_assert(sizeof(CMsgItem) == 0x420, "");
static_assert(sizeof(CMsgMapItem::MSG_Info) == 0x14 && offsetof(CMsgMapItem::MSG_Info, idType) == 4 && offsetof(CMsgMapItem::MSG_Info, usLook) == 4
	&& offsetof(CMsgMapItem::MSG_Info, nPosX) == 8 && offsetof(CMsgMapItem::MSG_Info, nPosY) == 0x0A && offsetof(CMsgMapItem::MSG_Info, nAction) == 0x0C
	&& offsetof(CMsgMapItem::MSG_Info, usData) == 0x0E && offsetof(CMsgMapItem::MSG_Info, ucFlag) == 0x0E && offsetof(CMsgMapItem::MSG_Info, usSort) == 0x10 && offsetof(CMsgMapItem::MSG_Info, szBuf) == 0x10, "");
static_assert(offsetof(CMsgMapItem, m_StrPacker) == 0x420, "");
static_assert(sizeof(MsgPackageItemInfo) == 0x50 && offsetof(MsgPackageItemInfo, nData) == 0x14 && offsetof(MsgPackageItemInfo, dwLocked) == 0x18 && offsetof(MsgPackageItemInfo, dwWarGhostExp) == 0x1C
	&& offsetof(MsgPackageItemInfo, dwAvailableTime) == 0x24 && offsetof(MsgPackageItemInfo, ucEudemonAttack1) == 0x28 && offsetof(MsgPackageItemInfo, ucSpecialEffect) == 0x2C && offsetof(MsgPackageItemInfo, ucStatus) == 0x2D
	&& offsetof(MsgPackageItemInfo, szForgeName) == 0x2E && offsetof(MsgPackageItemInfo, szName) == 0x3E, "");
static_assert(sizeof(CMsgPackage::MSG_Info) == 0x5C && offsetof(CMsgPackage::MSG_Info, ucAction) == 4 && offsetof(CMsgPackage::MSG_Info, ucType) == 5
	&& offsetof(CMsgPackage::MSG_Info, usSize) == 8 && offsetof(CMsgPackage::MSG_Info, idItem) == 8 && offsetof(CMsgPackage::MSG_Info, setItemInfo) == 0x0C, "");
#endif

static_assert(sizeof(static_cast<BOOL (CMsgItem::*)(OBJID, int, DWORD, OBJID)>(&CMsgItem::Create)) > 0, "");
static_assert(sizeof(static_cast<BOOL (CMsgItem::*)(OBJID, int, int, int, int, OBJID)>(&CMsgItem::Create)) > 0, "");
static_assert(sizeof(static_cast<BOOL (CMsgItem::*)(OBJID, int, unsigned __int64)>(&CMsgItem::CreateUint64)) > 0, "");
static_assert(sizeof(static_cast<bool (CMsgItem::*)(OBJID, int, DWORD, USHORT)>(&CMsgItem::Create2)) > 0, "");
static_assert(sizeof(static_cast<BOOL (CMsgMapItem::*)(OBJID, int, OBJID, int, int, USHORT)>(&CMsgMapItem::Create)) > 0, "");
static_assert(sizeof(static_cast<BOOL (CMsgPackage::*)(int, OBJID, OBJID, UCHAR, OBJID)>(&CMsgPackage::Create)) > 0, "");
static_assert(sizeof(static_cast<BOOL (CMsgPackage::*)(int, OBJID, const MsgPackageItemInfo*, int, UCHAR, OBJID)>(&CMsgPackage::Create)) > 0, "");
