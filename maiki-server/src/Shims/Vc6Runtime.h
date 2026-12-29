#ifndef	VC6RUNTIME_H
#define	VC6RUNTIME_H

#include <stdlib.h>
#include <stdio.h>

inline void __cdecl MkVc6InvalidParameter(const wchar_t* , const wchar_t* , const wchar_t* ,
										  unsigned int , uintptr_t )
{
	*(volatile int*)0 = 0;
}

inline void MkInstallVc6Runtime()
{
	_set_invalid_parameter_handler(MkVc6InvalidParameter);
	_set_printf_count_output(1);
}

#endif
