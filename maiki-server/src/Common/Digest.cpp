#include <string.h>
#include "Digest.h"

namespace
{
	typedef unsigned int	UINT4;

	struct MD5_CTX
	{
		UINT4			count[2];
		UINT4			state[4];
		unsigned char	buffer[64];
	};

	inline UINT4 RotateLeft(UINT4 x, int n)		{ return (x << n) | (x >> (32 - n)); }

	const UINT4	s_k[64] = {
		0xD76AA478, 0xE8C7B756, 0x242070DB, 0xC1BDCEEE, 0xF57C0FAF, 0x4787C62A, 0xA8304613, 0xFD469501,
		0x698098D8, 0x8B44F7AF, 0xFFFF5BB1, 0x895CD7BE, 0x6B901122, 0xFD987193, 0xA679438E, 0x49B40821,
		0xF61E2562, 0xC040B340, 0x265E5A51, 0xE9B6C7AA, 0xD62F105D, 0x02441453, 0xD8A1E681, 0xE7D3FBC8,
		0x21E1CDE6, 0xC33707D6, 0xF4D50D87, 0x455A14ED, 0xA9E3E905, 0xFCEFA3F8, 0x676F02D9, 0x8D2A4C8A,
		0xFFFA3942, 0x8771F681, 0x6D9D6122, 0xFDE5380C, 0xA4BEEA44, 0x4BDECFA9, 0xF6BB4B60, 0xBEBFBC70,
		0x289B7EC6, 0xEAA127FA, 0xD4EF3085, 0x04881D05, 0xD9D4D039, 0xE6DB99E5, 0x1FA27CF8, 0xC4AC5665,
		0xF4292244, 0x432AFF97, 0xAB9423A7, 0xFC93A039, 0x655B59C3, 0x8F0CCC92, 0xFFEFF47D, 0x85845DD1,
		0x6FA87E4F, 0xFE2CE6E0, 0xA3014314, 0x4E0811A1, 0xF7537E82, 0xBD3AF235, 0x2AD7D2BB, 0xEB86D391 };
	const int	s_r[64] = {
		7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
		5,  9, 14, 20, 5,  9, 14, 20, 5,  9, 14, 20, 5,  9, 14, 20,
		4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
		6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21 };

	void Transform(UINT4 state[4], const unsigned char block[64])
	{
		UINT4 m[16];
		for(int i = 0; i < 16; i++)
			m[i] = block[i*4] | (block[i*4+1] << 8) | (block[i*4+2] << 16) | ((UINT4)block[i*4+3] << 24);
		UINT4 a = state[0], b = state[1], c = state[2], d = state[3];
		for(int i = 0; i < 64; i++)
		{
			UINT4 f;
			int g;
			if(i < 16)			{ f = (b & c) | (~b & d);	g = i; }
			else if(i < 32)		{ f = (d & b) | (~d & c);	g = (5*i + 1) % 16; }
			else if(i < 48)		{ f = b ^ c ^ d;			g = (3*i + 5) % 16; }
			else				{ f = c ^ (b | ~d);			g = (7*i) % 16; }
			UINT4 t = d;
			d = c;
			c = b;
			b = b + RotateLeft(a + f + s_k[i] + m[g], s_r[i]);
			a = t;
		}
		state[0] += a; state[1] += b; state[2] += c; state[3] += d;
	}

	void Init(MD5_CTX* ctx)
	{
		ctx->count[0] = ctx->count[1] = 0;
		ctx->state[0] = 0x67452301;
		ctx->state[1] = 0xEFCDAB89;
		ctx->state[2] = 0x98BADCFE;
		ctx->state[3] = 0x10325476;
	}

	void Update(MD5_CTX* ctx, const unsigned char* input, unsigned int len)
	{
		unsigned int idx = (ctx->count[0] >> 3) & 0x3F;
		if((ctx->count[0] += len << 3) < (len << 3))
			ctx->count[1]++;
		ctx->count[1] += len >> 29;
		unsigned int part = 64 - idx;
		unsigned int i = 0;
		if(len >= part)
		{
			memcpy(&ctx->buffer[idx], input, part);
			Transform(ctx->state, ctx->buffer);
			for(i = part; i + 63 < len; i += 64)
				Transform(ctx->state, &input[i]);
			idx = 0;
		}
		memcpy(&ctx->buffer[idx], &input[i], len - i);
	}

	void Final(unsigned char digest[16], MD5_CTX* ctx)
	{
		unsigned char bits[8];
		for(int i = 0; i < 8; i++)
			bits[i] = (unsigned char)(ctx->count[i/4] >> ((i%4)*8));
		unsigned int idx = (ctx->count[0] >> 3) & 0x3F;
		unsigned int padLen = (idx < 56) ? (56 - idx) : (120 - idx);
		static const unsigned char s_padding[64] = { 0x80 };
		Update(ctx, s_padding, padLen);
		Update(ctx, bits, 8);
		for(int i = 0; i < 16; i++)
			digest[i] = (unsigned char)(ctx->state[i/4] >> ((i%4)*8));
		memset(ctx, 0, sizeof(*ctx));
	}
}

void Md5String(const char* pszText, unsigned char* pOut, int nSize)
{
	MD5_CTX ctx;
	Init(&ctx);
	Update(&ctx, (const unsigned char*)pszText, (unsigned int)strlen(pszText));
	unsigned char digest[16];
	Final(digest, &ctx);
	memcpy(pOut, digest, nSize);
}

namespace
{
	void EncryptBlock(UINT4* v, const UINT4* k)
	{
		UINT4 v0 = v[0], v1 = v[1], sum = 0;
		for(int n = 32; n > 0; n--)
		{
			sum += 0x9E3779B9;
			v0 += ((v1 >> 5) + k[1]) ^ ((v1 << 4) + k[0]) ^ (sum + v1);
			v1 += ((v0 >> 5) + k[3]) ^ ((v0 << 4) + k[2]) ^ (sum + v0);
		}
		v[0] = v0;
		v[1] = v1;
	}

	void DecryptBlock(UINT4* v, const UINT4* k)
	{
		UINT4 v0 = v[0], v1 = v[1], sum = 0xC6EF3720;
		for(int n = 32; n > 0; n--)
		{
			v1 -= ((v0 >> 5) + k[3]) ^ ((v0 << 4) + k[2]) ^ (sum + v0);
			v0 -= ((v1 >> 5) + k[1]) ^ ((v1 << 4) + k[0]) ^ (sum + v1);
			sum -= 0x9E3779B9;
		}
		v[0] = v0;
		v[1] = v1;
	}
}

void EncryptBlocks(const void* pKey, void* pData, int nBlocks)
{
	unsigned char* p = (unsigned char*)pData;
	if(nBlocks > 0)
	{
		do
		{
			EncryptBlock((UINT4*)p, (const UINT4*)pKey);
			p += 8;
		} while(--nBlocks);
	}
}

void DecryptBlocks(const void* pKey, void* pData, int nBlocks)
{
	unsigned char* p = (unsigned char*)pData;
	if(nBlocks > 0)
	{
		do
		{
			DecryptBlock((UINT4*)p, (const UINT4*)pKey);
			p += 8;
		} while(--nBlocks);
	}
}
