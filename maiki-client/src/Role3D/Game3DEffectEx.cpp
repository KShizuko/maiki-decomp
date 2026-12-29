#include "Game3DEffectEx.h"
#include "3DEffect.h"
#include "GameDataSet.h"
#include "ND_Bitmap.h"
#include "3DRolePart.h"
#include <mmsystem.h>
#include <new>

#define TimeGet timeGetTime

const OBJID ID_NONE = 0;

int g_nAdjustOblique		= _ADJUST_UNSET;
int g_nAdjustSimpleObj		= _ADJUST_UNSET;
int g_nAdjustEffect			= _ADJUST_UNSET;
int g_nAdjustEffectOrder	= 0;

static int s_nNextId = 0;

Game3DEffectIdInfo::Game3DEffectIdInfo()
{
	idEffect		= ID_NONE;
	idTexture		= ID_NONE;
	pShapeInfoBuf	= NULL;
	nShapes			= 0;
	bLoaded			= FALSE;
}

Game3DEffectIdInfo::~Game3DEffectIdInfo()
{
	::DestroyShapeInfo(pShapeInfoBuf, nShapes);
	::DestroyPtclInfo(pPtclInfo);
}

Game3DEffectExInfo::Game3DEffectExInfo()
{
	pIDInfo = NULL;
	nInfoAmount = 0;
	dwPauseTime = 0;
	bAutoDelete = true;
	nId = -1;
}

Game3DEffectExInfo::~Game3DEffectExInfo()
{
	delete[] pIDInfo;
}

CGame3DEffectEx2::CGame3DEffectEx2(IGame3DEffectHandler* pHandler)
{
	m_setInfo.clear();
	m_pHandler = pHandler;
	m_bTransformPart = false;
	m_nOffsetY = 0;
	m_Height = 0;
	m_bOblique = true;
	m_fX = 0.0;
	m_fY = 0.0;
	m_fZ = 0.0;
	m_fPosX = 0.0;
	m_fPosY = 0.0;
	m_fPosZ = 0.0;
	m_fScaleX = 1.0;
	m_fScaleY = 1.0;
	m_fScaleZ = 1.0;
}

CGame3DEffectEx2::~CGame3DEffectEx2()
{
	this->Clear();
}

DWORD CGame3DEffectEx2::Release()
{
	if (this)
		delete this;
	return 0;
}

IGame3DEffect* Game3DEffectCreate ( IGame3DEffectHandler* pHandler )
{
	CGame3DEffectEx2* pEffect = new (std::nothrow) CGame3DEffectEx2(pHandler);
	if (!pEffect)
		return NULL;
	return pEffect;
}

BOOL CGame3DEffectEx2::Show(CMyPos posWorld, int nId)
{
	for(DWORD n = 0; n < m_setInfo.size(); n++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[n];
		if(!pInfo)
			return false;
		if(!this->IsLoaded(pInfo))
			return false;
	}
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (nId == -1 || pInfo->nId == nId))
		{
			CMyPos myPosWorld;
			myPosWorld = posWorld;
			myPosWorld.y += m_nOffsetY;
			this->Show(pInfo, myPosWorld);
		}
	}
	return this->Process();
}

void CGame3DEffectEx2::ShowPart(C3DRolePart* pPart)
{
	if(!pPart)
		return;
	for(int i = 0; i < m_setInfo.size(); i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo)
		{
			this->ShowPart(pInfo, pPart);
		}
	}
	this->Process();
}

void CGame3DEffectEx2::Reset()
{
	m_fScaleX = m_fScaleY = m_fScaleZ = 1.0;
	m_fX = m_fY = m_fZ = 0.0;
	m_fPosX = m_fPosY = m_fPosZ = 0.0;
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo)
		{
			pInfo->fPosX = pInfo->fPosY = pInfo->fPosZ = 0.0;
			pInfo->fScaleX = pInfo->fScaleY = pInfo->fScaleZ = 1.0;
			pInfo->fRotateX = pInfo->fRotateY = pInfo->fRotateZ = 0.0;
		}
	}
}

void CGame3DEffectEx2::SetDir(int nId, int nAngle)
{
	float fAngle = D3DXToRadian((float)nAngle);
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (nId == -1 || pInfo->nId == nId))
		{
			pInfo->fRotateZ = fAngle;
			if(nId != -1)
				return;
		}
	}
}

void CGame3DEffectEx2::BindMatrix(D3DXMATRIXA16* pMatrix, int nId)
{
	for(DWORD i = 0; i < m_setInfo.size(); i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (nId == -1 || pInfo->nId == nId))
		{
			for(int j = 0; j < pInfo->nInfoAmount; j++)
			{
				I3DEffect* pEffect = GameDataSetQuery()->Get3DEffect(pInfo->pIDInfo[j].idEffect, 0, 0);
				if(pEffect)
					pEffect->BindMatrix(pMatrix);
			}
			if(nId != -1)
				return;
		}
	}
}

void CGame3DEffectEx2::SetPos(float x, float y, float z, int nIndex, bool bById)
{
	if(nIndex == -1)
	{
		m_fPosX = x;
		m_fPosY = y;
		m_fPosZ = z;
		return;
	}
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (bById ? pInfo->nId == nIndex : i == nIndex))
		{
			pInfo->fPosX = x;
			pInfo->fPosY = y;
			pInfo->fPosZ = z;
		}
	}
}

void CGame3DEffectEx2::Rotate(float x, float y, float z, int nIndex, bool bById)
{
	if(nIndex == -1)
	{
		m_fX = x;
		m_fY = y;
		m_fZ = z;
		return;
	}
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (bById ? pInfo->nId == nIndex : i == nIndex))
		{
			pInfo->fRotateX = x;
			pInfo->fRotateY = y;
			pInfo->fRotateZ = z;
		}
	}
}

void CGame3DEffectEx2::Scale(float x, float y, float z, int nIndex, bool bById)
{
	if(nIndex == -1)
	{
		m_fScaleX = x;
		m_fScaleY = y;
		m_fScaleZ = z;
		return;
	}
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (bById ? pInfo->nId == nIndex : i == nIndex))
		{
			pInfo->fScaleX = x;
			pInfo->fScaleY = y;
			pInfo->fScaleZ = z;
		}
	}
}

void CGame3DEffectEx2::SetColor(DWORD dwColor, int nId)
{
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (nId == -1 || pInfo->nId == nId))
		{
			pInfo->dwColor = dwColor;
			if(nId != -1)
				return;
		}
	}
}

void CGame3DEffectEx2::SetBlend(int nASB, int nADB, int nId, int nPart)
{
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (nId == -1 || pInfo->nId == nId))
		{
			for(int j = 0; j < pInfo->nInfoAmount; j++)
			{
				if(nPart == -1 || j == nPart)
				{
					pInfo->nASB[j] = nASB;
					pInfo->nADB[j] = nADB;
				}
			}
			if(nId != -1)
				return;
		}
	}
}

void CGame3DEffectEx2::SetHeight ( float fHeight )
{
	m_Height = fHeight;
}

BOOL CGame3DEffectEx2::IsLoaded(Game3DEffectExInfo* pInfo)
{
	if(!pInfo)
		return false;
	for(int i = 0; i < pInfo->nInfoAmount; i++)
	{
		Game3DEffectIdInfo* pIDInfo = pInfo->pIDInfo+i;
		if(!GameDataSetQuery()->Get3DEffect(pIDInfo->idEffect, 0, 0))
			return false;
		if(!GameDataSetQuery()->Get3DTexture(pIDInfo->idTexture, 0, 0))
			return false;
	}
	return true;
}

void CGame3DEffectEx2::ShowPart(Game3DEffectExInfo* pInfo, C3DRolePart* pPart)
{
	if(!pInfo)
		return;
	if(!pPart)
		return;
	if(pInfo->nState != _GAME3DEFFECT_STATE_PLAYING)
		return;
	Game3DEffectExInfo* pMyInfo = pInfo;
	int nAmount = pInfo->nInfoAmount;
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectIdInfo* pIDInfo = pInfo->pIDInfo+i;
		if(!pIDInfo->bLoaded)
			return;
		I3DEffect* pEffect = GameDataSetQuery()->Get3DEffect(pIDInfo->idEffect, 0, 0);
		if(!pEffect)
			return;
		I3DTexture* pTexture = GameDataSetQuery()->Get3DTexture(pIDInfo->idTexture, 0, 0);
		if(!pTexture)
			return;
		if(!pTexture->GetTexture())
			return;
		if(pMyInfo->dwCurrentFrameIndex >= pEffect->GetFrames())
			return;
		pEffect->SetTexture(pTexture);
		pEffect->SetFrames(pMyInfo->dwCurrentFrameIndex);
		pEffect->RestoreShapeInfo(pIDInfo->pShapeInfoBuf);
		pEffect->SetPtclInfo(pIDInfo->pPtclInfo);
		D3DXMATRIXA16 matrix;
		D3DXMatrixIdentity(&matrix);
		if(m_bTransformPart)
		{
			CMyBitmap::Common_Scale(&matrix, pInfo->fScaleX*m_fScaleX, pInfo->fScaleY*m_fScaleY, pInfo->fScaleZ*m_fScaleZ);
			if(g_nAdjustEffectOrder == 0)
			{
				CMyBitmap::Common_Translate(&matrix, 0, -pInfo->nOffsetZ, m_Height*1.4);
				CMyBitmap::Common_Rotate(&matrix, pInfo->fRotateX+m_fX, pInfo->fRotateY+m_fY, pInfo->fRotateZ+m_fZ);
			}
			else
			{
				CMyBitmap::Common_Rotate(&matrix, pInfo->fRotateX+m_fX, pInfo->fRotateY+m_fY, pInfo->fRotateZ+m_fZ);
				CMyBitmap::Common_Translate(&matrix, 0, -pInfo->nOffsetZ, m_Height*1.4);
			}
			CMyBitmap::Common_Translate(&matrix, pInfo->nOffsetX+pInfo->fPosX+m_fPosX, pInfo->fPosY+m_fPosY, pInfo->nOffsetY+pInfo->fPosZ+m_fPosZ);
		}
		RolePartInfo* pPartInfo = pPart->GetInfo();
		if(pPartInfo->nPart > 0)
		{
			I3DObj* pObj = GameDataSetQuery()->Get3DObj(pPartInfo->idMesh[0], 0, 0);
			if(!pObj)
				return;
			pEffect->Bind(pObj, &matrix);
		}
		else
		{
			D3DXMATRIXA16 matrixPart;
			pPart->GetMatrix(&matrixPart);
			D3DXMatrixMultiply(&matrixPart, &matrix, &matrixPart);
			pEffect->BindMatrix(&matrixPart);
		}
		pEffect->Draw(false, pMyInfo->nASB[i], pMyInfo->nADB[i], pMyInfo->dwShowCount);
		pEffect->BackupShapeInfo(pIDInfo->pShapeInfoBuf);
	}
	pInfo->dwShowCount++;
}

void CGame3DEffectEx2::Show(Game3DEffectExInfo* pInfo, CMyPos posWorld)
{
	if(!pInfo)
		return;
	if(pInfo->nState != _GAME3DEFFECT_STATE_PLAYING)
		return;
	int nAmount = pInfo->nInfoAmount;
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectIdInfo* pIDInfo = pInfo->pIDInfo+i;
		if(!pIDInfo->bLoaded)
			return;
		I3DEffect* pEffect = GameDataSetQuery()->Get3DEffect(pIDInfo->idEffect, 0, 0);
		if(!pEffect)
			return;
		I3DTexture* pTexture = GameDataSetQuery()->Get3DTexture(pIDInfo->idTexture, 0, 0);
		if(!pTexture)
			return;
		pEffect->SetTexture(pTexture);
		pEffect->SetFrames(pInfo->dwCurrentFrameIndex);
		pEffect->RestoreShapeInfo(pIDInfo->pShapeInfoBuf);
		pEffect->SetPtclInfo(pIDInfo->pPtclInfo);
		pEffect->Scale(pInfo->fScaleX*m_fScaleX, pInfo->fScaleY*m_fScaleY, pInfo->fScaleZ*m_fScaleZ);
		if(g_nAdjustEffectOrder == 0)
		{
			pEffect->Move(0, -pInfo->nOffsetZ, m_Height*1.4);
			pEffect->Rotate(pInfo->fRotateX+m_fX, pInfo->fRotateY+m_fY, pInfo->fRotateZ+m_fZ);
		}
		else
		{
			pEffect->Rotate(pInfo->fRotateX+m_fX, pInfo->fRotateY+m_fY, pInfo->fRotateZ+m_fZ);
			pEffect->Move(0, pInfo->nOffsetZ, m_Height*1.4);
		}
		if(m_bOblique)
		{
			int nAngle = g_nAdjustEffect;
			if(nAngle == _ADJUST_UNSET)
				nAngle = CMyBitmap::GetObliqueAngle();
			pEffect->Rotate ( D3DXToRadian ( (float)nAngle ), 0, 0 );
		}
		pEffect->Move(pInfo->nOffsetX+pInfo->fPosX+m_fPosX+posWorld.x, pInfo->fPosY+m_fPosY, pInfo->nOffsetY+pInfo->fPosZ+m_fPosZ+posWorld.y);
		pEffect->SetColor(pInfo->dwColor);
		pEffect->Draw(false, pInfo->nASB[i], pInfo->nADB[i], 0);
		pEffect->BackupShapeInfo(pIDInfo->pShapeInfoBuf);
	}
	pInfo->dwShowCount++;
}

DWORD CGame3DEffectEx2::GetFrames(int nId)
{
	DWORD dwFrames = 0;
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (nId == -1 || pInfo->nId == nId))
		{
			for(int j = 0; j < pInfo->nInfoAmount; j++)
			{
				I3DEffect* pEffect = GameDataSetQuery()->Get3DEffect(pInfo->pIDInfo[j].idEffect, 0, 0);
				if(pEffect && dwFrames <= pEffect->GetFrames())
					dwFrames = pEffect->GetFrames();
			}
		}
	}
	return dwFrames;
}

BOOL CGame3DEffectEx2::Process(Game3DEffectExInfo* pInfo)
{
	if(!pInfo)
		return true;
	int nAmount = pInfo->nInfoAmount;
	if(nAmount <= 0)
		return true;
	if(pInfo->nState == _GAME3DEFFECT_STATE_ENDED)
		return true;
	if(pInfo->dwPauseTime != 0)
		return false;
	DWORD dwTimePass = ::TimeGet() - pInfo->dwTimeBegin;
	if(dwTimePass <= pInfo->dwTimeDelay)
	{
		pInfo->nState = _GAME3DEFFECT_STATE_DELAY;
		return false;
	}
	if(pInfo->nState == _GAME3DEFFECT_STATE_NEW || pInfo->nState == _GAME3DEFFECT_STATE_DELAY)
	{
		pInfo->nState = _GAME3DEFFECT_STATE_PLAYING;
		if(m_pHandler)
			m_pHandler->OnStart(pInfo->nId);
	}
	dwTimePass -= pInfo->dwTimeDelay;
	DWORD dwMaxFrameAmount = 0;
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectIdInfo* pIdInfo = pInfo->pIDInfo+i;
		if(pIdInfo)
		{
			I3DEffect* pEffect = GameDataSetQuery()->Get3DEffect(pIdInfo->idEffect, 0, 0);
			if(pEffect)
			{
				if(!pIdInfo->bLoaded)
				{
					pEffect->ResetShape();
					pIdInfo->nShapes = pEffect->GetShapeAmount();
					if(!pIdInfo->pShapeInfoBuf)
						pIdInfo->pShapeInfoBuf = pEffect->CreateShapeInfo();
					pEffect->BackupShapeInfo(pIdInfo->pShapeInfoBuf);
					pIdInfo->pPtclInfo = pEffect->CreatePtclInfo();
					pEffect->SetPtclInfo(pIdInfo->pPtclInfo);
					pIdInfo->bLoaded = TRUE;
				}
				if(dwMaxFrameAmount < pEffect->GetFrames())
					dwMaxFrameAmount = pEffect->GetFrames();
			}
			else if(dwMaxFrameAmount == 0)
				dwMaxFrameAmount = 100;
		}
	}
	DWORD dwAllTime = pInfo->dwLoopTime * (pInfo->dwFrameInterval*dwMaxFrameAmount+pInfo->dwLoopInterval)-pInfo->dwLoopInterval;
	if(dwTimePass > dwAllTime)
	{
		pInfo->nState = _GAME3DEFFECT_STATE_ENDED;
		if(m_pHandler)
			m_pHandler->OnEnd(pInfo->nId);
		return true;
	}
	DWORD dwData = (pInfo->dwFrameInterval*dwMaxFrameAmount+pInfo->dwLoopInterval);
	if(dwData < 1)
		dwData = 1;
	DWORD dwTimePassThisLoop = dwTimePass % dwData;
	int nFrameIndex = dwTimePassThisLoop/pInfo->dwFrameInterval;
	if(nFrameIndex < (int)dwMaxFrameAmount)
	{
		if(pInfo->nState == _GAME3DEFFECT_STATE_LOOPGAP)
		{
			pInfo->nState = _GAME3DEFFECT_STATE_PLAYING;
			if(m_pHandler)
				m_pHandler->OnLoop(pInfo->nId);
		}
		pInfo->dwCurrentFrameIndex = nFrameIndex;
	}
	else if(pInfo->nState == _GAME3DEFFECT_STATE_PLAYING)
	{
		pInfo->nState = _GAME3DEFFECT_STATE_LOOPGAP;
		if(m_pHandler)
			m_pHandler->OnLoopGap(pInfo->nId);
	}
	return false;
}

BOOL CGame3DEffectEx2::Process()
{
	int nAmount = m_setInfo.size();
	for(int i = nAmount-1; i >= 0; i --)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo)
		{
			if(this->Process(pInfo) && pInfo->bAutoDelete)
			{
				if(m_pHandler)
					m_pHandler->OnDelete(pInfo->nId);
				SAFE_DELETE(pInfo);
				m_setInfo.erase(m_setInfo.begin()+i);
			}
		}
	}
	return m_setInfo.size() == 0;
}

void CGame3DEffectEx2::Clear()
{
	for(DWORD i = 0; i < m_setInfo.size(); i++)
	{
		if(m_pHandler)
			m_pHandler->OnDelete(m_setInfo[i]->nId);
		SAFE_DELETE(m_setInfo[i]);
	}
	m_setInfo.clear();
	m_fScaleX = m_fScaleY = m_fScaleZ = 1.0;
	m_nOffsetY = 0;
	m_Height = 0;
	m_bOblique = true;
	m_fX = m_fY = m_fZ = 0.0;
	m_fPosX = m_fPosY = m_fPosZ = 0.0;
}

void CGame3DEffectEx2::DeleteByName(const char* pszIndex)
{
	if(!pszIndex)
		return;
	int nAmount = m_setInfo.size();
	for(int i= 0; i< nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && 0 == strcmp(pszIndex, pInfo->szIndex))
		{
			if(m_pHandler)
				m_pHandler->OnDelete(pInfo->nId);
			m_setInfo.erase(m_setInfo.begin()+i);
			SAFE_DELETE(pInfo);
			return;
		}
	}
}

void CGame3DEffectEx2::Delete(int nId)
{
	int nAmount = m_setInfo.size();
	for(int i= 0; i< nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && pInfo->nId == nId)
		{
			if(m_pHandler)
				m_pHandler->OnDelete(pInfo->nId);
			m_setInfo.erase(m_setInfo.begin()+i);
			SAFE_DELETE(pInfo);
			return;
		}
	}
}

int CGame3DEffectEx2::Add(const char* pszIndex, bool bAutoDelete)
{
	if(!pszIndex)
		return -1;
	if(_stricmp(pszIndex, "none") == 0)
		return -1;
	const CMy3DEffectInfo* pEffectInfo = GameDataSetQuery()->GetMy3DEffectInfo(pszIndex);
	if (!pEffectInfo)
		return -1;
	Game3DEffectExInfo* pInfo = new (std::nothrow) Game3DEffectExInfo;
	MYASSERT (pInfo);
	memset(pInfo, 0L, sizeof(Game3DEffectExInfo));
	pInfo->nInfoAmount = pEffectInfo->nAmount;
	pInfo->pIDInfo = new Game3DEffectIdInfo[pInfo->nInfoAmount];
	for(int i = 0; i < pInfo->nInfoAmount; i++)
	{
		Game3DEffectIdInfo* pIDInfo = pInfo->pIDInfo+i;
		memset(pIDInfo, 0L, sizeof(Game3DEffectIdInfo));
		pIDInfo->idEffect		= pEffectInfo->idEffect[i];
		pIDInfo->idTexture		= pEffectInfo->idTexture[i];
		pInfo->nASB[i]			= pEffectInfo->nASB[i];
		pInfo->nADB[i]			= pEffectInfo->nADB[i];
		I3DEffect* pEffect = GameDataSetQuery()->Get3DEffect(pIDInfo->idEffect, 0, 0);
		if(pEffect)
		{
			pEffect->ResetShape();
			pIDInfo->nShapes = pEffect->GetShapeAmount();
			if(!pIDInfo->pShapeInfoBuf)
				pIDInfo->pShapeInfoBuf = pEffect->CreateShapeInfo();
			pEffect->BackupShapeInfo(pIDInfo->pShapeInfoBuf);
			pIDInfo->pPtclInfo = pEffect->CreatePtclInfo();
			pEffect->SetPtclInfo(pIDInfo->pPtclInfo);
		}
	}
	strcpy(pInfo->szIndex, pszIndex);
	pInfo->bAutoDelete	= bAutoDelete;
	pInfo->dwTimeDelay	= pEffectInfo->nDelay;
	pInfo->dwLoopTime	= pEffectInfo->nLoopTime;
	pInfo->dwFrameInterval	= pEffectInfo->nFrameInterval;
	pInfo->dwLoopInterval	= pEffectInfo->nLoopInterval;
	pInfo->nOffsetX		= pEffectInfo->nOffsetX;
	pInfo->nOffsetY		= pEffectInfo->nOffsetY;
	pInfo->nOffsetZ		= pEffectInfo->nOffsetZ;
	pInfo->nState		= _GAME3DEFFECT_STATE_NEW;
	pInfo->dwColor		= 0xFFFFFFFF;
	pInfo->fPosX = pInfo->fPosY = pInfo->fPosZ = 0.0;
	pInfo->fScaleX = pInfo->fScaleY = pInfo->fScaleZ = 1.0;
	pInfo->fRotateX = pInfo->fRotateY = pInfo->fRotateZ = 0.0;
	pInfo->dwTimeBegin = ::TimeGet();
	pInfo->nId = s_nNextId++;
	m_setInfo.push_back(pInfo);
	return pInfo->nId;
}

void CGame3DEffectEx2::Pause(int nId)
{
	DWORD dwNow = ::TimeGet();
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (nId == -1 || pInfo->nId == nId))
		{
			pInfo->dwPauseTime = dwNow;
			if(nId != -1)
				return;
		}
	}
}

void CGame3DEffectEx2::Resume(int nId)
{
	DWORD dwNow = ::TimeGet();
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (nId == -1 || pInfo->nId == nId))
		{
			pInfo->dwTimeBegin += dwNow - pInfo->dwPauseTime;
			pInfo->dwPauseTime = 0;
			if(nId != -1)
				return;
		}
	}
}

void CGame3DEffectEx2::SkipFrames(int nFrames, int nId)
{
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (nId == -1 || pInfo->nId == nId))
		{
			pInfo->dwTimeBegin -= pInfo->dwFrameInterval * nFrames;
			if(nId != -1)
				return;
		}
	}
}

void CGame3DEffectEx2::SetCurFrame(int nFrame, int nId)
{
	for(DWORD i = 0; i < m_setInfo.size(); i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (nId == -1 || pInfo->nId == nId))
		{
			pInfo->dwTimeBegin = ::TimeGet() - pInfo->dwFrameInterval * nFrame - pInfo->dwTimeDelay;
			if(nId != -1)
				return;
		}
	}
}

void CGame3DEffectEx2::SkipTime(DWORD dwTime, int nId)
{
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (nId == -1 || pInfo->nId == nId))
		{
			pInfo->dwTimeBegin -= dwTime;
			if(nId != -1)
				return;
		}
	}
}

void CGame3DEffectEx2::EverPlay(int nId)
{
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (nId == -1 || pInfo->nId == nId))
		{
			pInfo->dwLoopTime = 99999999;
		}
	}
}

BOOL CGame3DEffectEx2::TestEffect(const char* pszIndex)
{
	if(!pszIndex)
		return false;
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo)
		{
			if(strcmp(pInfo->szIndex, pszIndex) == 0)
				return true;
		}
	}
	return false;
}

void CGame3DEffectEx2::SetOffset3(int nX, int nY, int nZ, int nId)
{
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (nId == -1 || pInfo->nId == nId))
		{
			pInfo->nOffsetX = nX;
			pInfo->nOffsetY = nY;
			pInfo->nOffsetZ = nZ;
		}
	}
}

int CGame3DEffectEx2::GetId(const char* pszIndex)
{
	if(!pszIndex)
		return -1;
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo)
		{
			if(strcmp(pInfo->szIndex, pszIndex) == 0)
				return pInfo->nId;
		}
	}
	return -1;
}

void CGame3DEffectEx2::SetFrameInterval(DWORD dwInterval, int nId)
{
	for(DWORD i = 0; i < m_setInfo.size(); i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && (nId == -1 || pInfo->nId == nId))
		{
			pInfo->dwFrameInterval = dwInterval;
			if(nId != -1)
				return;
		}
	}
}

DWORD CGame3DEffectEx2::GetDelayFrames(int nId)
{
	for(DWORD i = 0; i < m_setInfo.size(); i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && pInfo->nId == nId)
			return pInfo->dwTimeDelay / pInfo->dwFrameInterval;
	}
	return 0;
}
