#pragma warning(disable:4786)
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <string>
#include <vector>
#include <map>
#include "TqPackage.h"

#define TQPACK_MAGIC	"DawnPack.TqDigital"
#define TQPACK_VERSION	1001
#define TQPACK_VERSION_OLD	1000

struct TqPackHeader {
	char magic[32];
	DWORD version;
	int number;
};

struct TqPackIndex {
	DWORD uid;
	DWORD size;
	DWORD offset;
};

void TqPackXorRecord ( TqPackIndex *pRecord )
{
	pRecord->uid ^= 0x95279527 ;
	pRecord->offset ^= 0x99589958 ;
	pRecord->size ^= 0x96120059 ;
}

bool g_bTqVersion = false ;

static CRITICAL_SECTION			g_csStringId;
static struct StringIdCriticalSectionInit
{
	StringIdCriticalSectionInit ()	{ InitializeCriticalSection ( &g_csStringId ); }
	~StringIdCriticalSectionInit ()	{ DeleteCriticalSection ( &g_csStringId ); }
} g_csStringIdInit;

static DWORD stringtoid ( const char* str )
{
	int i;
	unsigned int v;
	static unsigned m[70];
	EnterCriticalSection ( &g_csStringId );
	strncpy((char *)m,str,256);
	for (i=0;i<256/4 && m[i];i++) ;
	m[i++]=0x9BE74448,m[i++]=0x66F42C48;
	v=0xF4FA8928;

	__asm {
		mov esi,0x37A8470E		;x0=0x37A8470E
		mov edi,0x7758B42B		;y0=0x7758B42B
		xor ecx,ecx
_loop:
		mov ebx,0x267B0B11		;w=0x267B0B11
		rol v,1
		lea eax,m
		xor ebx,v

		mov eax,[eax+ecx*4]
		mov edx,ebx
		xor esi,eax
		xor edi,eax

		add edx,edi
		or edx,0x2040801		;a=0x2040801
		and edx,0xBFEF7FDF		;c=0xBFEF7FDF

		mov eax,esi
		mul edx
		adc eax,edx
		mov edx,ebx
		adc eax,0

		add edx,esi
		or edx,0x804021			;b=0x804021
		and edx,0x7DFEFBFF		;d=0x7DFEFBFF

		mov esi,eax
		mov eax,edi
		mul edx

		add edx,edx
		adc eax,edx
		jnc _skip
		add eax,2
_skip:
		inc ecx;
		mov edi,eax
		cmp ecx,i
		jnz _loop
		xor esi,edi
		mov v,esi
	}
	LeaveCriticalSection ( &g_csStringId );
	return v;
}

DWORD string_id ( const char* filename )
{
	char buffer[256];
	int i;
	for (i=0;filename[i];i++) {
		if (filename[i]>='A' && filename[i]<='Z') buffer[i]=filename[i]+'a'-'A';
		else if (filename[i]=='/') buffer[i]='\\';
		else buffer[i]=filename[i];
	}
	buffer[i]=0;
	return stringtoid(buffer);
}

static bool NormalizeName ( char *buffer, const char *filename )
{
	if ( !buffer )
		return false ;
	if ( !filename || !filename[0] )
	{
		buffer[0] = 0 ;
		return false ;
	}
	int len = strlen ( filename ) ;
	int i ;
	for ( i=0; i<len; i++ )
	{
		if ( filename[i] >= 'A' && filename[i] <= 'Z' )
			buffer[i] = filename[i] + 'a' - 'A' ;
		else if ( filename[i] == '/' )
			buffer[i] = '\\' ;
		else
			buffer[i] = filename[i] ;
	}
	buffer[i] = 0 ;
	return true ;
}

static void PackageName ( char *buffer, const char *filename )
{
	if ( !g_bTqVersion )
		return ;
	int i = 0 ;
	if ( !filename[0] )
	{
		buffer[0] = 0 ;
		return ;
	}
	do
	{
		char c = filename[i] ;
		if ( c == '\\' || c == 0 )
			break ;
		if ( c >= 'A' && c <= 'Z' )
			c = c + 'a' - 'A' ;
		buffer[i] = c ;
		i++ ;
	}
	while ( filename[i] ) ;
	buffer[i] = 0 ;
}

static DWORD PackageId ( const char *filename )
{
	if ( !g_bTqVersion )
		return 0 ;
	char buffer[260] ;
	PackageName ( buffer, filename ) ;
	if ( strlen ( buffer ) == 0 )
		return 0 ;
	return stringtoid ( buffer ) ;
}

class ITqPack
{
public:
	virtual int			Release		() = 0 ;
	virtual bool		Check		( const char *filename, DWORD *size ) = 0 ;
	virtual int			Reserved2	( int ) = 0 ;
	virtual TQPRESULT	Open		( const char *filename, int ) = 0 ;
	virtual TQPRESULT	Load		( const char *filename, void *buffer, DWORD *size ) = 0 ;
	virtual TQPRESULT	Close		() = 0 ;
	virtual int			Reserved6	( int ) = 0 ;
	virtual int			Reserved7	() = 0 ;
	virtual int			Reserved8	( int ) = 0 ;
	virtual int			Reserved9	( int, int ) = 0 ;
	virtual DWORD		GetAmount	() = 0 ;
	virtual const char*	Reserved11	( int ) = 0 ;
};

struct TqPackCriticalSection
{
	CRITICAL_SECTION	cs ;
	TqPackCriticalSection ()	{ InitializeCriticalSection ( &cs ) ; }
	~TqPackCriticalSection ()	{ DeleteCriticalSection ( &cs ) ; }
} ;

class CTqWdfPack : public ITqPack
{
public:
	CTqWdfPack () ;
	virtual ~CTqWdfPack () ;

	virtual int			Release		() ;
	virtual bool		Check		( const char *filename, DWORD *size ) ;
	virtual int			Reserved2	( int )			{ return 0 ; }
	virtual TQPRESULT	Open		( const char *filename, int ) ;
	virtual TQPRESULT	Load		( const char *filename, void *buffer, DWORD *size ) ;
	virtual TQPRESULT	Close		() ;
	virtual int			Reserved6	( int )			{ return 0 ; }
	virtual int			Reserved7	()				{ return 0 ; }
	virtual int			Reserved8	( int )			{ return 0 ; }
	virtual int			Reserved9	( int, int )	{ return 0 ; }
	virtual DWORD		GetAmount	()				{ return m_mapIndex.size () ; }
	virtual const char*	Reserved11	( int )			{ return "" ; }

	TQPRESULT	Read	( const char *filename, void *buffer, DWORD *size, DWORD pos ) ;

private:
	TqPackIndex*	Find	( const char *filename ) ;
	void			Update	( const char *filename ) ;
	void			Convert	( const char *filename ) ;

	char							m_Reserved[0x400] ;
	TqPackCriticalSection			m_csFile ;
	std::map<DWORD, TqPackIndex*>	m_mapIndex ;
	std::string						m_strName ;
	FILE*							m_File ;
	TqPackIndex*					m_Index ;
	int								m_Number ;
};

CTqWdfPack::CTqWdfPack ()
{
	m_File = 0 ;
	m_Index = 0 ;
	m_Number = 0 ;
}

CTqWdfPack::~CTqWdfPack ()
{
	Close () ;
}

int CTqWdfPack::Release ()
{
	if ( this )
		delete this ;
	return 0 ;
}

TqPackIndex* CTqWdfPack::Find ( const char *filename )
{
	DWORD id = string_id ( filename ) ;
	std::map<DWORD, TqPackIndex*>::iterator it = m_mapIndex.find ( id ) ;
	if ( it != m_mapIndex.end () )
		return it->second ;
	return 0 ;
}

bool CTqWdfPack::Check ( const char *filename, DWORD *size )
{
	DWORD id = string_id ( filename ) ;
	std::map<DWORD, TqPackIndex*>::iterator it = m_mapIndex.find ( id ) ;
	if ( it != m_mapIndex.end () )
	{
		if ( size )
			*size = it->second->size ;
		return true ;
	}
	return false ;
}

TQPRESULT CTqWdfPack::Open ( const char *filename, int )
{
	Update ( filename ) ;

	m_strName = filename ;

	m_File = fopen ( filename, "rb" ) ;
	if ( !m_File )
		return TQP_OPENFAIL ;

	TqPackHeader header ;
	if ( fread ( &header, sizeof ( header ), 1, m_File ) != 1 )
		return TQP_READFAIL ;

	if ( strcmp ( header.magic, TQPACK_MAGIC ) != 0 )
		return TQP_READFAIL ;
	if ( header.version != TQPACK_VERSION )
		return TQP_READFAIL ;

	m_Number = header.number ;
	m_Index = ( TqPackIndex* ) malloc ( header.number * sizeof ( TqPackIndex ) ) ;
	if ( !m_Index )
		return TQP_NOMEMORY ;

	if ( fread ( m_Index, sizeof ( TqPackIndex ), m_Number, m_File ) != ( size_t ) m_Number )
		return TQP_READFAIL ;

	for ( int i = 0; i < m_Number; i++ )
	{
		TqPackXorRecord ( &m_Index[i] ) ;
		m_mapIndex[m_Index[i].uid] = &m_Index[i] ;
	}
	return TQP_OK ;
}

void CTqWdfPack::Update ( const char *filename )
{
	FILE *f = fopen ( filename, "rb" ) ;
	if ( !f )
		return ;
	TqPackHeader header ;
	if ( fread ( &header, sizeof ( header ), 1, f ) != 1 )
		return ;
	fclose ( f ) ;
	if ( header.version == TQPACK_VERSION_OLD )
		Convert ( filename ) ;
}

void CTqWdfPack::Convert ( const char *filename )
{
	if ( !filename )
		return ;
	char szName[260] = "DNP.PACKAGE.UPDATE" ;
	HANDLE hMutex = CreateMutexA ( NULL, FALSE, szName ) ;
	if ( !hMutex )
		return ;
	if ( GetLastError () == ERROR_ALREADY_EXISTS )
		return ;

	FILE *f = fopen ( filename, "r+b" ) ;
	if ( f )
		fseek ( f, 0, SEEK_SET ) ;
	if ( !f )
	{
		ReleaseMutex ( hMutex ) ;
		CloseHandle ( hMutex ) ;
		return ;
	}

	TqPackHeader header ;
	if ( fread ( &header, sizeof ( header ), 1, f ) == 1 )
	{
		m_Number = header.number ;
		m_Index = ( TqPackIndex* ) malloc ( m_Number * sizeof ( TqPackIndex ) ) ;
		if ( m_Index && fread ( m_Index, sizeof ( TqPackIndex ), m_Number, f ) == ( size_t ) m_Number )
		{
			fseek ( f, 0, SEEK_SET ) ;
			header.version = TQPACK_VERSION ;
			if ( fwrite ( &header, sizeof ( header ), 1, f ) == 1 )
			{
				for ( int i = 0; i < m_Number; i++ )
					TqPackXorRecord ( &m_Index[i] ) ;
				fwrite ( m_Index, sizeof ( TqPackIndex ), m_Number, f ) ;
			}
		}
	}
	ReleaseMutex ( hMutex ) ;
	CloseHandle ( hMutex ) ;
	fclose ( f ) ;
}

TQPRESULT CTqWdfPack::Load ( const char *filename, void *buffer, DWORD *size )
{
	TqPackIndex *pf = Find ( filename ) ;
	if ( !pf )
		return TQP_NOTFOUND ;
	if ( pf->size < *size )
		return TQP_RANGE ;
	EnterCriticalSection ( &m_csFile.cs ) ;
	fseek ( m_File, pf->offset, SEEK_SET ) ;
	size_t n = fread ( buffer, 1, *size, m_File ) ;
	LeaveCriticalSection ( &m_csFile.cs ) ;
	if ( n != *size )
		return TQP_READFAIL ;
	return TQP_OK ;
}

TQPRESULT CTqWdfPack::Read ( const char *filename, void *buffer, DWORD *size, DWORD pos )
{
	TqPackIndex *pf = Find ( filename ) ;
	if ( !pf )
		return TQP_NOTFOUND ;
	if ( pf->size < *size + pos )
		return TQP_RANGE ;
	EnterCriticalSection ( &m_csFile.cs ) ;
	fseek ( m_File, pf->offset + pos, SEEK_SET ) ;
	size_t n = fread ( buffer, 1, *size, m_File ) ;
	LeaveCriticalSection ( &m_csFile.cs ) ;
	if ( n != *size )
		return TQP_READFAIL ;
	return TQP_OK ;
}

TQPRESULT CTqWdfPack::Close ()
{
	if ( m_File )
	{
		fclose ( m_File ) ;
		m_File = 0 ;
	}
	if ( m_Index )
	{
		free ( m_Index ) ;
		m_Index = 0 ;
	}
	m_mapIndex.clear () ;
	return TQP_OK ;
}

class CTqPackage ;

class CTqFile
{
public:
	CTqFile ()	{ m_File = 0 ; m_Size = 0 ; m_Pos = 0 ; m_Type = 0 ; m_Package = 0 ; }
	virtual ~CTqFile () ;

	FILE*			m_File ;
	std::string		m_strName ;
	DWORD			m_Size ;
	DWORD			m_Pos ;
	int				m_Type ;
	CTqPackage*		m_Package ;
};

CTqFile::~CTqFile ()
{
	if ( m_File )
	{
		fclose ( m_File ) ;
		m_File = 0 ;
	}
}

class CTqPackage
{
public:
	CTqPackage () ;
	virtual ~CTqPackage () ;

	TQPRESULT	Open		( const char *filename ) ;
	bool		Check		( int type, const char *filename, DWORD *size ) ;
	TQPRESULT	OpenFile	( const char *filename, void *&file ) ;
	TQPRESULT	CloseFile	( CTqFile *file ) ;
	long		Read		( CTqFile *file, void *buffer, DWORD size ) ;
	static bool	Seek		( CTqFile *file, long offset, int mode ) ;
	static long	Tell		( CTqFile *file ) ;
	static bool	IsEof		( CTqFile *file ) ;
	TQPRESULT	Dump		( const char *filename, void *&buffer, DWORD &size, int type ) ;

	DWORD		GetId		()	{ return m_Id ; }

private:
	TQPRESULT	DumpPack	( const char *filename, void *&buffer, DWORD &size ) ;
	TQPRESULT	DumpUnpack	( const char *filename, void *&buffer, DWORD &size ) ;

	DWORD							m_Id ;
	std::string						m_strName ;
	CTqWdfPack*						m_Pack ;
	std::map<std::string, DWORD>	m_mapUnpack ;
	std::map<CTqFile*, CTqFile*>	m_mapFile ;
};

CTqPackage::CTqPackage ()
{
	m_Id = 0 ;
	m_Pack = new CTqWdfPack ;
}

CTqPackage::~CTqPackage ()
{
	if ( m_Pack )
	{
		delete m_Pack ;
		m_Pack = 0 ;
	}
	for ( std::map<CTqFile*, CTqFile*>::iterator it = m_mapFile.begin (); it != m_mapFile.end (); ++it )
	{
		if ( it->second )
			delete it->second ;
	}
	m_mapFile.clear () ;
}

TQPRESULT CTqPackage::Open ( const char *filename )
{
	char szBase[260] = "" ;
	const char *pDot = strrchr ( filename, '.' ) ;
	if ( !pDot )
		strcpy ( szBase, filename ) ;
	else
	{
		int n = pDot - filename ;
		if ( n < 260 )
		{
			strncpy ( szBase, filename, n ) ;
			szBase[n] = 0 ;
		}
	}
	m_strName = szBase ;
	m_Id = string_id ( szBase ) ;
	m_Pack->Open ( filename, 0 ) ;
	return TQP_OK ;
}

bool CTqPackage::Check ( int type, const char *filename, DWORD *size )
{
	if ( type == FILETYPE_ANY )
	{
		WIN32_FILE_ATTRIBUTE_DATA data = { 0 } ;
		if ( GetFileAttributesExA ( filename, GetFileExInfoStandard, &data ) )
		{
			if ( size )
				*size = data.nFileSizeLow ;
			return true ;
		}
		return m_Pack->Check ( filename, size ) ;
	}
	if ( type == FILETYPE_UNPACK )
	{
		WIN32_FILE_ATTRIBUTE_DATA data = { 0 } ;
		if ( !GetFileAttributesExA ( filename, GetFileExInfoStandard, &data ) )
			return false ;
		if ( size )
			*size = data.nFileSizeLow ;
		return true ;
	}
	if ( type == FILETYPE_PACK )
		return m_Pack->Check ( filename, size ) ;
	return false ;
}

TQPRESULT CTqPackage::OpenFile ( const char *filename, void *&file )
{
	DWORD size ;
	int type = FILETYPE_UNPACK ;
	if ( !Check ( FILETYPE_UNPACK, filename, &size ) )
	{
		if ( !Check ( FILETYPE_PACK, filename, &size ) )
			return TQP_NOTFOUND ;
		type = FILETYPE_PACK ;
	}

	CTqFile *pFile = new CTqFile ;
	pFile->m_strName = filename ;
	pFile->m_Type = type ;
	pFile->m_Size = size ;
	pFile->m_Package = this ;
	if ( type == FILETYPE_UNPACK )
	{
		pFile->m_File = fopen ( filename, "rb" ) ;
		if ( !pFile->m_File )
		{
			delete pFile ;
			return TQP_OPENFAIL ;
		}
	}
	m_mapFile[pFile] = pFile ;
	file = pFile ;
	return TQP_OK ;
}

TQPRESULT CTqPackage::CloseFile ( CTqFile *file )
{
	std::map<CTqFile*, CTqFile*>::iterator it = m_mapFile.find ( file ) ;
	if ( it != m_mapFile.end () )
	{
		m_mapFile.erase ( it ) ;
		if ( file )
			delete file ;
	}
	return TQP_OK ;
}

long CTqPackage::Read ( CTqFile *file, void *buffer, DWORD size )
{
	if ( file->m_Type == FILETYPE_UNPACK )
	{
		if ( !file->m_File )
			return -1 ;
		return fread ( buffer, 1, size, file->m_File ) ;
	}
	if ( file->m_Type == FILETYPE_PACK )
	{
		if ( file->m_Size < size + file->m_Pos )
			return -1 ;
		if ( m_Pack->Read ( file->m_strName.c_str (), buffer, &size, file->m_Pos ) == TQP_OK )
		{
			file->m_Pos += size ;
			return size ;
		}
	}
	return -1 ;
}

bool CTqPackage::Seek ( CTqFile *file, long offset, int mode )
{
	if ( file->m_Type == FILETYPE_UNPACK )
	{
		if ( !file->m_File )
			return false ;
		return fseek ( file->m_File, offset, mode ) == 0 ;
	}
	if ( file->m_Type != FILETYPE_PACK )
		return false ;
	if ( file->m_Size < file->m_Pos )
		return false ;
	if ( mode == TQSEEK_SET )
		file->m_Pos = offset ;
	else if ( mode == TQSEEK_CUR )
		file->m_Pos += offset ;
	else if ( mode == TQSEEK_END )
		file->m_Pos = file->m_Size + offset ;
	return true ;
}

long CTqPackage::Tell ( CTqFile *file )
{
	if ( file->m_Type == FILETYPE_UNPACK )
	{
		if ( !file->m_File )
			return -1 ;
		return ftell ( file->m_File ) ;
	}
	if ( file->m_Type != FILETYPE_PACK )
		return -1 ;
	return file->m_Pos ;
}

bool CTqPackage::IsEof ( CTqFile *file )
{
	if ( file->m_Type == FILETYPE_UNPACK )
	{
		if ( !file->m_File )
			return false ;
		return feof ( file->m_File ) != 0 ;
	}
	if ( file->m_Type != FILETYPE_PACK )
		return false ;
	return file->m_Pos == file->m_Size ;
}

TQPRESULT CTqPackage::Dump ( const char *filename, void *&buffer, DWORD &size, int type )
{
	if ( type == FILETYPE_ANY )
	{
		TQPRESULT r = DumpUnpack ( filename, buffer, size ) ;
		if ( r == TQP_OK )
			return TQP_OK ;
		if ( r == TQP_NOTFOUND )
			r = DumpPack ( filename, buffer, size ) ;
		return r ;
	}
	if ( type == FILETYPE_UNPACK )
		return DumpUnpack ( filename, buffer, size ) ;
	if ( type == FILETYPE_PACK )
		return DumpPack ( filename, buffer, size ) ;
	return TQP_INVALID ;
}

TQPRESULT CTqPackage::DumpPack ( const char *filename, void *&buffer, DWORD &size )
{
	DWORD len ;
	if ( !m_Pack->Check ( filename, &len ) )
		return TQP_NOTFOUND ;
	void *p = malloc ( len ) ;
	TQPRESULT r = m_Pack->Load ( filename, p, &len ) ;
	if ( r == TQP_OK )
	{
		buffer = p ;
		size = len ;
		return r ;
	}
	if ( p )
		free ( p ) ;
	return r ;
}

TQPRESULT CTqPackage::DumpUnpack ( const char *filename, void *&buffer, DWORD &size )
{
	WIN32_FILE_ATTRIBUTE_DATA data = { 0 } ;
	if ( !GetFileAttributesExA ( filename, GetFileExInfoStandard, &data ) )
		return TQP_NOTFOUND ;

	DWORD len = data.nFileSizeLow ;
	FILE *f = fopen ( filename, "rb" ) ;
	if ( !f )
		return TQP_OPENFAIL ;
	void *p = malloc ( len ) ;
	DWORD n = fread ( p, 1, len, f ) ;
	fclose ( f ) ;
	if ( n == len )
	{
		buffer = p ;
		size = n ;
		return TQP_OK ;
	}
	if ( p )
		free ( p ) ;
	return TQP_READFAIL ;
}

static std::vector<CTqPackage*>	g_vecPackage;

static CTqPackage* FindPackage ( DWORD id )
{
	if ( !g_bTqVersion )
		return 0 ;
	for ( DWORD n = 0; n < g_vecPackage.size (); n++ )
	{
		if ( g_vecPackage[n]->GetId () == id )
			return g_vecPackage[n] ;
	}
	return 0 ;
}

static CTqPackage* FindFilePackage ( const char *filename )
{
	if ( !g_bTqVersion )
		return 0 ;
	return FindPackage ( PackageId ( filename ) ) ;
}

TQPACKAGE_API
TQPRESULT TqPackagesOpen ( const char *filename )
{
	if ( !g_bTqVersion )
		return TQP_OK ;
	char szName[260] ;
	NormalizeName ( szName, filename ) ;
	DWORD id = stringtoid ( szName ) ;
	if ( FindPackage ( id ) )
		return TQP_OK ;

	CTqPackage *pPackage = new CTqPackage ;
	TQPRESULT r = pPackage->Open ( szName ) ;
	if ( r == TQP_OK )
		g_vecPackage.push_back ( pPackage ) ;
	else if ( pPackage )
		delete pPackage ;
	return r ;
}

TQPACKAGE_API
void TqPackagesClose ( const char *filename )
{
	if ( !g_bTqVersion )
		return ;
	if ( !filename )
	{
		for ( DWORD n = 0; n < g_vecPackage.size (); n++ )
		{
			if ( g_vecPackage[n] )
				delete g_vecPackage[n] ;
		}
		g_vecPackage.erase ( g_vecPackage.begin (), g_vecPackage.end () ) ;
		return ;
	}

	char szName[260] ;
	NormalizeName ( szName, filename ) ;
	DWORD id = stringtoid ( szName ) ;
	for ( std::vector<CTqPackage*>::iterator it = g_vecPackage.begin (); it != g_vecPackage.end (); ++it )
	{
		CTqPackage *pPackage = *it ;
		if ( pPackage->GetId () == id )
		{
			g_vecPackage.erase ( it ) ;
			if ( pPackage )
				delete pPackage ;
			return ;
		}
	}
}

TQPACKAGE_API
bool TqFCheck ( const char *filename, FILETYPE type )
{
	if ( !g_bTqVersion )
		return false ;
	if ( filename && filename[0] )
	{
		char szName[260] ;
		NormalizeName ( szName, filename ) ;
		CTqPackage *pPackage = FindFilePackage ( szName ) ;
		if ( pPackage )
			return pPackage->Check ( type, szName, 0 ) ;
	}
	return false ;
}

TQPACKAGE_API
TQPRESULT TqFDump ( const char *filename, void *&buffer, unsigned long &size )
{
	if ( !g_bTqVersion )
		return TQP_INVALID ;
	if ( filename && filename[0] )
	{
		char szName[260] ;
		NormalizeName ( szName, filename ) ;
		CTqPackage *pPackage = FindFilePackage ( szName ) ;
		if ( pPackage )
			return pPackage->Dump ( szName, buffer, size, FILETYPE_ANY ) ;
		return TQP_NOTFOUND ;
	}
	return TQP_INVALID ;
}

TQPACKAGE_API
TQPRESULT TqFUndump ( void *buffer )
{
	if ( !g_bTqVersion )
		return TQP_INVALID ;
	if ( buffer )
		free ( buffer ) ;
	return TQP_OK ;
}

TQPACKAGE_API
TQPRESULT TqFOpen ( const char *filename, void *&file )
{
	if ( !g_bTqVersion )
		return TQP_INVALID ;
	if ( filename && filename[0] )
	{
		char szName[260] ;
		NormalizeName ( szName, filename ) ;
		CTqPackage *pPackage = FindFilePackage ( szName ) ;
		if ( pPackage )
			return pPackage->OpenFile ( szName, file ) ;
		file = 0 ;
		return TQP_NOTFOUND ;
	}
	return TQP_INVALID ;
}

TQPACKAGE_API
TQPRESULT TqFClose ( void *file )
{
	if ( !g_bTqVersion )
		return TQP_INVALID ;
	CTqFile *pFile = ( CTqFile* ) file ;
	if ( pFile && pFile->m_Package )
		return pFile->m_Package->CloseFile ( pFile ) ;
	return TQP_INVALID ;
}

TQPACKAGE_API
long TQFRead ( void *buffer, unsigned long size, unsigned long count, void *file )
{
	if ( !g_bTqVersion )
		return 0 ;
	CTqFile *pFile = ( CTqFile* ) file ;
	if ( !pFile || !pFile->m_Package )
		return -1 ;
	long n = pFile->m_Package->Read ( pFile, buffer, size * count ) ;
	if ( n > 0 )
		return ( unsigned long ) n / size ;
	return n ;
}

TQPACKAGE_API
bool TqFSeek ( void *file, long offset, TQSEEKMODE mode )
{
	if ( !g_bTqVersion )
		return false ;
	CTqFile *pFile = ( CTqFile* ) file ;
	if ( pFile && pFile->m_Package )
		return CTqPackage::Seek ( pFile, offset, mode ) ;
	return false ;
}

TQPACKAGE_API
unsigned long TqFTell ( void *file )
{
	if ( !g_bTqVersion )
		return 0 ;
	CTqFile *pFile = ( CTqFile* ) file ;
	if ( !pFile )
		return ( unsigned long ) -1 ;
	return CTqPackage::Tell ( pFile ) ;
}

TQPACKAGE_API
bool TqFIsEof ( void *file )
{
	if ( !g_bTqVersion )
		return false ;
	CTqFile *pFile = ( CTqFile* ) file ;
	if ( !pFile )
		return true ;
	if ( pFile->m_Package )
		return CTqPackage::IsEof ( pFile ) ;
	return false ;
}

TQPACKAGE_API
long TqFGetLen ( void *file )
{
	if ( !g_bTqVersion )
		return 0 ;
	CTqFile *pFile = ( CTqFile* ) file ;
	if ( pFile )
		return pFile->m_Size ;
	return -1 ;
}

TQPACKAGE_API
long TqFGetVersion ()
{
	g_bTqVersion = true ;
	return TQPACK_VERSION ;
}
