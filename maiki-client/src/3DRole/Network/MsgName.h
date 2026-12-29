#if !defined(AFX_MSGNAME_H__62DB03E2_7185_4BDF_B9B0_5AE64B03DFDB__INCLUDED_)
#define AFX_MSGNAME_H__62DB03E2_7185_4BDF_B9B0_5AE64B03DFDB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"
#include <string>
#include <vector>

enum {
		NAMEACT_NONE				= 0, 
		NAMEACT_FIREWORKS			= 1,
		NAMEACT_CREATE_SYN			= 2,	 
		NAMEACT_CHANGE_SYN			= 3, 
		NAMEACT_CHANGE_SYNTITLE		= 4, 
		NAMEACT_DELROLE				= 5,
		NAMEACT_MATE				= 6,
		NAMEACT_QUERY_NPC			= 7,
		NAMEACT_WANTED				= 8,
		NAMEACT_MAPEFFECT			= 9,
		NAMEACT_ROLEEFFECT			= 10,
		NAMEACT_MEMBERLIST			= 11,
		MANEACT_KICKOUT_SYNMEM		= 12,
		NAMEACT_QUERY_WANTED		= 13,
		NAMEACT_QUERY_POLICEWANTED	= 14,
		NAMEACT_POLICEWANTED		= 15,
		NAMEACT_QUERY_MATE			= 16,
		
		NAMEACT_ADDDICE_PLAYER		= 17,
		NAMEACT_DELDICE_PLAYER		= 18,
		NAMEACT_DICE_BONUS			= 19,

		NAMEACT_PLAYER_WAVE			= 20,

		NAMEACT_MEMBERLIST_SPECIFYSYN = 21,
		NAMEACT_SYN_HOSTILE			= 22,
		
		NAMEACT_PLAYERTASKLIST		= 23,
		NAMEACT_CHANGE_EUDEMON_NAME = 24,
		NAMEACT_PROCESSPROBE		= 25,
		NAMEACT_MEMBERLIST_PAGE		= 26,
		NAMEACT_30					= 30,
		NAMEACT_51					= 51,
		NAMEACT_52					= 52,
		NAMEACT_54					= 54,
		NAMEACT_100					= 100,
		NAMEACT_101					= 101,
		NAMEACT_102					= 102,
		NAMEACT_103					= 103,
		NAMEACT_104					= 104,
		NAMEACT_106					= 106,
		NAMEACT_107					= 107,
		NAMEACT_109					= 109,
		NAMEACT_111					= 111,
		NAMEACT_112					= 112,
		NAMEACT_113					= 113,
		NAMEACT_114					= 114,
		NAMEACT_115					= 115,
		NAMEACT_116					= 116,
		NAMEACT_117					= 117,
		NAMEACT_118					= 118,
		NAMEACT_119					= 119,
		NAMEACT_120					= 120,
		NAMEACT_123					= 123,
		NAMEACT_124					= 124,
		NAMEACT_125					= 125,
		NAMEACT_126					= 126,
		NAMEACT_127					= 127,
		NAMEACT_128					= 128,
		NAMEACT_129					= 129,
		NAMEACT_130					= 130,
		NAMEACT_131					= 131,
		NAMEACT_133					= 133,
		NAMEACT_134					= 134,
		NAMEACT_135					= 135,
		NAMEACT_137					= 137,
		NAMEACT_138					= 138,
		NAMEACT_140					= 140,
		NAMEACT_141					= 141,
		NAMEACT_142					= 142,
		NAMEACT_143					= 143,
		NAMEACT_144					= 144,
		NAMEACT_145					= 145,
		NAMEACT_147					= 147,
		NAMEACT_148					= 148,
		NAMEACT_149					= 149,
		NAMEACT_152					= 152,
		NAMEACT_153					= 153,
		NAMEACT_154					= 154,
		NAMEACT_155					= 155,
		NAMEACT_156					= 156,
		NAMEACT_157					= 157,
		NAMEACT_158					= 158,
		NAMEACT_159					= 159,
		NAMEACT_160					= 160,
		NAMEACT_161					= 161,
		NAMEACT_162					= 162,
		NAMEACT_164					= 164,
		NAMEACT_167					= 167,
		NAMEACT_168					= 168,
		NAMEACT_170					= 170,
		NAMEACT_171					= 171,
		NAMEACT_172					= 172,
		NAMEACT_173					= 173,
		NAMEACT_174					= 174,
		NAMEACT_175					= 175,
		NAMEACT_176					= 176,
		NAMEACT_177					= 177,
		NAMEACT_179					= 179,
		NAMEACT_180					= 180,
		NAMEACT_181					= 181,
		NAMEACT_190					= 190,
		NAMEACT_191					= 191,
		NAMEACT_200					= 200,
		NAMEACT_201					= 201,
		NAMEACT_202					= 202,
		NAMEACT_203					= 203,
		NAMEACT_204					= 204,
		NAMEACT_205					= 205,
		NAMEACT_211					= 211,
		NAMEACT_212					= 212,
		NAMEACT_213					= 213,
		NAMEACT_214					= 214,
		NAMEACT_215					= 215,
		NAMEACT_216					= 216,
		NAMEACT_218					= 218,
		NAMEACT_219					= 219,
		NAMEACT_220					= 220,
		NAMEACT_221					= 221,
		NAMEACT_222					= 222,
		NAMEACT_223					= 223,
		NAMEACT_224					= 224,
		NAMEACT_225					= 225,
		NAMEACT_226					= 226,
		NAMEACT_227					= 227,
		NAMEACT_228					= 228,
		NAMEACT_229					= 229,
		NAMEACT_230					= 230,
		NAMEACT_231					= 231,
		NAMEACT_232					= 232,
		NAMEACT_233					= 233,
		NAMEACT_234					= 234,
		NAMEACT_235					= 235,
		NAMEACT_236					= 236,
		NAMEACT_237					= 237,
		NAMEACT_238					= 238,
		NAMEACT_239					= 239,
		NAMEACT_240					= 240,
		NAMEACT_241					= 241,
		NAMEACT_242					= 242,
		NAMEACT_243					= 243,
		NAMEACT_244					= 244,
		NAMEACT_245					= 245,
		NAMEACT_246					= 246,
		NAMEACT_247					= 247,
		NAMEACT_248					= 248,
		NAMEACT_249					= 249,
		NAMEACT_250					= 250,
		NAMEACT_251					= 251,
		NAMEACT_252					= 252,
		NAMEACT_253					= 253,
		NAMEACT_254					= 254,
		NAMEACT_255					= 255,
		NAMEACT_262					= 262,
		NAMEACT_263					= 263,
		NAMEACT_264					= 264,
		NAMEACT_265					= 265,
		NAMEACT_266					= 266,
	};

class CMsgName : public CNetMsg   
{
	friend struct MsgNameProbe;
public:
	CMsgName();
	virtual ~CMsgName();

	BOOL	Create(int nType, const char* pszName, DWORD dwData=0);
	BOOL	Create(int nType, const char* pszName, USHORT usPosX, USHORT usPosY);
	BOOL	CreatePos(int nType, USHORT usPosX, USHORT usPosY);

public:	
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);
	
private:
	typedef struct{
		USHORT	unMsgSize;
		USHORT	unMsgType;
		
		union {
			OBJID	idTarget;
			DWORD	dwData;
			struct{
				USHORT  usPosX, usPosY;
			};
		};
		USHORT	usType;
		char	szBuf[1];
	}MSG_Info;
	
	MSG_Info*	m_pInfo;
private:
	CNetStringPacker	m_StrPacker;
};

#endif
