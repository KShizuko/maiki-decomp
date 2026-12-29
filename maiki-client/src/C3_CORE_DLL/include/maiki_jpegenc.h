#pragma once

#include <windows.h>

BOOL Maiki_JpegEncode24 ( const char *lpJpegName, DWORD dwWidth, DWORD dwHeight, const unsigned char *lpRows, BOOL bBgr, DWORD dwQuality );
