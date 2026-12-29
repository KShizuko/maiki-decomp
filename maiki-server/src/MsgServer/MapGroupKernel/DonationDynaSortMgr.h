#if !defined(MK_DONATIONDYNASORTMGR_H)
#define MK_DONATIONDYNASORTMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameObj.h"
#include "GameData.h"
#include <vector>

enum DONATIONDATA
{
	DONATIONDATA_Id = 0,
	DONATIONDATA_Value,
	DONATIONDATA_UserId,
	DONATIONDATA_UserName,
};
char	szDonationSortTable[];
typedef	CGameData<DONATIONDATA, szDonationSortTable, szID>		CDonationData;

const int	MK_DONATION_SORT_LIMIT	= 60;

enum { DONATION_NOBILITY_NONE = 0, DONATION_NOBILITY_KING = 1, DONATION_NOBILITY_QUEEN = 2, DONATION_NOBILITY_DUKE = 3, DONATION_NOBILITY_MARQUIS = 4, DONATION_NOBILITY_LORD1 = 5, DONATION_NOBILITY_LORD2 = 6, DONATION_NOBILITY_LORD3 = 7, };
const int	DONATION_NOBILITY_RANK_LIMIT	= 50;
const int	DONATION_JOIN_LEVEL				= 70;
const int	DONATION_MIN_MONEY				= 3000000;

struct DONATION_INFO
{
	OBJID		idUser;
	char		szName[_MAX_NAMESIZE];
	__int64		i64Value;
};
struct DONATION_MEMBER
{
	DONATION_INFO	infoDonation;
	USHORT			usNobility;
	int				nRank;
};

class CUser;
class CDonationDynaSortMgr
{
public:
	CDonationDynaSortMgr();
	virtual ~CDonationDynaSortMgr();	void	Release()	{ delete this; }

public:
	bool	Create		(PROCESS_ID idProcess);
	int		GetUserDonation(OBJID idUser);

public:
	static int	CalcNobility	(int nRank, unsigned __int64 u64Value);
	static int	NobilityToValue	(int nNobility);
	bool	GetMemberInfo	(OBJID idUser, DONATION_MEMBER* pOutInfo);
	bool	UpdateMember	(CUser* pUser, DONATION_MEMBER* pOutInfo);
	void	SyncNobility	(CUser* pUser, DONATION_MEMBER& infoMember, int nSynchro);
	void	SendDonationInfo(CUser* pUser, DONATION_MEMBER& infoMember, bool bList);
	void	SendMemberList	(CUser* pUser, int nPageNo);
	void	SendMember		(CUser* pUser, OBJID idUser);
	void	SendNobility	(CUser* pUser, OBJID idUser, int nQueryMode);
	int		GetNobilityBonus(CUser* pUser);
	bool	DonateMoney		(CUser* pUser, DWORD dwMoney);
	bool	AddDonation		(CUser* pUser, DWORD dwMoney);
	bool	DonateEmoney	(CUser* pUser, DWORD dwEmoney);
	void	OnUserLogin		(CUser* pUser);
	void	SendNobilityNotice(CUser* pUser);
	void	DelRoleProc		(CUser* pUser);
	void	SendDonationMarket(CUser* pUser);

protected:
	void	Clear			();
	CDonationData*	FindMember	(OBJID idUser, DONATION_MEMBER* pOutInfo = NULL);
	bool	FillInfo		(CDonationData* pMember, DONATION_MEMBER* pOutInfo);
	bool	GetUserInfo		(CUser* pUser, DONATION_MEMBER* pOutInfo);
	bool	CanJoin			(CUser* pUser);
	bool	SortInsert		(CDonationData* pMember, int* pnPos);
	bool	AddMember		(CUser* pUser, DONATION_MEMBER* pOutInfo);
	void	OnNobilityUp	(CUser* pUser, DONATION_MEMBER& infoMember);

protected:
	typedef std::vector<CDonationData*>		DONATION_SET;
	DONATION_SET	m_setData;
	PROCESS_ID		m_idProcess;
};

#endif
