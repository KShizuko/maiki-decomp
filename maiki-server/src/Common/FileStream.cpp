#include <stdlib.h>
#include "FileStream.h"

static int FileStreamSeek(FILE_STREAM* context, int offset, int whence)
{
	if(fseek(context->fp, offset, whence) == 0)
		return ftell(context->fp);
	return -1;
}

static int FileStreamRead(FILE_STREAM* context, void* ptr, int size, int maxnum)
{
	return fread(ptr, size, maxnum, context->fp);
}

static int FileStreamWrite(FILE_STREAM* context, const void* ptr, int size, int num)
{
	return fwrite(ptr, size, num, context->fp);
}

static int FileStreamClose(FILE_STREAM* context)
{
	if(context)
	{
		if(context->autoclose)
			fclose(context->fp);
		free(context);
	}
	return 0;
}

FILE_STREAM* FileStreamAlloc()
{
	return (FILE_STREAM*)malloc(sizeof(FILE_STREAM));
}

FILE_STREAM* FileStreamFromFP(FILE* fp, int autoclose)
{
	FILE_STREAM* context = FileStreamAlloc();
	if(context)
	{
		context->seek		= FileStreamSeek;
		context->read		= FileStreamRead;
		context->write		= FileStreamWrite;
		context->close		= FileStreamClose;
		context->fp			= fp;
		context->autoclose	= autoclose;
	}
	return context;
}

FILE_STREAM* FileStreamFromFile(const char* file, const char* mode)
{
	FILE_STREAM* context = NULL;
	FILE* fp = fopen(file, mode);
	if(fp)
		context = FileStreamFromFP(fp, 1);
	return context;
}
