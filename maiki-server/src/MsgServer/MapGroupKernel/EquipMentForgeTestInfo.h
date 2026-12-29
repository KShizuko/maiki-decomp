#if !defined(MK_EQUIPMENTFORGETESTINFO_H)
#define MK_EQUIPMENTFORGETESTINFO_H

#include "MyCriticalSection.h"

class CEquipMentForgeTestInfo
{
public:
	CEquipMentForgeTestInfo();
	virtual ~CEquipMentForgeTestInfo();

public:
	void	Open();
	void	Close();

protected:
	static CMyCriticalSection	s_xLock;
	static bool					s_bOpen;
};

#endif
