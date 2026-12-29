#if !defined(_MSGEUDPACKAGE_H_)
#define _MSGEUDPACKAGE_H_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "MsgPackage.h"

const unsigned short _MSG_EUDPACKAGE	=_MSG_GENERAL+117;

enum{
		MSGPACKAGE_OPERATE				= 4,
		MSGPACKAGE_OPERATE2				= 5,
		MSGPACKAGE_EXCHGEGG				= 6,
		MSGPACKAGE_PACKAGE_SIZE			= 7,
		MSGPACKAGE_SPENDEMONEY_STATUS	= 8,
		MSGPACKAGE_CHECKIDCARD			= 9,
};

enum{
		MSGPACKAGE_TYPE_EUD_BROOD_PACKAGE		= 70,
		MSGPACKAGE_TYPE_EUDEMON_BROODER_VIP		= 80,
		MSGPACKAGE_TYPE_EUDEMON_TRUSTEESHIP		= 90,
		MSGPACKAGE_TYPE_EUDEMON_BATCHBROODER	= 100,
		MSGPACKAGE_TYPE_EUDEMON_STORAGE_VIP		= 110,
		MSGPACKAGE_TYPE_USERHATCHBATCH			= 120,
		MSGPACKAGE_TYPE_EUDEMON_REBORNTIMES_INC	= 131,
};

#include "EudemonFunc.h"

class CMsgEudPackage : public CNetMsg
{
public:
	CMsgEudPackage();
	virtual ~CMsgEudPackage();

public:
	BOOL	Create		(int nAction, OBJID id, OBJID idItem, UCHAR ucType);
	BOOL	Create		(int nAction, OBJID id, OBJID idItem, UCHAR ucType, DWORD dwSize, OBJID idPlayer = ID_NONE);
	BOOL	Create		(int nAction, OBJID id, const EUDPACKAGE_RECORD* pInfo, int nSize, UCHAR ucType, DWORD dwSize = 0, OBJID idPlayer = ID_NONE);
	bool	CreateHead	(int nAction, OBJID id, UCHAR ucType);
	bool	Append		(const EUDPACKAGE_RECORD* pEudInfo);

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	#pragma pack(push, 1)
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID		id;
		UCHAR		ucAction;
		UCHAR		ucType;
		DWORD		dwData;
		union {
			OBJID		idItem;
			struct {
				USHORT		usSize;
				EUDPACKAGE_RECORD	setInfo[1];
			};
		};
	}MSG_Info;
	#pragma pack(pop)

	MSG_Info*	m_pInfo;
};

#endif
