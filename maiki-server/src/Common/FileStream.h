#ifndef FILESTREAM_H
#define FILESTREAM_H

#include <stdio.h>

struct FILE_STREAM
{
	int		(*seek)		(FILE_STREAM* context, int offset, int whence);
	int		(*read)		(FILE_STREAM* context, void* ptr, int size, int maxnum);
	int		(*write)	(FILE_STREAM* context, const void* ptr, int size, int num);
	int		(*close)	(FILE_STREAM* context);
	unsigned long	type;
	int		autoclose;
	FILE*	fp;
	void*	unused;
};

FILE_STREAM*	FileStreamFromFile	(const char* file, const char* mode);
FILE_STREAM*	FileStreamFromFP	(FILE* fp, int autoclose);
FILE_STREAM*	FileStreamAlloc		();

#endif
