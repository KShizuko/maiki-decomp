#pragma once

template <class PMF> int SlotOf(PMF pmf)
{
	static_assert(sizeof(PMF) == sizeof(void*), "");
	const unsigned char* p = *(const unsigned char**)&pmf;
	while (*p == 0xE9)
		p += 5 + *(const int*)(p + 1);
	if (p[0] != 0x8B || p[1] != 0x01 || p[2] != 0xFF)
		return -1;
	if (p[3] == 0x20)
		return 0;
	if (p[3] == 0x60)
		return p[4] / 4;
	if (p[3] == 0xA0)
		return *(const int*)(p + 4) / 4;
	return -1;
}
