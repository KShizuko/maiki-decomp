#ifndef		_MSGMAGICEFFECT_H_
#define		_MSGMAGICEFFECT_H_

#include "NetMsg.h"

typedef struct
{
	DWORD	idRole;
	DWORD	dwData;
}EffectRoleStruct;

class IRole;
class CMsgMagicEffect : public CNetMsg
{
public:
	CMsgMagicEffect();
	virtual ~CMsgMagicEffect();

public:
	BOOL	Create(OBJID idUser, int nType, int nLevel, OBJID idTarget, UCHAR ucDir);
	bool	Create(IRole* pAtker, int nType, int nLevel, OBJID idTarget, OBJID idRole, DWORD dwData);
	bool	CreateByDmg(IRole* pAtker, int nType, int nLevel, OBJID idTarget, OBJID idRole, DWORD dwData, DWORD dwDmgStyle);
	BOOL	Create(OBJID idUser, int nType, int nLevel, OBJID idTarget, DWORD dwData, UCHAR ucDir);
	BOOL	CreateByPos(OBJID idUser, int nType, int nLevel, int x, int y, UCHAR ucDir, OBJID idTarget=ID_NONE, DWORD dwPower=0);
	BOOL	AppendRole(OBJID idRole, DWORD dwData);
	bool	AppendRole(IRole* pRole, DWORD dwData);

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(CGameSocket* pSocket);

private:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID				idUser;
		union{
			OBJID				idTarget;
			struct{
				USHORT				usPosX;
				USHORT				usPosY;
			};
			UCHAR				ucCollideDir;
		};
		USHORT				usType;
		USHORT				usLevel;
		UCHAR				ucDir;
		UCHAR				ucEffectNum;
		USHORT				usDmgStyle;
		EffectRoleStruct	setEffectRole[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
