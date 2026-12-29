#include <windows.h>
#include <stddef.h>

#include "BaseFunc.h"
#include <vector>

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#include "MyHeap.h"
#include "ThreadBase.h"
#include "NetStringPacker.h"
#include "TimeOut.h"
#include "MyCriticalSection.h"
#include "Array.h"
#include "MyArray.h"
#include "TickOver.h"
#include "AutoLink.h"
typedef	unsigned long	OBJID;
#include "AutoLinkSet.h"
#include "AutoPtr.h"
#include "I_GameObjSet.h"
#include "GameObjSet.h"
#include "MyStack.h"
#include "T_SingleMap.h"
#include "T_SingleMap2.h"
#include "T_SingleObjSet2.h"
#include "FileStream.h"
#include "AuthCoder.h"
#include "LinkCipher.h"
#include "GameObjOrderSet.h"
#include "VarType.h"
#include "MemBucket.h"
#undef	private
#undef	protected

static_assert(offsetof(CMyHeap, m_hHeap) == 0x00, "");
static_assert(offsetof(CMyHeap, m_uNumAllocsInHeap) == 0x04, "");
static_assert(offsetof(CMyHeap, m_szClassName) == 0x08, "");
static_assert(sizeof(CMyHeap) == 0x28, "");
static_assert(offsetof(CThreadBase, m_hThread) == 0x04, "");
static_assert(offsetof(CThreadBase, m_hCloseThreadEvent) == 0x08, "");
static_assert(sizeof(CThreadBase) == 0x0C, "");
static_assert(offsetof(CNetStringPacker, m_pBuf) == 0x04, "");
static_assert(offsetof(CNetStringPacker, m_uBufSize) == 0x08, "");
static_assert(sizeof(CNetStringPacker) == 0x0C, "");
static_assert(offsetof(CTimeOut, m_nInterval) == 0x00, "");
static_assert(offsetof(CTimeOut, m_tUpdateTime) == 0x04, "");
static_assert(sizeof(CTimeOut) == 0x08, "");
static_assert(sizeof(CTimeOutMS) == 0x08, "");
static_assert(sizeof(CMySingleLock) == 0x04, "");
static_assert(offsetof(CMyCriticalSection, m_xCritSect) == 0x04, "");
static_assert(sizeof(CMyCriticalSection) == 0x1C, "");
static_assert(offsetof(Array<int>::Iterator, m_pSet) == 0x00, "");
static_assert(offsetof(Array<int>::Iterator, m_nValid_Size) == 0x04, "");
static_assert(offsetof(Array<int>::Iterator, m_idx) == 0x08, "");
static_assert(sizeof(Array<int>::Iterator) == 0x0C, "");
static_assert(offsetof(Array<int>::ConstIterator, m_nValid_Size) == 0x04, "");
static_assert(sizeof(Array<int>::ConstIterator) == 0x0C, "");
static_assert(sizeof(Array<int>) == 0x0C, "");
static_assert(sizeof(CMyArray<int, 31>) == 0x7C, "");
static_assert(offsetof(CTickOver, m_tTickBegin) == 0x00, "");
static_assert(offsetof(CTickOver, m_tTickEnd) == 0x04, "");
static_assert(sizeof(CTickOver) == 0x08, "");
static_assert(offsetof(CAutoLink<int>, m_pOwner) == 0x00, "");
static_assert(offsetof(CAutoLink<int>, m_pPrev) == 0x04, "");
static_assert(offsetof(CAutoLink<int>, m_pNext) == 0x08, "");
static_assert(sizeof(CAutoLink<int>) == 0x0C, "");
static_assert(offsetof(CAutoLinkSet<int>, m_setObj) == 0x04, "");
static_assert(offsetof(CAutoLinkSet<int>, m_bAutoDel) == 0x10, "");
static_assert(sizeof(CAutoLinkSet<int>) == 0x14, "");
static_assert(offsetof(CAutoPtr<int>, m_ptr) == 0x00, "");
static_assert(sizeof(CAutoPtr<int>) == 0x04, "");
static_assert(offsetof(CJavaObj<int>, m_ptr) == 0x00, "");
static_assert(sizeof(CJavaObj<int>) == 0x04, "");
static_assert(sizeof(IGameObjSet<int>) == 0x04, "");
struct CLayoutSetObj { OBJID GetID() { return 0; } void ReleaseByOwner() {} };
static_assert(offsetof(CGameObjSet<CLayoutSetObj>, m_setObj) == 0x04, "");
static_assert(offsetof(CGameObjSet<CLayoutSetObj>, m_bOwner) == 0x10, "");
static_assert(sizeof(CGameObjSet<CLayoutSetObj>) == 0x14, "");
static_assert(offsetof(CMyStack<int>, m_set) == 0x00, "");
static_assert(sizeof(CMyStack<int>) == 0x0C, "");
static_assert(offsetof(CSingleMap<CLayoutSetObj>, m_bOwner) == 0x04, "");
static_assert(offsetof(CSingleMap<CLayoutSetObj>, m_map) == 0x08, "");
static_assert(offsetof(CSingleMap<CLayoutSetObj>, m_pDupFunc) == 0x1C, "");
static_assert(sizeof(CSingleMap<CLayoutSetObj>) == 0x20, "");
struct CLayoutMap2Obj : public CLayoutSetObj { static CLayoutMap2Obj* CreateNew() { return 0; } bool Create(IRecordset*) { return false; } };
static_assert(offsetof(CSingleMap2<CLayoutMap2Obj>, m_bOwner) == 0x04, "");
static_assert(offsetof(CSingleMap2<CLayoutMap2Obj>, m_map) == 0x08, "");
static_assert(offsetof(CSingleObjSet2<CLayoutMap2Obj>, m_setObj) == 0x04, "");
static_assert(offsetof(CSingleObjSet2<CLayoutMap2Obj>, m_bOwner) == 0x10, "");
static_assert(sizeof(CSingleObjSet2<CLayoutMap2Obj>) == 0x14, "");
static_assert(offsetof(FILE_STREAM, read) == 0x04, "");
static_assert(offsetof(FILE_STREAM, write) == 0x08, "");
static_assert(offsetof(FILE_STREAM, close) == 0x0C, "");
static_assert(offsetof(FILE_STREAM, autoclose) == 0x14, "");
static_assert(offsetof(FILE_STREAM, fp) == 0x18, "");
static_assert(sizeof(FILE_STREAM) == 0x20, "");
static_assert(offsetof(CAuthCoder, m_mapData) == 0x04, "");
static_assert(offsetof(CLinkCipher, m_bufCode1) == 0x004, "");
static_assert(offsetof(CLinkCipher, m_bufCode2) == 0x104, "");
static_assert(offsetof(CLinkCipher, m_bufCode3) == 0x204, "");
static_assert(offsetof(CLinkCipher, m_bufCode4) == 0x304, "");
static_assert(offsetof(CLinkCipher, m_nEncryptPos1) == 0x404, "");
static_assert(offsetof(CLinkCipher, m_nEncryptPos2) == 0x405, "");
static_assert(offsetof(CLinkCipher, m_nDecryptPos1) == 0x406, "");
static_assert(offsetof(CLinkCipher, m_nDecryptPos2) == 0x407, "");
static_assert(offsetof(CLinkCipher, m_key) == 0x408, "");
static_assert(offsetof(CLinkCipher, m_dwKey1) == 0x410, "");
static_assert(offsetof(CLinkCipher, m_dwKey2) == 0x414, "");
static_assert(offsetof(CLinkCipher, m_nRef) == 0x418, "");
static_assert(sizeof(CLinkCipher) == 0x41C, "");
static_assert(sizeof(CGameObjOrderSet<CLayoutSetObj>) == 0x14, "");
static_assert(offsetof(VarType, m_ptr) == 0x00, "");
static_assert(offsetof(VarType, m_int) == 0x04, "");
static_assert(offsetof(VarType, m_nType) == 0x08, "");
static_assert(sizeof(VarType) == 0x0C, "");
static_assert(offsetof(MEM_BUCKET, pHead) == 0x08, "");
static_assert(offsetof(MEM_BUCKET, pCur) == 0x0C, "");
static_assert(offsetof(MEM_BUCKET, setFree) == 0x10, "");
static_assert(sizeof(MEM_BUCKET) == 0x1010, "");
static_assert(offsetof(MEM_BLOCK, nSize) == 0x04, "");
static_assert(offsetof(MEM_BLOCK, nUsed) == 0x08, "");
static_assert(offsetof(MEM_BLOCK, pData) == 0x0C, "");
static_assert(sizeof(MEM_BLOCK) == 0x10, "");
#endif
