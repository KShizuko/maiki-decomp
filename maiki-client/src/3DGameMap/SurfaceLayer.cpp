#include "SurfaceLayer.h"
#include <new>
CSurfaceLayer::CSurfaceLayer()
{
}
CSurfaceLayer::~CSurfaceLayer()
{
}
void CSurfaceLayer::Show(CMyPos posShow)
{
}
void CSurfaceLayer::Process(void* pInfo)
{
}
int  CSurfaceLayer::GetType()
{
	return LAYER_SURFACE;
}
CSurfaceLayer* CSurfaceLayer::CreateNew()
{
	CSurfaceLayer* pLayer = new (std::nothrow) CSurfaceLayer;
	return pLayer;
}

