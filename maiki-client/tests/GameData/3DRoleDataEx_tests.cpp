#include "CppUnitTest.h"
#include <windows.h>
#include <type_traits>
#include <string>
#include <vector>
#include <cstdio>
#include <cstring>
#include <cstddef>
#include "3DRoleDataEx.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(IRoleDataEx) == 4, "");
static_assert(std::is_same<decltype(&RoleDataQueryEx), IRoleDataEx* (*)(void)>::value, "");
static_assert(std::is_same<decltype(&RoleDataDestroyEx), void (*)(void)>::value, "");

static_assert(sizeof(EudPurchaseTypeInfo) == 0x114, "");
static_assert(offsetof(EudPurchaseTypeInfo, idType) == 0x104 && offsetof(EudPurchaseTypeInfo, dwData) == 0x108, "");
static_assert(sizeof(EudRbnTypeInfo) == 0x44, "");
static_assert(sizeof(MapDestinationInfo) == 0x214, "");
static_assert(offsetof(MapDestinationInfo, szText) == 0xFF && offsetof(MapDestinationInfo, dwData) == 0x200, "");
static_assert(offsetof(MapDestinationInfo, idParent) == 0x20C && offsetof(MapDestinationInfo, idMap) == 0x210, "");
static_assert(sizeof(BattleAddInfo) == 0x0C, "");
static_assert(offsetof(EudBookSayHerroInfo, nMin) == 4 && offsetof(EudBookSayHerroInfo, nMax) == 8, "");
static_assert(offsetof(MonsterPlantInfo, nData) == 0 && sizeof(((MonsterPlantInfo*)0)->nData) == 0x20, "");
static_assert(sizeof(StarUpInfo) == 0x18 && offsetof(StarUpInfo, nDigit) == 8, "");
static_assert(sizeof(AutoFinishTypeInfo) == 0x14 && offsetof(AutoFinishTypeInfo, dwData) == 4 && offsetof(AutoFinishTypeInfo, nData) == 8, "");
static_assert(std::is_same<decltype(&IRoleDataEx::GetItemPrice4), unsigned __int64 (IRoleDataEx::*)(unsigned __int64)>::value, "");

namespace
{
	const char s_szKey[] = "\xA1\xEF\xC4\xA7\xA1\xEF\xD3\xF2\xA1\xEF\xCD\xBB\xA1\xEF\xC6\xC6\xA1\xEF" "100" "\xA1\xEF\xCD\xF2\xA1\xEF";

	void PutPurchase(FILE* fp, int i, const char* pszName, DWORD idType, DWORD d0, DWORD d1, DWORD d2)
	{
		EudPurchaseTypeInfo info;
		memset(&info, 0, sizeof(info));
		strcpy(info.szName, pszName);
		char c = s_szKey[i % (int) strlen(s_szKey)];
		*(short*) info.szName ^= (short) c;
		info.idType = idType ^ (int) c;
		info.dwData[0] = d0 ^ (int) c;
		info.dwData[1] = d1 ^ (int) c;
		info.dwData[2] = d2 ^ (int) c;
		fwrite(&info, sizeof(info), 1, fp);
	}

	void PutDestination(FILE* fp, int i, const char* pszName, const char* pszText, DWORD idParent, DWORD idMap)
	{
		MapDestinationInfo info;
		memset(&info, 0, sizeof(info));
		strcpy(info.szName, pszName);
		strcpy(info.szText, pszText);
		info.dwData[0] = 7;
		info.idParent = idParent;
		info.idMap = idMap;
		char c = s_szKey[i % (int) strlen(s_szKey)];
		for (int j = 0; j < 0xFF; j++)
		{
			info.szName[j] ^= c;
			((char*) &info)[0xFF + j] ^= c;
		}
		for (int k = 0; k < 3; k++)
			info.dwData[k] ^= (int) c;
		info.idParent ^= (int) c;
		info.idMap ^= (int) c;
		fwrite(&info, sizeof(info), 1, fp);
	}

	const char s_szComKey[] = "\xA1\xF6\xD6\xD0\xB9\xFA" "2008" "\xB0\xC2\xD4\xCB\xBB\xE1\xB1\xB1\xBE\xA9\xA1\xF6";

	void PutCompatible(FILE* fp, const char* pszData, const char* pszText, bool bEncode)
	{
		char szData[32], szText[256];
		memset(szData, 0, sizeof(szData));
		memset(szText, 0, sizeof(szText));
		strcpy(szData, pszData);
		strcpy(szText, pszText);
		for (int i = 0; bEncode && i < 255; i++)
			szText[i] ^= s_szComKey[i % (int) strlen(s_szComKey)];
		fwrite(szData, 1, 32, fp);
		fwrite(szText, 1, 256, fp);
	}

	void WriteBinaryTables()
	{
		FILE* fp = fopen("ini/EudPurchaseType.dat", "wb");
		if (fp)
		{
			int n = 2;
			fwrite(&n, 4, 1, fp);
			PutPurchase(fp, 0, "Apple", 11, 100, 200, 300);
			PutPurchase(fp, 1, "Pear", 12, 101, 201, 301);
			n = 1;
			fwrite(&n, 4, 1, fp);
			PutPurchase(fp, 0, "Plum", 21, 400, 500, 600);
			fclose(fp);
		}
		fp = fopen("ini/MapDestination.dat", "wb");
		if (fp)
		{
			int n = 3;
			fwrite(&n, 4, 1, fp);
			PutDestination(fp, 0, "Gate~One", "east", (DWORD) -1, 1000);
			PutDestination(fp, 1, "Hall", "west", 5, 1000);
			PutDestination(fp, 2, "Gate~One", "far", 5, 1001);
			fclose(fp);
		}
		fp = fopen("ini/Compatible.dat", "wb");
		if (fp)
		{
			int n[3] = { 3, 10004, 2 };
			fwrite(n, 4, 3, fp);
			PutCompatible(fp, "5", "9", false);
			PutCompatible(fp, "Default", "1", false);
			n[0] = 20001; n[1] = 1;
			fwrite(n, 4, 2, fp);
			PutCompatible(fp, "5", "fancy~text", false);
			n[0] = 20010;
			fwrite(n, 4, 2, fp);
			PutCompatible(fp, "5", "http://localhost/x", true);
			fclose(fp);
		}
		fp = fopen("ini/NewsChannel.dat", "wb");
		if (fp)
		{
			DWORD dw[2] = { 0x22, 0x11 };
			fwrite(dw, 4, 2, fp);
			const char* aszText[] = { "hello", "world" };
			int n = 2;
			fwrite(&n, 4, 1, fp);
			for (int i = 0; i < 2; i++)
			{
				n = (int) strlen(aszText[i]);
				fwrite(&n, 4, 1, fp);
				fwrite(aszText[i], n, 1, fp);
			}
			n = 1;
			fwrite(&n, 4, 1, fp);
			n = 4;
			fwrite(&n, 4, 1, fp);
			fwrite("chan", 4, 1, fp);
			n = 0;
			fwrite(&n, 4, 1, fp);
			fclose(fp);
		}
	}

	struct RoleDataExCwd
	{
		char old[MAX_PATH];
		RoleDataExCwd()
		{
			GetCurrentDirectoryA(MAX_PATH, old);
			std::string f = __FILE__;
			SetCurrentDirectoryA((f.substr(0, f.find_last_of("\\/")) + "\\fixtures").c_str());
			WriteBinaryTables();
		}
		~RoleDataExCwd() { SetCurrentDirectoryA(old); }
	};

	IRoleDataEx* Loaded(RoleDataExCwd&)
	{
		RoleDataDestroyEx();
		IRoleDataEx* p = RoleDataQueryEx();
		p->Init();
		return p;
	}

	void* Slot(void* p, int n) { return (*(void***) p)[n]; }

	std::string s_strAniFile, s_strAniTitle;
	const char* s_pszStr = "";
	IAni* __fastcall AskedAni(void*, void*, const char* pszFile, const char* pszTitle, int, DWORD)
	{
		s_strAniFile = pszFile;
		s_strAniTitle = pszTitle;
		return NULL;
	}
	const char* __fastcall AskedStr(void*, void*, OBJID) { return s_pszStr; }
	struct DataSetStandIn
	{
		void** m_pObj;
		void* m_pOld;
		void* m_pVtbl[32];
		DataSetStandIn()
		{
			typedef void* (*FnQuery)(void);
			FnQuery pQuery = (FnQuery) GetProcAddress(GetModuleHandleA("GraphicData.dll"), "GameDataSetQuery");
			m_pObj = (void**) pQuery();
			m_pOld = *m_pObj;
			memset(m_pVtbl, 0, sizeof(m_pVtbl));
			m_pVtbl[4] = (void*) &AskedAni;
			m_pVtbl[15] = (void*) &AskedStr;
			*m_pObj = m_pVtbl;
		}
		~DataSetStandIn() { *m_pObj = m_pOld; }
	};
}

TEST_CLASS(GameDataRoleDataEx)
{
public:
	TEST_METHOD(TheTwoExportsAndTheObject)
	{
		HMODULE h = GetModuleHandleA("GameData.dll");
		Assert::IsNotNull(h);
		Assert::IsTrue(GetProcAddress(h, "RoleDataQueryEx") == (FARPROC) &RoleDataQueryEx);
		Assert::IsTrue(GetProcAddress(h, "RoleDataDestroyEx") == (FARPROC) &RoleDataDestroyEx);
		IRoleDataEx* p = RoleDataQueryEx();
		Assert::IsNotNull(p);
		Assert::IsTrue(RoleDataQueryEx() == p);
		RoleDataDestroyEx();
		RoleDataDestroyEx();
		Assert::IsNotNull(RoleDataQueryEx());
		RoleDataDestroyEx();
	}

	TEST_METHOD(SlotsByNumber)
	{
		RoleDataExCwd cwd;
		IRoleDataEx* p = Loaded(cwd);
		typedef int (__fastcall *FnInt)(void*, void*);
		typedef DWORD (__fastcall *FnDword)(void*, void*, DWORD);
		typedef const char* (__fastcall *FnIdx)(void*, void*, int);
		Assert::AreEqual(2, ((FnInt) Slot(p, 46))(p, 0));
		Assert::AreEqual("Sort2", ((FnIdx) Slot(p, 47))(p, 0, 1));
		Assert::AreEqual((DWORD) 250, ((FnDword) Slot(p, 22))(p, 0, 2));
		Assert::AreEqual((DWORD) 600, ((FnDword) Slot(p, 15))(p, 0, 6));
		Assert::AreEqual((DWORD) 2, ((FnDword) Slot(p, 75))(p, 0, 22));
		Assert::AreEqual(0, ((FnInt) Slot(p, 9))(p, 0));
		Assert::AreEqual((DWORD) 1000, ((FnDword) Slot(p, 36))(p, 0, 500));
		Assert::AreEqual(2, ((FnInt) Slot(p, 69))(p, 0));
		Assert::AreEqual((DWORD) 7, ((FnDword) Slot(p, 34))(p, 0, 300));
		typedef const AutoFinishTypeInfo* (__fastcall *FnAuto)(void*, void*, DWORD, int);
		Assert::IsTrue(((FnAuto) Slot(p, 3))(p, 0, 7, 5) == p->GetAutoFinishType(4, 5));
		for (int i = 0; i < 5; i++)
		{
			typedef SynCastleInfo* (__fastcall *FnCastle)(void*, void*, int);
			int nAmount = ((FnInt) Slot(p, 57 + i))(p, 0);
			Assert::IsTrue((((FnCastle) Slot(p, 62 + i))(p, 0, 0) != NULL) == (nAmount > 0));
		}
		Assert::AreEqual(1, ((FnInt) Slot(p, 58))(p, 0));
		Assert::AreEqual(1, ((FnInt) Slot(p, 61))(p, 0));
		RoleDataDestroyEx();
	}

	TEST_METHOD(EudBookExpAndSortsAndPlants)
	{
		RoleDataExCwd cwd;
		IRoleDataEx* p = Loaded(cwd);
		int n = 0;
		Assert::IsTrue(p->GetEudBookExpData(2, &n) == TRUE);
		Assert::AreEqual(250, n);
		Assert::IsTrue(p->GetEudBookExpData(3, &n) == FALSE);
		Assert::AreEqual("Novice", p->GetEudBookExpText(1));
		Assert::IsNull(p->GetEudBookExpText(9));

		Assert::AreEqual(2, p->GetMonsterPlantSortAmount());
		Assert::AreEqual("Sort1", p->GetMonsterPlantSortTitle(0));
		Assert::AreEqual("Plants", p->GetMonsterPlantSortName("sort1"));
		Assert::IsNull(p->GetMonsterPlantSortName("Sort3"));
		Assert::AreEqual(2, p->GetMonsterPlantAmount("Sort1"));
		Assert::AreEqual(0, p->GetMonsterPlantAmount("sort1"));
		Assert::AreEqual(102, p->GetMonsterPlantId("Sort1", 3));
		Assert::AreEqual("Oak", p->GetMonsterPlantText("Sort2", 5));

		int a = 0, b = 0, c = 0, d = 0, e = 0;
		Assert::IsTrue(p->GetMonsterPlantData(102, &a, &b, &c, &d, &e) == TRUE);
		Assert::IsTrue(a == 8 && b == 9 && c == 10 && d == 11 && e == 12);
		a = b = c = d = e = -1;
		Assert::IsTrue(p->GetMonsterPlantData(999, &a, &b, &c, &d, &e) == FALSE);
		Assert::IsTrue(a == 100 && b == 100 && c == 100 && d == -1 && e == -1);
		Assert::IsTrue(p->GetMonsterPlantDataEx(201, &a, &b, &c) == TRUE);
		Assert::IsTrue(a == 15 && b == 20 && c == 21);
		Assert::IsTrue(p->GetMonsterPlantDataEx(999, &a, &b, &c) == FALSE);
		Assert::IsTrue(a == 100 && b == 0 && c == 0);
		RoleDataDestroyEx();
	}

	TEST_METHOD(DescriptionsTitlesAndSayings)
	{
		RoleDataExCwd cwd;
		IRoleDataEx* p = Loaded(cwd);
		Assert::AreEqual("Weak one", p->GetEudBookDes(7, 5));
		Assert::AreEqual("Weak one", p->GetEudBookDes(7, 10));
		Assert::AreEqual("Strong", p->GetEudBookDes(7, 11));
		Assert::IsNull(p->GetEudBookDes(7, 0));
		Assert::IsNull(p->GetEudBookDes(0, 3));

		Assert::AreEqual("Member", p->GetSynMemberTitle("Guild", 2));
		Assert::AreEqual("General", p->GetSynMemberTitle("Army", 5));
		Assert::AreEqual("", p->GetSynMemberTitle("Army", 1));
		Assert::AreEqual("", p->GetSynMemberTitle(NULL, 1));

		const EudBookSayHerroInfo* pSay = p->GetEudBookSayHerro(0, 5);
		Assert::IsNotNull(pSay);
		Assert::AreEqual("Hello there", pSay->strText.c_str());
		Assert::AreEqual("Bye", p->GetEudBookSayHerro(1, 0)->strText.c_str());
		Assert::IsNull(p->GetEudBookSayHerro(1, -10));
		Assert::IsNull(p->GetEudBookSayHerro(2, 5));

		Assert::AreEqual("boom", p->GetMsgEffect(1));
		Assert::AreEqual("first line", p->GetMsgEffectText(1, 0));
		Assert::AreEqual("second", p->GetMsgEffectText(1, 1));
		Assert::IsNull(p->GetMsgEffectText(1, 2));
		Assert::IsNull(p->GetMsgEffectText(1, -1));
		Assert::IsNull(p->GetMsgEffect(10001));
		RoleDataDestroyEx();
	}

	TEST_METHOD(RibbonsPurchasesAndTheKey)
	{
		RoleDataExCwd cwd;
		IRoleDataEx* p = Loaded(cwd);
		const EudRbnTypeInfo* pRbn = p->GetEudRbnType(2, 0);
		Assert::IsNotNull(pRbn);
		Assert::AreEqual((DWORD) 170, pRbn->dwData[16]);
		Assert::IsTrue(p->GetEudRbnTypeByIndex(0, 0)->dwData[16] == 17);
		Assert::IsNull(p->GetEudRbnTypeByIndex(2, 0));
		Assert::IsNull(p->GetEudRbnTypeByIndex(-1, 0));
		Assert::IsNull(p->GetEudRbnType(3, 0));

		Assert::AreEqual(2, p->GetEudPurchaseTypeAmount(0));
		Assert::AreEqual(1, p->GetEudPurchaseTypeAmount(1));
		const EudPurchaseTypeInfo* pBuy = p->GetEudPurchaseType(12, 0);
		Assert::IsNotNull(pBuy);
		Assert::AreEqual("Pear", pBuy->szName);
		Assert::IsTrue(pBuy->dwData[0] == 101 && pBuy->dwData[1] == 201 && pBuy->dwData[2] == 301);
		pBuy = p->GetEudPurchaseTypeByIndex(0, 7);
		Assert::IsNotNull(pBuy);
		Assert::AreEqual("Plum", pBuy->szName);
		Assert::IsTrue(pBuy->idType == 21 && pBuy->dwData[0] == 400 && pBuy->dwData[1] == 0 && pBuy->dwData[2] == 0);
		Assert::IsNull(p->GetEudPurchaseTypeByIndex(1, 1));
		Assert::IsNull(p->GetEudPurchaseType(11, 1));
		RoleDataDestroyEx();
	}

	TEST_METHOD(ChatEffectsAreasFacesAndPairs)
	{
		RoleDataExCwd cwd;
		IRoleDataEx* p = Loaded(cwd);
		ChatEffectInfo* pChat = p->GetChatEffectInfo(3);
		Assert::IsNotNull(pChat);
		Assert::AreEqual(120, pChat->nWidth);
		Assert::IsTrue(pChat->bShow == TRUE);
		Assert::AreEqual("smile", pChat->str3DEffect.c_str());
		Assert::AreEqual("ChatAni3", pChat->strAniTitle.c_str());
		Assert::IsTrue(p->GetChatEffectInfo(4)->bShow == FALSE);
		Assert::IsNull(p->GetChatEffectInfo(5));

		Assert::AreEqual("South", p->GetAreaName(2));
		Assert::IsNull(p->GetAreaName(3));

		const MonsterFaceInfo* pFace = p->GetMonsterFaceInfo(20);
		Assert::IsNotNull(pFace);
		Assert::AreEqual("face20", pFace->strFace.c_str());
		Assert::AreEqual("ani20", pFace->strAni.c_str());
		Assert::IsNull(p->GetMonsterFaceInfo(30));

		Assert::AreEqual((DWORD) 100, p->GetVip(1));
		Assert::AreEqual((DWORD) 0, p->GetVip(3));
		Assert::AreEqual((DWORD) 22, p->GetTotemPole(2));
		Assert::AreEqual((DWORD) 1, p->GetTotemPoleKey(11));
		Assert::AreEqual((DWORD) 0, p->GetTotemPoleKey(12));
		Assert::AreEqual((DWORD) 500, p->GetTotemPower(5));
		Assert::AreEqual((DWORD) 0, p->GetTotemPower(7));
		RoleDataDestroyEx();
	}

	TEST_METHOD(MapDestinationsDecodedAndSearched)
	{
		RoleDataExCwd cwd;
		IRoleDataEx* p = Loaded(cwd);
		std::vector<MapDestinationInfo> setTop, setUnder;
		p->GetMapDestinationByMap(1000, setTop);
		Assert::AreEqual((size_t) 1, setTop.size());
		Assert::AreEqual("Gate One", setTop[0].szName);
		Assert::AreEqual("east", setTop[0].szText);
		Assert::AreEqual((DWORD) 7, setTop[0].dwData[0]);
		p->GetMapDestinationByParent(5, setUnder);
		Assert::AreEqual((size_t) 2, setUnder.size());
		Assert::AreEqual("far", setUnder[1].szText);

		MapDestinationInfo info;
		memset(&info, 0, sizeof(info));
		DWORD idMap = 0;
		Assert::IsTrue(p->GetMapDestination(1001, std::string("Gate One"), &info, &idMap) == TRUE);
		Assert::AreEqual((DWORD) 1001, idMap);
		Assert::AreEqual("far", info.szText);
		idMap = 0;
		Assert::IsTrue(p->GetMapDestination(1002, std::string("Gate One"), &info, &idMap) == FALSE);
		Assert::AreEqual((DWORD) 1001, idMap);
		RoleDataDestroyEx();
	}

	TEST_METHOD(ReloadAndTheTrivialSlots)
	{
		RoleDataExCwd cwd;
		IRoleDataEx* p = Loaded(cwd);
		p->Reload();
		Assert::AreEqual(2, p->GetMonsterPlantSortAmount());
		Assert::AreEqual(2, p->GetEudPurchaseTypeAmount(0));
		BattleAddInfo* pBattle = p->GetBattleAddInfo();
		Assert::IsNotNull(pBattle);
		Assert::IsTrue(pBattle->dwTime == 0 && pBattle->dwRead == 0 && pBattle->dwNew == 0);
		Assert::IsNotNull(p->GetNewsChannel());
		Assert::AreEqual((size_t) 1, p->GetNewsChannel()->setChannel.size());
		Assert::AreEqual(0, p->GetSynCastleAmount0());
		Assert::AreEqual(1, p->GetSynCastleAmount4());
		Assert::AreEqual(2, p->GetSynTotemPillarAmount());
		p->SetCompatibleData(5);
		RoleDataDestroyEx();
	}

	TEST_METHOD(MountsPricesStarsAndMerges)
	{
		RoleDataExCwd cwd;
		IRoleDataEx* p = Loaded(cwd);
		int a = 0, b = 0;
		Assert::IsTrue(p->GetMountType(5, 15, &a, &b) == TRUE);
		Assert::IsTrue(a == 301 && b == 41);
		Assert::IsTrue(p->GetMountType(5, 0x10F, &a, &b) == TRUE);
		Assert::IsTrue(p->GetMountTypeByHundred(5, 1599, &a, &b) == TRUE);
		Assert::IsTrue(a == 301 && b == 41);
		Assert::IsTrue(p->GetMountType(6, 30, &a, &b) == TRUE);
		Assert::IsTrue(a == 302 && b == 42);
		Assert::IsTrue(p->GetMountType(5, 25, &a, &b) == FALSE);
		Assert::IsTrue(p->GetMountType(7, 1, &a, &b) == FALSE);
		Assert::AreEqual(7, p->GetMountData(300));
		Assert::AreEqual(0, p->GetMountData(301));
		Assert::AreEqual(9, p->GetMountData(302));

		Assert::AreEqual(1000, p->GetItemPrice1(500));
		Assert::AreEqual(0, p->GetItemPrice1(999));
		Assert::AreEqual(2000 + 10 + 30 + 60, p->GetItemPrice2(501, 1, 3, 12));
		Assert::AreEqual(0, p->GetItemPrice2(999, 0x100, 0, 13));
		Assert::AreEqual(300, p->GetItemPrice3(1071105, 2));
		Assert::AreEqual(100, p->GetItemPrice3(1071100, 1));
		Assert::AreEqual(0, p->GetItemPrice3(1071100, 100));
		Assert::AreEqual(307, p->GetItemPrice3(1079109, 2));
		Assert::AreEqual(0, p->GetItemPrice3(1072100, 2));
		Assert::IsTrue(p->GetItemPrice4(1000) == 50);
		Assert::IsTrue(p->GetItemPrice4(0x500000000ULL) == 0x40000000ULL);

		const StarUpInfo* pStar = p->GetStarUpInfo(3);
		Assert::IsNotNull(pStar);
		Assert::IsTrue(pStar->nDigit[0] == 1 && pStar->nDigit[1] == 2 && pStar->nDigit[2] == 3 && pStar->nDigit[3] == 4);
		Assert::AreEqual(8, p->GetStarUpInfo(10)->nDigit[3]);
		Assert::IsNull(p->GetStarUpInfo(11));

		Assert::AreEqual(80, p->GetMergeInfo(2050));
		Assert::AreEqual(90, p->GetMergeInfo(7999));
		Assert::AreEqual(1500, p->GetMergeInfo(123456));
		RoleDataDestroyEx();
	}

	TEST_METHOD(CastlesBadgesPillarsAndTargets)
	{
		RoleDataExCwd cwd;
		IRoleDataEx* p = Loaded(cwd);
		Assert::AreEqual(1, p->GetSynCastleAmount1());
		SynCastleInfo* pCastle = p->GetSynCastle1(0);
		Assert::IsNotNull(pCastle);
		Assert::AreEqual("Scene1", pCastle->strName.c_str());
		Assert::IsTrue(pCastle->nX == 10 && pCastle->nY == 20 && pCastle->nBottom == 4 && pCastle->nMaxData == 6);
		Assert::IsTrue(pCastle->ucLayoutType == 2 && pCastle->ucFocusOn == 1 && pCastle->ucBackScreen == 44);
		Assert::AreEqual("f2", pCastle->strFrame2.c_str());
		Assert::AreEqual((size_t) 3, pCastle->setFrameEffect.size());
		Assert::AreEqual("bb", pCastle->setFrameEffect[1].c_str());
		Assert::AreEqual("click", pCastle->strClickMusic.c_str());
		pCastle = p->GetSynCastle4(0);
		Assert::IsNotNull(pCastle);
		Assert::AreEqual((size_t) 1, pCastle->setFrameEffect.size());
		Assert::IsNull(p->GetSynCastle4(1));
		Assert::IsNull(p->GetSynCastle1(-1));
		p->LoadSynCastle(-1);
		Assert::AreEqual(1, p->GetSynCastleAmount1());

		Assert::AreEqual("Eagle", p->GetSynBadge(2));
		Assert::IsNull(p->GetSynBadge(3));

		Assert::AreEqual(2, p->GetSynTotemPillar("Pillar1"));
		Assert::AreEqual(0, p->GetSynTotemPillar("Pillar2"));
		Assert::AreEqual(0, p->GetSynTotemPillar(NULL));
		Assert::AreEqual("Pillar2", p->GetSynTotemPillarName(1));
		Assert::AreEqual(12, p->GetSynTotemPillarData2("Pillar1", 3));
		Assert::AreEqual("first", p->GetSynTotemPillarData1("Pillar1", 0));
		Assert::IsNull(p->GetSynTotemPillarData1("Pillar3", 0));
		int d[6] = { 0 };
		Assert::IsTrue(p->GetSynTotemPillarData3(12, &d[0], &d[1], &d[2], &d[3], &d[4], &d[5]) == TRUE);
		Assert::IsTrue(d[0] == 7 && d[1] == 8 && d[2] == 9 && d[3] == 11 && d[4] == 12 && d[5] == 10);
		Assert::IsTrue(p->GetSynTotemPillarData3(13, &d[0], &d[1], &d[2], &d[3], &d[4], &d[5]) == FALSE);
		Assert::IsTrue(d[0] == 100 && d[1] == 100 && d[2] == 100 && d[3] == 11);

		const MarketTargetInfo* pTarget = p->GetMarketTarget(1001);
		Assert::IsNotNull(pTarget);
		Assert::AreEqual("Big Shop", pTarget->strName.c_str());
		Assert::IsTrue(pTarget->nPosX == 30 && pTarget->nPosY == 40 && pTarget->nIndex == 3);
		Assert::IsNull(p->GetMarketTarget(1002));
		Assert::IsTrue(p->FindMarketTarget(4) == p->GetMarketTarget(1003));
		Assert::IsNull(p->FindMarketTarget(5));
		RoleDataDestroyEx();
	}

	TEST_METHOD(AutoFinishChawNewsAndCompatible)
	{
		RoleDataExCwd cwd;
		IRoleDataEx* p = Loaded(cwd);
		const AutoFinishTypeInfo* pAuto = p->GetAutoFinishType(4, 5);
		Assert::IsNotNull(pAuto);
		Assert::IsTrue(pAuto->idType == 10 && pAuto->nData[2] == 6 && pAuto->dwData == 7);
		Assert::IsNull(p->GetAutoFinishType(1, 3));
		Assert::IsNull(p->GetAutoFinishType(1, 2));
		const AutoFinishTypeInfo* pEx = p->GetAutoFinishTypeEx(7, 8);
		Assert::IsNotNull(pEx);
		Assert::AreEqual((DWORD) 11, pEx->idType);
		Assert::IsTrue(p->GetAutoFinishTypeEx(7, 5) == pAuto);
		Assert::IsNull(p->GetAutoFinishTypeEx(4, 5));

		const ChawDetailInfo* pChaw = p->GetChawDetail(7);
		Assert::IsNotNull(pChaw);
		Assert::AreEqual("g", pChaw->strText[6].c_str());
		Assert::AreEqual(42, pChaw->nData);
		Assert::AreEqual("i", pChaw->strText2[1].c_str());
		Assert::IsNull(p->GetChawDetail(8));
		Assert::IsNull(p->GetChawDetail(0));

		NewsChannelData* pNews = p->GetNewsChannel();
		Assert::IsTrue(pNews->dwData[1] == 0x22 && pNews->dwData[0] == 0x11);
		Assert::AreEqual((size_t) 2, pNews->setText.size());
		Assert::AreEqual("world", pNews->setText[1].c_str());
		Assert::AreEqual("chan", pNews->setChannel[0].strName.c_str());
		Assert::AreEqual("", pNews->setChannel[0].strText.c_str());

		int n = 77;
		Assert::IsTrue(p->GetCompatible(NULL, &n) == false);
		Assert::AreEqual((DWORD) 0, p->GetCompatibleData());
		Assert::IsTrue(p->GetCompatible("10004", &n));
		Assert::AreEqual(1, n);
		p->SetCompatibleData(5);
		typedef DWORD (__fastcall *FnGet)(void*, void*);
		Assert::AreEqual((DWORD) 5, p->GetCompatibleData());
		Assert::AreEqual((DWORD) 5, ((FnGet) Slot(p, 55))(p, 0));
		Assert::IsTrue(p->GetCompatible("10004", &n));
		Assert::AreEqual(9, n);
		p->SetCompatibleData(6);
		n = 77;
		Assert::IsTrue(p->GetCompatible("10004", &n) == false);
		Assert::AreEqual(77, n);
		p->SetCompatibleData(5);
		Assert::IsTrue(p->GetCompatible("10005", &n) == false);
		char sz[256] = "";
		Assert::IsTrue(p->GetCompatibleText("20001", sz, sizeof(sz)));
		Assert::AreEqual("fancy~text", sz);
		Assert::IsTrue(p->GetCompatibleText("20001", sz, 4));
		Assert::AreEqual("fan", sz);
		Assert::IsTrue(p->GetCompatibleText("20001", sz, 0) == false);
		Assert::IsTrue(p->GetCompatibleText("20001", NULL, 4) == false);
		Assert::IsTrue(p->GetCompatibleText("20010", sz, sizeof(sz)));
		Assert::AreEqual("http://localhost/x", sz);
		{
			DataSetStandIn set;
			s_pszStr = "<ComID=20010>";
			Assert::AreEqual("http://localhost/x", p->ReplaceCompatible(1));
			s_pszStr = "plain";
			Assert::AreEqual("plain", p->ReplaceCompatible(1));
		}
		p->Reload();
		Assert::IsTrue(p->GetCompatible("10004", &n));
		Assert::AreEqual(9, n);
		RoleDataDestroyEx();
	}

	TEST_METHOD(PlayerFaceIconTitle)
	{
		IRoleData* p = RoleDataQuery();
		DataSetStandIn set;
		p->GetPlayerFaceIcon(2, 3, EXIGENCE_NORMAL);
		Assert::AreEqual("ani/PlayerFace.Ani", s_strAniFile.c_str());
		Assert::AreEqual("Face30003", s_strAniTitle.c_str());
		p->GetPlayerFaceIcon(1002, 3, EXIGENCE_NORMAL);
		Assert::AreEqual("Face30003", s_strAniTitle.c_str());
		p->GetPlayerFaceIcon(999, 1, EXIGENCE_NORMAL);
		Assert::AreEqual("Face10000001", s_strAniTitle.c_str());
		p->GetPlayerFaceIcon(-1002, 1, EXIGENCE_NORMAL);
		Assert::AreEqual("Face10001", s_strAniTitle.c_str());
		RoleDataDestroy();
	}

	TEST_METHOD(BattleAndBatchFiles)
	{
		RoleDataExCwd cwd;
		IRoleDataEx* p = Loaded(cwd);
		DeleteFileA("battleadd.ini");
		Assert::IsTrue(p->LoadBattleAdd("") == TRUE);
		BattleAddInfo* pBattle = p->GetBattleAddInfo();
		Assert::IsTrue(pBattle->dwNew == 1 && pBattle->dwRead == 0 && pBattle->dwTime != 0);
		DWORD dwStart = pBattle->dwTime;
		Assert::IsTrue(p->LoadBattleAdd("") == TRUE);
		Assert::IsTrue(pBattle->dwNew == 0 && pBattle->dwRead == 1 && pBattle->dwTime == dwStart);
		FILE* fp = fopen("battleadd.ini", "w");
		fputs("000100", fp);
		fclose(fp);
		Assert::IsTrue(p->LoadBattleAdd("") == TRUE);
		Assert::IsTrue(pBattle->dwNew == 1 && pBattle->dwRead == 1 && pBattle->dwTime == 100);
		char sz[32] = "";
		fp = fopen("battleadd.ini", "r");
		fgets(sz, sizeof(sz), fp);
		fclose(fp);
		Assert::AreEqual("000100", sz);

		DeleteFileA("batch.ini");
		Assert::IsTrue(p->LoadBatch("NULL") == TRUE);
		Assert::AreEqual(0, p->GetBatchAmount());
		p->SaveBatch(5);
		p->SaveBatch(6);
		p->SaveBatch(5);
		p->SaveBatch(0);
		Assert::AreEqual(2, p->GetBatchAmount());
		Assert::AreEqual((DWORD) 6, p->GetBatch(0));
		Assert::AreEqual((DWORD) 0, p->GetBatch(2));
		Assert::AreEqual((DWORD) 0, p->GetBatch(-1));
		Assert::IsTrue(p->LoadBatch("NULL") == TRUE);
		Assert::AreEqual(2, p->GetBatchAmount());
		Assert::AreEqual((DWORD) 5, p->GetBatch(1));
		for (DWORD i = 10; i < 22; i++)
			p->SaveBatch(i);
		Assert::AreEqual(10, p->GetBatchAmount());
		Assert::AreEqual((DWORD) 21, p->GetBatch(0));
		Assert::AreEqual((DWORD) 12, p->GetBatch(9));
		RoleDataDestroyEx();
	}
};
