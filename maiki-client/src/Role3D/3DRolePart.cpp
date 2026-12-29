#include "3DRolePart.h"
#include "GameDataSet.h"

const OBJID ID_NONE = 0;

static inline I3DObj* MeshOf(const RolePartInfo& info, int i)
{
	return GameDataSetQuery()->Get3DObj(info.idMesh[i], 0, 0);
}

C3DRolePart::C3DRolePart()
	: m_objGame3DEffectEx(NULL)
{
	m_idType = ID_NONE;
	m_nAction = -1;
	memset(m_bTextureSet, 0, sizeof(m_bTextureSet));
	memset(m_bDrawTypeSet, 0, sizeof(m_bDrawTypeSet));
	memset(&m_infoPart, 0, sizeof(m_infoPart));
	D3DXMatrixIdentity(&m_matrixFinal);
	D3DXMatrixIdentity(&m_matrixOwn);
}

C3DRolePart::~C3DRolePart()
{
	this->C3DRolePart::Destroy();
}

BOOL C3DRolePart::Create(const char* pszKind, OBJID id, const D3DXMATRIXA16* pMatrix)
{
	RolePartInfo* pInfo = GameDataSetQuery()->GetRolePartInfo(pszKind, id);
	if(!pInfo)
		return false;
	m_infoPart = *pInfo;
	m_idType = id;
	if(pMatrix)
		m_matrixOwn = *pMatrix;
	return true;
}

BOOL C3DRolePart::AddPart(const char* pszKind, OBJID id)
{
	RolePartInfo* pInfo = GameDataSetQuery()->GetRolePartInfo(pszKind, id);
	if(!pInfo)
		return false;
	int nPart = m_infoPart.nPart;
	if(nPart + pInfo->nPart > _MAXPART_ROLEPART)
		return false;
	for(int i = 0; i < pInfo->nPart; i++)
	{
		m_infoPart.idMesh[nPart+i]		= pInfo->idMesh[i];
		m_infoPart.idTexture[nPart+i]	= pInfo->idTexture[i];
		m_infoPart.idMixTex[nPart+i]	= pInfo->idMixTex[i];
		m_infoPart.nMixOpt[nPart+i]		= pInfo->nMixOpt[i];
		m_infoPart.pMaterial[nPart+i]	= pInfo->pMaterial[i];
		m_infoPart.nAsb[nPart+i]		= pInfo->nAsb[i];
		m_infoPart.nAdb[nPart+i]		= pInfo->nAdb[i];
	}
	m_infoPart.nPart += pInfo->nPart;
	return true;
}

BOOL C3DRolePart::ReplacePart(const char* pszKind, OBJID id)
{
	RolePartInfo* pInfo = GameDataSetQuery()->GetRolePartInfo(pszKind, id);
	if(!pInfo)
		return false;
	for(int i = 0; i < m_infoPart.nPart; i++)
	{
		for(int j = 0; j < pInfo->nPart; j++)
		{
			if(m_infoPart.idMesh[i] == pInfo->idMesh[j] && m_infoPart.idTexture[i] == pInfo->idTexture[j])
			{
				m_infoPart.idMesh[i] = 0;
				m_infoPart.idTexture[i] = 0;
				break;
			}
		}
	}
	RolePartInfo infoOld = m_infoPart;
	int nPart = 0;
	for(int i = 0; i < infoOld.nPart; i++)
	{
		if(infoOld.idMesh[i])
		{
			m_infoPart.idMesh[nPart]	= infoOld.idMesh[i];
			m_infoPart.idTexture[nPart]	= infoOld.idTexture[i];
			m_infoPart.idMixTex[nPart]	= infoOld.idMixTex[i];
			m_infoPart.nMixOpt[nPart]	= infoOld.nMixOpt[i];
			m_infoPart.pMaterial[nPart]	= infoOld.pMaterial[i];
			m_infoPart.nAsb[nPart]		= infoOld.nAsb[i];
			m_infoPart.nAdb[nPart]		= infoOld.nAdb[i];
			nPart++;
		}
	}
	m_infoPart.nPart = nPart;
	return true;
}

void C3DRolePart::Destroy(void)
{
	m_objGame3DEffectEx.Clear();
}

void C3DRolePart::Move(float x, float y, float z)
{
	m_matrixOwn._41 += x;
	m_matrixOwn._42 += y;
	m_matrixOwn._43 += z;
}

void C3DRolePart::Rotate(float x, float y, float z)
{
	D3DXMATRIXA16 matrix;
	D3DXMatrixRotationX(&matrix, x);
	D3DXMatrixMultiply(&m_matrixOwn, &m_matrixOwn, &matrix);
	D3DXMatrixRotationY(&matrix, y);
	D3DXMatrixMultiply(&m_matrixOwn, &m_matrixOwn, &matrix);
	D3DXMatrixRotationZ(&matrix, z);
	D3DXMatrixMultiply(&m_matrixOwn, &m_matrixOwn, &matrix);
}

void C3DRolePart::Scale(float x, float y, float z)
{
	D3DXMATRIXA16 matrix;
	D3DXMatrixScaling(&matrix, x, y, z);
	D3DXMatrixMultiply(&m_matrixOwn, &m_matrixOwn, &matrix);
}

void C3DRolePart::SetARGB(float alpha, float red, float green, float blue)
{
	for(int i = 0; i < m_infoPart.nPart; i++)
	{
		I3DObj* p3DMesh = MeshOf(m_infoPart, i);
		if(p3DMesh)
			p3DMesh->SetARGB (alpha, red, green, blue);
	}
}

void C3DRolePart::SetFrame(DWORD dwFrame)
{
	for(int i = 0; i < m_infoPart.nPart; i++)
	{
		I3DObj* p3DMesh = MeshOf(m_infoPart, i);
		if(p3DMesh)
			p3DMesh->SetFrame(dwFrame);
	}
}

void C3DRolePart::SetBlendFrame(DWORD dwFrame)
{
	for(int i = 0; i < m_infoPart.nPart; i++)
	{
		I3DObj* p3DMesh = MeshOf(m_infoPart, i);
		if(p3DMesh)
			p3DMesh->SetBlendFrame(dwFrame);
	}
}

BOOL C3DRolePart::IsLoaded(void)
{
	for(int i = 0; i < m_infoPart.nPart; i++)
	{
		if(!GameDataSetQuery()->Get3DTexture(m_infoPart.idTexture[i], 0, 0))
			return false;
		if(!MeshOf(m_infoPart, i))
			return false;
	}
	return true;
}

void C3DRolePart::Draw(int type, D3DXVECTOR3* pLightOffset, float sa, int nAsb, int nAdb)
{
	for(int i = 0; i < m_infoPart.nPart; i++)
	{
		if(!GameDataSetQuery()->Get3DTexture(m_infoPart.idTexture[i], 0, 0))
			return;
		I3DObj* p3DMesh = MeshOf(m_infoPart, i);
		if(p3DMesh)
		{
			if(!m_bDrawTypeSet[i])
				p3DMesh->SetDrawType(m_infoPart.nMixOpt[i]);
			int nMyAsb = nAsb == -1 ? m_infoPart.nAsb[i] : nAsb;
			int nMyAdb = nAdb == -1 ? m_infoPart.nAdb[i] : nAdb;
			p3DMesh->Draw(type, pLightOffset, sa, nMyAsb, nMyAdb);
		}
		m_bTextureSet[i] = false;
		m_bDrawTypeSet[i] = false;
	}
	m_objGame3DEffectEx.Process();
	m_objGame3DEffectEx.ShowPart(this);
}

void C3DRolePart::Clear3DEffect(const char* szIndex)
{
	if(!szIndex)
		m_objGame3DEffectEx.Clear();
	else
		m_objGame3DEffectEx.DeleteByName(szIndex);
}

void C3DRolePart::AddEffect(const char* pszIndex, BOOL bForce)
{
	if(!pszIndex)
		return;
	if(_stricmp(pszIndex, "none") == 0)
	{
		m_objGame3DEffectEx.Clear();
		return;
	}
	if(!bForce && m_objGame3DEffectEx.TestEffect(pszIndex))
		return;
	m_objGame3DEffectEx.Add(pszIndex, true);
}

void C3DRolePart::SetMotion(I3DMotion* pMotion)
{
	if(!pMotion)
	{
		this->SetDefaultMotion();
		return;
	}
	for(int i = 0; i < m_infoPart.nPart; i++)
	{
		I3DObj* p3DMesh = MeshOf(m_infoPart, i);
		if(p3DMesh)
			p3DMesh->SetMotion(pMotion);
	}
}

void C3DRolePart::SetBlendMotion(I3DMotion* pMotion, float fWeight)
{
	for(int i = 0; i < m_infoPart.nPart; i++)
	{
		I3DObj* p3DMesh = MeshOf(m_infoPart, i);
		if(p3DMesh)
			p3DMesh->SetBlendMotion(pMotion, fWeight);
	}
}

bool C3DRolePart::HitTest(const D3DXVECTOR3* pvFrom, const D3DXVECTOR3* pvDir)
{
	for(int i = 0; i < m_infoPart.nPart; i++)
	{
		I3DObj* p3DMesh = MeshOf(m_infoPart, i);
		if(!p3DMesh)
			continue;
		for(DWORD n = 0; n < p3DMesh->GetPhyAmount(); n++)
		{
			if(p3DMesh->IsPhyHidden(n))
				continue;
			D3DXMATRIXA16 matrix;
			D3DXVECTOR3 vFrom, vDir, vMin, vMax;
			D3DXMatrixInverse(&matrix, NULL, &m_matrixFinal);
			D3DXVec3TransformCoord(&vFrom, pvFrom, &matrix);
			D3DXVec3TransformNormal(&vDir, pvDir, &matrix);
			p3DMesh->GetBoundingBox(n, &vMin, &vMax);
			if(D3DXBoxBoundProbe(&vMin, &vMax, &vFrom, &vDir))
				return true;
		}
	}
	return false;
}

void C3DRolePart::TransformCoordforSimpleObj(D3DXVECTOR3* pobjMin, D3DXVECTOR3* pobjMax, D3DXMATRIXA16* pobjMatrix)
{
	IF_NOT (pobjMin && pobjMax && pobjMatrix)
		return;
	I3DObj* p3DMesh = MeshOf(m_infoPart, 0);
	if(p3DMesh)
	{
		D3DXVECTOR3 vMin, vMax;
		p3DMesh->GetBoundingBox ( 0, &vMin, &vMax );
		D3DXVec3TransformCoord (pobjMin,
			&vMin,
								 pobjMatrix);
		D3DXVec3TransformCoord (pobjMax,
			&vMax,
								 pobjMatrix);
	}
}

C3MotionTracker C3DRolePart::GetVirtualMotion(const char* pszName)
{
	C3MotionTracker tracker;
	tracker.lpMotion = NULL;
	tracker.lpBlendMotion = NULL;
	tracker.lpMatrix = NULL;
	if(!pszName)
		return tracker;
	for(int i = 0; i < m_infoPart.nPart; i++)
	{
		I3DObj* p3DMesh = MeshOf(m_infoPart, i);
		if(p3DMesh)
		{
			int nIndex = p3DMesh->GetIndexByName((char*)pszName);
			if (-1 != nIndex)
			{
				tracker.lpMotion = p3DMesh->GetMotion(nIndex);
				tracker.lpBlendMotion = p3DMesh->GetBlendMotion(nIndex);
				tracker.lpMatrix = &m_matrixOwn;
				return tracker;
			}
		}
	}
	return tracker;
}

void C3DRolePart::GetMatrix(D3DXMATRIXA16* pobjOut)
{
	*pobjOut = m_matrixFinal;
}

void C3DRolePart::SetPhyMatrix(D3DXMATRIXA16* pobjLocal, D3DXMATRIXA16* pobjWorld)
{
	D3DXMATRIXA16 matrixLocal;
	D3DXMatrixMultiply(&matrixLocal, &m_matrixOwn, pobjLocal);
	D3DXMatrixMultiply(&m_matrixFinal, &matrixLocal, pobjWorld);
	for(int i = 0; i < m_infoPart.nPart; i++)
	{
		I3DObj* p3DMesh = MeshOf(m_infoPart, i);
		if(p3DMesh)
			p3DMesh->SetPhyMatrix(&matrixLocal, pobjWorld, &m_matrixFinal);
	}
}

void C3DRolePart::ClearMatrix()
{
	for(int i = 0; i < m_infoPart.nPart; i++)
	{
		I3DObj* p3DMesh = MeshOf(m_infoPart, i);
		if(p3DMesh)
			p3DMesh->ClearMatrix();
	}
}

void C3DRolePart::SetTexture(I3DTexture* pTexture, I3DTexture* pMixTexture)
{
	for(int i = 0; i < m_infoPart.nPart; i++)
	{
		I3DObj* p3DMesh = MeshOf(m_infoPart, i);
		if(!p3DMesh)
			continue;
		if(!pTexture && !pMixTexture)
		{
			if(m_bTextureSet[i])
				continue;
		}
		else
			m_bTextureSet[i] = true;
		I3DTexture* pMyTexture = pTexture ? pTexture : GameDataSetQuery()->Get3DTexture(m_infoPart.idTexture[i], 0, 0);
		p3DMesh->ChangeTexture(pMyTexture, NULL);
		I3DTexture* pMyMixTexture = pMixTexture ? pMixTexture : GameDataSetQuery()->Get3DTexture(m_infoPart.idMixTex[i], 0, 0);
		p3DMesh->ChangeMixTexture(pMyMixTexture, NULL);
		if(m_infoPart.pMaterial[i])
			p3DMesh->SetMaterial(m_infoPart.pMaterial[i]);
	}
}

void C3DRolePart::SetDrawType(int nType)
{
	for(int i = 0; i < m_infoPart.nPart; i++)
	{
		I3DObj* p3DMesh = MeshOf(m_infoPart, i);
		if(p3DMesh)
		{
			p3DMesh->SetDrawType(nType);
			m_bDrawTypeSet[i] = true;
		}
	}
}

void C3DRolePart::SetDefaultMotion(void)
{
	for(int i = 0; i < m_infoPart.nPart; i++)
	{
		I3DObj* p3DMesh = MeshOf(m_infoPart, i);
		if (p3DMesh)
		{
			C3DObjInfo* p3DObjInfo = GameDataSetQuery()->Get3DObjInfo(m_infoPart.idMesh[i]);
			IF_SUC (p3DObjInfo)
			{
				if(p3DObjInfo->pDefaultMotion)
					p3DMesh->SetMotion(p3DObjInfo->pDefaultMotion);
				else
					::ErrorMsg("Fail to get default motion with mesh %d!!!", m_infoPart.idMesh[i]);
			}
		}
	}
}

bool C3DRolePart::TestEffect(const char* pszIndex)
{
	if(!pszIndex)
		return false;
	return m_objGame3DEffectEx.TestEffect(pszIndex) == 1;
}
