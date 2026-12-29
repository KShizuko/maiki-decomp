#if !defined(MK_MD5EX_H__INCLUDED_)
#define MK_MD5EX_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CMD5Ex
{
	friend struct MD5ExProbe;
public:
	void	Init		();
	void	Update		(const unsigned char* pInput, unsigned int uInputLen);
	void	Final		();

	const unsigned char*	GetDigest	() const	{ return m_digest; }

private:
	void	Transform	(const unsigned char block[64]);
	void	Encode		(unsigned char* pOutput, const unsigned long* pInput, unsigned int uLen);
	void	Decode		(unsigned long* pOutput, const unsigned char* pInput, unsigned int uLen);
	void	FF	(unsigned long& a, unsigned long b, unsigned long c, unsigned long d, unsigned long x, unsigned long s, unsigned long ac);
	void	GG	(unsigned long& a, unsigned long b, unsigned long c, unsigned long d, unsigned long x, unsigned long s, unsigned long ac);
	void	HH	(unsigned long& a, unsigned long b, unsigned long c, unsigned long d, unsigned long x, unsigned long s, unsigned long ac);
	void	II	(unsigned long& a, unsigned long b, unsigned long c, unsigned long d, unsigned long x, unsigned long s, unsigned long ac);

private:
	unsigned long	m_state[4];
	unsigned long	m_count[2];
	unsigned char	m_buffer[64];
	unsigned char	m_digest[16];
	unsigned char	m_reserved[4];
};

char*	MD5HexText		(const unsigned char* pDigest);
char*	MD5StringHex	(const char* pszText);

#endif
