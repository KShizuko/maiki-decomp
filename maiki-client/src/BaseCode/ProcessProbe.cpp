#include "ProcessProbe.h"
#include "MD5.h"
#include <stdio.h>
#include <string.h>
#include <new>
#include <io.h>

static_assert(sizeof(PROCESSENTRY32) == 0x128, "");
static_assert(sizeof(MODULEENTRY32) == 0x224, "");
static_assert(sizeof(THREADENTRY32) == 0x1C, "");

CProcessEnum::CProcessEnum()
{
	m_pProcesses	= NULL;
	m_pCurProcess	= NULL;
	m_pModules		= NULL;
	m_pCurModule	= NULL;
	m_hProcessSnap	= INVALID_HANDLE_VALUE;
	m_hModuleSnap	= INVALID_HANDLE_VALUE;

	m_hPsapi = LoadLibraryA("PSAPI");
	if (m_hPsapi)
	{
		m_dwCapacity	= 0x100;
		m_nProcesses	= 0;
		m_nModules		= 0;
		m_pEnumProcesses		= (ENUMPROCESSES)GetProcAddress(m_hPsapi, "EnumProcesses");
		m_pEnumProcessModules	= (ENUMPROCESSMODULES)GetProcAddress(m_hPsapi, "EnumProcessModules");
		m_pGetModuleFileNameEx	= (GETMODULEFILENAMEEX)GetProcAddress(m_hPsapi, "GetModuleFileNameExA");
	}
	m_hKernel = LoadLibraryA("Kernel32");
	if (m_hKernel)
	{
		m_process.dwSize	= sizeof(PROCESSENTRY32);
		m_module.dwSize		= sizeof(MODULEENTRY32);
		m_pCreateSnapshot	= (CREATESNAPSHOT)GetProcAddress(m_hKernel, "CreateToolhelp32Snapshot");
		m_pProcessFirst		= (PROCESSWALK)GetProcAddress(m_hKernel, "Process32First");
		m_pProcessNext		= (PROCESSWALK)GetProcAddress(m_hKernel, "Process32Next");
		m_pModuleFirst		= (MODULEWALK)GetProcAddress(m_hKernel, "Module32First");
		m_pModuleNext		= (MODULEWALK)GetProcAddress(m_hKernel, "Module32Next");
	}

	m_nMode = 0;
	int nAbility = this->GetAbility();
	if ((nAbility | 1) == nAbility)
		m_nMode = 1;
	if ((nAbility | 2) == nAbility)
		m_nMode = 2;
	if ((nAbility | 4) == nAbility)
		m_nMode += 4;
}

CProcessEnum::~CProcessEnum()
{
	if (m_pProcesses)
		delete[] m_pProcesses;
	if (m_pModules)
		delete[] m_pModules;
	if (m_hPsapi)
		FreeLibrary(m_hPsapi);
	if (m_hKernel)
		FreeLibrary(m_hKernel);
	if (m_hProcessSnap != INVALID_HANDLE_VALUE)
		CloseHandle(m_hProcessSnap);
	if (m_hModuleSnap != INVALID_HANDLE_VALUE)
		CloseHandle(m_hModuleSnap);
}

int CProcessEnum::GetAbility()
{
	int nAbility = 0;
	if (m_hPsapi && m_pEnumProcesses && m_pEnumProcessModules && m_pGetModuleFileNameEx)
		nAbility = 1;
	if (m_hKernel && m_pCreateSnapshot && m_pProcessNext && m_pModuleFirst && m_pModuleNext)
		nAbility += 2;
	return nAbility;
}

int CProcessEnum::SetMode(int nMode)
{
	int nAbility = this->GetAbility();
	if (nMode != 4 && (nAbility | nMode) == nAbility)
		m_nMode = nMode;
	return m_nMode;
}

int CProcessEnum::FirstProcess(CProcessInfo* pInfo)
{
	if (!m_nMode)
		return 0;
	if ((m_nMode | MODE_TOOLHELP) == m_nMode)
	{
		m_hProcessSnap = m_pCreateSnapshot(TH32CS_SNAPPROCESS, 0);
		if (m_hProcessSnap == INVALID_HANDLE_VALUE)
			return 0;
		if (!m_pProcessFirst(m_hProcessSnap, &m_process))
			return 0;
		pInfo->dwPid = m_process.th32ProcessID;
		strcpy(pInfo->szName, m_process.szExeFile);
		return 1;
	}

	if (m_pProcesses)
		delete[] m_pProcesses;
	m_pProcesses	= new DWORD[m_dwCapacity];
	m_pCurProcess	= m_pProcesses;
	DWORD dwNeeded = 0;
	BOOL bResult = m_pEnumProcesses(m_pProcesses, m_dwCapacity*4, &dwNeeded);
	if (dwNeeded >= m_dwCapacity*4)
	{
		m_dwCapacity += 0x100;
		return this->FirstProcess(pInfo);
	}
	if (!bResult)
		return 0;
	m_nProcesses = dwNeeded/4;
	return this->FillProcess(m_pProcesses[0], pInfo);
}

int CProcessEnum::NextProcess(CProcessInfo* pInfo)
{
	if (!m_nMode)
		return 0;
	pInfo->wReserved = 0;
	if ((m_nMode | MODE_TOOLHELP) == m_nMode)
	{
		if (!m_pProcessNext(m_hProcessSnap, &m_process))
			return 0;
		pInfo->dwPid = m_process.th32ProcessID;
		strcpy(pInfo->szName, m_process.szExeFile);
		return 1;
	}
	if (--m_nProcesses <= 0)
		return 0;
	m_pCurProcess++;
	this->FillProcess(*m_pCurProcess, pInfo);
	return 1;
}

int CProcessEnum::FirstModule(DWORD dwPid, CModuleInfo* pInfo)
{
	if (!m_nMode)
		return 0;
	if ((m_nMode | MODE_TOOLHELP) == m_nMode)
	{
		if (m_hModuleSnap != INVALID_HANDLE_VALUE)
			CloseHandle(m_hModuleSnap);
		m_hModuleSnap = m_pCreateSnapshot(TH32CS_SNAPMODULE, dwPid);
		if (!m_pModuleFirst(m_hModuleSnap, &m_module))
			return 0;
		pInfo->dwBase = (DWORD)m_module.modBaseAddr;
		strcpy(pInfo->szPath, m_module.szExePath);
		pInfo->dwImageBase = this->GetImageBase(dwPid, (DWORD)m_module.modBaseAddr);
		return 1;
	}

	if (m_pModules)
		delete[] m_pModules;
	m_pModules		= new HMODULE[m_dwCapacity];
	m_pCurModule	= m_pModules;
	DWORD dwNeeded = 0;
	HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, dwPid);
	if (!hProcess)
		return 0;
	BOOL bResult = m_pEnumProcessModules(hProcess, m_pModules, m_dwCapacity*4, &dwNeeded);
	CloseHandle(hProcess);
	if (dwNeeded >= m_dwCapacity*4)
	{
		m_dwCapacity += 0x100;
		return this->FirstModule(dwPid, pInfo);
	}
	if (!bResult)
		return 0;
	m_nModules = dwNeeded/4;
	return this->FillModule(dwPid, m_pCurModule[0], pInfo);
}

int CProcessEnum::FillProcess(DWORD dwPid, CProcessInfo* pInfo)
{
	pInfo->dwPid = dwPid;
	HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, dwPid);
	if (!hProcess)
	{
		strcpy(pInfo->szName, "N/A (security restriction)");
		return 1;
	}
	HMODULE hModule;
	DWORD dwNeeded;
	if (m_pEnumProcessModules(hProcess, &hModule, 4, &dwNeeded))
	{
		if (!m_pGetModuleFileNameEx(hProcess, hModule, pInfo->szName, 0x100))
			strcpy(pInfo->szName, "N/A (error)");
	}
	CloseHandle(hProcess);
	return 1;
}

int CProcessEnum::FillModule(DWORD dwPid, HMODULE hModule, CModuleInfo* pInfo)
{
	HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, dwPid);
	if (!hProcess)
		return 0;
	if (!m_pGetModuleFileNameEx(hProcess, hModule, pInfo->szPath, 0x100))
		strcpy(pInfo->szPath, "N/A (error)");
	pInfo->dwBase		= (DWORD)hModule;
	pInfo->dwImageBase	= this->GetImageBase(dwPid, (DWORD)hModule);
	CloseHandle(hProcess);
	return 1;
}

DWORD CProcessEnum::GetImageBase(DWORD dwPid, DWORD dwBase)
{
	if (!m_nMode)
		return 0;
	HANDLE hProcess = OpenProcess(PROCESS_VM_READ, FALSE, dwPid);
	if (!hProcess)
		return 0;

	IMAGE_DOS_HEADER	dos;
	IMAGE_NT_HEADERS32	nt;
	memset(&dos, 0, sizeof(dos));
	memset(&nt, 0, sizeof(nt));
	ReadProcessMemory(hProcess, (LPCVOID)dwBase, &dos, 0x40, NULL);
	if (dos.e_magic == IMAGE_DOS_SIGNATURE)
		ReadProcessMemory(hProcess, (LPCVOID)(dwBase + dos.e_lfanew), &nt, 0xF8, NULL);
	CloseHandle(hProcess);
	if (nt.Signature != IMAGE_NT_SIGNATURE)
		return 0;
	return nt.OptionalHeader.ImageBase;
}

void CCrc32::Init()
{
	for (int i = 0; i <= 255; i++)
	{
		unsigned long uValue = this->Reflect(i, 8) << 24;
		for (int j = 8; j != 0; j--)
			uValue = (uValue << 1) ^ ((uValue & 0x80000000) ? 0x04C11DB7 : 0);
		m_table[i] = this->Reflect(uValue, 32);
	}
}

unsigned long CCrc32::Calc(const unsigned char* pData, unsigned int uLen)
{
	unsigned long uCrc = 0xFFFFFFFF;
	for (unsigned int i = 0; i < uLen; i++)
		uCrc = (uCrc >> 8) ^ m_table[(uCrc & 0xFF) ^ pData[i]];
	return ~uCrc;
}

unsigned long CCrc32::Reflect(unsigned long uValue, char cBits)
{
	unsigned long uResult = 0;
	for (int i = 1; i < cBits + 1; i++)
	{
		if (uValue & 1)
			uResult |= 1UL << (cBits - i);
		uValue >>= 1;
	}
	return uResult;
}

bool ProbeParse(const char* pszSpec, ProbeSpec* pSpec)
{
	int nFlags = 0;
	int nResult = sscanf(pszSpec, "%08x", &nFlags);
	if (nResult == EOF || nResult == 0)
		return false;
	if (nFlags <= 1 || nFlags > 0x7FF)
		return false;
	const char* p = pszSpec + 8;

	std::bitset<11> flags(0);
	int nBit = 0;
	for (unsigned int uFlags = nFlags; uFlags != 0 && nBit < 11; uFlags >>= 1, nBit++)
	{
		if (uFlags & 1)
			flags.set(nBit, true);
	}
	pSpec->flags = flags;

	char szText[512];
	if (flags.test(_PROBE_NAME))
	{
		nResult = sscanf(p, "%s", szText);
		if (nResult == EOF || nResult == 0)
			return false;
		p += strlen(szText) + 1;
		pSpec->strName = szText;
	}
	if (flags.test(_PROBE_SUM))
	{
		nResult = sscanf(p, "%016I64x", &pSpec->i64Sum);
		if (nResult == EOF || nResult == 0)
			return false;
		p += 16;
	}
	if (flags.test(_PROBE_CRC))
	{
		nResult = sscanf(p, "%08x", &pSpec->dwCrc);
		if (nResult == EOF || nResult == 0)
			return false;
		p += 8;
	}
	if (flags.test(_PROBE_SIZE))
	{
		nResult = sscanf(p, "%08x", &pSpec->dwSize);
		if (nResult == EOF || nResult == 0)
			return false;
		p += 8;
	}
	if (flags.test(_PROBE_WINDOW))
	{
		nResult = sscanf(p, "%s", szText);
		if (nResult == EOF || nResult == 0)
			return false;
		pSpec->strDigest = szText;
	}
	return true;
}

unsigned __int64 ProbeSum(const unsigned char* pData, unsigned int uLen)
{
	unsigned __int64 i64Sum = 0;
	const unsigned char* p = pData;
	while ((unsigned int)(pData + uLen - p) > 8)
	{
		i64Sum += *(const unsigned __int64*)p;
		p += 8;
	}
	for (; p != pData + uLen; p++)
		i64Sum += *p;
	return i64Sum;
}

bool ProbeFile(const char* pszPath, DWORD* pCrc, DWORD* pSize, unsigned __int64* pSum)
{
	if (!pszPath)
		return false;
	FILE* fp = fopen(pszPath, "rb");
	if (!fp)
		return false;
	long nLength = _filelength(_fileno(fp));
	if (pSize)
		*pSize = nLength;

	unsigned char* pData = new (std::nothrow) unsigned char[nLength];
	if (!pData)
	{
		fclose(fp);
		return false;
	}
	if (fread(pData, 1, nLength, fp) < (size_t)nLength)
	{
		fclose(fp);
		delete[] pData;
		return false;
	}
	if (pCrc)
	{
		CCrc32 objCrc;
		objCrc.Init();
		*pCrc = objCrc.Calc(pData, nLength);
	}
	if (pSum)
		*pSum = ProbeSum(pData, nLength);
	fclose(fp);
	delete[] pData;
	return true;
}

static void ProbeReadWindow(HWND hWnd, ProbeWindow* pWindow)
{
	if (!pWindow || !hWnd || !IsWindow(hWnd))
		return;
	pWindow->hWnd = hWnd;
	RECT rect;
	GetWindowRect(hWnd, &rect);
	HWND hParent = GetParent(hWnd);
	if (hParent)
		ScreenToClient(hParent, (POINT*)&rect);
	pWindow->dwStyle	= GetWindowLongA(hWnd, GWL_STYLE);
	pWindow->nX			= rect.left;
	pWindow->nY			= rect.top;
	pWindow->nWidth		= rect.right - rect.left;
	pWindow->nHeight	= rect.bottom - rect.top;

	char szText[512] = "";
	GetClassNameA(hWnd, szText, 0x200);
	pWindow->strClass = szText;
	GetWindowTextA(hWnd, szText, 0x200);
	pWindow->strTitle = szText;
}

int ProbeWriteWindow(const ProbeSpec* pSpec, const ProbeWindow* pWindow, char* pBuf, unsigned int uSize)
{
	if (!pWindow)
		return 0;
	unsigned int uUsed = 0;
	char* p = pBuf;
	if (pSpec->flags.test(_PROBE_WNDCLASS))
	{
		strncpy(p, pWindow->strClass.c_str(), uSize);
		uUsed = strlen(p);
		p = pBuf + uUsed;
	}
	if (pSpec->flags.test(_PROBE_WNDTITLE))
	{
		strncpy(p, pWindow->strTitle.c_str(), uSize - uUsed);
		uUsed += strlen(p);
		p = pBuf + uUsed;
	}
	if (pSpec->flags.test(_PROBE_WNDPOS) && uSize - uUsed > 8)
	{
		((int*)p)[0] = pWindow->nX;
		((int*)p)[1] = pWindow->nY;
		uUsed += 8;
		p = pBuf + uUsed;
	}
	if (pSpec->flags.test(_PROBE_WNDSIZE) && uSize - uUsed > 8)
	{
		((int*)p)[0] = pWindow->nWidth;
		((int*)p)[1] = pWindow->nHeight;
		uUsed += 8;
		p = pBuf + uUsed;
	}
	if (pSpec->flags.test(_PROBE_WNDSTYLE) && uSize - uUsed > 4)
	{
		*(DWORD*)p = pWindow->dwStyle;
		uUsed += 4;
	}
	return uUsed;
}

static char s_szProbeBuffer[1000000];
static const char* ProbeDigestWindow(const ProbeSpec* pSpec, HWND hWnd)
{
	if (!hWnd || !IsWindow(hWnd))
		return NULL;

	std::vector<ProbeWindow*> setWindow;
	ProbeWindow* pWindow = new (std::nothrow) ProbeWindow;
	ProbeReadWindow(hWnd, pWindow);
	setWindow.push_back(pWindow);
	for (HWND hChild = GetWindow(hWnd, GW_CHILD); hChild; hChild = GetWindow(hChild, GW_HWNDNEXT))
	{
		pWindow = new (std::nothrow) ProbeWindow;
		ProbeReadWindow(hWnd, pWindow);
		setWindow.push_back(pWindow);
	}

	memset(s_szProbeBuffer, 0, sizeof(s_szProbeBuffer));
	int nUsed = 0;
	for (std::vector<ProbeWindow*>::iterator it = setWindow.begin(); it != setWindow.end(); it++)
	{
		if (*it)
			nUsed += ProbeWriteWindow(pSpec, *it, s_szProbeBuffer + nUsed, sizeof(s_szProbeBuffer) - nUsed);
	}

	CMD5 objUnused;
	std::string strDigest = MD5Digest(s_szProbeBuffer, nUsed);
	strcpy(s_szProbeBuffer, strDigest.c_str());

	for (std::vector<ProbeWindow*>::iterator it2 = setWindow.begin(); it2 != setWindow.end(); it2++)
		delete *it2;
	return s_szProbeBuffer;
}

static BOOL CALLBACK ProbeCollectWindow(HWND hWnd, LPARAM lParam)
{
	((std::vector<HWND>*)lParam)->push_back(hWnd);
	return TRUE;
}

static void ProbeCollectWindows(DWORD dwPid, std::vector<HWND>* pSetWindow)
{
	HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, dwPid);
	if (hSnap == INVALID_HANDLE_VALUE)
		return;
	THREADENTRY32 entry;
	entry.dwSize = sizeof(entry);
	if (hSnap && Thread32First(hSnap, &entry))
	{
		do
		{
			if (entry.th32OwnerProcessID == dwPid)
				EnumThreadWindows(entry.th32ThreadID, ProbeCollectWindow, (LPARAM)pSetWindow);
		}
		while (Thread32Next(hSnap, &entry));
	}
	CloseHandle(hSnap);
}

static char s_szProcessPath[260] = "unknown";
static const char* ProbeProcessPath(DWORD dwPid, bool bFull)
{
	HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, dwPid);
	if (hSnap == INVALID_HANDLE_VALUE)
		return NULL;

	CProcessEnum objEnum;
	CProcessInfo infoProcess;
	objEnum.SetMode(CProcessEnum::MODE_TOOLHELP);
	if (objEnum.FirstProcess(&infoProcess))
	{
		do
		{
			if (infoProcess.dwPid != dwPid)
				continue;
			if (!bFull)
			{
				strncpy(s_szProcessPath, infoProcess.szName, 0x103);
				CloseHandle(hSnap);
				return s_szProcessPath;
			}
			CProcessEnum objModules;
			objModules.SetMode(CProcessEnum::MODE_TOOLHELP);
			CModuleInfo infoModule;
			if (objModules.FirstModule(dwPid, &infoModule))
			{
				strncpy(s_szProcessPath, infoModule.szPath, 0x103);
				CloseHandle(hSnap);
				return s_szProcessPath;
			}
		}
		while (objEnum.NextProcess(&infoProcess));
	}
	CloseHandle(hSnap);
	return NULL;
}

static const char* ProbeFileName(const char* pszPath)
{
	if (!pszPath)
		return NULL;
	const char* p = strrchr(pszPath, '\\');
	return p ? p + 1 : NULL;
}

struct ProbeEntry
{
	char						szPath[260];
	CProcessInfo				info;
	std::vector<THREADENTRY32>	setThread;

	ProbeEntry() {}
	ProbeEntry(const ProbeEntry& other) : info(other.info), setThread(other.setThread) { strncpy(szPath, other.szPath, 0x103); }
	ProbeEntry& operator=(const ProbeEntry& other)
	{
		strncpy(szPath, other.szPath, 0x103);
		info = other.info;
		setThread = other.setThread;
		return *this;
	}
};

struct ProbeProcessSet
{
	char					szName[260];
	std::vector<ProbeEntry>	setEntry;
};

static bool ProbeFindProcesses(const char* pszName, ProbeProcessSet* pSet)
{
	CProcessEnum objEnum;
	objEnum.SetMode(CProcessEnum::MODE_TOOLHELP);
	strncpy(pSet->szName, pszName, 0x103);
	char szPath[260];
	memset(szPath, 0, sizeof(szPath));
	CProcessInfo infoProcess;
	if (!objEnum.FirstProcess(&infoProcess))
		return true;
	do
	{
		if (0 != _stricmp(pszName, infoProcess.szName))
			continue;

		ProbeEntry entry;
		memcpy(entry.info.szName, infoProcess.szName, sizeof(entry.info.szName));
		entry.info.dwPid		= infoProcess.dwPid;
		entry.info.wReserved	= infoProcess.wReserved;

		CProcessEnum objModules;
		objModules.SetMode(CProcessEnum::MODE_TOOLHELP);
		CModuleInfo infoModule;
		if (objModules.FirstModule(infoProcess.dwPid, &infoModule))
			strncpy(szPath, infoModule.szPath, 0x103);
		memcpy(entry.szPath, szPath, sizeof(entry.szPath));

		HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, infoProcess.dwPid);
		if (hSnap == INVALID_HANDLE_VALUE)
			continue;
		THREADENTRY32 thread;
		memset(&thread, 0, sizeof(thread));
		thread.dwSize = sizeof(thread);
		if (Thread32First(hSnap, &thread))
		{
			do
			{
				if (thread.th32OwnerProcessID == infoProcess.dwPid)
					entry.setThread.push_back(thread);
			}
			while (Thread32Next(hSnap, &thread));
		}
		CloseHandle(hSnap);
		pSet->setEntry.push_back(entry);
	}
	while (objEnum.NextProcess(&infoProcess));
	return true;
}

static bool ProbeMatch(const ProbeSpec* pSpec, DWORD dwPid, const ProbeEntry* pEntry)
{
	const char* pszPath = pEntry ? pEntry->szPath : ProbeProcessPath(dwPid, true);
	if (!pszPath)
		return false;

	DWORD dwSize = 0, dwCrc = 0;
	unsigned __int64 i64Sum = 0;
	if (!ProbeFile(pszPath,
					pSpec->flags.test(_PROBE_CRC) ? &dwCrc : NULL,
					pSpec->flags.test(_PROBE_SIZE) ? &dwSize : NULL,
					pSpec->flags.test(_PROBE_SUM) ? &i64Sum : NULL))
		return false;

	const char* pszFile = ProbeFileName(pszPath);
	bool bMatch = pSpec->flags.test(_PROBE_NAME) ? 0 == _stricmp(pszFile, pSpec->strName.c_str()) : true;
	bMatch = bMatch && (pSpec->flags.test(_PROBE_SIZE) ? dwSize == pSpec->dwSize : true);
	bMatch = bMatch && (pSpec->flags.test(_PROBE_CRC) ? dwCrc == pSpec->dwCrc : true);
	bMatch = bMatch && (pSpec->flags.test(_PROBE_SUM) ? i64Sum == pSpec->i64Sum : true);
	if (!bMatch || !pSpec->flags.test(_PROBE_WINDOW))
		return bMatch;

	std::vector<HWND> setWindow;
	ProbeCollectWindows(dwPid, &setWindow);
	for (std::vector<HWND>::iterator it = setWindow.begin(); it != setWindow.end(); it++)
	{
		const char* pszDigest = ProbeDigestWindow(pSpec, *it);
		if (pszDigest && 0 == strcmp(pSpec->strDigest.c_str(), pszDigest))
			return true;
	}
	return false;
}

static bool ProcessProbeSpec(const char* pszSpec)
{
	ProbeSpec spec;
	if (!ProbeParse(pszSpec, &spec))
		return false;

	if (spec.flags.test(_PROBE_NAME))
	{
		ProbeProcessSet objSet;
		if (!ProbeFindProcesses(spec.strName.c_str(), &objSet))
			return false;
		for (std::vector<ProbeEntry>::iterator it = objSet.setEntry.begin(); it != objSet.setEntry.end(); it++)
		{
			if (ProbeMatch(&spec, it->info.dwPid, &*it))
				return true;
		}
		return false;
	}

	PROCESSENTRY32 entry;
	memset(&entry, 0, sizeof(entry));
	HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hSnap == INVALID_HANDLE_VALUE)
		return false;
	entry.dwSize = sizeof(entry);
	if (Process32First(hSnap, &entry))
	{
		do
		{
			if (ProbeMatch(&spec, entry.th32ProcessID, NULL))
			{
				CloseHandle(hSnap);
				return true;
			}
		}
		while (Process32Next(hSnap, &entry));
	}
	CloseHandle(hSnap);
	return false;
}

bool ProcessProbe(const char* pszSpec)
{
	return ProcessProbeSpec(pszSpec);
}
