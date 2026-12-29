#ifndef	VC6ATOX_H
#define	VC6ATOX_H

#include <stdlib.h>

inline int		vc6_isspace(int c)		{ return c == ' ' || (c >= 0x09 && c <= 0x0D); }
inline int		vc6_isdigit(int c)		{ return c >= '0' && c <= '9'; }

inline long vc6_atol(const char* nptr)
{
	int c = (int)(unsigned char)*nptr++;
	while(vc6_isspace(c))
		c = (int)(unsigned char)*nptr++;

	int sign = c;
	if(c == '-' || c == '+')
		c = (int)(unsigned char)*nptr++;

	unsigned long total = 0;
	while(vc6_isdigit(c))
	{
		total = 10*total + (c - '0');
		c = (int)(unsigned char)*nptr++;
	}

	if(sign == '-')
		return (long)(0 - total);
	return (long)total;
}

inline int vc6_atoi(const char* nptr)
{
	return (int)vc6_atol(nptr);
}

inline __int64 vc6_atoi64(const char* nptr)
{
	int c = (int)(unsigned char)*nptr++;
	while(vc6_isspace(c))
		c = (int)(unsigned char)*nptr++;

	int sign = c;
	if(c == '-' || c == '+')
		c = (int)(unsigned char)*nptr++;

	unsigned __int64 total = 0;
	while(vc6_isdigit(c))
	{
		total = 10*total + (c - '0');
		c = (int)(unsigned char)*nptr++;
	}

	if(sign == '-')
		return (__int64)(0 - total);
	return (__int64)total;
}

#define	atol(s)		vc6_atol(s)
#define	atoi(s)		vc6_atoi(s)
#define	_atoi64(s)	vc6_atoi64(s)

#endif
