#ifndef DIGEST_H
#define DIGEST_H

void	Md5String		(const char* pszText, unsigned char* pOut, int nSize);

void	EncryptBlocks	(const void* pKey, void* pData, int nBlocks);

void	DecryptBlocks	(const void* pKey, void* pData, int nBlocks);

#endif
