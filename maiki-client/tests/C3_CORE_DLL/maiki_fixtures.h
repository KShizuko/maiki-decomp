#pragma once

#include <windows.h>
#include <stdio.h>
#include <string>
#include "CppUnitTest.h"
#include "c3_common.h"

struct C3DataFileIndex {
    DWORD uid;
    DWORD size;
    DWORD offset;
};

struct C3DataFileHeader {
    char magic[32];
    DWORD version;
    int number;
    C3DataFileHeader(int n) : version(1000), number(n) { memset(magic, 0, sizeof(magic)); strcpy_s(magic, "DawnPack.TqDigital"); }
};

namespace MaikiFixtures
{
    inline DWORD PackUid(const char* filename)
    {
        unsigned m[70];
        memset(m, 0, sizeof(m));
        int i;
        for (i = 0; filename[i]; i++) {
            char c = filename[i];
            if (c >= 'A' && c <= 'Z') c = c + 'a' - 'A';
            else if (c == '/') c = '\\';
            ((char*) m)[i] = c;
        }
        for (i = 0; i < 256 / 4 && m[i]; i++);
        m[i++] = 0x9BE74448, m[i++] = 0x66F42C48;
        unsigned v = 0xF4FA8928;
        __asm {
            mov esi, 0x37A8470E
            mov edi, 0x7758B42B
            xor ecx, ecx
        _loop:
            mov ebx, 0x267B0B11
            rol v, 1
            lea eax, m
            xor ebx, v
            mov eax, [eax + ecx * 4]
            mov edx, ebx
            xor esi, eax
            xor edi, eax
            add edx, edi
            or edx, 0x2040801
            and edx, 0xBFEF7FDF
            mov eax, esi
            mul edx
            adc eax, edx
            mov edx, ebx
            adc eax, 0
            add edx, esi
            or edx, 0x804021
            and edx, 0x7DFEFBFF
            mov esi, eax
            mov eax, edi
            mul edx
            add edx, edx
            adc eax, edx
            jnc _skip
            add eax, 2
        _skip:
            inc ecx
            mov edi, eax
            cmp ecx, i
            jnz _loop
            xor esi, edi
            mov v, esi
        }
        return v;
    }

    inline std::string Dir()
    {
        std::string f = __FILE__;
        return f.substr(0, f.find_last_of("\\/")) + "\\fixtures";
    }

    inline void WriteBlob(const std::string& path, const void* data, DWORD size)
    {
        HANDLE h = CreateFileA(path.c_str(), GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
        Microsoft::VisualStudio::CppUnitTestFramework::Assert::IsTrue(h != INVALID_HANDLE_VALUE, L"fixture write");
        DWORD w = 0;
        WriteFile(h, data, size, &w, 0);
        CloseHandle(h);
    }

    inline void* OpenC3(const char* name)
    {
        DWORD size = 0;
        void* f = Common_OpenRes(name, size, 1);
        if (f) Common_SeekRes(f, 16, SEEK_CUR);
        return f;
    }

    struct CwdGuard
    {
        char old[MAX_PATH];
        CwdGuard(const std::string& dir) { GetCurrentDirectoryA(MAX_PATH, old); SetCurrentDirectoryA(dir.c_str()); }
        ~CwdGuard() { SetCurrentDirectoryA(old); }
    };
}
