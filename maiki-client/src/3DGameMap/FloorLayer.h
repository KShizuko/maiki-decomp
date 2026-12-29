#ifndef HEADER_FLOOR_KATTY
#define HEADER_FLOOR_KATTY
#include "maplayer.h"
#include "patternRose.h"
#include "rose.h"
#include <deque>

class CFloorLayer :public CMapLayer
{
public:
	CFloorLayer(){}
	~CFloorLayer(){Destory();}
	void Destory();
	void Show(CMyPos posShow);
	void Process(void* pInfo);
	int  GetType(){return LAYER_FLOOR;}
	static CFloorLayer * CreateNew();
	void ClearObj();
 
private:
	CRoseSys		m_ObjRose;
	CPatternRoseSys m_ObjPatternRose; 
	DEQUE_MAPOBJ	m_dequeMapObj;
	friend struct FloorLayerProbe;

};

#endif