#if !defined(MK_PROCESSPROBE_H__INCLUDED_)
#define MK_PROCESSPROBE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <windows.h>
#include <tlhelp32.h>
#include <bitset>
#include <string>
#include <vector>

class CProcessInfo
{
public:
	CProcessInfo() : dwPid(0), wReserved(0) {}
	virtual ~CProcessInfo() {}

	char	szName[256];
	DWORD	dwPid;
	WORD	wReserved;
};

class CModuleInfo
{
public:
	CModuleInfo() : dwBase(0), dwImageBase(0) {}
	virtual ~CModuleInfo() {}

	char	szPath[256];
	DWORD	dwBase;
	DWORD	dwImageBase;
};

class CProcessEnum
{
	friend struct ProcessEnumProbe;
public:
	enum { MODE_PSAPI = 1, MODE_TOOLHELP = 2 };

	CProcessEnum();
	virtual ~CProcessEnum();

	int		GetAbility();
	int		SetMode(int nMode);
	int		FirstProcess(CProcessInfo* pInfo);
	int		NextProcess(CProcessInfo* pInfo);
	int		FirstModule(DWORD dwPid, CModuleInfo* pInfo);

private:
	int		FillProcess(DWORD dwPid, CProcessInfo* pInfo);
	int		FillModule(DWORD dwPid, HMODULE hModule, CModuleInfo* pInfo);
	DWORD	GetImageBase(DWORD dwPid, DWORD dwBase);

	typedef BOOL	(WINAPI *ENUMPROCESSES)(DWORD*, DWORD, DWORD*);
	typedef BOOL	(WINAPI *ENUMPROCESSMODULES)(HANDLE, HMODULE*, DWORD, DWORD*);
	typedef DWORD	(WINAPI *GETMODULEFILENAMEEX)(HANDLE, HMODULE, char*, DWORD);
	typedef HANDLE	(WINAPI *CREATESNAPSHOT)(DWORD, DWORD);
	typedef BOOL	(WINAPI *PROCESSWALK)(HANDLE, PROCESSENTRY32*);
	typedef BOOL	(WINAPI *MODULEWALK)(HANDLE, MODULEENTRY32*);

	int			m_nMode;
	HMODULE		m_hPsapi;
	DWORD		m_dwCapacity;
	DWORD*		m_pProcesses;
	DWORD*		m_pCurProcess;
	int			m_nProcesses;
	int			m_nModules;
	HMODULE*	m_pModules;
	HMODULE*	m_pCurModule;
	ENUMPROCESSES		m_pEnumProcesses;
	ENUMPROCESSMODULES	m_pEnumProcessModules;
	GETMODULEFILENAMEEX	m_pGetModuleFileNameEx;
	HANDLE		m_hProcessSnap;
	HANDLE		m_hModuleSnap;
	HMODULE		m_hKernel;
	PROCESSENTRY32	m_process;
	MODULEENTRY32	m_module;
	CREATESNAPSHOT	m_pCreateSnapshot;
	PROCESSWALK		m_pProcessFirst;
	PROCESSWALK		m_pProcessNext;
	MODULEWALK		m_pModuleFirst;
	MODULEWALK		m_pModuleNext;
};

class CCrc32
{
public:
	void			Init();
	unsigned long	Calc(const unsigned char* pData, unsigned int uLen);
	unsigned long	Reflect(unsigned long uValue, char cBits);

private:
	unsigned long	m_table[256];
};

enum
{
	_PROBE_NAME		= 1,
	_PROBE_SUM		= 2,
	_PROBE_CRC		= 3,
	_PROBE_SIZE		= 4,
	_PROBE_WINDOW	= 5,
	_PROBE_WNDCLASS	= 6,
	_PROBE_WNDTITLE	= 7,
	_PROBE_WNDPOS	= 8,
	_PROBE_WNDSIZE	= 9,
	_PROBE_WNDSTYLE	= 10,
};

struct ProbeSpec
{
	ProbeSpec() : flags(0), dwSize(0), dwCrc(0), i64Sum(0) {}

	std::bitset<11>	flags;
	std::string		strName;
	DWORD			dwSize;
	DWORD			dwCrc;
	unsigned __int64	i64Sum;
	std::string		strDigest;
};

struct ProbeWindow
{
	ProbeWindow() : nX(0), nY(0), nWidth(0), nHeight(0), dwStyle(0), hWnd(NULL) {}

	std::string	strClass;
	std::string	strTitle;
	int			nX;
	int			nY;
	int			nWidth;
	int			nHeight;
	DWORD		dwStyle;
	HWND		hWnd;
};

bool		ProbeParse		(const char* pszSpec, ProbeSpec* pSpec);
unsigned __int64	ProbeSum(const unsigned char* pData, unsigned int uLen);
bool		ProbeFile		(const char* pszPath, DWORD* pCrc, DWORD* pSize, unsigned __int64* pSum);
int			ProbeWriteWindow(const ProbeSpec* pSpec, const ProbeWindow* pWindow, char* pBuf, unsigned int uSize);
bool		ProcessProbe	(const char* pszSpec);

#endif
