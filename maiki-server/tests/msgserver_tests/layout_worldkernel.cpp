#define	WORLD_KERNEL
#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <assert.h>
#include <stddef.h>
#include <time.h>
#include <vector>
#include <list>
#include <map>
#include <deque>
#include <string>

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#include "AllMsg.h"
#include "WorldKernel.h"
#include "SupermanList.h"
#include "MsgAccount_A.h"
#include "MsgLogin_A.h"
#include "MsgConnect_A.h"
#include "MsgFee_A.h"
#include "MsgQueryFee_A.h"
#include "UserInfoTrace.h"
#undef	private
#undef	protected

static_assert(offsetof(CNetMsg, m_unMsgType) == 0x04 && offsetof(CNetMsg, m_unMsgSize) == 0x08 && offsetof(CNetMsg, m_bufMsg) == 0x0C, "");
static_assert(offsetof(CNetMsg, m_idProcess) == 0x40C && offsetof(CNetMsg, m_idSocket) == 0x410 && offsetof(CNetMsg, m_idNpc) == 0x414, "");
static_assert(offsetof(CNetMsg, m_dwClientIP) == 0x418 && offsetof(CNetMsg, m_nTransData) == 0x41C && sizeof(CNetMsg) == 0x420, "");
static_assert(SOCKET_ACCOUNT == -2, "");

static_assert(offsetof(CMsgConnect, m_pInfo) == 0x420 && sizeof(CMsgConnect) == 0x424, "");
static_assert(sizeof(CMsgLogin) == 0x424 && sizeof(CMsgRegister) == 0x424 && sizeof(CMsgFriend) == 0x424 && sizeof(CMsgAiNpcInfo) == 0x424, "");
static_assert(sizeof(CMsgTalk) == 0x430 && sizeof(CMsgName) == 0x430 && sizeof(CMsgDialog) == 0x430 && sizeof(CMsgMessageBoard) == 0x430, "");
static_assert(offsetof(CMsgTalk, m_StrPacker) == 0x424 && offsetof(CMsgName, m_StrPacker) == 0x424, "");
static_assert(sizeof(CMsgAccount_A) == 0x424 && sizeof(CMsgLogin_A) == 0x424 && sizeof(CMsgConnect_A) == 0x424 && sizeof(CMsgFee_A) == 0x424 && sizeof(CMsgQueryFee_A) == 0x424, "");

static_assert(offsetof(CMsgConnect::MSG_Info, idAccount) == 0 && offsetof(CMsgConnect::MSG_Info, dwData) == 4 && offsetof(CMsgConnect::MSG_Info, szInfo) == 8 && sizeof(CMsgConnect::MSG_Info) + 4 == 28, "");
static_assert(offsetof(CMsgRegister::MSG_Info, szName) == 0x10 && offsetof(CMsgRegister::MSG_Info, szPassword) == 0x20 && offsetof(CMsgRegister::MSG_Info, idAccount) == 0x30, "");
static_assert(offsetof(CMsgRegister::MSG_Info, dwLook) == 0x34 && offsetof(CMsgRegister::MSG_Info, unData) == 0x38 && offsetof(CMsgRegister::MSG_Info, cLength) == 0x3A && offsetof(CMsgRegister::MSG_Info, cFat) == 0x3B && sizeof(CMsgRegister::MSG_Info) + 4 == 64, "");
static_assert(offsetof(CMsgTalk::MSG_Info, unTxtAttribute) == 4 && offsetof(CMsgTalk::MSG_Info, unTxtStyle) == 6 && offsetof(CMsgTalk::MSG_Info, dwTime) == 8 && offsetof(CMsgTalk::MSG_Info, dwItem) == 0x0C && offsetof(CMsgTalk::MSG_Info, dwData) == 0x10 && offsetof(CMsgTalk::MSG_Info, szBuf) + 4 == 0x18, "");
static_assert(sizeof(CMsgTalk::MSG_Info) - 1 + 4 == 0x1B, "");
static_assert(offsetof(CMsgName::MSG_Info, dwData) == 0 && offsetof(CMsgName::MSG_Info, usType) + 4 == 8 && offsetof(CMsgName::MSG_Info, szBuf) + 4 == 0x0A && sizeof(CMsgName::MSG_Info) - 1 + 4 == 0x0B, "");
static_assert(offsetof(CMsgFriend::MSG_Info, dwLookFace) == 4 && offsetof(CMsgFriend::MSG_Info, ucAction) == 8 && offsetof(CMsgFriend::MSG_Info, ucOnlineFlag) == 9 && offsetof(CMsgFriend::MSG_Info, ucLevel) == 0x0A, "");
static_assert(offsetof(CMsgFriend::MSG_Info, szName) == 0x0C && sizeof(CMsgFriend::MSG_Info) == 0x1C, "");
static_assert(offsetof(CMsgDialog::MSG_Info, usPosY) == 2 && offsetof(CMsgDialog::MSG_Info, usData) == 4 && offsetof(CMsgDialog::MSG_Info, idxTask) == 6 && offsetof(CMsgDialog::MSG_Info, ucAction) == 7 && offsetof(CMsgDialog::MSG_Info, szBuf) == 8, "");
static_assert(offsetof(CMsgMessageBoard::MSG_Info, usChannel) == 2 && offsetof(CMsgMessageBoard::MSG_Info, ucAction) == 4 && offsetof(CMsgMessageBoard::MSG_Info, szBuf) == 5, "");
static_assert(offsetof(CMsgLogin::MSG_Info, szAccount) == 4 && offsetof(CMsgLogin::MSG_Info, szPassword) == 0x14 && sizeof(CMsgLogin::MSG_Info) == 0x24, "");
static_assert(offsetof(CMsgAiNpcInfo::MSG_Info, ucOwnerType) == 0x1C && offsetof(CMsgAiNpcInfo::MSG_Info, ucUnknown1E) == 0x1E && offsetof(CMsgAiNpcInfo::MSG_Info, ucAiType) == 0x1F && sizeof(CMsgAiNpcInfo::MSG_Info) == 0x28, "");
static_assert(offsetof(ST_CREATENEWNPC, ucOwnerType) == 0x1C && offsetof(ST_CREATENEWNPC, ucUnknown1D) == 0x1D, "");
static_assert(offsetof(CMsgAccount_A::MSG_Info, szServer) == 0x20 && offsetof(CMsgAccount_A::MSG_Info, dwPort) == 0x30 && sizeof(CMsgAccount_A::MSG_Info) + 4 == 56, "");
static_assert(offsetof(CMsgLogin_A::MSG_Info, usVersion) == 8 && offsetof(CMsgLogin_A::MSG_Info, szUserName) == 0x0A && sizeof(CMsgLogin_A::MSG_Info) + 4 == 32, "");
static_assert(offsetof(CMsgFee_A::MSG_Info, ucType) == 4 && sizeof(CMsgFee_A::MSG_Info) + 4 == 12, "");
static_assert(offsetof(CMsgQueryFee_A::MSG_Info, nTime) == 8 && offsetof(CMsgQueryFee_A::MSG_Info, ucType) == 0x0C && sizeof(CMsgQueryFee_A::MSG_Info) + 4 == 20, "");
static_assert(offsetof(CMsgConnect_A::MSG_Info, szInfo) == 8 && sizeof(CMsgConnect_A::MSG_Info) == 0x18, "");
static_assert(_MSG_GAMESERVER_A == 1099 && CMsgFee_A::SERVER_BUSY == 6, "");

static_assert(offsetof(CConnectUser, m_idAccount) == 0x04 && offsetof(CConnectUser, m_dwCheckData) == 0x08 && offsetof(CConnectUser, m_szInfo) == 0x0C && offsetof(CConnectUser, m_idSocket) == 0x1C, "");
static_assert(offsetof(CConnectUser, m_nVipLevel) == 0x20 && offsetof(CConnectUser, m_nState) == 0x24 && offsetof(CConnectUser, m_dwIP) == 0x28 && offsetof(CConnectUser, m_tDelete) == 0x2C && sizeof(CConnectUser) == 0x34, "");

static_assert(offsetof(CPlayer, m_tTick) == 0 && offsetof(CPlayer, m_tPoint) == 0x08 && offsetof(CPlayer, m_idAccount) == 0x0C && offsetof(CPlayer, m_nLevel) == 0x10, "");
static_assert(offsetof(CPlayer, m_dwData14) == 0x14 && offsetof(CPlayer, szAccount) == 0x20 && offsetof(CPlayer, idUser) == 0x30 && offsetof(CPlayer, szName) == 0x34 && offsetof(CPlayer, idProcess) == 0x44, "");
static_assert(offsetof(CPlayer, szNotify) == 0x48 && offsetof(CPlayer, idSocket) == 0x58 && offsetof(CPlayer, ucTimer) == 0x5A && offsetof(CPlayer, idPassword) == 0x5C && offsetof(CPlayer, nData60) == 0x60, "");
static_assert(offsetof(CPlayer, ucType) == 0x6C && offsetof(CPlayer, ucSubUser) == 0x6D && offsetof(CPlayer, dwData70) == 0x70 && offsetof(CPlayer, m_nPwdErrCount) == 0x94, "");
static_assert(offsetof(CPlayer, m_setPwdIdx) == 0x74 && offsetof(CPlayer, m_setPwd) == 0x77 && offsetof(CPlayer, m_bufPad91) == 0x91, "");
static_assert(offsetof(CPlayer, m_tTimer) == 0x98 && offsetof(CPlayer, m_tPwd) == 0xA0 && sizeof(CPlayer) == 0xA8, "");
static_assert(sizeof(PlayerInfo) == 0x6C && offsetof(PlayerInfo, idUser) == 0x28 && offsetof(PlayerInfo, idSocket) == 0x50 && offsetof(PlayerInfo, idPassword) == 0x54 && offsetof(PlayerInfo, ucType) == 0x64 && offsetof(PlayerInfo, dwData68) == 0x68, "");
static_assert(offsetof(CPlayer, m_tPoint) + offsetof(PlayerInfo, ucType) == offsetof(CPlayer, ucType) && offsetof(CPlayer, m_tPoint) + offsetof(PlayerInfo, dwData68) == offsetof(CPlayer, dwData70), "");
static_assert(offsetof(ST_DB_LOGINUSER, idUser) == 4 && offsetof(ST_DB_LOGINUSER, idAccount) == 8 && offsetof(ST_DB_LOGINUSER, idProcess) == 0x18 && sizeof(ST_DB_LOGINUSER) == 0x1C && DB_LOGINUSER == 0xC41B, "");
static_assert(sizeof(LOGINBAN_INFO) == 0x0C, "");

static_assert(offsetof(LOGIN_INFO, idSocket) == 0x04 && offsetof(LOGIN_INFO, szInfo) == 0x06 && offsetof(LOGIN_INFO, nVipLevel) == 0x18 && offsetof(LOGIN_INFO, dwIP) == 0x20, "");
static_assert(offsetof(LOGIN_INFO, idPlayer) == 0x30 && offsetof(LOGIN_INFO, ucType) == 0x34 && offsetof(LOGIN_INFO, dwData) == 0x38 && offsetof(LOGIN_INFO, tTimeOut) == 0x3C && sizeof(LOGIN_INFO) == 0x44, "");

static_assert(offsetof(CWorldKernel, m_ptrTradeMsgBd) == 0x0C && offsetof(CWorldKernel, m_ptrSystemMsgBd) == 0x1C && offsetof(CWorldKernel, m_setLoginInfo) == 0x20, "");
static_assert(offsetof(CWorldKernel, m_idProcess) == 0x2C && offsetof(CWorldKernel, m_pDb) == 0x30 && offsetof(CWorldKernel, m_pMsgPort) == 0x34 && offsetof(CWorldKernel, m_pUserList) == 0x38, "");
static_assert(offsetof(CWorldKernel, m_pMapList) == 0x3C && offsetof(CWorldKernel, m_pSynManager) == 0x40 && offsetof(CWorldKernel, m_pStrChecker) == 0x44 && offsetof(CWorldKernel, m_pWorldConfig) == 0x48, "");
static_assert(offsetof(CWorldKernel, m_idNpcSocket) == 0x4C && offsetof(CWorldKernel, m_tBusy) == 0x50 && offsetof(CWorldKernel, m_tQueryFee) == 0x58 && offsetof(CWorldKernel, m_setConnectClient) == 0x60, "");
static_assert(offsetof(CWorldKernel, m_idServer) == 0x68 && offsetof(CWorldKernel, m_nState) == 0x6C && offsetof(CWorldKernel, m_szServer) == 0x70 && offsetof(CWorldKernel, m_szPassword) == 0x90 && sizeof(CWorldKernel) == 0xA0, "");

static_assert(offsetof(CUserList, m_nHour) == 0x04 && offsetof(CUserList, m_tHour) == 0x08 && offsetof(CUserList, m_setUser) == 0x10 && offsetof(CUserList, m_setAgent) == 0x1C, "");
static_assert(offsetof(CUserList, m_setGm) == 0x20 && offsetof(CUserList, m_pSocket) == 0x2C && offsetof(CUserList, m_pSupermanSet) == 0x30 && offsetof(CUserList, m_nPlayerAmount) == 0x34, "");
static_assert(offsetof(CUserList, m_nMaxPlayerAmount) == 0x38 && offsetof(CUserList, m_setPendingLogin) == 0x3C, "");

static_assert(sizeof(CMapSt) == 0x10 && offsetof(CMapSt, nPortalY) == 0x0C && offsetof(CMapList, m_setMap) == 0x04 && sizeof(CMapList) == 0x10, "");
static_assert(offsetof(CStrChecker, m_setWord) == 0x04 && sizeof(CStrChecker) == 0x10, "");
static_assert(sizeof(SUPERMAN_INFO) == 0x18 && sizeof(CSupermanList) == 0x10, "");
static_assert(offsetof(CSyndicateWorld, m_setMember) == 0x04 && offsetof(CSyndicateWorld, m_pData) == 0x10 && offsetof(CSyndicateWorld, m_ptrMsgBd) == 0x14 && sizeof(CSyndicateWorld) == 0x18, "");
static_assert(offsetof(CSynWorldManager, m_setSyn) == 0x04 && offsetof(CSynWorldManager, m_pDefault) == 0x08 && offsetof(CSynWorldManager, m_obj) == 0x0C && sizeof(CSynWorldManager) == 0x14, "");
static_assert(sizeof(CMessageBoard::MessageInfo) == 0x118 && offsetof(CMessageBoard::MessageInfo, words) == 0x14 && offsetof(CMessageBoard::MessageInfo, time) == 0x114 && offsetof(CMessageBoard, m_setMsg) == 0x04, "");
static_assert(offsetof(CWorldConfig, m_setIP) == 0 && sizeof(BORNPOINT) == 0x0C && MAX_BORNPOINT == 3, "");
static_assert(offsetof(CUserInfoTrace, m_setTrace) == 0 && sizeof(USERTRACE_INFO) == 8, "");

static_assert(offsetof(USERTRACE_INFO, usTimes) == 4 && offsetof(USERTRACE_INFO, usState) == 6, "");
static_assert(offsetof(LOGIN_INFO, nState) == 0x1C && offsetof(LOGIN_INFO, nData24) == 0x24 && offsetof(LOGIN_INFO, nData2C) == 0x2C, "");
static_assert(offsetof(PENDING_MAPGROUP, dwData1) == 4 && offsetof(PENDING_MAPGROUP, dwData3) == 0x0C && sizeof(PENDING_MAPGROUP) == 0x10, "");
static_assert(offsetof(CPlayer, nData60) + 4 == offsetof(CPlayer, nData64) && offsetof(CPlayer, nData68) == 0x68, "");
static_assert(KERNEL_SUBUSER_READY == 1021 && KERNEL_SUBUSER_SWITCH == 1022 && WORLD_LOGINRECORD == 20013 && WORLD_LOGINBAN == 20014, "");
static_assert(MAPGROUP_FEECMD100 == 10021 && MAPGROUP_FEECMD101 == 10023 && MAPGROUP_FEECMD104 == 10024 && MAPGROUP_FEECMD111 == 10027, "");
#endif
