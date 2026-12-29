#if !defined(MK_GAMECONFIG_H)
#define MK_GAMECONFIG_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>
#include <vector>

enum CONFIGDATA
{
	CONFIGDATA_ID_=0,
	CONFIGDATA_TYPE,
	CONFIGDATA_DATA1,
	CONFIGDATA_DATA2,
	CONFIGDATA_DATA3,
	CONFIGDATA_DATA4,
	CONFIGDATA_DATA5,
	CONFIGDATA_STR,
	CONFIGDATA_DESC,
};
char	szConfigTable[];
typedef	CGameData<CONFIGDATA, szConfigTable, szID>	CConfigData;

struct CONFIG_AREA
{
	int		idMap;
	int		nPosX;
	int		nPosY;
	int		nWidth;
	int		nHeight;
};
struct CONFIG_LEVBAND
{
	int		nLevMin;
	int		nLevMax;
	int		nValue1;
	int		nValue2;
};
struct CONFIG_DATA3
{
	int		nData1;
	int		nData2;
	int		nData3;
};
struct CONFIG_GROUP
{
	DWORD	dwType;
	int		nData1;
	DWORD	dwData2;
	int		nData3;
};

class IDatabase;
class CConfigSet
{
public:
	CConfigSet();
	~CConfigSet();
	void	Release()		{ delete this; }

public:
	bool	Create			(IDatabase* pDb);
	CConfigData*	QueryConfig	(OBJID idType)	{ return m_setConfig[idType]; }	int	GetType2001()	{ return m_nType2001; }	int	GetType2005()	{ return m_nType2005; }

	int		GetLevBandAmount	();
	CONFIG_LEVBAND*	GetLevBand	(int idx);
	int		GetLevBandValue1	(int nLev);
	int		GetLevBandValue2	(int nLev);

	bool	BuildGroup		(int nData1);
	CONFIG_GROUP*	QueryGroup	(DWORD dwType);
	bool	GetGroupRange	(int nData1, DWORD* pInfo);
	DWORD	RandGroupType	(int nData1, int nRand);
	bool	ClearGroup		();

	bool	IsInArea		(int idMap, int nPosX, int nPosY);
	bool	IsAllowedIP		(DWORD dwIP);
	bool	FindIP			(DWORD dwIP);
	bool	IsNewServerTime	();
	bool	IsOpen			(OBJID idType);
	int		GetListValue	(int idx);
	CONFIG_DATA3*	RandData3	();

public:
	static bool		LoadItemValueType	(IDatabase* pDb);
	static DWORD	GetValueTypeRate	(DWORD nValue);
	static int		GetValueType6		();
	static int		GetValueType2		(int nKey);
	static int		GetValueType3		(int nKey);
	static int		GetValueType4		(int nKey);
	static int		GetValueType5		(int nKey);
	static int		GetValueTypeEx		(DWORD dwData, int nKey);
	static int		GetValueType7		(DWORD dwData, int nKey);

protected:
	void	ParseList		(const char* pszList);

protected:
	typedef std::map<OBJID, CConfigData*>	MAP_CONFIG;
	typedef std::map<DWORD, CONFIG_GROUP>	MAP_GROUP;
	MAP_CONFIG						m_setConfig;
	std::vector<CONFIG_AREA>		m_setType1020;
	std::map<DWORD, DWORD>			m_setType1031;
	MAP_GROUP						m_setGroup;
	std::vector<CONFIG_LEVBAND>		m_setType7003;
	int		m_nType6005;
	int		m_nType2001;
	int		m_nType2005;
	std::vector<int>				m_setType8020;
	std::vector<CONFIG_DATA3>		m_setType4010;

	static int		s_nValueType1;
	static int		s_nValueType6;
	static std::map<int, int>	s_mapValueType2;
	static std::map<int, int>	s_mapValueType3;
	static std::map<int, int>	s_mapValueType4;
	static std::map<int, int>	s_mapValueType5;
	static std::map<int, int>	s_mapValueTypeEx;
	static std::map<int, int>	s_mapValueType7;
};

#endif
