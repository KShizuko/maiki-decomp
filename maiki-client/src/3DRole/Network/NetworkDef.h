#ifndef _NETWORKDEF_H
#define _NETWORKDEF_H

const int _MAX_MSGSIZE		=1024;
const int _MAX_WORDSSIZE	=256;
const int _MAX_IDLETIME		=600;
const int _MAX_TASK_PER_PAGE = 10;

const int _PORT_ACCOUNTSERVER	= 9958;
const int _PORT_GAMESERVER		= 5816;

const unsigned short _MSG_NONE			=0;
const unsigned short _MSG_GENERAL		=1000;
const unsigned short _MSG_REGISTER		=_MSG_GENERAL+1;
const unsigned short _MSG_LOGIN			=_MSG_GENERAL+2;
const unsigned short _MSG_LOGOUT		=_MSG_GENERAL+3;
const unsigned short _MSG_TALK			=_MSG_GENERAL+4;
const unsigned short _MSG_WALK			=_MSG_GENERAL+5;
const unsigned short _MSG_USERINFO		=_MSG_GENERAL+6;
const unsigned short _MSG_ATTACK		=_MSG_GENERAL+7;
const unsigned short _MSG_ITEMINFO		=_MSG_GENERAL+8;
const unsigned short _MSG_ITEM			=_MSG_GENERAL+9;
const unsigned short _MSG_ACTION		=_MSG_GENERAL+10;
const unsigned short _MSG_ACCIDENT		=_MSG_GENERAL+11;
const unsigned short _MSG_TICK			=_MSG_GENERAL+12;
const unsigned short _MSG_ROOM			=_MSG_GENERAL+13;
const unsigned short _MSG_PLAYER		=_MSG_GENERAL+14;
const unsigned short _MSG_NAME			=_MSG_GENERAL+15;
const unsigned short _MSG_WEATHER		=_MSG_GENERAL+16;
const unsigned short _MSG_USERATTRIB	=_MSG_GENERAL+17;
const unsigned short _MSG_ROLE			=_MSG_GENERAL+18;
const unsigned short _MSG_FRIEND		=_MSG_GENERAL+19;
const unsigned short _MSG_EFFECT		=_MSG_GENERAL+20;
const unsigned short _MSG_QUIZGAME		=_MSG_GENERAL+21;
const unsigned short _MSG_INTERACT		=_MSG_GENERAL+22;
const unsigned short _MSG_TEAM			=_MSG_GENERAL+23;
const unsigned short _MSG_ALLOT			=_MSG_GENERAL+24;
const unsigned short _MSG_WEAPONSKILL	=_MSG_GENERAL+25;
const unsigned short _MSG_TEAMMEMBER	=_MSG_GENERAL+26;
const unsigned short _MSG_TEAMPOS		=_MSG_GENERAL+125;
const unsigned short _MSG_TEAMMEMBERINFO	=_MSG_GENERAL+122;
const unsigned short _MSG_TYPE1124		=_MSG_GENERAL+124;
const unsigned short _MSG_GEMEMBED		=_MSG_GENERAL+27;

const unsigned short _MSG_ACCOUNT		=_MSG_GENERAL+51;
const unsigned short _MSG_CONNECT		=_MSG_GENERAL+52;
const unsigned short _MSG_TRADE			=_MSG_GENERAL+56;

const unsigned short _MSG_LOGINREPLY	=_MSG_GENERAL+55;
const unsigned short _MSG_LOGINACCOUNTEX=_MSG_GENERAL+90;

const unsigned short _MSG_MAPITEM		=_MSG_GENERAL+101;
const unsigned short _MSG_PACKAGE		=_MSG_GENERAL+102;
const unsigned short _MSG_MAGICINFO		=_MSG_GENERAL+103;
const unsigned short _MSG_FLUSHEXP		=_MSG_GENERAL+104;
const unsigned short _MSG_MAGICEFFECT	=_MSG_GENERAL+105;
const unsigned short _MSG_SYNATTRINFO	=_MSG_GENERAL+106;
const unsigned short _MSG_SYNDICATE		=_MSG_GENERAL+107;

const unsigned short _MSG_ITEMINFOEX	=_MSG_GENERAL+108;
const unsigned short _MSG_NPCINFOEX		=_MSG_GENERAL+109;
const unsigned short _MSG_MAPINFO		=_MSG_GENERAL+110;
const unsigned short _MSG_MESSAGEBOARD	=_MSG_GENERAL+111;
const unsigned short _MSG_SYNMEMBERINFO	=_MSG_GENERAL+112;
const unsigned short _MSG_DICE			=_MSG_GENERAL+113;
const unsigned short _MSG_SYNINFO		=_MSG_GENERAL+114;
const unsigned short _MSG_MAGICINTONE	=_MSG_GENERAL+115;

const unsigned short _MSG_NPCINFO		=_MSG_GENERAL+1030;
const unsigned short _MSG_NPC			=_MSG_GENERAL+1031;
const unsigned short _MSG_TASKDIALOG	=_MSG_GENERAL+1032;
const unsigned short _MSG_FRIENDINFO	=_MSG_GENERAL+1033;

const unsigned short _MSG_TIME			=_MSG_GENERAL+1034;
const unsigned short _MSG_PETINFO		=_MSG_GENERAL+1035;
const unsigned short _MSG_DATAARRAY		=_MSG_GENERAL+1036;

const unsigned short _MSG_PATH		=_MSG_GENERAL+2007;
const unsigned short _MSG_WALKEX		=_MSG_GENERAL+2005;
const unsigned short _MSG_TYPE1119		=_MSG_GENERAL+119;
const unsigned short _MSG_TYPE1128		=_MSG_GENERAL+128;
const unsigned short _MSG_TYPE1118		=_MSG_GENERAL+118;
const unsigned short _MSG_TYPE1123		=_MSG_GENERAL+123;
const unsigned short _MSG_COMBAT		=_MSG_GENERAL+30;
const unsigned short _MSG_AUCTION		=_MSG_GENERAL+1043;
const unsigned short _MSG_TYPE1130		=_MSG_GENERAL+130;
const unsigned short _MSG_TYPE1132		=_MSG_GENERAL+132;
const unsigned short _MSG_TYPE1129		=_MSG_GENERAL+129;
const unsigned short _MSG_TYPE1126		=_MSG_GENERAL+126;
const unsigned short _MSG_TYPE1127		=_MSG_GENERAL+127;
const unsigned short _MSG_MERCENARY		=_MSG_GENERAL+1049;
const unsigned short _MSG_ITEMATTRIB	=_MSG_GENERAL+1045;
const unsigned short _MSG_ANNOUNCE_LIST	=_MSG_GENERAL+1041;
const unsigned short _MSG_ANNOUNCE_INFO	=_MSG_GENERAL+1042;
const unsigned short _MSG_MESSAGESCHOOLMEMBER	=_MSG_GENERAL+1038;
const unsigned short _MSG_PLAYERTASK	=_MSG_GENERAL+1039;
const unsigned short _MSG_TASK_LIST	=_MSG_GENERAL+1040;
const unsigned short _MSG_TYPE2046		=_MSG_GENERAL+1046;
const unsigned short _MSG_EUDPACKAGE		=_MSG_GENERAL+117;
const unsigned short _MSG_EUDEMONATTRIB	=_MSG_GENERAL+1037;
const unsigned short _MSG_EUDEMONINFO	=_MSG_GENERAL+116;
const unsigned short _MSG_TYPE2050		=_MSG_GENERAL+1050;
const unsigned short _MSG_TYPE1028	=_MSG_GENERAL+28;
const unsigned short _MSG_TYPE1031	=_MSG_GENERAL+31;
const unsigned short _MSG_TYPE1032	=_MSG_GENERAL+32;
const unsigned short _MSG_TYPE1033	=_MSG_GENERAL+33;
const unsigned short _MSG_TYPE1034	=_MSG_GENERAL+34;
const unsigned short _MSG_TYPE1035	=_MSG_GENERAL+35;
const unsigned short _MSG_TYPE1036	=_MSG_GENERAL+36;
const unsigned short _MSG_TYPE1037	=_MSG_GENERAL+37;
const unsigned short _MSG_TYPE1038	=_MSG_GENERAL+38;
const unsigned short _MSG_TYPE1039	=_MSG_GENERAL+39;
const unsigned short _MSG_TYPE1040	=_MSG_GENERAL+40;
const unsigned short _MSG_TYPE1041	=_MSG_GENERAL+41;
const unsigned short _MSG_TYPE1042	=_MSG_GENERAL+42;
const unsigned short _MSG_TYPE1059	=_MSG_GENERAL+59;
const unsigned short _MSG_TYPE1060	=_MSG_GENERAL+60;
const unsigned short _MSG_TYPE1091	=_MSG_GENERAL+91;
const unsigned short _MSG_TYPE1133	=_MSG_GENERAL+133;
const unsigned short _MSG_TYPE1134	=_MSG_GENERAL+134;
const unsigned short _MSG_TYPE1135	=_MSG_GENERAL+135;
const unsigned short _MSG_TYPE1136	=_MSG_GENERAL+136;
const unsigned short _MSG_TYPE1137	=_MSG_GENERAL+137;
const unsigned short _MSG_TYPE1138	=_MSG_GENERAL+138;
const unsigned short _MSG_TYPE1139	=_MSG_GENERAL+139;
const unsigned short _MSG_TYPE1140	=_MSG_GENERAL+140;
const unsigned short _MSG_TYPE2051	=_MSG_GENERAL+1051;
const unsigned short _MSG_TYPE2052	=_MSG_GENERAL+1052;
const unsigned short _MSG_TYPE2053	=_MSG_GENERAL+1053;
const unsigned short _MSG_TYPE2054	=_MSG_GENERAL+1054;
const unsigned short _MSG_TYPE2056	=_MSG_GENERAL+1056;
const unsigned short _MSG_TYPE2057	=_MSG_GENERAL+1057;
const unsigned short _MSG_TYPE2058	=_MSG_GENERAL+1058;
const unsigned short _MSG_TYPE2059	=_MSG_GENERAL+1059;
const unsigned short _MSG_TYPE2060	=_MSG_GENERAL+1060;
const unsigned short _MSG_TYPE2061	=_MSG_GENERAL+1061;
const unsigned short _MSG_TYPE2062	=_MSG_GENERAL+1062;
const unsigned short _MSG_TYPE2063	=_MSG_GENERAL+1063;
const unsigned short _MSG_TYPE1043	=_MSG_GENERAL+43;
const unsigned short _MSG_TYPE1053	=_MSG_GENERAL+53;
const unsigned short _MSG_TYPE1142	=_MSG_GENERAL+142;
const unsigned short _MSG_TYPE2065	=_MSG_GENERAL+1065;

const unsigned short _TXT_NORMAL	=0;
const unsigned short _TXT_SCROLL	=0x0001;
const unsigned short _TXT_FLASH		=0x0002;
const unsigned short _TXT_BLAST		=0x0008;

const unsigned short _TXTATR_NORMAL		=2000;
const unsigned short _TXTATR_PRIVATE	=_TXTATR_NORMAL+1;
const unsigned short _TXTATR_ACTION		=_TXTATR_NORMAL+2;
const unsigned short _TXTATR_TEAM		=_TXTATR_NORMAL+3;
const unsigned short _TXTATR_SYNDICATE	=_TXTATR_NORMAL+4;
const unsigned short _TXTATR_SYSTEM		=_TXTATR_NORMAL+5;
const unsigned short _TXTATR_FAMILY		=_TXTATR_NORMAL+6;
const unsigned short _TXTATR_TALK		=_TXTATR_NORMAL+7;
const unsigned short _TXTATR_YELP 		=_TXTATR_NORMAL+8;
const unsigned short _TXTATR_FRIEND 	=_TXTATR_NORMAL+9;
const unsigned short _TXTATR_GLOBAL 	=_TXTATR_NORMAL+10;
const unsigned short _TXTATR_GM 		=_TXTATR_NORMAL+11;
const unsigned short _TXTATR_WHISPER 	=_TXTATR_NORMAL+12;
const unsigned short _TXTATR_GHOST	 	=_TXTATR_NORMAL+13;
const unsigned short _TXTATR_SERVE		=_TXTATR_NORMAL+14;
const unsigned short _TXTATR_MY			=_TXTATR_NORMAL+15;

const unsigned short _TXTATR_REGISTER	=_TXTATR_NORMAL+100;
const unsigned short _TXTATR_ENTRANCE	=_TXTATR_NORMAL+101;
const unsigned short _TXTATR_SHOP		=_TXTATR_NORMAL+102;
const unsigned short _TXTATR_PETTALK	=_TXTATR_NORMAL+103;
const unsigned short _TXTATR_CRYOUT		=_TXTATR_NORMAL+104;
const unsigned short _TXTATR_WEBPAGE	=_TXTATR_NORMAL+105;

const unsigned short _TXTATR_NEWMESSAGE	=_TXTATR_NORMAL+106;
const unsigned short _TXTATR_TASK		=_TXTATR_NORMAL+107;

const unsigned short _TXT_SYNWAR_FIRST	=_TXTATR_NORMAL+108;
const unsigned short _TXT_SYNWAR_NEXT	=_TXTATR_NORMAL+109;

const unsigned short _TXTATR_LEAVEWORD		=_TXTATR_NORMAL+110;
const unsigned short _TXTATR_SYNANNOUNCEG	=_TXTATR_NORMAL+111;
const unsigned short _TXTATR_SYNANNOUNCEL	=_TXTATR_NORMAL+114;

const unsigned short _TXTATR_MESSAGEBOX		=_TXTATR_NORMAL+112;
const unsigned short _TXTATR_REJECT			=_TXTATR_NORMAL+113;

const unsigned short _TXTATR_TRACE			=_TXTATR_NORMAL+115;

const unsigned short _TXTATR_MSG_TRADE	=_TXTATR_NORMAL+201;
const unsigned short _TXTATR_MSG_FRIEND	=_TXTATR_NORMAL+202;
const unsigned short _TXTATR_MSG_TEAM	=_TXTATR_NORMAL+203;
const unsigned short _TXTATR_MSG_SYN	=_TXTATR_NORMAL+204;
const unsigned short _TXTATR_MSG_OTHER	=_TXTATR_NORMAL+205;

#endif
