#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"
#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif

#include "MapGroup.h"
#include "MagicType.h"
#include "UserTable.h"

#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

extern IMagicTrackSet*	g_setMagicTrack;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(ST_TRACK) == 0x10 && offsetof(ST_TRACK, ucDir) == 0 && offsetof(ST_TRACK, ucStep) == 1 && offsetof(ST_TRACK, ucAlt) == 2
	&& offsetof(ST_TRACK, idAction) == 4 && offsetof(ST_TRACK, nPower) == 8 && offsetof(ST_TRACK, nApplyMS) == 0x0C, "");
#ifdef	NDEBUG
static_assert(sizeof(CMagicTypeData) == 0x20 && offsetof(CMagicTypeData, m_pData) == 4 && offsetof(CMagicTypeData, m_setTrackS) == 8
	&& offsetof(CMagicTypeData, m_setTrackT) == 0x14, "");
#endif
static_assert(MAGICTYPEDATA_DELAY == 35 && MAGICTYPEDATA_APPLY_MS == 39 && MAGICTYPEDATA_TRACK_ID == 40 && MAGICTYPEDATA_TRACK_ID2 == 41, "");
static_assert(MAGICTRACKDATA_ID_NEXT == 1 && MAGICTRACKDATA_DIR == 2 && MAGICTRACKDATA_STEP == 3 && MAGICTRACKDATA_ALT == 4
	&& MAGICTRACKDATA_ACTION == 5 && MAGICTRACKDATA_POWER == 6 && MAGICTRACKDATA_APPLY_MS == 7, "");

namespace
{
	class CSynRecord : public IRecordset
	{
	public:
		CSynRecord()								{ memset(m_n, 0, sizeof(m_n)); }
		IRecord*	CreateNewRecord(DWORD)			{ return new CSynRecord(*this); }
		void		Release()						{ delete this; }
		UINT		LoadUInt(LPCTSTR)				{ return m_n[0]; }
		int			GetInt(int nIdx)				{ return m_n[nIdx]; }
		int			m_n[64];
	};

	class CSynTrackSet : public IMagicTrackSet
	{
	public:
		CSynTrackSet()								{ m_pOld = g_setMagicTrack; g_setMagicTrack = this; }
		~CSynTrackSet()								{ g_setMagicTrack = m_pOld; for(MAPINDEX::iterator i = m_map.begin(); i != m_map.end(); i++) i->second->Release(); }
		CMagicTrackData*	GetObj(OBJID key)		{ MAPINDEX::iterator i = m_map.find(key); return i == m_map.end() ? NULL : i->second; }
		void	Add(OBJID id, OBJID idNext, int nDir, int nStep, int nAlt, OBJID idAction, int nPower, int nApplyMS)
		{
			CSynRecord rec;
			rec.m_n[MAGICTRACKDATA_ID_] = id; rec.m_n[MAGICTRACKDATA_ID_NEXT] = idNext; rec.m_n[MAGICTRACKDATA_DIR] = nDir;
			rec.m_n[MAGICTRACKDATA_STEP] = nStep; rec.m_n[MAGICTRACKDATA_ALT] = nAlt; rec.m_n[MAGICTRACKDATA_ACTION] = idAction;
			rec.m_n[MAGICTRACKDATA_POWER] = nPower; rec.m_n[MAGICTRACKDATA_APPLY_MS] = nApplyMS;
			CMagicTrackData* pTrack = CMagicTrackData::CreateNew();
			pTrack->Create(&rec);
			m_map[id] = pTrack;
		}
	private:
		MAPINDEX		m_map;
		IMagicTrackSet*	m_pOld;
	};

	CMagicTypeData*	CreateType(OBJID idType, OBJID idTrack, OBJID idTrack2)
	{
		CSynRecord rec;
		rec.m_n[MAGICTYPEDATA_ID_] = idType; rec.m_n[MAGICTYPEDATA_TRACK_ID] = idTrack; rec.m_n[MAGICTYPEDATA_TRACK_ID2] = idTrack2;
		rec.m_n[MAGICTYPEDATA_DELAY] = 700;
		CMagicTypeData* pType = CMagicTypeData::CreateNew();
		Assert::IsTrue(pType->Create(&rec));
		return pType;
	}
}

TEST_CLASS(BasicMagicTypeTests)
{
public:
	TEST_METHOD(NoTrackIdsLoadNoTracks)
	{
		CSynTrackSet set;
		CMagicTypeData* pType = CreateType(1001, 0, 0);
		Assert::AreEqual((OBJID)1001, pType->GetID());
		Assert::AreEqual(700, pType->GetInt(MAGICTYPEDATA_DELAY));
		Assert::AreEqual(0, pType->GetSTrackAmount());
		Assert::AreEqual(0, pType->GetTTrackAmount());
		pType->Release();
	}

	TEST_METHOD(BothChainsFollowIdNext)
	{
		CSynTrackSet set;
		set.Add(101, 102, 0, 3, 1, 9001, 150, 300);
		set.Add(102, 0, 7, 4, 2, 9002, 200, 450);
		set.Add(201, 0, 5, 1, 0, 9003, 50, 1000);
		CMagicTypeData* pType = CreateType(1002, 101, 201);
		Assert::AreEqual(2, pType->GetSTrackAmount());
		Assert::AreEqual(1, pType->GetTTrackAmount());
		const ST_TRACK& s0 = pType->GetSTrackByIndex(0);
		Assert::AreEqual((int)0, (int)s0.ucDir);
		Assert::AreEqual((int)3, (int)s0.ucStep);
		Assert::AreEqual((int)1, (int)s0.ucAlt);
		Assert::AreEqual((OBJID)9001, s0.idAction);
		Assert::AreEqual(150, s0.nPower);
		Assert::AreEqual(300, s0.nApplyMS);
		const ST_TRACK& s1 = pType->GetSTrackByIndex(1);
		Assert::AreEqual((int)7, (int)s1.ucDir);
		Assert::AreEqual((int)4, (int)s1.ucStep);
		Assert::AreEqual((OBJID)9002, s1.idAction);
		Assert::AreEqual(450, s1.nApplyMS);
		const ST_TRACK& t0 = pType->GetTTrackByIndex(0);
		Assert::AreEqual((int)5, (int)t0.ucDir);
		Assert::AreEqual((OBJID)9003, t0.idAction);
		Assert::AreEqual(1000, t0.nApplyMS);
		pType->Release();
	}

	TEST_METHOD(CyclicChainStopsAtFifty)
	{
		CSynTrackSet set;
		set.Add(301, 301, 2, 1, 0, 0, 10, 100);
		set.Add(302, 303, 6, 1, 0, 0, 10, 100);
		set.Add(303, 302, 6, 2, 0, 0, 10, 100);
		CMagicTypeData* pType = CreateType(1003, 301, 302);
		Assert::AreEqual(50, pType->GetSTrackAmount());
		Assert::AreEqual(50, pType->GetTTrackAmount());
		Assert::AreEqual((int)1, (int)pType->GetTTrackByIndex(48).ucStep);
		Assert::AreEqual((int)2, (int)pType->GetTTrackByIndex(49).ucStep);
		pType->Release();
	}
};
