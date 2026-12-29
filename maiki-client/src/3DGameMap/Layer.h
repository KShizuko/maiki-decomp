#ifndef _LAYER_H
#define _LAYER_H

#include "BaseFunc.h"

#pragma pack(push, 1)
class CLayer
{
public:
        unsigned short     usTerrain;
        unsigned char      usMask;
        short              sAltitude;

public:
	CLayer();
	virtual ~CLayer();
	
public:
	static HANDLE	        s_hHeap;
	static UINT		s_uNumAllocsInHeap;

public:
	void*  operator new	(size_t size) throw();
	void   operator delete	(void* p);
};
#pragma pack(pop)


#include <deque>
#include <vector>
using namespace std;
typedef deque<CLayer* >  DEQUE_LAYER;
#endif
