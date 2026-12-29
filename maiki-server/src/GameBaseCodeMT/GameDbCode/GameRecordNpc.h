#ifndef	GAMERECORDNPC_H
#define	GAMERECORDNPC_H

#ifdef	MK_NPCSERVER
#define	NPC_GAMERECORD_MEMBERS		virtual bool NpcExtra71(); virtual bool NpcExtra72(bool bArg); virtual bool NpcExtra73(bool bArg); \
									virtual bool NpcExtra74(); virtual DWORD NpcExtra78();
#define	NPC_GAMERECORD_DATA			bool m_bSendOnUpdate;
#define	NPC_GAMERECORD_INIT(p)		(p)->m_bSendOnUpdate = false;
#define	NPC_GAMERECORD_UPDATE		if(m_bSendOnUpdate) NpcExtra73(true);
#define	NPC_GAMERECORDSET_MEMBERS	\
	virtual bool	NpcExtra71()			{ CHECKF(m_pCursor); return m_pCursor->NpcExtra71(); } \
	virtual bool	NpcExtra72(bool bArg)	{ CHECKF(m_pCursor); return m_pCursor->NpcExtra72(true); } \
	virtual bool	NpcExtra73(bool bArg)	{ CHECKF(m_pCursor); return m_pCursor->NpcExtra73(false); } \
	virtual bool	NpcExtra74()			{ CHECKF(m_pCursor); return m_pCursor->NpcExtra74(); } \
	virtual DWORD	NpcExtra78()			{ CHECKF(m_pCursor); return m_pCursor->NpcExtra78(); }
#else
#define	NPC_GAMERECORD_MEMBERS
#define	NPC_GAMERECORD_DATA
#define	NPC_GAMERECORD_INIT(p)
#define	NPC_GAMERECORD_UPDATE
#define	NPC_GAMERECORDSET_MEMBERS
#endif

#endif
