#include <stdio.h>
#include <string.h>
#include "BaseFunc.h"
#include "GameInput.h"

typedef struct
{
	int		nVKey;
	char	cUppercaseChar;
	char	cLowercaseChar;
}CharMapInfo;

const int MAX_CHARMAP = 50;
#define GAMEINPUT_CHARMAP \
{ \
	{GI_1, '1', '1'}, \
	{GI_2, '2', '2'}, \
	{GI_3, '3', '3'}, \
	{GI_4, '4', '4'}, \
	{GI_5, '5', '5'}, \
	{GI_6, '6', '6'}, \
	{GI_7, '7', '7'}, \
	{GI_8, '8', '8'}, \
	{GI_9, '9', '9'}, \
	{GI_0, '0', '0'}, \
 \
	{GI_NUM1, '1', '1'}, \
	{GI_NUM2, '2', '2'}, \
	{GI_NUM3, '3', '3'}, \
	{GI_NUM4, '4', '4'}, \
	{GI_NUM5, '5', '5'}, \
	{GI_NUM6, '6', '6'}, \
	{GI_NUM7, '7', '7'}, \
	{GI_NUM8, '8', '8'}, \
	{GI_NUM9, '9', '9'}, \
	{GI_NUM0, '0', '0'}, \
 \
	{GI_A, 'A', 'a'}, \
	{GI_B, 'B', 'b'}, \
	{GI_C, 'C', 'c'}, \
	{GI_D, 'D', 'd'}, \
	{GI_E, 'E', 'e'}, \
	{GI_F, 'F', 'f'}, \
	{GI_G, 'G', 'g'}, \
	{GI_H, 'H', 'h'}, \
	{GI_I, 'I', 'i'}, \
	{GI_J, 'J', 'j'}, \
	{GI_K, 'K', 'k'}, \
	{GI_L, 'L', 'l'}, \
	{GI_M, 'M', 'm'}, \
	{GI_N, 'N', 'n'}, \
	{GI_O, 'O', 'o'}, \
	{GI_P, 'P', 'p'}, \
	{GI_Q, 'Q', 'q'}, \
	{GI_R, 'R', 'r'}, \
	{GI_S, 'S', 's'}, \
	{GI_T, 'T', 't'}, \
	{GI_U, 'U', 'u'}, \
	{GI_V, 'V', 'v'}, \
	{GI_W, 'W', 'w'}, \
	{GI_X, 'X', 'x'}, \
	{GI_Y, 'Y', 'y'}, \
	{GI_Z, 'Z', 'z'}, \
	{0x0C, '_', '-'}, \
	{0x34, '.', '.'}, \
	{0x53, '.', '.'}, \
	{0x4A, '-', '-'}, \
}

CGameInput::CGameInput()
{
	m_pDI = NULL;
	m_pKeyboard = NULL;
	m_hWnd = NULL;
	m_dwDelay = 0;
	m_dwBeginDelay = ::TimeGet();
	memset(m_szCmd, 0, sizeof(m_szCmd));
}

CGameInput::~CGameInput()
{
	this->Destroy();
}
void CGameInput::Create(HINSTANCE hInst, HWND hWnd)
{
	if(!hWnd)
		return;
	m_hWnd = hWnd;
    if(FAILED(DirectInput8Create(hInst, 0x0800,
                                         IID_IDirectInput8, (VOID**)&m_pDI, NULL)))
        return;

    if(FAILED(m_pDI->CreateDevice(GUID_SysKeyboard, &m_pKeyboard, NULL)))
        return;

    if(FAILED(m_pKeyboard->SetDataFormat(&c_dfDIKeyboard)))
        return;

	DWORD dwCoopFlags = DISCL_EXCLUSIVE;
	dwCoopFlags |= DISCL_FOREGROUND;

	HRESULT hr = m_pKeyboard->SetCooperativeLevel(hWnd, dwCoopFlags);
	if(hr == DIERR_INVALIDPARAM )
		return;
	else if(hr == DIERR_NOTINITIALIZED )
		return;
	else if(hr == E_HANDLE)
		return;
	m_pKeyboard->Acquire();
}
void CGameInput::Destroy()
{
    if( m_pKeyboard )
        m_pKeyboard->Unacquire();
    if(m_pKeyboard)
	{
		m_pKeyboard->Release();
		m_pKeyboard = NULL;
	}
	if(m_pDI)
	{
		m_pDI->Release();
		m_pDI = NULL;
	}
}
template<int N> unsigned char CGameInput::GetKeyT(int nIndex, BOOL bRand)
{
	if(IsBusy())
		return 0;
    HRESULT hr;
    if(NULL == m_pKeyboard)
        return 0;

	memcpy(&m_oldDiks, &m_diks, sizeof(m_diks));

    ZeroMemory(&m_diks, sizeof(m_diks));
	if(m_szCmd[0] != 0 && strcmp(m_szCmd, "backspace") == 0)
	{
		memset(m_szCmd, 0, sizeof(m_szCmd));
		m_diks[GI_BACKSPACE] = 0x80;
		return 0;
	}
    hr = m_pKeyboard->GetDeviceState(sizeof(m_diks), &m_diks);
	if(bRand)
		return (unsigned char)m_objRand.Random(0x80);

    if(FAILED(hr))
    {
        hr = m_pKeyboard->Acquire();
        while( hr == DIERR_INPUTLOST )
            hr = m_pKeyboard->Acquire();
        return 0;
    }

	for(int i = 0; i < 256; i ++)
	{
		if((m_diks[i] & 0x80) && !(m_oldDiks[i] & 0x80))
		{
			if(nIndex != N)
				return 0;
			if(this->CheckKey(i))
				return i;
		}
	}

	if(m_diks[GI_CAPSLOCK]  & 0x80)
	{
		this->CapsLock();
	}
	return 0;
}
BOOL CGameInput::CheckKey(unsigned char ucKey)
{
	if(ucKey >= GI_1 && ucKey <= GI_0)
		return true;

	if(ucKey >= GI_NUM7 && ucKey <= GI_NUM9)
		return true;
	if(ucKey >= GI_NUM4 && ucKey <= GI_NUM6)
		return true;
	if(ucKey >= GI_NUM1 && ucKey <= GI_NUM0)
		return true;

	if(ucKey >= GI_Q && ucKey <= GI_P)
		return true;
	if(ucKey >= GI_A && ucKey <= GI_L)
		return true;
	if(ucKey >= GI_Z && ucKey <= GI_M)
		return true;
	if(ucKey == 0x0C || ucKey == 0x34 || ucKey == GI_NUMDEL || ucKey == 0x4A)
		return true;
	return false;
}
void CGameInput::CapsLock()
{
	  m_pKeyboard->Unacquire();
      keybd_event( VK_CAPITAL,
                      GI_CAPSLOCK,
                      KEYEVENTF_EXTENDEDKEY | 0,
                      0 );

       keybd_event( VK_CAPITAL,
                      GI_CAPSLOCK,
                      KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP,
                      0);
	  m_pKeyboard->Acquire();
}
BOOL CGameInput::IsUppercase()
{
	BOOL bShift = false;
	if(this->TestKey(GI_LSHIFT) || this->TestKey(GI_RSHIFT))
		bShift = true;
	unsigned short usState = ::GetKeyState(VK_CAPITAL);

	if((usState&0x00ff) && !bShift)
		return true;
	if(!(usState&0x00ff) && bShift)
		return true;
	return false;
}

void CGameInput::StartBusy(DWORD dwTime)
{
	m_dwBeginDelay = ::TimeGet();
	m_dwDelay = dwTime;
}
BOOL CGameInput::IsBusy()
{
	if(::TimeGet() - m_dwBeginDelay < m_dwDelay)
		return true;
	return false;
}
BOOL CGameInput::TestKey(int nKey)
{
	if(nKey > 256)
		return false;
	if(nKey == GI_TABLE)
		return ((m_diks[nKey] & 0x80)  && !(m_oldDiks[nKey] & 0x80));
	return m_diks[nKey] & 0x80;
}

void CGameInputStr::Init(HINSTANCE hInst, HWND hWnd, int nMaxLength, BOOL bMask)
{
	m_strText.SetString("");
	memset(m_szStr, 0, sizeof(m_szStr));
	m_objGameInput.Create(hInst, hWnd);
	m_nMaxLength = nMaxLength;
	if(m_nMaxLength > 255)
		m_nMaxLength = 255;
	m_nCursorPos = 0;
	m_ucOldChar = 0;
	m_bRepeat = false;
	m_bBackSpaceRepate = false;
	m_bDelRepate = false;
	m_bArrowRepate = false;
	m_bMask = bMask;
	m_nMaxLength = nMaxLength;
	m_bEncode = true;
	m_bRandKey = false;
	m_bUppercase = false;
	memset(m_ucKey, 0, sizeof(m_ucKey));
}
void CGameInputStr::ResetKey(const char* pszKey)
{
	memset(m_ucKey, 0, sizeof(m_ucKey));
	int nLength = strlen(pszKey);
	int nSum = 0;
	for(int i = 0; i < nLength; i ++)
		nSum += pszKey[i];
	srand(nSum);
	for(unsigned int j = 0; j < 16; j ++)
		m_ucKey[j] = rand() % 256;
}
BOOL CGameInputStr::Process(int &nSelectBegin, int &nSelectEnd, BOOL bRandKey)
{
	unsigned char ucKey = 0;
	DWORD dwRand = m_strText.Random(4);
	if(m_bKeySet)
		this->ResetKey(m_szStr);
	m_bUppercase = m_objGameInput.IsUppercase();
	switch(dwRand)
	{
	case 0:
		ucKey = m_objGameInput.GetKeyT<0>(0, m_bRandKey | bRandKey);
		break;
	case 1:
		ucKey = m_objGameInput.GetKeyT<1>(1, m_bRandKey | bRandKey);
		break;
	case 2:
		ucKey = m_objGameInput.GetKeyT<2>(2, m_bRandKey | bRandKey);
		break;
	case 3:
		ucKey = m_objGameInput.GetKeyT<3>(3, m_bRandKey | bRandKey);
		break;
	}
	m_nCursorPos = nSelectBegin;

	if(ucKey == 0)
	{
		m_bRepeat = false;
	}

	if(ucKey != 0 && m_ucOldChar == ucKey && !bRandKey)
	{
		if(!m_bRepeat)
		{
			m_bRepeat = true;
			m_dwRepeat = ::TimeGet();
			return false;
		}
		else
		{
			if(::TimeGet() - m_dwRepeat > KEYREPEAT_INTERVAL)
			{
				m_bRepeat = false;
			}
			else
			{
				return false;
			}
		}
	}
	if(ucKey != 0)
	{
		m_bRepeat = false;
		m_ucOldChar = ucKey;
	}
	if(nSelectBegin > nSelectEnd)
	{
		int nExchange = nSelectBegin;
		nSelectBegin = nSelectEnd;
		nSelectEnd = nExchange;
	}
	if((nSelectEnd - nSelectBegin != 0)&& !m_objGameInput.TestKey(GI_LARROW) && !m_objGameInput.TestKey(GI_RARROW))
	{
		if((ucKey != 0) ||
			m_objGameInput.TestKey(GI_BACKSPACE) ||
			m_objGameInput.TestKey(GI_DEL) ||
			m_objGameInput.TestKey(GI_NUMDEL))
		{
			m_bBackSpaceRepate = true;
			m_dwBackSpaceRepeat = ::TimeGet();

			m_bDelRepate = true;
			m_dwDelRepeat = ::TimeGet();

			m_strTemp.Copy(m_strText);
			int nLength = (int)m_strText.GetLength();
			int nTempIndex = 0;

			for(int i = 0; i < nLength+1; i ++)
			{
				if(i>=nSelectEnd || i<nSelectBegin)
				{
					m_strTemp.SetAt(nTempIndex, m_strText.GetAt(i));
					nTempIndex ++;
				}
			}
			m_strText.Copy(m_strTemp);
			nSelectEnd = nSelectBegin;
			if(ucKey == 0)
				return true;
		}
	}
	else
	{
		if(m_objGameInput.TestKey(GI_BACKSPACE) && nSelectBegin != 0)
		{
			if(!m_bBackSpaceRepate)
			{
				m_bBackSpaceRepate = true;
				m_dwBackSpaceRepeat = ::TimeGet();
			}
			else
			{
				if(::TimeGet() - m_dwBackSpaceRepeat < KEYREPEAT_INTERVAL)
				{
					return false;
				}
			}
			int nLength = (int)m_strText.GetLength();
			m_strTemp.Copy(m_strText);
			int nTempIndex = 0;
			for(int i = 0; i < nLength+1; i ++)
			{
				if(i != nSelectBegin-1)
				{
					m_strTemp.SetAt(nTempIndex, m_strText.GetAt(i));
					nTempIndex ++;
				}
			}
			m_strText.Copy(m_strTemp);
			m_bBackSpaceRepate = true;
			m_dwBackSpaceRepeat = ::TimeGet();
			nSelectBegin --;
			nSelectEnd --;
			return true;
		}
		else
		{
			if(!bRandKey)
				m_bBackSpaceRepate = false;
		}

		if(m_objGameInput.TestKey(GI_DEL) || m_objGameInput.TestKey(GI_NUMDEL))
		{
			if(nSelectBegin != (int)m_strText.GetLength())
			{
				if(!m_bDelRepate)
				{
					m_bDelRepate = true;
					m_dwDelRepeat = ::TimeGet();
				}
				else
				{
					if(::TimeGet() - m_dwDelRepeat < KEYREPEAT_INTERVAL)
					{
						return false;
					}
				}
				int nLength = (int)m_strText.GetLength();
				m_strTemp.Copy(m_strText);
				int nTempIndex = 0;
				for(int i = 0; i < nLength+1; i ++)
				{
					if(i !=  nSelectBegin)
					{
						m_strTemp.SetAt(nTempIndex, m_strText.GetAt(i));
						nTempIndex ++;
					}
				}
				m_strText.Copy(m_strTemp);
				m_bDelRepate = true;
				m_dwDelRepeat = ::TimeGet();
				return true;
			}

		}
		else
		{
			if(!bRandKey)
				m_bDelRepate = false;
		}

		if(m_objGameInput.TestKey(GI_LARROW) || m_objGameInput.TestKey(GI_RARROW))
		{
			if(!m_bArrowRepate)
			{
				m_bArrowRepate = true;
				m_dwArrowRepate = ::TimeGet();
			}
			else
			{
				if(::TimeGet() - m_dwArrowRepate < KEYREPEAT_INTERVAL)
				{
					return false;
				}
			}
			if(m_objGameInput.TestKey(GI_LARROW))
			{
				nSelectBegin --;
				if(!m_objGameInput.TestKey(GI_LSHIFT) && !m_objGameInput.TestKey(GI_RSHIFT))
					nSelectEnd = nSelectBegin;
			}
			else
			{
				nSelectEnd++;
				if(!m_objGameInput.TestKey(GI_LSHIFT) && !m_objGameInput.TestKey(GI_RSHIFT))
					nSelectBegin = nSelectEnd;
			}
			m_bArrowRepate = true;
			m_dwArrowRepate = ::TimeGet();
			return true;
		}
		else
		{
			if(!bRandKey)
				m_bArrowRepate = false;
		}
	}

	if(m_ucOldChar!= 0 && !m_objGameInput.TestKey(m_ucOldChar))
		m_ucOldChar = 0;
	if(m_objGameInput.m_szCmd[0] != 0)
	{
		int nLength = (int)m_strText.GetLength();
		if(nLength >= m_nMaxLength)
			return 0x9999;
		char cChar = m_objGameInput.m_szCmd[0];
		m_strTemp.Copy(m_strText);
		for(int i = 0; i < nLength+1; i ++)
		{
			if(i < nSelectBegin)
				m_strTemp.SetAt(i, m_strText.GetAt(i));
			if(i == nSelectBegin)
			{
				if(m_bKeySet)
					m_strTemp.SetAt(i, this->Key2CharT<0>(m_szStr, cChar, 0));
				else
					m_strTemp.SetAt(i, cChar);
				m_strTemp.SetAt(i+1, m_strText.GetAt(i));
			}
			if(i > nSelectBegin)
				m_strTemp.SetAt(i+1, m_strText.GetAt(i));
		}
		m_strText.Copy(m_strTemp);
		m_strText.SetAt(nLength+2, '\0');
		m_objGameInput.m_szCmd[0] = 0;
	}
	else
	{
		if(ucKey == 0)
			return false;
		if((int)m_strText.GetLength() >= m_nMaxLength)
			return 0x9999;
		char cRet = 0;
		switch(m_strText.Random(4))
		{
		case 0:
			cRet = this->InsertKeyT<0>(ucKey, nSelectBegin, 0);
			break;
		case 1:
			cRet = this->InsertKeyT<1>(ucKey, nSelectBegin, 1);
			break;
		case 2:
			cRet = this->InsertKeyT<2>(ucKey, nSelectBegin, 2);
			break;
		case 3:
			cRet = this->InsertKeyT<3>(ucKey, nSelectBegin, 3);
			break;
		}
		if(cRet == 0)
			return true;
	}

	m_objGameInput.StartBusy(30);
	nSelectBegin = nSelectBegin+1;
	nSelectEnd = nSelectBegin;
	return true;
}
template<int N> char CGameInputStr::InsertKeyT(unsigned char ucKey, int& nSelectBegin, int nIndex)
{
	int nLength = (int)m_strText.GetLength();
	if(nIndex != N)
		ucKey = 0;
	m_strTemp.Copy(m_strText);
	for(int i = 0; i < nLength+1; i ++)
	{
		if(i < nSelectBegin)
			m_strTemp.SetAt(i, m_strText.GetAt(i));
		if(i == nSelectBegin)
		{
			if(m_bKeySet)
			{
				char cChar = 0;
				switch(m_strText.Random(4))
				{
				case 0:
					cChar = this->Key2CharT<0>(m_szStr, ucKey, 0);
					break;
				case 1:
					cChar = this->Key2CharT<1>(m_szStr, ucKey, 1);
					break;
				case 2:
					cChar = this->Key2CharT<2>(m_szStr, ucKey, 2);
					break;
				case 3:
					cChar = this->Key2CharT<3>(m_szStr, ucKey, 3);
					break;
				}
				ucKey = 0;
				if(cChar == 0)
					return 0;
				m_strTemp.SetAt(i, cChar);
			}
			else
			{
				char cChar = this->Key2Char(ucKey);
				if(cChar == 0)
					return 0;
				m_strTemp.SetAt(i, cChar);
			}
			m_strTemp.SetAt(i+1, m_strText.GetAt(i));
		}
		if(i > nSelectBegin)
			m_strTemp.SetAt(i+1, m_strText.GetAt(i));
	}
	m_strText.Copy(m_strTemp);
	m_strText.SetAt(nLength+2, '\0');
	return 1;
}
char* CGameInputStr::GetStr()
{
	return m_strText.GetString();
}
void CGameInputStr::Destroy()
{
	m_strText.SetString("");
	memset(m_szStr, 0, sizeof(m_szStr));
	m_objGameInput.Destroy();
}
char CGameInputStr::Key2Char(unsigned char ucKey)
{
	CharMapInfo infoCharMap[MAX_CHARMAP] = GAMEINPUT_CHARMAP;
	for(int i = 0; i < MAX_CHARMAP; i++)
	{
		if(infoCharMap[i].nVKey == ucKey)
		{
			if(m_bUppercase)
				return infoCharMap[i].cUppercaseChar;
			else
				return infoCharMap[i].cLowercaseChar;
		}
	}
	return 0;
}
template<int N> char CGameInputStr::Key2CharT(const char* pszKey, unsigned char ucKey, int nIndex)
{
	if(!m_bEncode)
		return this->Key2Char(ucKey);
	if(nIndex != N)
		ucKey = 0;
	unsigned char ucPair[256][2];
	int i;
	for(i = 0; i < 256; i ++)
	{
		ucPair[i][0] = 0;
		ucPair[i][1] = 0;
	}
	for(i = 1; i < 256; i ++)
	{
		ucPair[i][0] = i;
		ucPair[i][1] = m_ucKey[i & 0x0F] ^ i;
	}
	for(i = 1; i < 256; i ++)
	{
		for(int j = i; j < 256; j ++)
		{
			if(ucPair[i][1] < ucPair[j][1])
			{
				unsigned char ucFirst = ucPair[j][0];
				unsigned char ucSecond = ucPair[j][1];
				ucPair[j][1] = ucPair[i][1];
				ucPair[j][0] = ucPair[i][0];
				ucPair[i][1] = ucSecond;
				ucPair[i][0] = ucFirst;
			}
		}
	}
	if(m_bUppercase && ucKey < 0x80)
		ucKey += 0x80;
	for(i = 1; i < 256; i ++)
	{
		if(ucKey == ucPair[i][0])
		{
			for(int k = 0; k < 256; k ++)
			{
				ucPair[k][0] = 0;
				ucPair[k][1] = 0;
			}
			return (char)i;
		}
	}
	for(i = 0; i < 256; i ++)
	{
		ucPair[i][0] = 0;
		ucPair[i][1] = 0;
	}
	return 0;
}
unsigned char CGameInputStr::Char2Key(char cChar)
{
	CharMapInfo infoCharMap[MAX_CHARMAP] = GAMEINPUT_CHARMAP;
	for(int i = 0; i < MAX_CHARMAP; i++)
	{
		if(infoCharMap[i].cUppercaseChar == cChar)
			return infoCharMap[i].nVKey + 0x80;
		if(infoCharMap[i].cLowercaseChar == cChar)
			return infoCharMap[i].nVKey;
	}
	return 0;
}
BOOL CGameInputStr::SetStr(CEncryptString& str, const char* pszKey)
{
	if(pszKey)
	{
		m_bKeySet = true;
		if(strcmp(pszKey, m_szStr) != 0)
		{
			m_strText.SetString("");
			strcpy(m_szStr, pszKey);
			return false;
		}
		strcpy(m_szStr, pszKey);
	}
	else
		m_bKeySet = false;
	m_strText.Copy(str);
	return true;
}
