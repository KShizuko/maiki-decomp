#ifndef	CACHEFILE_H
#define	CACHEFILE_H

bool	CacheFile_Write		(const char* pszFile, const char* fmt, ...);
void	CacheFile_FlushAll	();
void	CacheFile_Release	();

#endif
