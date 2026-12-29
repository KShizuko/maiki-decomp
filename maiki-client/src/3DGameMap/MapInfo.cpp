#include "3DGameMap.h"
#include "GamedataSet.h"
#include <map>
#include <string>
const int _REGIONNAME_POSY = 130;
const int _REGIONDES_POSX = 930;
const int _REGIONDES_POSY = 180;
const DWORD _REGION_TYPE_DESC		= 0x10000;
const DWORD _REGION_TYPE_GOBALDESC	= 0x20000;

const DWORD _REGION_COLOR[] = {0X00DB7E5B, 0X009C48A9, 0X00B42BB4, 0X0033419B, 0X004CBACA, 0X0090D158, 0X003B504D,  0X00DBD4C7};

void CGameMap::ShowCell(BOOL bGride, BOOL bMask, BOOL bArea, BOOL bAltitude)
{
	CMyPos posShow;
	this->Screen2Cell(0, 0, posShow.x, posShow.y);
	int nCellHeight = _CELL_HEIGHT*this->GetScale()/_NORMAL_SCALE;
	int nCellWidth = _CELL_WIDTH*this->GetScale()/_NORMAL_SCALE;

	for(int i = posShow.x; i < posShow.x + CMyBitmap::GetScreenWidth()/nCellWidth*4; i++)
	{
		for(int j = posShow.y - CMyBitmap::GetScreenHeight()/nCellHeight; j < posShow.y + CMyBitmap::GetScreenHeight()/nCellHeight; j++)
		{
			if(i<0 || j<0)
				continue;
			if(i >= m_sizeMap.iWidth && j >= m_sizeMap.iHeight)
				continue;
			unsigned short* pCellInfo = this->GetCell(i, j);
			if(!pCellInfo)
				continue;
			CMyPos posShow;
			CMyPos posWorld;
			this->Cell2World(i, j, posWorld.x, posWorld.y);
			this->World2Screen(posWorld.x, posWorld.y, posShow.x, posShow.y);
			this->MapScaleShowPos(posShow.x, posShow.y);
			if(bMask && this->GetGroundMask(i, j) != 0)
			{
				CMyBitmap::ShowLine(posShow.x, posShow.y-nCellHeight/2, posShow.x, posShow.y+nCellHeight/2, 0xffff0000);
				CMyBitmap::ShowLine(posShow.x-nCellWidth/2, posShow.y, posShow.x+nCellWidth/2, posShow.y, 0xffff0000);
			}
			short sAltitude = this->GetGroundAltitude(i, j);
			if(bAltitude && sAltitude != 0)
			{
				char szInfo[16];
				sprintf(szInfo, "%d", sAltitude);
				CMySize sizeFont;
				CMyBitmap::GetFontSize(sizeFont);
				int nLen = strlen(szInfo);
				CMyBitmap::ShowString(posShow.x - nLen*sizeFont.iWidth/2, posShow.y - sizeFont.iHeight/2 + 6,
					0xffff00, szInfo);
			}
			CMyPos posCell={i, j};
			int nIndex = this->GetExitIndex(posCell);
			if(nIndex >= 0)
			{
				char szInfo[16];
				sprintf(szInfo, "E%d", nIndex);
				CMySize sizeFont;
				CMyBitmap::GetFontSize(sizeFont);
				int nLen = strlen(szInfo);
				CMyBitmap::ShowString(posShow.x - nLen*sizeFont.iWidth/2, posShow.y - sizeFont.iHeight/2,
					0xffff00, szInfo);
			}
			if(bGride)
			{
				CMyBitmap::ShowLine(posShow.x - nCellWidth/2, posShow.y, posShow.x, posShow.y - nCellHeight/2, 0xff00ff00);
				CMyBitmap::ShowLine(posShow.x - nCellWidth/2, posShow.y, posShow.x, posShow.y + nCellHeight/2, 0xff00ff00);
				CMyBitmap::ShowLine(posShow.x + nCellWidth/2, posShow.y, posShow.x, posShow.y - nCellHeight/2, 0xff00ff00);
				CMyBitmap::ShowLine(posShow.x + nCellWidth/2, posShow.y, posShow.x, posShow.y + nCellHeight/2, 0xff00ff00);
			}
		}
	}
}
void CGameMap::ProcessRegion(CMyPos posCell)
{
	CTerrainLayer* pLayer = this->GetTerrainLayer();
	if(pLayer)
	{
		int nAmount = pLayer->GetRegionAmount();
		int i;
		for(i = 0; i < nAmount; i ++)
		{
			DWORD dwTimeNow = ::TimeGet();
			C2DMapRegion* pRegion = pLayer->GetRegionByINdex(i);
			if(pRegion)
			{
				RegionInfo* pInfo =  pRegion->GetInfo();
				if((pInfo->m_dwType & _REGION_TYPE_DESC) &&
						posCell.x >= pInfo->m_posCell.x &&
						posCell.y >= pInfo->m_posCell.y &&
						posCell.x <= pInfo->m_posCell.x+pInfo->m_dwCx &&
						posCell.y <= pInfo->m_posCell.y+pInfo->m_dwCy &&
						(!pInfo->m_bAccess ||dwTimeNow - pInfo->m_dwAccessTime > 60 * 10 * 1000))
				{
					if(strcmp(m_szRegionName, pInfo->m_szString[1]) ==0)
					{
						break;
					}
					else
					{
						if(!m_bRegionNameChangeCount)
						{
							m_bRegionNameChangeCount = true;
							m_dwRegionNameChangeBegin = dwTimeNow;
							pInfo->m_dwAccessTime = dwTimeNow;
							break;
						}
						else
						{
							if(::TimeGet() - m_dwRegionNameChangeBegin > 3000)
							{
								strcpy(m_szRegionEffect, pInfo->m_szString[0]);
								strcpy(m_szRegionName, pInfo->m_szString[1]);
								strcpy(m_szRegionDes, pInfo->m_szString[2]);
								m_dwNameColor = _REGION_COLOR[pInfo->m_nNColor];
								m_dwDesColor = _REGION_COLOR[pInfo->m_nDColor];
								m_dwRegionShowTime = pInfo->m_nShowTime;

								m_RegionNShowType = pInfo->m_nNShowType;
								m_RegionDShowType = pInfo->m_nDShowType;
								m_RegionDPos	= pInfo->m_nDShowPos;

								m_dwRegionEffectBegin = dwTimeNow;
								m_bShowRegionEffect = true;
								m_bRegionNameChangeCount = false;
								int nDAccess = pInfo->m_nDAccess;
								pInfo->m_bAccess = true;
								if(nDAccess == 1)
								{
									pInfo->m_nDAccess = 2;
									m_bShowRegionDes = true;
								}
								else if(nDAccess == 0)
									m_bShowRegionDes = true;
								else
									m_bShowRegionDes = false;
								break;
							}
						}
					}
				}
			}

		}
		if(i >= nAmount)
		{
			if(strcmp(m_szRegionName, "") !=0)
			{
				if(!m_bRegionNameChangeCount)
				{
					m_bRegionNameChangeCount = true;
					m_dwRegionNameChangeBegin = ::TimeGet();
				}
				else
				{
					if(::TimeGet() - m_dwRegionNameChangeBegin > 3000)
					{
						m_bRegionNameChangeCount = false;
					}
				}
			}
		}
		else
		{
			m_bShowGobalRegionEffect = false;
		}
		if(m_bShowGobalRegionEffect)
		{
			m_bShowGobalRegionEffect = false;
			int nAmount = pLayer->GetRegionAmount();
			for(int i = 0; i < nAmount; i ++)
			{
				C2DMapRegion* pRegion = pLayer->GetRegionByINdex(i);
				if(pRegion)
				{
					RegionInfo* pInfo =  pRegion->GetInfo();
					if(pInfo->m_dwType & _REGION_TYPE_GOBALDESC)
					{
						strcpy(m_szRegionEffect, pInfo->m_szString[0]);
						strcpy(m_szRegionName, pInfo->m_szString[1]);
						strcpy(m_szRegionDes, pInfo->m_szString[2]);
						m_dwNameColor = _REGION_COLOR[pInfo->m_nNColor];
						m_dwDesColor = _REGION_COLOR[pInfo->m_nDColor];
						m_dwRegionShowTime = pInfo->m_nShowTime;
						m_RegionNShowType = pInfo->m_nNShowType;
						m_RegionDShowType = pInfo->m_nDShowType;
						m_RegionDPos	= pInfo->m_nDShowPos;
						m_dwRegionEffectBegin = ::TimeGet();
						m_bShowRegionEffect = true;
						break;
					}
				}
			}
		}

	}
}
void CGameMap::ShowRegionName()
{
	CMySize sizeFont = {1, 1};
	CMyBitmap::GetFontSize(sizeFont);
	int nX = CMyBitmap::GetScreenWidth() - 60 - strlen(m_szRegionName) * sizeFont.iWidth;
	CMyBitmap::ShowString(nX, 0, 0xffffff00, m_szRegionName);

	CMyPos posBg, posWorld;
	this->Screen2World(CMyBitmap::GetScreenWidth()/2, CMyBitmap::GetScreenHeight()/2, posWorld.x, posWorld.y);
	this->World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
	m_pRegionEffect->Show(posBg);
	m_pRegionEffect->Process();
	if(m_bShowRegionEffect)
	{
		if(strcmp(m_szRegionEffect, "NULL") == 0)
		{
			BOOL bShowOk = true;
			switch(m_RegionNShowType)
			{
			case 1:
				bShowOk = this->ShowRegionNameFade();
				break;
			case 2:
				bShowOk = this->ShowRegionNameRoll();
				break;
			case 3:
				bShowOk = this->ShowRegionNameWindow();
				break;
			default:
				break;
			}

			if(m_bShowRegionDes)
			{
				switch(m_RegionDShowType)
				{
				case 1:
					bShowOk = !this->ShowRegionDesFade(m_RegionDPos);
					break;
				case 2:
					bShowOk = !this->ShowRegionDesRoll(m_RegionDPos);
					break;
				case 3:
					bShowOk = !this->ShowRegionDesWindow(m_RegionDPos);
					break;
				default:
					break;
				}
			}

			m_bShowRegionEffect = bShowOk;
		}
		else
		{
			m_pRegionEffect->Add(m_szRegionEffect);
			m_bShowRegionEffect = false;
		}
	}
}
BOOL	CGameMap::ShowRegionNameFade()
{
	const DWORD dwShowDelay = 1000;
	const DWORD dwStayTime = m_dwRegionShowTime;
	DWORD dwTimePass = ::TimeGet() - m_dwRegionEffectBegin;
	if(dwTimePass > dwShowDelay*2+dwStayTime)
	{
		return TRUE;
	}
	else
	{
		DWORD dwAlpha = 0xfd;

		if(dwTimePass < dwShowDelay)
		{
			dwAlpha = dwAlpha*dwTimePass/dwShowDelay;
			if(dwAlpha > 0xfd)
				dwAlpha = 0xfd;
		}
		else if(dwTimePass > dwShowDelay+dwStayTime)
		{
			dwAlpha = 0xfd-dwAlpha*(dwTimePass-dwShowDelay-dwStayTime)/dwShowDelay;
			if(dwAlpha > 0xfd)
				dwAlpha = 0xfd;
			if(dwAlpha < 0)
				dwAlpha = 0;
		}
		else
		{
			dwAlpha = 0xff;
		}
		
		const int nNameFontSize = 48;
		CMyPos posStr = {(int)(CMyBitmap::GetScreenWidth()/2 - nNameFontSize/2 * strlen(m_szRegionName)/2), _REGIONNAME_POSY};
		
		CMyBitmap::ShowString(posStr.x, posStr.y, m_dwNameColor | (dwAlpha << 24), m_szRegionName, (char*)GameDataSetQuery()->GetStr(50000), nNameFontSize, true);		
	}
	
	return FALSE;
}

BOOL	CGameMap::ShowRegionDesFade(BOOL bTline)
{
	const DWORD dwShowDelay = 1000;
	const DWORD dwStayTime = m_dwRegionShowTime;
	DWORD dwTimePass = ::TimeGet() - m_dwRegionEffectBegin;
	if(dwTimePass > dwShowDelay*2+dwStayTime)
	{
		return TRUE;
	}
	else
	{
		DWORD dwAlpha = 0xfd;
		if(dwTimePass < dwShowDelay)
		{
			dwAlpha = dwAlpha*dwTimePass/dwShowDelay;
			if(dwAlpha > 0xfd)
				dwAlpha = 0xfd;
		}
		else if(dwTimePass > dwShowDelay+dwStayTime)
		{
			dwAlpha = 0xfd-dwAlpha*(dwTimePass-dwShowDelay-dwStayTime)/dwShowDelay;
			if(dwAlpha > 0xfd)
				dwAlpha = 0xfd;
			if(dwAlpha < 0)
				dwAlpha = 0;
		}
		else
		{
			dwAlpha = 0xff;
		}
		
		const int nFontSize = 18;
		
		char Static[128] ;
		
		strcpy(Static,m_szRegionDes);
		
		if(!Static || strlen(Static)==0)
			return TRUE;	
		
		int nMaxLen = 32;
		
		if (bTline)
			nMaxLen = 32;
		else
			nMaxLen = 20;
		
		int nDescLine = 0 ;
		int nCharIndex[64];
		nCharIndex[0] = 0;
		
		int nSingle = 0;
		int nLineNum = 0;
		for ( int i = 0; i < strlen ( Static) && nDescLine < 63; i++ )
		{
			if ( CMyBitmap::IsDBCSLeadByte( Static, i ) )
			{
				nLineNum += 2;
				i++;
			}
			else 
			{
				nSingle++;
				nLineNum++;
			}
			if ( nLineNum >= nMaxLen )
			{
				if ( strcmp( GameDataSetQuery()->GetVersionInfo(), "English" ) == 0 )
				{
					for ( int j = i; j > i - nMaxLen; j-- )
					{
						if ( Static[j] == ' ' )
						{
							i -= i - j;
							break;
						}
					}
				}
				if ( nSingle % 2 == 0 )
				{
					nSingle = 0;
					nLineNum = 0;
					nDescLine++;
					nCharIndex[nDescLine] = i + 1;
				}
				else
				{
					nDescLine++;
					nCharIndex[nDescLine] = i - ( nLineNum - nMaxLen );
					i -= nLineNum - 2;
					nSingle = 0;
					nLineNum = 0;
				}
			}
		}
		if ( nLineNum < nMaxLen && nLineNum != 0 )
		{
			nDescLine++ ;
			nCharIndex[nDescLine] = i;
		}
		
		char strTemp[64] = {0};
		int nOffset = 0;
		for (i = 0; i < nDescLine; i++ )
		{
			strncpy ( strTemp, Static + nCharIndex[i], nCharIndex[i + 1] - nCharIndex[i] );
			strTemp[nCharIndex[i + 1] - nCharIndex[i]] = '\0';
			
			if (bTline) 
			{
				CMyPos posStr = {_REGIONDES_POSX, _REGIONDES_POSY};
				CMyBitmap::ShowTString (posStr.x - nOffset,
					posStr.y ,
					m_dwDesColor | (dwAlpha << 24),
					strTemp,(char*)GameDataSetQuery()->GetStr(50000),nFontSize,true) ;
				nOffset += 26;
			}
			else
			{
				CMyPos posStr = {(int)(CMyBitmap::GetScreenWidth()/2 - nFontSize/2 * strlen(strTemp)/2), _REGIONNAME_POSY + 50};
				CMyBitmap::ShowString (posStr.x,
					posStr.y + nOffset,
					m_dwDesColor | (dwAlpha << 24),
					strTemp,(char*)GameDataSetQuery()->GetStr(50000),nFontSize,true) ;
				nOffset += 26;
			}
		}
	}
	
	return FALSE;
}

BOOL	CGameMap::ShowRegionNameRoll()
{
	const DWORD dwShowDelay = 1000;
	const DWORD dwStayTime = m_dwRegionShowTime;
	DWORD dwAlpha = 0xfd;
	
	const int nFontSize = 48;
	CMyPos posStrE = {(int)(CMyBitmap::GetScreenWidth()/2 - nFontSize/2 * strlen(m_szRegionName)/2), _REGIONNAME_POSY};
	CMyPos posStrS = {(int)(CMyBitmap::GetScreenWidth()/2 + nFontSize/2 * strlen(m_szRegionName)/2), _REGIONNAME_POSY};
	
	DWORD dwTimePass = ::TimeGet() - m_dwRegionEffectBegin;
	int nStrlen = strlen(m_szRegionName); 
	
	int MoveX = posStrS.x - dwTimePass/45;
	if (MoveX <= posStrE.x)
	{
		MoveX = posStrE.x;
	}
	
	CMyBitmap::ShowString(MoveX, posStrE.y, m_dwNameColor | (dwAlpha << 24),m_szRegionName , (char*)GameDataSetQuery()->GetStr(50000), nFontSize, true);							
	
	return FALSE;
}

BOOL	CGameMap::ShowRegionDesRoll(BOOL bTline)
{
	const DWORD dwShowDelay = 1000;
	const DWORD dwStayTime = m_dwRegionShowTime;
	DWORD dwAlpha = 0xfd;
	DWORD dwTimePass = ::TimeGet() - m_dwRegionEffectBegin;
	
	char Static[128] ;
	
	strcpy(Static,m_szRegionDes);
	
	if(!Static || strlen(Static)==0)
		return TRUE;	
	
	int nMaxLen = 32;
	if (bTline)
		nMaxLen = 32;
	else
		nMaxLen = 20;
	
	int nDescLine = 0 ;
	int nCharIndex[64];
	nCharIndex[0] = 0;
	
	int nSingle = 0;
	int nLineNum = 0;
	for ( int i = 0; i < strlen ( Static) && nDescLine < 63; i++ )
	{
		if ( CMyBitmap::IsDBCSLeadByte( Static, i ) )
		{
			nLineNum += 2;
			i++;
		}
		else 
		{
			nSingle++;
			nLineNum++;
		}
		if ( nLineNum >= nMaxLen )
		{
			if ( strcmp( GameDataSetQuery()->GetVersionInfo(), "English" ) == 0 )
			{
				for ( int j = i; j > i - nMaxLen; j-- )
				{
					if ( Static[j] == ' ' )
					{
						i -= i - j;
						break;
					}
				}
			}
			if ( nSingle % 2 == 0 )
			{
				nSingle = 0;
				nLineNum = 0;
				nDescLine++;
				nCharIndex[nDescLine] = i + 1;
			}
			else
			{
				nDescLine++;
				nCharIndex[nDescLine] = i - ( nLineNum - nMaxLen );
				i -= nLineNum - 2;
				nSingle = 0;
				nLineNum = 0;
			}
		}
	}
	if ( nLineNum < nMaxLen && nLineNum != 0 )
	{
		nDescLine++ ;
		nCharIndex[nDescLine] = i;
	}
	
	char strTemp[64] = {0};
	int nOffset = 0;
	const int nFontSize = 18;
	
	for (i = 0; i < nDescLine; i++ )
	{
		strncpy ( strTemp, Static + nCharIndex[i], nCharIndex[i + 1] - nCharIndex[i] );
		strTemp[nCharIndex[i + 1] - nCharIndex[i]] = '\0';
	
		if (bTline) 
		{
			CMyPos posStrS = {_REGIONDES_POSX, _REGIONDES_POSY + 400};
			CMyPos posStrE = {_REGIONDES_POSX, _REGIONDES_POSY};
			
			int nStrlen = strlen(strTemp); 
			
			int MoveY = posStrS.y - dwTimePass/45;
			if (MoveY <= posStrE.y)
			{
				MoveY = posStrE.y;
				return TRUE;
			}		
			CMyBitmap::ShowTString(posStrE.x + nOffset, MoveY, m_dwDesColor | (dwAlpha << 24),strTemp , (char*)GameDataSetQuery()->GetStr(50000), nFontSize, true);							
			nOffset +=26;			
		}
		else
		{		
			CMyPos posStrE = {(int)(CMyBitmap::GetScreenWidth()/2 - nFontSize/2 * strlen(strTemp)/2), _REGIONNAME_POSY + 50};
			CMyPos posStrS = {(int)(CMyBitmap::GetScreenWidth()/2 + nFontSize/2 * strlen(strTemp)/2), _REGIONNAME_POSY + 50};
			

			int nStrlen = strlen(strTemp); 
			int MoveX = posStrS.x - dwTimePass/33;
			if (MoveX <= posStrE.x)
			{
				MoveX = posStrE.x;
				return TRUE;
			}
			CMyBitmap::ShowString(MoveX , posStrS.y + nOffset, m_dwDesColor | (dwAlpha << 24),strTemp , (char*)GameDataSetQuery()->GetStr(50000), nFontSize, true);	
			nOffset +=26;
		}
	}						
	
	return FALSE;
}

BOOL	CGameMap::ShowRegionNameWindow()
{
	const DWORD dwShowDelay = 1000;
	const DWORD dwStayTime = m_dwRegionShowTime;
	DWORD dwAlpha = 0xfd;
	DWORD dwTimePass = ::TimeGet() - m_dwRegionEffectBegin;
	if(dwTimePass > dwShowDelay*2+dwStayTime)
	{
		return TRUE;
	}
	
	char szRegionDes1[128] = "";
	char szRegionDes2[128] = "";
	char ss[2] ="";
	int  nIndex = 0;
	for(int i=0;i<strlen(m_szRegionName);i++)
	{
		ss[0] = m_szRegionName[i];
		ss[1] = m_szRegionName[i+1];
		if ( ( BYTE )ss[0] > 0x80  && ( BYTE )ss[0] < 0xfe)
		{
			i++;
			nIndex++;
			if (nIndex%2 == 0)
			{
				strncat(szRegionDes2,ss,2);
				strcat(szRegionDes1,"  \0");
			}
			else
			{
				strncat(szRegionDes1,ss,2);
				strcat(szRegionDes2,"  \0");							
			}
		}
		else
		{
			nIndex++;
			if (nIndex%2 == 0)
			{
				strncat(szRegionDes2,ss,1);
				strcat(szRegionDes1," \0");
			}
			else
			{
				strncat(szRegionDes1,ss,1);
				strcat(szRegionDes2," \0");							
			}
		}
	}
	const int nFontSize = 48;
	CMyPos posStr = {(int)(CMyBitmap::GetScreenWidth()/2 - nFontSize/2 * strlen(m_szRegionName)/2), _REGIONNAME_POSY};
	
	if (dwTimePass < dwShowDelay)
		CMyBitmap::ShowString(posStr.x, posStr.y, m_dwNameColor | (dwAlpha << 24), szRegionDes1, (char*)GameDataSetQuery()->GetStr(50000), nFontSize, true);				
	else if (dwTimePass > dwShowDelay+dwStayTime) 
	{
		CMyBitmap::ShowString(posStr.x, posStr.y, m_dwNameColor | (dwAlpha << 24), szRegionDes2, (char*)GameDataSetQuery()->GetStr(50000), nFontSize, true);				
	}
	else
	{
		CMyBitmap::ShowString(posStr.x, posStr.y, m_dwNameColor | (dwAlpha << 24), szRegionDes2, (char*)GameDataSetQuery()->GetStr(50000), nFontSize, true);						
		CMyBitmap::ShowString(posStr.x, posStr.y, m_dwNameColor | (dwAlpha << 24), szRegionDes1, (char*)GameDataSetQuery()->GetStr(50000), nFontSize, true);						
	}		
	return FALSE;
}

BOOL	CGameMap::ShowRegionDesWindow(BOOL bTline)
{
	
	const DWORD dwShowDelay = 1000;
	const DWORD dwStayTime = m_dwRegionShowTime;
	DWORD dwAlpha = 0xfd;
	DWORD dwTimePass = ::TimeGet() - m_dwRegionEffectBegin;
	if(dwTimePass > dwShowDelay*2+dwStayTime)
	{
		return TRUE;
	}
	
	char Static[128] ;
	
	strcpy(Static,m_szRegionDes);
	
	if(!Static || strlen(Static)==0)
		return TRUE;	
	
	int nMaxLen = 32;

	if (bTline)
		nMaxLen = 32;
	else
		nMaxLen = 20;

	int nDescLine = 0 ;
	int nCharIndex[64];
	nCharIndex[0] = 0;
	
	int nSingle = 0;
	int nLineNum = 0;
	for ( int i = 0; i < strlen ( Static) && nDescLine < 63; i++ )
	{
		if ( CMyBitmap::IsDBCSLeadByte( Static, i ) )
		{
			nLineNum += 2;
			i++;
		}
		else 
		{
			nSingle++;
			nLineNum++;
		}
		if ( nLineNum >= nMaxLen )
		{
			if ( strcmp( GameDataSetQuery()->GetVersionInfo(), "English" ) == 0 )
			{
				for ( int j = i; j > i - nMaxLen; j-- )
				{
					if ( Static[j] == ' ' )
					{
						i -= i - j;
						break;
					}
				}
			}
			if ( nSingle % 2 == 0 )
			{
				nSingle = 0;
				nLineNum = 0;
				nDescLine++;
				nCharIndex[nDescLine] = i + 1;
			}
			else
			{
				nDescLine++;
				nCharIndex[nDescLine] = i - ( nLineNum - nMaxLen );
				i -= nLineNum - 2;
				nSingle = 0;
				nLineNum = 0;
			}
		}
	}
	if ( nLineNum < nMaxLen && nLineNum != 0 )
	{
		nDescLine++ ;
		nCharIndex[nDescLine] = i;
	}
	
	char strTemp[64] = {0};
	int nOffset = 0;
	for (i = 0; i < nDescLine; i++ )
	{
		strncpy ( strTemp, Static + nCharIndex[i], nCharIndex[i + 1] - nCharIndex[i] );
		strTemp[nCharIndex[i + 1] - nCharIndex[i]] = '\0';
		
		char szRegionDes1[128] = "";
		char szRegionDes2[128] = "";
		char ss[2] ="";
		int  nIndex = 0;
		
		for(int i=0;i<strlen(strTemp);i++)
		{
			ss[0] = strTemp[i];
			ss[1] = strTemp[i+1];
			if ( ( BYTE )ss[0] > 0x80  && ( BYTE )ss[0] < 0xfe)
			{
				i++;
				nIndex++;
				if (nIndex%2 == 0)
				{
					strncat(szRegionDes2,ss,2);
					if (bTline) 
						strcat(szRegionDes1," \0");
					else
						strcat(szRegionDes1," \0");					
				}
				else
				{
					strncat(szRegionDes1,ss,2);
					if (bTline)
						strcat(szRegionDes2," \0");
					else
						strcat(szRegionDes2,"  \0");
				}
			}
			else
			{
				nIndex++;
				if (nIndex%2 == 0)
				{
					strncat(szRegionDes2,ss,1);
					strcat(szRegionDes1," \0");
				}
				else
				{
					strncat(szRegionDes1,ss,1);
					strcat(szRegionDes2," \0");							
				}
			}
		}
		const int nFontSize = 18;
		if (bTline) 
		{
			CMyPos posStr = {_REGIONDES_POSX, _REGIONDES_POSY};
			if (dwTimePass < dwShowDelay)
			{
				CMyBitmap::ShowTString(posStr.x-nOffset, posStr.y, m_dwDesColor | (dwAlpha << 24), szRegionDes1, (char*)GameDataSetQuery()->GetStr(50000), nFontSize, true);				
			}
			else if (dwTimePass > dwShowDelay+dwStayTime) 
			{
				CMyBitmap::ShowTString(posStr.x-nOffset, posStr.y , m_dwDesColor | (dwAlpha << 24), szRegionDes2, (char*)GameDataSetQuery()->GetStr(50000), nFontSize, true);				
				CMyBitmap::ShowTString(posStr.x-nOffset, posStr.y , m_dwDesColor | (dwAlpha << 24), szRegionDes1, (char*)GameDataSetQuery()->GetStr(50000), nFontSize, true);						
			}
			else
				CMyBitmap::ShowTString(posStr.x-nOffset, posStr.y, m_dwDesColor | (dwAlpha << 24), szRegionDes2, (char*)GameDataSetQuery()->GetStr(50000), nFontSize, true);									
			nOffset += nFontSize;
		}
		else
		{
			CMyPos posStr = {(int)(CMyBitmap::GetScreenWidth()/2 - nFontSize/2 * strlen(strTemp)/2), _REGIONNAME_POSY + 50};
			if (dwTimePass < dwShowDelay)
			{
				CMyBitmap::ShowString(posStr.x, posStr.y + nOffset, m_dwDesColor | (dwAlpha << 24), szRegionDes1, (char*)GameDataSetQuery()->GetStr(50000), nFontSize, true);				
			}
			else if (dwTimePass > dwShowDelay+dwStayTime) 
			{
				CMyBitmap::ShowString(posStr.x, posStr.y + nOffset, m_dwDesColor | (dwAlpha << 24), szRegionDes2, (char*)GameDataSetQuery()->GetStr(50000), nFontSize, true);				
			}
			else
			{
				CMyBitmap::ShowString(posStr.x, posStr.y + nOffset, m_dwDesColor | (dwAlpha << 24), szRegionDes1, (char*)GameDataSetQuery()->GetStr(50000), nFontSize, true);				
				CMyBitmap::ShowString(posStr.x, posStr.y +nOffset, m_dwDesColor | (dwAlpha << 24), szRegionDes2, (char*)GameDataSetQuery()->GetStr(50000), nFontSize, true);									
				
			}
			nOffset += nFontSize;
		}
	}
	return FALSE;
}
