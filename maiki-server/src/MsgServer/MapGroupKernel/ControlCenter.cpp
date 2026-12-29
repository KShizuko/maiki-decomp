#include "ControlCenter.h"
#include "ControlCenterData.h"
#include "MapGroup.h"

CControlCenter::CControlCenter()
{
	m_pOwner				= NULL;
	m_pControlCenterDataSet	= NULL;
}

CControlCenter::~CControlCenter()
{
	SAFE_RELEASE(m_pControlCenterDataSet);
}
bool CControlCenter::Create(CUser* pOwner)
{
	CHECKF(pOwner);
	m_pOwner	= pOwner;
	m_pControlCenterDataSet	= CControlCenterData::CreateNew();
	CHECKF(m_pControlCenterDataSet && m_pControlCenterDataSet->Create(m_pOwner, Database()));
	return true;
}
