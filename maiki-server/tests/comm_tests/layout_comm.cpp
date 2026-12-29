#include <afxmt.h>
#include <stddef.h>
#include <list>
#include <vector>
#include "BaseFunc.h"
#include "MemBucket.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#include "MessagePort.h"
#include "InternetPort.h"
#undef	private
#undef	protected

static_assert(offsetof(CMessagePort, m_id) == 0x04, "");
static_assert(offsetof(CMessagePort, m_nState) == 0x08, "");
static_assert(offsetof(CMessagePort, m_setMsg) == 0x0C, "");
static_assert(offsetof(CMessagePort, m_xCtrl) == 0x14, "");
static_assert(offsetof(CMessagePort, m_hHaveMsg) == 0x34, "");
static_assert(offsetof(CMessagePort, m_debugPackets) == 0x38, "");
static_assert(offsetof(CMessagePort, m_alloc) == 0x3C, "");
static_assert(sizeof(CMessagePort) == 0x40, "");
static_assert(offsetof(message_port::CMessagePacket, m_bufData) == 0x0C, "");
static_assert(sizeof(message_port::CMessagePacket) == 0x10, "");
static_assert(sizeof(CMessageStatus) == 0x10, "");
static_assert(offsetof(CInternetPort, m_id) == 0x04, "");
static_assert(offsetof(CInternetPort, m_nState) == 0x08, "");
#endif
